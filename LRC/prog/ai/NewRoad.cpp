// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: AI Subsystem
// File: LRC/prog/ai/NewRoad.cpp
// Authentic reconstruction from lada.exe (VA: 0x0043c6ec - 0x0044a721)
// Assert string: ../../LRC/prog/ai/NewRoad.cpp
// ============================================================================

#include "NewRoad.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

NewRoad* NewRoad::s_instance = nullptr;

NewRoad* NewRoad::getInstance()
{
    return s_instance;
}

void NewRoad::setInstance(NewRoad* inst)
{
    s_instance = inst;
}

NewRoad::NewRoad(Road* roadInstance)
    : road(roadInstance),
      defaultTimeout(30.0f),
      currentCheckpoint(0),
      startPosition(0.0f, 0.0f, 0.0f)
{
    if (!s_instance) {
        s_instance = this;
    }
}

NewRoad::~NewRoad()
{
    if (s_instance == this) {
        s_instance = nullptr;
    }
    reset();
}

void NewRoad::reset()
{
    vertices.clear();
    checkpoints.clear();
    mainRoute.clear();
    currentCheckpoint = 0;
}

// 0x0043e6a8: Load checkpoint blocks from DataBlock (cp_race / settings)
bool NewRoad::loadCheckpoints(const DataBlock& blk)
{
    checkpoints.clear();

    const DataBlock* cpRaceBlk = blk.getBlockByName("cp_race");
    if (!cpRaceBlk) {
        cpRaceBlk = blk.getBlockByName("checkpoint");
    }
    if (!cpRaceBlk) {
        cpRaceBlk = &blk;
    }

    int totalCpInBlock = cpRaceBlk->blockCount();
    int foundCp = 0;

    for (int i = 0; i < totalCpInBlock; ++i) {
        const DataBlock* cpBlk = cpRaceBlk->getBlock(i);
        if (!cpBlk) continue;

        CheckpointInfo cp;
        cp.name = cpBlk->getName();
        cp.pos = cpBlk->getPoint3("pos", Point3(0.0f, 0.0f, 0.0f));
        cp.timeout = cpBlk->getReal("timeout", defaultTimeout);
        cp.segment_idx = cpBlk->getInt("segment", -1);
        cp.bound_vertex = -1;
        cp.track_dist = 0.0f;
        cp.passed = false;

        checkpoints.push_back(cp);
        foundCp++;
    }

    // Diagnostic print from lada.exe (0x0043f119)
    printf("found %d checkpoints of %d\n", foundCp, totalCpInBlock);

    return !checkpoints.empty();
}

// 0x0043f224 & 0x0044102c: Build road vertices graph and sequence route
void NewRoad::buildGraph()
{
    vertices.clear();
    mainRoute.clear();

    if (!road || road->getSegmentCount() == 0) {
        return;
    }

    int segCount = road->getSegmentCount();

    // 1. Create vertices for all segment endpoints
    for (int i = 0; i < segCount; ++i) {
        RoadSegment* seg = road->getSegment(i);
        if (!seg) continue;

        Point3 p0 = road->getPoint(seg->start_dist);
        Point3 p1 = road->getPoint(seg->end_dist);

        // Find or create vertex for p0
        int v0 = -1;
        for (size_t v = 0; v < vertices.size(); ++v) {
            if ((vertices[v].pos - p0).lengthSq() < 0.25f) {
                v0 = (int)v;
                break;
            }
        }
        if (v0 == -1) {
            v0 = (int)vertices.size();
            vertices.push_back(RoadVertex(p0, v0));
        }

        // Find or create vertex for p1
        int v1 = -1;
        for (size_t v = 0; v < vertices.size(); ++v) {
            if ((vertices[v].pos - p1).lengthSq() < 0.25f) {
                v1 = (int)v;
                break;
            }
        }
        if (v1 == -1) {
            v1 = (int)vertices.size();
            vertices.push_back(RoadVertex(p1, v1));
        }

        // Link segment into vertices
        vertices[v0].outgoing_segments.push_back(i);
        vertices[v1].incident_segments.push_back(i);

        // Diagnostic validation print (0x0044102c / 0x00442ad0)
        // "v0 = %d, v1 = %d, p0 = {%.1f,%.1f,%.1f}, p1 = {%.1f,%.1f,%.1f}"
        #ifdef _DEBUG
        printf("v0 = %d, v1 = %d, p0 = {%.1f,%.1f,%.1f}, p1 = {%.1f,%.1f,%.1f}\n",
               v0, v1, p0.x, p0.y, p0.z, p1.x, p1.y, p1.z);
        #endif

        float segLen = seg->getLength();
        // Diagnostic from lada.exe (0x00440205)
        #ifdef _DEBUG
        printf("segment length = %f\n", segLen);
        #endif

        mainRoute.segment_ids.push_back(i);
        mainRoute.cumulative_dists.push_back(mainRoute.total_length);
        mainRoute.total_length += segLen;
    }

    // 2. Bind checkpoints to vertices and validate no duplicate vertices bound
    bindCheckpointsToVertices();
}

// 0x00440a10 & 0x00440fae: Bind checkpoints to nearest graph vertices
void NewRoad::bindCheckpointsToVertices()
{
    if (vertices.empty()) return;

    for (size_t i = 0; i < checkpoints.size(); ++i) {
        CheckpointInfo& cp = checkpoints[i];
        cp.bound_vertex = findNearestVertex(cp.pos, 100.0f);
        if (cp.bound_vertex >= 0) {
            cp.track_dist = getTrackDistance(cp.bound_vertex);
        }
    }

    // Duplicate checkpoint binding validation check (0x00440fae)
    // "Checkpoints at {%.f, %.f, %f} and {%.f, %.f, %.f} are bound to the same vertex %d: {%.f, %.f, %.f}"
    for (size_t i = 0; i < checkpoints.size(); ++i) {
        for (size_t j = i + 1; j < checkpoints.size(); ++j) {
            if (checkpoints[i].bound_vertex >= 0 &&
                checkpoints[i].bound_vertex == checkpoints[j].bound_vertex)
            {
                int vIdx = checkpoints[i].bound_vertex;
                Point3 vp = vertices[vIdx].pos;
                Point3 p0 = checkpoints[i].pos;
                Point3 p1 = checkpoints[j].pos;
                printf("Checkpoints at {%.f, %.f, %.f} and {%.f, %.f, %.f} are bound to the same vertex %d: {%.f, %.f, %.f}\n",
                       p0.x, p0.y, p0.z, p1.x, p1.y, p1.z, vIdx, vp.x, vp.y, vp.z);
            }
        }
    }
}

// 0x004434ac: Full track loading from track configuration
bool NewRoad::load(const char* track_file)
{
    if (!track_file || !*track_file) {
        return false;
    }

    reset();

    DataBlock blk;
    if (!blk.load(track_file)) {
        return false;
    }

    // Load track settings and start position
    const DataBlock* settingsBlk = blk.getBlockByName("settings");
    if (settingsBlk) {
        startPosition = settingsBlk->getPoint3("start", Point3(0.0f, 0.0f, 0.0f));
        defaultTimeout = settingsBlk->getReal("timeout", 30.0f);
    }

    // Load checkpoints
    loadCheckpoints(blk);

    // Build the vertex connectivity graph
    buildGraph();

    return true;
}

int NewRoad::findNearestVertex(const Point3& pos, float max_dist) const
{
    int bestIdx = -1;
    float bestDistSq = max_dist * max_dist;

    for (size_t i = 0; i < vertices.size(); ++i) {
        float dSq = (vertices[i].pos - pos).lengthSq();
        if (dSq < bestDistSq) {
            bestDistSq = dSq;
            bestIdx = (int)i;
        }
    }

    return bestIdx;
}

int NewRoad::findNearestSegment(const Point3& pos, float& out_t) const
{
    out_t = 0.0f;
    if (!road || road->getSegmentCount() == 0) {
        return -1;
    }

    int bestSeg = 0;
    float bestDistSq = 1e9f;

    for (int i = 0; i < road->getSegmentCount(); ++i) {
        RoadSegment* seg = road->getSegment(i);
        if (!seg) continue;

        Point3 p0 = road->getPoint(seg->start_dist);
        Point3 p1 = road->getPoint(seg->end_dist);

        Point3 dir = p1 - p0;
        float lenSq = dir.lengthSq();
        float t = 0.0f;
        if (lenSq > 1e-4f) {
            t = Point3::dot(pos - p0, dir) / lenSq;
            t = std::clamp(t, 0.0f, 1.0f);
        }

        Point3 closest = p0 + dir * t;
        float dSq = (pos - closest).lengthSq();
        if (dSq < bestDistSq) {
            bestDistSq = dSq;
            bestSeg = i;
            out_t = t;
        }
    }

    return bestSeg;
}

Point3 NewRoad::evaluatePosition(int segment_idx, float t) const
{
    if (!road) return Point3(0.0f, 0.0f, 0.0f);
    RoadSegment* seg = road->getSegment(segment_idx);
    if (!seg) return Point3(0.0f, 0.0f, 0.0f);

    float dist = seg->start_dist + (seg->end_dist - seg->start_dist) * std::clamp(t, 0.0f, 1.0f);
    return road->getPoint(dist);
}

Point3 NewRoad::evaluateTangent(int segment_idx, float t) const
{
    if (!road) return Point3(1.0f, 0.0f, 0.0f);
    RoadSegment* seg = road->getSegment(segment_idx);
    if (!seg) return Point3(1.0f, 0.0f, 0.0f);

    float dist = seg->start_dist + (seg->end_dist - seg->start_dist) * std::clamp(t, 0.0f, 1.0f);
    return road->getTangent(dist);
}

float NewRoad::getTrackDistance(const Point3& pos) const
{
    float t = 0.0f;
    int segIdx = findNearestSegment(pos, t);
    if (segIdx < 0 || !road) return 0.0f;

    RoadSegment* seg = road->getSegment(segIdx);
    if (!seg) return 0.0f;

    return seg->start_dist + (seg->end_dist - seg->start_dist) * t;
}

float NewRoad::getTrackDistance(int vertex_idx) const
{
    if (vertex_idx < 0 || vertex_idx >= (int)vertices.size()) {
        return 0.0f;
    }
    return getTrackDistance(vertices[vertex_idx].pos);
}

const CheckpointInfo* NewRoad::getCheckpoint(int idx) const
{
    if (idx >= 0 && idx < (int)checkpoints.size()) {
        return &checkpoints[idx];
    }
    return nullptr;
}

const RoadVertex* NewRoad::getVertex(int idx) const
{
    if (idx >= 0 && idx < (int)vertices.size()) {
        return &vertices[idx];
    }
    return nullptr;
}

bool NewRoad::checkCheckpointPassed(const Point3& car_pos, float radius)
{
    if (checkpoints.empty()) return false;
    if (currentCheckpoint >= (int)checkpoints.size()) return false;

    CheckpointInfo& cp = checkpoints[currentCheckpoint];
    float dSq = (car_pos - cp.pos).lengthSq();
    if (dSq <= radius * radius) {
        cp.passed = true;
        currentCheckpoint++;
        return true;
    }

    return false;
}

void NewRoad::resetCheckpoints()
{
    currentCheckpoint = 0;
    for (size_t i = 0; i < checkpoints.size(); ++i) {
        checkpoints[i].passed = false;
    }
}
