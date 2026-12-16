#include "GameLuaMessageFormatting.h"

namespace dagor::script {

void formatAndDiscardGameLuaMessage(
    lrc::foundation::ContainerAllocator*& currentStrings,
    lrc::foundation::FormatWorkspace& workspace,
    GameLuaStringAllocatorResolver resolver,
    const char* format,
    lrc::foundation::FormatArguments32 arguments) {
    auto* capturedAllocator = currentStrings;
    if (!capturedAllocator) {
        capturedAllocator = resolver.resolve(resolver.context);
    }

    // The native temporary starts with capacity/count/data all zero. Therefore
    // its allocator-change copy branch has no live data to move. The fallback
    // allocator is captured locally; the current global slot is not assigned.
    lrc::foundation::StringBuffer temporary(*capturedAllocator);
    lrc::foundation::VStringPrintf(temporary, workspace, 200, format, arguments);
}

} // namespace dagor::script
