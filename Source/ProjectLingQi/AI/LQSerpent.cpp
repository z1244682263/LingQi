#include "AI/LQRevenant.h"
#include "Audio/LQSoundBank.h"
#include "Characters/CostumeMesh.h"
#include "Characters/LQHero.h"
#include "Combat/LQCombatComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "World/LQOldStreet.h"

namespace
{
constexpr double VenomRadius=156;
}

void ALQRevenant::MakeSerpent()
{
    using namespace LQCostume;
    auto NewPart=[this]()
    {
        auto* Part=NewObject<UProceduralMeshComponent>(this);
        Part->SetupAttachment(GetRootComponent());
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCanEverAffectNavigation(false);
        AddInstanceComponent(Part);
        Part->RegisterComponent();
        return Part;
    };
    Spirit=NewPart();
    MakeWarning();
    FMesh M;
    const FFinish Scute(0x215553,.68,.25),GiltScale(0xba8e5d,.58,.63),Jaw(0x571621,.71),
        Tooth(0xffefbe,.43),Eye(0xff4308,.19),Pupil(0x160f12,.47);
    auto Line=[](double T)
    {
        if (T<.55)
        {
            const double A=Circle*(T/.55)-UE_DOUBLE_PI;
            return V(-37+45*Cos(A),70*Sin(A),-55+192*T);
        }
        return Bezier({-82,0,50},{-89,-121,49},{-54,-104,154},{7,-78,146},(T-.55)/.45);
    };
    M.Cord(Scute,4.5,Line,130,24,4.8);
    // Overlapping, alternating rows of tapered keeled scales on the neck and body.
    for(int I=0;I<54;++I)
    {
        const double T=.165+I*.0152,R=4.5+T*17.1;
        const V Dir=(Line(T+.001)-Line(T-.001)).GetSafeNormal();
        const V U=(Dir^V::UpVector).GetSafeNormal(),W=Dir^U;
        for(int J=0;J<15;++J)
        {
            const double A=Circle*(J+.5*(I%2))/15;
            const V D=U*Cos(A)+W*Sin(A), E=Dir^D;
            FFinish Hue=J==0 || J==14?GiltScale.Shade(.56):Scute.Shade(1.08+.34*Sin(I*5.3+J*3.57));
            M.Grid(Hue,6,4,[&](double X,double Y)
            {
                const double K=2*X-1, Ridge=1-K*K;
                const double H=1-2*Y;
                return Line(T)+D*(R+.4+1.4*Ridge*(1-H*H)-K*K*.52)+
                    E*(.225*R*K*(1-.72*Y*Y))+Dir*(5.43*H-2*Ridge*Y);
            },false,true,.13);
        }
    }
    for(int I=1;I<=39;++I)
    {
        const double T=I*.025, R=4.5+T*17.1;
        V Guide=(Line(T+.002)-Line(T-.002)).GetSafeNormal();
        const V Side=(Guide^V::UpVector).GetSafeNormal(),Out=Guide^Side;
        M.Cord(I%4?Scute.Shade(.54):GiltScale,I%4?.81:1.75,[&](double U)
        {
            return Line(T)+R*(Side*Cos(U*Circle)+Out*Sin(U*Circle))+Guide*(2.3*Cos(4*U*Circle));
        },32,6);
        if (I>24)
        {
            M.Stroke(GiltScale,Line(T)-Out*R,Line(T)-Out*(R+10)-Guide*10,4,.02);
        }
    }
    const V Head(11,-78,146);
    M.Loft(Scute,{{126,19,14,20,-78},{132,34,20,26,-78},{140,42,28,21,-78},
        {148,38,31,17,-78},{154,29,29,9,-78},{164,20,15,4,-78},{167,2,2,6,-78}},.29,32);
    M.Oval(Jaw,Head+V(24,0,-17),{28,18,5},FRotator(-13,0,0));
    M.Oval(GiltScale.Shade(.67),Head+V(19,0,-26),{31,16,5},FRotator(-29,0,0));
    for(double S:{-1.,1.})
    {
        M.Curve(GiltScale,Head+V(39,9*S,2),Head+V(12,32*S,12),Head+V(-6,36*S,10),Head+V(-34,38*S,23),3.3,.03);
        M.Curve(Scute.Shade(1.62),Head+V(42,12*S,1),Head+V(30,32*S,15),Head+V(-21,37*S,13),Head+V(-42,26*S,34),5,.04);
        M.Oval(Pupil,Head+V(23,28*S,-1),{9,3.6,4},FRotator(8,-S*23,0));
        M.Oval(Eye,Head+V(24,30*S,-1),{5.3,3,3.7});
        M.Oval(Pupil,Head+V(26,32.6*S,-1),{1.2,1.2,3.41});
        for(int I=0;I<8;++I)
        {
            const double H=I*4.;
            M.Curve(Scute.Shade(1.29),Head+V(26-H,S*22,-9),Head+V(19-H,40*S,-12),
                Head+V(-25-H,52*S,-17),Head+V(-44-H,(48-H*.43)*S,5-H*.89),5.3,.05,.63);
            M.Curve(GiltScale.Shade(.71),Head+V(43-H,5*S,3+H*.52),Head+V(36-H,12*S,12+H*.49),
                Head+V(19-H,16*S,19),Head+V(8-H,17*S,22+H*.62),2.86,.05,.61);
            M.Stroke(Tooth,Head+V(37-H,15*S,-12),Head+V(34-H,14*S,-22+H*.3),1.65,.02);
        }
        M.Oval(Pupil,Head+V(45,9*S,1),{3,2,1.6});
        M.Curve(Tooth,Head+V(44,11*S,-10),Head+V(44,11*S,-21),Head+V(43,11*S,-26),Head+V(38,11*S,-35),3.8,.02);
        M.Curve(Jaw,Head+V(32,0,-28),Head+V(55,0,-24),Head+V(72,S,-43),Head+V(87,9*S,-32),1.6,.13);
    }
    M.Flush(Spirit,WardenSurface);

}
void ALQRevenant::MakeWarning()
{
    using namespace LQCostume;
    CircleMark=NewObject<UProceduralMeshComponent>(this);
    CircleMark->SetupAttachment(GetRootComponent());
    CircleMark->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CircleMark->SetCanEverAffectNavigation(false);
    AddInstanceComponent(CircleMark);
    CircleMark->RegisterComponent();
    CircleMark->SetAbsolute(true,true,true);
    CircleMark->SetCastShadow(false);
    CircleMark->SetVisibility(false);
    const FFinish Eye(0xff4308,.19);
    FMesh MarkMesh;
    for(double Radius:{VenomRadius,VenomRadius-11,47.})
    {
        MarkMesh.Cord(Eye,Radius==VenomRadius?3:1.6,[=](double T){return Radial(T*Circle)*Radius;},96);
    }
    for(int I=0;I<12;++I)
    {
        const V D=Radial(I*Circle/12);
        MarkMesh.Stroke(Eye,D*139,D*93,4,.02);
        MarkMesh.Stroke(Eye,D*47,Radial((I+4)*Circle/12)*47,1.2);
    }
    auto* Flame=UMaterialInstanceDynamic::Create(WarningSurface,CircleMark);
    Flame->SetVectorParameterValue(TEXT("Dye"),FLinearColor(1,.03f,.005f));
    Flame->SetScalarParameterValue(TEXT("Radiance"),6.5f);
    MarkMesh.Flush(CircleMark,Flame);
}

void ALQRevenant::TickSerpent(float Delta)
{
    if (Combat->Health()<=0 || !Prey.IsValid() || Prey->Stats()->Health()<=0)
    {
        Spirit->SetVisibility(false);
        CircleMark->SetVisibility(false);
        CastLeft=0;
        return;
    }
    Sway+=Delta;
    StrikeWait-=Delta;
    const FVector P=Prey->GetActorLocation();
    const bool bFrenzy=Combat->Health()<=Combat->MaxHealth()*.5f;
    if (StrikeWait<=0 && CastLeft<=0 && RiseLeft<=0)
    {
        Mark=FVector(P.X,P.Y,LQStreet::Top+5);
        CircleMark->SetWorldLocation(Mark);
        CircleMark->SetVisibility(true);
        CastDuration=CastLeft=bFrenzy?.83f:1.14f;
        ULQSoundBank::Emit(this,ELQCue::Serpent,bFrenzy?1.23f:1.f);
    }
    if (CastLeft>0)
    {
        CastLeft-=Delta;
        CircleMark->SetWorldRotation(FRotator(0,180*(1-CastLeft/CastDuration),0));
        if (CastLeft<=0)
        {
            ++Strikes;
            ULQSoundBank::Emit(this,ELQCue::BreakGround);
            RiseLeft=.63f;
            StrikeWait=bFrenzy?1.95f:3.35f;
            CircleMark->SetVisibility(false);
            const bool bInRange=FVector::Dist2D(P,Mark)<=VenomRadius;
            if (bInRange) { Prey->Stats()->Receive(this,StrikePower); }
            UE_LOG(LogTemp,Display,TEXT("LQ_STREET serpent %d inRange=%d"),Strikes,bInRange);
        }
    }
    // The same spirit vanishes below the paving, surfaces at the locked mark, then recoils.
    if (RiseLeft>0)
    {
        const float Age=1-RiseLeft/.63f;
        const FVector Axis=(GetActorLocation()-Mark).GetSafeNormal2D();
        const FRotator Face=Axis.Rotation();
        const double Height=-210+393*FMath::Sin(FMath::Sqrt(Age)*UE_PI);
        Spirit->SetWorldLocationAndRotation(Mark+Face.RotateVector(FVector(-33,112,Height-202)),Face);
        RiseLeft-=Delta;
    }
    else
    {
        const float Dive=CastLeft>0?FMath::Clamp(1-CastLeft/.38f,0.f,1.f):0;
        Spirit->SetRelativeLocationAndRotation(FVector(0,0,8*FMath::Sin(Sway*3)-292*Dive),
            FRotator(3*FMath::Sin(2*Sway),9*FMath::Sin(Sway*1.7f),0));
    }
}
