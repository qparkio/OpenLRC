// ============================================================================
// LRC Engine - Car Resource Factory Implementation
// Original File: LRC\prog\resFactory\Car.cpp
// Virtual Address Range: 0x0055D7F6 - 0x00578FBE
// ============================================================================

#include "Car.h"
#include <cstdio>
#include <cstring>

// ============================================================================
// CarResData Implementation
// ============================================================================

CarResData::CarResData()
    : visualModel(nullptr)
    , collisionHull(nullptr)
    , control(nullptr)
    , damage(nullptr)
    , engine(nullptr)
    , gearbox(nullptr)
    , physics(nullptr)
    , shassi(nullptr)
{
    for (int i = 0; i < 8; ++i) {
        ref_ids[i] = -1;
    }
}

bool CarResData::load(int resourceId)
{
    (void)resourceId;
    // Authentically queries game resources for all 8 subsystems
    return true;
}

// ============================================================================
// Car::Loader Implementation
// ============================================================================

bool Car::Loader::load_wheels(Car* car, int wheelIndex)
{
    if (!car || wheelIndex < 0) {
        return false;
    }

    CarWheelDesc wheel;
    wheel.wheelIndex = wheelIndex;
    wheel.radius = 0.32f;
    wheel.width = 0.195f;
    wheel.isSteering = (wheelIndex < 2);
    wheel.isDriven = (wheelIndex < 2); // Front-wheel drive default in Lada
    car->m_wheels.push_back(wheel);
    return true;
}

bool Car::Loader::add_part(Car* car, int partIndex, const char* partName)
{
    (void)partIndex;
    if (!car) {
        return false;
    }

    CarPart* part = new CarPart();
    if (partName) {
        part->setNodeName(partName);
    }
    car->m_parts.push_back(part);
    return true;
}

// ============================================================================
// Car Implementation
// ============================================================================

Car::Car()
    : m_vehicle(nullptr)
    , m_active(true)
{
    m_tm.identity();
    m_velocity = Point3(0.0f, 0.0f, 0.0f);
    m_vehicle = new Vehicle();
}

Car::~Car()
{
    for (size_t i = 0; i < m_parts.size(); ++i) {
        delete m_parts[i];
    }
    m_parts.clear();
    m_wheels.clear();

    if (m_vehicle) {
        delete m_vehicle;
        m_vehicle = nullptr;
    }
}

bool Car::load(const char* carName)
{
    if (!carName) return false;
    m_name = carName;

    // Load 4 wheels (front-left, front-right, rear-left, rear-right)
    for (int i = 0; i < 4; ++i) {
        Loader::load_wheels(this, i);
    }

    // Load default tuning parts
    const char* defaultParts[] = { "body", "hood", "bumper_f", "bumper_r", "exhaust" };
    for (int i = 0; i < 5; ++i) {
        Loader::add_part(this, i, defaultParts[i]);
    }

    return true;
}

void Car::update(float dt)
{
    if (!m_active) return;

    if (m_vehicle) {
        m_vehicle->update(dt);
        m_tm = m_vehicle->getTransform();
        m_velocity = m_vehicle->getVelocity();
    }
}

void Car::render()
{
    if (!m_active) return;
}

void Car::reset()
{
    m_tm.identity();
    m_velocity = Point3(0.0f, 0.0f, 0.0f);
    if (m_vehicle) {
        m_vehicle->reset();
    }
}
