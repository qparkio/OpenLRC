#include "GameStartupSettings.h"

namespace lrc::game {
namespace {

// 007ce5cd is the original _stricmp. The initial C-locale ASCII comparison
// agrees with the existing Foundation INI names/boolean-token comparison.
bool EqualAscii(const char* first, const char* second) noexcept {
    if (!first || !second) return false;
    for (;;) {
        auto a = static_cast<unsigned char>(*first++);
        auto b = static_cast<unsigned char>(*second++);
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (b >= 'A' && b <= 'Z') b += 'a' - 'A';
        if (a != b) return false;
        if (!a) return true;
    }
}

} // namespace

bool LoadSettingsSection(foundation::IniReader& reader, GameIniFiles& files,
                         const char* section) {
    return reader.LoadFileAndSelect("settings.ini", section, files);
}

bool ReadSoundEnabled(const foundation::IniReader& reader) {
    // 004352fb..00435305: GetBool(sound_enable, 1), then early return if false.
    return reader.GetBool("sound_enable", true);
}

std::uint32_t ReadSoundHardwareMode(const foundation::IniReader& reader) {
    // 00435359..00435378: GetBool(use_hardware, 0) -> 0x20 / 0x40.
    return reader.GetBool("use_hardware", false) ? 0x20u : 0x40u;
}

const char* ReadSceneName(const foundation::IniReader& reader) {
    // 00435783..0043578d and 00437490..0043749a: GetString(scene, nullptr).
    return reader.GetString("scene", nullptr);
}

const char* ReadStartupModeName(const foundation::IniReader& reader) {
    // 004e1b8f..004e1b9c: literal 009ce0ec is MainMenu, key 009ce0e0.
    return reader.GetString("start_mode", "MainMenu");
}

StartupMode DecodeStartupMode(const char* ownedName) noexcept {
    // 004e1c38..004e1cce starts with 1, then compares the owned String.
    // Do not apply the missing-key MainMenu default a second time here.
    if (EqualAscii(ownedName, "MainMenu")) return StartupMode::MainMenu;
    if (EqualAscii(ownedName, "NewGame")) return StartupMode::NewGame;
    if (EqualAscii(ownedName, "Continue")) return StartupMode::Continue;
    return StartupMode::Game;
}

std::int32_t ReadCarDetail(const foundation::IniReader& reader) {
    // 004036d7..004036e7: GetInt(cardetail, 1), unlike Launcher default 0.
    return reader.GetInt("cardetail", 1);
}

bool ReadLowCarTexture(const foundation::IniReader& reader) {
    // 0041effd..0041f022: nullptr default; compare literal 009bf198 (low).
    return EqualAscii(reader.GetString("cartexquality", nullptr), "low");
}

bool ReadCarDxt(const foundation::IniReader& reader, bool current) {
    // 0041f029..0041f048 passes the current byte 0092a600 as fallback and
    // normalizes GetBool's result before storing it back into that owner.
    return reader.GetBool("car_dxt", current);
}

} // namespace lrc::game
