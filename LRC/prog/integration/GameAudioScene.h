#pragma once
#include "GameAudioRuntime.h"
#include "GameGarageTextureCapture.h"

namespace lrc::game {
struct NativePauseOverlay {
    NativeGameRenderModule module;
    dagor_native::dx9::Texture2DRecord* texture;
    int width, height;
};
static_assert(offsetof(NativePauseOverlay, texture) == 0x14 && sizeof(NativePauseOverlay) == 0x20);
struct NativeAudioEventCategoryMethods {
    std::uintptr_t unknown00[12];
    std::int32_t (__stdcall* setMute)(NativeAudioEventCategory*, bool); //+30, return discarded
};
struct NativeAudioEventCategory { const NativeAudioEventCategoryMethods* methods; };

struct NativeGameAudioSceneState {
    std::uint32_t& paused;
    NativePauseOverlay& overlay;
    ScoreNativeTable<NativeGameRenderModule*>& updating;
    ScoreNativeTable<NativeGameRenderModule*>& drawing;
    NativeAudioEventSystem*& events; //00930b60, same GameAudioRuntime owner
};
class GameAudioSceneServices {
public:
    GameAudioSceneServices(NativeGameAudioSceneState, GameModeServices&,
        GameFoundationBridge&, NativeGameRenderModules&, const GameAudioImports&) noexcept;
    ~GameAudioSceneServices();
    void Activate();
    void Deactivate() noexcept;
    static GameAudioSceneServices& Required();
    NativeGameAudioSceneState state;
    GameModeServices& mode;
    GameFoundationBridge& foundation;
    NativeGameRenderModules& modules;
    const GameAudioImports& imports;
};
void ReleaseGamePauseFrame();
void PauseGameScene();
void RefreshGamePauseFrame();
void __fastcall StopGameAudio(std::uint8_t releaseTexture); //00414c90,plainRET
static_assert(offsetof(NativeAudioEventCategoryMethods, setMute) == 0x30);
}
