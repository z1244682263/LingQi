#include "UI/LQTrainingHUD.h"

#include "Characters/LQHero.h"
#include "AI/LQRevenant.h"
#include "Core/LQGameMode.h"
#include "Combat/LQCombatComponent.h"
#include "World/LQTrainingDummy.h"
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
const FLinearColor Jade(.16f,.84f,.47f);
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
    if (!Canvas || !PlayerOwner || !GEngine) { return; }
    auto* Hero = Cast<ALQHero>(PlayerOwner->GetPawn());
    if (!Hero) { return; }
    auto* Stats = Hero->Stats();
    const float W = Canvas->SizeX, H = Canvas->SizeY;
    Unit = FMath::Min(W/1280.f,H/720.f);
    const float S = Unit;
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
    Row(77,TEXT("体力"),Stats->Energy(),Stats->MaxEnergy(),Jade);
    Row(102,TEXT("灵力"),Stats->Spirit(),Stats->SpiritLimit(),SpiritBlue);

    DrawRect(Ink,W-195*S,30*S,165*S,42*S);
    DrawRect(Gilt,W-33*S,30*S,3*S,42*S);
    Label(TEXT("试剑庭"),W-177*S,50*S,1.16f,Parchment);
    const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    const auto State=Mode ? Mode->State() : ELQDuel::Training;
    auto* Enemy=Mode ? Mode->Opponent() : nullptr;
    Label(Enemy ? TEXT("对决") : TEXT("演武"),W-49*S,51*S,.92f,Gilt,1);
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
        Label(Enemy->Title(),W*.5f-156*S,48*S,1.15f,Parchment);
        if (Enemy->Style()==ELQEnemyStyle::Armored)
        {
            Label(Foe->ArmorLeft()>0 ? FString::Printf(TEXT("护甲  %d"),Foe->ArmorLeft()) : FString(TEXT("破甲")),
                W*.5f,48*S,1.f,Gilt,.5f);
        }
        Label(FString::Printf(TEXT("%.0f / %.0f"),Foe->Health(),Foe->MaxHealth()),W*.5f+156*S,48*S,1.f,Gilt,1);
        Bar(W*.5f-156*S,64*S,312*S,6*S,Foe->Health()/Foe->MaxHealth(),Vermilion);
        Warning=Enemy->Warning();
        FVector2D Point;
        if (PlayerOwner->ProjectWorldLocationToScreen(Enemy->GetActorLocation()+FVector(0,0,129),Point,true))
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
        Label(TEXT("来袭"),W*.5f,H-89*S,1.1f,Parchment,.5f);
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
    const FString Training = bCanDrill ? TEXT("F  引招     Ctrl  格挡 / 弹反     空格  闪避") :
        TEXT("WASD  移动     Shift  奔跑     空格  闪避     C  跳跃");
    DrawRect(Ink,30*S,H-82*S,366*S,51*S);
    DrawRect(Gilt,30*S,H-82*S,3*S,51*S);
    Label(TEXT("左键  轻击     右键  重击     中键  锁定     滚轮  切换"),46*S,H-68*S,.89f,Parchment);
    Label(Enemy ? TEXT("Ctrl  格挡 / 弹反     空格  闪避     C  跳跃") : Training,
        46*S,H-45*S,.89f,bCanDrill ? Gilt : Parchment);
    if (!Enemy)
    {
        DrawRect(Ink,W-390*S,H-82*S,360*S,51*S);
        Label(TEXT("单人挑战"),W-372*S,H-68*S,.87f,Gilt);
        Label(TEXT("T  执刃亡灵      Y  引魂术士      U  铁甲卫"),W-372*S,H-45*S,1.02f,Parchment);
    }
}
