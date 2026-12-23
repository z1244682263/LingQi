#include "Tests/DuelSmoke.h"

#if !UE_BUILD_SHIPPING
#include "Characters/LQHero.h"
#include "Core/LQGameMode.h"
#include "AI/LQRevenant.h"
#include "Combat/LQCombatComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "HAL/PlatformMisc.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

void FLQDuelSmoke::Finish(bool bSuccess,const TCHAR* Message)
{
    if (bSuccess) { UE_LOG(LogTemp,Display,TEXT("LQ_DUEL PASS %s"),Message); }
    else { UE_LOG(LogTemp,Error,TEXT("LQ_DUEL FAIL frame=%d %s"),Frame,Message); }
    Frame=-1;
    FPlatformMisc::RequestExitWithStatus(false,bSuccess?0:1,TEXT("LingQi duel test"));
}

void FLQDuelSmoke::Step(APlayerController& Controller,const FKeysToTest& Keys)
{
    if (Frame<0 || ++Frame<36) { return; }
    if (Frame>4200) { return Finish(false,TEXT("Duel timeout")); }
    auto* Hero=Cast<ALQHero>(Controller.GetPawn());
    auto* Mode=Controller.GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Mode || !Hero) { return Finish(false,TEXT("No player or game mode")); }
    auto Input=[&](FName Name,bool Down)
    {
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(FKey(Name),
            Down?IE_Pressed:IE_Released, Down?1.f:0.f));
    };
    auto Capture=[&](int32 Index)
    {
        if (FParse::Param(FCommandLine::Get(),TEXT("LingQiCapture")))
        {
            FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("LingQi-%d.png"),Index),false,false);
        }
    };
    if (Mode->State()==ELQDuel::Training)
    {
        if (Round>0)
        {
            if (!bSettled || Mode->Opponent() || Hero->Stats()->Health()!=Hero->Stats()->MaxHealth() ||
                FMath::Abs(Hero->GetActorLocation().X-LingQi::SpawnX)>5 || Hero->FocusTarget())
            { return Finish(false,TEXT("Return or respawn failed")); }
            if (Round==4) { return Finish(true,TEXT("Pursuit, defeat, respawn, victory, armor break, projectile, return")); }
        }
        ++Round;
        Input(Round==3 ? Keys.Armored : Round==4 ? Keys.Ranged : Keys.Duel,true);
        StartFrame=Frame;
        AttackAt=0;
        bSettled=bClosed=false;
        return;
    }
    auto* Enemy=Mode->Opponent();
    if (!Enemy) { return Finish(false,TEXT("Opponent missing")); }
    if (Mode->State()!=ELQDuel::Active)
    {
        if (bSettled) { return; }
        if (!bClosed || (Round==1 && (Mode->State()!=ELQDuel::Defeat || Hero->Stats()->Health()!=0)) ||
            (Round>1 && (Mode->State()!=ELQDuel::Victory || Enemy->Stats()->Health()!=0)))
        { return Finish(false,TEXT("Unexpected winner")); }
        bSettled=true;
        Capture(2002+Round);
        return;
    }
    if (Hero->FocusTarget()!=Enemy) { return Finish(false,TEXT("Duel focus missing")); }
    const double Distance=Hero->GetDistanceTo(Enemy);
    if (Frame%120==0)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_DUEL f=%d round=%d range=%.1f hp=%.1f foe=%.1f"),
            Frame,Round,Distance,Hero->Stats()->Health(),Enemy->Stats()->Health());
    }
    if (Frame==StartFrame+2) { Input(Round==3 ? Keys.Armored : Round==4 ? Keys.Ranged : Keys.Duel,false); }
    if (Round==4 && !bApproaching && Hero->Stats()->Hits()>0)
    {
        if (Hero->Stats()->Health()!=160 || Distance<800) { return Finish(false,TEXT("Spirit bolt")); }
        Input(Keys.Forward,true);
        bApproaching=true;
    }
    if (Round==4 && Frame==StartFrame+85) { Capture(2010); }
    if (!bClosed && Distance<(Round==4?115:150))
    {
        bClosed=true;
        if (Round==4) { Input(Keys.Forward,false); }
        if (Round>=2) { AttackAt=Frame; }
    }
    if (Round==1 && Frame==222) { Capture(2001); }
    if (Round==1 && Frame==246) { Capture(2005); }
    if (Round>=2 && AttackAt>0)
    {
        int32 Age=Frame-AttackAt;
        if (Round==3)
        {
            for (int32 Offset : {0,65})
            {
                if (Age==Offset || Age==Offset+2) { Input(Keys.Heavy,Age==Offset); }
            }
            if (Age==45 && (Enemy->Stats()->ArmorLeft()!=1 || Enemy->Stats()->Health()!=145))
            { return Finish(false,TEXT("Armored front damage")); }
            if (Age==112 && (Enemy->Stats()->ArmorLeft()!=0 || Enemy->Stats()->Health()!=130))
            { return Finish(false,TEXT("Armor break")); }
            if (Age==100) { Capture(2009); }
            Age-=130;
        }
        for (int32 Offset : {0,18,42,66})
        {
            if (Age==Offset || Age==Offset+2) { Input(Keys.Light,Age==Offset); }
        }
        if (Round==2 && Age==58) { Capture(2002); }
    }
}
#endif
