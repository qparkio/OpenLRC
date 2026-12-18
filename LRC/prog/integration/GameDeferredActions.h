#pragma once
#include "game/ScoreNativeStorage.h"
struct lua_State;
namespace lrc::game {
class GameFoundationBridge;
struct NativeDeferredAction;
struct NativeDeferredActionMethods {
    void (__thiscall* destroy)(NativeDeferredAction*, std::uint32_t); //00521c6c
    void (__thiscall* execute)(NativeDeferredAction*);
};
struct NativeDeferredAction { const NativeDeferredActionMethods* methods; };
struct NativeModeDeferredAction : NativeDeferredAction {
    std::int32_t mode; //+04
    std::uint8_t resetInitializationUid, untouched09[3]; //+08
};
struct NativeRaceDeferredAction : NativeDeferredAction {
    std::uint8_t contract, untouched05[3]; //+04, stored but not read by00534e4c
};
// Game-side adapter to the actual engine queue009a12a4..009a12b0. The main
// loop borrows this same storage and drains it before the rendering step.
class GameDeferredActionServices {
public:
    GameDeferredActionServices(ScoreNativeTable<NativeDeferredAction*>&,
        GameFoundationBridge&) noexcept;
    ~GameDeferredActionServices();
    void Activate();
    void Deactivate() noexcept;
    static GameDeferredActionServices& Required();
    void Enqueue(NativeDeferredAction*); //0068ea70, growth quantum100
    void Drain(); //queue portion at start of0068ebe8
    ScoreNativeTable<NativeDeferredAction*>& queue;
    GameFoundationBridge& foundation;
};
//00437d44("GameInitUID"), implemented by the native initialization UID owner.
void ResetGameInitializationUid();
NativeDeferredAction* CreateModeDeferredAction(std::uint8_t resetUid = 1);
NativeDeferredAction* CreateGameModeDeferredAction(std::int32_t mode, std::uint8_t resetUid);
NativeDeferredAction* CreateSimpleDeferredAction(const NativeDeferredActionMethods&);
const NativeDeferredActionMethods& GameDeferredActionBaseMethods() noexcept;
template<void (*Run)()>
void __fastcall RunLuaAction(NativeDeferredAction*, void*) {
    Run();
}
template<void (*Run)()>
int QueueLuaAction(lua_State*) {
    static const NativeDeferredActionMethods methods{
        GameDeferredActionBaseMethods().destroy,
        reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&RunLuaAction<Run>)};
    GameDeferredActionServices::Required().Enqueue(CreateSimpleDeferredAction(methods));
    return 0;
}

static_assert(sizeof(NativeDeferredActionMethods) == 8);
static_assert(sizeof(NativeModeDeferredAction) == 0x0c);
static_assert(sizeof(NativeRaceDeferredAction) == 8);
}
