#include "Characters/LQTrainingAvatar.h"

#include "Characters/CostumeMesh.h"
#include "Combat/LQCombatComponent.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace LQCostume
{
enum { Body, Head, HairTail, Scarf, BladePart, Arm, Elbow, Palm, UpperLeg, LowerLeg, Hem, LimbCount=6 };
}

ULQTrainingAvatar::ULQTrainingAvatar()
{
    PrimaryComponentTick.bCanEverTick=false;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Fabric(TEXT("/Game/LingQi/Materials/M_Warden.M_Warden"));
    Surface=Fabric.Object;
}

void ULQTrainingAvatar::Assemble(float BladeLength,bool bRevenant,ELQEnemyStyle Kind)
{
    using namespace LQCostume;
    if (Parts.Num() || !ensure(Surface)) { return; }
    FPalette P(bRevenant,Kind);
    int32 Triangles=0;
    auto Part=[&](USceneComponent* Parent,V Position,auto Create)
    {
        FMesh Geometry;
        Create(Geometry);
        auto* Piece=NewObject<UProceduralMeshComponent>(GetOwner());
        Piece->SetupAttachment(Parent);
        Piece->SetRelativeLocation(Position);
        Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Piece->SetGenerateOverlapEvents(false);
        Piece->SetCanEverAffectNavigation(false);
        Piece->SetCastShadow(true);
        Geometry.Flush(Piece,Surface);
        Triangles+=Geometry.Indices.Num()/3;
        GetOwner()->AddInstanceComponent(Piece);
        Piece->RegisterComponent();
        Parts.Add(Piece);
    };
    Part(this,{},[&](FMesh& M){ MakeCoat(M,P); });
    Part(Parts[Body],{1.8,0,62},[&](FMesh& M){ MakeHead(M,P); });
    Part(Parts[Head],{-8.5,0,23},[&](FMesh& M){ MakeTail(M,P); });
    Part(Parts[Body],{-10,-6,55},[&](FMesh& M){ MakeSash(M,P); });
    Part(this,{},[&](FMesh& M){ MakeWeapon(M,P,BladeLength); });
    for (int S:{-1,1})
    {
        Part(this,{},[&](FMesh& M){ MakeSleeve(M,P,S); });
        Part(this,{},[&](FMesh& M){ MakeBracer(M,P,S); });
        Part(this,{},[&](FMesh& M){ MakeHand(M,P,S); });
        Part(this,{0,9.45*S,2},[&](FMesh& M){ MakeThigh(M,P,S); });
        Part(Parts.Last(),{0,0,-44},[&](FMesh& M){ MakeShin(M,P,S); });
        Part(this,{0,0,4},[&](FMesh& M){ MakeSkirt(M,P,S); });
    }
    UE_LOG(LogTemp,Display,TEXT("LQ_MODEL %s parts=%d triangles=%d"),*GetOwner()->GetName(),Parts.Num(),Triangles);
    FLQBladePose Rest;
    Pose(0,0,false,0,Rest);
}

void ULQTrainingAvatar::Pose(float DeltaSeconds,float Speed,bool bFalling,float RollFraction,const FLQBladePose& Blade)
{
    using namespace LQCostume;
    if (Parts.Num()!=Arm+2*LimbCount) { return; }
    Clock+=DeltaSeconds;
    const float Tuck=Sin(PI*RollFraction);
    Stride=FMath::FInterpTo(Stride,FMath::Clamp(Speed/570.f,0.f,1.f),DeltaSeconds,13.f);
    Phase=FMath::Fmod(Phase+DeltaSeconds*(4.f+Stride*10.f),2.f*PI);
    const double Wave=Sin(Phase), Cycle=Cos(Phase), Breathe=Sin(2.35*Clock);
    const double Bob=bFalling?0.0:(1.-FMath::Abs(Wave))*Stride*2.7;
    SetRelativeLocationAndRotation({0,0,Bob-15*Tuck},FRotator(-360*RollFraction,0,0));
    const double Twist=7*Wave*Stride+Blade.Weight*Blade.Direction.Y*32;
    Parts[Body]->SetRelativeLocationAndRotation({0,0,Breathe*.34},FRotator(-8*Stride-31*Tuck-1.2,Twist,Breathe*.86));
    Parts[Head]->SetRelativeRotation(FRotator(Breathe+4*Stride,-Twist*.77,1.4*Sin(Clock*1.32)));
    Parts[HairTail]->SetRelativeRotation(FRotator(-8*Stride+3*Sin(4*Clock),7*Sin(3*Clock),6*Wave*Stride));
    Parts[Scarf]->SetRelativeRotation(FRotator(-13-34*Stride+4*Sin(Clock*3.2),8*Sin(2.8*Clock),-3+4*Sin(Clock*3.4)));
    for (int Index=0;Index<2;++Index)
    {
        const double S=Index?1:-1;
        const int Offset=LimbCount*Index;
        const double Swing=bFalling?23*S:Stride*Wave*S*36;
        const double Bend=bFalling?47:Stride*FMath::Max(0.,-S*Cycle)*56;
        Parts[UpperLeg+Offset]->SetRelativeRotation(FRotator(4+Swing+.43*Bend+68*Tuck,0,-2.9*S));
        Parts[LowerLeg+Offset]->SetRelativeRotation(FRotator(-7-Bend-84*Tuck,0,0));
        Parts[Hem+Offset]->SetRelativeRotation(FRotator(-5-17*Stride+Swing*.46-25*Tuck,0,S*(2+Stride*4)));

        const V Shoulder=Parts[Body]->GetRelativeTransform().TransformPosition({.7,19.68*S,50});
        V Hand=Index ? Blade.Hand : V(10-Swing*.63,-27-4*Stride,-10+FMath::Abs(Swing)*.38);
        if (!Index) { Hand=FMath::Lerp(Hand,V(24,-31,21),double(Blade.Weight)); }
        Hand=FMath::Lerp(Hand,V(14,25*S,15),double(Tuck));
        const V Delta=Hand-Shoulder;
        const double Half=Delta.Size()*.5;
        const V Axis=Delta.GetSafeNormal();
        const V Back(-1,S*.53,-.79);
        const V Pole=(Back-Axis*(Back|Axis)).GetSafeNormal();
        const V Joint=(Shoulder+Hand)*.5+Pole*FMath::Sqrt(FMath::Max(0.,32.2*32.2-Half*Half));
        auto Link=[&](int Id,V A,V B,double Length)
        {
            const V Dir=B-A;
            auto* LinkPart=Parts[Id+Offset].Get();
            LinkPart->SetRelativeLocationAndRotation(A,FQuat::FindBetweenNormals(-V::UpVector,Dir.GetSafeNormal()));
            LinkPart->SetRelativeScale3D({1,1,Dir.Size()/Length});
        };
        Link(Arm,Shoulder,Joint,31);
        Link(Elbow,Joint,Hand,31);
        Parts[Palm+Offset]->SetRelativeLocationAndRotation(Hand,Index ? Blade.Direction.Rotation():FRotator(0,0,-8));
    }
    Parts[BladePart]->SetRelativeLocationAndRotation(Blade.Hand,Blade.Direction.Rotation());
    Parts[BladePart]->SetVisibility(Tuck<.12f,true);
}
