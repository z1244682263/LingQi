#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "LQTrainingHUD.generated.h"

UCLASS()
class PROJECTLINGQI_API ALQTrainingHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    void DrawMenu(class ALQPlayerController& PC,float W,float H);
    float Unit = 1.f;
    void Label(const FString& Value, float X, float Y, float Size, FLinearColor Color, float Anchor=0);
    void Bar(float X, float Y, float Width, float Height, float Fraction, FLinearColor Tint);
    void Diamond(float X, float Y, float Radius, FLinearColor Tint);
};
