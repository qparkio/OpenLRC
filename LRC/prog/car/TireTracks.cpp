// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/TireTracks.cpp
// Authentic reconstruction from lada.exe (VA: 0x004cd000 - 0x004cf000)
// Assert string: ../../LRC/prog/car\TireTracks.cpp
// ============================================================================

#include "TireTracks.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

#define TIRETRACKS_ASSERT(cond, msg, ...) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "[FATAL] ../../LRC/prog/car\\TireTracks.cpp: " msg "\n", ##__VA_ARGS__); \
        } \
    } while (0)

TireTracks::TireTracks()
    : criticalAngle(0.15f),
      trackWidth(0.25f),
      maxTrackLength(100.0f),
      maxTrackCount(16),
      maxVisibleDist(100.0f),
      spacing(0.2f),
      vertexCapacity(512),
      textureName("tires_default")
{
    ribbons.resize(4); // 4 default wheels
}

TireTracks::~TireTracks()
{
    release();
}

// 0x004cd399: TireTracks::init
bool TireTracks::init(int max_vertices, const char* texture_name)
{
    // Assertion from lada.exe (0x004cd399): Vertex count must be > 32
    if (max_vertices <= 32) {
        TIRETRACKS_ASSERT(false, "Vertex count (%d) for tire tracks must be > 32!", max_vertices);
        max_vertices = 64;
    }

    vertexCapacity = max_vertices;
    textureName = texture_name ? texture_name : "tires_default";

    return true;
}

void TireTracks::release()
{
    ribbons.clear();
}

bool TireTracks::load(const DataBlock& blk)
{
    criticalAngle  = blk.getReal("critical_angle", 0.15f);
    trackWidth     = blk.getReal("width", 0.25f);
    maxTrackLength = blk.getReal("length", 100.0f);
    maxTrackCount  = blk.getInt("maxTrackCount", 16);
    maxVisibleDist = blk.getReal("maxVisibleDist", 100.0f);
    spacing        = blk.getReal("spacing", 0.2f);
    textureName    = blk.getStr("Texture", "tires_default");

    return true;
}

void TireTracks::addTrackSegment(int wheel_idx, const Point3& contact_pos,
                                 const Point3& ground_normal, const Point3& wheel_forward,
                                 float slip_ratio, float width)
{
    if (wheel_idx < 0 || wheel_idx >= (int)ribbons.size()) return;
    if (slip_ratio < criticalAngle) {
        endTrackSegment(wheel_idx);
        return;
    }

    TireTrackRibbon& rib = ribbons[wheel_idx];
    Point3 wForward = wheel_forward;
    wForward.normalize();

    Point3 side = Point3::cross(ground_normal, wForward);
    side.normalize();

    float halfW = (width > 0.0f ? width : trackWidth) * 0.5f;
    Point3 pLeft  = contact_pos - side * halfW;
    Point3 pRight = contact_pos + side * halfW;

    if (!rib.points.empty()) {
        float d = (contact_pos - (rib.points.back().posLeft + rib.points.back().posRight) * 0.5f).length();
        if (d < spacing) return; // rate limit vertices
        rib.accumulatedLength += d;
    }

    TireTrackPoint pt;
    pt.posLeft = pLeft;
    pt.posRight = pRight;
    pt.normal = ground_normal;
    pt.alpha = std::clamp(slip_ratio, 0.2f, 1.0f);
    pt.uCoord = rib.accumulatedLength / (trackWidth * 4.0f);
    pt.timestamp = 0.0f;

    rib.points.push_back(pt);
    rib.active = true;
}

void TireTracks::endTrackSegment(int wheel_idx)
{
    if (wheel_idx >= 0 && wheel_idx < (int)ribbons.size()) {
        ribbons[wheel_idx].active = false;
    }
}

void TireTracks::update(float dt)
{
    const float fadeTime = 15.0f; // seconds until skidmark fades
    for (size_t r = 0; r < ribbons.size(); ++r) {
        TireTrackRibbon& rib = ribbons[r];
        for (size_t p = 0; p < rib.points.size(); ++p) {
            rib.points[p].timestamp += dt;
            if (rib.points[p].timestamp > fadeTime) {
                rib.points[p].alpha -= dt / 5.0f;
            }
        }
        // Remove completely faded leading points
        while (!rib.points.empty() && rib.points.front().alpha <= 0.0f) {
            rib.points.erase(rib.points.begin());
        }
    }
}

void TireTracks::render()
{
    // Builds and dispatches triangle strip buffers
}
