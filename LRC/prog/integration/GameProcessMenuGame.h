#pragma once
#include "GameProcessFoundation.h"
#include "GameAudioRuntime.h"
#include <memory>

namespace dagor::script { class GameLuaRuntime; }
namespace dagor_native::textures { struct DxtEncoderRuntime; }
namespace dagor_native::shaders { struct ShaderNameRegistry; }
namespace lrc::resources { class GameResources; }
namespace lrc::game {
class GameProcessInput;
class GameProcessMovies;
class GameLocalizationBridge;

// Native owners required by the original main menu and its Lua game/profile
// callbacks. This composition does not initialize a city or physics scene.
class GameProcessMenuGame final {
public:
    GameProcessMenuGame(GameProcessFoundation&, GameProcessInput&,
        resources::GameResources&, GameLocalizationBridge&, GameProcessMovies&,
        dagor_native::shaders::ShaderNameRegistry&);
    ~GameProcessMenuGame();
    GameProcessMenuGame(const GameProcessMenuGame&) = delete;
    GameProcessMenuGame& operator=(const GameProcessMenuGame&) = delete;
    void Activate(dagor::script::GameLuaRuntime&);
    static GameProcessMenuGame& Required();
    void InitializeStorage();
    void InitializeGlobals(); // native preferences/palette/vinyl/career owners
    void InitializeAudio();
    void ShutdownAudio(); // after GUI/movie streams have released their channels
    void InitializeMode(); // native dispatcher; initializes host-owned audio slot
    void EnterMainMenu(); // calls native mode.initialize after pending UIDs
    void UpdateAudio();
    void Shutdown(); // native mode/menu and game storage; FMOD lives through movies/GUI shutdown
    GameAudioRuntime& Audio() noexcept;
    GameAudioState& AudioState() noexcept;
    const GameAudioImports& AudioImports() const noexcept;
    NativeLadaGameMode*& Mode() noexcept;
    class GameTrackCatalogServices& Tracks() noexcept;
    dagor_native::textures::DxtEncoderRuntime& DxtEncoder() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
