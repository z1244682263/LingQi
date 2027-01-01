#include "World/LQQuarter.h"

void ALQOldStreet::BuildTree()
{
    using namespace LQDistrict;
    using namespace LQCostume;
    FMesh M;
    const FFinish Wood(0x67554c,.93),Cord(0x991a16,.76),Knuckle(0x473432,.96),Gold(0xa5894b,.79);
    const V Base(Tree+291,-531,Top);
    auto* Core=Batch(0x382d35,0,true,2);
    Core->SetHiddenInGame(true);
    Core->SetCastShadow(false);
    Box(Core,Base+V(0,0,337),{402,403,697});
    if(!Heritage(TEXT("Sophora"),Base,Furrow))
    {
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
        const double A=.71+I*(Circle-1.42)/28.+UE_DOUBLE_PI;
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
        V Q=P+D;
        if(Q.Y>-48 && Q.X>16100 && Q.X<18700)
        {
            Q.Z=FMath::Max(Q.Z,2710.+(Q.Y+48)*.18);
            D=Q-P;
        }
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
    for(int I=0;I<8;++I)
    {
        const V D=Radial(I*2.4+.72);
        Limb(Base+V(0,0,570+I*55.),D*(715+132*Sin(I*9.))+V(0,0,165+105*Sin(I)),86,5);
    }
    for(int I=0;I<13;++I)
    {
        const double H=650.+I*32;
        Limb(Base+V(0,0,H),Radial(I*2.4)*R.FRandRange(408,733)+V(0,0,R.FRandRange(223,527)),R.FRandRange(76,129),5);
    }
    }
    if (!Heritage(TEXT("Passage"),V::ZeroVector,Furrow))
    for(int I=0;I<5;++I)
    {
        M.Cord(Cord,5.3,[&](double T)
        {
            const double A=Circle*T;
            const double Z=.54+I*.035+.051*Sin(A*2+I*.83);
            return Base+V(28,-74,Z*1180-59)+Radial(A)*(222+16*Sin(3*A+Z*12));
        },102,6);
    }
    Heritage(TEXT("Garden"),V::ZeroVector,Furrow);
    Vows(Base);
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    M.Flush(Part,Furrow);
    LightAt(Base+V(-479,0,245),FLinearColor(1,.32,.18),2490,889);
    LightAt(Base+V(-557,323,965),FLinearColor(.62,.66,.96),13400,1561);
}

void ALQOldStreet::Skyline()
{
    using namespace LQDistrict;
    using V=FVector;
    FBatch* Dusk[]={Batch(0x192d48,.17),Batch(0x303455,.20),Batch(0x222e43,.21)};
    FBatch* Glow[]={Batch(0xffc599,1.21),Batch(0x89c6ed,1.29),Batch(0xf4e8c4,1.08),Batch(0xdab6cf,1.13)};
    for(auto* Group:Dusk) { Group->SetCastShadow(false); }
    for (const V Site:{V(20200,-2840,1750),V(20850,3190,1570),V(19200,-1100,1050)})
    {
        const int Levels=Site.X==20200?5:Site.X==20850?3:2;
        for(int N=0;N<Levels;++N)
        {
            const double W=(Levels==5?536:Levels==3?615:438)-45*N;
            for(int K=-5;K<=5;++K)
            {
                if ((K+N)%4==0) { continue; }
                Box(Glow[0],Site+V(-W*.575,(K+.5)*W*.59/6,355*N+199),{7,W*.049,73});
            }
        }
    }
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
            const double H=R.FRandRange(-490,1360)+FMath::Clamp((Gap-3900.)*.12,0.,3200.)+670*FMath::Sin(I*73.+J*2.7);
            const int Form=(I*I+J*J+I+42)%7;
            auto* Mat=Dusk[R.RandRange(0,2)];
            Box(Mat,{X,Y,(H-5800)/2},{Depth,Width,H+5800});
            Box(Mat,{X+70,Y-41,H+87},{Depth*.53,Width*.61,180});
            const double Side=Y<0?1:-1;
            if(Form==0 || Form==3)
            {
                for(int Tier=0;Tier<3;++Tier)
                {
                    Box(Mat,{X,Y,H+213+Tier*422.},{Depth*(.78-.19*Tier),Width*(.88-.17*Tier),433});
                }
                Box(Mat,{X,Y,H+1455},{22,22,423});
            }
            if(Form==2)
            {
                for(double S:{-1.,1.}){ Box(Mat,{X+Depth*.3*S,Y,H+367},{Depth*.3,Width*.88,758}); }
            }
            if((I+J)%3!=0)
            {
                Box(Mat,{X-139,Y,H+194},{Depth*.35,Width*.37,420});
                Box(Mat,{X-139,Y,H+408},{Depth*.38,Width*.41,28});
            }
            for (int Floor=0;Floor<10;++Floor)
            {
                const double Z=H-294*Floor;
                Box(Mat,{X,Y,Z},{Depth+42,Width+49,22});
                if(I%3==1) { Box(Mat,{X+133,Y+Side*Width*.5,Z-74},{Depth*.41,136,103}); }
            }
            if (R.FRand()>.71)
            {
                Box(Mat,{X+270,Y+97,H+239},{23,23,498});
                Box(Glow[3],{X+270,Y+97,H+485},{21,21,27});
            }
            for (int K=0;K<18;++K)
            {
                const double Z=H-146-R.RandRange(0,9)*294;
                const double A=R.RandRange(-2,2)*110;
                auto* Light=Glow[R.RandRange(0,3)];
                if (K%2) { Box(Light,{X+(X<14100?1:-1)*(Depth*.5+2),Y+A,Z},{6,69,97}); }
                else { Box(Light,{X+A,Y+(Y<0?1:-1)*(Width*.5+2),Z},{68,6,113}); }
            }
        }
    }
}
