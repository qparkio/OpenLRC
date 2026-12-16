#include "GameMultiplayerLua.h"
#include "net/GameNetworkNative.h"
#include "GameDeferredActions.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "GameDataBlockFiles.h"
#include "game/GameSavedProfiles.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/TrackInfo.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstring>

namespace lrc::game {
namespace {
constexpr const char* presetsFile = "resources/game/mpCarPresets.blk";
void applyPresetUpgrades(NativeScoreCar* car) {
    auto* vehicle = car->resource.vehicle;
    if (!vehicle) vehicle = car->equipment->resource.vehicle;
    ApplyGarageUpgrades(car->upgrades, vehicle);
}
//0052c950..96c reloads a qword stored before the password lookup, changes only
//RC to truncate, and restores the current control word after FISTP.
std::int32_t truncateStoredDouble(double value) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm { fnstcw saved }
    truncating = saved | 0x0c00;
    __asm {
        fld value
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
struct FoundServerTable {
    ScoreNativeTable<NativeFoundNetworkServer> value;
    FoundServerTable() { value.initialize(GameNetworkServices::Required().foundation.DefaultAllocator()); }
    ~FoundServerTable() noexcept(false) {
        for (std::int32_t i = 0; i < value.count; ++i) {
            track_storage::Release(value.entries[i].address);
            track_storage::Release(value.entries[i].name);
        }
        if (value.entries) value.allocator->methods->release(value.allocator, value.entries);
    }
};
}
namespace GameMultiplayerLua {
int multi_open(lua_State*) { OpenGameNetwork(); return 0; } //0052c1e0
int multi_close(lua_State*) { CloseGameNetwork(); return 0; } //0052c1e8
int multi_disconnectFromServer(lua_State*) { //0052c1f0
    if (SavedProfileNetworkActive()) { SaveMultiplayerGarageCars(); DisconnectGameNetwork(); }
    NativeSavedProfileOwner().SetEnabled(0);
    return 0;
}
int multi_inMultiplayerMode(lua_State* state) { //0052c218
    lua_pushboolean(state, SavedProfileNetworkActive()); return 1;
}
int multi_setClientReady(lua_State*) { //0052c234
    SaveNetworkProfilePlayer(lrc_score_players::getLocalPlayer()); SetNetworkClientReady(1); return 0;
}
int multi_clrClientReady(lua_State*) { SetNetworkClientReady(0); return 0; } //0052c250
int multi_getEveryoneReady(lua_State* state) { lua_pushboolean(state, NetworkEveryoneReady()); return 1; }
int multi_numPlayers(lua_State* state) { //0052c278
    SaveNetworkGarageCars(0, 1); lua_pushnumber(state, NetworkParticipantCount()); return 1;
}
int multi_getPlayerName(lua_State* state) { //0052c2b0, FSTP32/current CW/one-based
    const auto index = lua_numbers::RoundedFloatOneBased(state, 1);
    lua_pushstring(state, NetworkParticipantName(index)); return 1;
}
int multi_getPlayerStatus(lua_State* state) { //0052c2ec, same float32 store frontier
    const auto index = lua_numbers::RoundedFloatOneBased(state, 1);
    lua_pushnumber(state, NetworkParticipantStatus(index)); return 1;
}
int multi_quitToMainMenu(lua_State*) { //005347f4
    NativeTrackCatalog().selectedGroupIndex = -1;
    GameDeferredActionServices::Required().Enqueue(CreateGameModeDeferredAction(0, 0)); return 0;
}
int multi_changeTrack(lua_State*) { ChangeNetworkTrack(); SynchronizeNetworkTrackTable(); return 0; }
int multi_syncTrackTable(lua_State*) { SynchronizeNetworkTrackTable(); return 0; }
int multi_sendChatMessage(lua_State* state) { //0052c34c
    if (const auto* text = lua_tostring(state, 1)) SendNetworkChat(text, static_cast<std::int32_t>(std::strlen(text)));
    return 0;
}
int multi_getCarPresets(lua_State* state) { //0052c37c
    foundation::DataBlock root;
    LoadGameDataBlockFile(root, presetsFile);
    lua_newtable(state);
    const auto* player = track_storage::Text(lrc_score_players::getLocalPlayer()->name);
    std::int32_t outputIndex = 1;
    for (std::int32_t index = 0; index < root.BlockCount(); ++index) {
        const auto* preset = root.GetBlock(index);
        const auto* owner = preset->GetStr("player", nullptr);
        if (!owner || std::strcmp(owner, player) != 0) continue;
        lua_newtable(state);
        lua_pushlstring(state, "index", 5); lua_pushnumber(state, index); lua_settable(state, -3);
        lua_pushlstring(state, "name", 4); lua_pushstring(state, preset->GetStr("name", "???")); lua_settable(state, -3);
        lua_rawseti(state, -2, outputIndex++);
    }
    return 1;
}
int multi_addCarPreset(lua_State* state) { //0052c558
    foundation::DataBlock root;
    LoadGameDataBlockFile(root, presetsFile);
    auto& preset = root.AddBlock("preset");
    preset.SetStr("player", track_storage::Text(lrc_score_players::getLocalPlayer()->name));
    preset.SetStr("name", lua_tostring(state, 1));
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    SaveCarConfiguration(car, &preset.GetOrAddBlock("car"));
    SaveGameDataBlockText(root, presetsFile); return 0;
}
int multi_applyCarPreset(lua_State* state) { //0052c640, live ST0/truncate, zero-based
    const auto index = lua_numbers::Truncate(state, 1);
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    if (index < 0) {
        if (auto* preset = GameNetworkServices::Required().storedCarPreset) {
            LoadCarConfiguration(car, &ProfileObject(*preset), false); applyPresetUpgrades(car);
        }
    } else {
        foundation::DataBlock root;
        LoadGameDataBlockFile(root, presetsFile);
        const auto* preset = root.GetBlock(index);
        const auto* configuration = preset->FindNextBlock(preset->FindName("car"), -1);
        LoadCarConfiguration(car, configuration, false); applyPresetUpgrades(car);
    }
    return 0;
}
int multi_storeCurrentCarPreset(lua_State* state) { //0052c788
    const auto store = lua_toboolean(state, 1);
    auto& service = GameNetworkServices::Required();
    if (service.storedCarPreset) { DestroyProfileBlock(service.storedCarPreset); service.storedCarPreset = nullptr; }
    if (store) {
        service.storedCarPreset = CreateProfileBlock(service.foundation.DefaultAllocator());
        auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
        SaveCarConfiguration(car, service.storedCarPreset ? &ProfileObject(*service.storedCarPreset) : nullptr);
    }
    return 0;
}
int multi_refreshPlayersList(lua_State* state) { //0052c990
    if (!SaveNetworkGarageCars(0, 1)) return 0;
    lua_newtable(state);
    for (std::int32_t index = 0; index < NetworkParticipantCount(); ++index) {
        lua_newtable(state);
        lua_pushlstring(state, "name", 4); lua_pushstring(state, NetworkParticipantName(index)); lua_settable(state, -3);
        lua_pushlstring(state, "state", 5); lua_pushnumber(state, NetworkParticipantStatus(index)); lua_settable(state, -3);
        lua_rawseti(state, -2, lua_numbers::OneBased(index));
    }
    return 1;
}
int multi_getGamesList(lua_State* state) { //0052c884
    foundation::DataBlock block; QueryNetworkGames(block); PushDataBlockTable(state, block); return 1;
}
int multi_createGame(lua_State* state) { //0052c8f4
    lua_pushnumber(state, CreateNetworkGame(lua_tostring(state, 1))); return 1;
}
int multi_joinGame(lua_State* state) { //0052c92c
    volatile double stored = lua_tonumber(state, 1);
    const auto* password = lua_tostring(state, 2);
    lua_pushboolean(state, JoinNetworkGame(truncateStoredDouble(stored), password)); return 1;
}
int multi_beginServerSearch(lua_State* state) { lua_pushboolean(state, BeginNetworkServerSearch()); return 1; }
int multi_endServerSearch(lua_State*) { EndNetworkServerSearch(); return 0; }
int multi_getFoundServers(lua_State* state) { //0052cab0, native record stride0x2c
    FoundServerTable found;
    CopyFoundNetworkServers(found.value);
    lua_newtable(state);
    for (std::int32_t index = 0; index < found.value.count; ++index) {
        auto& server = found.value.entries[index];
        lua_newtable(state);
        lua_pushlstring(state, "name", 4); lua_pushstring(state, track_storage::Text(server.name)); lua_settable(state, -3);
        lua_pushlstring(state, "address", 7); lua_pushstring(state, track_storage::Text(server.address)); lua_settable(state, -3);
        lua_pushlstring(state, "numPlayers", 10); lua_pushnumber(state, server.numPlayers); lua_settable(state, -3);
        lua_pushlstring(state, "version", 7);
        GameLuaString version("");
        const std::int32_t args[]{server.version >> 8, server.version & 0xff};
        lrc_score_host::formatString(&version.value, 32, "%x.%02X", args);
        lua_pushstring(state, version.CStr()); lua_settable(state, -3);
        lua_rawseti(state, -2, lua_numbers::OneBased(index));
    }
    return 1;
}
int multi_connect(lua_State* state) { lua_pushboolean(state, ConnectGameNetwork(lua_tostring(state, 1))); return 1; }
int multi_isGameOwner(lua_State* state) { lua_pushboolean(state, NetworkIsGameOwner()); return 1; }
//multi_switchCam0052d18c is implemented with the canonical camera owner.
int multi_getNetVersion(lua_State* state) { //0052d014, literal009d7180, arguments1,1
    GameLuaString version("");
    const std::int32_t args[]{1, 1};
    lrc_score_host::formatString(&version.value, 32, "%x.%02X", args);
    lua_pushstring(state, version.CStr()); return 1;
}
}
}
