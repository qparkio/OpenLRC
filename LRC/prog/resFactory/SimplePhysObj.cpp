// ============================================================================
// LRC Engine - Simple Physics Object Resource Factory Implementation
// Original File: LRC\prog\resFactory\SimplePhysObj.cpp
// Virtual Address Range: 0x00547A9B - 0x00552ED1
// ============================================================================

#include "SimplePhysObj.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

// ============================================================================
// SimplePhysObject::Loader Implementation
// ============================================================================

bool SimplePhysObject::Loader::load_base_part(SimplePhysObject* obj, const char* name)
{
    if (!obj || !name) return false;

    SimplePhysPart part;
    part.id = 0;
    part.name = name;
    part.isBasePart = true;
    part.mass = obj->m_mass * 0.7f;
    obj->m_parts.push_back(part);
    return true;
}

bool SimplePhysObject::Loader::add_part(SimplePhysObject* obj, int partIndex, const char* partName)
{
    if (!obj || partIndex < 0) {
        return false;
    }

    SimplePhysPart part;
    part.id = partIndex;
    part.name = partName ? partName : "sub_part";
    part.isBasePart = false;
    part.mass = 5.0f;
    obj->m_parts.push_back(part);
    return true;
}

// ============================================================================
// SimplePhysObject Implementation
// ============================================================================

SimplePhysObject::SimplePhysObject()
    : m_mass(50.0f)
    , m_groundEffectNear(0.5f)
    , m_groundEffectFar(2.0f)
    , m_lodsPresent(1)
    , m_active(true)
{
    m_tm.identity();
    m_velocity = Point3(0.0f, 0.0f, 0.0f);
    m_angVelocity = Point3(0.0f, 0.0f, 0.0f);
    m_boundingBox = BBox3(Point3(-0.5f, 0.0f, -0.5f), Point3(0.5f, 1.2f, 0.5f));
}

SimplePhysObject::~SimplePhysObject()
{
    m_parts.clear();
}

bool SimplePhysObject::load(const char* resName)
{
    if (!resName) return false;
    m_resName = resName;

    // Verify LOD 0 presence
    if (m_lodsPresent <= 0) {
        printf("object <%s> has not LOD 0 (lods_present=%d)!\n", resName, m_lodsPresent);
        return false;
    }

    Loader::load_base_part(this, resName);
    return true;
}

void SimplePhysObject::update(float dt)
{
    if (!m_active) return;

    // Apply linear velocity
    m_tm.m[3] = m_tm.m[3] + m_velocity * dt;

    // Apply gravity and damping
    if (m_tm.m[3].y > 0.0f) {
        m_velocity.y -= 9.81f * dt;
    } else {
        m_tm.m[3].y = 0.0f;
        m_velocity.y = 0.0f;
        m_velocity.x *= 0.9f;
        m_velocity.z *= 0.9f;
    }
}

void SimplePhysObject::render()
{
    if (!m_active) return;
}

void SimplePhysObject::reset()
{
    m_tm.identity();
    m_velocity = Point3(0.0f, 0.0f, 0.0f);
    m_angVelocity = Point3(0.0f, 0.0f, 0.0f);
    m_active = true;
}

void SimplePhysObject::onCollision(const Point3& hitPos, const Point3& impulse)
{
    (void)hitPos;
    m_velocity = m_velocity + impulse * (1.0f / m_mass);
}
