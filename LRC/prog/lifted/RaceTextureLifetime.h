#pragma once
#include "game/GameCarPlayerClasses.h"
#include "game/ScoreNativeStorage.h"
#include "integration/GameState.h"
#include <cstdio>
#include <stdexcept>

// The engine's ManagedTextureVariant uses a different C++ factory layout.
// Native entries have two adjacent 40-byte variants with slot +8 for release.
namespace {
namespace race_textures {
struct Variant {
    unsigned char strict, padding[3];
    void*** factory;
    void* texture;
    int refs;
    ScoreNativeTable<char> name;
    int id, type;
    void release() {
        if (id == -1 || !texture) return;
        refs = refs > 0 ? refs - 1 : -1;
        if (!refs && factory) {
            using Release = void (__thiscall*)(void*, void*, int, int);
            reinterpret_cast<Release>((*factory)[2])(factory, texture, id, type);
            texture = nullptr;
        }
    }
    void close() {
        if (strict && refs) {
            const char* label = type == 0 ? "MTTT_NONE" : type == 1 ? "MTTT_EMBM" : "<unknown>";
            const char* text = name.count > 0 && name.entries ? name.entries : "";
            char message[512];
            std::snprintf(message, sizeof(message),
                "Texture %d '%s' (%s) has %d references at shutdown (%s)",
                id, text, label, refs, texture ? "still loaded" : "missing base texture");
            throw std::runtime_error(message);
        }
        name.release();
    }
};
struct Entry {
    ScoreNativeTable<char> name;
    Variant variants[2];
};
static_assert(sizeof(Variant) == 0x28 && offsetof(Entry, variants) == 0x10);
using Registry = ScoreNativeTable<Entry*>;
inline Registry& table() { return raceEditor.get<Registry, 8>(); }
void __cdecl shutdown() {
    auto& registry = table();
    for (int i = 0; i < registry.count; ++i) {
        auto* entry = registry.entries[i];
        if (!entry) continue;
        entry->variants[1].close();
        entry->variants[0].close();
        entry->name.release();
        lrc_score_host::releaseAnyMemory(entry);
    }
    registry.release();
}
Registry& registry() {
    auto& flags = raceEditor.get<unsigned char>();
    if (!(flags & 1)) {
        flags |= 1;
        table().initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
        auto& exits = lrc::game::GameCarPlayerClassServices::Required().exits;
        exits.add(exits.context, [](void*) { shutdown(); }, nullptr);
    }
    return table();
}
} // namespace race_textures

void __fastcall releaseRaceTexture(const char*, int, int id, int variant) {
    auto& list = race_textures::registry();
    if (id < 0 || id >= list.count || variant < 0 || variant >= 2) return;
    if (auto* entry = list.entries[id]) entry->variants[variant].release();
}
} // namespace
