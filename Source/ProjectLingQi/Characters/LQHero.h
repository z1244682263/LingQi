#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Characters/TraversalModel.h"
#include "LQHero.generated.h"

class UCameraComponent;
class USpringArmComponent;
class ULQTrainingAvatar;

UCLASS(Config=Game, Blueprintable)
class PROJECTLINGQI_API ALQHero : public ACharacter
{
    GENERATED_BODY()

public:
    ALQHero();
    virtual void Tick(float DeltaSeconds) override;
    virtual void UnPossessed() override;

    void Drive(const FVector2D& Axes, bool bRun, bool bJump, bool bDodge);

    UFUNCTION(BlueprintPure, Category="Traversal")
    bool IsDodging() const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> Boom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> ViewCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Visual")
    TObjectPtr<ULQTrainingAvatar> Avatar;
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
    LingQi::FTraversal Traversal;
    bool bRunning = false;
    void StartRoll(const FVector& Direction);
};
