#pragma once
#include "CoreMinimal.h"

class APlayerController;
struct FLQGuardianSmoke
{
    struct FKeys { FName Forward,Run,Light,Heavy,Interact,Guard,Summon,Order; };
    void Step(APlayerController& Controller,const FKeys& Keys);
private:
    int Frame=0, MissAt=0, WeaponAt=0, FullAt=0, Ending=0, RegainAt=0;
    bool bGatePassed=false, bFollow=false, bSmall=false, bBack=false, bCombined=false, bSummit=false, bClimbed=false;
    TSet<FName> Held;
    TSet<int32> Shots;
    void Finish(bool bSuccess,const TCHAR* Message);
};
