#include "GameSceneFileDependencies.h"
#include "game/GameVehicleNativeException.h"
#include "memory/MemoryManagers.h"
#include <cstdarg>
#include <cstring>

namespace lrc::game {
namespace {
using lrc_score_host::defaultAllocator;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
using lrc_score_host::insertArray;
using namespace scene_file_owner_bindings;

void __fastcall sceneReleaseMemory(void* block) {
    lrc_score_host::releaseAnyMemory(block);
}
void __fastcall sceneReleaseCapturedTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void* __cdecl sceneCopyBytes(void* destination,const void* source,std::uint32_t count) {
    return std::memcpy(destination,source,count);
}
void* __cdecl sceneSetBytes(void* destination,std::int32_t value,std::uint32_t count) {
    return std::memset(destination,value,count);
}
char* __fastcall sceneDuplicateString(const char* text,NativeScoreAllocator* allocator) {
    //007a7e74: use the existing recovered owner with the supplied allocator.
    return memory::DuplicateString(text,
        GameSceneFileServices::Required().foundation.CapturedAllocator(allocator));
}
void __fastcall sceneDiagnosticContext(const char* file,std::int32_t line) {
    GameSceneFileServices::Required().foundation.Diagnostics().SetContext(file,line);
}
void __cdecl sceneDiagnosticFatal(const char* pattern,...) {
    va_list arguments;va_start(arguments,pattern);
    try {
        GameSceneFileServices::Required().foundation.Diagnostics().VFatal(1,pattern,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch(...) {va_end(arguments);throw;}
    va_end(arguments);
}

#include "GameSceneFileOwnerBodies.inc"
}

__declspec(naked) std::int32_t __fastcall LoadGameSectorTree(const char*,NativeGameSectorTree*,
    std::uint32_t,std::uint32_t) {
    __asm {jmp sceneNative006d6634}
}
__declspec(naked) void __fastcall DestroyGameSectorNode(NativeGameSectorNode*) {
    __asm {jmp sceneNative006d6e80}
}
__declspec(naked) void __fastcall DestroyGameSectorTree(NativeGameSectorTree*) {
    __asm {jmp sceneNative006d7308}
}
__declspec(naked) NativeGameSceneBuilder* __fastcall ConstructGameSceneBuilder(
    NativeGameSceneBuilder*,void*,const char*,NativeGameSectorTree*,std::uint32_t,std::uint32_t) {
    __asm {jmp sceneNative006d6cac}
}
__declspec(naked) void __fastcall DestroyGameSceneBuilder(NativeGameSceneBuilder*) {
    __asm {jmp sceneNative006d6d18}
}
__declspec(naked) void __fastcall DeleteGameSectorNode(NativeGameSectorNode*,void*,std::uint32_t) {
    __asm {jmp sceneNative004adf9c}
}
__declspec(naked) void __fastcall DeleteGameSceneAnimationLinks(
    NativeGameSceneAnimationLinks*,void*,std::uint32_t) {
    __asm {jmp sceneNative006d6280}
}
__declspec(naked) void __fastcall DeleteGameSceneRows(NativeGameSceneRows*,void*,std::uint32_t) {
    __asm {jmp sceneNative006d62a0}
}
__declspec(naked) std::int32_t __fastcall BeginGameSceneBuilderNode(NativeGameSceneBuilder*) {
    __asm {jmp sceneNative006d7600}
}
__declspec(naked) std::int32_t __fastcall CreateGameSceneBuilderChildren(NativeGameSceneBuilder*) {
    __asm {jmp sceneNative006d7764}
}
__declspec(naked) std::int32_t __fastcall SetGameSceneBuilderNodeInfo(NativeGameSceneBuilder*,void*,
    const char*,std::uint16_t,std::int32_t,std::uint32_t) {
    __asm {jmp sceneNative006d8458}
}
__declspec(naked) std::int32_t __fastcall SetGameSceneBuilderLocalMatrix(NativeGameSceneBuilder*,void*,
    const NativeScoreTransform*) {
    __asm {jmp sceneNative006d85b8}
}
__declspec(naked) std::int32_t __fastcall SetGameSceneBuilderKeyLabel(NativeGameSceneBuilder*,void*,
    std::int32_t,const char*) {
    __asm {jmp sceneNative006d8150}
}
__declspec(naked) std::int32_t __fastcall SetGameSceneBuilderRawRow(NativeGameSceneBuilder*,void*,
    std::int32_t,std::uint16_t,std::uint32_t) {
    __asm {jmp sceneNative006d81d8}
}
__declspec(naked) std::int32_t __fastcall SetGameSceneBuilderRowsIndex(NativeGameSceneBuilder*,void*,
    std::uint16_t) {
    __asm {jmp sceneNative006d8610}
}
}
#include "GameSceneFileOwner.lifted_thunks.inc"
