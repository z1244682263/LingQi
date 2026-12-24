#include "Combat/LQCombatComponent.h"
#include "Audio/LQSoundBank.h"

#include "CollisionQueryParams.h"
#include "Characters/LQHero.h"
#include "Guardian/LQGuardian.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

ULQCombatComponent::ULQCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void ULQCombatComponent::BeginPlay()
{
    Super::BeginPlay();
    ResetState(HealthLimitDefault);
}

void ULQCombatComponent::ResetState(float HealthLimit)
{
    MaxHP = HP = FMath::Max(1.f, HealthLimit);
    Stamina = StaminaLimit;
    StopAttack();
    LastResponse = ELQResponse::None;
    Charge = 0;
    SpiritValue = MaxSpirit;
    Armor=MaxArmor;
    BrokenTime=0;
    bLift=false;
    bGuarding = bTired = false;
    BlockStart = NextParry = InvulnerableFrom = InvulnerableUntil = LastEvent = -10;
    Age = Rest = LastLoss = 0;
    LastHit = -100;
    ChainDepth = SwingCount = HitsReceived = 0;
}

void ULQCombatComponent::StopAttack()
{
    StrikeIndex = INDEX_NONE;
    ChainDepth = 0;
    Queued = ELQAttack::None;
    Touched.Reset();
}

void ULQCombatComponent::Spend(float Amount)
{
    if (Amount <= 0) { return; }
    Stamina = FMath::Max(0.f,Stamina-Amount);
    Rest = RegenDelay;
}

bool ULQCombatComponent::Sprint(float Delta)
{
    if (bTired && Stamina < .2f*StaminaLimit) { return false; }
    const float Cost = SprintPerSecond*Delta;
    bTired = Stamina < Cost;
    if (!bTired) { Spend(Cost); }
    return !bTired;
}

void ULQCombatComponent::Guard(bool bHold)
{
    bHold = bHold && !IsAttacking() && HP > 0;
    if (bHold && !bGuarding)
    {
        const double Now = GetWorld()->GetTimeSeconds();
        BlockStart = -10;
        if (Now >= NextParry)
        {
            BlockStart = Now;
            NextParry = Now + ParryCooldown;
        }
    }
    bGuarding = bHold;
}

bool ULQCombatComponent::CanEvade() const
{
    return HP > 0 && Stamina >= RollCost && (!IsAttacking() || Age >= Moves[StrikeIndex].Cancel);
}

void ULQCombatComponent::Evade(float Duration)
{
    StopAttack();
    Guard(false);
    Spend(RollCost);
    const double Now = GetWorld()->GetTimeSeconds();
    InvulnerableFrom = Now + IFrameStart;
    InvulnerableUntil = Now + FMath::Min(Duration,IFrameEnd);
}

float ULQCombatComponent::ResponseAge() const
{
    return GetWorld()->GetTimeSeconds() - LastEvent;
}

float ULQCombatComponent::SecondsSinceHit() const
{
    return GetWorld()->GetTimeSeconds() - LastHit;
}

void ULQCombatComponent::EquipArmor(int32 Layers,float Strength)
{
    MaxArmor=Armor=FMath::Max(0,Layers);
    DamageScale=Strength;
}

bool ULQCombatComponent::Receive(AActor* Source, float RawDamage,bool bBreaker)
{
    if (!IsValid(Source) || Source == GetOwner() || HP <= 0 || RawDamage <= 0) { return false; }
    LastEvent = GetWorld()->GetTimeSeconds();
    if (LastEvent >= InvulnerableFrom && LastEvent < InvulnerableUntil)
    {
        LastResponse = ELQResponse::Evade;
        Charge = FMath::Min(MaxCharge,Charge+EvadeCharge);
        return false;
    }
    ULQSoundBank::Emit(GetOwner(),ELQCue::Impact,bBreaker?.7f:1.03f);
    const FVector Toward = (Source->GetActorLocation()-GetOwner()->GetActorLocation()).GetSafeNormal2D();
    LastResponse = ELQResponse::Hit;
    if (bGuarding && FVector::DotProduct(Toward,GetOwner()->GetActorForwardVector()) >=
        FMath::Cos(FMath::DegreesToRadians(GuardArc*.5f)))
    {
        if (LastEvent-BlockStart < ParryTime)
        {
            LastResponse = ELQResponse::Parry;
            BlockStart = -10;
            Charge = FMath::Min(MaxCharge,Charge+ParryCharge);
            return false;
        }
        if (Stamina >= GuardCost)
        {
            Spend(GuardCost);
            LastResponse = ELQResponse::Guard;
            return false;
        }
        Spend(Stamina);
        LastResponse = ELQResponse::Broken;
        Guard(false);
    }
    if (auto* Hero=Cast<ALQHero>(GetOwner()); Hero && Hero->Ally())
    {
        auto* Ally=Hero->Ally();
        RawDamage=Ally->Intercept(RawDamage);
        if (RawDamage>=HP && Ally->SavePartner(Source))
        {
            StopAttack();
            HP=MaxHP*.35f;
            InvulnerableFrom=LastEvent;
            InvulnerableUntil=LastEvent+1.8;
            return false;
        }
        if (RawDamage<=0) { LastResponse=ELQResponse::Guard; return false; }
    }
    const bool bProtected=Armor>0 && FVector::DotProduct(Toward,GetOwner()->GetActorForwardVector())>0;
    bLift=bBreaker && MaxArmor==0;
    if (bProtected)
    {
        RawDamage*=ArmorDamageScale;
        if (bBreaker && --Armor==0)
        {
            BrokenTime=ArmorBreakDuration;
            LastResponse=ELQResponse::Broken;
        }
    }
    if (!bProtected || Armor==0 || HP<=RawDamage) { StopAttack(); }
    LastLoss = FMath::Min(HP, RawDamage);
    HP -= LastLoss;
    LastHit = GetWorld()->GetTimeSeconds();
    ++HitsReceived;
    UE_LOG(LogTemp, Display, TEXT("LQ_HIT target=%s loss=%.1f hp=%.1f hits=%d"),
        *GetOwner()->GetName(), LastLoss, HP, HitsReceived);
    return true;
}

bool ULQCombatComponent::Start(FName Move, int32 Depth)
{
    const int32 Index = Moves.IndexOfByPredicate([Move](const FLQStrike& Item){ return Item.Id == Move; });
    if (Move.IsNone() || Index == INDEX_NONE || HP <= 0) { return false; }
    const FLQStrike& Item = Moves[Index];
    if (Item.Windup <= 0 || Item.Active <= 0 || Item.Recovery <= 0 ||
        Item.Cost < 0 || Item.Cost > Stamina) { return false; }
    Spend(Item.Cost);
    Guard(false);
    StrikeIndex = Index;
    Age = 0;
    ChainDepth = Depth;
    ++SwingCount;
    ULQSoundBank::Emit(GetOwner(),ELQCue::Swing,Item.Power>=BreakPower?.69f:1.05f);
    Queued = ELQAttack::None;
    Touched.Reset();
    return true;
}

float ULQCombatComponent::HeavyWindup() const
{
    for (const auto& Move : Moves) { if (Move.Id==FirstHeavy) { return Move.Windup; } }
    return 0;
}

bool ULQCombatComponent::Request(ELQAttack Input)
{
    if (Input == ELQAttack::None) { return false; }
    if (!IsAttacking()) { return Start(Input == ELQAttack::Light ? FirstLight : FirstHeavy, 1); }
    const FLQStrike& Move = Moves[StrikeIndex];
    if (Age < Move.Buffer || Age > Move.Duration() || Queued != ELQAttack::None) { return false; }
    if ((Input == ELQAttack::Light ? Move.NextLight : Move.NextHeavy).IsNone()) { return false; }
    Queued = Input;
    return true;
}

void ULQCombatComponent::Advance(float Delta)
{
    if (BrokenTime>0)
    {
        BrokenTime-=Delta;
        if (BrokenTime<=0) { Armor=MaxArmor; }
    }
    Rest = FMath::Max(0.f, Rest - Delta);
    if (Rest <= 0 && !bGuarding) { Stamina = FMath::Min(StaminaLimit, Stamina + RegenRate * Delta); }
    if (!IsAttacking()) { return; }
    const FLQStrike& Move = Moves[StrikeIndex];
    const float Previous = Age;
    Age += Delta;
    const float StartTime = FMath::Max(Previous, Move.Windup);
    const float EndTime = FMath::Min(Age, Move.Windup+Move.Active);
    if (EndTime > StartTime) { Trace(Move, StartTime, EndTime); }
    if (Queued != ELQAttack::None && Age >= FMath::Max(Move.Chain, Move.Windup + Move.Active))
    {
        const FName Next = Queued == ELQAttack::Light ? Move.NextLight : Move.NextHeavy;
        Queued = ELQAttack::None;
        if (Start(Next, ChainDepth+1)) { return; }
    }
    if (Age >= Move.Duration()) { StopAttack(); }
}

FLQBladePose ULQCombatComponent::Pose() const
{
    if (IsAttacking()) { return Sample(Moves[StrikeIndex], Age); }
    FLQBladePose RestPose;
    if (bGuarding)
    {
        RestPose.Hand = FVector(40,25,6);
        RestPose.Direction = FVector(.1,-.77,.63).GetSafeNormal();
    }
    RestPose.Length = BladeLength;
    return RestPose;
}

FLQBladePose ULQCombatComponent::Sample(const FLQStrike& Move, float Time) const
{
    FLQBladePose Blade;
    Blade.Length = BladeLength;
    const float T = FMath::Clamp((Time - Move.Windup) / Move.Active, 0.f, 1.f);
    const float Yaw = Move.Arc * (1.f - 2.f*T);
    const FVector Axis = FRotator(12.f-24.f*T,Yaw,0).Vector();
    const float Blend = FMath::Min(Time/Move.Windup,(Move.Duration()-Time)/Move.Recovery);
    Blade.Weight = FMath::SmoothStep(0.f,1.f,Blend);
    const FVector Grip = FVector(2,18,19) + Axis * 45;
    Blade.Hand = FMath::Lerp(Blade.Hand, Grip, Blade.Weight);
    Blade.Direction = FMath::Lerp(Blade.Direction, Axis, Blade.Weight).GetSafeNormal();
    return Blade;
}

void ULQCombatComponent::Trace(const FLQStrike& Move, float From, float To)
{
    // 对挥过的扇面细分。低帧率下即使整段有效窗在一帧内也会扫过完整轨迹。
    AActor* Owner = GetOwner();
    const FTransform Body = Owner->GetActorTransform();
    const float Radius = FMath::Max(3.f, SweepRadius);
    const float Distance = (BladeLength+45) * FMath::DegreesToRadians(2*FMath::Abs(Move.Arc)+24) * (To-From)/Move.Active;
    const int32 Steps = FMath::Clamp(FMath::CeilToInt(Distance / (Radius*1.5f)),1,128);
    FCollisionQueryParams Query(SCENE_QUERY_STAT(LingQiSlash),false,Owner);
    const FCollisionObjectQueryParams Pawns(ECC_Pawn);
    TArray<FHitResult> Contacts;
    for (int32 N=0; N<=Steps; ++N)
    {
        const FLQBladePose Blade = Sample(Move, FMath::Lerp(From,To,float(N)/Steps));
        const FVector Base = Body.TransformPosition(Blade.Hand);
        const FVector Tip = Body.TransformPosition(Blade.Hand + Blade.Direction * Blade.Length);
        Contacts.Reset();
        GetWorld()->SweepMultiByObjectType(Contacts,Base,Tip,FQuat::Identity,Pawns,FCollisionShape::MakeSphere(Radius),Query);
        for (const FHitResult& Hit : Contacts)
        {
            AActor* Target = Hit.GetActor();
            if (!IsValid(Target) || Touched.Contains(Target)) { continue; }
            auto* Victim = Target->FindComponentByClass<ULQCombatComponent>();
            if (!Victim) { continue; }
            FCollisionQueryParams Sight = Query;
            Sight.AddIgnoredActor(Target);
            if (GetWorld()->LineTraceTestByChannel(Owner->GetActorLocation(),Hit.ImpactPoint,ECC_Visibility,Sight)) { continue; }
            Touched.Add(Target);
            auto* Hero=Cast<ALQHero>(Owner);
            auto* Link=Hero?Hero->Ally():nullptr;
            const float Power=BaseDamage*Move.Power*DamageScale*(Link?Link->Outgoing():1.f);
            if (Victim->Receive(Owner,Power,Move.Power>=BreakPower) && Link)
            { Link->OnPlayerHit(Target); }
        }
    }
}
