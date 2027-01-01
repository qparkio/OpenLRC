// RFF traffic geometry. Native evidence: GameTraffic_orig.dll
// 10023110/100218f0/10021df0/1001fa90 (reader), 10002920 (spline knots),
// 10025ba0 (loaded lane spline), 1002e9d0/100242f0 (outgoing connections).
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

struct Vector2D { float x, z; };
struct Vector3D { float x, y, z; };

// Open, uniform, clamped cubic B-spline using ALL serialized control points.
// Four points are the Bezier special case. p remains a compatibility fallback
// for small synthetic callers; loaded geometry always uses SetControlPoints.
class BSpline2 {
public:
    Vector2D p[4] = {};
    void SetControlPoints(const std::vector<Vector2D>& points);
    const std::vector<Vector2D>& GetControlPoints() const { return m_points; }
    Vector2D Evaluate(float t) const;
    Vector2D Tangent(float t) const;
    float Length() const;
    float DistanceToParameter(float distance) const;
    float ParameterToDistance(float t) const;
    Vector2D BoundsMin() const;
    Vector2D BoundsMax() const;

private:
    Vector2D Derivative(float t) const;
    std::vector<Vector2D> m_points;
    double Speed(float t) const;
    float Integrate(float begin, float end) const;
    std::vector<float> m_knots;
    float m_length = 0;
    Vector2D m_min = {}, m_max = {};
};

struct AIRoad;

struct AIBSplineLane {
    std::string roadName;
    std::string laneName;
    int laneIndex = 0;
    float speedLimit = 16.6f;
    BSpline2 spline;
    float lengthMeters = 50.0f;
    float length = 50.0f; // compatibility alias
    bool enabled = true;
    bool junction = false;
    AIRoad* owner = nullptr; // Borrowed: stable road vector storage after load/swap.
    bool trafficBlocked = false; // Signal policy, separate from lane availability.
    float trafficStopDistance = 0.0f; // Metres from this lane start to stop line.
    std::vector<AIBSplineLane*> SameDirectionNeighbours() const;
    float startY = 0.0f, endY = 0.0f;
    // Ordered native-compatible candidates. An empty list is a real dead end;
    // callers must stop or retain the entity, never wrap to this lane's start.
    std::vector<AIBSplineLane*> nextLanes;

    float DistanceToParameter(float meters) const { return spline.DistanceToParameter(meters); }
    float ParameterToDistance(float t) const { return spline.ParameterToDistance(t); }
    Vector3D Evaluate3D(float t) const {
        t = std::max(0.0f, std::min(1.0f, t));
        const Vector2D point = spline.Evaluate(t);
        // RFF stores XZ curve points; this is only a raycast seed, not terrain.
        return { point.x, (1.0f - t) * startY + t * endY, point.z };
    }
    Vector3D GetPointAtDistance(float meters) const { return Evaluate3D(DistanceToParameter(meters)); }
    Vector3D GetTangentAtDistance(float meters) const {
        const Vector2D tangent = spline.Tangent(DistanceToParameter(meters));
        return { tangent.x, 0.0f, tangent.z };
    }
};

// Both serialized owner kinds have lanes; normal roads additionally have two
// owner names and a signed direction split. Unknown fields remain raw bits.
struct AIRoad {
    std::string name;
    float speedLimit = 16.6f;
    int numLanes = 0;
    std::string startIntersection, endIntersection; // serialized +38, +54
    Vector3D startPos = {}, endPos = {}; // serialized vectors (bounds/seeds)
    std::vector<AIBSplineLane> lanes;
    bool junction = false;
    uint32_t version = 0;
    uint32_t rawFields[5] = {};
    int32_t firstDirectionCount = 0;
    std::vector<std::pair<std::string, std::vector<std::string>>> groups;
};

// Collision-control walls use the same RFF envelope as roads, but each
// sequence is a polyline. A two-point wall is a complete, valid segment.
class TrafficWallMap {
public:
    bool Load(const std::string& path);
    bool Trace(Vector2D from, Vector2D to, Vector2D& normal, float& fraction) const;
    bool Outside(Vector2D from, Vector2D to, float range, Vector2D& normal) const;
    size_t SegmentCount() const { return m_segments.size(); }
private:
    struct Segment { Vector2D start, end, normal; };
    std::vector<Segment> m_segments;
};

class CRoadNetwork {
public:
    CRoadNetwork();
    ~CRoadNetwork();
    // Failed/truncated loads leave the previous complete network intact.
    bool LoadRoadsRFF(const std::string& rffPath);
    const std::vector<AIRoad>& GetRoads() const { return m_roads; }
    const std::vector<AIRoad>& GetJunctions() const { return m_junctions; }
    size_t GetLaneCount() const { return m_allLanes.size(); }
    const std::vector<AIBSplineLane*>& GetAllLanes() const { return m_allLanes; }
    // Native population selection activates complete intersecting Road owners,
    // not individual curve points inside a hard player-centred distance ring.
    // Returned geometry can extend far beyond radius; caller handles camera
    // visibility and entity lifetime after selecting an actual spawn point.
    std::vector<AIBSplineLane*> GetPopulationLanes(const Vector3D& center, float radius) const;
    AIBSplineLane* FindNearestLane(const Vector3D& pos, float maxDist, float* outDist = nullptr);
    AIBSplineLane* FindLaneInRange(const Vector3D& center, float minDist, float maxDist, float* outT = nullptr);

private:
    std::vector<AIRoad> m_roads, m_junctions;
    std::vector<AIBSplineLane*> m_allLanes;
};
