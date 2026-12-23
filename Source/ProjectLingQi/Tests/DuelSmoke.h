#pragma once

#include "CoreMinimal.h"

class APlayerController;

struct FLQDuelSmoke
{
    struct FKeysToTest { FName Duel, Light, Heavy, Armored, Ranged, Forward; };
    void Step(APlayerController& Controller,const FKeysToTest& Keys);
private:
    int32 Frame=0, Round=0, AttackAt=0;
    bool bSettled=false, bClosed=false;
    bool bApproaching=false;
    int32 StartFrame=0;
    void Finish(bool bSuccess, const TCHAR* Message);
};
