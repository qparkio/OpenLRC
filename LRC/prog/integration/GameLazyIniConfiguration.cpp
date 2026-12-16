#include "GameLazyIniConfiguration.h"

namespace lrc::game {
std::uint8_t LoadGameLazyIniConfiguration(GameLazyIniConfiguration& configuration,
    GameIniFiles& files) {
    if (configuration.loaded) return 1;
    const auto loaded = configuration.reader.LoadFile(configuration.filename, files, true);
    configuration.loaded = static_cast<std::uint8_t>(loaded);
    if (!loaded) return 0;
    configuration.reader.LoadIncludes(files);
    return configuration.loaded; //the include loader is called after publication
}
}
