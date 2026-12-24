#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Characters/TraversalModel.h"
#include "LQHero.generated.h"

class ALQGuardian;
class UCameraComponent;
class USpringArmComponent;
class ULQTrainingAvatar;
class ULQCombatComponent;

UCLASS(Config=Game, Blueprintable)
class PROJECTLINGQI_API ALQHero : public ACharacter
{
    GENERATED_BODY()

public:
    ALQHero();
    virtual void Tick(float DeltaSeconds) override;
    virtual void UnPossessed() override;

    void SetDynamicFov(bool Value) { bDynamicFov=Value; }
    void Drive(const FVector2D& Axes, bool bRun, bool bJump, bool bDodge);
    void Attack(bool bHeavy);
    void EnterCourt(const FVector& Location);
    void SetTarget(AActor* Target) { Locked = Target; }
    AActor* FocusTarget() const { return Locked.Get(); }
    ALQGuardian* Ally() const { return Companion; }
    void ResetGuardian();
    ULQCombatComponent* Stats() const { return Combat; }

    UFUNCTION(BlueprintPure, Category="Traversal")
    bool IsDodging() const;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> Boom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> ViewCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Visual")
    TObjectPtr<ULQTrainingAvatar> Avatar;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
    TObjectPtr<ULQCombatComponent> Combat;
    UPROPERTY(EditDefaultsOnly, Category="Visual")
    bool bUseTrainingAvatar = true;

    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float WalkSpeed = 320.f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float RunSpeed = 650.f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float JumpSpeed = 575.f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float GravityFactor = 1.65f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float DodgeDistance = 380.f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float DodgeTime = .32f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Traversal")
    float DodgeRecovery = .38f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Camera")
    float WalkingFov = 80.f;
    UPROPERTY(Config, EditDefaultsOnly, Category="Camera")
    float RunningFov = 87.f;

private:
    TWeakObjectPtr<AActor> Locked;
    UPROPERTY(Transient) TObjectPtr<ALQGuardian> Companion;
    bool bDynamicFov=true;
    float AllyBlend = 0;
    float LockBlend = 0.f;
    LingQi::FTraversal Traversal;
    float FootPhase=0;
    bool bRightFoot=false;
    bool bRunning = false;
    void StartRoll(const FVector& Direction);
};
