#pragma once
#include "GameFoundationBridge.h"
#include "game/ScoreNativeStorage.h"
#include "recovery/foundation_lifecycle.h"
#include "include/video_frame_services.h"
#include <array>

namespace lrc::game {
using NativeGameStartupProgressCallback = void (*)();
struct GameStartupProgressState {
    NativeScoreString& filename; //00930bd4, extension replaced by.stat.bin
    std::int32_t& expectedMilliseconds; //00930be4
    ScoreNativeTable<std::int32_t>& durations; //00930be8, captured00930bf4 allocator
    std::int32_t& currentPoint; //00930bf8
    std::int32_t& actualMilliseconds; //00930bfc
    std::int32_t& completedMilliseconds; //00930c00
    std::uint32_t& previousMilliseconds; //00930c04
    std::array<dagor_native::dx9::TextureResourceRecord*,3>& textures; //00930c08..10, existing DX9 resource prefix
    std::int32_t& expectedPoints; //0092a6b0
    float& lastFraction; //0092a6b4
    NativeGameStartupProgressCallback& progressCallback; //009b55ec, shared Engine loading callback
};
struct GameStartupProgressEngine {
    virtual ~GameStartupProgressEngine() = default;
    virtual void RenderFrame(std::uint32_t flags) = 0; //0068ef80, ECX=0 in progress.cpp
};
// The initial process boot has a known list of completed service phases,
// before the core font vertex buffer is available. These explicit host
// endpoints keep that composition separate from legacy scene estimates.
// Null endpoints retain the recovered scene/font path below.
struct GameStartupProgressHostBindings {
    void* context = nullptr;
    float (*phaseFraction)(void*, float recoveredFraction) = nullptr;
    void (*drawRectangle)(void*, float left, float top, float right, float bottom,
        std::uint32_t width, std::uint32_t height, std::uint32_t color) = nullptr;
};
class GameStartupProgressServices {
public:
    GameStartupProgressServices(GameStartupProgressState state, GameFoundationBridge& foundation,
        foundation::EngineClock& clock, foundation::LifecycleExitRegistration exits,
        dagor_native::dx9::VideoDeviceRecovery& device, GameStartupProgressEngine& engine) noexcept
        : state(state), foundation(foundation), clock(clock), exits(exits), device(device), engine(engine) {}
    ~GameStartupProgressServices();
    void Activate();
    void Deactivate() noexcept;
    static GameStartupProgressServices& Required();
    void InitializeStorage(); //00438b90, two real allocator captures and CRT exits
    GameStartupProgressState state;
    GameFoundationBridge& foundation;
    foundation::EngineClock& clock;
    foundation::LifecycleExitRegistration exits;
    dagor_native::dx9::VideoDeviceRecovery& device;
    GameStartupProgressEngine& engine;
    GameStartupProgressHostBindings host;
};
void __fastcall StartGameStartupProgress(const char* sceneName, std::int32_t expectedPoints); //0043837c
void GameStartupProgressPoint(); //0043888c, same callback published at009b55ec
void FinishGameStartupProgress(); //00438730
void __stdcall DrawGameStartupProgress(float fraction, float elapsedSeconds); //00438a84,RET8
}
