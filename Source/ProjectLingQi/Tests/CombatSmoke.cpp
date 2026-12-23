#include "Tests/CombatSmoke.h"

#if !UE_BUILD_SHIPPING
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "World/LQTrainingDummy.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

void FLQCombatSmoke::Finish(bool bPass, const TCHAR* Detail)
{
    if (bPass) { UE_LOG(LogTemp, Display, TEXT("LQ_COMBAT PASS %s"), Detail); }
    else { UE_LOG(LogTemp, Error, TEXT("LQ_COMBAT FAIL frame=%d %s"), Frame, Detail); }
    Frame = -1;
    FPlatformMisc::RequestExitWithStatus(false, bPass ? 0 : 1, TEXT("LingQi combat smoke"));
}

void FLQCombatSmoke::Step(APlayerController& Controller, const FKeysToTest& Keys)
{
    if (Frame < 0 || ++Frame < 35) { return; }
    auto* Hero = Cast<ALQHero>(Controller.GetPawn());
    if (!Hero) { return Finish(false,TEXT("No controlled hero")); }
    if (Frame == 35)
    {
        for (TActorIterator<ALQTrainingDummy> It(Hero->GetWorld()); It; ++It)
        {
            if (It->GetActorLocation().Y>0) { Target=*It; } else { Other=*It; }
        }
    }
    if (!Target.IsValid() || !Other.IsValid()) { return Finish(false,TEXT("Missing targets")); }
    const FVector ToTarget = Target->GetActorLocation()-Hero->GetActorLocation();
    auto* Victim = Target->Stats();
    auto* Player = Hero->Stats();
    if (Other->Stats()->Hits() != 0) { return Finish(false,TEXT("Out of range target hit")); }
    auto Hold = [&](FName Name, int32 Press, int32 Length=2)
    {
        if (Frame != Press && Frame != Press+Length) { return; }
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(FKey(Name),
            Frame==Press ? IE_Pressed : IE_Released, Frame==Press ? 1.f : 0.f));
    };
    auto Check = [&](int32 Count, float HP)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_COMBAT f=%d range=%.1f swings=%d hits=%d hp=%.1f stamina=%.1f"),
            Frame,ToTarget.Size2D(),Player->Swings(),Victim->Hits(),Victim->Health(),Player->Energy());
        return Victim->Hits()==Count && FMath::IsNearlyEqual(Victim->Health(),HP,.01f);
    };
    if (FParse::Param(FCommandLine::Get(),TEXT("LingQiCapture")) &&
        (Frame == 36 || Frame == 176 || Frame == 374 || Frame == 1042 || Frame == 1160))
    {
        FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("LingQi-%d.png"),Frame),false,false);
    }
    Hold(Keys.Light,40);
    if (Frame==95)
    {
        if (Player->Swings()!=1 || !Check(0,400)) { return Finish(false,TEXT("Miss at range")); }
        Controller.SetControlRotation(FRotator(-12,ToTarget.Rotation().Yaw,0));
    }
    Hold(Keys.Forward,98,46);
    Hold(Keys.Light,160,60);
    if (Frame==165 && !Check(0,400)) { return Finish(false,TEXT("Damage before active window")); }
    if (Frame==225 && (!Check(1,376) || Player->Swings()!=2))
    { return Finish(false,TEXT("Hold retrigger or repeated contact")); }
    Hold(Keys.Heavy,228);
    if (Frame==265 && (!Check(2,316) || Player->Energy() > 76))
    { return Finish(false,TEXT("Heavy hit or resource cost")); }
    Hold(Keys.Light,300);
    Hold(Keys.Light,318);
    Hold(Keys.Heavy,340);
    if (Frame==405 && !Check(5,178)) { return Finish(false,TEXT("Light light heavy")); }
    for (int Press : {415,433,457,481}) { Hold(Keys.Light,Press); }
    if (Frame==540 && !Check(9,40)) { return Finish(false,TEXT("Four hit chain")); }
    Hold(Keys.Heavy,550);
    if (Frame==595 && (!Check(10,0) || Victim->DamageTaken()!=40))
    { return Finish(false,TEXT("Lethal hit clamp")); }
    if (Frame==780 && !Check(0,400)) { return Finish(false,TEXT("Reset")); }
    Hold(Keys.Lock,784);
    if (Frame==800 && Hero->FocusTarget()!=Target.Get()) { return Finish(false,TEXT("Lock nearest")); }
    Hold(Keys.Next,806);
    if (Frame==825 && Hero->FocusTarget()!=Other.Get()) { return Finish(false,TEXT("Switch target")); }
    Hold(Keys.Previous,835);
    if (Frame==860 && Hero->FocusTarget()!=Target.Get()) { return Finish(false,TEXT("Return to target")); }
    for (int Press : {900,1000,1100,1200}) { Hold(Keys.Interact,Press); }
    Hold(Keys.Guard,990,77);
    Hold(Keys.Guard,1148,15);
    Hold(Keys.Dodge,1248);
    if (Frame==965 || Frame==1065 || Frame==1165 || Frame==1265)
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_COMBAT defense frame=%d result=%d hp=%.1f stamina=%.1f charge=%.1f"),
            Frame,int32(Player->Response()),Player->Health(),Player->Energy(),Player->Resonance());
        if (Player->Health()!=172 || Player->Hits()!=1 || Player->ResponseAge()>.3f)
        { return Finish(false,TEXT("Training damage")); }
        if (Frame==965 && Player->Response()!=ELQResponse::Hit) { return Finish(false,TEXT("Open hit")); }
        if (Frame==1065 && (Player->Response()!=ELQResponse::Guard || Player->Energy()!=82))
        { return Finish(false,TEXT("Guard or guard cost")); }
        if (Frame==1165 && (Player->Response()!=ELQResponse::Parry || Player->Resonance()!=8))
        { return Finish(false,TEXT("Timed parry")); }
        if (Frame==1265 && (Player->Response()!=ELQResponse::Evade || Player->Resonance()!=13))
        { return Finish(false,TEXT("Invulnerable window")); }
    }
    Hold(Keys.Lock,1280);
    if (Frame==1300)
    {
        return Finish(!Hero->FocusTarget(),TEXT("Miss, timing, dedup, combo, reset, lock, guard, parry, evade, unlock"));
    }
}
#endif
