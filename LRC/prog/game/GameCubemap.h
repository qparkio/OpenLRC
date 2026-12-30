#pragma once
#include "ScoreGameplayNative.h"
#include "ScoreRoadGeometry.h"
#include "GameRendererRoutines.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLazyIniConfiguration.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_shader_names.h"
#include "recovery/managed_textures.h"
#include "gui/ScreenLog.h"

namespace lrc::game {
struct NativeGameCubemap;
struct NativeGameCubemapMethods {
    void (__thiscall* destroy)(NativeGameCubemap*, std::uint32_t);
};
// Original CubTex allocation0xb0. Fields not written by its constructor are
// populated by InitializeGameCubemap; no synthetic zero initialization occurs.
struct NativeGameCubemap {
    const NativeGameCubemapMethods* methods; //+00
    dagor_native::dx9::CubeTextureRecord* currentTexture; //+04
    std::int32_t currentId; //+08
    std::int32_t textureShaderName; //+0c
    std::int32_t positionShaderName; //+10
    dagor_native::dx9::CubeTextureRecord* dynamicTexture; //+14
    dagor_native::dx9::CubeTextureRecord* staticTexture; //+18
    std::int32_t dynamicId; //+1c
    std::int32_t staticId; //+20
    std::int32_t quality; //+24
    float updatePeriod; //+28
    float timer; //+2c
    float visibilityCoefficient; //+30, UserPrefs.dynVisRangeCoefficient
    std::uint8_t dynamicDefault; //+34
    std::uint8_t padding35[3];
    NativeScoreString staticNameDefault; //+38
    std::int32_t sizeDefault; //+48
    std::int32_t qualityDefault; //+4c
    float periodDefault; //+50
    std::uint8_t separateDefault; //+54
    std::uint8_t padding55[3];
    float visibleScaleDefault; //+58
    float visibleRangeDefault; //+5c
    float nearDefault; //+60
    float farDefault; //+64
    std::int32_t triangleLimitDefault; //+68
    std::uint8_t enabled; //+6c
    std::uint8_t padding6d[3];
    NativeScoreString staticName; //+70
    std::uint8_t separate; //+80
    std::uint8_t padding81[3];
    float visibleScale; //+84
    std::int32_t face; //+88
    std::int32_t size; //+8c
    float visibleRange; //+90
    float nearPlane; //+94
    float farPlane; //+98
    std::int32_t triangleLimit; //+9c
    NativeScoreVector center; //+a0
    float inverseEnvironmentSize; //+ac
};
struct NativeGameCamera {
    NativeScoreVector position; //009799c0..c8
    NativeScoreTransform view; //009799cc..f8
    NativeScoreTransform inverse; //009799fc..9a28
};
struct NativeRoadCubemapEntry { float parameter; std::int32_t textureId; };
// This is an additional view of the same NativeScoreRoad, never a second road.
struct NativeRoadCubemapView {
    std::uint8_t unknown00[0x24];
    std::int32_t count; //+24
    NativeRoadCubemapEntry* entries; //+28
};
struct NativeGameCubemapState {
    NativeGameCubemap*& owner; //0093194c
    std::uint8_t& debug; //00931970
    std::uint32_t& instances; //00931974
    GameLazyIniConfiguration& configuration; //00930c54; native INI+08=00930c5c
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
    NativeGameCamera& camera; //009799c0..9a28
    dagor_native::dx9::MatrixTransform& worldMatrix; //009786e0
    float& visibleScale; //0092b598
    float& visibleRange; //0092b59c
    float& visibilityCoefficient; //0092b5b8, same UserPreferenceServices field
    NativeGameHdrTextureOwner*& hdr; //00934dd4, actual HDR owner pointer
};
class GameCubemapServices {
public:
    GameCubemapServices(NativeGameCubemapState, GameFoundationBridge&, GameIniFiles&,
        resources::ManagedTextureManager&, dagor_native::shaders::ShaderGlobalRuntime&,
        dagor_native::shaders::ShaderNameRegistry&, NativeScoreRoadRegistry&, gui::ScreenLog&) noexcept;
    ~GameCubemapServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCubemapServices& Required();
    NativeGameCubemapState state;
    GameFoundationBridge& foundation;
    GameIniFiles& files;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderGlobalRuntime& shaders;
    dagor_native::shaders::ShaderNameRegistry& names;
    NativeScoreRoadRegistry& roads;
    gui::ScreenLog& screenLog;
    bool sceneTexturesInitialized = false;
};
NativeGameCubemap* NativeGameCubemapOwner(); //004c57c8
NativeGameCubemap* ConstructGameCubemap(NativeGameCubemap*); //004c5804
void InitializeGameCubemap(NativeGameCubemap*, foundation::IniReader&); //004c6c40
void ReleaseGameCubemapTextures(NativeGameCubemap*); //004c5618
void ClearGameCubemapShader(NativeGameCubemap*); //004c56cc
void BindGameCubemapShaders(NativeGameCubemap*); //004c5d10
void SetGameCubemapEnabled(NativeGameCubemap*, std::uint8_t); //004c6028
void AssignGameCubemapTexture(NativeGameCubemap*, std::int32_t); //004c5fe8
void SelectGameRoadCubemap(NativeGameCubemap*); //004c5d60
void UpdateGameCubemap(NativeGameCubemap*, float, std::uint8_t); //004c6118
void RenderGameCubemapFace(NativeGameCubemap*, std::int32_t); //004c6514
void SetGameCubemapView(NativeGameCamera&, std::int32_t face, const NativeScoreVector& center);
void WriteGameCubemapFaceBasis(NativeScoreTransform&, std::int32_t); //004c69d8
void DrawGameRoadCubemapMarkers(); //004c5708
}
static_assert(sizeof(lrc::game::NativeGameCubemap) == 0xb0);
static_assert(offsetof(lrc::game::NativeGameCubemap, staticNameDefault) == 0x38);
static_assert(offsetof(lrc::game::NativeGameCubemap, staticName) == 0x70);
static_assert(offsetof(lrc::game::NativeGameCubemap, center) == 0xa0);
static_assert(sizeof(lrc::game::NativeGameCamera) == 0x6c);
static_assert(offsetof(lrc::game::NativeGameCamera, view) == 0x0c);
static_assert(offsetof(lrc::game::NativeGameCamera, inverse) == 0x3c);
static_assert(sizeof(lrc::game::NativeRoadCubemapEntry) == 8);
