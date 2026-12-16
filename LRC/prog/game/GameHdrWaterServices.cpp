#include "GameHdrWaterServices.h"
#include "../postfx.h"
#include "../GamePostFXNativeDependencies.h"
#include "integration/GameGuiRenderer.h"
#include "integration/GameGuiSimpleFontInput.h"
#include "integration/GameRenderCache.h"
#include "integration/GameRenderBatch.h"
#include "GameVehicleNativeException.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameHdrWaterServices* activeHdrWater;
using namespace postfx_native_bindings;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
#include "GameHdrWaterCells.inc"
GameHdrWaterServices& hdrServices() { return GameHdrWaterServices::Required(); }
void __fastcall hdrDiagnosticContext(const char* source,std::int32_t line) {
    hdrServices().process.Bridge().Diagnostics().SetContext(source,line);
}
void __cdecl hdrDiagnosticFatal(const char* format,...) {
    va_list args;va_start(args,format);
    try {
        hdrServices().process.Bridge().Diagnostics().VFatal(0,format,
            reinterpret_cast<const unsigned char*>(args));
    } catch(...) {va_end(args);throw;}
    va_end(args);
}
void __fastcall hdrFreeMemory(void* storage) { hdrServices().process.Bridge().ReleaseAnyMemory(storage); }
void __fastcall hdrReleaseCaptured(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
    //00402470/0044301c leave the complete captured header unchanged.
}
NativeScoreAllocator* __cdecl hdrRequiredStringAllocator() {
    return hdrServices().process.Bridge().RequiredStringAllocator();
}
void* __cdecl hdrCopyBytes(void* destination,const void* source,std::uint32_t bytes) {
    return std::memcpy(destination,source,bytes);
}
void __fastcall hdrAddReference(NativeActorReferenceObject* object) { AddActorReference(object); }
void __fastcall hdrReleaseReference(NativeActorReferenceObject* object) { ReleaseActorReference(object); }
void __fastcall hdrReleaseReferenceSlot(NativeActorReferenceObject** slot) {
    auto* old=*slot;*slot=nullptr;
    if(old)ReleaseActorReference(old);
}
std::int32_t __fastcall hdrShaderName(const char* name) {
    return dagor_native::shaders::FindMaterialShaderName(GamePostFXServices::Required().names,name);
}
std::uint32_t __fastcall hdrSetShaderInteger(std::int32_t name,std::int32_t value) {
    return dagor_native::shaders::SetShaderGlobalInteger(GameShaderMaterialServices::Required().globals,name,value);
}
std::uint32_t __fastcall hdrSetShaderReal(std::int32_t name,void*,float value) {
    return dagor_native::shaders::SetShaderGlobalReal(GameShaderMaterialServices::Required().globals,name,value);
}
std::uint32_t __fastcall hdrSetShaderVector(std::int32_t name,const std::uint32_t* value) {
    return dagor_native::shaders::SetShaderGlobalVector(GameShaderMaterialServices::Required().globals,name,value);
}
std::uint32_t __fastcall hdrSetShaderTexture(std::int32_t name,std::int32_t id) {
    return dagor_native::shaders::SetShaderGlobalTexture(GameShaderMaterialServices::Required().globals,name,id);
}
std::int32_t __cdecl hdrPixelShaderProfile() {
    return dagor_native::shaders::CurrentPixelShaderProfile(GameShaderMaterialServices::Required().stateBlocks);
}
std::uint32_t __fastcall hdrOwnerTextureFlags(const NativeGameHdrTextureOwner* owner) {
    return EngineHdrTextureFlags00657188(owner);
}
std::int32_t __fastcall hdrRegisterTextureName(const char*,std::int32_t,const char* name) {
    return resources::RegisterManagedTextureName(GamePostFXServices::Required().textures,name);
}
//0068dfcc: ECX/EDX = allocation-site file/line, then name and texture on the stack (RET 8).
std::int32_t __fastcall hdrRegisterTexture(const char*,std::int32_t,const char* name,
    dagor_native::dx9::Texture2DRecord* texture) {
    return resources::RegisterManagedTexture(GamePostFXServices::Required().textures,name,
        reinterpret_cast<resources::RawTexture>(texture));
}
void __fastcall hdrUnregisterTexture(const char*,std::int32_t,std::int32_t id) {
    auto& service=GamePostFXServices::Required();
    const auto* water=service.state.water;
    //00659797 acquires one factory-backed wave texture, unlike the water's
    //raw reflection/refraction targets.0065992c unregisters it without a raw
    //deleting call. Balance that lease before removing its manager record.
    if(water && id>=0 && id==water->waveTextureId) {
        const auto* record=service.textures.Record(id);
        if(record && record->variants[0].factory && record->variants[0].references)
            resources::ReleaseManagedTexture(service.textures,id,0);
        // 00658A53 also binds this file texture to the city's water material.
        // During 00437678 that material survives the water-owner rebuild.
        // Keep its managed name until the remaining borrowers release it;
        // the replacement owner acquires the same record. Removing it now
        // would orphan the material's lease and prevent its later release.
        record=service.textures.Record(id);
        if(record && record->variants[0].factory &&
           (record->variants[0].references || record->variants[1].references))
            return;
    }
    resources::UnregisterManagedTexture(service.textures,id);
}
dagor_native::dx9::Texture2DRecord* __fastcall hdrAcquireTexture(const char*,std::int32_t,
    std::int32_t id,std::int32_t variant) {
    return reinterpret_cast<dagor_native::dx9::Texture2DRecord*>(
        resources::AcquireManagedTexture(GamePostFXServices::Required().textures,id,variant));
}
const char* __fastcall hdrProfileString(const NativeScoreProfileBlock* block,void*,
    const char* name,const char* fallback) { return ProfileObject(*block).GetStr(name,fallback); }
std::uint32_t __fastcall hdrProfileBoolean(const NativeScoreProfileBlock* block,void*,
    const char* name,std::uint32_t fallback) {
    return ProfileObject(*block).GetBool(name,static_cast<std::uint8_t>(fallback));
}
std::int32_t __fastcall hdrProfileInteger(const NativeScoreProfileBlock* block,void*,
    const char* name,std::int32_t fallback) { return ProfileObject(*block).GetInt(name,fallback); }
float __fastcall hdrProfileReal(const NativeScoreProfileBlock* block,void*,const char* name,
    float fallback) { return ProfileObject(*block).GetReal(name,fallback); }
foundation::Vector2* __fastcall hdrProfilePoint2(const NativeScoreProfileBlock* block,void*,
    foundation::Vector2* output,const char* name,const foundation::Vector2* fallback) {
    *output=ProfileObject(*block).GetPoint2(name,*fallback);return output;
}
foundation::Vector3* __fastcall hdrProfilePoint3(const NativeScoreProfileBlock* block,void*,
    foundation::Vector3* output,const char* name,const foundation::Vector3* fallback) {
    *output=ProfileObject(*block).GetPoint3(name,*fallback);return output;
}
foundation::Matrix4x4* __fastcall hdrInverseMatrix(foundation::Matrix4x4* output,
    const foundation::Matrix4x4* source) { *output=foundation::Inverse4x4(*source);return output; }
foundation::Matrix4x4* __fastcall hdrReflectionMatrix(foundation::Matrix4x4* output,
    const foundation::Plane* plane) { *output=foundation::PlaneReflection4x4(*plane);return output; }
void __fastcall hdrSetTextureSettings(dagor_native::textures::HdrEncoding encoding,void*,
    float scale,float white,float denominator) {
    textures::SetDtxHdrSettings(hdrServices().textureSettings,encoding,scale,white,denominator);
}
void __fastcall hdrBeforeDrawModules(NativeGameRenderModules* modules) { BeforeDrawGameRenderModules(*modules); }
void __fastcall hdrDrawModules(NativeGameRenderModules* modules) { DrawGameRenderModulePass(*modules); }
std::uint32_t __cdecl hdrMilliseconds() { return hdrServices().process.Clock().Milliseconds(); }
float __cdecl hdrExpFloat(float value) { return math::ExpFloat(GamePostFXServices::Required().math,value); }
struct HdrCharacterOutput { char* bytes;std::int32_t count; };
std::int32_t __cdecl hdrFormatText(char* output,const char* format,...) {
    HdrCharacterOutput target{output,0};
    foundation::FormatSink sink{&target,
        [](void* context,const char* bytes,std::int32_t count) {
            auto& out=*static_cast<HdrCharacterOutput*>(context);
            std::memcpy(out.bytes+out.count,bytes,static_cast<std::uint32_t>(count));
            out.count+=count;return count;
        },
        [](void* context,unsigned char byte,std::int32_t count) {
            auto& out=*static_cast<HdrCharacterOutput*>(context);
            std::memset(out.bytes+out.count,byte,static_cast<std::uint32_t>(count));
            out.count+=count;return count;
        }};
    va_list args;va_start(args,format);
    std::int32_t result;
    try {
        result=foundation::FormatTo(sink,format,{reinterpret_cast<const unsigned char*>(args)},
            hdrServices().process.Bridge().FormatWorkspace());
    } catch(...) {va_end(args);throw;}
    va_end(args);output[target.count]=0;return result;
}
#include "GameHdrWaterBodies.inc"
#include "GameHdrWaterUnwindActions.inc"
#include "GameHdrWaterUnwindInfo.inc"
}
GameHdrWaterServices::~GameHdrWaterServices() { Deactivate(); }
void GameHdrWaterServices::Activate() {
    if(activeHdrWater&&activeHdrWater!=this)throw std::logic_error("A different native HDR/water owner is active");
    activeHdrWater=this;
#include "GameHdrWaterBind.inc"
}
void GameHdrWaterServices::Deactivate() noexcept {
    if(activeHdrWater==this) {
        activeHdrWater=nullptr;
#include "GameHdrWaterUnbind.inc"
    }
}
GameHdrWaterServices& GameHdrWaterServices::Required() {
    if(!activeHdrWater)throw std::logic_error("Canonical HDR/water service owners are required");
    return *activeHdrWater;
}
__declspec(naked) NativeGameHdrTextureOwner* __fastcall ConstructGameHdr(NativeGameHdrTextureOwner*,void*,
    NativeScoreProfileBlock*,const std::uint8_t*) { __asm jmp hdrWaterNative00654914 }
__declspec(naked) void __fastcall DestroyGameHdr(NativeGameHdrTextureOwner*) { __asm jmp hdrWaterNative00654d04 }
__declspec(naked) void __fastcall DrawGameHdr(NativeGameHdrTextureOwner*,void*,NativeGameRenderModules*,
    dagor_native::dx9::Texture2DRecord*) { __asm jmp hdrWaterNative00655468 }
__declspec(naked) void __fastcall ResizeGameHdr(NativeGameHdrTextureOwner*,void*,std::int32_t,std::int32_t) {
    __asm jmp hdrWaterNative006588b0
}
__declspec(naked) void __fastcall CreateGameHdrResources(NativeGameHdrTextureOwner*) { __asm jmp hdrWaterNative0065569c }
__declspec(naked) std::uint32_t __fastcall GameHdrTextureFlags(NativeGameHdrTextureOwner*) { __asm jmp hdrWaterNative0065719c }
__declspec(naked) void __fastcall BeginGameHdrTextures(NativeGameHdrTextureOwner*) { __asm jmp hdrWaterNative006571b8 }
__declspec(naked) void __fastcall ComposeGameHdr(NativeGameHdrTextureOwner*,void*,dagor_native::dx9::Texture2DRecord*,
    std::int32_t,std::int32_t,std::int32_t,std::int32_t,float,float) { __asm jmp hdrWaterNative006571f8 }
__declspec(naked) void __fastcall DrawGameHdrDiagnostics(NativeGameHdrTextureOwner*) { __asm jmp hdrWaterNative006586d4 }
__declspec(naked) NativeGameWaterRenderer* __fastcall ConstructGameWater(NativeGameWaterRenderer*,void*,
    NativeScoreProfileBlock*) { __asm jmp hdrWaterNative0065998c }
__declspec(naked) void __fastcall DestroyGameWater(NativeGameWaterRenderer*) { __asm jmp hdrWaterNative00659864 }
__declspec(naked) void __fastcall CreateGameWaterTargets(NativeGameWaterRenderer*,void*,std::uint32_t) {
    __asm jmp hdrWaterNative006595b8
}
__declspec(naked) void __fastcall DrawGameWater(NativeGameWaterRenderer*,void*,NativeGameRenderModules*) {
    __asm jmp hdrWaterNative00658bb4
}
__declspec(naked) void __fastcall ReadGameWaterSpheres(NativeGameWaterRenderer*,void*,float*,float*,float*,float*,
    std::uint8_t*) { __asm jmp hdrWaterNative006589e0 }
__declspec(naked) void __fastcall BindGameWaterMaterial(NativeGameWaterRenderer*,void*,NativeGameShaderMaterial*) {
    __asm jmp hdrWaterNative00658a14
}
__declspec(naked) void __fastcall PrepareGameWater(NativeGameWaterRenderer*) { __asm jmp hdrWaterNative006594d8 }
__declspec(naked) void __fastcall BeginGameWater(NativeGameWaterRenderer*,void*,std::uint32_t,float) {
    __asm jmp hdrWaterNative00659520
}
__declspec(naked) void __fastcall EndGameWater(NativeGameWaterRenderer*) { __asm jmp hdrWaterNative00659584 }
namespace postfx_native_bindings {
__declspec(naked) void postfxDependency00654914() { __asm jmp hdrWaterNative00654914 }
__declspec(naked) void postfxDependency00654d04() { __asm jmp hdrWaterNative00654d04 }
__declspec(naked) void postfxDependency00655468() { __asm jmp hdrWaterNative00655468 }
__declspec(naked) void postfxDependency006588b0() { __asm jmp hdrWaterNative006588b0 }
__declspec(naked) void postfxDependency00658bb4() { __asm jmp hdrWaterNative00658bb4 }
__declspec(naked) void postfxDependency006595b8() { __asm jmp hdrWaterNative006595b8 }
__declspec(naked) void postfxDependency00659864() { __asm jmp hdrWaterNative00659864 }
__declspec(naked) void postfxDependency0065998c() { __asm jmp hdrWaterNative0065998c }
}
}
#include "GameHdrWaterServices.lifted_thunks.inc"
