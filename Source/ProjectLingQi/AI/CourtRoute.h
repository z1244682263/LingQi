#pragma once
#include "World/CourtyardLayout.h"

#include <array>
#include <algorithm>
#include <cmath>

namespace LingQi
{
// 静态试剑庭的二维可见图，使用真实碰撞体的投影，按敌人的胶囊半径留出转角距离。
struct FRoutePoint { double X, Y; };

struct FCourtRoute
{
    static constexpr int Capacity = 2 + 4 * (sizeof(Court)/sizeof(FBlock));
    struct FRect { double Left, Right, Bottom, Top; };
    std::array<FRect,Capacity> Obstacles;
    std::array<FRoutePoint,Capacity> Nodes;
    int Count=2, Rects=0;

    explicit FCourtRoute(double Padding)
    {
        Obstacles.fill({0,0,0,0});
        Nodes.fill({0,0});
        for (const FBlock& B : Court)
        {
            if (B.Kind!=EBlock::Pier && B.Kind!=EBlock::Hurdle && B.Kind!=EBlock::Step) { continue; }
            const FRect R = {B.X-B.Width*.5-Padding, B.X+B.Width*.5+Padding,
                             B.Y-B.Depth*.5-Padding, B.Y+B.Depth*.5+Padding};
            // 台阶可由西侧走上去。将平台北、南、东侧的高边缘视作挡板。
            if (B.Kind==EBlock::Step)
            {
                if (B.Height<=StepHeight) { continue; }
                Obstacles[Rects++] = {R.Left,R.Right,R.Bottom,R.Bottom+2*Padding};
                Obstacles[Rects++] = {R.Left,R.Right,R.Top-2*Padding,R.Top};
                if (B.Width>200) { Obstacles[Rects++] = {R.Right-2*Padding,R.Right,R.Bottom,R.Top}; }
            }
            else { Obstacles[Rects++] = R; }
        }
        for (int I=0; I<Rects; ++I)
        {
            const FRect& R = Obstacles[I];
            for (double X : {R.Left-12,R.Right+12})
            {
                for (double Y : {R.Bottom-12,R.Top+12})
                {
                    FRoutePoint P{X,Y};
                    if (!Inside(P) && Count<Capacity) { Nodes[Count++]=P; }
                }
            }
        }
    }

    bool Inside(FRoutePoint P) const
    {
        for (int I=0; I<Rects; ++I)
        {
            const FRect& R=Obstacles[I];
            if (P.X>=R.Left && P.X<=R.Right && P.Y>=R.Bottom && P.Y<=R.Top) { return true; }
        }
        return false;
    }
    bool Clear(FRoutePoint A, FRoutePoint B) const
    {
        for (int I=0; I<Rects; ++I)
        {
            const FRect& R=Obstacles[I];
            double Near=0,Far=1;
            auto Slab=[&](double Origin,double End,double Low,double High)
            {
                const double D=End-Origin;
                if (std::abs(D)<1.e-6) { return Origin>=Low && Origin<=High; }
                const double U=(Low-Origin)/D, V=(High-Origin)/D;
                Near=std::max(Near,std::min(U,V));
                Far=std::min(Far,std::max(U,V));
                return Near<=Far;
            };
            if (Slab(A.X,B.X,R.Left,R.Right) && Slab(A.Y,B.Y,R.Bottom,R.Top)) { return false; }
        }
        return true;
    }

    FRoutePoint Next(FRoutePoint From,FRoutePoint Goal)
    {
        if (Clear(From,Goal)) { return Goal; }
        auto Length=[](FRoutePoint A,FRoutePoint B)
        {
            const double X=A.X-B.X,Y=A.Y-B.Y;
            return std::sqrt(X*X+Y*Y);
        };
        Nodes[0]=From;
        Nodes[1]=Goal;
        std::array<double,Capacity> Cost;
        Cost.fill(1.e20);
        Cost[0]=0;
        std::array<bool,Capacity> Closed;
        Closed.fill(false);
        std::array<int,Capacity> First;
        First.fill(0);
        for (int Step=0;Step<Count;++Step)
        {
            int Best=-1;
            for (int I=0;I<Count;++I)
            {
                if (!Closed[I] && Cost[I]<1.e20 && (Best<0 || Cost[I]<Cost[Best])) { Best=I; }
            }
            if (Best<0) { break; }
            if (Best==1) { return Nodes[First[1]]; }
            Closed[Best]=true;
            for (int I=1;I<Count;++I)
            {
                if (Closed[I]) { continue; }
                const double NewCost=Cost[Best]+Length(Nodes[Best],Nodes[I]);
                if (NewCost<Cost[I] && Clear(Nodes[Best],Nodes[I]))
                {
                    Cost[I]=NewCost;
                    First[I]=(Best==0)?I:First[Best];
                }
            }
        }
        // 目标在膨胀边缘或被推到边缘时，近距离由角色胶囊扫掠接管。
        return Goal;
    }
};
}
