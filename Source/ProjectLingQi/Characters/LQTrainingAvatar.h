#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "AI/LQEnemyStyle.h"
#include "LQTrainingAvatar.generated.h"

class UMaterialInterface;
class UStaticMesh;
struct FLQBladePose;

// 仅负责原创占位外观。替换骨骼模型时保留父角色的碰撞与动作逻辑。
UCLASS()
class PROJECTLINGQI_API ULQTrainingAvatar : public USceneComponent
{
    GENERATED_BODY()

public:
    ULQTrainingAvatar();
    void Assemble(float BladeLength, bool bRevenant=false, ELQEnemyStyle Kind=ELQEnemyStyle::Blade);
    void Pose(float DeltaSeconds, float Speed, bool bFalling, float RollFraction, const FLQBladePose& Blade);

private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> Block;
    UPROPERTY()
    TObjectPtr<UStaticMesh> Oval;
    UPROPERTY()
    TObjectPtr<UMaterialInterface> Base;

    UPROPERTY(Transient)
    TObjectPtr<USceneComponent> Torso;
    UPROPERTY(Transient)
    TObjectPtr<USceneComponent> Ribbon;
    UPROPERTY(Transient)
    TObjectPtr<USceneComponent> Weapon;
    UPROPERTY(Transient)
    TArray<TObjectPtr<USceneComponent>> Arms;
    UPROPERTY(Transient)
    TArray<TObjectPtr<USceneComponent>> Thighs;
    UPROPERTY(Transient)
    TArray<TObjectPtr<USceneComponent>> Shins;

    float Phase = 0.f;
    float Stride = 0.f;
};
