// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/place.cpp
// Authentic reconstruction from lada.exe (VA: 0x004ad000 - 0x004c5000)
// Assert string: ../../LRC/prog/car\place.cpp
// ============================================================================

#include "place.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

CMcarctrl::CMcarctrl()
    : currentMode(CAM_TPS),
      currentCamPos(0.0f, 2.0f, -5.0f),
      currentTargetPos(0.0f, 1.0f, 0.0f),
      camVelocity(0.0f, 0.0f, 0.0f),
      currentFov(75.0f),
      initialized(false)
{
    // Setup default presets
    // 1. TPS
    presets[CAM_TPS].camPosOffset = Point3(0.0f, 1.8f, -4.5f);
    presets[CAM_TPS].targetPosOffset = Point3(0.0f, 1.0f, 2.0f);
    presets[CAM_TPS].fov = 75.0f;

    // 2. FPS Cockpit
    presets[CAM_FPS].camPosOffset = Point3(-0.35f, 1.15f, 0.15f);
    presets[CAM_FPS].targetPosOffset = Point3(-0.35f, 1.15f, 5.0f);
    presets[CAM_FPS].fov = 68.0f;

    // 3. TPS Back
    presets[CAM_TPS_BACK].camPosOffset = Point3(0.0f, 1.8f, 4.5f);
    presets[CAM_TPS_BACK].targetPosOffset = Point3(0.0f, 1.0f, -2.0f);
    presets[CAM_TPS_BACK].fov = 75.0f;

    // 4. FPS Back
    presets[CAM_FPS_BACK].camPosOffset = Point3(-0.35f, 1.15f, 0.15f);
    presets[CAM_FPS_BACK].targetPosOffset = Point3(-0.35f, 1.15f, -5.0f);
    presets[CAM_FPS_BACK].fov = 68.0f;

    // 5. Chase
    presets[CAM_CHASE].camPosOffset = Point3(0.0f, 3.0f, -7.0f);
    presets[CAM_CHASE].targetPosOffset = Point3(0.0f, 1.0f, 3.0f);
    presets[CAM_CHASE].fov = 80.0f;
}

CMcarctrl::~CMcarctrl()
{
}

// 0x004ade42: CMcarctrl::init_camera
void CMcarctrl::init_camera()
{
    #ifdef _DEBUG
    printf("CMcarctrl::init_camera\n");
    #endif

    initialized = true;
}

void CMcarctrl::reset()
{
    camVelocity = Point3(0.0f, 0.0f, 0.0f);
    initialized = false;
}

bool CMcarctrl::load(const DataBlock& blk)
{
    const DataBlock* camBlk = blk.getBlockByName("control");
    if (!camBlk) camBlk = &blk;

    // Load TPS preset
    const DataBlock* tpsBlk = camBlk->getBlockByName("tps");
    if (tpsBlk) {
        presets[CAM_TPS].camPosOffset    = tpsBlk->getPoint3("campos", presets[CAM_TPS].camPosOffset);
        presets[CAM_TPS].targetPosOffset = tpsBlk->getPoint3("targpos", presets[CAM_TPS].targetPosOffset);
        presets[CAM_TPS].fov             = tpsBlk->getReal("fov", 75.0f);
        presets[CAM_TPS].nitroFov        = tpsBlk->getReal("nitro_fov", 90.0f);
    }

    // Load FPS preset
    const DataBlock* fpsBlk = camBlk->getBlockByName("fps");
    if (fpsBlk) {
        presets[CAM_FPS].camPosOffset    = fpsBlk->getPoint3("campos", presets[CAM_FPS].camPosOffset);
        presets[CAM_FPS].targetPosOffset = fpsBlk->getPoint3("targpos", presets[CAM_FPS].targetPosOffset);
        presets[CAM_FPS].fov             = fpsBlk->getReal("fov", 68.0f);
    }

    init_camera();
    return true;
}

void CMcarctrl::setCameraMode(CarCameraMode mode)
{
    if (mode >= 0 && mode < CAM_MODE_COUNT) {
        currentMode = mode;
    }
}

void CMcarctrl::toggleNextMode()
{
    int next = ((int)currentMode + 1) % CAM_MODE_COUNT;
    setCameraMode((CarCameraMode)next);
}

void CMcarctrl::update(float dt, const TMatrix& vehicle_tm, const Point3& vehicle_vel, bool nitro_active)
{
    if (dt <= 0.0f) return;

    const CameraPreset& p = presets[currentMode];

    Point3 vPos = vehicle_tm.m[3];
    Point3 vFwd = vehicle_tm.m[2];
    Point3 vUp  = vehicle_tm.m[1];
    Point3 vRight = vehicle_tm.m[0];

    vFwd.normalize();
    vUp.normalize();
    vRight.normalize();

    // Target position in world space
    Point3 idealTarget = vPos + vRight * p.targetPosOffset.x + vUp * p.targetPosOffset.y + vFwd * p.targetPosOffset.z;
    Point3 idealCam    = vPos + vRight * p.camPosOffset.x + vUp * p.camPosOffset.y + vFwd * p.camPosOffset.z;

    // Spring damping smoothing
    if (!initialized) {
        currentCamPos = idealCam;
        currentTargetPos = idealTarget;
        initialized = true;
    } else {
        Point3 camDiff = idealCam - currentCamPos;
        camVelocity += camDiff * (p.linearSpring * dt);
        camVelocity -= camVelocity * (p.vFric * dt);
        currentCamPos += camVelocity * dt;

        currentTargetPos += (idealTarget - currentTargetPos) * (15.0f * dt);
    }

    // Dynamic FOV adjustment during nitro boost
    float targetFov = nitro_active ? p.nitroFov : p.fov;
    currentFov += (targetFov - currentFov) * (8.0f * dt);
}

TMatrix CMcarctrl::getViewMatrix() const
{
    Point3 fwd = currentTargetPos - currentCamPos;
    fwd.normalize();
    Point3 up(0.0f, 1.0f, 0.0f);
    Point3 right = Point3::cross(up, fwd);
    right.normalize();
    up = Point3::cross(fwd, right);
    up.normalize();

    TMatrix tm;
    tm.m[0] = right;
    tm.m[1] = up;
    tm.m[2] = fwd;
    tm.m[3] = currentCamPos;

    return tm;
}
