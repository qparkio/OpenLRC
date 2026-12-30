#include <limits>
#include "GameCarPlayerPaths.h"
#include "GameRoadSpline.h"
#include "GamePhysicalVector.h"
#include "ScoreGameplayContext.h"

namespace lrc::game {
namespace {
void releaseTabStorage(void* entries, NativeScoreAllocator* allocator) {
    if (entries) allocator->methods->release(allocator, entries);
}
}
NativeCarPlayerPathRegistry* CurrentGameCarPlayerPaths() { //0043d018
    auto* registry=GameCarPlayerServices::Required().state.paths;
    return registry;
}
void DestroyGameCarPlayerPath(NativeScorePath* value, std::uint32_t flags) { //0043b208
    //The two Tab destructors are the native unwind states1/0. They free storage
    //without clearing the headers, including when a segment destructor throws.
    struct Tables {
        NativeScorePath* value;
        ~Tables() {
            releaseTabStorage(value->distances.entries, value->distances.allocator);
            releaseTabStorage(value->segments.entries, value->segments.allocator);
        }
    };
    {
        Tables lifetime{value};
        auto count = value->segments.count;
        for (std::int32_t i = 0; i < count; ++i) {
            if (auto* segment = value->segments.entries[i]) {
                delete segment;
                count = value->segments.count;
            }
        }
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void RetainGameCarPlayerPath(NativeScorePath* path) {
    ++reinterpret_cast<NativeCarPathResource*>(path)->references;
}
void __fastcall ReleaseGameCarPlayerPath(NativeScorePath* value) { //0043d6f4
    auto* resource = reinterpret_cast<NativeCarPathResource*>(value);
    if (--resource->references == 0) DestroyGameCarPlayerPath(value, 1);
}

namespace {
//Tab destructors release storage without resetting the header. Nested-array
//element destructors run forwards and reload count, as0043b2e8 observes.
template<class T> struct PathTabLifetime {
    ScoreNativeTable<T>& value;
    ~PathTabLifetime() noexcept(false) {
        releaseTabStorage(value.entries, value.allocator);
    }
};
template<class T> PathTabLifetime(ScoreNativeTable<T>&) -> PathTabLifetime<T>;
void destroyPathWaypoints(ScoreNativeTable<NativeCarPathWaypoint>& table) {
    PathTabLifetime outer{table};
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& item = table.entries[i].segments;
        releaseTabStorage(item.entries, item.allocator);
    }
}
void destroyPathObstacles(ScoreNativeTable<ScoreNativeTable<NativeCarPathObstacle>>& table) {
    PathTabLifetime outer{table};
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& item = table.entries[i];
        releaseTabStorage(item.entries, item.allocator);
    }
}
void destroyPathGraph(ScoreNativeTable<NativeCarPathGraphNode>& table) {
    PathTabLifetime outer{table};
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& item = table.entries[i];
        PathTabLifetime first{item.neighbors[0]};
        PathTabLifetime second{item.neighbors[1]};
        PathTabLifetime third{item.neighbors[2]};
        PathTabLifetime fourth{item.neighbors[3]};
    }
}
struct PathGraphLifetime {
    ScoreNativeTable<NativeCarPathGraphNode>& value;
    ~PathGraphLifetime() noexcept(false) { destroyPathGraph(value); }
};
struct PathObstacleLifetime {
    ScoreNativeTable<ScoreNativeTable<NativeCarPathObstacle>>& value;
    ~PathObstacleLifetime() noexcept(false) { destroyPathObstacles(value); }
};
struct PathWaypointLifetime {
    ScoreNativeTable<NativeCarPathWaypoint>& value;
    ~PathWaypointLifetime() noexcept(false) { destroyPathWaypoints(value); }
};
}
void DestroyGameCarPlayerPaths(NativeCarPlayerPathRegistry* value, std::uint32_t flags) {
    { //0043b2e8 states0..5 correspond to these six inline Tabs.
        PathTabLifetime pieces{value->paths};
        PathTabLifetime checkpoints{value->checkpoints};
        PathGraphLifetime graph{value->graph};
        PathTabLifetime resources{value->resources};
        PathObstacleLifetime obstacles{value->obstacleGroups};
        PathWaypointLifetime waypoints{value->waypoints};
        auto count = value->paths.count;
        for (std::int32_t i = 0; i < count; ++i) {
            if (auto* piece = value->paths.entries[i]) {
                delete piece;
                count = value->paths.count;
            }
        }
        for (std::int32_t i = 0; i < value->resources.count; ++i) {
            if (auto* resource = value->resources.entries[i]) ReleaseGameCarPlayerPath(&resource->path);
        }
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value); //0043b2c8
}
void ClearGameCarPlayerPaths() { //0043cff8
    auto& selected = GameCarPlayerServices::Required().state.paths;
    if (selected) {
        DestroyGameCarPlayerPaths(selected, 1);
        selected = nullptr;
    }
}
void ModeOwnerCall0043cff8() { ClearGameCarPlayerPaths(); }

std::int32_t __fastcall FindGameCarPlayerNearestRoad(NativeScoreRoadRegistry* registry, void*,
        const NativeScoreVector* point) {
    float best = std::numeric_limits<float>::max();
    int found = 0;
    for (int i = 0; i < registry->roads.count; ++i) {
        const float parameter = registry->PositionParameter(*point, i);
        NativeScoreVector candidate;
        WriteGameRoadPosition(registry, nullptr, &candidate, parameter, i);
        const double squared = (vehicle_math::Vector(candidate) - *point).squared();
        if (!(squared >= best)) {
            best = float(squared);
            found = i;
        }
    }
    return found;
}

void __fastcall WriteGameRoadPosition(NativeScoreRoadRegistry* registry, void*,
        NativeScoreVector* output, float distance, int road) {
    if (const auto* spline = registry->findSpline(road)) {
        const auto point = LocateRoadSplinePoint(*spline, distance);
        if (point.segment) {
            *output = point.position();
            return;
        }
    }
    *output = {};
}

std::uint32_t __fastcall WriteGameRoadFrame(NativeScoreRoadRegistry* registry, void*,
        float distance, NativeScoreVector* position, NativeScoreVector* tangent, int road) {
    const auto* spline = registry->findSpline(road);
    if (!spline) return 0;
    const auto point = LocateRoadSplinePoint(*spline, distance);
    if (!point.segment) return 0;
    *position = point.position();
    *tangent = point.tangent();
    return 1;
}

double __fastcall ScaleGameRoadParameter(NativeScoreRoad* road, void*, float distance) {
    return double(road->mainRoadParameterScale) * distance;
}

void __fastcall WriteGameCarPathPosition(NativeScorePath* path, void*, NativeScoreVector* output,
                                        int hint, float distance) {
    const int index = path->segmentAt(hint, distance);
    if (index < 0) { *output = {}; return; }
    auto* segment = path->segments.entries[index];
    segment->position(output, distance - path->distances.entries[index]);
}

void __fastcall WriteGameCarPathTangent(NativeScorePath* path, void*, NativeScoreVector* output,
                                       int hint, float distance) {
    const int index = path->segmentAt(hint, distance);
    if (index < 0) { *output = {1, 0, 0}; return; }
    auto* segment = path->segments.entries[index];
    segment->tangent(output, distance - path->distances.entries[index]);
}

NativeCarPathWidth* __fastcall WriteGameCarPathWidth(NativeScorePath* path, void*,
        NativeCarPathWidth* output, int hint, float distance) {
    const int index = path->segmentAt(hint, distance);
    if (index < 0) { *output = {}; return output; }
    auto* segment = path->segments.entries[index];
    segment->width(output, distance - path->distances.entries[index]);
    return output;
}

namespace {
struct PathWindow {
    float lower, upper;
    bool overlaps(const NativeScorePath& path, int i) const {
        auto* segment = path.segments.entries[i];
        const double start = path.distances.entries[i];
        const auto intersects = [&](double offset) {
            const double end = start + segment->length();
            return end >= lower + offset && start <= upper + offset;
        };
        return intersects(0) || intersects(path.length) || intersects(-double(path.length));
    }
};

int closestOnPath(const NativeScorePath& path, const NativeScoreVector& point,
                  NativeScoreVector& closest, float& parameter, const PathWindow* window) {
    float best = std::numeric_limits<float>::max();
    int found = -1;
    const int count = std::min(path.segments.count, path.distances.count);
    for (int i = 0; i < count; ++i) {
        auto* segment = path.segments.entries[i];
        if (!segment || (window && !window->overlaps(path, i))) continue;
        const float local = segment->closestParameter(&point);
        NativeScoreVector candidate;
        segment->position(&candidate, local);
        const double squared = (vehicle_math::Vector(candidate) - point).squared();
        if (squared < best) {
            best = float(squared);
            found = i;
            closest = candidate;
            parameter = local + path.distances.entries[i];
        }
    }
    return found;
}
} // namespace

std::int32_t __fastcall FindGameCarPathParameter(NativeScorePath* path, void*,
        const NativeScoreVector* point, NativeScoreVector* closest, float* parameter) {
    return closestOnPath(*path, *point, *closest, *parameter, nullptr);
}

std::int32_t __fastcall FindGameCarPathParameterInRange(NativeScorePath* path, void*, int hint,
        float distance, float range, const NativeScoreVector* point,
        NativeScoreVector* closest, float* parameter) {
    const PathWindow window{distance - range, distance + range};
    const int found = closestOnPath(*path, *point, *closest, *parameter, &window);
    if (found >= 0) return found;
    if (hint < 0 || hint >= path->segments.count) return -1;
    auto* segment = path->segments.entries[hint];
    if (!segment) return -1;
    // The fallback reports the local parameter rather than a lap distance.
    *parameter = segment->closestParameter(point);
    segment->position(closest, *parameter);
    return hint;
}

std::int32_t __fastcall FindGameCarPathWaypoint(NativeCarPlayerPathRegistry* paths, void*,
        const NativeScoreVector* point) {
    return ClosestCarPathWaypoint(*paths, *point);
}

int ClosestCarPathWaypoint(const NativeCarPlayerPathRegistry& paths, const vehicle_math::Vector& point) {
    double best = std::numeric_limits<float>::max();
    int found = 0;
    for (int i = 0; i < paths.waypoints.count; ++i) {
        const auto& position = paths.waypoints.entries[i].position;
        const double squared = (vehicle_math::Vector(position) - point).squared();
        if (!(squared >= best)) {
            found = i;
            best = squared;
        }
    }
    return found;
}

void __fastcall WriteGameCarCheckpointCenter(NativeCarPlayerPathRegistry* paths, void*,
        NativeScoreVector* output, int index) {
    if (index < 0 || index >= paths->checkpoints.count) { *output = {}; return; }
    const auto& gate = paths->checkpoints.entries[index];
    *output = ((vehicle_math::Vector(gate.firstCopy) + gate.secondCopy) * .5).store();
}
} // namespace lrc::game
