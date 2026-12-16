// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/part.h
// Authentic reconstruction from lada.exe (VA: 0x00471000 - 0x00473000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <string>
#include <vector>

// Car part categories
enum CarPartType {
    PART_BODY = 0,
    PART_BUMPER_FRONT,
    PART_BUMPER_REAR,
    PART_SIDESKIRT_LEFT,
    PART_SIDESKIRT_RIGHT,
    PART_HOOD,
    PART_SPOILER,
    PART_EXHAUST,
    PART_WHEEL_FL,
    PART_WHEEL_FR,
    PART_WHEEL_RL,
    PART_WHEEL_RR,
    PART_WINDOW_FRONT,
    PART_WINDOW_REAR,
    PART_WINDOW_LEFT,
    PART_WINDOW_RIGHT,
    PART_HEADLIGHT_LEFT,
    PART_HEADLIGHT_RIGHT,
    PART_TAILLIGHT_LEFT,
    PART_TAILLIGHT_RIGHT,
    PART_NEON,
    PART_AUDIO,
    PART_COUNT
};

// ============================================================================
// CarPart - Modular Tuning & Bodywork Part
// ============================================================================
class CarPart {
public:
    CarPart(CarPartType type = PART_BODY);
    virtual ~CarPart();

    // Configuration Loading
    virtual bool load(const DataBlock& blk);
    virtual void reset();

    // Damage & Detachment
    virtual void applyDamage(float damage_amount);
    virtual void detach();
    virtual void repair();

    // Node & Mesh Binding
    void setNodeName(const char* name) { nodeName = name ? name : ""; }
    const std::string& getNodeName() const { return nodeName; }
    CarPartType getType() const { return partType; }
    float getHealth() const { return health; }
    bool  isDetached() const { return detached; }
    bool  isVisible() const { return visible; }
    void  setVisible(bool v) { visible = v; }

    // Transform
    const TMatrix& getLocalTransform() const { return localTm; }
    void setLocalTransform(const TMatrix& tm) { localTm = tm; }

protected:
    CarPartType partType;
    std::string nodeName;
    std::string brokenNodeName;
    float       health;       // 1.0 (pristine) .. 0.0 (destroyed)
    float       mass;
    float       detachThreshold;
    bool        detached;
    bool        visible;
    TMatrix     localTm;
};
