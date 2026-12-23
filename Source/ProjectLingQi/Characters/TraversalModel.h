#pragma once

#include <cmath>

// 纯数值规则。输入为相机局部方向，坐标为厘米，时钟为游戏秒。
namespace LingQi
{
struct FDirection
{
    double Forward;
    double Right;
};

inline FDirection MoveAxes(double Forward, double Right)
{
    const double Square = Forward * Forward + Right * Right;
    const double Scale = Square > 1.0 ? 1.0 / std::sqrt(Square) : 1.0;
    return { Forward * Scale, Right * Scale };
}

inline FDirection DodgeAxes(FDirection Intent)
{
    const double Length = std::sqrt(Intent.Forward * Intent.Forward + Intent.Right * Intent.Right);
    if (Length < 0.1)
    {
        return { -1.0, 0.0 };
    }
    return { Intent.Forward / Length, Intent.Right / Length };
}

struct FTraversal
{
    double Start = -1.0;
    double End = -1.0;
    double Ready = -1.0;

    bool IsDodging(double Now) const { return Now >= Start && Now < End; }
    bool MayJump(double Now, bool Grounded) const { return Grounded && !IsDodging(Now); }

    bool TryDodge(double Now, bool Grounded, double Duration, double Recovery)
    {
        if (!Grounded || Now < Ready || Duration <= 0.0 || Recovery < 0.0)
        {
            return false;
        }
        Start = Now;
        End = Now + Duration;
        Ready = End + Recovery;
        return true;
    }

    double RollFraction(double Now) const
    {
        return IsDodging(Now) ? (Now - Start) / (End - Start) : 0.0;
    }
};
}
