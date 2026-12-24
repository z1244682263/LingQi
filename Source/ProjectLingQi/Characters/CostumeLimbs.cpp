#include "Characters/CostumeMesh.h"

namespace LQCostume
{
void MakeSleeve(FMesh& M,const FPalette& P,int S)
{
    M.Loft(P.Cotton,{{-34,4.61,5.1},{-30,6.62,6.25},{-28,7.07,7.17},{-26,6.11,6.03},
        {-23,7.48,7.66},{-17,7.88,7.54},{-13,7.37,6.56},{-6,8.95,8.42},
        {0,8.13,7.55},{4.1,5.73,6.33},{5.62,.52,.38}},.61,32);
    for (int I=0;I<2;++I) { M.Band(I?P.Hide:P.Silk,{0,0,-23.+I*3},7.82,7.76,2.2,.24,S*1.4); }
    if (P.bHeavy)
    {
        for(int J=0;J<4;++J)
        {
            const double D=J*4.6;
            M.Curve(J==0?P.Brass:P.Steel,{8-D,S*4.,3},{10-D,S*12.,7},
                {6-D,S*18.,13},{1-D,S*(22+D*.45),17+D*.58},4.16,.035,.66);
        }
    }
    const int Layers=P.bHeavy?5:S<0?4:2;
    for (int I=0;I<Layers;++I)
    {
        const double K=Layers-I-1;
        const double Radius=8.88+I*.62+(P.bHeavy?2.5:0);
        auto Plate=[&](double U,double T)
        {
            const double A=(U-.5)*3.86;
            const double R=Radius+1.6*Cos(1.96*T)-.74*K;
            return V(R*Sin(A),S*((R+1.57)*Cos(A)-2*T),2.4-4.56*K+6*T-3.8*Cos(A)+1.32*Cos(3*A)*(1-T));
        };
        M.Grid(P.Lacquer.Shade(1+.09*I),30,6,Plate,false,S>0,.11);
        M.Cord(P.Brass,.44,[&](double T){return Plate(T,.015);},28);
        for (double U:{.18,.33,.5,.67,.82}) { M.Oval(P.Gold,Plate(U,.33),{.52,.53,.53},FRotator::ZeroRotator,9); }
    }
    M.Oval(P.Lacquer,{0,1.35*S,2.6},{10.53,10.08,5.34});
    M.Band(P.Steel,{0,1.35*S,3.6},10.34,9.94,.7);
    M.Curve(P.Brass,{-9.8,2.*S,4},{-7,4.*S,9},{3,6.*S,9},{10,2.*S,4},.54,.49);
}
void MakeBracer(FMesh& M,const FPalette& P,int S)
{
    M.Loft(P.Wool,{{-27,3.7,3.84},{-24,4.07,4.29},{-11,5.95,5.88},{-5,6.56,6.14},{-.6,6.36,6.4},{3,4.14,4.04}},.46);
    M.Loft(P.Hide,{{-25,4.53,4.76},{-21,4.98,5.21},{-14,6.29,6.08},{-6,6.95,6.94},{-5,6,6}},.19);
    for (int I=0;I<6;++I)
    {
        const double R=5.07+I*.42;
        M.Band(I%2?P.Strap:P.Hide,{0,0,-23.+3*I},R,R,2.14,.12,S*1.86);
    }
    for (double Z:{-24.,-6.}) { M.Band(P.Brass,{0,0,Z},Z<-10?5.23:7.1,Z<-10?5.23:7.1,1.17); }
    for (double D:{-1.,1.})
    {
        M.Stroke(P.Lacquer,{-2.7,4.*S,-22},{D*2.4-2,6.*S,-8},1.12);
        M.Stroke(P.Brass,{-2.7,4.8*S,-22},{D*2.4-2,6.7*S,-8},.26);
    }
}
void MakeHand(FMesh& M,const FPalette& P,int S)
{
    M.Oval(P.Hide,{0,0,1.1},{4.9,3.86,5.5},FRotator(-16,0,0));
    for (int I=0;I<4;++I)
    {
        const double X=3.43-2.26*I;
        M.Curve(P.Black,{X,2.*S,.8},{X,4.8*S,-3.95},{X,-1.72*S,-5},{X,-2.7*S,-1},1.17,.91);
        M.Oval(P.Strap,{X,3.17*S,.44},{1.06,1.21,1.31});
    }
    M.Curve(P.Hide,{3,-1.14*S,4},{6.55,-3.75*S,2},{4,-4.78*S,-1},{1,-3.77*S,-1},1.72,.63);
}
void MakeThigh(FMesh& M,const FPalette& P,int S)
{
    M.Loft(P.Wool,{{-47,5.61,5.9},{-44,6.47,6.32},{-42,7.38,7.21},{-39,8.09,8.24},{-36.5,7.37,7.54},
        {-32,8.94,8.66},{-26,9.22,8.62},{-15,10.16,9.73},{-4,11.71,9.79},{3,10.42,9.43},{6,7.41,6.7}},.78,40);
    M.Band(P.Strap,{0,0,-32},9.52,9.27,2.87,.44,S*1.19);
    M.Band(P.Hide,{0,0,-37},8.66,8.43,2.91,.44,-S*1.62);
}
void MakeShin(FMesh& M,const FPalette& P,int S)
{
    M.Loft(P.Hide,{{-41,5.67,5.45},{-37,5.36,5.38},{-33,5.63,5.45},{-27,5.51,5.64},
        {-17,7.5,6.89,-1},{-11,7.71,7.05,-1},{-6,7.82,7.04},{0,6.98,6.74},{4,5,5}},.33);
    for (int I=0;I<8;++I)
    {
        const double R=5.81+.27*I;
        M.Band(I%2?P.Cotton:P.Wool,{-.12*I,0,-31.3+I*2.7},R+.51,R,2.61,.24,S*1.4);
    }
    for (double Z:{-31.7,-11.4,-6.})
    {
        const double R=Z<-20?6.25:8.51;
        M.Band(P.Strap,{0,0,Z},R+.27,R-.3,2.61);
        M.Band(P.Brass,{0,0,Z+.98},R+.41,R-.27,.39);
    }
    auto Greave=[&](double U,double T)
    {
        const double A=(U-.5)*2.23;
        return Radial(A)*(6.77+2.33*T+1.2*Sin(3.14*U))+V(0,0,-34+7*Sin(A)*Sin(A)+T*(42-12*Sin(A)*Sin(A)));
    };
    M.Grid(P.Lacquer,18,16,Greave);
    for (double U:{0.,.5,1.}) { M.Cord(P.Steel,.44,[&](double T){return Greave(U,T);}); }
    M.Cord(P.Brass,.49,[&](double U){return Greave(U,1);});
    M.Loft(P.Hide,{{-48.4,13.34,6.14,5},{-46.5,14.47,6.53,5},{-43.51,14.39,6.47,5},
        {-40,12.22,6.43,4.71},{-37,8.16,5.61,1.4},{-33,6.46,5.89}},.22);
    M.Loft(P.Black,{{-49.94,.3,.3,5},{-49.86,14.4,6.45,5},{-47.45,14.97,6.87,5},{-46.84,14.4,6.5,5}});
    M.Band(P.Strap,{5,0,-46.8},14.89,6.85,.72);
    M.Oval(P.Lacquer,{14,0,-43.58},{6.5,6.07,3.44});
    for (int I=0;I<4;++I)
    {
        M.Curve(P.Strap,{6.+I*2,-5.77,-43.7},{5.+I*2,-4,-34.36-I},{5.+I*2,4,-34.36-I},{6.+I*2,5.77,-43.7},.35);
    }
}
void MakeWeapon(FMesh& M,const FPalette& P,double L)
{
    const V X=V::ForwardVector;
    M.Stroke(P.Hide,-21*X,12*X,1.82);
    for (int I=0;I<13;++I)
    {
        M.Cord(P.Strap,.4,[&](double T){return V(-20+I*2.3+T*2.3,1.93*Cos(T*Circle),1.93*Sin(T*Circle));},14,5);
    }
    M.Oval(P.Brass,-20*X,{2.87,2.47,2.67});
    M.Oval(P.Stone,-22*X,{.96,1.51,1.67});
    M.Oval(P.Brass,10*X,{1.6,5.61,8.46},FRotator(0,0,17));
    M.Oval(P.Lacquer,11*X,{1.74,4.63,7.57},FRotator(0,0,17));
    M.Stroke(P.Gold,11*X,16*X,2.8,.88);
    auto EdgePoint=[&](double T,double Width,double Depth)
    {
        const double K=1-FMath::Pow(T,12.);
        return V(13+T*(L-13),Depth*(.2+.8*K),Width*K*(P.bHeavy?2.18:1)+4.9*T*T*T);
    };
    for (double S:{-1.,1.})
    {
        for (int I=0;I<3;++I)
        {
            const double H[]={-3.34,-1.53,2.08,2.69};
            const double D[]={0,.51,.65,0};
            M.Grid(I==0?FFinish(0xebf3fa,.29,.57):I==1?P.Steel: P.Lacquer,27,2,[&](double U,double T)
            {return EdgePoint(U,FMath::Lerp(H[I],H[I+1],T),S*FMath::Lerp(D[I],D[I+1],T));},false,S>0);
        }
        M.Cord(P.Brass,.116,[&](double T){return EdgePoint(T*.76,1.43,S*.68);},30);
    }
    if (P.bMage)
    {
        M.Oval(P.Stone,{L-9,0,2},{6,5,6});
        M.Cord(P.Gold,1.3,[&](double T){return V(L-9+10*Cos(Circle*T),0,2+10*Sin(Circle*T));},32);
    }
}
}
