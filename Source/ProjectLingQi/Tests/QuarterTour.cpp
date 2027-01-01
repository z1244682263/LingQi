#include "Core/LQGameMode.h"
#include "World/LQOldStreet.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UnrealClient.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void ALQGameMode::TickTour()
{
#if !UE_BUILD_SHIPPING
    auto* PC=GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->GetPawn() || !Street) { return; }
    if (!TourCamera)
    {
        TourCamera=GetWorld()->SpawnActor<ACameraActor>();
        if (!TourCamera) { return; }
        TourCamera->GetCameraComponent()->bConstrainAspectRatio=false;
        PC->GetPawn()->SetActorHiddenInGame(true);
        PC->SetViewTarget(TourCamera);
        Street->SetProgress(3);
    }
    struct FView { double X,Y,Z,Pitch,Yaw,Fov; };
    static constexpr FView Path[]={
#include "Tests/Path.inl"
    };
    static constexpr int Times[]={6,8,14,21,28,35,43,50,58,66,77};
    static constexpr FView Detail[]={{200,0,588,7,0,76},{14110,-512,2310,13,0,94},Path[58*24],{15310,420,1975,5,11,61},{2550,-370,128,-3,-38,69},{15980,-688,1960,0,10,62},{15300,-1800,2830,0,-12,58}};
    const bool Still=FParse::Param(FCommandLine::Get(),TEXT("LingQiStills"));
    const bool Explore=FParse::Param(FCommandLine::Get(),TEXT("Explore"));
    if (Explore)
    {
        if (PC->WasInputKeyJustPressed(EKeys::Escape))
        {
            if (FilmTime<0) { FPlatformMisc::RequestExit(false); }
            FilmTime=-1;
        }
        if (PC->WasInputKeyJustPressed(EKeys::C)) { FilmTime=0; }
        if (FilmTime>=78) { FilmTime=-1; }
        if (FilmTime<0)
        {
            auto* Move=CastChecked<ACharacter>(PC->GetPawn())->GetCharacterMovement();
            Move->BrakingDecelerationFlying=2200.f;
            if (PC->WasInputKeyJustPressed(EKeys::F)) { Move->SetMovementMode(Move->IsFlying()?MOVE_Walking:MOVE_Flying); }
            const FVector Eye=PC->GetPawn()->GetActorLocation()+FVector(0,0,72);
            TourCamera->SetActorLocationAndRotation(Eye,PC->GetControlRotation());
            TourCamera->GetCameraComponent()->SetFieldOfView(83);
            Street->SetGateOpening(FMath::SmoothStep(650.,829.,Eye.X));
            return;
        }
        TourFrame=int(FilmTime*24);
        FilmTime+=GetWorld()->GetDeltaSeconds();
    }
    const int Index=Still?TourFrame/18:TourFrame;
    if (Index>=(Still?18:1872))
    {
        UE_LOG(LogTemp,Display,TEXT("LQ_TOUR PASS frames=%d"),TourFrame);
        FPlatformMisc::RequestExitWithStatus(false,0,TEXT("Tour done"));
        return;
    }
    const auto& Shot=Still?(Index<11?Path[24*Times[Index]]:Detail[Index-11]):Path[Index];
    Street->SetGateOpening(FMath::SmoothStep(650.,829.,Shot.X));
    TourCamera->SetActorLocationAndRotation(FVector(Shot.X,Shot.Y,Shot.Z),FRotator(Shot.Pitch,Shot.Yaw,0));
    TourCamera->GetCameraComponent()->SetFieldOfView(Shot.Fov);
    if (!Explore && (!Still || TourFrame%18==16))
    {
        FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Review-%s%04d.png"),
            Still?TEXT("view"):TEXT("clip"),Index),false,false);
    }
    ++TourFrame;
#endif
}
