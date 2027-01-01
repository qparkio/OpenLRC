#include "SparkTrails.h"
#include "game/GameParticlePool.h"
#include "game/GameParticleRendering.h"
#include "game/GamePlayerCar.h"
#include "game/GameRendererRoutines.h"
#include "game/GameVehicleFactoryEffects.h"
#include "game/ScoreAffineTransform.h"
#include "integration/GameRenderCache.h"
#include <algorithm>
#include <cstring>

namespace lrc::game {
namespace {
namespace shaders = dagor_native::shaders;
using particle::Vector;
using Trail = NativeGameSparkTrail;
using State = NativeGameSparkState;
using Storage = NativeGameSparkStorage;
using Block = foundation::DataBlock;
GameSparkTrailsServices* activeSparks;
constexpr auto* effectFile = "resources/game/fx.blk";

void unpack(float (&rgba)[4], foundation::Color32 value) {
    rgba[0] = value.r / 255.f;
    rgba[1] = value.g / 255.f;
    rgba[2] = value.b / 255.f;
    rgba[3] = value.a / 255.f;
}
template<class Component>
std::uint32_t pack(Component channel) {
    return (PhysicalColorByte(channel(3)) << 24) | (PhysicalColorByte(channel(0)) << 16)
        | (PhysicalColorByte(channel(1)) << 8) | PhysicalColorByte(channel(2));
}

void variation(float (&result)[2], const Block& block, const char* name, float fallback = 0) {
    if (const auto* b = block.GetBlockByName(name))
        ConfigureGameEffectValueVariation(result, *b, fallback, 0);
    else {
        result[0] = fallback;
        result[1] = 0;
    }
}

template<class Preset>
void configurePreset(Preset& preset, const Block& block) {
    if constexpr (std::is_same_v<Preset, NativeGameSparkSlidePreset>) {
        preset.amount = block.GetReal("amount", 1);
        preset.amountCoefficient = block.GetReal("amountK", 1);
        variation(preset.normalVelocity, block, "normVel");
        variation(preset.tangentVelocity, block, "tangVel");
    } else {
        if constexpr (std::is_same_v<Preset, NativeGameSparkExplosionPreset>)
            preset.amount = block.GetInt("amount", 30);
        else preset.amount = block.GetReal("amount", 30);
        variation(preset.velocity, block, "vel");
    }
    variation(preset.life, block, "life", 1);
    preset.objectVelocityScale = block.GetReal("objVelScale", 100) / 100.f;
    preset.width = block.GetReal("radius", .1f);
    unpack(preset.firstColor, block.GetColor("color1", {255, 0, 255, 255}));
    unpack(preset.secondColor, block.GetColor("color2", {255, 0, 0, 255}));
}

void configure(Storage& s, Block& block) {
    float fade = block.GetReal("fadeTime", .2f);
    if (!(fade > 0)) fade = .01f;
    s.fade = 1.f / fade;
    const auto step = block.GetReal("minStep", .01f);
    s.minimumStepSquared = step * step;
    s.maximumSegmentLength = block.GetReal("maxSegLen", 1);
    s.minimumTimeStep = block.GetReal("minTimeStep", fade / 7.f);
    s.gravity = block.GetReal("gravity", 9.8f);
    s.viscosity = block.GetReal("viscosity", 0);
    configurePreset(s.slide, block.GetOrAddBlock("carSlide"));
    configurePreset(s.explosion, block.GetOrAddBlock("carExplosion"));
    configurePreset(s.regen, block.GetOrAddBlock("carRegen"));
}

void spawn(Storage& storage, const NativeScoreVector& position,
           NativeScoreVector velocity, float life, float width, std::uint32_t color) {
    auto& trail = particle::acquire(storage.trails, storage.unused);
    trail.position = position;
    trail.velocity = velocity;
    trail.life = life;
    trail.width = width;
    trail.color = color;
    trail.time = 0;
    trail.points = 1;
    trail.history[0] = {position, 1};
}

template<class Preset>
void emit(State& state, const Preset& preset, int count,
          const NativeScoreVector& position, const NativeScoreVector& speed, Vector normal = {}) {
    auto& seed = state.randomState;
    for (int i = 0; i < count; ++i) {
        Vector impulse;
        if constexpr (std::is_same_v<Preset, NativeGameSparkSlidePreset>) {
            const Vector random{particle::signedRandom(seed), particle::signedRandom(seed),
                                particle::signedRandom(seed)};
            auto tangent = (random - normal * normal.dot(random)).unit();
            tangent.z = float(tangent.z);
            const double bounce = particle::sample(seed, preset.normalVelocity);
            const double slide = particle::sample(seed, preset.tangentVelocity);
            impulse = normal * bounce + tangent * slide;
        } else {
            // Explosion and regeneration sparks start in the upper hemisphere.
            const Vector random{particle::signedRandom(seed), ParticleRandom(seed), particle::signedRandom(seed)};
            impulse = random.unit() * particle::sample(seed, preset.velocity);
        }
        const auto velocity = (impulse + Vector(speed) * preset.objectVelocityScale).store();
        const float life = float(particle::sample(seed, preset.life));
        const auto blend = ParticleRandom(seed);
        const auto color = pack([&](int k) {
            const double first = preset.firstColor[k];
            return (preset.secondColor[k] - first) * blend + first;
        });
        spawn(state.storage, position, velocity, life, preset.width, color);
    }
}

void slideSparks(State& state, const NativeScoreVector& position, const NativeScoreVector& normal,
                 float intensity, const NativeScoreVector& velocity, float& remainder) {
    const auto& preset = state.storage.slide;
    const double strength = double(intensity) * preset.amountCoefficient;
    const double amount = (1 - 1 / (1 + strength * strength)) * preset.amount;
    emit(state, preset, particle::accumulate(amount, remainder), position, velocity, normal);
}

void advance(Storage& storage, float dt) {
    for (int i = 0; i < storage.trails.count; ++i) {
        auto& trail = storage.trails.entries[i];
        if (!(trail.life > 0)) continue;
        const double life = double(trail.life) - dt;
        trail.life = float(life);
        if (life > 0) particle::move(trail.position, trail.velocity, dt, storage.gravity, storage.viscosity);
    }
}

// History is stored in camera space. The head follows the live position,
// while the tail continues fading after the spark itself has stopped.
bool updateHistory(Trail& trail, const Storage& settings, const NativeScoreTransform& view, double dt) {
    auto* points = trail.history;
    if (trail.points == 1) {
        points[1] = {TransformLocalPoint(view, points[0].position), 1};
        points[0] = {TransformLocalPoint(view, trail.position), 1};
        trail.points = 2;
    }
    const double fade = settings.fade * dt;
    for (int i = 1; i < trail.points; ++i) {
        const double alpha = points[i].alpha - fade;
        points[i].alpha = float(alpha);
        if (!(alpha > 0)) {
            if (i == 1) return false;
            trail.points = i;
            break;
        }
    }
    if (!(trail.life > 0)) return true;

    const double elapsed = trail.time + dt;
    if (elapsed >= settings.minimumTimeStep) {
        const auto keep = (std::min)(trail.points, int(std::size(trail.history)) - 1);
        std::memmove(points + 1, points, keep * sizeof(*points));
        trail.points = keep + 1;
        trail.time = 0;
    } else trail.time = float(elapsed);
    points[0].position = TransformLocalPoint(view, trail.position);
    points[1].alpha = 1;

    const Vector step = Vector(points[0].position) - points[1].position;
    const auto length = step.length();
    if (length > settings.maximumSegmentLength && length > 0) {
        const Vector correction = step * (1 - settings.maximumSegmentLength / length);
        for (int i = 1; i < trail.points; ++i)
            points[i].position = (Vector(points[i].position) + correction).store();
    }
    return true;
}

void prepare(Storage& storage, const NativeScoreTransform& view, float dt) {
    for (int i = 0; i < storage.trails.count; ++i) {
        auto& trail = storage.trails.entries[i];
        if (trail.points && !updateHistory(trail, storage, view, dt)) {
            if (storage.unused.append(i) < 0) throw std::bad_alloc();
            trail.points = 0;
        }
    }
}

// Emit one pair of vertices for each history sample. The first pair takes
// the direction of the first segment, so the strip starts at full width.
void appendPoint(Storage& s, NativeScoreVector position, float width, std::uint32_t color) {
    auto& vertices = s.vertices;
    const int first = vertices.appendUninitialized(2);
    if (first < 0) throw std::bad_alloc();
    const Vector point = position;
    Vector side{};
    if (first == 0) {
        s.previousWidth = width;
    } else {
        side = (point - s.previousPosition).cross(point).unit();
        if (first == 2) {
            const auto offset = side * s.previousWidth;
            vertices.entries[0].position = (Vector(s.previousPosition) - offset).store();
            vertices.entries[1].position = (Vector(s.previousPosition) + offset).store();
        }
        s.faces += 2;
    }
    const auto offset = side * width;
    vertices.entries[first] = {(point - offset).store(), color, 0, .5f};
    vertices.entries[first + 1] = {(point + offset).store(), color, 1, .5f};
    s.previousPosition = position;
}

void submitTrail(Storage& s) {
    if (s.faces <= 0) return;
    auto& indices = s.indices;
    const int needed = s.faces * 3;
    if (needed > indices.count) {
        const int start = indices.appendUninitialized(needed - indices.count);
        if (start < 0) throw std::bad_alloc();
        for (int i = start; i < needed; i += 6) {
            const int v = i / 3;
            const int pair[]{v, v + 1, v + 2, v + 1, v + 3, v + 2};
            std::copy(std::begin(pair), std::end(pair), indices.entries + i);
        }
    }
    AppendNativeShaderBufferGeometry(s.buffer, s.vertices.entries, s.vertices.count, indices.entries, s.faces);
}

void drawTrail(Storage& s, const Trail& trail) {
    if (trail.points < 2) return;
    const auto color = trail.color;
    const float rgba[]{float((color >> 16) & 255) / 255, float((color >> 8) & 255) / 255,
                       float(color & 255) / 255, float(color >> 24) / 255};
    s.vertices.count = 0;
    s.faces = 0;
    for (int i = 0; i < trail.points; ++i) {
        const auto& p = trail.history[i];
        const auto faded = pack([&](int k) { return double(rgba[k]) * p.alpha; });
        appendPoint(s, p.position, trail.width, faded);
    }
    submitTrail(s);
}

void reserveTrails(ScoreNativeTable<Trail>& trails, int additional) {
    const int required = trails.count + additional;
    if (required <= trails.capacity) return;
    auto* allocator = trails.allocator;
    auto* data = allocator->methods->reallocate(allocator, trails.entries, required * sizeof(Trail));
    if (!data) throw std::bad_alloc();
    trails.entries = static_cast<Trail*>(data);
    trails.capacity = int(allocator->methods->blockSize(allocator, data) / sizeof(Trail));
}
} // namespace

GameSparkTrailsServices::GameSparkTrailsServices(State nativeState, GameFoundationBridge& foundation,
        GameRenderBatchServices& rendering, resources::ManagedTextureManager& textures,
        shaders::ShaderNameRegistry& names, foundation::LifecycleExitRegistration exits) noexcept
    : state(nativeState), foundation(foundation), rendering(rendering), textures(textures),
      names(names), exits(exits) {}
GameSparkTrailsServices::~GameSparkTrailsServices() { Deactivate(); }
void GameSparkTrailsServices::Activate() {
    if (activeSparks && activeSparks != this) throw std::logic_error("SparkTrails owner already composed");
    activeSparks = this;
}
void GameSparkTrailsServices::Deactivate() noexcept {
    if (activeSparks == this) activeSparks = nullptr;
}
GameSparkTrailsServices& GameSparkTrailsServices::Required() {
    if (!activeSparks) throw std::logic_error("Spark trail storage and renderer required");
    return *activeSparks;
}

void InitializeGameSparkTrailsCRT() {
    auto& owner = GameSparkTrailsServices::Required();
    auto& s = owner.state.storage;
    s.unattributed548 = 0;
    s.unattributed54c = 1;
    particle::registerSlot(owner.exits, s.material);
    particle::registerSlot(owner.exits, s.element);
    particle::registerTable(owner.exits, s.vertices, owner.foundation.RequiredDefaultAllocator());
    particle::registerTable(owner.exits, s.indices, owner.foundation.RequiredDefaultAllocator());
    particle::registerTable(owner.exits, s.trails, owner.foundation.RequiredDefaultAllocator());
    particle::registerTable(owner.exits, s.unused, owner.foundation.RequiredDefaultAllocator());
}

void __fastcall SpawnGameCarSlideSparks(const NativeScoreVector& position,
        const NativeScoreVector& normal, float intensity, const NativeScoreVector* velocity, float* remainder) {
    slideSparks(GameSparkTrailsServices::Required().state, position, normal, intensity, *velocity, *remainder);
}
void __fastcall SpawnGameSparkTrail(const NativeScoreVector& position,
        const NativeScoreVector& velocity, float life, float width, std::uint32_t color) {
    spawn(GameSparkTrailsServices::Required().state.storage, position, velocity, life, width, color);
}
void __fastcall SpawnGameCarExplosionSparks(const NativeScoreVector& position, const NativeScoreVector& velocity) {
    auto& state = GameSparkTrailsServices::Required().state;
    const auto& preset = state.storage.explosion;
    emit(state, preset, preset.amount, position, velocity);
}
void __fastcall SpawnGameCarRegenSparks(const NativeScoreVector& position,
        const NativeScoreVector& velocity, float dt, float* remainder) {
    auto& state = GameSparkTrailsServices::Required().state;
    const auto& preset = state.storage.regen;
    const int count = particle::accumulate(double(dt) * preset.amount, *remainder);
    emit(state, preset, count, position, velocity);
}
void AdvanceGameSparkTrails(float dt) {
    advance(GameSparkTrailsServices::Required().state.storage, dt);
}
void PrepareGameSparkTrails(float dt) {
    auto& state = GameSparkTrailsServices::Required().state;
    prepare(state.storage, state.camera.view, dt);
}
void DrawGameSparkTrails() {
    auto& owner = GameSparkTrailsServices::Required();
    auto& s = owner.state.storage;
    if (!s.buffer) return;
    const auto enabled = SetGameRenderCacheEnabled(0);
    EngineBeginRenderCall0064d138();
    struct Restore {
        GameRenderBatchServices& rendering;
        std::uint8_t enabled;
        ~Restore() {
            SetGameShaderWorldTransform(&rendering.matrices.identity);
            EngineEndRenderCall0064d7ec();
            SetGameRenderCacheEnabled(enabled);
        }
    } restore{owner.rendering, std::uint8_t(enabled)};
    SetGameShaderWorldTransform(reinterpret_cast<const shaders::ShaderAffineMatrix*>(&owner.state.camera.inverse));
    for (int i = 0; i < s.trails.count; ++i) drawTrail(s, s.trails.entries[i]);
    FlushNativeShaderBuffer(s.buffer);
}

void __fastcall ConfigureGameSparkSlide(const Block& block) {
    configurePreset(GameSparkTrailsServices::Required().state.storage.slide, block);
}
void __fastcall ConfigureGameSparkExplosion(const Block& block) {
    configurePreset(GameSparkTrailsServices::Required().state.storage.explosion, block);
}
void __fastcall ConfigureGameSparkRegen(const Block& block) {
    configurePreset(GameSparkTrailsServices::Required().state.storage.regen, block);
}
void ReleaseGameSparkTrails() {
    auto& s = GameSparkTrailsServices::Required().state.storage;
    s.unused.release();
    s.trails.release();
    s.vertices.release();
    s.indices.release();
    particle::release(s.buffer);
    particle::release(s.element);
    particle::release(s.material);
}
bool ReloadGameSparkTrailsConfiguration() {
    Block document;
    if (!LoadGameDataBlockFile(document, effectFile)) return false;
    auto* block = document.GetBlockByName("sparkTrails");
    if (!block) return false;
    auto& storage = GameSparkTrailsServices::Required().state.storage;
    auto candidate = storage; // Non-owning snapshot. configure only writes presets.
    configure(candidate, *block);
    storage = candidate;
    return true;
}
void InitializeGameSparkTrails() {
    Block document;
    LoadGameDataBlockFile(document, effectFile);
    auto& block = document.GetOrAddBlock("sparkTrails");
    auto& owner = GameSparkTrailsServices::Required();
    auto& state = owner.state;
    auto& s = state.storage;
    configure(s, block);
    try {
        {
            particle::MaterialSource source;
            source.create(s.material, block.GetStr("shader", "additive_trails"));
        }
        s.textureVariable = shaders::FindMaterialShaderName(owner.names, "tex");
        particle::createElement(s.element, s.material, state.channels);
        particle::createBuffer(s.buffer, s.element, state.channels, 5000, 5000);
        particle::setTexture(owner.textures, s.material, s.textureVariable, state.textureId,
                             block.GetStr("texture", nullptr));
        reserveTrails(s.trails, 400);
    } catch (...) {
        ReleaseGameSparkTrails();
        throw;
    }
}

} // namespace lrc::game
