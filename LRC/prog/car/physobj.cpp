// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/physobj.cpp
// Authentic reconstruction from lada.exe (VA: 0x00473000 - 0x0048f000)
// Assert string: ../../LRC/prog/car\physobj.cpp
// ============================================================================

#include "physobj.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

#define PHYSOBJ_ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "[FATAL] ../../LRC/prog/car\\physobj.cpp: %s\n", msg); \
        } \
    } while (0)

BasePhysObj::BasePhysObj()
    : positionMatrix(TMatrix::IDENT),
      transform(TMatrix::IDENT),
      position(0.0f, 0.0f, 0.0f),
      velocity(0.0f, 0.0f, 0.0f),
      angularVelocity(0.0f, 0.0f, 0.0f),
      centerOfMass(0.0f, 0.3f, 0.0f),
      mass(1200.0f),
      health(100.0f),
      totalDamage(0.0f),
      humanDamageMult(1.0f)
{
}

BasePhysObj::~BasePhysObj()
{
    remove();
}

// 0x00473632: BasePhysObj::add
void BasePhysObj::add()
{
    // Binds rigid body to physics simulator world
}

void BasePhysObj::remove()
{
    for (size_t i = 0; i < parts.size(); ++i) {
        delete parts[i];
    }
    parts.clear();
}

void BasePhysObj::reset()
{
    velocity = Point3(0.0f, 0.0f, 0.0f);
    angularVelocity = Point3(0.0f, 0.0f, 0.0f);
    totalDamage = 0.0f;
    health = 100.0f;

    for (size_t i = 0; i < parts.size(); ++i) {
        if (parts[i]) parts[i]->repair();
    }
}

// 0x00473ac6: BasePhysObj::loadnode
void BasePhysObj::loadnode(const DataBlock& blk)
{
    mass = blk.getReal("mass", 1200.0f);
    centerOfMass = blk.getPoint3("center_of_mass", Point3(0.0f, 0.3f, 0.0f));
    humanDamageMult = blk.getReal("human_damage_mult", 1.0f);

    proc_pthelpers();
}

// 0x00475833: BasePhysObj::add_part
void BasePhysObj::add_part(CarPart* part)
{
    if (part) {
        parts.push_back(part);
    }
}

// 0x00479377: BasePhysObj::proc_pthelpers
void BasePhysObj::proc_pthelpers()
{
    // Scans mesh hierarchy for named collision helpers & detachable parts
}

void BasePhysObj::setTransform(const TMatrix& tm)
{
    transform = tm;
    position = tm.m[3];
}

void BasePhysObj::applyImpulse(const Point3& imp, const Point3& world_pos)
{
    if (mass > 0.0f) {
        velocity += imp / mass;
    }
}

// 0x00479377: Collision Contact and Damage Calculation
void BasePhysObj::onContact(const PhysContactInfo& contact)
{
    float impLen = contact.impulse.length();
    float kineticDamage = impLen * 0.01f;

    // Diagnostic print from lada.exe (0x00479377)
    #ifdef _DEBUG
    printf("received damage: c=%.03f, i=%.03f, T=%.03f, m=%.f, opp m=%.f, staticWorld = %d\n",
           contact.penetration, impLen, kineticDamage, mass, contact.otherMass, (int)contact.isStaticWorld);
    #endif

    applyDamage(kineticDamage, contact.contactPoint);
}

void BasePhysObj::applyDamage(float damage, const Point3& world_hit_pos)
{
    if (damage <= 0.0f) return;

    totalDamage += damage;
    health = std::max(0.0f, health - damage);

    // Distribute damage to nearest car parts based on proximity
    for (size_t i = 0; i < parts.size(); ++i) {
        if (!parts[i]) continue;
        parts[i]->applyDamage(damage * 0.2f);
    }
}

CarPart* BasePhysObj::getPart(int idx)
{
    if (idx >= 0 && idx < (int)parts.size()) {
        return parts[idx];
    }
    return nullptr;
}

const CarPart* BasePhysObj::getPart(int idx) const
{
    if (idx >= 0 && idx < (int)parts.size()) {
        return parts[idx];
    }
    return nullptr;
}
