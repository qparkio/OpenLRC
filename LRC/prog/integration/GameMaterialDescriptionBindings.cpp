#include "GameMaterialDescriptionBindings.h"
#include "GameShaderMaterialBridge.h"
#include "../GamePostFXNativeDependencies.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GameVehicleNativeException.h"
#include "game/scoreholder_native.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameMaterialDescriptionServices* activeMaterialDescriptions;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
std::int32_t __fastcall descriptorRegisterTexture(std::uint32_t token, std::uint32_t option) {
    return resources::RegisterManagedTextureToken(
        GameMaterialDescriptionServices::Required().textures, token, option != 0);
}
std::int32_t __fastcall descriptorAppendString(NativeScoreString* value, void*, const char* text) {
    return lrc_score_host::appendString(value, text);
}
void __fastcall descriptorReleaseString(const NativeScoreString* value) {
    //0044301c/00402470 free through the captured allocator and leave the
    //native header untouched. The FH3 state prevents a second release.
    if (value->characters) value->allocator->methods->release(value->allocator, value->characters);
}
std::int32_t __cdecl descriptorCompare(const char* first, const char* second) {
    return std::strcmp(first, second);
}
struct DescriptorStaticStorage {
    dagor_native::shaders::MaterialStaticValue* data;
    std::int32_t count;
};
void __fastcall descriptorReleaseStaticStorage(DescriptorStaticStorage* storage) {
    if (storage->data) {
        auto* allocator = lrc_score_host::scoreAllocator;
        allocator->methods->release(allocator, storage->data);
    }
    storage->data = nullptr;
    storage->count = 0;
}
void __fastcall descriptorDestroy(dagor_native::shaders::MaterialDescription* description) {
    if (description->staticValues) {
        auto* allocator = lrc_score_host::scoreAllocator;
        allocator->methods->release(allocator, description->staticValues);
    }
    description->staticValues = nullptr;
    description->staticValueCount = 0;
}
void __fastcall descriptorFreeAny(void* storage) {
    GameMaterialDescriptionServices::Required().foundation.ReleaseAnyMemory(storage);
}
extern "C" {
void __cdecl lrcMaterialDescriptionHandler00652ad8();
void __cdecl lrcMaterialDescriptionHandler00650dd4();
}
#include "GameMaterialDescriptionBodies.inc"
#include "GameMaterialDescriptionUnwindActions.inc"
#include "GameMaterialDescriptionUnwindInfo.inc"
}
GameMaterialDescriptionServices::~GameMaterialDescriptionServices() { Deactivate(); }
void GameMaterialDescriptionServices::Activate() {
    if (activeMaterialDescriptions && activeMaterialDescriptions != this)
        throw std::logic_error("Another material-description owner is active");
    activeMaterialDescriptions = this;
}
void GameMaterialDescriptionServices::Deactivate() noexcept {
    if (activeMaterialDescriptions == this) activeMaterialDescriptions = nullptr;
}
GameMaterialDescriptionServices& GameMaterialDescriptionServices::Required() {
    if (!activeMaterialDescriptions) throw std::logic_error("Canonical material-description owners are required");
    return *activeMaterialDescriptions;
}
__declspec(naked) void __fastcall ConstructGameMaterialDescription(
    dagor_native::shaders::MaterialDescription*, void*,
    dagor_native::shaders::MaterialShaderClass*, NativeGameMaterialSource*, std::uint8_t) {
    __asm { jmp descriptorNative00652ad8 }
}
dagor_native::shaders::MaterialShaderClass* __fastcall FindGameMaterialShaderClass(const char* name) {
    return dagor_native::shaders::FindMaterialShaderClass(
        GameMaterialDescriptionServices::Required().classes, name);
}
__declspec(naked) NativeGameShaderMaterial* __fastcall CreateGameShaderMaterial(
    NativeGameMaterialSource*, std::uint8_t) {
    __asm { jmp descriptorNative00650dd4 }
}
namespace postfx_native_bindings {
__declspec(naked) void postfxDependency00650dd4() { __asm { jmp CreateGameShaderMaterial } }
}
}
#include "GameMaterialDescriptionBindings.lifted_thunks.inc"
