#include "Characters/TraversalModel.h"
#include "AI/CourtRoute.h"
#include "World/CourtyardLayout.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

namespace
{
int Cases = 0;
int Failures = 0;
void Check(bool Pass, const char* Label)
{
    ++Cases;
    if (!Pass) { ++Failures; }
    std::cout << (Pass ? "PASS " : "FAIL ") << Label << '\n';
}

bool Close(double A, double B) { return std::abs(A-B) < 1e-6; }
}

int main(int argc, char** argv)
{
    using namespace LingQi;
    if (argc != 7) { return 2; }
    const double Jump = std::atof(argv[1]);
    const double Gravity = std::atof(argv[2]);
    const double Run = std::atof(argv[3]);
    const double Time = std::atof(argv[4]);
    const double Recovery = std::atof(argv[5]);
    const double Distance = std::atof(argv[6]);
    bool Unit = true;
    for (int X=-1; X<=1; ++X)
    {
        for (int Y=-1; Y<=1; ++Y)
        {
            const auto D = MoveAxes(X,Y);
            Unit = Unit && Close(D.Forward*D.Forward+D.Right*D.Right, X||Y ? 1.0 : 0.0)
                   && D.Forward*X >= 0 && D.Right*Y >= 0;
        }
    }
    Check(Unit,"eight directions normalized, idle stays still");
    Check(Close(MoveAxes(.3,.4).Right,.4),"analog magnitude preserved");
    Check(Close(DodgeAxes({0.0,0.0}).Forward,-1.0),"neutral dodge backwards");
    Check(Close(DodgeAxes({.3,.4}).Forward,.6),"dodge has unit direction");
    FTraversal State;
    Check(!State.TryDodge(0,false,Time,Recovery) && !State.MayJump(0,false),"no air dodge or double jump");
    Check(!State.TryDodge(0,true,0,Recovery) && !State.TryDodge(0,true,Time,-.01),"invalid timing rejected");
    Check(State.TryDodge(1,true,Time,Recovery) && State.IsDodging(1),"ground dodge starts");
    Check(!State.TryDodge(1.01,true,Time,Recovery) && !State.MayJump(1.01,true),"no interruption or stacking");
    Check(Close(State.RollFraction(1+Time*.5),.5),"midpoint of roll");
    Check(State.MayJump(State.End,true) && !State.IsDodging(State.End),"movement released at end");
    Check(!State.TryDodge(State.Ready-.0001,true,Time,Recovery),"recovery enforced");
    Check(State.TryDodge(State.Ready,true,Time,Recovery),"cooldown boundary reusable");
    for (int Fps : {30,60,120,144})
    {
        FTraversal Sample;
        Sample.TryDodge(0,true,Time,Recovery);
        double Sum = 0;
        for (int Frame=0; Frame<Fps; ++Frame)
        {
            const double At = Frame / double(Fps);
            if (Sample.IsDodging(At))
            {
                const double Remain = Time-At;
                Sum += (Remain < 1.0/Fps ? Remain : 1.0/Fps) * Distance/Time;
            }
        }
        Check(Close(Sum,Distance),"ideal distance integrated over frame slices");
    }

    bool Clear = true, Lane = true, Steps = true, Floor = false, Hurdle = false;
    int Walls = 0, Last = 0, LastEdge = 0, Count = 0;
    const double Apex = Jump*Jump/(2.0*Gravity);
    for (const auto& B : Court)
    {
        const int Bottom = B.Z-B.Height/2;
        const int Top = B.Z+B.Height/2;
        if (B.Kind == EBlock::Ground)
        {
            Floor = B.X == 0 && B.Y == 0 && Top == 0 && B.Width >= EdgeX*2 && B.Depth >= EdgeY*2;
            continue;
        }
        if (B.Kind == EBlock::Wall && Bottom <= 0 && Top > Apex + HalfHeight*2)
        {
            if (std::abs(B.X)-B.Width/2==EdgeX && B.Depth>=EdgeY*2 && !B.Y) { Walls |= B.X>0 ? 1:2; }
            if (std::abs(B.Y)-B.Depth/2==EdgeY && B.Width>=EdgeX*2 && !B.X) { Walls |= B.Y>0 ? 4:8; }
        }
        if (std::abs(B.Y)<B.Depth/2+Radius)
        {
            if (std::abs(B.X-SpawnX)<B.Width/2+Radius && Bottom<SpawnZ+HalfHeight && Top>SpawnZ-HalfHeight)
            { Clear = false; }
            if (B.X+B.Width/2>SpawnX && B.X-B.Width/2<2000 && Bottom<2*HalfHeight+Apex && Top>0)
            { Lane = false; }
        }
        if (B.Kind==EBlock::Step)
        {
            Steps = Steps && Top>Last && Top-Last<=StepHeight && B.Width>=2*Radius &&
                    (!Count || B.X-B.Width/2 == LastEdge);
            Last = Top; LastEdge = B.X+B.Width/2; ++Count;
        }
        if (B.Kind==EBlock::Hurdle && Top>StepHeight && Apex>Top)
        {
            const double Span = 2.0*Run*std::sqrt(2.0*(Apex-Top)/Gravity);
            Hurdle = Span>B.Width+2*Radius;
        }
    }
    Check(Floor && SpawnZ>=HalfHeight,"continuous floor and spawn height");
    Check(Clear,"spawn volume clear");
    Check(Walls==15,"four full high boundaries");
    Check(Lane,"central path has full jump clearance");
    Check(Count==5 && Steps,"stairs continuous and below step limit");
    Check(Hurdle,"running arc can clear hurdle in ideal ballistic model");
    FCourtRoute Route(40);
    auto Reachable=[&](FRoutePoint From,FRoutePoint Goal)
    {
        for (int I=0; I<12; ++I)
        {
            const auto Point=Route.Next(From,Goal);
            if (!Route.Clear(From,Point)) { return false; }
            if (Close(Point.X,Goal.X) && Close(Point.Y,Goal.Y)) { return true; }
            From=Point;
        }
        return false;
    };
    Check(Route.Clear({1190,0},{-1650,0}),"clear center line through gate");
    Check(!Route.Clear({1900,-530},{800,-530}) && Reachable({1900,-530},{800,-530}),"route around pier");
    Check(!Route.Clear({800,-980},{-1000,-980}) && Reachable({800,-980},{-1000,-980}),"route around hurdle");
    Check(!Route.Clear({1280,1060},{680,1060}) && Reachable({1280,1060},{680,1060}),"reach stair platform from low side");
    std::cout << Cases << " checks, " << Failures << " failed. Ideal apex " << Apex << " cm\n";
    return Failures ? 1 : 0;
}
