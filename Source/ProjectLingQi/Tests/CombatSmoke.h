#pragma once

#include "CoreMinimal.h"

class APlayerController;
class ALQTrainingDummy;

// 独立游戏进程，60 Hz。只通过控制器投送按键，观察真实碰撞、伤害和恢复。
struct FLQCombatSmoke
{
    struct FKeysToTest { FName Forward, Light, Heavy, Lock, Next, Previous, Interact, Guard, Dodge; };
    void Step(APlayerController& Controller, const FKeysToTest& Keys);
private:
    int32 Frame = 0;
    TWeakObjectPtr<ALQTrainingDummy> Target;
    TWeakObjectPtr<ALQTrainingDummy> Other;
    void Finish(bool bPass, const TCHAR* Detail);
};
