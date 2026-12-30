#pragma once
#include "ScoreReplayServices.h"

namespace lrc::game {
inline bool ReplayEligible(NativeScoreVehicle* vehicle) {
    if (!vehicle || (vehicle->methods->command(vehicle, 0x10000001u) & 0xffu) == 0)
        return false;
    auto* owner = vehicle->collisionOwner;
    return owner && (owner->methods->query(owner, 0x70637274u) & 0xffu) == 0;
}

inline int ReplayKeyIndex(const NativeReplayStorage& storage, const NativeScoreVehicle* vehicle,
                          std::uint32_t parameter) noexcept {
    if (!storage.keys.entries) return -1;
    for (int i = 0; i < storage.keys.count && i < storage.vehicleSampleCount; ++i) {
        const auto& key = storage.keys.entries[i];
        if (key.vehicle == vehicle && key.parameter == parameter) return i;
    }
    return -1;
}

// The writer stores one record per vehicle segment, in keys order, per frame.
// A recording can end mid-frame when the writer hits its size limit.
inline NativeReplaySample* FindReplaySample(const NativeReplayStorage* storage,
    std::int32_t frame, const NativeScoreVehicle* vehicle, std::uint32_t parameter) noexcept {
    if (!storage || !vehicle || frame < 0 || frame >= storage->frameCount ||
        storage->vehicleSampleCount <= 0 || !storage->keys.entries) return nullptr;
    const auto* writer = storage->vehicleWriter;
    if (!writer || !writer->data || writer->length <= 0) return nullptr;
    const auto available = static_cast<std::uint32_t>(writer->length) / sizeof(NativeReplaySample);
    const auto start = static_cast<std::uint64_t>(frame) * storage->vehicleSampleCount;
    if (start >= available) return nullptr;
    const int index = ReplayKeyIndex(*storage, vehicle, parameter);
    if (index < 0 || start + index >= available) return nullptr;
    return reinterpret_cast<NativeReplaySample*>(writer->data) + static_cast<std::size_t>(start + index);
}

inline NativeScoreVector InterpolateReplayVelocity(const NativeScoreVector& previous,
    const NativeScoreVector& current, double weight) noexcept {
    const auto blend = [weight](float a, float b) {
        return static_cast<float>((1.0 - weight) * a + weight * b);
    };
    return {blend(previous.x, current.x), blend(previous.y, current.y), blend(previous.z, current.z)};
}
}
