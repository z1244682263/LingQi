#pragma once
#include "World/LQOldStreet.h"
#include "Characters/CostumeMesh.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace LQDistrict
{
using V=FVector;
using namespace LQStreet;
constexpr uint32 Tints[]={0x101c26,0x28404b,0x536b71,0x3f2e32,0x6d7162,0xbc3326,
    0xffbb6b,0x8deeed,0x33787c,0xb1c3b1,0x111627,0x152237,0x831b21,0x244450};
enum { NightInk, Iron, Rock, Oak, Bronze, Scarlet, Candle, Cold, Cyan, Paper, Wire, Slate, Knot, Mist };
}
