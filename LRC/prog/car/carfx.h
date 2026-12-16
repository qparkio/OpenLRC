// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/carfx.h
// Authentic reconstruction from lada.exe (VA: 0x00460e00 - 0x0046a000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <vector>
#include <string>

// Light flare types
enum CarFlareType {
    FLARE_HEADLIGHT = 0,
    FLARE_BRAKE,
    FLARE_REVERSE,
    FLARE_SIDELIGHT,
    FLARE_LASERHIT,
    FLARE_COUNT
};

// ============================================================================
// CarLightFlare - Light Flare Attachment
// ============================================================================
struct CarLightFlare {
    CarFlareType type;
    Point3       localPos;
    Point3       direction;
    E3DCOLOR     color;
    float        size;
    bool         enabled;

    CarLightFlare()
        : type(FLARE_HEADLIGHT),
          localPos(0.0f, 0.0f, 0.0f),
          direction(0.0f, 0.0f, 1.0f),
          color(0xFFFFFFFF),
          size(0.5f),
          enabled(true)
    {}
};

// ============================================================================
// CarShadowBox - Projected Ground Shadow Attachment
// ============================================================================
struct CarShadowBox {
    Point3 localCenter;
    Point3 halfSize;
    float  density;
    bool   enabled;

    CarShadowBox()
        : localCenter(0.0f, 0.0f, 0.0f),
          halfSize(1.0f, 0.5f, 2.0f),
          density(0.7f),
          enabled(true)
    {}
};

// ============================================================================
// ExhaustParams - Particle System Exhaust Smoke & Flame Settings
// ============================================================================
struct ExhaustParams {
    bool     enable;
    float    minParticles;
    float    maxParticles;
    float    minPower;
    float    maxPower;
    float    minKFreq;
    float    maxKFreq;
    E3DCOLOR minColor;
    E3DCOLOR maxColor;
    float    minLength;
    float    maxLength;

    ExhaustParams()
        : enable(true),
          minParticles(5.0f),
          maxParticles(30.0f),
          minPower(0.2f),
          maxPower(1.0f),
          minKFreq(1.0f),
          maxKFreq(5.0f),
          minColor(0x80808080),
          maxColor(0xFFFFFFFF),
          minLength(0.5f),
          maxLength(2.0f)
    {}
};

// ============================================================================
// BaseAttachedFX - Attached Vehicle Special Effects
// Reconstructed from LRC/prog/car/carfx.cpp (0x00460e00 - 0x0046a000)
// ============================================================================
class BaseAttachedFX {
public:
    BaseAttachedFX();
    virtual ~BaseAttachedFX();

    // Configuration & Lifecycle
    virtual bool load(const DataBlock& blk);
    virtual void post_load_init();
    virtual void release();

    // Attachments
    virtual void add_flare(CarFlareType type, const Point3& pos, const Point3& dir, E3DCOLOR col, float sz);
    virtual void add_shadow(const Point3& center, const Point3& size, float density);

    // Frame Update & Particle Simulation
    virtual void update(float dt, float engine_power, float vehicle_speed, const TMatrix& car_tm);
    virtual void render();

    // Controls
    void setHeadlights(bool on);
    void setBrakeLights(bool on);
    void setReverseLights(bool on);
    void triggerBackfire(int exhaust_idx = 0);

    // Accessors
    const ExhaustParams& getExhaustParams() const { return exhaust; }

protected:
    ExhaustParams              exhaust;
    std::vector<CarLightFlare> flares;
    std::vector<CarShadowBox>  shadows;
    std::vector<Point3>        exhaustPipes;
    std::vector<float>         wheelFlameCounters;

    bool headlightsOn;
    bool brakeLightsOn;
    bool reverseLightsOn;
};
