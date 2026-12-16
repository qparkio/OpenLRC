#include "GameLuaStringCleanup.h"

namespace dagor::script {
namespace {
void releaseStringRecord(GameLuaStringRecord record) {
    auto* data = record.storage.data;
    if (data) {
        auto* allocator = record.capturedAllocator;
        allocator->release(allocator->context, data);
    }
}
}

void releaseGameLuaFallbackPrefix(GameLuaStringRecord record) {
    releaseStringRecord(record);
}

void releaseGameLuaCurrentDirectory(GameLuaStringRecord record) {
    releaseStringRecord(record);
}

} // namespace dagor::script
