#pragma once
#include "GameIniFiles.h"
#include <cstdint>

namespace lrc::game {
// Borrowed view of the native lazy INI owner. The semantic Engine IniReader
// is connected through its owner; it is never overlaid on the native bytes.
struct GameLazyIniConfiguration {
    const char*& filename; //+00
    std::uint8_t& loaded; //+04
    foundation::IniReader& reader; //+08
};
std::uint8_t LoadGameLazyIniConfiguration(GameLazyIniConfiguration&, GameIniFiles&); //006df378
}
