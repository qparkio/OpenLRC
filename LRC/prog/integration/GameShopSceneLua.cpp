#include "GameShopLua.h"
#include "game/GameTrackStorage.h"
#include "game/LadaGameMode.h"
#include "gui/GameMenuScene.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game::GameShopLua {
int shop_sceneEvent(lua_State* state) { //0052d1e8, schedules the existing MenuScene
    const auto* name = lua_tostring(state, 1);
    auto& owner = GameMenuSceneServices::Required().state;
    auto& scene = owner.scene;
    if (_stricmp(track_storage::Text(scene.displayedMenu), name) == 0) return 0;
    lrc_score_host::assignString(&scene.requestedMenu, name);
    scene.fadeOut = owner.fadeTime;
    if (_stricmp(track_storage::Text(scene.requestedMenu), "Advertisment") != 0) {
        scene.flashEnabled = 0;
        return 0;
    }
    scene.flashEnabled = 1;
    auto& word = GameModeServices::Required().state.random;
    word = word * 0x41c64e6du + 0x3039u;
    const auto random = static_cast<std::int32_t>((word >> 16) & 0x7fffu);
    const float scale = 0.000030517578125f; //008fc5b0, exact2^-15
    const auto* minimum = &owner.flashMinimum;
    const auto* maximum = &owner.flashMaximum;
    auto* destination = &scene.flash;
    __asm {
        fild random
        fmul scale
        mov eax, minimum
        fld dword ptr [eax]
        mov eax, maximum
        fld dword ptr [eax]
        fsub st(0), st(1)
        fmulp st(2), st(0)
        faddp st(1), st(0)
        mov eax, destination
        fstp dword ptr [eax]
    }
    return 0;
}
}
