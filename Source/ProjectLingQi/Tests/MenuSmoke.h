#pragma once
#include "CoreMinimal.h"
class ALQPlayerController;
struct FLQMenuSmoke
{
    void Step(ALQPlayerController& PC);
private:
    int Frame=0,PausedAt=0;
    double WorldTime=0;
    TSet<FName> Held;
    void Finish(bool Ok,const TCHAR* Reason);
};
