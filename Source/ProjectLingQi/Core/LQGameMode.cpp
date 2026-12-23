#include "Core/LQGameMode.h"

#include "Characters/LQHero.h"
#include "Core/LQPlayerController.h"
#include "World/CourtyardLayout.h"
#include "World/LQCourtyard.h"
#include "World/LQTrainingDummy.h"
#include "UI/LQTrainingHUD.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

ALQGameMode::ALQGameMode()
{
    DefaultPawnClass = ALQHero::StaticClass();
    PlayerControllerClass = ALQPlayerController::StaticClass();
    HUDClass = ALQTrainingHUD::StaticClass();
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
