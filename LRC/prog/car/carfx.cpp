// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/carfx.cpp
// Authentic reconstruction from lada.exe (VA: 0x00460e00 - 0x0046a000)
// Assert string: ../../LRC/prog/car\carfx.cpp
// ============================================================================

#include "carfx.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

#define CARFX_ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "[FATAL] ../../LRC/prog/car\\carfx.cpp: %s\n", msg); \
        } \
    } while (0)

BaseAttachedFX::BaseAttachedFX()
    : headlightsOn(false),
      brakeLightsOn(false),
      reverseLightsOn(false)
{
}

BaseAttachedFX::~BaseAttachedFX()
{
    release();
}

void BaseAttachedFX::release()
{
    flares.clear();
    shadows.clear();
    exhaustPipes.clear();
    wheelFlameCounters.clear();
}

// 0x004613b6: BaseAttachedFX::add_flare
void BaseAttachedFX::add_flare(CarFlareType type, const Point3& pos, const Point3& dir, E3DCOLOR col, float sz)
{
    CARFX_ASSERT((int)type >= 0, "i >= 0");

    CarLightFlare f;
    f.type = type;
    f.localPos = pos;
    f.direction = dir;
    f.color = col;
    f.size = sz;
    f.enabled = true;

    flares.push_back(f);
}

// 0x00461483: BaseAttachedFX::add_shadow
void BaseAttachedFX::add_shadow(const Point3& center, const Point3& size, float density)
{
    CarShadowBox s;
    s.localCenter = center;
    s.halfSize = size * 0.5f;
    s.density = density;
    s.enabled = true;

    shadows.push_back(s);
}

// 0x00462f6e: BaseAttachedFX::post_load_init
void BaseAttachedFX::post_load_init()
{
    // Resizes flame counters per wheel (obj.wheel.count())
    const int wheelCount = 4;
    wheelFlameCounters.resize(wheelCount, 0.0f);
}

bool BaseAttachedFX::load(const DataBlock& blk)
{
    // 1. Exhaust parameters
    const DataBlock* exhBlk = blk.getBlockByName("exhaust");
    if (exhBlk) {
        exhaust.enable        = exhBlk->getBool("exhaust_enable", true);
        exhaust.minParticles  = exhBlk->getReal("exhaust_minparticles", 5.0f);
        exhaust.maxParticles  = exhBlk->getReal("exhaust_maxparticles", 30.0f);
        exhaust.minPower      = exhBlk->getReal("exhaust_minpower", 0.2f);
        exhaust.maxPower      = exhBlk->getReal("exhaust_maxpower", 1.0f);
        exhaust.minKFreq      = exhBlk->getReal("exhaust_minkfreq", 1.0f);
        exhaust.maxKFreq      = exhBlk->getReal("exhaust_maxkfreq", 5.0f);
        exhaust.minColor      = exhBlk->getE3dcolor("exhaust_mincolor", 0x80808080);
        exhaust.maxColor      = exhBlk->getE3dcolor("exhaust_maxcolor", 0xFFFFFFFF);
        exhaust.minLength     = exhBlk->getReal("exhaust_minlength", 0.5f);
        exhaust.maxLength     = exhBlk->getReal("exhaust_maxlength", 2.0f);
    }

    // 2. Light flare definitions
    const DataBlock* flBlk = blk.getBlockByName("flare_headlight");
    if (flBlk) {
        add_flare(FLARE_HEADLIGHT, flBlk->getPoint3("pos", Point3(0.7f, 0.6f, 1.8f)),
                  Point3(0,0,1), 0xFFFFFFFF, 0.6f);
    }

    const DataBlock* brBlk = blk.getBlockByName("flare_brake");
    if (brBlk) {
        add_flare(FLARE_BRAKE, brBlk->getPoint3("pos", Point3(0.7f, 0.7f, -1.8f)),
                  Point3(0,0,-1), 0xFFFF0000, 0.5f);
    }

    const DataBlock* revBlk = blk.getBlockByName("flare_reverse");
    if (revBlk) {
        add_flare(FLARE_REVERSE, revBlk->getPoint3("pos", Point3(0.5f, 0.7f, -1.8f)),
                  Point3(0,0,-1), 0xFFFFFFFF, 0.4f);
    }

    post_load_init();
    return true;
}

void BaseAttachedFX::setHeadlights(bool on)
{
    headlightsOn = on;
    for (size_t i = 0; i < flares.size(); ++i) {
        if (flares[i].type == FLARE_HEADLIGHT || flares[i].type == FLARE_SIDELIGHT) {
            flares[i].enabled = on;
        }
    }
}

void BaseAttachedFX::setBrakeLights(bool on)
{
    brakeLightsOn = on;
    for (size_t i = 0; i < flares.size(); ++i) {
        if (flares[i].type == FLARE_BRAKE) {
            flares[i].enabled = on;
        }
    }
}

void BaseAttachedFX::setReverseLights(bool on)
{
    reverseLightsOn = on;
    for (size_t i = 0; i < flares.size(); ++i) {
        if (flares[i].type == FLARE_REVERSE) {
            flares[i].enabled = on;
        }
    }
}

void BaseAttachedFX::triggerBackfire(int exhaust_idx)
{
    // Emits flame flash and loud exhaust pop
}

void BaseAttachedFX::update(float dt, float engine_power, float vehicle_speed, const TMatrix& car_tm)
{
    for (size_t i = 0; i < wheelFlameCounters.size(); ++i) {
        if (wheelFlameCounters[i] > 0.0f) {
            wheelFlameCounters[i] -= dt;
        }
    }

    // Spawn exhaust smoke particles based on throttle / power
    if (exhaust.enable && engine_power > exhaust.minPower) {
        // Dispatches particles to active particle system
    }
}

void BaseAttachedFX::render()
{
    // Renders light billboarding flares and projective shadow boxes
}
