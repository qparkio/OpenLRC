#include "GameCarPlayerPaths.h"
#include "GameParticleMath.h"
#include "GamePhysicalVector.h"
#include "LadaGameMode.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation.h"
#include "recovery/foundation_sort.h"
#include <algorithm>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Segment = NativeScorePathSegment;
using Registry = NativeCarPlayerPathRegistry;
const foundation::MathTables* pathMathOwner;

// Three-point Gauss-Legendre integration of |B'(t)|. Keep the same
// single-precision coefficients and table lookup as the road builder.
float curveLength(Vector a, Vector b, Vector c) {
    const float fourth = float(9 * c.squared());
    const float third = float(12 * c.dot(b));
    const double second = 4 * b.squared() + 6 * c.dot(a);
    const double first = 4 * b.dot(a);
    const double constant = a.squared();
    const auto speed = [&](double t) -> double {
        const double squared = (((fourth * t + third) * t + second) * t + first) * t + constant;
        // On a U-turn cancellation at the midpoint can make the square
        // slightly negative. The mantissa lookup accepts only nonnegative inputs.
        return squared > 0 ? foundation::ApproximateSqrt(float(squared), pathMathOwner->SqrtMantissas()) : 0;
    };
    constexpr float scale = .055555556f; // 1/18 rounded before the weighted sum is scaled
    return float((5 * speed(.88729835f) + 8 * speed(.5) + 5 * speed(.11270166f)) * scale);
}

std::unique_ptr<NativeCarPathCurve> joinCurve(NativeScoreVector start, NativeScoreVector approach,
        NativeScoreVector departure, NativeScoreVector end, NativeCarPathWidth from, NativeCarPathWidth to) {
    auto curve = std::make_unique<NativeCarPathCurve>();
    auto& bridge = GameFoundationBridge::Required();
    curve->widths.initialize(bridge.ScoreAllocator());
    auto* memory = bridge.DefaultAllocator();
    auto* storage = memory->methods->allocate(memory, sizeof(NativeScoreSplineSegment));
    if (!storage) throw std::bad_alloc();
    auto& spline = *(curve->coefficients = new (storage) NativeScoreSplineSegment{});
    const auto a = ((Vector(approach) - start) * 3).store();
    auto b = (Vector(start) - Vector(approach) * 2 + departure) * 3;
    const auto c = Vector(end) - start + (Vector(approach) - departure) * 3;
    spline.coefficients[0] = start;
    spline.coefficients[1] = a;
    spline.coefficients[2] = b.store();
    spline.coefficients[3] = c.store();
    b.z = spline.coefficients[2].z;
    spline.length = curveLength(a, b, c);
    curve->inverseLength = spline.length ? 1.f / spline.length : 0;
    if (spline.length > 1000)
        ReportCarPathError(250, "segment length = %f", spline.length);

    const int count = int(spline.length);
    curve->widths.appendUninitialized(count);
    for (int i = 0; i < count; ++i) {
        const double t = double(i) * curve->inverseLength;
        curve->widths.entries[i] = {float(from.first + (double(to.first) - from.first) * t),
                                    float(from.second + (double(to.second) - from.second) * t)};
    }
    return curve;
}

std::unique_ptr<NativeCarPathPiece> cutLine(const Segment& source, float start, float end) {
    auto line = std::make_unique<NativeCarPathPiece>(source.positionAt(start), source.positionAt(end),
                                                    source.widthAt(start), source.widthAt(end));
    line->setIndex(source.obstacleGroup());
    return line;
}

void appendPiece(NativeScorePath& path, const Segment& source, bool reversed) {
    auto& segments = path.segments;
    const float start = reversed ? source.length() : 0;
    const float end = reversed ? 0 : source.length();
    if (segments.count) {
        const int last = segments.count - 1;
        auto& previous = *segments.entries[last];
        const float length = previous.length();
        const auto halfWidth = [](NativeCarPathWidth width) {
            return float((double(width.second) - width.first) * .5);
        };
        const float before = halfWidth(previous.widthAt(length));
        const float after = halfWidth(source.widthAt(start));
        if (1.0 + before < length && 1.0 + after < source.length()) {
            const float entry = length - before;
            const float exit = reversed ? source.length() - after : after;
            auto left = cutLine(previous, 0, entry);
            auto curve = joinCurve(previous.positionAt(entry), previous.positionAt(length),
                                   source.positionAt(start), source.positionAt(exit),
                                   previous.widthAt(entry), source.widthAt(exit));
            auto right = cutLine(source, exit, end);
            segments.appendUninitialized(2);
            segments.entries[last] = left.release();
            segments.entries[last + 1] = curve.release();
            segments.entries[last + 2] = right.release();
            delete &previous;
            return;
        }
    }
    auto line = cutLine(source, start, end);
    segments.append(line.get());
    line.release();
}

struct RouteEdge {
    float length;
    int destination;
    int piece;
};

struct RouteNode {
    std::vector<RouteEdge> edges;
    float distance;
    bool visited;
    int previous;
    int incoming;
};
using Network = std::vector<RouteNode>;

Network makeNetwork(const Registry& registry) {
    Network nodes(registry.waypoints.count);
    for (int i = 0; i < registry.waypoints.count; ++i) {
        const auto& segments = registry.waypoints.entries[i].segments;
        auto& edges = nodes[i].edges;
        edges.reserve(segments.count);
        for (int j = 0; j < segments.count; ++j) {
            const int index = segments.entries[j];
            const auto& link = registry.graph.entries[index];
            const int other = i == link.firstWaypoint ? link.secondWaypoint : link.firstWaypoint;
            if (other < 0 || other >= registry.waypoints.count)
                throw std::runtime_error("Invalid car path link");
            edges.push_back({registry.paths.entries[index]->length(), other, index});
        }
    }
    return nodes;
}

// Dijkstra with the game's integer threshold for choosing the next node.
// Using a floating minimum here changes the tie-break on close alternatives.
void findRoutes(Network& nodes, int origin) {
    for (auto& node : nodes) {
        node.distance = std::numeric_limits<float>::max();
        node.visited = false;
        node.previous = node.incoming = -1;
    }
    nodes[origin].distance = 0;
    for (;;) {
        int closest = -1;
        int threshold = std::numeric_limits<int>::max();
        for (int i = 0; i < int(nodes.size()); ++i) {
            if (!nodes[i].visited && nodes[i].distance < double(threshold)) {
                threshold = int(nodes[i].distance);
                closest = i;
            }
        }
        if (closest < 0) return;
        auto& node = nodes[closest];
        for (const auto& edge : node.edges) {
            auto& target = nodes[edge.destination];
            const double distance = double(node.distance) + edge.length;
            if (distance < target.distance) {
                target.distance = float(distance);
                target.previous = closest;
                target.incoming = edge.piece;
            }
        }
        node.visited = true;
    }
}

struct RouteStep {
    int piece;
    bool reversed;
};
void appendRoute(NativeScorePath& path, const Registry& registry, const Network& nodes,
                 int start, int end, bool backtrack) {
    const int origin = backtrack ? end : start;
    std::vector<RouteStep> steps;
    for (int current = backtrack ? start : end; current != origin;) {
        const auto& node = nodes[current];
        if (node.previous < 0 || steps.size() >= nodes.size())
            throw std::runtime_error("Disconnected car path checkpoints");
        const auto& link = registry.graph.entries[node.incoming];
        const int from = backtrack ? current : node.previous;
        steps.push_back({node.incoming, from == link.secondWaypoint});
        current = node.previous;
    }
    if (!backtrack) std::reverse(steps.begin(), steps.end());
    for (const auto& step : steps)
        appendPiece(path, *registry.paths.entries[step.piece], step.reversed);
}

void generateOrdered(NativeScorePath& path, Registry& registry, Network& nodes) {
    auto from = registry.paths.entries[registry.selectedIndex]->positionAt(0);
    for (int i = 0; i < registry.checkpoints.count; ++i) {
        NativeScoreVector to;
        WriteGameCarCheckpointCenter(&registry, nullptr, &to, i);
        const int start = FindGameCarPathWaypoint(&registry, nullptr, &from);
        const int end = FindGameCarPathWaypoint(&registry, nullptr, &to);
        if (start == end) {
            const auto& point = registry.waypoints.entries[start].position;
            ReportCarPathError(1135, "Checkpoints at {%.f,%.f,%f} and {%.f,%.f,%.f} "
                               "are bound to the same vertex %d: {%.f,%.f,%.f}",
                               from.x, from.y, from.z, to.x, to.y, to.z, start, point.x, point.y, point.z);
        }
        findRoutes(nodes, end);
        appendRoute(path, registry, nodes, start, end, true);
        from = to;
    }
}

struct RouteCandidate {
    int index;
    float distance;
};
int compareCandidates(void*, const void* first, const void* second) {
    const auto a = static_cast<const RouteCandidate*>(first)->distance;
    const auto b = static_cast<const RouteCandidate*>(second)->distance;
    return (a > b) - (a < b);
}

void generateUnordered(NativeScorePath& path, Registry& registry, Network& nodes, std::uint32_t& random) {
    const auto& selected = *registry.paths.entries[registry.selectedIndex];
    const auto a = selected.positionAt(0), b = selected.positionAt(selected.length());
    const Vector start = registry.selectedStart;
    const auto entry = (start - a).squared() < (start - b).squared() ? a : b;
    int current = FindGameCarPathWaypoint(&registry, nullptr, &entry);
    std::vector<int> remaining;
    for (int i = 0; i < registry.checkpoints.count; ++i) {
        const auto& gate = registry.checkpoints.entries[i];
        remaining.push_back(ClosestCarPathWaypoint(registry, (Vector(gate.firstCopy) + gate.secondCopy) * .5));
    }
    std::vector<RouteCandidate> options;
    while (!remaining.empty()) {
        findRoutes(nodes, current);
        options.clear();
        for (int i = 0; i < int(remaining.size()); ++i)
            options.push_back({i, nodes[remaining[i]].distance});
        foundation::SortRecords(options.data(), int(options.size()), sizeof(RouteCandidate), compareCandidates);
        int count = 1;
        while (count < int(options.size()) && options[count].distance < 1.5 * options.front().distance) ++count;
        const int index = options[NextGameRandom(random) % count].index;
        const int next = remaining[index];
        remaining.erase(remaining.begin() + index);
        appendRoute(path, registry, nodes, current, next, false);
        current = next;
    }
}

struct PathDeleter {
    void operator()(NativeCarPathResource* value) const {
        DestroyGameCarPlayerPath(&value->path, 1);
    }
};
using PathResource = std::unique_ptr<NativeCarPathResource, PathDeleter>;

PathResource createResource() {
    auto& bridge = GameFoundationBridge::Required();
    auto* memory = bridge.TemporaryAllocator();
    auto* storage = memory->methods->allocate(memory, sizeof(NativeCarPathResource));
    if (!storage) throw std::bad_alloc();
    PathResource resource(new (storage) NativeCarPathResource{});
    resource->path.segments.initialize(bridge.ScoreAllocator());
    resource->path.distances.initialize(bridge.ScoreAllocator());
    return resource;
}

void storeResource(Registry& registry, PathResource resource) {
    auto& path = resource->path;
    path.distances.appendUninitialized(path.segments.count);
    path.length = 0;
    for (int i = 0; i < path.segments.count; ++i) {
        path.distances.entries[i] = path.length;
        path.length += path.segments.entries[i]->length();
    }
    RetainGameCarPlayerPath(&resource->path);
    registry.resources.append(resource.get());
    resource.release();
}
} // namespace

void BindGameCarPlayerPathMath(const foundation::MathTables& tables) {
    if (pathMathOwner && pathMathOwner != &tables)
        throw std::logic_error("Car-path MathTables owner already bound");
    pathMathOwner = &tables;
}
void UnbindGameCarPlayerPathMath(const foundation::MathTables& tables) noexcept {
    if (pathMathOwner == &tables) pathMathOwner = nullptr;
}

void __fastcall GenerateGameCarPlayerPaths(int requested) {
    if (!pathMathOwner) throw std::logic_error("Car-path math tables are missing");
    auto& registry = *CurrentGameCarPlayerPaths();
    if (registry.waypoints.count == 0 || registry.selectedIndex < 0 ||
        registry.selectedIndex >= registry.paths.count) return;
    auto& random = GameModeServices::Required().state.random;
    auto nodes = makeNetwork(registry);
    const int count = registry.orderedCheckpoints ? 1 : requested;
    for (int i = 0; i < count; ++i) {
        auto resource = createResource();
        if (registry.orderedCheckpoints) generateOrdered(resource->path, registry, nodes);
        else generateUnordered(resource->path, registry, nodes, random);
        storeResource(registry, std::move(resource));
    }
}

void GenerateSelectedGameCarPlayerPath() {
    if (!pathMathOwner) throw std::logic_error("Car-path math tables are missing");
    auto& registry = *CurrentGameCarPlayerPaths();
    if (registry.selectedIndex < 0 || registry.selectedIndex >= registry.paths.count) return;
    auto& random = GameModeServices::Required().state.random;
    auto resource = createResource();
    const auto* start = registry.paths.entries[registry.selectedIndex];
    const auto* piece = start;
    do {
        appendPiece(resource->path, *piece, false);
        const auto& choices = registry.graph.entries[piece->obstacleGroup()].neighbors[NativeCarPathGraphNode::EndToStart];
        if (!choices.count) break;
        piece = choices.entries[NextGameRandom(random) % choices.count];
    } while (piece != start);
    storeResource(registry, std::move(resource));
}
} // namespace lrc::game
