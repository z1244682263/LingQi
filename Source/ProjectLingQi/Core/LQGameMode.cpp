#include "Core/LQGameMode.h"

#include "Characters/LQHero.h"
#include "AI/LQRevenant.h"
#include "Combat/LQCombatComponent.h"
#include "EngineUtils.h"
#include "Core/LQPlayerController.h"
#include "World/CourtyardLayout.h"
#include "World/LQCourtyard.h"
#include "World/LQTrainingDummy.h"
#include "UI/LQTrainingHUD.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

ALQGameMode::ALQGameMode()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bStartWithTickEnabled=false;
    DefaultPawnClass = ALQHero::StaticClass();
    PlayerControllerClass = ALQPlayerController::StaticClass();
    HUDClass = ALQTrainingHUD::StaticClass();
}

void ALQGameMode::BeginDuel(ALQHero* Hero, ELQEnemyStyle Type)
{
    if (!CourtStart || Duel!=ELQDuel::Training || !Hero || Hero->Stats()->Health()<=0 ||
        Hero->IsDodging() || Hero->Stats()->IsAttacking()) { return; }
    const FVector Start(140,0,100), End(1190,0,100);
    Hero->EnterCourt(Start);
    const FTransform StartPose(FRotator(0,180,0),End);
    Enemy=GetWorld()->SpawnActorDeferred<ALQRevenant>(ALQRevenant::StaticClass(),StartPose);
    if (!Enemy)
    {
        UE_LOG(LogTemp,Error,TEXT("LQ_DUEL spawn failed"));
        Hero->EnterCourt(CourtStart->GetActorLocation());
        return;
    }
    Participant=Hero;
    for (TActorIterator<ALQTrainingDummy> It(GetWorld()); It; ++It) { It->SetTraining(false); }
    Enemy->Hunt(Hero,Type);
    Enemy->FinishSpawning(StartPose);
    Hero->SetTarget(Enemy);
    Duel=ELQDuel::Active;
    SetActorTickEnabled(true);
    UE_LOG(LogTemp,Display,TEXT("LQ_DUEL started"));
}

void ALQGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Duel==ELQDuel::Active)
    {
        if (Participant->Stats()->Health()<=0) { Duel=ELQDuel::Defeat; }
        else if (Enemy->Stats()->Health()<=0) { Duel=ELQDuel::Victory; }
        else { return; }
        ResetIn=3.f;
        UE_LOG(LogTemp,Display,TEXT("LQ_DUEL result=%s player=%.1f enemy=%.1f"),
            Duel==ELQDuel::Victory ? TEXT("Victory") : TEXT("Defeat"),
            Participant->Stats()->Health(),Enemy->Stats()->Health());
    }
    if (Duel==ELQDuel::Training) { return; }
    ResetIn-=DeltaSeconds;
    if (ResetIn>0) { return; }
    Participant->EnterCourt(CourtStart->GetActorLocation());
    Enemy->Destroy();
    Enemy=nullptr;
    Participant=nullptr;
    for (TActorIterator<ALQTrainingDummy> It(GetWorld()); It; ++It) { It->SetTraining(true); }
    Duel=ELQDuel::Training;
    SetActorTickEnabled(false);
}

void ALQGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    // 只为引擎空关卡提供运行时灰盒，未来的正式地图使用自身出生点。
    if (!GetWorld()->GetMapName().EndsWith(TEXT("Entry")))
    {
        return;
    }

    ALQCourtyard* Arena = GetWorld()->SpawnActor<ALQCourtyard>();
    if (!Arena || !Arena->BuildCourt())
    {
        ErrorMessage = TEXT("LingQi failed to build the courtyard. Check basic shape assets.");
        UE_LOG(LogTemp, Error, TEXT("%s"), *ErrorMessage);
        return;
    }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    for (const FVector& Site : {FVector(-1310,155,93),FVector(-970,-240,93)})
    {
        const FRotator Facing = (FVector(LingQi::SpawnX,0,93)-Site).Rotation();
        GetWorld()->SpawnActor<ALQTrainingDummy>(ALQTrainingDummy::StaticClass(),Site,Facing,Params);
    }
    CourtStart = GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(),
        FVector(LingQi::SpawnX, 0, LingQi::SpawnZ), FRotator::ZeroRotator, Params);
    if (!CourtStart)
    {
        ErrorMessage = TEXT("LingQi failed to spawn PlayerStart.");
        UE_LOG(LogTemp, Error, TEXT("%s"), *ErrorMessage);
    }
}

AActor* ALQGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    return IsValid(CourtStart) ? CourtStart.Get() : Super::ChoosePlayerStart_Implementation(Player);
}
