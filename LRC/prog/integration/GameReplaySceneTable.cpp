#include "GameReplaySceneTable.h"

#include "GameState.h"
#include "GameProcessPhysicalControls.h"
#include "GameProcessReplayLua.h"
#include "GameReplaySceneView.h"
#include "lifted/Lifted_race.h"

#include <stdexcept>

namespace lrc::game {
namespace {
std::uint8_t __fastcall replayShortcut(NativeReplaySceneActivation*, void*, const std::int32_t*) {
    return 0;
}
void __fastcall ignoreReplayCamera(NativeReplaySceneActivation*, void*, const NativeScoreTransform*) {}

// The stream table// The stream table at 009D28C8 ends after nine entries. The replay scene
// at 009D28EC has its own 14 methods. Their storage must stay independent
// of the linker placement of both the stream and EndRace tables.
NativeExtendedReplaySceneMethods replayMethods{};

const NativeReplaySceneActivationMethods* CanonicalReplaySceneTable() noexcept {
    return reinterpret_cast<const NativeReplaySceneActivationMethods*>(&replayMethods.prefix);
}

const NativeReplaySceneActivationMethods* BaseSceneTable() noexcept {
    return reinterpret_cast<const NativeReplaySceneActivationMethods*>(lrcVt_009c93d8);
}
}

NativeReplaySceneActivation& PublishOrdinaryReplayScene(const OrdinaryReplaySceneCallbacks& callbacks) {
    if (!callbacks.activate || !callbacks.deactivate || !callbacks.key || !callbacks.beginFrame)
        throw std::logic_error("Replay scene publication requires complete lifecycle and frame callbacks");

    auto& scene = raceReplay.get<NativeReplaySceneActivation, 0x20>();
    if (scene.methods || GameCurrentScene() == &scene)
        throw std::logic_error("Replay scene is already published");

    replayMethods = NativeExtendedReplaySceneMethods{
        {reinterpret_cast<decltype(NativeGameExtendedSceneMethods::destroy)>(&DestroyOrdinaryReplayScene00504A1C),
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::name)>(&ReplaySceneName00504AD8),
            callbacks.activate,
            callbacks.deactivate,
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::mouse)>(&ReplaySceneMouse00504AE0),
            callbacks.key,
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::shortcut)>(&replayShortcut),
            callbacks.beginFrame,
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::update)>(&UpdateReplayScene00509D94),
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::render)>(&RenderReplaySceneOverlay00509C74),
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::getCamera)>(&ReadOrdinaryReplaySceneCamera00509994),
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::setCamera)>(&ignoreReplayCamera),
            reinterpret_cast<decltype(NativeGameExtendedSceneMethods::showCursor)>(&ReplaySceneShowCursor00504B08)},
        reinterpret_cast<decltype(NativeExtendedReplaySceneMethods::flag34)>(&ReplaySceneFlag00504B1C)};
    scene.methods = CanonicalReplaySceneTable();
    return scene;
}

void RetireOrdinaryReplayScene() {
    auto& scene = raceReplay.get<NativeReplaySceneActivation, 0x20>();
    if (!scene.methods || scene.methods == BaseSceneTable())
        return;
    if (scene.methods != CanonicalReplaySceneTable())
        throw std::logic_error("Replay scene retirement requires its canonical table");
    GameExtendedSceneDispatch(scene).destroy(&scene, 0);
}

NativeReplaySceneActivation* __fastcall DestroyOrdinaryReplayScene00504A1C(
    NativeReplaySceneActivation* scene, void*, std::uint32_t flags) {
    auto& canonical = raceReplay.get<NativeReplaySceneActivation, 0x20>();
    if (scene != &canonical || canonical.methods != CanonicalReplaySceneTable() ||
        GameCurrentScene() == scene)
        throw std::logic_error("Replay scene must leave active dispatch before its owner retires");
    // The original deleting entry is also the non-deleting destructor. The
    // only constructed replay scene is static original-image storage.
    if (flags & 1u)
        throw std::logic_error("Replay scene has static storage and cannot be freed");

    auto& controls = GameProcessPhysicalControls::Required();
    controls.ReleaseReplayShortcutSet();
    GameProcessReplayLua::ReleaseActiveSmartSequence();
    controls.ReleaseReplayClassIds();
    canonical.methods = BaseSceneTable();
    return scene;
}
}
