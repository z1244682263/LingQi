#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "LQGuardian.generated.h"

class ALQHero;
class ULQCombatComponent;
class UMaterialInterface;
class UPointLightComponent;
class UProceduralMeshComponent;

enum class ELQPresence : uint8 { Dormant, Forming, Manifest, Travelling, Weapon };

// Independent companion. It queries scenery for clearance but never blocks pawn or camera sweeps.
UCLASS(Config=Game)
class PROJECTLINGQI_API ALQGuardian : public APawn
{
    GENERATED_BODY()
public:
    ALQGuardian();
    void Bind(ALQHero* InHero);
    void Toggle();
    void Command();
    void Dismiss(bool bReset=false);
    virtual void Tick(float Delta) override;
    virtual void CalcCamera(float Delta,FMinimalViewInfo& View) override;
    ELQPresence Presence() const { return State; }
    bool Summoned() const;
    float CameraMix() const;
    float CommandDelay() const { return OrderWait; }
    FString Prompt() const;
    bool Fits(FVector Estimate,FVector& Ground) const;
    ALQHero* Partner() const;
    bool Driven() const { return IsPlayerControlled(); }
    void ReturnControl();
    void Choose(int Slot);
    void ToggleControl();
    void Pilot(FVector2D Axes,bool Run,bool Guard,bool Light,bool Heavy);
    void JointStrike();
    void Fuse();
    void OnPlayerHit(AActor* Other);
    float Intercept(float Incoming);
    bool SavePartner(AActor* Source);
    bool HeavySpirit() const { return Selected==1; }
    const TCHAR* Nameplate() const { return HeavySpirit()?TEXT("镇岳"):TEXT("玄戟"); }
    float Vitality() const { return Lives[Selected]; }
    float VitalityLimit() const { return HeavySpirit()?MountainHP:BladeHP; }
    float FusionLeft() const { return Fusion; }
    float WardLeft() const { return Ward; }
    bool Saved() const { return bRescued; }
    int PilotHits() const { return ManualHits; }
    int PairedHits() const { return Paired; }
    int SyncHits() const { return FollowHits; }
    int Bond() const;
    void ShowEcho(FVector Location,FRotator Rotation,float Delta,float Remaining,float Duration);
    float Outgoing() const { return Fusion>0?(HeavySpirit()?1.4f:1.85f):1.f; }
    int PassiveHits() const { return Automatic; }
    int FullHits() const { return Ordered; }
    int WeaponHits() const { return Partial; }
private:
    UPROPERTY(Config) float BladeHP=250;
    UPROPERTY(Config) float MountainHP=360;
    UPROPERTY(Config) float MountainHeight=750;
    UPROPERTY(Config) int32 BladeBond=5;
    UPROPERTY(Config) int32 MountainBond=5;
    UPROPERTY(Config) float PairCost=40;
    UPROPERTY(Config) float FusionSeconds=20;
    UPROPERTY(Config) float RescueCost=30;
    UPROPERTY(Config) float ManualDamage=34;
    UPROPERTY(Config) float HammerDamage=65;
    UPROPERTY(Config) float PairDamage=89;
    UPROPERTY(Config) float PilotSpeed=435;
    UPROPERTY(Config) float Handover=.52f;
    float Lives[2]={};
    int Selected=0, ManualHits=0, Paired=0, FollowHits=0;
    bool bRescued=false,bRunning=false,bBrace=false,bManual=false,bPair=false,bSync=false;
    float BaseHeight=650, Exchange=0, SwapWait=0, Ward=0, Fusion=0, SaveTime=0, AssistWait=0;
    float LinkWait=0, ChainTime=0, PilotWait=0;
    FVector2D Orders=FVector2D::ZeroVector;
    UPROPERTY(Transient) TObjectPtr<class USpringArmComponent> SpiritArm;
    UPROPERTY(Transient) TObjectPtr<class UCameraComponent> SpiritCamera;
    UPROPERTY(Transient) TObjectPtr<class UMaterialInstanceDynamic> Embers;
    float PriorDilation=1;
    void PilotStep(float Delta,float& Movement);
    void Assist(float Delta);
    void SetProfile();
    void CleanupSlowdown();
    void FusionStep(float Delta);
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
