#include "Guardian/LQGuardian.h"
#include "Characters/CostumeMesh.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace LQGuardianArt
{
using namespace LQCostume;
enum { Torso, Mantle, FirstLimb, Forearm=3, Grip, Thigh, Calf, Axe, LimbCount=6 };

void Halberd(FMesh& M,const FPalette& P)
{
    const V X(1,0,0);
    M.Stroke(P.Hide,-58*X,92*X,1.92);
    M.Stroke(P.Brass,-55*X,-69*X,2.64,.02);
    for(int I=-7;I<=11;++I)
    {
        if (I>7 || I<-5)
        {
            M.Stroke(P.Brass,X*(I*7.6),X*(I*7.6+2.1),2.38);
        }
        else
        {
            M.Cord(P.Silk,.43,[&](double T)
            { return V((I+T)*7.6,Cos(T*Circle*2)*2,Sin(T*Circle*2)*2); },24);
        }
    }
    for(double S:{-1.,1.})
    {
        auto Wing=[&](double U,double T)
        {
            const double K=Sin(T*UE_DOUBLE_PI);
            return V(73+T*49-9*K,3.3*S*Sin(U*UE_DOUBLE_PI)*K,
                1.4+27*K*(.45+.55*U)+8*T*T);
        };
        M.Grid(P.Steel,10,40,Wing,false,S<0,.18);
        M.Cord(P.Gold,.82,[&](double T){return Wing(1,T);},38,7,.34);
        M.Cord(P.Brass,.89,[&](double T){return Wing(.18,T);},38,7,.22);
        M.Grid(P.Lacquer,6,28,[&](double U,double T)
        {
            return V(76+T*59,3.4*S*Sin(U*UE_DOUBLE_PI)*(1-T),
                (U-.5)*(12+7*Sin(T*UE_DOUBLE_TWO_PI))*(1-T)+T*T*2);
        },false,S<0);
        M.Curve(P.Brass,{73,0,0},{84,0,-7},{92,0,-18},{76,0,-24},3.27,.025,.42);
        M.Curve(P.Gold,{83,1.8*S,-1},{86,3.5*S,-3},{91,1.4*S,-14},{83,0,-19},.79,.25);
    }
    M.Stroke(P.Gold,{80,0,0},{136,0,2},1.7,.025);
    M.Oval(P.Stone,{79,0,1},{7.4,4,4});
}

void Banner(FMesh& M,const FPalette& P)
{
    for(int I=-6;I<=6;++I)
    {
        const double Width=5.6, K=I/6., Length=115-40*K*K+19*Sin(I*13.7);
        auto Cloth=[&](double U,double T)
        {
            const double Rip=FMath::Pow(T,7.)*(7*Sin(U*17+I)+6*Cos(U*32+I));
            return V(-3-27*T-6*Sin(3*T)+5*Sin(4*K+U*3.1+4*T),
                (I+U-.5)*Width*(.65+.71*T)+7*T*T*Sin(4.3*T),-Length*T+Rip);
        };
        M.Grid(I%2?P.Silk.Shade(.64):P.Silk,20,30,Cloth,false,true,.26);
        M.Cord(P.Brass,.32,[&](double T){return Cloth(.03,T);},30,5,.05);
    }
}
}

void ALQGuardian::MakeVisual()
{
    using namespace LQCostume;
    using namespace LQGuardianArt;
    FPalette P(true,ELQEnemyStyle::Armored);
    P.Hair=FFinish(0x321421,.72);
    P.Silk=FFinish(0x951627,.9);
    P.Cotton=FFinish(0x261b2a,.86);
    P.Wool=FFinish(0x171a25,.9);
    P.Steel=FFinish(0x374052,.5,.76);
    P.Lacquer=FFinish(0x1d202d,.48,.63);
    P.Brass=FFinish(0xb57940,.57,.61);
    P.Gold=FFinish(0xf3d39c,.41,.7);
    P.Stone=FFinish(0xfb4616,.36,.3);
    auto* Ember=UMaterialInstanceDynamic::Create(Fire,this);
    Embers=Ember;
    Ember->SetVectorParameterValue(TEXT("Dye"),FLinearColor(.95f,.036f,.005f));
    Ember->SetScalarParameterValue(TEXT("Radiance"),4.1f);
    auto* Sigil=UMaterialInstanceDynamic::Create(Fire,this);
    Sigil->SetVectorParameterValue(TEXT("Dye"),FLinearColor(.92f,.48f,.086f));
    Sigil->SetScalarParameterValue(TEXT("Radiance"),3.2f);
    auto Add=[&](USceneComponent* Base,V Where,bool bGlow,auto Sculpt)
    {
        auto* Piece=NewObject<UProceduralMeshComponent>(this);
        Piece->SetupAttachment(Base);
        Piece->SetRelativeLocation(Where);
        Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Piece->SetGenerateOverlapEvents(false);
        Piece->SetCanEverAffectNavigation(false);
        Piece->SetCastShadow(!bGlow);
        FMesh M;
        Sculpt(M);
        M.Flush(Piece,bGlow?static_cast<UMaterialInterface*>(Ember):Finish.Get());
        AddInstanceComponent(Piece);
        Piece->RegisterComponent();
        return Piece;
    };
    Body=NewObject<USceneComponent>(this);
    Body->SetupAttachment(GetRootComponent());
    AddInstanceComponent(Body);
    Body->RegisterComponent();
    Rig.Add(Add(Body,{0,0,90},false,[&](FMesh& M)
    {
        MakeCoat(M,P);
        for(double S:{-1.,1.})
        {
            MakeSkirt(M,P,int(S));
            for(int J=0;J<6;++J)
            {
                const double W=J*4.8;
                M.Curve(P.Brass,{18,1*S,25-W*.14},{20,14*S,33-W*.42},
                    {19,21*S,44-W*.53},{0,28*S,57-W*.56},1,.23,.4);
            }
        }
    }));
    Rig.Add(Add(Rig[Torso],{-11,0,54},false,[&](FMesh& M){ Banner(M,P); }));
    Add(Rig[Torso],{2,0,61},false,[&](FMesh& M)
    {
        MakeHead(M,P);
        for(int I=-7;I<=7;++I)
        {
            const double K=I/7.;
            M.Curve(I%2?P.Silk:P.Silk.Shade(.55),{-1,3*K,25},{-8,4*K,74},
                {-64,16*K,50},{-61+11*Sin(11*K),26*K,13+13*K},2.2,.02,.66,22);
        }
    });
    Add(Rig[Torso],{},true,[&](FMesh& M)
    {
        M.Oval(P.Stone,{23,0,37},{1.7,1.4,4.9});
        for(double S:{-1.,1.})
        {
            M.Stroke(P.Stone,{14,S*1.5,73},{11,S*7.4,75},.76,.24);
            for(int I=0;I<6;++I)
            {
                const double J=I*2.37;
                M.Curve(P.Stone,{-9-J,S*(20+J),48},{-12-J,36*S,73-J},
                    {-36-J,22*S,62},{-24-J,(28+J)*S,79+15*Sin(I*8.)},1.74,.015,.44);
            }
        }
    });
    for(int S:{-1,1})
    {
        Rig.Add(Add(Body,{},false,[&](FMesh& M){MakeSleeve(M,P,S);}));
        Rig.Add(Add(Body,{},false,[&](FMesh& M){MakeBracer(M,P,S);}));
        Rig.Add(Add(Body,{},false,[&](FMesh& M){MakeHand(M,P,S);}));
        Rig.Add(Add(Body,{0,11.4*S,91},false,[&](FMesh& M){MakeThigh(M,P,S);}));
        Rig.Add(Add(Rig.Last(),{0,0,-44},false,[&](FMesh& M){MakeShin(M,P,S);}));
        Rig.Add(Add(Body,{},false,[&](FMesh& M){Halberd(M,P);}));
        Add(Rig.Last(),{},true,[&](FMesh& M)
        {
            M.Oval(P.Stone,{79,0,0},{6,4.5,2});
            M.Curve(P.Stone,{76,0,3},{76,0,11},{97,0,23},{119,0,8},1.24,.23);
        });
    }
    Glyph=Add(GetRootComponent(),{0,0,4},true,[&](FMesh& M)
    {
        for(double Radius:{76.,94.,153.,161.})
        {
            M.Cord(P.Stone,Radius==153?2.78:1.28,[=](double T){return Radial(Circle*T)*Radius;},80);
        }
        for(int J=0;J<18;++J)
        {
            const V A=Radial(Circle*J/18.),B=Radial(Circle*(J+.5)/18.);
            M.Stroke(P.Stone,A*93,B*141,1.72,.49);
            M.Stroke(P.Stone,B*141,Radial(Circle*(J+1)/18.)*93,1.14);
            M.Stroke(P.Stone,A*123,A*150,1.7);
            if (J%3==0) { M.Stroke(P.Stone,A*76,Radial(Circle*(J+6)/18.)*76,2); }
        }
    });
    CastChecked<UProceduralMeshComponent>(Glyph)->SetMaterial(0,Sigil);
    Sparks=Add(GetRootComponent(),{},true,[&](FMesh& M)
    {
        for(int I=0;I<94;++I)
        {
            V A=Radial(I*2.4)*(126+43*Sin(I*8.7))+V(0,0,4+I*5.4);
            M.Stroke(P.Stone,A,A+V(-8,0,7+18*Sin(I*1.63)),1.68,.06);
        }
    });
    Apparition=Add(GetRootComponent(),{},false,[&](FMesh& M){Halberd(M,P);});
    Add(Apparition,{},true,[&](FMesh& M)
    {
        M.Stroke(P.Stone,{-50,0,0},{78,0,0},2.02);
        M.Curve(P.Stone,{76,0,3},{76,0,11},{97,0,23},{119,0,8},1.73,.23);
    });
}

void ALQGuardian::Animate(float Delta,float Movement)
{
    using namespace LQCostume;
    using namespace LQGuardianArt;
    const bool bSingle=State==ELQPresence::Weapon;
    const bool bSmall=State==ELQPresence::Travelling;
    const double T=State==ELQPresence::Forming?FMath::Clamp(Elapsed/Formation,0.f,1.f):1.;
    const double Mix=FMath::SmoothStep(.09,.92,T);
    Glyph->SetRelativeRotation(FRotator(0,Time*25,0));
    const double Ring=bSingle?.67:1-.31*Mix+.05*Sin(4*Time);
    Glyph->SetRelativeScale3D(V(Ring,Ring,1));
    Sparks->SetRelativeRotation(FRotator(0,Time*(bSmall?245:71),0));
    Sparks->SetRelativeScale3D(bSmall?V(.14,.14,.07):bSingle?V(.58,.58,.74):V(.73+.6*(1-Mix),.73+.6*(1-Mix),1.1));
    Glow->SetRelativeLocation({0,0,bSmall?0.:bSingle?150.:119.+215.*Mix});
    Glow->SetIntensity((bSmall?680:bSingle?6800:3400+4500*(1-Mix))*(.88+.12*Sin(7*Time)));
    if (bSingle)
    {
        const double Lift=1-FMath::SmoothStep(.25,.45,double(Elapsed));
        const double Fade=1-FMath::SmoothStep(.62,.89,double(Elapsed));
        const double Scale=1.99*FMath::SmoothStep(0.,.21,double(Elapsed))*Fade;
        Apparition->SetRelativeScale3D(V(FMath::Max(.002,Scale)));
        Apparition->SetRelativeLocationAndRotation({0,0,135*Scale+157*Lift},FRotator(-90,Time*36,0));
        return;
    }
    if (bSmall) { return; }
    const double Scale=Height/198.*FMath::Max(.002,Mix);
    Body->SetRelativeScale3D(V(Scale));
    const double Breathe=Sin(2.61*Time), Step=Movement*Sin(Time*9.3);
    const double SwingTime=Windup>0?1-Windup/WindupTotal:1;
    const double Raise=Windup>0?Sin(UE_DOUBLE_PI*SwingTime):0;
    const double Hit=Windup>0?FMath::SmoothStep(.61,1.,SwingTime):FMath::SmoothStep(0.,.39,double(RecoveryLeft));
    const double Power=Hit*(bOrder?1:.88);
    const double Bow=29*(1-Mix)+15*Power+6*Movement;
    const FRotator Lean(-Bow+Breathe,Power*(bAlternate?17:-17),.83*Breathe);
    Rig[Torso]->SetRelativeRotation(Lean);
    Rig[Mantle]->SetRelativeRotation(FRotator(6+21*Movement+3.7*Sin(Time*3.7),4*Sin(Time*2.32),2*Breathe));
    for(int I=0;I<2;++I)
    {
        const int N=I*LQGuardianArt::LimbCount;
        const double S=I?1:-1;
        const double Strike=bOrder || bool(I)==bAlternate?Power:0;
        const V Arm=Rig[Torso]->GetRelativeTransform().TransformPosition(V(0,S*21,49));
        const V Hand(19+31*Strike+10*Raise,S*(32-19*Strike),95+12*Raise+9*Strike+2*Breathe);
        const V Pole(-23,11*S,0);
        const V Joint=(Hand+Arm)*.5+Pole*(1-.65*Strike);
        auto Bone=[&](int J,V A,V B,double Length)
        {
            auto* Part=Rig[N+J].Get();
            const V Axis=B-A;
            Part->SetRelativeLocationAndRotation(A,FQuat::FindBetweenNormals(-V::UpVector,Axis.GetSafeNormal()));
            Part->SetRelativeScale3D(V(1,1,Axis.Size()/Length));
        };
        Bone(FirstLimb,Arm,Joint,31);
        Bone(Forearm,Joint,Hand,27);
        const FRotator Angle(61+10*S+6*Breathe+26*Raise-(93+10*S)*Strike,12*S-19*S*Strike,22*S);
        Rig[N+Grip]->SetRelativeLocationAndRotation(Hand,Angle);
        Rig[N+Axe]->SetRelativeLocationAndRotation(Hand,Angle);
        Rig[N+Thigh]->SetRelativeRotation(FRotator(4+21*Step*S,0,-5*S));
        Rig[N+Calf]->SetRelativeRotation(FRotator(-8-15*FMath::Abs(Step),0,0));
    }
}
