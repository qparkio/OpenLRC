// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/EngineSnd.h
// Authentic reconstruction from lada.exe (VA: 0x0045d200 - 0x0045f800)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <string>

// FMOD vector type matching FMOD 3/Ex SDK used by LRC
struct FMOD_VECTOR {
    float x;
    float y;
    float z;
};

// Forward declaration of FMOD event interface
struct FMOD_EVENT;
struct FMOD_EVENTPARAMETER;

// ============================================================================
// CarEngineSnd - Vehicle Audio Processor (FMOD Integration)
// ============================================================================
class CarEngineSnd {
public:
    CarEngineSnd();
    virtual ~CarEngineSnd();

    // Initialization & Event Binding (0x0045d295)
    virtual bool init(const char* event_group = "CarEngine", const char* exhaust_event = "Exhaust");
    virtual void release();

    // Playback & Frame Update (0x0045d616)
    virtual void play();
    virtual void stop();
    virtual void update(float rpm, float throttle, const Point3& pos, const Point3& vel);

    // Parameter Configuration
    void setRpmRange(float min_rpm, float max_rpm);
    float getMinRpm() const { return minRpm; }
    float getMaxRpm() const { return maxRpm; }
    float getCurrentRpm() const { return engRpm; }
    bool isPlaying() const { return playing; }

protected:
    std::string engineGroupName;
    std::string exhaustEventName;

    FMOD_EVENT*          engineEvent;
    FMOD_EVENT*          exhaustEvent;
    FMOD_EVENTPARAMETER* rpmParam;

    float minRpm;
    float maxRpm;
    float engRpm;
    float currentThrottle;
    bool  playing;

    Point3 lastPos;
    Point3 lastVel;
};
