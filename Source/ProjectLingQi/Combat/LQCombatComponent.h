#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LQCombatComponent.generated.h"

USTRUCT(BlueprintType)
struct FLQStrike
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) FName Id;
    UPROPERTY(EditAnywhere) FName NextLight;
    UPROPERTY(EditAnywhere) FName NextHeavy;
    UPROPERTY(EditAnywhere) float Windup = .13f;
    UPROPERTY(EditAnywhere) float Active = .15f;
    UPROPERTY(EditAnywhere) float Recovery = .26f;
    UPROPERTY(EditAnywhere) float Buffer = .18f;
    UPROPERTY(EditAnywhere) float Chain = .38f;
    UPROPERTY(EditAnywhere) float Cancel = .43f;
    UPROPERTY(EditAnywhere) float Power = 1.f;
    UPROPERTY(EditAnywhere) float Cost = 0.f;
    UPROPERTY(EditAnywhere) float Arc = 75.f;
    float Duration() const { return Windup + Active + Recovery; }
};

struct FLQBladePose
{
    FVector Hand = FVector(14,31,-12);
    FVector Direction = FVector(.84,.28,-.46).GetSafeNormal();
    float Length = 108.f;
    float Weight = 0;
};

enum class ELQAttack : uint8 { None, Light, Heavy };
enum class ELQResponse : uint8 { None, Hit, Guard, Parry, Evade, Broken };

UCLASS(Config=Game, ClassGroup=(LingQi), meta=(BlueprintSpawnableComponent))
class PROJECTLINGQI_API ULQCombatComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    ULQCombatComponent();
    virtual void BeginPlay() override;
    void ResetState(float HealthLimit);
    bool Request(ELQAttack Input);
    void Advance(float Delta);
    float HeavyWindup() const;
    float AttackAge() const { return Age; }
    bool WindingUp() const { return IsAttacking() && Age < Moves[StrikeIndex].Windup; }
    bool IsAttacking() const { return StrikeIndex != INDEX_NONE; }
    FLQBladePose Pose() const;
    bool Receive(AActor* Source, float RawDamage, bool bBreaker=false);
    void EquipArmor(int32 Layers, float Strength);
    bool IsArmored() const { return Armor>0; }
    int32 ArmorLeft() const { return Armor; }
    bool CanLaunch() const { return bLift; }
    void Guard(bool bHold);
    bool IsGuarding() const { return bGuarding; }
    bool CanEvade() const;
    void Evade(float Duration);
    bool Sprint(float Delta);
    ELQResponse Response() const { return LastResponse; }
    float ResponseAge() const;
    void AddResonance(float Amount) { Charge=FMath::Clamp(Charge+Amount,0.f,MaxCharge); }
    float Resonance() const { return Charge; }
    float ResonanceLimit() const { return MaxCharge; }
    bool UseSpirit(float Amount)
    {
        if (Amount<0 || Amount>SpiritValue || HP<=0) { return false; }
        SpiritValue-=Amount;
        return true;
    }
    void RestoreSpirit(float Amount) { SpiritValue=FMath::Clamp(SpiritValue+Amount,0.f,MaxSpirit); }
    float Spirit() const { return SpiritValue; }
    float SpiritLimit() const { return MaxSpirit; }
    float Health() const { return HP; }
    float MaxHealth() const { return MaxHP; }
    float Energy() const { return Stamina; }
    float MaxEnergy() const { return StaminaLimit; }
    float SecondsSinceHit() const;
    float DamageTaken() const { return LastLoss; }
    int32 Hits() const { return HitsReceived; }
    int32 Swings() const { return SwingCount; }
    int32 Combo() const { return ChainDepth; }

private:
    UPROPERTY(Config) TArray<FLQStrike> Moves;
    UPROPERTY(Config) FName FirstLight;
    UPROPERTY(Config) FName FirstHeavy;
    UPROPERTY(Config) float BaseDamage = 24;
    UPROPERTY(Config) float HealthLimitDefault = 200;
    UPROPERTY(Config) float BladeLength = 108;
    UPROPERTY(Config) float SweepRadius = 11;
    UPROPERTY(Config) float StaminaLimit = 100;
    UPROPERTY(Config) float RegenDelay = .7f;
    UPROPERTY(Config) float RegenRate = 26;
    UPROPERTY(Config) float SprintPerSecond = 8;
    UPROPERTY(Config) float RollCost = 16;
    UPROPERTY(Config) float GuardCost = 18;
    UPROPERTY(Config) float GuardArc = 120;
    UPROPERTY(Config) float ParryTime = .17f;
    UPROPERTY(Config) float ParryCooldown = .48f;
    UPROPERTY(Config) float IFrameStart = .035f;
    UPROPERTY(Config) float IFrameEnd = .23f;
    UPROPERTY(Config) float ParryCharge = 8;
    UPROPERTY(Config) float EvadeCharge = 5;
    UPROPERTY(Config) float MaxCharge = 100;
    UPROPERTY(Config) float MaxSpirit = 100;
    UPROPERTY(Config) float ArmorDamageScale = .25f;
    UPROPERTY(Config) float ArmorBreakDuration = 3.5f;
    UPROPERTY(Config) float BreakPower = 2.5f;
    int32 Armor = 0, MaxArmor = 0;
    float DamageScale = 1, BrokenTime = 0;
    bool bLift = false;
    ELQResponse LastResponse = ELQResponse::None;
    float Charge = 0, SpiritValue = 0;
    bool bGuarding = false, bTired = false;
    double BlockStart = -10, NextParry = -10, InvulnerableFrom = -10, InvulnerableUntil = -10, LastEvent = -10;
    void Spend(float Amount);
    void StopAttack();

    float HP = 0, MaxHP = 0, Stamina = 0, Rest = 0, LastLoss = 0;
    double LastHit = -100;
    int32 StrikeIndex = INDEX_NONE, HitsReceived = 0, SwingCount = 0, ChainDepth = 0;
    float Age = 0;
    ELQAttack Queued = ELQAttack::None;
    TSet<TWeakObjectPtr<AActor>> Touched;
    bool Start(FName Move, int32 Depth);
    void Trace(const FLQStrike& Move, float From, float To);
    FLQBladePose Sample(const FLQStrike& Move, float Time) const;
};
