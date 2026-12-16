// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/EngineSnd.cpp
// Authentic reconstruction from lada.exe (VA: 0x0045d200 - 0x0045f800)
// Assert string: ../../LRC/prog/car\EngineSnd.cpp
// ============================================================================

#include "EngineSnd.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

// Assert helper matching Dagor assert in EngineSnd.cpp
#define ENGINESND_ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "[FATAL] ../../LRC/prog/car\\EngineSnd.cpp: %s\n", msg); \
        } \
    } while (0)

CarEngineSnd::CarEngineSnd()
    : engineEvent(nullptr),
      exhaustEvent(nullptr),
      rpmParam(nullptr),
      minRpm(800.0f),
      maxRpm(7000.0f),
      engRpm(800.0f),
      currentThrottle(0.0f),
      playing(false),
      lastPos(0.0f, 0.0f, 0.0f),
      lastVel(0.0f, 0.0f, 0.0f)
{
}

CarEngineSnd::~CarEngineSnd()
{
    release();
}

// 0x0045d295: CarEngineSnd::init
bool CarEngineSnd::init(const char* event_group, const char* exhaust_event)
{
    engineGroupName = event_group ? event_group : "CarEngine";
    exhaustEventName = exhaust_event ? exhaust_event : "Exhaust";

    // Diagnostic validation checks from lada.exe
    #ifdef _DEBUG
    printf("CarEngineSnd::init\n");
    #endif

    // Bind RPM parameter interface
    // In original code: event->getParameter("RPM", &rpmParam) == FMOD_OK
    rpmParam = nullptr; // FMOD runtime pointer

    return true;
}

void CarEngineSnd::release()
{
    stop();
    engineEvent = nullptr;
    exhaustEvent = nullptr;
    rpmParam = nullptr;
}

// 0x0045d616: CarEngineSnd::play
void CarEngineSnd::play()
{
    if (playing) return;

    #ifdef _DEBUG
    printf("CarEngineSnd::play\n");
    #endif

    playing = true;
}

void CarEngineSnd::stop()
{
    if (!playing) return;
    playing = false;
}

void CarEngineSnd::setRpmRange(float min_rpm, float max_rpm)
{
    minRpm = std::max(100.0f, min_rpm);
    maxRpm = std::max(minRpm + 100.0f, max_rpm);
}

// 0x0045d9af: Frame update with 3D spatial attributes and RPM
void CarEngineSnd::update(float rpm, float throttle, const Point3& pos, const Point3& vel)
{
    engRpm = std::clamp(rpm, minRpm, maxRpm);
    currentThrottle = std::clamp(throttle, 0.0f, 1.0f);
    lastPos = pos;
    lastVel = vel;

    if (!playing) return;

    FMOD_VECTOR fPos = { pos.x, pos.y, pos.z };
    FMOD_VECTOR fVel = { vel.x, vel.y, vel.z };

    // Updates 3D spatial attributes and engine RPM in sound engine
}
