#include "GameVehicleEngineSounds.h"
#include "GameVehicleNativeException.h"
#include "integration/GameFoundationBridge.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdarg>
#include <cstring>
#include <stdexcept>
#include <string>

namespace {
using namespace lrc::game;
#include "GameVehicleEngineSoundConstants.inc"
GameVehicleEngineSounds* activeEngineSounds;
extern const NativeVehicleEngineSoundMethods engineSoundMethods;
decltype(GameVehicleEngineSoundImports::isPlaying) engineSoundIsPlaying;
decltype(GameVehicleEngineSoundImports::getParameter) engineSoundGetParameter;
decltype(GameVehicleEngineSoundImports::start) engineSoundStart;
decltype(GameVehicleEngineSoundImports::getRange) engineSoundGetRange;
decltype(GameVehicleEngineSoundImports::setValue) engineSoundSetValue;
decltype(GameVehicleEngineSoundImports::set3DAttributes) engineSoundSet3DAttributes;
decltype(GameVehicleEngineSoundImports::stop) engineSoundStop;

template<class Function> Function engineSoundSymbol(void* module, const char* name) {
    auto* address = GetProcAddress(static_cast<HMODULE>(module), name);
    if (!address) throw std::runtime_error(std::string("Missing shipped FMOD event export: ") + name);
    return reinterpret_cast<Function>(address);
}
NativeScoreAllocator* __fastcall engineSoundScoreAllocator() {
    return lrc_score_host::requiredScoreAllocator(); //007a7e44
}
NativeScoreAllocator* __fastcall engineSoundStringAllocator() {
    return lrc_score_host::requiredStringAllocator(); //007a7e50
}
void __fastcall engineSoundReleaseMemory(void* memory) { lrc_score_host::releaseAnyMemory(memory); }
void* __cdecl engineSoundCopyBytes(void* destination, const void* source, std::uint32_t count) {
    return std::memmove(destination, source, count);
}
void __fastcall engineSoundDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
void __cdecl engineSoundDiagnosticFatal(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, format,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
const char* __fastcall engineSoundError(std::int32_t error) noexcept {
    return static_cast<std::uint32_t>(error) <= 0x43u
        ? engineSoundErrorStrings[error] : engineSoundUnknownError; //0045daec
}
void __fastcall engineSoundUnwindRawTable(const NativeScoreString* table) {
    if (table->characters) table->allocator->methods->release(table->allocator, table->characters);
    //00402470/0044301c release+08 via captured+0c without clearing the four words.
}
void __fastcall engineSoundUnwindOwnedPointer(void** owner) {
    if (*owner) lrc_score_host::releaseAnyMemory(*owner);
    *owner = nullptr; //0044f1f4 clears after the release callback returns.
}
void __cdecl engineSoundUnwindDelete(void* memory) {
    lrc_score_host::releaseAnyMemory(memory); //00401000 forwards its stack argument in ECX.
}
#include "GameVehicleEngineSoundUnwindActions.inc"
}

#include "GameVehicleEngineSoundUnwindInfo.inc"

namespace {
__declspec(naked) void __fastcall engineSoundDestroy(NativeVehicleEngineSound*, void*, std::uint32_t) {
    __asm {
#include "GameVehicleEngineSound0045d094.inc"
    }
}
__declspec(naked) void __fastcall engineSoundPlay(NativeVehicleEngineSound*, void*, float,
    const NativeScoreVector*, const NativeScoreVector*, std::uint32_t) {
    __asm {
#include "GameVehicleEngineSound0045d138.inc"
    }
}
__declspec(naked) void __fastcall engineSoundRelease(NativeVehicleEngineSound*, void*) {
    __asm {
#include "GameVehicleEngineSound0045d394.inc"
    }
}
const NativeVehicleEngineSoundMethods engineSoundMethods{
    reinterpret_cast<decltype(NativeVehicleEngineSoundMethods::play)>(&engineSoundPlay),
    reinterpret_cast<decltype(NativeVehicleEngineSoundMethods::release)>(&engineSoundRelease),
};
__declspec(naked) NativeVehicleEngineSound* __fastcall engineSoundCreate(
    const char*, std::uint8_t, const char*) {
    __asm {
#include "GameVehicleEngineSound0045d3b0.inc"
    }
}
__declspec(naked) NativeVehicleEngineSound* __fastcall engineSoundCreateExhaust(
    const char*, std::uint8_t) {
    __asm {
#include "GameVehicleEngineSound0045d740.inc"
    }
}
}

namespace lrc::game {
GameVehicleEngineSoundImports GameVehicleEngineSoundImports::FromLoadedModule(void* module) {
    if (!module) throw std::invalid_argument("The loaded shipped FMOD event module is required");
    GameVehicleEngineSoundImports result{};
    result.isPlaying = engineSoundSymbol<decltype(result.isPlaying)>(module,
        "?isPlaying@Event@FMOD@@QAG?AW4FMOD_RESULT@@PA_N@Z");
    result.getParameter = engineSoundSymbol<decltype(result.getParameter)>(module,
        "?getParameter@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBDPAPAVEventParameter@2@@Z");
    result.start = engineSoundSymbol<decltype(result.start)>(module,
        "?start@Event@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    result.getRange = engineSoundSymbol<decltype(result.getRange)>(module,
        "?getRange@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@PAM0@Z");
    result.setValue = engineSoundSymbol<decltype(result.setValue)>(module,
        "?setValue@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@M@Z");
    result.set3DAttributes = engineSoundSymbol<decltype(result.set3DAttributes)>(module,
        "?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@0@Z");
    result.stop = engineSoundSymbol<decltype(result.stop)>(module,
        "?stop@Event@FMOD@@QAG?AW4FMOD_RESULT@@XZ");
    return result;
}
GameVehicleEngineSounds::~GameVehicleEngineSounds() { Deactivate(); }
void GameVehicleEngineSounds::Activate() {
    if (activeEngineSounds && activeEngineSounds != this)
        throw std::logic_error("The native vehicle engine sound owner is already active");
    engineSoundGlobal00930b60 = &state.events;
    engineSoundGlobal009b6a34 = &lrc_score_host::stringAllocator;
    engineSoundGlobal009b6a38 = &lrc_score_host::temporaryAllocator;
    engineSoundIsPlaying = imports.isPlaying;
    engineSoundGetParameter = imports.getParameter;
    engineSoundStart = imports.start;
    engineSoundGetRange = imports.getRange;
    engineSoundSetValue = imports.setValue;
    engineSoundSet3DAttributes = imports.set3DAttributes;
    engineSoundStop = imports.stop;
    activeEngineSounds = this;
}
void GameVehicleEngineSounds::Deactivate() noexcept {
    if (activeEngineSounds == this) activeEngineSounds = nullptr;
}
GameVehicleEngineSounds& GameVehicleEngineSounds::Required() {
    if (!activeEngineSounds) throw std::logic_error("The native vehicle engine sound owner is not bound");
    return *activeEngineSounds;
}
NativeVehicleEngineSound* __fastcall CreatePhysicalEngineSound(
    const char* name, std::uint8_t enabled, const char* file) {
    GameVehicleEngineSounds::Required();
    return engineSoundCreate(name, enabled, file);
}
NativeVehicleEngineSound* __fastcall CreatePhysicalExhaustSound(
    const char* name, std::uint8_t enabled) {
    GameVehicleEngineSounds::Required();
    return engineSoundCreateExhaust(name, enabled);
}
__declspec(naked) void __fastcall PlayPhysicalEngineSound(NativeVehicleEngineSound*, void*, float,
    const NativeScoreVector*, const NativeScoreVector*, std::uint32_t) {
    __asm { JMP engineSoundPlay }
}
__declspec(naked) void __fastcall ReleasePhysicalEngineSound(NativeVehicleEngineSound*, void*) {
    __asm { JMP engineSoundRelease }
}
void DestroyPhysicalEngineSound(NativeVehicleEngineSound* self, std::uint32_t flags) {
    GameVehicleEngineSounds::Required();
    engineSoundDestroy(self, nullptr, flags);
}
}
#include "GameVehicleEngineSounds.lifted_thunks.inc"
