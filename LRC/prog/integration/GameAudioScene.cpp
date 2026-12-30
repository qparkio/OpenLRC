#include "GamePauseFrame.h"
#include "GameState.h"
#include "game/GameSavedProfiles.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameAudioSceneServices* activeAudioScene = nullptr;
void audioStopVerify(GameAudioSceneServices& owner, std::int32_t result,
    std::int32_t line, const char* expression) {
    if (!result) return;
    const auto* source = "../..\\LRC/prog\\pause.cpp";
    auto& diagnostics = owner.foundation.Diagnostics();
    diagnostics.SetContext(source, line);
    diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
        source, line, "mute_sounds", expression);
}
}
GameAudioSceneServices::GameAudioSceneServices(NativeGameAudioSceneState native,
    GameModeServices& modes, GameFoundationBridge& memory, NativeGameRenderModules& render,
    const GameAudioImports& audio) noexcept
    : state(native), mode(modes), foundation(memory), modules(render), imports(audio) {}
GameAudioSceneServices::~GameAudioSceneServices() { Deactivate(); }
void GameAudioSceneServices::Activate() {
    if (activeAudioScene && activeAudioScene != this)
        throw std::logic_error("Game audio scene already active");
    activeAudioScene = this;
}
void GameAudioSceneServices::Deactivate() noexcept {
    if (activeAudioScene == this) activeAudioScene = nullptr;
}
GameAudioSceneServices& GameAudioSceneServices::Required() {
    if (!activeAudioScene) throw std::logic_error("Game audio scene is not composed");
    return *activeAudioScene;
}
namespace {
void setPauseMute(GameAudioSceneServices& owner, bool mute) {
    auto* system = owner.mode.state.audioSystem;
    if (!system) return;
    NativeAudioChannelGroup* group;
    audioStopVerify(owner, owner.imports.getMasterChannelGroup(system, &group), 0x123,
        "fmod_sys->getMasterChannelGroup(&grp) == FMOD_OK");
    audioStopVerify(owner, owner.imports.setChannelGroupVolume(group, mute ? 0.0f : 1.0f), 0x125,
        "grp->setVolume(mute?0.0f:1.0f) == FMOD_OK");
    NativeAudioEventCategory* category;
    auto* events = owner.state.events;
    audioStopVerify(owner, events->methods->getCategory(events, "master", &category), 0x128,
        "fmod_eventsys->getCategory(\"master\", &cat) == FMOD_OK");
    category->methods->setMute(category, mute);
}
bool skipLocalPause(GameAudioSceneServices& owner) {
    if (!SavedProfileNetworkActive()) return false;
    auto* mode = owner.mode.state.mode;
    return mode->methods->current(mode) == 1;
}
void releaseFrame(NativePauseOverlay& overlay) {
    if (!overlay.texture) return;
    dagor_native::dx9::RecoveredTexture2DMethods().Release(overlay.texture);
    overlay.texture = nullptr;
}
void captureFrame(GameAudioSceneServices& owner) {
    namespace dx9 = dagor_native::dx9;
    pause_frame::capture(owner.state.overlay, raceEditor.get<dx9::InitializingDriver*, 0x300c>(),
        dx9::RecoveredTexture2DMethods(), raceCamera.get<dx9::AffineTransform, 0x0c>(),
        raceWorldTransform.get<dx9::AffineTransform, 0xe8>(), [&] {
            BeforeDrawGameRenderModules(owner.modules);
            DrawGameRenderModulePass(owner.modules);
        });
}
}

void ReleaseGamePauseFrame() {
    if (!activeAudioScene) return;
    auto& owner = *activeAudioScene;
    owner.state.paused = 0;
    owner.state.drawing.release();
    owner.state.updating.release();
    releaseFrame(owner.state.overlay);
    RemoveGameRenderModule(owner.modules, &owner.state.overlay.module);
}

void PauseGameScene() {
    auto& owner = GameAudioSceneServices::Required();
    if (skipLocalPause(owner)) return;
    if (!owner.state.overlay.texture) captureFrame(owner);
    owner.state.paused = 1;
    pause_frame::suspend(owner.state, owner.modules);
    setPauseMute(owner, true);
}

void RefreshGamePauseFrame() {
    // Device reset can also run before the audio scene is composed.
    if (!activeAudioScene) return;
    auto& owner = *activeAudioScene;
    pause_frame::refresh(owner.state, [&](NativePauseOverlay& overlay) {
        releaseFrame(overlay);
        captureFrame(owner);
    });
}

void __fastcall StopGameAudio(std::uint8_t releaseTexture) {
    auto& owner = GameAudioSceneServices::Required();
    if (skipLocalPause(owner)) return;
    owner.state.paused = 0;
    pause_frame::resume(owner.state.updating, 1);
    pause_frame::resume(owner.state.drawing, 2);
    setPauseMute(owner, false);
    if (releaseTexture) releaseFrame(owner.state.overlay);
    RemoveGameRenderModule(owner.modules, &owner.state.overlay.module);
}
}
