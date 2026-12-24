#include "World/LQOldStreet.h"
#include "Characters/CostumeMesh.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
using V=FVector;
using namespace LQStreet;
constexpr uint32 Tints[]={0x19202a,0x324454,0x607581,0x64272b,0xb18452,0xff4322,
    0xffbc56,0x54e6ff,0x397787,0xadb3a9,0x211821,0x17202a,0x7f1b1b,0x254650};
enum { NightInk, Iron, Rock, Oak, Bronze, Scarlet, Candle, Cold, Cyan, Paper, Wire, Slate, Knot, Mist };
}

ALQOldStreet::ALQOldStreet()
{
    PrimaryActorTick.bCanEverTick=false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("OldStreet")));
    GetRootComponent()->SetMobility(EComponentMobility::Static);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> A(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> B(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> C(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> D(TEXT("/Game/LingQi/Materials/M_OldStreet.M_OldStreet"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> E(TEXT("/Game/LingQi/Materials/M_NightSky.M_NightSky"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> F(TEXT("/Game/LingQi/Materials/M_Warden.M_Warden"));
    Cube=A.Object; Ball=B.Object; Cylinder=C.Object; Stone=D.Object; Sky=E.Object; Bark=F.Object;
    auto Sun=CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Moon"));
    Sun->SetupAttachment(GetRootComponent());
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetRelativeRotation(FRotator(-57,158,0));
    Sun->SetIntensity(2.65f);
    Sun->SetLightColor(FLinearColor(.39f,.64f,1));
    auto Rim=CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Rim"));
    Rim->SetupAttachment(GetRootComponent());
    Rim->SetMobility(EComponentMobility::Movable);
    Rim->SetCastShadows(false);
    Rim->SetRelativeRotation(FRotator(-27,-37,0));
    Rim->SetIntensity(2.9f);
    Rim->SetLightColor(FLinearColor(.78f,.71f,.91f));
    auto Fog=CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("HarborMist"));
    Fog->SetupAttachment(GetRootComponent());
    Fog->SetStartDistance(540);
    Fog->SetFogDensity(.047f);
    Fog->SetFogHeightFalloff(.17f);
    Fog->SetFogMaxOpacity(.88f);
    Fog->SetFogCutoffDistance(46000);
    Fog->SetFogInscatteringColor(FLinearColor(.022f,.094f,.163f));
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
    auto* Mat=UMaterialInstanceDynamic::Create(Stone,Mesh);
    Mat->SetVectorParameterValue(TEXT("Dye"),FLinearColor::FromSRGBColor(FColor(Hex>>16,(Hex>>8)&255,Hex&255)));
    Mat->SetScalarParameterValue(TEXT("Radiance"),Light);
    Mat->SetScalarParameterValue(TEXT("Paving"),bRoad?1.f:0.f);
    Mesh->SetMaterial(0,Mat);
    AddInstanceComponent(Mesh);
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
    Light->SetCastShadows(false);
    AddInstanceComponent(Light);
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

bool ALQOldStreet::Build()
{
    if (!Cube || !Ball || !Cylinder || !Sky || !Stone || !Bark) { return false; }
    for(int I=0;I<14;++I)
    {
        const float Bright=I==Scarlet?2.2f:I==Candle?3.8f:I==Cold?2.15f:I==Cyan?.76f:I==Paper?.28f:.038f;
        Batches.Add(Batch(Tints[I],Bright));
    }
    Batches.Add(Batch(0xff340e,3.2,false,1));
    Batches.Add(Batch(0xff4616,2.1,false,1));
    Batches.Add(Batch(0x81230e,.06,false,2));
    auto* Dome=Batch(0,0,false,1);
    Dome->SetMaterial(0,Sky);
    Dome->SetCastShadow(false);
    Box(Dome,{8600,0,0},{155000,155000,155000});
    Road(); Buildings(); Gate(); Summit(); BuildTree(); Skyline();
    for(int N=0;N<3;++N)
    {
        const double Z=N==2?Top:0;
        auto* Wall=Batch(0x67c1cc,.68,true);
        Wards.Add(Wall);
        const double Span=N==2?4160:2020;
        for(int I=-1;I<=1;++I)
        {
            Box(Wall,{double(Barrier[N]),0,Z+151+I*108},{6,Span,5});
        }
        for(int I=-10;I<=10;++I)
        {
            Box(Wall,{double(Barrier[N]),I*Span/21.,Z+142},{6,1.4,392});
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
        Wards[I]->SetVisibility(I>=Cleared);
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
    const double X=Trigger[Zone]-270.;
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
    auto* Side=Batch(0x3d4856,.06f,true);
    auto* Bound=Batch(0x1e2c38,.04f,true);
    Box(Pave,{4300,0,-80},{10200,2110,160});
    Box(Bound,{-724,0,400},{48,2200,860});
    Box(Pave,{15700,0,Top-90},{6200,3990,180});
    Box(Bound,{18840,0,Top+230},{80,4040,476});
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
        for(int I=0;I<=14;++I)
        {
            Box(Batches[Rock],{12664.+I*430,1982*S,Top+118},{84,94,260});
            Box(Batches[Bronze],{12664.+I*430,1982*S,Top+229},{90,100,12});
        }
    }
    for(int I=0;I<Steps;++I)
    {
        const double X=StairX+(I+.5)*Tread,H=(I+1)*Rise;
        Box(Pave,{X,0,H*.5-30},{Tread,1550,H+60});
        Box(Batches[Rock],{X-17,0,H+.5},{6,1510,1});
        for (double S:{-1.,1.})
        {
            Box(Bound,{X,S*833,H-110},{Tread,180,640});
            Box(Batches[Rock],{X,S*830,H+207},{Tread+1,192,15});
            if(I%10==4)
            {
                Box(Batches[NightInk],{X,S*701,H+98},{11,11,200});
                Box(Batches[Bronze],{X,S*696,H+195},{72,39,14});
                Lantern({X,S*670,H+140},1.6,I%20==4);
            }
        }
    }
    auto* Cracks=Batch(0x121425);
    FRandomStream R(221);
    V A{2120,-15,1};
    for(int I=0;I<78;++I)
    {
        const V B(A.X+R.FRandRange(46,118),FMath::Clamp(A.Y+R.FRandRange(-57,57),-243.,243.),1);
        Beam(Cracks,A,B,R.FRandRange(7,24),1.35);
        if(I%4!=0) { Beam(Batches[Cold],A+V(0,0,.83),B+V(0,0,.83),2,1); }
        if(I%3==1)
        {
            V Split=A;
            for(int K=0;K<4;++K)
            {
                V C=Split+V(R.FRandRange(-42,79),((I%2)?1:-1)*R.FRandRange(28,83),0);
                Beam(Cracks,Split,C,9-K*2,.9);
                Split=C;
            }
        }
        A=B;
    }
}

void ALQOldStreet::Buildings()
{
    auto* Glass=Batch(0x0b2031,.21);
    auto* Amber=Batch(0xffce91,1.42);
    auto* Aqua=Batch(0x80d3d6,.69);
    auto* Roof=Batch(0x366076,.1);
    auto* Dust=Batch(0xb4cbff,2.6,false,1);
    for (double S:{-1.,1.})
    {
        for(int I=0;I<13;++I)
        {
            const double X=-315+I*795;
            const double Y=S*958;
            const int Storeys=Dice.RandRange(4,8);
            const double H=392+Storeys*314;
            auto* Wall=Batches[I%3==0?Iron:I%3==1?Mist:Slate].Get();
            Box(Wall,{X,Y+S*581,H/2},{789,1212,H});
            Box(Batches[NightInk],{X,Y+S*580,H},{813,1240,38});
            Box(Batches[Iron],{X-130,Y+S*327,H+144},{314,332,276});
            for(int K=0;K<Storeys;++K)
            {
                const double H0=410+314*K;
                Box(Batches[Rock],{X,Y-S*45,H0},{799,71,16});
                for (int J=0;J<3;++J)
                {
                    const double WX=X+247*(J-1);
                    Box(Batches[NightInk],{WX,Y-S*33,H0+145},{180,18,191});
                    const int Choice=Dice.RandRange(0,9);
                    Box(Choice>8?Amber:Choice>=7?Aqua:Glass,{WX,Y-S*46,H0+145},{162,12,160});
                    Box(Wall,{WX,Y-S*56,H0+145},{7,10,166});
                    Box(Wall,{WX,Y-S*56,H0+175},{170,10,7});
                    Box(Batches[Rock],{WX,Y-S*59,H0+58},{194,39,12});
                    if ((J+K+I)%4==0)
                    {
                        Box(Batches[Rock],{WX+77,Y-S*76,H0+88},{89,56,65});
                        for(int N=0;N<6;++N) { Box(Batches[Iron],{WX+73,Y-S*105,H0+69+N*8},{60,6,4}); }
                    }
                }
                if(K%3==1)
                {
                    Box(Batches[Iron],{X,Y-S*96,H0+6},{715,142,18});
                    Box(Batches[NightInk],{X,Y-S*163,H0+108},{736,6,8});
                    for(int N=0;N<27;++N) { Box(Batches[NightInk],{X-352+N*27,Y-S*163,H0+56},{5,5,105}); }
                }
            }
            Box(Batches[NightInk],{X,Y-S*43,190},{746,40,362});
            for(int N=0;N<2;++N)
            {
                const double Mid=X+(N?178:-178);
                if((N+I)%3)
                {
                    Box(Wall,{Mid,Y-S*66,153},{327,15,279});
                    for (int K=0;K<24;++K) { Box(Batches[Iron],{Mid,Y-S*77,22.+K*11.4},{321,8,4}); }
                }
                else
                {
                    Box(Glass,{Mid,Y-S*70,160},{310,17,269});
                    for(int J=-2;J<=2;++J)
                    {
                        Box(I%2?Amber:Aqua,{Mid+60*J,Y-S*82,221},{54,5,94});
                        Box(Batches[Iron],{Mid+60*J,Y-S*82,82},{54,6,103});
                        Box(Batches[NightInk],{Mid+60*J,Y-S*85,220},{4,4,104});
                    }
                }
            }
            Box(Batches[I%3?Iron:Oak],{X,Y-S*91,329},{722,91,97});
            Box(Batches[Bronze],{X,Y-S*141,369},{728,9,6});
            Box(Roof,{X,Y-S*134,280},{749,166,12},FRotator(0,0,-14*S));
            for(int J=-14;J<=14;++J)
            {
                Box(Batches[NightInk],{X+J*25,Y-S*142,283},{5,166,10},FRotator(0,0,-14*S));
            }
            for (double D:{-1.,1.}) { Lantern({X+310*D,Y-S*171,222},1.05,I%2==0 && D==S); }
            // Double-sided projecting shop signs with geometric seals and small linework.
            if(I>1)
            {
                const double SX=X+276, SY=Y-S*208;
                const double Z=I%2?630:822;
                Box(Batches[NightInk],{SX,SY,Z},{44,161,369});
                Box(I%3==0?Amber:Aqua,{SX-25,SY,Z},{9,140,342});
                Box(Batches[Slate],{SX-31,SY,Z},{5,130,331});
                for(int J=-1;J<=1;++J)
                {
                    auto* Neon=I%3==0?Batches[Candle].Get():Batches[Cold].Get();
                    V Center(SX-36,SY,Z+J*99);
                    for(double D:{-1.,1.})
                    {
                        Beam(Neon,Center+V(0,D*34,0),Center+V(0,0,39),4);
                        Beam(Neon,Center+V(0,D*34,0),Center-V(0,0,39),4);
                    }
                    Box(Neon,Center,{4,9,48});
                    Box(Neon,Center+V(0,0,J*7),{4,39,7});
                }
                for(double D:{-1.,1.}) { Box(Batches[Iron],{SX,SY+S*101,Z+D*119},{16,202,14}); }
            }
            Box(Batches[Iron],{X-372,Y-S*98,539},{18,18,1063});
            for(int N=0;N<5;++N)
            {
                Box(Batches[Rock],{X-372,Y-S*98,194.+N*175},{23,23,15});
            }
            for(int N=0;N<12;++N)
            {
                const double Offset=Dice.FRandRange(-352,352);
                Box(Batches[N%2?Iron:Rock],{X+Offset,S*Dice.FRandRange(576,796),15},
                    {Dice.FRandRange(9,42),Dice.FRandRange(7,29),Dice.FRandRange(4,18)},FRotator(0,Dice.FRandRange(0,180),-8));
            }
        }
        for(int I=0;I<8;++I)
        {
            const double X=1670+I*1050+(S>0?405:0);
            const V Q(X,S*738,0);
            Beam(Batches[NightInk],Q,Q+V(0,0,476),14);
            Beam(Batches[Iron],Q+V(0,0,447),Q+V(0,-S*131,492),11);
            Box(Batches[NightInk],Q+V(0,-S*137,484),{40,95,21});
            Box(Batches[Cold],Q+V(0,-S*137,472),{36,79,6});
            LightAt(Q+V(0,-S*160,431),FLinearColor(.21f,.76f,1.f),8700,840);
            if (I%2==0) { Box(Batches[Bronze],Q+V(0,0,68),{29,28,114}); }
        }
    }
    for(int I=0;I<5;++I)
    {
        for(int J=0;J<3;++J)
        {
            V Last=V::ZeroVector;
            for(int K=0;K<=20;++K)
            {
                const double Y=(K-10)*95;
                const V Point(2110+I*1680+J*38+Y*.24,Y,737+Y*Y*.00018+J*28);
                if(K>0) { Beam(Batches[Wire],Last,Point,3); }
                if(J==1 && K>1 && K<19 && K%2==0) { Box(Batches[Knot],Point-V(0,0,31),{3,31,67},FRotator(15,24,0)); }
                Last=Point;
            }
        }
    }
    for(int J=0;J<450;++J)
    {
        const double X=Dice.FRandRange(0,18000),Y=Dice.FRandRange(-820,820);
        Box(Dust,{X,Y,FMath::Clamp((X-StairX)/2.,0.,1600.)+Dice.FRandRange(10,820)},V(1.5,1.5,2.5));
    }
}

void ALQOldStreet::Gate()
{
    auto* Solid=Batch(0x4e2328,.08,true);
    auto* Jade=Batch(0x58d9ed,3.4);
    auto* Letter=Batch(0xffce87,2.4);
    for(double S:{-1.,1.})
    {
        Box(Solid,{890,S*710,260},{107,664,575});
        Box(Batches[Slate],{886,S*703,404},{201,640,65});
        for (int K=0;K<2;++K)
        {
            const V Q(888,(418+K*366)*S,0);
            Box(Solid,Q+V(0,0,346),{117,111,715});
            Box(Batches[Rock],Q+V(0,0,40),{154,153,80});
            Box(Batches[Bronze],Q+V(0,0,82),{158,156,9});
            for(double H:{102.,532.,560.,661.}) { Box(Batches[Bronze],Q+V(0,0,H),{128,120,12}); }
            Box(Jade,Q+V(-61,0,311),{4,4,395});
            for(int J=0;J<5;++J)
            {
                Box(Batches[Oak],Q+V(0,0,580.+J*22),{157.+J*37,152.+J*30,19});
            }
            Lantern(Q+V(-120,0,476),K?1.38:2.17,true);
        }
        for(int I=0;I<4;++I)
        {
            const V Base(735-I*465,S*638,0);
            Box(Batches[NightInk],Base+V(0,0,79),{32,32,158});
            Box(Batches[Rock],Base+V(0,0,42),{53,53,84});
            Box(Batches[Bronze],Base+V(0,0,148),{66,66,8});
            Box(Batches[Candle],Base+V(0,0,117),{38,38,41});
        }
    }
    Box(Solid,{890,0,620},{160,1630,157});
    Box(Batches[Bronze],{790,0,545},{44,1730,14});
    for(int Tier=0;Tier<2;++Tier)
    {
        const double W=Tier?697:1010,Z=Tier?832:690;
        Box(Batches[Oak],{886,0,Z},{220,W*1.68,84});
        for(int I=-40;I<=40;++I)
        {
            const double K=I/40., Y=K*W, Lip=100*K*K*K*K;
            for(double S:{-1.,1.})
            {
                const V Ridge(890,Y,Z+143+Lip*.51), Tip(890+S*256,Y,Z+9+Lip);
                Beam(Batches[Slate],Ridge,Tip,2*W/80+1,21);
                Beam(Batches[Iron],Ridge+V(0,0,12),Tip+V(0,0,12),8,8);
                Box(Batches[Bronze],Tip,{16,19,10});
            }
        }
        for(double S:{-1.,1.})
        {
            Beam(Batches[Bronze],{890,0,Z+160},{890,W*S,Z+211},27);
            Beam(Batches[Bronze],{890,S*W,Z+210},{878,S*(W+80),Z+285},22);
        }
    }
    Box(Batches[Bronze],{754,0,667},{42,573,172});
    Box(Batches[NightInk],{729,0,667},{16,554,155});
    auto Mark=[&](int LetterIndex,double A,double B,double C,double D)
    {
        Beam(Letter,{716,(LetterIndex-1)*155.+(A-5)*11,672+(5-B)*11},
                    {716,(LetterIndex-1)*155.+(C-5)*11,672+(5-D)*11},7.2);
    };
    Mark(0,5,0,5,10); Mark(0,0,3,0,10); Mark(0,0,10,10,10); Mark(0,10,10,10,3);
    for(int H:{1,6}) {Mark(0,H+2,1,H,4);Mark(0,H,4,H+1,4);Mark(0,H+2,3,H,7);Mark(0,H,7,H+2,6);Mark(0,H+2,6,H+3,8);}
    Mark(1,2,0,2,6); Mark(1,0,3,1,5); Mark(1,4,2,2,4); Mark(1,2,5,0,10);
    Mark(1,2,6,4,9);Mark(1,4,1,10,1);Mark(1,8,1,8,10);Mark(1,8,10,6,9);
    Mark(2,1,2,9,2);Mark(2,3,0,3,4);Mark(2,7,0,7,4);Mark(2,0,4,10,4);
    Mark(2,4,4,0,7);Mark(2,6,4,10,7);Mark(2,3,6,7,6);Mark(2,7,6,7,8);
    Mark(2,7,8,3,8);Mark(2,3,6,3,10);Mark(2,3,10,9,10);Mark(2,9,10,9,9);
    for(double S:{-1.,1.})
    {
        Beam(Jade,{844,352*S,0},{844,352*S,536},5);
        for(int I=0;I<4;++I)
        {
            Box(Batches[Scarlet],{801,S*565,230.+I*58},{6,63,42},FRotator(0,0,45));
        }
    }
    Beam(Jade,{843,-351,535},{843,351,535},5);
    LightAt({845,0,348},FLinearColor(.065f,.74f,1),8600,780);
    LightAt({195,-135,340},FLinearColor(1,.38f,.21f),5500,615);
}

void ALQOldStreet::Summit()
{
    auto* Hall=Batch(0xa0917b,.21,true);
    const V H(16960,1150,Top);
    Box(Hall,H+V(0,0,257),{880,1210,518});
    for(int K=-2;K<=2;++K)
    {
        const V W=H+V(-450,K*232,228);
        Box(Batches[Oak],W,{40,219,428});
        Box(Batches[Candle],W+V(-21,0,28),{4,190,251});
        for(int I=-3;I<=3;++I) { Box(Batches[Oak],W+V(-27,I*26,28),{9,6,253}); }
        for(int I=-2;I<=2;++I) { Box(Batches[Oak],W+V(-27,0,28+I*42),{10,193,5}); }
        Box(Batches[Oak],W+V(-139,108,0),{32,32,460});
        Lantern(W+V(-160,-65,111),1.4,K%2==0);
    }
    for(int I=-39;I<=39;++I)
    {
        const double Y=21*I,L=133*FMath::Pow(I/39.,4.);
        for(double S:{-1.,1.})
        {
            const V A=H+V(0,Y,793+L*.51), B=H+V(S*708,Y,449+L);
            Beam(Batches[Slate],A,B,22,26);
            Beam(Batches[Iron],A+V(0,0,12),B+V(0,0,12),10,11);
            Box(Batches[Bronze],B,{15,21,14});
        }
    }
    Box(Batches[Oak],H+V(-590,0,433),{132,1304,51});
    LightAt(H+V(-712,0,275),FLinearColor(1,.43f,.17f),11200,1010);
    for(double S:{-1.,1.})
    {
        for(int J=0;J<6;++J)
        {
            const V P(12860+J*513,S*(J==5?660:1430),Top);
            Box(Batches[Rock],P+V(0,0,82),{41,41,164});
            Box(Batches[Bronze],P+V(0,0,170),{98,109,16});
            Lantern(P+V(0,0,243),1.93,true);
            Box(Batches[NightInk],P+V(0,0,327),{130,130,22},FRotator(0,45,0));
        }
        for(int J=0;J<25;++J)
        {
            const double X=Dice.FRandRange(15540,18600);
            Box(Batches[Rock],{X,S*Dice.FRandRange(1650,1890),Top+18},
                {Dice.FRandRange(75,322),188,Dice.FRandRange(54,215)},FRotator(15,X,31));
        }
    }
    for(double Radius:{199.,213.,270.})
    {
        for(int I=0;I<64;++I)
        {
            const V C(Shrine,0,Top+2);
            Beam(Batches[Candle],C+LQCostume::Radial(I*UE_DOUBLE_PI/32)*Radius,
                C+LQCostume::Radial((I+1)*UE_DOUBLE_PI/32)*Radius,4);
        }
    }
    LightAt({Shrine,0,Top+149},FLinearColor(1,.52f,.24f),10400,780);
}

void ALQOldStreet::BuildTree()
{
    using namespace LQCostume;
    FMesh M;
    const FFinish Wood(0x634345,.96),Cord(0xb4291f,.8);
    const V Base(Tree,0,Top);
    auto* Core=Batch(0x48353a,0,true,2);
    Box(Core,Base+V(0,0,328),{348,345,690});
    for(int I=0;I<21;++I)
    {
        const V D=Radial(I*Circle/21);
        M.Curve(Wood,Base+V(0,0,401),Base+D*186+V(0,0,90),Base+D*166,
            Base+D*Dice.FRandRange(350,764)-V(0,0,58),Dice.FRandRange(55,125),.05);
    }
    M.Curve(Wood,Base-V(0,0,52),Base+V(54,72,350),Base+V(-73,-60,616),Base+V(0,0,933),265,.52);
    TFunction<void(V,V,double,int)> Grow;
    Grow=[&](V Start,V Dir,double R,int Level)
    {
        const V Kink=Radial(Dice.FRandRange(0,6.28))*Dir.Size()*.21;
        const V End=Start+Dir;
        M.Curve(Wood.Shade(Dice.FRandRange(.67,1.26)),Start,Start+Dir*.44+Kink,End-Dir*.32-Kink,End,R,
            Level==0?.07:.68,.92,Level>2?10:5);
        if(Level==0) { return; }
        for(int I=0;I<2;++I)
        {
            const V D=Dir.RotateAngleAxis((I?1:-1)*Dice.FRandRange(16,62),V::UpVector)*Dice.FRandRange(.57,.84);
            Grow(End,D+V(0,0,Dice.FRandRange(-.5,.47)*D.Size()+22),R*(I?.46:.69),Level-1);
        }
        if(Level==2 && Dice.FRand()>.31)
        {
            V Tip=End-V(0,0,Dice.FRandRange(150,384));
            Beam(Batches[Knot],End,Tip,3.5);
            Box(Batches[Scarlet],Tip,{6,20,58},FRotator(-8,Tip.X,5));
            Box(Batches[Candle],Tip+V(-3,0,15),{8,16,3});
        }
    };
    for(int I=0;I<14;++I)
    {
        const double H=555+I*26;
        Grow(Base+V(0,0,H),Radial(I*2.4)*Dice.FRandRange(344,887)+V(0,0,Dice.FRandRange(180,711)),
            Dice.FRandRange(57,136),5);
    }
    for(int I=0;I<12;++I)
    {
        M.Cord(Cord,Dice.FRandRange(4,13),[&](double T)
        { return Base+Radial(T*Circle)*(247-I*3)+V(0,0,258+I*26+74*Sin(T*Circle+I)); },52);
    }
    for(double S:{-1.,1.})
    {
        for(int I=0;I<3;++I)
        {
            auto Line=[&](double T)
            { return Base+V(-172-I*26-213*T,S*(129+1164*T),453+I*132+422*T-259*Sin(T*UE_DOUBLE_PI)); };
            M.Cord(Cord,5,Line,44);
            for(int J=1;J<21;++J)
            {
                const V P=Line(J/21.);
                const V Q=P-V(0,0,Dice.FRandRange(47,163));
                Beam(Batches[Knot],P,Q,3);
                const FRotator Tilt(Dice.FRandRange(-23,23),Dice.FRandRange(-51,51),8);
                Box(Batches[J%3?Oak:Scarlet],Q,{6,26,62},Tilt);
                Box(Batches[Candle],Q+Tilt.RotateVector(V(-4,0,7)),{3,4,22},Tilt);
            }
        }
        LightAt(Base+V(-451,S*580,605),FLinearColor(1,.16f,.08f),27700,1620);
    }
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Part->SetupAttachment(GetRootComponent());
    Part->SetMobility(EComponentMobility::Static);
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Part->SetCanEverAffectNavigation(false);
    M.Flush(Part,Bark);
    AddInstanceComponent(Part);
    Part->RegisterComponent();
}

void ALQOldStreet::Skyline()
{
    auto* Far=Batch(0x213349,.11);
    auto* Lamps=Batch(0xeda164,1.83);
    auto* Peak=Batch(0x20223f,.24,false,1);
    for(int I=0;I<42;++I)
    {
        const V P=V(12500,0,-1830)+LQCostume::Radial(I*2.4)*Dice.FRandRange(19300,32100);
        Box(Peak,P,{12121,8970,Dice.FRandRange(9110,19000)},FRotator(12,65*I,25));
    }
    for(int I=0;I<260;++I)
    {
        const double X=Dice.FRandRange(-11300,29500),Y=Dice.FRandRange(-15200,15200);
        if (X>-2660 && X<20500 && FMath::Abs(Y)<3160) {continue;}
        const double H=Dice.FRandRange(200,4830);
        Box(Far,{X,Y,(H-3800)/2},{1060,1230,H+3800});
        Box(Batches[Slate],{X,Y,H+81},{707,496,174});
        for(int K=0;K<18;++K)
        {
            const double A=Dice.RandRange(-3,3)*125, Z=H-Dice.RandRange(1,11)*290;
            if (K%2) { Box(Lamps,{X+(X<13600?532:-532),Y+A,Z},{7,66,111}); }
            else { Box(Lamps,{X+A,Y+(Y<0?616:-616),Z},{70,7,111}); }
        }
    }
}
