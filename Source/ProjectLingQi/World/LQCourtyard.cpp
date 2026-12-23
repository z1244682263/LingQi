#include "World/LQCourtyard.h"

#include "World/CourtyardLayout.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ALQCourtyard::ALQCourtyard()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Courtyard")));
    GetRootComponent()->SetMobility(EComponentMobility::Static);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(
        TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    StoneBlock = Cube.Object;
    Surface = Mat.Object;

    auto Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Dusk"));
    Sun->SetupAttachment(GetRootComponent());
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetRelativeRotation(FRotator(-43, -38, 0));
    Sun->SetIntensity(4.4f);
    Sun->SetLightColor(FLinearColor(.68f, .81f, 1.f));

    auto Fill = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("AmberFill"));
    Fill->SetupAttachment(GetRootComponent());
    Fill->SetMobility(EComponentMobility::Movable);
    Fill->SetCastShadows(false);
    Fill->SetRelativeRotation(FRotator(-24, 147, 0));
    Fill->SetIntensity(1.55f);
    Fill->SetLightColor(FLinearColor(1.f, .66f, .4f));

    auto Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Mist"));
    Fog->SetupAttachment(GetRootComponent());
    Fog->SetFogDensity(.035f);
    Fog->SetStartDistance(900.f);
    Fog->SetFogInscatteringColor(FLinearColor(.09f, .155f, .26f));
}

bool ALQCourtyard::BuildCourt()
{
    if (bBuilt || !StoneBlock || !Surface) { return false; }
    bBuilt = true;
    // 按颜色及碰撞分批，装饰不参与地面检测或镜头探测。
    auto Batch = [this](FColor Color, bool bSolid)
    {
        auto* Mesh = NewObject<UInstancedStaticMeshComponent>(this);
        Mesh->SetupAttachment(GetRootComponent());
        Mesh->SetMobility(EComponentMobility::Static);
        Mesh->SetStaticMesh(StoneBlock);
        Mesh->SetCollisionProfileName(bSolid ? TEXT("BlockAll") : TEXT("NoCollision"));
        Mesh->SetGenerateOverlapEvents(false);
        Mesh->SetCanEverAffectNavigation(false);
        auto* Dye = UMaterialInstanceDynamic::Create(Surface, Mesh);
        Dye->SetVectorParameterValue(TEXT("Color"), FLinearColor::FromSRGBColor(Color));
        Mesh->SetMaterial(0, Dye);
        AddInstanceComponent(Mesh);
        Mesh->RegisterComponent();
        return Mesh;
    };

    auto* Bed = Batch(FColor(107, 122, 139), true);
    auto* Stone = Batch(FColor(70, 82, 103), true);
    auto* Vermilion = Batch(FColor(151, 45, 33), true);
    auto* Steps = Batch(FColor(149, 145, 135), true);
    auto* Roof = Batch(FColor(32, 41, 58), false);
    auto* Brass = Batch(FColor(229, 164, 75), false);
    auto* Silk = Batch(FColor(252, 63, 30), false);
    auto Box = [](UInstancedStaticMeshComponent* Group, double X, double Y, double Z,
                  double Width, double Depth, double Height, double Yaw = 0.)
    {
        Group->AddInstance(FTransform(FRotator(0, Yaw, 0), FVector(X, Y, Z),
            FVector(Width, Depth, Height) / 100.0));
    };

    for (const LingQi::FBlock& B : LingQi::Court)
    {
        using LingQi::EBlock;
        auto* Group = Stone;
        if (B.Kind == EBlock::Ground) { Group = Bed; }
        if (B.Kind == EBlock::Pier || B.Kind == EBlock::Lintel) { Group = Vermilion; }
        if (B.Kind == EBlock::Step || B.Kind == EBlock::Hurdle) { Group = Steps; }
        Box(Group, B.X,B.Y,B.Z, B.Width,B.Depth,B.Height);
        if (B.Kind == EBlock::Wall || B.Kind == EBlock::Pier)
        {
            const int Top = B.Z + B.Height/2;
            Box(Roof, B.X,B.Y,Top+12, B.Width+60,B.Depth+60,24);
            Box(Brass, B.X,B.Y,Top-30, B.Width+3,B.Depth+3,6);
            Box(Roof, B.X,B.Y,24, B.Width+6,B.Depth+6,48);
        }
        if (Group == Steps)
        {
            Box(Brass, B.X - B.Width/2 + 3, B.Y, B.Height+.4, 6, B.Depth, .8);
        }
    }

    for (int X=-2300; X<=2300; X+=200) { Box(Roof, X,0,.15, 1.6,3400,.3); }
    for (int Y=-1600; Y<=1600; Y+=200) { Box(Roof, 0,Y,.16, 4800,1.6,.3); }
    // 内庭八边形演武线，内侧断开的金线标示行进方向。
    for (int I=0; I<8; ++I)
    {
        const double Angle = 45.0 * I;
        const double Radians = FMath::DegreesToRadians(Angle);
        Box(Brass, 690+465*FMath::Cos(Radians),465*FMath::Sin(Radians),.55, 6,386,1,Angle);
    }
    Box(Roof,-540,0,495, 270,1280,30);
    for (int Side : {-1,1})
    {
        Box(Brass,-950,Side*220,.45, 2140,5,.8);
        Box(Roof,-540,Side*545,520, 260,190,24);
        Box(Brass,-633,Side*325,440, 6,410,10);
        for (int X : {-1850, -850, 150, 1150, 2150})
        {
            Box(Roof, X,Side*1690,260, 48,28,520);
            Box(Silk, X,Side*1660,330, 39,36,72);
            Box(Brass, X,Side*1660,275, 5,5,40);
        }

        for (int X : {-540,1510})
        {
            const int Y = Side * (X < 0 ? 252 : 375);
            Box(Silk,X,Y,330, 55,55,86);
            Box(Brass,X,Y,378, 60,60,10);
            Box(Brass,X,Y,282, 60,60,10);
            Box(Brass,X,Y,252, 7,7,50);
            auto* Light = NewObject<UPointLightComponent>(this);
            Light->SetupAttachment(GetRootComponent());
            Light->SetMobility(EComponentMobility::Movable);
            Light->SetRelativeLocation(FVector(X-68, Y, 292));
            Light->SetCastShadows(false);
            Light->SetLightColor(FLinearColor(1.f, .20f, .035f));
            Light->SetIntensity(2700.f);
            Light->SetAttenuationRadius(490.f);
            AddInstanceComponent(Light);
            Light->RegisterComponent();
        }
    }
    UE_LOG(LogTemp, Display, TEXT("LingQi: courtyard built with %d blocking boxes."), int32(UE_ARRAY_COUNT(LingQi::Court)));
    return true;
}
