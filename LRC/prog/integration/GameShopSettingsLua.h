#pragma once
#include "GameIniFiles.h"
#include "game/scoreholder_native.h"
#include "recovery/foundation_ini_writer.h"
#include "core/ConsoleDisplay.h"

namespace lrc::game {
class GameShopSettingsLuaServices {
public:
    GameShopSettingsLuaServices(GameIniFiles&, foundation::IniWriterFiles&,
        console::ConsoleDisplayState&, NativeScoreString& defaultInputFile,
        std::uint32_t& restartMask) noexcept;
    ~GameShopSettingsLuaServices();
    void Activate();
    void Deactivate() noexcept;
    static GameShopSettingsLuaServices& Required();
    GameIniFiles& readers;
    foundation::IniWriterFiles& writers;
    console::ConsoleDisplayState& console;
    NativeScoreString& defaultInputFile; //0093342c, actual String read by005c8eec
    std::uint32_t& restartMask; //009b6410, existing Engine application restart word
};
}
