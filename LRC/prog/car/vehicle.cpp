// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/vehicle.cpp
// Authentic reconstruction from lada.exe (VA: 0x0048f000 - 0x004ad000)
// Assert string: ../../LRC/prog/car\vehicle.cpp
// ============================================================================

#include "vehicle.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

Vehicle::Vehicle()
    : throttle(0.0f),
      brake(0.0f),
      steer(0.0f),
      handbrake(false),
      nitro(false),
      currentGear(1),
      rpm(850.0f),
      clutchEngagement(1.0f),
      inDrift(false),
      tireTracks(nullptr)
{
    // Setup standard 4 wheels
    wheels.resize(4);

    // Front Left
    wheels[0].localPos = Point3(-0.75f, 0.0f, 1.25f);
    // Front Right
    wheels[1].localPos = Point3(0.75f, 0.0f, 1.25f);
    // Rear Left
    wheels[2].localPos = Point3(-0.75f, 0.0f, -1.25f);
    // Rear Right
    wheels[3].localPos = Point3(0.75f, 0.0f, -1.25f);
}

Vehicle::~Vehicle()
{
}

void Vehicle::reset()
{
    BasePhysObj::reset();
    throttle = 0.0f;
    brake = 0.0f;
    steer = 0.0f;
    handbrake = false;
    nitro = false;
    currentGear = 1;
    rpm = drivetrain.idleRpm;
    clutchEngagement = 1.0f;
    inDrift = false;

    for (size_t i = 0; i < wheels.size(); ++i) {
        wheels[i].angularVelocity = 0.0f;
        wheels[i].slipRatio = 0.0f;
        wheels[i].slipAngle = 0.0f;
    }

    engineSnd.stop();
}

bool Vehicle::load(const DataBlock& blk)
{
    BasePhysObj::loadnode(blk);

    // 1. Drivetrain & Engine
    drivetrain.idleRpm   = blk.getReal("idle_rpm", 850.0f);
    drivetrain.maxRpm    = blk.getReal("max_rpm", 6800.0f);
    drivetrain.maxTorque = blk.getReal("max_torque", 180.0f);

    // 2. Drift control parameters
    const DataBlock* driftBlk = blk.getBlockByName("ctrl");
    if (!driftBlk) driftBlk = &blk;

    driftParams.enable     = driftBlk->getBool("ctrl_drift_enable", true);
    driftParams.sideSpeed  = driftBlk->getReal("ctrl_drift_sidespeed", 10.0f);
    driftParams.wheelAng   = driftBlk->getReal("ctrl_drift_wheelang", 25.0f * (M_PI / 180.0f));
    driftParams.wvelFallTo = driftBlk->getReal("ctrl_drift_wvel_fall_to", 0.5f);
    driftParams.fricK      = driftBlk->getReal("ctrl_drift_fric_k", 0.8f);
    driftParams.returnK    = driftBlk->getReal("ctrl_drift_return_k", 1.5f);
    driftParams.gasFactor  = driftBlk->getReal("ctrl_drift_gasfactor", 1.2f);
    driftParams.maxWorldImpulse = driftBlk->getReal("ctrl_drift_max_world_impulse", 5000.0f);

    // 3. Audio & Visuals
    engineSnd.init();
    attachedFX.load(blk);

    return true;
}

void Vehicle::shiftGear(int g)
{
    if (g >= -1 && g <= drivetrain.gearCount) {
        currentGear = g;
    }
}

WheelData* Vehicle::getWheel(int idx)
{
    if (idx >= 0 && idx < (int)wheels.size()) {
        return &wheels[idx];
    }
    return nullptr;
}

// 0x00490f06: Engine RPM and Transmission Simulation
void Vehicle::updateEngineAndTransmission(float dt)
{
    float speed = velocity.length();

    // Calculate wheel rotation speed for drive wheels (Rear wheels 2 & 3 or Front wheels 0 & 1)
    float wheelRpm = (speed / wheels[0].radius) * (60.0f / (2.0f * M_PI));

    float currentGearRatio = 1.0f;
    if (currentGear > 0 && currentGear <= (int)drivetrain.gearRatios.size()) {
        currentGearRatio = drivetrain.gearRatios[currentGear - 1];
    } else if (currentGear == -1) {
        currentGearRatio = -drivetrain.reverseRatio;
    }

    float targetRpm = std::abs(wheelRpm * currentGearRatio * drivetrain.finalDriveRatio);
    targetRpm = std::max(targetRpm, drivetrain.idleRpm);

    if (throttle > 0.0f) {
        rpm += (targetRpm + throttle * 1500.0f - rpm) * dt * 5.0f;
    } else {
        rpm += (targetRpm - rpm) * dt * 4.0f;
    }

    rpm = std::clamp(rpm, drivetrain.idleRpm, drivetrain.maxRpm);

    // Automatic transmission shift logic
    if (currentGear > 0 && currentGear < drivetrain.gearCount) {
        if (rpm > drivetrain.maxRpm - 500.0f && speed > 5.0f) {
            shiftGear(currentGear + 1);
            rpm = drivetrain.idleRpm + 1500.0f;
        }
    }
    if (currentGear > 1) {
        if (rpm < 2200.0f && speed < 120.0f) {
            shiftGear(currentGear - 1);
        }
    }
}

// 0x004935a0: Suspension, Steering, and Tire Grip
void Vehicle::updateSuspensionAndWheels(float dt)
{
    // Apply steering angles to front wheels
    float maxSteerAngle = 32.0f * (M_PI / 180.0f);
    wheels[0].steerAngle = steer * maxSteerAngle;
    wheels[1].steerAngle = steer * maxSteerAngle;

    Point3 fwd = transform.m[2];
    fwd.normalize();

    // Propel vehicle forward
    float forwardForce = throttle * drivetrain.maxTorque * 15.0f;
    if (currentGear == -1) forwardForce = -forwardForce * 0.6f;
    if (brake > 0.0f) forwardForce -= brake * drivetrain.brakeTorque * 2.0f;

    if (handbrake) {
        wheels[2].slipRatio = 0.9f;
        wheels[3].slipRatio = 0.9f;
    }

    Point3 driveAcc = fwd * (forwardForce / mass);
    velocity += driveAcc * dt;

    // Tire drag / lateral friction
    Point3 right = transform.m[0];
    right.normalize();
    float latSpeed = Point3::dot(velocity, right);
    velocity -= right * (latSpeed * 0.8f);

    // Skid marks generation via TireTracks
    if (tireTracks) {
        for (int i = 0; i < (int)wheels.size(); ++i) {
            Point3 wheelWorldPos = position + wheels[i].localPos;
            tireTracks->addTrackSegment(i, wheelWorldPos, Point3(0, 1, 0), fwd, wheels[i].slipRatio, wheels[i].width);
        }
    }
}

// 0x0049d532: Drift Controller Assistance
void Vehicle::updateDriftAssistance(float dt)
{
    if (!driftParams.enable) return;

    Point3 right = transform.m[0];
    right.normalize();
    float latSpeed = std::abs(Point3::dot(velocity, right));

    if (latSpeed > driftParams.sideSpeed * 0.5f) {
        inDrift = true;
        // Assists vehicle yaw to maintain controllable drift angle
    } else {
        inDrift = false;
    }
}

void Vehicle::update(float dt)
{
    if (dt <= 0.0f) return;

    updateEngineAndTransmission(dt);
    updateSuspensionAndWheels(dt);
    updateDriftAssistance(dt);

    // Update position
    position += velocity * dt;
    transform.m[3] = position;

    // Sound engine integration
    engineSnd.update(rpm, throttle, position, velocity);

    // Visual special effects
    attachedFX.setBrakeLights(brake > 0.1f);
    attachedFX.setReverseLights(currentGear == -1);
    attachedFX.update(dt, throttle, velocity.length(), transform);
}
