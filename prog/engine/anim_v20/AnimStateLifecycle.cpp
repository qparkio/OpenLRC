#include "../include/anim_v20/AnimStateLifecycle.h"

namespace dagor::animation::lifecycle {

void destroySequence(SequenceStorage& storage, std::uint32_t deletingFlags) {
    // A node's virtual deletion callback may replace the array or its count.
    // Keep no item reference across clearAndReleaseNode and reread each time.
    for (std::int32_t index = 0; index < storage.count(); ++index) {
        storage.clearAndReleaseNode(index);
    }
    storage.releaseItemArray();
    if ((deletingFlags & 1u) != 0) {
        storage.releaseSequenceObject();
    }
}

void destroyState(StateStorage& storage) {
    std::int32_t count = storage.cellCount();
    for (std::int32_t index = 0; index < count; ++index) {
        if (storage.isSequence(index) && storage.hasSequence(index)) {
            storage.deleteSequence(index);
            // The original reloads the cell Tab only after a real deletion.
            count = storage.cellCount();
        }
    }
    storage.releaseAndClearCellArray();
    storage.releaseArray(0x44);
    storage.releaseArray(0x34);
    storage.releaseArray(0x24);
    storage.releaseArray(0x14);
}

} // namespace dagor::animation::lifecycle
