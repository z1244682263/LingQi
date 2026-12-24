#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Tests/TraversalSmoke.h"
#include "Tests/CombatSmoke.h"
#include "Tests/DuelSmoke.h"
#include "Tests/LevelSmoke.h"
#include "Tests/GuardianSmoke.h"
#include "Tests/BondSmoke.h"
#include "Tests/TrialSmoke.h"
#include "Tests/MenuSmoke.h"
#include "LQPlayerController.generated.h"

enum class ELQPanel : uint8 { Closed,Title,Pause,Settings,Spirits };
class UInputMappingContext;
struct FInputActionValue;

UCLASS(Config=Input)
class PROJECTLINGQI_API ALQPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    class ALQHero* MainHero() const;
    virtual bool InputKey(const FInputKeyEventArgs& Params) override;
    ELQPanel Page() const { return Panel; }
    int Selection() const { return Choice; }
    const FString& Note() const { return PanelNote; }
    TArray<FString> PanelRows() const;
    bool Swapped() const { return bSwapActions; }
    bool HandOver(APawn* Next,float Duration);
protected:
    virtual void SetupInputComponent() override;
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
#if !UE_BUILD_SHIPPING
    virtual void ProcessPlayerInput(const float DeltaTime, const bool bGamePaused) override;
#endif
    virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UInputMappingContext> OnFoot;

    UPROPERTY(Config)
    FName ForwardKey = TEXT("W");
    UPROPERTY(Config)
    FName BackKey = TEXT("S");
    UPROPERTY(Config)
    FName LeftKey = TEXT("A");
    UPROPERTY(Config)
    FName RightKey = TEXT("D");
    UPROPERTY(Config)
    FName RunKey = TEXT("LeftShift");
    UPROPERTY(Config)
    FName JumpKey = TEXT("C");
    UPROPERTY(Config)
    FName DodgeKey = TEXT("SpaceBar");
    UPROPERTY(Config)
    FName LightKey = TEXT("LeftMouseButton");
    UPROPERTY(Config)
    FName HeavyKey = TEXT("RightMouseButton");
    UPROPERTY(Config) FName GuardKey = TEXT("LeftControl");
    UPROPERTY(Config) FName LockKey = TEXT("MiddleMouseButton");
    UPROPERTY(Config) FName NextKey = TEXT("MouseScrollDown");
    UPROPERTY(Config) FName PreviousKey = TEXT("MouseScrollUp");
    UPROPERTY(Config) FName ControlKey = TEXT("Z");
    UPROPERTY(Config) FName FirstKey = TEXT("One");
    UPROPERTY(Config) FName SecondKey = TEXT("Two");
    UPROPERTY(Config) FName PairKey = TEXT("R");
    UPROPERTY(Config) FName FusionKey = TEXT("X");
    UPROPERTY(Config) FName SummonKey = TEXT("Q");
    UPROPERTY(Config) FName OrderKey = TEXT("E");
    UPROPERTY(Config) FName InteractKey = TEXT("F");
    UPROPERTY(Config) FName DuelKey = TEXT("T");
    UPROPERTY(Config) FName RangedKey = TEXT("Y");
    UPROPERTY(Config) FName ArmoredKey = TEXT("U");
    UPROPERTY(Config) float LockRange = 1500.f;
    UPROPERTY(Config)
    float LookSensitivity = .15f;

    ELQPanel Panel=ELQPanel::Closed,PreviousPanel=ELQPanel::Title;
    int Choice=0;
    bool bTitlePending=false,bInvertPitch=false,bSwapActions=false;
    FString PanelNote;
    void OpenPanel(ELQPanel Page);
    void InitMenu();
    void ApplyPreferences(bool Graphics);
    void ActOnPanel(int Direction);
    void ClickRow(int Count);
    FLQTraversalSmoke Smoke;
    FLQCombatSmoke CombatSmoke;
    FLQDuelSmoke DuelSmoke;
    FLQLevelSmoke LevelSmoke;
    FLQGuardianSmoke GuardianSmoke;
    FLQBondSmoke BondSmoke;
    FLQTrialSmoke TrialSmoke;
    FLQMenuSmoke MenuSmoke;
    FVector2D Axes = FVector2D::ZeroVector;
    bool bRunHeld = false;
    bool bJumpEdge = false;
    bool bDodgeEdge = false;
    bool bLightEdge = false, bHeavyEdge = false;
    bool bGuardHeld = false, bToggle = false, bInteract = false;
    bool bSwitch=false,bPair=false,bFuse=false;
    int32 Slot=-1;
    void OnSwitch() { bSwitch=true; }
    void OnFirst() { Slot=0; }
    void OnSecond() { Slot=1; }
    void OnPair() { bPair=true; }
    void OnFuse() { bFuse=true; }
    bool bSummon = false, bOrder = false;
    bool bDuel = false, bRanged = false, bArmored = false;
    int32 Cycle = 0;
    void UpdateAim(class ALQHero& Hero, float Delta);

    void OnMove(const FInputActionValue& Input);
    void OnLook(const FInputActionValue& Input);
    void OnRun() { bRunHeld = true; }
    void OnJumpPressed() { if (bSwapActions) { bDodgeEdge=true; } else { bJumpEdge=true; } }
    void OnDodgePressed() { if (bSwapActions) { bJumpEdge=true; } else { bDodgeEdge=true; } }
    void OnLight() { bLightEdge = true; }
    void OnHeavy() { bHeavyEdge = true; }
    void OnGuard() { bGuardHeld = true; }
    void OnLock() { bToggle = true; }
    void OnNext() { Cycle = 1; }
    void OnPrevious() { Cycle = -1; }
    void OnInteract() { bInteract = true; }
    void OnSummon() { bSummon=true; }
    void OnOrder() { bOrder=true; }
    void OnDuel() { bDuel = true; }
    void OnRanged() { bRanged = true; }
    void OnArmored() { bArmored = true; }
};
