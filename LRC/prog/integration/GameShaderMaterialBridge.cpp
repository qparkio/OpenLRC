#include "GameShaderMaterialBridge.h"
#include "GameRenderCache.h"
#include "game/GameVehicleNativeException.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <d3d9.h>
#include "include/native_dx9_driver_dispatch.h"

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace shaders = dagor_native::shaders;
namespace {
GameShaderMaterialServices* activeMaterials;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
extern const std::uintptr_t materialBaseMethods[35], materialDerivedMethods[35];
extern const std::uintptr_t elementBaseMethods[14], elementDerivedMethods[14];
std::uint8_t *inverseWorldViewValidCell, *worldValidCell;
std::uint64_t *profileBeginCell, *profileEndCell, *profileElapsedCell;
std::int32_t* profileDivisorCell;
std::uint8_t *profileResetCell, *profileStartedCell;
std::uint32_t *profileCountCell, *profileModeCell, *profileSelectionsCell;
dagor_native::dx9::InitializingDriver** materialDriverCell;
GameShaderMaterialServices& services() { return GameShaderMaterialServices::Required(); }
void refreshDriverViews() {
    auto& owner = services();
    owner.stateBlocks.driver = reinterpret_cast<shaders::Driver3d*>(owner.driver);
    owner.script.driver = reinterpret_cast<shaders::ShaderScriptDriver*>(owner.driver);
}
void __fastcall materialConstructReference(NativeActorReferenceObject* value) {
    ConstructActorReference(*value);
}
void __fastcall materialDestroyReference(NativeActorReferenceObject* value) {
    DestroyActorReference(*value);
}
void __fastcall materialAddReference(NativeActorReferenceObject* value) { AddActorReference(value); }
void __fastcall materialReleaseReference(NativeActorReferenceObject* value) { ReleaseActorReference(value); }
void __fastcall materialFreeAny(void* value) { services().foundation.ReleaseAnyMemory(value); }
NativeScoreAllocator* __fastcall materialRequiredStrings() {
    return services().foundation.RequiredStringAllocator();
}
NativeScoreAllocator* __stdcall materialNativeBackend(foundation::ContainerAllocator* backend) {
    return services().foundation.NativeAllocatorForBackend(*backend);
}
void* __cdecl materialCopy(void* destination, const void* source, std::uint32_t count) {
    return std::memcpy(destination, source, count);
}
void* __cdecl materialFill(void* destination, std::int32_t byte, std::uint32_t count) {
    return std::memset(destination, byte, count);
}
std::int64_t __stdcall materialDivide64(std::int64_t numerator, std::int64_t denominator) {
    return numerator / denominator; //same signed Win32 helper ABI, RET10 and EDX:EAX
}
void __fastcall materialDiagnosticContext(const char* file, std::int32_t line) {
    services().foundation.Diagnostics().SetContext(file, line);
}
void __cdecl materialDiagnosticFatal(const char* format, ...) {
    va_list arguments; va_start(arguments, format);
    try {
        services().foundation.Diagnostics().VFatal(1, format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch (...) { va_end(arguments); throw; }
    va_end(arguments);
}
std::int32_t __cdecl materialAppendPrintf(NativeScoreString* text, std::int32_t size,
    const char* format, ...) {
    va_list arguments; va_start(arguments, format);
    try {
        const auto result = services().foundation.AppendFormatString(*text, size, format,
            {reinterpret_cast<const unsigned char*>(arguments)});
        va_end(arguments);
        return result;
    } catch (...) { va_end(arguments); throw; }
}
void __fastcall materialReleaseString(const NativeScoreString* text) {
    if (text->characters) text->allocator->methods->release(text->allocator, text->characters);
}
struct MaterialStaticStorage {
    shaders::MaterialStaticValue* data;
    std::int32_t count;
};
void __fastcall materialReleaseStaticStorage(MaterialStaticStorage* value) {
    if (value->data) {
        auto* allocator = scoreAllocator;
        allocator->methods->release(allocator, value->data);
    }
    value->data = nullptr;
    value->count = 0;
}
void __fastcall materialDestroyDescription(shaders::MaterialDescription* value) {
    if (value->staticValues) {
        auto* allocator = scoreAllocator;
        allocator->methods->release(allocator, value->staticValues);
    }
    value->staticValues = nullptr;
    value->staticValueCount = 0;
}
std::int32_t __fastcall materialFindName(const char* name) {
    return shaders::FindMaterialShaderName(services().names, name);
}
std::int32_t __fastcall materialFindStatic(const shaders::MaterialShaderClass* shader,
    void*, std::int32_t nameId) {
    return shaders::FindMaterialStaticVariable(*shader, nameId);
}
std::int32_t __fastcall materialFindVariantParameter(const shaders::ShaderVariantProgram* program,
    void*, std::uint8_t source, std::int8_t index) {
    return shaders::FindMaterialVariantParameter(*program, source, index);
}
std::int32_t __fastcall materialNormalizeVariant(shaders::ShaderVariantProgram* program,
    void*, std::int32_t index, float value) {
    return shaders::NormalizeShaderVariantValue(services().variants, *program, index, value);
}
shaders::ShaderVariantState* __fastcall materialCreateVariantState(
    shaders::ShaderVariantProgram* program, void*, std::uint8_t initialize,
    NativeScoreAllocator* captured) {
    auto& owner = services();
    owner.variants.program.arrays = &owner.foundation.CapturedAllocator(scoreAllocator);
    return shaders::CreateShaderVariantState(owner.variants.program, *program, initialize,
        &owner.foundation.CapturedAllocator(captured));
}
shaders::ShaderVariantCode* __fastcall materialSelectVariant(shaders::ShaderVariantProgram* program,
    void*, const shaders::ShaderVariantState* state) {
    return shaders::FindShaderVariantCode(*program, state->bytes);
}
std::int32_t __fastcall materialRegisterTexture(const char*, std::int32_t,
    const char* name) {
    return resources::RegisterManagedTextureName(services().textures, name);
}
const char* __fastcall materialTextureName(const char*, std::int32_t,
    std::int32_t id) {
    return resources::ManagedTextureName(services().textures, id);
}
resources::RawTexture __fastcall materialAcquireTexture(const char*, std::int32_t,
    std::int32_t id, std::int32_t variant) {
    return resources::AcquireManagedTexture(services().textures, id, variant);
}
void __fastcall materialReleaseTexture(const char*, std::int32_t,
    std::int32_t id, std::int32_t variant) {
    resources::ReleaseManagedTexture(services().textures, id, variant);
}
std::int32_t __fastcall materialFindGlobal(std::int32_t nameId) {
    return shaders::FindShaderGlobal(services().globals, nameId);
}
shaders::ShaderGlobalRecord* __fastcall materialGlobalRecord(std::uint32_t index) {
    auto& owner = services();
    shaders::ConnectShaderGlobalValues(owner.globals, owner.script);
    return shaders::GetShaderGlobalRecord(owner.script, index);
}
shaders::ShaderScriptTexture* __fastcall materialResolveTexture(std::int32_t id) {
    return shaders::ResolveShaderTextureParameter(services().script, id);
}
std::int32_t __fastcall materialRegisterState(const shaders::ShaderStateScript* script,
    NativeGameShaderElement* element, const void* unused) {
    refreshDriverViews();
    return shaders::RegisterShaderStateBlock(services().stateBlocks, script, element, unused);
}
void __fastcall materialReleaseState(std::int32_t id) {
    refreshDriverViews();
    shaders::ReleaseShaderStateBlock(services().stateBlocks, id);
}
void __fastcall materialRefreshState(std::int32_t id) {
    refreshDriverViews();
    shaders::RefreshShaderStateBlock(services().stateBlocks, id);
}
std::int32_t __fastcall materialGetState(std::int32_t id) {
    refreshDriverViews();
    return shaders::GetShaderStateBlock(services().stateBlocks, id);
}
void __fastcall materialBindingsActive(std::uint32_t value) {
    refreshDriverViews();
    shaders::SetShaderBindingsActive(services().matrices, value);
}
std::uint32_t __fastcall materialApplyState(std::uint32_t value) {
    refreshDriverViews();
    return shaders::ApplyCachedShaderStateBlock(services().matrices, value) ? 1u : 0u;
}
void __fastcall materialCountCaptured() {
    shaders::CountRenderElementCaptured(services().renderCache);
}
std::uint32_t __fastcall materialCacheEnabled() {
    return GameRenderCacheEnabled();
}
const char* __fastcall materialOpcodeName(std::uint32_t value) {
    return shaders::ShaderScriptOpcodeName(value);
}
// ShaderScriptElement/Class/OverrideMap are purpose-built borrowed native
// prefixes. They carry no semantic DObject or owning destructor. Their exact
// offsets describe this native element/code/pass group, so the interpreter
// observes the same live fields and callback mutations, without a copy owner.
void __fastcall materialExecuteScript(NativeGameShaderElement* element, void*,
    shaders::ShaderScriptWords* words, std::uint8_t upload,
    shaders::ShaderScriptBytes* overrides) {
    auto& owner = services();
    refreshDriverViews();
    shaders::ConnectShaderGlobalValues(owner.globals, owner.script);
    shaders::ExecuteShaderScript(owner.script,
        *reinterpret_cast<shaders::ShaderScriptElement*>(element), *words, upload, overrides);
}
static_assert(sizeof(shaders::ShaderScriptElement) == sizeof(NativeGameShaderElement));
static_assert(offsetof(shaders::ShaderScriptElement, staticValues) == 0x18);

#include "GameShaderMaterialBridgeBodies.inc"
#include "GameShaderMaterialBridgeUnwindActions.inc"
#include "GameShaderMaterialBridgeUnwindInfo.inc"

__declspec(naked) void materialReturnZero() {
    __asm {
        xor eax,eax
        ret
    }
}
__declspec(naked) void materialReturnEight() {
    __asm {
        mov eax,8
        ret
    }
}
template<class T> std::uintptr_t method(T value) { return reinterpret_cast<std::uintptr_t>(value); }
const std::uintptr_t materialBaseMethods[35] = {
    method(materialNative006501d8), ActorReferenceMethods().unknown04[0],
    ActorReferenceMethods().unknown04[1], ActorReferenceMethods().unknown04[2],
    method(ActorReferenceMethods().isClass), method(materialNative0065060c), method(materialReturnZero),
    method(_purecall),method(_purecall),method(_purecall),method(_purecall),method(_purecall),
    method(_purecall),method(_purecall),method(_purecall),method(_purecall),method(_purecall),
    method(_purecall),method(_purecall),method(_purecall),method(_purecall),method(_purecall),
    method(_purecall),method(_purecall),method(_purecall),method(_purecall),method(_purecall),
    method(_purecall),method(_purecall),method(_purecall),method(_purecall),method(_purecall),
    method(_purecall),method(_purecall),method(_purecall)
};
const std::uintptr_t materialDerivedMethods[35] = {
    method(materialNative00650238), ActorReferenceMethods().unknown04[0],
    ActorReferenceMethods().unknown04[1], ActorReferenceMethods().unknown04[2],
    method(ActorReferenceMethods().isClass), method(materialNative0065060c), method(materialReturnZero),
    method(materialNative00651c78),method(materialNative00650614),method(materialNative00652524),
    method(materialNative0065061c),method(materialNative0065062c),method(materialNative00650634),
    method(materialNative00652194),method(materialNative00652224),method(materialNative006522b4),
    method(materialNative00652364),method(materialNative006523f4),method(materialNative00652410),
    method(materialNative0065249c),method(materialNative006524f4),method(materialNative006524f4),
    method(materialNative00652544),method(materialNative0065286c),method(materialNative006529d4),
    method(materialReturnEight),method(materialNative006519b8),method(materialNative006519d4),
    method(materialNative006519f0),method(materialNative00651b1c),method(materialNative00652a64),
    method(materialNative0065064c),method(materialNative00650660),method(materialNative00650674),
    method(materialNative00650808)
};
const std::uintptr_t elementBaseMethods[14] = {
    method(materialNative00665d84), ActorReferenceMethods().unknown04[0],
    ActorReferenceMethods().unknown04[1], ActorReferenceMethods().unknown04[2],
    method(ActorReferenceMethods().isClass),method(materialNative006660f4),method(materialReturnZero),
    method(_purecall),method(_purecall),method(_purecall),method(_purecall),method(_purecall),
    method(_purecall),method(_purecall)
};
const std::uintptr_t elementDerivedMethods[14] = {
    method(materialNative00665de4), ActorReferenceMethods().unknown04[0],
    ActorReferenceMethods().unknown04[1], ActorReferenceMethods().unknown04[2],
    method(ActorReferenceMethods().isClass),method(materialNative006660f4),method(materialReturnZero),
    method(materialNative00667240),method(materialNative00668260),method(materialNative0066a2c0),
    method(materialNative0066a438),method(materialNative0066a50c),
    method(materialNative006660fc),method(materialNative00666108)
};
}

GameShaderMaterialServices::GameShaderMaterialServices(GameFoundationBridge& foundation,
    shaders::ShaderVariantValueRuntime& variants, shaders::ShaderNameRegistry& names,
    resources::ManagedTextureManager& textures, shaders::ShaderStateRuntime& stateBlocks,
    shaders::ShaderGlobalRuntime& globals, shaders::ShaderScriptRuntime& script,
    shaders::ShaderMatrixRuntime& matrices, shaders::RenderElementCache& renderCache,
    dagor_native::dx9::InitializingDriver*& driver, NativeGameShaderElementProfiling profiling) noexcept
    : foundation(foundation), variants(variants), names(names), textures(textures),
      stateBlocks(stateBlocks), globals(globals), script(script), matrices(matrices),
      renderCache(renderCache), driver(driver), profiling(profiling) {}
GameShaderMaterialServices::~GameShaderMaterialServices() { Deactivate(); }
void GameShaderMaterialServices::Activate() {
    if (activeMaterials && activeMaterials != this)
        throw std::logic_error("Another native material owner is active");
    if (activeMaterials == this) return;
    activeMaterials = this;
    inverseWorldViewValidCell=&script.inverseWorldViewValid;
    worldValidCell=&script.worldValid;
    profileBeginCell=&profiling.beginTicks; profileEndCell=&profiling.endTicks;
    profileElapsedCell=&profiling.elapsed; profileDivisorCell=&profiling.divisor;
    profileResetCell=&profiling.reset; profileStartedCell=&profiling.started;
    profileCountCell=&profiling.count; profileModeCell=&profiling.mode;
    profileSelectionsCell=&profiling.selections; materialDriverCell=&driver;
    previousVariantDispatch_=shaders::ActivateShaderVariantStateDispatch(&variants.program);
    shaders::ConnectShaderScriptMatrices(script, matrices);
    shaders::ConnectShaderScriptExecutor(stateBlocks, script);
}
void GameShaderMaterialServices::Deactivate() noexcept {
    if (activeMaterials != this) return;
    shaders::ActivateShaderVariantStateDispatch(previousVariantDispatch_);
    activeMaterials=nullptr;
    inverseWorldViewValidCell=nullptr;worldValidCell=nullptr;materialDriverCell=nullptr;
    profileBeginCell=nullptr;profileEndCell=nullptr;profileElapsedCell=nullptr;
    profileDivisorCell=nullptr;profileResetCell=nullptr;profileStartedCell=nullptr;
    profileCountCell=nullptr;profileModeCell=nullptr;profileSelectionsCell=nullptr;
}
GameShaderMaterialServices& GameShaderMaterialServices::Required() {
    if (!activeMaterials) throw std::logic_error("Canonical native material/element owners are required");
    return *activeMaterials;
}
// Original 00646B18: ECX=name, EAX=existing index or -1, no stack arguments.
// Lifted paint must query the same registry as the loaded shader materials.
// The original-image 00934548 table is not the live shader library's owner.
extern "C" std::int32_t __fastcall lrcHost_00646b18(const char* name) {
    return shaders::FindMaterialShaderName(GameShaderMaterialServices::Required().names, name);
}
__declspec(naked) NativeGameShaderMaterial* __fastcall ConstructGameShaderMaterialAt(
    void*, void*, const shaders::MaterialDescription*) { __asm { jmp materialNative00650ef4 } }
void AddGameShaderMaterialReference(NativeGameShaderMaterial* value) {
    AddActorReference(value ? &value->reference : nullptr);
}
void ReleaseGameShaderMaterial(NativeGameShaderMaterial* value) {
    ReleaseActorReference(value ? &value->reference : nullptr);
}
void AddGameShaderElementReference(NativeGameShaderElement* value) {
    AddActorReference(value ? &value->reference : nullptr);
}
void ReleaseGameShaderElement(NativeGameShaderElement* value) {
    ReleaseActorReference(value ? &value->reference : nullptr);
}
__declspec(naked) NativeScoreString* __fastcall DescribeGameShaderMaterial(
    NativeGameShaderMaterial*, void*, NativeScoreString*) { __asm { jmp materialNative00650674 } }
__declspec(naked) std::uint32_t __fastcall SetGameShaderMaterialInt(
    NativeGameShaderMaterial*, void*, std::int32_t, std::int32_t) { __asm { jmp materialNative00652194 } }
__declspec(naked) std::uint32_t __fastcall SetGameShaderMaterialReal(
    NativeGameShaderMaterial*, void*, std::int32_t, float) { __asm { jmp materialNative00652224 } }
__declspec(naked) std::uint32_t __fastcall SetGameShaderMaterialVector(
    NativeGameShaderMaterial*, void*, std::int32_t,
    const shaders::MaterialStaticValue*) { __asm { jmp materialNative006522b4 } }
__declspec(naked) std::uint32_t __fastcall SetGameShaderMaterialTexture(
    NativeGameShaderMaterial*, void*, std::int32_t, std::int32_t) { __asm { jmp materialNative00652364 } }
__declspec(naked) std::uint32_t __fastcall MatchGameShaderMaterialChannels(
    NativeGameShaderMaterial*, void*, const NativeGameMaterialOverrides*,
    const shaders::ShaderVertexChannel*, std::int32_t) { __asm { jmp materialNative006529d4 } }
__declspec(naked) NativeGameShaderElement* __fastcall AcquireGameShaderMaterialElement(
    NativeGameShaderMaterial*, void*, const NativeGameMaterialOverrides*,
    const void*, NativeGameMaterialElementProgress*) { __asm { jmp materialNative0065286c } }
void RenderNativeGameShaderElement(NativeGameShaderElement* element, std::int32_t firstVertex,
    std::int32_t vertices, std::int32_t firstFace, std::int32_t faces) {
    const auto* methods=reinterpret_cast<const std::uintptr_t*>(element->reference.methods);
    const auto render=reinterpret_cast<void(__thiscall*)(NativeGameShaderElement*,
        std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(methods[9]);
    render(element,firstVertex,vertices,firstFace,faces);
}
void InitializeGameShaderElementProfiling() { materialNative0066a544(); }
}
#include "GameShaderMaterialBridge.lifted_thunks.inc"
