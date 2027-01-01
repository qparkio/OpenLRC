#include "OrdinaryReplaySlice.h"
#include "GameReplayLua.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>

namespace lrc::game {
namespace {
constexpr float tickDuration = 0.01f;
constexpr std::uint32_t adrenalineTag = 0x64726461u;
constexpr std::uint32_t trickTag = 0x6b697274u;
constexpr std::uint32_t lapTag = 0x2070616cu;

bool ValidFrame(const NativeReplayStorage& storage, std::int32_t frame) {
    return storage.frameIndex.entries && storage.frameCount > 0 &&
           storage.frameCount <= storage.frameIndex.count && frame >= 0 && frame < storage.frameCount;
}

struct EventHeader {
    std::uint32_t tag;
    std::int32_t size;
};
static_assert(sizeof(EventHeader) == 8);

bool ReadEvent(const NativeReplayStorage& storage, std::int32_t cursor, EventHeader& header,
               const void*& payload) {
    const auto* writer = storage.eventWriter;
    if (!writer || !writer->data || writer->length < static_cast<std::int32_t>(sizeof(EventHeader))) return false;
    const auto offset = storage.eventIndex.entries[cursor].byteOffset;
    const auto maxOffset = writer->length - static_cast<std::int32_t>(sizeof(EventHeader));
    // The index stores byte offsets as floats. Compare before truncation.
    if (!std::isfinite(offset) || offset < 0.0f || static_cast<double>(offset) > maxOffset) return false;
    const auto index = static_cast<std::int32_t>(offset);
    const auto* record = writer->data + index;
    std::memcpy(&header, record, sizeof(header));
    if (header.size < 0 || header.size > maxOffset-index) return false;
    payload = record + sizeof(header);
    return true;
}

bool DispatchEvents(NativeReplayStorage* const& owner, std::int32_t& cursor,
                    const float& replayTime, const ScoreNativeTable<NativeRaceReplayHandlerRecord>& handlers,
                    const float* lookahead, const float* lookaheadLimit = nullptr) {
    using Callback = void (__fastcall*)(const void*, std::int32_t, std::uint32_t);
    for (;;) {
        const auto* storage = owner;
        if (!storage || cursor < 0 || cursor > storage->eventCount || storage->eventCount > storage->eventIndex.count)
            return false;
        if (cursor == storage->eventCount) return true;
        if (!storage->eventIndex.entries) return false;
        const auto timestamp = storage->eventIndex.entries[cursor].time;
        const double boundary = static_cast<double>(replayTime) + (lookahead ? *lookahead : 0.0);
        if (!std::isfinite(timestamp) || !std::isfinite(boundary)) return false;
        if (timestamp >= boundary) return true;
        if (lookaheadLimit && timestamp > *lookaheadLimit) return true;

        EventHeader header;
        const void* payload;
        if (!ReadEvent(*storage, cursor, header, payload)) return false;
        // The lookahead table exists in both modes. Its native path takes
        // only the two presentation tags even if another callback is registered.
        if (!lookahead || header.tag == adrenalineTag || header.tag == trickTag) {
            if (handlers.count > 0 && !handlers.entries) return false;
            for (std::int32_t index=0;index<handlers.count;++index) {
                const auto item = handlers.entries[index];
                if (item.tag == header.tag) {
                    if (!item.handler) return false;
                    reinterpret_cast<Callback>(item.handler)(payload, header.size, item.auxiliary);
                }
            }
        }
        ++cursor;
    }
}

bool ValidSmartStep(const NativeReplayStorage& storage, const NativeReplaySmartStep& step) {
    return ValidFrame(storage, step.firstFrame) && step.pastEndFrame >= step.firstFrame &&
           step.pastEndFrame <= storage.frameCount && std::isfinite(step.playbackStart) &&
           std::isfinite(step.playbackEnd) && std::isfinite(step.presentationStart);
}

bool RestoreLapPrefix(NativeReplayStorage& storage, float playbackStart) {
    if (storage.playerCount < 0 || storage.playerCount > storage.playerFlags74.count ||
        (storage.playerCount && !storage.playerFlags74.entries) || storage.eventCount < 0 ||
        storage.eventCount > storage.eventIndex.count || (storage.eventCount && !storage.eventIndex.entries))
        return false;
    if (!storage.playerCount) return true;
    // The player index is encoded as one byte. Publish flags only after
    // validating the whole applicable prefix, including legacy event offsets.
    std::array<std::int32_t, 256> lapFlags{};
    for (std::int32_t cursor=0;cursor<storage.eventCount;++cursor) {
        const auto time = storage.eventIndex.entries[cursor].time;
        if (!std::isfinite(time)) return false;
        if (time >= playbackStart) break;
        EventHeader header;
        const void* payload;
        if (!ReadEvent(storage,cursor,header,payload)) return false;
        if (header.tag != lapTag) continue;
        const auto* bytes = static_cast<const std::uint8_t*>(payload);
        if (header.size < 2 || bytes[0] >= storage.playerCount) return false;
        lapFlags[bytes[0]] = bytes[1];
    }
    const auto count = static_cast<std::size_t>(storage.playerCount);
    const auto copied = std::min(count, lapFlags.size());
    auto* remaining = std::copy_n(lapFlags.begin(), copied, storage.playerFlags74.entries);
    std::fill_n(remaining, count - copied, 0);
    return true;
}
}

bool CanPlayRecordedRace(const NativeReplayStorage& storage) noexcept {
    const auto players = storage.playerCount, samples = storage.vehicleSampleCount;
    if (players <= 0 || players > 256 || samples <= 0 || !ValidFrame(storage, 0) ||
        players > storage.registeredVehicles.count || !storage.registeredVehicles.entries ||
        players > storage.playerFlags74.count || !storage.playerFlags74.entries ||
        samples > storage.keys.count || !storage.keys.entries ||
        storage.eventCount < 0 || storage.eventCount > storage.eventIndex.count ||
        (storage.eventCount && !storage.eventIndex.entries)) return false;
    const auto complete = [&](const NativeReplayWriter* writer, int count, int size) {
        return writer && writer->data && writer->length > 0 &&
            std::int64_t(storage.frameCount) * count == writer->length / size && !(writer->length % size);
    };
    if (!complete(storage.vehicleWriter, samples, sizeof(NativeReplaySample)) ||
        !complete(storage.playerWriter, players, 8)) return false;
    float previous = 0;
    for (int i = 0; i < storage.frameCount; ++i) {
        const auto& frame = storage.frameIndex.entries[i];
        if (!std::isfinite(frame.time) || (i && frame.time <= previous) ||
            frame.byteOffset != float(i * samples * sizeof(NativeReplaySample))) return false;
        previous = frame.time;
    }
    for (int i = 0; i < storage.eventCount; ++i) {
        EventHeader header{};
        const void* data;
        const auto time = storage.eventIndex.entries[i].time;
        if (!std::isfinite(time) || (i && time < previous) || !ReadEvent(storage, i, header, data)) return false;
        previous = time;
    }
    return true;
}

OrdinaryReplayAdvance AdvanceOrdinaryReplayClock(const NativeReplayStorage& storage,
                                                OrdinaryReplayPosition position) {
    if (!ValidFrame(storage,position.frame) || !std::isfinite(position.elapsedTime) ||
        !std::isfinite(position.replayTime)) return OrdinaryReplayAdvance::InvalidRecording;
    const auto newElapsed = static_cast<double>(position.elapsedTime) + tickDuration;
    const auto newTime = static_cast<double>(position.replayTime) + tickDuration;
    auto frame = position.frame;
    // Equality stays on the earlier frame and is expressed by blend == 1.
    while (frame+1 < storage.frameCount) {
        const auto next = storage.frameIndex.entries[frame+1].time;
        if (!std::isfinite(next)) return OrdinaryReplayAdvance::InvalidRecording;
        if (newTime <= next) {
            position.elapsedTime = static_cast<float>(newElapsed);
            position.replayTime = static_cast<float>(newTime);
            position.frame = frame;
            return OrdinaryReplayAdvance::Advanced;
        }
        ++frame;
    }
    return OrdinaryReplayAdvance::RewindRequired;
}

bool RewindOrdinaryReplayPosition(NativeReplayStorage& storage, OrdinaryReplayPosition position) {
    if (!RestoreLapPrefix(storage, 0.0f))
        return false;
    position.frame = position.eventCursor = position.lookaheadCursor = 0;
    position.elapsedTime = position.replayTime = 0.0f;
    return true;
}

bool DispatchOrdinaryReplayEvents(NativeReplayStorage* const& storage, OrdinaryReplayPosition position,
                                  const NativeRaceReplayLifecycleState& lifecycle) {
    return DispatchEvents(storage, position.eventCursor, position.replayTime, lifecycle.ordinaryHandlers, nullptr) &&
           DispatchEvents(storage, position.lookaheadCursor, position.replayTime, lifecycle.smartHandlers,
                          &lifecycle.configuration.eventLookupTime);
}

SmartReplayAdvance AdvanceSmartReplayClock(NativeReplayStorage& storage,
                                          const ScoreNativeTable<NativeReplaySmartStep>& sequence,
                                          std::int32_t& stepIndex, OrdinaryReplayPosition position) {
    if (!ValidFrame(storage,position.frame) || !std::isfinite(position.elapsedTime) ||
        !std::isfinite(position.replayTime) || sequence.count < 0 || sequence.count > sequence.capacity)
        return SmartReplayAdvance::InvalidRecording;
    const auto elapsedTime = static_cast<double>(position.elapsedTime) + tickDuration;
    position.replayTime = static_cast<float>(static_cast<double>(position.replayTime) + tickDuration);
    position.elapsedTime = static_cast<float>(elapsedTime);
    if (!sequence.count) return SmartReplayAdvance::NoSteps;
    if (!sequence.entries || stepIndex < 0 || stepIndex >= sequence.count)
        return SmartReplayAdvance::InvalidRecording;
    const auto& step = sequence.entries[stepIndex];
    if (!ValidSmartStep(storage,step)) return SmartReplayAdvance::InvalidRecording;
    // The recorded clock is rounded to a float before the native frame scan.
    while (position.frame+1 < step.pastEndFrame) {
        const auto next = storage.frameIndex.entries[position.frame+1].time;
        if (!std::isfinite(next)) return SmartReplayAdvance::InvalidRecording;
        if (next >= position.replayTime) return SmartReplayAdvance::Advanced;
        ++position.frame;
    }
    const bool rewind = stepIndex+1 == sequence.count;
    stepIndex = rewind ? 0 : stepIndex+1;
    const auto& target = sequence.entries[stepIndex];
    if (!ValidSmartStep(storage,target) || !RestoreLapPrefix(storage,target.playbackStart))
        return SmartReplayAdvance::InvalidRecording;
    position.frame = target.firstFrame;
    position.elapsedTime = target.presentationStart;
    position.replayTime = target.playbackStart;
    position.eventCursor = 0;
    if (!rewind) {
        while (position.eventCursor+1 < storage.eventCount) {
            const float next = storage.eventIndex.entries[position.eventCursor+1].time;
            if (!std::isfinite(next)) return SmartReplayAdvance::InvalidRecording;
            if (next > position.replayTime) break;
            ++position.eventCursor;
        }
    }
    position.lookaheadCursor = position.eventCursor;
    return rewind ? SmartReplayAdvance::RewindRequired : SmartReplayAdvance::StepChanged;
}

bool DispatchSmartReplayEvents(NativeReplayStorage* const& storage, OrdinaryReplayPosition position,
                               const NativeRaceReplayLifecycleState& lifecycle, const NativeReplaySmartStep& step) {
    const float playbackEnd = step.playbackEnd;
    return std::isfinite(playbackEnd) &&
           DispatchEvents(storage,position.eventCursor,position.replayTime,lifecycle.ordinaryHandlers,nullptr) &&
           DispatchEvents(storage,position.lookaheadCursor,position.replayTime,lifecycle.smartHandlers,
                          &lifecycle.configuration.eventLookupTime,&playbackEnd);
}

bool UpdateOrdinaryReplayInterpolation(const NativeReplayStorage& storage, OrdinaryReplayPosition position) {
    if (!ValidFrame(storage,position.frame)) return false;
    position.interpolation = 0.0f;
    if (position.frame+1 >= storage.frameCount) return true;
    const double current = storage.frameIndex.entries[position.frame].time;
    const double next = storage.frameIndex.entries[position.frame+1].time;
    if (!std::isfinite(current) || !std::isfinite(next) || next <= current ||
        !std::isfinite(position.replayTime)) return false;
    position.interpolation = static_cast<float>((position.replayTime-current)/(next-current));
    return true;
}
}
