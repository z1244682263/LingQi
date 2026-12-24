#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LQSoundBank.generated.h"

class USoundWave;

enum class ELQCue : uint8 { Summon, Swing, Polearm, BreakGround, Impact, Serpent, Foot, Air, Seal, Count };

// Keep playback optional so simulations and dedicated -NoSound checks share gameplay logic.
UCLASS(Config=Game)
class PROJECTLINGQI_API ULQSoundBank : public UActorComponent
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    static void Emit(const AActor* Source,ELQCue Cue,float Pitch=1.f);
    void SetLevel(int32 Value) { EffectsVolume=FMath::Clamp(Value*.1f,0.f,1.f); }
    bool TestedAll() const { return Played==(1u<<uint32(ELQCue::Count))-1; }
private:
    UPROPERTY(Config) float EffectsVolume=.62f;
    UPROPERTY(Transient) TArray<TObjectPtr<USoundWave>> Effects;
    uint32 Played=0;
};
