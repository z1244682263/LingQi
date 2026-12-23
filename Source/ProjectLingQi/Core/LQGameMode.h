#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AI/LQEnemyStyle.h"
#include "LQGameMode.generated.h"

class ALQRevenant;
class ALQHero;
enum class ELQDuel : uint8 { Training, Active, Victory, Defeat };

UCLASS()
class PROJECTLINGQI_API ALQGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ALQGameMode();
    void BeginDuel(ALQHero* Hero, ELQEnemyStyle Type);
    virtual void Tick(float DeltaSeconds) override;
    ALQRevenant* Opponent() const { return Enemy; }
    ELQDuel State() const { return Duel; }
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
    UPROPERTY(Transient) TObjectPtr<ALQRevenant> Enemy;
    UPROPERTY(Transient) TObjectPtr<ALQHero> Participant;
    ELQDuel Duel = ELQDuel::Training;
    float ResetIn = 0;
    UPROPERTY(Transient)
    TObjectPtr<AActor> CourtStart;
};
