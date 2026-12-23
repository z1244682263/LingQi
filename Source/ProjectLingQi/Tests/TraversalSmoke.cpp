#include "Tests/TraversalSmoke.h"

#if !UE_BUILD_SHIPPING

#include "Characters/LQHero.h"
#include "World/CourtyardLayout.h"
#include "Camera/CameraComponent.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "HAL/PlatformMisc.h"

void FLQTraversalSmoke::Finish(bool bPass, const TCHAR* Detail)
{
    if (bPass)
    {
        UE_LOG(LogTemp, Display, TEXT("LQ_SMOKE PASS %s"), Detail);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("LQ_SMOKE FAIL phase=%d %s"), int32(Phase), Detail);
    }
    Phase = EPhase::Done;
    FPlatformMisc::RequestExitWithStatus(false, bPass ? 0 : 1, TEXT("LingQi traversal smoke"));
}

void FLQTraversalSmoke::Advance(float Delta, APlayerController& Controller, ALQHero* Hero, bool bHasContext)
{
    if (Phase == EPhase::Done) { return; }
    Total += Delta;
    Elapsed += Delta;
    if (Total > 25.f) { return Finish(false, TEXT("Timeout")); }
    if (!Hero)
    {
        if (Total > 3.f) { Finish(false, TEXT("No possessed ALQHero")); }
        return;
    }
    const FVector Position = Hero->GetActorLocation();
    const bool bGrounded = Hero->GetCharacterMovement()->IsMovingOnGround();
    if (Position.Z < -5 || FMath::Abs(Position.X) > LingQi::EdgeX || FMath::Abs(Position.Y) > LingQi::EdgeY)
    {
        return Finish(false, TEXT("Escaped arena"));
    }
    auto Next = [&](EPhase NewPhase)
    {
        UE_LOG(LogTemp, Display, TEXT("LQ_SMOKE phase=%d position=%s"), int32(Phase), *Position.ToString());
        Phase = NewPhase;
        Elapsed = 0.f;
        OriginX = Position.X;
    };

    const FVector2D Forward(0,1);
    switch (Phase)
    {
    case EPhase::Settle:
        if (Elapsed < .6f || !bGrounded) { break; }
        if (!bHasContext || !Hero->FindComponentByClass<UCameraComponent>())
        { return Finish(false, TEXT("Missing input context or camera")); }
        if (auto* Arm = Hero->FindComponentByClass<USpringArmComponent>(); !Arm || !Arm->bDoCollisionTest)
        { return Finish(false, TEXT("Camera collision disabled")); }
        if (FMath::Abs(Position.X - LingQi::SpawnX)>5.0 || FMath::Abs(Position.Y)>5.0 ||
            FMath::Abs(Position.Z - LingQi::HalfHeight)>6.0)
        { return Finish(false, TEXT("Spawn mismatch")); }
        for (const FVector& End : {FVector(3000,0,120),FVector(-3000,0,120),
                                    FVector(0,2100,120),FVector(0,-2100,120)})
        {
            FHitResult Hit;
            FCollisionQueryParams Query;
            Query.AddIgnoredActor(Hero);
            const double Expected = End.X != 0 ? LingQi::EdgeX : LingQi::EdgeY;
            if (!Hero->GetWorld()->LineTraceSingleByChannel(Hit,FVector(0,0,120),End,ECC_Camera,Query)
                || FMath::Abs(Hit.Distance-Expected)>4.0)
            { return Finish(false, TEXT("Perimeter camera trace failed")); }
        }
        Controller.SetControlRotation(FRotator(-12,0,0));
        FloorZ = PeakZ = Position.Z;
        Next(EPhase::Walk);
        break;
    case EPhase::Walk:
        Hero->Drive(Forward, false, false, false);
        if (Elapsed >= .9f)
        {
            Travel = Position.X - OriginX;
            if (Travel < 150) { return Finish(false, TEXT("Walk displacement")); }
            Next(EPhase::Run);
        }
        break;
    case EPhase::Run:
        Hero->Drive(Forward, true, false, false);
        if (Elapsed >= .9f)
        {
            if (Position.X-OriginX < Travel*1.25) { return Finish(false, TEXT("Run speed")); }
            Next(EPhase::Jump);
        }
        break;
    case EPhase::Jump:
        Hero->Drive(FVector2D::ZeroVector, false, Elapsed == Delta, false);
        PeakZ = FMath::Max(PeakZ, Position.Z);
        if (Elapsed > 1.1f)
        {
            if (!bGrounded || PeakZ < FloorZ+60 || FMath::Abs(Position.Z-FloorZ)>6)
            { return Finish(false, TEXT("Jump apex or landing")); }
            Next(EPhase::Roll);
        }
        break;
    case EPhase::Roll:
        Hero->Drive(Elapsed == Delta ? Forward : FVector2D::ZeroVector, false, false, Elapsed == Delta);
        bSawRoll |= Hero->IsDodging();
        if (Elapsed > .85f)
        {
            if (!bSawRoll || Hero->IsDodging() || Position.X-OriginX<280 || Position.X-OriginX>470)
            { return Finish(false, TEXT("Free roll distance or time")); }
            Next(EPhase::Approach);
        }
        break;
    case EPhase::Approach:
        Hero->Drive(Forward, true, false, false);
        if (Position.X > LingQi::EdgeX - 210) { Next(EPhase::Wall); }
        break;
    case EPhase::Wall:
        Hero->Drive(Forward, true, false, Elapsed == Delta);
        if (Elapsed > .85f)
        {
            if (!bGrounded || FMath::Abs(Position.X-(LingQi::EdgeX-LingQi::Radius))>5)
            { return Finish(false, TEXT("Wall stop")); }
            Controller.SetControlRotation(FRotator(-12,90,0));
            Next(EPhase::Strafe);
        }
        break;
    case EPhase::Strafe:
        Hero->Drive(Forward, false, false, false);
        if (Elapsed > .8f)
        {
            return Finish(Position.Y>140 && bGrounded, TEXT("Camera-relative movement after wall impact"));
        }
        break;
    case EPhase::Done:
        break;
    }
}
#endif
