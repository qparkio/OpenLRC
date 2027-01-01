#include "GameParticles.h"
#include "GameCarPlayerClasses.h"
#include "GameParticlePool.h"
#include "GameParticleRendering.h"
#include "GameRendererRoutines.h"
#include "GamePlayerCar.h"
#include "GameVehicleFactoryEffects.h"
#include "integration/GameActorCacheLifetime.h"
#include "integration/GameActorResources.h"
#include "integration/GameRenderBatch.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace lrc::game {
namespace {
namespace shaders = dagor_native::shaders;
using particle::Vector;
using Particle = NativeGameParticle;
using State = NativeGameParticleState;
using Storage = NativeGameParticleStorage;
using Flame = NativeGameParticleFlamePreset;
using Jet = NativeGameParticleEmissionPreset;
using Block = foundation::DataBlock;
GameParticleServices* activeParticles;
constexpr auto* effectFile = "resources/game/ExplodeFx.blk";

void spawn(State& state, NativeScoreVector position, NativeScoreVector velocity, float life, float radius) {
    auto& storage = state.storage;
    auto& p = particle::acquire(storage.particles, storage.unused);
    const double angle = ParticleRandom(state.random) * 6.283185307179586f;
    p = {position, velocity, 1, 1.f / life, radius, float(std::sin(angle)), float(std::cos(angle))};
}

// The direction of the impulse lies in the ground plane. The continuous and
// directional emitters round the normalization length before dividing.
template<class Preset>
void emit(State& state, const Preset& preset, const NativeScoreVector& position,
          const NativeScoreVector& objectVelocity, int count, bool roundLength, const NativeScoreVector* normal = nullptr) {
    auto& seed = state.random;
    for (int i = 0; i < count; ++i) {
        const auto displacement = particle::direction(seed);
        Vector impulse{particle::signedRandom(seed), 0, particle::signedRandom(seed)};
        double length = impulse.length();
        if (roundLength) length = float(length);
        if (length != 0) impulse = impulse / length;

        auto point = Vector(position) + displacement * preset.positionRange * ParticleRandom(seed);
        if constexpr (std::is_same_v<Preset, Jet>) {
            point = point + Vector(*normal) * preset.normalOffset;
            impulse = impulse.store();
        }
        auto velocity = Vector(objectVelocity) * preset.objectVelocityScale +
                        impulse * particle::sample(seed, preset.velocity);
        if constexpr (std::is_same_v<Preset, Jet>)
            velocity = velocity + Vector(*normal) * particle::sample(seed, preset.normalVelocity);
        const auto life = float(particle::sample(seed, preset.life));
        const auto radius = float(particle::sample(seed, preset.radius));
        spawn(state, point.store(), velocity.store(), life, radius);
    }
}

void emitJet(State& state, const Jet& preset, const NativeScoreVector* position,
             const NativeScoreVector* normal, float dt, const NativeScoreVector* velocity, float* remainder) {
    const int count = particle::accumulate(double(dt) * preset.amount, *remainder);
    emit(state, preset, *position, *velocity, count, true, normal);
}

void advance(Storage& storage, float dt) {
    auto& particles = storage.particles;
    for (int i = 0; i < particles.count; ++i) {
        auto& p = particles.entries[i];
        if (!(p.life > 0)) continue;
        const double life = p.life - double(dt) * p.inverseLife;
        p.life = float(life);
        if (life > 0) particle::move(p.position, p.velocity, dt, storage.gravity, storage.viscosity);
        if (!(p.life > 0) && storage.unused.append(i) < 0) throw std::bad_alloc();
    }
}

struct BillboardVertex {
    NativeScoreVector position;
    std::uint32_t color;
    float u, v;
};
static_assert(sizeof(BillboardVertex) == 24);

void billboard(NativeGameShaderBuffer* buffer, const NativeScoreTransform& camera,
               const Particle& p, double radius, bool smoke, std::uint32_t color,
               double u, double v, double width, double height) {
    const auto x = vehicle_math::axis(camera, 0), y = vehicle_math::axis(camera, 1);
    auto right = (x * p.cosine - y * p.sine) * radius;
    const auto up = (x * p.sine + y * p.cosine) * radius;
    // The smoke pass stores the entire first axis. Flame keeps X in the
    // calculation precision while storing Y and Z in the vertex scratch space.
    if (smoke) right.x = float(right.x);
    right.y = float(right.y);
    right.z = float(right.z);
    const Vector center = p.position;
    const BillboardVertex quad[] = {
        {(center - right - up).store(), color, float(u), float(v)},
        {(center + right - up).store(), color, float(u + width), float(v)},
        {(center - right + up).store(), color, float(u), float(v + height)},
        {(center + right + up).store(), color, float(u + width), float(v + height)},
    };
    constexpr int indices[] = {0, 1, 2, 2, 1, 3};
    AppendNativeShaderBufferGeometry(buffer, quad, 4, indices, 2);
}

void drawSmoke(const Storage& storage, const NativeScoreTransform& camera, const Particle& p) {
    if (!(p.life > 0 && p.life < storage.smokeLifeScale)) return;
    const double life = double(p.life) / storage.smokeLifeScale;
    const double age = 1 - life;
    const double radius = (1 + age * storage.smokeRadiusDelta) * p.radius;
    const double peak = storage.smokeMidPoint;
    const double t = float(life) > peak ? float(age) / (1 - peak) : float(life) / peak;
    const auto alpha = PhysicalColorByte((3 - (t + t)) * t * t);
    billboard(storage.buffer, camera, p, radius, true, (alpha << 24) | 0xffffffu, 0, 0, 1, 1);
}

void drawFlame(const Storage& storage, const NativeScoreTransform& camera, const Particle& p) {
    if (!(p.life > storage.flameLifeScale) || storage.xFrames <= 0) return;
    const double age = (1. - p.life) / (1. - storage.flameLifeScale);
    const int frame = TruncateToInt(std::floor(age * storage.frameCount));
    const double u = double(storage.frameWidth) * (frame % storage.xFrames);
    const double v = double(storage.frameHeight) * (frame / storage.xFrames);
    billboard(storage.buffer, camera, p, p.radius, false, 0xffffffffu, u, v,
              storage.frameWidth, storage.frameHeight);
}

template<class Preset>
void configurePreset(Preset& preset, Block& block) {
    preset.amount = block.GetReal("amount", 5);
    preset.positionRange = block.GetReal("posRange", .5f);
    ConfigureGameEffectValueVariation(preset.velocity, block.GetOrAddBlock("vel"), 0, 0);
    if constexpr (std::is_same_v<Preset, Jet>)
        ConfigureGameEffectValueVariation(preset.normalVelocity, block.GetOrAddBlock("normVel"), 0, 0);
    ConfigureGameEffectValueVariation(preset.life, block.GetOrAddBlock("life"), 1, 0);
    ConfigureGameEffectValueVariation(preset.radius, block.GetOrAddBlock("radius"), 1, 0);
    preset.objectVelocityScale = block.GetReal("objVelScale", 100) / 100.f;
    if constexpr (std::is_same_v<Preset, Jet>) preset.normalOffset = block.GetReal("normOfs", 0);
}

void configure(Storage& storage, Block& block) {
    const int columns = (std::max)(block.GetInt("xFrames", 1), 1);
    const int rows = (std::max)(block.GetInt("yFrames", 1), 1);
    if (columns > INT32_MAX / rows) throw std::invalid_argument("Invalid flame atlas dimensions");
    storage.xFrames = columns;
    storage.yFrames = rows;
    storage.frameCount = columns * rows;
    storage.frameWidth = 1.f / columns;
    storage.frameHeight = 1.f / rows;
    storage.gravity = block.GetReal("gravity", 9.8f);
    storage.viscosity = block.GetReal("viscosity", 0);
    storage.flameLifeScale = float(1 - block.GetReal("flameLifePercent", 50) / 100.);
    storage.smokeLifeScale = block.GetReal("smokeLifePercent", 70) / 100.f;
    storage.smokeMidPoint = block.GetReal("smokeMidPoint", 40) / 100.f;
    storage.smokeRadiusDelta = block.GetReal("smokeRadiusDelta", 100) / 100.f;
    configurePreset(storage.continuousFlame, block.GetOrAddBlock("CarExplodeFlame"));
    configurePreset(storage.explosionBurst, block.GetOrAddBlock("CarExplodeBurst"));
    configurePreset(storage.turbo, block.GetOrAddBlock("CarTurboFlame"));
    configurePreset(storage.jump, block.GetOrAddBlock("CarJumpFlame"));
    configurePreset(storage.attack, block.GetOrAddBlock("CarAttackFlame"));
}

} // namespace

GameParticleServices::GameParticleServices(State state, GameFoundationBridge& foundation,
        resources::ManagedTextureManager& textures, shaders::ShaderNameRegistry& names) noexcept
    : state(state), foundation(foundation), textures(textures), names(names) {}
GameParticleServices::~GameParticleServices() { Deactivate(); }
void GameParticleServices::Activate() {
    if (activeParticles && activeParticles != this) throw std::logic_error("Particle owner already active");
    activeParticles = this;
}
void GameParticleServices::Deactivate() noexcept {
    if (activeParticles == this) activeParticles = nullptr;
}
GameParticleServices& GameParticleServices::Required() {
    if (!activeParticles) throw std::logic_error("Canonical particle owner required");
    return *activeParticles;
}

void InitializeGameParticlesCRT() {
    auto& owner = GameParticleServices::Required();
    auto& s = owner.state.storage;
    const auto& exits = GameCarPlayerClassServices::Required().exits;
    s.field408 = 0;
    s.field40c = 1;
    particle::registerSlot(exits, s.flameMaterial);
    particle::registerSlot(exits, s.smokeMaterial);
    particle::registerSlot(exits, s.flameElement);
    particle::registerSlot(exits, s.smokeElement);
    s.xFrames = s.yFrames = 1;
    s.frameWidth = s.frameHeight = 1;
    particle::registerTable(exits, s.particles, owner.foundation.RequiredDefaultAllocator());
    particle::registerTable(exits, s.unused, owner.foundation.RequiredDefaultAllocator());
}

void InitializeGameParticles() {
    auto& owner = GameParticleServices::Required();
    auto& state = owner.state;
    auto& s = state.storage;
    foundation::DataBlock document;
    LoadGameDataBlockFile(document, effectFile);
    const auto& block = document.GetOrAddBlock("ExplodeFx");
    try {
        {
            particle::MaterialSource source;
            source.create(s.flameMaterial, block.GetStr("flameShader", "explode_fx_flame"));
            source.create(s.smokeMaterial, block.GetStr("smokeShader", "explode_fx_smoke"));
        }
        s.textureVariable = shaders::FindMaterialShaderName(owner.names, "tex");
        particle::createElement(s.flameElement, s.flameMaterial, state.channels);
        particle::createElement(s.smokeElement, s.smokeMaterial, state.channels);
        particle::createBuffer(s.buffer, s.flameElement, state.channels, 4000, 1000);
        ConfigureGameParticles(&document);
    } catch (...) {
        ReleaseGameParticles();
        throw;
    }
}

void ReleaseGameParticles() {
    auto& s = GameParticleServices::Required().state.storage;
    s.unused.release();
    s.particles.release();
    particle::release(s.buffer);
    particle::release(s.flameElement);
    particle::release(s.flameMaterial);
    particle::release(s.smokeElement);
    particle::release(s.smokeMaterial);
}

bool ReloadGameParticlesConfiguration() {
    foundation::DataBlock document;
    if (!LoadGameDataBlockFile(document, effectFile)) return false;
    auto* block = document.GetBlockByName("ExplodeFx");
    if (!block || !*block->GetStr("flameTexture", "") || !*block->GetStr("smokeTexture", ""))
        return false;
    const int x = block->GetInt("xFrames", 1), y = block->GetInt("yFrames", 1);
    if (x < 1 || y < 1 || x > INT32_MAX / y) return false;
    ConfigureGameParticles(&document);
    return true;
}

void __fastcall ConfigureGameParticles(Block* document) {
    auto& owner = GameParticleServices::Required();
    auto& state = owner.state;
    auto& s = state.storage;
    auto& block = document->GetOrAddBlock("ExplodeFx");
    // Parse all scalar fields before updating the live texture bindings.
    auto candidate = s;
    configure(candidate, block);
    particle::setTexture(owner.textures, s.flameMaterial, s.textureVariable, state.flameTexture,
                         block.GetStr("flameTexture", nullptr));
    particle::setTexture(owner.textures, s.smokeMaterial, s.textureVariable, state.smokeTexture,
                         block.GetStr("smokeTexture", nullptr));
    s = candidate;
}
void __fastcall ConfigureGameParticleContinuousFlame(Block* block) {
    configurePreset(GameParticleServices::Required().state.storage.continuousFlame, *block);
}
void __fastcall ConfigureGameParticleExplosionBurst(Block* block) {
    configurePreset(GameParticleServices::Required().state.storage.explosionBurst, *block);
}

void __stdcall AdvanceGameParticles(float dt) {
    advance(GameParticleServices::Required().state.storage, dt);
}
void DrawGameParticles() {
    const auto& state = GameParticleServices::Required().state;
    const auto& s = state.storage;
    if (!s.buffer) return;
    EngineBeginRenderCall0064d138();
    struct RenderScope { ~RenderScope() { EngineEndRenderCall0064d7ec(); } } scope;
    SetGameShaderWorldTransform(reinterpret_cast<const shaders::ShaderAffineMatrix*>(&state.identity));
    SetNativeShaderBufferElement(s.buffer, s.smokeElement);
    for (int i = 0; i < s.particles.count; ++i)
        drawSmoke(s, state.camera.inverse, s.particles.entries[i]);
    SetNativeShaderBufferElement(s.buffer, s.flameElement);
    for (int i = 0; i < s.particles.count; ++i)
        drawFlame(s, state.camera.inverse, s.particles.entries[i]);
    FlushNativeShaderBuffer(s.buffer);
}

void ClearGameSceneExplosions() {
    auto& objects = GameParticleServices::Required().state.sceneExplosions;
    for (int i = 0; i < objects.count; ++i)
        if (auto* object = objects.entries[i]) object->methods->release(object);
    objects.release();
    ClearNativeActorSceneCache();
    ClearNativeActorGraphCache();
    ClearNativeActorAnimationCache();
}

void __fastcall SpawnGameParticle(const NativeScoreVector* point, const NativeScoreVector* velocity,
                                   float life, float radius) {
    spawn(GameParticleServices::Required().state, *point, *velocity, life, radius);
}

void __fastcall SpawnGameCarContinuousFlame(const NativeScoreVector* point,
        const NativeScoreVector* velocity, float dt, float* remainder) {
    auto& state = GameParticleServices::Required().state;
    const auto& preset = state.storage.continuousFlame;
    const int count = particle::accumulate(double(dt) * preset.amount, *remainder);
    emit(state, preset, *point, *velocity, count, true);
}

void __fastcall SpawnGameCarExplosionBurst(const NativeScoreVector* point, const NativeScoreVector* velocity) {
    auto& state = GameParticleServices::Required().state;
    const auto& preset = state.storage.explosionBurst;
    emit(state, preset, *point, *velocity, TruncateToInt(std::nearbyint(preset.amount)), false);
}

void __fastcall SpawnGameCarTurboFlame(const NativeScoreVector* point, const NativeScoreVector* normal,
        float dt, const NativeScoreVector* velocity, float* remainder) {
    auto& state = GameParticleServices::Required().state;
    emitJet(state, state.storage.turbo, point, normal, dt, velocity, remainder);
}
void __fastcall SpawnGameCarJumpFlame(const NativeScoreVector* point, const NativeScoreVector* normal,
        float dt, const NativeScoreVector* velocity, float* remainder) {
    auto& state = GameParticleServices::Required().state;
    emitJet(state, state.storage.jump, point, normal, dt, velocity, remainder);
}
void __fastcall SpawnGameCarAttackFlame(const NativeScoreVector* point, const NativeScoreVector* normal,
        float dt, const NativeScoreVector* velocity, float* remainder) {
    auto& state = GameParticleServices::Required().state;
    emitJet(state, state.storage.attack, point, normal, dt, velocity, remainder);
}

} // namespace lrc::game
