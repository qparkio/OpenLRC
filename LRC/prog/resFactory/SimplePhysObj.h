// ============================================================================
// LRC Engine - Simple Physics Object Resource Factory
// Original File: LRC\prog\resFactory\SimplePhysObj.h
// Virtual Address Range: 0x00547A9B - 0x00552ED1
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

// ----------------------------------------------------------------------------
// SimplePhysObject Sub-Part Record
// ----------------------------------------------------------------------------
struct SimplePhysPart {
    int         id;
    std::string name;
    BBox3       box;
    TMatrix     tm;
    float       mass;
    bool        isBasePart;

    SimplePhysPart()
        : id(0)
        , mass(10.0f)
        , isBasePart(false)
    {
        tm.identity();
        box = BBox3(Point3(-0.5f, -0.5f, -0.5f), Point3(0.5f, 0.5f, 0.5f));
    }
};

// ----------------------------------------------------------------------------
// SimplePhysObject - Destructible / Interactive Environment Object
// ----------------------------------------------------------------------------
class SimplePhysObject {
public:
    struct Loader {
        static bool load_base_part(SimplePhysObject* obj, const char* name);
        static bool add_part(SimplePhysObject* obj, int partIndex, const char* partName);
    };

    std::string                 m_resName;
    TMatrix                     m_tm;
    Point3                      m_velocity;
    Point3                      m_angVelocity;
    BBox3                       m_boundingBox;
    float                       m_mass;
    float                       m_groundEffectNear;
    float                       m_groundEffectFar;
    int                         m_lodsPresent;
    bool                        m_active;
    std::vector<SimplePhysPart> m_parts;

    SimplePhysObject();
    virtual ~SimplePhysObject();

    virtual bool load(const char* resName);
    virtual void update(float dt);
    virtual void render();
    virtual void reset();
    virtual void onCollision(const Point3& hitPos, const Point3& impulse);

    void setTransform(const TMatrix& tm) { m_tm = tm; }
    const TMatrix& getTransform() const { return m_tm; }
    void setVelocity(const Point3& vel) { m_velocity = vel; }
    const Point3& getVelocity() const { return m_velocity; }
};
