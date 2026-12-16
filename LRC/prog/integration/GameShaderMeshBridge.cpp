#include <cstdio>
#include "GameShaderMeshBridge.h"
#include "GameRenderCache.h"
#include "GameNativeVertexData.h"
#include "game/GameVehicleNativeException.h"
#include "../GamePostFXNativeDependencies.h"
#include "include/native_shader_functions.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameShaderMeshServices* activeShaderMeshes;
using lrc_score_host::defaultAllocator;
using lrc_score_host::scoreAllocator;
using lrc_score_host::temporaryAllocator;
#include "GameShaderMeshBridgeCells.inc"
GameShaderMeshServices& meshServices() { return GameShaderMeshServices::Required(); }
NativeScoreAllocator* __fastcall meshRequiredAllocator() {
    return meshServices().foundation.RequiredDefaultAllocator();
}
void __fastcall meshDiagnosticContext(const char* path,std::int32_t line) {
    meshServices().foundation.Diagnostics().SetContext(path,line);
}
void __cdecl meshDiagnosticFatal(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {
        meshServices().foundation.Diagnostics().VFatal(1,format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch(...) {va_end(arguments);throw;}
    va_end(arguments);
}
NativeActorReferenceObject* __fastcall meshConstructReference(NativeActorReferenceObject* value) {
    ConstructActorReference(*value);
    return value;
}
void __fastcall meshDestroyReference(NativeActorReferenceObject* value) { DestroyActorReference(*value); }
void __fastcall meshAddReference(NativeActorReferenceObject* value) { AddActorReference(value); }
void __fastcall meshReleaseReference(NativeActorReferenceObject* value) { ReleaseActorReference(value); }
void __fastcall meshReleaseReferenceSlot(NativeActorReferenceObject** slot) {
    auto* old=*slot;
    *slot=nullptr;
    if(old)ReleaseActorReference(old);
}
void __fastcall meshReleaseCaptured(ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall meshDeleteMemory(void* block) { meshServices().foundation.ReleaseAnyMemory(block); }
void __cdecl meshDeleteMemoryCdecl(void* block) { meshServices().foundation.ReleaseAnyMemory(block); }
__declspec(naked) void meshEmptyFactoryCleanup() { __asm ret } //008cfe3c is literally RET
void* __cdecl meshCopyBytes(void* destination,const void* source,std::uint32_t bytes) {
    return std::memcpy(destination,source,bytes);
}
void* __cdecl meshFillBytes(void* destination,std::int32_t value,std::uint32_t bytes) {
    return std::memset(destination,value,bytes);
}
std::int32_t __cdecl meshCompareBytes(const void* left,const void* right,std::uint32_t bytes) {
    return std::memcmp(left,right,bytes);
}
std::uint32_t __fastcall meshChannelTypeSize(std::uint32_t type) {
    return dagor_native::shaders::ShaderParameterStorageSize(type);
}
NativeGameGlobalVertexData* __fastcall meshConstructVertices(NativeGameGlobalVertexData* data) {
    return ConstructGameGlobalVertexData(data);
}
void __fastcall meshUploadVertices(NativeGameGlobalVertexData* data,void*,
    NativeGameGlobalVertexDataSource* source,NativeGameMaterialElementProgress* progress) {
    UploadGameGlobalVertexData(data,nullptr,source,progress);
}
#include "GameShaderMeshBridgeBodies.inc"
#include "GameShaderMeshBridgeUnwindActions.inc"
#include "GameShaderMeshBridgeUnwindInfo.inc"
}
GameShaderMeshServices::~GameShaderMeshServices() { Deactivate(); }
void GameShaderMeshServices::Activate() {
    if (activeShaderMeshes && activeShaderMeshes != this)
        throw std::logic_error("A different game shader mesh bridge is active");
    activeShaderMeshes = this;
#include "GameShaderMeshBridgeBind.inc"
}
void GameShaderMeshServices::Deactivate() noexcept {
    if (activeShaderMeshes == this) {
        activeShaderMeshes = nullptr;
#include "GameShaderMeshBridgeUnbind.inc"
    }
}
GameShaderMeshServices& GameShaderMeshServices::Required() {
    if (!activeShaderMeshes)
        throw std::logic_error("Canonical game shader mesh owners are required");
    return *activeShaderMeshes;
}
void __fastcall SubmitFirstGameShaderMesh(NativeGameShaderMesh* mesh) {
    SubmitGameShaderGeometryRows(&mesh->first);
}
void __fastcall SubmitSecondGameShaderMesh(NativeGameShaderMesh* mesh) {
    SubmitGameShaderGeometryRows(&mesh->second);
}
__declspec(naked) void InitializeGameShaderMeshClassState() { __asm jmp meshNative0064dc38 }
__declspec(naked) NativeGameShaderMeshData* __fastcall ConstructGameShaderMeshData(NativeGameShaderMeshData*) {
    __asm jmp meshNative00647d78
}
__declspec(naked) void __fastcall DestroyGameShaderMeshData(NativeGameShaderMeshData*) {
    __asm jmp meshNative00647e68
}
__declspec(naked) void __fastcall BuildGameShaderMeshData(NativeGameShaderMeshData*,void*,NativeGameMeshPacking*,
    NativeGameShaderMaterial*const*,std::int32_t,const NativeGameMaterialOverrides*,
    NativeGameMeshColorTransform*,std::uint8_t) {
    __asm jmp meshNative00647fe0
}
__declspec(naked) void __fastcall DestroyGameShaderMesh(NativeGameShaderMesh*) {
    __asm jmp meshNative0064c2d4
}
__declspec(naked) void __fastcall BuildGameShaderMesh(NativeGameShaderMesh*,void*,const NativeGameShaderMeshData*,
    const NativeGameMaterialOverrides*,const void*,NativeGameMaterialElementProgress*) {
    __asm jmp meshNative0064c4a8
}
__declspec(naked) void __fastcall BuildGameShaderMeshWithFactory(NativeGameShaderMesh*,void*,const NativeGameShaderMeshData*,
    const NativeGameMaterialOverrides*,const void*,NativeGameMeshVertexFactory*,NativeGameMaterialElementProgress*) {
    __asm jmp meshNative0064c4c4
}
namespace postfx_native_bindings {
__declspec(naked) void postfxDependency00647d78() { __asm jmp meshNative00647d78 }
__declspec(naked) void postfxDependency00647e68() { __asm jmp meshNative00647e68 }
__declspec(naked) void postfxDependency00647fe0() { __asm jmp meshNative00647fe0 }
__declspec(naked) void postfxDependency0064c2d4() { __asm jmp meshNative0064c2d4 }
__declspec(naked) void postfxDependency0064c4a8() { __asm jmp meshNative0064c4a8 }
}
}
#include "GameShaderMeshBridge.lifted_thunks.inc"
