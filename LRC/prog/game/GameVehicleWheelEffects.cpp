#include "GameVehicleWheelEffects.h"
#include "GameVehicleNativeException.h"
#include <cstdlib>
#include <cstring>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace {
using namespace lrc::game;
#include "GameVehicleWheelEffectConstants.inc"
GameVehicleWheelEffects* activeWheelEffects;
extern const NativeWheelEffectMethods wheelEffectMethods;
extern const NativeWheelEffectMethods wheelEffectBaseMethods;

std::int32_t __fastcall wheelInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t index,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        index, added, stride, source, growth);
}
void __fastcall wheelReleaseMemory(void* pointer) { lrc_score_host::releaseAnyMemory(pointer); }
void* __cdecl wheelCopyBytes(void* output, const void* input, std::uint32_t count) {
    return std::memmove(output, input, count);
}
void __cdecl wheelEmptyTeardown() {} //00453994,plainRET
std::int32_t __cdecl wheelRegisterTeardown(void (__cdecl* callback)()) {
    return std::atexit(callback); //007be280
}
void __fastcall wheelUnwindBase(NativeWheelEffect* self) {
    self->methods = &wheelEffectBaseMethods; //004ca6c0 restores only the native base vtable.
}
#include "GameVehicleWheelEffectUnwindActions.inc"
}

#include "GameVehicleWheelEffectUnwindInfo.inc"

namespace {

__declspec(naked) void __fastcall wheelReturnStorage(NativeWheelEffectStorage*) {
    __asm {
#include "GameVehicleWheelEffect004ca6c8.inc"
    }
}
__declspec(naked) std::uint32_t __cdecl wheelRecycleStorage() {
    __asm {
#include "GameVehicleWheelEffect004cb678.inc"
    }
}
__declspec(naked) NativeWheelEffectStorage* __cdecl wheelAcquireStorage() {
    __asm {
#include "GameVehicleWheelEffect004cb834.inc"
    }
}
__declspec(naked) void __fastcall emitWheelEffect(NativeWheelEffect*, void*,
    const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*,
    std::uint32_t, const NativeScoreVector*, float, std::int32_t) {
    __asm {
#include "GameVehicleWheelEffect004ca81c.inc"
    }
}
__declspec(naked) void __fastcall flushWheelEffect(NativeWheelEffect*, void*) {
    __asm {
#include "GameVehicleWheelEffect004cbaf0.inc"
    }
}
__declspec(naked) void __fastcall destroyWheelEffect(NativeWheelEffect*, void*, std::uint32_t) {
    __asm {
#include "GameVehicleWheelEffect004c9e50.inc"
    }
}
void __fastcall destroyWheelEffectBase(NativeWheelEffect* self, void*, std::uint32_t flags) {
    self->methods = &wheelEffectBaseMethods; //004cc2b8
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
const NativeWheelEffectMethods wheelEffectBaseMethods{
    reinterpret_cast<decltype(NativeWheelEffectMethods::emit)>(&_purecall),
    reinterpret_cast<decltype(NativeWheelEffectMethods::flush)>(&_purecall),
    reinterpret_cast<decltype(NativeWheelEffectMethods::destroy)>(&destroyWheelEffectBase),
};
const NativeWheelEffectMethods wheelEffectMethods{
    reinterpret_cast<decltype(NativeWheelEffectMethods::emit)>(&emitWheelEffect),
    reinterpret_cast<decltype(NativeWheelEffectMethods::flush)>(&flushWheelEffect),
    reinterpret_cast<decltype(NativeWheelEffectMethods::destroy)>(&destroyWheelEffect),
};
__declspec(naked) NativeWheelEffect* __cdecl createWheelEffect() {
    __asm {
#include "GameVehicleWheelEffect004cc364.inc"
    }
}
__declspec(naked) void __fastcall releaseWheelEffect(NativeWheelEffect*) {
    __asm {
#include "GameVehicleWheelEffect004cc470.inc"
    }
}
__declspec(naked) void __fastcall initializeWheel(NativeScoreWheel*, void*, NativeScoreVehicle*) {
    __asm {
#include "GameVehicleWheelEffect004ad224.inc"
    }
}
__declspec(naked) void __cdecl resetWheelEffects() {
    __asm {
#include "GameVehicleWheelEffect004cc6fc.inc"
    }
}
__declspec(naked) void __stdcall updateWheelEffects(float) {
    __asm {
#include "GameVehicleWheelEffect004cc8b8.inc"
    }
}
void bindState(NativeWheelEffectState& s) {
    wheelGlobal00931a20 = &s.field00931a20;
    wheelGlobal00931a24 = &s.field00931a24;
    wheelGlobal00931a28 = &s.vertexCount;
    wheelGlobal00931a2c = &s.field00931a2c;
    wheelGlobal00931a30 = &s.freeStorage.capacity;
    wheelGlobal00931a34 = &s.freeStorage.count;
    wheelGlobal00931a38 = &s.freeStorage.entries;
    wheelGlobal00931a3c = &s.freeStorage.allocator;
    wheelGlobal00931a40 = &s.pressureMinimum;
    wheelGlobal00931a44 = &s.pressureMaximum;
    wheelGlobal00931a48 = &s.allStorage.capacity;
    wheelGlobal00931a4c = &s.allStorage.count;
    wheelGlobal00931a50 = &s.allStorage.entries;
    wheelGlobal00931a54 = &s.allStorage.allocator;
    wheelGlobal00931a58 = &s.effects.capacity;
    wheelGlobal00931a5c = &s.effects.count;
    wheelGlobal00931a60 = &s.effects.entries;
    wheelGlobal00931a64 = &s.effects.allocator;
    wheelGlobal0092a7b8 = &s.vertexLimit;
    wheelGlobal0092a7bc = &s.verticalOffset;
    wheelGlobal0092a7c0 = &s.halfWidth;
    wheelGlobal0092a7c4 = &s.textureScale;
    wheelGlobal0092a7c8 = &s.storageLimit;
    wheelGlobal0092a7cc = &s.finalizeTime;
    wheelGlobal009b6a30 = &lrc_score_host::scoreAllocator;
    wheelGlobal009b8b8c = &s.colorInitialized;
    wheelGlobal009b8b90 = &s.colorMinimum;
    wheelGlobal009b8b94 = &s.colorMaximum;
}
}

namespace lrc::game {
GameVehicleWheelEffects::GameVehicleWheelEffects(NativeWheelEffectState native) noexcept
    : state(native) {}
GameVehicleWheelEffects::~GameVehicleWheelEffects() { Deactivate(); }
void GameVehicleWheelEffects::Activate() {
    if (activeWheelEffects && activeWheelEffects != this)
        throw std::logic_error("The native wheel-effect owner is already active");
    bindState(state);
    activeWheelEffects = this;
}
void GameVehicleWheelEffects::Deactivate() noexcept {
    if (activeWheelEffects == this) activeWheelEffects = nullptr;
}
GameVehicleWheelEffects& GameVehicleWheelEffects::Required() {
    if (!activeWheelEffects) throw std::logic_error("The native wheel-effect owner is not bound");
    return *activeWheelEffects;
}
NativeWheelEffect* CreatePhysicalWheelEffect() {
    GameVehicleWheelEffects::Required();
    return createWheelEffect();
}
void __fastcall ReleasePhysicalWheelEffect(NativeWheelEffect* effect) {
    GameVehicleWheelEffects::Required();
    releaseWheelEffect(effect);
}
void __fastcall InitializePhysicalWheel(NativeScoreWheel* wheel, void*, NativeScoreVehicle* vehicle) {
    GameVehicleWheelEffects::Required();
    initializeWheel(wheel, nullptr, vehicle);
}
void DestroyPhysicalWheelEffectStorage(NativeWheelEffectStorage* storage, std::uint32_t flags) {
    if (storage->indices.entries)
        storage->indices.allocator->methods->release(storage->indices.allocator, storage->indices.entries);
    if (storage->vertices.entries)
        storage->vertices.allocator->methods->release(storage->vertices.allocator, storage->vertices.entries);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(storage);
}
void ResetPhysicalWheelEffects() {
    GameVehicleWheelEffects::Required();
    resetWheelEffects();
}
void UpdatePhysicalWheelEffects(float deltaTime) {
    GameVehicleWheelEffects::Required();
    updateWheelEffects(deltaTime);
}
}
#include "GameVehicleWheelEffects.lifted_thunks.inc"
