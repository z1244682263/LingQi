#include "Tests/GuardianSmoke.h"

#if !UE_BUILD_SHIPPING
#include "Characters/LQHero.h"
#include "Audio/LQSoundBank.h"
#include "Guardian/LQGuardian.h"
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

void FLQGuardianSmoke::Finish(bool bSuccess,const TCHAR* Message)
{
    if (bSuccess) { UE_LOG(LogTemp,Display,TEXT("LQ_GUARDIAN PASS %s"),Message); }
    else { UE_LOG(LogTemp,Error,TEXT("LQ_GUARDIAN FAIL frame=%d %s"),Frame,Message); }
    Frame=-1;
    FPlatformMisc::RequestExitWithStatus(false,bSuccess?0:1,TEXT("LingQi guardian test"));
}

void FLQGuardianSmoke::Step(APlayerController& Controller,const FKeys& Keys)
{
    if (Frame<0 || ++Frame<36) { return; }
    if (Frame>7200) { return Finish(false,TEXT("Timeout")); }
    auto* Hero=Cast<ALQHero>(Controller.GetPawn());
    auto* Mode=Controller.GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Hero || !Hero->Ally() || !Mode || !Mode->InStreet()) { return Finish(false,TEXT("World setup")); }
    auto* Ally=Hero->Ally();
    auto* Enemy=Mode->Opponent();
    const auto State=Mode->State();
    const int Stage=Mode->Stage();
    const FVector P=Hero->GetActorLocation();
    const float Mana=Hero->Stats()->Spirit();
    const auto Form=Ally->Presence();
    const double D=Enemy?FVector::Dist2D(P,Enemy->GetActorLocation()):0;
    auto Key=[&](FName Name,bool bDown)
    {
        if (Held.Contains(Name)==bDown) { return; }
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(FKey(Name),
            bDown?IE_Pressed:IE_Released,bDown?1.f:0.f));
        if (bDown) { Held.Add(Name); } else { Held.Remove(Name); }
    };
    static const bool bReel=FParse::Param(FCommandLine::Get(),TEXT("LingQiHighlights"));
    if (Frame==36 && (bReel || FParse::Param(FCommandLine::Get(),TEXT("LingQiVerifyAudio"))))
    { UE_LOG(LogTemp,Display,TEXT("LQ_REEL start=%llu"),GFrameCounter); }
    if (bReel && Frame%2==0 &&
        (Frame<=188 || (Frame>=2190 && Frame<2390) || (Frame>=2670 && Frame<=3080) ||
         (Frame>=3460 && Frame<=3800) || (Frame>=3860 && Frame<=4300) || Frame>=4390))
    {
        FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Reel-%05d.png"),Frame),false,false);
    }
    auto Shot=[&](int Index)
    {
        if (!bReel && !Shots.Contains(Index) && FParse::Param(FCommandLine::Get(),TEXT("LingQiCapture")))
        {
            Shots.Add(Index);
            FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("LingQi-%d.png"),Index),false,false);
        }
    };
    using FormType=ELQPresence;
    if (Mana<0 || Mana>Hero->Stats()->SpiritLimit() || State==ELQDuel::Defeat)
    { return Finish(false,TEXT("Mana or survival")); }
    if (Frame%180==0)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_GUARD frame=%d stage=%d x=%.0f hp=%.0f mana=%.1f form=%d d=%.1f foe=%.0f"),
            Frame,Stage,P.X,Hero->Stats()->Health(),Mana,int(Form),D,Enemy?Enemy->Stats()->Health():0.f);
    }
    bool Move=false, Run=false, Light=false, Heavy=false, Guard=false, Seal=false, Call=false, Order=false;
    if (Frame<2190)
    {
        if (Frame==42)
        {
            FVector Q;
            if (!Ally->Fits(FVector(0,-328,0),Q) || Ally->Fits(FVector(890,0,0),Q) ||
                Ally->Fits(FVector(-641,877,0),Q) || Ally->Fits(FVector(10630,0,636),Q) ||
                !Ally->Fits(FVector(14000,0,1600),Q))
            { return Finish(false,TEXT("Floor, lintel, corner, stairs or summit clearance")); }
        }
        Call=Frame==60 || Frame==66 || Frame==190 || Frame==205 || Frame==380 || Frame==1530;
        Order=Frame==350;
        if (Frame==88 && (Form!=FormType::Forming || Mana>82 || Mana<77)) { return Finish(false,TEXT("Call/debounce")); }
        if (Frame==109) { Shot(4000); }
        if (Frame==179)
        {
            if (Form!=FormType::Manifest || Ally->CameraMix()<.95f) { return Finish(false,TEXT("Manifest")); }
            Shot(4001);
        }
        if (Frame==229 && (Ally->Summoned() || Mana<73)) { return Finish(false,TEXT("Recall")); }
        if (Frame==367 && (Mana<98 || Ally->CommandDelay()>0)) { return Finish(false,TEXT("Regeneration or no-target cast")); }
        if (Frame==1450 && (!Ally->Summoned() || Mana>4)) { return Finish(false,TEXT("Upkeep")); }
        if (Frame==1545 && (Form!=FormType::Dormant || Mana>16)) { return Finish(false,TEXT("Out of spirit")); }
    }
    else if (Mode->Finished())
    {
        if (bReel && ++Ending<85) { return; }
        if (FParse::Param(FCommandLine::Get(),TEXT("LingQiVerifyAudio")))
        {
            auto* Audio=Mode->FindComponentByClass<ULQSoundBank>();
            if (!Audio || !Audio->TestedAll()) { return Finish(false,TEXT("Missing sound playback")); }
        }
        return Finish(bGatePassed && bFollow && bSmall && bBack && bCombined && bSummit && bClimbed &&
            Ally->PassiveHits()>0 && Ally->FullHits()>0 && Ally->WeaponHits()==1 && Form==FormType::Dormant,
            TEXT("Clearance, Q, drain, recovery, miss, partial hit, autonomous strike, E, shared kill, stairs, summit, seal"));
    }
    else if (State==ELQDuel::Training)
    {
        if (Stage==0)
        {
            if (Frame==2190) { Call=true; }
            if (P.X>1180 && !bGatePassed)
            {
                if (!Ally->Summoned()) { return Finish(false,TEXT("Companion lost at gate")); }
                bGatePassed=true;
                Call=true;
                UE_LOG(LogTemp,Display,TEXT("LQ_GUARD gate passed with companion"));
            }
        }
        if (Stage==1 && !bCombined) { return Finish(false,TEXT("Missing shared kill")); }
        Move=Run=true;
        if (Stage==2)
        {
            if (!RegainAt) { RegainAt=Frame; Call=true; }
            if (P.X>8100 && P.X<8990 && Ally->GetActorLocation().X>7850) { bFollow=true; }
            if (P.X>9800 && P.X<12100 && Form==FormType::Travelling) { bSmall=true; }
            if (bSmall && P.X>12600 && Form==FormType::Manifest) { bBack=true; }
            if (P.X>10400 && Form==FormType::Travelling) { Shot(4006); }
            if (P.X>12730 && P.X<13000) { bClimbed=P.Z>=1680; }
        }
        if (Stage==3 && Mode->CanSeal(Hero)) { Move=Run=false; Seal=true; }
    }
    else if (State==ELQDuel::Victory)
    {
        if (Stage==0)
        {
            bCombined=Ally->WeaponHits()==1 && Ally->FullHits()==1 && Ally->PassiveHits()>=1 &&
                Hero->Stats()->Swings()>0 && !Ally->Summoned();
        }
    }
    else if (State==ELQDuel::Active && Enemy)
    {
        if (!Stage)
        {
            Guard=true;
            if (!MissAt && D<865) { Order=true; MissAt=Frame; }
            if (MissAt && Frame==MissAt+50 && (Ally->WeaponHits()!=0 || Enemy->Stats()->Hits()!=0))
            { return Finish(false,TEXT("A moved target was hit")); }
            if (MissAt && !WeaponAt && Frame>MissAt+200 && D<180) { Order=true; WeaponAt=Frame; }
            if (WeaponAt)
            {
                const int Age=Frame-WeaponAt;
                if (Age==22) { Shot(4002); }
                if (Age==58 && Ally->WeaponHits()!=1) { return Finish(false,TEXT("Partial weapon")); }
                if (Age==72) { Call=true; }
                if (Age==75 && !Ally->Summoned()) { return Finish(false,TEXT("Call after weapon")); }
                if (Age==175) { Shot(4003); }
                if (!FullAt && Age>202 && Ally->PassiveHits()>0)
                { FullAt=Frame; Order=true; }
                if (FullAt && Frame==FullAt+26) { Shot(4004); }
                if (FullAt && Frame>FullAt+41)
                {
                    Guard=false;
                    Move=D>125;
                    Light=Frame%17==0;
                }
            }
        }
        else
        {
            Move=D>121;
            Run=D>618;
            if (D<159)
            {
                Heavy=Stage==2 && Enemy->Stats()->ArmorLeft()>0 && Frame%14==0;
                Light=!Heavy && Enemy->Stats()->ArmorLeft()==0 && Frame%18==0;
            }
            if (Stage==2)
            {
                if (bSmall && Form==FormType::Manifest) { bBack=true; }
                if (Form==FormType::Manifest && D<365)
                {
                    bSummit=true;
                    Shot(4005);
                    Order=Frame%19==0;
                }
                if (D<164 && Enemy->Coiling()) { Shot(4007); }
            }
        }
    }
    Key(Keys.Forward,Move);
    Key(Keys.Run,Run);
    Key(Keys.Guard,Guard);
    Key(Keys.Light,Light);
    Key(Keys.Heavy,Heavy);
    Key(Keys.Summon,Call);
    Key(Keys.Order,Order);
    Key(Keys.Interact,Seal);
}
#endif
