#pragma once
#include <cstddef>
#include <cstdint>

// Shared objects have several views (including overlapping fields) in the
// x86 routines. Keep offsets local to their owners and bounds-check each
// C++ view at compile time. No absolute address or loader fixup is involved.
namespace lrc::game {
template<std::size_t Size>
struct StateStorage {
    unsigned char bytes[Size];
    template<class T, std::size_t Offset = 0>
    T& get() noexcept {
        static_assert(Offset <= Size && sizeof(T) <= Size - Offset, "State view outside owner");
        return *reinterpret_cast<T*>(bytes + Offset);
    }
};
bool BindRaceAudio() noexcept;
}

extern "C" {

// Settings and initial simulation parameters
extern std::int32_t raceAmbientVideo[8];
extern std::uint8_t raceRadioEnabled;
extern std::uint32_t raceSoundFlags[5];
extern std::uint32_t raceSoundCreationMode;
extern float raceSoundScale;
extern float raceMaxDistance;
extern std::uint8_t raceSoundActive;
extern const char* raceVinylDirectory;
extern const char* raceVinylConfig;
extern const char* raceScoreTablePath;
extern const char* racePropertyName;
extern std::uint32_t raceDarkResetBits;
extern float raceNitro[5];
extern std::int32_t racePlacementMode;
extern float raceEffectScales[4];
extern float raceStep;
extern float raceThreshold;
extern float raceTimeScale;
extern float raceBlend;
extern float raceAngle;
extern float raceScale;
extern float raceUnitScale;
extern float raceUpperLimit;
extern float raceScaleDefault;
extern float raceDistanceLimit;
extern float raceParticleQuality;
extern std::int32_t raceSteps;
extern std::int32_t raceStepMode;
extern std::int32_t raceStepEnabled;
extern std::int32_t racePreviousIndex;
extern std::int32_t raceLocalActiveIndex;
extern std::int32_t racePreviousProfile;
extern std::int32_t raceSelection;
extern std::int32_t raceFallbackIndex;

// Replay, input and session
extern std::int32_t raceHistoryCapacity;
extern float raceSamplePeriod;
extern std::int32_t raceSampleCount;
extern float raceReplayRange;
extern float raceReplayScale;
extern float raceReplaySpeed;
extern float raceReplayDuration;
extern float raceReplayClock;
extern std::uint8_t raceReplayEnabled;
extern float raceReplayInterval;
extern float raceReplayStep;
extern std::uint8_t raceReplayPending;
extern std::uint8_t raceReplayPaused;
extern float raceReplayDistance;
extern std::uint8_t raceSmartMode;
extern std::uint8_t raceSuppressProgress;
extern std::uint8_t raceStopRequested;
extern std::uint8_t raceReplayReady;
extern std::uint8_t raceReplayRecording;
extern std::uint8_t raceReplayPlayback;
extern std::uint8_t raceReplayFinished;
extern std::uint8_t raceInputEnabled;
extern float raceInputMin;
extern float raceInputMax;
extern std::uint32_t raceNetworkSequence;
extern float raceConsoleSlideSpeed;
extern std::uint32_t raceConsoleOpacityBits;
extern std::int32_t raceConsoleHistoryCursor;
extern float racePerspectiveScale;
extern float raceViewportScaleX;
extern float raceViewportScaleY;
extern std::uint32_t raceAnimationRandom;
alignas(16) extern lrc::game::StateStorage<0x10> raceReplayName;
static_assert(sizeof(raceReplayName) == 0x10);
extern std::uint32_t raceReplaySample[12];
extern std::int32_t raceShopIndices[3];
extern char raceGuiScript[64];
extern char raceSettingsFile[260];
alignas(16) extern lrc::game::StateStorage<0x8> raceNetworkState;
static_assert(sizeof(raceNetworkState) == 0x8);
alignas(16) extern lrc::game::StateStorage<0x18> raceAddressMethods;
static_assert(sizeof(raceAddressMethods) == 0x18);
extern std::uint32_t raceOptions;
extern std::uint32_t raceLightingEnabled;
extern std::uint32_t raceRenderEnabled;
extern std::uint32_t raceViewportCount;
extern std::uint32_t raceLocaleDefaults[16];
extern std::uint32_t* raceLocale;

// Win32 shared objects. All buffers are zero-initialized by the linker.
alignas(16) extern lrc::game::StateStorage<0x64> raceProcess;
static_assert(sizeof(raceProcess) == 0x64);
alignas(16) extern lrc::game::StateStorage<0x48> raceDynamicActors;
static_assert(sizeof(raceDynamicActors) == 0x48);
alignas(16) extern lrc::game::StateStorage<0x40> raceJoystick;
static_assert(sizeof(raceJoystick) == 0x40);
alignas(16) extern lrc::game::StateStorage<0x30> raceAmbientMaterials;
static_assert(sizeof(raceAmbientMaterials) == 0x30);
alignas(16) extern lrc::game::StateStorage<0x30> raceRadio;
static_assert(sizeof(raceRadio) == 0x30);
alignas(16) extern lrc::game::StateStorage<0x31c> raceGameAudio;
static_assert(sizeof(raceGameAudio) == 0x31c);
alignas(16) extern lrc::game::StateStorage<0x5cc> raceVideo;
static_assert(sizeof(raceVideo) == 0x5cc);
alignas(16) extern lrc::game::StateStorage<0xcc> raceAudioSystem;
static_assert(sizeof(raceAudioSystem) == 0xcc);
alignas(16) extern lrc::game::StateStorage<0x3d4> raceVinyls;
static_assert(sizeof(raceVinyls) == 0x3d4);
alignas(16) extern lrc::game::StateStorage<0x244> raceFactories;
static_assert(sizeof(raceFactories) == 0x244);
alignas(16) extern lrc::game::StateStorage<0xe0> raceSpatial;
static_assert(sizeof(raceSpatial) == 0xe0);
alignas(16) extern lrc::game::StateStorage<0x2e0> raceVehiclePhysics;
static_assert(sizeof(raceVehiclePhysics) == 0x2e0);
alignas(16) extern lrc::game::StateStorage<0x148> raceControls;
static_assert(sizeof(raceControls) == 0x148);
alignas(16) extern lrc::game::StateStorage<0x538> raceEffects;
static_assert(sizeof(raceEffects) == 0x538);
alignas(16) extern lrc::game::StateStorage<0xb8> raceScoreHud;
static_assert(sizeof(raceScoreHud) == 0xb8);
alignas(16) extern lrc::game::StateStorage<0x3a0> racePlayers;
static_assert(sizeof(racePlayers) == 0x3a0);
alignas(16) extern lrc::game::StateStorage<0x244> raceReplay;
static_assert(sizeof(raceReplay) == 0x244);
alignas(16) extern lrc::game::StateStorage<0x9c> raceInput;
static_assert(sizeof(raceInput) == 0x9c);
alignas(16) extern lrc::game::StateStorage<0xf0> raceHud;
static_assert(sizeof(raceHud) == 0xf0);
alignas(16) extern lrc::game::StateStorage<0x2dc> raceShop;
static_assert(sizeof(raceShop) == 0x2dc);
alignas(16) extern lrc::game::StateStorage<0x50> raceWidgets;
static_assert(sizeof(raceWidgets) == 0x50);
alignas(16) extern lrc::game::StateStorage<0xf0> raceMinimap;
static_assert(sizeof(raceMinimap) == 0xf0);
alignas(16) extern lrc::game::StateStorage<0x134> raceNetwork;
static_assert(sizeof(raceNetwork) == 0x134);
alignas(16) extern lrc::game::StateStorage<0x334> raceDevices;
static_assert(sizeof(raceDevices) == 0x334);
alignas(16) extern lrc::game::StateStorage<0x30> raceAddressImports;
static_assert(sizeof(raceAddressImports) == 0x30);
alignas(16) extern lrc::game::StateStorage<0x400> raceNetworkText;
static_assert(sizeof(raceNetworkText) == 0x400);
alignas(16) extern lrc::game::StateStorage<0x1f20> raceDialogs;
static_assert(sizeof(raceDialogs) == 0x1f20);
alignas(16) extern lrc::game::StateStorage<0x436c0> raceSceneShadows;
static_assert(sizeof(raceSceneShadows) == 0x436c0);
alignas(16) extern lrc::game::StateStorage<0x12a4> raceWorldTransform;
static_assert(sizeof(raceWorldTransform) == 0x12a4);
alignas(16) extern lrc::game::StateStorage<0x40> raceConsole;
static_assert(sizeof(raceConsole) == 0x40);
alignas(16) extern lrc::game::StateStorage<0x27720> raceCamera;
static_assert(sizeof(raceCamera) == 0x27720);
alignas(16) extern lrc::game::StateStorage<0x3a8> raceScene;
static_assert(sizeof(raceScene) == 0x3a8);
alignas(16) extern lrc::game::StateStorage<0x400> raceRenderModules;
static_assert(sizeof(raceRenderModules) == 0x400);
alignas(16) extern lrc::game::StateStorage<0x148> raceVehicleEffects;
static_assert(sizeof(raceVehicleEffects) == 0x148);
alignas(16) extern lrc::game::StateStorage<0x6c> raceControllers;
static_assert(sizeof(raceControllers) == 0x6c);
alignas(16) extern lrc::game::StateStorage<0x358> raceSceneTiming;
static_assert(sizeof(raceSceneTiming) == 0x358);
alignas(16) extern lrc::game::StateStorage<0xa8> raceDecals;
static_assert(sizeof(raceDecals) == 0xa8);
alignas(16) extern lrc::game::StateStorage<0x174> raceFrame;
static_assert(sizeof(raceFrame) == 0x174);
alignas(16) extern lrc::game::StateStorage<0x10680> raceProjection;
static_assert(sizeof(raceProjection) == 0x10680);
alignas(16) extern lrc::game::StateStorage<0x79a0> raceEditor;
static_assert(sizeof(raceEditor) == 0x79a0);
alignas(16) extern lrc::game::StateStorage<0x400> raceNetworkError;
static_assert(sizeof(raceNetworkError) == 0x400);
extern void* raceWinCreateDirectoryA;
extern void* raceWinFreeLibrary;
extern void* raceWinGetProcAddress;
extern void* raceWinLoadLibraryA;
extern void* raceWinGetModuleFileNameA;
extern void* raceWinGetTickCount;
extern void* raceWinGetLastError;
extern void* raceWinSleepEx;
extern void* raceWinEnterCriticalSection;
extern void* raceWinLeaveCriticalSection;
extern void* raceWinVirtualAlloc;
extern void* raceWinVirtualFree;
extern void* raceFmodgetMasterChannelGroup;
extern void* raceFmodsetVolume;
extern void* raceFmodPlaySound;
extern void* raceFmodSetPriority;
extern void* raceFmodSetChannelVolume;
}
