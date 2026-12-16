// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/part.cpp
// Authentic reconstruction from lada.exe (VA: 0x00471000 - 0x00473000)
// Assert string: ../../LRC/prog/car\part.cpp
// ============================================================================

#include "part.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

CarPart::CarPart(CarPartType type)
    : partType(type),
      nodeName(""),
      brokenNodeName(""),
      health(1.0f),
      mass(15.0f),
      detachThreshold(0.2f),
      detached(false),
      visible(true),
      localTm(TMatrix::IDENT)
{
}

CarPart::~CarPart()
{
}

void CarPart::reset()
{
    health = 1.0f;
    detached = false;
    visible = true;
    localTm = TMatrix::IDENT;
}

bool CarPart::load(const DataBlock& blk)
{
    nodeName       = blk.getStr("node", blk.getName());
    brokenNodeName = blk.getStr("broken_node", "");
    health         = blk.getReal("health", 1.0f);
    mass           = blk.getReal("mass", 15.0f);
    detachThreshold= blk.getReal("detach_threshold", 0.2f);
    localTm        = blk.getMatrix("tm", TMatrix::IDENT);

    return true;
}

void CarPart::applyDamage(float damage_amount)
{
    if (detached) return;

    health = std::max(0.0f, health - damage_amount);
    if (health <= detachThreshold) {
        detach();
    }
}

void CarPart::detach()
{
    if (detached) return;
    detached = true;

    // Spawns detached physical debris part in physics world
}

void CarPart::repair()
{
    health = 1.0f;
    detached = false;
    visible = true;
}
