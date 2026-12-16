#include "RoadNetwork.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <limits>
#include <stdexcept>
#include <cstdlib>

namespace {
float Clamp01(float t) {
    if (!std::isfinite(t)) return 0.0f;
    return std::max(0.0f, std::min(1.0f, t));
}
float Distance(Vector2D a, Vector2D b) {
    return std::hypot(a.x - b.x, a.z - b.z);
}
Vector2D DeBoor(float t, int degree, const std::vector<Vector2D>& points,
               const std::vector<float>& knots) {
    t = Clamp01(t);
    if (t == 0.0f) return points.front();
    if (t == 1.0f) return points.back();
    const int n = static_cast<int>(points.size());
    int span = static_cast<int>(std::upper_bound(knots.begin(), knots.end(), t) - knots.begin()) - 1;
    span = std::max(degree, std::min(n - 1, span));
    // Native curve degree is three, so no per-frame heap allocation is needed.
    Vector2D d[4] = {};
    for (int j = 0; j <= degree; ++j) d[j] = points[span - degree + j];
    for (int r = 1; r <= degree; ++r) {
        for (int j = degree; j >= r; --j) {
            const int i = span - degree + j;
            const float denominator = knots[i + degree - r + 1] - knots[i];
            const float alpha = denominator > 0.0f ? (t - knots[i]) / denominator : 0.0f;
            d[j] = { (1.0f - alpha) * d[j - 1].x + alpha * d[j].x,
                     (1.0f - alpha) * d[j - 1].z + alpha * d[j].z };
        }
    }
    return d[degree];
}
float InterpolateTable(float query, const std::vector<float>& keys, const std::vector<float>& values) {
    if (query <= keys.front()) return values.front();
    if (query >= keys.back()) return values.back();
    const size_t hi = static_cast<size_t>(std::upper_bound(keys.begin(), keys.end(), query) - keys.begin());
    const float fraction = (query - keys[hi - 1]) / (keys[hi] - keys[hi - 1]);
    return values[hi - 1] + fraction * (values[hi] - values[hi - 1]);
}
std::ifstream OpenTrafficFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        char modulePath[MAX_PATH] = {};
        GetModuleFileNameA(NULL, modulePath, MAX_PATH);
        char* slash = std::strrchr(modulePath, '\\');
        if (slash) {
            *slash = '\0';
            file.clear();
            file.open(std::string(modulePath) + "\\" + path, std::ios::binary);
        }
    }
    return file;
}
class RffReader {
public:
    explicit RffReader(const std::vector<unsigned char>& bytes) : data(bytes) {}
    uint32_t U32() {
        Require(4); uint32_t value; std::memcpy(&value, data.data() + pos, 4); pos += 4; return value;
    }
    uint32_t Version() {
        const uint32_t value = U32();
        if (value > 0x7fffffff) throw std::runtime_error("negative RFF version");
        return value;
    }
    uint32_t Count(size_t minimumBytes) {
        const uint32_t count = U32();
        if (count > 100000 || count > (data.size() - pos) / minimumBytes)
            throw std::runtime_error("RFF count exceeds remaining bytes");
        return count;
    }
    float Float() {
        const uint32_t raw = U32(); float value; std::memcpy(&value, &raw, 4);
        if (!std::isfinite(value)) throw std::runtime_error("nonfinite RFF coordinate");
        return value;
    }
    std::string Name() {
        Require(1); const size_t length = data[pos++]; Require(length);
        std::string value(reinterpret_cast<const char*>(data.data() + pos), length); pos += length;
        if (value.find('\0') != std::string::npos) throw std::runtime_error("NUL in RFF name");
        return value; // Preserve CP1251 bytes; no locale-dependent transformation.
    }
    bool AtEnd() const { return pos == data.size(); }
private:
    void Require(size_t count) {
        if (count > data.size() - pos) throw std::runtime_error("truncated RFF");
    }
    const std::vector<unsigned char>& data;
    size_t pos = 0;
};
void ReadLanes(RffReader& reader, AIRoad& road) {
    const uint32_t count = reader.Count(9);
    road.numLanes = static_cast<int>(count);
    road.lanes.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        reader.Version();
        AIBSplineLane lane;
        lane.roadName = road.name;
        lane.laneName = reader.Name();
        lane.laneIndex = static_cast<int>(i);
        lane.junction = road.junction;
        const uint32_t pointCount = reader.Count(8);
        // Every shipped car/pedestrian lane has at least four control points;
        // native 10025ba0 unconditionally constructs a degree-three spline.
        if (pointCount < 4 || pointCount > 4096) throw std::runtime_error("invalid cubic RFF point count");
        std::vector<Vector2D> points;
        points.reserve(pointCount);
        for (uint32_t k = 0; k < pointCount; ++k) {
            const float x = reader.Float(); const float z = reader.Float();
            points.push_back({x, z});
        }
        lane.spline.SetControlPoints(points);
        lane.length = lane.lengthMeters = lane.spline.Length();
        if (!std::isfinite(lane.length) || lane.length < 0.001f)
            throw std::runtime_error("degenerate RFF curve");
        lane.speedLimit = road.speedLimit;
        // These owner vectors are not a road-height profile. The caller traces
        // terrain from this seed; do not use them as a physical ground surface.
        lane.startY = road.startPos.y;
        lane.endY = road.endPos.y;
        road.lanes.push_back(std::move(lane));
    }
}
void BuildConnections(std::vector<AIRoad>& roads, std::vector<AIRoad>& junctions,
                      std::vector<AIBSplineLane*>& allLanes) {
    std::map<std::string, AIRoad*> owners;
    for (auto* list : {&roads, &junctions}) {
        for (auto& road : *list) {
            if (!owners.emplace(road.name, &road).second) throw std::runtime_error("duplicate RFF owner");
            for (auto& lane : road.lanes) {
                lane.owner = &road;
                allLanes.push_back(&lane);
            }
        }
    }
    auto matches = [](const AIBSplineLane& lane, const AIBSplineLane& candidate) {
        // 10024270 -> 100241a0: different owners, exact end/start float equality.
        const Vector2D a = lane.spline.GetControlPoints().back();
        const Vector2D b = candidate.spline.GetControlPoints().front();
        return lane.roadName != candidate.roadName && a.x == b.x && a.z == b.z;
    };
    for (auto& road : roads) {
        for (auto& lane : road.lanes) {
            // 10023e08/10023ebc reverse the serialized names into +18/+1c.
            // 1002e9d0 selects +18 when ordinal < signed split, else +1c.
            const auto& name = lane.laneIndex < road.firstDirectionCount ?
                road.endIntersection : road.startIntersection;
            const auto found = owners.find(name);
            if (found == owners.end()) continue;
            for (auto& candidate : found->second->lanes)
                if (matches(lane, candidate)) lane.nextLanes.push_back(&candidate);
        }
    }
    for (auto& junction : junctions) {
        // 100242f0 walks its attached Road list and returns the first exact
        // endpoint match. Both serialized links attach a Road to a junction.
        std::vector<AIRoad*> attached;
        for (auto& road : roads)
            if (road.startIntersection == junction.name || road.endIntersection == junction.name)
                attached.push_back(&road);
        for (auto& lane : junction.lanes) {
            for (auto* road : attached) {
                for (auto& candidate : road->lanes) {
                    if (matches(lane, candidate)) { lane.nextLanes.push_back(&candidate); break; }
                }
                if (!lane.nextLanes.empty()) break;
            }
        }
    }
}
float BoxDistanceSquared(const BSpline2& spline, Vector3D point) {
    const auto lo = spline.BoundsMin(), hi = spline.BoundsMax();
    const float dx = std::max({lo.x - point.x, 0.0f, point.x - hi.x});
    const float dz = std::max({lo.z - point.z, 0.0f, point.z - hi.z});
    return dx * dx + dz * dz;
}
} // namespace

void BSpline2::SetControlPoints(const std::vector<Vector2D>& points) {
    if (points.size() < 4 || points.size() > 4096) throw std::invalid_argument("cubic spline point count");
    for (const auto& point : points)
        if (!std::isfinite(point.x) || !std::isfinite(point.z)) throw std::invalid_argument("nonfinite spline point");
    m_points = points;
    for (int i = 0; i < 4; ++i) p[i] = points[i];
    const size_t count = points.size(), spans = count - 3;
    m_knots.resize(count + 4);
    // Native 10002920: degree+1 zero knots, (i-degree)/(count-degree),
    // then degree+1 unit knots. 10025ba0: count, points, 3, false, true, false.
    const float interval = 1.0f / static_cast<float>(spans);
    for (size_t i = 0; i < m_knots.size(); ++i)
        m_knots[i] = i <= 3 ? 0.0f : i >= count ? 1.0f : (i - 3) * interval;
    m_derivativePoints.resize(count - 1);
    for (size_t i = 0; i + 1 < count; ++i) {
        const float scale = 3.0f / (m_knots[i + 4] - m_knots[i + 1]);
        m_derivativePoints[i] = {(points[i + 1].x - points[i].x) * scale,
                                 (points[i + 1].z - points[i].z) * scale};
    }
    m_derivativeKnots.assign(m_knots.begin() + 1, m_knots.end() - 1);
    m_min = m_max = points.front();
    for (const auto& point : points) {
        m_min.x = std::min(m_min.x, point.x); m_min.z = std::min(m_min.z, point.z);
        m_max.x = std::max(m_max.x, point.x); m_max.z = std::max(m_max.z, point.z);
    }
    // Integrate speed, not chords, at 64 intervals per polynomial span with
    // Simpson's rule. This is a deterministic approximation to native Romberg
    // length (10002e20/10002fb0), with a matching monotone inverse-distance LUT.
    const size_t steps = spans * 64;
    m_arcParameters.resize(steps + 1); m_arcDistances.resize(steps + 1);
    m_arcParameters[0] = m_arcDistances[0] = 0.0f;
    double distance = 0.0;
    for (size_t i = 1; i <= steps; ++i) {
        const float t0 = static_cast<float>(i - 1) / static_cast<float>(steps);
        const float t1 = static_cast<float>(i) / static_cast<float>(steps);
        const auto a = Derivative(t0), b = Derivative((t0 + t1) * 0.5f), c = Derivative(t1);
        distance += (t1 - t0) * (std::hypot(a.x, a.z) + 4.0 * std::hypot(b.x, b.z) + std::hypot(c.x, c.z)) / 6.0;
        m_arcParameters[i] = t1; m_arcDistances[i] = static_cast<float>(distance);
    }
}
Vector2D BSpline2::Evaluate(float t) const {
    t = Clamp01(t);
    if (!m_points.empty()) return DeBoor(t, 3, m_points, m_knots);
    const float u = 1.0f - t;
    const float b0 = u*u*u, b1 = 3*u*u*t, b2 = 3*u*t*t, b3 = t*t*t;
    return {b0*p[0].x+b1*p[1].x+b2*p[2].x+b3*p[3].x,
            b0*p[0].z+b1*p[1].z+b2*p[2].z+b3*p[3].z};
}
Vector2D BSpline2::Derivative(float t) const {
    t = Clamp01(t);
    if (!m_points.empty()) return DeBoor(t, 2, m_derivativePoints, m_derivativeKnots);
    const float u = 1.0f - t;
    return {3*u*u*(p[1].x-p[0].x)+6*u*t*(p[2].x-p[1].x)+3*t*t*(p[3].x-p[2].x),
            3*u*u*(p[1].z-p[0].z)+6*u*t*(p[2].z-p[1].z)+3*t*t*(p[3].z-p[2].z)};
}
Vector2D BSpline2::Tangent(float t) const {
    Vector2D direction = Derivative(t);
    float length = std::hypot(direction.x, direction.z);
    if (length < 0.00001f) {
        // Repeated end control points have a zero derivative at the endpoint.
        const Vector2D a = Evaluate(std::max(0.0f, Clamp01(t)-0.0001f));
        const Vector2D b = Evaluate(std::min(1.0f, Clamp01(t)+0.0001f));
        direction = {b.x-a.x,b.z-a.z}; length = std::hypot(direction.x,direction.z);
    }
    return length > 0.00001f ? Vector2D{direction.x/length,direction.z/length} : Vector2D{0.0f,1.0f};
}
float BSpline2::Length() const {
    if (!m_arcDistances.empty()) return m_arcDistances.back();
    BSpline2 temporary; temporary.SetControlPoints(std::vector<Vector2D>(p,p+4)); return temporary.Length();
}
float BSpline2::DistanceToParameter(float distance) const {
    if (!std::isfinite(distance)) return 0.0f;
    if (m_arcDistances.empty()) {
        BSpline2 temporary; temporary.SetControlPoints(std::vector<Vector2D>(p,p+4));
        return temporary.DistanceToParameter(distance);
    }
    return InterpolateTable(distance, m_arcDistances, m_arcParameters);
}
float BSpline2::ParameterToDistance(float t) const {
    if (m_arcParameters.empty()) {
        BSpline2 temporary; temporary.SetControlPoints(std::vector<Vector2D>(p,p+4));
        return temporary.ParameterToDistance(t);
    }
    return InterpolateTable(Clamp01(t), m_arcParameters, m_arcDistances);
}
Vector2D BSpline2::BoundsMin() const {
    if (!m_points.empty()) return m_min;
    return {std::min({p[0].x,p[1].x,p[2].x,p[3].x}),std::min({p[0].z,p[1].z,p[2].z,p[3].z})};
}
Vector2D BSpline2::BoundsMax() const {
    if (!m_points.empty()) return m_max;
    return {std::max({p[0].x,p[1].x,p[2].x,p[3].x}),std::max({p[0].z,p[1].z,p[2].z,p[3].z})};
}
CRoadNetwork::CRoadNetwork() = default;
CRoadNetwork::~CRoadNetwork() = default;

bool CRoadNetwork::LoadRoadsRFF(const std::string& path) {
    auto file = OpenTrafficFile(path);
    if (!file) return false;
    std::vector<unsigned char> data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (data.size() > 64*1024*1024) return false;
    try {
        RffReader reader(data);
        reader.Version();
        std::vector<AIRoad> roads, junctions;
        const uint32_t roadCount = reader.Count(55);
        roads.reserve(roadCount);
        for (uint32_t i = 0; i < roadCount; ++i) {
            AIRoad road;
            road.version = reader.Version(); road.name = reader.Name();
            for (int k = 0; k < 3; ++k) road.rawFields[k] = reader.U32();
            std::memcpy(&road.firstDirectionCount, &road.rawFields[2], 4);
            road.startIntersection = reader.Name(); road.endIntersection = reader.Name();
            road.startPos.x=reader.Float(); road.startPos.y=reader.Float(); road.startPos.z=reader.Float();
            road.endPos.x=reader.Float(); road.endPos.y=reader.Float(); road.endPos.z=reader.Float();
            road.rawFields[3]=reader.U32(); road.rawFields[4]=reader.U32();
            // Native loader transfers raw +30 into road+28 (maximum speed).
            float maximumSpeed; std::memcpy(&maximumSpeed,&road.rawFields[1],4);
            road.speedLimit = std::isfinite(maximumSpeed) && maximumSpeed > 0.0f ? maximumSpeed : 16.6f;
            ReadLanes(reader,road); roads.push_back(std::move(road));
        }
        const uint32_t junctionCount = reader.Count(49);
        junctions.reserve(junctionCount);
        for (uint32_t i = 0; i < junctionCount; ++i) {
            AIRoad road; road.junction=true;
            road.version=reader.Version(); road.name=reader.Name();
            road.rawFields[0]=reader.U32(); road.rawFields[1]=reader.U32();
            road.startPos.x=reader.Float(); road.startPos.y=reader.Float(); road.startPos.z=reader.Float();
            road.endPos.x=reader.Float(); road.endPos.y=reader.Float(); road.endPos.z=reader.Float();
            road.rawFields[3]=reader.U32();
            float maximumSpeed; std::memcpy(&maximumSpeed,&road.rawFields[1],4);
            road.speedLimit=std::isfinite(maximumSpeed) && maximumSpeed>0.0f ? maximumSpeed : 16.6f;
            ReadLanes(reader,road);
            const uint32_t groupCount=reader.Count(5);
            road.groups.reserve(groupCount);
            for (uint32_t g=0;g<groupCount;++g) {
                std::string name=reader.Name(); const uint32_t nameCount=reader.Count(1);
                std::vector<std::string> names; names.reserve(nameCount);
                for (uint32_t n=0;n<nameCount;++n) names.push_back(reader.Name());
                road.groups.emplace_back(std::move(name),std::move(names));
            }
            junctions.push_back(std::move(road));
        }
        if (!reader.AtEnd()) return false;
        std::vector<AIBSplineLane*> allLanes;
        BuildConnections(roads,junctions,allLanes);
        if (allLanes.empty()) return false;
        m_roads.swap(roads); m_junctions.swap(junctions); m_allLanes.swap(allLanes);
        for (auto* list : {&m_roads, &m_junctions}) {
            for (auto& road : *list) {
                for (auto& lane : road.lanes) {
                    lane.owner = &road;
                }
            }
        }
        return true;
    } catch (const std::exception&) {
        return false;
    }
}
std::vector<AIBSplineLane*> CRoadNetwork::GetPopulationLanes(const Vector3D& center, float radius) const {
    std::vector<AIBSplineLane*> result;
    if (!std::isfinite(center.x) || !std::isfinite(center.y) || !std::isfinite(center.z) ||
        !std::isfinite(radius) || radius < 0.0f) return result;
    size_t firstLane = 0;
    for (const auto* owners : {&m_roads, &m_junctions}) {
        for (const auto& owner : *owners) {
            // 1001DBA0: +30 = midpoint of the two serialized XYZ vectors,
            // +3C = half their Euclidean separation. These are owner bounds,
            // not the start/end positions or elevations of every lane.
            const double ownerX = (double(owner.startPos.x) + owner.endPos.x) * 0.5;
            const double ownerY = (double(owner.startPos.y) + owner.endPos.y) * 0.5;
            const double ownerZ = (double(owner.startPos.z) + owner.endPos.z) * 0.5;
            const double width = double(owner.endPos.x) - owner.startPos.x;
            const double height = double(owner.endPos.y) - owner.startPos.y;
            const double depth = double(owner.endPos.z) - owner.startPos.z;
            const double ownerRadius = std::sqrt(width*width + height*height + depth*depth) * 0.5;
            const double dx = double(center.x) - ownerX;
            const double dy = double(center.y) - ownerY;
            const double dz = double(center.z) - ownerZ;
            const double combinedRadius = radius + ownerRadius;
            // 1001FBA0 compares three dimensions; equality remains selected.
            if (dx*dx + dy*dy + dz*dz <= combinedRadius*combinedRadius) {
                // BuildConnections publishes this exact road/junction order.
                // Copy stored mutable pointers without casting a const owner.
                for (size_t i = 0; i < owner.lanes.size(); ++i) {
                    auto* lane = m_allLanes[firstLane + i];
                    if (lane->enabled) result.push_back(lane);
                }
            }
            firstLane += owner.lanes.size();
        }
    }
    return result;
}

AIBSplineLane* CRoadNetwork::FindNearestLane(const Vector3D& position, float maxDistance, float* outDistance) {
    AIBSplineLane* best=nullptr;
    float bestSquared=maxDistance*maxDistance;
    for (auto* lane:m_allLanes) {
        if (!lane->enabled || BoxDistanceSquared(lane->spline,position)>bestSquared) continue;
        const int samples=std::max(1,static_cast<int>(std::ceil(lane->lengthMeters/4.0f)));
        for (int i=0;i<=samples;++i) {
            const float t=lane->DistanceToParameter(lane->lengthMeters*i/samples);
            const Vector2D point=lane->spline.Evaluate(t);
            const float dx=point.x-position.x,dz=point.z-position.z;
            const float squared=dx*dx+dz*dz;
            if (squared<bestSquared) { bestSquared=squared; best=lane; }
        }
    }
    if (outDistance) *outDistance=std::sqrt(bestSquared);
    return best;
}
AIBSplineLane* CRoadNetwork::FindLaneInRange(const Vector3D& center,float minDistance,float maxDistance,float* outT) {
    if (!std::isfinite(minDistance) || !std::isfinite(maxDistance) || minDistance<0 || maxDistance<minDistance) return nullptr;
    const float minimumSquared=minDistance*minDistance,maximumSquared=maxDistance*maxDistance;
    AIBSplineLane* selected=nullptr; float selectedT=0.0f; unsigned candidates=0;
    for (auto* lane:m_allLanes) {
        if (!lane->enabled || BoxDistanceSquared(lane->spline,center)>maximumSquared) continue;
        const int samples=std::max(1,static_cast<int>(std::ceil(lane->lengthMeters/5.0f)));
        for (int i=0;i<=samples;++i) {
            // Equal metres, not equal spline parameter, prevent dense control
            // points / long curves from biasing spawn sampling spatially.
            const float t=lane->DistanceToParameter(lane->lengthMeters*i/samples);
            const auto point=lane->spline.Evaluate(t);
            const float dx=point.x-center.x,dz=point.z-center.z,squared=dx*dx+dz*dz;
            if (squared<minimumSquared || squared>maximumSquared) continue;
            ++candidates;
            if (static_cast<unsigned>(std::rand())%candidates==0) { selected=lane; selectedT=t; }
        }
    }
    if (selected && outT) *outT=selectedT;
    return selected;
}

// Native direction partition: 1000D400 / road +2C. Only adjacent ordinals
// within one direction group qualify; junction curves have no lane changes.
std::vector<AIBSplineLane*> AIBSplineLane::SameDirectionNeighbours() const {
    std::vector<AIBSplineLane*> result;
    if (!owner || junction || owner->junction || laneIndex < 0 ||
        static_cast<size_t>(laneIndex) >= owner->lanes.size() ||
        &owner->lanes[laneIndex] != this) return result;
    const int split = owner->firstDirectionCount;
    if (split < 0 || split > static_cast<int>(owner->lanes.size())) return result;
    for (int neighbour : {laneIndex - 1, laneIndex + 1}) {
        if (neighbour < 0 || neighbour >= static_cast<int>(owner->lanes.size())) continue;
        if ((neighbour < split) != (laneIndex < split)) continue;
        auto* lane = &owner->lanes[neighbour];
        if (lane->enabled && !lane->trafficBlocked) result.push_back(lane);
    }
    return result;
}
