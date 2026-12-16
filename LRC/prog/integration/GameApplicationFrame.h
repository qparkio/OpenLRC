#pragma once
#include "GameProcessVideo.h"
#include "GameGuiSimpleFontInput.h"
#include "GameGarageTextureCapture.h"
#include "GameDeferredActions.h"
#include "game/GameRendererRoutines.h"
#include "game/GameCubemap.h"
#include "core/RecoveredApplicationWindow.h"
#include "include/video_frame_services.h"
#include "core/ConsoleDisplay.h"

namespace lrc::game {
// The GUI quit/game callbacks enqueue into the same original frame queue.
using NativeGameDeferredAction = NativeDeferredAction;
using NativeGameDeferredActionMethods = NativeDeferredActionMethods;
struct NativeGameLegacyVideo;
struct NativeGameLegacyVideoMethods {
    void (__thiscall* destroy)(NativeGameLegacyVideo*,std::uint32_t);
    std::uintptr_t unknown04;
    std::uint32_t (__thiscall* advance)(NativeGameLegacyVideo*); //71bb54,AL
    void (__thiscall* draw)(NativeGameLegacyVideo*,std::int32_t); //71bb38,RET4
};
struct NativeGameLegacyVideo {const NativeGameLegacyVideoMethods* methods;};
struct NativeGameFrameOverlay;
struct NativeGameFrameOverlayMethods {void (__thiscall* draw)(NativeGameFrameOverlay*);};
struct NativeGameFrameOverlay {const NativeGameFrameOverlayMethods* methods;};
struct GameApplicationFrameState {
    ScoreNativeTable<NativeGameDeferredAction*>& deferred; //009a12a4..b3
    NativeGameGuiSimpleFontInput*& receiver; //009a1244,same GUI owner
    NativeGameLegacyVideo*& legacyVideo; //009b2630
    std::uint8_t& legacyVideoActive; //009b2634
    NativeGameFrameOverlay*& overlay; //009a1210
    NativeGameRenderModules& renderModules; //009a1488
    NativeGameHdrTextureOwner*& hdr; //00934dd4
    std::uint32_t& lastTick; //009b55e8
    std::int32_t& fpsMilliseconds; //009a12d0
    std::int32_t& fpsFrames; //009a12d4
    float& averageFps; //009a12d8
    float& minimumFps; //0092d1b0
    float& maximumFps; //009a12dc
    std::uint32_t& lastRenderTick; //0092d1b8,PEffffffff
    std::uint64_t& updateCycles; //009a1280
    std::uint64_t& frameCount; //009a1288
    std::uint64_t& totalFrameMilliseconds; //009a1290
    std::uint32_t& gameMilliseconds; //009a1354
    std::uint32_t& presented; //0092d1b4,PE1
    std::uint8_t& wire; //009a1214
    std::uint8_t& statistics; //009a1350
    std::uint8_t& screenshot; //009a1248,same GUI key flag
    std::uint8_t& cubeScreenshot; //009a124c,same GUI key flag
    std::uint8_t& resetClock; //0092d8ec
    std::uint32_t& screenshotCounter; //0092d1a8
    std::uint32_t& cubeScreenshotCounter; //0092d1ac
    std::int32_t& screenshotJpegQuality; //0092d1bc
    NativeGameCamera& camera; //009799c0, same world/cubemap camera
};
class GameApplicationFrameServices final {
public:
    GameApplicationFrameServices(GameApplicationFrameState,GameProcessFoundation&,
        GameProcessInput&,GameProcessVideo&,
        dagor_native::dx9::VideoDeviceRecovery&,
        dagor_native::dx9::VideoMessagePump&,
        input::ApplicationWindowRuntime&,console::ConsoleDisplayState&) noexcept;
    ~GameApplicationFrameServices();
    void Activate();
    void Deactivate() noexcept;
    static GameApplicationFrameServices& Required();
    void WorkCycle(); //0068ebe8
    void DrawFrame(std::int32_t); //0068ef68/0068ef80/0071bb38
    GameApplicationFrameState state;
    GameProcessFoundation& foundation;
    GameProcessInput& input;
    GameProcessVideo& video;
    dagor_native::dx9::VideoDeviceRecovery& device;
    dagor_native::dx9::VideoMessagePump& messages;
    input::ApplicationWindowRuntime& window;
    console::ConsoleDisplayState& console;
};
void CheckGameVideoDevice(); //690b28,existing Engine source
void PumpGameWindowMessages(); //68eb58,existing Engine source
std::int32_t __fastcall GameApplicationWindowCallback(void*,std::uint32_t,std::uint32_t,std::int32_t); //6d0370
void SetGameVideoFramePainter(dagor_native::dx9::VideoFramePainter*); //68ea44
void AdvanceGameLegacyVideo(); //71bb54
void DrawGameDebugGeometry(); //67f9d0
void CaptureGameScreenshot(); //68f204
void CaptureGameCubeScreenshot(); //68f950
//Binding only: these reference the frame owner's cells; they own no storage.
void BindGameFrameCapture(GameApplicationFrameServices&) noexcept;
void UnbindGameFrameCapture(GameApplicationFrameServices&) noexcept;
}
