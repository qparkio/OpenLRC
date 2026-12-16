#include "GameLuaStringStartup.h"

namespace dagor::script {
namespace {
void releasePrefix(void* context) {
    auto& globals = *static_cast<GameLuaStringGlobals*>(context);
    releaseGameLuaFallbackPrefix({globals.fallbackPrefix, globals.fallbackAllocator});
}

void releaseDirectory(void* context) {
    auto& globals = *static_cast<GameLuaStringGlobals*>(context);
    releaseGameLuaCurrentDirectory({globals.currentDirectory, globals.directoryAllocator});
}
}

void initializeGameLuaStringGlobals(GameLuaStringGlobals& globals,
    lrc::foundation::ContainerAllocator*& currentStrings,
    GameLuaLifetimeRegistration registration) {
    globals.unattributedWord0093450C = 0;
    globals.unattributedWord00934510 = 1;
    globals.unattributedWord009344F4 = 0;

    globals.fallbackPrefix = {};
    globals.fallbackAllocator = currentStrings;
    lrc::foundation::AssignStringStorage(globals.fallbackPrefix,
        *globals.fallbackAllocator, "scripts/LuaSys/");
    registration.registerCallback(registration.context, 0x00619A70,
        releasePrefix, &globals);

    // Registration can change the current allocator; native captures it again.
    globals.currentDirectory = {};
    globals.directoryAllocator = currentStrings;
    lrc::foundation::AssignStringStorage(globals.currentDirectory,
        *globals.directoryAllocator, "");
    registration.registerCallback(registration.context, 0x00619AD0,
        releaseDirectory, &globals);
}

} // namespace dagor::script
