// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: AI Subsystem
// File: LRC/prog/ai/NewRoad.h
// Authentic reconstruction from lada.exe (VA: 0x0043c6ec - 0x0044a721)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "Road.h"
#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <vector>
#include <string>

// Forward declarations
class NewRoad;

// ============================================================================
// RoadVertex - Spatial Junction in the Road Graph
// Native vertex size: 72 bytes (0x48) in lada.exe
// ============================================================================
struct RoadVertex {
    Point3 pos;                             // 3D world coordinates
    int index;                              // Vertex array index
    std::vector<int> incident_segments;     // Incoming segment IDs
    std::vector<int> outgoing_segments;     // Outgoing segment IDs

    RoadVertex() : pos(0.0f, 0.0f, 0.0f), index(-1) {}
    RoadVertex(const Point3& p, int idx) : pos(p), index(idx) {}
};

// ============================================================================
// CheckpointInfo - Race Waypoint and Timing Trigger
// Loaded from cp_race / checkpoint BLK blocks
// ============================================================================
struct CheckpointInfo {
    std::string name;       // Checkpoint identifier ("cp", "checkpoint", etc.)
    Point3 pos;             // Spatial trigger position
    int bound_vertex;       // Road vertex bound to this checkpoint
    int segment_idx;        // Road segment index
    float track_dist;       // Total distance along track spline
    float timeout;          // Max allowable time to reach from previous cp
    bool passed;            // Runtime flag

    CheckpointInfo()
        : pos(0.0f, 0.0f, 0.0f),
          bound_vertex(-1),
          segment_idx(-1),
          track_dist(0.0f),
          timeout(30.0f),
          passed(false)
    {}
};

// ============================================================================
// TrackRoute - Contiguous Sequence of Segments Representing the Race Track
// ============================================================================
struct TrackRoute {
    std::vector<int>   segment_ids;
    std::vector<float> cumulative_dists;
    float total_length;

    TrackRoute() : total_length(0.0f) {}

    void clear() {
        segment_ids.clear();
        cumulative_dists.clear();
        total_length = 0.0f;
    }
};

// ============================================================================
// NewRoad - Track Graph and Checkpoint Management System
// Reconstructed from LRC/prog/ai/NewRoad.cpp (0x0043c6ec - 0x0044a721)
// ============================================================================
class NewRoad {
public:
    NewRoad(Road* roadInstance = nullptr);
    virtual ~NewRoad();

    // Singleton Accessor (matches static road_graph pointer in lada.exe)
    static NewRoad* getInstance();
    static void setInstance(NewRoad* inst);

    // Initialization & Data Loading
    bool load(const char* track_file);
    bool loadCheckpoints(const DataBlock& blk);
    void buildGraph();
    void bindCheckpointsToVertices();
    void reset();

    // Graph & Spatial Queries
    int findNearestVertex(const Point3& pos, float max_dist = 50.0f) const;
    int findNearestSegment(const Point3& pos, float& out_t) const;
    Point3 evaluatePosition(int segment_idx, float t) const;
    Point3 evaluateTangent(int segment_idx, float t) const;

    // Track Distance Evaluation
    float getTrackDistance(const Point3& pos) const;
    float getTrackDistance(int vertex_idx) const;
    float getTotalTrackLength() const { return mainRoute.total_length; }

    // Checkpoint Management
    int getCheckpointCount() const { return (int)checkpoints.size(); }
    const CheckpointInfo* getCheckpoint(int idx) const;
    int getCurrentCheckpointIndex() const { return currentCheckpoint; }
    bool checkCheckpointPassed(const Point3& car_pos, float radius = 10.0f);
    void resetCheckpoints();

    // Vertex & Route Accessors
    int getVertexCount() const { return (int)vertices.size(); }
    const RoadVertex* getVertex(int idx) const;
    const TrackRoute& getMainRoute() const { return mainRoute; }
    Road* getRoad() const { return road; }

protected:
    static NewRoad* s_instance;

    Road* road;
    std::vector<RoadVertex>     vertices;
    std::vector<CheckpointInfo> checkpoints;
    TrackRoute                  mainRoute;

    float defaultTimeout;
    int   currentCheckpoint;
    Point3 startPosition;
};
