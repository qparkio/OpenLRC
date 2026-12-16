#pragma once
#include "ScoreReplayServices.h"

namespace lrc::game {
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
    for (int index = 0; index < storage->keys.count && index < storage->vehicleSampleCount; ++index) {
        const auto& key = storage->keys.entries[index];
        if (key.vehicle != vehicle || key.parameter != parameter) continue;
        if (start + index >= available) return nullptr;
        return reinterpret_cast<NativeReplaySample*>(writer->data) + static_cast<std::size_t>(start + index);
    }
    return nullptr;
}

inline NativeScoreVector InterpolateReplayVelocity(const NativeScoreVector& previous,
    const NativeScoreVector& current, double weight) noexcept {
    const auto blend = [weight](float a, float b) {
        return static_cast<float>((1.0 - weight) * a + weight * b);
    };
    return {blend(previous.x, current.x), blend(previous.y, current.y), blend(previous.z, current.z)};
}
}
