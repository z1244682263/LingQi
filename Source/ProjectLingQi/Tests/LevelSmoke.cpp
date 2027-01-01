#include "Tests/LevelSmoke.h"

#if !UE_BUILD_SHIPPING
#include "Characters/LQHero.h"
#include "Core/LQGameMode.h"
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

void FLQLevelSmoke::Finish(bool bSuccess,const TCHAR* Message)
{
    if (bSuccess) { UE_LOG(LogTemp,Display,TEXT("LQ_LEVEL PASS %s"),Message); }
    else { UE_LOG(LogTemp,Error,TEXT("LQ_LEVEL FAIL frame=%d %s"),Frame,Message); }
    Frame=-1;
    FPlatformMisc::RequestExitWithStatus(false,bSuccess?0:1,TEXT("LingQi level test"));
}

void FLQLevelSmoke::Step(APlayerController& Controller,const FKeys& Keys)
{
    if (Frame<0 || ++Frame<36) { return; }
    if (Frame>6250) { return Finish(false,TEXT("Level timeout")); }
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
    if (P.Z<0 || (P.X>LQStreet::Landing+100 && P.Z<LQStreet::Top)) { return Finish(false,TEXT("Fell through road")); }
    if (Frame%240==0)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_LEVEL frame=%d stage=%d XYZ=%.0f %.0f %.0f HP=%.0f enemy=%.0f"),Frame,Stage,P.X,P.Y,P.Z,
            Hero->Stats()->Health(),Enemy?Enemy->Stats()->Health():0.f);
    }
    if (Stage==2 && State==ELQDuel::Training && P.X>LQStreet::Landing && P.X<LQStreet::SummitApproach)
    {
        bSummitQuiet=true;
        Capture(3012);
    }
    if (State==ELQDuel::Active && Stage==1 && Mode->SecondOpponent())
    {
        bPair=Enemy && Enemy->Style()==ELQEnemyStyle::Blade && Mode->SecondOpponent()->Style()==ELQEnemyStyle::Ranged;
        Capture(3013);
    }
    if (Stage==2 && State==ELQDuel::Active && (!bSummitQuiet || P.Z<LQStreet::Top))
    { return Finish(false,TEXT("Boss appeared before the summit")); }
    if (Frame==60) { Capture(3001); }
    if (Stage==1 && P.X>5170) { Capture(3002); }
    if (Stage==2 && P.X>8240) { Capture(3003); }
    if (Stage==2 && P.X>11200) { Capture(3010); }
    if (Stage==3 && !Mode->Finished()) { Capture(3005); }
    bool bRoll=false, bMove=false, bRun=false, bLight=false, bHeavy=false, bPress=false;
    if (Mode->Finished())
    {
        Capture(3006);
        if (!bPair || !bSafe || !bAtSummit || !bWarned || !bErupted || !bBroke || !bReturned || !bSent) { return Finish(false,TEXT("Missing battle evidence")); }
        if (!ClosedAt) { ClosedAt=Frame; }
        bPress=(Frame==ClosedAt+36);
        if (Frame>ClosedAt+45) { return Finish(false,TEXT("Replay failed")); }
    }
    else if (ClosedAt)
    {
        return Finish(Stage==0 && P.X<50 && !Enemy,TEXT("Gate, defeat, checkpoint, blade, caster, ascent, armor, serpent dodge, summit respawn, seal and replay"));
    }
    else if (State==ELQDuel::Defeat)
    {
        if (Stage==2 && !bAtSummit) { bLostToBoss=true; }
        else if (Stage==0 && !bReturned) { bFell=true; }
        else { return Finish(false,TEXT("Unexpected defeat")); }
    }
    else if (State==ELQDuel::Training)
    {
        if (bFell && !bReturned)
        {
            if (P.X>50 || Hero->Stats()->Health()!=Hero->Stats()->MaxHealth()) { return Finish(false,TEXT("Failed to respawn")); }
            bReturned=true;
        }
        if (bLostToBoss && !bAtSummit)
        {
            if (Stage!=2 || FMath::Abs(P.X-LQStreet::Checkpoint[2])>10 || Hero->Stats()->Health()!=Hero->Stats()->MaxHealth())
            { return Finish(false,TEXT("Summit respawn failed")); }
            bAtSummit=true;
        }
        AttackAt=0;
        bMove=bRun=Frame>=83;
        if (Stage==2 && !bAtSummit && P.X>11300) { bRun=false; }
        if (Stage==3 && Mode->CanSeal(Hero))
        {
            bMove=bRun=false;
            bPress=!bSent;
            bSent=true;
        }
    }
    else if (State==ELQDuel::Active)
    {
        if (!Enemy || Hero->FocusTarget()!=Enemy) { return Finish(false,TEXT("Focus missing")); }
        const double D=FVector::Dist2D(P,Enemy->GetActorLocation());
        if (D>300) { AttackAt=0; }
        bMove=D>130;
        bRun=D>620;
        if (Stage==0 && D<275) { Capture(3007); }
        if (Stage==1 && D<435) { Capture(3008); }
        if (Stage==2 && !bAtSummit)
        {
            Capture(3014);
            bRun=false;
            if (Enemy->Coiling() && !bRolled) { bRoll=bRolled=true; }
            if (bRolled) { bMove=false; }
            if (Enemy->Eruptions()>0 && !bSafe)
            {
                if (!bRolled || Hero->Stats()->Health()!=Hero->Stats()->MaxHealth())
                { return Finish(false,TEXT("Failed to dodge marked eruption")); }
                bSafe=true;
                UE_LOG(LogTemp,Display,TEXT("LQ_LEVEL first eruption dodged, health unchanged"));
            }
        }
        else if (Stage==2)
        {
            bWarned|=Enemy->Coiling();
            bErupted|=Enemy->Eruptions()>0;
            bBroke|=Enemy->Stats()->ArmorLeft()==0;
            if (D<334) { Capture(3004); }
            if (D<189 && Enemy->Coiling()) { Capture(3009); }
            if (bErupted && !Shots.Contains(3011)) { Capture(3011); }
        }
        if (bReturned && (Stage!=2 || bAtSummit) && (D<140 || AttackAt))
        {
            if (!AttackAt) { AttackAt=Frame; }
            const int Age=Frame-AttackAt;
            bHeavy=Stage==2 && Enemy->Stats()->ArmorLeft()>0 && Age%12==0;
            bLight=(Stage!=2 || Enemy->Stats()->ArmorLeft()==0) && Age%18==0;
        }
    }
    SetKey(Keys.Forward,bMove);
    SetKey(Keys.Run,bRun);
    SetKey(Keys.Back,bRoll);
    SetKey(Keys.Dodge,bRoll);
    SetKey(Keys.Light,bLight);
    SetKey(Keys.Heavy,bHeavy);
    SetKey(Keys.Interact,bPress);
}
#endif
