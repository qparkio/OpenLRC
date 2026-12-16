#pragma once
#include "recovery/foundation_datablock.h"

namespace lrc::game {
// Borrowed view of the native006df270 owner: filename+00, loaded+04 and the
// inline DataBlock+08. The existing semantic Engine DataBlock is supplied by
// its startup adapter; no native0x30 overlay is placed over a host C++ object.
struct GameLazyConfiguration {
    const char*& filename;
    std::uint8_t& loaded;
    foundation::DataBlock& block;
};
std::uint8_t LoadGameLazyConfiguration(GameLazyConfiguration&); //006df270
}
