// ============================================================================
// LRC Engine - Car Resource Factory Subsystem
// Original File: LRC\prog\resFactory\Car.h
// Virtual Address Range: 0x0055D7F6 - 0x00578FBE
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "dagor_types.h"
#include "dagor_math.h"
#include "../car/vehicle.h"
#include "../car/part.h"

// ----------------------------------------------------------------------------
// Car Wheel Description Record
// ----------------------------------------------------------------------------
struct CarWheelDesc {
    int     wheelIndex;
    Point3  relPos;
    float   radius;
    float   width;
    bool    isSteering;
    bool    isDriven;

    CarWheelDesc()
        : wheelIndex(0)
        , relPos(0.0f, 0.0f, 0.0f)
        , radius(0.32f)
        , width(0.195f)
        , isSteering(false)
        , isDriven(false)
    {}
};

// ----------------------------------------------------------------------------
// Car ResData - 8-Resource Reference Container (VA: 0x0055E635 - 0x0055E72C)
// ----------------------------------------------------------------------------
struct CarResData {
    int   ref_ids[8];
    void* visualModel;  // ref_ids[0]: DynSceneRes / 3D model
    void* collisionHull;// ref_ids[1]: Collision geometry
    void* control;      // ref_ids[2]: CarGeneric::ResData* (Handling/Control)
    void* damage;       // ref_ids[3]: CarGeneric::ResData* (Damage Model)
    void* engine;       // ref_ids[4]: CarEngine::ResData* (Torque/RPM Curves)
    void* gearbox;      // ref_ids[5]: CarGeneric::ResData* (Gear Ratios)
    void* physics;      // ref_ids[6]: CarGeneric::ResData* (Inertia/Mass)
    void* shassi;       // ref_ids[7]: CarShassi::ResData* (Suspension/Wheels)

    CarResData();
    bool load(int resourceId);
};

// ----------------------------------------------------------------------------
// Car - Complete Vehicle Instance Loaded from ResData
// ----------------------------------------------------------------------------
class Car {
public:
    struct Loader {
        static bool load_wheels(Car* car, int wheelIndex);
        static bool add_part(Car* car, int partIndex, const char* partName);
    };

    std::string               m_name;
    CarResData                m_resData;
    TMatrix                   m_tm;
    Point3                    m_velocity;
    Vehicle*                  m_vehicle;
    std::vector<CarWheelDesc> m_wheels;
    std::vector<CarPart*>     m_parts;
    bool                      m_active;

    Car();
    virtual ~Car();

    virtual bool load(const char* carName);
    virtual void update(float dt);
    virtual void render();
    virtual void reset();

    void setTransform(const TMatrix& tm) { m_tm = tm; }
    const TMatrix& getTransform() const { return m_tm; }
    Vehicle* getVehicle() const { return m_vehicle; }
};
