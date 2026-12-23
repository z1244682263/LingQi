#include "AI/LQSpiritBolt.h"

#include "Combat/LQCombatComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ALQSpiritBolt::ALQSpiritBolt()
{
    PrimaryActorTick.bCanEverTick=true;
    InitialLifeSpan=4;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Ball(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Base(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Orb=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Orb"));
    Orb->SetupAttachment(GetRootComponent());
    Orb->SetStaticMesh(Ball.Object);
    Orb->SetMaterial(0,Base.Object);
    Orb->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Orb->SetRelativeScale3D(FVector(.54,.32,.32));
    Orb->SetCastShadow(false);
    auto* Glow=CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
    Glow->SetupAttachment(GetRootComponent());
    Glow->SetRelativeLocation(FVector(0,0,30));
    Glow->SetMobility(EComponentMobility::Movable);
    Glow->SetIntensity(1800);
    Glow->SetAttenuationRadius(185);
    Glow->SetCastShadows(false);
    Glow->SetLightColor(FLinearColor(.1f,.68f,1.f));
}

void ALQSpiritBolt::Fire(FVector Direction,float Speed,float Power)
{
    Flight=Direction.GetSafeNormal()*Speed;
    Damage=Power;
    if (auto* Dye=Orb->CreateDynamicMaterialInstance(0))
    { Dye->SetVectorParameterValue(TEXT("Color"),FLinearColor(.04f,.85f,2.f)); }
}

void ALQSpiritBolt::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    auto* Source=IsValid(GetOwner()) ? GetOwner()->FindComponentByClass<ULQCombatComponent>() : nullptr;
    if (!Source || Source->Health()<=0) { Destroy(); return; }
    const FVector Start=GetActorLocation(), End=Start+Flight*DeltaSeconds;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(LingQiProjectile),false,GetOwner());
    Query.AddIgnoredActor(this);
    FCollisionObjectQueryParams Types(ECC_Pawn);
    Types.AddObjectTypesToQuery(ECC_WorldStatic);
    Types.AddObjectTypesToQuery(ECC_WorldDynamic);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByObjectType(Hit,Start,End,FQuat::Identity,Types,FCollisionShape::MakeSphere(16),Query))
    {
        if (auto* Actor=Hit.GetActor())
        {
            if (auto* Victim=Actor->FindComponentByClass<ULQCombatComponent>())
            { Victim->Receive(GetOwner(),Damage); }
        }
        Destroy();
        return;
    }
    SetActorLocation(End);
}
