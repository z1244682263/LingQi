#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LQTrainingDummy.generated.h"

class ULQCombatComponent;

UCLASS(Config=Game)
class PROJECTLINGQI_API ALQTrainingDummy : public AActor
{
    GENERATED_BODY()
public:
    ALQTrainingDummy();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    ULQCombatComponent* Stats() const { return Combat; }
    bool Challenge(class ALQHero* Hero);
    void SetTraining(bool bEnabled);
    float Warning() const { return Countdown > 0 ? 1.f-Countdown/Telegraph : -1.f; }
    float Reach() const { return StrikeRange; }
private:
    TWeakObjectPtr<class ALQHero> Challenger;
    float Countdown = 0, FollowThrough = 0;
    UPROPERTY(Config) float StrikeRange = 320;
    UPROPERTY(Config) float Telegraph = .9f;
    UPROPERTY(Config) float TrainingDamage = 28;
    UPROPERTY(VisibleAnywhere) TObjectPtr<ULQCombatComponent> Combat;
    UPROPERTY() TObjectPtr<USceneComponent> Post;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Material;
    UPROPERTY() TObjectPtr<class UStaticMesh> Box;
    UPROPERTY() TObjectPtr<class UStaticMesh> Round;
    UPROPERTY(Config) float Durability = 400;
    UPROPERTY(Config) float RestoreDelay = 3.f;
};
