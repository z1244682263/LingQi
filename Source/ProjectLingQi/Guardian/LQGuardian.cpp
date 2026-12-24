#include "Guardian/LQGuardian.h"
#include "Audio/LQSoundBank.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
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
    AutoPossessAI=EAutoPossessAI::Disabled;
    SpiritArm=CreateDefaultSubobject<USpringArmComponent>(TEXT("SpiritArm"));
    SpiritArm->SetupAttachment(GetRootComponent());
    SpiritArm->bUsePawnControlRotation=true;
    SpiritArm->ProbeSize=14;
    SpiritCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("SpiritCamera"));
    SpiritCamera->SetupAttachment(SpiritArm,USpringArmComponent::SocketName);
    SpiritCamera->FieldOfView=87;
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

// The adversary owns targeting, timers and damage. This actor only renders its summoned spirit.
void ALQGuardian::ShowEcho(FVector Location,FRotator Rotation,float Delta,float Remaining,float Duration)
{
    if (!Body)
    {
        Selected=1;
        SetActorLocationAndRotation(Location,Rotation);
        Change(ELQPresence::Forming);
        SetActorTickEnabled(false);
    }
    SetActorLocationAndRotation(FMath::VInterpTo(GetActorLocation(),Location,Delta,6),
        FMath::RInterpTo(GetActorRotation(),Rotation,Delta,8));
    Time+=Delta;
    Elapsed+=Delta;
    bOrder=true;
    if (Windup>0 && Remaining<=0) { RecoveryLeft=.39f; }
    Windup=Remaining;
    WindupTotal=Duration;
    RecoveryLeft=FMath::Max(0.f,RecoveryLeft-Delta);
    Animate(Delta,0);
}

void ALQGuardian::Bind(ALQHero* InHero)
{
    Hero=InHero;
    BaseHeight=Height;
    Lives[0]=BladeHP;
    Lives[1]=MountainHP;
    SetProfile();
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
    const FString Name=Nameplate();
    if (Fusion>0) { return FString::Printf(TEXT("%s   融合  %.1f 秒"),Nameplate(),Fusion); }
    if (Driven()) { return Name+(bBrace?TEXT("    强力格挡"):TEXT("    玩家操控")); }
    switch(State)
    {
        case ELQPresence::Forming: return Name+TEXT("    凝聚中");
        case ELQPresence::Travelling: return Name+TEXT("    灵火随行");
        case ELQPresence::Weapon: return Name+TEXT("    破甲");
        case ELQPresence::Manifest: return Name+(Ward>0?TEXT("    灵壁护主"):TEXT("    并肩作战"));
        default: return Name+(Vitality()>0?TEXT("    待命"):TEXT("    灵体破碎"));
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
    if (!Body) { MakeVisual(); SetProfile(); }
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
    ReturnControl();
    CleanupSlowdown();
    Ward=Fusion=ChainTime=0;
    Change(ELQPresence::Dormant);
    AutoWait=0;
    Repath=0;
    if (bReset)
    {
        NoticeTime=OrderWait=CallWait=Exchange=SwapWait=LinkWait=PilotWait=AssistWait=0;
        Lives[0]=BladeHP;
        Lives[1]=MountainHP;
        bRescued=false;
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
    if (!Hero.IsValid() || Fusion>0 || Vitality()<=0 || CallWait>0 || State==ELQPresence::Weapon) { return; }
    if (Summoned()) { Dismiss(); return; }
    if (!FindPlace(Goal)) { Hint(TEXT("空间不足    移至开阔处")); return; }
    if (!Hero->Stats()->UseSpirit(CallCost)) { Hint(TEXT("灵力不足")); return; }
    SetActorLocationAndRotation(Goal,FRotator(0,Hero->GetControlRotation().Yaw,0));
    CallWait=.38f;
    AutoWait=.18f;
    Repath=.16f;
    Change(ELQPresence::Forming);
    ULQSoundBank::Emit(this,ELQCue::Summon,.83f);
    UE_LOG(LogTemp,Display,TEXT("LQ_GUARD summon %s at %s"),HeavySpirit()?TEXT("ZhenYue"):*SpiritId.ToString(),*Goal.ToString());
}

void ALQGuardian::Command()
{
    if (!Hero.IsValid() || Fusion>0 || Vitality()<=0 || OrderWait>0 || State==ELQPresence::Weapon) { return; }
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
    bSync=bManual=bPair=false;
    Victim=Enemy;
    bOrder=bOrdered;
    bAlternate=!bAlternate;
    RecoveryLeft=0;
    Windup=WindupTotal=State==ELQPresence::Weapon?.44f:bOrdered?.53f:.38f;
    if (HeavySpirit() && State!=ELQPresence::Weapon) { Windup=WindupTotal+=.14f; }
    AutoWait=AutoInterval*(HeavySpirit()?1.28f:1.f);
    ULQSoundBank::Emit(this,ELQCue::Polearm,bOrdered?.63f:.81f);
}

void ALQGuardian::Resolve()
{
    const bool bSingle=State==ELQPresence::Weapon;
    auto* Enemy=Victim.Get();
    Victim.Reset();
    RecoveryLeft=bManual && !bOrder?.21f:.39f;
    if (!Enemy || Enemy!=Target()) { return; }
    auto* Health=Enemy->FindComponentByClass<ULQCombatComponent>();
    if (!Health || !CanReach(Enemy,GetActorLocation()+FVector(0,0,110),bSingle?143:Reach)) { return; }
    if (bSingle && !CanReach(Enemy,Hero->GetActorLocation(),ChaseRadius+150)) { return; }
    float Power=bSingle?WeaponDamage:bOrder?OrderDamage:AutomaticDamage;
    if (bManual) { Power=bOrder?HammerDamage:ManualDamage+(ChainTime>0?14:0); }
    if (bSync) { Power=AutomaticDamage*1.28f; }
    if (bPair) { Power=PairDamage; }
    if (HeavySpirit() && !bSingle) { Power*=bOrder?1.15f:.92f; }
    if (Health->Receive(bSingle?static_cast<AActor*>(Hero.Get()):this,Power,bOrder))
    {
        Hero->Stats()->AddResonance(bPair?0:bManual?16:bSync?12:8);
        if (HeavySpirit() && !bSingle && (bOrder || bSync))
        {
            Ward=bPair?4.f:2.4f;
            if (auto* Foe=Cast<ALQRevenant>(Enemy)) { Foe->StaggerFor(.78f); }
            ULQSoundBank::Emit(this,ELQCue::BreakGround,.74f);
        }
        if (bManual) { ++ManualHits; ChainTime=HeavySpirit()?0.f:1.05f; }
        else if (bPair) { ++Paired; }
        else if (bSync) { ++FollowHits; }
        else if (bSingle) { ++Partial; }
        else if (bOrder) { ++Ordered; }
        else { ++Automatic; }
        UE_LOG(LogTemp,Display,TEXT("LQ_GUARD hit style=%s hp=%.0f"),
            bPair?TEXT("pair"):bSync?TEXT("sync"):bManual?TEXT("manual"):bSingle?TEXT("weapon"):bOrder?TEXT("order"):TEXT("automatic"),Health->Health());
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
    for(float* Timer:{&OrderWait,&AutoWait,&CallWait,&RecoveryLeft,&NoticeTime,&Exchange,&SwapWait,
                      &Ward,&AssistWait,&LinkWait,&PilotWait,&ChainTime})
    { *Timer=FMath::Max(0.f,*Timer-Delta); }
    if (SaveTime>0)
    {
        if (SaveTime<=Delta) { CleanupSlowdown(); }
        else { SaveTime-=Delta; }
    }
    if (Fusion>0) { FusionStep(Delta); return; }
    if (State==ELQPresence::Dormant)
    {
        Stats->RestoreSpirit(Recovery*Delta);
        if (Stats->Spirit()>=Stats->SpiritLimit() && OrderWait+CallWait+NoticeTime+Exchange+SwapWait+LinkWait+PilotWait<=0) { SetActorTickEnabled(false); }
        return;
    }
    float Movement=0;
    if (Summoned())
    {
        if (!Stats->UseSpirit(Upkeep*Delta))
        {
            Stats->UseSpirit(Stats->Spirit());
            Dismiss();
            Hint(TEXT("灵力耗尽    守护灵收回"));
            return;
        }
        if (State==ELQPresence::Forming && Elapsed>=Formation) { Change(ELQPresence::Manifest); }
        if (Driven()) { PilotStep(Delta,Movement); Assist(Delta); }
        else if (!Traverse(Delta,Movement))
        {
            if (State!=ELQPresence::Travelling)
            {
                Windup=RecoveryLeft=0;
                Victim.Reset();
                Change(ELQPresence::Travelling);
            }
            SetActorLocation(Hero->GetActorLocation()+FVector(0,0,138));
        }
        if (!Driven() && State==ELQPresence::Manifest && Windup<=0 && AutoWait<=0 && RecoveryLeft<=0)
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
