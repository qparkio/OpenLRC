#include "GameLocalizationBridge.h"
#include <cstring>

namespace lrc::game {
const NativeGameLocalizationEntry* GameLocalizationBridge::Find(const char* key) const {
    // Native startup must initialize table_; 00698f84 dereferences it directly.
    const auto* table = table_;
    const auto count = table->count;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto* entry = table->entries + index;
        if (entry->key && std::strcmp(entry->key, key) == 0) return entry;
    }
    return nullptr;
}

const char* GameLocalizationBridge::EntryText(const NativeGameLocalizationEntry* entry) noexcept {
    // A found entry's text may itself be null. Only a missing entry uses "".
    return entry ? entry->text : "";
}
}
