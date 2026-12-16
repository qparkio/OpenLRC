#include "game/GameVehicleFactory.h"
#include "GameLiftedResources.h"
#include "GameFoundationBridge.h"
#include "GameState.h"
#include "recovery/game_resources.h"
#include "recovery/managed_textures.h"

namespace {
lrc::resources::ManagedTextureManager* managedTextures = nullptr;
lrc::resources::ManagedTextureFactory* placeholderFactory = nullptr;
lrc::resources::GameResources& catalog() {
    return lrc::game::GameVehicleFactory::Required().Resources();
}
}

namespace lrc::game {
void BindLiftedManagedTextures(resources::ManagedTextureManager& manager, resources::ManagedTextureFactory& factory) {
    if (managedTextures && (managedTextures != &manager || placeholderFactory != &factory))
        throw std::logic_error("Lifted textures must use the canonical process manager and placeholder factory");
    managedTextures = &manager;
    placeholderFactory = &factory;
}
}

//0068DFB4: source file/line in ECX/EDX, name/factory on the stack, RET 8.
//The original static009A2280 denotes the placeholder factory. Its recovered
//C++ owner has a semantic vtable; never call the raw image's empty object.
extern "C" std::int32_t __fastcall lrcRegisterManagedTexture(const char* source, std::int32_t line,
    const char* name, const void* nativeFactory) {
    if (!managedTextures) throw std::logic_error("Lifted managed texture owners are not bound");
    lrc::resources::ManagedTextureFactory* factory = nullptr;
    if (nativeFactory) {
        if (nativeFactory != &raceProjection.get<std::uint32_t, 0x300>())
            throw std::logic_error("Lifted managed texture factory has no canonical binding");
        factory = placeholderFactory;
    }
    if (source) lrc::game::GameFoundationBridge::Required().Diagnostics().SetContext(source, line);
    return lrc::resources::RegisterManagedTextureName(*managedTextures, name, factory);
}

// Original resource APIs receive their arguments in ECX/EDX. All operations
// use the catalog and factories that already loaded the shipped GRP resources.
// Returning a native resource handle retains the factory's real acquisition.
extern "C" void* __fastcall lrcResourceAcquireName(const char* name, std::uint8_t fatalOnMissing) {
    return reinterpret_cast<void*>(catalog().Acquire(name, fatalOnMissing != 0));
}
extern "C" std::int32_t __fastcall lrcResourceId(const char* name) {
    return catalog().ResourceId(name);
}
extern "C" void* __fastcall lrcResourceAcquireId(std::int32_t id) {
    return reinterpret_cast<void*>(catalog().Acquire(id));
}
extern "C" void __fastcall lrcResourceRelease(void* handle) {
    catalog().Release(reinterpret_cast<lrc::resources::ResourceHandle>(handle));
}
extern "C" void __fastcall lrcResourceReleaseId(std::int32_t id) {
    catalog().ReleaseId(id);
}
