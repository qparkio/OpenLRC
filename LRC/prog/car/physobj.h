// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/physobj.h
// Authentic reconstruction from lada.exe (VA: 0x00473000 - 0x0048f000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "part.h"
#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <vector>
#include <string>

// ============================================================================
// PhysContactInfo - Collision Impact Description
// ============================================================================
struct PhysContactInfo {
    Point3 contactPoint;
    Point3 contactNormal;
    Point3 impulse;
    float  penetration;
    float  otherMass;
    bool   isStaticWorld;

    PhysContactInfo()
        : contactPoint(0.0f, 0.0f, 0.0f),
          contactNormal(0.0f, 1.0f, 0.0f),
          impulse(0.0f, 0.0f, 0.0f),
          penetration(0.0f),
          otherMass(0.0f),
          isStaticWorld(false)
    {}
};

// ============================================================================
// BasePhysObj - Physical Rigid Body Entity with Modular Mesh Nodes & Damage
// Reconstructed from LRC/prog/car/physobj.cpp (0x00473000 - 0x0048f000)
// ============================================================================
class BasePhysObj {
public:
    BasePhysObj();
    virtual ~BasePhysObj();

    // Lifecycle & Physical Scene Binding (0x00473632)
    virtual void add();
    virtual void remove();
    virtual void reset();

    // Node & Helper Processing (0x00473ac6)
    virtual void loadnode(const DataBlock& blk);
    virtual void add_part(CarPart* part);
    virtual void proc_pthelpers();

    // Collision & Deformation Damage Simulation (0x00475833, 0x00479377)
    virtual void onContact(const PhysContactInfo& contact);
    virtual void applyDamage(float damage, const Point3& world_hit_pos);

    // Physics State Accessors
    const Point3& getPosition() const { return position; }
    const Point3& getVelocity() const { return velocity; }
    const Point3& getAngularVelocity() const { return angularVelocity; }
    const TMatrix& getTransform() const { return transform; }
    float getMass() const { return mass; }
    float getTotalDamage() const { return totalDamage; }
    float getHealth() const { return health; }

    void setTransform(const TMatrix& tm);
    void setVelocity(const Point3& vel) { velocity = vel; }
    void applyImpulse(const Point3& imp, const Point3& world_pos);

    // Modular Parts
    int getPartCount() const { return (int)parts.size(); }
    CarPart* getPart(int idx);
    const CarPart* getPart(int idx) const;

protected:
    TMatrix positionMatrix;
    TMatrix transform;
    Point3  position;
    Point3  velocity;
    Point3  angularVelocity;
    Point3  centerOfMass;

    float   mass;
    float   health;
    float   totalDamage;
    float   humanDamageMult;

    std::vector<CarPart*> parts;
};
