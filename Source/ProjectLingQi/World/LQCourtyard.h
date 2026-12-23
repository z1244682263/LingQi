#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LQCourtyard.generated.h"

class UMaterialInterface;
class UStaticMesh;

UCLASS(NotPlaceable)
class PROJECTLINGQI_API ALQCourtyard : public AActor
{
    GENERATED_BODY()

public:
    ALQCourtyard();
    bool BuildCourt();

private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> StoneBlock;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> Surface;

    bool bBuilt = false;
};
