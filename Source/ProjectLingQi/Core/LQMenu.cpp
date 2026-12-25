#include "Core/LQPlayerController.h"
#include "Core/LQGameMode.h"
#include "Core/LQContract.h"
#include "Characters/LQHero.h"
#include "Guardian/LQGuardian.h"
#include "Audio/LQSoundBank.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "InputKeyEventArgs.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void ALQPlayerController::InitMenu()
{
    auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Mode || !Mode->Profile()) { return; }
#if !UE_BUILD_SHIPPING
    const TCHAR* Line=FCommandLine::Get();
    if (FParse::Param(Line,TEXT("LingQiTour")) || FParse::Param(Line,TEXT("LingQiGuardian")) || FParse::Param(Line,TEXT("LingQiLevel")) ||
        FParse::Param(Line,TEXT("LingQiBond")) || FParse::Param(Line,TEXT("LingQiTrial"))) { return; }
#endif
    ApplyPreferences(true);
    bTitlePending=true;
}

void ALQPlayerController::ApplyPreferences(bool Graphics)
{
    auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Mode || !Mode->Profile()) { return; }
    const auto* Data=Mode->Profile();
    LookSensitivity=.03f*Data->Sensitivity;
    bInvertPitch=Data->bInvert;
    bSwapActions=Data->bSwap;
    if (auto* Bank=Mode->FindComponentByClass<ULQSoundBank>()) { Bank->SetLevel(Data->Sound); }
    if (auto* Human=MainHero()) { Human->SetDynamicFov(Data->bDynamicFov); }
    if (Graphics && Data->Quality>=0 && GEngine && GEngine->GetGameUserSettings())
    {
        auto* User=GEngine->GetGameUserSettings();
        User->SetOverallScalabilityLevel(Data->Quality);
        User->ApplyNonResolutionSettings();
    }
}

void ALQPlayerController::OpenPanel(ELQPanel Page)
{
    if (Page==ELQPanel::Settings) { PreviousPanel=Panel; }
    const bool WasOpen=Panel!=ELQPanel::Closed;
    const bool Open=Page!=ELQPanel::Closed;
    Panel=Page;
    Choice=0;
    PanelNote.Reset();
    if (Page==ELQPanel::Title)
    {
        if (const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>(); Mode && Mode->Profile())
        { Choice=Mode->Profile()->Auto.Exists()?0:1; }
    }
    if (Page==ELQPanel::Spirits && MainHero() && MainHero()->Ally())
    { Choice=MainHero()->Ally()->HeavySpirit()?1:0; }
    if (WasOpen==Open) { return; }
    FlushPressedKeys();
    SetPause(Open);
    SetShowMouseCursor(Open);
    if (Open)
    {
        SetInputMode(FInputModeGameAndUI().SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock).SetHideCursorDuringCapture(false));
    }
    else { SetInputMode(FInputModeGameOnly()); }
}

TArray<FString> ALQPlayerController::PanelRows() const
{
    auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    const auto* Data=Mode?Mode->Profile():nullptr;
    if (!Data) { return {}; }
    if (Panel==ELQPanel::Spirits)
    {
        return {TEXT("玄戟      近战追击"),Data->bSigned?TEXT("镇岳      防御震击"):TEXT("镇岳      未签约"),TEXT("返回战斗")};
    }
    if (Panel==ELQPanel::Settings)
    {
        const TCHAR* Quality[]={TEXT("默认"),TEXT("低"),TEXT("中"),TEXT("高"),TEXT("极高")};
        return {
            FString::Printf(TEXT("音效音量                 %d"),Data->Sound),
            FString::Printf(TEXT("鼠标灵敏度             %d"),Data->Sensitivity),
            FString::Printf(TEXT("反转纵向视角         %s"),Data->bInvert?TEXT("开"):TEXT("关")),
            FString::Printf(TEXT("动态视野                 %s"),Data->bDynamicFov?TEXT("开"):TEXT("关")),
            Data->bSwap?TEXT("空格  跳跃        C  闪避"):TEXT("空格  闪避        C  跳跃"),
            FString::Printf(TEXT("画面质量                 %s"),Quality[Data->Quality+1]),
            TEXT("保存并返回")};
    }
    const FString Manual=FString::Printf(TEXT("读取手动存档    %s"),*Data->Manual.Place());
    if (Panel==ELQPanel::Title)
    {
        return {FString::Printf(TEXT("继续游戏    %s"),*Data->Auto.Place()),TEXT("从头挑战第一关"),Manual,
            TEXT("游戏设置"),TEXT("退出游戏")};
    }
    return {TEXT("继续战斗"),TEXT("保存当前关卡进度"),Manual,TEXT("游戏设置"),TEXT("返回标题"),TEXT("退出游戏")};
}

void ALQPlayerController::ActOnPanel(int Direction)
{
    auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    if (!Mode || !Mode->OptionsData()) { return; }
    auto* Data=Mode->OptionsData();
    auto* Human=MainHero();
    PanelNote.Reset();
    if (Panel==ELQPanel::Spirits)
    {
        if (Choice<2 && Human && Human->Ally())
        {
            if (Choice==1 && !Mode->MountainRank())
            { PanelNote=TEXT("封印古槐，按 T 挑战阎烈，胜利后按 F 签约"); return; }
            Human->Ally()->Choose(Choice);
            if (Human->Ally()->HeavySpirit()!=(Choice==1))
            { PanelNote=TEXT("暂时无法切灵，返回战斗后再试"); return; }
        }
        OpenPanel(ELQPanel::Closed);
        return;
    }
    if (Panel==ELQPanel::Settings)
    {
        switch (Choice)
        {
            case 0: Data->Sound=FMath::Clamp(Data->Sound+Direction,0,10); break;
            case 1: Data->Sensitivity=FMath::Clamp(Data->Sensitivity+Direction,1,10); break;
            case 2: Data->bInvert=!Data->bInvert; break;
            case 3: Data->bDynamicFov=!Data->bDynamicFov; break;
            case 4: Data->bSwap=!Data->bSwap; break;
            case 5: Data->Quality=FMath::Clamp(Data->Quality+Direction,0,3); break;
            default:
                Mode->SaveSettings();
                OpenPanel(PreviousPanel);
                PanelNote=Mode->SaveError()?TEXT("保存失败，设置仅本次有效"):TEXT("设置已保存");
                return;
        }
        ApplyPreferences(Choice==5);
        if (Choice==0) { ULQSoundBank::Emit(this,ELQCue::Foot); }
        return;
    }
    const bool Title=Panel==ELQPanel::Title;
    if (Choice==3) { OpenPanel(ELQPanel::Settings); return; }
    if (Choice==2 || (Title && Choice==0))
    {
        if (Mode->ResumeAt(Human,Choice==2?Data->Manual:Data->Auto)) { OpenPanel(ELQPanel::Closed); }
        else { PanelNote=TEXT("这里还没有存档"); }
        return;
    }
    if (Title && Choice==1)
    {
        FLQBookmark Start;
        Start.Section=0;
        if (Mode->ResumeAt(Human,Start)) { OpenPanel(ELQPanel::Closed); }
        return;
    }
    if (!Title && Choice==0) { OpenPanel(ELQPanel::Closed); return; }
    if (!Title && Choice==1)
    {
        PanelNote=Mode->WriteBookmark(Human,true)?TEXT("已保存本段起点和共鸣"):TEXT("未能保存，请检查磁盘");
        return;
    }
    if (!Title && Choice==4) { OpenPanel(ELQPanel::Title); return; }
    UKismetSystemLibrary::QuitGame(this,this,EQuitPreference::Quit,false);
}

bool ALQPlayerController::InputKey(const FInputKeyEventArgs& Params)
{
    if (FParse::Param(FCommandLine::Get(),TEXT("LingQiTour"))) { return Super::InputKey(Params); }
    const FKey Key=Params.Key;
    if (Key==EKeys::Tab && Params.Event==IE_Pressed)
    {
        auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
        if (Mode && Mode->InStreet() && IsLocalController())
        {
            if (Panel==ELQPanel::Spirits) { OpenPanel(ELQPanel::Closed); }
            else if (Panel==ELQPanel::Closed && !Mode->Finished()) { OpenPanel(ELQPanel::Spirits); }
            return true;
        }
    }
    if (Panel==ELQPanel::Closed)
    {
        if (Key==EKeys::Escape && Params.Event==IE_Pressed)
        {
            const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
            if (Mode && Mode->InStreet() && IsLocalController()) { OpenPanel(ELQPanel::Pause); return true; }
        }
        return Super::InputKey(Params);
    }
    if (Params.Event!=IE_Pressed) { return true; }
    const int Count=PanelRows().Num();
    if (Count==0) { return true; }
    if (Key==EKeys::Escape || Key==EKeys::RightMouseButton)
    {
        if (Panel==ELQPanel::Settings) { Choice=Count-1; ActOnPanel(1); }
        else if (Panel==ELQPanel::Pause || Panel==ELQPanel::Spirits) { OpenPanel(ELQPanel::Closed); }
    }
    else if (Key==EKeys::Up || Key==EKeys::W) { Choice=(Choice+Count-1)%Count; }
    else if (Key==EKeys::Down || Key==EKeys::S) { Choice=(Choice+1)%Count; }
    else if (Key==EKeys::Enter || Key==EKeys::SpaceBar) { ActOnPanel(1); }
    else if (Key==EKeys::LeftMouseButton) { ClickRow(Count); }
    else if (Panel==ELQPanel::Settings && Choice<Count-1)
    {
        if (Key==EKeys::Left || Key==EKeys::A) { ActOnPanel(-1); }
        else if (Key==EKeys::Right || Key==EKeys::D) { ActOnPanel(1); }
    }
    return true;
}

void ALQPlayerController::ClickRow(int Count)
{
    int W=0,H=0;
    float X=0,Y=0;
    GetViewportSize(W,H);
    if (!GetMousePosition(X,Y)) { return; }
    const float S=FMath::Min(W/1280.f,H/720.f);
    if (S<=0 || X<80*S || X>448*S) { return; }
    const int Index=FMath::FloorToInt(((Y-H*.5f)/S+113.f)/50.f);
    if (Index<0 || Index>=Count) { return; }
    Choice=Index;
    ActOnPanel(X<264*S?-1:1);
}
