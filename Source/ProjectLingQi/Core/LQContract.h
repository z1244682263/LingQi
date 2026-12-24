#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "LQContract.generated.h"

USTRUCT()
struct FLQBookmark
{
    GENERATED_BODY()
    UPROPERTY(SaveGame) int32 Section=-1;
    UPROPERTY(SaveGame) bool bCleared=false;
    UPROPERTY(SaveGame) bool bMountain=false;
    UPROPERTY(SaveGame) float Charge=0;
    bool Exists() const { return Section>=0; }
    bool Valid() const { return Section>=-1 && Section<=3 && (!bCleared || Section==3) && Charge>=0 && Charge<=100; }
    FString Place() const
    {
        if (!Exists()) { return TEXT("空"); }
        if (bCleared) { return TEXT("封印已完成"); }
        const TCHAR* Names[]={TEXT("幽灯门"),TEXT("裂纹长街"),TEXT("封槐台"),TEXT("古槐阵纹")};
        return Names[Section];
    }
};

UCLASS()
class PROJECTLINGQI_API ULQContract : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 Version=2;
    UPROPERTY(SaveGame) int64 Revision=0;
    UPROPERTY(SaveGame) FLQBookmark Auto;
    UPROPERTY(SaveGame) FLQBookmark Manual;
    UPROPERTY(SaveGame) int32 Sound=6;
    UPROPERTY(SaveGame) int32 Sensitivity=5;
    UPROPERTY(SaveGame) int32 Quality=-1;
    UPROPERTY(SaveGame) bool bInvert=false;
    UPROPERTY(SaveGame) bool bSwap=false;
    UPROPERTY(SaveGame) bool bDynamicFov=true;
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
        return (Version==1 || Version==2) && Revision>=0 && Auto.Valid() && Manual.Valid() &&
               Sound>=0 && Sound<=10 && Sensitivity>=1 && Sensitivity<=10 && Quality>=-1 && Quality<=3 &&
               (!Auto.bMountain || bSigned) && (!Manual.bMountain || bSigned) &&
               (!Auto.bCleared || bSealed) && (!Manual.bCleared || bSealed) && (!bSigned || bProof) && (!bProof || bSealed) &&
               (bSigned || !Mastery) && Mastery>=0 && Mastery<=15;
    }
};
