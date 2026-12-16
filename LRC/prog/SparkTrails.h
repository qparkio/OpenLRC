#pragma once
#include "game/ScoreNativeStorage.h"
#include "game/ScoreGameplayNative.h"
#include "game/GameCubemap.h"
#include "integration/GameRenderBatch.h"
#include "integration/GameNativeShaderBuffer.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameSparkPoint { NativeScoreVector position; float alpha; };
struct NativeGameSparkTrail {
    NativeScoreVector position, velocity;
    float life, width;
    std::uint32_t color;
    NativeGameSparkPoint history[8];
    std::int32_t points;
    float time;
};
struct NativeGameSparkSlidePreset {
    float amountCoefficient, amount;
    float normalVelocity[2], tangentVelocity[2], objectVelocityScale, life[2];
    float firstColor[4], secondColor[4], width;
};
struct NativeGameSparkExplosionPreset {
    std::int32_t amount;
    float velocity[2], objectVelocityScale, life[2];
    float firstColor[4], secondColor[4], width;
};
struct NativeGameSparkRegenPreset {
    float amount, velocity[2], objectVelocityScale, life[2];
    float firstColor[4], secondColor[4], width;
};
struct NativeGameSparkVertex { NativeScoreVector position; std::uint32_t color; float u,v; };

// Contiguous native storage00930428..0093056B. This record is storage only;
// all four Tabs retain their captured allocator and their native growth rules.
struct NativeGameSparkStorage {
    NativeGameSparkSlidePreset slide; //00930428
    ScoreNativeTable<std::int32_t> unused; //00930470,growth100
    ScoreNativeTable<NativeGameSparkTrail> trails; //00930480
    NativeGameSparkExplosionPreset explosion; //00930490
    NativeGameSparkRegenPreset regen; //009304CC
    NativeGameShaderBuffer* buffer; //00930508,native0x1C
    ScoreNativeTable<NativeGameSparkVertex> vertices; //0093050C,growth100
    NativeScoreVector previousPosition; //0093051C
    float previousWidth; //00930528
    std::int32_t faces; //0093052C
    ScoreNativeTable<std::int32_t> indices; //00930530,growth300
    NativeGameShaderElement* element; //00930540,canonical native reference registry
    NativeGameShaderMaterial* material; //00930544,same actual0xc4 owner
    std::int32_t unattributed548, unattributed54c, textureVariable; //00930548..550
    float fade, minimumStepSquared, maximumSegmentLength, minimumTimeStep, gravity, viscosity;
};
struct NativeGameSparkState {
    NativeGameSparkStorage& storage;
    std::uint32_t& randomState; //0092D8F4,same animation/radio/physical generator
    NativeGameCamera& camera; //009799C0,view+0C/inverse+3C
    dagor_native::shaders::ShaderVertexChannel (&channels)[3]; //0092A5D8..5FB
    std::int32_t& textureId; //0092A5FC
};
class GameSparkTrailsServices {
public:
    GameSparkTrailsServices(NativeGameSparkState, GameFoundationBridge&,
        GameRenderBatchServices&,resources::ManagedTextureManager&,
        dagor_native::shaders::ShaderNameRegistry&,foundation::LifecycleExitRegistration) noexcept;
    ~GameSparkTrailsServices();
    void Activate();
    void Deactivate() noexcept;
    static GameSparkTrailsServices& Required();
    NativeGameSparkState state;
    GameFoundationBridge& foundation;
    GameRenderBatchServices& rendering;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderNameRegistry& names;
    foundation::LifecycleExitRegistration exits;
};
void InitializeGameSparkTrailsCRT(); //00419de0, four Tab captures and six exits
void __fastcall SpawnGameCarSlideSparks(const NativeScoreVector& position,
    const NativeScoreVector& normal, float intensity, const NativeScoreVector* objectVelocity,
    float* remainder); //00417F44,RET0C
void __fastcall SpawnGameSparkTrail(const NativeScoreVector& position,
    const NativeScoreVector& velocity, float life, float width, std::uint32_t color); //00418380,RET0C
void __fastcall SpawnGameCarExplosionSparks(const NativeScoreVector& position,
    const NativeScoreVector& objectVelocity); //004185D0,RET0
void __fastcall SpawnGameCarRegenSparks(const NativeScoreVector& position,
    const NativeScoreVector& objectVelocity, float deltaTime, float* remainder); //004188E4,RET08
void AdvanceGameSparkTrails(float); //00418C50,original kernelRET04
void PrepareGameSparkTrails(float); //00418D40,original kernelRET04
void DrawGameSparkTrails(); //00419364
void ReleaseGameSparkTrails(); //00419AD4
void ReloadGameSparkTrailsConfiguration(); //00419C80
void InitializeGameSparkTrails(); //00419F74
void __fastcall ConfigureGameSparkSlide(const foundation::DataBlock&); //0041A788
void __fastcall ConfigureGameSparkExplosion(const foundation::DataBlock&); //0041A5E0
void __fastcall ConfigureGameSparkRegen(const foundation::DataBlock&); //0041A434
}
static_assert(sizeof(lrc::game::NativeGameSparkTrail)==0xAC);
static_assert(offsetof(lrc::game::NativeGameSparkTrail,history)==0x24);
static_assert(offsetof(lrc::game::NativeGameSparkTrail,points)==0xA4);
static_assert(offsetof(lrc::game::NativeGameSparkTrail,time)==0xA8);
static_assert(sizeof(lrc::game::NativeGameSparkSlidePreset)==0x48);
static_assert(sizeof(lrc::game::NativeGameSparkExplosionPreset)==0x3C);
static_assert(sizeof(lrc::game::NativeGameSparkRegenPreset)==0x3C);
static_assert(sizeof(lrc::game::NativeGameSparkVertex)==0x18);
static_assert(sizeof(lrc::game::NativeGameSparkStorage)==0x144);
static_assert(offsetof(lrc::game::NativeGameSparkStorage,trails)==0x58);
static_assert(offsetof(lrc::game::NativeGameSparkStorage,buffer)==0xE0);
static_assert(offsetof(lrc::game::NativeGameSparkStorage,fade)==0x12C);
