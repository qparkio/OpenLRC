#include "GameAudioScene.h"
#include "game/GameSavedProfiles.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameAudioSceneServices* activeAudioScene = nullptr;
void markAndReleaseSounds(ScoreNativeTable<NativeGameAudioHandle*>& sounds, std::uint32_t mask) {
    const auto count = sounds.count;
    auto* entries = sounds.entries;
    for (std::int32_t index = 0; index < count; ++index)
        if (auto* sound = entries[index]) sound->flags |= mask;
    if (entries) sounds.allocator->methods->release(sounds.allocator, entries);
    sounds.entries = nullptr;
    sounds.count = sounds.capacity = 0;
}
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
void __fastcall StopGameAudio(std::uint8_t forceRadioRelease) {
    auto& owner = GameAudioSceneServices::Required();
    if (SavedProfileNetworkActive()) {
        auto* mode = owner.mode.state.mode;
        if (mode->methods->current(mode) == 1) return;
    }
    owner.state.channelState = 0;
    markAndReleaseSounds(owner.state.firstSounds, 1);
    markAndReleaseSounds(owner.state.secondSounds, 2);
    if (auto* system = owner.mode.state.audioSystem) {
        NativeAudioChannelGroup* group;
        audioStopVerify(owner, owner.imports.getMasterChannelGroup(system, &group), 0x123,
            "fmod_sys->getMasterChannelGroup(&grp) == FMOD_OK");
        audioStopVerify(owner, owner.imports.setChannelGroupVolume(group, 1.0f), 0x125,
            "grp->setVolume(mute?0.0f:1.0f) == FMOD_OK");
        NativeAudioEventCategory* category;
        auto* events = owner.state.events;
        audioStopVerify(owner, events->methods->getCategory(events, "master", &category), 0x128,
            "fmod_eventsys->getCategory(\"master\", &cat) == FMOD_OK");
        category->methods->setMute(category, false);
    }
    if (forceRadioRelease && owner.state.radio) {
        owner.state.radio->methods->release(owner.state.radio);
        owner.state.radio = nullptr;
    }
    RemoveGameRenderModule(owner.modules, &owner.state.module);
}
}
