#include "GameShaderMaterialSource.h"
#include "../GamePostFXNativeDependencies.h"
#include "game/GameVehicleNativeException.h"
#include "memory/MemoryManagers.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameMaterialSourceServices* activeMaterialSources;
ScoreNativeTable<NativeGameMaterialSource*>* materialSourcePoolCell;
using lrc_score_host::stringAllocator;
using lrc_score_host::scoreAllocator;

void __fastcall sourceFreeAny(void* storage) {
    GameMaterialSourceServices::Required().foundation.ReleaseAnyMemory(storage);
}
void __fastcall sourceReleaseCaptured(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
char* __fastcall sourceDuplicateString(const char* text,NativeScoreAllocator* captured) {
    return memory::DuplicateString(text,
        GameMaterialSourceServices::Required().foundation.CapturedAllocator(captured));
}
void* __cdecl sourceCopyBytes(void* destination,const void* source,std::uint32_t bytes) {
    return std::memcpy(destination,source,bytes);
}
void __fastcall sourceDiagnosticContext(const char* file,std::int32_t line) {
    GameMaterialSourceServices::Required().foundation.Diagnostics().SetContext(file,line);
}
void __cdecl sourceDiagnosticImmediate(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {
        GameMaterialSourceServices::Required().foundation.Diagnostics().VFatal(0,format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch(...) {va_end(arguments);throw;}
    va_end(arguments);
}
extern "C" {
void __cdecl lrcMaterialSourceHandler006971d4();
void __cdecl lrcMaterialSourceHandler00697278();
}
#include "GameShaderMaterialSourceBodies.inc"
#include "GameShaderMaterialSourceUnwindActions.inc"
#include "GameShaderMaterialSourceUnwindInfo.inc"
}

GameMaterialSourceServices::~GameMaterialSourceServices() {Deactivate();}
void GameMaterialSourceServices::Activate() {
    if(activeMaterialSources && activeMaterialSources!=this)
        throw std::logic_error("Another material source cache is active");
    activeMaterialSources=this;
    materialSourcePoolCell=&pool;
}
void GameMaterialSourceServices::Deactivate() noexcept {
    if(activeMaterialSources==this) {activeMaterialSources=nullptr;materialSourcePoolCell=nullptr;}
}
GameMaterialSourceServices& GameMaterialSourceServices::Required() {
    if(!activeMaterialSources) throw std::logic_error("Canonical material source cache is required");
    return *activeMaterialSources;
}
__declspec(naked) NativeGameMaterialSource* __fastcall ConstructGameMaterialSource(NativeGameMaterialSource*) {
    __asm {jmp materialSourceNative00698448}
}
__declspec(naked) NativeGameMaterialGroup* __fastcall ConstructGameMaterialGroup(NativeGameMaterialGroup*) {
    __asm {jmp materialSourceNative00698578}
}
__declspec(naked) void __fastcall ReleaseGameMaterialSource(NativeGameMaterialSource*) {
    __asm {jmp materialSourceNative00697dcc}
}
__declspec(naked) void __fastcall SetGameMaterialShaderClass(NativeGameMaterialSource*,void*,const char*) {
    __asm {jmp materialSourceNative00698510}
}
namespace postfx_native_bindings {
__declspec(naked) void postfxDependency00698448() {__asm {jmp ConstructGameMaterialSource}}
__declspec(naked) void postfxDependency00697dcc() {__asm {jmp ReleaseGameMaterialSource}}
}
}
#include "GameShaderMaterialSource.lifted_thunks.inc"
