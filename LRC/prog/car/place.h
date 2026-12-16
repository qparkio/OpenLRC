// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/place.h
// Authentic reconstruction from lada.exe (VA: 0x004ad000 - 0x004c5000)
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

// Camera View Mode
enum CarCameraMode {
    CAM_TPS = 0,         // Third Person View (Behind car)
    CAM_FPS,             // First Person Interior Cockpit View
    CAM_TPS_BACK,        // Third Person Reverse View
    CAM_FPS_BACK,        // First Person Reverse View
    CAM_CHASE,           // Distant Chase Camera
    CAM_FIXED,           // Fixed Replay Track Camera
    CAM_MODE_COUNT
};

// ============================================================================
// CameraPreset - Parameters for a Single Camera Mode
// ============================================================================
struct CameraPreset {
    Point3 camPosOffset;      // Offset relative to vehicle
    Point3 targetPosOffset;   // Target point offset relative to vehicle
    float  fov;               // Field of View in degrees
    float  linearSpring;      // Spring damping constant
    float  vFric;             // Velocity friction damping
    float  turnRotK;          // Camera yaw lag during turns
    float  collRadius;        // Collision sphere radius for clipping
    float  nitroFov;          // Expanded FOV during nitro boost

    CameraPreset()
        : camPosOffset(0.0f, 1.8f, -4.5f),
          targetPosOffset(0.0f, 1.0f, 1.5f),
          fov(75.0f),
          linearSpring(12.0f),
          vFric(5.0f),
          turnRotK(0.8f),
          collRadius(0.3f),
          nitroFov(90.0f)
    {}
};

// ============================================================================
// CMcarctrl - Vehicle Camera & View Controller System
// Reconstructed from LRC/prog/car/place.cpp (0x004ad000 - 0x004c5000)
// ============================================================================
class CMcarctrl {
public:
    CMcarctrl();
    virtual ~CMcarctrl();

    // Configuration Loading
    virtual bool load(const DataBlock& blk);
    virtual void init_camera();
    virtual void reset();

    // View Mode Switching
    void setCameraMode(CarCameraMode mode);
    CarCameraMode getCameraMode() const { return currentMode; }
    void toggleNextMode();

    // Frame Update
    virtual void update(float dt, const TMatrix& vehicle_tm, const Point3& vehicle_vel, bool nitro_active);

    // Camera Transforms & View Matrices
    const Point3& getCameraPosition() const { return currentCamPos; }
    const Point3& getTargetPosition() const { return currentTargetPos; }
    float getFov() const { return currentFov; }
    TMatrix getViewMatrix() const;

protected:
    CarCameraMode currentMode;
    CameraPreset  presets[CAM_MODE_COUNT];

    Point3  currentCamPos;
    Point3  currentTargetPos;
    Point3  camVelocity;
    float   currentFov;

    bool    initialized;
};
