#include "GameShopLua.h"
#include "GameLuaNumbers.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameGarageVinylSlots.h"
#include "game/GameTrackStorage.h"
#include "game/ScoreNativeString.h"
#include "game/PlayerTab.h"
#include "ScriptSys/ScriptRuntime.h"
#include "ScriptSys/LuaMathValues.h"
#include <cstring>

namespace lrc::game::GameShopLua {
namespace {
struct CopiedString {
    NativeScoreString value;
    explicit CopiedString(const NativeScoreString& source) { track_storage::CopyConstruct(value, source); }
    ~CopiedString() noexcept(false) { track_storage::Release(value); }
};
struct EmptyChange {
    NativeShopVinylChange value;
    EmptyChange() {
        value.slots = nullptr;
        track_storage::Initialize(value.name, true);
        track_storage::Initialize(value.previousName, true);
        // The native temporary leaves slot/color/previousColor uninitialized.
    }
    ~EmptyChange() noexcept(false) {
        track_storage::Release(value.previousName);
        track_storage::Release(value.name);
    }
};
NativeShopVinylChange* appendChange(ScoreNativeTable<NativeShopVinylChange>& table) {
    EmptyChange temporary;
    const auto at = table.count;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    if (table.capacity < required) {
        const auto rounded = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 8u) / 8 * 8;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeShopVinylChange*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(rounded) * 0x30u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 0x30, &temporary.value, 8);
            return table.entries + table.count - 1;
        }
        table.capacity = bytes / 0x30;
        table.entries = replacement;
        std::memcpy(replacement + table.count, &temporary.value, 0x30);
    } else std::memcpy(table.entries + at, &temporary.value, 0x30);
    table.count = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
    return table.entries + table.count - 1;
}
void clearChanges(ScoreNativeTable<NativeShopVinylChange>& changes) {
    //005313d4 frees only the array. It does not destruct its two Strings.
    if (changes.entries) changes.allocator->methods->release(changes.allocator, changes.entries);
    changes.entries = nullptr;
    changes.count = changes.capacity = 0;
}
void restoreChanges(ScoreNativeTable<NativeShopVinylChange>& changes) {
    for (std::int32_t index = 0; index < changes.count; ++index) {
        auto& change = changes.entries[index];
        SetGarageVinylSlot(change.slots, nullptr, change.slot, &change.previousName, change.previousColor);
    }
}
NativeShopVinylChange* captureChange(ScoreNativeTable<NativeShopVinylChange>& changes,
    NativeGarageVinylSlots* slots, std::int32_t index) {
    auto* change = appendChange(changes);
    change->slots = slots;
    change->slot = index;
    GetGarageVinylSlot(slots, nullptr, index, &change->name, &change->color);
    lrc_score_host::assignString(&change->previousName, track_storage::Text(change->name));
    change->previousColor = change->color;
    return change;
}
}
int shop_getVinylList(lua_State* state) { //00530c04
    lua_newtable(state);
    const auto table = lua_gettop(state);
    auto& visuals = GameGarageVisualServices::Required();
    if (visuals.VinylRegistry()) {
        auto* catalog = visuals.VinylRegistry();
        for (std::int32_t index = 0; index < catalog->records.count; ++index) {
            lua_pushnumber(state, lua_numbers::OneBased(index));
            lua_newtable(state);
            const auto row = lua_gettop(state);
            lua_pushlstring(state, "name", 4);
            const auto& name = catalog->records.entries[index]->name;
            lua_pushstring(state, name.characters && name.count > 0 ? name.characters : "");
            lua_settable(state, row);
            lua_settable(state, table);
        }
    }
    return 1;
}
int shop_getVinylColorList(lua_State* state) { //00530cdc
    lua_newtable(state);
    const auto table = lua_gettop(state);
    auto& visuals = GameGarageVisualServices::Required();
    if (visuals.VinylRegistry()) {
        auto* catalog = visuals.VinylRegistry();
        for (std::int32_t index = 0; index < catalog->colors.count; ++index) {
            lua_pushnumber(state, lua_numbers::OneBased(index));
            lua_newtable(state);
            const auto row = lua_gettop(state);
            lua_pushlstring(state, "color", 5);
            dagor::script::pushColor(state, catalog->colors.entries[index]);
            lua_settable(state, row);
            lua_settable(state, table);
        }
    }
    return 1;
}
int shop_getVinylIsPaint(lua_State* state) { //00530da8
    lua_gettop(state);
    const auto item = lua_numbers::TruncateOneBased(state, 1);
    const auto slot = lua_numbers::TruncateOneBased(state, 2);
    auto* catalog = GameGarageVisualServices::Required().VinylRegistry();
    lua_pushboolean(state, catalog->records.entries[item]->parts[slot].usePaintColor);
    return 1;
}
int shop_getVinylIconTexCoord(lua_State* state) { //00530e48
    const auto index = lua_numbers::TruncateOneBased(state, 1);
    auto* item = GameGarageVisualServices::Required().VinylRegistry()->records.entries[index]; //native lookup precedes the index>=0 branch
    float coordinates[4] = {0, 0, 1, 1};
    if (index >= 0)
        std::memcpy(coordinates, &item->iconTexCoord, sizeof(coordinates));
    for (auto coordinate : coordinates) lua_pushnumber(state, coordinate);
    return 4;
}
int shop_unloadVinylsTextures(lua_State*) { //005313c4
    auto& visuals = GameGarageVisualServices::Required();
    visuals.UnloadVinylTextures(*visuals.VinylRegistry());
    return 0;
}
int shop_getVinylFromSlot(lua_State* state) { //00530ef4
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    const auto part = lua_numbers::TruncateOneBased(state, 1);
    auto* slots = GarageVinylSlots(&car->vinyls, nullptr, part);
    const auto index = lua_numbers::TruncateOneBased(state, 2);
    ScoreLocalString name;
    std::uint32_t color = 0;
    if (index < slots->count) GetGarageVinylSlot(slots, nullptr, index, &name.value, &color);
    auto& shop = GameShopLuaServices::Required().state;
    auto count = shop.vinylChanges.count;
    for (std::int32_t changeIndex = 0; changeIndex < count; ++changeIndex) {
        auto& change = shop.vinylChanges.entries[changeIndex];
        if (change.slots == slots && change.slot == index) {
            name.assign(track_storage::Text(change.name));
            color = shop.vinylChanges.entries[changeIndex].color;
            count = shop.vinylChanges.count;
        }
    }
    if (shop.vinylPreview.slots) {
        name.assign(track_storage::Text(shop.vinylPreview.previousName));
        color = shop.vinylPreview.previousColor;
    }
    lua_pushstring(state, name.text());
    dagor::script::pushColor(state, color);
    return 2;
}
int shop_enterVinyls(lua_State*) { //005312fc
    GameShopLuaServices::Required().state.enteredVinyls = 1;
    return 0;
}
int shop_isEnteredToVinyls(lua_State* state) { //005312e8
    lua_pushboolean(state, GameShopLuaServices::Required().state.enteredVinyls);
    return 1;
}
int shop_leaveVinyls(lua_State*) { //00531308
    auto& shop = GameShopLuaServices::Required().state;
    if (shop.enteredVinyls) {
        auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
        restoreChanges(shop.vinylChanges);
        clearChanges(shop.vinylChanges);
        GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
        shop.enteredVinyls = 0;
    }
    return 0;
}
int shop_applyVinyls(lua_State*) { //005313d4
    clearChanges(GameShopLuaServices::Required().state.vinylChanges);
    return 0;
}
int shop_forceApplyVinyls(lua_State*) { //00531404
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
    return 0;
}
int shop_resetVinyls(lua_State*) { //00531420
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto& changes = GameShopLuaServices::Required().state.vinylChanges;
    restoreChanges(changes);
    clearChanges(changes);
    GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
    return 0;
}
int shop_getSetVinylsCount(lua_State* state) { //005314c4
    auto& changes = GameShopLuaServices::Required().state.vinylChanges;
    lua_pushnumber(state, changes.count);
    std::int32_t occupied = 0;
    for (std::int32_t index = 0; index < changes.count; ++index)
        if (std::strcmp(track_storage::Text(changes.entries[index].name), "")) ++occupied;
    lua_pushnumber(state, occupied);
    return 2;
}
int shop_previewVinyl(lua_State* state) { //00531590
    lua_gettop(state);
    auto& preview = GameShopLuaServices::Required().state.vinylPreview;
    if (preview.slots) {
        SetGarageVinylSlot(preview.slots, nullptr, preview.slot, &preview.previousName, preview.previousColor);
        preview.slots = nullptr;
    }
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    const auto part = lua_numbers::TruncateOneBased(state, 1);
    preview.slots = GarageVinylSlots(&car->vinyls, nullptr, part);
    preview.slot = lua_numbers::TruncateOneBased(state, 2);
    GetGarageVinylSlot(preview.slots, nullptr, preview.slot, &preview.previousName, &preview.previousColor);
    lrc_score_host::assignString(&preview.name, lua_tostring(state, 3));
    preview.color = dagor::script::readColor(state, 4);
    SetGarageVinylSlot(preview.slots, nullptr, preview.slot, &preview.name, preview.color);
    GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
    return 0;
}
int shop_cancelPreviewVinyl(lua_State*) { //00531dd8
    auto& shop = GameShopLuaServices::Required().state;
    if (shop.enteredVinyls) {
        auto& preview = shop.vinylPreview;
        if (preview.slots) {
            SetGarageVinylSlot(preview.slots, nullptr, preview.slot, &preview.previousName, preview.previousColor);
            preview.slots = nullptr;
        }
        auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
        GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
    }
    return 0;
}
int shop_setPreviewedVinyl(lua_State*) { //005317a8
    auto& shop = GameShopLuaServices::Required().state;
    auto& preview = shop.vinylPreview;
    NativeShopVinylChange* selected = nullptr;
    for (std::int32_t index = 0; index < shop.vinylChanges.count; ++index) {
        auto* change = shop.vinylChanges.entries + index;
        if (change->slots == preview.slots && change->slot == preview.slot) { selected = change; break; }
    }
    if (!selected) {
        selected = appendChange(shop.vinylChanges);
        selected->slots = preview.slots;
        selected->slot = preview.slot;
    }
    lrc_score_host::assignString(&selected->name, track_storage::Text(preview.name));
    selected->color = preview.color;
    lrc_score_host::assignString(&selected->previousName, track_storage::Text(preview.previousName));
    selected->previousColor = preview.previousColor;
    preview.slots = nullptr;
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
    return 0;
}
int shop_vinylMoveSlot(lua_State* state) { //00531e28
    lua_gettop(state);
    const auto part = lua_numbers::TruncateOneBased(state, 1);
    const auto index = lua_numbers::TruncateOneBased(state, 2);
    const auto upwards = lua_toboolean(state, 3) != 0;
    if (index == 0 && upwards) return 0;
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto* slots = GarageVinylSlots(&car->vinyls, nullptr, part);
    const auto otherIndex = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + (upwards ? -1u : 1u));
    auto& changes = GameShopLuaServices::Required().state.vinylChanges;
    NativeShopVinylChange *first = nullptr, *second = nullptr;
    for (std::int32_t changeIndex = 0; changeIndex < changes.count; ++changeIndex) {
        auto* change = changes.entries + changeIndex;
        if (change->slots == slots) {
            if (change->slot == index) first = change;
            if (change->slot == otherIndex) second = change;
        }
    }
    if (!first) first = captureChange(changes, slots, index);
    if (!second) second = captureChange(changes, slots, otherIndex);
    MoveGarageVinylSlot(slots, nullptr, index, upwards);
    CopiedString saved(first->name);
    lrc_score_host::assignString(&first->name, track_storage::Text(second->name));
    lrc_score_host::assignString(&second->name, track_storage::Text(saved.value));
    const auto color = first->color;
    first->color = second->color;
    second->color = color;
    GameGarageVisualServices::Required().ApplyVinyls(car->vinyls);
    return 0;
}
}
