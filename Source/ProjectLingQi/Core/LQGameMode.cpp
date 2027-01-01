#include "Core/LQGameMode.h"
#include "Audio/LQSoundBank.h"
#include "Core/LQContract.h"

#include "Characters/LQHero.h"
#include "AI/LQRevenant.h"
#include "Combat/LQCombatComponent.h"
#include "EngineUtils.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "World/LQOldStreet.h"
#include "Core/LQPlayerController.h"
#include "World/CourtyardLayout.h"
#include "World/LQCourtyard.h"
#include "World/LQTrainingDummy.h"
#include "UI/LQTrainingHUD.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

ALQGameMode::ALQGameMode()
{
    CreateDefaultSubobject<ULQSoundBank>(TEXT("Effects"));
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bStartWithTickEnabled=false;
    DefaultPawnClass = ALQHero::StaticClass();
    PlayerControllerClass = ALQPlayerController::StaticClass();
    HUDClass = ALQTrainingHUD::StaticClass();
}

void ALQGameMode::BeginDuel(ALQHero* Hero, ELQEnemyStyle Type)
{
    if (Street && Type==ELQEnemyStyle::Blade) { StartTrial(Hero); return; }
    if (Street || !CourtStart || Duel!=ELQDuel::Training || !Hero || Hero->Stats()->Health()<=0 ||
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
#if !UE_BUILD_SHIPPING
    static const bool Tour=FParse::Param(FCommandLine::Get(),TEXT("LingQiTour"));
    if (Street && Tour) { TickTour(); return; }
#endif
    if (Street) { TickStreet(DeltaSeconds); return; }
    if (Duel==ELQDuel::Active)
    {
        if (Participant->Stats()->Health()<=0) { Duel=ELQDuel::Defeat; }
        else if (Enemy->Stats()->Health()<=0) { Duel=ELQDuel::Victory; }
        else { return; }
        Participant->ResetGuardian();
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
    if (GetWorld()->GetMapName().EndsWith(TEXT("MainWorld")))
    {
        DefaultPawnClass=nullptr;
        HUDClass=nullptr;
        PlayerControllerClass=APlayerController::StaticClass();
        return;
    }
    if (!GetWorld()->GetMapName().EndsWith(TEXT("Entry")))
    {
        return;
    }

    const TCHAR* Line=FCommandLine::Get();
    if (!FParse::Param(Line,TEXT("LingQiTraining")) && !FParse::Param(Line,TEXT("LingQiSmoke")) &&
        !FParse::Param(Line,TEXT("LingQiCombat")) && !FParse::Param(Line,TEXT("LingQiDuel")))
    {
        LoadContract();
        Street=GetWorld()->SpawnActor<ALQOldStreet>();
        if (Street && Street->Build())
        {
            CourtStart=GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(),FVector(0,0,100),FRotator::ZeroRotator);
            if (CourtStart) { SetActorTickEnabled(true); return; }
        }
        ErrorMessage=TEXT("LingQi failed to build Old Street or spawn player start");
        UE_LOG(LogTemp,Error,TEXT("%s"),*ErrorMessage);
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

bool ALQGameMode::CanSeal(const ALQHero* Hero) const
{
    if (!Street || Zone!=3 || !Hero || bComplete) { return false; }
    const FVector P=Hero->GetActorLocation();
    return FVector::Dist2D(P,FVector(LQStreet::Shrine,0,LQStreet::Top))<=285 && P.Z<LQStreet::Top+150;
}

void ALQGameMode::Seal(ALQHero* Hero)
{
    if (Sign(Hero)) { return; }
    if (bComplete)
    {
        bTrialFailed=false;
        bComplete=false;
        Zone=0;
        Street->SetProgress(0);
        Hero->EnterCourt(CourtStart->GetActorLocation());
        Hero->GetController()->SetControlRotation(FRotator(8,0,0));
        WriteBookmark(Hero,false);
        return;
    }
    if (CanSeal(Hero) && !Hero->IsDodging())
    {
        Hero->ResetGuardian();
        bComplete=true;
        Contract->bSealed=true;
        WriteBookmark(Hero,false);
        ULQSoundBank::Emit(Hero,ELQCue::Seal,.76f);
        Hero->Stats()->Guard(false);
        UE_LOG(LogTemp,Display,TEXT("LQ_STREET sealed at %.0f"),Hero->GetActorLocation().X);
    }
}

void ALQGameMode::TickStreet(float Delta)
{
    using namespace LQStreet;
    auto* Controller=Cast<ALQPlayerController>(GetWorld()->GetFirstPlayerController());
    auto* Hero=Controller?Controller->MainHero():nullptr;
    if (!Hero || bComplete) { return; }
    Street->SetGateOpening(FMath::SmoothStep(232.,742.,Hero->GetActorLocation().X));
    if (bTrial) { TickTrial(Hero,Delta); return; }
    if (Zone>=3) { return; }
    const double Height=Zone==2?Top:0;
    if (Duel==ELQDuel::Training)
    {
        if (Hero->GetActorLocation().X<Trigger[Zone]) { return; }
        const FVector P=Hero->GetActorLocation();
        if (Zone==2 && P.Z<Top) { return; }
        auto Spawn=[&](ELQEnemyStyle Style,double X,double Y)->ALQRevenant*
        {
            const FTransform At(FRotator(0,180,0),FVector(X,Y,Height+(Zone==2?139:100)));
            auto* Unit=GetWorld()->SpawnActorDeferred<ALQRevenant>(ALQRevenant::StaticClass(),At);
            if (!Unit) { return nullptr; }
            Unit->Hunt(Hero,Style);
            Unit->FinishSpawning(At);
            return Unit;
        };
        Enemy=Spawn(Zone==2?ELQEnemyStyle::Serpent:ELQEnemyStyle::Blade,Encounter[Zone],Zone==1?-85.:0.);
        if (!Enemy) { return; }
        if (Zone==1)
        {
            Support=Spawn(ELQEnemyStyle::Ranged,Encounter[1]+472,159);
            if (!Support) { Enemy->Destroy(); Enemy=nullptr; return; }
        }
        UE_LOG(LogTemp,Display,TEXT("LQ_ROUTE wave=%d foes=%d heroX=%.0f heroZ=%.0f spawnX=%d"),Zone+1,Support?2:1,P.X,P.Z,Encounter[Zone]);
        Street->ShutBehind(Zone);
        Hero->SetTarget(Enemy);
        Duel=ELQDuel::Active;
        UE_LOG(LogTemp,Display,TEXT("LQ_STREET battle %d"),Zone+1);
        return;
    }
    if (Duel==ELQDuel::Active)
    {
        if (Support && Support->Stats()->Health()<=0)
        {
            Support->Destroy();
            Support=nullptr;
        }
        if (Support && Enemy->Stats()->Health()<=0 && Hero->Stats()->Health()>0)
        {
            Enemy->Destroy();
            Enemy=Support;
            Support=nullptr;
            Hero->SetTarget(Enemy);
        }
        if (Hero->Stats()->Health()<=0) { Duel=ELQDuel::Defeat; }
        else if (Enemy->Stats()->Health()<=0) { Duel=ELQDuel::Victory; }
        else { return; }
        if (Support) { Support->Destroy(); Support=nullptr; }
        if (Duel==ELQDuel::Victory) { AwardMastery(Hero,Zone); }
        ResetIn=Duel==ELQDuel::Victory?1.3f:2.3f;
        Hero->SetTarget(nullptr);
        Hero->ResetGuardian();
        UE_LOG(LogTemp,Display,TEXT("LQ_STREET battle %d result=%s"),Zone+1,
            Duel==ELQDuel::Victory?TEXT("won"):TEXT("lost"));
    }
    if ((ResetIn-=Delta)>0) { return; }
    Enemy->Destroy();
    Enemy=nullptr;
    if (Duel==ELQDuel::Victory)
    {
        ++Zone;
        const float Carry=Hero->Stats()->Resonance();
        Hero->Stats()->ResetState(Hero->Stats()->MaxHealth());
        Hero->Stats()->AddResonance(Carry);
        WriteBookmark(Hero,false);
        Controller->SetControlRotation(FRotator(Zone==2?13:Zone==3?10:0,0,0));
    }
    else
    {
        Hero->EnterCourt(FVector(Checkpoint[Zone],0,Height+100));
        Controller->SetControlRotation(FRotator(Zone==0?8:0,0,0));
    }
    Street->SetProgress(Zone);
    Duel=ELQDuel::Training;
}
