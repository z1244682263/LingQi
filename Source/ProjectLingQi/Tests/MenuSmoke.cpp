#include "Tests/MenuSmoke.h"
#if !UE_BUILD_SHIPPING
#include "Core/LQPlayerController.h"
#include "Core/LQGameMode.h"
#include "Core/LQContract.h"
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "AI/LQRevenant.h"
#include "World/LQOldStreet.h"
#include "Engine/World.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

void FLQMenuSmoke::Finish(bool Ok,const TCHAR* Reason)
{
    if (Ok) { UE_LOG(LogTemp,Display,TEXT("LQ_MENU PASS %s"),Reason); }
    else { UE_LOG(LogTemp,Error,TEXT("LQ_MENU FAIL frame=%d %s"),Frame,Reason); }
    Frame=-1;
    FPlatformMisc::RequestExitWithStatus(false,Ok?0:1,TEXT("LingQi menu regression"));
}

void FLQMenuSmoke::Step(ALQPlayerController& PC)
{
    if (Frame<0 || ++Frame<35) { return; }
    auto* Mode=PC.GetWorld()->GetAuthGameMode<ALQGameMode>();
    auto* Hero=PC.MainHero();
    if (!Mode || !Hero || !Mode->Profile() || Mode->SaveError() || !Mode->SlotName.StartsWith(TEXT("LingQi_QA_")))
    { return Finish(false,TEXT("No isolated profile")); }
    if (Frame>1800) { return Finish(false,TEXT("Timeout")); }
    const auto* Profile=Mode->Profile();
    auto Hold=[&](FKey Key,bool Down)
    {
        if (Held.Contains(Key.GetFName())==Down) { return; }
        PC.InputKey(FInputKeyEventArgs::CreateSimulated(Key,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
        if (Down) { Held.Add(Key.GetFName()); } else { Held.Remove(Key.GetFName()); }
    };
    auto Tap=[&](FKey Key) { Hold(Key,true); Hold(Key,false); };
    auto Capture=[](int Index)
    {
        if (FParse::Param(FCommandLine::Get(),TEXT("LingQiCapture")))
        { FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("LingQi-%d.png"),Index),false,false); }
    };
    if (Frame==36)
    {
        if (PC.Page()!=ELQPanel::Title || !UGameplayStatics::IsGamePaused(Hero) || PC.Selection()!=1)
        { return Finish(false,TEXT("Cold start")); }
        Capture(8001);
    }
    if (Frame==40) { Tap(EKeys::Down); Tap(EKeys::Down); Tap(EKeys::Enter); }
    if (Frame==44)
    {
        if (PC.Page()!=ELQPanel::Settings) { return Finish(false,TEXT("Settings")); }
        Tap(EKeys::Left); Tap(EKeys::Down); Tap(EKeys::Right); Tap(EKeys::Down); Tap(EKeys::Right);
        Tap(EKeys::Down); Tap(EKeys::Right); Tap(EKeys::Down); Tap(EKeys::Right); Tap(EKeys::Down);
        Tap(EKeys::Right); Tap(EKeys::Right); Tap(EKeys::Right);
        Capture(8002);
    }
    if (Frame==51)
    {
        Tap(EKeys::Escape);
        if (PC.Page()!=ELQPanel::Title || !PC.Swapped() || Profile->Sound!=5 || Profile->Sensitivity!=6 ||
            Profile->bDynamicFov || !Profile->bInvert || Profile->Quality!=2)
        { return Finish(false,TEXT("Settings apply")); }
    }
    if (Frame==60) { Tap(EKeys::Enter); }
    if (Frame==72)
    {
        if (PC.Page()!=ELQPanel::Closed || UGameplayStatics::IsGamePaused(Hero) || Profile->Auto.Section!=0)
        { return Finish(false,TEXT("New journey")); }
    }
    if (Frame==73)
    {
        Tap(EKeys::Tab); Tap(EKeys::Down); Tap(EKeys::Enter);
        if (PC.Page()!=ELQPanel::Spirits || PC.Note().IsEmpty()) { return Finish(false,TEXT("Locked profile")); }
        Capture(8004);
    }
    if (Frame==79) { Tap(EKeys::Tab); }
    if (Frame<80) { return; }
    if (!PausedAt)
    {
        auto* Enemy=Mode->Opponent();
        const bool Move=!Enemy || FVector::Dist2D(Enemy->GetActorLocation(),Hero->GetActorLocation())>123.;
        Hold(EKeys::W,Move);
        Hold(EKeys::LeftShift,Move && !Enemy);
        Hold(EKeys::LeftMouseButton,Enemy && !Move && Frame%17==0);
        if (Mode->Stage()==1 && Hero->GetActorLocation().X>5330)
        {
            Hold(EKeys::W,false); Hold(EKeys::LeftShift,false); Hold(EKeys::LeftMouseButton,false);
            Tap(EKeys::Escape);
            PausedAt=Frame;
        }
        return;
    }
    const int Age=Frame-PausedAt;
    if (Age==4)
    {
        if (PC.Page()!=ELQPanel::Pause || Profile->Auto.Section!=1)
        { return Finish(false,TEXT("Pause or autosave")); }
        WorldTime=PC.GetWorld()->GetTimeSeconds();
        Tap(EKeys::Down); Tap(EKeys::Enter);
        Capture(8003);
    }
    if (Age==16)
    {
        if (!Profile->Manual.Exists() || Profile->Manual.Section!=1 || PC.GetWorld()->GetTimeSeconds()!=WorldTime)
        { return Finish(false,TEXT("Manual save or frozen clock")); }
        Tap(EKeys::Down); Tap(EKeys::Down); Tap(EKeys::Down); Tap(EKeys::Enter);
        if (PC.Page()!=ELQPanel::Title || PC.Selection()!=0) { return Finish(false,TEXT("Title")); }
        Tap(EKeys::Enter);
    }
    if (Age==19)
    {
        if (PC.Page()!=ELQPanel::Closed || FMath::Abs(Hero->GetActorLocation().X-LQStreet::Checkpoint[1])>20)
        { return Finish(false,TEXT("Continue")); }
        Tap(EKeys::Escape); Tap(EKeys::Down); Tap(EKeys::Down); Tap(EKeys::Enter);
    }
    if (Age==23)
    {
        if (PC.Page()!=ELQPanel::Closed || UGameplayStatics::IsGamePaused(Hero) || Mode->Stage()!=1)
        { return Finish(false,TEXT("Manual load")); }
        auto* Invalid=NewObject<ULQContract>();
        Invalid->Revision=Profile->Revision+1;
        Invalid->Manual.Section=808;
        const auto Name=Mode->SlotName;
        if (!UGameplayStatics::SaveGameToSlot(Invalid,Mode->LastSlot,0)) { return Finish(false,TEXT("Bad save fixture")); }
        Mode->ReadLatest();
        const auto* Good=Mode->Profile();
        const bool Ok=Good && Good!=Profile && Good->Valid() && Good->Revision==Profile->Revision-1 &&
            Good->Auto.Section==1 && Good->Manual.Section==1 && Good->Sound==5 && Good->bSwap && Good->Quality==2;
        UGameplayStatics::DeleteGameInSlot(Name,0);
        UGameplayStatics::DeleteGameInSlot(Name+TEXT("_B"),0);
        return Finish(Ok,TEXT("Title, controls, sound, quality, pause, autosave, manual, continue, disk fallback"));
    }
}
#endif
