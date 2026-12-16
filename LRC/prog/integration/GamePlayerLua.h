#pragma once
#include "game/scoreholder_native.h"
#include "ScriptSys/ScriptRuntime.h"

struct NativeGamePlayerLuaWrapper;
struct NativeGamePlayerLuaWrapperMethods {
    void (__thiscall* pushLua)(NativeGamePlayerLuaWrapper*, lua_State*); //009d3728,00517320
};
struct NativeGamePlayerLuaWrapper {
    const NativeGamePlayerLuaWrapperMethods* methods; //+00
    NativeScorePlayer* player; //+04, borrowed captured current player
    std::uint8_t pushedFlag; //+08: ctor leaves untouched, push writes0
    std::uint8_t preserved09[3];
};
using NativeGamePlayerLuaMethod = std::int32_t (__thiscall*)(NativeGamePlayerLuaWrapper*, lua_State*);
struct NativeGamePlayerLuaMethodRecord {
    const char* name;
    NativeGamePlayerLuaMethod method;
};
static_assert(sizeof(NativeGamePlayerLuaWrapper) == 0x0c);
static_assert(offsetof(NativeGamePlayerLuaWrapper, player) == 4);
static_assert(offsetof(NativeGamePlayerLuaWrapper, pushedFlag) == 8);
static_assert(sizeof(NativeGamePlayerLuaMethodRecord) == 8);

namespace lrc::game {
class GameFoundationBridge;
// Borrowed references to the canonical009324e4/009324e8 process words. This
// service neither resets the counter nor takes ownership on deactivation.
class GamePlayerLuaServices {
public:
    GamePlayerLuaServices(GameFoundationBridge&, NativeGamePlayerLuaWrapper*& currentWrapper,
                          std::int32_t& references) noexcept;
    ~GamePlayerLuaServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePlayerLuaServices& Required();
    GameFoundationBridge& foundation;
    NativeGamePlayerLuaWrapper*& currentWrapper; //009324e4
    std::int32_t& references; //009324e8
};

NativeGamePlayerLuaWrapper* InitializeGamePlayerLuaWrapper(
    NativeGamePlayerLuaWrapper*, NativeScorePlayer*); //0051747c
void PushGamePlayerLuaWrapper(NativeGamePlayerLuaWrapper*, lua_State*); //00517320
void __fastcall PushGamePlayerCars(NativeScorePlayer*, lua_State*); //004f7f10
void WriteGarageModelLuaFields(NativeScoreEquipment*, NativeScorePlayer*,
                              foundation::DataBlock&); //004f8594
std::int32_t __fastcall GamePlayerLuaCurrentUpgrade(NativeGamePlayerLuaWrapper*, void*, lua_State*); //00517d94 RET4
std::int32_t __fastcall GamePlayerLuaIsUpgradeOwned(NativeGamePlayerLuaWrapper*, void*, lua_State*); //00517e18 RET4
std::int32_t __fastcall GamePlayerLuaApplyUpgrades(NativeGamePlayerLuaWrapper*, void*, lua_State*); //00517ec8 RET4
void __fastcall PushGarageCarsForStage(std::int32_t, NativeScorePlayer*, lua_State*); //004f8258 RET4

// Actual29-entry descriptor0092abe0..0092acc8, including the null terminator.
// No native reference to this descriptor or class-registration call has been
// observed. Push only looks up an existing GamePlayerWrapper metatable.
extern const NativeGamePlayerLuaMethodRecord nativeGamePlayerLuaMethods[30];
extern const char gamePlayerLuaTypeName[]; //009d38f8, "GamePlayerWrapper"
}
