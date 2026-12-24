#include "Guardian/LQGuardian.h"
#include "Audio/LQSoundBank.h"
#include "AI/LQRevenant.h"
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "Core/LQGameMode.h"
#include "World/LQTrainingDummy.h"
#include "Components/PointLightComponent.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ALQGuardian::ALQGuardian()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bStartWithTickEnabled=false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Anchor")));
    Glow=CreateDefaultSubobject<UPointLightComponent>(TEXT("Cinders"));
    Glow->SetupAttachment(GetRootComponent());
    Glow->SetLightColor(FLinearColor(1,.041f,.008f));
    Glow->SetMobility(EComponentMobility::Movable);
    Glow->SetCastShadows(false);
    Glow->SetAttenuationRadius(530);
    Glow->SetIntensity(0);
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> A(TEXT("/Game/LingQi/Materials/M_Warden.M_Warden"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> B(TEXT("/Game/LingQi/Materials/M_OldStreet.M_OldStreet"));
    Finish=A.Object;
    Fire=B.Object;
}

void ALQGuardian::Bind(ALQHero* InHero)
{
    Hero=InHero;
    AddTickPrerequisiteActor(InHero);
    SetActorHiddenInGame(true);
}

bool ALQGuardian::Summoned() const
{
    return State!=ELQPresence::Dormant && State!=ELQPresence::Weapon;
}

float ALQGuardian::CameraMix() const
{
    if (State==ELQPresence::Manifest) { return 1; }
    if (State==ELQPresence::Forming) { return FMath::Min(1.f,2.1f*Elapsed/Formation); }
    return State==ELQPresence::Weapon?.44f:0.f;
}

void ALQGuardian::Hint(const TCHAR* Message)
{
    Notice=Message;
    NoticeTime=1.45f;
    SetActorTickEnabled(true);
}

FString ALQGuardian::Prompt() const
{
    if (NoticeTime>0) { return Notice; }
    switch(State)
    {
        case ELQPresence::Forming: return TEXT("玄戟    凝聚中");
        case ELQPresence::Travelling: return TEXT("玄戟    灵火随行");
        case ELQPresence::Weapon: return TEXT("灵戟    破甲");
        case ELQPresence::Manifest: return TEXT("玄戟    并肩作战");
        default: return TEXT("玄戟    待命");
    }
}

void ALQGuardian::Change(ELQPresence Next)
{
    State=Next;
    Elapsed=0;
    if (State==ELQPresence::Dormant)
    {
        SetActorHiddenInGame(true);
        Glow->SetIntensity(0);
        Windup=RecoveryLeft=0;
        Victim.Reset();
        return;
    }
    if (!Body) { MakeVisual(); }
    SetActorHiddenInGame(false);
    SetActorTickEnabled(true);
    NoticeTime=0;
    Body->SetVisibility(Next==ELQPresence::Forming || Next==ELQPresence::Manifest,true);
    Apparition->SetVisibility(Next==ELQPresence::Weapon,true);
    Glyph->SetVisibility(Next!=ELQPresence::Travelling,true);
    Sparks->SetVisibility(true,true);
    Animate(0,0);
}

void ALQGuardian::Dismiss(bool bReset)
{
    Change(ELQPresence::Dormant);
    AutoWait=0;
    Repath=0;
    if (bReset)
    {
        NoticeTime=OrderWait=CallWait=0;
        SetActorTickEnabled(false);
    }
    else { CallWait=.48f; SetActorTickEnabled(true); }
}

AActor* ALQGuardian::Target() const
{
    if (!Hero.IsValid()) { return nullptr; }
    AActor* Enemy=Hero->FocusTarget();
    if (!Enemy)
    {
        auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
        if (Mode && Mode->State()==ELQDuel::Active) { Enemy=Mode->Opponent(); }
    }
    if (!IsValid(Enemy) || (!Enemy->IsA<ALQRevenant>() && !Enemy->IsA<ALQTrainingDummy>())) { return nullptr; }
    auto* Health=Enemy->FindComponentByClass<ULQCombatComponent>();
    return Health && Health->Health()>0 ? Enemy : nullptr;
}

bool ALQGuardian::CanReach(AActor* Other,FVector From,float Limit) const
{
    if (!Other || FVector::Dist2D(From,Other->GetActorLocation())>Limit) { return false; }
    if (FMath::Abs(Other->GetActorLocation().Z-From.Z)>180) { return false; }
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GuardianSight),false,Hero.Get());
    Query.AddIgnoredActor(Other);
    return !GetWorld()->LineTraceTestByChannel(From,Other->GetActorLocation(),ECC_Visibility,Query);
}

bool ALQGuardian::Fits(FVector Estimate,FVector& Ground) const
{
    // Ground each foot and the centre, then check a head-high box including the pauldrons.
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GuardianFloor),false,Hero.Get());
    const auto Types=FCollisionObjectQueryParams(ECC_WorldStatic);
    const auto* World=GetWorld();
    FHitResult Hit;
    auto Floor=[&](FVector At)
    {
        return World->LineTraceSingleByObjectType(Hit,At+FVector(0,0,74),At-FVector(0,0,109),Types,Query)
            && Hit.ImpactNormal.Z>.91;
    };
    if (!Floor(Estimate)) { return false; }
    Ground=Hit.ImpactPoint;
    const double Span=Clearance*.55;
    for(const FVector D:{FVector(Span,0,0),FVector(-Span,0,0),FVector(0,Span,0),FVector(0,-Span,0)})
    {
        if (!Floor(Ground+D) || FMath::Abs(Hit.ImpactPoint.Z-Ground.Z)>16) { return false; }
    }
    return !World->OverlapAnyTestByObjectType(Ground+FVector(0,0,Height*.5+17),FQuat::Identity,Types,
        FCollisionShape::MakeBox(FVector(Clearance,Clearance,Height*.5+10)),Query);
}

bool ALQGuardian::FindPlace(FVector& Out) const
{
    const FVector P=Hero->GetActorLocation();
    const AActor* Enemy=Target();
    const bool bHunt=Enemy && FVector::Dist2D(P,Enemy->GetActorLocation())<=ChaseRadius;
    const FVector Front=bHunt?(Enemy->GetActorLocation()-P).GetSafeNormal2D():
        Hero->GetControlRotation().Vector().GetSafeNormal2D();
    const FVector Side=FVector::UpVector^Front;
    const double Advance=bHunt?FMath::Clamp(FVector::Dist2D(P,Enemy->GetActorLocation())-192.,25.,537.):88.;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GuardianPlacement),false,Hero.Get());
    if (Enemy) { Query.AddIgnoredActor(Enemy); }
    for (const FVector2D Offset:{FVector2D(Advance,-328),FVector2D(Advance,328),FVector2D(-137,-299),
             FVector2D(-137,299),FVector2D(257,-242),FVector2D(257,242)})
    {
        const FVector Center=P+Front*Offset.X+Side*Offset.Y;
        if (GetWorld()->LineTraceTestByChannel(P,Center,ECC_Visibility,Query)) { continue; }
        if (Fits(Center-FVector(0,0,92),Out)) { return true; }
    }
    return false;
}

bool ALQGuardian::WeaponSpace(AActor* Enemy,FVector& Floor) const
{
    if (!CanReach(Enemy,Hero->GetActorLocation(),ChaseRadius)) { return false; }
    FCollisionQueryParams Query(SCENE_QUERY_STAT(GuardianWeapon),false,Hero.Get());
    const FVector TargetPoint=Enemy->GetActorLocation();
    FHitResult Hit;
    const auto Types=FCollisionObjectQueryParams(ECC_WorldStatic);
    if (!GetWorld()->LineTraceSingleByObjectType(Hit,TargetPoint,TargetPoint-FVector(0,0,220),Types,Query)) { return false; }
    Floor=Hit.ImpactPoint;
    return !GetWorld()->OverlapAnyTestByObjectType(Floor+FVector(0,0,220),FQuat::Identity,Types,
        FCollisionShape::MakeBox(FVector(47,47,208)),Query);
}

void ALQGuardian::Toggle()
{
    if (!Hero.IsValid() || CallWait>0 || State==ELQPresence::Weapon) { return; }
    if (Summoned()) { Dismiss(); return; }
    if (!FindPlace(Goal)) { Hint(TEXT("空间不足    移至开阔处")); return; }
    if (!Hero->Stats()->UseSpirit(CallCost)) { Hint(TEXT("灵力不足")); return; }
    SetActorLocationAndRotation(Goal,FRotator(0,Hero->GetControlRotation().Yaw,0));
    CallWait=.38f;
    AutoWait=.18f;
    Repath=.16f;
    Change(ELQPresence::Forming);
    ULQSoundBank::Emit(this,ELQCue::Summon,.83f);
    UE_LOG(LogTemp,Display,TEXT("LQ_GUARD summon %s at %s"),*SpiritId.ToString(),*Goal.ToString());
}

void ALQGuardian::Command()
{
    if (!Hero.IsValid() || OrderWait>0 || State==ELQPresence::Weapon) { return; }
    if (Windup>0 && bOrder) { return; }
    if (State==ELQPresence::Forming || State==ELQPresence::Travelling) { return; }
    AActor* Enemy=Target();
    if (!Enemy) { Hint(TEXT("先锁定敌人")); return; }
    const bool bFull=Summoned();
    if (bFull ? !CanReach(Enemy,GetActorLocation()+FVector(0,0,114),Reach) : !WeaponSpace(Enemy,LastMark))
    { Hint(TEXT("目标太远或受到遮挡")); return; }
    if (!Hero->Stats()->UseSpirit(bFull?OrderCost:WeaponCost)) { Hint(TEXT("灵力不足")); return; }
    OrderWait=OrderCooldown;
    if (!bFull)
    {
        SetActorLocationAndRotation(LastMark,FRotator(0,Hero->GetControlRotation().Yaw,0));
        Change(ELQPresence::Weapon);
    }
    Swing(Enemy,true);
}

void ALQGuardian::Swing(AActor* Enemy,bool bOrdered)
{
    Victim=Enemy;
    bOrder=bOrdered;
    bAlternate=!bAlternate;
    RecoveryLeft=0;
    Windup=WindupTotal=State==ELQPresence::Weapon?.44f:bOrdered?.53f:.38f;
    AutoWait=AutoInterval;
    ULQSoundBank::Emit(this,ELQCue::Polearm,bOrdered?.63f:.81f);
}

void ALQGuardian::Resolve()
{
    const bool bSingle=State==ELQPresence::Weapon;
    auto* Enemy=Victim.Get();
    Victim.Reset();
    RecoveryLeft=.39f;
    if (!Enemy || Enemy!=Target()) { return; }
    auto* Health=Enemy->FindComponentByClass<ULQCombatComponent>();
    if (!Health || !CanReach(Enemy,GetActorLocation()+FVector(0,0,110),bSingle?143:Reach)) { return; }
    if (bSingle && !CanReach(Enemy,Hero->GetActorLocation(),ChaseRadius+150)) { return; }
    const float Power=bSingle?WeaponDamage:bOrder?OrderDamage:AutomaticDamage;
    if (Health->Receive(bSingle?static_cast<AActor*>(Hero.Get()):this,Power,bOrder))
    {
        if (bSingle) { ++Partial; }
        else if (bOrder) { ++Ordered; }
        else { ++Automatic; }
        UE_LOG(LogTemp,Display,TEXT("LQ_GUARD hit style=%s hp=%.0f"),
            bSingle?TEXT("weapon"):bOrder?TEXT("order"):TEXT("automatic"),Health->Health());
    }
}

bool ALQGuardian::Traverse(float Delta,float& Movement)
{
    Repath-=Delta;
    if (Repath<=0)
    {
        Repath=.16f;
        if (!FindPlace(Goal)) { return false; }
        if (State==ELQPresence::Travelling)
        {
            SetActorLocation(Goal);
            Change(ELQPresence::Manifest);
        }
    }
    if (State==ELQPresence::Travelling) { return false; }
    const FVector Here=GetActorLocation();
    const double Distance=FVector::Dist2D(Here,Goal);
    // Rematerialize on the other side instead of walking through the player after a sharp camera turn.
    const FVector OwnerPos=Hero->GetActorLocation();
    const FVector Near=FMath::ClosestPointOnSegment(FVector(OwnerPos.X,OwnerPos.Y,Here.Z),Here,Goal);
    if (Distance>870 || FVector::Dist2D(Near,OwnerPos)<135) { return false; }
    if (Distance>7 && Windup<=0)
    {
        const FVector Next=FMath::VInterpConstantTo(Here,Goal,Delta,FollowSpeed);
        const FVector Center(0,0,Height*.5+18);
        FCollisionQueryParams Query(SCENE_QUERY_STAT(GuardianTravel),false,Hero.Get());
        if (GetWorld()->SweepTestByObjectType(Here+Center,Next+Center,FQuat::Identity,
            FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeBox(FVector(Clearance,Clearance,Height*.5+9)),Query))
        { return false; }
        SetActorLocation(Next);
        Movement=FMath::Min(1.,Distance/58.);
    }
    const auto* Enemy=Target();
    const FRotator Face=Enemy?(Enemy->GetActorLocation()-GetActorLocation()).Rotation():Hero->GetControlRotation();
    SetActorRotation(FMath::RInterpTo(GetActorRotation(),FRotator(0,Face.Yaw,0),Delta,9));
    return true;
}

void ALQGuardian::Tick(float Delta)
{
    Super::Tick(Delta);
    if (!Hero.IsValid()) { Destroy(); return; }
    auto* Stats=Hero->Stats();
    if (Stats->Health()<=0) { Dismiss(true); return; }
    Time+=Delta;
    Elapsed+=Delta;
    for(float* Timer:{&OrderWait,&AutoWait,&CallWait,&RecoveryLeft,&NoticeTime})
    { *Timer=FMath::Max(0.f,*Timer-Delta); }
    if (State==ELQPresence::Dormant)
    {
        Stats->RestoreSpirit(Recovery*Delta);
        if (Stats->Spirit()>=Stats->SpiritLimit() && OrderWait+CallWait+NoticeTime<=0) { SetActorTickEnabled(false); }
        return;
    }
    float Movement=0;
    if (Summoned())
    {
        if (!Stats->UseSpirit(Upkeep*Delta))
        {
            Stats->UseSpirit(Stats->Spirit());
            Dismiss();
            Hint(TEXT("灵力耗尽    玄戟收回"));
            return;
        }
        if (State==ELQPresence::Forming && Elapsed>=Formation) { Change(ELQPresence::Manifest); }
        if (!Traverse(Delta,Movement))
        {
            if (State!=ELQPresence::Travelling)
            {
                Windup=RecoveryLeft=0;
                Victim.Reset();
                Change(ELQPresence::Travelling);
            }
            SetActorLocation(Hero->GetActorLocation()+FVector(0,0,138));
        }
        if (State==ELQPresence::Manifest && Windup<=0 && AutoWait<=0 && RecoveryLeft<=0)
        {
            if (auto* Enemy=Target(); CanReach(Enemy,GetActorLocation()+FVector(0,0,114),Reach))
            { Swing(Enemy,false); }
        }
    }
    if (Windup>0)
    {
        Windup-=Delta;
        if (Windup<=0) { Resolve(); }
    }
    if (State==ELQPresence::Weapon && Elapsed>.89f)
    {
        Change(ELQPresence::Dormant);
        return;
    }
    Animate(Delta,Movement);
}
