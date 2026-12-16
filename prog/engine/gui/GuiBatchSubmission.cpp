#include "GuiBatchSubmission.h"
#include "GuiTextArithmetic.h"

#include <cstring>

namespace lrc::gui {
namespace {

bool Overlaps(const GuiTextRectangle& incoming, const GuiTextRectangle& previous) {
    using namespace text_arithmetic;
    // These branches preserve the x87 unordered decisions in 00612360..
    // 006123AA. In particular, unordered top/bottom is not an empty-height
    // test, while unordered left/right rejects the incoming rectangle.
    const auto left = Load(incoming.left);
    const auto right = Load(incoming.right);
    if (LessOrUnordered(right, left) ||
        Greater(Load(incoming.top), Load(incoming.bottom))) return false;
    return LessOrUnordered(left, Load(previous.right)) &&
        Greater(right, Load(previous.left)) &&
        LessOrUnordered(Load(incoming.top), Load(previous.bottom)) &&
        Greater(Load(incoming.bottom), Load(previous.top));
}

template<class Record>
std::int32_t Append(foundation::RawStorage& storage,
    foundation::ContainerAllocator& allocator, const Record& record) {
    const auto index = storage.count;
    if (index + 1 > storage.capacity) {
        const auto capacity = ((index + 8) / 8) * 8;
        auto* replacement = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, storage.data, capacity * sizeof(Record)));
        const auto bytes = allocator.getSize(allocator.context, replacement);
        if (!replacement) {
            return foundation::InsertRecords(storage, allocator, storage.count,
                1, sizeof(Record), &record, 8);
        }
        storage.data = replacement;
        storage.capacity = static_cast<std::int32_t>(bytes / sizeof(Record));
    }
    const auto appendedIndex = storage.count;
    std::memcpy(storage.data + appendedIndex * sizeof(Record), &record, sizeof(record));
    ++storage.count;
    return appendedIndex;
}

} // namespace

void SubmitGuiBatch(GuiBatchSubmissionState state,
    const GuiBatchSubmissionBindings& bindings, const GuiBatchKey& key,
    const GuiTextRectangle& rectangle, const GuiTextVertex* vertices,
    std::int32_t vertexCount, const std::int32_t* indices,
    std::int32_t triangleCount) {
    GuiBatch* selected = nullptr;
    if (state.batches.count > 0) {
        const GuiBatchKey requested = key;
        auto* batches = reinterpret_cast<GuiBatch*>(state.batches.data);
        for (auto index = state.batches.count - 1; index >= 0; --index) {
            auto& batch = batches[index];
            const auto& regions = batch.regions->rectangles;
            const auto* rectangles = reinterpret_cast<const GuiTextRectangle*>(regions.data);
            bool blocked = false;
            for (std::int32_t region = 0; region < regions.count; ++region) {
                if (Overlaps(rectangle, rectangles[region])) {
                    blocked = true;
                    break;
                }
            }
            if (blocked) break;
            if (batch.key.textureIndex == requested.textureIndex &&
                batch.key.blendMode == requested.blendMode) selected = &batch;
        }
    }

    if (!selected) {
        auto* geometry = bindings.acquireGeometry(bindings.context);
        auto* regions = bindings.acquireRegions(bindings.context);
        const GuiBatch batch{key, geometry, regions};
        const auto index = Append(state.batches, *state.allocator, batch);
        selected = reinterpret_cast<GuiBatch*>(state.batches.data) + index;
    }

    bindings.appendGeometry(bindings.context, selected->geometry, vertices,
        vertexCount, indices, triangleCount);
    const GuiTextRectangle submittedRegion = rectangle;
    auto& regions = *selected->regions;
    Append(regions.rectangles, *regions.allocator, submittedRegion);
}

} // namespace lrc::gui
