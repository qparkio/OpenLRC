#include "GameApplicationFrame.h"
#include "GameState.h"
#include "GameRenderCache.h"
#include "GameSplashPainter.h"
#include "GameProcessGui.h"
#include "game/GameRendererRoutines.h"
#include "memory/MoreCore.h"
#include "LrcLog.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
GameApplicationFrameServices* activeFrame;
std::int32_t tickDifference(std::uint32_t current,std::uint32_t previous) {
    const auto difference=current-previous;
    const auto sign=0u-(difference>>31);
    const auto magnitude=(difference^sign)-sign;
    std::int32_t value;std::memcpy(&value,&magnitude,4);return value;
}
std::int32_t scaledTenMilliseconds(std::int32_t elapsed,const float& scale) {
    std::int32_t result;std::uint16_t originalControl,truncatingControl;
    const float ten=10.0f;
    __asm {
        mov eax,scale
        fld ten
        fmul dword ptr [eax]
        fild elapsed
        faddp st(1),st(0)
        fnstcw originalControl
        mov ax,originalControl
        or ax,0c00h
        mov truncatingControl,ax
        fldcw truncatingControl
        fistp result
        fldcw originalControl
    }
    return result;
}
struct PainterLifecycle {
    std::uintptr_t prefix[4];
    void (__thiscall* bind)(dx::VideoFramePainter*);
    void (__thiscall* replaced)(dx::VideoFramePainter*,dx::VideoFramePainter*);
    void (__thiscall* destroy)(dx::VideoFramePainter*,std::uint32_t);
};
const PainterLifecycle& painterLifecycle(dx::VideoFramePainter& painter) {
    return *reinterpret_cast<const PainterLifecycle*>(painter.methods);
}
}
GameApplicationFrameServices::GameApplicationFrameServices(GameApplicationFrameState state,
    GameProcessFoundation& foundation,GameProcessInput& input,GameProcessVideo& video,
    dx::VideoDeviceRecovery& device,dx::VideoMessagePump& messages,
    input::ApplicationWindowRuntime& window,console::ConsoleDisplayState& console) noexcept
    :state(state),foundation(foundation),input(input),video(video),device(device),messages(messages),window(window),console(console) {}
GameApplicationFrameServices::~GameApplicationFrameServices() {Deactivate();}
void GameApplicationFrameServices::Activate() {
    if(activeFrame&&activeFrame!=this) throw std::logic_error("The process frame runtime is already active");
    activeFrame=this;
    BindGameFrameCapture(*this);
}
void GameApplicationFrameServices::Deactivate() noexcept {
    if(activeFrame==this) {UnbindGameFrameCapture(*this);activeFrame=nullptr;}
}
GameApplicationFrameServices& GameApplicationFrameServices::Required() {
    if(!activeFrame) throw std::logic_error("The process frame runtime is required");
    return *activeFrame;
}
void CheckGameVideoDevice() {dx::CheckVideoDevice(GameApplicationFrameServices::Required().device);}
void PumpGameWindowMessages() {dx::PumpVideoMessages(GameApplicationFrameServices::Required().messages);}
std::int32_t __fastcall GameApplicationWindowCallback(void* handle,std::uint32_t message,
    std::uint32_t wparam,std::int32_t lparam) {
    auto& owner=GameApplicationFrameServices::Required();
    auto& view=owner.window.state;
    auto& nativeWindow=owner.video.Window();
    //Explicit publication to the existing typed ApplicationWindowState view.
    //The DX9 window thunk has already evaluated/mutated these native cells.
    view.windowed=owner.video.Globals().windowed;
    view.highPriority=owner.input.Cpu().highPriority;
    view.active=nativeWindow.flag92D184;
    view.focusLost=nativeWindow.pending9A1230;
    if (owner.input.HandleWindowInputMessage(handle,message,wparam,lparam,view.windowed != 0))
        GameProcessGui::CancelMouseCaptureIfActive();
    const auto result=input::DispatchApplicationWindowMessage(owner.window,handle,message,wparam,
        static_cast<std::uint32_t>(lparam));
    nativeWindow.flag92D184=view.active;
    nativeWindow.pending9A1230=view.focusLost;
    return result;
}
void SetGameVideoFramePainter(dx::VideoFramePainter* painter) { //0068ea44
    auto& current=GameProcessVideo::Required().Painter();
    if(current==painter) return;
    if(auto* previous=current) painterLifecycle(*previous).replaced(previous,painter);
    current=painter;
    if(painter) painterLifecycle(*painter).bind(painter);
}
void AdvanceGameLegacyVideo() { //0071bb54
    auto& state=GameApplicationFrameServices::Required().state;
    auto* player=state.legacyVideo;
    if(!player) {state.legacyVideoActive=0;return;}
    if(!(player->methods->advance(player)&0xffu)) {
        if(auto* current=state.legacyVideo) {state.legacyVideoActive=0;current->methods->destroy(current,1);}
        state.legacyVideo=nullptr;
    }
}
void GameApplicationFrameServices::WorkCycle() { //0068ebe8
    static int s_cycleCount = 0;
    if (s_cycleCount < 10 || (s_cycleCount % 100 == 0 && s_cycleCount < 1000) || (s_cycleCount % 1000 == 0)) {
        LrcLog("[FRAME] WorkCycle #%d\n", s_cycleCount);
    }
    ++s_cycleCount;
    auto& queue=state.deferred;
    while(queue.count) {
        auto* action=queue.entries[0];
        const auto remaining=queue.count-1;
        if(remaining>0) std::memmove(queue.entries,queue.entries+1,static_cast<std::size_t>(remaining)*4);
        --queue.count;
        if(action) {action->methods->execute(action);action->methods->destroy(action,1);}
    }
    const auto pending=foundation.Modules().Requested(0xffffffffu);
    if(pending&0x80000000u) {
        const auto mask=pending&0x7fffffffu;
        const auto start=foundation::ReadEngineMilliseconds(foundation.Clock());
        console::WriteConsoleText(console,"\nRestarting...\n"); //009f9b78
        foundation.Modules().Shutdown(mask,foundation.Clock(),foundation.Lifecycle());
        foundation.Modules().Initialize(mask,foundation.Clock(),foundation.Time(),foundation.Lifecycle());
        const auto elapsed=foundation::ReadEngineMilliseconds(foundation.Clock())-start;
        console::PrintConsole(console,console::CrtConsoleFormatting(),"\n\nRestarted in %d ms\n",elapsed); //009f9b88
        state.lastTick=foundation::ReadEngineMilliseconds(foundation.Clock());
    }
    PumpGameWindowMessages();
    input.PumpAcquisitions(window.state.active != 0);
    BeginGameRenderModuleTick(state.renderModules);
    const auto current=foundation::ReadEngineMilliseconds(foundation.Clock());
    auto milliseconds=tickDifference(current,state.lastTick);
    const bool limitRender=!video.Globals().unlimitedFrameRate;
    if(milliseconds<10&&limitRender) {
        ::MsgWaitForMultipleObjectsEx(0, nullptr, 10-milliseconds, QS_ALLINPUT, MWMO_ALERTABLE);
        return;
    }
    state.lastTick=current-static_cast<std::uint32_t>(milliseconds%10);
    if(milliseconds>250) milliseconds=250;
    volatile const auto startCycles=__rdtsc();
    std::int32_t scaled=0;
    const bool isGamePaused = raceGameAudio.get<std::uint32_t>() != 0;
    while(milliseconds>=10) {
        const auto accumulated=state.fpsMilliseconds+10;
        if(accumulated>=1000) {
            state.averageFps=accumulated?static_cast<float>(1000.0L*state.fpsFrames/accumulated):0.0f;
            state.fpsMilliseconds=0;state.fpsFrames=0;state.minimumFps=1000.0f;state.maximumFps=0.0f;
        } else state.fpsMilliseconds=accumulated;
        if(state.legacyVideoActive) AdvanceGameLegacyVideo();
        const bool advance = !isGamePaused;
        if (advance) {
            if(auto* receiver=state.receiver) receiver->methods->beginFrame(receiver);
            state.gameMilliseconds+=10;
        }
        //The existing mouse backend stores deltaX/deltaY/wheel bits here.
        input.Mouse().state.additional[0]=0;input.Mouse().state.additional[1]=0;input.Mouse().state.additional[2]=0;
        if (advance) scaled=scaledTenMilliseconds(scaled,state.renderModules.timeScale);
        milliseconds-=10;
    }
    volatile const auto endCycles=__rdtsc();
    CheckGameVideoDevice();
    if(!state.presented) {
        auto* driver=video.Driver().current;
        if(!dx::Methods(*driver).Present(driver,1)) {
            foundation.Diagnostics().SetContext("../..\\prog/engine/core\\core.cpp",0x319);
            driver=video.Driver().current;
            foundation.Diagnostics().FatalWithShutdown("Driver3d error:\n%s",dx::Methods(*driver).GetDriverDiagnostic(driver));
        }
    }
    DrawFrame(scaled);
    if(video.RendererModule().timingMarker0!=-1) (void)memory::PeakCommittedMemory(foundation.MoreCoreState());
    ResetGameRenderCacheCounters();
    if(state.screenshot) {CaptureGameScreenshot();state.screenshot=0;}
    if(state.cubeScreenshot) {CaptureGameCubeScreenshot();state.cubeScreenshot=0;}
    CheckGameVideoDevice();
    auto* driver=video.Driver().current;
    state.presented=dx::Methods(*driver).Present(driver,0);
    if(state.resetClock) {foundation::ResetEngineTime(foundation.Time(),foundation.Clock());state.resetClock=0;}
}
void GameApplicationFrameServices::DrawFrame(std::int32_t milliseconds) { //0068ef68/0068ef80
    static int s_drawCount = 0;
    if (s_drawCount < 10 || (s_drawCount % 100 == 0 && s_drawCount < 1000) || (s_drawCount % 1000 == 0)) {
        LrcLog("[FRAME] DrawFrame #%d (dt=%d ms, presented=%u, painter=%p)\n",
            s_drawCount, milliseconds, state.presented, video.Painter());
    }
    ++s_drawCount;
    if(state.legacyVideoActive) {
        if(auto* player=state.legacyVideo) {player->methods->draw(player,milliseconds);return;} //0071bb38
    }
    std::uint8_t drawPainter=video.Painter()!=nullptr,clear=0;
    if(auto* receiver=state.receiver) receiver->methods->unused0c(receiver,
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&drawPainter)),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&clear)));
    const auto start=__rdtsc();
    if(drawPainter) {auto* painter=video.Painter();painter->methods->Prepare(painter,static_cast<std::uint32_t>(milliseconds));}
    if(auto* receiver=state.receiver) receiver->methods->update(receiver,milliseconds);
    state.updateCycles=__rdtsc()-start;
    auto* driver=video.Driver().current;
    if(dx::Methods(*driver).BeginScene(driver)) {
        if(drawPainter) {
            if(state.wire) {driver=video.Driver().current;dx::Methods(*driver).SetWireframe(driver,1);}
            if(auto* painter=video.Painter()) painter->methods->Draw(painter);
            if(state.wire) {driver=video.Driver().current;dx::Methods(*driver).SetWireframe(driver,0);}
            if(auto* overlay=state.overlay) overlay->methods->draw(overlay);
        } else if(clear || !state.receiver) {
            std::uint32_t width,height;
            driver=video.Driver().current;dx::Methods(*driver).GetRenderTargetSize(driver,&width,&height);
            driver=video.Driver().current;dx::Methods(*driver).SetViewport(driver,0,0,width,height,0.0f,1.0f);
            driver=video.Driver().current;dx::Methods(*driver).ClearViewport(driver,1,
                clear ? 0 : GameEmptyFrameColor,1.0f,0);
        }
        if(auto* receiver=state.receiver) receiver->methods->render(receiver,static_cast<std::uint32_t>(milliseconds));
        DrawGameDebugGeometry();
        if(state.statistics) {
            const auto current=foundation::ReadEngineMilliseconds(foundation.Clock());
            const auto previous=state.lastRenderTick==0xffffffffu?current:state.lastRenderTick;
            const auto elapsed=tickDifference(current,previous);
            state.lastRenderTick=current;
            ++state.fpsFrames;++state.frameCount;
            state.totalFrameMilliseconds+=static_cast<std::int64_t>(elapsed);
            const auto denominator=elapsed?elapsed:1;
            const auto fps=1000.0L/denominator;
            const auto capped=fps>999.0L?999.0L:fps;
            state.minimumFps=static_cast<float>(capped<state.minimumFps?capped:state.minimumFps);
            state.maximumFps=static_cast<float>(capped>state.maximumFps?capped:state.maximumFps);
            if(auto* receiver=state.receiver) receiver->methods->statistics(receiver,state.minimumFps,state.maximumFps,state.averageFps);
        }
        if(auto* hdr=state.hdr) DrawGameHdrDiagnostics(hdr);
    }
    driver=video.Driver().current;dx::Methods(*driver).EndScene(driver);
}
}
