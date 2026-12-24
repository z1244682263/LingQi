#pragma once
#include "CoreMinimal.h"

class ALQPlayerController;
struct FLQBondSmoke
{
    struct FKeys { FName Forward,Run,Light,Heavy,Interact,Guard,Summon,Order,Switch,Blade,Mountain,Pair,Fuse; };
    void Step(ALQPlayerController& Controller,const FKeys& Keys);
private:
    int Frame=0, ManualAt=0, SaveAt=0, FusionAt=0;
    bool bRescueTested=false,bKilled=false,bAI=false;
    TSet<FName> Held;
    TSet<int> Shots;
    void Finish(bool Success,const TCHAR* Reason);
};
