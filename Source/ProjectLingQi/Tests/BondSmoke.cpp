#include "Tests/BondSmoke.h"

#if !UE_BUILD_SHIPPING
#include "Characters/LQHero.h"
#include "Guardian/LQGuardian.h"
#include "Core/LQPlayerController.h"
#include "Core/LQGameMode.h"
#include "AI/LQRevenant.h"
#include "Combat/LQCombatComponent.h"
#include "Engine/World.h"
#include "HAL/PlatformMisc.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

void FLQBondSmoke::Finish(bool Success,const TCHAR* Reason)
{
    if (Success) { UE_LOG(LogTemp,Display,TEXT("LQ_BOND PASS %s"),Reason); }
    else { UE_LOG(LogTemp,Error,TEXT("LQ_BOND FAIL frame=%d %s"),Frame,Reason); }
    Frame=-1;
    FPlatformMisc::RequestExitWithStatus(false,Success?0:1,TEXT("LingQi bond test"));
}

void FLQBondSmoke::Step(ALQPlayerController& Controller,const FKeys& Keys)
{
    if (Frame<0 || ++Frame<36) { return; }
    if (Frame>6200) { return Finish(false,TEXT("Timeout")); }
    auto* Hero=Controller.MainHero();
    auto* Mode=Controller.GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Hero || !Hero->Ally() || !Mode || !Mode->InStreet()) { return Finish(false,TEXT("World or ownership")); }
    auto* Stats=Hero->Stats();
    auto* Ally=Hero->Ally();
    auto* Enemy=Mode->Opponent();
    const auto State=Mode->State();
    const int Stage=Mode->Stage();
    const FVector P=Hero->GetActorLocation();
    const bool Driven=Ally->Driven();
    const bool Ready=Ally->Presence()==ELQPresence::Manifest;
    const double D=Enemy?FVector::Dist2D(P,Enemy->GetActorLocation()):0;
    auto Key=[&](FName Name,bool Down)
    {
        if (Held.Contains(Name)==Down) { return; }
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(FKey(Name),Down?IE_Pressed:IE_Released,Down?1.f:0.f));
        if (Down) { Held.Add(Name); } else { Held.Remove(Name); }
    };
    auto Shot=[&](int Number)
    {
        if (!Shots.Contains(Number) && FParse::Param(FCommandLine::Get(),TEXT("LingQiCapture")))
        {
            Shots.Add(Number);
            FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("LingQi-%d.png"),Number),false,false);
        }
    };
    if (Frame%120==0)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_BOND frame=%d stage=%d player=%.0f spirit=%.0f hp=%.0f mana=%.0f charge=%.0f d=%.0f target=%.0f"),
            Frame,Stage,P.X,Ally->GetActorLocation().X,Stats->Health(),Stats->Spirit(),Stats->Resonance(),D,Enemy?Enemy->Stats()->Health():0.f);
    }
    bool Move=false,Run=false,Light=false,Heavy=false,Guard=false,Seal=false,Call=false,Swap=false;
    bool Blade=false,Mountain=false,Pair=false,Fuse=false,Order=false;
    if (Frame<1780)
    {
        Call=Frame==55;
        Mountain=Frame==160;
        Swap=Frame==171 || Frame==177 || Frame==248 || Frame==296 || Frame==338 || Frame==380;
        Move=Frame>183 && Frame<244;
        Guard=Frame>=199 && Frame<218;
        if (Frame==210)
        {
            if (!Ready || !Driven || !Ally->HeavySpirit() || Controller.GetViewTarget()!=Ally)
            { return Finish(false,TEXT("Profile, buffered Z or giant camera")); }
            if (!FMath::IsNearlyEqual(Ally->Intercept(50),4.f,.05f) || Ally->Vitality()>=Ally->VitalityLimit())
            { return Finish(false,TEXT("Brace and separate health")); }
            Shot(5001);
        }
        if (Frame==246 && (P.X<18 || Ally->GetActorLocation().X<258))
        { return Finish(false,TEXT("W or AI follow")); }
        if ((Frame==287 || Frame==375) && (Driven || Controller.GetViewTarget()!=Hero))
        { return Finish(false,TEXT("Return camera")); }
        if ((Frame==335 || Frame==420) && !Driven) { return Finish(false,TEXT("Repeated Z")); }
        if (Frame==425) { Stats->UseSpirit(Stats->Spirit()); }
        if (Frame==435 && (Driven || Ally->Summoned())) { return Finish(false,TEXT("Depletion")); }
        Blade=Frame==488;
        Fuse=Frame==500 || Frame==540;
        if (Frame==525)
        {
            if (Ally->FusionLeft()>0 || Ally->HeavySpirit() || Ally->Vitality()!=Ally->VitalityLimit())
            { return Finish(false,TEXT("Low resonance lockout or independent health")); }
            Stats->AddResonance(100);
        }
        if (Frame==570)
        {
            if (Ally->FusionLeft()<19 || Ally->Outgoing()<1.8f || Stats->Resonance()>0 || Driven)
            { return Finish(false,TEXT("Fusion start")); }
            Shot(5002);
        }
        if (Frame==1725 && Ally->FusionLeft()<=0) { return Finish(false,TEXT("Premature fusion exit")); }
        if (Frame==1760)
        {
            if (Ally->FusionLeft()>0 || Ally->Outgoing()!=1 || Driven || !Ally->IsHidden())
            { return Finish(false,TEXT("Fusion restoration")); }
            Stats->RestoreSpirit(100);
        }
    }
    else if (Mode->Finished())
    {
        return Finish(bRescueTested && bKilled && FusionAt>0 && Ally->PairedHits()>0 && Ally->PilotHits()>0 &&
            Ally->SyncHits()>0 && bAI && !Driven && Ally->FusionLeft()<=0 && Stats->Health()>0,
            TEXT("Two spirits, Z cycles, camera, move, guard, AI, drain, sync, R, X, rescue, retry, seal"));
    }
    else if (State==ELQDuel::Training)
    {
        if (Driven || Ally->FusionLeft()>0) { return Finish(false,TEXT("Encounter teardown")); }
        Move=Run=true;
        if (Stage==1) { Mountain=!Ally->HeavySpirit(); }
        if (Stage==2) { Blade=Ally->HeavySpirit(); }
        if (Stage==3 && Mode->CanSeal(Hero)) { Move=Run=false; Seal=true; }
    }
    else if (State==ELQDuel::Victory)
    {
        if (Driven || (Stage==0 && (!Ally->PairedHits() || !Ally->SyncHits())) ||
            (Stage==1 && (!bAI || !Ally->PilotHits())))
        { return Finish(false,TEXT("Victory handoff or missing shared attacks")); }
    }
    else if (State==ELQDuel::Defeat)
    {
        if (Stage!=2 || !bRescueTested || Driven) { return Finish(false,TEXT("Unexpected defeat")); }
        bKilled=true;
    }
    else if (State==ELQDuel::Active && Enemy)
    {
        if (Hero->FocusTarget()!=Enemy) { return Finish(false,TEXT("Lost target")); }
        if (Stage==0)
        {
            Call=!Ally->Summoned() && D<1020;
            Move=D>121;
            if (Ready && D<145)
            {
                Light=Ally->PassiveHits()>0 && Stats->Swings()==0 && Frame%6==0;
                Pair=Ally->SyncHits()>0 && Stats->Resonance()>=40 && Frame%5==0;
                if (Ally->SyncHits()) { Shot(5003); }
            }
        }
        else if (Stage==1)
        {
            Call=!Ally->Summoned();
            if (!Driven)
            {
                Move=D>126;
                Run=D>260;
                Swap=Ready && D<340;
            }
            else
            {
                if (!ManualAt) { ManualAt=Frame; }
                const int Age=Frame-ManualAt;
                if (Stats->Swings()>0) { bAI=true; }
                const double Distance=FVector::Dist2D(Enemy->GetActorLocation(),Ally->GetActorLocation());
                Move=Distance>311;
                if (Age>=36) { Shot(5004); }
                Heavy=Age>50 && bAI && Distance<430 && Frame%13==0;
            }
        }
        else if (!bKilled)
        {
            Call=!Ally->Summoned() && !SaveAt;
            Move=D>401 && !SaveAt;
            if (Ready && !SaveAt)
            {
                SaveAt=Frame;
                Stats->Receive(Enemy,400);
                if (!Ally->Saved() || Stats->Health()!=Stats->MaxHealth()*.35f ||
                    UGameplayStatics::GetGlobalTimeDilation(Hero)>.4f)
                { return Finish(false,TEXT("Rescue failed")); }
                bRescueTested=true;
            }
            if (SaveAt && Frame==SaveAt+10) { Shot(5005); }
            if (SaveAt && Frame==SaveAt+60 && UGameplayStatics::GetGlobalTimeDilation(Hero)<.99f)
            { return Finish(false,TEXT("Slow motion not restored")); }
            if (SaveAt && Frame==SaveAt+160)
            {
                Stats->Receive(Enemy,400);
                if (Stats->Health()>0) { return Finish(false,TEXT("Rescue repeated")); }
            }
        }
        else
        {
            if (!FusionAt)
            {
                if (Ally->Saved()) { return Finish(false,TEXT("Rescue not reset")); }
                Stats->AddResonance(100);
                Fuse=true;
                FusionAt=Frame;
            }
            if (Frame==FusionAt+40 && Ally->FusionLeft()<=0) { return Finish(false,TEXT("Retry fusion")); }
            Move=D>120;
            Run=D>620;
            if (D<162)
            {
                Shot(5006);
                Heavy=Enemy->Stats()->ArmorLeft()>0 && Frame%14==0;
                Light=Enemy->Stats()->ArmorLeft()==0 && Frame%15==0;
            }
        }
    }
    Key(Keys.Forward,Move); Key(Keys.Run,Run); Key(Keys.Light,Light); Key(Keys.Heavy,Heavy);
    Key(Keys.Interact,Seal); Key(Keys.Guard,Guard); Key(Keys.Summon,Call); Key(Keys.Order,Order);
    Key(Keys.Switch,Swap); Key(Keys.Blade,Blade); Key(Keys.Mountain,Mountain); Key(Keys.Pair,Pair); Key(Keys.Fuse,Fuse);
}
#endif
