#pragma once

#include "CoreMinimal.h"

class ALQHero;
class APlayerController;

// 仅在 Development 且显式指定 -LingQiSmoke 时接管，使用当前世界的真实角色运动与物理场景。
struct FLQTraversalSmoke
{
    void Advance(float Delta, APlayerController& Controller, ALQHero* Hero, bool bHasContext);
#if !UE_BUILD_SHIPPING
    struct FKeysToTest { FName Forward, Back, Left, Right, Run, Jump, Dodge; };
    bool UsingBindings() const { return Phase == EPhase::Bindings; }
    void Inject(APlayerController& Controller, const FKeysToTest& Keys);
#endif

private:
    enum class EPhase { Settle, Walk, Run, Jump, Roll, Approach, Wall, Camera, Strafe, Bindings, Done };
    EPhase Phase = EPhase::Settle;
    float Elapsed = 0.f;
    float Total = 0.f;
    double OriginX = 0, FloorZ = 0, PeakZ = 0, Travel = 0;
    bool bSawRoll = false;
    int32 InputFrame = 0;
    FVector Checkpoint = FVector::ZeroVector;
    FRotator ViewBefore = FRotator::ZeroRotator;
    void Finish(bool bPass, const TCHAR* Detail);
};
