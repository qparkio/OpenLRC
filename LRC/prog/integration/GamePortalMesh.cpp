#include "GamePortalRuntime.h"
#include "GameApplicationSceneLoading.h"
#include "GameMeshDagExport.h"
#include "recovery/foundation_sort.h"
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace lrc::game {
namespace portal {
namespace {
using Mesh = NativeGameSectorGeometry;
using InputFace = dagor_native::shaders::ShaderMeshInputFace;
using Faces = std::vector<InputFace>;
using Indices = std::vector<int>;
using Key = std::uint64_t;
using EdgeMap = std::unordered_map<Key, int>;
constexpr char diagnosticSource[] = "../..\\prog/engine/core\\portvis.cpp";

Key edgeKey(int a, int b) {
    return (Key(std::min(a, b)) << 32) | unsigned(std::max(a, b));
}

Box emptyBounds() {
    return {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
}

void includePoint(Box& box, Point p) {
    auto& lo = box.minimum;
    auto& hi = box.maximum;
    lo.x = std::min(lo.x, p.x);
    lo.y = std::min(lo.y, p.y);
    lo.z = std::min(lo.z, p.z);
    hi.x = std::max(hi.x, p.x);
    hi.y = std::max(hi.y, p.y);
    hi.z = std::max(hi.z, p.z);
}

// A sector is one vertex-connected component with a single material.
// Seed in input order. The engine's sort also fixes the permutation within
// equal groups, which determines the first edge of each portal.
struct GroupedFaces {
    Faces faces;
    Indices groups;
    int count = 0;

    explicit GroupedFaces(const Mesh& mesh) {
        const int n = mesh.faces.count;
        if (n < 0 || mesh.positions.count < 0 || (n && (!mesh.faces.entries || !mesh.positions.entries)))
            throw std::runtime_error("Invalid sector mesh");
        if (!n) return;
        const auto* input = mesh.faces.entries;
        std::vector<Indices> adjacent(mesh.positions.count);
        for (int i = 0; i < n; ++i) {
            for (auto v : input[i].vertices) {
                if (v >= adjacent.size()) throw std::runtime_error("Invalid sector mesh vertex");
                adjacent[v].push_back(i);
            }
        }

        Indices ids(n, -1), todo;
        for (int i = 0; i < n; ++i) {
            if (ids[i] >= 0) continue;
            todo.push_back(i);
            ids[i] = count;
            while (!todo.empty()) {
                const int face = todo.back();
                todo.pop_back();
                for (auto v : input[face].vertices) {
                    for (int other : adjacent[v]) {
                        if (ids[other] >= 0 || input[other].material != input[i].material) continue;
                        ids[other] = count;
                        todo.push_back(other);
                    }
                }
            }
            ++count;
        }

        Indices order(n);
        for (int i = 0; i < n; ++i) order[i] = i;
        foundation::SortRecords(order.data(), n, sizeof(int),
            [](void* data, const void* left, const void* right) {
                auto* group = static_cast<const int*>(data);
                return group[*static_cast<const int*>(left)] - group[*static_cast<const int*>(right)];
            }, ids.data());
        groups.reserve(n);
        faces.reserve(n);
        for (int i : order) {
            groups.push_back(ids[i]);
            faces.push_back(input[i]);
            faces.back().material = static_cast<std::uint16_t>(ids[i]);
        }
    }
};

// Export is only used on a broken authoring mesh. Borrow the selected faces
// for the duration of the write and leave the caller's storage untouched.
void exportMesh(const Mesh& mesh, Faces& faces, const char* file, const char* name) {
    NativeGameMeshPacking packed{};
    std::vector<dagor_native::shaders::ShaderMeshPoint3> points(mesh.positions.count);
    for (int i = 0; i < mesh.positions.count; ++i) {
        auto p = mesh.positions.entries[i];
        points[i] = {p.x, p.y, p.z};
    }
    packed.vertices = {mesh.positions.count, mesh.positions.count, points.data(), nullptr};
    packed.faces = {int(faces.size()), int(faces.size()), faces.data(), nullptr};
    ExportGameMeshDag(file, &packed, &services().state.identity, name);
}

struct Contour {
    Indices vertices;
    int first, second;
    int index = -1;
};

[[noreturn]] void badContour(const Mesh& mesh, const Faces& faces, const Contour& loop,
                             int last, const std::string& reason) {
    Faces connected;
    for (auto face : faces) {
        int hits = 0;
        for (auto v : face.vertices)
            if (int(v) == last || std::find(loop.vertices.begin(), loop.vertices.end(), int(v)) != loop.vertices.end())
                ++hits;
        if (hits >= 2) connected.push_back(face);
    }
    exportMesh(mesh, connected, "bug_portal.dag", "portal_contour_bug");
    auto& log = services().process.Diagnostics();
    log.SetContext(diagnosticSource, 0x50f);
    log.FatalWithShutdown("PortalVisibility error: %s", reason.c_str());
    throw std::runtime_error(reason);
}

struct Border {
    int a, b;
    int faces[2] = {-1, -1};
    bool used = false;
    bool touches(int vertex) const { return a == vertex || b == vertex; }
};

std::vector<Contour> boundaries(const Mesh& mesh, const GroupedFaces& sorted) {
    std::vector<Border> edges;
    EdgeMap lookup;
    for (int i = 0; i < int(sorted.faces.size()); ++i) {
        const auto* v = sorted.faces[i].vertices;
        for (int j = 0; j < 3; ++j) {
            const int a = v[j], b = v[(j + 1) % 3];
            const auto entry = lookup.emplace(edgeKey(a, b), int(edges.size()));
            if (entry.second) edges.push_back({std::min(a, b), std::max(a, b)});
            auto& edge = edges[entry.first->second];
            edge.faces[a == edge.a ? 0 : 1] = i;
        }
    }

    auto group = [&](int face) { return face < 0 ? -1 : sorted.groups[face]; };
    edges.erase(std::remove_if(edges.begin(), edges.end(), [&](const Border& e) {
        return group(e.faces[0]) == group(e.faces[1]);
    }), edges.end());

    std::vector<Contour> contours;
    for (auto& seed : edges) {
        if (seed.used) continue;
        int first = group(seed.faces[0]), second = group(seed.faces[1]);
        int start = seed.a, vertex = seed.b;
        if (first < 0) {
            std::swap(first, second);
            std::swap(start, vertex);
        }
        Contour loop{{start}, first, second};
        seed.used = true;
        do {
            Border* next = nullptr;
            for (auto& edge : edges) {
                if (edge.used || !edge.touches(vertex)) continue;
                if (next) {
                    std::string message = "invalid portal edge, connecting <" + std::to_string(edge.faces[0]) +
                                          "> & <" + std::to_string(edge.faces[1]) + "> faces: branching contour";
                    badContour(mesh, sorted.faces, loop, vertex, message);
                }
                next = &edge;
            }
            if (!next) badContour(mesh, sorted.faces, loop, vertex, "invalid portal: can't close contour");
            const int a = group(next->faces[0]), b = group(next->faces[1]);
            if (!((a == first && b == second) || (a == second && b == first))) {
                std::string message = "invalid portal: portal joins more than 2 sectors\ncontour: ";
                for (int v : loop.vertices) message += std::to_string(v + 1) + "-";
                badContour(mesh, sorted.faces, loop, vertex, message + std::to_string(vertex + 1));
            }
            next->used = true;
            loop.vertices.push_back(vertex);
            vertex = next->a == vertex ? next->b : next->a;
        } while (vertex != start);
        if (loop.vertices.size() < 3)
            badContour(mesh, sorted.faces, loop, vertex, "invalid portal: degenerate contour");
        contours.push_back(std::move(loop));
    }
    return contours;
}

[[noreturn]] void sharedEdge(const Mesh& mesh, Faces& faces, int group, const Edge& edge) {
    char filename[48], node[48];
    std::snprintf(filename, sizeof filename, "bug_sector_%d.dag", group);
    std::snprintf(node, sizeof node, "sector_%3d", group);
    exportMesh(mesh, faces, filename, node);
    auto& log = services().process.Diagnostics();
    log.SetContext(diagnosticSource, 0x1b3);
    log.FatalWithShutdown("bug in sector #%d: edge between faces %d and %d is shared by more than two faces!\n"
                          "capped sector mesh is saved to %s",
                          group, edge.faceIndices[0] + 1, edge.faceIndices[1] + 1, filename);
    throw std::runtime_error("Non-manifold sector mesh");
}

void buildGeometry(Geometry& geometry, const Mesh& mesh, Faces& faces, int group) {
    geometry.group = group;
    auto* heap = lrc_score_host::scoreAllocator;
    geometry.faces.initialize(heap);
    geometry.edges.initialize(heap);
    const auto* points = mesh.positions.entries;
    EdgeMap lookup;
    for (int i = 0; i < int(faces.size()); ++i) {
        const auto* v = faces[i].vertices;
        const Vector a = points[v[0]], b = points[v[1]], c = points[v[2]];
        const Vector area = (c - a).cross(b - a);
        const double magnitude = area.length();
        if (magnitude == 0) continue;
        // The serialized plane starts with the cross product rounded to
        // float, normalized with the length of the unrounded vector.
        Face face{};
        face.normal = (Vector(area.store()) / magnitude).store();
        const Vector normal = face.normal;
        if (!normal.z) continue;
        face.surface = i;
        face.reversed = normal.z < 0;
        const double projection = normal.dot(a);
        face.offset = float(-projection);
        face.plane[0] = float(-normal.x / normal.z);
        face.plane[1] = float(-normal.y / normal.z);
        face.plane[2] = float(projection / normal.z);
        face.bounds = {points[v[0]], points[v[0]]};
        includePoint(face.bounds, points[v[1]]);
        includePoint(face.bounds, points[v[2]]);

        for (int j = 0; j < 3; ++j) {
            const int from = v[j], to = v[(j + 1) % 3];
            const auto entry = lookup.emplace(edgeKey(from, to), geometry.edges.count);
            const int index = entry.first->second;
            if (entry.second) {
                Edge edge{{std::min(from, to), std::max(from, to)}, {i, -1}, {}};
                const Vector origin = points[edge.vertexIndices[0]];
                const Vector delta = Vector(points[edge.vertexIndices[1]]) - origin;
                const Vector side = Vector(delta.y, -delta.x, 0).unit();
                edge.plane[0] = float(side.x);
                edge.plane[1] = float(side.y);
                edge.plane[2] = float(-side.dot(origin));
                append(geometry.edges, edge);
            } else {
                auto& edge = geometry.edges.entries[index];
                if (edge.faceIndices[0] != i) {
                    if (edge.faceIndices[1] >= 0) sharedEdge(mesh, faces, group, edge);
                    edge.faceIndices[1] = i;
                }
            }
            const bool opposite = (from > to) != bool(face.reversed);
            face.edgeIndices[j] = opposite ? index | INT32_MIN : index;
        }
        append(geometry.faces, face);
    }
}

void fillPortal(Portal& aperture, const Mesh& mesh, const Contour& loop) {
    auto* heap = lrc_score_host::scoreAllocator;
    aperture.points.initialize(heap);
    aperture.viewPoints.initialize(heap);
    aperture.clippedPoints.initialize(heap);
    aperture.projectedPoints.initialize(heap);
    aperture.clippedProjectedPoints.initialize(heap);
    aperture.bounds = emptyBounds();
    aperture.projectedBounds[0] = aperture.projectedBounds[1] = FLT_MAX;
    aperture.projectedBounds[2] = aperture.projectedBounds[3] = -FLT_MAX;

    const int count = int(loop.vertices.size());
    ResizeGameShaderTable(aperture.points, count);
    ResizeGameShaderTable(aperture.viewPoints, count);
    auto* points = aperture.points.entries;
    for (int i = 0; i < count; ++i) {
        points[i] = mesh.positions.entries[loop.vertices[i]];
        includePoint(aperture.bounds, points[i]);
    }

    // Use the best conditioned corner of the outline. Its sine is largest
    // when the two directions are perpendicular.
    float best = 0;
    for (int i = 0; i < count; ++i) {
        const Vector a = points[i];
        const Vector u = Vector(points[(i + 1) % count]) - a;
        const Vector v = Vector(points[(i + 2) % count]) - a;
        const double product = u.length() * v.length();
        if (!product) continue;
        auto area = u.cross(v);
        area.x = float(area.x);
        area.y = float(area.y);
        const Vector scaled = area / product;
        const double sine = scaled.length();
        if (sine > best) {
            best = float(sine);
            aperture.normal = (scaled / sine).store();
        }
    }

    const double tolerance = (Vector(aperture.bounds.maximum) - aperture.bounds.minimum).length() * .03;
    for (int i = 1; i < count; ++i) {
        const auto displacement = Vector(points[i]) - points[0];
        if (std::abs(displacement.dot(aperture.normal)) > tolerance) {
            aperture.enabled = true;
            break;
        }
    }
}

void cap(Faces& faces, const Contour& loop, int group) {
    const auto& v = loop.vertices;
    for (int i = 1; i + 1 < int(v.size()); ++i) {
        InputFace face{};
        face.vertices[0] = v.back();
        face.vertices[1] = group == loop.first ? v[i] : v[i - 1];
        face.vertices[2] = group == loop.first ? v[i - 1] : v[i];
        faces.push_back(face);
    }
}

void fillSector(Sector& sector, const Mesh& mesh, const GroupedFaces& sorted, int first, int end,
                const std::vector<Contour>& contours, bool keepTriangles) {
    const int group = sorted.groups[first];
    Faces faces(sorted.faces.begin() + first, sorted.faces.begin() + end);
    sector.bounds = emptyBounds();
    for (const auto& face : faces)
        for (auto v : face.vertices) includePoint(sector.bounds, mesh.positions.entries[v]);
    const Vector padding{.001f, .001f, .001f};
    sector.bounds.minimum = (Vector(sector.bounds.minimum) - padding).store();
    sector.bounds.maximum = (Vector(sector.bounds.maximum) + padding).store();

    for (int i = 0; i < sector.portalIndices.count; ++i) {
        auto& index = sector.portalIndices.entries[i];
        const auto& contour = contours[index];
        cap(faces, contour, group);
        index = contour.index;
    }
    if (keepTriangles) {
        auto& triangles = sector.owner->triangles;
        sector.firstTriangle = triangles.count;
        sector.triangleCount = int(faces.size());
        for (const auto& face : faces) {
            Triangle triangle{};
            for (int j = 0; j < 3; ++j) triangle.indices[j] = std::uint16_t(face.vertices[j]);
            append(triangles, triangle);
        }
    }
    sector.geometry = allocate<Geometry>(lrc_score_host::scoreAllocator);
    buildGeometry(*sector.geometry, mesh, faces, group);
}

// Reserve the registry slots before publishing anything. A failed contour,
// allocation or diagnostics callback must leave previous complexes usable.
template<class T> void reserveAppend(Table<T>& values, int n) {
    if (n < 0 || values.count > INT32_MAX - n) throw std::bad_alloc();
    const int count = values.count;
    ResizeGameShaderTable(values, count + n);
    values.count = count;
}

void buildComplex(Complex& complex, Mesh& mesh) {
    const GroupedFaces sorted(mesh);
    auto contours = boundaries(mesh, sorted);
    auto& r = registry();
    auto* heap = lrc_score_host::scoreAllocator;
    ResizeGameShaderTable(complex.sectors, sorted.count);
    if (sorted.count) std::fill_n(complex.sectors.entries, sorted.count, nullptr);
    for (int i = 0; i < sorted.count; ++i) {
        auto* sector = allocate<Sector>(heap);
        complex.sectors.entries[i] = sector;
        sector->owner = &complex;
        sector->portalIndices.initialize(heap);
        sector->tags.initialize(heap);
    }

    auto release = [](Portal* p) { destroy(p); };
    std::vector<std::unique_ptr<Portal, decltype(release)>> pending;
    int available = r.freePortalIndices.count, total = r.portals.count, outside = 0;
    for (auto& loop : contours) {
        if (total == INT32_MAX) throw std::bad_alloc();
        loop.index = available ? r.freePortalIndices.entries[--available] : total++;
        std::unique_ptr<Portal, decltype(release)> p(allocate<Portal>(heap), release);
        fillPortal(*p, mesh, loop);
        auto attach = [&](int side, int group) {
            if (group < 0) {
                ++outside;
                return;
            }
            auto* sector = complex.sectors.entries[group];
            p->sectors[side] = sector;
            append(sector->portalIndices, int(pending.size()));
        };
        attach(0, loop.first);
        attach(1, loop.second);
        pending.push_back(std::move(p));
    }

    const bool keepTriangles = (services().state.meshOrder & 0xff) != 0;
    if (keepTriangles && sorted.count) {
        ResizeGameShaderTable(complex.points, mesh.positions.count);
        std::copy_n(mesh.positions.entries, mesh.positions.count, complex.points.entries);
    }
    for (int first = 0; first < mesh.faces.count; ) {
        const int group = sorted.groups[first];
        int end = first + 1;
        while (end < mesh.faces.count && sorted.groups[end] == group) ++end;
        fillSector(*complex.sectors.entries[group], mesh, sorted, first, end, contours, keepTriangles);
        first = end;
    }

    reserveAppend(r.complexes, 1);
    reserveAppend(r.portals, total - r.portals.count);
    reserveAppend(r.portalIndices, outside);
    ResizeGameShaderTable(complex.portalIndices, int(contours.size()));
    r.freePortalIndices.count = available;
    r.portals.count = total;
    for (int i = 0; i < int(contours.size()); ++i) {
        const auto& loop = contours[i];
        complex.portalIndices.entries[i] = loop.index;
        r.portals.entries[loop.index] = pending[i].release();
        if (loop.second < 0) r.portalIndices.entries[r.portalIndices.count++] = loop.index;
    }
    if (sorted.count) std::copy(sorted.faces.begin(), sorted.faces.end(), mesh.faces.entries);
    r.complexes.entries[r.complexes.count++] = &complex;
}
} // namespace
} // namespace portal

NativeGamePortalComplex* __fastcall CreateGamePortalVisibilityComplex(NativeGameSectorGeometry* mesh) {
    if (!mesh) throw std::invalid_argument("Missing sector mesh");
    auto* complex = portal::allocate<NativeGamePortalComplex>(lrc_score_host::scoreAllocator);
    portal::initialize(*complex);
    try {
        portal::buildComplex(*complex, *mesh);
        return complex;
    } catch (...) {
        DeleteGamePortalVisibilityComplex(complex, nullptr, 1);
        throw;
    }
}
} // namespace lrc::game
