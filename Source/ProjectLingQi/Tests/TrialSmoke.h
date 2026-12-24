#pragma once
#include "CoreMinimal.h"

class APlayerController;
struct FLQTrialSmoke
{
    struct FKeys { FName Forward,Run,Light,Heavy,Interact,Trial,Mountain,Summon,Dodge,Fusion; };
    void Step(APlayerController& Controller,const FKeys& Keys);
private:
    int Frame=0,Attempts=0,ResultAge=0,TrialsWon=0;
    bool bSeen=false,bLost=false,bNaturalFusion=false,bShock=false,bFirst=false,bSecond=false,bSigned=false;
    TSet<FName> Held;
    TSet<int32> Shots;
    void Finish(bool bSuccess,const TCHAR* Message);
};
