#pragma once
#include <cstdint>
#include "game/ScoreNativeStorage.h"
#include "GameLazyConfiguration.h"
struct lua_State;
struct NativeScoreEquipment;
struct NativeScoreCar;
struct NativeGarageVinyl;
namespace lrc::resources { class GameResources; }
namespace lrc::game {
struct NativeShopVinylChange {
    ScoreNativeTable<::NativeGarageVinyl*>* slots; //+00
    std::int32_t slot;                           //+04
    NativeScoreString name;                      //+08
    std::uint32_t color;                         //+18
    NativeScoreString previousName;              //+1c
    std::uint32_t previousColor;                 //+2c
};
static_assert(sizeof(NativeShopVinylChange) == 0x30);
static_assert(offsetof(NativeShopVinylChange, previousName) == 0x1c);
struct NativeShopLuaState {
    std::int32_t& currentCar; //0092ad0c, index into modelOrder
    std::int32_t& newGameCurrentCar; //0092ad10, index into newGameOrder
    std::uint8_t& enteredVinyls; //009325b0
    NativeScoreEquipment*& initialModel; //009324a0
    NativeScoreEquipment*& previewModel; //009324a4
    NativeScoreEquipment*& selectedModel; //009324a8
    std::uint8_t& constructingPreview; //009305b0, same factory/capture flag
    std::int32_t (&paintGroups)[5]; //009324cc
    std::int32_t (&paintColors)[5]; //009324b8
    std::uint8_t& paintPreviewChanged; //009324e0
    NativeShopVinylChange& vinylPreview; //00932460..8f
    ScoreNativeTable<NativeShopVinylChange>& vinylChanges; //00932490
    GameLazyConfiguration& vinylConfiguration; //00930c1c, loaded00930c20, block00930c24
    std::int32_t& cubemapDebugIndex; //0092ad08
    std::uint8_t& lastDriveTestUpgrade; //00932510
    std::uintptr_t& measurementWordBC; //009325bc, native nullable word
    NativeScoreCar*& measurementTemporaryCar; //009325c0, owned only during pending measurements
    std::uintptr_t& measurementWordC4; //009325c4
    std::uint8_t& measurementFlagD8; //009325d8
};
class GameShopLuaServices {
public:
    GameShopLuaServices(NativeShopLuaState, resources::GameResources&) noexcept;
    ~GameShopLuaServices();
    void Activate();
    void Deactivate() noexcept;
    static GameShopLuaServices& Required();
    NativeShopLuaState state;
    resources::GameResources& resources;
};
void ReleaseGaragePreview();
void RegisterShopLua(lua_State*); //0052e940, shop then newgame
void RegisterLadaGameLuaClass(lua_State*); //004ec460, registers Race/GameStage/LadaGame
namespace GameShopLua {
#define LRC_GAME_SHOP_LUA(table, name, symbol, address) int symbol(lua_State*);
#include "GameShopLuaCallbacks.inc"
#undef LRC_GAME_SHOP_LUA
}
}
