#pragma once
#include "GuiBatchSubmission.h"

namespace dagor_native::shaders {
struct ShaderVertexChannel;
class ShaderElement;
}

namespace lrc::gui {

// Borrowed views of the original cache globals. These pools retain their
// allocations between frames; used counts are separate from stored counts.
struct GuiCachePoolStorage {
    foundation::RawStorage& pointers;
    foundation::ContainerAllocator*& allocator;
    std::int32_t& used;
};

struct GuiCachePools {
    GuiCachePoolStorage geometry; // 009344B0..BC, used 009344A8
    GuiCachePoolStorage regions; // 009344C0..CC, used 009344AC
    foundation::RawStorage& channels; // 00934480..88
    foundation::ContainerAllocator*& temporary; // 009B6A30
    dagor_native::shaders::ShaderElement*& element; // 009344A4
};

struct GuiCacheGeometryBindings {
    void* context;
    // Construct into the supplied native-sized reservation (28 bytes). The
    // callback owns the dynamic buffer/driver boundary, not the pointer pool.
    void (*construct)(void*, GuiCachedGeometry*,
        const dagor_native::shaders::ShaderVertexChannel*, std::int32_t channelCount,
        std::int32_t maxVertices, std::int32_t maxFaces); // 0064DFD0
    void (*setElement)(void*, GuiCachedGeometry*, dagor_native::shaders::ShaderElement*); // 0064E0AC
};

// 006126CC and 00612824. Existing geometry is returned as-is; existing region
// records retain their storage and allocator but have their count reset.
// Valid nonnegative counts and successful object allocation are required.
// The original has unchecked dereferences after permanent allocation failure.
GuiCachedGeometry* AcquireGuiCachedGeometry(GuiCachePools&, const GuiCacheGeometryBindings&);
GuiBatchRegions* AcquireGuiBatchRegions(GuiCachePools&);

// 006122D4: no destruction or storage release takes place at this reset.
void ResetGuiCacheUsage(foundation::RawStorage& batches, GuiCachePools&) noexcept;

} // namespace lrc::gui
