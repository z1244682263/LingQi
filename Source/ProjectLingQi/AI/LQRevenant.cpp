#include "AI/LQRevenant.h"
#include "AI/LQSpiritBolt.h"
#include "Core/LQGameMode.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

#include "Characters/LQHero.h"
#include "Characters/LQTrainingAvatar.h"
#include "Combat/LQCombatComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"

ALQRevenant::ALQRevenant()
{
    PrimaryActorTick.bCanEverTick=true;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Skin(TEXT("/Game/LingQi/Materials/M_Warden.M_Warden"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ground(TEXT("/Game/LingQi/Materials/M_OldStreet.M_OldStreet"));
    WardenSurface=Skin.Object;
    WarningSurface=Ground.Object;
    GetCapsuleComponent()->InitCapsuleSize(36,90);
    GetCharacterMovement()->bRunPhysicsWithNoController=true;
    GetCharacterMovement()->MaxStepHeight=LingQi::StepHeight;
    GetCharacterMovement()->BrakingDecelerationWalking=2900;
    Combat=CreateDefaultSubobject<ULQCombatComponent>(TEXT("Combat"));
    Avatar=CreateDefaultSubobject<ULQTrainingAvatar>(TEXT("Avatar"));
    Avatar->SetupAttachment(GetRootComponent());
}

void ALQRevenant::BeginPlay()
{
    Super::BeginPlay();
    if (Kind==ELQEnemyStyle::Armored)
    {
        Speed=ArmoredSpeed;
        HealthLimit=ArmoredHP;
        Combat->EquipArmor(ArmorPlates,ArmoredStrength);
    }
    if (Kind==ELQEnemyStyle::Ranged)
    {
        HealthLimit=RangedHP;
        Speed=RetreatSpeed;
        Windup=CastTime;
    }
    if (Kind==ELQEnemyStyle::Serpent)
    {
        SetActorScale3D(FVector(1.44));
        Speed=250;
        MeleeRange=181;
        HealthLimit=GeneralHealth;
        Stagger=.2f;
        Combat->EquipArmor(1,.8f);
        MakeSerpent();
    }
    if (Kind==ELQEnemyStyle::Warlord)
    {
        SetActorScale3D(FVector(1.24));
        Speed=415;
        MeleeRange=149;
        HealthLimit=TrialHP;
        Stagger=.21f;
        Combat->EquipArmor(2,.72f);
        ApplyStance();
        MakeWarning();
    }
    GetCharacterMovement()->MaxWalkSpeed=Speed;
    Combat->ResetState(HealthLimit);
    Avatar->Assemble(Combat->Pose().Length,true,Kind);
}

void ALQRevenant::Hunt(ALQHero* Player, ELQEnemyStyle Type)
{
    Prey=Player;
    Kind=Type;
}

const TCHAR* ALQRevenant::Title() const
{
    if (Kind==ELQEnemyStyle::Ranged) { return TEXT("引魂术士"); }
    if (Kind==ELQEnemyStyle::Armored) { return TEXT("铁甲卫"); }
    if (Kind==ELQEnemyStyle::Warlord) { return TEXT("葬魂将军 · 阎烈"); }
    if (Kind==ELQEnemyStyle::Serpent) { return TEXT("缚虺将军"); }
    return TEXT("执刃亡灵");
}

float ALQRevenant::Warning() const
{
    if (Coiling()) { return 1-CastLeft/CastDuration; }
    if (Prepare>0) { return (Windup-Prepare)/(Windup+((Kind==ELQEnemyStyle::Ranged || (Kind==ELQEnemyStyle::Warlord && Step<2))?0.f:Combat->HeavyWindup())); }
    if (Combat->WindingUp()) { return (Windup+Combat->AttackAge())/(Windup+Combat->HeavyWindup()); }
    return -1;
}

void ALQRevenant::Think(float DeltaSeconds)
{
    if (!Prey.IsValid() || Prey->Stats()->Health()<=0 || Combat->Health()<=0) { return; }
    UCharacterMovementComponent* Motion=GetCharacterMovement();
    if (Combat->Hits()!=LastHits)
    {
        LastHits=Combat->Hits();
        if (!Combat->IsArmored())
        {
            Stun=FMath::Max(Stun,Stagger);
            Prepare=0;
            Motion->StopMovementImmediately();
            if (Combat->CanLaunch())
            {
                const FVector Away=(GetActorLocation()-Prey->GetActorLocation()).GetSafeNormal2D();
                LaunchCharacter(Away*LaunchSpeed*.62+FVector(0,0,LaunchSpeed),true,true);
            }
        }
    }
    Stun=FMath::Max(0.f,Stun-DeltaSeconds);
    Ready=FMath::Max(0.f,Ready-DeltaSeconds);
    if (Stun>0 || Combat->IsAttacking() || Motion->IsFalling()) { return; }
    const FVector Here=GetActorLocation(), Goal=Prey->GetActorLocation();
    const FVector Toward=Goal-Here;
    const double Range=Toward.Size2D();
    if (Prepare>0)
    {
        Prepare-=DeltaSeconds;
        if (Prepare<=0 && Kind==ELQEnemyStyle::Ranged)
        {
            FActorSpawnParameters Params;
            Params.Owner=this;
            const FVector Origin=Here+FVector(0,0,25);
            if (auto* Bolt=GetWorld()->SpawnActor<ALQSpiritBolt>(ALQSpiritBolt::StaticClass(),Origin,Aim.Rotation(),Params))
            { Bolt->Fire(Aim,BoltSpeed,BoltPower); }
            Ready=Recovery;
        }
        else if (Prepare<=0 && Kind==ELQEnemyStyle::Warlord)
        {
            if (Combat->Request(Step<2?ELQAttack::Light:ELQAttack::Heavy))
            {
                Ready=Recovery;
                Step=(Step+1)%3;
                ApplyStance();
            }
        }
        else if (Prepare<=0 && Combat->Request(ELQAttack::Heavy)) { Ready=Recovery; }
        return;
    }
    FCollisionQueryParams Sight(SCENE_QUERY_STAT(LingQiHunt),false,this);
    Sight.AddIgnoredActor(Prey.Get());
    const bool bSeen=Range<SightRange && !GetWorld()->LineTraceTestByChannel(Here,Goal,ECC_Visibility,Sight);
    if (!bTracking)
    {
        if (!bSeen || FVector::DotProduct(Toward.GetSafeNormal2D(),GetActorForwardVector())<0) { return; }
        bTracking=true;
        UE_LOG(LogTemp,Display,TEXT("LQ_AI target acquired range=%.1f"),Range);
    }
    if (Kind==ELQEnemyStyle::Ranged && bSeen && Range<=CastRange)
    {
        SetActorRotation(FRotator(0,Toward.Rotation().Yaw,0));
        if (Ready<=0)
        {
            Motion->StopMovementImmediately();
            Aim=(Toward-FVector(0,0,25)).GetSafeNormal();
            Prepare=Windup;
        }
        else if (Range<RetreatDistance) { AddMovementInput(-Toward.GetSafeNormal2D(),1.f,true); }
        return;
    }
    if (Kind!=ELQEnemyStyle::Ranged && bSeen && Range<=MeleeRange && FMath::Abs(Toward.Z)<105)
    {
        Motion->StopMovementImmediately();
        SetActorRotation(FRotator(0,Toward.Rotation().Yaw,0));
        if (Ready<=0) { Prepare=Windup; }
        return;
    }
    Repath-=DeltaSeconds;
    if (Repath<=0 || FVector::Dist2D(Here,Waypoint)<18)
    {
        const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
        if (Mode && Mode->InStreet()) { Waypoint=Goal; }
        else
        {
            const auto Next=Route.Next({Here.X,Here.Y},{Goal.X,Goal.Y});
            Waypoint=FVector(Next.X,Next.Y,Here.Z);
        }
        Repath=.18f;
    }
    const FVector Dir=(Waypoint-Here).GetSafeNormal2D();
    SetActorRotation(Dir.Rotation());
    AddMovementInput(Dir,1.f,true);
}

void ALQRevenant::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Kind==ELQEnemyStyle::Warlord) { TickWarlord(DeltaSeconds); }
    if (Spirit) { TickSerpent(DeltaSeconds); }
    Think(DeltaSeconds);
    Combat->Advance(DeltaSeconds);
    auto Pose=Combat->Pose();
    if (Prepare>0)
    {
        Pose.Hand=FVector(18,51,35);
        Pose.Direction=FVector(.03,.84,.54).GetSafeNormal();
    }
    Avatar->Pose(DeltaSeconds,GetVelocity().Size2D(),GetCharacterMovement()->IsFalling(),0,Pose);
    if (Combat->Health()<=0)
    {
        const float Fall=FMath::Clamp(Combat->SecondsSinceHit()*2.6f,0.f,1.f);
        Avatar->SetRelativeLocationAndRotation(FVector(0,0,-63*Fall),FRotator(87*Fall,0,0));
    }
    else if (Stun>0) { Avatar->SetRelativeRotation(FRotator(20*FMath::Min(1.f,Stun/Stagger),0,0)); }
}
