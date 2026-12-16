#pragma once

#include "game/GameVehicleSceneServices.h"
#include <memory>

namespace lrc::resources { class ManagedTextureManager; }
namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderLibrary;
class GameProjectorServices;
struct NativeGameCamera;

//Canonical vehicle-scene/projector cells00930600..A4. The lightmap is the
//actual0xD4 native owner created by00423708; no ShaderScene or World is
//published by reading it. Replay, camera, shaders, textures and the visual
//class cell00930570 are borrowed from their one existing process owner.
class GameProcessVehicleLighting final {
public:
    GameProcessVehicleLighting(GameProcessFoundation&, ScoreReplayServices&,
        NativeGameCamera&, GameProcessShaderLibrary&,
        resources::ManagedTextureManager&, std::uint32_t& parameterResourceClass);
    ~GameProcessVehicleLighting();
    GameProcessVehicleLighting(const GameProcessVehicleLighting&)=delete;
    GameProcessVehicleLighting& operator=(const GameProcessVehicleLighting&)=delete;

    //Binds existing native scene/Lighting2D bodies, then executes the genuine
    //projector-renderer CRT00420B64. This does not initialize projector GPU
    //textures or call00421BB8; that separate stage belongs to scene startup.
    void Activate();
    bool Active() const noexcept;
    GameVehicleSceneServices& Scene() noexcept;
    GameProjectorServices& Projector() noexcept;
    NativeVehicleSceneLightmap* Grid() const noexcept;
    std::uint8_t& InterpolateLighting() noexcept; //same009306A4 used by00422220

    //The input starts at literal2DLM. Moscow master.bin World callback
    //004394AE supplies exactly this position; its0L2D is not a framed scene.
    //The original loader replaces the previous grid and retains its original
    //invalid-header/partial-read lifetime, including clear-on-invalid-header.
    void LoadBlock(foundation::ByteInput&); //00423708
    std::uint32_t Query(const NativeScoreVector&, NativeVehicleSceneLightOutput&); //00422220
    void Clear(); //004231EC, repeatable
    //After World/physical users have stopped querying; before camera/replay/
    //shader/texture/Foundation destruction. Clears native data before unbind.
    void Shutdown();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
