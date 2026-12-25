#include "Core/LQGameMode.h"
#include "World/LQOldStreet.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "UnrealClient.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void ALQGameMode::TickTour()
{
#if !UE_BUILD_SHIPPING
    auto* PC=GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn()) { return; }
    if (!TourCamera)
    {
        TourCamera=GetWorld()->SpawnActor<ACameraActor>();
        if (!TourCamera) { return; }
        TourCamera->GetCameraComponent()->bConstrainAspectRatio=false;
        PC->GetPawn()->SetActorHiddenInGame(true);
        PC->SetViewTarget(TourCamera);
        Street->SetProgress(3);
    }
    using V=FVector;
    struct FCut { V A,B,Look,End; float Fov; };
    static const FCut Route[]={
        {{-694,0,278},{452,0,179},{895,0,519},{1340,0,177},82},
        {{1140,-41,158},{3340,56,186},{6530,0,363},{7910,0,323},77},
        {{3750,124,735},{6280,-41,356},{5960,0,50},{8600,0,259},66},
        {{8000,0,276},{11230,0,1290},{10900,0,698},{13260,0,1845},74},
        {{12860,-400,2020},{14100,127,1955},{16900,0,2587},{16830,0,2310},68},
        {{15840,135,1805},{15680,-466,1820},{16790,-488,1824},{16790,-558,1840},59},
        {{12770,-1190,2580},{8880,530,3990},{16900,0,2610},{16550,0,2340},73}
    };
    const bool Still=FParse::Param(FCommandLine::Get(),TEXT("LingQiStills"));
    const int Span=Still?12:90;
    const int Index=TourFrame/Span;
    if (Index>=UE_ARRAY_COUNT(Route))
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_TOUR PASS frames=%d"),TourFrame);
        FPlatformMisc::RequestExitWithStatus(false,0,TEXT("Tour done"));
        return;
    }
    const auto& Cut=Route[Index];
    const double T=Still?.17:(TourFrame%Span)/89.;
    const V At=FMath::Lerp(Cut.A,Cut.B,T), Aim=FMath::Lerp(Cut.Look,Cut.End,T);
    Street->SetGateOpening(FMath::SmoothStep(-201.,384.,At.X));
    TourCamera->SetActorLocationAndRotation(At,(Aim-At).Rotation());
    TourCamera->GetCameraComponent()->FieldOfView=Cut.Fov;
    if (!Still || TourFrame%Span==10)
    {
        FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Quarter-%s%04d.png"),
            Still?TEXT("view"):TEXT("clip"),Still?Index:TourFrame),false,false);
    }
    ++TourFrame;
#endif
}
