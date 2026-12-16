#pragma once
#include <cstddef>
#include <cstdint>

struct NativePreferenceChannel;
struct NativeLadaGameMode;
namespace lrc::game { struct NativeAudioSystem; struct NativeAudioSound; }
struct NativeLadaGameModeMethods {
    void (__thiscall* transition)(NativeLadaGameMode*, std::int32_t); //+00,004dfd24
    std::int32_t (__thiscall* current)(NativeLadaGameMode*);          //+04,004dfdb4
    std::int32_t (__thiscall* startup)(NativeLadaGameMode*);          //+08,00401db0
    void (__thiscall* initialize)(NativeLadaGameMode*);              //+0c,004dfdb8
    void (__thiscall* shutdown)(NativeLadaGameMode*);                //+10,004dfdcc
    void (__thiscall* destroy)(NativeLadaGameMode*);                 //+14,004dfdd4
};
using NativeGameModeCallback = void (__thiscall*)(NativeLadaGameMode*, std::int32_t);

// The allocation made by004e1b38 is a state dispatcher, separate from the
// career/race owner at00931ee4. Constructor leaves channel+30 untouched.
struct NativeLadaGameMode {
    const NativeLadaGameModeMethods* methods; //+00,009ce0c8
    std::int32_t currentState;               //+04, initially-1
    std::int32_t startupMode;                //+08
    NativeGameModeCallback exit[4];          //+0c
    NativeGameModeCallback enter[4];         //+1c
    lrc::game::NativeAudioSound* sound;        //+2c
    NativePreferenceChannel* channel;        //+30

    void Transition(std::int32_t);           //004dfd24
    std::int32_t Current() const noexcept;   //004dfdb4
    std::int32_t Startup() const noexcept;   //00401db0
    void Initialize();                      //004dfdb8
    void Shutdown();                        //004dfdcc
    void Destroy(std::uint32_t);            //004dfd0c
    void PlayMusic(const char*);             //004dfefc
    void EnterMainMenu(std::int32_t);        //004dfde0
    void ExitMainMenu(std::int32_t);         //004e1ae8
    void EnterContinue(std::int32_t);        //004e0114
    void ExitContinue(std::int32_t);         //004e1a14
    void EnterGame(std::int32_t);            //004e09bc
    void ExitGame(std::int32_t);             //004e0810
    void EnterNewGame(std::int32_t);         //004e0378, native fatal
    void ExitNewGame(std::int32_t);          //004e07f0, native fatal
};

namespace lrc::foundation { class EngineDiagnostics; }
namespace lrc::input { struct InputEventRuntime; }
namespace lrc::resources { class GameResources; }
namespace dagor::script { class GameLuaRuntime; }
namespace lrc::game {
class GameFoundationBridge;
struct GameAudioImports;
struct NativeReplaySceneActivation;
struct NativeGameModeState {
    NativeLadaGameMode*& mode;        //00931ec0
    NativeAudioSystem*& audioSystem;  //00930b5c, same GameAudioRuntime owner
    std::uint32_t& soundCreationMode; //0092a658
    std::uint32_t& random;            //0092d8f4, shared LCG
    std::uint8_t& gameActive;         //00934f94
    std::uint8_t& quickRace;          //00932598
    std::uint8_t& restoreProfile;     //0093259c
    std::int32_t& previousProfile;    //0092ad34
    NativeReplaySceneActivation*& currentScene; //009a1a68, same replay scene owner
};
class GameModeServices {
public:
    GameModeServices(NativeGameModeState, GameFoundationBridge&,
        resources::GameResources&, input::InputEventRuntime&,
        dagor::script::GameLuaRuntime&, const GameAudioImports&) noexcept;
    ~GameModeServices();
    void Activate();
    void Deactivate() noexcept;
    static GameModeServices& Required();
    NativeGameModeState state;
    GameFoundationBridge& foundation;
    resources::GameResources& resources;
    input::InputEventRuntime& input;
    dagor::script::GameLuaRuntime& lua;
    const GameAudioImports& audio;
};
void InitializeGameMode(); //004e1b38
void DestroyGameMode();    //004e058c
void SetGameSceneActivation(NativeReplaySceneActivation*); //006d237c
std::int32_t __stdcall GameModeChannelCallback(NativePreferenceChannel*,
    std::int32_t, std::int32_t, std::uint32_t, std::uint32_t); //004e1b1c,RET14
}

static_assert(sizeof(NativeLadaGameModeMethods) == 0x18);
static_assert(offsetof(NativeLadaGameModeMethods, startup) == 0x08);
static_assert(offsetof(NativeLadaGameModeMethods, destroy) == 0x14);
static_assert(sizeof(NativeLadaGameMode) == 0x34);
static_assert(offsetof(NativeLadaGameMode, exit) == 0x0c);
static_assert(offsetof(NativeLadaGameMode, enter) == 0x1c);
static_assert(offsetof(NativeLadaGameMode, channel) == 0x30);
