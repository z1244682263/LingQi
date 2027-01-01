#include "World/LQOldStreet.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Characters/CostumeMesh.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

#include "World/LQQuarter.h"
using namespace LQDistrict;

ALQOldStreet::ALQOldStreet()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.TickGroup=TG_PostUpdateWork;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("OldStreet")));
    GetRootComponent()->SetMobility(EComponentMobility::Static);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> A(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> B(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> C(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> D(TEXT("/Game/LingQi/Materials/M_OldStreet.M_OldStreet"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> E(TEXT("/Game/RakshasaStreet/Materials/M_Horizon.M_Horizon"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> F(TEXT("/Game/LingQi/Materials/M_Warden.M_Warden"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> G(TEXT("/Game/RakshasaStreet/Materials/M_Silt.M_Silt"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> H(TEXT("/Game/RakshasaStreet/Materials/M_Veil.M_Veil"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> I(TEXT("/Game/RakshasaStreet/Materials/M_Patina.M_Patina"));
    Asphalt=G.Object; Curtain=H.Object; Plaster=I.Object;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> W(TEXT("/Game/RakshasaStreet/Materials/M_Weather.M_Weather"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> T(TEXT("/Game/RakshasaStreet/Materials/M_Furrow.M_Furrow"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> L(TEXT("/Game/RakshasaStreet/Materials/M_Elm.M_Elm"));
    Weather=W.Object; Furrow=T.Object; Grain=L.Object;
    Cube=A.Object; Ball=B.Object; Cylinder=C.Object; Stone=D.Object; Sky=E.Object; Bark=F.Object;
    auto Sun=CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Moon"));
    Sun->SetupAttachment(GetRootComponent());
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetRelativeRotation(FRotator(-57,158,0));
    Sun->SetIntensity(1.32f);
    Sun->SetLightColor(FLinearColor(.38f,.64f,.92f));
    auto Rim=CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Rim"));
    Rim->SetupAttachment(GetRootComponent());
    Rim->SetMobility(EComponentMobility::Movable);
    Rim->SetCastShadows(false);
    Rim->SetRelativeRotation(FRotator(-27,-37,0));
    Rim->SetIntensity(1.21f);
    Rim->SetLightColor(FLinearColor(.61f,.72f,.98f));
    auto Fog=CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("HarborMist"));
    Fog->SetupAttachment(GetRootComponent());
    Fog->SetStartDistance(980);
    Fog->SetFogDensity(.239f);
    Fog->SetFogHeightFalloff(.41f);
    Fog->SetFogMaxOpacity(.978f);
    Fog->SetFogCutoffDistance(52500);
    Fog->SetFogInscatteringColor(FLinearColor(.04f,.098f,.192f));
}

ALQOldStreet::FBatch* ALQOldStreet::Batch(uint32 Hex,float Light,bool bSolid,int Shape,bool bRoad)
{
    auto* Mesh=NewObject<UInstancedStaticMeshComponent>(this);
    Mesh->SetupAttachment(GetRootComponent());
    Mesh->SetMobility(EComponentMobility::Static);
    Mesh->SetStaticMesh(Shape==0?Cube.Get():Shape==1?Ball.Get():Cylinder.Get());
    Mesh->SetCollisionProfileName(bSolid?TEXT("BlockAll"):TEXT("NoCollision"));
    Mesh->SetGenerateOverlapEvents(false);
    Mesh->SetCanEverAffectNavigation(false);
    Mesh->SetCastShadow(Light<.5f);
    auto* Mat=UMaterialInstanceDynamic::Create(Light<.35f && Shape==0?Weather.Get():Stone.Get(),Mesh);
    Mat->SetVectorParameterValue(TEXT("Dye"),FLinearColor::FromSRGBColor(FColor(Hex>>16,(Hex>>8)&255,Hex&255)));
    Mat->SetScalarParameterValue(TEXT("Radiance"),Light);
    Mat->SetScalarParameterValue(TEXT("Paving"),bRoad?1.f:0.f);
    Mesh->SetMaterial(0,Mat);
    if (GetWorld()->GetMapName().EndsWith(TEXT("MainWorld"))) { Mesh->SetFlags(RF_Transient); }
    else { AddInstanceComponent(Mesh); }
    Mesh->RegisterComponent();
    return Mesh;
}

void ALQOldStreet::Box(FBatch* Group,V Center,V Size,FRotator Rot)
{
    Group->AddInstance(FTransform(Rot,Center,Size/100.));
}
void ALQOldStreet::Beam(FBatch* Group,V A,V B,double Width,double Depth)
{
    Box(Group,(A+B)*.5,{V::Dist(A,B)+.35,Width,Depth>0?Depth:Width},(B-A).Rotation());
}
void ALQOldStreet::LightAt(V Site,FLinearColor Color,float Intensity,float Range)
{
    auto* Light=NewObject<UPointLightComponent>(this);
    Light->SetupAttachment(GetRootComponent());
    Light->SetMobility(EComponentMobility::Movable);
    Light->SetRelativeLocation(Site);
    Light->SetLightColor(Color);
    Light->SetIntensity(Intensity);
    Light->SetAttenuationRadius(Range);
    Light->SetCastShadows(Site.X>15800 && Intensity>5000);
    if (GetWorld()->GetMapName().EndsWith(TEXT("MainWorld"))) { Light->SetFlags(RF_Transient); }
    else { AddInstanceComponent(Light); }
    Light->RegisterComponent();
}
void ALQOldStreet::Lantern(V Point,double Scale,bool bLit)
{
    auto Detail=[&](int Index,double Z,double Width,double Height)
    { Box(Batches[Index],Point+V(0,0,Z*Scale),V(Width,Width,Height)*Scale); };
    Detail(14,0,49,61); Detail(15,0,51,44);
    Detail(Bronze,32,30,8); Detail(Bronze,-32,30,8);
    Detail(Knot,-56,5,46); Detail(Candle,-39,7,5);
    for(int I=-2;I<=2;++I) { Detail(16,I*9,51-1.54*I*I,1.33); }
    if(bLit) { LightAt(Point+V(0,0,-15),FLinearColor(1,.225f,.05f),2650*Scale,520*Scale); }
}

void ALQOldStreet::Tick(float Delta)
{
    Super::Tick(Delta);
    if (!GetWorld()->GetMapName().EndsWith(TEXT("MainWorld"))) { SetActorTickEnabled(false); return; }
    const auto* PC=GetWorld()->GetFirstPlayerController();
    if (PC && PC->PlayerCameraManager)
    {
        SetGateOpening(FMath::SmoothStep(650.,829.,PC->PlayerCameraManager->GetCameraLocation().X));
    }
}

void ALQOldStreet::PostRegisterAllComponents()
{
    Super::PostRegisterAllComponents();
    if (!IsTemplate() && GetWorld() && GetWorld()->GetMapName().EndsWith(TEXT("MainWorld")) && Build()) { SetProgress(3); }
}

bool ALQOldStreet::Build()
{
    if (!Batches.IsEmpty()) { return true; }
    if (!Weather || !Grain || !Furrow || !Asphalt || !Curtain || !Plaster || !Cube || !Ball || !Cylinder || !Sky || !Stone || !Bark) { return false; }
    for(int I=0;I<14;++I)
    {
        const float Bright=I==Scarlet?.27f:I==Candle?1.92f:I==Cold?1.68f:I==Cyan?.57f:I==Paper?.28f:.038f;
        Batches.Add(Batch(Tints[I],Bright));
    }
    Batches.Add(Batch(0xff340e,3.2,false,1));
    Batches.Add(Batch(0xff4616,2.1,false,1));
    Batches.Add(Batch(0x81230e,.06,false,2));
    auto* Dome=Batch(0,0,false,1);
    Dome->SetMaterial(0,Sky);
    Dome->SetCastShadow(false);
    Box(Dome,{8600,0,0},{155000,155000,155000});
    Road(); Buildings(); LaneDetails(); Gate(); Hillside(); Summit(); BuildTree(); Skyline();
    // Cooked stateless emitters require the Niagara template registry to be initialized.
    // Loading from the class default constructor runs before plugin startup in standalone builds.
    if (FApp::CanEverRender() && !Motes)
    {
        Motes=LoadObject<UNiagaraSystem>(nullptr,TEXT("/Game/RakshasaStreet/FX/NS_Motes.NS_Motes"));
    }
    if (Motes && FApp::CanEverRender())
    {
        for (double S:{-1.,1.})
        {
            for(const V Site:{V(777,S*339,-33),V(16405,-495+S*411,1572)})
            {
                auto* Spray=NewObject<UNiagaraComponent>(this,NAME_None,RF_Transient);
                Spray->SetAsset(Motes);
                Spray->SetupAttachment(GetRootComponent());
                Spray->SetRelativeLocation(Site);
                Spray->SetRelativeScale3D(V(.16,.23,.3));
                Spray->RegisterComponent();
                Spray->Activate(true);
            }
        }
    }
    for(int N=0;N<3;++N)
    {
        const double Z=N==2?Top:0;
        auto* Wall=Batch(0x6eccc9,.24f,true);
        Wards.Add(Wall);
        const double Span=N==2?4160:2020;
        Box(Wall,{double(Barrier[N]),0,Z+154},{5,Span,422});
        Wall->SetCastShadow(false);
        Wall->SetHiddenInGame(true);
        Wall->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
        auto* Edge=Batch(0x66bfd0,.88f);
        WardEdges.Add(Edge);
        const double X=Barrier[N];
        for(int K=-1;K<=1;++K)
        { Box(Edge,{X+K*13,0,Z+2},{K?1.8:5.2,Span,2}); }
        for(int J=-12;J<=12;++J)
        {
            const double Y=Span*J/25.;
            for (double D:{-1.,1.})
            {
                Beam(Edge,{X,Y,Z+12},{X,Y+13*D,Z+35},1.6);
                Beam(Edge,{X,Y+13*D,Z+35},{X,Y,Z+58},1.6);
            }
        }
    }
    Rear=Batch(0x397888,.91,true);
    Rear->SetVisibility(false);
    Rear->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
    SealTrace=Batch(0x53cdda,2.3);
    SetProgress(0);
    UE_LOG(LogTemp,Display,TEXT("LQ_STREET built, %d steps, 3 seals"),Steps);
    return true;
}
void ALQOldStreet::SetProgress(int Cleared)
{
    for(int I=0;I<Wards.Num();++I)
    {
        WardEdges[I]->SetVisibility(I>=Cleared);
        Wards[I]->SetCollisionEnabled(I>=Cleared?ECollisionEnabled::QueryAndPhysics:ECollisionEnabled::NoCollision);
    }
    Rear->ClearInstances();
    SealTrace->ClearInstances();
}
void ALQOldStreet::ShutBehind(int Zone)
{
    Rear->ClearInstances();
    SealTrace->ClearInstances();
    const double Z=Zone==2?Top:0;
    // Keep the shared summit arena open from the trial spawn, independent of the story trigger.
    const double X=Zone==2?Landing+180.:Trigger[Zone]-270.;
    const double Span=Zone==2?4120:1980;
    Box(Rear,{X,0,Z+182},{6,Span,392});
    for(double D:{-1.,1.}) { Box(SealTrace,{X+8*D,0,Z+3},{3,Span,4}); }
    for(int I=-16;I<=16;++I)
    {
        Box(SealTrace,{X,Span/34*I,Z+22},{4,4,48});
    }
}

void ALQOldStreet::Road()
{
    auto* Pave=Batch(0x526471,.06f,true,0,true);
    Pave->SetMaterial(0,Asphalt);
    auto* Side=Batch(0x41555b,.052f,true);
    auto* Treads=Batch(0x41555a,.07f,true);
    auto* Bound=Batch(0x1e2c38,.04f,true);
    Box(Pave,{4300,0,-80},{10200,2110,160});
    Box(Bound,{-724,0,400},{48,2200,860});
    Box(Pave,{15700,0,Top-90},{6200,3990,180});
    auto* Backstop=Batch(0,0,true);
    Backstop->SetHiddenInGame(true);
    Backstop->SetCastShadow(false);
    Box(Backstop,{18840,0,Top+230},{80,4040,476});
    for(double S:{-1.,1.})
    {
        Box(Bound,{4300,987*S,485},{10200,110,1070});
        Box(Side,{4300,805*S,6},{10200,255,12});
        for(int I=0;I<85;++I)
        {
            Box(Batches[Rock],{-640.+120*I,674*S,8},{118,17,16});
            if(I%4==0)
            {
                for (int J=0;J<8;++J)
                { Box(Batches[NightInk],{-661.+120*I+J*5,644*S,.6},{3.5,31,1}); }
            }
        }
        Box(Bound,{15700,1990*S,Top+97},{6220,70,202});
        Box(Bound,{12632,1430*S,Top+51},{64,1330,286});
        for(int I=0;I<=16;++I)
        {
            const double X=12620.+I*382;
            Box(Batches[Iron],{X,1944*S,Top+103},{19,19,212});
            Box(Batches[Rock],{X,1944*S,Top+211},{29,29,11});
        }
        for(double H:{74.,199.}) { Box(Batches[Iron],{15700,1944*S,Top+H},{6180,12,12}); }
    }
    for(int I=0;I<Steps;++I)
    {
        const double X=StairX+(I+.5)*Tread,H=(I+1)*Rise;
        Box(Treads,{X,0,H*.5-30},{Tread,1550,H+60});
        Box(Batches[Rock],{X-17,0,H+.5},{6,1510,1});
        for (double S:{-1.,1.})
        {
            Box(Bound,{X,S*833,H-110},{Tread,180,640});
            Box(Batches[Rock],{X,S*830,H+207},{Tread+1,192,15});
            if(I%10==4)
            {
                Box(Batches[Slate],{X,S*706,H+55},{24,24,114});
                Box(Batches[Cold],{X,S*706,H+127},{22,22,33});
                Box(Batches[Iron],{X,S*706,H+147},{33,33,8});
                if (I%20==4) { LightAt({X,S*641,H+126},FLinearColor(.13f,.85f,.94f),2900,480); }
            }
        }
    }
    auto* Cracks=Batch(0x030508);
    auto* Ember=Batch(0x92221c,.73);
    auto* Scar=Batch(0x233236,.01);
    FRandomStream R(221),Chip(837);
    V A{2120,-15,1};
    for(int I=0;I<78;++I)
    {
        const V B(A.X+R.FRandRange(46,118),FMath::Clamp(A.Y+R.FRandRange(-57,57),-243.,243.),1);
        const double Width=R.FRandRange(7,19)+24*FMath::Exp(-FMath::Square((I-41.)/9.));
        Beam(Scar,A-V(0,0,.56),B-V(0,0,.56),Width+8,1.);
        for(int J=0;J<8;++J)
        {
            const V P=FMath::Lerp(A,B,J/8.);
            const V Q=FMath::Lerp(A,B,(J+1)/8.);
            Beam(Cracks,P,Q,Width*Chip.FRandRange(.63,1.24),1.35);
            const double S=J%2?1:-1;
            const V End=P+V(Chip.FRandRange(-25,30),S*Chip.FRandRange(10,56),0);
            Beam(Cracks,P,End,Chip.FRandRange(.5,3.),.52);
            Box(Scar,End,{Chip.FRandRange(1,6),Chip.FRandRange(1,4),Chip.FRandRange(.5,2)},FRotator(9,J*51,12));
        }
        if(I>30 && I<54 && I%4!=0) { Beam(Ember,A+V(0,0,.86),B+V(0,0,.86),2.1,1); }
        if(I%3==1)
        {
            V Split=A;
            for(int K=0;K<4;++K)
            {
                V C=Split+V(R.FRandRange(-42,79),((I%2)?1:-1)*R.FRandRange(35,131),0);
                V Last=Split;
                for(int L=1;L<=7;++L)
                {
                    const V Next=L==7?C:FMath::Lerp(Split,C,L/7.)+V(Chip.FRandRange(-9,9),Chip.FRandRange(-6,6),0);
                    Beam(Cracks,Last,Next,(6.-K*1.46)*Chip.FRandRange(.5,1.45),.9);
                    Last=Next;
                }
                if (K==1) { Beam(Cracks,C,C+V(76,-39,0),3,.7); }
                Split=C;
            }
        }
        A=B;
    }
}


ALQOldStreet::FBatch* ALQOldStreet::Facade(uint32 Hex)
{
    auto* Station=Batch(Hex);
    auto* Mat=UMaterialInstanceDynamic::Create(Plaster,Station);
    Mat->SetVectorParameterValue(TEXT("Dye"),FLinearColor::FromSRGBColor(FColor(Hex>>16,(Hex>>8)&255,Hex&255)));
    Station->SetMaterial(0,Mat);
    return Station;
}

void ALQOldStreet::Scenery(UProceduralMeshComponent* Part)
{
    Part->SetupAttachment(GetRootComponent());
    Part->SetMobility(EComponentMobility::Static);
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Part->SetCanEverAffectNavigation(false);
    if (GetWorld()->GetMapName().EndsWith(TEXT("MainWorld"))) { Part->SetFlags(RF_Transient); }
    else { AddInstanceComponent(Part); }
    Part->RegisterComponent();
}

void ALQOldStreet::SetGateOpening(float Amount)
{
    if (!GateVeil || FMath::IsNearlyEqual(LastOpening,Amount)) { return; }
    LastOpening=Amount;
    GateVeil->SetScalarParameterValue(TEXT("Opening"),-36+650*Amount);
}
