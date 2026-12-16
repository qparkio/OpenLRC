// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/vehicle.h
// Authentic reconstruction from lada.exe (VA: 0x0048f000 - 0x004ad000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "physobj.h"
#include "EngineSnd.h"
#include "carfx.h"
#include "TireTracks.h"
#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <vector>
#include <string>

// ============================================================================
// WheelData - Per-Wheel Kinematics, Suspension & Tire Friction
// ============================================================================
struct WheelData {
    Point3 localPos;
    Point3 contactPoint;
    Point3 groundNormal;
    float  radius;
    float  width;
    float  suspensionRest;
    float  suspensionLength;
    float  springK;             // "sprk"
    float  dampingK;
    float  maxSprOfs;           // "maxsprofs"
    float  steerAngle;          // Wheel steering angle
    float  rotationAngle;       // Wheel spin angle around axle
    float  angularVelocity;     // Wheel angular velocity
    float  slipRatio;           // Longitudinal slip
    float  slipAngle;           // Lateral slip angle
    float  axialFricMul;        // "wheel_axial_fric_mul"
    bool   hasGroundContact;

    WheelData()
        : localPos(0.0f, 0.0f, 0.0f),
          contactPoint(0.0f, 0.0f, 0.0f),
          groundNormal(0.0f, 1.0f, 0.0f),
          radius(0.32f),
          width(0.22f),
          suspensionRest(0.35f),
          suspensionLength(0.35f),
          springK(35000.0f),
          dampingK(2500.0f),
          maxSprOfs(0.15f),
          steerAngle(0.0f),
          rotationAngle(0.0f),
          angularVelocity(0.0f),
          slipRatio(0.0f),
          slipAngle(0.0f),
          axialFricMul(1.0f),
          hasGroundContact(false)
    {}
};

// ============================================================================
// DriftControlParams - Arcade Drift Assistance System
// ============================================================================
struct DriftControlParams {
    bool  enable;               // "ctrl_drift_enable"
    float sideSpeed;            // "ctrl_drift_sidespeed"
    float wheelAng;             // "ctrl_drift_wheelang"
    float wvelFallTo;           // "ctrl_drift_wvel_fall_to"
    float fricK;                // "ctrl_drift_fric_k"
    float returnK;              // "ctrl_drift_return_k"
    float gasFactor;            // "ctrl_drift_gasfactor"
    float maxWorldImpulse;      // "ctrl_drift_max_world_impulse"

    DriftControlParams()
        : enable(true),
          sideSpeed(10.0f),
          wheelAng(25.0f * (M_PI / 180.0f)),
          wvelFallTo(0.5f),
          fricK(0.8f),
          returnK(1.5f),
          gasFactor(1.2f),
          maxWorldImpulse(5000.0f)
    {}
};

// ============================================================================
// DrivetrainParams - Engine Torque Curves, Gearing, and Brakes
// ============================================================================
struct DrivetrainParams {
    float idleRpm;
    float maxRpm;
    float maxTorque;            // N*m
    int   gearCount;
    std::vector<float> gearRatios;
    float finalDriveRatio;
    float reverseRatio;
    float brakeTorque;
    float handbrakeTorque;

    DrivetrainParams()
        : idleRpm(850.0f),
          maxRpm(6800.0f),
          maxTorque(180.0f),
          gearCount(5),
          finalDriveRatio(3.9f),
          reverseRatio(3.5f),
          brakeTorque(1500.0f),
          handbrakeTorque(2500.0f)
    {
        gearRatios = { 3.636f, 1.95f, 1.357f, 0.941f, 0.784f };
    }
};

// ============================================================================
// Vehicle - Primary Vehicle Physics, Engine, and Driving Simulation
// Reconstructed from LRC/prog/car/vehicle.cpp (0x0048f000 - 0x004ad000)
// ============================================================================
class Vehicle : public BasePhysObj {
public:
    Vehicle();
    virtual ~Vehicle();

    // Lifecycle & Configuration
    virtual bool load(const DataBlock& blk);
    virtual void reset() override;
    virtual void update(float dt);

    // Player & AI Control Inputs
    void setThrottle(float th) { throttle = std::clamp(th, 0.0f, 1.0f); }
    void setBrake(float br) { brake = std::clamp(br, 0.0f, 1.0f); }
    void setSteer(float st) { steer = std::clamp(st, -1.0f, 1.0f); }
    void setHandbrake(bool hb) { handbrake = hb; }
    void setNitro(bool n) { nitro = n; }
    void shiftGear(int g);

    // Drivetrain & Kinematics Queries
    float getRpm() const { return rpm; }
    float getSpeedKmh() const { return velocity.length() * 3.6f; }
    int   getCurrentGear() const { return currentGear; }
    float getThrottle() const { return throttle; }
    float getBrake() const { return brake; }
    float getSteer() const { return steer; }
    bool  isDrifting() const { return inDrift; }

    // Wheels & Attached Subsystems
    int getWheelCount() const { return (int)wheels.size(); }
    WheelData* getWheel(int idx);
    CarEngineSnd* getEngineSnd() { return &engineSnd; }
    BaseAttachedFX* getAttachedFX() { return &attachedFX; }
    TireTracks* getTireTracks() { return tireTracks; }
    void setTireTracks(TireTracks* tt) { tireTracks = tt; }

protected:
    void updateEngineAndTransmission(float dt);
    void updateSuspensionAndWheels(float dt);
    void updateDriftAssistance(float dt);

    DrivetrainParams   drivetrain;
    DriftControlParams driftParams;

    float throttle;
    float brake;
    float steer;
    bool  handbrake;
    bool  nitro;
    int   currentGear; // -1: Reverse, 0: Neutral, 1..N: Forward gears

    float rpm;
    float clutchEngagement;
    bool  inDrift;

    std::vector<WheelData> wheels;

    CarEngineSnd   engineSnd;
    BaseAttachedFX attachedFX;
    TireTracks*    tireTracks;
};
