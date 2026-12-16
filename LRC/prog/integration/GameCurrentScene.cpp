#include "GameCurrentScene.h"
#include "game/LadaGameMode.h"

namespace lrc::game {
NativeReplaySceneActivation* GameCurrentScene() { //006d22d8
    return GameModeServices::Required().state.currentScene;
}
const NativeGameExtendedSceneMethods& GameExtendedSceneDispatch(
    const NativeReplaySceneActivation& scene) noexcept {
    // This extends a native method-table prefix, not a semantic object layout.
    // Only callers whose original ABI consumes the full new-GUI table use it.
    return *reinterpret_cast<const NativeGameExtendedSceneMethods*>(scene.methods);
}
}
