#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "AI/LQEnemyStyle.h"
#include "LQTrainingAvatar.generated.h"

class UMaterialInterface;
struct FLQBladePose;

// Articulated visual rig. Only the owning character controls collision and weapon sweeps.
UCLASS()
class PROJECTLINGQI_API ULQTrainingAvatar : public USceneComponent
{
    GENERATED_BODY()
public:
    ULQTrainingAvatar();
    void Assemble(float BladeLength,bool bRevenant=false,ELQEnemyStyle Kind=ELQEnemyStyle::Blade);
    void Pose(float DeltaSeconds,float Speed,bool bFalling,float RollFraction,const FLQBladePose& Blade);
private:
    UPROPERTY() TObjectPtr<UMaterialInterface> Surface;
    UPROPERTY(Transient) TArray<TObjectPtr<USceneComponent>> Parts;
    float Phase=0,Stride=0,Clock=0;
};
