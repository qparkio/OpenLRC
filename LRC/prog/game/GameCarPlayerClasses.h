#pragma once
#include "GameCarPlayer.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameCarPlayerClass;
struct NativeGameCarPlayerClassMethods {
    void (__thiscall* destroy)(NativeGameCarPlayerClass*,std::uint32_t); //00467e0c,RET4
    NativeGameCarPlayer* (__thiscall* create)(NativeGameCarPlayerClass*,NativeScoreVehicle*,
        NativeScorePlayer*,const char* definition); //00467e54/local ignores it;0046aea0/AI consumes it,RETc
    const char* (__thiscall* name)(NativeGameCarPlayerClass*); //00467e4c,RET0
};
struct NativeGameCarPlayerClass {
    const NativeGameCarPlayerClassMethods* methods; //009310e4, static local prototype
};
struct NativeGameCarPlayerClassState {
    NativeGameCarPlayerClass& local; //009310e4; NOT adjacent CarNetwork0x34 at9310e8
    NativeGameCarPlayerClass& ai; //009311dc, "deathdrive", table009c7708
    ScoreNativeTable<NativeGameCarPlayerClass*>& classes; //00931148..54
};
class GameCarPlayerClassServices {
public:
    GameCarPlayerClassServices(NativeGameCarPlayerClassState,GameFoundationBridge&,
        foundation::LifecycleExitRegistration) noexcept;
    ~GameCarPlayerClassServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCarPlayerClassServices& Required();
    NativeGameCarPlayerClassState state;
    GameFoundationBridge& foundation;
    foundation::LifecycleExitRegistration exits;
};
void InitializeLocalCarPlayerClass(); //00469f4c, native CRT entry+atexit00469f64
void DestroyLocalCarPlayerClass(); //00469f64, writes base identity only
void __fastcall RegisterGameCarPlayerClass(NativeGameCarPlayerClass*); //0046e904
void __fastcall RemoveGameCarPlayerClass(NativeGameCarPlayerClass*); //0046ea00, removes first same pointer
void UnregisterLocalCarPlayerClass(); //00469f70
void RegisterLocalCarPlayerClass(); //0046a43c, remove identity then append
const NativeGameCarPlayerClassMethods& LocalCarPlayerClassMethods(); //009c737c
// Prototype phase of0046eaec, not the whole CRT function (which also owns
// metadata, module and console). These functions use the same process registry.
void InitializeAIRacePlayerClassIdentity(); //0046ec66..70, exit0046ece0
void DestroyAIRacePlayerClassIdentity(); //0046ece0
const NativeGameCarPlayerClassMethods& AIRacePlayerClassMethods(); //009c7708
}
static_assert(sizeof(lrc::game::NativeGameCarPlayerClass)==4);
static_assert(sizeof(lrc::game::NativeGameCarPlayerClassMethods)==0x0c);
static_assert(offsetof(lrc::game::NativeGameCarPlayerClassMethods,create)==4);
static_assert(offsetof(lrc::game::NativeGameCarPlayerClassMethods,name)==8);
