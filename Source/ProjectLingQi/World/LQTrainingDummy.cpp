#include "World/LQTrainingDummy.h"

#include "Combat/LQCombatComponent.h"
#include "Characters/LQHero.h"
#include "Engine/World.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ALQTrainingDummy::ALQTrainingDummy()
{
    PrimaryActorTick.bCanEverTick = true;
    auto* Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Target"));
    SetRootComponent(Capsule);
    Capsule->InitCapsuleSize(36,93);
    Capsule->SetCollisionProfileName(TEXT("Pawn"));
    Capsule->SetCanEverAffectNavigation(false);
    Post = CreateDefaultSubobject<USceneComponent>(TEXT("Pivot"));
    Post->SetupAttachment(Capsule);
    Post->SetRelativeLocation(FVector(0,0,-93));
    Combat = CreateDefaultSubobject<ULQCombatComponent>(TEXT("Vitality"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Ball(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Box = Cube.Object;
    Round = Ball.Object;
    Material = Mat.Object;
}

void ALQTrainingDummy::BeginPlay()
{
    Super::BeginPlay();
    Combat->ResetState(Durability);
    auto Paint = [this](FColor Tint)
    {
        auto* Dye = UMaterialInstanceDynamic::Create(Material,this);
        Dye->SetVectorParameterValue(TEXT("Color"),FLinearColor::FromSRGBColor(Tint));
        return Dye;
    };
    auto* Wood = Paint({143,76,43});
    auto* Iron = Paint({39,45,57});
    auto* Gold = Paint({255,178,74});
    auto* Red = Paint({197,34,26});
    auto* Straw = Paint({224,170,102});
    auto Shape = [this](UMaterialInterface* Dye, FVector Center, FVector Size, bool bOval=false, float Roll=0.f)
    {
        auto* Part = NewObject<UStaticMeshComponent>(this);
        Part->SetupAttachment(Post);
        Part->SetStaticMesh(bOval ? Round.Get() : Box.Get());
        Part->SetMaterial(0,Dye);
        Part->SetRelativeTransform(FTransform(FRotator(0,0,Roll),Center,Size/100.));
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCanEverAffectNavigation(false);
        AddInstanceComponent(Part);
        Part->RegisterComponent();
    };
    Shape(Iron,{0,0,7},{62,62,14});
    Shape(Gold,{0,0,13},{63,63,2});
    Shape(Wood,{0,0,80},{23,23,140});
    Shape(Wood,{0,0,123},{17,109,16});
    for (int Side : {-1,1})
    {
        Shape(Iron,FVector(0,49*Side,123),{19,9,18});
        Shape(Gold,FVector(0,44*Side,123),{20,2,19});
        Shape(Red,FVector(0,38*Side,108),{4,8,31});
    }
    Shape(Iron,{0,0,107},{42,52,71},true);
    for (int I=0; I<6; ++I)
    {
        Shape(Straw,FVector(0,0,81+I*10),{43,53,10.5});
    }
    Shape(Red,{23,0,112},{4,31,31},false,45);
    Shape(Gold,{26,0,112},{3,20,20},false,45);
    Shape(Iron,{28,0,112},{2,13,13},false,45);
    Shape(Red,{30,0,112},{2,7,7},false,45);
    Shape(Red,{0,0,143},{36,41,11});
    Shape(Wood,{0,0,162},{33,35,38},true);
    Shape(Iron,{14,0,162},{8,32,23},true);
    Shape(Gold,{18,0,164},{2,23,4});
    Shape(Iron,{0,0,178},{52,57,11},true);
    Shape(Gold,{0,0,181},{43,48,8},true);
    Shape(Iron,{0,0,185},{30,34,12},true);
}

void ALQTrainingDummy::SetTraining(bool bEnabled)
{
    Countdown=FollowThrough=0;
    Challenger.Reset();
    Combat->ResetState(Durability);
    SetActorHiddenInGame(!bEnabled);
    SetActorEnableCollision(bEnabled);
    SetActorTickEnabled(bEnabled);
}

bool ALQTrainingDummy::Challenge(ALQHero* Hero)
{
    if (Countdown>0 || FollowThrough>0 || !Hero || Combat->Health()<=0 ||
        Hero->GetDistanceTo(this)>StrikeRange || Telegraph<=0) { return false; }
    const FVector Toward = Hero->GetActorLocation()-GetActorLocation();
    SetActorRotation(FRotator(0,Toward.Rotation().Yaw,0));
    Challenger = Hero;
    Countdown = Telegraph;
    return true;
}

void ALQTrainingDummy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float Age = Combat->SecondsSinceHit();
    if (Combat->Health() <= 0 && Age >= RestoreDelay) { Combat->ResetState(Durability); }
    if (Combat->Health() <= 0) { Countdown = 0; }
    FollowThrough = FMath::Max(0.f,FollowThrough-DeltaSeconds);
    if (Countdown>0)
    {
        Countdown -= DeltaSeconds;
        if (Countdown<=0 && Challenger.IsValid())
        {
            ALQHero* Hero = Challenger.Get();
            FollowThrough = .24f;
            const FVector From = GetActorLocation(), To = Hero->GetActorLocation();
            FCollisionQueryParams Sight(SCENE_QUERY_STAT(LingQiDrill),false,this);
            Sight.AddIgnoredActor(Hero);
            if (FVector::Dist(From,To)<=StrikeRange &&
                FVector::DotProduct((To-From).GetSafeNormal2D(),GetActorForwardVector())>.5 &&
                !GetWorld()->LineTraceTestByChannel(From,To,ECC_Visibility,Sight))
            {
                Hero->Stats()->Receive(this,TrainingDamage);
            }
            Challenger.Reset();
        }
    }
    float Bend = Combat->Health() <= 0 ? 45.f :
        (Age < .42f ? 14.f*FMath::Sin(Age*24.f)*FMath::Exp(-8.f*Age) : 0.f);
    if (Countdown>0) { Bend += Warning()*14.f; }
    if (FollowThrough>0) { Bend -= 24.f*FMath::Sin(PI*FollowThrough/.24f); }
    Post->SetRelativeRotation(FRotator(Bend,0,0));
}
