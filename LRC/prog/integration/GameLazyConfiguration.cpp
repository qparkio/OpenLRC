#include "GameLazyConfiguration.h"
#include "game/GamePlayerCar.h"

namespace lrc::game {
std::uint8_t LoadGameLazyConfiguration(GameLazyConfiguration& configuration) {
    if (configuration.loaded) return 1;
    const auto loaded = LoadGameDataBlockFile(configuration.block, configuration.filename);
    configuration.loaded = static_cast<std::uint8_t>(loaded);
    return static_cast<std::uint8_t>(loaded);
}
}
