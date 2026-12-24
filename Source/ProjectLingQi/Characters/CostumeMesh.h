#pragma once

#include "CoreMinimal.h"
#include "AI/LQEnemyStyle.h"
#include "ProceduralMeshComponent.h"
#include <initializer_list>

namespace LQCostume
{
using V = FVector;
constexpr double Circle = UE_DOUBLE_TWO_PI;
inline double Sin(double X) { return FMath::Sin(X); }
inline double Cos(double X) { return FMath::Cos(X); }
inline V Radial(double A) { return {Cos(A),Sin(A),0}; }
inline V Bezier(V A,V B,V C,V D,double T)
{
    const double R=1-T;
    return R*R*R*A + 3*R*R*T*B + 3*R*T*T*C + T*T*T*D;
}

struct FFinish
{
    FLinearColor Dye;
    double Rough, Metal;
    FFinish(uint32 Hex, double R=.86, double M=0)
        : Dye(FLinearColor::FromSRGBColor(FColor(Hex>>16,(Hex>>8)&255,Hex&255))),Rough(R),Metal(M) {}
    FFinish Shade(double L) const
    {
        FFinish Result=*this;
        Result.Dye*=float(L);
        Result.Dye.A=1;
        return Result;
    }
};

struct FPalette
{
    bool bEnemy, bHeavy, bMage;
    FFinish Black{0x17181d,.79}, Wool{0x28313e,.91}, Cotton{0x3b4a54,.9}, Silk{0x9d252b,.79};
    FFinish Edge{0xe06043,.73}, Strap{0x4e3027,.64}, Hide{0x312525,.68}, Steel{0x59636b,.46,.63};
    FFinish Brass{0xc08b4a,.52,.57}, Gold{0xf6d28c,.38,.64}, Thread{0xc8a56a,.8};
    FFinish Lacquer{0x28343b,.47,.36}, Stone{0x62c8bc,.35,.18}, Hair{0x17171e,.64}, Skin{0xc18a67,.73};
    FPalette(bool bSpirit, ELQEnemyStyle Style);
};

// Cross-sections in cm. X is forward and Y is the character's right.
struct FRing
{
    double Z, RX, RY, X=0, Y=0;
};

struct FMesh
{
    TArray<V> Points, Normals;
    TArray<int32> Indices;
    TArray<FVector2D> UV, Surface;
    TArray<FColor> Colors;
    TArray<FProcMeshTangent> Tangents;

    void Grid(FFinish Paint,int U,int W,TFunctionRef<V(double,double)> Position,
              bool bClosed=false,bool bReverse=false,double Grain=0);
    void Loft(FFinish Paint,std::initializer_list<FRing> Profile,double Wrinkle=0,int Sides=32,
              double ArcStart=0,double ArcEnd=Circle,double Sag=0);
    void Oval(FFinish Paint,V Center,V Size,FRotator Angles=FRotator::ZeroRotator,int Sides=16);
    void Cord(FFinish Paint,double Radius,TFunctionRef<V(double)> Spine,int Steps=16,int Sides=6,
              double EndScale=1,double Flat=1);
    void Stroke(FFinish Paint,V A,V B,double Width,double End=1);
    void Curve(FFinish Paint,V A,V B,V C,V D,double Width,double End=1,double Flat=1,int Steps=14);
    void Band(FFinish Paint,V Center,double X,double Y,double Width,double Wave=0,double Slope=0);
    void Flush(UProceduralMeshComponent* Part,UMaterialInterface* Material);
};

void MakeHead(FMesh& M,const FPalette& P);
void MakeTail(FMesh& M,const FPalette& P);
void MakeCoat(FMesh& M,const FPalette& P);
void MakeSash(FMesh& M,const FPalette& P);
void MakeSleeve(FMesh& M,const FPalette& P,int S);
void MakeBracer(FMesh& M,const FPalette& P,int S);
void MakeHand(FMesh& M,const FPalette& P,int S);
void MakeThigh(FMesh& M,const FPalette& P,int S);
void MakeShin(FMesh& M,const FPalette& P,int S);
void MakeSkirt(FMesh& M,const FPalette& P,int S);
void MakeWeapon(FMesh& M,const FPalette& P,double Length);
}
