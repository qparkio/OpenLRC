#include "GameProcessPortalVisibility.h"
#include "game/GamePhysicalMaterialViews.h"
#include <stdexcept>

namespace lrc::game {
struct GameProcessPortalVisibility::State {
    NativeGamePortalVisibilityStorage storage{}; //009a1590..009a1693, PE BSS
    std::uint32_t meshOrder = 1; //0092d244, verified original PE DWORD
    GamePortalVisibilityServices services;
    bool active = false, initialized = false;
    State(GameProcessFoundation& process, GamePhysicalMaterialViews& materials,
        const dagor_native::shaders::ShaderAffineMatrix& identity, NativeGameCamera& camera,
        NativeGameRenderModules& modules, dagor_native::dx9::InitializingDriver*& driver,
        console::ConsoleDisplayState& console, console::ConsoleFormatApi formatting)
        : services({storage, meshOrder, identity, camera, modules, driver},
            process, console, formatting, materials) {}
};
GameProcessPortalVisibility::GameProcessPortalVisibility(GameProcessFoundation& process,
    GamePhysicalMaterialViews& materials, const dagor_native::shaders::ShaderAffineMatrix& identity,
    NativeGameCamera& camera, NativeGameRenderModules& modules,
    dagor_native::dx9::InitializingDriver*& driver, console::ConsoleDisplayState& console,
    console::ConsoleFormatApi formatting)
    : state_(std::make_unique<State>(process, materials, identity, camera,
        modules, driver, console, formatting)) {}
GameProcessPortalVisibility::~GameProcessPortalVisibility() = default;
void GameProcessPortalVisibility::Activate() {
    auto& state = *state_;
    if(state.active) return;
    (void)state.services.process.Bridge().RequiredScoreAllocator();
    state.services.Activate();
    //The relocated table at+f0 must be written by the recovered CRT body;
    //the original EXE's absolute009fb9a0 is not a rebuilt-process pointer.
    InitializeGamePortalVisibilityStorage();
    state.active = state.initialized = true;
}
void GameProcessPortalVisibility::Shutdown() {
    if(!state_->initialized) return;
    ClearGamePortalVisibility();
    state_->initialized = false;
    //Keep the canonical services/storage alive for all nine native exits.
}
NativeGamePortalComplex* GameProcessPortalVisibility::Load(foundation::FileInput& input) {
    if(!state_->initialized)
        throw std::logic_error("Native portal storage must be initialized before loading PVIS");
    return LoadGamePortalVisibility(input);
}
GamePortalVisibilityServices& GameProcessPortalVisibility::Services() noexcept { return state_->services; }
NativeGamePortalVisibilityStorage& GameProcessPortalVisibility::Storage() noexcept { return state_->storage; }
}
