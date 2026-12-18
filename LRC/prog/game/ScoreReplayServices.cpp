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

void integerOffset(float& out, std::int32_t position) {
    __asm {
        fild position
        mov eax, out
        fstp dword ptr [eax]
    }
}

std::int32_t truncatedOffset(float valueOffset) {
    std::uint16_t originalControl, truncatingControl;
    std::int32_t result;
    __asm {
        fld valueOffset
        fnstcw originalControl
        mov ax, originalControl
        or ax, 0c00h
        mov truncatingControl, ax
        fldcw truncatingControl
        fistp result
        fldcw originalControl
    }
    return result;
}

// -1 means below the frame interval (also unordered against its first time),
// +1 means above its last time, and zero means in the interval. Comparison
// order is different in the two native search directions.
std::int32_t backwardWindow(float time, float first, float last) {
    std::int32_t result;
    __asm {
        fld time
        fcom first
        fnstsw ax
        sahf
        jc bw_below
        fcomp last
        fnstsw ax
        sahf
        ja bw_above
        mov result, 0
        jmp bw_done
    bw_below:
        fstp st(0)
        mov result, -1
        jmp bw_done
    bw_above:
        mov result, 1
    bw_done:
    }
    return result;
}

std::int32_t forwardWindow(float time, float first, float last) {
    std::int32_t result;
    __asm {
        fld time
        fcom last
        fnstsw ax
        sahf
        ja fw_above
        fcomp first
        fnstsw ax
        sahf
        jc fw_below
        mov result, 0
        jmp fw_done
    fw_above:
        fstp st(0)
        mov result, 1
        jmp fw_done
    fw_below:
        mov result, -1
    fw_done:
    }
    return result;
}

// 00509c15..00509c67. Preserve all three simultaneous x87 products, including
// the live extended-precision (1-alpha). A float32 temporary changes results.
__declspec(naked) void __fastcall interpolatePosition(
    NativeScoreVector*, const NativeScoreVector*, float) {
    __asm {
        fld dword ptr [esp + 4]
        fld1
        fsub st(0), st(1)
        fld dword ptr [ecx]
        fmul st(0), st(1)
        fld dword ptr [ecx + 4]
        fmul st(0), st(2)
        fld dword ptr [ecx + 8]
        fmulp st(3), st(0)
        fld dword ptr [edx]
        fmul st(0), st(4)
        faddp st(2), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(4)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmulp st(4), st(0)
        fxch st(3)
        faddp st(2), st(0)
        fstp dword ptr [ecx]
        fxch st(1)
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        ret 4
    }
}

bool replayEligible(NativeScoreVehicle* vehicle) {
    if ((vehicle->methods->command(vehicle, 0x10000001u) & 0xffu) == 0)
        return false;
    auto* owner = vehicle->collisionOwner;
    return owner && (owner->methods->query(owner, 0x70637274u) & 0xffu) == 0;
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
        static std::int32_t s_mode = 0, s_frame = 0, s_cursor = 0;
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
            s_rec, s_play, s_mode, s_frame, s_cursor, s_interp,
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
    return state_.playback != 0 || state_.playbackMode != 0;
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
    if (vehicle && replayEligible(vehicle)) {
        if (auto* sample = FindReplaySample(explicitStorage, frame, vehicle, parameter)) return sample;
    }
    return &state_.fallbackSample;
}

std::int32_t ScoreReplayServices::ResetTransition(NativeScoreVehicle* vehicle) const {
    auto& storage = *state_.storage;
    const auto* firstTime = &storage.frameIndex.entries[state_.currentFrame].time;
    const auto* lastTime = &storage.frameIndex.entries[add32(state_.currentFrame, 1)].time;
    float first, last;
    __asm {
        mov eax, firstTime
        fld dword ptr [eax]
        fstp first
        mov eax, lastTime
        fld dword ptr [eax]
        fstp last
    }
    std::int32_t cursor = state_.eventCursor;
    if (cursor >= storage.eventCount) cursor = add32(storage.eventCount, -1);
    if (cursor < 0) cursor = 0;

    const bool fileReplay = PlaybackSceneActive();
    auto resetAt = [&](std::int32_t index, std::int32_t transition, bool& found) {
        const auto offset = truncatedOffset(storage.eventIndex.entries[index].byteOffset);
        const auto address = reinterpret_cast<std::uintptr_t>(storage.eventWriter->data) +
                             static_cast<std::uint32_t>(offset);
        const auto* event = reinterpret_cast<const std::uint8_t*>(address);
        if (readUnsigned(event) != resetTag) {
            found = false;
            return std::int32_t(0);
        }
        found = true;
        if (fileReplay && readSigned(event + 4) < 4) return std::int32_t(0);
        const auto vehicleIndex = readSigned(event + 8);
        const auto& vehicles = state_.vehicles;
        if (fileReplay && (vehicleIndex < 0 || vehicleIndex >= vehicles.count || !vehicles.entries ||
                           !vehicles.entries[vehicleIndex]))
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
    const auto parameter = vehicle->replayParameter;
    auto* first = Sample(state_.currentFrame, vehicle, parameter);
    copyPosition(*out, first->position);
    const auto transition = ResetTransition(vehicle);
    if (state_.currentFrame < add32(state_.storage->frameCount, -1) && transition != -1) {
        auto* next = Sample(add32(state_.currentFrame, 1), vehicle, parameter);
        if (transition == 1) copyPosition(*out, next->position);
        else interpolatePosition(out, &next->position, state_.interpolation);
    }
    return out;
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
    if (tag == resetTag) {
        auto* vehicle = state_.vehicles.entries[readSigned(bytes)];
        std::int32_t player = -1;
        const auto players = storage->playerCount;
        for (std::int32_t index = 0; index < players; ++index) {
            auto* registered = index < 0 ? storage->negativeVehicle :
                                          storage->registeredVehicles.entries[index];
            if (registered == vehicle) player = index; // retain last match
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


// BEGIN replay x87 source transcription
namespace {
static const float replayMathZero = 0.0f; // PE 008faadc / 008fa984 / 008fb110 / 008fc1e8
static const float replayMathHalf = 0.5f; // PE 008fb114 / 008fc1f0
static const float replayMathOne = 1.0f; // PE 008fc1ec
static const float replayMathMaximum = 3.40282346638528859812e+38f; // PE 008fc1f4 = 7f7fffff
static const float replayMathTwo = 2.0f; // PE 008fc1f8
static const float replayMathMinusTwo = -2.0f; // PE 008fc1fc

// 00482614. Four borrowed outputs, original thiscall stack/RET 16.
__declspec(naked) void __fastcall replayWeightedState(
    NativeScoreVehicle*, void*, NativeScoreVector*, NativeScoreVector*,
    float* /* inertia[9] */, NativeScoreVector*) {
    __asm {
        PUSH EDI
        PUSH ESI
        PUSH EBP
        PUSH EBX
        SUB ESP,020h
        MOV EBP,dword ptr [ESP + 034h]
        MOV EDX,dword ptr [ESP + 038h]
        MOV EAX,dword ptr [ESP + 03ch]
        FLD dword ptr [replayMathZero]
        XOR EBX,EBX
        MOV dword ptr [EDX],EBX
        MOV dword ptr [EDX + 04h],EBX
        MOV dword ptr [EDX + 08h],EBX
        MOV dword ptr [EBP],EBX
        FLD dword ptr [EDX + 04h]
        MOV EBX,dword ptr [EDX + 04h]
        MOV dword ptr [EBP + 04h],EBX
        MOV EBX,dword ptr [EDX + 08h]
        FLD dword ptr [EDX + 08h]
        MOV dword ptr [EBP + 08h],EBX
        XOR EBP,EBP
        CMP dword ptr [ECX + 01c0h],00h
        JLE replay_004826e3
        LEA EBX,[EBP + EBP*01h]
        ADD EBX,EBX
        ADD EBX,EBX
        ADD EBX,EBX
        ADD EBX,EBX
        ADD EBX,EBX
        MOV EDI,dword ptr [ESP + 034h]
        JMP replay_00482677
    replay_0048266f:
        FLD dword ptr [EDI]
        FLD dword ptr [EDI + 04h]
        FLD dword ptr [EDI + 08h]
    replay_00482677:
        MOV ESI,dword ptr [ECX + 01c4h]
        INC EBP
        FLD dword ptr [EBX + ESI*01h + 038h]
        FLD dword ptr [EBX + ESI*01h + 020h]
        FMUL st(0), st(1)
        FADDP st(4),st(0)
        FLD dword ptr [EBX + ESI*01h + 024h]
        FMUL st(0), st(1)
        FADDP st(3),st(0)
        FLD dword ptr [EBX + ESI*01h + 028h]
        FMULP st(1), st(0)
        FADDP st(1), st(0)
        FXCH st(2)
        FSTP dword ptr [EDI]
        FSTP dword ptr [EDI + 04h]
        FSTP dword ptr [EDI + 08h]
        FLD dword ptr [EBX + ESI*01h + 038h]
        FLD dword ptr [EBX + ESI*01h + 02ch]
        FMUL st(0), st(1)
        FLD dword ptr [EBX + ESI*01h + 030h]
        FMUL st(0), st(2)
        FLD dword ptr [EBX + ESI*01h + 034h]
        FMULP st(3), st(0)
        ADD EBX,040h
        FXCH
        FADD dword ptr [EDX]
        FSTP dword ptr [EDX]
        FADD dword ptr [EDX + 04h]
        FSTP dword ptr [EDX + 04h]
        FADD dword ptr [EDX + 08h]
        FSTP dword ptr [EDX + 08h]
        CMP EBP,dword ptr [ECX + 01c0h]
        JL replay_0048266f
        MOV EBX,dword ptr [ESP + 034h]
        FLD dword ptr [EBX]
        FLD dword ptr [EBX + 04h]
        FLD dword ptr [EBX + 08h]
    replay_004826e3:
        FLD dword ptr [ECX + 0224h]
        FMUL st(3), st(0)
        MOV EBX,dword ptr [ESP + 034h]
        FXCH st(3)
        FSTP dword ptr [EBX]
        FXCH
        FMUL st(0), st(2)
        FXCH st(2)
        FMULP st(1), st(0)
        FXCH
        FSTP dword ptr [EBX + 04h]
        FSTP dword ptr [EBX + 08h]
        FLD dword ptr [ECX + 0224h]
        FLD dword ptr [EDX]
        FMUL st(0), st(1)
        FSTP dword ptr [EDX]
        FLD dword ptr [EDX + 04h]
        FMUL st(0), st(1)
        FSTP dword ptr [EDX + 04h]
        FLD dword ptr [EDX + 08h]
        FMULP st(1), st(0)
        FSTP dword ptr [EDX + 08h]
        XOR EDX,EDX
        MOV dword ptr [EAX],EDX
        MOV dword ptr [EAX + 04h],EDX
        MOV dword ptr [EAX + 08h],EDX
        MOV dword ptr [EAX + 0ch],EDX
        MOV dword ptr [EAX + 010h],EDX
        MOV dword ptr [EAX + 014h],EDX
        MOV dword ptr [EAX + 018h],EDX
        MOV dword ptr [EAX + 01ch],EDX
        MOV dword ptr [EAX + 020h],EDX
        XOR ESI,ESI
        CMP dword ptr [ECX + 01c0h],00h
        JLE replay_0048295f
        LEA EDI,[EAX + 04h]
        LEA EDX,[EAX + 0ch]
        LEA EBX,[EAX + 08h]
        FLD dword ptr [EAX + 04h]
        LEA EBP,[ESI + ESI*01h]
        ADD EBP,EBP
        FLD dword ptr [EAX + 08h]
        ADD EBP,EBP
        ADD EBP,EBP
        FLD dword ptr [EDX + 08h]
        ADD EBP,EBP
        ADD EBP,EBP
        FLD dword ptr [EAX]
        FLD dword ptr [EDX + 04h]
        FLD dword ptr [EAX + 020h]
        MOV dword ptr [ESP + 08h],EDX
        MOV dword ptr [ESP + 0ch],EBX
        MOV EBX,dword ptr [ESP + 034h]
        MOV dword ptr [ESP + 014h],EDI
        FXCH st(2)
        FSTP dword ptr [ESP + 010h]
        FXCH st(2)
        FSTP dword ptr [ESP + 04h]
        FXCH st(2)
        FSTP dword ptr [ESP]
    replay_00482792:
        FXCH st(2)
        FSTP dword ptr [ESP + 018h]
        MOV EDX,dword ptr [ECX + 01c4h]
        MOV EDI,dword ptr [ESP + 014h]
        FLD dword ptr [EBP + EDX*01h + 020h]
        INC ESI
        FSUB dword ptr [EBX]
        FLD dword ptr [EBP + EDX*01h + 024h]
        FSUB dword ptr [EBX + 04h]
        FLD st(0)
        FMUL st(0), st(0)
        FLD dword ptr [EBP + EDX*01h + 028h]
        FLD st(1)
        FXCH
        FSUB dword ptr [EBX + 08h]
        FST dword ptr [ESP + 01ch]
        FMUL st(0), st(0)
        FADD st(1),st(0)
        FXCH
        FMUL dword ptr [EBP + EDX*01h + 038h]
        FLD dword ptr [ESP + 010h]
        FADDP st(1), st(0)
        FLD st(4)
        FMUL st(0), st(0)
        FXCH
        FST dword ptr [ESP + 010h]
        FXCH
        FADD st(2),st(0)
        FADDP st(3),st(0)
        FSTP dword ptr [EAX]
        FMUL dword ptr [EBP + EDX*01h + 038h]
        FADDP st(5),st(0)
        FXCH st(4)
        FST dword ptr [EAX + 010h]
        FXCH st(4)
        FMUL dword ptr [EBP + EDX*01h + 038h]
        FADDP st(3),st(0)
        FXCH st(2)
        FST dword ptr [EAX + 020h]
        FLD dword ptr [EBP + EDX*01h + 038h]
        FMUL st(0), st(2)
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 018h]
        FSUBRP st(1), st(0)
        FST dword ptr [EDI]
        MOV EDI,dword ptr [ESP + 0ch]
        FLD dword ptr [EBP + EDX*01h + 038h]
        FMULP st(3), st(0)
        FLD dword ptr [ESP + 01ch]
        FMUL st(3), st(0)
        FLD dword ptr [ESP]
        FSUBRP st(4),st(0)
        FXCH st(3)
        FST dword ptr [ESP]
        FSTP dword ptr [EDI]
        FLD dword ptr [EBP + EDX*01h + 038h]
        FMULP st(4), st(0)
        FXCH st(2)
        FMULP st(3), st(0)
        FLD dword ptr [ESP + 04h]
        FSUBRP st(3),st(0)
        ADD EBP,040h
        FXCH st(2)
        FST dword ptr [ESP + 04h]
        FSTP dword ptr [EAX + 014h]
        CMP ESI,dword ptr [ECX + 01c0h]
        FXCH st(2)
        JL replay_00482792
        FSTP st(1)
        FSTP st(0)
        MOV EDX,dword ptr [ESP + 08h]
    replay_0048285b:
        FSTP dword ptr [EAX + 0ch]
        MOV EBX,dword ptr [EAX + 08h]
        MOV EBP,dword ptr [ESP + 040h]
        MOV dword ptr [EAX + 018h],EBX
        MOV EDX,dword ptr [EDX + 08h]
        MOV dword ptr [EAX + 01ch],EDX
        XOR EAX,EAX
        XOR EDX,EDX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [EBP],EAX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [EBP + 04h],EAX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [EBP + 08h],EAX
        CMP dword ptr [ECX + 01c0h],00h
        JLE replay_0048296a
        LEA EAX,[EDX + EDX*01h]
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        FXCH
        FSTP dword ptr [ESP + 04h]
        MOV EBP,dword ptr [ESP + 040h]
        MOV ESI,dword ptr [ESP + 034h]
        FXCH
        FSTP dword ptr [ESP]
    replay_004828ba:
        FSTP dword ptr [ESP + 01ch]
        MOV EBX,dword ptr [ECX + 01c4h]
        INC EDX
        FLD dword ptr [EAX + EBX*01h + 020h]
        FLD dword ptr [ESI]
        FSUBR st(0),st(1)
        FLD dword ptr [EAX + EBX*01h + 024h]
        FLD dword ptr [ESI + 04h]
        FSUBR st(0),st(1)
        FLD dword ptr [EAX + EBX*01h + 028h]
        FLD st(1)
        FLD dword ptr [ESI + 08h]
        FSUBR st(0),st(2)
        FXCH st(6)
        FSUB dword ptr [EAX + EBX*01h + 02ch]
        FLD st(6)
        FXCH
        FMUL st(7), st(0)
        FXCH st(5)
        FSUB dword ptr [EAX + EBX*01h + 030h]
        FMUL st(1), st(0)
        FXCH st(5)
        FMULP st(4), st(0)
        FXCH st(2)
        FSUB dword ptr [EAX + EBX*01h + 034h]
        FMUL st(1), st(0)
        FXCH st(2)
        FSUBP st(1), st(0)
        FXCH
        FMUL st(0), st(4)
        FSUBP st(5),st(0)
        FXCH st(2)
        FMULP st(3), st(0)
        FSUBP st(2),st(0)
        FMUL dword ptr [EAX + EBX*01h + 038h]
        FXCH st(2)
        FMUL dword ptr [EAX + EBX*01h + 038h]
        FXCH
        FMUL dword ptr [EAX + EBX*01h + 038h]
        FLD dword ptr [ESP]
        FADDP st(3),st(0)
        ADD EAX,040h
        FXCH st(2)
        FST dword ptr [ESP]
        FSTP dword ptr [EBP]
        FLD dword ptr [ESP + 04h]
        FADDP st(1), st(0)
        FST dword ptr [ESP + 04h]
        FSTP dword ptr [EBP + 04h]
        FLD dword ptr [ESP + 01ch]
        FADDP st(1), st(0)
        FST dword ptr [EBP + 08h]
        CMP EDX,dword ptr [ECX + 01c0h]
        JL replay_004828ba
        FSTP st(0)
        ADD ESP,020h
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 010h
    replay_0048295f:
        FLD dword ptr [EAX + 04h]
        LEA EDX,[EAX + 0ch]
        JMP replay_0048285b
    replay_0048296a:
        FSTP st(0)
        FSTP st(0)
        FSTP st(0)
        ADD ESP,020h
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 010h
    }
}

// 00470df0. Native zero/unordered basis branches and x87 store points.
__declspec(naked) void __fastcall replayBodyTransform(
    NativeReplaySegment*, void*, NativeScoreTransform*, const NativeReplayBody*) {
    __asm {
        PUSH EDI
        PUSH ESI
        SUB ESP,030h
        MOV ESI,dword ptr [ESP + 03ch]
        MOV EDI,dword ptr [ESP + 040h]
        MOV ECX,dword ptr [ECX + 080h]
        MOV EDX,dword ptr [ECX]
        ADD EDX,EDX
        ADD EDX,EDX
        ADD EDX,EDX
        MOV EAX,dword ptr [EDI + EDX*08h + 020h]
        FLD dword ptr [EDI + EDX*08h + 020h]
        MOV dword ptr [ESP + 024h],EAX
        FLD dword ptr [EDI + EDX*08h + 024h]
        MOV EAX,dword ptr [EDI + EDX*08h + 024h]
        MOV dword ptr [ESP + 028h],EAX
        MOV EAX,dword ptr [EDI + EDX*08h + 028h]
        FLD dword ptr [EDI + EDX*08h + 028h]
        MOV dword ptr [ESP + 02ch],EAX
        MOV EAX,dword ptr [ECX + 04h]
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        FLD dword ptr [EDI + EAX*08h + 020h]
        FSUB st(0),st(3)
        FLD st(0)
        FMUL st(0), st(0)
        FLD dword ptr [EDI + EAX*08h + 024h]
        FSUB st(0),st(4)
        FLD st(0)
        FLD dword ptr [EDI + EAX*08h + 028h]
        FSUB st(0),st(5)
        FXCH
        FMUL st(0), st(0)
        FADDP st(3),st(0)
        FLD st(0)
        FMUL st(0), st(0)
        FADDP st(3),st(0)
        FXCH st(2)
        FSQRT
        FCOM dword ptr [replayMathZero]
        FNSTSW AX
        SAHF
        JZ replay_00470fd3
        FDIV st(3),st(0)
        FDIV st(1),st(0)
        FDIVP st(2),st(0)
        FXCH st(2)
        FST dword ptr [ESP + 018h]
        FXCH st(2)
        FST dword ptr [ESP + 01ch]
        FXCH
        FST dword ptr [ESP + 020h]
    replay_00470e87:
        MOV EDX,dword ptr [ECX + 08h]
        ADD EDX,EDX
        ADD EDX,EDX
        ADD EDX,EDX
        FLD dword ptr [EDI + EDX*08h + 020h]
        FSUBRP st(6),st(0)
        FLD dword ptr [EDI + EDX*08h + 024h]
        FSUBRP st(5),st(0)
        FLD st(4)
        FMUL st(0), st(0)
        FLD dword ptr [EDI + EDX*08h + 028h]
        FSUBRP st(5),st(0)
        FLD st(6)
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FLD st(4)
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FSQRT
        FCOM dword ptr [replayMathZero]
        FNSTSW AX
        SAHF
        JZ replay_00470f9a
        FDIV st(6),st(0)
        FDIV st(5),st(0)
        FDIVP st(4),st(0)
        FXCH st(5)
        FST dword ptr [ESP + 0ch]
        FXCH st(4)
        FST dword ptr [ESP + 010h]
        FXCH st(3)
        FST dword ptr [ESP + 014h]
    replay_00470edb:
        MOV EDX,dword ptr [ESP + 018h]
        FLD st(1)
        FMUL st(0), st(1)
        MOV dword ptr [ESI],EDX
        MOV ECX,dword ptr [ESP + 01ch]
        FLD st(6)
        MOV dword ptr [ESI + 04h],ECX
        MOV EDI,dword ptr [ESP + 020h]
        FMUL st(0), st(5)
        MOV dword ptr [ESI + 08h],EDI
        MOV EAX,dword ptr [ESP + 0ch]
        FSUBP st(1), st(0)
        MOV dword ptr [ESI + 0ch],EAX
        MOV EAX,dword ptr [ESP + 010h]
        FXCH st(5)
        FMUL st(6), st(0) //00470f06: destination is st(6), not st(0)
        MOV dword ptr [ESI + 010h],EAX
        MOV EAX,dword ptr [ESP + 014h]
        FXCH
        FMUL st(0), st(3)
        MOV dword ptr [ESI + 014h],EAX
        FSUBP st(6),st(0)
        FXCH st(3)
        FMULP st(2), st(0)
        FMULP st(2), st(0)
        FSUBRP st(1), st(0)
        FLD st(1)
        FMUL st(0), st(0)
        FLD st(3)
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FLD st(1)
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FSQRT
        FCOM dword ptr [replayMathZero]
        FNSTSW AX
        SAHF
        JZ replay_00470f83
        FDIV st(2),st(0)
        FDIV st(3),st(0)
        FDIVP st(1), st(0)
        FXCH
        FSTP dword ptr [ESP]
        FXCH
        FSTP dword ptr [ESP + 04h]
        FSTP dword ptr [ESP + 08h]
    replay_00470f52:
        MOV EAX,dword ptr [ESP]
        MOV dword ptr [ESI + 018h],EAX
        MOV EDX,dword ptr [ESP + 04h]
        MOV dword ptr [ESI + 01ch],EDX
        MOV ECX,dword ptr [ESP + 08h]
        MOV dword ptr [ESI + 020h],ECX
        MOV EDI,dword ptr [ESP + 024h]
        MOV dword ptr [ESI + 024h],EDI
        MOV EAX,dword ptr [ESP + 028h]
        MOV dword ptr [ESI + 028h],EAX
        MOV EAX,dword ptr [ESP + 02ch]
        MOV dword ptr [ESI + 02ch],EAX
        ADD ESP,030h
        POP ESI
        POP EDI
        RET 08h
    replay_00470f83:
        FSTP st(2)
        FSTP st(1)
        FSTP st(1)
        FSTP st(0)
        XOR EAX,EAX
        MOV dword ptr [ESP],EAX
        MOV dword ptr [ESP + 04h],EAX
        MOV dword ptr [ESP + 08h],EAX
        JMP replay_00470f52
    replay_00470f9a:
        FSTP st(4)
        FSTP st(3)
        FSTP st(3)
        FSTP st(3)
        FLD dword ptr [replayMathZero]
        XOR EAX,EAX
        MOV dword ptr [ESP + 0ch],EAX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [ESP + 010h],EAX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [ESP + 014h],EAX
        FXCH
        FXCH st(3)
        FXCH st(5)
        FXCH st(2)
        FXCH st(4)
        FXCH
        JMP replay_00470edb
    replay_00470fd3:
        FSTP st(0)
        FSTP st(0)
        FSTP st(0)
        FSTP st(0)
        FLD dword ptr [replayMathZero]
        XOR EAX,EAX
        MOV dword ptr [ESP + 018h],EAX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [ESP + 01ch],EAX
        FLD dword ptr [replayMathZero]
        MOV dword ptr [ESP + 020h],EAX
        JMP replay_00470e87
    }
}

// 0048acb8. Signed index check; no segment-count bounds check is present.


// 004a7784. The right recursion remains live in ST0; left is float32.
__declspec(naked) float __fastcall replayTransferValue(
    NativeScoreVehicle*, void*, std::int32_t) {
    __asm {
        PUSH EDI
        PUSH ESI
        PUSH EBP
        PUSH ESI
        MOV EDI,ECX
        MOV EAX,dword ptr [ESP + 014h]
        TEST EAX,EAX
        JL replay_004a785a
        LEA ESI,[EAX + EAX*04h]
        MOV EBP,dword ptr [EDI + 04a4h]
        MOVZX EAX,byte ptr [EBP + ESI*04h + 011h]
        CMP EAX,02h
        JZ replay_004a7847
        FLDZ
        CMP EAX,01h
        FSTP dword ptr [ESP]
        JZ replay_004a781c
    replay_004a77b7:
        MOVZX EAX,byte ptr [EBP + ESI*04h + 012h]
        CMP EAX,02h
        JZ replay_004a780f
        CMP EAX,01h
        JZ replay_004a77ea
        FLDZ
        TEST EAX,EAX
        JZ replay_004a77de
    replay_004a77cc:
        FLD dword ptr [ESP]
        FADDP st(1), st(0)
        FMUL dword ptr [replayMathHalf]
        POP ECX
        POP EBP
        POP ESI
        POP EDI
        RET 04h
    replay_004a77de:
        FSTP st(0)
        FLD dword ptr [ESP]
        POP ECX
        POP EBP
        POP ESI
        POP EDI
        RET 04h
    replay_004a77ea:
        MOV EAX,dword ptr [EBP + ESI*04h + 0ch]
        LEA EDX,[EAX + EAX*04h]
        ADD EDX,EDX
        ADD EDX,EDX
        LEA EBP,[EDX + EDX*01h]
        ADD EBP,EBP
        ADD EBP,EBP
        ADD EBP,EBP
        SUB EBP,EDX
        MOV ECX,dword ptr [EDI + 04bch]
        FLD dword ptr [EBP + ECX*01h + 0d4h]
        JMP replay_004a77cc
    replay_004a780f:
        PUSH dword ptr [EBP + ESI*04h + 0ch]
        MOV ECX,EDI
        CALL replayTransferValue
        JMP replay_004a77cc
    replay_004a781c:
        MOV EAX,dword ptr [EBP + ESI*04h + 08h]
        LEA EDX,[EAX + EAX*04h]
        ADD EDX,EDX
        ADD EDX,EDX
        LEA EAX,[EDX + EDX*01h]
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        SUB EAX,EDX
        MOV EDX,dword ptr [EDI + 04bch]
        FLD dword ptr [EAX + EDX*01h + 0d4h]
        FSTP dword ptr [ESP]
        JMP replay_004a77b7
    replay_004a7847:
        PUSH dword ptr [EBP + ESI*04h + 08h]
        MOV ECX,EDI
        CALL replayTransferValue
        FSTP dword ptr [ESP]
        JMP replay_004a77b7
    replay_004a785a:
        FLD dword ptr [replayMathZero]
        POP ECX
        POP EBP
        POP ESI
        POP EDI
        RET 04h
    }
}

// 0050aa78..0050af24. Initial pose/inverse inertia, original x87 schedule.
__declspec(naked) void __fastcall replayInitializePose(
    NativeReplayStorage*, void*, NativeScoreVehicle*, std::int32_t) {
    __asm {
        PUSH EDI
        PUSH ESI
        PUSH EBP
        PUSH EBX
        SUB ESP,010ch
        MOV dword ptr [ESP],ECX
        MOV EBP,dword ptr [ESP + 0120h]
        MOV ESI,dword ptr [ESP + 0124h]
        LEA ECX,[ESP + 0a0h]
        LEA EDI,[ESP + 058h]
        LEA EDX,[ESP + 0dch]
        LEA EAX,[ESP + 064h]
        PUSH EAX
        PUSH EDX
        PUSH EDI
        PUSH ECX
        MOV ECX,EBP
        CALL replayWeightedState
        MOV ECX,EBP
        CALL VehicleSelectedSegment
        MOV EDI,dword ptr [EAX + 040h]
        LEA EBP,[ESI + ESI*01h]
        ADD EBP,EBP
        FLD dword ptr [EAX + 040h]
        SUB EBP,ESI
        ADD EBP,EBP
        FST dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESP]
        MOV dword ptr [ESP + 0ach],EDI
        MOV EDX,dword ptr [EAX + 044h]
        INC ESI
        FLD dword ptr [EAX + 044h]
        FST dword ptr [ESP + 014h]
        MOV dword ptr [ESP + 0b0h],EDX
        MOV EDX,dword ptr [EAX + 048h]
        FLD dword ptr [EAX + 048h]
        FSTP dword ptr [ESP + 018h]
        MOV dword ptr [ESP + 0b4h],EDX
        MOV EDX,dword ptr [EAX + 04ch]
        FLD dword ptr [EAX + 04ch]
        FST dword ptr [ESP + 01ch]
        MOV dword ptr [ESP + 0b8h],EDX
        MOV EDX,dword ptr [EAX + 050h]
        FLD dword ptr [EAX + 050h]
        FMUL st(3), st(0)
        FST dword ptr [ESP + 020h]
        MOV dword ptr [ESP + 0bch],EDX
        MOV EDX,dword ptr [EAX + 054h]
        FLD dword ptr [EAX + 054h]
        FST dword ptr [ESP + 024h]
        MOV dword ptr [ESP + 0c0h],EDX
        MOV EDX,dword ptr [EAX + 058h]
        FLD dword ptr [EAX + 058h]
        FSTP dword ptr [ESP + 028h]
        MOV dword ptr [ESP + 0c4h],EDX
        MOV EDX,dword ptr [EAX + 05ch]
        FLD dword ptr [EAX + 05ch]
        FST dword ptr [ESP + 02ch]
        MOV dword ptr [ESP + 0c8h],EDX
        MOV EDX,dword ptr [EAX + 060h]
        FLD dword ptr [EAX + 060h]
        FST dword ptr [ESP + 030h]
        FMUL st(0), st(6)
        MOV dword ptr [ESP + 0cch],EDX
        MOV EDX,dword ptr [EAX + 064h]
        FLD dword ptr [EAX + 064h]
        FSTP dword ptr [ESP + 034h]
        MOV dword ptr [ESP + 0d0h],EDX
        MOV EDX,dword ptr [EAX + 068h]
        FLD dword ptr [EAX + 068h]
        FSTP dword ptr [ESP + 038h]
        MOV dword ptr [ESP + 0d4h],EDX
        MOV EDX,dword ptr [EAX + 06ch]
        FLD dword ptr [EAX + 06ch]
        FSTP dword ptr [ESP + 03ch]
        MOV dword ptr [ESP + 0d8h],EDX
        FLD st(5)
        FMULP st(3), st(0)
        FXCH st(6)
        FSTP dword ptr [ESP + 040h]
        FLD st(3)
        FMULP st(1), st(0)
        FXCH
        FST dword ptr [ESP + 044h]
        FXCH
        FST dword ptr [ESP + 048h]
        FLD dword ptr [ESP + 028h]
        FLD st(0)
        FMULP st(3), st(0)
        FXCH st(2)
        FADDP st(6),st(0)
        FLD dword ptr [ESP + 018h]
        FLD st(0)
        FMULP st(2), st(0)
        FXCH
        FADDP st(6),st(0)
        FMUL st(0), st(2)
        FMULP st(1), st(0)
        FSUBP st(4),st(0)
        FLD st(2)
        FMULP st(2), st(0)
        FLD dword ptr [ESP + 030h]
        FMUL st(2), st(0)
        FXCH st(2)
        FSUBP st(4),st(0)
        FLD dword ptr [ESP + 024h]
        FLD st(0)
        FLD st(2)
        FLD dword ptr [ESP + 02ch]
        FMUL st(2), st(0)
        FXCH
        FMUL st(0), st(5)
        FXCH st(2)
        FMUL dword ptr [ESP + 010h]
        FSUBP st(7),st(0)
        FLD st(0)
        FMUL st(0), st(3)
        FSUBP st(2),st(0)
        FXCH
        FDIV st(0),st(6)
        FSTP dword ptr [ESP + 04ch]
        FXCH st(4)
        FCHS
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 018h]
        FMUL st(5), st(0)
        FXCH st(5)
        FADDP st(1), st(0)
        FDIV st(0),st(5)
        FXCH st(2)
        FMUL st(0), st(4)
        FXCH st(2)
        FSTP dword ptr [ESP + 050h]
        FLD dword ptr [ESP + 044h]
        FSUBRP st(2),st(0)
        FXCH
        FDIV st(0),st(4)
        FSTP dword ptr [ESP + 044h]
        FLD dword ptr [ESP + 01ch]
        FLD st(0)
        FCHS
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 028h]
        FLD st(0)
        FMUL st(0), st(4)
        FADDP st(2),st(0)
        FXCH
        FDIV st(0),st(6)
        FSTP dword ptr [ESP + 054h]
        FLD st(0)
        FMUL st(0), st(5)
        FLD dword ptr [ESP + 010h]
        FMUL st(5), st(0)
        FXCH
        FSUBP st(5),st(0)
        FXCH st(4)
        FDIV st(0),st(6)
        FXCH st(4)
        FCHS
        FMUL st(3), st(0)
        FXCH st(2)
        FMUL st(5), st(0)
        FXCH st(5)
        FADDP st(3),st(0)
        FXCH st(2)
        FDIV st(0),st(5)
        FLD dword ptr [ESP + 020h]
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 048h]
        FSUBRP st(1), st(0)
        FDIV st(0),st(6)
        FXCH st(2)
        FMUL dword ptr [ESP + 02ch]
        FLD dword ptr [ESP + 014h]
        FMUL st(4), st(0)
        FXCH st(4)
        FADDP st(1), st(0)
        FDIV st(0),st(6)
        FXCH st(3)
        FMULP st(5), st(0)
        FLD dword ptr [ESP + 040h]
        FSUBRP st(5),st(0)
        FXCH st(5)
        FDIVP st(4),st(0)
        FLD dword ptr [ESP + 034h]
        FSUBR dword ptr [ESP + 0a0h]
        FLD dword ptr [ESP + 038h]
        FSUBR dword ptr [ESP + 0a4h]
        FLD dword ptr [ESP + 03ch]
        FSUBR dword ptr [ESP + 0a8h]
        FXCH st(2)
        FST dword ptr [ESP + 0100h]
        FXCH
        FST dword ptr [ESP + 0104h]
        FXCH st(2)
        FST dword ptr [ESP + 0108h]
        FMULP st(3), st(0)
        FXCH
        FMUL dword ptr [ESP + 054h]
        FADDP st(2),st(0)
        FMUL dword ptr [ESP + 04ch]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 094h]
        FMUL dword ptr [ESP + 0108h]
        FXCH
        FMUL dword ptr [ESP + 0104h]
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 050h]
        FMUL dword ptr [ESP + 0100h]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 098h]
        FMUL dword ptr [ESP + 0108h]
        FXCH
        FMUL dword ptr [ESP + 0104h]
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 044h]
        FMUL dword ptr [ESP + 0100h]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 09ch]
        MOV EDX,dword ptr [ECX + 090h]
        MOV EAX,dword ptr [ESP + 094h]
        MOV dword ptr [EDX + EBP*08h],EAX
        MOV EAX,dword ptr [ESP + 098h]
        MOV dword ptr [EDX + EBP*08h + 04h],EAX
        MOV EAX,dword ptr [ESP + 09ch]
        MOV dword ptr [EDX + EBP*08h + 08h],EAX
        MOV EAX,dword ptr [ECX + 090h]
        FLD dword ptr [ESP + 0ech]
        FLD dword ptr [ESP + 0dch]
        FMUL st(0), st(1)
        FST dword ptr [ESP + 054h]
        FLD dword ptr [ESP + 0e0h]
        FLD st(0)
        FMUL dword ptr [ESP + 0f0h]
        FST dword ptr [ESP + 050h]
        FLD dword ptr [ESP + 0e8h]
        FLD st(0)
        FMUL dword ptr [ESP + 0f8h]
        FST dword ptr [ESP + 04ch]
        FLD dword ptr [ESP + 0fch]
        FMULP st(5), st(0)
        FLD dword ptr [ESP + 0f4h]
        FLD st(0)
        FMULP st(4), st(0)
        FXCH st(3)
        FADDP st(5),st(0)
        FLD dword ptr [ESP + 0e4h]
        FLD st(0)
        FMULP st(2), st(0)
        FXCH
        FADDP st(5),st(0)
        FMUL st(0), st(5)
        FMULP st(2), st(0)
        FXCH
        FSUBP st(3),st(0)
        FLD st(1)
        FMULP st(1), st(0)
        FLD dword ptr [ESP + 0fch]
        FMUL st(1), st(0)
        FXCH
        FSUBP st(3),st(0)
        FLD dword ptr [ESP + 0f0h]
        FLD st(0)
        FLD st(5)
        FLD dword ptr [ESP + 0f8h]
        FMUL st(2), st(0)
        FXCH
        FMUL st(0), st(4)
        FXCH st(2)
        FMUL dword ptr [ESP + 0dch]
        FSUBP st(6),st(0)
        FLD st(0)
        FMUL st(0), st(3)
        FSUBP st(2),st(0)
        FXCH
        FDIV st(0),st(5)
        FSTP dword ptr [ESP + 070h]
        FXCH st(3)
        FCHS
        FMUL st(0), st(2)
        FLD dword ptr [ESP + 0e4h]
        FMUL st(4), st(0)
        FXCH st(4)
        FADDP st(1), st(0)
        FDIV st(0),st(4)
        FXCH st(3)
        FMUL st(5), st(0)
        MOV EDX,dword ptr [ESP + 070h]
        FXCH st(3)
        FSTP dword ptr [ESP + 074h]
        FLD dword ptr [ESP + 050h]
        FSUBRP st(5),st(0)
        FXCH st(3)
        FDIV st(4),st(0)
        FXCH st(4)
        FSTP dword ptr [ESP + 078h]
        FLD dword ptr [ESP + 0e8h]
        FLD st(0)
        FCHS
        FMUL st(0), st(2)
        FLD dword ptr [ESP + 0f4h]
        FLD st(0)
        FMUL st(0), st(6)
        FADDP st(2),st(0)
        FXCH
        FDIV st(0),st(6)
        FSTP dword ptr [ESP + 07ch]
        FLD st(0)
        FMUL st(0), st(4)
        FLD dword ptr [ESP + 0dch]
        FMUL st(4), st(0)
        FXCH
        FSUBP st(4),st(0)
        FXCH st(3)
        FDIV st(0),st(6)
        FXCH st(3)
        FCHS
        FMUL st(5), st(0)
        FXCH st(3)
        FSTP dword ptr [ESP + 080h]
        FXCH
        FMUL st(3), st(0)
        FXCH st(3)
        FADDP st(4),st(0)
        FXCH st(3)
        FDIV st(0),st(4)
        FSTP dword ptr [ESP + 084h]
        FLD dword ptr [ESP + 0ech]
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 04ch]
        FSUBRP st(1), st(0)
        FDIV st(0),st(4)
        FSTP dword ptr [ESP + 088h]
        FMUL dword ptr [ESP + 0f8h]
        FLD dword ptr [ESP + 0e0h]
        FMUL st(3), st(0)
        FXCH st(3)
        FADDP st(1), st(0)
        FDIV st(0),st(3)
        FXCH st(2)
        FMULP st(1), st(0)
        FXCH
        FSTP dword ptr [ESP + 08ch]
        FLD dword ptr [ESP + 054h]
        FSUBRP st(1), st(0)
        FDIVRP st(1), st(0)
        FSTP dword ptr [ESP + 090h]
        MOV dword ptr [EAX + EBP*08h + 0ch],EDX
        MOV EDX,dword ptr [ESP + 074h]
        MOV dword ptr [EAX + EBP*08h + 010h],EDX
        MOV EDX,dword ptr [ESP + 078h]
        MOV dword ptr [EAX + EBP*08h + 014h],EDX
        MOV EDX,dword ptr [ESP + 07ch]
        MOV dword ptr [EAX + EBP*08h + 018h],EDX
        MOV EDX,dword ptr [ESP + 080h]
        MOV dword ptr [EAX + EBP*08h + 01ch],EDX
        MOV EDX,dword ptr [ESP + 084h]
        MOV dword ptr [EAX + EBP*08h + 020h],EDX
        MOV EDX,dword ptr [ESP + 088h]
        MOV dword ptr [EAX + EBP*08h + 024h],EDX
        MOV EDX,dword ptr [ESP + 08ch]
        MOV dword ptr [EAX + EBP*08h + 028h],EDX
        MOV EDX,dword ptr [ESP + 090h]
        MOV dword ptr [EAX + EBP*08h + 02ch],EDX
        ADD ESP,010ch
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 08h
    }
}

// Native scratch offsets from CaptureFrame. Selected components survive each key.
struct ReplayCaptureWorkspace {
    float scratch00[11];
    float selectedW, selectedZ, selectedY, selectedX; // +2c..38
    float scratch3c[23];
    NativeReplaySample sample;                  // +98
    NativeScoreVector flippedColumn;            // +c8
    NativeScoreTransform product;               // +d4
    NativeScoreTransform transform;             // +104
    NativeScoreTransform quaternionTransform;   // +134
    float playerPair[2];                        // +164
    float candidates[8];                        // +16c
};
static_assert(sizeof(ReplayCaptureWorkspace) == 0x18c);
static_assert(offsetof(ReplayCaptureWorkspace, selectedW) == 0x2c);
static_assert(offsetof(ReplayCaptureWorkspace, sample) == 0x98);
static_assert(offsetof(ReplayCaptureWorkspace, flippedColumn) == 0xc8);
static_assert(offsetof(ReplayCaptureWorkspace, product) == 0xd4);
static_assert(offsetof(ReplayCaptureWorkspace, transform) == 0x104);
static_assert(offsetof(ReplayCaptureWorkspace, quaternionTransform) == 0x134);
static_assert(offsetof(ReplayCaptureWorkspace, playerPair) == 0x164);
static_assert(offsetof(ReplayCaptureWorkspace, candidates) == 0x16c);

// 0050b254..0050ba8c. ESP scratch references become the typed workspace in ESI.
// EDI is the selected segment; its native scaled-index register becomes zero.
// Both sign choices for W and all eight XYZ choices retain native NaN flags.
__declspec(naked) void __fastcall replayCaptureMath(
    ReplayCaptureWorkspace*, NativeReplaySegment*) {
    __asm {
        PUSH EDI
        PUSH ESI
        PUSH EBP
        MOV ESI,ECX
        MOV EDI,EDX
        FLD dword ptr [ESI + 0104h]
        XOR EAX,EAX
        FLD st(0)
        FLD dword ptr [EDI + EAX*08h + 0a8h]
        FMUL st(1), st(0)
        FLD dword ptr [ESI + 0110h]
        FLD st(0)
        FLD dword ptr [EDI + EAX*08h + 0ach]
        FMUL st(1), st(0)
        FXCH
        FADDP st(4),st(0)
        FLD dword ptr [ESI + 011ch]
        FLD st(0)
        FLD st(1)
        FXCH
        FMUL dword ptr [EDI + EAX*08h + 0b0h]
        FADDP st(6),st(0)
        FLD st(3)
        FXCH st(6)
        FSTP dword ptr [ESI + 0d4h]
        FLD st(6)
        FMUL dword ptr [EDI + EAX*08h + 0b4h]
        FXCH st(6)
        FMUL dword ptr [EDI + EAX*08h + 0b8h]
        FADDP st(6),st(0)
        FLD st(1)
        FMUL dword ptr [EDI + EAX*08h + 0bch]
        FADDP st(6),st(0)
        FLD st(6)
        FXCH st(6)
        FSTP dword ptr [ESI + 0e0h]
        FLD st(3)
        FXCH st(6)
        FMUL dword ptr [EDI + EAX*08h + 0c0h]
        FXCH st(6)
        FMUL dword ptr [EDI + EAX*08h + 0c4h]
        FADDP st(6),st(0)
        FLD dword ptr [EDI + EAX*08h + 0c8h]
        FMUL st(1), st(0)
        FXCH
        FADDP st(6),st(0)
        FXCH st(5)
        FSTP dword ptr [ESI + 0ech]
        FLD dword ptr [EDI + EAX*08h + 0cch]
        FMUL st(6), st(0)
        FXCH st(6)
        FADD dword ptr [ESI + 0128h]
        FXCH st(3)
        FMUL dword ptr [EDI + EAX*08h + 0d0h]
        FADDP st(3),st(0)
        FMUL dword ptr [EDI + EAX*08h + 0d4h]
        FADDP st(2),st(0)
        FXCH
        FSTP dword ptr [ESI + 0f8h]
        FLD dword ptr [ESI + 0108h]
        FLD st(0)
        FMULP st(3), st(0)
        FLD dword ptr [ESI + 0114h]
        FLD st(0)
        FMULP st(3), st(0)
        FXCH st(2)
        FADDP st(3),st(0)
        FLD st(1)
        FLD dword ptr [ESI + 0120h]
        FLD st(0)
        FMUL dword ptr [EDI + EAX*08h + 0b0h]
        FADDP st(5),st(0)
        FLD st(3)
        FXCH st(5)
        FSTP dword ptr [ESI + 0d8h]
        FLD st(2)
        FMUL dword ptr [EDI + EAX*08h + 0b4h]
        FXCH st(5)
        FMUL dword ptr [EDI + EAX*08h + 0b8h]
        FADDP st(5),st(0)
        FLD st(0)
        FMUL dword ptr [EDI + EAX*08h + 0bch]
        FADDP st(5),st(0)
        FLD st(2)
        FXCH st(5)
        FSTP dword ptr [ESI + 0e4h]
        FXCH st(2)
        FMUL st(0), st(6)
        FXCH st(4)
        FMUL dword ptr [EDI + EAX*08h + 0c0h]
        FLD dword ptr [EDI + EAX*08h + 0c4h]
        FMUL st(2), st(0)
        FXCH st(2)
        FADDP st(1), st(0)
        FLD st(2)
        FMUL st(0), st(6)
        FADDP st(1), st(0)
        FSTP dword ptr [ESI + 0f0h]
        FXCH st(3)
        FADD dword ptr [ESI + 012ch]
        FXCH st(2)
        FMUL dword ptr [EDI + EAX*08h + 0d0h]
        FADDP st(2),st(0)
        FMUL dword ptr [EDI + EAX*08h + 0d4h]
        FADDP st(1), st(0)
        FSTP dword ptr [ESI + 0fch]
        FLD dword ptr [ESI + 010ch]
        FLD dword ptr [ESI + 0118h]
        FMUL st(2), st(0)
        FLD dword ptr [EDI + EAX*08h + 0a8h]
        FMUL st(0), st(2)
        FLD dword ptr [EDI + EAX*08h + 0ach]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FLD dword ptr [ESI + 0124h]
        FMUL st(5), st(0)
        FLD dword ptr [EDI + EAX*08h + 0b0h]
        FMUL st(0), st(1)
        FADDP st(2),st(0)
        FXCH
        FSTP dword ptr [ESI + 0dch]
        FLD dword ptr [EDI + EAX*08h + 0b4h]
        FMUL st(0), st(3)
        FLD dword ptr [EDI + EAX*08h + 0b8h]
        FMUL st(0), st(3)
        FADDP st(1), st(0)
        FLD dword ptr [EDI + EAX*08h + 0bch]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FSTP dword ptr [ESI + 0e8h]
        FLD dword ptr [EDI + EAX*08h + 0c0h]
        FMUL st(0), st(3)
        FADDP st(4),st(0)
        FXCH st(4)
        FADDP st(3),st(0)
        FXCH st(2)
        FSTP dword ptr [ESI + 0f4h]
        FMULP st(3), st(0)
        FXCH st(2)
        FADD dword ptr [ESI + 0130h]
        FXCH st(2)
        FMUL dword ptr [EDI + EAX*08h + 0d0h]
        FADDP st(2),st(0)
        FMUL dword ptr [EDI + EAX*08h + 0d4h]
        FADDP st(1), st(0)
        FSTP dword ptr [ESI + 0100h]
        MOV ECX,dword ptr [ESI + 0d4h]
        MOV EBP,dword ptr [ESI + 0d8h]
        MOV EDI,dword ptr [ESI + 0dch]
        MOV dword ptr [ESI + 0104h],ECX
        MOV EAX,dword ptr [ESI + 0e0h]
        MOV dword ptr [ESI + 0108h],EBP
        MOV dword ptr [ESI + 010ch],EDI
        MOV dword ptr [ESI + 0110h],EAX
        MOV EAX,dword ptr [ESI + 0e4h]
        MOV dword ptr [ESI + 0114h],EAX
        MOV EAX,dword ptr [ESI + 0e8h]
        MOV dword ptr [ESI + 0118h],EAX
        MOV EAX,dword ptr [ESI + 0ech]
        MOV dword ptr [ESI + 011ch],EAX
        MOV EAX,dword ptr [ESI + 0f0h]
        MOV dword ptr [ESI + 0120h],EAX
        MOV EAX,dword ptr [ESI + 0f4h]
        MOV dword ptr [ESI + 0124h],EAX
        MOV EAX,dword ptr [ESI + 0f8h]
        MOV dword ptr [ESI + 0128h],EAX
        MOV EAX,dword ptr [ESI + 0fch]
        MOV dword ptr [ESI + 012ch],EAX
        MOV EAX,dword ptr [ESI + 0100h]
        MOV dword ptr [ESI + 0130h],EAX
        MOV ECX,dword ptr [ESI + 0128h]
        MOV EBP,dword ptr [ESI + 012ch]
        MOV EDI,dword ptr [ESI + 0130h]
        MOV dword ptr [ESI + 098h],ECX
        MOV EAX,dword ptr [ESI + 0104h]
        MOV dword ptr [ESI + 09ch],EBP
        MOV dword ptr [ESI + 0a0h],EDI
        MOV dword ptr [ESI + 0134h],EAX
        MOV EAX,dword ptr [ESI + 0108h]
        FLD dword ptr [ESI + 0108h]
        FLD st(0)
        FXCH
        FST dword ptr [ESI + 014h]
        MOV dword ptr [ESI + 0138h],EAX
        MOV EAX,dword ptr [ESI + 010ch]
        FLD dword ptr [ESI + 010ch]
        FST dword ptr [ESI + 020h]
        MOV dword ptr [ESI + 013ch],EAX
        MOV EAX,dword ptr [ESI + 0110h]
        FLD dword ptr [ESI + 0110h]
        FMUL st(2), st(0)
        FST dword ptr [ESI + 01ch]
        MOV dword ptr [ESI + 0140h],EAX
        MOV EAX,dword ptr [ESI + 0114h]
        MOV dword ptr [ESI + 0144h],EAX
        MOV EAX,dword ptr [ESI + 0118h]
        FLD dword ptr [ESI + 0118h]
        FST dword ptr [ESI + 018h]
        FMUL st(4), st(0)
        MOV dword ptr [ESI + 0148h],EAX
        MOV EAX,dword ptr [ESI + 011ch]
        FLD dword ptr [ESI + 011ch]
        FMUL st(5), st(0)
        FST dword ptr [ESI + 024h]
        MOV dword ptr [ESI + 014ch],EAX
        MOV EAX,dword ptr [ESI + 0120h]
        FLD dword ptr [ESI + 0120h]
        FST dword ptr [ESI + 028h]
        FMUL st(2), st(0)
        MOV dword ptr [ESI + 0150h],EAX
        MOV EAX,dword ptr [ESI + 0124h]
        MOV dword ptr [ESI + 0154h],EAX
        MOV EAX,dword ptr [ESI + 0128h]
        MOV dword ptr [ESI + 0158h],EAX
        MOV EAX,dword ptr [ESI + 012ch]
        MOV dword ptr [ESI + 015ch],EAX
        MOV EAX,dword ptr [ESI + 0130h]
        MOV dword ptr [ESI + 0160h],EAX
        FLD dword ptr [ESI + 0104h]
        FMUL dword ptr [ESI + 0114h]
        FMUL dword ptr [ESI + 0124h]
        FADDP st(7),st(0)
        FMULP st(3), st(0)
        FXCH st(2)
        FMUL st(0), st(3)
        FADDP st(5),st(0)
        FLD dword ptr [ESI + 0114h]
        FMUL st(3), st(0)
        FXCH st(2)
        FMULP st(3), st(0)
        FXCH st(2)
        FSUBP st(4),st(0)
        FLD dword ptr [ESI + 0124h]
        FMUL st(3), st(0)
        FXCH st(3)
        FSUBP st(4),st(0)
        FLD dword ptr [ESI + 0104h]
        FMUL st(2), st(0)
        FXCH st(2)
        FSUBP st(4),st(0)
        FLD dword ptr [replayMathZero]
        FXCH st(4)
        FCOMP st(4)
        FNSTSW AX
        SAHF
        JNC replay_0050b703
        FSTP st(2)
        FLD dword ptr [ESI + 0150h]
        FCHS
        FLD dword ptr [ESI + 0154h]
        FCHS
        FLD dword ptr [ESI + 024h]
        FCHS
        FST dword ptr [ESI + 024h]
        FXCH st(2)
        FST dword ptr [ESI + 028h]
        FXCH st(2)
        FSTP dword ptr [ESI + 0c8h]
        FXCH
        FSTP dword ptr [ESI + 0cch]
        FST dword ptr [ESI + 0d0h]
        MOV EAX,dword ptr [ESI + 0c8h]
        MOV ECX,dword ptr [ESI + 0cch]
        MOV dword ptr [ESI + 014ch],EAX
        MOV EBP,dword ptr [ESI + 0d0h]
        MOV dword ptr [ESI + 0150h],ECX
        MOV dword ptr [ESI + 0154h],EBP
        FXCH st(2)
    replay_0050b703:
        FLD dword ptr [replayMathOne]
        FLD st(2)
        FADD st(0),st(1)
        FLD st(2)
        FSUBR st(0),st(1)
        FSUB st(0),st(5)
        FCOM st(6)
        FNSTSW AX
        SAHF
        JNC replay_0050b724
        FSTP st(0)
        FLD dword ptr [replayMathZero]
        JMP replay_0050b72c
    replay_0050b724:
        FSQRT
        FMUL dword ptr [replayMathHalf]
    replay_0050b72c:
        FST dword ptr [ESI + 0184h]
        FCHS
        FXCH st(2)
        FSUBRP st(4),st(0)
        FXCH
        FSTP dword ptr [ESI + 0188h]
        FLD st(1)
        FADD st(0),st(3)
        FSUB st(0),st(4)
        FCOM st(5)
        FNSTSW AX
        SAHF
        JNC replay_0050b759
        FSTP st(0)
        FLD dword ptr [replayMathZero]
        JMP replay_0050b761
    replay_0050b759:
        FSQRT
        FMUL dword ptr [replayMathHalf]
    replay_0050b761:
        FST dword ptr [ESI + 017ch]
        FCHS
        FXCH st(2)
        FSUB st(3),st(0)
        FXCH st(2)
        FSTP dword ptr [ESI + 0180h]
        FXCH st(2)
        FADD st(0),st(3)
        FCOM st(4)
        FNSTSW AX
        SAHF
        JNC replay_0050b78c
        FSTP st(0)
        FLD dword ptr [replayMathZero]
        JMP replay_0050b794
    replay_0050b78c:
        FSQRT
        FMUL dword ptr [replayMathHalf]
    replay_0050b794:
        FST dword ptr [ESI + 0174h]
        FCHS
        FXCH
        FADDP st(2),st(0)
        FSTP dword ptr [ESI + 0178h]
        FADDP st(1), st(0)
        FCOM
        FNSTSW AX
        SAHF
        JNC replay_0050b7b5
        FSTP st(0)
        JMP replay_0050b7bf
    replay_0050b7b5:
        FSTP st(1)
        FSQRT
        FMUL dword ptr [replayMathHalf]
    replay_0050b7bf:
        FST dword ptr [ESI + 016ch]
        FLD st(0)
        FCHS
        FST dword ptr [ESI + 0170h]
        XOR ECX,ECX
        FLD dword ptr [replayMathMaximum]
        FLD dword ptr [replayMathTwo]
        FLD dword ptr [replayMathMinusTwo]
        FXCH st(2)
        FSTP dword ptr [ESI + 044h]
        FXCH st(3)
        FSTP dword ptr [ESI + 048h]
        FXCH st(2)
        FXCH
    replay_0050b7f5:
        XOR EBP,EBP
        FLD st(1)
        FLD st(1)
        FLD dword ptr [ESI + ECX*04h + 0184h]
        FMUL st(1), st(0)
        FLD st(5)
        FLD dword ptr [ESI + 048h]
        FMUL st(0), st(2)
        FMUL st(4), st(0)
        FMUL st(0), st(7)
        FXCH
        FMUL st(0), st(3)
        FXCH st(3)
        FMUL st(0), st(6)
        FSTP dword ptr [ESI + 058h]
        FXCH st(2)
        FSTP dword ptr [ESI + 054h]
        FXCH
        FSTP dword ptr [ESI + 050h]
        FXCH
        FSTP dword ptr [ESI + 04ch]
        FSTP dword ptr [ESI + 060h]
        FSTP dword ptr [ESI + 05ch]
    replay_0050b836:
        XOR EDI,EDI
        FLD st(0)
        FLD st(1)
        FLD dword ptr [ESI + EBP*04h + 017ch]
        FLD dword ptr [ESI + 060h]
        FLD st(0)
        FMUL st(0), st(2)
        FXCH
        FMUL st(0), st(2)
        FXCH
        FMUL st(0), st(5)
        FXCH
        FMUL st(0), st(5)
        FXCH
        FSUB dword ptr [ESI + 01ch]
        FXCH
        FSUB dword ptr [ESI + 014h]
        FLD dword ptr [ESI + 048h]
        FMUL st(0), st(3)
        FMUL st(5), st(0)
        FXCH st(5)
        FSTP dword ptr [ESI + 068h]
        FXCH st(4)
        FMUL st(0), st(6)
        FLD dword ptr [ESI + 05ch]
        FMUL st(0), st(3)
        FMUL st(4), st(0)
        FXCH st(4)
        FSTP dword ptr [ESI + 064h]
        FXCH st(3)
        FMUL st(0), st(6)
        FSTP dword ptr [ESI + 06ch]
        FXCH st(2)
        FSTP dword ptr [ESI + 070h]
        FXCH st(2)
        FSTP dword ptr [ESI + 074h]
        FSTP dword ptr [ESI + 078h]
        FSTP dword ptr [ESI + 07ch]
        FSTP st(1)
        FSTP st(0)
    replay_0050b8a3:
        FLD dword ptr [ESI + EDI*04h + 0174h]
        INC EDI
        FLD dword ptr [ESI + 048h]
        FMUL st(0), st(1)
        FLD dword ptr [replayMathMinusTwo]
        FMUL st(0), st(1)
        FADD dword ptr [ESI + 078h]
        FMUL st(0), st(0)
        FLD dword ptr [ESI + 060h]
        FLD st(0)
        FMUL st(0), st(4)
        FLD dword ptr [replayMathTwo]
        FMUL st(1), st(0)
        FMUL st(4), st(0)
        FXCH
        FSUB dword ptr [ESI + 024h]
        FXCH st(2)
        FMUL st(0), st(5)
        FXCH st(2)
        FST dword ptr [ESI + 084h]
        FXCH
        FMUL st(2), st(0)
        FLD dword ptr [ESI + 068h]
        FADDP st(2),st(0)
        FXCH
        FMUL st(0), st(0)
        FXCH st(4)
        FADD dword ptr [ESI + 074h]
        FMUL st(0), st(0)
        FXCH st(4)
        FADDP st(3),st(0)
        FXCH st(3)
        FSTP dword ptr [ESI + 088h]
        FLD dword ptr [ESI + 07ch]
        FLD st(0)
        FMUL st(0), st(5)
        FMUL st(0), st(4)
        FSUB dword ptr [ESI + 028h]
        FXCH
        FMUL st(0), st(5)
        FXCH
        FST dword ptr [ESI + 08ch]
        FXCH st(4)
        FMULP st(1), st(0)
        FLD dword ptr [ESI + 050h]
        FADDP st(4),st(0)
        FXCH st(3)
        FMUL st(0), st(0)
        FXCH
        FSUB dword ptr [ESI + 020h]
        FLD dword ptr [ESI + 070h]
        FADD st(0),st(1)
        FMUL st(0), st(0)
        FXCH st(4)
        FSUB dword ptr [ESI + 018h]
        FLD dword ptr [ESI + 04ch]
        FADD st(0),st(1)
        FMUL st(0), st(0)
        FXCH st(4)
        FADD dword ptr [ESI + 088h]
        FADDP st(3),st(0)
        FXCH st(4)
        FADDP st(2),st(0)
        FXCH st(2)
        FADDP st(1), st(0)
        FST dword ptr [ESI + 080h]
        FCOMP dword ptr [ESI + 044h]
        FNSTSW AX
        SAHF
        FLD dword ptr [ESI + 084h]
        FLD dword ptr [ESI + 08ch]
        JNC replay_0050b9a8
        FLD dword ptr [ESI + 080h]
        FSTP dword ptr [ESI + 044h]
        FLD dword ptr [ESI + 060h]
        FSTP dword ptr [ESI + 038h]
        FLD dword ptr [ESI + 07ch]
        FSTP dword ptr [ESI + 034h]
        FXCH st(4)
        FST dword ptr [ESI + 030h]
        FLD dword ptr [ESI + 048h]
        FSTP dword ptr [ESI + 02ch]
        FXCH st(4)
    replay_0050b9a8:
        FLD st(4)
        FMUL dword ptr [ESI + 05ch]
        FLD dword ptr [replayMathMinusTwo]
        FMUL st(0), st(1)
        FADD dword ptr [ESI + 078h]
        FMUL st(0), st(0)
        FXCH st(3)
        FADD dword ptr [ESI + 064h]
        FMUL st(0), st(0)
        FADDP st(3),st(0)
        FMUL dword ptr [replayMathTwo]
        FADD dword ptr [ESI + 074h]
        FMUL st(0), st(0)
        FADDP st(2),st(0)
        FADD dword ptr [ESI + 054h]
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FXCH
        FADD dword ptr [ESI + 06ch]
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FXCH
        FADD dword ptr [ESI + 058h]
        FMUL st(0), st(0)
        FADDP st(1), st(0)
        FCOM dword ptr [ESI + 044h]
        FNSTSW AX
        SAHF
        JNC replay_0050ba1d
        FST dword ptr [ESI + 044h]
        FLD dword ptr [ESI + 060h]
        FSTP dword ptr [ESI + 038h]
        FLD dword ptr [ESI + 07ch]
        FSTP dword ptr [ESI + 034h]
        FXCH
        FST dword ptr [ESI + 030h]
        FLD dword ptr [ESI + 05ch]
        FSTP dword ptr [ESI + 02ch]
        FXCH
    replay_0050ba1d:
        FSTP st(1)
        FSTP st(0)
        CMP EDI,02h
        JL replay_0050b8a3
        FLD dword ptr [replayMathMinusTwo]
        INC EBP
        CMP EBP,02h
        FLD dword ptr [replayMathTwo]
        JL replay_0050b836
        FLD dword ptr [ESI + 05ch]
        INC ECX
        CMP ECX,02h
        JL replay_0050b7f5
        FSTP st(0)
        FSTP st(1)
        FSTP st(0)
        FLD dword ptr [ESI + 038h]
        LEA EBP,[ESI + 098h]
        FSTP dword ptr [ESI + 0a4h]
        FLD dword ptr [ESI + 034h]
        FSTP dword ptr [ESI + 0a8h]
        FLD dword ptr [ESI + 030h]
        FSTP dword ptr [ESI + 0ach]
        FLD dword ptr [ESI + 02ch]
        FSTP dword ptr [ESI + 0b0h]
        POP EBP
        POP ESI
        POP EDI
        RET
    }
}

} // namespace
// END replay x87 source transcription
NativeReplaySegment* __fastcall VehicleSelectedSegment(NativeScoreVehicle* vehicle) {
    if (!vehicle->segments || vehicle->segmentCount <= 0 ||
        vehicle->replayParameter >= static_cast<std::uint32_t>(vehicle->segmentCount)) return nullptr;
    return &vehicle->segments[vehicle->replayParameter];
}
__declspec(naked) float __fastcall VehicleTransferValue(NativeScoreVehicle*, void*, std::int32_t) {
    __asm { JMP replayTransferValue }
}
__declspec(naked) void __fastcall VehicleBodyTransform(NativeReplaySegment*, void*,
    NativeScoreTransform*, const NativeReplayBody*) {
    __asm { JMP replayBodyTransform }
}
__declspec(naked) void __fastcall VehicleWeightedState(NativeScoreVehicle*, void*,
    NativeScoreVector*, NativeScoreVector*, float*, NativeScoreVector*) {
    __asm { JMP replayWeightedState }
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
    __asm {
        mov ecx, vehicle
        push dword ptr [ecx + 04ach]
        call replayTransferValue
        mov ecx, vehicle
        fld dword ptr [ecx + 0528h]
        fmulp st(1), st(0)
        mov ecx, sample
        fstp dword ptr [ecx + 01ch]
    }
}

// 0050bb11..0050bb70. The delta remains live in ST0 when updating the sum;
// storing it before that addition would introduce an extra float32 rounding.
__declspec(naked) void __fastcall captureScoreDelta(
    NativeReplayHistory*, float* /* delta, average */, float, float) {
    __asm {
        push ebx
        fld dword ptr [esp + 0ch] // previous score
        fsubr dword ptr [esp + 8] // current score
        mov eax, dword ptr [ecx]
        mov ebx, dword ptr [ecx + 8]
        fst dword ptr [edx]
        fld dword ptr [ecx + 0ch]
        fsub dword ptr [eax + ebx * 4]
        fadd st(0), st(1)
        fstp dword ptr [ecx + 0ch]
        fstp dword ptr [eax + ebx * 4]
        inc ebx
        cmp ebx, dword ptr [ecx + 4]
        jl csd_keep
        xor ebx, ebx
    csd_keep:
        mov dword ptr [ecx + 8], ebx
        fild dword ptr [ecx + 4]
        fdivr dword ptr [ecx + 0ch]
        fstp dword ptr [edx + 4]
        pop ebx
        ret 8
    }
}

} // namespace

void ScoreReplayServices::BeginRecording(NativeReplayStorage& storage) {
    InitializeRecordingWriters(storage);
    std::int32_t eligibleVehicles = 0;
    for (std::int32_t index = 0; index < state_.vehicles.count; ++index) {
        if (replayEligible(state_.vehicles.entries[index])) {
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
        if (!replayEligible(vehicle)) continue;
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
        if (!replayEligible(vehicle)) continue;
        replayInitializePose(&storage, nullptr, vehicle, pose);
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
    if (storage->frameCount) {
        float time;
        const float previous = state_.recordingTime;
        __asm {
            fld previous
            fadd dt
            fstp time
        }
        state_.recordingTime = time;
    }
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

    ReplayCaptureWorkspace workspace;
    workspace.selectedW = workspace.selectedZ =
        workspace.selectedY = workspace.selectedX = 0.0f;
    for (std::int32_t index = 0; index < state_.storage->vehicleSampleCount; ++index) {
        const auto& key = state_.storage->keys.entries[index];
        auto* vehicle = key.vehicle;
        auto* segment = vehicle->segments + key.parameter;
        if (segment->wheelIndex != -1) {
            vehicle->methods->command(vehicle, 0x10000001u);
            // MOV copies the raw word after reloading the selected wheel.
            std::memcpy(&workspace.sample.replayValue,
                &vehicle->wheels[segment->wheelIndex].replayValueCC, 4);
        } else if (key.parameter == vehicle->replayParameter &&
            (vehicle->methods->command(vehicle, 0x10000001u) & 0xffu)) {
            captureTransferValue(vehicle, &workspace.sample);
        }
        copyPosition(workspace.sample.velocity, vehicle->velocity);
        workspace.sample.flags = (vehicle->flags250 & 1u) ? 0u : 1u;
        if (vehicle->flags250 & 0x10000u) workspace.sample.flags |= 2u;
        replayBodyTransform(segment, nullptr, &workspace.transform, vehicle->bodies);
        replayCaptureMath(&workspace, segment);
        auto* writer = state_.storage->vehicleWriter;
        writer->methods->write(writer, &workspace.sample, 0x30);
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
            float* values = storage->playerValues54.entries;
            __asm {
                mov eax, values
                mov ecx, index
                fld current
                fstp dword ptr [eax + ecx * 4]
            }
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
