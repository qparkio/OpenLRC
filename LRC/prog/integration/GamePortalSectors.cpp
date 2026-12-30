#include "GamePortalRuntime.h"

namespace lrc::game {
namespace portal {
namespace {
bool overlaps(const Box& a, const Box& b) {
    const auto& lo = a.minimum;
    const auto& hi = a.maximum;
    return lo.x <= hi.x && lo.y <= hi.y && lo.z <= hi.z &&
           lo.x <= b.maximum.x && hi.x >= b.minimum.x &&
           lo.y <= b.maximum.y && hi.y >= b.minimum.y &&
           lo.z <= b.maximum.z && hi.z >= b.minimum.z;
}

bool hitsFace(const Geometry& geometry, int index, Vector p) {
    const auto& face = geometry.faces.entries[index];
    const auto& b = face.bounds;
    if (p.x < b.minimum.x || p.x > b.maximum.x || p.y < b.minimum.y || p.y > b.maximum.y) return false;

    // Project the vertical ray onto XY. Edge indices carry the orientation
    // in the sign bit. On an edge the two incident faces must agree.
    constexpr double tolerance = 0.0001f;
    for (auto oriented : face.edgeIndices) {
        const int edgeIndex = oriented & 0x7fffffff;
        if (edgeIndex >= geometry.edges.count) return false;
        const auto& edge = geometry.edges.entries[edgeIndex];
        const double side = evaluate(edge.plane, p);
        if (oriented < 0 ? side > tolerance : side < -tolerance) return false;
        if (side >= -tolerance && side <= tolerance) {
            const int other = edge.faceIndices[edge.faceIndices[0] == index ? 1 : 0];
            // Some PVIS sectors omit vertical faces but retain their old
            // neighbour indices. An absent face is an open edge.
            if (other >= 0 && other < geometry.faces.count &&
                bool(geometry.faces.entries[other].reversed) != bool(face.reversed))
                return false;
            break;
        }
    }
    return evaluate(face.plane, p) >= p.z;
}

int __fastcall findSector(Complex* complex, void*, float x, float y, float z) {
    for (int i = 0; i < complex->sectors.count; ++i)
        if (contains(*complex->sectors.entries[i], {x, y, z})) return i;
    return -1;
}

void __fastcall bindTag(Complex* complex, void*, Tag* tag, int index) {
    if (index < 0 || index >= complex->sectors.count) return;
    auto& sector = *complex->sectors.entries[index];
    tag->visibilityCount = sector.visible != 0;
    append(sector.tags, tag);
}

void __fastcall removeTag(Complex* complex, void*, Tag* tag) {
    for (int i = 0; i < complex->sectors.count; ++i)
        remove(complex->sectors.entries[i]->tags, tag);
}

Query* __fastcall getQuery(Complex* complex) { return &complex->query; }

const NativeGamePortalVisibilityTagMethods tagMethods{
    reinterpret_cast<decltype(tagMethods.destroy)>(&DestroyGamePortalVisibilityTag)};
const NativeGamePortalComplexMethods complexMethods{
    reinterpret_cast<decltype(complexMethods.destroy)>(&DestroyGamePortalVisibilityComplex),
    reinterpret_cast<decltype(complexMethods.findSector)>(&findSector),
    reinterpret_cast<decltype(complexMethods.bindTag)>(&bindTag),
    reinterpret_cast<decltype(complexMethods.removeTag)>(&removeTag),
    reinterpret_cast<decltype(complexMethods.query)>(&getQuery)};

template<auto member> void initializeTable() {
    (registry().*member).initialize(services().process.Bridge().RequiredScoreAllocator());
    services().RegisterExit([] { (registry().*member).release(); });
}
} // namespace

bool contains(const Sector& sector, Point p) {
    const auto& b = sector.bounds;
    if (p.x < b.minimum.x || p.x > b.maximum.x || p.y < b.minimum.y || p.y > b.maximum.y ||
        p.z < b.minimum.z || p.z > b.maximum.z) return false;
    return sector.geometry && insideGeometry(*sector.geometry, p);
}

bool insideGeometry(const Geometry& geometry, Vector p) {
    int winding = 0;
    for (int i = 0; i < geometry.faces.count; ++i)
        if (hitsFace(geometry, i, p)) winding += geometry.faces.entries[i].reversed ? -1 : 1;
    return winding != 0;
}

bool Sphere::touches(const Portal& aperture) const { return overlaps(bounds, aperture.bounds); }

Hit Sphere::classify(const Sector& sector) const {
    if (!overlaps(bounds, sector.bounds) || !sector.geometry) return Hit::none;
    const auto& geometry = *sector.geometry;
    const Vector delta{radius, radius, radius};
    const Vector low = Vector(center) - delta;
    const Vector high = Vector(center) + delta;
    const Box box{low.store(), high.store()};
    for (int i = 0; i < geometry.faces.count; ++i) {
        const auto& face = geometry.faces.entries[i];
        if (!overlaps(box, face.bounds)) continue;
        bool hit = true;
        for (auto oriented : face.edgeIndices) {
            const int index = oriented & 0x7fffffff;
            if (index >= geometry.edges.count) {
                hit = false;
                break;
            }
            const auto& edge = geometry.edges.entries[index];
            const auto distance = evaluate(edge.plane, center);
            if ((oriented < 0 ? -distance : distance) < -radius) {
                hit = false;
                break;
            }
        }
        if (hit && std::abs(Vector(face.normal).dot(center) + face.offset) <= radius)
            return Hit::intersects;
    }

    // Test the center first, followed by the two opposite diagonal points.
    // The upward ray in the second test reloads the upper Z from the box.
    return insideGeometry(geometry, center) ||
           insideGeometry(geometry, {high.x, high.y, box.maximum.z}) ||
           insideGeometry(geometry, low) ? Hit::inside : Hit::none;
}

void initialize(Complex& complex) {
    complex.methods = &complexMethods;
    complex.query.methods = &debugMethods();
    auto* heap = lrc_score_host::scoreAllocator;
    complex.sectors.initialize(heap);
    complex.portalIndices.initialize(heap);
    complex.points.initialize(heap);
    complex.triangles.initialize(heap);
}

void destroy(Sector* sector) {
    if (!sector) return;
    if (auto* geometry = sector->geometry) {
        geometry->faces.release();
        geometry->edges.release();
        lrc_score_host::releaseAnyMemory(geometry);
    }
    sector->tags.release();
    sector->portalIndices.release();
    lrc_score_host::releaseAnyMemory(sector);
}

void destroy(Portal* aperture) {
    if (!aperture) return;
    aperture->clippedProjectedPoints.release();
    aperture->projectedPoints.release();
    aperture->clippedPoints.release();
    aperture->viewPoints.release();
    aperture->points.release();
    lrc_score_host::releaseAnyMemory(aperture);
}
} // namespace portal

const NativeGamePortalVisibilityTagMethods& GamePortalVisibilityTagMethods() { return portal::tagMethods; }
const NativeGamePortalComplexMethods& GamePortalVisibilityComplexMethods() { return portal::complexMethods; }

void InitializeGamePortalVisibilityStorage() {
    using namespace portal;
    auto& s = registry();
    s.fieldF8 = 0;
    s.fieldFC = 1;
    initializeTable<&Registry::portals>();
    initializeTable<&Registry::freePortalIndices>();
    initializeTable<&Registry::portalIndices>();
    initializeTable<&Registry::tags>();
    initializeTable<&Registry::complexes>();
    initializeTable<&Registry::sectors>();
    initializeTable<&Registry::visibleSectors>();
    initializeTable<&Registry::traversalScratch>();
    initializeTable<&Registry::clipScratch>();
    s.tagClassifier = registrationMethods();
    s.renderModule = nullptr;
    s.consoleProcessor = nullptr;
    s.module = nullptr;
}

void __fastcall UnregisterGamePortalVisibilityTag(NativeGamePortalVisibilityTag* tag) {
    auto& s = portal::registry();
    portal::remove(s.tags, tag);
    for (int i = 0; i < s.complexes.count; ++i) {
        auto* complex = s.complexes.entries[i];
        complex->methods->removeTag(complex, tag);
    }
}

void __fastcall DestroyGamePortalVisibilityTag(NativeGamePortalVisibilityTag* tag, void*, std::uint32_t flags) {
    tag->methods = &portal::tagMethods;
    UnregisterGamePortalVisibilityTag(tag);
    if (flags & 1) lrc_score_host::releaseAnyMemory(tag);
}

namespace {
void releaseComplex(NativeGamePortalComplex* complex, bool recycle) {
    auto& s = portal::registry();
    complex->methods = &portal::complexMethods;
    complex->query.methods = &portal::debugMethods();
    for (int i = complex->sectors.count; i-- > 0;) {
        auto* sector = complex->sectors.entries[i];
        if (!sector) continue;
        if (recycle) {
            portal::remove(s.sectors, sector, true);
            portal::remove(s.visibleSectors, sector, true);
        }
        portal::destroy(sector);
    }
    for (int i = 0; recycle && i < complex->portalIndices.count; ++i) {
        const auto index = complex->portalIndices.entries[i];
        if (index < 0 || index >= s.portals.count || !s.portals.entries[index]) continue;
        portal::destroy(s.portals.entries[index]);
        s.portals.entries[index] = nullptr;
        portal::append(s.freePortalIndices, index);
        portal::remove(s.portalIndices, index, true);
    }
    complex->triangles.release();
    complex->points.release();
    complex->portalIndices.release();
    complex->sectors.release();
}
} // namespace

void __fastcall DeleteGamePortalVisibilityComplex(NativeGamePortalComplex* complex, void*, std::uint32_t flags) {
    releaseComplex(complex, true);
    if (flags & 1) lrc_score_host::releaseAnyMemory(complex);
}

void __fastcall DestroyGamePortalVisibilityComplex(NativeGamePortalComplex* complex) {
    portal::remove(portal::registry().complexes, complex);
    if (complex) DeleteGamePortalVisibilityComplex(complex, nullptr, 1);
}

void ClearGamePortalVisibility() {
    auto& s = portal::registry();
    for (int i = 0; i < s.complexes.count; ++i)
        if (auto* complex = s.complexes.entries[i]) {
            // Complete teardown also handles a short read. Do not follow
            // partially populated index arrays or grow a free list here.
            releaseComplex(complex, false);
            lrc_score_host::releaseAnyMemory(complex);
        }
    s.complexes.release();
    for (int i = 0; i < s.portals.count; ++i) portal::destroy(s.portals.entries[i]);
    s.portals.release();
    s.freePortalIndices.release();
    s.portalIndices.release();
    s.tags.release();
    s.traversalScratch.release();
    s.sectors.release();
    s.visibleSectors.release();
    s.clipScratch.release();
}
} // namespace lrc::game
