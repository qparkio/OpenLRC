#include "GameGarageVinylSlots.h"
#include "GameTrackStorage.h"

namespace lrc::game {
namespace {
void appendEmptySlot(NativeGarageVinylSlots& table) {
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* slot = static_cast<NativeGarageVinyl*>(allocator->methods->allocate(allocator, 0x14));
    if (slot) {
        try { track_storage::Initialize(slot->name, true); }
        catch (...) { lrc_score_host::releaseAnyMemory(slot); throw; }
        slot->color = 0;
    }
    const auto oldCount = table.count;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(oldCount) + 1u);
    if (table.capacity < required) {
        const auto rounded = static_cast<std::int32_t>(static_cast<std::uint32_t>(oldCount) + 8u) / 8 * 8;
        allocator = table.allocator;
        auto* replacement = static_cast<NativeGarageVinyl**>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(rounded) * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 4, &slot, 8);
            return;
        }
        table.capacity = bytes >> 2;
        table.entries = replacement;
        replacement[table.count] = slot;
    } else table.entries[oldCount] = slot;
    table.count = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
}
struct CopiedString {
    NativeScoreString value;
    explicit CopiedString(const NativeScoreString& source) { track_storage::CopyConstruct(value, source); }
    ~CopiedString() noexcept(false) { track_storage::Release(value); }
};
}
NativeGarageVinylSlots* __fastcall GarageVinylSlots(NativeGarageVinylHolder* holder, void*, std::int32_t part) {
    return holder->parts + part;
}
void __fastcall GetGarageVinylSlot(NativeGarageVinylSlots* slots, void*, std::int32_t index,
    NativeScoreString* name, std::uint32_t* color) {
    if (index < slots->count) {
        auto* slot = slots->entries[index];
        lrc_score_host::assignString(name, track_storage::Text(slot->name));
        *color = slot->color;
    } else {
        lrc_score_host::assignString(name, "");
        *color = 0;
    }
}
void __fastcall SetGarageVinylSlot(NativeGarageVinylSlots* slots, void*, std::int32_t index,
    const NativeScoreString* name, std::uint32_t color) {
    while (slots->count <= index) appendEmptySlot(*slots);
    auto* slot = slots->entries[index];
    lrc_score_host::assignString(&slot->name, track_storage::Text(*name));
    slot->color = color;
}
bool __fastcall MoveGarageVinylSlot(NativeGarageVinylSlots* slots, void*, std::int32_t index,
    std::uint8_t upwards) {
    if (upwards) {
        if (index < 1) return false;
        while (slots->count <= index) appendEmptySlot(*slots);
        ExchangeGarageVinylSlots(slots, nullptr, index, index - 1);
    } else {
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
        while (slots->count <= next) appendEmptySlot(*slots);
        ExchangeGarageVinylSlots(slots, nullptr, index, next);
    }
    return true;
}
void __fastcall ExchangeGarageVinylSlots(NativeGarageVinylSlots* slots, void*, std::int32_t first,
    std::int32_t second) {
    CopiedString saved(slots->entries[first]->name);
    const auto oldColor = slots->entries[first]->color;
    auto* target = slots->entries[first];
    lrc_score_host::assignString(&target->name, track_storage::Text(slots->entries[second]->name));
    slots->entries[first]->color = slots->entries[second]->color;
    target = slots->entries[second];
    lrc_score_host::assignString(&target->name, track_storage::Text(saved.value));
    slots->entries[second]->color = oldColor;
}
}
