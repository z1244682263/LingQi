#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "LQContract.generated.h"

UCLASS()
class PROJECTLINGQI_API ULQContract : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 Version=1;
    UPROPERTY(SaveGame) bool bSealed=false;
    UPROPERTY(SaveGame) bool bProof=false;
    UPROPERTY(SaveGame) bool bSigned=false;
    UPROPERTY(SaveGame) int32 Mastery=0;
    int Rank() const
    {
        if (!bSigned) { return 0; }
        int Result=1;
        for (int Bit=1;Bit<=8;Bit<<=1) { if (Mastery&Bit) { ++Result; } }
        return Result;
    }
    bool Valid() const
    {
        return Version==1 && (!bSigned || bProof) && (!bProof || bSealed) &&
               (bSigned || !Mastery) && Mastery>=0 && Mastery<=15;
    }
};
