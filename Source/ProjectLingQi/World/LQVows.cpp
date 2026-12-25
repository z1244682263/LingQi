#include "World/LQQuarter.h"
namespace LQCarving {
#include "World/Lettering.inl"
}
void ALQOldStreet::Relief(int Start,FVector Pivot,double Size,FBatch* Palette)
{
    using V=FVector;
    TArray<V> P,N;
    TArray<int32> Tris;
    TArray<FVector2D> UV;
    TArray<FColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    V A=V::ZeroVector;
    const V Depth(Size*.032,0,0);
    for(const auto& Pt:LQCarving::Lettering)
    {
        const int Slot=Pt[0]-Start;
        if(Slot<0 || Slot>2) {continue;}
        const V C=Pivot+(Start?V(0,0,(1-Slot)*Size*1.132):V(0,(Slot-1)*Size*1.31,0));
        const V B=C+V(0,Pt[1]*Size*.001,Pt[2]*Size*.001);
        if(Pt[3]==3) { A=B;continue; }
        const int I=P.Num();
        if(Pt[3]==4)
        {
            P.Append({A,B,B+Depth,A+Depth});
            Tris.Append({I,I+1,I+2,I,I+2,I+3,I+2,I+1,I,I+3,I+2,I});
        }
        else
        {
            P.Add(B);
            if(Pt[3]==2) { Tris.Append({I-2,I-1,I,I,I-1,I-2}); }
        }
    }
    N.Init(V(-1,0,0),P.Num());
    auto* Part=NewObject<UProceduralMeshComponent>(this);
    Scenery(Part);
    Part->CreateMeshSection(0,P,Tris,N,UV,Colors,Tangents,false);
    Part->SetMaterial(0,Palette->GetMaterial(0));
}
void ALQOldStreet::Vows(FVector Base)
{
    using namespace LQCostume;
    FMesh Rope,Boards;
    const FFinish Hemp(0x922120,.96),Fade(0xc03726,.9),Dark(0x65141d,.94);
    const V Axis=Base+V(18,31,0);
    auto* Black=Batch(0x190e09,.02);
    for(int J=0;J<5;++J)
    {
        for(int K=0;K<3;++K)
        {
            Rope.Cord(K==1?Hemp:K==0?Dark:Fade,1.65,[&](double T)
            {
                const double A=T*Circle,B=A*117+K*Circle/3;
                return Axis+Radial(A)*(326+2.1*Cos(B)+4*Sin(5*A))+V(0,0,168+7*J+2*Sin(B)+5*Sin(A*3+J*.6));
            },1152,6);
        }
    }
    FRandomStream R(186);
    for(int J=-57;J<=57;++J)
    {
        if (FMath::Abs(J)<2) {continue;}
        const double A=UE_DOUBLE_PI+Circle*J/115.;
        const V D=Radial(A);
        const V Q=Axis+D*(342+R.FRandRange(-5,8))+V(0,0,R.FRandRange(83,142));
        const FRotator Tilt(R.FRandRange(-8,5),A*57.29578+R.FRandRange(-15,15),R.FRandRange(-11,11));
        const FFinish Hue=FFinish(J%4==0?0x943629:J%4==1?0x9b5033:0x7b291f,.93).Shade(R.FRandRange(.58,1.38));
        auto Map=[&](double X,double Y,double Z){return Q+Tilt.RotateVector(V(X,Y,Z));};
        Boards.Grid(Hue,4,1,[&](double U,double T)
        {const int I=FMath::RoundToInt(U*4); return Map(I==0||I>=3?1.34:-1.34,I<2||I==4?-7.45:7.45,48*T-24);},true);
        for(double Side:{-1.,1.})
        {
            Boards.Grid(Hue,1,1,[&](double U,double T){return Map(U*2.68-1.34,T*14.9-7.45,24*Side);},false,Side<0);
        }
        Rope.Stroke(Dark,Axis+D*328+V(0,0,178),Map(2,0,18),.84);
        Rope.Oval(Dark,Map(1.45,0,18),{1.55,1.55,1.55});
    }
    for(int I=0;I<2;++I)
    {
        const V Q=Axis+V(I?-353:-361,I?12:-12,I?115:125);
        const FFinish Elm(I?0xcf925d:0xe0ac73,.87),Edge(0x895232,.93);
        auto Plate=[&](double U,double X,double Inset)
        {
            const double A=U*Circle;
            const V D(0,Cos(A),Sin(A));
            const double W=(10.6-Inset)/FMath::Max(.001,FMath::Abs(D.Y));
            const double H=(D.Z>0?6.-Inset:62.-Inset)/FMath::Max(.001,FMath::Abs(D.Z));
            return Q+V(X,0,28)+D*FMath::Min(W,H);
        };
        auto Hole=[&](double U,double X){return Q+V(X,1.49*Cos(U*Circle),28+1.49*Sin(U*Circle));};
        for(double S:{-1.,1.})
        {
            Boards.Grid(Elm,256,1,[&](double U,double T){return T<.5?Hole(U,S*1.55):Plate(U,S*1.55,.41);},true,S>0);
            Boards.Grid(Elm.Shade(.84),256,1,[&](double U,double T){return Plate(U,S*(1.55-.42*T),.41*(1-T));},true,S>0);
        }
        Boards.Grid(Edge,256,1,[&](double U,double T){return Plate(U,2.26*T-1.13,0);},true);
        Boards.Grid(Dark,32,1,[&](double U,double T){return Hole(U,3.1*T-1.55);},true,true);
        const V TopCord=Axis+V(-327,I?11:-11,181);
        Rope.Stroke(Hemp,Hole(0,0)-V(0,1.49,0),Q+V(-3,0,28),.68);
        Rope.Curve(Fade,Q+V(-3,0,28),Q+V(-9,0,29),Q+V(-6,0,43),TopCord,.72);
        Rope.Curve(Dark,Q+V(0,0,28),Q+V(6,0,28),Q+V(7,0,38),TopCord,.71);
        Rope.Oval(Hemp,Q+V(-3.3,0,28),{1.3,1.42,1.1});
        Relief(I?6:3,Q+V(-1.81,0,-4),16.45,Black);
    }
    auto* Timber=NewObject<UProceduralMeshComponent>(this);
    Scenery(Timber);
    Boards.Flush(Timber,Furrow);
    auto* Thread=NewObject<UProceduralMeshComponent>(this);
    Scenery(Thread);
    Rope.Flush(Thread,Bark);
    LightAt(Axis+V(-455,-61,208),FLinearColor(.88,.68,.42),415,240);
}
