#include "GameApplicationStartup.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameTrackStorage.h"
#include <vector>

namespace lrc::game {
namespace {
void destroyGroup(NativeGaragePaletteGroup* group, std::uint32_t flags) { //004ced70
    //Palette resource pointers at+10 are borrowed. The native destructor
    //releases only the captured String allocation and the optional object.
    track_storage::Release(group->name);
    if (flags & 1) GameApplicationStartupServices::Required().foundation.ReleaseAnyMemory(group);
}
void destroyPalette(NativeGaragePalette* palette, std::uint32_t flags) { //004cedec
    if (palette->groups.entries)
        palette->groups.allocator->methods->release(palette->groups.allocator, palette->groups.entries);
    if (flags & 1) GameApplicationStartupServices::Required().foundation.ReleaseAnyMemory(palette);
}
//004cf568..004cf5f8 uses allocator+1c, whose result is boolean. Preserve the
//existing block on capacity success; publishing that boolean as address1 is
//only an unreachable branch in the original's consistent Tab capacity.
void appendPaletteGroup(ScoreNativeTable<NativeGaragePaletteGroup*>& table, NativeGaragePaletteGroup* group) {
    auto at = table.count;
    const auto required = at + 1;
    if (required <= table.capacity) ++table.count;
    else {
        const auto requested = required > table.capacity + 8 ? required : table.capacity + 8;
        auto* previous = table.entries;
        const auto fits = table.allocator->methods->hasCapacity(table.allocator, previous, requested * 4);
        const auto bytes = table.allocator->methods->blockSize(table.allocator, previous);
        if (fits) {
            at = table.count;
            table.capacity = bytes >> 2;
            table.entries = previous;
            ++table.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, 1, 4, &group, 8);
            if (at < 0) return;
        }
    }
    auto* entry = table.entries + at;
    if (entry) *entry = group;
}
struct CopiedResourceName {
    NativeScoreString value;
    explicit CopiedResourceName(const NativeScoreString& source) { track_storage::CopyConstruct(value, source); }
    ~CopiedResourceName() { track_storage::Release(value); }
};
struct ResourceNames {
    ScoreNativeTable<NativeScoreString> values;
    ResourceNames() { values.initialize(lrc_score_host::scoreAllocator); } //direct009b6a30
    ~ResourceNames() { track_storage::ClearStrings(values); }
    void Append(const char* text) {
        NativeScoreString name;
        track_storage::Initialize(name, false);
        try {
            lrc_score_host::assignString(&name, text);
            track_storage::AppendCopy(values, name);
        } catch (...) { track_storage::Release(name); throw; }
        track_storage::Release(name);
    }
};
}

void InitializeNativeGaragePalette() { //004cf330, full instruction graph through004cf82e
    auto& service = GameApplicationStartupServices::Required();
    auto& palette = GameGarageVisualServices::Required().state.palette; //00931bc0, one owner
    if (palette) {
        for (std::int32_t index = 0; index < palette->groups.count; ++index)
            if (auto* group = palette->groups.entries[index]) destroyGroup(group, 1);
        if (palette) destroyPalette(palette, 1);
        palette = nullptr;
    }
    auto* memory = lrc_score_host::temporaryAllocator; //actual direct009b6a38 allocation
    palette = static_cast<NativeGaragePalette*>(memory->methods->allocate(memory, 0x10));
    if (palette) palette->groups.initialize(lrc_score_host::scoreAllocator);

    //006c3524 is the existing catalog owner. Its semantic public API returns
    //strings; this LRC adapter retains the native captured String lifetimes.
    std::vector<std::string> catalogNames;
    service.resources.AppendResourceNames(catalogNames);
    ResourceNames names;
    for (const auto& name : catalogNames) names.Append(name.c_str());
    for (std::int32_t index = 0; index < names.values.count; ++index) {
        CopiedResourceName name(names.values.entries[index]);
        if (service.resources.ClassId(track_storage::Text(name.value)) != 0xe4471768u) continue;
        auto* group = static_cast<NativeGaragePaletteGroup*>(memory->methods->allocate(memory, 0x14));
        if (group) {
            try { track_storage::Initialize(group->name, true); } //direct string allocator, fallback007a7e50
            catch (...) { service.foundation.ReleaseAnyMemory(group); throw; }
        }
        //The original appends the allocation result, including null, before
        //assigning name and acquiring the borrowed color resource.
        appendPaletteGroup(palette->groups, group);
        lrc_score_host::assignString(&group->name, track_storage::Text(name.value));
        group->colors = reinterpret_cast<ScoreNativeTable<NativeGaragePaintPreset>*>(
            service.resources.Acquire(track_storage::Text(name.value), true));
    }
}
}
