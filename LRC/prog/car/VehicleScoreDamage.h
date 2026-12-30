#pragma once

#include "game/ScoreGameplayNative.h"
#include <cstddef>
#include <cstdint>

namespace lrc::physics { class PhysicalMaterials; }
namespace lrc::game { class ScoreReplayServices; }
namespace lrc::foundation { class DataBlock; }
struct NativeGarageVisualResource;

struct NativeVehicleDamageNode {
    std::int32_t node; // -1 entries are skipped, 004c7966
    float weight;
};
struct NativeVehicleDamageNodes {
    NativeVehicleDamageNode* entries;
    std::int32_t count;
};
struct NativeVehicleDamageMesh;
struct NativeVehicleDamageMeshMethods {
    std::uintptr_t unknown00[9];
    void (__thiscall* setNodeDamage)(NativeVehicleDamageMesh*, std::int32_t, float); // +24
    std::uintptr_t unknown28[9];
    std::int32_t (__thiscall* beginUpdate)(NativeVehicleDamageMesh*); // +4c, nodeCount EAX in0055f78c
    std::int32_t (__thiscall* findPart)(NativeVehicleDamageMesh*, const NativeScoreString*); //+50,00561a9c,RET04
    std::uintptr_t unknown54[3];
    float (__thiscall* nodeScale)(NativeVehicleDamageMesh*, std::int32_t); // +60, ST0
};
struct NativeVehicleDamageMesh { const NativeVehicleDamageMeshMethods* methods; };

struct NativeTrashQuaternion { float x, y, z, w; };
struct NativeTrashParticle;
struct NativeTrashParticleMethods {
    std::uintptr_t unknown00[17];
    void (__thiscall* setInteger)(NativeTrashParticle*, std::uint32_t, std::int32_t); // +44
    void (__thiscall* setReal)(NativeTrashParticle*, std::uint32_t, float); // +48
    std::uintptr_t unknown4c;
    void (__thiscall* setVector)(NativeTrashParticle*, std::uint32_t, const NativeScoreVector*); // +50
    void (__thiscall* setQuaternion)(NativeTrashParticle*, std::uint32_t, const NativeTrashQuaternion*); // +54
    std::uintptr_t unknown58[2];
    void (__thiscall* setColor)(NativeTrashParticle*, std::uint32_t, std::uint32_t); // +60
};
struct NativeTrashParticle { const NativeTrashParticleMethods* methods; };
struct NativeTrashSource;
struct NativeTrashSourceMethods {
    std::uintptr_t unknown00[2];
    void (__thiscall* release)(NativeTrashSource*); // +08, 00461170
    std::uintptr_t unknown0c[17];
    NativeTrashParticle* (__thiscall* create)(NativeTrashSource*, std::int32_t); // +50, argument0
    void (__thiscall* commit)(NativeTrashSource*, NativeTrashParticle*); // +54
};
struct NativeTrashSource { const NativeTrashSourceMethods* methods; };

// The nine native value/variation pairs are retained as stored parameters.
// Their particle keys are assigned by 00463bb4; no extra configuration names.
struct NativeTrashParameters {
    float valueVariation[18]; // +00..44
    float countScale;         // +48
    float vehicleVelocityScale; // +4c
    std::int32_t firstFrame;  // +50, 'sfrm' from SimpleParamBlock
    std::int32_t lastFrame;   // +54, 'efrm'; native IDIV uses last-first
    NativeScoreVector colorScale; // +58
    float remainder;         // +64, retained fractional count
};
struct NativeVehicleImpactEffectData {
    NativeTrashParameters sliding; //+00,004656c4 child "sliding"
    std::uint32_t slidingUnknown68[2];
    NativeTrashParameters trash; // +70, frame words+c0/c4
    std::uint32_t trashUnknownD8[2];
    NativeTrashParameters kill; //+e0,004656c4 child "kill"
    std::uint32_t killUnknown148[2];
    NativeTrashParameters windows; //+150
    std::uint32_t windowsUnknown1b8[2];
};
namespace lrc::game { struct NativeGameSectorNode; }
struct NativeDriverTransformOwner;
namespace dagor_native::dx9 { struct TextureResourceRecord; }
struct NativeVehicleImpactEffect;
struct NativeVehicleImpactEffectMethods {
    void (__thiscall* destroy)(NativeVehicleImpactEffect*, std::uint32_t); // 00460ff0
};
struct NativeVehicleImpactEffect {
    const NativeVehicleImpactEffectMethods* methods;
    NativeDriverTransformOwner* helper; //+04, borrowed
    NativeScoreVector offset, direction; //+08,+14
    NativeScoreVector worldPosition, worldDirection; //+20,+2c
    float intensity, decay; //+38,+3c
    float minimumAngleCosine, maximumAngleCosine;
    float size, farSize, depthOffset, range, rangeSquared, farRange;
    std::uint32_t color;
    dagor_native::dx9::TextureResourceRecord* textureOwner;
    std::int16_t textureId, reflectionTextureId;
    std::int32_t type; // 0 brake, 1 reverse, 2 headlight, 3 sidelight, 4 hit
};
struct NativePhysicalShadowHelper {
    NativeScoreTransform transform;
    NativeDriverTransformOwner* helper; //+30, borrowed from vehicle.helpers
};
struct NativeVehicleEffectReference;
struct NativeVehicleEffectReferenceMethods {
    std::uintptr_t unknown00[2];
    void (__thiscall* release)(NativeVehicleEffectReference*); // +08
};
struct NativeVehicleEffectReference { const NativeVehicleEffectReferenceMethods* methods; };
// Only storage ownership is known for these tables. Element size is not
// inferred from their common 16-byte prefix.
struct NativeVehicleEffectStorage {
    std::int32_t capacity, count;
    void* entries;
    NativeScoreAllocator* allocator;
};
struct NativeVehicleImpactEffects;
struct NativeVehicleImpactEffectsMethods {
    void (__thiscall* destroy)(NativeVehicleImpactEffects*, std::uint32_t); // +00, 00461034
    std::uint32_t (__thiscall* onNode)(NativeVehicleImpactEffects*, void*,
        std::uint32_t, const char*); // +04, 00462b44, RET0c
    void (__thiscall* notify)(NativeVehicleImpactEffects*,std::uint32_t unused); //+08,004010C4 RET4
    void (__thiscall* load)(NativeVehicleImpactEffects*, const char*); // +0c, 00465fdc
};
struct NativeVehicleImpactEffects {
    const NativeVehicleImpactEffectsMethods* methods;
    NativeScoreVehicle* vehicle; // +04
    std::uint8_t enabled08, enabled09;
    std::uint8_t flareFlags[4]; //+0a, replay payload order 0,3,2,1
    std::uint8_t unknown0e[2];
    ScoreNativeTable<NativeVehicleImpactEffect*> effects; // +10
    NativeDriverTransformOwner* projectorNode; // +20
    float projectorParameters[5]; // +24..34
    ScoreNativeTable<NativePhysicalShadowHelper> shadows; // +38, native element stride0x34
    ScoreNativeTable<NativeScoreTransform> exhaustTransforms; // +48
    NativeVehicleImpactEffectData* data; // +58
    NativeTrashSource* source; // +5c
    NativeVehicleEffectReference* dust; // +60
    NativeVehicleEffectReference* burnSmoke; // +64
    NativeVehicleEffectReference* splash; // +68
    NativeVehicleEffectReference* source6c;
    NativeTrashSource* activeTrash; // +70, borrowed aliases set by load
    NativeVehicleEffectReference* activeDust;
    NativeVehicleEffectReference* activeBurnSmoke;
    NativeVehicleEffectReference* activeSplash;
    NativeVehicleEffectReference* activeSource6c;
    float slideRemainder, elapsed, fireRemainder, turboRemainder, regenRemainder; // +84..94
    ScoreNativeTable<float> wheelFlameCounters; // +98
    std::uint8_t exhaustEnabled; // +a8
    std::uint8_t unknowna9[3];
    std::int32_t exhaustMinimumParticles, exhaustMaximumParticles; // +ac/b0
    float exhaustMinimumPower, exhaustMaximumPower; // +b4/b8
    float exhaustMinimumFrequency, exhaustMaximumFrequency; // +bc/c0
    float exhaustMinimumColor[4]; // +c4
    float exhaustMaximumColor[4]; // +d4
    std::uint8_t unknowne4[0x0c];
    float exhaustMinimumLength, exhaustMaximumLength; // +f0/f4
    std::uint32_t exhaustFieldf8;
    float smokeRemainder; // +fc
    float smokeParticlesPerSecond; // +100
    float smokeMinimumDamage; // +104
    float smokeMinimumColor[4]; // +108
    float smokeMaximumColor[4]; // +118
    std::uint32_t smokeField128, smokeField12c;
    float neonColor[4]; // +130
    float neonAngularFrequency; // +140
};

struct NativePhysicalCollisionActor { const void* methods; };
struct NativePhysicalCollisionActorA {
    NativePhysicalCollisionActor actor;
    NativeScoreVehicle* physical; // +04, first/third registry tables
};
struct NativePhysicalCollisionActorB {
    NativePhysicalCollisionActor actor;
    std::uint32_t unknown04;
    NativeScoreVehicle* physical; // +08, second registry table
};
struct NativePhysicalCollisionObserver;
struct NativePhysicalCollisionObserverMethods {
    void (__thiscall* onContact)(NativePhysicalCollisionObserver*, NativePhysicalCollisionActor*,
                                NativePhysicalCollisionActor*, const NativeScoreVector*); // +00
};
struct NativePhysicalCollisionObserver { const NativePhysicalCollisionObserverMethods* methods; };
struct NativePhysicalCollisionThreshold {
    float threshold;
    NativePhysicalCollisionObserver* observer;
};
struct NativePhysicalCollisionRegistry {
    std::uint8_t unknown00[0x14];
    ScoreNativeTable<NativePhysicalCollisionActorA*> first;  // +14
    ScoreNativeTable<NativePhysicalCollisionActorB*> second; // +24
    ScoreNativeTable<NativePhysicalCollisionActorA*> third;  // +34
    std::uint8_t unknown44[0x10];
    ScoreNativeTable<NativePhysicalCollisionThreshold> observers; // +54
};

struct NativeVehicleDamageParameter {
    float original;
    float* destination;
    std::uint8_t assigned;
    char name[0x83]; // +09; native record stride0x8c
};
struct NativeVehicleDamageOverride { float multiplier, value; };
struct NativeVehicleDamageParameterSource;
struct NativeVehicleDamageParameterSourceMethods {
    std::uintptr_t unknown00[8];
    void (__thiscall* selectUpgrade)(NativeVehicleDamageParameterSource*, std::int32_t upgradeIndex,
                                    std::int32_t ownedLevel, float damageValue); // +20, 005560c8, RET0c;00503668 pushes float0
    std::uintptr_t unknown24;
    std::uint32_t (__thiscall* apply)(NativeVehicleDamageParameterSource*,
                                    ScoreNativeTable<NativeVehicleDamageParameter>*); // +28, testsAL
};
struct NativeVehicleDamageParameterSource { const NativeVehicleDamageParameterSourceMethods* methods; };
struct NativeVehicleDamageResource {
    std::uint8_t unknown00[0x28];
    NativeVehicleDamageParameterSource* source; // +28
};
struct NativeVehicleDamageSetup {
    std::uint8_t unknown00[0x0c];
    NativeVehicleDamageResource* resource; // +0c
};
struct NativeVehicleDamagePropertiesMethods {
    std::uintptr_t unknown00[48];
    void (__thiscall* prepare)(NativeScoreVehicle*); // +c0
    void (__thiscall* commit)(NativeScoreVehicle*);  // +c4
};

// A borrowed, explicitly observed view of the same physical Vehicle address.
// It is never overlaid on the current synthetic Vehicle/BasePhysObj facades.
struct NativeVehicleDamageProperties {
    const NativeVehicleDamagePropertiesMethods* methods;
    std::uint8_t unknown04[0x154];
    NativeScoreVector lightColor; // +158
    std::uint8_t unknown164[4];
    NativeScoreVector velocity; // +168
    std::uint8_t unknown174[0x44];
    float massScale; // +1b8, 00487ac4
    std::uint8_t unknown1bc[0x64];
    float mass; // +220
    std::uint8_t unknown224[0x0c];
    NativeVehicleDamageSetup* setup; // +230
    std::uint8_t unknown234[0x2b4];
    ScoreNativeTable<NativeScoreVector> working; // +4e8
    std::uint32_t field4f8;
    std::uint8_t unknown4fc[4];
    std::uint32_t field500;
    std::uint8_t unknown504[0x24];
    float replayMultiplier; // +528
    std::uint8_t unknown52c[4];
    float defaultReplayMultiplier; // +530
    std::uint8_t unknown534[0xe0];
    ScoreNativeTable<NativeVehicleDamageParameter> parameters; // +614
    ScoreNativeTable<NativeScoreVector> sourceValues; // +624
    ScoreNativeTable<NativeScoreString> overrideNames; // +634
    ScoreNativeTable<NativeVehicleDamageOverride> overrideValues; // +644
    NativeVehicleDamageResource* additionalResource; // +654
    std::uint8_t unknown658[4];
    NativeVehicleDamageParameterSource* parameterSource; // +65c
};

struct NativeVehicleDamageDebugSink;
struct NativeVehicleDamageDebugSinkMethods {
    std::uintptr_t unknown00[3];
    void (__thiscall* text)(NativeVehicleDamageDebugSink*, const char*); // +0c, 0067c0f0
};
struct NativeVehicleDamageDebugSink { const NativeVehicleDamageDebugSinkMethods* methods; };

namespace lrc::car {
struct VehicleScoreDamageState {
    NativePhysicalCollisionRegistry*& collisionRegistry; // 0093015c
    float& collisionCoefficient; // 0092a7a8, multiplies other-velocity projection
    float& impulseCoefficient; // 0092a7ac
    std::uint8_t& debug; // 009319fc
    std::uint32_t& random; // real shared Engine RNG word0092d8f4
    NativeVehicleDamageDebugSink*& debugSink; // 00979960, nullable as in0067c0f0
    char (&debugBuffer)[4096]; // 00978860, terminator0097985f
};

// Required concrete composition of the actual material, replay and mutable
// runtime owners. It does not manufacture alternate material/physics state.
class VehicleScoreDamageServices {
public:
    VehicleScoreDamageServices(VehicleScoreDamageState state, physics::PhysicalMaterials&,
                               game::ScoreReplayServices&) noexcept;
    ~VehicleScoreDamageServices();
    VehicleScoreDamageServices(const VehicleScoreDamageServices&) = delete;
    VehicleScoreDamageServices& operator=(const VehicleScoreDamageServices&) = delete;
    void Activate();
    void Deactivate() noexcept;
    static VehicleScoreDamageServices& Required();
    void DispatchWorldContact(NativeScoreVehicle*, NativeScoreVehicle*, const NativeScoreVector*); // 00405e94
    void ApplyNodeImpact(NativeVehicleImpactEffects*, float, std::int32_t,
                         const NativeScoreVector*, const NativeScoreVector*,
                         std::int32_t firstMaterial, std::int32_t secondMaterial); // 00465070
    void EmitTrash(NativeTrashParameters*, NativeTrashSource*, float,
                   const NativeScoreVector* point, const NativeScoreVector* normal,
                   const NativeScoreVector* velocity, const NativeScoreVector* lightColor); // 00463bb4
    void LogText(const char*); // 0067c9cc/0067c0f0
    VehicleScoreDamageState state;
    physics::PhysicalMaterials& materials;
    game::ScoreReplayServices& replay;
};

std::uint32_t ApplyVehicleDamageProperties(NativeScoreVehicle*); // 0049cad8
std::uint32_t ReweightVehicle(NativeScoreVehicle*, float); // 00487ac4, RET4
}

struct NativeVehicleDamageGroup {
    VehicleScoreDamage* owner; // +00, observed004c8688
    union {
        NativeVehicleEffectStorage first; // +04, retained producer storage view
        NativeScoreString name;
    };
    union {
        NativeVehicleEffectStorage second; // +14, entries+1c/allocator+20
        ScoreNativeTable<std::int32_t> nodes;
    };
};
struct VehicleScoreDamage;
struct VehicleScoreDamageMethods {
    void (__thiscall* destroy)(VehicleScoreDamage*, std::uint32_t); // +00, 004c72e8
    std::uint32_t (__thiscall* setDeformEnabled)(VehicleScoreDamage*, std::uint32_t); // +04, 004c745c returns EAX=value
};

// Native owner pointed to by physical Vehicle+798. Its embedded profile has
// semantic Engine DataBlock storage; callers access it through the LRC adapter.
struct VehicleScoreDamage {
    const VehicleScoreDamageMethods* methods;
    std::int32_t contactCapacity, contactCount; // +04/+08
    NativeVehicleDamageNodes* contacts; // +0c, arrays indexed by contact node
    NativeScoreAllocator* contactAllocator; // +10
    std::int32_t nodeDamageCapacity; // +14
    std::int32_t nodeDamageCount; // +18
    float* nodeDamage; // +1c
    NativeScoreAllocator* nodeDamageAllocator; // +20
    float totalDamage; // +24
    alignas(4) std::uint8_t profileStorage[0x30]; // +28
    union {
        std::uint32_t deformEnabled; // +58, base native truth test
        NativeGarageVisualResource* visualResource; // derived ctor0055f78c
    };
    NativeVehicleDamageMesh* mesh; // +5c
    NativeScoreModifierOwner* owner; // +60
    std::uint8_t resetOnDestroyed; // +64
    std::uint8_t field65, field66, unknown67;
    std::uint32_t updateField68; // +68, reset after node update
    std::uint8_t unknown6c[4];
    float minimumImpulse; // +70
    std::int32_t field74;
    float impulseScale; // +78
    float field7c;
    float energyScale; // +80
    float maximumOpponentMass; // +84
    std::uint8_t readOnlyDamage; // +88, skips stored and rendered damage updates
    std::uint8_t unknown89[3];
    ScoreNativeTable<NativeVehicleDamageGroup*> groups; // +8c

    float process(NativeScoreVehicle* other, std::int32_t contactNode, float opponentMass,
                  float projectedVelocitySquared, std::int32_t firstMaterial,
                  std::int32_t secondMaterial, const NativeScoreVector* orientedOtherProjection,
                  const NativeScoreVector* contactImpulse, std::uint32_t staticWorldWord,
                  std::uint8_t* destroyed, const NativeScoreVector* point,
                  const NativeScoreVector* normal); // 004c76f4, thiscallRET30/ST0
    void processEnergy(NativeScoreVehicle* other, float damage, std::uint8_t* destroyed); // 004c7f20, RET0c
};

struct NativeVehicleCollisionPart {
    std::int32_t material;
    std::uint32_t unknown04;
    std::int32_t contactNode;
};

// ECX=first vehicle, EDX=first collision part; nine stack arguments, RET24.
void __fastcall ProcessVehicleScoreCollision(NativeScoreVehicle* first,
    const NativeVehicleCollisionPart* firstPart, const NativeScoreVector* firstImpulse,
    NativeScoreVehicle* second, const NativeVehicleCollisionPart* secondPart,
    const NativeScoreVector* secondImpulse, const NativeScoreVector* projectionAxis,
    NativeScoreVector* firstOutput, NativeScoreVector* secondOutput,
    const NativeScoreVector* point, const NativeScoreVector* normal); // 00482cd4

static_assert(sizeof(NativeVehicleDamageNode) == 8);
static_assert(sizeof(NativeVehicleDamageNodes) == 8);
static_assert(sizeof(NativeVehicleCollisionPart) == 12);
static_assert(offsetof(NativeVehicleDamageMeshMethods, setNodeDamage) == 0x24);
static_assert(offsetof(NativeVehicleDamageMeshMethods, beginUpdate) == 0x4c);
static_assert(offsetof(NativeVehicleDamageMeshMethods, findPart) == 0x50);
static_assert(offsetof(NativeVehicleDamageMeshMethods, nodeScale) == 0x60);
static_assert(offsetof(NativeTrashParticleMethods, setInteger) == 0x44);
static_assert(offsetof(NativeTrashParticleMethods, setReal) == 0x48);
static_assert(offsetof(NativeTrashParticleMethods, setVector) == 0x50);
static_assert(offsetof(NativeTrashParticleMethods, setQuaternion) == 0x54);
static_assert(offsetof(NativeTrashParticleMethods, setColor) == 0x60);
static_assert(offsetof(NativeTrashSourceMethods, create) == 0x50);
static_assert(offsetof(NativeTrashSourceMethods, release) == 0x08);
static_assert(offsetof(NativeTrashSourceMethods, commit) == 0x54);
static_assert(sizeof(NativeTrashParameters) == 0x68);
static_assert(offsetof(NativeTrashParameters, remainder) == 0x64);
static_assert(offsetof(NativeVehicleImpactEffects, data) == 0x58);
static_assert(offsetof(NativeVehicleImpactEffects, source) == 0x5c);
static_assert(sizeof(NativeVehicleImpactEffect) == 0x70);
static_assert(offsetof(NativeVehicleImpactEffects, elapsed) == 0x88);
static_assert(offsetof(NativeVehicleImpactEffects, turboRemainder) == 0x90);
static_assert(offsetof(NativeVehicleImpactEffects, smokeRemainder) == 0xfc);
static_assert(offsetof(NativeVehicleImpactEffect, intensity) == 0x38);
static_assert(sizeof(NativeVehicleEffectStorage) == 0x10);
static_assert(sizeof(NativeVehicleImpactEffectsMethods) == 0x10);
static_assert(offsetof(NativeVehicleImpactEffects, effects) == 0x10);
static_assert(offsetof(NativeVehicleImpactEffects, shadows) == 0x38);
static_assert(offsetof(NativeVehicleImpactEffects, exhaustTransforms) == 0x48);
static_assert(offsetof(NativeVehicleImpactEffects, wheelFlameCounters) == 0x98);
static_assert(offsetof(NativeVehicleImpactEffects, exhaustMinimumColor) == 0xc4);
static_assert(offsetof(NativeVehicleImpactEffects, smokeMinimumColor) == 0x108);
static_assert(offsetof(NativeVehicleImpactEffects, neonColor) == 0x130);
static_assert(sizeof(NativeVehicleImpactEffects) == 0x144);
static_assert(sizeof(NativeVehicleDamageGroup) == 0x24);
static_assert(sizeof(VehicleScoreDamageMethods) == 8);
static_assert(offsetof(NativePhysicalCollisionRegistry, first) == 0x14);
static_assert(offsetof(NativePhysicalCollisionRegistry, second) == 0x24);
static_assert(offsetof(NativePhysicalCollisionRegistry, third) == 0x34);
static_assert(offsetof(NativePhysicalCollisionRegistry, observers) == 0x54);
static_assert(sizeof(NativeVehicleDamageParameter) == 0x8c);
static_assert(offsetof(NativeVehicleDamageParameterSourceMethods, selectUpgrade) == 0x20);
static_assert(offsetof(NativeVehicleDamageParameterSourceMethods, apply) == 0x28);
static_assert(offsetof(NativeVehicleDamagePropertiesMethods, prepare) == 0xc0);
static_assert(offsetof(NativeVehicleDamagePropertiesMethods, commit) == 0xc4);
static_assert(offsetof(NativeVehicleDamageProperties, lightColor) == 0x158);
static_assert(offsetof(NativeVehicleDamageProperties, massScale) == 0x1b8);
static_assert(offsetof(NativeVehicleDamageProperties, mass) == 0x220);
static_assert(offsetof(NativeVehicleDamageProperties, setup) == 0x230);
static_assert(offsetof(NativeVehicleDamageProperties, working) == 0x4e8);
static_assert(offsetof(NativeVehicleDamageProperties, replayMultiplier) == 0x528);
static_assert(offsetof(NativeVehicleDamageProperties, parameters) == 0x614);
static_assert(offsetof(NativeVehicleDamageProperties, sourceValues) == 0x624);
static_assert(offsetof(NativeVehicleDamageProperties, overrideNames) == 0x634);
static_assert(offsetof(NativeVehicleDamageProperties, overrideValues) == 0x644);
static_assert(offsetof(NativeVehicleDamageProperties, additionalResource) == 0x654);
static_assert(offsetof(NativeVehicleDamageProperties, parameterSource) == 0x65c);
static_assert(offsetof(VehicleScoreDamage, contacts) == 0x0c);
static_assert(offsetof(VehicleScoreDamage, nodeDamage) == 0x1c);
static_assert(offsetof(VehicleScoreDamage, mesh) == 0x5c);
static_assert(offsetof(VehicleScoreDamage, owner) == 0x60);
static_assert(offsetof(VehicleScoreDamage, minimumImpulse) == 0x70);
static_assert(offsetof(VehicleScoreDamage, impulseScale) == 0x78);
static_assert(offsetof(VehicleScoreDamage, energyScale) == 0x80);
static_assert(offsetof(VehicleScoreDamage, maximumOpponentMass) == 0x84);
static_assert(offsetof(VehicleScoreDamage, readOnlyDamage) == 0x88);
static_assert(offsetof(VehicleScoreDamage, profileStorage) == 0x28);
static_assert(offsetof(VehicleScoreDamage, groups) == 0x8c);
static_assert(sizeof(VehicleScoreDamage) == 0x9c);
