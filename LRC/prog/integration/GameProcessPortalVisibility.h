#pragma once
#include "GamePortalVisibility.h"
#include <memory>

namespace lrc::game {
//Owns the original portal registry009a1590, borrowing the one renderer,
//camera, material table and Foundation. This is independent of publishing
//the full ShaderScene/world; it reads the actual PVIS payload through006b06b4.
class GameProcessPortalVisibility final {
public:
    GameProcessPortalVisibility(GameProcessFoundation&, GamePhysicalMaterialViews&,
        const dagor_native::shaders::ShaderAffineMatrix& rendererIdentity,
        NativeGameCamera&, NativeGameRenderModules&,
        dagor_native::dx9::InitializingDriver*&,
        console::ConsoleDisplayState&, console::ConsoleFormatApi);
    ~GameProcessPortalVisibility();
    GameProcessPortalVisibility(const GameProcessPortalVisibility&) = delete;
    GameProcessPortalVisibility& operator=(const GameProcessPortalVisibility&) = delete;
    void Activate(); //actual006b6fb8 CRT storage, nine captured Tab exits
    void Shutdown(); //006ab704; captured arrays remain until native process exits
    NativeGamePortalComplex* Load(foundation::FileInput&); //actual006b06b4, current block
    GamePortalVisibilityServices& Services() noexcept;
    NativeGamePortalVisibilityStorage& Storage() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
