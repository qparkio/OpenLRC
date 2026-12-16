#pragma once
#include "../recovery/foundation_string_format.h"

namespace dagor::script {

// Supplied semantic counterpart of 007A7E50 when current Strings is null.
// A valid allocator is required; no default success or allocator substitution.
struct GameLuaStringAllocatorResolver {
    void* context;
    lrc::foundation::ContainerAllocator* (*resolve)(void*);
};

// 0061A4A8..0061A5BB. Native ECX carries an unused Lua state, EDX carries
// format, and the single callee-popped stack word carries Win32 va_list.
// FormatArguments32 is that explicit argument view; no portable va_list cast.
// The body formats a local String with initial size 200, then destroys it.
// It neither modifies a Lua stack nor calls an error or output sink.
void formatAndDiscardGameLuaMessage(
    lrc::foundation::ContainerAllocator*& currentStrings,
    lrc::foundation::FormatWorkspace& workspace,
    GameLuaStringAllocatorResolver resolver,
    const char* format,
    lrc::foundation::FormatArguments32 arguments);

} // namespace dagor::script
