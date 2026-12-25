#include "World/LQQuarter.h"
#include "Materials/MaterialInstanceDynamic.h"

void ALQOldStreet::Hillside()
{
    using namespace LQDistrict;
    using namespace LQCostume;
    FMesh M;
    const FFinish Cliff(0x504855,.97),Leaf(0x335347,.91),Ochre(0x8d7141,.95);
    auto Boulder=[&](V Center,V Size,double Spin)
    {
        const FRotator Angle(7,Spin,6);
        M.Grid(Cliff.Shade(Dice.FRandRange(.42,1.12)),13,8,[&](double U,double T)
        {
            const double A=U*Circle;
            const double Radius=FMath::Pow(Sin(.005+3.13*T),.54)*(.93+.12*Cos(A*4+Spin)+.074*Sin(A*7+T*4));
            return Center+Angle.RotateVector((Radial(A)*Radius+V(0,0,2*T-1+.076*Sin(3*A+Spin)))*Size);
        },true);
    };
    auto Thicket=[&](V P,double H)
    {
        for(int N=0;N<7;++N)
        {
            const V Axis=Radial(2.4*N+P.Y);
            const V End=P+Axis*H*Dice.FRandRange(.21,.99)+V(0,0,H*Dice.FRandRange(.31,1.18));
            M.Stroke(Cliff.Shade(.37),P,End,1.7,.12);
            for(int J=0;J<11;++J)
            {
                const V Start=FMath::Lerp(P,End,.33+.067*J);
                const V D=Radial(J*2.4+N);
                const V W=(D^V::UpVector)*H*.087;
                const V Tall=(D+V(0,0,Dice.FRandRange(-.32,1.35)))*H*.26;
                auto F=(Dice.FRand()<.78f?Leaf:Ochre).Shade(Dice.FRandRange(.57,1.48));
                for(int K=0;K<2;++K)
                {
                    M.Grid(F,2,1,[&](double U,double T)
                    { return Start+Tall*U+(W*(2*T-1)+V(0,0,4))*Sin(3.135*U); },false,K!=0);
                }
            }
        }
    };
    for(double S:{-1.,1.})
    {
        for(int N=0;N<21;++N)
        {
            const double X=9550+N*169;
            const double H=(X-StairX)*.5;
            Boulder({X,S*1780,H-517},{Dice.FRandRange(264,534),Dice.FRandRange(672,858),Dice.FRandRange(581,861)},Dice.FRandRange(-14,14));
            Thicket({X,S*901,H+162},Dice.FRandRange(62,139));
            if (N%3==0)
            {
                const double Height=Dice.FRandRange(1607,2680);
                Box(Batches[Iron],{X,S*1771,Height*.5},{581,774,Height});
                Box(Batches[Slate],{X,S*1771,Height},{625,814,35});
                for(int J=1;J*298<Height;++J)
                {
                    for(int K=-1;K<=1;++K)
                    { Box(Batches[Dice.FRand()>.31?NightInk:Cyan],{X+161*K,S*1378,298.*J},{126,8,154}); }
                }
            }
        }
        for (int N=0;N<41;++N)
        {
            const V P(12662+N*152,S*Dice.FRandRange(1721,1930),Top-4);
            Boulder(P,{Dice.FRandRange(51,164),111,Dice.FRandRange(40,113)},N*8);
            Thicket(P+V(-36,-S*80,5),Dice.FRandRange(51,189));
        }
        for(int N=0;N<17;++N)
        {
            const V P(18410,S*(N*110.),Top-8);
            Thicket(P,Dice.FRandRange(69,135));
            Boulder(P+V(61,0,0),{145,167,Dice.FRandRange(78,153)},N*6);
        }
        for(int I=0;I<24;++I)
        {
            const double X=12730.+I*264;
            Boulder({X,2133*S,Top-862},{378,612,782},I*9);
        }
    }
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    M.Flush(Part,Bark);
}

void ALQOldStreet::Summit()
{
    using namespace LQDistrict;
    using namespace LQCostume;
    const V House(17485,752,Top);
    auto* Solid=Batch(0x203039,.04f,true);
    auto* Lime=Facade(0xb5ad9d);
    auto* Timber=Batch(0x332834,.062);
    auto* OakMID=UMaterialInstanceDynamic::Create(Grain,Timber);
    OakMID->SetVectorParameterValue(TEXT("Dye"),FLinearColor(.076,.043,.029));
    Timber->SetMaterial(0,OakMID);
    auto* Tile=Batch(0x26334f,.11);
    auto* Flash=Batch(0x5a6578,.136);
    auto* Blue=Batch(0x25415d,.27);
    auto* Frame=Batch(0x1a1c28,.05);
    auto* Warm=Batch(0xd88e49,.72);
    auto* Seal=Batch(0xffb951,1.16);
    auto* Jar=Batch(0x1e2933,.13,false,1);
    auto* Lip=Batch(0x504448,.1,false,2);
    auto* Brick=Batch(0x6c6b70,.085);
    Box(Brick,House+V(-19,0,11),{1315,1443,22});
    for(int K=0;K<3;++K) { Box(Brick,House+V(-728+K*41,-113,6.+K*7),{57,321,12.+K*7}); }
    auto Pane=[&](V Center,bool Side,int Count)
    {
        auto Slice=[&](FBatch* B,double Forward,double Z,double W,double H,double Thick,double Y=0.)
        {
            const V Pivot=Center+(Side?V(Y,-Forward,Z):V(-Forward,Y,Z));
            Box(B,Pivot,Side?V(W,Thick,H):V(Thick,W,H));
        };
        Slice(Frame,2,0,142,161,23);
        Slice(Center.Z>Top+450 && Center.Y<420?Warm:Blue,15,0,124,143,5);
        for(double D:{-1.,1.})
        {
            Slice(Timber,31,71*D,141,9,14);
            Slice(Frame,24,0,5,144,11,49*D);
            Slice(Timber,32,0,6,144,9,22*D);
        }
        Slice(Timber,29,56,124,4,11);
        Slice(Timber,29,-55,124,4,11);
        Slice(Flash,22,-81,162,11,28);
        for(int I=1;I<Count;++I) { Slice(Timber,22,0,5,146,8,123.*I/Count-62); }
        Slice(Timber,22,22,136,8,7);
        Slice(Timber,22,-27,136,5,7);
        for(int D:{-1,1}) { Slice(Frame,33,0,7,168,36,69*D); }
    };
    auto Gable=[&](V Center,double Width,double Depth,double WallH,double RiseH)
    {
        Box(Solid,Center+V(0,0,WallH*.5),{Depth-15,Width-15,WallH});
        Box(Lime,Center+V(0,0,WallH*.5),{Depth,Width,WallH});
        for(double S:{-1.,1.})
        {
            for(int K=0;K<16;++K)
            {
                Box(Lime,Center+V(0,S*(Width*.5-21),WallH+(K+.5)*RiseH/16),
                    {Depth*(1.-K/16.),42,RiseH/16+1});
            }
            for (double D:{-1.,1.})
            {
                Box(Timber,Center+V(D*Depth*.5,S*Width*.5,WallH*.5),{36,36,WallH+46});
            }
            Box(Timber,Center+V(0,S*Width*.5,(WallH+RiseH)*.5),{37,32,WallH+RiseH});
            for(double Z:{39.,WallH*.51,WallH-9})
            {
                Box(Timber,Center+V(0,0,Z),{Depth+42,Width+42,35});
            }
            for(double Z:{.27,.76})
            {
                for(double K:{-.265,.265}) { Pane(Center+V(K*Depth,-Width*.5,WallH*Z),true,4); }
            }
            for(int J=0;J<2;++J)
            {
                const double DZ=J?14:0;
                const V A=Center+V(0,0,WallH+RiseH+23+DZ);
                const V B=Center+V(S*(Depth*.5+110),0,WallH-32+DZ);
                Beam(J?Tile:Timber,A,B,Width+176,27);
            }
            const int Pieces=FMath::CeilToInt((Width+166)/20.);
            for(int I=0;I<=Pieces;++I)
            {
                const double Y=(I/double(Pieces)-.5)*(Width+166);
                const V A=Center+V(0,Y,WallH+RiseH+57);
                const V B=Center+V(S*(Depth*.5+110),Y,WallH+2);
                Beam(Flash,A,B,6,8);
                Box(Batches[Iron],B,{12,16,12});
            }
            for(double D:{-1.,1.})
            {
                Beam(Frame,Center+V(0,D*(Width*.5+90),WallH+RiseH+45),
                    Center+V(S*(Depth*.5+112),D*(Width*.5+90),WallH-12),23,33);
            }
        }
        Box(Frame,Center+V(0,0,WallH+RiseH+57),{34,Width+222,34});
        Box(Flash,Center+V(0,0,WallH+RiseH+79),{28,Width+218,8});
    };
    Gable(House,1110,805,746,231);
    const V Front=House+V(-403,0,0);
    for(int N=-2;N<=2;++N)
    {
        const double Y=N*216.-7;
        Box(Timber,Front+V(-12,Y-102,375),{38,23,745});
        if (N<=0) { Pane(Front+V(0,Y,544),false,5); }
        if (N==-2) { Pane(Front+V(0,Y,187),false,5); }
    }
    const V Annex=Front+V(-22,322,0);
    Box(Solid,Annex+V(0,0,227),{448,409,423});
    Box(Lime,Annex+V(0,0,226),{464,424,426});
    for(double D:{-1.,1.})
    {
        for(int K=0;K<12;++K)
        {
            Box(Lime,Annex+V(-214,0,435+K*12),{34,425-K*34.,14});
        }
        Beam(Frame,Annex+V(-302,0,609),Annex+V(-302,D*282,407),29,31);
        Beam(Timber,Annex+V(-249,0,581),Annex+V(-249,D*221,421),21,22);
        for(int I=0;I<6;++I)
        {
            const double H=121-19*I;
            Box(Timber,Annex+V(-241,D*(I*29.+12),416+H*.5),{21,11,H});
        }
        Box(Timber,Annex+V(-232,D*207,221),{30,28,448});
        Box(Timber,Annex+V(-228,0,D>0?408.:76.),{33,452,23});
        for(int J=-14;J<=14;++J)
        {
            const V A=Annex+V(J*21,0,609),B=Annex+V(J*21,D*282,407);
            Beam(Tile,A,B,23,23);
            Beam(Flash,A+V(0,0,11),B+V(0,0,11),6,6);
        }
    }
    Pane(Annex+V(-240,0,241),false,4);
    const V Door=Front+V(-50,-113,0);
    Box(Frame,Door+V(0,0,168),{86,214,303});
    Box(Warm,Door+V(-45,0,151),{5,156,252});
    Box(Timber,Door+V(-53,-56,144),{14,46,252});
    Box(Timber,Door+V(-53,55,144),{14,46,252});
    Box(Timber,Door+V(-57,0,260),{15,174,9});
    Box(Batches[Oak],Door+V(-55,0,319),{16,239,43});
    for(double S:{-1.,1.})
    {
        const V A=Door+V(-195,S*210,81);
        Box(Jar,A,{86,85,124});
        Box(Lip,A+V(0,0,54),{56,56,14});
        Box(Lip,A+V(0,0,-48),{64,64,19});
    }
    LightAt(Door+V(-128,0,174),FLinearColor(1,.316,.084),6800,645);
    LightAt(House+V(-982,-713,769),FLinearColor(.55,.48,1),27700,1420);
    for(int I=-10;I<=10;++I)
    {
        const V P=Front+V(-79,I*56.,731);
        Beam(Timber,P,P+V(64,0,-68),14,17);
        Box(Frame,P+V(0,0,-3),{113,21,18});
        Box(Flash,P+V(-47,0,16),{8,26,9});
    }
    for(double S:{-1.,1.})
    {
        const V P=Door+V(-174,154*S,0);
        Box(Timber,P+V(0,0,183),{23,23,306});
        Box(Brick,P+V(0,0,44),{37,37,56});
        Beam(Timber,P+V(0,0,261),P+V(0,-69*S,315),12,12);
        Beam(Frame,P+V(-34,0,327),P+V(122,0,371),28,20);
    }
    for(int I=-10;I<=10;++I)
    {
        const V P=Door+V(-213,I*18.,340);
        Beam(Tile,P,P+V(163,0,45),19,13);
        Beam(Flash,P+V(0,0,7),P+V(163,0,52),5,6);
        Box(Lip,P,{15,15,13},FRotator(90,0,0));
    }
    for(int I=-5;I<=5;++I)
    {
        Box(Timber,Door+V(-59,I*14.,210),{9,3,93});
    }
    for(double Z:{68.,148.,187.,227.}) {Box(Timber,Door+V(-60,0,Z),{8,153,5});}
    for(int K=0;K<4;++K)
    {
        for(int I=0;I<7-K;++I)
        {
            const V P=Annex+V(-303,55+18.*I+K*9,32.+17*K);
            Box(Lip,P,{19,19,92},FRotator(90,I-4,0));
            Box(Batches[Oak],P+V(-47,0,0),{2,12,12});
        }
    }
    if(!FParse::Param(FCommandLine::Get(),TEXT("LingQiTour")) && !GetWorld()->GetMapName().EndsWith(TEXT("MainWorld")))
    for(double Radius:{191.,201.,241.})
    {
        for(int I=0;I<72;++I)
        {
            const V C(Shrine,0,Top+2);
            if(Radius>235 && I%3==0) { continue; }
            Beam(Seal,C+Radial(I*Circle/72)*Radius,C+Radial((I+1)*Circle/72)*Radius,2.8);
        }
    }
    LightAt({Shrine,0,Top+149},FLinearColor(1,.49,.17),7400,613);
}
