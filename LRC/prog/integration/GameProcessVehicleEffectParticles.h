#pragma once
#include "GameProcessVehicleEffectPBlocks.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVehicleEffectPrototypes;
struct NativeVehicleEffectRuntimeInterface;
struct NativeVehicleEffectCurve;

// Secondary observer00/04 is separate from the entity's primary table.
// Both entries are real: changed RET4 and command RET8, including the literal
// unused0070310C command of an embedded system.
struct NativeVehicleEffectParticleObserverMethods {
    void (__thiscall* changed)(void*,NativeVehicleEffectPropertyBlockData*);
    void (__thiscall* command)(void*,std::uint32_t,void*);
};
struct NativeVehicleEffectParticleObserver {
    const NativeVehicleEffectParticleObserverMethods* methods;
    void* owner;
};
struct NativeVehicleEffectDustSystem {
    NativeVehicleEffectParticleObserver observer;
    float* distances;
    float maximumLife,gravity,viscosity,rotationViscosity,randomSpeed,spawnDistance;
    float normalVelocity,rotationSpeed;
    std::int32_t count,frame;
    NativeVehicleEffectPropertyBlockData* properties;
    NativeVehicleEffectCurve* alphaCurve;
    NativeVehicleEffectCurve* sizeCurve;
};
struct NativeVehicleEffectSplashSystem {
    NativeVehicleEffectParticleObserver observer;
    float* distances;
    float maximumLife,gravity,viscosity,rotationViscosity,randomSpeed;
    float normalSpread,spawnDistance,normalVelocity,rotationSpeed;
    std::int32_t count,frame;
    NativeVehicleEffectPropertyBlockData* properties;
    NativeVehicleEffectCurve* alphaCurve;
    NativeVehicleEffectCurve* sizeCurve;
};
namespace vehicle_particles {
struct Orientation { float x, y, z, w; };

// Shared prefix consumed by SimpleParticleRenderer. The mask tells it
// whether a frame number follows the orientation.
struct Sprite {
    NativeScoreVector position;
    float size;
    std::uint32_t color;
    float life;
    Orientation rotation;
};
struct DustParticle {
    Sprite sprite;
    NativeScoreVector velocity;
    float angle, spin;
    std::uint8_t alpha;
};
struct TrailParticle {
    Sprite sprite;
    int frame;
    NativeScoreVector velocity;
    float angle, spin;
    std::uint8_t alpha;
    NativeVehicleEffectDustSystem* system;
    NativeScoreVector center;
};
struct SplashParticle {
    Sprite sprite;
    int frame;
    NativeScoreVector velocity, spray;
    float angle, spin;
    std::uint8_t alpha;
    NativeVehicleEffectSplashSystem* system;
    NativeScoreVector center;
};
struct TrashParticle {
    Sprite sprite;
    int frame;
    NativeScoreVector velocity, angularVelocity;
    float gravity, viscosity, angularViscosity;
};

static_assert(sizeof(Sprite) == 0x28);
static_assert(sizeof(DustParticle) == 0x40);
static_assert(sizeof(TrailParticle) == 0x54);
static_assert(sizeof(SplashParticle) == 0x60);
static_assert(sizeof(TrashParticle) == 0x50);
} // namespace vehicle_particles

struct NativeVehicleEffectParticleEntityPrefix {
    const NativeVehicleEffectEntityMethods* methods;
    NativeVehicleEffectManager* manager;
    NativeVehicleEffectParticleObserver observer;
};
struct NativeVehicleEffectAdvancedDust {
    NativeVehicleEffectParticleEntityPrefix prefix;
    NativeVehicleEffectDustSystem small,large;
    NativeVehicleEffectEntity* material;
    vehicle_particles::TrailParticle* particles;
    std::int32_t count,activeCount;
    NativeVehicleEffectPropertyBlockData* emitter;
    NativeVehicleEffectPropertyBlockData* system;
    NativeVehicleEffectEntity* renderer;
    NativeScoreString texture;
    std::int32_t channels;
};
struct NativeVehicleEffectDust {
    NativeVehicleEffectParticleEntityPrefix prefix;
    float maximumLife,gravity,viscosity,rotationViscosity,randomSpeed,field24;
    float normalVelocity,rotationSpeed;
    vehicle_particles::DustParticle* particles;
    std::int32_t count,activeCount;
    NativeVehicleEffectCurve* alphaCurve;
    NativeVehicleEffectCurve* sizeCurve;
    NativeVehicleEffectEntity* material;
    NativeVehicleEffectPropertyBlockData* emitter;
    NativeVehicleEffectPropertyBlockData* system;
    NativeVehicleEffectEntity* renderer;
    NativeScoreString texture;
};
struct NativeVehicleEffectSplash {
    NativeVehicleEffectParticleEntityPrefix prefix;
    NativeVehicleEffectSplashSystem small;
    NativeVehicleEffectEntity* material;
    vehicle_particles::SplashParticle* particles;
    std::int32_t count,activeCount;
    NativeVehicleEffectPropertyBlockData* emitter;
    NativeVehicleEffectPropertyBlockData* system;
    NativeVehicleEffectEntity* renderer;
    NativeScoreString texture;
    std::int32_t channels;
};
struct NativeVehicleEffectTrash {
    NativeVehicleEffectParticleEntityPrefix prefix;
    vehicle_particles::TrashParticle* particles;
    std::int32_t count,activeCount;
    NativeVehicleEffectEntity* material;
    NativeVehicleEffectPropertyBlockData* emitter;
    NativeVehicleEffectPropertyBlockData* system;
    NativeVehicleEffectEntity* renderer;
    NativeScoreString texture;
};
enum class NativeVehicleEffectParticleFamily : std::uint32_t {
    AdvancedDust,Dust,Environment,Splash,Trash,Count
};

// The five genuine families, all25 original entity slots and five prototype
// slots. It borrows the sole PBlock/curve/registry/allocator/random owners.
// No manager, renderer, World or codeman singleton is manufactured here.
class GameProcessVehicleEffectParticles final {
public:
    GameProcessVehicleEffectParticles(GameProcessFoundation&,
        GameProcessVehicleEffectPBlocks&,GameProcessVehicleEffectPrototypes&);
    ~GameProcessVehicleEffectParticles();
    GameProcessVehicleEffectParticles(const GameProcessVehicleEffectParticles&)=delete;
    GameProcessVehicleEffectParticles& operator=(const GameProcessVehicleEffectParticles&)=delete;
    void Activate();
    void Shutdown(); //entities before renderer/material/PBlocks; prototype CRT uses flags0
    bool Active() const noexcept;
    static GameProcessVehicleEffectParticles& Required();
    void BindRuntimeInterface(NativeVehicleEffectRuntimeInterface*);
    void Register(NativeVehicleEffectParticleFamily); //original registrar settings+prototype dispatch
    void RegisterWithSettings(NativeVehicleEffectParticleFamily,void* canonicalSettings); //same registrar without publishing an incomplete editor singleton
    NativeVehicleEffectPrototype& Prototype(NativeVehicleEffectParticleFamily);
    const NativeVehicleEffectEntityMethods& Methods(NativeVehicleEffectParticleFamily) const;
    NativeVehicleEffectEntity* Create(NativeVehicleEffectParticleFamily);
    void Destroy(NativeVehicleEffectEntity*,std::uint32_t flags=1);
    NativeVehicleEffectParticleFamily Family(const NativeVehicleEffectEntity&) const;
    void Validate(const NativeVehicleEffectEntity&) const;
    std::uint32_t LiveEntities() const noexcept;
    std::int32_t Read(NativeVehicleEffectEntity&,foundation::FileHandle&);
    std::int32_t Write(const NativeVehicleEffectEntity&,foundation::FileHandle&);
    void EnsureEditor(NativeVehicleEffectEntity&); //005750DC, real borrowed interface+04
    NativeScoreString& Texture(NativeVehicleEffectEntity&);
    std::uint32_t& RandomSeed();
    NativeScoreTransform InverseView(NativeVehicleEffectParticleFamily) const;
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeVehicleEffectParticleObserver)==8);
static_assert(sizeof(NativeVehicleEffectDustSystem)==0x40);
static_assert(sizeof(NativeVehicleEffectSplashSystem)==0x44);
static_assert(offsetof(NativeVehicleEffectSplash,material)==0x54);
static_assert(offsetof(NativeVehicleEffectSplashSystem,properties)==0x38);
static_assert(sizeof(NativeVehicleEffectAdvancedDust)==0xc0);
static_assert(offsetof(NativeVehicleEffectAdvancedDust,emitter)==0xa0);
static_assert(sizeof(NativeVehicleEffectDust)==0x64);
static_assert(offsetof(NativeVehicleEffectDust,particles)==0x30);
static_assert(sizeof(NativeVehicleEffectSplash)==0x84);
static_assert(offsetof(NativeVehicleEffectSplash,small)+offsetof(NativeVehicleEffectSplashSystem,properties)==0x48);
static_assert(sizeof(NativeVehicleEffectTrash)==0x3c);
}
