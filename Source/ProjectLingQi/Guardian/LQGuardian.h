#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LQGuardian.generated.h"

class ALQHero;
class ULQCombatComponent;
class UMaterialInterface;
class UPointLightComponent;
class UProceduralMeshComponent;

enum class ELQPresence : uint8 { Dormant, Forming, Manifest, Travelling, Weapon };

// Independent companion. It queries scenery for clearance but never blocks pawn or camera sweeps.
UCLASS(Config=Game)
class PROJECTLINGQI_API ALQGuardian : public AActor
{
    GENERATED_BODY()
public:
    ALQGuardian();
    void Bind(ALQHero* InHero);
    void Toggle();
    void Command();
    void Dismiss(bool bReset=false);
    virtual void Tick(float Delta) override;
    ELQPresence Presence() const { return State; }
    bool Summoned() const;
    float CameraMix() const;
    float CommandDelay() const { return OrderWait; }
    FString Prompt() const;
    bool Fits(FVector Estimate,FVector& Ground) const;
    int PassiveHits() const { return Automatic; }
    int FullHits() const { return Ordered; }
    int WeaponHits() const { return Partial; }
private:
    UPROPERTY(Config) FName SpiritId=TEXT("XuanJi");
    UPROPERTY(Config) float Height=650;
    UPROPERTY(Config) float Clearance=174;
    UPROPERTY(Config) float CallCost=18;
    UPROPERTY(Config) float Upkeep=4.5f;
    UPROPERTY(Config) float Recovery=9;
    UPROPERTY(Config) float OrderCost=16;
    UPROPERTY(Config) float WeaponCost=22;
    UPROPERTY(Config) float OrderCooldown=3.2f;
    UPROPERTY(Config) float Formation=1.5f;
    UPROPERTY(Config) float Reach=490;
    UPROPERTY(Config) float ChaseRadius=970;
    UPROPERTY(Config) float AutomaticDamage=22;
    UPROPERTY(Config) float OrderDamage=58;
    UPROPERTY(Config) float WeaponDamage=38;
    UPROPERTY(Config) float AutoInterval=2.15f;
    UPROPERTY(Config) float FollowSpeed=840;
    UPROPERTY() TObjectPtr<UMaterialInterface> Finish;
    UPROPERTY() TObjectPtr<UMaterialInterface> Fire;
    UPROPERTY(Transient) TArray<TObjectPtr<USceneComponent>> Rig;
    UPROPERTY(Transient) TObjectPtr<UPointLightComponent> Glow;
    UPROPERTY(Transient) TObjectPtr<USceneComponent> Body;
    UPROPERTY(Transient) TObjectPtr<USceneComponent> Glyph;
    UPROPERTY(Transient) TObjectPtr<USceneComponent> Sparks;
    UPROPERTY(Transient) TObjectPtr<USceneComponent> Apparition;
    TWeakObjectPtr<ALQHero> Hero;
    TWeakObjectPtr<AActor> Victim;
    ELQPresence State=ELQPresence::Dormant;
    float Elapsed=0, Repath=0, AutoWait=0, OrderWait=0, CallWait=0;
    float Windup=0, WindupTotal=0, RecoveryLeft=0, Time=0, NoticeTime=0;
    int Automatic=0, Ordered=0, Partial=0;
    bool bOrder=false, bAlternate=false;
    FVector Goal=FVector::ZeroVector, LastMark=FVector::ZeroVector;
    FString Notice;

    void MakeVisual();
    void Animate(float Delta, float Movement);
    void Change(ELQPresence Next);
    void Hint(const TCHAR* Message);
    AActor* Target() const;
    bool CanReach(AActor* Other,FVector From,float Limit) const;
    bool FindPlace(FVector& Out) const;
    bool Traverse(float Delta,float& Movement);
    bool WeaponSpace(AActor* Enemy,FVector& Floor) const;
    void Swing(AActor* Enemy,bool bOrdered);
    void Resolve();
};
