#include "GameMenuController.h"
#include "GameMenuGuiServices.h"
#include "GameMenuRegistrars.h"
#include "GameMinimapVisual.h"
#include "game/LadaGameMode.h"
#include "game/GameTrackStorage.h"
#include "integration/GameSavedProfilesLua.h"
#include "integration/GameGaragePaletteLua.h"
#include "integration/GameUserPreferencesLua.h"
#include "integration/GameReplayLua.h"

namespace lrc::game {
void RegisterMenu(NativeMenuController& controller) { //0052d3ec
    auto& gui = GameMenuGuiServices::Required();
    auto* root = gui.CreateRoot(); //defaultAllocator, native allocation1ac
    controller.root = root;
    root->geometry.width.parentWidthPercent = 100.0f; //+c0
    root->geometry.height.parentHeightPercent = 100.0f; //+ec
    gui.AttachRoot(*root);
    controller.methods->load(&controller, "scripts/luasys/gui.lua");
    gui.PushRoot(controller.lua, controller.root);
    RegisterGameGuiLua(controller.lua);
    RegisterSavedProfilesLua(controller.lua);
    RegisterMultiplayerLua(controller.lua);
    RegisterReplayLua(controller.lua); //00512044, table replay
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->current(mode) == 1) {
        RegisterUserPreferencesLua(controller.lua);
        RegisterHudLua(controller.lua);
    } else {
        RegisterShopLua(controller.lua);
        RegisterJoystickLua(controller.lua);
    }
    RegisterGuiVideoPlayerLua(controller.lua);
    RegisterUserPreferencesLuaClass(controller.lua);
    controller.methods->load(&controller, track_storage::Text(controller.filename));
    RegisterGaragePaletteLua(controller.lua);
    RegisterMinimapVisualLua(controller.lua, gui::guiVisualLuaContext(controller.lua));
}
void RegisterGameMenuScript(NativeMenuController& controller) {
    RegisterMenu(controller);
}
}
