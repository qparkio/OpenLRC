#pragma once
#include "ScoreNativeStorage.h"
#include "ScoreGameplayNative.h"
#include "GameCubemap.h"
#include "integration/GameNativeShaderBuffer.h"
#include "integration/GameShaderMaterialBridge.h"

namespace lrc::game {
struct NativeGameParticle {
    NativeScoreVector position,velocity;
    float life,inverseLife,radius,sine,cosine;
};
struct NativeGameParticleFlamePreset {
    float amount,positionRange,objectVelocityScale;
    float velocity[2],life[2],radius[2];
};
struct NativeGameParticleEmissionPreset {
    float positionRange,objectVelocityScale,amount,normalOffset;
    float velocity[2],life[2],radius[2],normalVelocity[2];
};
//Actual continuous storage009302e4..00930427, separate from SparkTrails.
struct NativeGameParticleStorage {
    NativeGameParticleFlamePreset continuousFlame; //009302e4
    ScoreNativeTable<std::int32_t> unused; //00930308
    ScoreNativeTable<NativeGameParticle> particles; //00930318
    NativeGameParticleFlamePreset explosionBurst; //00930328
    NativeGameParticleEmissionPreset turbo,jump,attack; //0093034c/37c/3ac
    NativeGameShaderBuffer* buffer; //009303dc
    NativeGameShaderElement* smokeElement; //009303e0
    NativeGameShaderElement* flameElement; //009303e4
    std::int32_t frameCount; //009303e8
    float frameWidth,frameHeight; //009303ec/f0
    std::int32_t xFrames,yFrames; //009303f4/f8
    NativeGameShaderMaterial* flameMaterial; //009303fc
    NativeGameShaderMaterial* smokeMaterial; //00930400
    std::int32_t textureVariable,field408,field40c;
    float gravity,viscosity,flameLifeScale,smokeLifeScale,smokeMidPoint,smokeRadiusDelta;
};
struct NativeGameParticleSceneEntity;
struct NativeGameParticleSceneEntityMethods {
    std::uintptr_t unknown00[6];
    void (__thiscall* release)(NativeGameParticleSceneEntity*); //+18,00426e74
};
struct NativeGameParticleSceneEntity {const NativeGameParticleSceneEntityMethods* methods;};
struct NativeGameParticleState {
    NativeGameParticleStorage& storage;
    std::uint32_t& random; //0092d8f4,canonical shared LCG
    NativeGameCamera& camera; //009799c0
    NativeScoreTransform& identity; //009787c8,canonical renderer identity
    dagor_native::shaders::ShaderVertexChannel (&channels)[3]; //0092a584..5a7
    std::int32_t& flameTexture; //0092a57c
    std::int32_t& smokeTexture; //0092a580
    ScoreNativeTable<NativeGameParticleSceneEntity*>& sceneExplosions; //009306a8
};
class GameParticleServices {
public:
    GameParticleServices(NativeGameParticleState,GameFoundationBridge&,
        resources::ManagedTextureManager&,dagor_native::shaders::ShaderNameRegistry&) noexcept;
    ~GameParticleServices();
    void Activate();
    void Deactivate() noexcept;
    static GameParticleServices& Required();
    NativeGameParticleState state;
    GameFoundationBridge& foundation;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderNameRegistry& names;
};
void __cdecl InitializeGameParticlesCRT(); //004177e8,actual six static dtors
void __cdecl InitializeGameParticles(); //0041797c,resources/game/ExplodeFx.blk
void __cdecl ReleaseGameParticles(); //00417134
void __cdecl ReloadGameParticlesConfiguration(); //00417328
void __fastcall ConfigureGameParticles(foundation::DataBlock*); //00417388
void __fastcall ConfigureGameParticleContinuousFlame(foundation::DataBlock*); //00417e9c
void __fastcall ConfigureGameParticleExplosionBurst(foundation::DataBlock*); //00417df4
void __stdcall AdvanceGameParticles(float); //004166dc,RET04
void __cdecl DrawGameParticles(); //00416900
void __cdecl ClearGameSceneExplosions(); //00426e74
void __fastcall SpawnGameParticle(const NativeScoreVector*,const NativeScoreVector*,
    float life,float radius); //00415600,RET08
void __fastcall SpawnGameCarContinuousFlame(const NativeScoreVector*,const NativeScoreVector*,
    float deltaTime,float* remainder); //004152a4,RET08
void __fastcall SpawnGameCarExplosionBurst(const NativeScoreVector*,const NativeScoreVector*); //0041584c
void __fastcall SpawnGameCarTurboFlame(const NativeScoreVector*,const NativeScoreVector*,
    float deltaTime,const NativeScoreVector* objectVelocity,float* remainder); //00415b48,RET0c
void __fastcall SpawnGameCarJumpFlame(const NativeScoreVector*,const NativeScoreVector*,
    float deltaTime,const NativeScoreVector* objectVelocity,float* remainder); //00415f24,RET0c
void __fastcall SpawnGameCarAttackFlame(const NativeScoreVector*,const NativeScoreVector*,
    float deltaTime,const NativeScoreVector* objectVelocity,float* remainder); //00416300,RET0c
}
static_assert(sizeof(lrc::game::NativeGameParticle)==0x2c);
static_assert(offsetof(lrc::game::NativeGameParticle,life)==0x18);
static_assert(sizeof(lrc::game::NativeGameParticleFlamePreset)==0x24);
static_assert(sizeof(lrc::game::NativeGameParticleEmissionPreset)==0x30);
static_assert(offsetof(lrc::game::NativeGameParticleEmissionPreset,normalVelocity)==0x28);
static_assert(sizeof(lrc::game::NativeGameParticleStorage)==0x144);
static_assert(offsetof(lrc::game::NativeGameParticleStorage,unused)==0x24);
static_assert(offsetof(lrc::game::NativeGameParticleStorage,particles)==0x34);
static_assert(offsetof(lrc::game::NativeGameParticleStorage,buffer)==0xf8);
static_assert(offsetof(lrc::game::NativeGameParticleStorage,flameMaterial)==0x118);
static_assert(offsetof(lrc::game::NativeGameParticleStorage,gravity)==0x12c);
