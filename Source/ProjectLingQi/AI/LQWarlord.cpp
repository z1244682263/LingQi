#include "AI/LQRevenant.h"
#include "Audio/LQSoundBank.h"
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "Guardian/LQGuardian.h"
#include "World/LQOldStreet.h"
#include "Engine/World.h"
#include "ProceduralMeshComponent.h"

void ALQRevenant::ApplyStance()
{
    // Two quick strikes, then a punishable heavy attack.
    Windup=Step==2?.63f:Step==1?.09f:.26f;
    Recovery=Step==2?1.58f:.18f;
}

void ALQRevenant::TickWarlord(float Delta)
{
    if (!Prey.IsValid() || Prey->Stats()->Health()<=0 || Combat->Health()<=0)
    {
        CircleMark->SetVisibility(false);
        if (Echo) { Echo->SetActorHiddenInGame(true); }
        CastLeft=0;
        return;
    }
    if (!Echo)
    {
        if (Combat->Health()>Combat->MaxHealth()*TrialThreshold) { return; }
        Echo=GetWorld()->SpawnActor<ALQGuardian>();
        if (!Echo) { return; }
        StrikeWait=.38f;
        ULQSoundBank::Emit(this,ELQCue::Summon,.62f);
        UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL phase two"));
    }
    const FVector HeroPos=Prey->GetActorLocation();
    const FVector Origin=GetActorLocation();
    const FVector Front=(HeroPos-Origin).GetSafeNormal2D();
    FVector Base=Origin-Front*133-(FVector::UpVector^Front)*355;
    Base.X=FMath::Clamp(Base.X,13020.,15415.);
    Base.Y=FMath::Clamp(Base.Y,-1260.,1260.);
    Base.Z=LQStreet::Top+2;
    if (CastLeft<=0 && (StrikeWait-=Delta)<=0)
    {
        Mark=FVector(HeroPos.X,HeroPos.Y,LQStreet::Top+6);
        CastLeft=CastDuration=ShockDelay;
        CircleMark->SetWorldLocation(Mark);
        CircleMark->SetWorldScale3D(FVector(1.4));
        CircleMark->SetVisibility(true);
        ULQSoundBank::Emit(this,ELQCue::Polearm,.58f);
    }
    if (CastLeft>0)
    {
        CastLeft=FMath::Max(0.f,CastLeft-Delta);
        CircleMark->SetWorldRotation(FRotator(0,275*(1-CastLeft/CastDuration),0));
        if (CastLeft<=0)
        {
            CircleMark->SetVisibility(false);
            ULQSoundBank::Emit(this,ELQCue::BreakGround,.75f);
            if (FVector::Dist2D(HeroPos,Mark)<=218.) { Prey->Stats()->Receive(this,ShockPower); }
            ++Strikes;
            StrikeWait=ShockInterval;
            UE_LOG(LogTemp,Display,TEXT("LQ_TRIAL shock %d"),Strikes);
        }
    }
    Echo->ShowEcho(Base,((CastLeft>0?Mark:HeroPos)-Base).GetSafeNormal2D().Rotation(),Delta,CastLeft,CastDuration);
}

void ALQRevenant::EndPlay(const EEndPlayReason::Type Reason)
{
    if (IsValid(Echo)) { Echo->Destroy(); }
    Echo=nullptr;
    Super::EndPlay(Reason);
}
