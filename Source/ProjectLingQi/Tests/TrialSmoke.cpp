#include "Tests/TrialSmoke.h"

#if !UE_BUILD_SHIPPING
#include "Characters/LQHero.h"
#include "Core/LQGameMode.h"
#include "Core/LQContract.h"
#include "Guardian/LQGuardian.h"
#include "Kismet/GameplayStatics.h"
#include "AI/LQRevenant.h"
#include "Combat/LQCombatComponent.h"
#include "GameFramework/PlayerController.h"
#include "World/LQOldStreet.h"
#include "Engine/World.h"
#include "HAL/PlatformMisc.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

void FLQTrialSmoke::Finish(bool bSuccess,const TCHAR* Message)
{
    if (bSuccess) { UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL PASS %s"),Message); }
    else { UE_LOG(LogTemp,Error,TEXT("LQ_TRIAL FAIL frame=%d %s"),Frame,Message); }
    Frame=-1;
    FPlatformMisc::RequestExitWithStatus(false,bSuccess?0:1,TEXT("LingQi trial test"));
}

void FLQTrialSmoke::Step(APlayerController& Controller,const FKeys& Keys)
{
    if (Frame<0 || ++Frame<36) { return; }
    if (Frame>8100) { return Finish(false,TEXT("Trial timeout")); }
    auto* Hero=Cast<ALQHero>(Controller.GetPawn());
    auto* Mode=Controller.GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Mode || !Hero || !Mode->InStreet()) { return Finish(false,TEXT("No player or street")); }
    auto SetKey=[&](FName Name,bool bDown)
    {
        if (Held.Contains(Name)==bDown) { return; }
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(FKey(Name),bDown?IE_Pressed:IE_Released,bDown?1.f:0.f));
        if (bDown) { Held.Add(Name); }
        else { Held.Remove(Name); }
    };
    auto Capture=[&](int Index)
    {
        if (!Shots.Contains(Index) && FParse::Param(FCommandLine::Get(),TEXT("LingQiCapture")))
        {
            Shots.Add(Index);
            FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("LingQi-%d.png"),Index),false,false);
        }
    };
    const FVector P=Hero->GetActorLocation();
    const int Stage=Mode->Stage();
    const auto State=Mode->State();
    auto* Enemy=Mode->Opponent();
    auto* Ally=Hero->Ally();
    if (!Mode->Contract || !Ally || Mode->SaveError() || !Mode->SlotName.StartsWith(TEXT("LingQi_QA_")))
    { return Finish(false,TEXT("Isolated slot missing")); }
    bool Fuse=false,Dodge=false,Move=false,Run=false,Heavy=false,Light=false,Interact=false,Trial=false,Mountain=false,Call=false;
    if (Frame%210==0)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL frame=%d stage=%d attempt=%d x=%.0f hp=%.0f foe=%.0f"),
            Frame,Stage,Attempts,P.X,Hero->Stats()->Health(),Enemy?Enemy->Stats()->Health():0.f);
    }
    if (Frame==43) { Trial=Mountain=true; }
    if (Frame==55 && (Mode->Trial() || Ally->HeavySpirit() || Mode->MountainRank()))
    { return Finish(false,TEXT("Unauthorized access")); }
    if (Mode->Finished())
    {
        ++ResultAge;
        if (ResultAge==4)
        {
            if (bSeen)
            {
                if (Mode->TrialFailed()) { bLost=true; }
                else { ++TrialsWon; }
                bSeen=false;
            }
            if (!Mode->CanTrial()) { return Finish(false,TEXT("No trial entry")); }
            if (!Attempts) { Capture(6001); }
            if (Attempts==1 && (!bLost || Mode->MaySign() || Mode->MountainRank()))
            { return Finish(false,TEXT("Failure rewarded")); }
            if (TrialsWon==1 && !bSigned)
            {
                if (!Mode->MaySign() || Mode->MountainRank()) { return Finish(false,TEXT("Missing proof")); }
                Capture(6004);
            }
        }
        if (ResultAge==15 && Mode->MaySign()) { Interact=true; }
        if (ResultAge==22 && TrialsWon==1 && !bSigned)
        {
            if (Mode->MountainRank()!=1 || Mode->MaySign() || !Ally->HeavySpirit() || Mode->Sign(Hero))
            { return Finish(false,TEXT("Duplicate or incomplete signature")); }
            bSigned=true;
            Capture(6005);
        }
        if (ResultAge==32)
        {
            if (TrialsWon>=2)
            {
                if (Mode->MountainRank()!=2 || Mode->Sign(Hero)) { return Finish(false,TEXT("Mastery award")); }
                Mode->AwardMastery(Hero,3);
                auto* Check=Cast<ULQContract>(UGameplayStatics::LoadGameFromSlot(Mode->LastSlot,0));
                if (!Check || !Check->Valid() || !Check->bSigned || Check->Rank()!=2 || Check->Mastery!=8)
                { return Finish(false,TEXT("Reload or duplicate award")); }
                if (!UGameplayStatics::DeleteGameInSlot(Mode->SlotName,0) ||
                    !UGameplayStatics::DeleteGameInSlot(Mode->SlotName+TEXT("_B"),0)) { return Finish(false,TEXT("Test cleanup")); }
                return Finish(bFirst && bSecond && bShock && bNaturalFusion && bSigned && bLost && Attempts==3,
                    TEXT("Street, unlock gate, retry, two phases, shock, proof, sign, replay, unique mastery, disk reload"));
            }
            Trial=true;
        }
    }
    else if (State==ELQDuel::Training)
    {
        Move=Run=Frame>58;
        if (Stage==3 && Mode->CanSeal(Hero)) { Move=Run=false; Interact=true; }
    }
    else if (State==ELQDuel::Defeat && !Mode->Trial())
    { return Finish(false,TEXT("Street loss")); }
    else if (State==ELQDuel::Active && Enemy)
    {
        const double Distance=FVector::Dist2D(P,Enemy->GetActorLocation());
        Move=Distance>125;
        Run=Distance>610;
        bool Attack=Distance<151;
        if (Mode->Trial())
        {
            ResultAge=0;
            if (!bSeen) { ++Attempts; bSeen=true; }
            if (Enemy->Style()!=ELQEnemyStyle::Warlord || Hero->FocusTarget()!=Enemy)
            { return Finish(false,TEXT("Warlord not targeted")); }
            if (!Enemy->Reinforced() && Enemy->Stats()->Swings()>0) { bFirst=true; Capture(6002); }
            if (Attempts==1) { Move=Run=Attack=false; }
            else
            {
                if (Mode->TrialFailed()) { return Finish(false,TEXT("Stale failure")); }
                if (Ally->FusionLeft()<=0 && !Ally->Summoned() && Enemy->Stats()->Health()==Enemy->Stats()->MaxHealth()) { Call=true; }
                if (Enemy->Reinforced())
                {
                    bSecond=true;
                    if (Enemy->Coiling() && Enemy->Warning()>.77f) { Capture(6003); }
                    if (Enemy->Eruptions() && !bShock)
                    {
                        if (Hero->Stats()->Response()!=ELQResponse::Evade)
                        { return Finish(false,TEXT("Shock was not dodged")); }
                        bShock=true;
                    }
                    if (bShock && !bSigned && Hero->Stats()->Resonance()>=100) { Fuse=true; }
                    if (Ally->FusionLeft()>0) { bNaturalFusion=true; }
                    if (Enemy->Coiling() && Enemy->Warning()>.9f && !bShock)
                    { Dodge=true; Move=false; }
                    if (!bShock) { Attack=false; }
                }
            }
        }
        Heavy=Attack && Enemy->Stats()->ArmorLeft()>0 && Frame%12==0;
        Light=Attack && Enemy->Stats()->ArmorLeft()==0 && Frame%17==0;
    }
    SetKey(Keys.Fusion,Fuse);
    SetKey(Keys.Dodge,Dodge);
    SetKey(Keys.Forward,Move); SetKey(Keys.Run,Run); SetKey(Keys.Light,Light); SetKey(Keys.Heavy,Heavy);
    SetKey(Keys.Interact,Interact); SetKey(Keys.Trial,Trial); SetKey(Keys.Mountain,Mountain); SetKey(Keys.Summon,Call);
}
#endif
