#include "World/LQQuarter.h"

void ALQOldStreet::Gate()
{
    using namespace LQDistrict;
    using namespace LQCostume;
    auto* Solid=Batch(0x24353e,.066f,true);
    auto* Frame=Facade(0x3a535c);
    auto* Band=Batch(0x557485,.16);
    auto* Letter=Batch(0xa4ece7,1.46);
    auto* Stud=Batch(0x628491,.095,false,1);
    auto* Edges=Batch(0x58e8ed,1.85);
    auto* Middle=Batch(0);
    GateVeil=UMaterialInstanceDynamic::Create(Curtain,Middle);
    Middle->SetMaterial(0,GateVeil);
    Middle->SetCastShadow(false);
    Box(Middle,{846,0,265},{1,732,530});
    SetGateOpening(0);
    auto* Side=Batch(0);
    Side->SetMaterial(0,Curtain);
    Side->SetCastShadow(false);
    // The centre and flanking portals are separate so the side seals stay lit.
    Box(Solid,{890,0,648},{147,943,232});
    for (double S:{-1.,1.})
    {
        Box(Solid,{890,S*710,249},{105,664,499});
        Box(Frame,{868,S*837,162},{140,270,329});
        Box(Frame,{872,S*581,430},{151,320,87});
        Box(Side,{824,592*S,195},{1,172,386});
        for (double H:{3.,310.,388.}) { Box(Edges,{819,592*S,H},{4,173,3.5}); }
        Box(Batches[Slate],{817,592*S,339},{10,186,44});
        for (int I=0;I<2;++I)
        {
            const double Y=S*(I?733:424);
            const double H=I?470:758;
            const double Width=I?102:119;
            Box(Solid,{889,Y,H*.5},{142,Width,H});
            Box(Frame,{889,Y,H*.5},{154,Width-6,H-8});
            for(double D:{-1.,1.})
            {
                Box(Batches[Iron],{812,Y+D*(Width*.5-4),H*.5},{18,16,H});
                for(int J=0;J<3;++J)
                {
                    const double Z=J==0?107:J==1?H-183:H-65;
                    Box(Band,{800,Y+D*(Width*.5-15),Z},{12,29,94});
                    for(int K=-1;K<=1;++K) { Box(Stud,{792,Y+D*(Width*.5-15),Z+K*30},{12,15,15}); }
                }
            }
            Box(Batches[Slate],{884,Y,56},{207,Width+38,110});
            Box(Band,{884,Y,119},{210,Width+42,13});
            for(int J=0;J<4;++J)
            {
                Box(Batches[J%2?Iron:NightInk],{883,Y,H+11+J*16},{184.+J*44,Width+J*23,15});
            }
        }
        for(double X:{815.,959.})
        {
            Box(Band,{X,S*353,585},{14,105,114},FRotator(0,0,42*S));
            Box(Edges,{X,S*362,264},{4,4,529});
        }
        Box(Batches[Slate],{866,S*907,307},{201,271,46});
        for(int I=0;I<10;++I) { Box(Band,{833,S*(726+25.*I),342},{240,21,21},FRotator(19,0,0)); }
        LightAt({776,S*340,193},FLinearColor(.028f,.89f,1),6950,600);
    }
    auto* Plate=Batch(0x1a303d,.05);
    Box(Band,{781,0,656},{50,521,161});
    Box(Plate,{751,0,656},{18,490,138});
    auto Mark=[&](int LetterIndex,double A,double B,double C,double D)
    {
        Beam(Letter,{738,(LetterIndex-1)*143.+(A-5)*9.6,660+(5-B)*9.6},
                    {738,(LetterIndex-1)*143.+(C-5)*9.6,660+(5-D)*9.6},7.);
    };
    Mark(0,5,0,5,10); Mark(0,0,3,0,10); Mark(0,0,10,10,10); Mark(0,10,10,10,3);
    for(int H:{1,6}) {Mark(0,H+2,1,H,4);Mark(0,H,4,H+1,4);Mark(0,H+2,3,H,7);Mark(0,H,7,H+2,6);Mark(0,H+2,6,H+3,8);}
    Mark(1,2,0,2,6); Mark(1,0,3,1,5); Mark(1,4,2,2,4); Mark(1,2,5,0,10);
    Mark(1,2,6,4,9);Mark(1,4,1,10,1);Mark(1,8,1,8,10);Mark(1,8,10,6,9);
    Mark(2,1,2,9,2);Mark(2,3,0,3,4);Mark(2,7,0,7,4);Mark(2,0,4,10,4);
    Mark(2,4,4,0,7);Mark(2,6,4,10,7);Mark(2,3,6,7,6);Mark(2,7,6,7,8);
    Mark(2,7,8,3,8);Mark(2,3,6,3,10);Mark(2,3,10,9,10);Mark(2,9,10,9,9);

    // Curved roof beds, overlapping barrel tiles, circular end caps and curled ridge ends.
    FMesh M;
    const FFinish Tile(0x344957,.65),Edge(0x627989,.57,.18),Dark(0x1b2932,.85),Steel(0x4a606e,.56,.31);
    auto Roof=[&](double Mid,double Half,double Base,double Depth,double Curl,int Count)
    {
        const double Pitch=Half/Count;
        for (double S:{-1.,1.})
        {
            auto Eave=[&](double K,double T)
            {
                const double Lift=Curl*FMath::Pow(FMath::Abs(K),4.);
                return V(888+S*Depth*T,Mid+K*(Half-28+28*T),Base+.61*Depth*FMath::Square(1.-T)+
                    Lift*(.27+.73*T)+11*T*T);
            };
            for (int I=-Count;I<=Count;++I)
            {
                const double K=I/double(Count);
                auto Path=[&](double T){ return Eave(K,T); };
                M.Cord(Tile.Shade(.85+.34*Dice.FRand()),Pitch*.61,Path,9,8,1,.45);
                M.Cord(Edge.Shade(.69+.3*Dice.FRand()),Pitch*.23,[&](double T)
                    { return Path(T)+V(0,0,6); },9,7,1,1.);
                if (S<0)
                {
                    M.Oval(Edge,Path(1),{5,Pitch*.41,Pitch*.42},FRotator::ZeroRotator,10);
                    M.Oval(Dark,Path(1)+V(-5,0,0),{2,Pitch*.28,Pitch*.27},FRotator::ZeroRotator,9);
                    M.Oval(Edge,Path(1)+V(-7,0,0),{2,Pitch*.11,Pitch*.11},FRotator::ZeroRotator,8);
                }
                if (I%2==0) { M.Stroke(Dark,Path(.2)-V(0,0,22),Path(.96)-V(0,0,25),9); }
            }
            M.Cord(Dark,14,[&](double T){return Eave(T*2-1,1)-V(0,0,17);},36);
            M.Cord(Edge,5,[&](double T){return Eave(T*2-1,.997)-V(0,0,27);},36);
            for(double D:{-1.,1.})
            {
                M.Cord(Steel,11,[&](double T){return Eave(D,T)+V(0,0,14);},13);
                const V Lip=Eave(D,1);
                M.Curve(Edge,Lip,Lip+V(S*30,D*11,5),Lip+V(S*36,D*16,26),Lip+V(S*30,D*21,47),13,.1);
            }
            const V Cap=Eave(S,0);
            M.Curve(Steel,Eave(0,0),Eave(.3*S,0),Cap+V(0,-S*60,0),Cap+V(0,S*27,65),17,.86);
            M.Curve(Edge,Cap+V(0,0,9),Cap+V(0,S*49,98),Cap+V(0,-S*7,93),Cap+V(0,-S*32,65),12,.18);
        }
    };
    Roof(0,537,805,216,90,24);
    for(double S:{-1.,1.}) { Roof(S*664,219,507,157,52,10); }
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    M.Flush(Part,Bark);
    LightAt({603,0,402},FLinearColor(.11,.78,.98),14500,910);
    LightAt({490,0,1009},FLinearColor(.29,.54,1),11700,815);
}
