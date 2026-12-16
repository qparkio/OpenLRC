#include "GameState.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern "C" {

// Settings and initial simulation parameters
std::int32_t raceAmbientVideo[8] = {0, 0, -1, -1};
std::uint8_t raceRadioEnabled = 1;
std::uint32_t raceSoundFlags[5] = {1, 1, 1, 1, 1};
std::uint32_t raceSoundCreationMode = 64;
float raceSoundScale = 1.0f;
float raceMaxDistance = 3.402823466e+38f;
std::uint8_t raceSoundActive = 1;
const char* raceVinylDirectory = "resources/Vinyls";
const char* raceVinylConfig = "resources/Vinyls/Vinyls.blk";
const char* raceScoreTablePath = "resources/game/score_levels.tab";
const char* racePropertyName = "Property";
std::uint32_t raceDarkResetBits = 0x40000000u;
float raceNitro[5] = {1.0f, 0.01f, 0.01f, 0.01f, 1.0f};
std::int32_t racePlacementMode = 1;
float raceEffectScales[4] = {5.0f, 0.5f, 3.0f, 5.0f};
float raceStep = 0.01f;
float raceThreshold = 20.0f;
float raceTimeScale = 0.01f;
float raceBlend = 0.5f;
float raceAngle = 45.0f;
float raceScale = 2.0f;
float raceUnitScale = 1.0f;
float raceUpperLimit = 1e+10f;
float raceScaleDefault = 1.0f;
float raceDistanceLimit = 1e+10f;
float raceParticleQuality = 1.0f;
std::int32_t raceSteps = 4;
std::int32_t raceStepMode = 1;
std::int32_t raceStepEnabled = 1;
std::int32_t racePreviousIndex = -1;
std::int32_t raceLocalActiveIndex = -1;
std::int32_t racePreviousProfile = -1;
std::int32_t raceSelection = -1;
std::int32_t raceFallbackIndex = -1;

// Replay, input and session
std::int32_t raceHistoryCapacity = 30;
float raceSamplePeriod = 0.5f;
std::int32_t raceSampleCount = 4;
float raceReplayRange = 40.0f;
float raceReplayScale = 2.0f;
float raceReplaySpeed = 1.0f;
float raceReplayDuration = 10.0f;
float raceReplayClock = 0.0f;
std::uint8_t raceReplayEnabled = 1;
float raceReplayInterval = 0.05f;
float raceReplayStep = 0.01f;
std::uint8_t raceReplayPending = 0;
std::uint8_t raceReplayPaused = 0;
float raceReplayDistance = 200.0f;
std::uint8_t raceSmartMode = 0;
std::uint8_t raceSuppressProgress = 0;
std::uint8_t raceStopRequested = 0;
std::uint8_t raceReplayReady = 1;
std::uint8_t raceReplayRecording = 0;
std::uint8_t raceReplayPlayback = 0;
std::uint8_t raceReplayFinished = 0;
std::uint8_t raceInputEnabled = 0;
float raceInputMin = 15.0f;
float raceInputMax = 100.0f;
std::uint32_t raceNetworkSequence = 1u;
float raceConsoleSlideSpeed = 1400.0f;
std::uint32_t raceConsoleOpacityBits = 0x3f000000u;
std::int32_t raceConsoleHistoryCursor = -1;
float racePerspectiveScale = 1.3f;
float raceViewportScaleX = 1.0f;
float raceViewportScaleY = 1.0f;
std::uint32_t raceAnimationRandom = 1234567u;
alignas(16) lrc::game::StateStorage<0x10> raceReplayName = {};
std::uint32_t raceReplaySample[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2};
std::int32_t raceShopIndices[3] = {-1, -1, -1};
char raceGuiScript[64] = "scripts/luasys/gui.lua";
char raceSettingsFile[260] = "settings.ini";
alignas(16) lrc::game::StateStorage<0x8> raceNetworkState = {};
alignas(16) lrc::game::StateStorage<0x18> raceAddressMethods = {};
std::uint32_t raceOptions = 1u;
std::uint32_t raceLightingEnabled = 1u;
std::uint32_t raceRenderEnabled = 1u;
std::uint32_t raceViewportCount = 1u;
std::uint32_t raceLocaleDefaults[16] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1};
std::uint32_t* raceLocale = raceLocaleDefaults;

// Win32 shared objects. All buffers are zero-initialized by the linker.
alignas(16) lrc::game::StateStorage<0x64> raceProcess = {};
alignas(16) lrc::game::StateStorage<0x48> raceDynamicActors = {};
alignas(16) lrc::game::StateStorage<0x40> raceJoystick = {};
alignas(16) lrc::game::StateStorage<0x30> raceAmbientMaterials = {};
alignas(16) lrc::game::StateStorage<0x30> raceRadio = {};
alignas(16) lrc::game::StateStorage<0x31c> raceGameAudio = {};
alignas(16) lrc::game::StateStorage<0x5cc> raceVideo = {};
alignas(16) lrc::game::StateStorage<0xcc> raceAudioSystem = {};
alignas(16) lrc::game::StateStorage<0x3d4> raceVinyls = {};
alignas(16) lrc::game::StateStorage<0x244> raceFactories = {};
alignas(16) lrc::game::StateStorage<0xe0> raceSpatial = {};
alignas(16) lrc::game::StateStorage<0x2e0> raceVehiclePhysics = {};
alignas(16) lrc::game::StateStorage<0x148> raceControls = {};
alignas(16) lrc::game::StateStorage<0x538> raceEffects = {};
alignas(16) lrc::game::StateStorage<0xb8> raceScoreHud = {};
alignas(16) lrc::game::StateStorage<0x3a0> racePlayers = {};
alignas(16) lrc::game::StateStorage<0x244> raceReplay = {};
alignas(16) lrc::game::StateStorage<0x9c> raceInput = {};
alignas(16) lrc::game::StateStorage<0xf0> raceHud = {};
alignas(16) lrc::game::StateStorage<0x2dc> raceShop = {};
alignas(16) lrc::game::StateStorage<0x50> raceWidgets = {};
alignas(16) lrc::game::StateStorage<0xf0> raceMinimap = {};
alignas(16) lrc::game::StateStorage<0x134> raceNetwork = {};
alignas(16) lrc::game::StateStorage<0x334> raceDevices = {};
alignas(16) lrc::game::StateStorage<0x30> raceAddressImports = {};
alignas(16) lrc::game::StateStorage<0x400> raceNetworkText = {};
alignas(16) lrc::game::StateStorage<0x1f20> raceDialogs = {};
alignas(16) lrc::game::StateStorage<0x436c0> raceSceneShadows = {};
alignas(16) lrc::game::StateStorage<0x12a4> raceWorldTransform = {};
alignas(16) lrc::game::StateStorage<0x40> raceConsole = {};
alignas(16) lrc::game::StateStorage<0x27720> raceCamera = {};
alignas(16) lrc::game::StateStorage<0x3a8> raceScene = {};
alignas(16) lrc::game::StateStorage<0x400> raceRenderModules = {};
alignas(16) lrc::game::StateStorage<0x148> raceVehicleEffects = {};
alignas(16) lrc::game::StateStorage<0x6c> raceControllers = {};
alignas(16) lrc::game::StateStorage<0x358> raceSceneTiming = {};
alignas(16) lrc::game::StateStorage<0xa8> raceDecals = {};
alignas(16) lrc::game::StateStorage<0x174> raceFrame = {};
alignas(16) lrc::game::StateStorage<0x10680> raceProjection = {};
alignas(16) lrc::game::StateStorage<0x79a0> raceEditor = {};
alignas(16) lrc::game::StateStorage<0x400> raceNetworkError = {};
void* raceWinCreateDirectoryA = reinterpret_cast<void*>(&::CreateDirectoryA);
void* raceWinFreeLibrary = reinterpret_cast<void*>(&::FreeLibrary);
void* raceWinGetProcAddress = reinterpret_cast<void*>(&::GetProcAddress);
void* raceWinLoadLibraryA = reinterpret_cast<void*>(&::LoadLibraryA);
void* raceWinGetModuleFileNameA = reinterpret_cast<void*>(&::GetModuleFileNameA);
void* raceWinGetTickCount = reinterpret_cast<void*>(&::GetTickCount);
void* raceWinGetLastError = reinterpret_cast<void*>(&::GetLastError);
void* raceWinSleepEx = reinterpret_cast<void*>(&::SleepEx);
void* raceWinEnterCriticalSection = reinterpret_cast<void*>(&::EnterCriticalSection);
void* raceWinLeaveCriticalSection = reinterpret_cast<void*>(&::LeaveCriticalSection);
void* raceWinVirtualAlloc = reinterpret_cast<void*>(&::VirtualAlloc);
void* raceWinVirtualFree = reinterpret_cast<void*>(&::VirtualFree);
void* raceFmodgetMasterChannelGroup = nullptr;
void* raceFmodsetVolume = nullptr;
void* raceFmodPlaySound = nullptr;
void* raceFmodSetPriority = nullptr;
void* raceFmodSetChannelVolume = nullptr;
}

bool lrc::game::BindRaceAudio() noexcept {
    // Keep the module loaded for the lifetime of the FMOD dispatch entries.
    static HMODULE audio = LoadLibraryA("fmodex.dll");
    if (!audio) return false;
    raceFmodgetMasterChannelGroup = reinterpret_cast<void*>(GetProcAddress(audio,
        "?getMasterChannelGroup@System@FMOD@@QAG?AW4FMOD_RESULT@@PAPAVChannelGroup@2@@Z"));
    raceFmodsetVolume = reinterpret_cast<void*>(GetProcAddress(audio,
        "?setVolume@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@M@Z"));
    raceFmodPlaySound = reinterpret_cast<void*>(GetProcAddress(audio,
        "?playSound@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_CHANNELINDEX@@PAVSound@2@_NPAPAVChannel@2@@Z"));
    raceFmodSetPriority = reinterpret_cast<void*>(GetProcAddress(audio,
        "?setPriority@Channel@FMOD@@QAG?AW4FMOD_RESULT@@H@Z"));
    raceFmodSetChannelVolume = reinterpret_cast<void*>(GetProcAddress(audio,
        "?setVolume@Channel@FMOD@@QAG?AW4FMOD_RESULT@@M@Z"));
    return raceFmodgetMasterChannelGroup && raceFmodsetVolume &&
           raceFmodPlaySound && raceFmodSetPriority && raceFmodSetChannelVolume;
}
