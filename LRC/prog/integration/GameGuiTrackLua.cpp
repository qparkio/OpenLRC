#include "GameGuiLua.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "game/TrackInfo.h"
#include "game/GameTrackStorage.h"
#include "game/GameSavedProfiles.h"
#include "game/GamePlayer.h"
#include "game/PlayerTab.h"
#include "ScriptSys/LuaMathValues.h"
#include <cstring>

namespace lrc::game::GameGuiLua {
namespace {
NativeScoreRaceGroup* selectedTrack() {
    auto& catalog = NativeTrackCatalog();
    return catalog.getGroup(catalog.selectedGroupIndex);
}
int trackText(lua_State* state, NativeScoreString NativeScoreRaceGroup::* member) {
    auto& catalog = NativeTrackCatalog(); //before Lua conversion, as in native
    auto* track = catalog.getGroup(lua_numbers::TruncateOneBased(state, 1));
    lua_pushstring(state, track_storage::Text(track->*member));
    return 1; //native requires a valid track for these four getters
}
}
int numTracks(lua_State* state) { //00529a78
    lua_pushnumber(state, static_cast<double>(NativeTrackCatalog().groups.count));
    return 1;
}
int getTrackCodeName(lua_State* state) { return trackText(state, &NativeScoreRaceGroup::name); }
int getTrackName(lua_State* state) { return trackText(state, &NativeScoreRaceGroup::title); }
int getTrackDesc(lua_State* state) { return trackText(state, &NativeScoreRaceGroup::description); }
int getTrackCfg(lua_State* state) { return trackText(state, &NativeScoreRaceGroup::configPath); }
int getCurrentTrack(lua_State* state) { //00529c58, two getter calls in original
    auto& first = NativeTrackCatalog();
    auto& second = NativeTrackCatalog();
    const auto index = NativeTrackIndex(first, second.getGroup(second.selectedGroupIndex));
    lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(index)));
    return 1;
}
int setCurrentTrack(lua_State* state) { //00529ca0 -> shared005a7b38 field+18 setter
    auto& catalog = NativeTrackCatalog();
    catalog.selectedGroupIndex = lua_numbers::TruncateOneBased(state, 1);
    return 0;
}
int getContractTrackId(lua_State* state) { //00529e60
    lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(NativeTrackCatalog().field00)));
    return 1;
}
int isTrackOpened(lua_State* state) { //00529cf4: common byte+24 getter005015a0
    auto& catalog = NativeTrackCatalog();
    auto* track = catalog.getGroup(lua_numbers::TruncateOneBased(state, 1));
    if (!track) return 0;
    lua_pushboolean(state, track->opened);
    return 1;
}
int getTrackOpenCost(lua_State* state) { //00529d68
    auto& catalog = NativeTrackCatalog();
    auto* track = catalog.getGroup(lua_numbers::TruncateOneBased(state, 1));
    if (!track) return 0;
    lua_pushnumber(state, static_cast<double>(track->openCost));
    return 1;
}
int openTrack(lua_State* state) { //00529ddc, no balance/opened guard
    auto& catalog = NativeTrackCatalog();
    auto* track = catalog.getGroup(lua_numbers::TruncateOneBased(state, 1));
    if (track) {
        auto* player = lrc_score_players::localPlayer;
        player->money = static_cast<std::int32_t>(static_cast<std::uint32_t>(player->money)
            - static_cast<std::uint32_t>(track->openCost));
        track->opened = 1;
        SelectNativePreviewTrack(NativeTrackCatalog(), track);
        NativeSavedProfileOwner().SetEnabled(1);
    }
    return 0;
}
int raceModeCompleted(lua_State* state) { //0052ab24
    const auto trackIndex = lua_numbers::TruncateOneBased(state, 1);
    const auto raceIndex = lua_numbers::TruncateOneBased(state, 2);
    auto* track = NativeTrackCatalog().getGroup(trackIndex);
    auto* race = track ? track->getRace(raceIndex) : nullptr;
    lua_pushboolean(state, race ? race->opened : 0);
    return 1;
}
int trackCompleted(lua_State* state) { //0052abdc
    const auto index = lua_numbers::TruncateOneBased(state, 1);
    auto* track = NativeTrackCatalog().getGroup(index);
    lua_pushboolean(state, track ? AllNativeTrackRacesOpened(*track) : 0);
    return 1;
}
int getTrackCondition(lua_State* state) { //0052ac5c
    const auto trackIndex = lua_numbers::TruncateOneBased(state, 1);
    const auto raceIndex = lua_numbers::TruncateOneBased(state, 2);
    auto* track = NativeTrackCatalog().getGroup(trackIndex);
    auto* race = track ? track->getRace(raceIndex) : nullptr;
    lua_pushstring(state, race ? track_storage::Text(race->condition) : "");
    return 1;
}
int numHeats(lua_State* state) { //00529e90
    lua_pushnumber(state, static_cast<double>(selectedTrack()->races.count));
    return 1;
}
int isHeatFinal(lua_State* state) { //00529f40: float32/FISTP current CW/DEC
    auto* track = selectedTrack();
    auto* race = track->getRace(lua_numbers::RoundedFloatOneBased(state, 1));
    lua_pushboolean(state, race->finalRace);
    return 1;
}
int getHeatCodeName(lua_State* state) { //00529ebc
    auto* track = selectedTrack();
    auto* race = track->getRace(lua_numbers::RoundedFloatOneBased(state, 1));
    lua_pushstring(state, race->uiCodeName.count > 1
        ? track_storage::Text(race->uiCodeName) : NativeRaceModeName(race->mode));
    return 1;
}
int getCurrentHeat(lua_State* state) { //00529f94
    lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(selectedTrack()->selectedRaceIndex)));
    return 1;
}
int setCurrentHeat(lua_State* state) { //00529fd0: convert before registry getter
    const auto index = lua_numbers::RoundedFloatOneBased(state, 1);
    selectedTrack()->selectedRaceIndex = index;
    return 0;
}
int getCurRaceModeParams(lua_State* state) { //0052a00c
    auto* race = NativeTrackCatalog().getCurrentRace();
    if (!race) lua_pushnil(state);
    else {
        foundation::DataBlock parameters;
        SaveNativeRaceSettings(*race, parameters);
        PushDataBlockTable(state, parameters);
    }
    return 1;
}
int setCurRaceModeParams(lua_State* state) { //0052a09c
    //00613184 is lua_type. Native rejects nil, then lets table conversion
    // decide whether the remaining non-nil value is an acceptable table.
    if (!lua_gettop(state) || lua_type(state, 1) == LUA_TNIL) return 0;
    foundation::DataBlock parameters;
    if (!ReadDataBlockTable(parameters, state, 1)) return 0;
    auto& catalog = NativeTrackCatalog();
    auto* race = catalog.getCurrentRace();
    if (race) {
        LoadNativeRaceSettings(*race, parameters);
        if (SavedProfileNetworkActive()) {
            const auto trackIndex = NativeTrackIndex(catalog,
                catalog.getGroup(catalog.selectedGroupIndex));
            const auto heat = catalog.getGroup(catalog.selectedGroupIndex)->selectedRaceIndex;
            SendNetworkRaceParameters(trackIndex, heat, parameters);
        }
    }
    return 0;
}
int getOpenedRaceModes(lua_State* state) { //0052bc24, game-part strings, not heat modes
    auto& catalog = NativeTrackCatalog();
    lua_newtable(state);
    for (std::int32_t i = 0; i < catalog.field04.count; ++i) {
        lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(i)));
        lua_pushstring(state, track_storage::Text(catalog.field04.entries[i]));
        lua_settable(state, -3);
    }
    return 1;
}
int openRaceMode(lua_State* state) { //0052bcb8, case-sensitive exact name
    const auto* name = lua_tostring(state, 1);
    auto& opened = NativeTrackCatalog().field04;
    for (std::int32_t i = 0; i < opened.count; ++i)
        if (std::strcmp(track_storage::Text(opened.entries[i]), name) == 0) return 0;
    GameLuaString copy(name);
    track_storage::AppendCopy(opened, copy.value); //successful capacity check retains the existing allocation
    return 0;
}
int numPlayerCars(lua_State* state) { //00529960
    lua_pushnumber(state, static_cast<double>(lrc_score_players::localPlayer->carCount));
    return 1;
}
int getCurrentPlayerCar(lua_State* state) { //00529984
    lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(
        lrc_score_players::localPlayer->selectedCarIndex)));
    return 1;
}
int getCurPlayerName(lua_State* state) { //0052aaf8
    lua_pushstring(state, track_storage::Text(lrc_score_players::localPlayer->name));
    return 1;
}
int getCurPlayerInfo(lua_State* state) { //0052aacc, two separate pushes
    lrc_score_players::localPlayer->pushScoreDetails(state);
    lrc_score_players::localPlayer->pushRaceSummary(state);
    return 2;
}
int isCurrentPlayerOutOfRace(lua_State* state) { //0052ad2c
    lua_pushboolean(state, lrc_score_players::localPlayer->finished);
    return 1;
}
int getSuffixCurAnimPilot(lua_State* state) { //0052a2d8 ->004dd1e8, direct index
    const auto index = lrc_score_players::SelectedCharacter();
    lua_pushstring(state, track_storage::Text(pilotDefinitions.entries[index].suffix));
    return 1;
}
int getPlayerGUIColor(lua_State* state) { //00527cdc
    std::int32_t character;
    if (lua_gettop(state) && lua_type(state, 1) != LUA_TNIL)
        character = lua_numbers::TruncateOneBased(state, 1);
    else character = lrc_score_players::localPlayer ? lrc_score_players::localPlayer->characterIndex : -1;
    std::uint32_t color;
    PilotGuiColor(&color, character);
    dagor::script::pushColor(state, color);
    return 1;
}
int getVersion(lua_State* state) { //00527d6c ->00438374 literal0092a698
    lua_pushstring(state, "v2.0  [ Oct 11 2026 ]");
    return 1;
}
int reloadCarPaints(lua_State*) { return 0; } //007ef7e8: XOR EAX,EAX; RET
}
