#include "GameProcessCubemap.h"
#include "GameProcessFoundation.h"
#include <stdexcept>

namespace lrc::game {

struct GameProcessCubemap::Storage {
    static Storage* canonicalActive;
    NativeGameCubemap* owner = nullptr; //0093194C BSS, process-resident lazy singleton
    std::uint8_t debug = 0; //00931970 BSS
    std::uint32_t instances = 0; //00931974 BSS; actual constructor/destructor own this
    float visibleScale = 1.0f; //0092B598 initial3F800000
    float visibleRange = 1.0e10f; //0092B59C initial501502F9
    GameLazyIniConfiguration configuration; //same factory filename/loaded/reader
    GameCubemapServices services;
    bool active = false, retired = false;

    Storage(GameProcessFoundation& process, GameLazyIniConfiguration ini,
        dagor_native::dx9::InitializingDriver*& driver, NativeGameCamera& camera,
        dagor_native::dx9::MatrixTransform& world, float& coefficient,
        NativeGameHdrTextureOwner*& hdr, resources::ManagedTextureManager& textures,
        dagor_native::shaders::ShaderGlobalRuntime& globals,
        dagor_native::shaders::ShaderNameRegistry& names, NativeScoreRoadRegistry& roads,
        gui::ScreenLog& log)
        : configuration(ini), services({owner, debug, instances, configuration, driver,
            camera, world, visibleScale, visibleRange, coefficient, hdr},
            process.Bridge(), process.IniFiles(), textures, globals, names, roads, log) {}

    ~Storage() {
        //Original004C57C8 is process-resident, with no registered CRT deletion.
        //Its0xB0 constructor does not initialize all texture fields. Do not
        //invent a cold destructor/scene release or delete a half-ready object.
        services.Deactivate();
        if (canonicalActive == this) canonicalActive = nullptr;
    }
};
GameProcessCubemap::Storage* GameProcessCubemap::Storage::canonicalActive = nullptr;

GameProcessCubemap::GameProcessCubemap(GameProcessFoundation& process,
    GameLazyIniConfiguration ini, dagor_native::dx9::InitializingDriver*& driver,
    NativeGameCamera& camera, dagor_native::dx9::MatrixTransform& world,
    float& coefficient, NativeGameHdrTextureOwner*& hdr,
    resources::ManagedTextureManager& textures,
    dagor_native::shaders::ShaderGlobalRuntime& globals,
    dagor_native::shaders::ShaderNameRegistry& names, NativeScoreRoadRegistry& roads,
    gui::ScreenLog& log)
    : storage_(std::make_unique<Storage>(process, ini, driver, camera, world,
        coefficient, hdr, textures, globals, names, roads, log)) {}
GameProcessCubemap::~GameProcessCubemap() = default;
void GameProcessCubemap::Activate() {
    auto& value = *storage_;
    if (value.retired) throw std::logic_error("Native cold cubemap service has already been retired");
    if (Storage::canonicalActive && Storage::canonicalActive != &value)
        throw std::logic_error("Another canonical CubTex service is already active");
    value.services.Activate();
    value.active = true;
    Storage::canonicalActive = &value;
}
void GameProcessCubemap::Shutdown() {
    auto& value = *storage_;
    if (value.retired) return;
    if (value.owner && !value.services.sceneTexturesInitialized)
        throw std::logic_error("CubTex was constructed before a genuine full-scene initialization/release lifetime was bound");
    if (value.owner && (value.owner->currentTexture || value.owner->dynamicTexture || value.owner->staticTexture))
        throw std::logic_error("Release the scene's CubTex textures before retiring its process binding");
    //004C57C8 retains the singleton across scene releases. Its surviving
    //instance is valid after004C5618 releases all textures; it has no CRT
    //deleting destructor. Retire the binding without inventing deletion.
    value.services.Deactivate();
    value.active = false;
    value.retired = true;
    if (Storage::canonicalActive == &value) Storage::canonicalActive = nullptr;
}
bool GameProcessCubemap::Active() const noexcept {
    return storage_->active && !storage_->retired && Storage::canonicalActive == storage_.get();
}
GameCubemapServices& GameProcessCubemap::Services() { Activate(); return storage_->services; }
NativeGameCubemapState GameProcessCubemap::State() { Activate(); return storage_->services.state; }
}
