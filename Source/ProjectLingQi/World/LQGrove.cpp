#include "World/LQQuarter.h"

void ALQOldStreet::BuildTree()
{
    using namespace LQDistrict;
    using namespace LQCostume;
    FMesh M;
    const FFinish Wood(0x584542,.93),Cord(0x991a16,.76),Knuckle(0x473432,.96),Gold(0xa5894b,.79);
    const V Base(Tree+291,-531,Top);
    auto* Core=Batch(0x382d35,0,true,2);
    Core->SetHiddenInGame(true);
    Core->SetCastShadow(false);
    Box(Core,Base+V(0,0,337),{402,403,697});
    auto* Paint=Batch(0x9e221f,.18);
    auto* Red=Batch(0xc9412e,.17);
    auto* Tag=Batch(0xb74e38,.26);
    auto* Char=Batch(0x582322,.06);
    auto* Braid=Batch(0x9f2223,.18);
    FRandomStream R(63474);
    auto Trunk=[&](double T)
    {
        return Base+V(40*Sin(T*8)-14,34*Sin(T*6),T*1180-59);
    };
    auto Wide=[](double T)
    { return 229.+114*FMath::Exp(-T*7.)+34*Sin(T*5.1+2.53); };
    auto Surface=[&](double A,double T)
    {
        return Trunk(T)+Radial(A)*(Wide(T)+18*Sin(9*A+4*T)+9*Sin(19*A-2*T)+8*Cos(31*A+T*5));
    };
    M.Grid(Wood,123,51,[&](double U,double T) {return Surface(U*Circle,T);},true);
    for(int I=0;I<29;++I)
    {
        const double A=I*Circle/29.;
        const V D=Radial(A);
        const V K=Radial(A+1.57)*R.FRandRange(-128,128);
        const double Span=R.FRandRange(480,871);
        M.Curve(Wood.Shade(R.FRandRange(.63,1.07)),Trunk(.47)+D*103,Base+D*263+V(0,0,35),
            Base+D*375+K+V(0,0,115),Base+D*Span-V(0,0,53),R.FRandRange(46,104),.05);
        M.Cord(Knuckle.Shade(R.FRandRange(.72,1.26)),R.FRandRange(5,13),[&](double T)
        { return Surface(A+.18*Sin(5*T+A),.02+.91*T); },28,6,.29);
    }
    for(int J=0;J<112;++J)
    {
        const double A=Circle*J/112;
        M.Cord(Knuckle.Shade(R.FRandRange(.55,1.23)),R.FRandRange(1.8,5.4),[&](double T)
        {return Surface(A+.032*Sin(12*T+A)+.008*Cos(T*28+J),.04+T*.79);},25,5,.45);
    }
    TFunction<void(V,V,double,int)> Limb;
    Limb=[&](V P,V D,double Rad,int L)
    {
        const V Bend=Radial(R.FRandRange(0,6.28))*D.Size()*.29;
        const V Q=P+D;
        M.Curve(Wood.Shade(R.FRandRange(.64,1.34)),P-D*.078,P+D*.36+Bend,Q-D*.43-Bend*.47,Q,Rad,
            !L?.06:.63,.94,L>=3?12:5);
        if(L==0)
        {
            if (R.FRand()<.19)
            {
                for(int J=0;J<9;++J)
                {
                    const V Dir=Radial(J*2.4);
                    const V A=Q-D*R.FRand()+Dir*R.FRandRange(0,15);
                    const V W=Dir^V::UpVector;
                    M.Grid(Gold.Shade(R.FRandRange(.61,1.37)),2,1,[&](double U,double T)
                    {return A+Dir*(24*U)+W*(T-.5)*17*Sin(3.14*U)+V(0,0,15*U);},false,J%2!=0);
                }
            }
            return;
        }
        for(double S:{-1.,1.})
        {
            const V Child=D.RotateAngleAxis(S*R.FRandRange(24,63),V::UpVector)*R.FRandRange(.54,.84);
            const double Up=R.FRandRange(-.4,.63)*Child.Size()+13;
            Limb(Q,Child+V(0,0,FMath::Clamp(Up,-110.,159.)),Rad*(S>0?.52:.66),L-1);
        }
    };
    for(int I=0;I<13;++I)
    {
        const double H=650.+I*32;
        Limb(Base+V(0,0,H),Radial(I*2.4)*R.FRandRange(408,733)+V(0,0,R.FRandRange(223,527)),R.FRandRange(76,129),5);
    }
    for(int I=0;I<9;++I)
    {
        M.Cord(Cord,5.3,[&](double T)
        {
            const double A=Circle*T;
            const double Z=.22+I*.009+.004*Sin(A*3+I);
            return Trunk(Z)+Radial(A)*(298+7*Sin(5*A));
        },94,6);
    }
    for(int I=0;I<5;++I)
    {
        M.Cord(Cord,5.3,[&](double T)
        {
            const double A=Circle*T;
            const double Z=.54+I*.035+.051*Sin(A*2+I*.83);
            return Trunk(Z)+Radial(A)*(Wide(Z)+24);
        },102,6);
    }
    for(int I=0;I<103;++I)
    {
        const double A=I*Circle/103.;
        const V D=Radial(A);
        const V P=Trunk(.265)+D*(306+7*Sin(5*A));
        const double L=R.FRandRange(28,91);
        const V Q=P+D*R.FRandRange(8,25)-V(0,0,L);
        const FRotator Tilt(R.FRandRange(-14,10),A*57.29578+R.FRandRange(-24,24),R.FRandRange(-16,16));
        const V Out=Tilt.Vector();
        Beam(Braid,P,Q,2.);
        Box(I%3==0?Tag:I%3==1?Paint:Red,Q,{5,18,65},Tilt);
        Box(Char,Q+Out*3+V(0,0,24),{2,4,4},Tilt);
        for(int K=-1;K<=1;++K) { Box(Char,Q+Out*3+V(0,0,K*11.-4),{1.5,3.,8.},Tilt); }
    }
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    M.Flush(Part,Bark);
    LightAt(Base+V(-479,0,245),FLinearColor(1,.32,.18),3880,889);
    LightAt(Base+V(-557,323,965),FLinearColor(.62,.66,.96),8700,1561);
}

void ALQOldStreet::Skyline()
{
    using namespace LQDistrict;
    using V=FVector;
    FBatch* Dusk[]={Batch(0x192d48,.17),Batch(0x303455,.20),Batch(0x222e43,.21)};
    FBatch* Glow[]={Batch(0xffc599,1.21),Batch(0x89c6ed,1.29),Batch(0xf4e8c4,1.08),Batch(0xdab6cf,1.13)};
    for(auto* Group:Dusk) { Group->SetCastShadow(false); }
    FRandomStream R(3872);
    for(int I=-9;I<=19;++I)
    {
        for(int J=-13;J<=13;++J)
        {
            const double X=1717.*I+R.FRandRange(-202,202),Y=1680.*J+R.FRandRange(-231,231);
            if (X>-2750 && X<21100 && FMath::Abs(Y)<3310) { continue; }
            if (R.FRand()<.16) { continue; }
            const double Gap=FVector::Dist2D({X,Y,0},{16000,0,0});
            const double Width=R.RandRange(8,13)*93;
            const double Depth=R.RandRange(7,13)*102;
            const double H=R.FRandRange(-380,1671)+FMath::Clamp((Gap-3900.)*.14,0.,1735.);
            auto* Mat=Dusk[R.RandRange(0,2)];
            Box(Mat,{X,Y,(H-5800)/2},{Depth,Width,H+5800});
            Box(Mat,{X+70,Y-41,H+87},{Depth*.53,Width*.61,180});
            if (R.FRand()>.71)
            {
                Box(Mat,{X+270,Y+97,H+239},{23,23,498});
                Box(Glow[3],{X+270,Y+97,H+485},{21,21,27});
            }
            for (int K=0;K<18;++K)
            {
                const double Z=H-146-R.RandRange(0,9)*234;
                const double A=R.RandRange(-2,2)*110;
                auto* Light=Glow[R.RandRange(0,3)];
                if (K%2) { Box(Light,{X+(X<14100?1:-1)*(Depth*.5+2),Y+A,Z},{6,69,97}); }
                else { Box(Light,{X+A,Y+(Y<0?1:-1)*(Width*.5+2),Z},{68,6,113}); }
            }
        }
    }
}
