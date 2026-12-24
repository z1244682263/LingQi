#include "Core/LQGameMode.h"
#include "Core/LQContract.h"
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "AI/LQRevenant.h"
#include "Guardian/LQGuardian.h"
#include "Audio/LQSoundBank.h"
#include "World/LQOldStreet.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Engine/World.h"

void ALQGameMode::LoadContract()
{
    Contract=NewObject<ULQContract>(this);
    SlotName=TEXT("LingQi_OldStreet_1");
#if !UE_BUILD_SHIPPING
    const TCHAR* Args=FCommandLine::Get();
    if (FParse::Param(Args,TEXT("LingQiTrial")))
    {
        SlotName=TEXT("LingQi_QA_")+FGuid::NewGuid().ToString(EGuidFormats::Digits);
        return;
    }
    if (FParse::Param(Args,TEXT("LingQiBond")) || FParse::Param(Args,TEXT("LingQiGuardian")) ||
        FParse::Param(Args,TEXT("LingQiLevel")))
    {
        SlotName.Reset();
        if (FParse::Param(Args,TEXT("LingQiBond")))
        {
            Contract->bSealed=Contract->bProof=Contract->bSigned=true;
            Contract->Mastery=15;
        }
        return;
    }
#endif
    if (!UGameplayStatics::DoesSaveGameExist(SlotName,0)) { return; }
    auto* Loaded=Cast<ULQContract>(UGameplayStatics::LoadGameFromSlot(SlotName,0));
    if (!Loaded || !Loaded->Valid())
    {
        bReadOnly=bSaveError=true;
        UE_LOG(LogTemp,Warning,TEXT("LQ_TRIAL incompatible save retained"));
        return;
    }
    Contract=Loaded;
}

void ALQGameMode::SaveContract()
{
    if (!Contract || SlotName.IsEmpty() || bReadOnly) { return; }
    bSaveError=!Contract->Valid() || !UGameplayStatics::SaveGameToSlot(Contract,SlotName,0);
    if (bSaveError) { UE_LOG(LogTemp,Warning,TEXT("LQ_TRIAL save failed")); }
}

bool ALQGameMode::CanTrial() const
{
    return InStreet() && Contract && Contract->bSealed && !bTrial && Duel==ELQDuel::Training &&
           (bComplete || Zone==0);
}

bool ALQGameMode::MaySign() const { return Contract && Contract->bProof && !Contract->bSigned; }
int ALQGameMode::MountainRank() const { return Contract?Contract->Rank():5; }

void ALQGameMode::AwardMastery(const ALQHero* Hero,int Index)
{
    if (!Contract || !Contract->bSigned || !Hero->Ally() || !Hero->Ally()->HeavySpirit()) { return; }
    const int Flag=1<<Index;
    if (Contract->Mastery&Flag) { return; }
    Contract->Mastery|=Flag;
    SaveContract();
    UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL mastery=%d rank=%d"),Index,MountainRank());
}

void ALQGameMode::StartTrial(ALQHero* Hero)
{
    if (!CanTrial() || !Hero || Hero->Stats()->Health()<=0 || Hero->IsDodging() || Hero->Stats()->IsAttacking()) { return; }
    const FTransform At(FRotator(0,180,0),FVector(LQStreet::Encounter[2],0,LQStreet::Top+119));
    Enemy=GetWorld()->SpawnActorDeferred<ALQRevenant>(ALQRevenant::StaticClass(),At);
    if (!Enemy) { return; }
    bComplete=bTrialFailed=false;
    bTrial=true;
    Zone=3;
    Street->SetProgress(2);
    Street->ShutBehind(2);
    Hero->EnterCourt(FVector(13280,0,LQStreet::Top+100));
    Hero->GetController()->SetControlRotation(FRotator(-9,0,0));
    Enemy->Hunt(Hero,ELQEnemyStyle::Warlord);
    Enemy->FinishSpawning(At);
    Hero->SetTarget(Enemy);
    Duel=ELQDuel::Active;
    UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL begin"));
}

void ALQGameMode::TickTrial(ALQHero* Hero,float Delta)
{
    if (Duel==ELQDuel::Active)
    {
        if (Hero->Stats()->Health()<=0) { Duel=ELQDuel::Defeat; }
        else if (Enemy->Stats()->Health()<=0)
        {
            Duel=ELQDuel::Victory;
            AwardMastery(Hero,3);
            if (!Contract->bProof) { Contract->bProof=true; SaveContract(); }
        }
        else { return; }
        Hero->ResetGuardian();
        Hero->SetTarget(nullptr);
        ResetIn=1.6f;
    }
    if ((ResetIn-=Delta)>0) { return; }
    bTrialFailed=Duel==ELQDuel::Defeat;
    Enemy->Destroy();
    Enemy=nullptr;
    Street->SetProgress(3);
    Hero->EnterCourt(FVector(14950,0,LQStreet::Top+100));
    bComplete=true;
    bTrial=false;
    Duel=ELQDuel::Training;
    UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL result=%s"),bTrialFailed?TEXT("lost"):TEXT("won"));
}

bool ALQGameMode::Sign(ALQHero* Hero)
{
    if (!MaySign() || !CanTrial() || !Hero) { return false; }
    Contract->bSigned=true;
    SaveContract();
    Hero->Ally()->Choose(1);
    ULQSoundBank::Emit(Hero,ELQCue::Seal,.84f);
    UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL contract signed"));
    return true;
}
