#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LQGameMode.generated.h"

UCLASS()
class PROJECTLINGQI_API ALQGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ALQGameMode();
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<AActor> CourtStart;
};
