#include "GamePortalRuntime.h"
#include <cstring>

namespace lrc::game {
namespace portal {
namespace {
using Methods = NativeGamePortalRegistrationMethods;

void __fastcall registerInside(const Methods**, void*, Tag* tag, Sector* sector) {
    addUnique(sector->tags, tag);
}

void __fastcall registerOutside(const Methods**, void*, Tag* tag) {
    addUnique(registry().tags, tag);
}

struct Sample {
    Point point;
    bool touches(const Portal& aperture) const {
        const auto& bounds = aperture.bounds;
        const auto& a = bounds.minimum;
        const auto& b = bounds.maximum;
        return point.x >= a.x && point.x <= b.x && point.y >= a.y && point.y <= b.y &&
               point.z >= a.z && point.z <= b.z;
    }
    Hit classify(const Sector& sector) const {
        return sector.geometry && insideGeometry(*sector.geometry, point) ? Hit::intersects : Hit::none;
    }
};

struct Exclusions {
    Table<Sector*> sectors{};
    Exclusions() { sectors.initialize(lrc_score_host::defaultAllocator); }
    ~Exclusions() { sectors.release(); }
    bool has(Sector* sector) const {
        for (int i = 0; i < sectors.count; ++i)
            if (sectors.entries[i] == sector) return true;
        return false;
    }
};

template<class Shape>
void classify(Tag* tag, const Shape& shape, Exclusions* skip = nullptr, Table<Sector*>* collect = nullptr) {
    auto& r = registry();
    if (tag) tag->visibilityCount = 0;
    bool touchesOutside = false;
    bool matched = false;
    bool enclosed = false;
    for (int i = 0; i < r.complexes.count && !enclosed; ++i) {
        const auto& sectors = r.complexes.entries[i]->sectors;
        for (int j = 0; j < sectors.count; ++j) {
            auto* sector = sectors.entries[j];
            if (skip && skip->has(sector)) continue;
            const auto hit = shape.classify(*sector);
            if (hit == Hit::none) continue;
            matched = true;
            if (tag && sector->visible) ++tag->visibilityCount;
            if (collect) addUnique(*collect, sector);
            else r.tagClassifier->inside(&r.tagClassifier, tag, sector);
            if (hit == Hit::inside) {
                enclosed = true;
                break;
            }
            for (int k = 0; !touchesOutside && k < sector->portalIndices.count; ++k) {
                const auto index = sector->portalIndices.entries[k];
                if (index < 0 || index >= r.portals.count) continue;
                const auto* aperture = r.portals.entries[index];
                if (aperture && (!aperture->sectors[0] || !aperture->sectors[1]))
                    touchesOutside = shape.touches(*aperture);
            }
        }
    }
    if (enclosed && !touchesOutside) return;
    if (matched && r.restrictOutsideTags) return;
    if (tag && r.outsideVisibility) ++tag->visibilityCount;
    if (!collect) r.tagClassifier->outside(&r.tagClassifier, tag);
}
} // namespace

const NativeGamePortalRegistrationMethods* registrationMethods() {
    static const Methods methods{reinterpret_cast<decltype(methods.inside)>(&registerInside),
                                 reinterpret_cast<decltype(methods.outside)>(&registerOutside)};
    return &methods;
}
} // namespace portal

void __fastcall BindGamePortalVisibilityTag(NativeGamePortalVisibilityTag* tag,
        const NativeScoreVector* center, float radius, const NativeScoreBoundingBox* bounds) {
    portal::classify(tag, portal::Sphere{*center, radius, *bounds});
}

void __fastcall RegisterGamePortalVisibilityTagGeometry(NativeGamePortalVisibilityTag* tag,
        const NativeScoreVector* center, float radius, const NativeScoreBoundingBox* bounds,
        const ScoreNativeTable<NativeScoreVector>* vertices,
        const ScoreNativeTable<std::array<std::uint32_t, 3>>* triangles, std::uint8_t includeSphere) {
    portal::Exclusions excluded;
    // The visibility file provides two separate arrays of 12-byte samples.
    // The second is read as three raw words by the scene loader. Visibility
    // interprets them as coordinates, without using them as vertex indices.
    for (int i = 0; i < triangles->count; ++i) {
        NativeScoreVector sample;
        std::memcpy(&sample, triangles->entries[i].data(), sizeof sample);
        portal::classify(tag, portal::Sample{sample}, nullptr, &excluded.sectors);
    }
    if (includeSphere) portal::classify(tag, portal::Sphere{*center, radius, *bounds}, &excluded);
    for (int i = 0; i < vertices->count; ++i)
        portal::classify(tag, portal::Sample{vertices->entries[i]}, &excluded);
}
} // namespace lrc::game
