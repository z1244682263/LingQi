#include "Characters/LQTrainingAvatar.h"
#include "Combat/LQCombatComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ULQTrainingAvatar::ULQTrainingAvatar()
{
    PrimaryComponentTick.bCanEverTick = false;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(
        TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Block = Cube.Object;
    Oval = Sphere.Object;
    Base = Material.Object;
}

void ULQTrainingAvatar::Assemble(float BladeLength, bool bRevenant, ELQEnemyStyle Kind)
{
    if (Torso || !ensure(Block && Oval && Base)) { return; }

    auto Dye = [this](FColor Color)
    {
        auto* Material = UMaterialInstanceDynamic::Create(Base, this);
        Material->SetVectorParameterValue(TEXT("Color"), FLinearColor::FromSRGBColor(Color));
        return Material;
    };
    auto* Ink = Dye(FColor(26, 29, 40));
    auto* Iron = Dye(bRevenant ? FColor(61,45,75) : FColor(64, 83, 108));
    auto* Brass = Dye(bRevenant ? FColor(89,223,201) : FColor(239, 173, 74));
    auto* Red = Dye(bRevenant ? FColor(24,108,112) : FColor(207, 38, 30));
    auto* Jade = Dye(FColor(82, 228, 223));
    if (Kind==ELQEnemyStyle::Armored)
    {
        Iron=Dye(FColor(122,48,28));
        Brass=Dye(FColor(254,159,53));
        Red=Dye(FColor(39,34,35));
    }
    if (Kind==ELQEnemyStyle::Ranged)
    {
        Iron=Dye(FColor(51,77,158));
        Red=Dye(FColor(97,179,225));
    }

    auto Joint = [this](USceneComponent* Parent, FVector Origin)
    {
        auto* Part = NewObject<USceneComponent>(GetOwner());
        Part->SetupAttachment(Parent);
        Part->SetRelativeLocation(Origin);
        GetOwner()->AddInstanceComponent(Part);
        Part->RegisterComponent();
        return Part;
    };
    auto Shape = [this](USceneComponent* Parent, UMaterialInterface* DyeMaterial, FVector Center,
                        FVector Size, bool bRound=false, FRotator Rotation=FRotator::ZeroRotator)
    {
        auto* Part = NewObject<UStaticMeshComponent>(GetOwner());
        Part->SetMobility(EComponentMobility::Movable);
        Part->SetupAttachment(Parent);
        Part->SetStaticMesh(bRound ? Oval.Get() : Block.Get());
        Part->SetMaterial(0, DyeMaterial);
        Part->SetRelativeTransform(FTransform(Rotation, Center, Size / 100.));
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
        GetOwner()->AddInstanceComponent(Part);
        Part->RegisterComponent();
    };

    Weapon = Joint(this,FVector::ZeroVector);
    auto* Steel = Dye(FColor(202,228,243));
    Shape(Weapon, Ink, {-4,0,0}, {31,4,4});
    Shape(Weapon, Brass, {-18,0,0}, {5,5,6});
    Shape(Weapon, Brass, {10,0,0}, {4,10,15},true);
    Shape(Weapon, Iron, {BladeLength*.5+4,0,0}, {BladeLength-12,2.6,6});
    Shape(Weapon, Steel, {BladeLength*.5+6,0,-2.5}, {BladeLength-12,2.8,2.2});
    Shape(Weapon, Jade, {BladeLength*.38+9,1.4,1}, {BladeLength*.62,.5,.8});
    Shape(Weapon, Steel, {BladeLength-4,0,0}, {10,2.4,4},false,FRotator(23,0,0));
    if (Kind==ELQEnemyStyle::Ranged)
    {
        Shape(Weapon,Brass,{BladeLength-7,0,0},{22,22,22},true);
        Shape(Weapon,Iron,{BladeLength-7,0,0},{7,28,28},false,FRotator(0,0,45));
    }
    Torso = Joint(this, FVector(0,0,-4));
    Shape(Torso, Ink, {0,0,21}, {28,36,57}, true);
    Shape(Torso, Iron, {0,0,33}, {30,45,39}, true);
    Shape(Torso, Ink, {0,0,0}, {31,39,21}, true);
    Shape(Torso, Brass, {0,0,7}, {30,39,5});
    Shape(Torso, Red, {0,0,13}, {29,38,6});
    Shape(Torso, Brass, {-15,0,34}, {3,17,17}, false, FRotator(0,0,45));
    Shape(Torso, Jade, {-17,0,34}, {3,9,9}, false, FRotator(0,0,45));
    // 束发、面甲、围领和背后长巾
    Shape(Torso, Ink, {0,0,67}, {25,24,31}, true);
    Shape(Torso, Iron, {9,0,64}, {11,23,22}, true);
    Shape(Torso, Brass, {13,0,68}, {4,21,3});
    if (bRevenant)
    {
        auto* Bone=Dye(FColor(216,211,184));
        if (Kind==ELQEnemyStyle::Armored)
        {
            Shape(Torso,Iron,{0,0,28},{39,60,53},true);
            for (int N=0;N<4;++N)
            {
                Shape(Torso,Brass,FVector(18,0,11+N*10),{6,47,8});
            }
            for (int Side : {-1,1})
            {
                Shape(Torso,Iron,FVector(0,Side*34,43),{42,26,30});
                Shape(Torso,Brass,FVector(0,Side*34,32),{43,27,5});
            }
        }
        if (Kind==ELQEnemyStyle::Ranged) { Shape(Torso,Iron,{0,0,81},{72,72,10},true); }
        Shape(Torso,Bone,{15,0,57},{8,19,12},true);
        Shape(Torso,Iron,{1,0,79},{39,40,12},true);
        for (int Side : {-1,1})
        {
            Shape(Torso,Bone,FVector(5,Side*18,87),{6,6,28},false,FRotator(12,0,Side*25));
            Shape(Torso,Jade,FVector(16,Side*7,67),{5,9,4},false,FRotator(0,0,Side*24));
            Shape(Torso,Iron,FVector(-7,Side*28,46),{32,28,12},false,FRotator(0,0,Side*20));
        }
    }
    Shape(Torso, Ink, {-5,0,83}, {14,15,14}, true);
    Shape(Torso, Red, {-4,0,79}, {13,17,4});
    Shape(Torso, Red, {0,0,51}, {34,39,16}, true);
    Ribbon = Joint(Torso, {-16,-8,49});
    Shape(Ribbon, Red, {-1,0,-26}, {3,10,55});
    Shape(Ribbon, Brass, {-1,0,-50}, {3.3,10.5,2});
    for (int Side : {-1,1})
    {
        auto* Arm = Joint(Torso, FVector(0, 24*Side, 42));
        Arms.Add(Arm);
        Shape(Arm, Ink, {0,0,-14}, {14,14,36}, true);
        Shape(Arm, Iron, {0,0,-2}, {22,20,16}, true);
        Shape(Arm, Brass, {0,0,-7}, {19,18,3});
        Shape(Arm, Iron, {6,0,-39}, {14,13,32}, true, FRotator(25,0,0));
        Shape(Arm, Ink, {13,0,-53}, {14,12,15}, true);
        auto* Leg = Joint(this, FVector(0, 10*Side, -4));
        Thighs.Add(Leg);
        Shape(Leg, Ink, {0,0,-20}, {21,18,47}, true);
        Shape(Leg, Iron, FVector(0,Side*6,-13), {24,10,34}, true);
        auto* Shin = Joint(Leg, {0,0,-40});
        Shins.Add(Shin);
        Shape(Shin, Iron, {0,0,-17}, {16,15,41}, true);
        Shape(Shin, Brass, {0,0,-8}, {16,15,4});
        Shape(Shin, Ink, {5,0,-39}, {27,16,13}, true);
    }
}

void ULQTrainingAvatar::Pose(float DeltaSeconds, float Speed, bool bFalling, float RollFraction, const FLQBladePose& Blade)
{
    if (Shins.Num() != 2) { return; }
    const float Tuck = FMath::Sin(PI * RollFraction);
    Stride = FMath::FInterpTo(Stride, FMath::Clamp(Speed / 530.f, 0.f, 1.f), DeltaSeconds, 16.f);
    Phase = FMath::Fmod(Phase + DeltaSeconds * (4.f + Stride * 10.f), 2.f * PI);
    const float Wave = FMath::Sin(Phase);
    const float Bob = bFalling ? 0.f : (1.f - FMath::Abs(Wave)) * Stride * 3.f;
    SetRelativeLocationAndRotation(FVector(0,0,Bob-19*Tuck), FRotator(-360.f*RollFraction,0,0));
    Torso->SetRelativeRotation(FRotator(-10*Stride - 38*Tuck, 5*Wave*Stride+Blade.Weight*Blade.Direction.Y*32, 0));
    Ribbon->SetRelativeRotation(FRotator(-19-49*Stride+7*Wave, 9*Wave, 0));
    for (int Index=0; Index<2; ++Index)
    {
        const float Sign = Index ? 1.f : -1.f;
        const float Swing = bFalling ? 23*Sign : 35*Stride*Wave*Sign;
        const float Knee = bFalling ? 48.f : Stride*FMath::Max(0.f, -Sign*FMath::Cos(Phase))*52;
        Arms[Index]->SetRelativeRotation(FRotator(-Swing+36*Tuck,0,Sign*(bFalling ? 46 : 7)));
        Thighs[Index]->SetRelativeRotation(FRotator(Swing+.45f*Knee+76*Tuck,0,0));
        Shins[Index]->SetRelativeRotation(FRotator(-Knee-91*Tuck,0,0));
    }
    const FVector Shoulder = Torso->GetRelativeTransform().TransformPosition(Arms[1]->GetRelativeLocation());
    const FVector Wrist = Blade.Hand - Shoulder;
    const FVector RestWrist(13,0,-53);
    Arms[1]->SetRelativeRotation(Torso->GetRelativeRotation().Quaternion().Inverse() *
        FQuat::FindBetweenNormals(RestWrist.GetSafeNormal(),Wrist.GetSafeNormal()));
    Arms[1]->SetRelativeScale3D(FVector(Wrist.Size()/RestWrist.Size()));
    Weapon->SetRelativeLocationAndRotation(Blade.Hand,Blade.Direction.Rotation());
    Weapon->SetVisibility(Tuck < .12f,true);
}
