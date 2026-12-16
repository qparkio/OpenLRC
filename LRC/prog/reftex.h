#pragma once
#include "game/GameCubemap.h"
#include "game/LadaGameMode.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameGarageTextureCapture.h"
#include "integration/GameSceneFlareServices.h"
#include "recovery/foundation_ini.h"
#include "recovery/foundation_lifecycle.h"
#include "recovery/managed_textures.h"
#include "include/native_shader_names.h"
#include "include/native_shader_globals.h"

namespace lrc::game {
struct NativeGameReflectionState {
    float& smoothingCoefficient; //0092a624, GamePlayerParameters+1c publication0042a480
    std::int32_t& shaderVariable; //0092a628, initial-1
    std::int32_t& textureId; //0092a62c; release does not reset this word
    std::uint8_t& forcePlaneUpdate; //0092a630
    std::uint8_t& scratchInitialized; //00930878, bit1 guards CRT capture
    dagor_native::dx9::Texture2DRecord*& texture; //0093087c, 2D reflection target
    ScoreNativeTable<NativeScoreVector>& planePoints; //00930880..8f, captured Score allocator
    ScoreNativeTable<NativeScoreVehicle*>& vehicles; //0093130c, same world/replay registry
    NativeLadaGameMode*& mode; //00931ec0, same dispatcher as main/PostFX
    NativeGameCamera& camera; //009799c0, same view/inverse transforms
    NativeGameRenderModules& renderModules; //009a1488, same scene module registry
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
};
class GameReflectionServices {
public:
    GameReflectionServices(NativeGameReflectionState,GameFoundationBridge&,
        resources::ManagedTextureManager&,dagor_native::shaders::ShaderNameRegistry&,
        dagor_native::shaders::ShaderGlobalRuntime&,GameSceneFlareServices&,
        foundation::LifecycleExitRegistration) noexcept;
    ~GameReflectionServices();
    void Activate();
    void Deactivate() noexcept;
    static GameReflectionServices& Required();
    NativeGameReflectionState state;
    GameFoundationBridge& foundation;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderNameRegistry& names;
    dagor_native::shaders::ShaderGlobalRuntime& shaders;
    GameSceneFlareServices& flares;
    foundation::LifecycleExitRegistration exits;
};
void __fastcall ConfigureSceneTextures0042a490(foundation::IniReader&);
void ApplyGameReflectionParameters(); //0042a480, same lazy player-parameter owner
void ReleaseSceneTextures0042a6fc();
void UpdateGameSceneTextures(); //0042a74c
void AdvanceGameSceneTextures(float); //0042a5b0, frame delta in seconds
void __stdcall RenderGameReflectionTextures(float); //0042a5b0,RET04
void RenderGameReflectionEnvironment(); //0042aec4, first module named"environment"
void __fastcall RenderGameVehicleReflection(NativeScoreVehicle*,std::uint8_t); //0042b210
void __fastcall RenderGamePhysicalReflections(std::uint8_t phase,void*,float deltaTime); //0042b9b0,RET04
std::uint32_t __fastcall FitGameReflectionPlane(ScoreNativeTable<NativeScoreVector>*,
    NativeScoreVector* normal,NativeScoreVector* center); //0042ac34,RET04
std::int32_t __fastcall SolveGameReflectionJacobi(void*,float* const* matrixRows,
    float* eigenvalues,float* const* eigenvectorRows); //0042a7d0,RET08
void ReleaseGameReflectionScratch(); //0042a764, CRT exit retains stored header
}
