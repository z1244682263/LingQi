#include "Characters/CostumeMesh.h"

namespace LQCostume
{
FPalette::FPalette(bool bSpirit,ELQEnemyStyle Style)
    : bEnemy(bSpirit),bHeavy(bSpirit && (Style==ELQEnemyStyle::Armored || Style==ELQEnemyStyle::Serpent)),
      bMage(bSpirit && Style==ELQEnemyStyle::Ranged)
{
    if (!bEnemy) { return; }
    Skin=FFinish(0x46404a,.93);
    Hair=FFinish(0x433540,.92);
    Wool=FFinish(bHeavy ? 0x462421 : bMage ? 0x283552 : 0x281e2a);
    Cotton=FFinish(bHeavy ? 0x61342a : bMage ? 0x384f6a : 0x4c3c4d);
    Silk=FFinish(bHeavy ? 0x411816 : bMage ? 0x417486 : 0x165057,.81);
    Edge=FFinish(bHeavy ? 0xc98136 : 0x80c6be,.69);
    Brass=FFinish(bHeavy ? 0xc88c4b : 0x95aaa4,.52,.62);
    Gold=FFinish(bHeavy ? 0xfcc06e : 0xc4d6d6,.38,.63);
    Lacquer=FFinish(bHeavy ? 0x553738 : 0x354251,.57,.43);
    Stone=FFinish(bHeavy ? 0xff743a : 0x6ff3fe,.33,.09);
}

void FMesh::Grid(FFinish Paint,int U,int W,TFunctionRef<V(double,double)> Position,
                 bool bClosed,bool bReverse,double Grain)
{
    const int Base=Points.Num(), Pitch=U+1;
    for (int J=0; J<=W; ++J)
    {
        for (int I=0; I<=U; ++I) { Points.Add(Position(double(I)/U,double(J)/W)); }
    }
    for (int J=0; J<=W; ++J)
    {
        double Row=0;
        for (int I=0; I<=U; ++I)
        {
            const int A=Base+J*Pitch+I;
            const V& Point=Points[A];
            const int L=I ? A-1 : bClosed ? A+U-1 : A;
            const int R=I<U ? A+1 : bClosed ? A-U+1 : A;
            const V Along=Points[R]-Points[L];
            const V Up=Points[J<W?A+Pitch:A]-Points[J?A-Pitch:A];
            const V Tangent=Along.GetSafeNormal(1.e-12,V::RightVector);
            const V Normal=(Along^Up).GetSafeNormal(1.e-12,V::UpVector);
            Normals.Add(bReverse?-Normal:Normal);
            Tangents.Emplace(Tangent,bReverse);
            if (I) { Row+=V::Dist(Point,Points[A-1]); }
            UV.Emplace(Row,J?UV[A-Pitch].Y+V::Dist(Point,Points[A-Pitch]):0.);
            Surface.Emplace(Paint.Rough,Paint.Metal);
            const float Bright=float(1+Grain*(.56*Sin(2.3*Point.X+Point.Z*1.4)+.44*Sin(1.6*Point.Y-2.1*Point.Z)));
            auto Tint=Paint.Dye*Bright;
            Tint.A=1;
            Colors.Add(Tint.ToFColor(false));
            if (I==U || J==W) { continue; }
            const int B=A+1,C=A+Pitch,D=C+1;
            if (bReverse) { Indices.Append({A,B,C,B,D,C}); }
            else { Indices.Append({A,C,B,B,C,D}); }
        }
    }
}

void FMesh::Loft(FFinish Paint,std::initializer_list<FRing> Profile,double Wrinkle,int Sides,
                 double ArcStart,double ArcEnd,double Sag)
{
    const FRing* Rings=Profile.begin();
    const int Last=int(Profile.size())-1;
    const bool Whole=FMath::Abs(ArcEnd-ArcStart-Circle)<.0001;
    const int Steps=Wrinkle>0 ? 5 : 2;
    Grid(Paint,Sides,Steps*Last,[&](double U,double T)
    {
        const double A=ArcStart+U*(ArcEnd-ArcStart);
        const double D=T*Last;
        const int Index=FMath::Min(int(D),Last-1);
        const FRing& B=Rings[Index];
        const FRing& C=Rings[Index+1];
        const double K=D-Index;
        auto Sample=[&](double FRing::*Field)
        {
            const double X=B.*Field,Y=C.*Field;
            const double M=.5*(Y-Rings[FMath::Max(Index-1,0)].*Field);
            const double N=.5*(Rings[FMath::Min(Index+2,Last)].*Field-X);
            return FMath::Clamp(FMath::CubicInterp(X,M,Y,N,K),FMath::Min(X,Y),FMath::Max(X,Y));
        };
        const double Z=Sample(&FRing::Z);
        const double Gather=Wrinkle*(.52*Sin(9*A+Z*.135)+.31*Sin(17*A-Z*.09)+.26*Sin(Z*1.23+3.5*Sin(3*A)));
        return V(Sample(&FRing::X)+(Sample(&FRing::RX)+Gather)*Cos(A),
                 Sample(&FRing::Y)+(Sample(&FRing::RY)+Gather)*Sin(A),Z+Sag*Cos(2*A));
    },Whole,false,Wrinkle>0?.17:.05);
}

void FMesh::Oval(FFinish Paint,V Center,V Size,FRotator Angles,int Sides)
{
    const FQuat Rotation=Angles.Quaternion();
    Grid(Paint,Sides,FMath::Max(6,Sides/2),[&](double U,double T)
    {
        const double Angle=(T-.5)*3.14;
        return Center+Rotation.RotateVector((Radial(U*Circle)*Cos(Angle)+V::UpVector*Sin(Angle))*Size);
    },true);
}

void FMesh::Cord(FFinish Paint,double Radius,TFunctionRef<V(double)> Spine,int Steps,int Sides,
                 double EndScale,double Flat)
{
    TArray<V> Path,Right,Out;
    for (int I=0;I<=Steps;++I) { Path.Add(Spine(double(I)/Steps)); }
    for (int I=0;I<=Steps;++I)
    {
        const V Axis=(Path[FMath::Min(I+1,Steps)]-Path[FMath::Max(0,I-1)]).GetSafeNormal(1.e-10,V::UpVector);
        const V Guide=I ? Right.Last() : FMath::Abs(Axis.Y)<.9?V::RightVector:V::ForwardVector;
        const V Side=(Guide-Axis*(Guide|Axis)).GetSafeNormal(1.e-10,V::UpVector);
        Right.Add(Side);
        Out.Add(Axis^Side);
    }
    Grid(Paint,Sides,Steps,[&](double U,double T)
    {
        const int J=FMath::RoundToInt(T*Steps);
        return Path[J]+Radius*FMath::Lerp(1.,EndScale,T)*
            (Right[J]*Cos(Circle*U)+Out[J]*Sin(Circle*U)*Flat);
    },true,false,.06);
}

void FMesh::Stroke(FFinish Paint,V A,V B,double Width,double End)
{
    Cord(Paint,Width,[=](double T){return FMath::Lerp(A,B,T);},1,7,End);
}

void FMesh::Curve(FFinish Paint,V A,V B,V C,V D,double Width,double End,double Flat,int Steps)
{
    Cord(Paint,Width,[=](double T){return Bezier(A,B,C,D,T);},Steps,7,End,Flat);
}

void FMesh::Band(FFinish Paint,V Center,double X,double Y,double Width,double Wave,double Slope)
{
    Grid(Paint,40,4,[&](double U,double T)
    {
        const double A=U*Circle, H=.18*Sin(T*3.14159);
        return Center+V((X+H)*Cos(A),(Y+H)*Sin(A),Width*(T-.5)+Wave*Sin(3*A)+Slope*Sin(A));
    },true,false,.1);
}

void FMesh::Flush(UProceduralMeshComponent* Part,UMaterialInterface* Material)
{
    check(Points.Num()==UV.Num() && Points.Num()==Colors.Num());
    Part->CreateMeshSection(0,Points,Indices,Normals,UV,Surface,{}, {},Colors,Tangents,false);
    Part->SetMaterial(0,Material);
}
}
