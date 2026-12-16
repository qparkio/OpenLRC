// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/TireTracks.h
// Authentic reconstruction from lada.exe (VA: 0x004cd000 - 0x004cf000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <vector>
#include <string>

// ============================================================================
// TireTrackPoint - Single Discretized Skidmark Segment
// ============================================================================
struct TireTrackPoint {
    Point3 posLeft;
    Point3 posRight;
    Point3 normal;
    float  alpha;
    float  uCoord;
    float  timestamp;

    TireTrackPoint() : alpha(1.0f), uCoord(0.0f), timestamp(0.0f) {}
};

// ============================================================================
// TireTrackRibbon - Continuous Strip of Skid Marks from a Single Wheel
// ============================================================================
struct TireTrackRibbon {
    std::vector<TireTrackPoint> points;
    bool active;
    float accumulatedLength;

    TireTrackRibbon() : active(false), accumulatedLength(0.0f) {}
};

// ============================================================================
// TireTracks - Wheel Skidmark and Ground Contact Trace Renderer
// ============================================================================
class TireTracks {
public:
    TireTracks();
    virtual ~TireTracks();

    // Initialization & Shader Binding (0x004cd399)
    virtual bool init(int max_vertices = 512, const char* texture_name = "tires_default");
    virtual void release();

    // Configuration Loading
    bool load(const DataBlock& blk);

    // Frame Update & Vertex Generation
    virtual void update(float dt);
    virtual void render();

    // Wheel Skidmark Emission
    void addTrackSegment(int wheel_idx, const Point3& contact_pos, const Point3& ground_normal,
                         const Point3& wheel_forward, float slip_ratio, float width);
    void endTrackSegment(int wheel_idx);

    // Parameters
    float getWidth() const { return trackWidth; }
    float getLength() const { return maxTrackLength; }
    int   getMaxTrackCount() const { return maxTrackCount; }

protected:
    float criticalAngle;    // Min slip angle to begin skid trace
    float trackWidth;       // Default track width
    float maxTrackLength;   // Max continuous ribbon length
    int   maxTrackCount;    // Max active track ribbons
    float maxVisibleDist;   // Distance culling limit
    float spacing;          // Min distance between emitted track vertices
    int   vertexCapacity;   // Total vertex buffer size (> 32)
    std::string textureName;

    std::vector<TireTrackRibbon> ribbons;
};
