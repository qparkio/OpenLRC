#pragma once

#include "game/ScoreNativeStorage.h"

namespace lrc::game {
class GameFoundationBridge;
}
namespace lrc::foundation { class IniReader; }
namespace lrc::game {

struct NativeGameLocalizationEntry {
    const char* key;
    const char* text;
};
using NativeGameLocalizationTable = ScoreNativeTable<NativeGameLocalizationEntry>;

// The simple localization table at 009a14fc differs from the Engine's
// recovered Catalog owner. Borrow the actual table global supplied by startup.
class GameLocalizationBridge {
public:
    explicit GameLocalizationBridge(NativeGameLocalizationTable*& table) noexcept : table_(table) {}
    const NativeGameLocalizationEntry* Find(const char*) const; // 00698f84
    static const char* EntryText(const NativeGameLocalizationEntry*) noexcept; // 0069900c
    const char* Lookup(const char* key) const { return EntryText(Find(key)); }
    std::uint32_t Load(const foundation::IniReader&, GameFoundationBridge&); //0069901c
private:
    NativeGameLocalizationTable*& table_;
};

static_assert(sizeof(NativeGameLocalizationEntry) == 8);
}
