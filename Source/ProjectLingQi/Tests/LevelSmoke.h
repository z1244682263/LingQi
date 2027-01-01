#pragma once
#include "CoreMinimal.h"

class APlayerController;
struct FLQLevelSmoke
{
    struct FKeys { FName Forward,Run,Light,Heavy,Interact,Back,Dodge; };
    void Step(APlayerController& Controller,const FKeys& Keys);
private:
    bool bPair=false,bSummitQuiet=false;
    bool bLostToBoss=false, bAtSummit=false, bRolled=false, bSafe=false;
    int Frame=0, AttackAt=0, ClosedAt=0;
    bool bFell=false, bReturned=false, bWarned=false, bErupted=false, bBroke=false, bSent=false;
    TSet<FName> Held;
    TSet<int32> Shots;
    void Finish(bool bSuccess,const TCHAR* Message);
};
