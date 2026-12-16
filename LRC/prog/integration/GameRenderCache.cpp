#include "GameRenderCache.h"
#include "game/GameVehicleNativeException.h"
#include "GameProcessVideo.h"
#include "LrcLog.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace shaders=dagor_native::shaders;
GameRenderCacheServices* activeCache;
using lrc_score_host::defaultAllocator;
#include "GameRenderCacheCells.inc"
GameRenderCacheServices& cacheServices() { return GameRenderCacheServices::Required(); }
NativeScoreAllocator* __fastcall cacheRequiredAllocator() {
    return cacheServices().foundation.RequiredDefaultAllocator();
}
std::int32_t __cdecl cacheRegisterExit(void (__cdecl* callback)()) {
    auto exits=cacheServices().exits;
    exits.add(exits.context,[](void* pointer) {
        reinterpret_cast<void (__cdecl*)()>(pointer)();
    },reinterpret_cast<void*>(callback));
    return 0;
}
void __fastcall cacheDiagnosticContext(const char* path,std::int32_t line) {
    cacheServices().foundation.Diagnostics().SetContext(path,line);
}
void __cdecl cacheDiagnosticFatal(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {
        cacheServices().foundation.Diagnostics().VFatal(1,format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch(...) {va_end(arguments);throw;}
    va_end(arguments);
}
std::int32_t __fastcall cacheDeclarationHandle(std::int32_t index) {
    return cacheServices().declarations.declarations[index].driverHandle;
}
std::int32_t __fastcall cacheDeclarationStride(std::int32_t index) {
    return cacheServices().declarations.declarations[index].stride;
}
void refreshCacheDriver() {
    auto& owner=cacheServices();
    owner.script.driver=reinterpret_cast<shaders::ShaderScriptDriver*>(owner.declarations.driver);
}
void __cdecl cacheClearBindings() {
    refreshCacheDriver();
    shaders::ClearShaderBindings(cacheServices().matrices);
}
std::uint8_t __fastcall cacheSetTransform(std::uint32_t key,const shaders::ShaderAffineMatrix* matrix) {
    refreshCacheDriver();
    const auto changed=shaders::SetCachedShaderWorldTransform(cacheServices().matrices,key,matrix);
    // This is the executed draw item, not the earlier queued world submission.
    // Notify even when the material/state-block application can be reused.
    return changed?1u:0u;
}
void* __cdecl cacheCopyBytes(void* destination,const void* source,std::uint32_t count) {
    return std::memcpy(destination,source,count);
}
std::int32_t __cdecl cacheCompareBytes(const void* left,const void* right,std::uint32_t count) {
    return std::memcmp(left,right,count);
}
void __fastcall cacheReleaseCaptured(ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries) table->allocator->methods->release(table->allocator,table->entries);
    //The native destructor leaves the captured header unchanged.
}
void __fastcall cacheReleaseElementReference(NativeActorReferenceObject* element) {
    ReleaseActorReference(element);
}
void __fastcall cacheReleaseReferenceSlot(NativeActorReferenceObject** slot) {
    auto* element=*slot;
    *slot=nullptr;
    ReleaseActorReference(element);
}
#include "GameRenderCacheBodies.inc"
#include "GameRenderCacheUnwindActions.inc"
#include "GameRenderCacheUnwindInfo.inc"
}
GameRenderCacheServices::~GameRenderCacheServices() {Deactivate();}
void GameRenderCacheServices::Activate() {
    if(activeCache && activeCache!=this) throw std::logic_error("Another native render cache is active");
    activeCache=this;
    auto& scalar=state.scalar;
#include "GameRenderCacheBind.inc"
}
void GameRenderCacheServices::Deactivate() noexcept {
    if(activeCache==this) {
        activeCache=nullptr;
#include "GameRenderCacheUnbind.inc"
    }
}
GameRenderCacheServices& GameRenderCacheServices::Required() {
    if(!activeCache) {
        LrcLog("[RENDER_CACHE] GameRenderCacheServices::Required() fallback lazy initialization\n");
        static std::int32_t s_dynamicTexture = -1;
        static dagor_native::shaders::RenderElementCache s_scalar(s_dynamicTexture);
        static ScoreNativeTable<NativeGameRenderCacheItem> s_cacheItems{};
        static ScoreNativeTable<std::int32_t> s_cacheSorted{};
        s_cacheItems.initialize(GameFoundationBridge::Required().ScoreAllocator());
        s_cacheSorted.initialize(GameFoundationBridge::Required().ScoreAllocator());
        static NativeGameGlobalVertexData* s_boundVertices = nullptr;
        static std::uint32_t s_words934918[3] = {0, 0, 0};

        static NativeGameRenderCacheState s_renderCacheState{
            s_scalar,
            s_cacheItems,
            s_cacheSorted,
            s_boundVertices,
            s_words934918
        };

        static dagor_native::shaders::ShaderValueTable<dagor_native::shaders::ShaderMeshDeclaration> s_meshDecls{};
        static lrc::foundation::ContainerAllocator* s_tempArrays = nullptr;
        static lrc::foundation::ContainerAllocator* s_scoreArrays = nullptr;
        if (!s_tempArrays) s_tempArrays = &GameFoundationBridge::Required().CapturedAllocator(GameFoundationBridge::Required().DefaultAllocator());
        if (!s_scoreArrays) s_scoreArrays = &GameFoundationBridge::Required().CapturedAllocator(GameFoundationBridge::Required().ScoreAllocator());

        static dagor_native::shaders::ShaderMeshDeclarationRuntime s_meshDeclRuntime{
            s_meshDecls,
            s_tempArrays,
            s_scoreArrays,
            GameProcessVideo::Required().Driver().current,
            GameFoundationBridge::Required().Diagnostics(),
            nullptr,
            nullptr
        };

        static dagor_native::shaders::ShaderMatrixRuntime s_shaderMatrices{};
        static dagor_native::shaders::ShaderScriptRuntime s_shaderScript{};
        s_shaderScript.colorWriteMask = 0x0F; //0092B7D4 PE initial value

        static foundation::LifecycleExitRegistration s_dummyExits{ nullptr, [](void*, void(*)(void*), void*){} };

        static GameRenderCacheServices s_fallback(
            s_renderCacheState,
            GameFoundationBridge::Required(),
            s_meshDeclRuntime,
            s_shaderMatrices,
            s_shaderScript,
            s_dummyExits
        );
        s_fallback.Activate();
    }
    return *activeCache;
}
void requireRenderCache() { (void)GameRenderCacheServices::Required(); }

__declspec(naked) void FlushGameRenderCache() {
    __asm {
        call requireRenderCache
        jmp cacheNative0064f3d8
    }
}
__declspec(naked) void ResetGameRenderCacheCounters() {
    __asm {
        call requireRenderCache
        jmp cacheNative0064f134
    }
}
__declspec(naked) void InitializeGameRenderCacheClassState() {
    __asm {
        call requireRenderCache
        jmp cacheNative0064ffe8
    }
}
__declspec(naked) void __fastcall RenderGameDrawCall(NativeGameDrawCall*,void*,std::uint8_t) {
    __asm {
        push ecx
        push edx
        call requireRenderCache
        pop edx
        pop ecx
        jmp cacheNative00664f9c
    }
}
__declspec(naked) void __fastcall DestroyGameDrawCall(NativeGameDrawCall*) {
    __asm {
        push ecx
        push edx
        call requireRenderCache
        pop edx
        pop ecx
        jmp cacheNative0065cbb0
    }
}
__declspec(naked) std::uint32_t __fastcall SetGameRenderCacheEnabled(std::uint8_t) {
    __asm {
        push ecx
        push edx
        call requireRenderCache
        pop edx
        pop ecx
        jmp cacheNative0064f030
    }
}
__declspec(naked) std::uint32_t GameRenderCacheEnabled() {
    __asm {
        call requireRenderCache
        jmp cacheNative0064f180
    }
}
__declspec(naked) NativeGameRenderCacheItem* ReserveGameRenderCacheItem() {
    __asm {
        call requireRenderCache
        jmp cacheNative0064f188
    }
}
__declspec(naked) std::uint32_t __fastcall CaptureGameRenderCacheItem(NativeGameRenderCacheItem*) {
    __asm {
        push ecx
        push edx
        call requireRenderCache
        pop edx
        pop ecx
        jmp cacheNative0064f08c
    }
}
__declspec(naked) void __fastcall BindGameShaderMeshVertices(NativeGameGlobalVertexData*) {
    __asm {
        push ecx
        push edx
        call requireRenderCache
        pop edx
        pop ecx
        jmp cacheNative0064c0e0
    }
}
__declspec(naked) void __stdcall SubmitGameShaderGeometryRows(ScoreNativeTable<NativeGameShaderGeometry>*) {
    __asm {
        call requireRenderCache
        jmp cacheNative0064ce08
    }
}
}
#include "GameRenderCache.lifted_thunks.inc"
