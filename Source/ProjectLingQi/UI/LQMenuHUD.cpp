#include "UI/LQTrainingHUD.h"
#include "Core/LQPlayerController.h"
#include "Core/LQGameMode.h"
#include "Core/LQContract.h"
#include "Characters/LQHero.h"
#include "Guardian/LQGuardian.h"
#include "Combat/LQCombatComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

void ALQTrainingHUD::DrawMenu(ALQPlayerController& PC,float W,float H)
{
    const float S=Unit, Mid=H*.5f;
    const FLinearColor Gold(1,.7f,.32f),Paper(1,.93f,.8f),Quiet(.59f,.66f,.73f),Red(.8f,.055f,.027f);
    const bool Title=PC.Page()==ELQPanel::Title;
    const bool Spirits=PC.Page()==ELQPanel::Spirits;
    const bool Settings=PC.Page()==ELQPanel::Settings;
    const auto* Mode=GetWorld()->GetAuthGameMode<ALQGameMode>();
    DrawRect(FLinearColor(.002f,.004f,.01f,.19f),0,0,W,H);
    DrawRect(FLinearColor(.005f,.009f,.022f,.92f),0,0,485*S,H);
    for (int I=0;I<52;++I)
    {
        DrawRect(FLinearColor(.005f,.009f,.022f,.92f*(1-I/52.f)),(485+I*3)*S,0,3.05f*S,H);
    }
    DrawRect(Gold,82*S,Mid-272*S,34*S,1.4f*S);
    Label(TEXT("第 一 关      /      幽 灯 旧 巷"),130*S,Mid-273*S,.93f,Gold);
    const TCHAR* Heading=Title?TEXT("灵  契"):Settings?TEXT("游戏设置"):Spirits?TEXT("守护灵"):TEXT("暂  停");
    UFont* HeadFont=GEngine->GetLargeFont();
    float HeadW=0, HeadH=0;
    GetTextSize(Heading,HeadW,HeadH,HeadFont,1);
    if (HeadH>0)
    {
        const float Height=(Title?69.f:48.f)*S;
        DrawText(Heading,Paper,79*S,Mid-201*S-Height*.5f,HeadFont,Height/HeadH);
    }
    else { Label(Heading,79*S,Mid-201*S,Title?3.6f:2.4f,Paper); }
    const auto Items=PC.PanelRows();
    for (int I=0;I<Items.Num();++I)
    {
        const float Y=Mid+(-88+50*I)*S;
        const bool Active=I==PC.Selection();
        if (Active)
        {
            DrawRect(FLinearColor(.16f,.06f,.038f,.9f),80*S,Y-21*S,368*S,42*S);
            DrawRect(Red,80*S,Y-21*S,4*S,42*S);
            if (Settings && I<Items.Num()-1)
            {
                Label(TEXT("<"),100*S,Y,1.18f,Gold);
                Label(TEXT(">"),430*S,Y,1.18f,Gold,1);
            }
            else { Diamond(104*S,Y,6*S,Gold); }
        }
        Label(Items[I],128*S,Y,1.15f,Active?Gold:Paper);
    }
    FString Note=PC.Note();
    if (Mode && Mode->SaveError()) { Note=TEXT("未能保存    保留原有存档"); }
    else if (Note.IsEmpty())
    {
        if (Spirits) { Note=TEXT("选择守护灵    回车出战    Tab 关闭"); }
        else if (Settings) { Note=TEXT("左右调整    返回时自动保存"); }
        else if (Title) { Note=TEXT("重新挑战保留契约和手动存档"); }
        else { Note=TEXT("存档记录本段起点    试炼从头挑战"); }
    }
    Label(Note,83*S,Mid+267*S,.94f,Gold);
    Label(TEXT("W / S  选择     回车  确认     Esc  返回"),83*S,Mid+301*S,.88f,Quiet);
    if (Spirits && Mode && Mode->Profile() && PC.MainHero() && PC.MainHero()->Ally())
    {
        const bool Mountain=PC.Selection()==1 || (PC.Selection()==2 && PC.MainHero()->Ally()->HeavySpirit());
        const int Rank=Mountain?Mode->MountainRank():5;
        const float X=W-464*S;
        DrawRect(FLinearColor(.005f,.009f,.022f,.93f),X,Mid-207*S,411*S,414*S);
        DrawRect(Gold,X,Mid-207*S,411*S,2*S);
        Label(Mountain?TEXT("镇岳    ·    震击与护盾"):TEXT("玄戟    ·    快攻与追击"),X+30*S,Mid-171*S,1.36f,Gold);
        Label(Mountain?TEXT("重击打断敌人，灵壁代主角承受伤害。"):TEXT("连续轻击提高伤害，融合后强化攻击。"),
            X+30*S,Mid-138*S,1.f,Paper);
        const TCHAR* Abilities[]={TEXT("初契     Q   召唤     Z   换控"),TEXT("信任     同步追击"),TEXT("默契     极限救主"),
            TEXT("共鸣     R   人灵合击"),TEXT("同心     X   人灵融合")};
        for (int I=0;I<5;++I)
        {
            const float Y=Mid+(-84+41*I)*S;
            Diamond(X+40*S,Y,5*S,I<Rank?Gold:Quiet);
            Label(FString::Printf(TEXT("%d   %s"),I+1,Abilities[I]),X+61*S,Y,1.01f,I<Rank?Paper:Quiet);
            Label(I<Rank?TEXT("已解锁"):TEXT("未解锁"),X+378*S,Y,.87f,I<Rank?Gold:Quiet,1);
        }
        Label(Mountain && Rank<1?TEXT("通关后完成阎烈试炼即可签约"):Mountain?TEXT("出战击败不同对手，每人可提升一级"):
            TEXT("初始契约    羁绊已满"),X+30*S,Mid+149*S,.97f,Gold);
        return;
    }
    if (!Title && !Settings && PC.MainHero() && PC.MainHero()->Ally())
    {
        const auto* Ally=PC.MainHero()->Ally();
        const auto* Stats=PC.MainHero()->Stats();
        DrawRect(FLinearColor(.005f,.009f,.022f,.82f),W-352*S,Mid-120*S,306*S,240*S);
        DrawRect(Gold,W-352*S,Mid-120*S,306*S,2*S);
        Label(TEXT("出战信息"),W-325*S,Mid-90*S,1.22f,Gold);
        Label(FString::Printf(TEXT("生命  %.0f / %.0f      共鸣  %.0f"),Stats->Health(),Stats->MaxHealth(),Stats->Resonance()),
              W-325*S,Mid-48*S,1.f,Paper);
        Label(FString::Printf(TEXT("守护灵    %s      羁绊  %d"),Ally->Nameplate(),Ally->Bond()),W-325*S,Mid-12*S,1.f,Paper);
        Label(Mode && Mode->MountainRank()?TEXT("1  玄戟      2  镇岳"):TEXT("封印古槐后可挑战镇岳试炼"),W-325*S,Mid+30*S,.95f,Quiet);
        Label(TEXT("Q  召唤     Z  换控     R  合击     X  融合"),W-325*S,Mid+75*S,.84f,Quiet);
    }
}
