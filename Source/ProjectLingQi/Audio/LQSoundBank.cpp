#include "Audio/LQSoundBank.h"

#include "Components/AudioComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

namespace LQFirstLevel
{
constexpr const TCHAR* Clips[]={TEXT("Conjure"),TEXT("Slash"),TEXT("Cleave"),TEXT("Rupture"),TEXT("Clash"),TEXT("Hiss"),
    TEXT("Boot"),TEXT("Wind"),TEXT("Seal")};
constexpr float Volumes[]={.81f,.32f,.68f,.72f,.46f,.56f,.53f,.083f,.71f};
static_assert(UE_ARRAY_COUNT(Clips)==uint8(ELQCue::Count));
static_assert(UE_ARRAY_COUNT(Volumes)==UE_ARRAY_COUNT(Clips));
}

void ULQSoundBank::BeginPlay()
{
    Super::BeginPlay();
    if (!GEngine || !GEngine->UseSound() || EffectsVolume<=0 || !GetWorld()->AllowAudioPlayback()) { return; }
    for (auto Name:LQFirstLevel::Clips)
    {
        const FString Path=FString::Printf(TEXT("/Game/LingQi/Audio/%s.%s"),Name,Name);
        auto* Clip=LoadObject<USoundWave>(nullptr,*Path);
        if (!Clip || Clip->GetDuration()<=0)
        { UE_LOG(LogTemp,Error,TEXT("LQ_AUDIO invalid %s"),Name); }
        Effects.Add(Clip);
    }
    Emit(GetOwner(),ELQCue::Air);
}

void ULQSoundBank::Emit(const AActor* Source,ELQCue Cue,float Pitch)
{
    if (!IsValid(Source) || !Source->GetWorld()) { return; }
    auto* Mode=Source->GetWorld()->GetAuthGameMode();
    auto* Bank=Mode?Mode->FindComponentByClass<ULQSoundBank>():nullptr;
    const uint32 I=uint32(Cue);
    if (!Bank || !Bank->Effects.IsValidIndex(I) || !Bank->Effects[I]) { return; }
    const float Volume=Bank->EffectsVolume*LQFirstLevel::Volumes[I];
    auto* Playing=UGameplayStatics::SpawnSound2D(Source,Bank->Effects[I],Volume,Pitch);
#if !UE_BUILD_SHIPPING
    if (FParse::Param(FCommandLine::Get(),TEXT("LingQiHighlights")) || FParse::Param(FCommandLine::Get(),TEXT("LingQiVerifyAudio")))
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_REEL cue=%s frame=%llu volume=%.4f pitch=%.3f"),
            LQFirstLevel::Clips[I],GFrameCounter,Volume,Pitch);
    }
#endif
    if (Playing && Playing->IsPlaying() && !(Bank->Played & (1u<<I)))
    {
        Bank->Played|=(1u<<I);
        UE_LOG(LogTemp,Display,TEXT("LQ_AUDIO playing=%s duration=%.2f"),LQFirstLevel::Clips[I],Bank->Effects[I]->GetDuration());
    }
}
