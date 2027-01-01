#include "UI/LQTrainingHUD.h"

#include "Characters/LQHero.h"
#include "AI/LQRevenant.h"
#include "Core/LQGameMode.h"
#include "Core/LQPlayerController.h"
#include "Combat/LQCombatComponent.h"
#include "World/LQTrainingDummy.h"
#include "World/LQOldStreet.h"
#include "Guardian/LQGuardian.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"

namespace
{
const FLinearColor Ink(.008f,.011f,.02f,.87f);
const FLinearColor Gilt(1,.63f,.21f);
const FLinearColor Parchment(1,.93f,.75f);
const FLinearColor Vermilion(.94f,.064f,.034f);
const FLinearColor StaminaColor(.16f,.84f,.47f);
const FLinearColor SpiritBlue(.10f,.55f,1.f);
}

void ALQTrainingHUD::Label(const FString& Value,float X,float Y,float Size,FLinearColor Color,float Anchor)
{
    UFont* Font = GEngine->GetMediumFont();
    float Width = 0, Height = 0;
    const float Scale = Unit * Size;
    GetTextSize(Value,Width,Height,Font,Scale);
    X -= Width*Anchor;
    Y -= Height*.5f;
    DrawText(Value,Ink,X+Unit,Y+1.5f*Unit,Font,Scale);
    DrawText(Value,Color,X,Y,Font,Scale);
}

void ALQTrainingHUD::Bar(float X,float Y,float Width,float Height,float Fraction,FLinearColor Tint)
{
    DrawRect(Ink,X-2*Unit,Y-2*Unit,Width+4*Unit,Height+4*Unit);
    const float Fill = FMath::Clamp(Fraction,0.f,1.f)*Width;
    if (Fill<=0) { return; }
    DrawRect(Tint,X,Y,Fill,Height);
    DrawRect(FLinearColor(1,.96f,.8f,.4f),X,Y,Fill,Unit);
}

void ALQTrainingHUD::Diamond(float X,float Y,float Radius,FLinearColor Tint)
{
    for (int A : {-1,1})
    {
        for (int B : {-1,1}) { DrawLine(X+A*Radius,Y,X,Y+B*Radius,Tint,Unit*1.8f); }
    }
}

void ALQTrainingHUD::DrawHUD()
{
    Super::DrawHUD();
#if !UE_BUILD_SHIPPING
    if (FParse::Param(FCommandLine::Get(),TEXT("LingQiTour"))) { return; }
#endif
    if (!Canvas || !PlayerOwner || !GEngine) { return; }
    auto* PC=Cast<ALQPlayerController>(PlayerOwner);
    auto* Hero=PC?PC->MainHero():nullptr;
    if (!Hero) { return; }
    auto* Stats = Hero->Stats();
    const float W = Canvas->SizeX, H = Canvas->SizeY;
    Unit = FMath::Min(W/1280.f,H/720.f);
    const float S = Unit;
    if (PC->Page()!=ELQPanel::Closed)
    {
        DrawMenu(*PC,W,H);
        return;
    }
    DrawRect(Ink,30*S,30*S,310*S,93*S);
    DrawRect(Gilt,30*S,30*S,3*S,93*S);
    Diamond(74*S,76*S,31*S,Gilt);
    Diamond(74*S,76*S,26*S,FLinearColor(.48f,.20f,.046f));
    Label(FString::FromInt(FMath::RoundToInt(Stats->Resonance())),74*S,75*S,1.32f,Parchment,.5f);
    Label(TEXT("共鸣"),74*S,113*S,.75f,Gilt,.5f);
    auto Row = [&](float Y,const TCHAR* Name,float Value,float Max,FLinearColor Tint)
    {
        Label(Name,118*S,Y*S,.9f,Parchment);
        Bar(155*S,(Y-3)*S,128*S,7*S,Value/FMath::Max(1.f,Max),Tint);
        Label(FString::FromInt(FMath::CeilToInt(Value)),325*S,Y*S,1.f,Parchment,1);
    };
    Row(52,TEXT("生命"),Stats->Health(),Stats->MaxHealth(),Vermilion);
    Row(77,TEXT("体力"),Stats->Energy(),Stats->MaxEnergy(),StaminaColor);
    Row(102,TEXT("灵力"),Stats->Spirit(),Stats->SpiritLimit(),SpiritBlue);

    DrawRect(Ink,W-195*S,30*S,165*S,42*S);
    DrawRect(Gilt,W-33*S,30*S,3*S,42*S);
    const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    const bool bStory=Mode && Mode->InStreet();
    const FVector Site=Hero->GetActorLocation();
    const TCHAR* Place=Site.X<LQStreet::StairX?TEXT("幽灯旧巷"):Site.X<LQStreet::Landing?TEXT("登山石阶"):TEXT("封槐台");
    Label(bStory?Place:TEXT("试剑庭"),W-177*S,50*S,1.12f,Parchment);
    if (bStory) { Label(TEXT("Tab    守护灵      Esc    暂停"),W-31*S,114*S,.83f,Parchment,1); }
    if (bStory && Mode->SaveError())
    { Label(TEXT("契约未能保存    当前进度仅本次有效"),W*.5f,H-18*S,.9f,Vermilion,.5f); }
    if (bStory && Mode->Finished())
    {
        const bool Proof=Mode->MaySign();
        const bool Failed=Mode->TrialFailed();
        const bool Signed=Mode->MountainRank()>0;
        DrawRect(Ink,W*.5f-275*S,H*.42f-106*S,550*S,212*S);
        DrawRect(Gilt,W*.5f-275*S,H*.42f-106*S,550*S,2*S);
        Label(TEXT("第一关    幽灯旧巷    /    封槐台"),W*.5f,H*.42f-79*S,1.03f,Parchment,.5f);
        Label(Proof?TEXT("镇岳认可了你的实力"):Failed?TEXT("试炼未过"):Signed?TEXT("契约已成    镇岳"):TEXT("古槐已封    获得镇山印"),
            W*.5f,H*.42f-39*S,1.75f,Gilt,.5f);
        Label(Signed?FString::Printf(TEXT("羁绊 %d 级    携镇岳战胜不同对手提升羁绊"),Mode->MountainRank()):
            FString(TEXT("镇岳曾为守城孤身断后，至今仍被困在阎烈的战阵中。")),W*.5f,H*.42f+2*S,1.f,Parchment,.5f);
        Label(Proof?TEXT("F    签订契约，解锁镇岳"):TEXT("T    挑战葬魂将军 · 阎烈"),W*.5f,H*.42f+43*S,1.19f,Gilt,.5f);
        Label(Proof?TEXT("镇岳能代受伤害，以震击打断敌人"):TEXT("F    从头挑战第一关"),W*.5f,H*.42f+78*S,.96f,Parchment,.5f);
        return;
    }
    if (bStory && Mode->CanTrial())
    {
        Label(Mode->MaySign()?TEXT("F    签约镇岳"):TEXT("T    前往封槐台试炼"),W-31*S,91*S,.96f,Gilt,1);
    }
    const auto State=Mode ? Mode->State() : ELQDuel::Training;
    auto* Enemy=Mode ? Mode->Opponent() : nullptr;
    Label(bStory ? TEXT("壹") : Enemy ? TEXT("对决") : TEXT("演武"),W-49*S,51*S,.92f,Gilt,1);
    if (const auto* Ally=Hero->Ally())
    {
        const bool Fused=Ally->FusionLeft()>0;
        const bool Manual=Ally->Driven();
        const FLinearColor Accent=Ally->HeavySpirit()?SpiritBlue:Vermilion;
        DrawRect(Ink,30*S,130*S,310*S,94*S);
        DrawRect(Accent,30*S,130*S,3*S,94*S);
        Label(Ally->Prompt(),44*S,145*S,.91f,Gilt);
        Label(FString::Printf(TEXT("羁绊 %d"),Ally->Bond()),325*S,145*S,.78f,Parchment,1);
        Bar(44*S,159*S,215*S,5*S,Ally->Vitality()/FMath::Max(1.f,Ally->VitalityLimit()),Accent);
        Label(FString::Printf(TEXT("灵体 %d"),FMath::CeilToInt(Ally->Vitality())),325*S,161*S,.8f,Parchment,1);
        if (Fused)
        {
            Label(Ally->HeavySpirit()?TEXT("重甲    大幅减伤"):TEXT("狂战    大幅增伤"),44*S,184*S,.95f,Gilt);
            Label(TEXT("融合期间由主角操控"),44*S,206*S,.85f,Parchment);
        }
        else
        {
            Label(Ally->Summoned()?TEXT("Q  收回"):TEXT("Q  召唤  18"),44*S,184*S,.9f,Parchment);
            const float Wait=Ally->CommandDelay();
            FString Command=Wait>0 ? FString::Printf(TEXT("E  冷却 %.1f 秒"),Wait) :
                !Ally->Summoned()?TEXT("E  破甲  22"):Ally->HeavySpirit()?TEXT("E  震击  16"):TEXT("E  裂魂斩  16");
            Label(Command,325*S,184*S,.9f,Wait>0?SpiritBlue:Parchment,1);
            Label(bStory && !Mode->MountainRank()?TEXT("1  玄戟    2  待签约"):TEXT("1  玄戟     2  镇岳"),44*S,207*S,.87f,Parchment);
            Label(Manual?TEXT("Z  切回主角"):TEXT("Z  操控守护灵"),325*S,207*S,.87f,Gilt,1);
            DrawRect(Ink,30*S,229*S,310*S,29*S);
            Label(TEXT("R  合击  40"),44*S,243*S,.86f,Ally->Summoned() && Stats->Resonance()>=40?Gilt:Parchment);
            Label(TEXT("X  融合  100"),325*S,243*S,.86f,Stats->Resonance()>=100?Gilt:Parchment,1);
        }
    }
    bool bCanDrill = false;
    float Warning = -1;
    auto Impact = [&](ULQCombatComponent* Victim, float X, float Y)
    {
        const float Since=Victim->SecondsSinceHit();
        if (Since<.72f)
        {
            const float Pop=1.65f+.6f*FMath::Max(0.f,1-Since*6);
            Label(FString::Printf(TEXT("-%.0f"),Victim->DamageTaken()),X+92*S,Y+(60-86*Since)*S,
                Pop,Victim->DamageTaken()>40 ? Gilt : Parchment,.5f);
        }
        if (Since<.18f)
        {
            const float Progress=Since/.18f;
            for (int I=0; I<10; ++I)
            {
                const float A=I*2.4f;
                const float DX=FMath::Cos(A)*S, DY=FMath::Sin(A)*S;
                const float Start=10+Progress*(45+I*2);
                const float End=Start+(1-Progress)*(I%2?34:17);
                DrawLine(X+Start*DX,Y+150*S+Start*DY,X+End*DX,Y+150*S+End*DY,I%2?Gilt:Parchment,2*S);
            }
        }
    };
    if (Enemy)
    {
        const auto* Foe=Enemy->Stats();
        DrawRect(Ink,W*.5f-171*S,30*S,342*S,47*S);
        Label(bStory && Mode->Stage()==2?TEXT("BOSS  缚虺将军"):Enemy->Title(),W*.5f-156*S,48*S,1.15f,Parchment);
        if (Enemy->Style()==ELQEnemyStyle::Armored || Enemy->Style()==ELQEnemyStyle::Serpent)
        {
            Label(Foe->ArmorLeft()>0 ? FString::Printf(TEXT("护甲  %d"),Foe->ArmorLeft()) : FString(TEXT("破甲")),
                W*.5f,48*S,1.f,Gilt,.5f);
        }
        Label(FString::Printf(TEXT("%.0f / %.0f"),Foe->Health(),Foe->MaxHealth()),W*.5f+156*S,48*S,1.f,Gilt,1);
        Bar(W*.5f-156*S,64*S,312*S,6*S,Foe->Health()/Foe->MaxHealth(),Vermilion);
        if (Mode->Trial())
        {
            Label(Enemy->Reinforced()?TEXT("贰    巨灵降阵"):TEXT("壹    连击突袭"),W*.5f,94*S,.99f,Gilt,.5f);
        }
        Warning=Enemy->Warning();
        FVector2D Point;
        if (PlayerOwner->ProjectWorldLocationToScreen(Enemy->GetActorLocation()+FVector(0,0,Enemy->Style()==ELQEnemyStyle::Serpent?194:129),Point,true))
        {
            if (Hero->FocusTarget()==Enemy && State==ELQDuel::Active)
            {
                Diamond(Point.X,Point.Y,12*S,Ink);
                Diamond(Point.X,Point.Y,10*S,Gilt);
                Diamond(Point.X,Point.Y,5*S,Parchment);
            }
            Impact(Enemy->Stats(),Point.X,Point.Y);
        }
        if (State==ELQDuel::Victory || State==ELQDuel::Defeat)
        {
            const bool bWon=State==ELQDuel::Victory;
            DrawRect(Ink,W*.5f-196*S,H*.27f-40*S,392*S,80*S);
            DrawRect(bWon?Gilt:Vermilion,W*.5f-196*S,H*.27f-40*S,392*S,2*S);
            Label(bWon?TEXT("挑战成功"):TEXT("战败"),W*.5f,H*.27f-10*S,1.86f,bWon?Gilt:Parchment,.5f);
            if (bStory)
            {
                if (Mode->Trial())
                {
                    Label(bWon?TEXT("试炼通过"):TEXT("按 T 可再次挑战"),W*.5f,H*.27f+19*S,1.f,Parchment,.5f);
                    return;
                }
                Label(bWon?TEXT("封锁解除    气血已回复"):TEXT("即将在本段起点复活"),W*.5f,H*.27f+19*S,1.f,Parchment,.5f);
                return;
            }
            Label(bWon?TEXT("即将返回试剑庭"):TEXT("即将在试剑庭复活"),W*.5f,H*.27f+19*S,1.f,Parchment,.5f);
            return;
        }
    }
    for (TActorIterator<ALQTrainingDummy> It(GetWorld()); It; ++It)
    {
        auto* Dummy = *It;
        if (Dummy->IsHidden()) { continue; }
        const bool bFocus = Hero->FocusTarget()==Dummy;
        const float Range = Hero->GetDistanceTo(Dummy);
        if (Range > 1800 && !bFocus) { continue; }
        auto* Target = Dummy->Stats();
        if (Range<Dummy->Reach() && Target->Health()>0 && (bFocus || !Hero->FocusTarget())) { bCanDrill=true; }
        Warning = FMath::Max(Warning,Dummy->Warning());
        FVector2D Pixel;
        if (!PlayerOwner->ProjectWorldLocationToScreen(Dummy->GetActorLocation()+FVector(0,0,128),Pixel,true)) { continue; }
        const float X = Pixel.X, Y = Pixel.Y;
        if (X<60*S || X>W-60*S || Y<45*S || Y>H-80*S) { continue; }
        const float Width = (bFocus ? 144.f : 108.f)*S;
        const float Age = Target->SecondsSinceHit();
        if (Age<.9f || bFocus || Range<660)
        {
            const FString Value = Target->Health()<=0 ? TEXT("复位中") :
                FString::Printf(TEXT("%.0f / %.0f"),Target->Health(),Target->MaxHealth());
            DrawRect(Ink,X-Width*.5f-2*S,Y-24*S,Width+4*S,23*S);
            Label(Value,X,Y-13*S,.92f,bFocus?Gilt:Parchment,.5f);
            Bar(X-Width*.5f,Y,Width,5*S,Target->Health()/Target->MaxHealth(),Vermilion);
        }
        if (bFocus)
        {
            Diamond(X,Y+25*S,11*S,Ink);
            Diamond(X,Y+25*S,9*S,Gilt);
            Diamond(X,Y+25*S,4*S,Parchment);
        }
        Impact(Target,X,Y);
    }
    if (Stats->Combo()>1)
    {
        Label(FString::Printf(TEXT("%d  段"),Stats->Combo()),W-60*S,H*.46f,1.7f,Gilt,1);
    }
    if (Warning>=0)
    {
        DrawRect(Ink,W*.5f-104*S,H-104*S,208*S,45*S);
        Label(Enemy && Enemy->Coiling()?(Mode->Trial()?TEXT("震击    闪出红圈"):TEXT("蛇袭    闪出红圈")):TEXT("来袭"),W*.5f,H-89*S,1.1f,Parchment,.5f);
        Bar(W*.5f-92*S,H-73*S,184*S,6*S,Warning,Warning>.79f ? Gilt : Vermilion);
    }
    else if (Stats->ResponseAge()<.8f || Stats->Health()<=0 || Stats->IsGuarding())
    {
        FString Message = TEXT("格挡架势");
        if (Stats->Health()<=0) { Message=TEXT("调息中"); }
        else if (Stats->ResponseAge()<.8f)
        {
            switch (Stats->Response())
            {
            case ELQResponse::Guard: Message=TEXT("格挡"); break;
            case ELQResponse::Parry: Message=TEXT("精准弹反"); break;
            case ELQResponse::Evade: Message=TEXT("完美闪避"); break;
            case ELQResponse::Broken: Message=TEXT("破防"); break;
            default: Message=FString::Printf(TEXT("受击    -%.0f"),Stats->DamageTaken()); break;
            }
        }
        DrawRect(Ink,W*.5f-89*S,H-98*S,178*S,39*S);
        Label(Message,W*.5f,H-79*S,1.3f,Gilt,.5f);
    }
    const FString Roll=PC->Swapped()?TEXT("C  闪避     空格  跳跃"):TEXT("空格  闪避     C  跳跃");
    const FString Training = bCanDrill ? TEXT("F  引招     Ctrl  格挡 / 弹反     空格  闪避") :
        FString(TEXT("WASD  移动     Shift  奔跑     "))+Roll;
    DrawRect(Ink,30*S,H-82*S,366*S,51*S);
    DrawRect(Gilt,30*S,H-82*S,3*S,51*S);
    const bool Pilot=Hero->Ally() && Hero->Ally()->Driven();
    Label(Pilot?TEXT("左键  横扫     右键  重击  7     Ctrl  强力格挡"):bStory?TEXT("左键  轻击     右键  重击     中键  切换锁定"):TEXT("左键  轻击     右键  重击     中键  锁定     滚轮  切换"),46*S,H-68*S,.89f,Parchment);
    Label(Pilot?TEXT("WASD  移动     Shift  奔跑     Z  切回主角"):Enemy ? FString(TEXT("Ctrl  格挡 / 弹反     "))+Roll : Training,
        46*S,H-45*S,.89f,bCanDrill ? Gilt : Parchment);
    if (bStory)
    {
        const int32 Stage=Mode->Stage();
        const bool bNear=Mode->CanSeal(Hero);
        using namespace LQStreet;
        double GoalX=Stage==3?Shrine:Trigger[Stage];
        FString Task;
        if (Stage==0 && Site.X<GateX) { GoalX=GateX; Task=TEXT("穿过镇魂街大门"); }
        else if (Stage==0) { Task=TEXT("进入长街，调查亡灵踪迹"); }
        else if (Stage==1) { Task=TEXT("沿地裂前行，清除亡灵"); }
        else if (Stage==2 && Site.X<StairX) { GoalX=StairX; Task=TEXT("前往石阶入口"); }
        else if (Stage==2 && Site.X<Landing) { GoalX=Landing; Task=TEXT("登上石阶"); }
        else if (Stage==2) { Task=TEXT("靠近灵槐树"); }
        else { Task=TEXT("进入灵槐树下的金色阵纹"); }
        const FVector Goal(GoalX,0,GoalX>=Landing?Top:0);
        const double Dist=FVector::Dist2D(Site,Goal)*.01;
        if (Enemy)
        {
            Task=Stage==2?TEXT("重击破甲，击败缚虺将军"):
                Mode->SecondOpponent()?TEXT("击败亡灵小队，注意飞弹"):
                Enemy->Style()==ELQEnemyStyle::Ranged?TEXT("躲开飞弹，近身击败术士"):TEXT("击败执刃亡灵");
        }
        if (!Enemy && !bNear && !Mode->Finished() && !Mode->Trial())
        {
            FVector2D Pixel;
            const bool Visible=PC->ProjectWorldLocationToScreen(Goal+FVector(0,0,180),Pixel);
            const double Side=FVector::DotProduct(Goal-Site,FRotationMatrix(PC->GetControlRotation()).GetUnitAxis(EAxis::Y));
            const bool Edge=!Visible || Pixel.X<70*S || Pixel.X>W-70*S;
            const float PX=Edge?(Side<0?65*S:W-65*S):float(Pixel.X);
            const float PY=Edge?H*.46f:FMath::Clamp(float(Pixel.Y),H*.25f,H*.34f);
            DrawRect(Ink,PX-38*S,PY-43*S,76*S,23*S);
            Label(FString::Printf(TEXT("%.0f 米"),Dist),PX,PY-32*S,.94f,Gilt,.5f);
            Diamond(PX,PY,13*S,Ink);
            Diamond(PX,PY,11*S,Gilt);
            Diamond(PX,PY,4*S,Gilt);
            const FVector2D Dir=Edge?FVector2D(Side<0?-1:1,0):FVector2D(0,1);
            for(int K:{-1,1})
            {
                const FVector2D A=FVector2D(PX,PY)+Dir*23*S;
                const FVector2D B=A-Dir*8*S+FVector2D(-Dir.Y,Dir.X)*K*9*S;
                DrawLine(A.X,A.Y,B.X,B.Y,Gilt,2*S);
            }
        }
        if (auto* Other=Mode->SecondOpponent())
        {
            FVector2D At;
            if(PC->ProjectWorldLocationToScreen(Other->GetActorLocation()+FVector(0,0,131),At))
            {
                Bar(At.X-40*S,At.Y,80*S,4*S,Other->Stats()->Health()/Other->Stats()->MaxHealth(),Vermilion);
                Label(Other->Title(),At.X,At.Y-14*S,.88f,Parchment,.5f);
            }
        }
        if (Mode->Trial()) { Task=Enemy && Enemy->Reinforced()?TEXT("避开震击，击败阎烈"):TEXT("打断阎烈的连击"); }
        else if (bNear) { Task=TEXT("F    封印古槐"); }
        else if (!Enemy) { Task+=FString::Printf(TEXT("    %.0f 米"),Dist); }
        DrawRect(Ink,W-310*S,H-82*S,280*S,51*S);
        DrawRect(Gilt,W-33*S,H-82*S,3*S,51*S);
        Label(Mode->Trial()?FString(TEXT("镇岳试炼    封槐台")):FString::Printf(TEXT("第一关    破除封锁    %d / 3"),Stage),W-49*S,H-68*S,.85f,Gilt,1);
        Label(Task,W-49*S,H-45*S,1.04f,bNear?Gilt:Parchment,1);
    }
    else if (!Enemy)
    {
        DrawRect(Ink,W-390*S,H-82*S,360*S,51*S);
        Label(TEXT("单人挑战"),W-372*S,H-68*S,.87f,Gilt);
        Label(TEXT("T  执刃亡灵      Y  引魂术士      U  铁甲卫"),W-372*S,H-45*S,1.02f,Parchment);
    }
}
