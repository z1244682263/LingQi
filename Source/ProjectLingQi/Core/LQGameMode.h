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
    ALQRevenant* SecondOpponent() const { return Support; }
    int32 Stage() const { return Zone; }
    bool InStreet() const { return Street!=nullptr; }
    bool Finished() const { return bComplete; }
    const class ULQContract* Profile() const { return Contract; }
    bool WriteBookmark(ALQHero* Hero,bool Manual);
    bool ResumeAt(ALQHero* Hero,const struct FLQBookmark& Entry);
    void SaveSettings();
    class ULQContract* OptionsData() { return Contract; }
    bool Trial() const { return bTrial; }
    bool TrialFailed() const { return bTrialFailed; }
    bool SaveError() const { return bSaveError; }
    bool CanTrial() const;
    bool MaySign() const;
    int MountainRank() const;
    bool CanSeal(const ALQHero* Hero) const;
    void Seal(ALQHero* Hero);
    ELQDuel State() const { return Duel; }
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
    friend struct FLQTrialSmoke;
    friend struct FLQMenuSmoke;
    UPROPERTY(Transient) TObjectPtr<class ULQContract> Contract;
    FString SlotName;
    FString LastSlot;
    void ReadLatest();
    bool bTrial=false,bTrialFailed=false,bReadOnly=false,bSaveError=false;
    void LoadContract();
    void SaveContract();
    bool Sign(ALQHero* Hero);
    void AwardMastery(const ALQHero* Hero,int Index);
    void StartTrial(ALQHero* Hero);
    void TickTrial(ALQHero* Hero,float Delta);
    int TourFrame=0;
    double FilmTime=-1;
    UPROPERTY(Transient) TObjectPtr<class ACameraActor> TourCamera;
    void TickTour();
    void TickStreet(float Delta);
    UPROPERTY(Transient) TObjectPtr<ALQOldStreet> Street;
    UPROPERTY(Transient) TObjectPtr<ALQRevenant> Support;
    int32 Zone=0;
    bool bComplete=false;
    UPROPERTY(Transient) TObjectPtr<ALQRevenant> Enemy;
    UPROPERTY(Transient) TObjectPtr<ALQHero> Participant;
    ELQDuel Duel = ELQDuel::Training;
    float ResetIn = 0;
    UPROPERTY(Transient)
    TObjectPtr<AActor> CourtStart;
};
