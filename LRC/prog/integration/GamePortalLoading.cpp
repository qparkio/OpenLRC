#include "GamePortalRuntime.h"
#include <algorithm>

namespace lrc::game {
namespace portal {
namespace {
struct Reader {
    NativeCameraInput* input;

    template<class T> void read(T& value) {
        input->methods->read(input, &value, sizeof(T));
    }
    int number() {
        int n;
        read(n);
        return n;
    }

    template<class T> void array(Table<T>& values) {
        const int stride = number();
        const int count = number();
        if (stride < 0 || count < 0 || std::int64_t(stride) * count > INT32_MAX)
            throw std::runtime_error("Invalid PVIS array dimensions");
        if (stride != sizeof(T)) {
            input->methods->seekRelative(input, stride * count);
            return;
        }
        ResizeGameShaderTable(values, count);
        input->methods->read(input, values.entries, stride * count);
    }

    template<class T> void slots(Table<T*>& items) {
        ResizeGameShaderTable(items, number());
        if (items.count) std::fill_n(items.entries, items.count, nullptr);
    }

    void readSector(Sector& sector, Complex& owner) {
        sector.owner = &owner;
        sector.portalIndices.initialize(lrc_score_host::scoreAllocator);
        sector.tags.initialize(lrc_score_host::scoreAllocator);
        read(sector.bounds);
        array(sector.portalIndices);
        sector.visible = std::uint8_t(number());
        sector.previousVisible = std::uint8_t(number());
        sector.firstTriangle = number();
        sector.triangleCount = number();
        if (!number()) return;
        sector.geometry = allocate<Geometry>(lrc_score_host::scoreAllocator);
        auto& geometry = *sector.geometry;
        geometry.edges.initialize(lrc_score_host::defaultAllocator);
        geometry.faces.initialize(lrc_score_host::defaultAllocator);
        array(geometry.edges);
        array(geometry.faces);
        geometry.group = number();
    }

    void readComplex(Complex& complex) {
        initialize(complex);
        array(complex.portalIndices);
        array(complex.points);
        array(complex.triangles);
        slots(complex.sectors);
        for (int i = 0; i < complex.sectors.count; ++i) {
            auto*& sector = complex.sectors.entries[i];
            sector = allocate<Sector>(lrc_score_host::scoreAllocator);
            readSector(*sector, complex);
        }
    }

    Sector* reference() {
        const int group = number();
        const int index = number();
        if (group == -1 || index == -1) return nullptr;
        const auto& groups = registry().complexes;
        if (group < 0 || group >= groups.count) throw std::runtime_error("PVIS complex out of range");
        const auto& sectors = groups.entries[group]->sectors;
        if (index < 0 || index >= sectors.count) throw std::runtime_error("PVIS sector out of range");
        return sectors.entries[index];
    }

    void sectorList(Table<Sector*>& list) {
        slots(list);
        for (int i = 0; i < list.count; ++i) list.entries[i] = reference();
    }

    void readPortal(Portal& aperture) {
        auto* heap = lrc_score_host::scoreAllocator;
        aperture.points.initialize(heap);
        aperture.viewPoints.initialize(heap);
        aperture.clippedPoints.initialize(heap);
        aperture.projectedPoints.initialize(heap);
        aperture.clippedProjectedPoints.initialize(heap);
        array(aperture.points);
        array(aperture.viewPoints);
        array(aperture.clippedPoints);
        array(aperture.projectedPoints);
        array(aperture.clippedProjectedPoints);
        read(aperture.normal);
        read(aperture.bounds);
        read(aperture.projectedBounds);
        aperture.enabled = number() != 0;
        aperture.sectors[0] = reference();
        aperture.sectors[1] = reference();
    }

    Complex* load() {
        auto& r = registry();
        if (number() != 0x01010103) return nullptr;
        array(r.freePortalIndices);
        array(r.portalIndices);
        slots(r.complexes);
        for (int i = 0; i < r.complexes.count; ++i) {
            auto*& complex = r.complexes.entries[i];
            complex = allocate<Complex>(lrc_score_host::scoreAllocator);
            readComplex(*complex);
        }
        slots(r.portals);
        for (int i = 0; i < r.portals.count; ++i) {
            auto*& aperture = r.portals.entries[i];
            aperture = allocate<Portal>(lrc_score_host::scoreAllocator);
            readPortal(*aperture);
        }
        sectorList(r.sectors);
        sectorList(r.visibleSectors);
        sectorList(r.traversalScratch);
        sectorList(r.clipScratch);
        r.outsideVisibility = std::uint8_t(number());
        r.previousOutsideVisibility = std::uint8_t(number());
        read(r.scaleX);
        read(r.scaleY);
        read(r.nearPlane);
        read(r.transform);
        read(r.position);
        const int index = number();
        return index >= 0 && index < r.complexes.count ? r.complexes.entries[index] : nullptr;
    }
};
} // namespace
} // namespace portal

NativeGamePortalComplex* __fastcall LoadNativeGamePortalVisibility(NativeCameraInput* input) {
    ClearGamePortalVisibility();
    try {
        return portal::Reader{input}.load();
    } catch (...) {
        ClearGamePortalVisibility();
        throw;
    }
}
} // namespace lrc::game
