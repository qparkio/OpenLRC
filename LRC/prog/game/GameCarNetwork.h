#pragma once
#include "ScoreNativeStorage.h"

struct NativeGameCarPlayer;
namespace lrc::game {
struct NativeGameCarNetwork;
struct NativeGameCarNetworkMethods {
    void (__thiscall* destroy)(NativeGameCarNetwork*,std::uint32_t); //+00,0046a464
    void (__thiscall* advance)(NativeGameCarNetwork*,float); //+04,0046a4fc
    void (__thiscall* reset)(NativeGameCarNetwork*); //+08,0046adf0
    void (__thiscall* unused0c)(NativeGameCarNetwork*); //+0c,00453994 RET0
    std::uint32_t (__thiscall* unusedWord)(NativeGameCarNetwork*,std::uint32_t); //+10,0048fda8 RET4
    std::int32_t (__thiscall* playerCount)(NativeGameCarNetwork*); //+14,0046aab4
    void (__thiscall* collectPlayers)(NativeGameCarNetwork*,
        ScoreNativeTable<NativeGameCarPlayer*>*); //+18,0046aabc RET4
};
//The separate race-control object at009310e8, constructed by0046acec.
//Its debug source names CarNetwork. Socket/session storage is elsewhere.
struct NativeGameCarNetwork {
    const NativeGameCarNetworkMethods* methods;
    std::uint8_t finishNotified; //+04
    std::uint8_t started; //+05
    std::uint8_t finished; //+06
    std::uint8_t preserved07; //constructor does not write this byte
    ScoreNativeTable<NativeScorePlayer*> players; //+08, consumed and cleared by advance
    float rankingElapsed; //+18
    float rankingInterval; //+1c, constructor0.5
    float countdown; //+20, constructor1, reset5
    std::int32_t lapLimit; //+24, constructor/reset1
    std::uint32_t words28[3]; //constructed as zero; meaning remains unclassified
};
struct NativeGameCarNetworkMetadata {
    std::uint32_t words[8]; //0093111c..00931138;0046ac84 writes the native literals
};
void __cdecl InitializeGameCarNetworkCRT(); //0046ac84, constructor and registered static destructor
void __fastcall ConstructGameCarNetwork(NativeGameCarNetwork*); //0046acec RET0
void __fastcall DestroyGameCarNetwork(NativeGameCarNetwork*,void*,std::uint32_t); //0046a464 RET4
NativeGameCarNetwork* CurrentGameCarNetwork(); //0046a4f4
void __fastcall AdvanceGameCarNetwork(NativeGameCarNetwork*,void*,float); //0046a4fc RET4
void __fastcall ResetGameCarNetwork(NativeGameCarNetwork*); //0046adf0 RET0
void __cdecl DestroyStaticGameCarNetwork(); //0046ad80, native static lifetime
void __stdcall AddGameRaceElapsed(float); //004dab90, exact FLD/FADD/FSTP,RET4
const NativeGameCarNetworkMethods& GameCarNetworkBaseMethods(); //009c74b8
const NativeGameCarNetworkMethods& GameCarNetworkMethods(); //009c74d4
//Bind the same canonical static storage for the CRT/constructor/getter before
//the full physical dispatch exists. This publishes no World or simulation.
//The future GameVehiclePhysicalRuntime must borrow these exact two records.
void BindGameCarNetworkStorage(NativeGameCarNetwork&,NativeGameCarNetworkMetadata&);
void UnbindGameCarNetworkStorage(NativeGameCarNetwork&);
}
static_assert(sizeof(lrc::game::NativeGameCarNetworkMethods)==0x1c);
static_assert(sizeof(lrc::game::NativeGameCarNetwork)==0x34);
static_assert(sizeof(lrc::game::NativeGameCarNetworkMetadata)==0x20);
static_assert(offsetof(lrc::game::NativeGameCarNetwork,players)==0x08);
static_assert(offsetof(lrc::game::NativeGameCarNetwork,rankingElapsed)==0x18);
static_assert(offsetof(lrc::game::NativeGameCarNetwork,countdown)==0x20);
static_assert(offsetof(lrc::game::NativeGameCarNetwork,lapLimit)==0x24);
