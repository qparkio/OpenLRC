#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include "GameReplayOrientation.h"
#include "ReplaySampling.h"
#include "ScoreReplayServices.h"
#include "ReplayExport.h"
#include "GamePlayerCar.h"
#include "integration/GameState.h"
#include <filesystem>
#include <cstdio>
#include "recovery/foundation.h"
#include "recovery/foundation_datablock.h"
#include "recovery/foundation_datablock_text.h"
#include "recovery/foundation_file_streams.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/LrcLog.h"
#include <windows.h>
#include <array>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <exception>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {

ScoreReplayServices* activeReplay = nullptr;
constexpr std::uint32_t resetTag = 0x20747372u;
constexpr const char* saveSource = "../..\\prog/engine/minicore\\saveload.cpp";
constexpr const char* lazySource = "../..\\prog/engine/memory\\lazy_alloc.cpp";

const NativeReplayWriterMethods& boundedMethods();
const NativeReplayWriterMethods& baseMethods();

std::int32_t signedBits(std::uint32_t bits) noexcept {
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

std::int32_t add32(std::int32_t a, std::int32_t b) noexcept {
    return signedBits(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

std::int32_t readSigned(const void* data) noexcept {
    std::int32_t value;
    std::memcpy(&value, data, sizeof(value));
    return value;
}

std::uint32_t readUnsigned(const void* data) noexcept {
    std::uint32_t value;
    std::memcpy(&value, data, sizeof(value));
    return value;
}

void copyPosition(NativeScoreVector& out, const NativeScoreVector& source) noexcept {
    // Native MOV loads/stores each word in this order, without FLD/FSTP.
    std::uint32_t word;
    std::memcpy(&word, &source.x, 4);
    std::memcpy(&out.x, &word, 4);
    std::memcpy(&word, &source.y, 4);
    std::memcpy(&out.y, &word, 4);
    std::memcpy(&word, &source.z, 4);
    std::memcpy(&out.z, &word, 4);
}

void integerOffset(float& offset, std::int32_t position) {
    offset = float(position);
}

// Test the nearer end first. A time unordered against the start is below it.
std::int32_t backwardWindow(float time, float first, float last) {
    if (!(time >= first)) return -1;
    return time > last ? 1 : 0;
}

std::int32_t forwardWindow(float time, float first, float last) {
    if (time > last) return 1;
    return time >= first ? 0 : -1;
}

void releaseReservation(NativeReplayReservation& region) {
    if (region.base) {
        const auto& platform = ScoreReplayServices::Required().MemoryPlatform();
        platform.release(platform.context, region.base, 0, 0x8000u);
        region.base = nullptr;
        region.reserved = region.committed = 0;
    }
    // Failed Reserve() retains reserved when base is null, like 007a889c.
}

void* reserve(NativeReplayReservation& region, std::uint32_t bytes) {
    releaseReservation(region);
    const auto& platform = ScoreReplayServices::Required().MemoryPlatform();
    region.base = platform.allocate(platform.context, nullptr, bytes, 0x2000u, 4u);
    region.reserved = bytes;
    region.committed = 0;
    return region.base;
}

bool commit(NativeReplayReservation& region, std::uint32_t bytes) {
    auto& services = ScoreReplayServices::Required();
    if (bytes > region.reserved) {
        auto& diagnostics = services.Diagnostics();
        diagnostics.SetContext(lazySource, 0x3a);
        diagnostics.FatalImmediate("size=%d > reserved=%d", signedBits(bytes),
                                   signedBits(region.reserved));
    }
    // The native handler may return, after which VirtualAlloc is still called.
    const auto& platform = services.MemoryPlatform();
    const bool success = platform.allocate(platform.context, region.base, bytes,
                                           0x1000u, 4u) != nullptr;
    if (success) region.committed = bytes;
    return success;
}

void resizeWriter(NativeReplayWriter& writer, std::uint32_t requested) {
    if (requested > writer.maximum) {
        auto& diagnostics = ScoreReplayServices::Required().Diagnostics();
        diagnostics.SetContext(saveSource, 0x1aa);
        diagnostics.FatalWithShutdown("MemGeneralSaveCB: can't resize to %i\n",
                                      signedBits(requested));
        return; // A returning fatal handler does not resize at 007a24c5.
    }
    const auto rounded = ((requested + writer.growth - 1u) / writer.growth) * writer.growth;
    writer.capacity = rounded > writer.maximum ? writer.maximum : rounded;
    commit(writer.reservation, writer.capacity);
}

void destroyBaseWriter(NativeReplayWriter& writer) {
    writer.methods = &baseMethods();
    if (writer.blocks.entries)
        writer.blocks.allocator->methods->release(writer.blocks.allocator, writer.blocks.entries);
    // 007a1890 releases the block table without clearing its prefix words.
}

void destroyBoundedWriter(NativeReplayWriter& writer) {
    writer.methods = &boundedMethods();
    releaseReservation(writer.reservation);
    writer.data = nullptr;
    writer.length = writer.position = 0;
    writer.capacity = writer.growth = writer.maximum = 0;
    releaseReservation(writer.reservation); // native member destructor 007a8894
    destroyBaseWriter(writer);
}

void __fastcall writerDestroy(NativeReplayWriter* self, void*, std::uint32_t flags) {
    destroyBoundedWriter(*self);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

void __fastcall writerBaseDestroy(NativeReplayWriter* self, void*, std::uint32_t flags) {
    destroyBaseWriter(*self);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}

void __fastcall writerWrite(NativeReplayWriter* self, void*, const void* source,
                             std::int32_t bytes) {
    if (bytes == 0 || source == nullptr) return;
    const auto requested = static_cast<std::uint32_t>(self->position) +
                           static_cast<std::uint32_t>(bytes);
    if (requested > self->capacity) resizeWriter(*self, requested);
    const auto destination = reinterpret_cast<std::uintptr_t>(self->data) +
                             static_cast<std::uint32_t>(self->position);
    std::memmove(reinterpret_cast<void*>(destination), source, static_cast<std::uint32_t>(bytes));
    self->position = add32(self->position, bytes);
    if (self->position > self->length) self->length = self->position;
}

std::int32_t __fastcall writerTell(NativeReplayWriter* self, void*) {
    if (self->position < 0 || self->position > self->length)
        throw foundation::StreamError("bounded replay writer Tell");
    return self->position;
}

void __fastcall writerSeekTo(NativeReplayWriter* self, void*, std::int32_t position) {
    if (position < 0 || position > self->length)
        throw foundation::StreamError("bounded replay writer SeekTo");
    self->position = position;
}

void __fastcall writerSeekFromEnd(NativeReplayWriter* self, void*, std::int32_t offset) {
    const auto position = add32(self->length, offset);
    if (position < 0 || offset > 0)
        throw foundation::StreamError("bounded replay writer SeekFromEnd");
    self->position = position;
}

void __fastcall writerBeginBlock(NativeReplayWriter* self, void*) {
    const std::int32_t zero = 0;
    self->methods->write(self, &zero, 4);
    const auto position = self->methods->tell(self);
    const auto index = self->blocks.appendUninitialized(1);
    self->blocks.entries[index] = position;
}

void __fastcall writerBeginTaggedBlock(NativeReplayWriter* self, void*, std::uint32_t tag) {
    writerBeginBlock(self, nullptr);
    self->methods->write(self, &tag, 4);
}

void __fastcall writerEndBlock(NativeReplayWriter* self, void*) {
    if (self->blocks.count <= 0)
        throw foundation::StreamError("bounded replay writer EndBlock");
    const auto index = self->blocks.count - 1;
    auto* entries = self->blocks.entries;
    const auto position = self->methods->tell(self);
    self->methods->seekTo(self, add32(entries[index], -4));
    const auto length = signedBits(static_cast<std::uint32_t>(position) -
                                   static_cast<std::uint32_t>(entries[index]));
    self->methods->write(self, &length, 4);
    self->methods->seekTo(self, position);
    // Native reloads the count after callbacks before erasing its last item.
    self->blocks.erase(self->blocks.count - 1);
}

std::int32_t __fastcall writerBlockDepth(NativeReplayWriter* self, void*) {
    return self->blocks.count;
}

// 007be2be is the linked MSVC CRT _purecall handler, including its registered
// handler and runtime-error path. Native base slots have no stack cleanup.
void __fastcall writerPure(NativeReplayWriter*, void*) {
    _purecall();
}

const NativeReplayWriterMethods& boundedMethods() {
    static const NativeReplayWriterMethods methods{
        reinterpret_cast<decltype(NativeReplayWriterMethods::destroy)>(&writerDestroy),
        reinterpret_cast<decltype(NativeReplayWriterMethods::write)>(&writerWrite),
        reinterpret_cast<decltype(NativeReplayWriterMethods::tell)>(&writerTell),
        reinterpret_cast<decltype(NativeReplayWriterMethods::seekTo)>(&writerSeekTo),
        reinterpret_cast<decltype(NativeReplayWriterMethods::seekFromEnd)>(&writerSeekFromEnd),
        reinterpret_cast<decltype(NativeReplayWriterMethods::beginBlock)>(&writerBeginBlock),
        reinterpret_cast<decltype(NativeReplayWriterMethods::beginTaggedBlock)>(&writerBeginTaggedBlock),
        reinterpret_cast<decltype(NativeReplayWriterMethods::endBlock)>(&writerEndBlock),
        reinterpret_cast<decltype(NativeReplayWriterMethods::blockDepth)>(&writerBlockDepth),
    };
    return methods;
}

const NativeReplayWriterMethods& baseMethods() {
    static const NativeReplayWriterMethods methods{
        reinterpret_cast<decltype(NativeReplayWriterMethods::destroy)>(&writerBaseDestroy),
        reinterpret_cast<decltype(NativeReplayWriterMethods::write)>(&writerPure),
        reinterpret_cast<decltype(NativeReplayWriterMethods::tell)>(&writerPure),
        reinterpret_cast<decltype(NativeReplayWriterMethods::seekTo)>(&writerPure),
        reinterpret_cast<decltype(NativeReplayWriterMethods::seekFromEnd)>(&writerPure),
        reinterpret_cast<decltype(NativeReplayWriterMethods::beginBlock)>(&writerBeginBlock),
        reinterpret_cast<decltype(NativeReplayWriterMethods::beginTaggedBlock)>(&writerBeginTaggedBlock),
        reinterpret_cast<decltype(NativeReplayWriterMethods::endBlock)>(&writerEndBlock),
        reinterpret_cast<decltype(NativeReplayWriterMethods::blockDepth)>(&writerBlockDepth),
    };
    return methods;
}

void initializeWriter(NativeReplayWriter& writer, NativeScoreAllocator& blockAllocator,
                      std::uint32_t initial, std::uint32_t growth,
                      std::uint32_t maximum, bool fatalOnFailure) {
    writer.methods = &baseMethods();
    writer.blocks.initialize(&blockAllocator);
    writer.methods = &boundedMethods();
    writer.reservation = {nullptr, 0, 0};
    writer.data = nullptr;
    writer.length = writer.position = 0;
    writer.capacity = 0;
    writer.maximum = maximum;
    if (initial > maximum) initial = maximum;
    writer.growth = growth > maximum ? maximum : growth;
    const auto originalMaximum = maximum;
    writer.data = static_cast<std::uint8_t*>(reserve(writer.reservation, writer.maximum));
    if (!writer.data) {
        // 007a2364: signed division by two rounds toward zero, then unsigned
        // CMP/JBE decides whether another one-MiB smaller reserve is attempted.
        const auto half = static_cast<std::uint32_t>(signedBits(originalMaximum) / 2);
        while (writer.maximum > half && !writer.data) {
            writer.maximum -= 0x100000u;
            writer.data = static_cast<std::uint8_t*>(reserve(writer.reservation, writer.maximum));
        }
    }
    if (!writer.data && fatalOnFailure) {
        auto& diagnostics = ScoreReplayServices::Required().Diagnostics();
        diagnostics.SetContext(saveSource, 0x160);
        diagnostics.FatalWithShutdown("can't alloc %d Mbytes (even %d Mbytes cannot be allocated)",
            signedBits(originalMaximum) >> 20, writer.maximum >> 20);
    }
    if (signedBits(initial) <= 0) initial = 0x1000u;
    writer.capacity = ((initial + writer.growth - 1u) / writer.growth) * writer.growth;
    commit(writer.reservation, writer.capacity);
}

} // namespace

void NativeReplayStorage::initialize(NativeScoreAllocator* allocator) {
    frameIndex.initialize(allocator);
    eventIndex.initialize(allocator);
    keys.initialize(allocator);
    playerValues54.initialize(allocator);
    registeredVehicles.initialize(allocator);
    playerFlags74.initialize(allocator);
    initialPoses.initialize(allocator);
    vehicleWriter = playerWriter = eventWriter = nullptr;
    history = nullptr;
    clear();
    flag11 = 0;
    // writerBlocked, negativeVehicle and unknown padding are not ctor stores.
}

void NativeReplayStorage::clear() {
    frameCount = vehicleSampleCount = playerCount = eventCount = 0;
    if (vehicleWriter) vehicleWriter->methods->destroy(vehicleWriter, 1);
    vehicleWriter = nullptr;
    if (playerWriter) playerWriter->methods->destroy(playerWriter, 1);
    playerWriter = nullptr;
    if (eventWriter) eventWriter->methods->destroy(eventWriter, 1);
    eventWriter = nullptr;
    frameIndex.release();
    eventIndex.release();
    playerValues54.release();
    keys.release();
    registeredVehicles.release();
    playerFlags74.release();
    if (history) {
        auto* cookie = reinterpret_cast<std::uint8_t*>(history) - 4;
        const auto count = readSigned(cookie);
        // 007be388 visits array elements in reverse, calling 0044f1f4.
        for (std::int32_t index = count; index > 0; ) {
            auto& ring = history[--index];
            if (ring.values) lrc_score_host::releaseAnyMemory(ring.values);
            ring.values = nullptr;
        }
        lrc_score_host::releaseAnyMemory(cookie);
        history = nullptr;
    }
    initialPoses.release();
}

void NativeReplayStorage::destroy(std::uint32_t flags) {
    clear();
    // Native seven Tab member destructors see null pointers after clear().
    initialPoses.release();
    playerFlags74.release();
    registeredVehicles.release();
    playerValues54.release();
    keys.release();
    eventIndex.release();
    frameIndex.release();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(this);
}

const NativeReplayWriterMethods& BoundedReplayWriterMethods() {
    return boundedMethods();
}

ScoreReplayServices::ScoreReplayServices(NativeReplayState state, NativeVehicleResetState network,
    const LegacyHeapPlatform& memory,
    NativeScoreAllocator& writerBlockAllocator, foundation::EngineDiagnostics& diagnostics) noexcept
    : state_(state), network_(network), memory_(memory), writerBlockAllocator_(writerBlockAllocator), diagnostics_(diagnostics) {}

ScoreReplayServices::~ScoreReplayServices() { Deactivate(); }

void ScoreReplayServices::Activate() {
    if (!memory_.allocate || !memory_.release)
        throw std::logic_error("Replay reserve/release Engine bindings are required");
    if (activeReplay && activeReplay != this)
        throw std::logic_error("Another native replay owner is active");
    activeReplay = this;
}

void ScoreReplayServices::Deactivate() noexcept {
    if (activeReplay == this) activeReplay = nullptr;
}

ScoreReplayServices* ScoreReplayServices::Bound() noexcept { return activeReplay; }

ScoreReplayServices& ScoreReplayServices::Required() {
    if (!activeReplay) {
        LrcLog("[WARN] ScoreReplayServices::Required() activeReplay is null - initializing default!\n");
        static std::uint8_t s_rec = 0, s_play = 0;
        static NativeReplaySceneActivation* s_fly = nullptr;
        static std::int32_t s_frame = 0, s_cursor = 0;
        static float s_interp = 0.0f, s_recTime = 0.0f;
        static NativeReplayStorage* s_storage = nullptr;
        static ScoreNativeTable<NativeReplayTagStatistic> s_tags{};
        static ScoreNativeTable<NativeScoreVehicle*> s_vehs{};
        static std::int32_t s_histCap = 30;
        static NativeReplaySample s_fallbackSample{};
        s_fallbackSample.flags = 2;
        static std::int32_t s_capCount = 0;
        static std::uint8_t s_cmdInit = 0, s_cmdEn = 0;
        static std::int32_t s_argc = 0;
        static const char** s_argv = nullptr;

        NativeReplayState repState{
            s_rec, s_play, s_fly, s_frame, s_cursor, s_interp,
            s_storage, s_recTime, s_tags, s_vehs, s_histCap,
            s_fallbackSample, s_capCount, s_cmdInit, s_cmdEn,
            s_argc, s_argv
        };
        static NativeResetNetworkSession* s_sess = nullptr;
        static NativeResetNetworkSender* s_send = nullptr;
        static std::uint32_t s_conn = 0;
        static float s_timer = 0.0f, s_limit = 0.0f;
        NativeVehicleResetState rstState{ s_sess, s_send, s_conn, s_timer, s_limit };

        static LegacyHeapPlatform s_heapPlat{ nullptr,
            [](void*, void* b, std::size_t s, std::uint32_t t, std::uint32_t p) -> void* { return ::VirtualAlloc(b, s, t, p); },
            [](void*, void* b, std::size_t s, std::uint32_t t) -> int { return static_cast<int>(::VirtualFree(b, s, t)); },
            [](void*, const void*, LegacyMemoryRegion*) -> std::size_t { return (std::size_t)0; }
        };
        static ScoreReplayServices s_defaultReplay(
            repState, rstState, s_heapPlat,
            *lrc_score_host::defaultAllocator,
            GameFoundationBridge::Required().Diagnostics()
        );
        s_defaultReplay.Activate();
    }
    return *activeReplay;
}

std::int32_t ScoreReplayServices::VehicleIndex(NativeScoreVehicle* vehicle) const {
    for (std::int32_t index = 0; index < state_.vehicles.count; ++index)
        if (state_.vehicles.entries[index] == vehicle) return index;
    return -1;
}

bool ScoreReplayServices::RecordingEnabled() const { return state_.recording != 0; }

bool ScoreReplayServices::PlaybackEnabled() const noexcept {
    return state_.playback != 0; // A camera delegate alone never authorizes reading samples.
}

bool ScoreReplayServices::PlaybackSceneActive() const noexcept {
    if (!state_.commandReplayInitialized) {
        state_.commandReplayInitialized = 1;
        bool enabled = false;
        for (std::int32_t index = 1; index < state_.argumentCount - 1; ++index) {
            const char* option = state_.arguments[index];
            if (*option == '-' || *option == '/') ++option;
            if (_stricmp(option, "replay") == 0) {
                //00509987..91 tests the actual next argument pointer; it does
                //not test playback/recording flags or its string's contents.
                enabled = state_.arguments[index + 1] != nullptr;
                break;
            }
        }
        state_.commandReplayEnabled = static_cast<std::uint8_t>(enabled);
    }
    return state_.commandReplayEnabled != 0;
}
bool PlaybackSceneActive() { return ScoreReplayServices::Required().PlaybackSceneActive(); }

NativeReplaySample* ScoreReplayServices::Sample(std::int32_t frame, NativeScoreVehicle* vehicle,
                                               std::uint32_t parameter) const {
    return SampleFromStorage(state_.storage, frame, vehicle, parameter);
}
NativeReplaySample* ScoreReplayServices::SampleFromStorage(NativeReplayStorage* explicitStorage,
    std::int32_t frame, NativeScoreVehicle* vehicle, std::uint32_t parameter) const {
    if (vehicle && ReplayEligible(vehicle)) {
        if (auto* sample = FindReplaySample(explicitStorage, frame, vehicle, parameter)) return sample;
    }
    return &state_.fallbackSample;
}

std::int32_t ScoreReplayServices::ResetTransition(NativeScoreVehicle* vehicle) const {
    auto& storage = *state_.storage;
    if (storage.eventCount <= 0 || storage.eventCount > storage.eventIndex.count ||
        !storage.eventIndex.entries || !storage.eventWriter || storage.frameIndex.count < 2 ||
        !storage.eventWriter->data || !storage.frameIndex.entries || state_.currentFrame < 0 ||
        state_.currentFrame >= storage.frameIndex.count - 1) return 0;
    const float first = storage.frameIndex.entries[state_.currentFrame].time;
    const float last = storage.frameIndex.entries[state_.currentFrame + 1].time;
    std::int32_t cursor = state_.eventCursor;
    if (cursor >= storage.eventCount) cursor = add32(storage.eventCount, -1);
    if (cursor < 0) cursor = 0;

    auto resetAt = [&](std::int32_t index, std::int32_t transition, bool& found) {
        const float offset = storage.eventIndex.entries[index].byteOffset;
        if (!(offset >= 0 && double(offset) <= double(storage.eventWriter->length) - 8)) {
            found = false;
            return std::int32_t(0);
        }
        const auto* event = storage.eventWriter->data + int(offset);
        if (readUnsigned(event) != resetTag) {
            found = false;
            return std::int32_t(0);
        }
        found = true;
        if (int(offset) > storage.eventWriter->length - 12 ||
            readSigned(event + 4) < 4) return std::int32_t(0);
        const auto vehicleIndex = readSigned(event + 8);
        const auto& vehicles = state_.vehicles;
        if (vehicleIndex < 0 || vehicleIndex >= vehicles.count || !vehicles.entries ||
            !vehicles.entries[vehicleIndex])
            return std::int32_t(0);
        // The first reset tag ends the search, including one for an ambient
        // vehicle absent from the reconstructed file playback world.
        return vehicles.entries[vehicleIndex] == vehicle ? transition : 0;
    };

    for (std::int32_t index = cursor; index >= 0; --index) {
        const auto order = backwardWindow(storage.eventIndex.entries[index].time, first, last);
        if (order < 0) break;
        if (order > 0) continue;
        bool found;
        const auto transition = resetAt(index, 1, found);
        if (found) return transition;
    }
    for (std::int32_t index = add32(cursor, 1); index < storage.eventCount; ++index) {
        const auto order = forwardWindow(storage.eventIndex.entries[index].time, first, last);
        if (order > 0) break;
        if (order < 0) continue;
        bool found;
        const auto transition = resetAt(index, -1, found);
        if (found) return transition;
    }
    return 0;
}

NativeScoreVector* ScoreReplayServices::VehiclePosition(NativeScoreVehicle* vehicle,
                                                       NativeScoreVector* out) {
    if (!PlaybackEnabled()) {
        copyPosition(*out, vehicle->position);
        return out;
    }
    *out = RecordedPosition(vehicle);
    return out;
}

NativeScoreVector ScoreReplayServices::RecordedPosition(NativeScoreVehicle* vehicle) const {
    if (!vehicle || !state_.storage) return state_.fallbackSample.position;
    const auto parameter = vehicle->replayParameter;
    auto* first = Sample(state_.currentFrame, vehicle, parameter);
    auto position = first->position;
    const auto transition = ResetTransition(vehicle);
    if (state_.currentFrame < add32(state_.storage->frameCount, -1) && transition != -1) {
        auto* next = Sample(add32(state_.currentFrame, 1), vehicle, parameter);
        if (transition == 1) position = next->position;
        else position = InterpolateReplayVelocity(position, next->position, state_.interpolation);
    }
    return position;
}

void ScoreReplayServices::ResetHistory(NativeReplayStorage& storage, std::int32_t player) {
    const auto capacity = state_.historyCapacity;
    if (capacity < 2) return;
    auto& ring = storage.history[player];
    if (ring.values) lrc_score_host::releaseAnyMemory(ring.values);
    auto* allocator = lrc_score_host::scoreAllocator; // 007a7e44 -> 009b6a30
    const auto bytes = static_cast<std::uint32_t>(capacity) * 4u;
    ring.values = static_cast<float*>(allocator->methods->allocate(allocator, bytes));
    std::memset(ring.values, 0, bytes);
    ring.capacity = capacity;
    ring.first = 0;
    ring.accumulatedDelta = 0.0f;
}

void ScoreReplayServices::AppendEventIndex(NativeReplayStorage& storage, float time) {
    const auto index = storage.eventIndex.appendUninitialized(1);
    std::memcpy(&storage.eventIndex.entries[index].time, &time, 4);
    const auto position = storage.eventWriter->methods->tell(storage.eventWriter);
    integerOffset(storage.eventIndex.entries[index].byteOffset, position);
}

void ScoreReplayServices::Emit(std::uint32_t tag, const void* bytes, std::int32_t byteCount) {
    if (!RecordingEnabled()) return;
    auto count = state_.tagStatistics.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto& statistic = state_.tagStatistics.entries[index];
        if (statistic.tag == tag) {
            statistic.bytes = add32(statistic.bytes, byteCount);
            count = state_.tagStatistics.count; // native reload only on match
        }
    }
    auto* storage = state_.storage;
    if (storage->writerBlocked) return;
    AppendEventIndex(*storage, state_.recordingTime);
    storage->eventWriter->methods->write(storage->eventWriter, &tag, 4);
    storage->eventWriter->methods->write(storage->eventWriter, &byteCount, 4);
    storage->eventWriter->methods->write(storage->eventWriter, bytes, byteCount);
    if (tag == resetTag && byteCount >= 4) {
        const auto vehicleIndex = readSigned(bytes);
        auto* vehicle = vehicleIndex >= 0 && vehicleIndex < state_.vehicles.count ?
            state_.vehicles.entries[vehicleIndex] : nullptr;
        std::int32_t player = -1;
        const auto players = storage->playerCount;
        for (std::int32_t index = 0; index < players; ++index) {
            auto* registered = index < 0 ? storage->negativeVehicle :
                                          storage->registeredVehicles.entries[index];
            if (vehicle && registered == vehicle) player = index; // retain last match
        }
        if (player >= 0) ResetHistory(*storage, player);
    }
    state_.storage->eventCount = add32(state_.storage->eventCount, 1);
}

NativeReplayStorage* ScoreReplayServices::CreateStorage() {
    auto* allocator = lrc_score_host::scoreAllocator;
    void* memory = allocator->methods->allocate(allocator, sizeof(NativeReplayStorage));
    if (!memory) return nullptr;
    auto* storage = ::new (memory) NativeReplayStorage;
    try {
        storage->initialize(allocator);
    } catch (...) {
        lrc_score_host::releaseAnyMemory(storage);
        throw;
    }
    return storage;
}

NativeReplayWriter* ScoreReplayServices::CreateBoundedWriter(std::uint32_t initial,
    std::uint32_t growth, std::uint32_t maximum, bool fatalOnFailure) {
    Required();
    auto* allocator = lrc_score_host::scoreAllocator;
    void* memory = allocator->methods->allocate(allocator, sizeof(NativeReplayWriter));
    if (!memory) return nullptr;
    auto* writer = ::new (memory) NativeReplayWriter;
    try {
        initializeWriter(*writer, writerBlockAllocator_, initial, growth, maximum, fatalOnFailure);
    } catch (...) {
        releaseReservation(writer->reservation);
        destroyBaseWriter(*writer);
        lrc_score_host::releaseAnyMemory(writer);
        throw;
    }
    return writer;
}

void ScoreReplayServices::InitializeRecordingWriters(NativeReplayStorage& storage) {
    storage.clear();
    storage.vehicleWriter = CreateBoundedWriter(0x1000u, 0x10000u, 0x4000000u, true);
    storage.playerWriter = CreateBoundedWriter(0x1000u, 0x10000u, 0x800000u, true);
    storage.eventWriter = CreateBoundedWriter(0x1000u, 0x10000u, 0x2000000u, true);
}


namespace {
// Recursion stores the left branch in the replay format's single precision.
// The right branch stays at working precision through the parent average.
double transferSpeed(const NativeScoreVehicle* vehicle, int index) {
    if (index < 0) return 0;
    const auto& node = vehicle->transferNodes[index];
    const auto speed = [&](int kind, int child) -> double {
        if (kind == 2) return transferSpeed(vehicle, child);
        return kind == 1 ? vehicle->wheels[child].replayValueD4 : 0;
    };
    const float left = float(speed(node.leftKind, node.left));
    return node.rightKind == 0 ? left : (left + speed(node.rightKind, node.right)) * .5;
}

// Local center and inverse inertia captured at the start of the recording.
void initializeReplayPose(NativeScoreVehicle* vehicle, NativeReplayInitialPose& initial) {
    using vehicle_math::Vector;
    const auto* part = VehicleSelectedSegment(vehicle);
    if (!part) {
        initial = {};
        return;
    }
    NativeScoreVector center, previous, momentum;
    NativeScoreTransform inertia{};
    VehicleWeightedState(vehicle, nullptr, &center, &previous, inertia.columns, &momentum);
    const auto& transform = part->referenceTransform;
    const auto inv = inverseAxes(transform);
    const Vector offset = Vector(center) - vehicle_math::axis(transform, 3);
    const auto stored = offset.store();
    initial.position = {
        float((inv[6] * offset.z + float(inv[3]) * offset.y) + float(inv[0]) * offset.x),
        float((inv[7] * stored.z + inv[4] * stored.y) + float(inv[1]) * stored.x),
        float((inv[8] * stored.z + inv[5] * stored.y) + float(inv[2]) * stored.x)
    };
    const auto inverse = inverseAxes(inertia);
    for (int i = 0; i < 9; ++i) initial.matrix[i] = float(inverse[i]);
}

// A mirrored basis is made right-handed by reversing its third column.
} // namespace
NativeReplaySegment* __fastcall VehicleSelectedSegment(NativeScoreVehicle* vehicle) {
    if (!vehicle->segments || vehicle->segmentCount <= 0 ||
        vehicle->replayParameter >= static_cast<std::uint32_t>(vehicle->segmentCount)) return nullptr;
    return &vehicle->segments[vehicle->replayParameter];
}
double __fastcall VehicleTransferValue(NativeScoreVehicle* vehicle, void*, std::int32_t index) {
    return transferSpeed(vehicle, index);
}
// The first three mass points define the segment's frame. Preserve the
// two independently normalized axes, even when they are not perpendicular.
void __fastcall VehicleBodyTransform(NativeReplaySegment* segment, void*,
        NativeScoreTransform* transform, const NativeReplayBody* bodies) {
    using vehicle_math::Vector;
    const auto* indices = segment->bodyIndices;
    const Vector origin = bodies[indices[0]].position;
    auto unit = [](Vector v) {
        const double length = v.length();
        return length > 0 ? v / length : Vector{};
    };
    const Vector x = unit(Vector(bodies[indices[1]].position) - origin);
    const Vector y = unit(Vector(bodies[indices[2]].position) - origin);
    const Vector z = unit(x.cross(y));
    auto* out = transform->columns;
    for (const Vector axis : {x, y, z, origin}) {
        *out++ = float(axis.x);
        *out++ = float(axis.y);
        *out++ = float(axis.z);
    }
}

namespace {

// Exact-size setCount slices in 0050a57c / 00509fec. A null reallocation
// preserves the old prefix; these sites do not use the generic Tab insertion.
template<class T>
void resizeReplayTable(ScoreNativeTable<T>& table, std::int32_t count) {
    if (table.capacity < count) {
        const auto requested = static_cast<std::uint32_t>(count) * sizeof(T);
        auto* replacement = static_cast<T*>(table.allocator->methods->reallocate(
            table.allocator, table.entries, requested));
        const auto bytes = table.allocator->methods->blockSize(table.allocator, replacement);
        if (replacement) {
            table.count = count;
            table.capacity = bytes / sizeof(T);
            table.entries = replacement;
        }
    } else {
        table.count = count;
    }
}

NativeScoreVehicle* replayPlayerVehicle(NativeScorePlayer* player) noexcept {
    auto* owner = player->liveCar; // 004f5584; player itself is required
    return owner ? owner->vehicle : nullptr;
}

void captureTransferValue(NativeScoreVehicle* vehicle, NativeReplaySample* sample) {
    sample->replayValue = float(transferSpeed(vehicle, vehicle->transferNode) * vehicle->replayMultiplier);
}

void captureScoreDelta(NativeReplayHistory* history, float* pair, float current, float previous) {
    const double delta = double(current) - previous;
    pair[0] = float(delta);
    if (!history->values || history->capacity < 2) {
        pair[1] = pair[0];
        return;
    }
    auto& oldest = history->values[history->first];
    history->accumulatedDelta = float(double(history->accumulatedDelta) - oldest + delta);
    oldest = pair[0];
    if (++history->first == history->capacity) history->first = 0;
    pair[1] = float(double(history->accumulatedDelta) / history->capacity);
}

} // namespace

void ScoreReplayServices::BeginRecording(NativeReplayStorage& storage) {
    InitializeRecordingWriters(storage);
    std::int32_t eligibleVehicles = 0;
    for (std::int32_t index = 0; index < state_.vehicles.count; ++index) {
        if (ReplayEligible(state_.vehicles.entries[index])) {
            storage.vehicleSampleCount = add32(storage.vehicleSampleCount,
                state_.vehicles.entries[index]->segmentCount);
            eligibleVehicles = add32(eligibleVehicles, 1);
        }
    }
    storage.playerCount = lrc_score_players::getActivePlayerCount();
    resizeReplayTable(storage.playerValues54, storage.playerCount);
    std::memset(storage.playerValues54.entries, 0,
        static_cast<std::uint32_t>(storage.playerValues54.count) * 4u);

    storage.keys.appendUninitialized(storage.vehicleSampleCount);
    std::int32_t key = 0;
    for (std::int32_t index = 0; index < state_.vehicles.count; ++index) {
        auto* vehicle = state_.vehicles.entries[index];
        if (!ReplayEligible(vehicle)) continue;
        for (std::int32_t parameter = 0; parameter < vehicle->segmentCount; ++parameter) {
            storage.keys.entries[key].vehicle = vehicle;
            storage.keys.entries[key].parameter = parameter;
            key = add32(key, 1);
        }
    }
    storage.registeredVehicles.appendUninitialized(storage.playerCount);
    for (std::int32_t index = 0; index < storage.playerCount; ++index)
        storage.registeredVehicles.entries[index] =
            replayPlayerVehicle(lrc_score_players::getActivePlayer(index));
    storage.negativeVehicle = replayPlayerVehicle(lrc_score_players::getLocalPlayer());
    resizeReplayTable(storage.playerFlags74, storage.playerCount);
    for (std::int32_t index = 0; index < storage.playerCount; ++index)
        storage.playerFlags74.entries[index] = 1;

    const auto players = storage.playerCount;
    auto* allocator = lrc_score_host::scoreAllocator;
    const auto historyBytes = static_cast<std::uint32_t>(players) * 0x10u + 4u;
    auto* cookie = static_cast<std::int32_t*>(allocator->methods->allocate(allocator, historyBytes));
    NativeReplayHistory* rings = nullptr;
    if (cookie) {
        *cookie = players;
        rings = reinterpret_cast<NativeReplayHistory*>(cookie + 1);
        for (std::int32_t index = 0; index < players; ++index) {
            // 00899a74 initializes only the owning pointer. Capacity/head/sum
            // are subsequently written by ResetHistory when capacity >= 2.
            auto* ring = ::new (rings + index) NativeReplayHistory;
            ring->values = nullptr;
        }
    }
    storage.history = rings;
    for (std::int32_t index = 0; index < players; ++index) ResetHistory(storage, index);
    storage.writerBlocked = 0;
    resizeReplayTable(storage.initialPoses, eligibleVehicles);
    std::int32_t pose = 0;
    for (std::int32_t index = 0; index < state_.vehicles.count; ++index) {
        auto* vehicle = state_.vehicles.entries[index];
        if (!ReplayEligible(vehicle)) continue;
        initializeReplayPose(vehicle, storage.initialPoses.entries[pose]);
        pose = add32(pose, 1);
    }
    storage.flag11 = 0;
}

void ScoreReplayServices::AppendFrameIndex(NativeReplayStorage& storage, float time) {
    const auto at = storage.frameIndex.appendUninitialized(1);
    std::memcpy(&storage.frameIndex.entries[at].time, &time, 4);
    const auto offset = storage.vehicleWriter->methods->tell(storage.vehicleWriter);
    integerOffset(storage.frameIndex.entries[at].byteOffset, offset);
}

void ScoreReplayServices::CaptureFrame(float dt) {
    if (!state_.recording) return;
    if (network_.session && network_.session->methods->active(network_.session)) {
        // Native 0053f244 queries the session again, then checks state >= 2.
        // The references are the same owner used by vehicle reset services.
        if (!network_.session || !network_.session->methods->active(network_.session) ||
            network_.connectionState < 2u) return;
    }
    auto* storage = state_.storage;
    if (storage->frameCount) state_.recordingTime += dt;
    const auto counter = add32(state_.captureCounter, 1);
    if (counter < 10) {
        state_.captureCounter = counter;
        return;
    }
    state_.captureCounter = 0;
    const auto vehicleLimit = 0x4000000u -
        static_cast<std::uint32_t>(storage->vehicleSampleCount) * 0x30u;
    const auto playerLimit = 0x800000u -
        static_cast<std::uint32_t>(storage->playerCount) * 8u;
    if (static_cast<std::uint32_t>(storage->vehicleWriter->length) > vehicleLimit ||
        static_cast<std::uint32_t>(storage->playerWriter->length) > playerLimit ||
        storage->eventWriter->length > 0x1ffff00) storage->writerBlocked = 1;
    storage = state_.storage;
    if (storage->writerBlocked) return;
    AppendFrameIndex(*storage, state_.recordingTime);

    // Retain replayValue and quaternion between keys, zero the first sample
    // and its padding so that the writer never saves stack bytes.
    NativeReplaySample sample{};
    NativeScoreTransform transform;
    for (std::int32_t index = 0; index < state_.storage->vehicleSampleCount; ++index) {
        const auto& key = state_.storage->keys.entries[index];
        auto* vehicle = key.vehicle;
        auto* segment = vehicle->segments + key.parameter;
        if (segment->wheelIndex != -1) {
            vehicle->methods->command(vehicle, 0x10000001u);
            // MOV copies the raw word after reloading the selected wheel.
            std::memcpy(&sample.replayValue,
                &vehicle->wheels[segment->wheelIndex].replayValueCC, 4);
        } else if (key.parameter == vehicle->replayParameter &&
            (vehicle->methods->command(vehicle, 0x10000001u) & 0xffu)) {
            captureTransferValue(vehicle, &sample);
        }
        copyPosition(sample.velocity, vehicle->velocity);
        sample.flags = (vehicle->flags250 & 1u) ? 0u : 1u;
        if (vehicle->flags250 & 0x10000u) sample.flags |= 2u;
        VehicleBodyTransform(segment, nullptr, &transform, vehicle->bodies);
        EncodeReplayPose(sample, ComposeLocalTransform(transform, segment->captureTransform),
                         OrientationSource::Recorded);
        auto* writer = state_.storage->vehicleWriter;
        writer->methods->write(writer, &sample, sizeof(sample));
    }

    storage = state_.storage;
    for (std::int32_t index = 0; index < storage->playerCount; ++index) {
        auto* player = lrc_score_players::getActivePlayer(index);
        auto* vehicle = index < 0 ? storage->negativeVehicle :
            storage->registeredVehicles.entries[index];
        auto* writer = storage->playerWriter;
        if (!vehicle) {
            lrc_score_players::getLocalActiveIndex(); // observed, result ignored
            const std::uint32_t zeroPair[2]{};
            writer->methods->write(writer, zeroPair, 8);
        } else {
            const float previous = storage->playerValues54.entries[index];
            const float current = player->score->getSessionScore();
            float pair[2];
            captureScoreDelta(storage->history + index, pair, current, previous);
            writer->methods->write(writer, pair, 8);
            // The native reloads the Tab entries after the writer call.
            storage->playerValues54.entries[index] = current;
        }
    }
    state_.storage->frameCount = add32(state_.storage->frameCount, 1); // 0050bd44
}

namespace {

struct ReplayAllocatedBytes {
    void* bytes;
    ~ReplayAllocatedBytes() { lrc_score_host::releaseAnyMemory(bytes); }
};

struct ReplayDescriptionBytes {
    ScoreNativeTable<std::uint8_t> table;
    explicit ReplayDescriptionBytes(NativeScoreAllocator* allocator) { table.initialize(allocator); }
    ~ReplayDescriptionBytes() { table.release(); }
};

struct ReplayFileLease {
    foundation::FileSystemRegistry& files;
    foundation::FileHandle* handle;
    ~ReplayFileLease() { if (handle) files.Close(handle); }
};

class ReplayTextIncludes final : public foundation::TextIncludeReader {
public:
    explicit ReplayTextIncludes(foundation::FileSystemRegistry& files) : reader_(files) {}
    bool Read(const char* path, std::string& bytes) override { return reader_.Read(path, bytes); }
private:
    GameIniFiles reader_;
};

void appendDescriptionBytes(ScoreNativeTable<std::uint8_t>& table,
                            const std::uint8_t* bytes, std::int32_t count) {
    const auto required = add32(table.count, count);
    if (required > table.capacity) {
        const auto requested = (add32(required, 7) / 8) * 8;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<std::uint8_t*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(requested)));
        const auto capacity = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, count, 1, bytes, 8);
            return;
        }
        table.capacity = capacity;
        table.entries = replacement;
    }
    std::memcpy(table.entries + table.count, bytes, static_cast<std::uint32_t>(count));
    table.count = add32(table.count, count);
}

struct ReplayPlayerName {
    NativeScoreString string;
    ReplayPlayerName() : string{0, 0, nullptr, lrc_score_host::stringAllocator} {}
    ~ReplayPlayerName() { if (string.characters) string.allocator->methods->release(string.allocator, string.characters); }
    const char* format(std::int32_t index) {
        // Native String::setsize(1), then the legacy formatter; failed resize
        // keeps the empty native view instead of inventing a player name.
        auto* allocator = string.allocator;
        auto* replacement = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (replacement) {
            string.capacity = bytes;
            string.count = 1;
            string.characters = replacement;
            *replacement = '\0';
            lrc_score_host::formatString(&string, 32, "player%d", &index);
        }
        return string.characters && string.count > 0 ? string.characters : "";
    }
};

constexpr std::array<std::int32_t, 3> replayWriterLimits{0x4000000, 0x800000, 0x2000000};
constexpr std::int32_t replayPlayerLimit = 100;

struct ReplayPayloadCounts {
    std::int32_t frames, events, vehicleSamples, players;
};
static_assert(sizeof(ReplayPayloadCounts) == 16);

template<class T>
T ReadReplayValue(foundation::ByteInput& input) {
    T value;
    input.Read(&value, sizeof(value));
    return value;
}

void ValidateReplayCounts(const ReplayPayloadCounts& counts) {
    if (counts.frames <= 0 || counts.events < 0 || counts.vehicleSamples <= 0 ||
        counts.players <= 0 || counts.players > replayPlayerLimit ||
        counts.vehicleSamples > replayWriterLimits[0] / sizeof(NativeReplaySample) ||
        static_cast<std::int64_t>(counts.frames) * counts.vehicleSamples * sizeof(NativeReplaySample) > replayWriterLimits[0] ||
        static_cast<std::int64_t>(counts.frames) * counts.players * 8 > replayWriterLimits[1] ||
        counts.events > replayWriterLimits[2] / 8) {
        throw foundation::StreamError("Invalid replay payload counts");
    }
}

void ValidateReplayBufferLength(std::int32_t bytes, int buffer, const ReplayPayloadCounts& counts) {
    if (bytes < 0 || bytes > replayWriterLimits[buffer])
        throw foundation::StreamError("Invalid replay buffer length");
    const auto vehicleBytes = static_cast<std::int64_t>(counts.frames) * counts.vehicleSamples * sizeof(NativeReplaySample);
    const auto playerBytes = static_cast<std::int64_t>(counts.frames) * counts.players * 8;
    if ((buffer == 0 && bytes != vehicleBytes) || (buffer == 1 && bytes != playerBytes) ||
        (buffer == 2 && bytes < counts.events * 8))
        throw foundation::StreamError("Replay buffer length does not match its record count");
}

ReplayPayloadCounts ReadReplayCounts(foundation::ByteInput& input) {
    const auto counts = ReadReplayValue<ReplayPayloadCounts>(input);
    ValidateReplayCounts(counts);
    return counts;
}

std::int32_t ReadReplayBufferLength(foundation::ByteInput& input, std::int32_t buffer,
                                   const ReplayPayloadCounts& counts) {
    const auto bytes = ReadReplayValue<std::int32_t>(input);
    ValidateReplayBufferLength(bytes, buffer, counts);
    return bytes;
}

void RequireReplayExtent(foundation::FileInput& input, std::int32_t fileSize, std::int64_t bytes) {
    const auto position = input.Tell();
    if (position < 0 || position > fileSize || bytes < 0 || bytes > fileSize - position)
        throw foundation::StreamError("Truncated replay payload");
}

struct ReplayEventPacket {
    std::uint32_t tag;
    std::int32_t bytes;
};
static_assert(sizeof(ReplayEventPacket) == 8);

void InspectReplayFrames(foundation::ByteInput& input, const ReplayPayloadCounts& counts) {
    const auto stride = static_cast<std::int32_t>(counts.vehicleSamples * sizeof(NativeReplaySample));
    float previous = 0.0f;
    for (std::int32_t frame = 0; frame < counts.frames; ++frame) {
        const auto entry = ReadReplayValue<NativeReplayIndex>(input);
        if (!std::isfinite(entry.time) || (frame && entry.time <= previous) ||
            entry.byteOffset != static_cast<float>(frame * stride))
            throw foundation::StreamError("Invalid replay frame index");
        previous = entry.time;
    }
}

void InspectReplayEvents(foundation::ByteInput& input, const ReplayPayloadCounts& counts,
                         const std::vector<std::uint8_t>& eventBytes) {
    const auto length = static_cast<std::int32_t>(eventBytes.size());
    std::int32_t position = 0;
    float previous = 0.0f;
    for (std::int32_t event = 0; event < counts.events; ++event) {
        const auto entry = ReadReplayValue<NativeReplayIndex>(input);
        if (!std::isfinite(entry.time) || (event && entry.time < previous) ||
            entry.byteOffset != static_cast<float>(position) ||
            length - position < static_cast<std::int32_t>(sizeof(ReplayEventPacket)))
            throw foundation::StreamError("Invalid replay event index");
        previous = entry.time;
        ReplayEventPacket packet;
        std::memcpy(&packet, eventBytes.data() + position, sizeof(packet));
        position += sizeof(packet);
        if (packet.bytes < 0 || packet.bytes > length - position)
            throw foundation::StreamError("Invalid replay event packet length");
        if ((packet.tag == resetTag || packet.tag == 0x656d6974u) && packet.bytes < 4)
            throw foundation::StreamError("Incomplete replay reset or time event");
        if (packet.tag == 0x2070616cu && (packet.bytes < 2 || eventBytes[position] >= counts.players))
            throw foundation::StreamError("Invalid replay lap event");
        position += packet.bytes;
    }
    if (position != length)
        throw foundation::StreamError("Replay event buffer has unindexed data");
}

ReplayPayloadCounts InspectReplayPayload(foundation::FileInput& input, std::int32_t fileSize) {
    RequireReplayExtent(input, fileSize, sizeof(ReplayPayloadCounts));
    const auto counts = ReadReplayCounts(input);
    for (std::int32_t buffer = 0; buffer < 2; ++buffer) {
        RequireReplayExtent(input, fileSize, sizeof(std::int32_t));
        const auto bytes = ReadReplayBufferLength(input, buffer, counts);
        RequireReplayExtent(input, fileSize, bytes);
        input.SeekRelative(bytes);
    }
    RequireReplayExtent(input, fileSize, sizeof(std::int32_t));
    const auto bytes = ReadReplayBufferLength(input, 2, counts);
    const auto indices = static_cast<std::int64_t>(counts.frames + counts.events) * sizeof(NativeReplayIndex);
    RequireReplayExtent(input, fileSize, bytes + indices);
    std::vector<std::uint8_t> events(bytes);
    if (bytes) input.Read(events.data(), bytes);
    InspectReplayFrames(input, counts);
    InspectReplayEvents(input, counts, events);
    return counts;
}

} // namespace

bool ScoreReplayServices::LoadDescription(foundation::DataBlock& block,
    foundation::FileInput& stream, const char* sourceName) {
    return LoadDescription(block, stream, -1, sourceName);
}

bool ScoreReplayServices::LoadDescription(foundation::DataBlock& block,
    foundation::FileInput& stream, std::int32_t fileSize, const char* sourceName) {
    auto& files = GameFoundationBridge::Required().Files();
    ReplayTextIncludes includes(files);
    block.Reset();
    std::uint32_t signature, version, sizeOrWrapper;
    try {
        stream.Read(&signature, 4);
        stream.Read(&version, 4);
        stream.Read(&sizeOrWrapper, 4);
    } catch (...) {
        // EH 009f8648 first try-block: null type descriptor (catch all).
        stream.SeekTo(0);
        std::uint8_t firstBytes[12];
        const auto bytes = stream.TryRead(firstBytes, 12);
        return foundation::LoadDataBlockText(block,
            std::string_view(reinterpret_cast<const char*>(firstBytes),
                             static_cast<std::uint32_t>(bytes)), sourceName, &includes);
    }
    if (signature == 0x206b6c62u && version == 0x312e3100u) {
        try {
            // The third header word has already been read. Native 00682960
            // calls 00685054 directly; LoadBinary's length checks do not apply.
            block.LoadBinaryBody(stream);
            return true;
        } catch (...) {
            // EH second try-block -> 00682bca resets the block and returns 0.
            block.Reset();
            return false;
        }
    }
    if (signature == 0x42530000u && sizeOrWrapper == 0x6b6c6200u) {
        if (fileSize >= 0 && (fileSize < 12 || version > static_cast<std::uint32_t>(fileSize - 12))) return false;
        auto* allocator = lrc_score_host::defaultAllocator;
        ReplayAllocatedBytes data{allocator->methods->allocate(allocator, version)};
        if (version && !data.bytes) throw std::bad_alloc();
        const auto wanted = signedBits(version);
        const auto read = stream.TryRead(data.bytes, wanted);
        if (read != wanted) return false;
        return foundation::LoadDataBlockText(block,
            std::string_view(static_cast<const char*>(data.bytes), version), sourceName, &includes);
    }
    stream.SeekTo(0);
    ReplayDescriptionBytes data(lrc_score_host::defaultAllocator);
    std::uint8_t buffer[0x10000];
    while (true) {
        const auto read = stream.TryRead(buffer, sizeof(buffer));
        if (read <= 0) break;
        appendDescriptionBytes(data.table, buffer, read);
        if (read < 0x10000) break;
    }
    return foundation::LoadDataBlockText(block,
        std::string_view(reinterpret_cast<const char*>(data.table.entries),
                         static_cast<std::uint32_t>(data.table.count)), sourceName, &includes);
}

namespace {
void WriteReplayPayload(foundation::ByteOutput& output, const NativeReplayStorage& storage,
                        const ReplayPayloadCounts& counts) {
    output.Write(&counts, sizeof(counts));
    for (auto* writer : {storage.vehicleWriter, storage.playerWriter, storage.eventWriter}) {
        output.Write(&writer->length, sizeof(writer->length));
        if (writer->length) output.Write(writer->data, writer->length);
    }
    output.Write(storage.frameIndex.entries, counts.frames * sizeof(NativeReplayIndex));
    if (counts.events) output.Write(storage.eventIndex.entries, counts.events * sizeof(NativeReplayIndex));
}

bool DescribeReplayCars(foundation::DataBlock& description, const NativeReplayStorage& storage) {
    auto& cars = description.AddBlock("cars");
    const auto& vehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    const auto& recorded = storage.registeredVehicles;
    int index = 0;
    for (int i = 0; i < vehicles.count; ++i) {
        auto* vehicle = vehicles.entries[i];
        if (!vehicle || !(vehicle->methods->command(vehicle, 0x10000001u) & 0xff)) continue;
        for (int j = 0; j < recorded.count && j < lrc_score_players::getActivePlayerCount(); ++j) {
            if (recorded.entries[j] != vehicle) continue;
            auto* player = lrc_score_players::getActivePlayer(j);
            auto* car = player ? player->getSelectedCar() : nullptr;
            if (!car || !car->equipment || !car->upgrades) return false;
            ReplayPlayerName name;
            auto& block = cars.AddBlock(name.format(index++));
            block.SetInt("animCharId", player->characterIndex);
            block.SetBool("isCurrent", player == lrc_score_players::getLocalPlayer());
            if (!SaveCarConfiguration(car, &block)) return false;
        }
    }
    return index == storage.playerCount;
}
bool SaveRecordedRace(const NativeReplayStorage& storage, const char* path) {
    const ReplayPayloadCounts counts{storage.frameCount, storage.eventCount, storage.vehicleSampleCount, storage.playerCount};
    ValidateReplayCounts(counts);
    int index = 0;
    for (auto* writer : {storage.vehicleWriter, storage.playerWriter, storage.eventWriter}) {
        if (!writer || (writer->length && !writer->data)) return false;
        ValidateReplayBufferLength(writer->length, index++, counts);
    }
    if (!storage.frameIndex.entries || storage.frameIndex.count < counts.frames ||
        (counts.events && !storage.eventIndex.entries) || storage.eventIndex.count < counts.events) return false;
    foundation::DataBlock description;
    if (!DescribeReplayCars(description, storage)) return false;
    auto& files = GameFoundationBridge::Required().Files();
    auto* handle = files.Open(path, 0x16u);
    if (!handle) return false;
    ReplayFileLease lease{files, handle};
    foundation::FileOutput stream(handle);
    description.SaveBinary(stream);
    WriteReplayPayload(stream, storage, counts);
    lease.handle = nullptr;
    return files.Close(handle);
}
}
std::string SaveNextReplay() {
    constexpr char error[] = "<Error: replay not saved!>";
    const auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!storage) return error;
    std::error_code ec;
    std::filesystem::create_directory("Replay", ec);
    if (ec) return error;
    for (int i = 1; i < INT_MAX; ++i) {
        char path[40];
        std::snprintf(path, sizeof(path), "Replay/%04d.rpl", i);
        if (std::filesystem::exists(path, ec)) continue;
        if (ec) return error;
        try {
            return SaveRecordedRace(*storage, path) ? path : error;
        } catch (const foundation::StreamError&) {
            return error;
        }
    }
    return error;
}

void ScoreReplayServices::LoadPayload(NativeReplayStorage& storage, foundation::ByteInput& stream) {
    const auto counts = ReadReplayCounts(stream);
    if (counts.vehicleSamples != storage.vehicleSampleCount || counts.vehicleSamples != storage.keys.count ||
        counts.players != storage.playerCount || counts.players != storage.registeredVehicles.count ||
        counts.players != lrc_score_players::getActivePlayerCount()) {
        LrcLog("[REPLAY_FILE] scene counts: samples=%d players=%d; file: samples=%d players=%d\n",
            storage.vehicleSampleCount, storage.playerCount, counts.vehicleSamples, counts.players);
        throw foundation::StreamError("Replay recording does not match the constructed vehicles and players");
    }
    const std::array<NativeReplayWriter*, 3> writers{storage.vehicleWriter, storage.playerWriter, storage.eventWriter};
    std::array<std::uint8_t, 0x4000> chunk;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(writers.size()); ++index) {
        const auto length = ReadReplayBufferLength(stream, index, counts);
        auto* writer = writers[index];
        if (!writer) throw std::bad_alloc();
        for (auto remaining = length; remaining > 0;) {
            const auto bytes = remaining < static_cast<std::int32_t>(chunk.size()) ? remaining :
                static_cast<std::int32_t>(chunk.size());
            stream.Read(chunk.data(), bytes);
            writer->methods->write(writer, chunk.data(), bytes);
            remaining -= bytes;
        }
        if (writer->length != length) throw foundation::StreamError("Replay buffer could not be loaded");
    }
    resizeReplayTable(storage.frameIndex, counts.frames);
    resizeReplayTable(storage.eventIndex, counts.events);
    if (!storage.frameIndex.entries || storage.frameIndex.count != counts.frames ||
        (counts.events && (!storage.eventIndex.entries || storage.eventIndex.count != counts.events)))
        throw std::bad_alloc();
    stream.Read(storage.frameIndex.entries, counts.frames * sizeof(NativeReplayIndex));
    if (counts.events) stream.Read(storage.eventIndex.entries, counts.events * sizeof(NativeReplayIndex));
    storage.frameCount = counts.frames;
    storage.eventCount = counts.events;
}

void ScoreReplayServices::FinalizeLoadedScene(NativeReplaySceneState scene) {
    if (state_.storage && replayPlayerVehicle(lrc_score_players::getLocalPlayer())) {
        scene.localReplayFlag = 0;
        auto* activation = &scene.replayActivation;
        if (scene.currentActivation != activation) { // 006d237c
            if (scene.currentActivation)
                scene.currentActivation->methods->deactivate(scene.currentActivation);
            scene.currentActivation = activation;
            activation->methods->activate(activation);
        }
    }
    auto& gate = scene.gate; // 0049d194 returns this actual owner
    NativeReplaySceneStage* stage = nullptr;
    if (gate.selected != -1) {
        auto* group = gate.groups[gate.selected]; // 006e0bc4, no outer bounds check
        const auto selected = group->selected;    // 006e0264 inner bounds check
        if (selected >= 0 && selected < group->count) stage = group->entries[selected];
    }
    gate.current = stage;
    if (stage) stage->methods->start(stage);
}

void ScoreReplayServices::LoadFile(NativeReplayStorage& storage, const char* path,
    ScoreReplayWorldServices& world, NativeReplaySceneState scene) {
    if (!path || !*path) throw foundation::StreamError("Replay file path is required");
    auto& files = GameFoundationBridge::Required().Files();
    auto* handle = files.Open(path, 0x11u);
    if (!handle) throw foundation::StreamError("Replay file could not be opened");
    foundation::FileInput stream(handle);
    // Destruction order is description -> close handle -> borrowed FileInput.
    ReplayFileLease lease{files, handle};
    foundation::DataBlock description;
    const auto fileSize = files.GetSize(*handle);
    if (fileSize < 12 || !LoadDescription(description, stream, fileSize, nullptr))
        throw foundation::StreamError("Invalid replay description");
    const auto* cars = description.GetBlockByName("cars");
    if (!cars) throw foundation::StreamError("Replay description has no cars block");
    const auto payloadOffset = stream.Tell();
    const auto counts = InspectReplayPayload(stream, fileSize);
    std::array<const foundation::DataBlock*, replayPlayerLimit> players{};
    for (std::int32_t index = 0; index < counts.players; ++index) {
        ReplayPlayerName name;
        players[index] = cars->GetBlockByName(name.format(index));
        const auto* model = players[index] ? players[index]->GetStr("model", nullptr) : nullptr;
        if (!model || !*model) throw foundation::StreamError("Replay description has an incomplete player car");
    }
    if (counts.players < replayPlayerLimit) {
        ReplayPlayerName extra;
        if (cars->GetBlockByName(extra.format(counts.players)))
            throw foundation::StreamError("Replay car count does not match the payload");
    }
    stream.SeekTo(payloadOffset);
    LrcLog("[REPLAY_FILE] verified layout: frames=%d events=%d samples=%d players=%d\n",
        counts.frames, counts.events, counts.vehicleSamples, counts.players);
    world.ClearGame();
    lrc_score_players::getActivePlayerCount();
    world.LoadPilotDefinitions();
    world.PreparePlayers();
    bool currentSelected = false;
    for (std::int32_t index = 0; index < counts.players; ++index) {
        const auto* playerBlock = players[index];
        const auto isCurrent = playerBlock->GetBool("isCurrent", 0) != 0;
        world.CreatePlayer(index, isCurrent ? "resources/game/local_player.cfg" :
                                             "resources/game/ai_player.cfg");
        const auto& roster = lrc_score_players::allPlayers;
        auto* player = index < roster.count && roster.entries ? roster.entries[index] : nullptr; // 004dad2c
        if (!player) throw foundation::StreamError("Replay player could not be constructed");
        const auto model = world.ModelIndex(playerBlock->GetStr("model", nullptr));
        if (!model) throw foundation::StreamError("Replay car model is unavailable");
        world.AddCar(player, model, true);
        player->loaderFlag7d = 1;
        auto* car = player->getSelectedCar();
        if (!car) throw foundation::StreamError("Replay car could not be constructed");
        world.LoadCarConfiguration(car, *playerBlock, true);
        world.SetCharacter(player, playerBlock->GetInt("animCharId", 0));
        if (isCurrent) {
            world.SelectPlayer(index);
            currentSelected = true;
        }
    }
    if (!currentSelected) world.SelectPlayer(0);
    world.RebuildWorld(false);
    for (std::int32_t index = 0; index < lrc_score_players::getActivePlayerCount(); ++index) {
        auto* player = lrc_score_players::getActivePlayer(index);
        if (player) world.SpawnVehicle(player, true);
    }
    world.InitializeScene();
    BeginRecording(storage);
    LoadPayload(storage, stream);
    FinalizeLoadedScene(scene);
}

} // namespace lrc::game
