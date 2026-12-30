#include "GameCarPlayerPaths.h"
#include "GameAIBehavior.h"
#include "GamePhysicalVector.h"
#include "GameVehicleGroundTrace.h"
#include "TrackInfo.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

namespace lrc::game {
[[noreturn]] void ReportCarPathError(int line, const char* message, ...) {
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../../LRC/prog/ai/NewRoad.cpp", line);
    std::va_list arguments;
    va_start(arguments, message);
    diagnostics.VFatal(1, message, reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
    throw std::runtime_error("Invalid car path data");
}

NativeCarPlayerPathRegistry* ConstructGameCarPlayerPaths(NativeCarPlayerPathRegistry* value) {
    auto* memory = GameFoundationBridge::Required().ScoreAllocator();
    value->paths.initialize(memory);
    value->checkpoints.initialize(memory);
    value->graph.initialize(memory);
    value->resources.initialize(memory);
    value->obstacleGroups.initialize(memory);
    value->waypoints.initialize(memory);
    value->selectedIndex = -1;
    return value;
}

namespace {
using vehicle_math::Vector;
using Registry = NativeCarPlayerPathRegistry;
using Node = NativeCarPathGraphNode;

// Static gates and obstacle probes are already in world space. Keep the
// unrounded far point for the sweep and the rounded endpoints for clipping.
enum class Volume { Gate, Sweep, Sample };
NativePhysicalSegmentElement roadVolume(NativeScoreVector start, Vector end, float radius, Volume kind) {
    NativePhysicalSegmentElement result{};
    result.firstCopy = start;
    result.secondCopy = end.store();
    result.radius = radius;
    result.radiusSquared = radius * radius;
    const auto delta = end - start;
    const double squared = std::max(double(1e-10f), delta.squared());
    const double length = std::sqrt(squared);
    result.lengthSquared = float(squared);
    result.length = float(length);
    result.displacement = delta.store();
    const auto direction = kind == Volume::Gate ? Vector(result.displacement) : delta;
    result.normalizedDisplacement = (direction / length).store();
    const double divisor = kind == Volume::Sample ? squared : result.lengthSquared;
    result.inverseLengthDisplacement = (direction / divisor).store();
    const Vector axis = result.normalizedDisplacement;
    const auto& b = result.secondCopy;
    result.startPlane = float((-axis).dot(start));
    result.endPlane = float(axis.dot(b));
    result.minimum = {std::min(start.x, b.x) - radius, std::min(start.y, b.y) - radius,
                      std::min(start.z, b.z) - radius};
    result.maximum = {std::max(start.x, b.x) + radius, std::max(start.y, b.y) + radius,
                      std::max(start.z, b.z) + radius};
    return result;
}

NativeScoreVector point(const foundation::DataBlock& block, const char* key) {
    const auto v = block.GetPoint3(key, {0, 0, 0});
    return {v.x, v.y, v.z};
}

void readPaths(Registry& registry, const foundation::DataBlock& block) {
    const auto* race = block.FindNextBlock(block.FindName("cp_race"));
    std::vector<const char*> names;
    if (race) {
        const auto id = race->FindName("cp");
        for (int i = 0; i < race->ParamCount(); ++i) {
            if (race->FindName(race->ParamName(i)) != id) continue;
            const auto* name = race->GetStr(i);
            names.push_back(name ? name : "");
        }
        registry.timeBonus = race->GetReal("timeout", 0);
        registry.orderedCheckpoints = race->GetBool("ordered", true);
    }
    registry.checkpoints.appendUninitialized(int(names.size()));
    const auto segment = block.FindName("segment"), checkpoint = block.FindName("checkpoint");
    int found = 0;
    for (int i = 0; i < block.BlockCount(); ++i) {
        const auto& item = *block.GetBlock(i);
        const auto id = item.FindName(item.BlockName());
        if (id == segment) {
            const auto start = point(item, "s"), end = point(item, "t");
            const auto radius = item.GetReal("r", 0);
            if (!(Vector(start) - end).squared() || !radius) continue;
            const NativeCarPathWidth width{-radius, radius};
            auto line = std::make_unique<NativeCarPathPiece>(start, end, width, width);
            line->setIndex(registry.paths.count);
            registry.paths.append(line.get());
            line.release();
        } else if (id == checkpoint) {
            const auto radius = item.GetReal("r", 0);
            const auto* name = item.GetStr("name", nullptr);
            if (!name || !radius) continue;
            for (int j = 0; j < int(names.size()); ++j) {
                if (_stricmp(name, names[j])) continue;
                registry.checkpoints.entries[j] = roadVolume(point(item, "a"), point(item, "b"),
                                                             radius, Volume::Gate);
                ++found;
            }
        }
    }
    if (found != registry.checkpoints.count)
        ReportCarPathError(991, "found %d checkpoints of %d", found, registry.checkpoints.count);
}

int nearestSegment(const Registry& registry, const NativeScoreVector& target) {
    int index = -1;
    float best = std::numeric_limits<float>::max();
    for (int i = 0; i < registry.paths.count; ++i) {
        const auto& path = *registry.paths.entries[i];
        const auto position = path.positionAt(path.closestParameter(&target));
        const double squared = (Vector(position) - target).squared();
        if (squared < best) {
            best = float(squared);
            index = i;
        }
    }
    return index;
}

void selectStart(Registry& registry, const NativeScoreVector& start) {
    const int index = nearestSegment(registry, start);
    if (index >= 0) {
        registry.selectedIndex = index;
        registry.selectedStart = start;
    }
}

void addEndpoint(NativeCarPathWaypoint& waypoint, int segment, NativeScoreVector point) {
    auto& list = waypoint.segments;
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == segment) return;
    list.append(segment);
    waypoint.position = (Vector(waypoint.position) + point).store();
}

void joinWaypoints(Registry& registry, int& first, int& second, int a, int b,
                   NativeScoreVector from, NativeScoreVector to) {
    if (first >= 0 && second >= 0) return;
    auto& waypoints = registry.waypoints;
    if (first < 0 && second < 0) {
        NativeCarPathWaypoint waypoint{};
        waypoint.segments.initialize(waypoints.allocator);
        first = second = waypoints.append(waypoint);
    } else if (first < 0) first = second;
    else second = first;
    auto& waypoint = waypoints.entries[first];
    addEndpoint(waypoint, a, from);
    addEndpoint(waypoint, b, to);
}

struct Endpoint {
    NativeScoreVector position;
    double radius;
};
struct PathEnds {
    Endpoint start, end;
};
Endpoint endpoint(const NativeScorePathSegment& path, float distance, float coefficient) {
    const auto width = path.widthAt(distance);
    return {path.positionAt(distance), (double(width.second) - width.first) * .5 * coefficient};
}

bool groundHit(const NativePhysicalSegmentElement& volume) {
    NativeScoreVector onElement{}, onTriangle{};
    const NativeScoreVector direction{};
    float separation = std::numeric_limits<float>::max();
    return TracePhysicalGroundElement(&volume, &onElement, &onTriangle, &separation, &direction) != 0;
}

void sampleObstacles(const NativeScorePathSegment& path, ScoreNativeTable<NativeCarPathObstacle>& obstacles) {
    constexpr float radius = 1.42f;
    for (float distance = 0; distance < path.length(); distance += 1.8f) {
        const auto width = path.widthAt(distance);
        if (double(width.second) - width.first < 2) continue;
        auto center = path.positionAt(distance);
        center.y += 2;
        NativeScoreVector direction;
        path.direction(&direction, distance);
        const Vector side = Vector{-direction.z, 0, direction.x}.unit().store();
        const auto from = (side * width.first + center + side).store();
        const auto to = side * width.second + center - side;
        if (!groundHit(roadVolume(from, to, 1, Volume::Sweep))) continue;
        for (float offset = width.first + 1; offset <= double(width.second) - 1; ++offset) {
            const auto position = side * offset + center;
            const auto p = position.store();
            if (groundHit(roadVolume(p, position, radius, Volume::Sample)))
                obstacles.append({p, radius, radius * radius, offset, distance});
        }
    }
}
} // namespace

void __fastcall MapGameCarPathCheckpoints(Registry* registry) {
    auto& pieces = registry->paths;
    for (int i = 0; i < registry->checkpoints.count; ++i) {
        NativeScoreVector center;
        WriteGameCarCheckpointCenter(registry, nullptr, &center, i);
        const int index = nearestSegment(*registry, center);
        if (index < 0) continue;
        auto* piece = pieces.entries[index];
        const auto& gate = registry->checkpoints.entries[i];
        const double margin = .5 * gate.length + gate.radius;
        const float distance = piece->closestParameter(&center);
        if (distance <= margin || distance >= piece->length() - margin) continue;
        NativeScorePathSegment *left, *right;
        piece->split(distance, &left, &right);
        std::unique_ptr<NativeScorePathSegment> a(left), b(right);
        if (!a || !b) continue;
        // Splitting moves both fragments to the tail. Their order controls
        // tie-breaking for subsequent checkpoints on the same road.
        const int tail = pieces.appendUninitialized(1);
        auto** entries = pieces.entries;
        std::move(entries + index + 1, entries + tail, entries + index);
        entries[tail - 1] = a.release();
        entries[tail] = b.release();
        delete piece;
    }
    for (int i = 0; i < pieces.count; ++i) pieces.entries[i]->setIndex(i);
}

void __fastcall BuildGameCarPathGraph(Registry* registry, void*, float coefficient) {
    auto& graph = registry->graph;
    for (int i = 0; i < graph.count; ++i)
        for (auto& neighbors : graph.entries[i].neighbors) neighbors.release();
    for (int i = 0; i < registry->waypoints.count; ++i) registry->waypoints.entries[i].segments.release();
    registry->waypoints.count = graph.count = 0;
    const auto& paths = registry->paths;
    std::vector<PathEnds> ends;
    ends.reserve(paths.count);
    for (int i = 0; i < paths.count; ++i) {
        Node node{};
        for (auto& neighbors : node.neighbors) neighbors.initialize(graph.allocator);
        node.firstWaypoint = node.secondWaypoint = -1;
        graph.append(node);
        const auto& piece = *paths.entries[i];
        ends.push_back({endpoint(piece, 0, coefficient), endpoint(piece, piece.length(), coefficient)});
    }
    for (int i = 0; i < paths.count; ++i) {
        auto& current = graph.entries[i];
        for (int j = 0; j < paths.count; ++j) {
            if (i == j) continue;
            auto& other = graph.entries[j];
            const auto connect = [&](const Endpoint& a, const Endpoint& b, int& from, int& to, int type) {
                // Both endpoints of the current piece were cached as floats.
                // The first comparison keeps the other start radius live.
                const double r = float(a.radius) + (type == Node::StartToStart ? b.radius : float(b.radius));
                if ((Vector(a.position) - b.position).squared() < r * r) {
                    current.neighbors[type].append(paths.entries[j]);
                    joinWaypoints(*registry, from, to, i, j, a.position, b.position);
                }
            };
            connect(ends[i].start, ends[j].start, current.firstWaypoint, other.firstWaypoint, Node::StartToStart);
            connect(ends[i].start, ends[j].end, current.firstWaypoint, other.secondWaypoint, Node::StartToEnd);
            connect(ends[i].end, ends[j].end, current.secondWaypoint, other.secondWaypoint, Node::EndToEnd);
            connect(ends[i].end, ends[j].start, current.secondWaypoint, other.firstWaypoint, Node::EndToStart);
        }
    }
    for (int i = 0; i < paths.count; ++i) {
        auto& node = graph.entries[i];
        if (node.firstWaypoint < 0)
            joinWaypoints(*registry, node.firstWaypoint, node.firstWaypoint, i, i,
                          ends[i].start.position, ends[i].start.position);
        if (node.secondWaypoint < 0)
            joinWaypoints(*registry, node.secondWaypoint, node.secondWaypoint, i, i,
                          ends[i].end.position, ends[i].end.position);
    }
    auto& points = registry->waypoints;
    for (int i = 0; i < points.count; ++i) {
        auto& waypoint = points.entries[i];
        if (waypoint.segments.count)
            waypoint.position = (Vector(waypoint.position) / waypoint.segments.count).store();
    }
}

void __fastcall BuildGameCarPathObstacles(Registry* registry) {
    auto& groups = registry->obstacleGroups;
    for (int i = 0; i < groups.count; ++i) groups.entries[i].release();
    groups.count = 0;
    for (int i = 0; i < registry->paths.count; ++i) {
        ScoreNativeTable<NativeCarPathObstacle> obstacles{};
        obstacles.initialize(groups.allocator);
        const auto index = groups.append(obstacles);
        sampleObstacles(*registry->paths.entries[i], groups.entries[index]);
    }
}

void LoadGameCarPlayerPaths(const char* filename, int requestedPathCount, int raceMode) {
    (void)NativeRaceModeName(raceMode);
    auto* memory = GameFoundationBridge::Required().TemporaryAllocator();
    auto* storage = memory->methods->allocate(memory, sizeof(Registry));
    if (!storage) throw std::bad_alloc();
    auto& selected = GameCarPlayerServices::Required().state.paths;
    selected = ConstructGameCarPlayerPaths(new (storage) Registry{});
    if (!filename) return;
    foundation::DataBlock block;
    (void)LoadActorDataBlock(block, filename);
    if (!block.BlockCount() && !block.ParamCount()) return;
    readPaths(*selected, block);
    if (!selected->paths.count) return;
    MapGameCarPathCheckpoints(selected);
    BuildGameCarPathGraph(selected, nullptr, raceMode == 7 ? 3.f : .5f);
    selected->selectedIndex = 0;
    const auto& settings = AIBehaviorChild(block, "settings");
    if (settings.FindNextParam(settings.FindName("start"), -1) >= 0)
        selectStart(*selected, point(settings, "start"));
    BuildGameCarPathObstacles(selected);
    if (raceMode == 7) GenerateGameCarPlayerPaths(requestedPathCount);
    else GenerateSelectedGameCarPlayerPath();
}
} // namespace lrc::game
