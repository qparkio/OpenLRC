#include "GameVehicleGroundClone.h"
#include "GameVehiclePhysicalRuntime.h"
#include <new>
#include "GameVehicleGroundTrace.h"
#include "GameVehicleFactory.h"
#include "GameVehicleFactoryGeometry.h"
#include "GamePhysicalVector.h"
#include "GamePhysicalSpatialTree.h"
#include <algorithm>
#include <cfloat>
#include <cstring>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Mesh = NativeVehicleGroundMesh;
using Node = NativeGroundHierarchyNode;

struct GroundCell {
    void** slot;
    int emptyLevels;
};

// A missing branch tells the grid walker how many coordinate bits it can
// discard while skipping the empty part of the tree.
GroundCell descend(NativeGroundTreeBranch* branch, int x, int y, int z, int span) {
    for (int bit = span >> 1; bit >= 1; bit >>= 1) {
        auto& next = branch->children[vehicle_math::childIndex(x, y, z, bit)];
        if (bit == 1) return {&next, 0};
        if (!next) {
            int levels = 0;
            for (; bit; bit >>= 1) ++levels;
            return {nullptr, levels};
        }
        branch = static_cast<NativeGroundTreeBranch*>(next);
    }
    return {};
}

GroundCell findCell(const NativeGroundTree& tree, int x, int y, int z) {
    const int mask = tree.span - 1;
    for (int i = 0; i < tree.count; ++i) {
        auto& root = tree.roots[i];
        if (root.coordinates[0] == (x & ~mask) && root.coordinates[1] == (y & ~mask)
            && root.coordinates[2] == (z & ~mask))
            return descend(&root.branch, x & mask, y & mask, z & mask, 1 << tree.depth);
    }
    return {nullptr, tree.depth};
}

void clearVisits(Mesh& mesh) {
    const int begin = mesh.visitedMinimum, end = mesh.visitedMaximum;
    if (begin <= end) {
        // Only the range marked by the previous query belongs to this walk.
        const int first = begin >> 5, last = end >> 5;
        const auto preserveLow = (1u << (begin & 31)) - 1;
        const auto preserveHigh = ~(~0u >> (31 - (end & 31)));
        if (first == last) mesh.visitedTriangles[first] &= preserveLow | preserveHigh;
        else {
            mesh.visitedTriangles[first] &= preserveLow;
            std::fill(mesh.visitedTriangles + first + 1, mesh.visitedTriangles + last, 0u);
            mesh.visitedTriangles[last] &= preserveHigh;
        }
    }
    mesh.visitedMinimum = mesh.triangleCount;
    mesh.visitedMaximum = -1;
}

bool markVisited(Mesh& mesh, int index) {
    auto& word = mesh.visitedTriangles[index >> 5];
    const unsigned bit = 1u << (index & 31);
    if (word & bit) return false;
    word |= bit;
    mesh.visitedMinimum = (std::min)(mesh.visitedMinimum, index);
    mesh.visitedMaximum = (std::max)(mesh.visitedMaximum, index);
    return true;
}

template<class Query>
int traceNode(Mesh& mesh, const Node* node, const Query& query) {
    if (!node || !query.intersects(*node)) return -1;
    if (node->left) {
        const int left = traceNode(mesh, node->left, query);
        const int right = traceNode(mesh, node->right, query);
        return right == -1 ? left : right;
    }
    int result = -1;
    for (auto* p = node->triangleBegin; p < node->triangleEnd; ++p) {
        const int id = *p & 0x00ffffff;
        const unsigned flags = *p >> 24;
        if (!markVisited(mesh, id) || (flags & mesh.excludedTriangleFlags)
            || !(flags & mesh.includedTriangleFlags)) continue;
        if (query.triangle(mesh, id, flags)) result = id;
    }
    return result;
}

struct GroundRay {
    Vector origin, direction;
    float& distance;

    bool intersects(Vector center, float radiusSquared) const {
        const auto delta = center - origin;
        const double outside = delta.squared() - radiusSquared;
        if (outside < 0) return true;
        const double along = delta.dot(direction);
        return along >= 0 && along * along >= outside;
    }

    bool intersects(const Node& node) const { return intersects(node.center, node.radiusSquared); }

    bool triangle(Mesh& mesh, int id, unsigned flags) const {
        const auto& bounds = mesh.triangleBounds[id];
        if (!intersects(bounds.center, bounds.radiusSquared)) return false;
        const auto& indices = mesh.triangles[id].vertices;
        const Vector a = mesh.vertices[indices[0]];
        const bool reversed = (flags & 3) == 2, both = (flags & 3) == 3;
        const Vector ab = (Vector(mesh.vertices[indices[reversed ? 2 : 1]]) - a).store();
        const Vector ac = (Vector(mesh.vertices[indices[reversed ? 1 : 2]]) - a).store();

        // For one-sided triangles reject outside barycentric coordinates
        // before division. Reverse winding also swaps the two reported weights.
        const Vector p = direction.cross(ac);
        const double determinant = ab.dot(p);
        constexpr float epsilon = 1e-6f;
        const float det = float(determinant);
        if (both ? (determinant > -epsilon && det < epsilon) : determinant < epsilon) return false;
        const Vector offset = origin - a;
        const float limit = both ? 1 : det;
        const float divisor = both ? det : 1;
        const float u = float(offset.dot(p) / divisor);
        if (std::signbit(u) || u > limit) return false;
        const Vector q = Vector(offset.store()).cross(ab);
        const float v = float(direction.dot(q) / divisor);
        if (std::signbit(v) || double(u) + v > limit) return false;
        const double t = ac.dot(q.store()) / det;
        if (t <= 0 || float(t) >= distance) return false;
        distance = float(t);
        const float first = both ? u : u / det;
        const float second = both ? v : v / det;
        mesh.barycentricU = reversed ? second : first;
        mesh.barycentricV = reversed ? first : second;
        return true;
    }
};

float component(const NativeScoreVector& v, int axis) {
    return axis == 0 ? v.x : axis == 1 ? v.y : v.z;
}

bool crossesBox(const Mesh& mesh, const NativeScoreVector& start, const NativeScoreVector& end) {
    const auto inside = [&](const NativeScoreVector& point, int axis) {
        const auto x = component(point, axis);
        return x >= component(mesh.minimum, axis) && x <= component(mesh.maximum, axis);
    };
    if (inside(start, 0) && inside(start, 1) && inside(start, 2)) return true;
    for (int axis = 0; axis < 3; ++axis) {
        const double a = component(start, axis), b = component(end, axis);
        for (const auto* side : {&mesh.minimum, &mesh.maximum}) {
            const double plane = component(*side, axis);
            if (std::abs(b - plane) > FLT_EPSILON &&
                std::signbit(float(a - plane)) == std::signbit(float(b - plane))) continue;
            const double t = (plane - a) / (b - a);
            if (!(t >= 0)) continue;
            const auto p = (Vector(start) + (Vector(end) - start) * t).store();
            if (inside(p, (axis + 1) % 3) && inside(p, (axis + 2) % 3)) return true;
        }
    }
    return false;
}

struct GridWalk {
    int cell[3], step[3], stop[3];
    double next[3], interval[3], advance[3];
    double travelled = 0;

    GridWalk(const Mesh& mesh, const NativeScoreVector& origin, const NativeScoreVector& direction) {
        for (int i = 0; i < 3; ++i) {
            const double size = component(mesh.cellSize, i);
            const double p = component(origin, i), d = component(direction, i);
            const double position = p / size;
            cell[i] = int(std::floor(position));
            advance[i] = std::abs(d);
            step[i] = d > 0 ? 1 : -1;
            stop[i] = d > 0 ? mesh.cellMaximum[i] + 1 : mesh.cellMinimum[i] - 1;
            const double edge = d > 0 ? std::ceil(position) : std::floor(position);
            next[i] = d == 0 ? FLT_MAX : (edge * size - p) * (1 / d);
            interval[i] = d == 0 ? 0 : (1 / std::abs(d)) * size;
        }
    }

    bool inside(const Mesh& mesh) const {
        for (int i = 0; i < 3; ++i)
            if (cell[i] < mesh.cellMinimum[i] || cell[i] > mesh.cellMaximum[i]) return false;
        return true;
    }

    bool move(int skip, float distance) {
        // Equal crossing times prefer Z, then Y, then X.
        while (travelled <= double(distance) + 1) {
            const int xy = next[0] < next[1] ? 0 : 1;
            const int axis = next[xy] < next[2] ? xy : 2;
            const int before = cell[axis];
            cell[axis] += step[axis];
            if (cell[axis] == stop[axis]) return false;
            next[axis] += interval[axis];
            travelled += advance[axis];
            if (skip <= 0 || (before >> skip) != (cell[axis] >> skip)) return true;
        }
        return false;
    }
};

int traceUnitRay(Mesh& mesh, const NativeScoreVector& origin, const NativeScoreVector& direction,
                 float& distance, int excluded) {
    if (!(distance > 0)) return -1;
    const auto end = (Vector(origin) + Vector(direction) * distance).store();
    if (!crossesBox(mesh, origin, end)) return -1;
    clearVisits(mesh);
    if (excluded >= 0 && excluded < mesh.triangleCount) markVisited(mesh, excluded);

    float best = distance;
    GroundRay ray{origin, direction, best};
    GridWalk walk(mesh, origin, direction);
    int hit = -1;
    const int steps = int(double(distance) * 4 / mesh.cellSize.x);
    for (int i = 0; i < steps; ++i) {
        int skip = 0;
        if (walk.inside(mesh)) {
            const auto& c = walk.cell;
            const auto cell = findCell(*mesh.tree, c[0], c[1], c[2]);
            if (cell.slot) {
                const int id = traceNode(mesh, static_cast<Node*>(*cell.slot), ray);
                if (id != -1) hit = id;
            } else skip = cell.emptyLevels - 1;
        }
        if (!walk.move(skip, best)) break;
    }
    if (hit != -1) distance = best;
    return hit;
}

bool anyGround(NativeVehicleGroundMeshes& meshes, const NativeScoreVector& origin,
               const NativeScoreVector& direction, float distance) {
    const double length = Vector(direction).length();
    if (length == 0) return false;
    const auto unit = (Vector(direction) / length).store();
    for (int i = 0; i < meshes.count; ++i) {
        auto* mesh = meshes.entries[i].mesh;
        float limit = float(distance * length);
        if (mesh && traceUnitRay(*mesh, origin, unit, limit, -1) >= 0) return true;
    }
    return false;
}

using Record = NativeVehicleGroundCloneRecord;
using MeshCache = NativeVehicleGroundMeshClone;
using Collection = NativeVehicleGroundCollectionClone;

void prepareTriangle(const Mesh& mesh, int id, Record& record) {
    const auto& triangle = mesh.triangles[id];
    const auto& bounds = mesh.triangleBounds[id];
    for (int i = 0; i < 3; ++i) record.vertices[i] = mesh.vertices[triangle.vertices[i]];
    record.center = bounds.center;
    record.radiusSquared = bounds.radiusSquared;
    record.radius = float(std::sqrt(double(bounds.radiusSquared)));
    record.plane = float(-Vector(record.vertices[0]).dot(record.normal));
    record.prepared = 1;
}
void prepareEdges(Record& record) {
    for (int i = 0; i < 3; ++i) {
        const Vector from = record.vertices[i], to = record.vertices[(i + 1) % 3];
        const auto side = Vector(record.normal).cross(to - from).unit().store();
        record.inward[i] = side;
        record.edgePlanes[i] = float(-Vector(side).dot(from));
    }
    record.prepared = 2;
}

// A physical element is a sphere when its axis is zero and a capsule
// otherwise. Clip the centre line against the three edge planes first.
// When it misses the face, compare the closest points on the finite edges.
struct GroundElement {
    const NativePhysicalSegmentElement& element;
    NativeScoreVector& onElement;
    NativeScoreVector& onTriangle;
    float& separation;
    Vector direction;

    bool intersects(const Node&) const { return true; }

    bool edges(const Vector (&vertices)[3]) const {
        const Vector start = element.firstCopy;
        const Vector axis = element.normalizedDisplacement;
        float best = 0;
        NativeScoreVector surface{}, contact{};
        for (int i = 0; i < 3; ++i) {
            const Vector a = vertices[i];
            const Vector edge = vertices[(i + 1) % 3] - a;
            const double length = edge.length();
            const Vector unit = length == 0 ? Vector{} : Vector{
                float(float(edge.x) / length), float(float(edge.y) / length), edge.z / length};
            const double cosine = axis.dot(unit);
            const double determinant = 1 - cosine * cosine;
            const Vector along = unit.store();
            const double closest = determinant == 0 ? 0.5 :
                (start - a).dot(along - axis * cosine) / determinant;
            const auto first = a + along * std::clamp(closest, 0.0, double(float(length)));
            const float t = std::clamp(float((first - start).dot(axis)), 0.0f, element.length);
            const Vector shift = axis * t;
            const auto u = std::clamp(float((start + shift - a).dot(along)), 0.0f, float(length));
            const Vector q = a + along * u;
            const Vector p = start + Vector(shift.store());
            const double distance = (q - p).length();
            const double gap = distance - element.radius;
            if (gap >= best) continue;
            best = float(gap);
            const Vector center{float(p.x), float(p.y), p.z};
            Vector normal;
            if (distance == 0) {
                const Vector perpendicular = along.cross(axis);
                const float size = float(perpendicular.length());
                if (size != 0)
                    normal = Vector{float(perpendicular.x), perpendicular.y, float(perpendicular.z)} / size;
            } else normal = (center - q) / float(distance);
            surface = (Vector(center.store()) - Vector(normal.store()) * element.radius).store();
            contact = q.store();
        }
        if (best >= 0 || best >= separation) return false;
        separation = best;
        onElement = surface;
        onTriangle = contact;
        return true;
    }

    bool triangle(Mesh& mesh, int id, unsigned flags, Record* cache = nullptr) const {
        const auto& bounds = mesh.triangleBounds[id];
        const Vector normal = cache ? cache->normal : bounds.normal;
        const double facing = normal.dot(direction);
        if (!(flags & 2) && facing > 0.001f) return false;
        if (!(flags & 1) && facing < -0.001f) return false;
        if (cache && !cache->prepared) prepareTriangle(mesh, id, *cache);
        const auto& indices = mesh.triangles[id].vertices;
        Vector vertices[3];
        for (int i = 0; i < 3; ++i)
            vertices[i] = cache ? cache->vertices[i] : mesh.vertices[indices[i]];
        const Vector start = element.firstCopy, end = element.secondCopy;
        const double radius = element.radius;
        double height;
        float finish;
        if (Vector(element.normalizedDisplacement).squared() == 0) {
            const Vector offset = start - (cache ? cache->center : bounds.center);
            height = offset.dot(normal);
            finish = float(height);
            if (std::abs(height) > radius) return false;
            const double planar = Vector(offset.store()).squared() - double(finish) * finish;
            if (planar > double(cache ? cache->radiusSquared : bounds.radiusSquared) + element.radiusSquared) return false;
        } else {
            const double plane = cache ? -cache->plane : normal.dot(vertices[0]);
            height = normal.dot(start) - plane;
            const double other = normal.dot(end) - plane;
            finish = float(other);
            const bool nearerStart = std::abs(other) >= std::abs(height);
            const double far = nearerStart ? finish : height;
            const double nearHeight = nearerStart ? height : finish;
            if (far < 0 ? nearHeight < -radius : nearHeight > radius) return false;
        }

        if (cache && cache->prepared < 2) prepareEdges(*cache);
        float entry = 0, exit = 1;
        for (int i = 0; i < 3; ++i) {
            const Vector a = vertices[i];
            const Vector inward = cache ? Vector(cache->inward[i]) : normal.cross(vertices[(i + 1) % 3] - a).unit();
            const double plane = cache ? -cache->edgePlanes[i] : inward.dot(a);
            const double from = inward.dot(start) - plane;
            const double to = inward.dot(end) - plane;
            if (from < 0 && to < 0) {
                if ((std::max)(from, to) < -radius) return false;
                return edges(vertices);
            }
            if (from < 0) entry = (std::max)(entry, float(from / (from - to)));
            else if (to < 0) exit = (std::min)(exit, float(from / (from - to)));
        }
        if (entry > exit) return edges(vertices);

        const float initial = float(height);
        const double slope = double(finish) - initial;
        const double first = initial + slope * entry;
        const double last = initial + slope * exit;
        if ((first <= -radius && last <= -radius) ||
            (float(first) >= radius && last >= radius)) return false;
        const bool atEntry = float(first) < last;
        // The cached exit point retains full precision through the depth
        // comparison. Rounding early can change which adjacent face wins.
        const double depth = cache && !atEntry ? last - radius :
            double(float((atEntry ? float(first) : last) - radius));
        if (depth >= 0 || depth >= separation) return false;
        const auto center = start + Vector(element.displacement) * (atEntry ? entry : exit);
        const auto surface = center - normal * radius;
        separation = float(depth);
        onElement = surface.store();
        onTriangle = (surface - normal * depth).store();
        return true;
    }
};

int traceElement(Mesh& mesh, const NativePhysicalSegmentElement& element,
                 NativeScoreVector& onElement, NativeScoreVector& onTriangle,
                 float& separation, const NativeScoreVector& direction) {
    if (mesh.minimum.x > mesh.maximum.x || mesh.minimum.y > mesh.maximum.y ||
        mesh.minimum.z > mesh.maximum.z) return -1;
    for (int i = 0; i < 3; ++i) {
        if (component(mesh.minimum, i) > component(element.maximum, i)
            || component(mesh.maximum, i) < component(element.minimum, i)) return -1;
    }
    clearVisits(mesh);
    int low[3], high[3];
    for (int i = 0; i < 3; ++i) {
        const double scale = component(mesh.cellSize, i);
        low[i] = (std::max)(mesh.cellMinimum[i], int(std::floor(component(element.minimum, i) / scale)));
        high[i] = (std::min)(mesh.cellMaximum[i], int(std::floor(component(element.maximum, i) / scale)));
    }
    const GroundElement query{element, onElement, onTriangle, separation, direction};
    int hit = -1;
    for (int z = low[2]; z <= high[2]; ++z)
        for (int y = low[1]; y <= high[1]; ++y)
            for (int x = low[0]; x <= high[0]; ++x) {
                const auto cell = findCell(*mesh.tree, x, y, z);
                if (!cell.slot) continue;
                const int id = traceNode(mesh, static_cast<Node*>(*cell.slot), query);
                if (id != -1) hit = id;
            }
    return hit;
}
bool validBounds(const NativeScoreVector& lo, const NativeScoreVector& hi) {
    return lo.x <= hi.x && lo.y <= hi.y && lo.z <= hi.z;
}
bool overlaps(const NativeScoreVector& lo, const NativeScoreVector& hi,
              const NativeScoreVector& otherLo, const NativeScoreVector& otherHi) {
    return validBounds(lo, hi) && validBounds(lo, otherHi) && validBounds(otherLo, hi);
}
void extendBounds(NativeVehicleGroundClone& clone, const NativeScoreBoundingBox& box) {
    if (!validBounds(box.minimum, box.maximum)) return;
    auto& lo = clone.minimum;
    auto& hi = clone.maximum;
    lo.x = (std::min)(lo.x, box.minimum.x);
    lo.y = (std::min)(lo.y, box.minimum.y);
    lo.z = (std::min)(lo.z, box.minimum.z);
    hi.x = (std::max)(hi.x, box.maximum.x);
    hi.y = (std::max)(hi.y, box.maximum.y);
    hi.z = (std::max)(hi.z, box.maximum.z);
}

Record& addRecord(ScoreNativeTable<Record>& table) {
    if (table.count == table.capacity) {
        const unsigned capacity = (unsigned(table.count) + 64u) & ~63u;
        auto* allocator = table.allocator;
        auto* items = static_cast<Record*>(allocator->methods->reallocate(
            allocator, table.entries, capacity * sizeof(Record)));
        const auto bytes = allocator->methods->blockSize(allocator, items);
        if (!items) {
            const int index = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, 1, sizeof(Record), nullptr, 64);
            if (index < 0) throw std::bad_alloc();
            return table.entries[index];
        }
        table.capacity = bytes / sizeof(Record);
        table.entries = items;
    }
    return table.entries[table.count++];
}

// The query is local to this traversal. Nested queries cannot overwrite the
// target mesh, clipping bounds or the triangle table of an outer traversal.
struct GatherTriangles {
    MeshCache& cache;
    const NativeScoreBoundingBox& box;
    const NativeGroundTriangleBounds* triangles;

    void visit(const Node* node) const {
        while (node->left) {
            visit(node->left);
            node = node->right;
        }
        for (auto* packed = node->triangleBegin; packed < node->triangleEnd; ++packed) {
            const unsigned id = *packed & 0x00ffffffu;
            auto& word = cache.visited.words[id >> 5];
            const unsigned mask = 1u << (id & 31);
            if (word & mask) continue;
            const auto& triangle = triangles[id];
            double distance = 0;
            for (int i = 0; i < 3; ++i) {
                const double c = component(triangle.center, i);
                const double lo = component(box.minimum, i), hi = component(box.maximum, i);
                const double gap = c < lo ? c - lo : c > hi ? c - hi : 0;
                distance += gap * gap;
            }
            if (distance > triangle.radiusSquared) continue;
            auto& record = addRecord(cache.records);
            record.packedTriangle = packed;
            record.prepared = 0;
            record.normal = triangle.normal;
            word |= mask;
        }
    }
};

void gatherMesh(const Mesh& mesh, MeshCache& cache, const NativeScoreBoundingBox& box) {
    auto& bounds = cache.base;
    if (overlaps(mesh.minimum, mesh.maximum, box.minimum, box.maximum)) {
        if (validBounds(bounds.minimum, bounds.maximum) &&
            validBounds(bounds.minimum, box.minimum) && validBounds(box.maximum, bounds.maximum))
            return;
        const GatherTriangles gather{cache, box, mesh.triangleBounds};
        int low[3], high[3];
        for (int i = 0; i < 3; ++i) {
            const double scale = component(mesh.cellSize, i);
            low[i] = (std::max)(mesh.cellMinimum[i], int(std::floor(component(box.minimum, i) / scale)));
            high[i] = (std::min)(mesh.cellMaximum[i], int(std::floor(component(box.maximum, i) / scale)));
        }
        for (int z = low[2]; z <= high[2]; ++z)
            for (int y = low[1]; y <= high[1]; ++y)
                for (int x = low[0]; x <= high[0]; ++x) {
                    const auto cell = findCell(*mesh.tree, x, y, z);
                    if (cell.slot && *cell.slot) gather.visit(static_cast<Node*>(*cell.slot));
                }
    }
    extendBounds(bounds, box);
    if (cache.ratioDenominator < 0) cache.ratioDenominator = cache.records.count;
}

void gatherCollection(Collection& collection, const NativeScoreBoundingBox& box) {
    for (int i = 0; i < collection.meshes.count; ++i) {
        auto& entry = collection.meshes.entries[i];
        if (entry.clone) gatherMesh(*entry.source->mesh, *entry.clone, box);
    }
    extendBounds(collection.base, box);
}

int traceCache(Mesh& mesh, MeshCache& cache, const GroundElement& query) {
    if (!overlaps(cache.base.minimum, cache.base.maximum,
            query.element.minimum, query.element.maximum)) return -1;
    int hit = -1;
    for (int i = cache.records.count - 1; i >= 0; --i) {
        auto& record = cache.records.entries[i];
        const auto packed = *record.packedTriangle;
        const auto flags = packed >> 24;
        if ((flags & mesh.excludedTriangleFlags) || !(flags & mesh.includedTriangleFlags)) continue;
        const int id = packed & 0x00ffffffu;
        if (query.triangle(mesh, id, flags, &record)) hit = id;
    }
    return hit;
}

bool traceCollection(NativeVehicleGroundRegistry& registry, Collection& collection,
                     const GroundElement& query, int& material, NativeScoreVector& normal) {
    if (collection.revision != registry.revision) {
        const NativeScoreBoundingBox old{collection.base.minimum, collection.base.maximum};
        RefreshVehicleGroundCollection(collection, registry.meshes, registry.revision);
        gatherCollection(collection, old);
    }
    bool hit = false;
    for (int i = 0; i < collection.meshes.count; ++i) {
        const auto& entry = collection.meshes.entries[i];
        if (!entry.clone) continue;
        auto& mesh = *entry.source->mesh;
        const int id = traceCache(mesh, *entry.clone, query);
        if (id < 0) continue;
        material = entry.source->triangleMaterials[id];
        normal = mesh.triangleBounds[id].normal;
        hit = true;
    }
    return hit;
}
} // namespace

NativeVehicleGroundCollectionClone* __cdecl CreatePhysicalGroundCache() {
    auto& registry = GameVehiclePhysicalRuntime::Required().state.groundRegistry;
    return CreateVehicleGroundCollectionClone(registry.meshes, registry.revision);
}
void __fastcall GatherPhysicalGround(Collection* collection, const NativeScoreBoundingBox* bounds) {
    auto& registry = GameVehiclePhysicalRuntime::Required().state.groundRegistry;
    RefreshVehicleGroundCollection(*collection, registry.meshes, registry.revision);
    gatherCollection(*collection, *bounds);
}
float __fastcall TracePhysicalGroundCache(const NativePhysicalSegmentElement* element,
    NativeScoreVector* onElement, NativeScoreVector* onTriangle, NativeScoreVector* normal,
    Collection* collection, int* material) {
    auto& registry = GameVehiclePhysicalRuntime::Required().state.groundRegistry;
    float separation = 1;
    const GroundElement query{*element, *onElement, *onTriangle, separation, {}};
    if (!traceCollection(registry, *collection, query, *material, *normal)) return FLT_MAX;
    *normal = (-Vector(*normal)).store();
    return separation;
}

void* __fastcall FindVehicleGroundTreeLeaf(NativeGroundTreeBranch* tree, void*,
    std::uint32_t x, std::uint32_t y, std::uint32_t z, std::uint32_t span) {
    const auto cell = descend(tree, x, y, z, span);
    // External callers distinguish a pointer to a leaf slot from a small
    // integer encoding the depth of a missing branch.
    return cell.slot ? cell.slot : reinterpret_cast<void*>(cell.emptyLevels);
}

std::int32_t TraceVehicleGroundElement(NativeVehicleGroundMesh* mesh,
    const NativePhysicalSegmentElement* element, NativeScoreVector* elementContact,
    NativeScoreVector* triangleContact, float* separation, const NativeScoreVector* direction) {
    return traceElement(*mesh, *element, *elementContact, *triangleContact, *separation, *direction);
}
// A hit narrows the next search. Keep visiting later meshes with the updated
// distance, even when the first mesh already reported a contact.
template<class Trace>
static std::uint32_t traceGroundEntries(NativeVehicleGroundMeshes& meshes, Trace trace) {
    std::uint32_t hit = 0;
    for (std::int32_t i = 0; i < meshes.count; ++i) {
        auto* mesh = meshes.entries[i].mesh;
        if (mesh && trace(mesh) != -1) hit = 1;
    }
    return hit;
}

std::uint32_t __fastcall TraceGroundElements(NativeVehicleGroundMeshes* meshes, void*,
    const NativePhysicalSegmentElement* element, NativeScoreVector* elementContact,
    NativeScoreVector* triangleContact, float* separation, const NativeScoreVector* direction) {
    return traceGroundEntries(*meshes, [&](NativeVehicleGroundMesh* mesh) {
        return TraceVehicleGroundElement(mesh, element, elementContact, triangleContact, separation, direction);
    });
}

std::uint32_t __fastcall TraceGroundRay(NativeVehicleGroundMeshes* meshes, void*,
    const NativeScoreVector* point, const NativeScoreVector* direction, float* distance) {
    return traceGroundEntries(*meshes, [&](NativeVehicleGroundMesh* mesh) {
        return TraceVehicleGroundMesh(mesh, point, direction, distance, -1);
    });
}

std::uint8_t TracePhysicalGroundElement(const NativePhysicalSegmentElement* element,
    NativeScoreVector* elementContact, NativeScoreVector* triangleContact,
    float* separation, const NativeScoreVector* direction) {
    return static_cast<std::uint8_t>(TraceGroundElements(&GameVehicleFactory::Required().state.groundMeshes,
        nullptr, element, elementContact, triangleContact, separation, direction));
}

std::uint8_t __fastcall TracePhysicalGroundDistance(const NativeScoreVector* point,
    const NativeScoreVector* direction, float distance) {
    return anyGround(GameVehicleFactory::Required().state.groundMeshes, *point, *direction, distance);
}

std::int32_t TraceVehicleGroundMesh(NativeVehicleGroundMesh* mesh,
    const NativeScoreVector* point, const NativeScoreVector* direction,
    float* distance, std::int32_t excludedTriangle) {
    const float length = float(Vector(*direction).length());
    if (length == 0) return -1;
    const auto unit = (Vector(*direction) / length).store();
    float limit = *distance * length;
    const int hit = traceUnitRay(*mesh, *point, unit, limit, excludedTriangle);
    if (hit >= 0) *distance = limit / length;
    return hit;
}

std::uint8_t TraceVehicleGroundMeshes(NativeVehicleGroundMeshes& meshes,
    const NativeScoreVector* point, const NativeScoreVector* direction,
    float* distance, std::int32_t* material) {
    std::uint8_t hit = 0;
    auto count = meshes.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto& entry = meshes.entries[index]; //006d41f4 reloads the table each iteration
        if (entry.mesh) {
            const auto triangle = TraceVehicleGroundMesh(entry.mesh, point, direction, distance, -1);
            if (triangle != -1) {
                *material = entry.triangleMaterials[triangle];
                hit = 1;
            }
            // 006d4242/4b re-read count after each actual trace; null entries
            // continue with the previously captured table and count.
            count = meshes.count;
        }
    }
    return hit;
}

std::uint8_t TracePhysicalGround(const NativeScoreVector* point,
    const NativeScoreVector* direction, float* distance, std::int32_t* material) {
    // The original fastcall wrapper supplies the real009309e0 owner in ECX.
    return TraceVehicleGroundMeshes(GameVehicleFactory::Required().state.groundMeshes,
        point, direction, distance, material);
}

std::uint8_t __fastcall TracePhysicalGroundNormal(const NativeScoreVector* point,
    const NativeScoreVector* direction,float* distance,NativeScoreVector* normal,
    std::int32_t* material) {
    auto& meshes=GameVehicleFactory::Required().state.groundMeshes;
    std::uint8_t hit=0;
    auto count=meshes.count;
    for(std::int32_t index=0;index<count;++index) {
        auto& entry=meshes.entries[index]; //006d40bc reloads the table even for null meshes
        if(entry.mesh) {
            const auto triangle=TraceVehicleGroundMesh(entry.mesh,point,direction,distance,-1);
            if(triangle!=-1) {
                *material=entry.triangleMaterials[triangle];
                //006d4105 reloads the same entry after writing material. Each
                //normal word is read immediately before its destination store.
                const auto* source=&entry.mesh->triangleBounds[triangle].normal;
                normal->x = source->x;
                normal->y = source->y;
                normal->z = source->z;
                hit=1;
            }
            count=meshes.count; //006d413c/006d4141, after every real trace
        }
    }
    return hit;
}

}
