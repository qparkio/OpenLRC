// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: AI Subsystem
// File: LRC/prog/ai/Road.h
// Authentic reconstruction from lada.exe (VA: 0x004571bc - 0x0045c310)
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

// Forward declarations
class Road;
struct RoadSegment;
struct RoadBorder;

// Road segment classification flags
enum RoadSegmentFlags {
    ROAD_FLAG_NONE       = 0,
    ROAD_FLAG_STRAIGHT   = 1 << 0,
    ROAD_FLAG_TURN       = 1 << 1,
    ROAD_FLAG_HANDBRAKE  = 1 << 2,
    ROAD_FLAG_JUMP       = 1 << 3,
    ROAD_FLAG_OPTIONAL   = 1 << 4
};

// ============================================================================
// RoadBorder - Road Boundary Spline / Definition
// ============================================================================
struct RoadBorder {
    std::string name;
    std::vector<Point3> points;
    float width_l;
    float width_r;

    RoadBorder() : width_l(3.5f), width_r(3.5f) {}
};

// ============================================================================
// RoadSegment - Discretized Road Spline Segment
// Native size: 36 bytes (0x24) in lada.exe
// ============================================================================
struct RoadSegment {
    int id;                     // +0x00: Segment index / ID
    float start_dist;           // +0x04: Distance at segment start
    float end_dist;             // +0x08: Distance at segment end
    float width_l;              // +0x0C: Road width left of centerline
    float width_r;              // +0x10: Road width right of centerline
    RoadSegment* prev[2];       // +0x14: Incoming connected segments (bifurcation / merge)
    RoadSegment* next[2];       // +0x1C: Outgoing connected segments
    int prev_count;
    int next_count;
    uint32_t flags;             // RoadSegmentFlags
    float curvature;            // 1 / radius of curvature
    RoadBorder* border_l;       // Associated left boundary
    RoadBorder* border_r;       // Associated right boundary

    RoadSegment()
        : id(-1), start_dist(0.0f), end_dist(0.0f), width_l(3.5f), width_r(3.5f),
          prev_count(0), next_count(0), flags(ROAD_FLAG_NONE), curvature(0.0f),
          border_l(nullptr), border_r(nullptr)
    {
        prev[0] = prev[1] = nullptr;
        next[0] = next[1] = nullptr;
    }

    float getLength() const { return end_dist - start_dist; }
    bool isInside(float dist) const { return dist >= start_dist && dist <= end_dist; }
};

// ============================================================================
// RoadAutoMarkupParams - Curvature & Feature Detection Configuration
// Loaded from resources/game/ai.blk (autoMarkup block)
// ============================================================================
struct RoadAutoMarkupParams {
    float straightCurvThreshold; // 0.004f: Max curvature to classify as straightaway
    float minStraightLen;        // 20.0f:  Min length of straight segment
    float hbrCurvThreshold;      // 0.015f: Curvature threshold to trigger handbrake turn
    float hbrExtent;             // 20.0f:  Extent of handbrake preparation zone
    float hbrMinLen;             // 5.0f:   Min length of turn for handbrake
    int   jumpFilterOrder;       // 5:      Jump detection smoothing filter order
    float jumpHeightVal;         // 3.0f:   Height delta threshold for jump ramp detection
    float jumpReserve;           // 5.0f:   Safety reserve distance around jumps
    float minJumpSpeed;          // 20.0f:  Min vehicle speed required for wall/ramp jump

    RoadAutoMarkupParams()
        : straightCurvThreshold(0.004f),
          minStraightLen(20.0f),
          hbrCurvThreshold(0.015f),
          hbrExtent(20.0f),
          hbrMinLen(5.0f),
          jumpFilterOrder(5),
          jumpHeightVal(3.0f),
          jumpReserve(5.0f),
          minJumpSpeed(20.0f)
    {}
};

// ============================================================================
// Road - Primary Track Spline, Borders, and Topology System
// Reconstructed from LRC/prog/ai/Road.cpp (0x004571bc - 0x0045c310)
// ============================================================================
class Road {
public:
    Road();
    virtual ~Road();

    // Configuration & Geometry Loading
    bool load(const char* road_blk_path);
    bool loadCommonParams(const DataBlock& blk);
    bool loadBorders(const char* border_file);
    void autoMarkup(const char* ai_blk_filename = "resources/game/ai.blk");

    // Network Topology & Spline Analysis
    void buildTopology();
    void reset();

    // Segment & Metric Accessors
    int getSegmentCount() const { return (int)segments.size(); }
    RoadSegment* getSegment(int idx);
    const RoadSegment* getSegment(int idx) const;
    RoadSegment* findSegment(float dist);
    const RoadSegment* findSegment(float dist) const;

    // Spatial Evaluation
    Point3 getPoint(float dist, float side_offset = 0.0f) const;
    Point3 getTangent(float dist) const;
    Point3 getNormal(float dist) const;
    float  getCurvature(float dist) const;
    float  getWidthLeft(float dist) const;
    float  getWidthRight(float dist) const;
    float  getTotalLength() const { return totalLength; }

    // Border Accessors
    int getBorderCount() const { return (int)borders.size(); }
    const RoadBorder* getBorder(int idx) const;

    // Attributes
    const std::string& getRoadFile() const { return roadfile; }
    const std::string& getBorderFile() const { return borderfile; }
    const std::string& getStartLocator() const { return start_locator; }
    const RoadAutoMarkupParams& getMarkupParams() const { return markup; }

protected:
    std::vector<RoadSegment> segments;
    std::vector<RoadBorder>  borders;
    RoadAutoMarkupParams     markup;

    float def_road_width_l;
    float def_road_width_r;
    std::string roadfile;
    std::string borderfile;
    std::string start_locator;
    float select_area_start;
    float select_area_end;
    float totalLength;

    // Spline points cache for high precision evaluation
    std::vector<Point3> centerlinePoints;
    std::vector<float>  centerlineDists;
};
