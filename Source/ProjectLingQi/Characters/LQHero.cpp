#include "Characters/LQHero.h"

#include "Characters/LQTrainingAvatar.h"
#include "Combat/LQCombatComponent.h"
#include "World/CourtyardLayout.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/RootMotionSource.h"
#include "GameFramework/SpringArmComponent.h"

ALQHero::ALQHero()
{
    PrimaryActorTick.bCanEverTick = true;
    Combat = CreateDefaultSubobject<ULQCombatComponent>(TEXT("Combat"));
    GetCapsuleComponent()->InitCapsuleSize(LingQi::Radius, LingQi::HalfHeight);
    bUseControllerRotationPitch = bUseControllerRotationYaw = bUseControllerRotationRoll = false;
    auto* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0, 760, 0);
    Movement->MaxAcceleration = 3400.f;
    Movement->BrakingDecelerationWalking = 2900.f;
    Movement->AirControl = .42f;
    Movement->MaxStepHeight = LingQi::StepHeight;

    Boom = CreateDefaultSubobject<USpringArmComponent>(TEXT("ShoulderBoom"));
    Boom->SetupAttachment(GetRootComponent());
    Boom->TargetArmLength = 365.f;
    Boom->TargetOffset = FVector(0, 0, 58);
    Boom->SocketOffset = FVector(0, 46, 6);
    Boom->bUsePawnControlRotation = true;
    Boom->bDoCollisionTest = true;
    Boom->ProbeSize = 14.f;
    Boom->ProbeChannel = ECC_Camera;
    ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
    ViewCamera->SetupAttachment(Boom, USpringArmComponent::SocketName);
    ViewCamera->bUsePawnControlRotation = false;

    Avatar = CreateDefaultSubobject<ULQTrainingAvatar>(TEXT("TrainingAvatar"));
    Avatar->SetupAttachment(GetRootComponent());
}

void ALQHero::BeginPlay()
{
    Super::BeginPlay();
    auto* Movement = GetCharacterMovement();
    Movement->MaxWalkSpeed = WalkSpeed;
    Movement->JumpZVelocity = JumpSpeed;
    Movement->GravityScale = GravityFactor;
    ViewCamera->SetFieldOfView(WalkingFov);
    if (bUseTrainingAvatar) { Avatar->Assemble(Combat->Pose().Length); }
}

bool ALQHero::IsDodging() const
{
    return GetWorld() && Traversal.IsDodging(GetWorld()->GetTimeSeconds());
}

void ALQHero::Attack(bool bHeavy)
{
    if (IsDodging() || !GetCharacterMovement()->IsMovingOnGround()) { return; }
    const bool bStarting = !Combat->IsAttacking();
    if (Combat->Request(bHeavy ? ELQAttack::Heavy : ELQAttack::Light) && bStarting)
    {
        SetActorRotation(FRotator(0,GetControlRotation().Yaw,0));
        GetCharacterMovement()->StopMovementImmediately();
        bRunning = false;
    }
}

void ALQHero::Drive(const FVector2D& Axes, bool bRun, bool bJump, bool bDodge)
{
    if (Combat->Health() <= 0 || (Combat->IsAttacking() && !(bDodge && Combat->CanEvade()))) { return; }
    auto* Movement = GetCharacterMovement();
    const double Now = GetWorld()->GetTimeSeconds();
    const bool bGround = Movement->IsMovingOnGround();
    const FRotator Yaw(0, GetControlRotation().Yaw, 0);
    const FVector Front = Yaw.Vector();
    const FVector Side = FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y);
    const auto Intent = LingQi::MoveAxes(Axes.Y, Axes.X);
    if (bDodge && DodgeDistance > 0 && Combat->CanEvade() && Traversal.TryDodge(Now, bGround, DodgeTime, DodgeRecovery))
    {
        Combat->Evade(DodgeTime);
        const auto Roll = LingQi::DodgeAxes(Intent);
        StartRoll(Front * Roll.Forward + Side * Roll.Right);
    }
    if (Traversal.IsDodging(Now) || Combat->IsAttacking()) { return; }
    const bool bDefend = Combat->IsGuarding();
    Movement->bOrientRotationToMovement = !Locked.IsValid() && !bDefend;
    if (!Movement->bOrientRotationToMovement) { SetActorRotation(Yaw); }
    bRunning = !bDefend && bRun && !Axes.IsNearlyZero() && Combat->Sprint(GetWorld()->GetDeltaSeconds());
    Movement->MaxWalkSpeed = bDefend ? WalkSpeed*.5f : bRunning ? RunSpeed : WalkSpeed;
    if (bJump && !bDefend && Traversal.MayJump(Now, bGround)) { Jump(); }
    else { StopJumping(); }
    AddMovementInput(Front, Intent.Forward);
    AddMovementInput(Side, Intent.Right);
}

void ALQHero::StartRoll(const FVector& Direction)
{
    StopJumping();
    SetActorRotation(Direction.Rotation());
    // 交给 CharacterMovement 扫掠胶囊，避免瞬移穿过薄墙。
    TSharedPtr<FRootMotionSource_ConstantForce> Roll = MakeShared<FRootMotionSource_ConstantForce>();
    Roll->InstanceName = TEXT("LingQiDodge");
    Roll->AccumulateMode = ERootMotionAccumulateMode::Override;
    Roll->Priority = 500;
    Roll->Duration = DodgeTime;
    Roll->Force = Direction * (DodgeDistance / DodgeTime);
    Roll->FinishVelocityParams.Mode = ERootMotionFinishVelocityMode::ClampVelocity;
    Roll->FinishVelocityParams.ClampVelocity = 0.f;
    GetCharacterMovement()->ApplyRootMotionSource(Roll);
}

void ALQHero::UnPossessed()
{
    Locked.Reset();
    Combat->Guard(false);
    bRunning = false;
    StopJumping();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    Super::UnPossessed();
}

void ALQHero::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Combat->Advance(DeltaSeconds);
    if (Combat->Health()<=0 && Combat->SecondsSinceHit()>=3.f)
    {
        Combat->ResetState(Combat->MaxHealth());
    }
    Boom->TargetArmLength = FMath::FInterpTo(Boom->TargetArmLength,Locked.IsValid()?440.f:365.f,DeltaSeconds,8.f);
    const float Speed = GetVelocity().Size2D();
    const bool bFast = bRunning && Speed > WalkSpeed && !IsDodging();
    const float Target = bFast ? RunningFov : WalkingFov;
    ViewCamera->SetFieldOfView(FMath::FInterpTo(ViewCamera->FieldOfView, Target, DeltaSeconds, 6.f));
    if (bUseTrainingAvatar)
    {
        Avatar->Pose(DeltaSeconds, Speed, GetCharacterMovement()->IsFalling(),
            Traversal.RollFraction(GetWorld()->GetTimeSeconds()), Combat->Pose());
    }
}
