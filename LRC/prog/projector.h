#pragma once
#include "game/GameVehicleSceneServices.h"
#include "game/GameCubemap.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "include/native_shader_names.h"
#include "recovery/managed_textures.h"

namespace lrc::game {
// Borrow the already recovered vehicle lighting/projector cells. This service
// owns only adapters; it never creates a second lightmap or projector state.
class GameProjectorServices {
public:
    GameProjectorServices(GameVehicleSceneServices&, NativeGameCamera&,
        GameFoundationBridge&, GameIniFiles&, resources::ManagedTextureManager&,
        dagor_native::shaders::ShaderNameRegistry&,
        dagor_native::shaders::ShaderGlobalRuntime&) noexcept;
    ~GameProjectorServices();
    void Activate();
    void Deactivate() noexcept;
    static GameProjectorServices& Required();
    GameVehicleSceneServices& scene;
    NativeGameCamera& camera; //same009799C0 as SparkTrails, camera selection and scene rendering
    GameFoundationBridge& foundation;
    GameIniFiles& files;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderNameRegistry& names;
    dagor_native::shaders::ShaderGlobalRuntime& shaders;
};

void InitializeGameVehicleProjector(); //00421BB8
void ReleaseGameVehicleProjector(); //00420B08
void __fastcall SetGameVehicleProjectorEnabled(std::uint8_t); //00420AE0,CL
std::uint8_t GameVehicleProjectorEnabled(); //00420AE8,AL
void __fastcall SelectGameVehicleProjector(NativeScoreVehicle*); //00420AF0,ECX
std::uint32_t __fastcall IsSelectedGameVehicleProjector(NativeScoreVehicle*); //00420AF8

void LoadGameLighting2DBlock(foundation::ByteInput&); //00423708,2DLM stream
void __fastcall LoadSceneLighting00423fd0(const char* directory); //original file path/lifecycle
void ClearGameLighting2D(); //004231EC
void DrawGameLighting2D(); //0042320C,debug probes
void __fastcall DestroyGameLighting2D(NativeVehicleSceneLightmap*, void*, std::uint32_t); //00421D80,RET4
ScoreNativeTable<std::int32_t>* __fastcall GetOrCreateGameLighting2DLeaf(
    NativeVehicleSceneLightTreeNode*, void*, std::uint32_t x, std::uint32_t z,
    std::int32_t span); //004235A0,RET0C
}
