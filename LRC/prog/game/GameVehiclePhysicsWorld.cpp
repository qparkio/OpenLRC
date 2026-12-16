#include "GameVehiclePhysicsWorld.h"
#include "GameRendererRoutines.h"
#include "ScoreReplayServices.h"
#include "integration/GameFoundationBridge.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc::game;
#include "GameVehiclePhysicalWorldConstants.inc"
GameVehiclePhysicsWorld* activeWorld;

void __fastcall worldPlaceVehicle(NativeScoreVehicle*, void*, const NativeScoreVector*);
void __fastcall worldFlag800(NativeScoreVehicle*);
void __fastcall worldInsertSpatial(NativeScoreVehicle*);
std::uint8_t __fastcall worldOverlap(NativeScoreVehicle*, NativeScoreVehicle*);
ScoreNativeTable<NativeScoreVehicle*>* __fastcall worldSpatialLeaf(
    NativePhysicalSpatialBranch*, void*, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, NativeScoreAllocator*);
std::uint32_t __cdecl worldMapFpStatus(std::uint32_t);
std::uint32_t __cdecl worldDecodeFpControl(); //native input is live EBX
std::uint32_t __cdecl worldEncodeFpControl(); //native input is live EBX
std::uint32_t __cdecl worldControl87(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl worldControlFp(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl worldFpStatus();
std::uint32_t __cdecl worldFpClear();

std::int32_t __fastcall worldInsertArray(void** data, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* memory, std::int32_t position,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(data, capacity, count, memory, position,
        added, stride, source, growth);
}
void* __cdecl worldCopyBytes(void* destination, const void* source, std::uint32_t count) {
    return std::memmove(destination, source, count);
}
void __fastcall worldDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
void __cdecl worldDiagnosticFatal(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, format,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
NativeScoreAllocator* __fastcall worldScoreAllocator() {
    return GameFoundationBridge::Required().RequiredScoreAllocator(); //007a7e44
}
NativeScoreVector* __fastcall worldVehiclePosition(NativeScoreVehicle* vehicle, void*,
    NativeScoreVector* output) {
    return ModifierVehiclePosition(vehicle, output); //0048297c,RET04
}
std::uint8_t __fastcall worldPlaybackEnabled() {
    return ScoreReplayServices::Required().PlaybackEnabled(); //0050c980
}

__declspec(naked) void __stdcall worldStep(float) {
    __asm {
#include "GameVehiclePhysicalWorld00474448.inc"
    }
}
__declspec(naked) void __fastcall worldRecompute(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalWorld0048796c.inc"
    }
}
__declspec(naked) void __fastcall worldPlaceVehicle(NativeScoreVehicle*, void*,
    const NativeScoreVector*) {
    __asm {
#include "GameVehiclePhysicalWorld00472388.inc"
    }
}
__declspec(naked) void __fastcall worldFlag800(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalWorld0047281c.inc"
    }
}
__declspec(naked) void __fastcall worldInsertSpatial(NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalWorld00472968.inc"
    }
}
__declspec(naked) std::uint8_t __fastcall worldOverlap(NativeScoreVehicle*, NativeScoreVehicle*) {
    __asm {
#include "GameVehiclePhysicalWorld0047586c.inc"
    }
}
__declspec(naked) ScoreNativeTable<NativeScoreVehicle*>* __fastcall worldSpatialLeaf(
    NativePhysicalSpatialBranch*, void*, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, NativeScoreAllocator*) {
    __asm {
#include "GameVehiclePhysicalWorld00473bec.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldMapFpStatus(std::uint32_t) {
    __asm {
#include "GameVehiclePhysicalWorld007be821.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldDecodeFpControl() {
    __asm {
#include "GameVehiclePhysicalWorld007be701.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldEncodeFpControl() {
    __asm {
#include "GameVehiclePhysicalWorld007be793.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldControl87(std::uint32_t, std::uint32_t) {
    __asm {
#include "GameVehiclePhysicalWorld007be87b.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldControlFp(std::uint32_t, std::uint32_t) {
    __asm {
#include "GameVehiclePhysicalWorld007be8ad.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldFpStatus() {
    __asm {
#include "GameVehiclePhysicalWorld007be85a.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl worldFpClear() {
    __asm {
#include "GameVehiclePhysicalWorld007be86a.inc"
    }
}
}

namespace lrc::game {
GameVehiclePhysicsWorld::GameVehiclePhysicsWorld(NativePhysicalWorldState native,
    NativePhysicalSpatialState& spatialState, NativePhysicalClasses& restClasses,
    NativeScoreVector& camera) noexcept
    : state(native), spatial(spatialState), classes(restClasses), cameraPosition(camera) {}
GameVehiclePhysicsWorld::~GameVehiclePhysicsWorld() { Deactivate(); }
void GameVehiclePhysicsWorld::Activate() {
    if (activeWorld && activeWorld != this)
        throw std::logic_error("The native physical world is already active");
    worldReference0092a74c = &spatial.cellSize;
    worldReference0092a750 = &state.previousDeltaTime;
    worldReference0092a75c = &state.distanceCoefficient;
    worldReference0092a764 = &spatial.timestep;
    worldReference0092a768 = &spatial.physicalMode;
    worldReference0092a76c = &state.substepCount;
    worldReference0092a770 = &state.stepInterval;
    worldReference00931220 = &state.stepCounter;
    worldReference00931224 = &state.spatialAllocator;
    worldReference00931228 = &spatial.cells.capacity;
    worldReference0093122c = &spatial.cells.count;
    worldReference00931230 = &spatial.cells.entries;
    worldReference00931234 = &spatial.cells.allocator;
    worldReference00931238 = &spatial.depth;
    worldReference0093123c = &spatial.span;
    worldReference00931240 = &spatial.activeVehicles.capacity;
    worldReference00931244 = &spatial.activeVehicles.count;
    worldReference00931248 = &spatial.activeVehicles.entries;
    worldReference0093124c = &spatial.activeVehicles.allocator;
    worldReference00931250 = &state.stepVehicles.capacity;
    worldReference00931254 = &state.stepVehicles.count;
    worldReference00931258 = &state.stepVehicles.entries;
    worldReference0093125c = &state.stepVehicles.allocator;
    worldReference00931264 = &state.vehicles931260.count;
    worldReference00931268 = &state.vehicles931260.entries;
    worldReference00931270 = &state.spatialBounds.minimum[0];
    worldReference00931274 = &state.spatialBounds.minimum[1];
    worldReference00931278 = &state.spatialBounds.minimum[2];
    worldReference0093127c = &state.spatialBounds.maximum[0];
    worldReference00931280 = &state.spatialBounds.maximum[1];
    worldReference00931284 = &state.spatialBounds.maximum[2];
    worldReference00931288 = &state.spatialUpdates;
    worldReference0093128c = &state.boundsPending;
    worldReference00931294 = &state.vehicles931290.count;
    worldReference00931298 = &state.vehicles931290.entries;
    worldReference009312a4 = &spatial.queuedVehicles.count;
    worldReference009312a8 = &spatial.queuedVehicles.entries;
    worldReference009312b0 = &state.currentVehicleIndex;
    worldReference009312b4 = &state.stepCounters[0];
    worldReference009312b8 = &state.stepCounters[1];
    worldReference009312bc = &state.stepCounters[2];
    worldReference009312c8 = &classes.entries;
    worldReference009312fc = &state.flag9312fc;
    worldReference00931300 = &spatial.timestepSquared;
    worldReference00931308 = &state.stepSuppressed;
    worldReference00931310 = &state.vehicles93130c.count;
    worldReference00931314 = &state.vehicles93130c.entries;
    worldReference009799c0 = &cameraPosition.x;
    worldReference009799c4 = &cameraPosition.y;
    worldReference009799c8 = &cameraPosition.z;
    activeWorld = this;
}
void GameVehiclePhysicsWorld::Deactivate() noexcept {
    if (activeWorld == this) activeWorld = nullptr;
}
GameVehiclePhysicsWorld& GameVehiclePhysicsWorld::Required() {
    if (!activeWorld) throw std::logic_error("The native physical world is not bound");
    return *activeWorld;
}
void __stdcall StepPhysicalWorld(float deltaTime) {
    GameVehiclePhysicsWorld::Required();
    try {
        worldStep(deltaTime);
    }
    catch (...) {
        //FuncInfo009c7a40 has no unwind actions. Its catch-all474585 calls
        //_CxxThrowException(nullptr,nullptr); no cleanup or FP repair precedes it.
        throw;
    }
}
void __fastcall StepPhysicalVehicle(NativeScoreVehicle*, void*, float deltaTime) {
    StepPhysicalWorld(deltaTime);
}
void __fastcall RecomputePhysicalVehicle(NativeScoreVehicle* value) {
    GameVehiclePhysicsWorld::Required();
    worldRecompute(value);
}
void __fastcall InsertPhysicalVehicleInSpatialTree(NativeScoreVehicle* value) {
    GameVehiclePhysicsWorld::Required();
    worldInsertSpatial(value);
}
void __fastcall SetPhysicalVehicleFlag800(NativeScoreVehicle* value) {
    GameVehiclePhysicsWorld::Required();
    worldFlag800(value);
}
void __fastcall PlacePhysicalVehicle(NativeScoreVehicle* value, void*, const NativeScoreVector* position) {
    GameVehiclePhysicsWorld::Required();
    worldPlaceVehicle(value, nullptr, position);
}
std::uint8_t __fastcall PhysicalVehiclesOverlap(NativeScoreVehicle* first, NativeScoreVehicle* second) {
    GameVehiclePhysicsWorld::Required();
    return worldOverlap(first, second);
}
}
