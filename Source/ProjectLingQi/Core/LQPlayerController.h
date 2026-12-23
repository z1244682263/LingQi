#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Tests/TraversalSmoke.h"
#include "LQPlayerController.generated.h"

class UInputMappingContext;
struct FInputActionValue;

UCLASS(Config=Input)
class PROJECTLINGQI_API ALQPlayerController : public APlayerController
{
    GENERATED_BODY()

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
    float LookSensitivity = .15f;

    FLQTraversalSmoke Smoke;
    FVector2D Axes = FVector2D::ZeroVector;
    bool bRunHeld = false;
    bool bJumpEdge = false;
    bool bDodgeEdge = false;

    void OnMove(const FInputActionValue& Input);
    void OnLook(const FInputActionValue& Input);
    void OnRun() { bRunHeld = true; }
    void OnJumpPressed() { bJumpEdge = true; }
    void OnDodgePressed() { bDodgeEdge = true; }
};
