#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AI/CourtRoute.h"
#include "AI/LQEnemyStyle.h"
#include "LQRevenant.generated.h"

class UProceduralMeshComponent;
class UMaterialInterface;
class ALQHero;
class ULQCombatComponent;
class ULQTrainingAvatar;

UCLASS(Config=Game)
class PROJECTLINGQI_API ALQRevenant : public ACharacter
{
    GENERATED_BODY()
public:
    ALQRevenant();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    bool Reinforced() const { return Echo!=nullptr; }
    void Hunt(ALQHero* Player, ELQEnemyStyle Type);
    ELQEnemyStyle Style() const { return Kind; }
    const TCHAR* Title() const;
    ULQCombatComponent* Stats() const { return Combat; }
    float Warning() const;
    void StaggerFor(float Seconds) { Prepare=0; Stun=FMath::Max(Stun,Seconds); }
    bool Coiling() const { return CastLeft>0; }
    int Eruptions() const { return Strikes; }
private:
    void Think(float DeltaSeconds);
    void MakeSerpent();
    void MakeWarning();
    void TickWarlord(float Delta);
    UPROPERTY(Config) float TrialHP=475;
    UPROPERTY(Config) float TrialThreshold=.58f;
    UPROPERTY(Config) float ShockPower=32;
    UPROPERTY(Config) float ShockDelay=1.25f;
    UPROPERTY(Config) float ShockInterval=3.8f;
    UPROPERTY(Transient) TObjectPtr<class ALQGuardian> Echo;
    int Step=0;
    void ApplyStance();
    void TickSerpent(float Delta);
    UPROPERTY() TObjectPtr<UMaterialInterface> WardenSurface;
    UPROPERTY() TObjectPtr<UMaterialInterface> WarningSurface;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> Spirit;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> CircleMark;
    UPROPERTY(Config) float GeneralHealth=256;
    UPROPERTY(Config) float StrikePower=29;
    float CastLeft=0, CastDuration=1, StrikeWait=1.85f, RiseLeft=0, Sway=0;
    int Strikes=0;
    FVector Mark=FVector::ZeroVector;
    UPROPERTY(VisibleAnywhere) TObjectPtr<ULQCombatComponent> Combat;
    UPROPERTY(VisibleAnywhere) TObjectPtr<ULQTrainingAvatar> Avatar;
    TWeakObjectPtr<ALQHero> Prey;
    UPROPERTY(Config) float HealthLimit = 132;
    UPROPERTY(Config) float Speed = 360;
    UPROPERTY(Config) float SightRange = 2800;
    UPROPERTY(Config) float MeleeRange = 142;
    UPROPERTY(Config) float Windup = .55f;
    UPROPERTY(Config) float Recovery = 1.65f;
    UPROPERTY(Config) float Stagger = .36f;
    UPROPERTY(Config) float ArmoredHP = 160;
    UPROPERTY(Config) float ArmoredSpeed = 210;
    UPROPERTY(Config) int32 ArmorPlates = 2;
    UPROPERTY(Config) float ArmoredStrength = 1.5f;
    UPROPERTY(Config) float RangedHP = 96;
    UPROPERTY(Config) float RetreatSpeed = 165;
    UPROPERTY(Config) float RetreatDistance = 520;
    UPROPERTY(Config) float CastRange = 1250;
    UPROPERTY(Config) float CastTime = .95f;
    UPROPERTY(Config) float BoltSpeed = 1050;
    UPROPERTY(Config) float BoltPower = 40;
    UPROPERTY(Config) float LaunchSpeed = 340;
    FVector Aim = FVector::ForwardVector;
    ELQEnemyStyle Kind = ELQEnemyStyle::Blade;
    float Repath = 0, Ready = 0, Prepare = 0, Stun = 0;
    bool bTracking = false;
    int32 LastHits = 0;
    FVector Waypoint = FVector::ZeroVector;
    LingQi::FCourtRoute Route{40};
};
