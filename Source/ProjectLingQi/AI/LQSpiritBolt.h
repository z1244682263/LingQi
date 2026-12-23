#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LQSpiritBolt.generated.h"

UCLASS()
class PROJECTLINGQI_API ALQSpiritBolt : public AActor
{
    GENERATED_BODY()
public:
    ALQSpiritBolt();
    void Fire(FVector Direction, float Speed, float Power);
    virtual void Tick(float DeltaSeconds) override;
private:
    UPROPERTY() TObjectPtr<class UStaticMeshComponent> Orb;
    FVector Flight = FVector::ZeroVector;
    float Damage = 0;
};
