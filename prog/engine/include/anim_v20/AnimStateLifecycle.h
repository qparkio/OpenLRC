#pragma once

#include <cstdint>

namespace dagor::animation::lifecycle {

// Storage protocols expose ownership operations, not an alternative container.
// Native adapters retain the original Tab allocator and signed count. Host
// adapters use the canonical AnimationSequence and its owning node slots.
struct SequenceStorage {
    virtual ~SequenceStorage() = default;
    virtual std::int32_t count() const = 0;
    virtual void clearAndReleaseNode(std::int32_t index) = 0;
    virtual void releaseItemArray() = 0;
    virtual void releaseSequenceObject() = 0;
};

struct StateStorage {
    virtual ~StateStorage() = default;
    virtual std::int32_t cellCount() const = 0;
    virtual bool isSequence(std::int32_t index) const = 0;
    virtual bool hasSequence(std::int32_t index) const = 0;
    virtual void deleteSequence(std::int32_t index) = 0;
    virtual void releaseAndClearCellArray() = 0;
    // Original offsets, in order: +44, +34, +24, +14. The final +14
    // cleanup is observable if an allocator callback repopulates that Tab.
    virtual void releaseArray(std::uint32_t offset) = 0;
};

void destroySequence(SequenceStorage& storage, std::uint32_t deletingFlags);
void destroyState(StateStorage& storage);

} // namespace dagor::animation::lifecycle
