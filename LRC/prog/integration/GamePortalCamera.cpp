#include "GamePortalRuntime.h"
#include <cstring>

namespace lrc::game {
namespace portal {
namespace {
void beginFrame(Registry& r) {
    auto& previous = r.visibleSectors;
    auto& current = r.sectors;
    for (int i = 0; i < previous.count; ++i)
        previous.entries[i]->previousVisible = false;

    ResizeGameShaderTable(previous, current.count);
    if (current.count) std::memcpy(previous.entries, current.entries, current.count * sizeof(Sector*));
    for (int i = 0; i < current.count; ++i) {
        auto& sector = *current.entries[i];
        sector.previousVisible = true;
        sector.visible = 0;
    }
    r.previousOutsideVisibility = r.outsideVisibility;
    r.outsideVisibility = 0;
    current.count = 0;
    r.traversalScratch.count = 0;
}

void addStart(Registry& r, Sector* sector) {
    // Starts are fully visible. Other sectors can be reached through
    // multiple windows and are revisited for each different sight line.
    sector->visible = 2;
    append(r.traversalScratch, sector);
    append(r.sectors, sector);
}

void chooseStarts(Registry& r, const Query* source) {
    if (source) {
        const auto& sectors = owner(source).sectors;
        for (int i = 0; i < sectors.count; ++i)
            if (auto* sector = sectors.entries[i]) addStart(r, sector);
        return;
    }
    const Vector extent{r.nearPlane, r.nearPlane, r.nearPlane};
    const Vector position = r.position;
    const Box bounds{(position - extent).store(), (position + extent).store()};
    const Sphere camera{r.position, r.nearPlane, bounds};
    for (int i = 0; i < r.complexes.count; ++i) {
        const auto& sectors = r.complexes.entries[i]->sectors;
        for (int j = 0; j < sectors.count; ++j) {
            auto* sector = sectors.entries[j];
            if (sector && camera.classify(*sector) != Hit::none) addStart(r, sector);
        }
    }
}

void adjust(const Table<Tag*>& tags, int change) {
    for (int i = 0; i < tags.count; ++i)
        tags.entries[i]->visibilityCount += change;
}

void updateVisibility(Registry& r) {
    for (int i = 0; i < r.visibleSectors.count; ++i) {
        auto* sector = r.visibleSectors.entries[i];
        if (!sector->visible) adjust(sector->tags, -1);
    }
    if (!r.outsideVisibility && r.previousOutsideVisibility) adjust(r.tags, -1);
    for (int i = 0; i < r.sectors.count; ++i) {
        auto* sector = r.sectors.entries[i];
        if (!sector->previousVisible) adjust(sector->tags, 1);
    }
    if (r.outsideVisibility && !r.previousOutsideVisibility) adjust(r.tags, 1);
}
} // namespace
} // namespace portal

void __fastcall SetGamePortalCameraFrustum(const NativeScoreTransform* transform,
        const NativeScoreVector* position, float scaleX, float scaleY, float nearPlane,
        const NativeGamePortalQuery* source) {
    using namespace portal;
    auto& r = registry();
    r.transform = *transform;
    r.position = *position;
    r.scaleX = scaleX;
    r.scaleY = scaleY;
    r.nearPlane = nearPlane;
    beginFrame(r);
    chooseStarts(r, source);

    Point2 corners[]{{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
    const Polygon window{4, 4, corners, nullptr};
    if (!r.traversalScratch.count) {
        r.outsideVisibility = 2;
        traverse(nullptr, window);
    } else {
        for (int i = 0; i < r.traversalScratch.count; ++i)
            traverse(r.traversalScratch.entries[i], window);
    }
    updateVisibility(r);
}
} // namespace lrc::game
