#include "CameraPoseLifecycle.h"

namespace lrc::core {

CameraPoseState* InitializeCameraPoseState(CameraPoseState& state,
    lrc::foundation::ContainerAllocator& auxiliaryAllocator) {
    state.dispatchToken = 0x00A01790;
    state.field04 = 0;
    state.keys = nullptr;
    state.count = 0;
    state.flags = 0;
    state.auxiliary.data = nullptr;
    state.auxiliary.count = 0;
    state.auxiliary.capacity = 0;
    state.auxiliary.allocator = &auxiliaryAllocator;
    state.field30 = 0;
    state.nearestSegment = 0;
    state.field15 = 0;
    return &state;
}

void ResetCameraPoseState(CameraPoseState& state) {
    state.resetValue18 = 0;
}

CameraPoseCollection* InitializeCameraPoseCollection(CameraPoseCollection& collection,
    lrc::foundation::ContainerAllocator& recordAllocator) {
    collection.records = nullptr;
    collection.count = 0;
    collection.capacity = 0;
    collection.allocator = &recordAllocator;
    collection.controller = nullptr;
    collection.field14 = 0;
    return &collection;
}

std::uint32_t ReadCameraWord(CameraPoseReader& reader) {
    std::uint32_t word;
    reader.read(reader.context, &word, sizeof(word));
    return word;
}

lrc::gui::text_arithmetic::Extended ReadCameraFloat(CameraPoseReader& reader) {
    float value;
    reader.read(reader.context, &value, sizeof(value));
    return lrc::gui::text_arithmetic::Load(value);
}

void* AllocateCameraStorage(lrc::foundation::ContainerAllocator& allocator,
    std::uint32_t bytes) {
    return allocator.allocate(allocator.context, bytes);
}

void LoadCameraPoseKeys(CameraPoseState& state, CameraPoseReader& reader,
    lrc::foundation::ContainerAllocator& keyAllocator) {
    reader.read(reader.context, &state.count, sizeof(state.count));
    const auto requestedBytes = static_cast<std::uint32_t>(state.count) * 52u;
    state.keys = static_cast<CameraPoseKey*>(AllocateCameraStorage(keyAllocator, requestedBytes));
    // This second byte count is recalculated from the state after allocation,
    // as in 006F0587..059A; it is not replaced by the earlier local request.
    const auto readBytes = static_cast<std::uint32_t>(state.count) * 52u;
    reader.read(reader.context, state.keys, readBytes);
    reader.read(reader.context, &state.flags, sizeof(state.flags));
    state.field15 = 0;
}

CameraPoseController BorrowCameraPoseController(const CameraPoseState& state) {
    return {state.keys, static_cast<std::uint32_t>(state.count), state.flags,
        state.nearestSegment};
}

} // namespace lrc::core
