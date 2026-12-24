#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AI/LQEnemyStyle.h"
#include "LQGameMode.generated.h"

class ALQRevenant;
class ALQOldStreet;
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
    int32 Stage() const { return Zone; }
    bool InStreet() const { return Street!=nullptr; }
    bool Finished() const { return bComplete; }
    bool CanSeal(const ALQHero* Hero) const;
    void Seal(ALQHero* Hero);
    ELQDuel State() const { return Duel; }
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
    void TickStreet(float Delta);
    UPROPERTY(Transient) TObjectPtr<ALQOldStreet> Street;
    int32 Zone=0;
    bool bComplete=false;
    UPROPERTY(Transient) TObjectPtr<ALQRevenant> Enemy;
    UPROPERTY(Transient) TObjectPtr<ALQHero> Participant;
    ELQDuel Duel = ELQDuel::Training;
    float ResetIn = 0;
    UPROPERTY(Transient)
    TObjectPtr<AActor> CourtStart;
};
