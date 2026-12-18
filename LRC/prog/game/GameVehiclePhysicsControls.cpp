#include "GameVehiclePhysicsControls.h"
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"
#include "GameVehicleFactory.h"
#include "integration/GameFoundationBridge.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc::game;
#include "GameVehiclePhysicalControlConstants.inc"
GameVehiclePhysicsControls* activePhysicalControls;

std::int32_t __fastcall physicalInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t index,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        index, added, stride, source, growth);
}
void* __cdecl physicalCopyBytes(void* destination, const void* source, std::uint32_t count) {
    return std::memmove(destination, source, count);
}
void __fastcall physicalDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
void __cdecl physicalDiagnosticFatal(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, format,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
std::uint8_t __fastcall physicalRecordingEnabled() {
    return ScoreReplayServices::Required().RecordingEnabled(); //0050c9a0
}
std::int32_t __fastcall physicalVehicleIndex(NativeScoreVehicle* vehicle) {
    return ScoreReplayServices::Required().VehicleIndex(vehicle); //0050c9c8
}
void __fastcall physicalEmit(std::uint32_t code, const void* bytes, std::int32_t count) {
    ScoreReplayServices::Required().Emit(code, bytes, count); //0050c9f4,RET04
}

__declspec(naked) ScoreNativeTable<NativeScoreVehicle*>* __fastcall physicalSpatialLeaf(
    NativePhysicalSpatialBranch*, void*, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t) {
    __asm {
#include "GameVehiclePhysicalControl0047418c.inc"
    }
}
__declspec(naked) void __fastcall physicalRemoveFromSpatialTree(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalControl00473d80.inc"
    }
}
__declspec(naked) void __fastcall physicalWakeInRadius(const NativeScoreVector*, void*, float) {
    __asm {
#include "GameVehiclePhysicalControl00487618.inc"
    }
}
__declspec(naked) void __fastcall physicalActivate(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalControl00487390.inc"
    }
}
__declspec(naked) void __fastcall physicalResetValue(NativeScoreVehicle*, void*, float) {
    __asm {
#include "GameVehiclePhysicalControl00492c24.inc"
    }
}
__declspec(naked) void __fastcall physicalTurn(NativeScoreVehicle*, void*, float) {
    __asm {
#include "GameVehiclePhysicalControl00492c8c.inc"
    }
}
__declspec(naked) void __fastcall physicalFlag300(NativeScoreVehicle*, void*, float,
    std::uint8_t) {
    __asm {
#include "GameVehiclePhysicalControl00492d58.inc"
    }
}
__declspec(naked) void __fastcall physicalResetRates(NativeScoreVehicle*, void*, float) {
    __asm {
#include "GameVehiclePhysicalControl004a2074.inc"
    }
}
__declspec(naked) void __fastcall physicalResetRate(NativeScoreVehicle*, void*, std::int32_t,
    float) {
    __asm {
#include "GameVehiclePhysicalControl004a20d4.inc"
    }
}
__declspec(naked) NativeScoreBoundingBox* __fastcall physicalSegmentBounds(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalControl004720b8.inc"
    }
}
__declspec(naked) void __fastcall physicalRefreshWheelState(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalControl0049feb0.inc"
    }
}
__declspec(naked) float __fastcall physicalSpeed(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalControl00487be0.inc"
    }
}
}

namespace lrc::game {
GameVehiclePhysicsControls::~GameVehiclePhysicsControls() { Deactivate(); }
void GameVehiclePhysicsControls::Activate() {
    if (activePhysicalControls && activePhysicalControls != this)
        throw std::logic_error("The native physical spatial state is already active");
    physicalControlGlobal00931228 = &state.cells.capacity;
    physicalControlGlobal0093122c = &state.cells.count;
    physicalControlGlobal00931230 = &state.cells.entries;
    physicalControlGlobal00931234 = &state.cells.allocator;
    physicalControlGlobal00931238 = &state.depth;
    physicalControlGlobal0093123c = &state.span;
    physicalControlGlobal00931240 = &state.activeVehicles.capacity;
    physicalControlGlobal00931244 = &state.activeVehicles.count;
    physicalControlGlobal00931248 = &state.activeVehicles.entries;
    physicalControlGlobal0093124c = &state.activeVehicles.allocator;
    physicalControlGlobal0092a74c = &state.cellSize;
    physicalControlGlobal0092a764 = &state.timestep;
    physicalControlGlobal0092a768 = &state.physicalMode;
    physicalControlGlobal00931300 = &state.timestepSquared;
    activePhysicalControls = this;
}
void GameVehiclePhysicsControls::Deactivate() noexcept {
    if (activePhysicalControls == this) activePhysicalControls = nullptr;
}
GameVehiclePhysicsControls& GameVehiclePhysicsControls::Required() {
    if (!activePhysicalControls)
        throw std::logic_error("The native physical spatial state is not bound");
    return *activePhysicalControls;
}
void __fastcall SetPhysicalVehicleResetValue(NativeScoreVehicle* self, void*, float value) {
    GameVehiclePhysicsControls::Required();
    physicalResetValue(self, nullptr, value);
}
void __fastcall SetPhysicalVehicleTurn(NativeScoreVehicle* self, void*, float value) {
    GameVehiclePhysicsControls::Required();
    physicalTurn(self, nullptr, value);
}
void __fastcall SetPhysicalVehicleFlag300(NativeScoreVehicle* self, void*, float unusedValue,
    std::uint8_t enabled) {
    GameVehiclePhysicsControls::Required();
    physicalFlag300(self, nullptr, unusedValue, enabled);
}
void __fastcall SetPhysicalVehicleResetRates(NativeScoreVehicle* self, void*, float value) {
    physicalResetRates(self, nullptr, value);
}
void __fastcall SetPhysicalVehicleResetRate(NativeScoreVehicle* self, void*, std::int32_t index,
    float value) {
    physicalResetRate(self, nullptr, index, value);
}
void __fastcall QueuePhysicalVehicleUpdate(NativeScoreVehicle* self) {
    auto& queue = GameVehiclePhysicsControls::Required().state.queuedVehicles;
    for (int i = 0; i < queue.count; ++i) {
        if (queue.entries[i] == self) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/car\\physobj.cpp", 0xbae);
            diagnostics.FatalWithShutdown("duplicate object dispose");
        }
    }
    queue.append(self);
}
void __fastcall ActivatePhysicalVehicle(NativeScoreVehicle* self) {
    GameVehiclePhysicsControls::Required();
    physicalActivate(self);
}
void __fastcall RemovePhysicalVehicleFromSpatialTree(NativeScoreVehicle* self) {
    GameVehiclePhysicsControls::Required();
    physicalRemoveFromSpatialTree(self);
}
__declspec(naked) ScoreNativeTable<NativeScoreVehicle*>* __fastcall FindPhysicalSpatialLeaf(
    NativePhysicalSpatialBranch*,void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t) {
    __asm JMP physicalSpatialLeaf
}
void __fastcall WakePhysicalVehiclesInRadius(const NativeScoreVector* position, void*, float radius) {
    GameVehiclePhysicsControls::Required();
    physicalWakeInRadius(position, nullptr, radius);
}
NativeScoreBoundingBox* __fastcall PhysicalVehicleSegmentBounds(NativeScoreVehicle* self) {
    return physicalSegmentBounds(self);
}
void __fastcall RefreshPhysicalVehicleWheelState(NativeScoreVehicle* self) {
    GameVehiclePhysicsControls::Required();
    physicalRefreshWheelState(self);
}
float __fastcall PhysicalVehicleTorque(NativeScoreVehicle* self, void*, float rpm) {
    const auto& engine = *reinterpret_cast<const NativePhysicalVehicleStorage*>(self);
    const auto& c = engine.engineTorqueCoefficients;
    const double scale = 1.0 + engine.torqueBoost;
    if (rpm <= 0) return 0;
    if (rpm <= engine.engineMinimumRpm) return float((double(c[2]) * rpm + c[3]) * scale);
    if (rpm <= engine.engineMaximumRpm) return float((double(c[0]) * rpm + c[1]) * scale);
    if (rpm >= engine.engineRpmLimit) return 0;
    return float(((double(c[4]) * rpm + c[5]) * rpm + c[6]) * scale);
}
__declspec(naked) float __fastcall PhysicalVehicleSpeed(NativeScoreVehicle*) {
    __asm JMP physicalSpeed
}
void __fastcall SetPhysicalVehicleTransform(NativeScoreVehicle* self, void*,
    const NativeScoreTransform* transform, const NativeScoreVector* velocity) {
    SetPhysicalVehicleTransformAndVelocity(self, transform, velocity);
}
void BindPhysicalVehicleControlMethods(NativeScoreVehicleMethods& methods) {
    methods.activate = reinterpret_cast<decltype(NativeScoreVehicleMethods::activate)>(&physicalActivate);
    methods.speed = reinterpret_cast<decltype(NativeScoreVehicleMethods::speed)>(&physicalSpeed);
    methods.segmentBounds = reinterpret_cast<decltype(NativeScoreVehicleMethods::segmentBounds)>(&physicalSegmentBounds);
    methods.refreshWheelState = reinterpret_cast<decltype(NativeScoreVehicleMethods::refreshWheelState)>(&physicalRefreshWheelState);
}
}
