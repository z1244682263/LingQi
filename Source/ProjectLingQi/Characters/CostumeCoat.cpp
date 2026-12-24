#include "Characters/CostumeMesh.h"

namespace LQCostume
{
void MakeCoat(FMesh& M,const FPalette& P)
{
    // Hip and rib cage are offset for a slight forward fighting stance.
    M.Loft(P.Wool,{{-8,9,13},{-4,12,16.2},{5,12.5,17.4},{12,10,15},{18,10.4,14.3},
           {26,11.8,15.8},{34,12.5,18.4,1},{41,13.7,19.7,1.2},{47,11.9,21,1.1},
           {51,10,20.6,1.1},{55,8,14.6,1},{59,6,7.4,1}},.72,56);
    M.Loft(P.Skin,{{50,6,7.2},{56.5,6.55,6.3,.3},{61,6.3,5.95,1},{68,7.6,6.7,1.4}});
    const FFinish Chest=P.bHeavy?P.Steel:P.Lacquer;
    for (int I=0;I<5;++I)
    {
        const double Z=16+I*4.5;
        const double RX=11.8+I*.7, RY=15.8+I*.93;
        M.Loft(Chest.Shade(.81+.045*I),{{Z,RX,RY,.64},{Z+.7,RX+.43,RY+.6,.64},
               {Z+5.5,RX+.22,RY+.37,.64}},0,44,0,Circle,1.05);
        M.Band(I%2==0?P.Steel:P.Hide,{.64,0,Z+.7},RX+.6,RY+.72,.47);
    }
    if (P.bHeavy)
    {
        for(double S:{-1.,1.})
        {
            M.Oval(P.Lacquer,{11,10*S,39},{6.9,12,10.35},FRotator(0,0,S*17));
            for(int I=0;I<4;++I)
            {
                const double H=I*3.7;
                M.Curve(P.Brass,{18.8,0,26+H},{20,8*S,29+H},{19,16*S,35+H},{9,24*S,40+H},1.22,.41,.67);
            }
            for(int I=0;I<4;++I)
            {
                const double K=I*4;
                M.Curve(P.Steel,{-6,15*S,42-K},{-22,31*S,49-K},{-31,36*S,66-K},{-38,34*S,81-K*1.95},5.1,.03,.48);
            }
        }
        M.Oval(P.Brass,{19,0,37},{2.9,8,8});
        M.Oval(P.Black,{21,0,37},{2,6.7,6.7});
        M.Oval(P.Stone,{22,0,37},{2,1.86,5.93});
    }
    // Crossover collar and fitted front panels.
    for (double S:{-1.,1.})
    {
        auto Lapel=[&](double U,double T)
        {
            const double Y=S*(12.3-20*T+U*5);
            const double Z=54-24*T+U*.9;
            const double Radius=14.85-4*FMath::Max(0.,.64-T);
            return V(1.9+Radius*FMath::Sqrt(FMath::Max(.06,1-Y*Y/454))+.38*Sin(U*3.14)+S*.47,Y,Z);
        };
        M.Grid(P.Cotton,8,22,Lapel,false,S>0,.12);
        M.Cord(P.Silk,.68,[&](double T){return Lapel(.05,T);});
        M.Cord(P.Brass,.19,[&](double T){return Lapel(.26,T);});
    }
    M.Band(P.Hide,{0,0,11.4},13.32,18.35,9.5,.36,-.45);
    for (double Z:{7.25,15.2}) { M.Band(P.Strap,{0,0,Z},13.53,18.56,.83,.36,-.45); }
    for (int I=0;I<36;++I)
    {
        const double A=Circle*I/36;
        M.Oval(I%3==0?P.Brass:P.Strap,{13.56*Cos(A),18.7*Sin(A),11.25+.41*Sin(3*A)},{.39,.39,.39},FRotator::ZeroRotator,8);
    }
    M.Band(P.Silk,{0,0,6.73},13.65,18.72,5.4,.48,1.34);
    M.Band(P.Silk.Shade(.7),{0,0,7.47},13.97,19.04,2.52,.67,-1.41);
    M.Band(P.Edge,{0,0,5.76},14.07,19.21,.37,.61,-1.59);
    M.Oval(P.Brass,{14,0,11.3},{1,5.8,4.8});
    M.Oval(P.Lacquer,{14.66,0,11.3},{.94,4.75,3.87});
    M.Oval(P.Stone,{15.39,0,11.3},{.75,2.1,2.56});
    for (double S:{-1.,1.})
    {
        // A broad diagonal leather harness crosses the back and fastens under the mantle.
        auto Strap=[&](double U,double T)
        {
            const double Y=S*(11.4-25.5*T+4.3*(U-.5));
            const double Z=13.8+36.5*T+2*(U-.5);
            const double X=-(13.66+1.33*Sin(T*3.14))*FMath::Sqrt(FMath::Max(.09,1-Y*Y/(351+100*T)));
            return V(X-.36*Sin(U*3.14)+S*.26,Y,Z);
        };
        M.Grid(P.Strap,8,30,Strap,false,S>0,.15);
        for (double U:{.04,.96}) { M.Cord(P.Hide,.26,[&](double T){return Strap(U,T);},27); }
        for (int K=1;K<19;++K)
        {
            const double T=K/20.;
            M.Stroke(P.Thread.Shade(.72),Strap(.14,T)-V(.12,0,0),Strap(.14,T+.021)-V(.12,0,0),.079);
        }
        M.Cord(P.Brass,.51,[&](double T){return Strap(T,.226)-V(.2,0,0);},7);
        M.Cord(P.Brass,.51,[&](double T){return Strap(T,.333)-V(.2,0,0);},7);
        for (double U:{0.,1.}) { M.Cord(P.Brass,.44,[&](double T){return Strap(U,.226+.107*T)-V(.2,0,0);},5); }
    }
    // Raised lunar clasp with feather scrollwork. Designed for the third-person view.
    const V Origin(-14.92,0,33.5);
    M.Oval(P.Hide,Origin,{1.3,8.05,8.05},FRotator::ZeroRotator,32);
    M.Oval(P.Lacquer,Origin-V(.8,0,0),{1.18,7.19,7.19},FRotator::ZeroRotator,32);
    for (double R : {7.45,5.95,3.45})
    {
        M.Cord(R>6?P.Brass:P.Gold,R>6?.63:.22,[=](double T){return Origin+V(R>6?-1.13:-1.89,R*Cos(T*Circle),R*Sin(T*Circle));},40);
    }
    M.Oval(P.Stone,Origin-V(1.94,0,0),{1.2,2.22,3.12});
    for (int I=0;I<8;++I)
    {
        const double A=I*Circle/8;
        M.Stroke(P.Brass,Origin+V(-1.77,5.96*Cos(A),5.96*Sin(A)),Origin+V(-2,3.66*Cos(A+.39),3.66*Sin(A+.39)),.54,.23);
    }
    for (double S:{-1.,1.})
    {
        for (int I=0;I<3;++I)
        {
            const double R=I*2.26;
            M.Curve(P.Brass,{-15.72,5*S,36-R},{-15,11*S,38-R},{-12,12*S,41-R},{-9,(18-R*.48)*S,44-R*1.4},.86,.07,.43);
        }
    }
    // Wound scarf. Folds keep the neck clear of the jaw and shoulder movement.
    M.Loft(P.Silk,{{49,10.6,14.75,.2},{50,12.2,15.54},{52.5,13.18,15.32},
        {55,12.87,14.74},{56,13.24,14.61},{59.3,11.55,12.84},
        {60,12.08,13.18},{63,10.38,11.45},{64.6,10.34,10.94},{65,7.51,8.94}},.44,52,0,Circle,-1.26);
    for (int I=0;I<4;++I)
    {
        M.Cord(I==2?P.Edge.Shade(.59):P.Silk.Shade(.69+.23*(I%2)),.48,[&](double T)
        {
            const double A=Circle*T;
            return V((13.41-I*.71)*Cos(A),(15.6-I*.74)*Sin(A),52.6+I*2.82+1.35*Sin(2*A+I)-1.44*Cos(A));
        },46);
    }
    M.Oval(P.Silk,{-10.4,-6.8,55.5},{5.63,6.47,4.73});
    M.Oval(P.Brass,{-14.7,-8.9,55.3},{1.91,2.79,2.57});
    M.Oval(P.Stone,{-16.04,-9.1,55.2},{1.01,1.79,1.63});
}

void MakeSash(FMesh& M,const FPalette& P)
{
    for (int Layer=0;Layer<2;++Layer)
    {
        auto Fold=[=](double U,double T)
        {
            const double Span=T*(Layer?46:69);
            const double Width=Layer?3.3:5.5;
            return V(-3.3-3.6*Sin(Span*.049)-Span*.24+1.09*Sin(7.4*U+Span*.13)+Layer*2.1,
                -Span*.14+3.28*Sin(Span*.092)+(U-.5)*Width*2+Layer*Span*.32,
                -Span-8.7*T*T*T*U+1.36*FMath::Pow(T,9.)*Sin(U*21));
        };
        M.Grid(Layer?P.Silk.Shade(.64):P.Silk,20,39,Fold,false,false,.18);
        for (double Y:{.03,.97})
        {
            M.Cord(P.Edge.Shade(.73),.155,[&](double T){return Fold(Y,T);},36,5,.82);
        }
        for (double Y:{.79,.815,.926})
        {
            M.Cord(P.Thread,.19,[&](double U){return Fold(U,Y)-V(.17,0,0);},18,5);
        }
        for (int I=0;I<4;++I)
        {
            M.Cord(P.Thread,.138,[&](double U){return Fold(.1+I*.2+.2*U,.86+.024*Cos(6.28*U))-V(.14,0,0);},12,5);
        }
    }
}

void MakeSkirt(FMesh& M,const FPalette& P,int S)
{
    // Split coat, coloured lining, piping and a woven angular border.
    const double Length=P.bMage?74:P.bHeavy?43:57;
    auto Fold=[&](double U,double T)
    {
        const double A=.44+2.65*U+.18*T;
        const double Radius=T*(8.8+U*5.)+1.2*Sin(23*U+.72*Sin(6*T))*(.4+T);
        const double End=Length*(.55+.47*U+.16*Sin(4.33*U))*(1+.042*S);
        return V((14.3+Radius)*Cos(A)-T*T*4,(18.03+Radius)*Sin(A)*S,-End*T-2.4*Sin(U*13)*T);
    };
    M.Grid(P.Wool,36,27,Fold,false,S>0,.18);
    M.Grid(P.Silk.Shade(.56),28,3,[&](double U,double T){return Fold(U,.963+.064*T);},false,S>0);
    for (double A:{0.,.993})
    {
        M.Cord(P.Strap,.58,[&](double T){return Fold(A,T);},30);
        M.Cord(P.Brass,.18,[&](double T){return Fold(A+.007,T);},30);
    }
    for (double H:{.88,.91,.974})
    {
        M.Cord(H==.91?P.Brass:P.Steel,.32,[&](double T){return Fold(T,H);},40);
    }
    for (int I=0;I<9;++I)
    {
        M.Cord(P.Thread,.15,[&](double T){return Fold((I+T)/9.,.942+.022*Cos(6.28*T));},9,5);
    }
    for (int I=0;I<4;++I)
    {
        const double Start=.035+I*.077;
        auto Flap=[&](double U,double T)
        {
            const double A=.13+U*.53;
            return Fold(A,Start+T*.107)+V(-.6*(A-.4),S*(1.08+1.5*T),-T*(1+2.63*Sin(U*3.14)));
        };
        M.Grid(P.Lacquer.Shade(1+.15*I),18,6,Flap,false,S>0,.07);
        M.Cord(P.Brass,.34,[&](double T){return Flap(T,1);},22);
        for (double U:{.12,.88}) { M.Oval(P.Gold,Flap(U,.67),{.42,.53,.51},FRotator::ZeroRotator,9); }
    }
}
}
