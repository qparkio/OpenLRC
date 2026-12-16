#include "GameShopLua.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerActors.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehicleFactoryVisual.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GameVehicleSceneServices.h"
#include "game/GameTrackStorage.h"
#include "game/GameCubemap.h"
#include "game/PlayerTab.h"
#include "gui/GameNewGamePreview.h"
#include "UserPrefs.h"

namespace lrc::game {
namespace {
struct LocalNameHandle {
    std::int32_t value;
    explicit LocalNameHandle(const char* name) : value(GamePlayerServices::Required().names->Acquire(name)) {}
    ~LocalNameHandle() {
        if (value != -1) GamePlayerServices::Required().names->Release(value);
    }
};
struct ConcatenatedName {
    NativeScoreString value;
    ConcatenatedName(const NativeScoreString& left, const NativeScoreString& right) {
        track_storage::ConcatConstruct(value, left, right);
    }
    ~ConcatenatedName() noexcept(false) { track_storage::Release(value); }
};
const char* localizedField(const GameLuaString& prefix, const char* field) {
    GameLuaString suffix(field);
    ConcatenatedName key(prefix.value, suffix.value);
    return GamePlayerServices::Required().localization.Lookup(track_storage::Text(key.value));
}
float integerFloat(std::int32_t value) {
    float stored;
    __asm {
        fild value
        fstp stored
    }
    return stored;
}
}
namespace GameShopLua {
int newgame_setCurrentGirl(lua_State* state) { //00526114
    const auto index = lua_numbers::RoundedFloatOneBased(state, 1);
    lrc_score_players::ChangeSelectedCharacter(index);
    const NativeScoreVector position{integerFloat(index), 0.0f, 0.0f};
    SetNewGamePreviewDestination(&position);
    if (lua_gettop(state) > 1 && lua_toboolean(state, 2)) SetNewGamePreviewPosition(&position, 1);
    SetSpectatorMovementFilter(PilotSuffix(index));
    return 0;
}
int newgame_getGirlInfo(lua_State* state) { //005261f0
    const auto index = lua_numbers::RoundedFloatOneBased(state, 1);
    const auto oneBased = lua_numbers::OneBased(index);
    const bool detailed = lua_gettop(state) > 1 && lua_type(state, 2) != LUA_TNIL;
    GameLuaString prefix("");
    if (prefix.value.characters)
        lrc_score_host::formatString(&prefix.value, 64, "/adrenalin/character%d/", &oneBased);
    foundation::DataBlock result;
    const char* fields[] = {"name", "realname", "desc", "work", "age", "residence"};
    for (const auto* field : fields) result.SetStr(field, localizedField(prefix, field));
    if (detailed) result.SetStr("details", localizedField(prefix, "details"));
    const char channels[] = {'s', 'a', 'e'};
    for (std::int32_t channel = 0; channel < 3; ++channel) {
        GameLuaString key("");
        const std::int32_t argument = channels[channel];
        if (key.value.characters) lrc_score_host::formatString(&key.value, 16, "level_%c", &argument);
        result.SetInt(key.CStr(), PilotExperience(index, channel));
    }
    PushDataBlockTable(state, result);
    return 1;
}
int shop_leaveUpgradeShop(lua_State*) { //00527490
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    RestoreActiveGarageUpgrades(car->upgrades);
    auto* resource = car->resource.vehicle ? &car->resource : &car->equipment->resource;
    ApplyGarageUpgrades(car->upgrades, resource->vehicle);
    return 0;
}
int shop_carOpenDoors(lua_State* state) { //005274d4
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    const auto opened = lua_toboolean(state, 1);
    if (car) {
        auto* resource = car->resource.vehicle ? &car->resource : &car->equipment->resource;
        if (resource->vehicle) {
            auto* physical = reinterpret_cast<NativePhysicalCarStorage*>(resource->vehicle);
            const float amount = opened ? 1.0f : 0.0f;
            float fraction;
            const float leftScale = physical->bindings[11].scale;
            __asm {
                fld amount
                fdiv leftScale
                fstp fraction
            }
            UpdateVehicleSceneParameter(physical->bindings[11].owner, nullptr, physical->bindings[11].handle, fraction);
            const float rightScale = physical->bindings[12].scale;
            __asm {
                fld amount
                fdiv rightScale
                fstp fraction
            }
            UpdateVehicleSceneParameter(physical->bindings[12].owner, nullptr, physical->bindings[12].handle, fraction);
        }
    }
    return 0;
}
int shop_redrawCarVinyls(lua_State*) { //005276d8, query result deliberately discarded
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto* resource = car->resource.vehicle ? &car->resource : &car->equipment->resource;
    auto* vehicle = reinterpret_cast<NativePhysicalObjectStorage*>(resource->vehicle);
    QueryFactoryVisualResource(reinterpret_cast<NativeActorSceneInstance*>(vehicle->setup));
    return 0;
}
int shop_getVinylsList(lua_State* state) { //005276b8
    auto& configuration = GameShopLuaServices::Required().state.vinylConfiguration;
    LoadGameLazyConfiguration(configuration);
    PushDataBlockTable(state, configuration.block);
    return 1;
}
int shop_switchCubTex(lua_State*) { //005271f0
    foundation::DataBlock definitions;
    LoadGameDataBlockFile(definitions, "resources/cars/carpaint.blk");
    auto& empty = GamePlayerCarServices::Required().EmptyBlock(); //00684e80, not ClearContents
    const auto* debug = definitions.GetBlockByName("debugCubTex");
    if (!debug) debug = &empty;
    auto& index = GameShopLuaServices::Required().state.cubemapDebugIndex;
    index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
    if (index >= debug->ParamCount()) {
        if (index == 0) { index = -1; return 0; }
        index = 0;
    }
    const auto* name = debug->GetStr(index);
    if (!name) return 0;
    auto& textures = GameCubemapServices::Required().textures;
    const auto texture = resources::RegisterManagedTextureName(textures, name);
    if (texture == -1) return 0;
    SetGameCubemapEnabled(NativeGameCubemapOwner(), 0);
    AssignGameCubemapTexture(NativeGameCubemapOwner(), texture);
    return 0;
}
int shop_getAdrenalinDevicesList(lua_State* state) { //0052799c
    foundation::DataBlock definitions;
    LoadGameDataBlockFile(definitions, "resources/cars/adrDevices.blk");
    foundation::DataBlock result;
    for (std::int32_t index = 0; index < definitions.BlockCount(); ++index) {
        auto* definition = definitions.GetBlock(index);
        const auto number = lua_numbers::OneBased(index);
        foundation::DataBlock* copied;
        {
            GameLuaString row("");
            if (row.value.characters) lrc_score_host::formatString(&row.value, 8, "_%d", &number);
            copied = &AddGameDataBlockCopy(result, *definition, row.CStr());
        }
        copied->SetStr("name", definition->BlockName());
    }
    result.SetInt("num", definitions.BlockCount());
    PushDataBlockTable(state, result);
    return 1;
}
int shop_buyAdrenalinDevice(lua_State* state) { //00527ba4
    auto* player = lrc_score_players::getLocalPlayer();
    const auto* name = lua_tostring(state, 1);
    { LocalNameHandle handle(name); (void)player->hasDevice(&handle.value); }
    player->addDevice(name);
    return 0;
}
int shop_playerHasAdrenalinDevice(lua_State* state) { //00527c40
    auto* player = lrc_score_players::getLocalPlayer();
    LocalNameHandle handle(lua_tostring(state, 1));
    lua_pushboolean(state, player->hasDevice(&handle.value));
    return 1;
}
int shop_getUserPrefs(lua_State* state) { //00529574
    auto* preferences = NativeUserOptions();
    preferences->methods->pushLua(preferences, state);
    return 1;
}
int shop_getPlaylist(lua_State* state) { //005295fc->00412ecc: literal lua_pushnil/RET
    lua_pushnil(state);
    return 1;
}
}
}
