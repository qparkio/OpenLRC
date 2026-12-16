#include "GameShopSettingsLua.h"
#include "GameShopLua.h"
#include "GameInputShortcuts.h"
#include "GameStartupSettings.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/LadaGameMode.h"
#include "ScriptSys/ScriptRuntime.h"
#include <stdexcept>

namespace lrc::game {
namespace { GameShopSettingsLuaServices* activeSettings = nullptr; }
GameShopSettingsLuaServices::GameShopSettingsLuaServices(GameIniFiles& readers,
    foundation::IniWriterFiles& writers, console::ConsoleDisplayState& console,
    NativeScoreString& defaultInputFile, std::uint32_t& restartMask) noexcept
    : readers(readers), writers(writers), console(console), defaultInputFile(defaultInputFile),
      restartMask(restartMask) {}
GameShopSettingsLuaServices::~GameShopSettingsLuaServices() { Deactivate(); }
void GameShopSettingsLuaServices::Activate() { activeSettings = this; }
void GameShopSettingsLuaServices::Deactivate() noexcept { if (activeSettings == this) activeSettings = nullptr; }
GameShopSettingsLuaServices& GameShopSettingsLuaServices::Required() {
    if (!activeSettings) throw std::logic_error("Shop settings Lua services are not composed");
    return *activeSettings;
}
namespace GameShopLua {
int shop_resetHotkeys(lua_State*) { //0052958c
    auto& owner = GameShopSettingsLuaServices::Required();
    const auto* file = track_storage::Text(owner.defaultInputFile); //005c8eec
    foundation::DataBlock defaults;
    LoadGameDataBlockFile(defaults, file);
    console::WriteConsoleText(owner.console, "hotkeys reset"); //0067c0f0
    LoadGameInputShortcuts(defaults);
    return 0;
}
int shop_isSoundOn(lua_State* state) { //00529608
    const bool fromSettings = lua_gettop(state) > 0 ? lua_toboolean(state, 1) != 0 : true;
    if (fromSettings) {
        foundation::IniReader reader;
        LoadSettingsSection(reader, GameShopSettingsLuaServices::Required().readers, "sound");
        lua_pushboolean(state, ReadSoundEnabled(reader));
    } else lua_pushboolean(state, GameModeServices::Required().state.audioSystem != nullptr);
    return 1;
}
int shop_enableSound(lua_State* state) { //005296cc
    const auto enabled = lua_toboolean(state, 1) != 0;
    auto& owner = GameShopSettingsLuaServices::Required();
    foundation::IniWriter writer(owner.writers); //00799d20, destructor follows restart request
    writer.Open("settings.ini");
    writer.SelectSection("sound");
    writer.SetBool("sound_enable", enabled);
    writer.Close(true);
    owner.restartMask |= 0x80000002u; //007a2fd4, canonical Engine word
    return 0;
}
}
}
