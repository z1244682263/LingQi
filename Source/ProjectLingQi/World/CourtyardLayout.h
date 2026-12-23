#pragma once

// 仅描述有碰撞的建筑。世界坐标，尺寸为整长。场地中心为原点，出生朝 +X。
namespace LingQi
{
constexpr int SpawnX = -1650;
constexpr int SpawnZ = 100;
constexpr int Radius = 36;
constexpr int HalfHeight = 90;
constexpr int StepHeight = 35;
constexpr int EdgeX = 2400;
constexpr int EdgeY = 1700;

enum class EBlock : unsigned char { Ground, Wall, Pier, Step, Hurdle, Lintel };
struct FBlock
{
    EBlock Kind;
    int X, Y, Z;
    int Width, Depth, Height;
};

constexpr FBlock Court[] = {
    { EBlock::Ground,     0,     0, -50, 5000, 3600, 100 },
    { EBlock::Wall,   -2450,     0, 260,  100, 3600, 520 },
    { EBlock::Wall,    2450,     0, 260,  100, 3600, 520 },
    { EBlock::Wall,       0, -1750, 260, 4800,  100, 520 },
    { EBlock::Wall,       0,  1750, 260, 4800,  100, 520 },
    // 中轴门洞与两侧绕行道
    { EBlock::Pier,    -540,  -375, 240,  140,  140, 480 },
    { EBlock::Pier,    -540,   375, 240,  140,  140, 480 },
    { EBlock::Lintel,  -540,     0, 445,  180, 1100,  70 },
    // 左侧跳栏，右侧登阶折返
    { EBlock::Hurdle,   200,  -980,  35,   70,  800,  70 },
    { EBlock::Step,    -120,  1060,  14,  140,  680,  28 },
    { EBlock::Step,      20,  1060,  28,  140,  680,  56 },
    { EBlock::Step,     160,  1060,  42,  140,  680,  84 },
    { EBlock::Step,     300,  1060,  56,  140,  680, 112 },
    { EBlock::Step,     690,  1060,  70,  640,  680, 140 },
    // 内庭夹道，供闪避撞墙和遮挡测试
    { EBlock::Pier,    1510,  -530, 210,  200,  200, 420 },
    { EBlock::Pier,    1510,   530, 210,  200,  200, 420 }
};
}
