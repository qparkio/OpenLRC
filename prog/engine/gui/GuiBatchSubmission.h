#pragma once
#include "GuiTextDrawing.h"

namespace lrc::gui {

// The cache compares only these two words, not the current vertex color.
struct GuiBatchKey {
    std::int32_t textureIndex;
    std::int32_t blendMode;
};

struct GuiCachedGeometry;

struct GuiBatchRegions {
    foundation::RawStorage rectangles;
    foundation::ContainerAllocator* allocator;
};

struct GuiBatch {
    GuiBatchKey key;
    GuiCachedGeometry* geometry;
    GuiBatchRegions* regions;
};
static_assert(sizeof(GuiBatchKey) == 8);
static_assert(sizeof(GuiBatchRegions) == 16);
static_assert(sizeof(GuiBatch) == 16);

struct GuiBatchSubmissionState {
    foundation::RawStorage& batches; // 00934490, GuiBatch elements
    foundation::ContainerAllocator*& allocator; // 0093449C
};

struct GuiBatchSubmissionBindings {
    void* context;
    GuiCachedGeometry* (*acquireGeometry)(void*); // 006126CC
    GuiBatchRegions* (*acquireRegions)(void*); // 00612824
    void (*appendGeometry)(void*, GuiCachedGeometry*, const GuiTextVertex*,
        std::int32_t, const std::int32_t*, std::int32_t); // 0064E338
};

// 006122E8. Search backwards through nonoverlapping batches and retain the
// oldest compatible one before the first overlap barrier. Reversed horizontal
// or vertical bounds do not act as a barrier; a zero-sized interior region can.
// Texture state is read again after acquiring a new
// pair of buffers; the rectangle is copied after appending the geometry.
//
// Storage counts and byte sizes must be valid and nonoverflowing. Permanent
// allocation failure while growing the batch array has no safe native result;
// this recovery preserves the original unchecked insertion result.
void SubmitGuiBatch(GuiBatchSubmissionState, const GuiBatchSubmissionBindings&,
    const GuiBatchKey&, const GuiTextRectangle&, const GuiTextVertex*,
    std::int32_t vertexCount, const std::int32_t*, std::int32_t triangleCount);

} // namespace lrc::gui
