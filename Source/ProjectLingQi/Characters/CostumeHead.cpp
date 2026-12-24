#include "Characters/CostumeMesh.h"

namespace LQCostume
{
void MakeHead(FMesh& M,const FPalette& P)
{
    // The jaw, brow, orbit and mouth guard have independent silhouettes.
    const FFinish Ink(0x1c141a,.7),White(0xe3d4ba,.55),Iris(0x76432a,.38);
    M.Loft(P.Skin,{{1.1,2.4,2.9,6},{2.8,5.6,5.2,3.1},{5,7.9,6.3,1.3},
        {8.7,9,7.4,.55},{11.7,9.2,7.82,.28},{14.1,9.05,7.7,.05},{15.5,9.4,7.74,.1},
        {19.8,9.35,7.77,-.35},{22,7.6,6.7,-.81},{24.1,3.4,4.1,-.8},{24.4,.4,.5,-.9}},0,44);
    M.Loft(P.Skin,{{8.8,1.6,1.45,9.4},{9.7,1.95,1.58,9.65},{11.2,1.38,1.12,9.36},
        {14.6,.7,.88,9.04},{15.8,.5,.6,8.9}},0,18);
    for (double S : {-1.,1.})
    {
        M.Oval(P.Skin.Shade(.86),{-.7,S*7.54,10.3},{1.54,1.03,2.76},FRotator(-13,0,0));
        M.Oval(P.Skin.Shade(.48),{-.6,S*8.23,10.3},{.9,.52,1.65});
        M.Oval(P.Brass,{.04,S*8.21,8.12},{.55,.55,.55});
        if (S<0)
        {
            M.Stroke(P.Gold,{0,-8.23,8.1},{0,-8.45,5.2},.12);
            M.Oval(P.Stone,{0,-8.45,5.1},{.42,.37,1.14});
        }
        const FRotator Cant(-6,-S*24,S*9);
        M.Oval(Ink,{8.21,S*3.36,12.51},{.93,2.4,.87},Cant,24);
        M.Oval(P.bEnemy?P.Stone:White,{8.43,S*3.35,12.43},{.88,2.19,.63},Cant,24);
        M.Oval(Iris,{9.24,S*3.21,12.47},{.22,.7,.68});
        M.Oval(Ink,{9.39,S*3.2,12.49},{.19,.38,.56});
        M.Oval(White,{9.57,S*3.1,12.75},{.05,.13,.11});
        M.Curve(Ink,{9.73,S*1.14,13.87},{9.6,S*2.18,13.84},{8.48,S*4.4,15.79},{6.12,S*6.1,14.81},.52,.16,1,10);
        M.Curve(Ink,{9.31,S*1.5,12.67},{9.18,S*2.37,12.96},{8.62,S*4.88,13.32},{7.1,S*5.78,13.17},.17,.25);
    }
    // Faceted textile half-mask, antique bronze edge, vents along the jaw.
    auto Mask=[](double A,double T)
    {
        const double K=FMath::Abs(A)/1.64;
        const double X=FMath::Lerp(9.1,11.45,T)+.8*Sin(T*3.14)+1.1*FMath::Exp(-A*A*24);
        const double Z=FMath::Lerp(.1+5.7*K,11.55-2.9*Sin(K*2.56),T);
        return V(X*Cos(A),Sin(A)*(7.05+1.61*T),Z);
    };
    M.Grid(P.bEnemy?P.Steel:P.Black,48,12,[&](double U,double T){return Mask((U-.5)*3.28,T);},false,false,.12);
    for (int Edge : {0,1})
    {
        M.Cord(Edge?P.Brass:P.Lacquer,.2,[&](double T){return Mask((T-.5)*3.28,Edge);},42);
    }
    for (double S:{-1.,1.})
    {
        for (int I=0;I<3;++I)
        {
            M.Cord(I==0?P.Brass:P.Steel,.135,[&](double T)
            {
                const double A=S*(.24+I*.18+.51*T);
                return Mask(A,.14+.29*T)+Radial(A)*.1;
            },10,6,.65);
        }
        M.Stroke(P.Lacquer,{-1,8.07*S,9.4},{-5,7.7*S,12.2},.54);
    }
    if (!P.bEnemy)
    {
    // Swept overlapping locks, hairline irregularities and narrow flyaways.
    M.Grid(P.Hair,60,22,[](double U,double T)
    {
        const double A=Circle*U,H=FMath::Lerp(.1+.63*Cos(A)+.085*Sin(A*3),1.566,T);
        return V(-1.18+11.67*Cos(A)*Cos(H),9.18*Sin(A)*Cos(H),12.6+14.15*Sin(H));
    },true,false,.16);
    for (int I=0;I<48;++I)
    {
        const double A=Circle*I/48.,H=.05+.66*Cos(A)+.078*Sin(A*3);
        const V Root(-1+11.35*Cos(A)*Cos(H),9.36*Sin(A)*Cos(H),12.35+13.52*Sin(H));
        const V Mid(-1+13.64*Cos(A),11.9*Sin(A),22.3+3.3*Cos(A));
        const V Tip(-8+2.2*Cos(2*A),2.9*Sin(A),23.45+1.75*Cos(A));
        M.Curve(P.Hair.Shade(.84+.35*Sin(9.1*I)),Root,Mid,
            {-1+5*Cos(A),10.7*Sin(A),29.5+1.42*Cos(A)},Tip,1.09,.49,.62);
    }
    for (double S:{-1.,1.})
    {
        for (int I=0;I<7;++I)
        {
            const double D=I*.84;
            M.Curve(P.Hair.Shade(1+.2*I),{2,3*S,25.7},{11.9-D,(5.3+D)*S,25.8},
                    {10.2-D,(7.15+.58*D)*S,14.2},{8.1-D*1.28,(7.38+.51*D)*S,5.7+3.2*Sin(I*2.6+S)},
                    1.33,.028,.68,16);
        }
        M.Curve(P.Hair,{-6,5*S,20},{-13,12*S,16},{-9,10*S,4},{-9,6*S,-3},2.1,.07,.58);
    }
    for (int I=0;I<6;++I)
    {
        const double D=I*1.18;
        M.Curve(P.Hair.Shade(1.+I*.15),{0,1,26},{10.2,5-D,27},{12,3-D,18},{10.5,1-D,13.9+Sin(1.8*I)*2.7},
                1.14,.04,.55);
    }
    }
    else
    {
        // Deep eye sockets under the helmet, fluted cheek guards and a bone grille.
        const FFinish Bone(P.bHeavy?0xc09762:0xd1c9ae,.68,.19);
        M.Loft(P.Black,{{.6,7.7,6.2,2.9},{6,11,8.1,1},{11,11.4,8.8},{16,11.2,9.4}});
        for(double S:{-1.,1.})
        {
            M.Oval(P.Stone,{10.6,4*S,12.22},{1.22,3.5,.77},FRotator(0,-S*14,-S*21),16);
            M.Curve(Bone,{12.2,.2*S,12.4},{12.1,4.8*S,13},{9.8,8*S,18},{5,10.5*S,17},1.47,.42);
            M.Curve(Bone,{12.1,2*S,9.3},{10.58,4.5*S,8},{9.8,7.54*S,10},{6.1,8.75*S,10},1.76,.23);
            M.Curve(Bone,{12.6,5*S,6.5},{14.2,5*S,4.6},{14.1,4*S,3},{13.1,4*S,.3},1.38,.045);
            M.Curve(P.Brass,{10,6*S,2.1},{13.55,7*S,5},{13.4,9*S,7.51},{12,10*S,11},1.12,.03);
            for(int J=0;J<3;++J)
            {
                const double H=J*5;
                M.Curve(P.Lacquer,{-11,3*S,H},{-11,12*S,H+1},{1,13*S,H+1},{6,10*S,H+3},3.69,.48,.77);
                M.Stroke(Bone,{12.12-J*.18,S*(.85+1.36*J),7.03},{12.42-J*.22,S*(.73+1.36*J),3.2+.35*J},.68,.46);
            }
        }
        M.Curve(Bone,{10,0,16},{11.52,0,10},{15,0,10},{13,0,7.8},1.9,.72);
        M.Loft(P.Lacquer,{{14,11.6,10.3,-1},{16,12,10.7,-1},{23,10,9.41,-2},
                {26,6,5.77,-3},{28.9,.1,.1,-3}});
        M.Band(P.Brass,{-1,0,15},12.2,10.9,1.24);
        if (P.bHeavy)
        {
            // High swept crown with a central vermilion gem and bronze blade fins.
            M.Curve(P.Brass,{12,0,13},{18,0,24},{13,0,37},{0,0,44},2.8,.05,.49);
            M.Oval(P.Stone,{12.6,0,19},{2.36,2.56,4.2});
            for(double S:{-1.,1.})
            {
                for(int J=0;J<5;++J)
                {
                    const double K=J*2.4;
                    M.Curve(J%2?P.Brass:P.Lacquer,{12-K,S*(2+K*.7),16},{14-K,11*S,24},
                        {8-K,(11+K)*S,34},{-3-K,(13+K)*S,42-K*.9},2.72,.02,.49);
                }
                M.Curve(P.Brass,{0,8*S,17},{3,26*S,21},{2,33*S,33},{-5,31*S,46},4.6,.03,.83);
            }
        }
        if (P.bMage)
        {
            M.Loft(P.Wool,{{14.52,28,28,-1},{15.3,28.3,28.3,-1},{19,18,18,-1},
                            {24,11,11,-1},{29,.5,.5,-1}},0,64);
            M.Band(P.Brass,{-1,0,15},28.5,28.5,.72);
            for (int I=0;I<16;++I)
            {
                const V R=Radial(Circle*I/16);
                M.Stroke(P.Steel, V(-1,0,15.3)+R*28,V(-1,0,24)+R*11,.18);
            }
        }
        else if (!P.bHeavy)
        {
            for (double S:{-1.,1.})
            {
                M.Curve(P.bHeavy?P.Brass:White,{-.7,7*S,18},{2,16*S,22},
                    {-5,15*S,30},{-7,S*(P.bHeavy?24.:18.),P.bHeavy?33.:39.},3.5,.04,.73);
            }
        }
    }
}

void MakeTail(FMesh& M,const FPalette& P)
{
    M.Oval(P.Hair,{0,0,0},{5.4,4.5,4.35});
    M.Stroke(P.Silk,{0,0,.6},{-4.7,0,3},4.18,.92);
    M.Stroke(P.Brass,{-2.9,0,2},{-3.86,0,2.44},4.34,.97);
    for (int I=0;I<29;++I)
    {
        const double A=Circle*I/29, Wave=Sin(A*5);
        const V Start(-4,3.08*Cos(A),3+3*Sin(A));
        const V Middle(-15+4*Sin(A),6*Cos(A),8.5+5.5*Sin(A));
        const V Sweep(-14-4*Sin(A),3+6*Cos(A),-15);
        const V End(-19+Wave*5.2,5+9*Cos(A),-31+7*Sin(A*4)+3*Sin(A*8));
        M.Curve(P.Hair.Shade(1.1+.6*Sin(I*2.38)),Start,Middle,Sweep,End,1.86,.015,.65,22);
    }
    M.Curve(P.Silk,{-3,1,1},{-10,6,-3},{-9,12,-14},{-19,16,-30},1.23,.32,.37,18);
}
}
