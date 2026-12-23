#include "Core/LQPlayerController.h"

#include "Characters/LQHero.h"
#include "Camera/PlayerCameraManager.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void ALQPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    auto* Input = Cast<UEnhancedInputComponent>(InputComponent);
    if (!ensureMsgf(Input, TEXT("Check DefaultInput.ini: EnhancedInputComponent required"))) { return; }
    OnFoot = NewObject<UInputMappingContext>(this);

    auto Action = [this](EInputActionValueType Type)
    {
        auto* Item = NewObject<UInputAction>(OnFoot.Get());
        Item->ValueType = Type;
        return Item;
    };
    auto* Move = Action(EInputActionValueType::Axis2D);
    Move->AccumulationBehavior = EInputActionAccumulationBehavior::Cumulative;
    auto MapAxis = [this, Move](FName Name, bool bVertical, bool bNegative)
    {
        FEnhancedActionKeyMapping& Binding = OnFoot->MapKey(Move, FKey(Name));
        if (bNegative) { Binding.Modifiers.Add(NewObject<UInputModifierNegate>(OnFoot.Get())); }
        if (bVertical) { Binding.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(OnFoot.Get())); }
    };
    MapAxis(ForwardKey, true, false);
    MapAxis(BackKey, true, true);
    MapAxis(LeftKey, false, true);
    MapAxis(RightKey, false, false);
    auto* Look = Action(EInputActionValueType::Axis2D);
    OnFoot->MapKey(Look, EKeys::Mouse2D);
    auto* Run = Action(EInputActionValueType::Boolean);
    auto* Jump = Action(EInputActionValueType::Boolean);
    auto* Dodge = Action(EInputActionValueType::Boolean);
    OnFoot->MapKey(Run, FKey(RunKey));
    OnFoot->MapKey(Jump, FKey(JumpKey));
    OnFoot->MapKey(Dodge, FKey(DodgeKey));
    Input->BindAction(Move, ETriggerEvent::Triggered, this, &ThisClass::OnMove);
    Input->BindAction(Look, ETriggerEvent::Triggered, this, &ThisClass::OnLook);
    Input->BindAction(Run, ETriggerEvent::Triggered, this, &ThisClass::OnRun);
    Input->BindAction(Jump, ETriggerEvent::Started, this, &ThisClass::OnJumpPressed);
    Input->BindAction(Dodge, ETriggerEvent::Started, this, &ThisClass::OnDodgePressed);
}

void ALQPlayerController::BeginPlay()
{
    Super::BeginPlay();
    if (!IsLocalController()) { return; }
    if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (OnFoot) { Subsystem->AddMappingContext(OnFoot, 0); }
    }
    SetInputMode(FInputModeGameOnly());
    bShowMouseCursor = false;
    if (PlayerCameraManager)
    {
        PlayerCameraManager->ViewPitchMin = -65.f;
        PlayerCameraManager->ViewPitchMax = 48.f;
    }
    SetControlRotation(FRotator(-12.f, GetControlRotation().Yaw, 0.f));
}

void ALQPlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
    if (OnFoot && GetLocalPlayer())
    {
        if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
        {
            Subsystem->RemoveMappingContext(OnFoot);
        }
    }
    Super::EndPlay(Reason);
}

void ALQPlayerController::OnMove(const FInputActionValue& Input)
{
    Axes = Input.Get<FVector2D>();
}

void ALQPlayerController::OnLook(const FInputActionValue& Input)
{
    const FVector2D Mouse = Input.Get<FVector2D>();
    AddYawInput(Mouse.X * LookSensitivity);
    AddPitchInput(-Mouse.Y * LookSensitivity);
}

#if !UE_BUILD_SHIPPING
void ALQPlayerController::ProcessPlayerInput(const float DeltaTime, const bool bGamePaused)
{
    if (Smoke.UsingBindings())
    {
        Smoke.Inject(*this, {ForwardKey, BackKey, LeftKey, RightKey, RunKey, JumpKey, DodgeKey});
    }
    Super::ProcessPlayerInput(DeltaTime, bGamePaused);
}
#endif

void ALQPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
    Super::PostProcessInput(DeltaTime, bGamePaused);
#if !UE_BUILD_SHIPPING
    static const bool bSmoke = FParse::Param(FCommandLine::Get(), TEXT("LingQiSmoke"));
    if (bSmoke && IsLocalController())
    {
        auto* System = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
        Smoke.Advance(DeltaTime, *this, Cast<ALQHero>(GetPawn()),
            System && OnFoot && System->HasMappingContext(OnFoot));
        if (!Smoke.UsingBindings()) { return; }
    }
#endif
    // 同帧先合并方向，再做动作仲裁，避免按键绑定顺序改变闪避方向。
    if (!bGamePaused && !IsMoveInputIgnored())
    {
        if (auto* Hero = Cast<ALQHero>(GetPawn()))
        {
            Hero->Drive(Axes, bRunHeld, bJumpEdge, bDodgeEdge);
        }
    }
    Axes = FVector2D::ZeroVector;
    bRunHeld = bJumpEdge = bDodgeEdge = false;
}
