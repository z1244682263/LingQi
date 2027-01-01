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
#include "InputKeyEventArgs.h"

// 仅给本次测试的玩家控制器投送事件，不向系统桌面发送按键。
void FLQTraversalSmoke::Inject(APlayerController& Controller, const FKeysToTest& Keys)
{
    ++InputFrame;
    auto Hold = [&](FName Name, int32 Start, int32 Stop)
    {
        if (InputFrame != Start && InputFrame != Stop) { return; }
        const bool bPress = InputFrame == Start;
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(
            FKey(Name), bPress ? IE_Pressed : IE_Released, bPress ? 1.f : 0.f));
    };
    Hold(Keys.Forward, 1, 61);
    Hold(Keys.Run, 31, 61);
    Hold(Keys.Back, 75, 105);
    Hold(Keys.Right, 120, 150);
    Hold(Keys.Left, 165, 180);
    Hold(Keys.Jump, 195, 197);
    Hold(Keys.Right, 270, 271);
    Hold(Keys.Dodge, 270, 273);
    if (InputFrame == 345)
    {
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseY, IE_Axis, -40.f, 1));
    }
    if (InputFrame == 330)
    {
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseX, IE_Axis, 100.f, 1));
        Controller.InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseY, IE_Axis, 40.f, 1));
    }
}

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
            Controller.SetControlRotation(FRotator(-12,180,0));
            Next(EPhase::Camera);
        }
        break;
    case EPhase::Camera:
        if (Elapsed > .25f)
        {
            const auto* Camera = Hero->FindComponentByClass<UCameraComponent>();
            const double LensX = Camera->GetComponentLocation().X;
            UE_LOG(LogTemp, Display, TEXT("LQ_CAMERA occluded lens X=%.2f"), LensX);
            if (LensX >= LingQi::EdgeX || LensX < Position.X-10)
            { return Finish(false, TEXT("Camera failed to retract at wall")); }
            Controller.SetControlRotation(FRotator(-12,90,0));
            Next(EPhase::Strafe);
        }
        break;
    case EPhase::Strafe:
        Hero->Drive(Forward, false, false, false);
        if (Elapsed > .8f)
        {
            if (Position.Y<=140 || !bGrounded)
            { return Finish(false, TEXT("Camera-relative movement after wall impact")); }
            const double ArmY = Position.Y - Hero->FindComponentByClass<UCameraComponent>()->GetComponentLocation().Y;
            UE_LOG(LogTemp, Display, TEXT("LQ_CAMERA recovered distance=%.2f"), ArmY);
            if (ArmY < 300) { return Finish(false, TEXT("Camera failed to recover")); }
            Checkpoint = Position;
            bSawRoll = false;
            PeakZ = FloorZ;
            Next(EPhase::Bindings);
        }
        break;
    case EPhase::Bindings:
    {
        // 固定 60 Hz。视角朝 +Y，向右为 -X，先远离 +X 墙。由正常输入流程驱动角色。
        const FVector Offset = Position - Checkpoint;
        if (InputFrame == 31 || InputFrame == 61 || InputFrame == 75 ||
            InputFrame == 120 || InputFrame == 165 || InputFrame == 195 || InputFrame == 325)
        {
            UE_LOG(LogTemp, Display, TEXT("LQ_INPUT frame=%d offset=%s"), InputFrame, *Offset.ToString());
            Checkpoint = Position;
        }
        if (InputFrame == 31 && Offset.Y < 100) { return Finish(false, TEXT("Forward key")); }
        if (InputFrame == 61 && Offset.Y < 245) { return Finish(false, TEXT("Run modifier")); }
        if (InputFrame == 120 && Offset.Y > -100) { return Finish(false, TEXT("Back key")); }
        if (InputFrame == 165 && Offset.X > -100) { return Finish(false, TEXT("Right key")); }
        if (InputFrame == 195 && Offset.X < 45) { return Finish(false, TEXT("Left key")); }
        if (InputFrame >= 195 && InputFrame < 270) { PeakZ = FMath::Max(PeakZ, Position.Z); }
        if (InputFrame == 270 && (!bGrounded || PeakZ < FloorZ+60))
        { return Finish(false, TEXT("Jump key or landing")); }
        bSawRoll |= Hero->IsDodging();
        if (InputFrame == 325)
        {
            if (!bSawRoll || Hero->IsDodging() || Offset.X > -280 || FMath::Abs(Offset.Y)>10)
            { return Finish(false, TEXT("Same-frame right and dodge keys")); }
            ViewBefore = Controller.GetControlRotation();
        }
        if (InputFrame == 340)
        {
            const FRotator Change = (Controller.GetControlRotation() - ViewBefore).GetNormalized();
            UE_LOG(LogTemp, Display, TEXT("LQ_INPUT mouse yaw=%.3f pitch=%.3f"), Change.Yaw, Change.Pitch);
            if (Change.Yaw<=.01 || Change.Pitch<=.01) { return Finish(false,TEXT("Mouse right/up direction")); }
            ViewBefore=Controller.GetControlRotation();
        }
        if (InputFrame == 355)
        {
            const FRotator Change=(Controller.GetControlRotation()-ViewBefore).GetNormalized();
            UE_LOG(LogTemp, Display, TEXT("LQ_INPUT mouse down pitch=%.3f"), Change.Pitch);
            return Finish(Change.Pitch < -.01,
                TEXT("Traversal, collision, Enhanced Input movement and camera"));
        }
        break;
    }
    case EPhase::Done:
        break;
    }
}
#endif
