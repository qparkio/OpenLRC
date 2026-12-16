#pragma once
#include "GameAudioRuntime.h"
#include "GameGarageTextureCapture.h"

namespace lrc::game {
struct NativeGameAudioHandle {
    std::uint8_t unknown00[0x10];
    std::uint32_t flags; //00414c90 marks bits1/2; this is not ObjectSound.looping
};
struct NativeGameRadioStation;
struct NativeGameRadioStationMethods {
    std::uintptr_t unknown00;
    void (__thiscall* release)(NativeGameRadioStation*); //+04,00414c90 calls with no stack arguments
};
struct NativeGameRadioStation { const NativeGameRadioStationMethods* methods; };
struct NativeAudioEventCategoryMethods {
    std::uintptr_t unknown00[12];
    std::int32_t (__stdcall* setMute)(NativeAudioEventCategory*, bool); //+30, return discarded
};
struct NativeAudioEventCategory { const NativeAudioEventCategoryMethods* methods; };

struct NativeGameAudioSceneState {
    std::uint32_t& channelState; //00930280
    NativeGameRenderModule& module; //00930284, same registered native RenderModule
    NativeGameRadioStation*& radio; //00930298
    ScoreNativeTable<NativeGameAudioHandle*>& firstSounds; //009302a4..b0
    ScoreNativeTable<NativeGameAudioHandle*>& secondSounds; //009302b4..c0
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
void __fastcall StopGameAudio(std::uint8_t forceRadioRelease); //00414c90,plainRET
static_assert(offsetof(NativeGameAudioHandle, flags) == 0x10);
static_assert(offsetof(NativeAudioEventCategoryMethods, setMute) == 0x30);
}
