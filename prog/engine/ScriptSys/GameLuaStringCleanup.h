#pragma once
#include "../recovery/foundation_containers.h"

namespace dagor::script {

// Semantic view of one process String record. This is not a native global
// overlay. Storage and captured allocator must refer to the same owning record.
struct GameLuaStringRecord {
    lrc::foundation::RawStorage& storage;
    lrc::foundation::ContainerAllocator*& capturedAllocator;
};

// Native shutdown callbacks release nonnull data without resetting any field.
// The caller owns shutdown ordering; these must not follow another destruction
// of the same record. Callback exceptions are not a native MSVC ABI adapter.
void releaseGameLuaFallbackPrefix(GameLuaStringRecord); // 00619A70..00619ACE
void releaseGameLuaCurrentDirectory(GameLuaStringRecord); // 00619AD0..00619B2E

} // namespace dagor::script
