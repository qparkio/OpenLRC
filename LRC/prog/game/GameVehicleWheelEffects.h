#pragma once

#include "GameVehiclePhysicalStorage.h"

namespace lrc::game {

struct NativeWheelEffectVertex {
    NativeScoreVector position;
    std::uint32_t words0c[3]; //observed record stride0x18; semantics not inferred
};
struct NativeWheelEffectStorage {
    std::uint8_t flag00, flag01, flag02, unknown03;
    NativeScoreVector minimum, maximum; //+04/+10
    std::uint32_t fields1c[4];
    ScoreNativeTable<NativeWheelEffectVertex> vertices; //+2c
    ScoreNativeTable<std::int32_t> indices; //+3c
    std::uint32_t field4c;
};
struct NativeWheelEffect;
struct NativeWheelEffectMethods {
    void (__thiscall* emit)(NativeWheelEffect*, const NativeScoreVector*,
        const NativeScoreVector*, const NativeScoreVector*, std::uint32_t,
        const NativeScoreVector*, float, std::int32_t); //+00,RET1c
    void (__thiscall* flush)(NativeWheelEffect*); //+04,plainRET
    void (__thiscall* destroy)(NativeWheelEffect*, std::uint32_t); //+08,RET04
};
struct NativeWheelEffect {
    const NativeWheelEffectMethods* methods;
    NativeWheelEffectStorage* storage;
    NativeScoreVector firstPosition, lastPosition, normal; //+08/+14/+20
    std::uint32_t field2c;
    float distance;
    float elapsed; //+34,004cc8b8 rounds accumulated time here before comparison
    NativeScoreVector color; //+38,constructor writes float255 to each word
};

// These references correspond to separate actual globals. The registry,
// storage pools and settings are supplied by their single startup owner.
struct NativeWheelEffectState {
    float& field00931a20;
    float& field00931a24;
    std::int32_t& vertexCount; //00931a28
    std::int32_t& field00931a2c;
    ScoreNativeTable<NativeWheelEffectStorage*>& freeStorage; //00931a30
    float& pressureMinimum; //00931a40
    float& pressureMaximum; //00931a44
    ScoreNativeTable<NativeWheelEffectStorage*>& allStorage; //00931a48
    ScoreNativeTable<NativeWheelEffect*>& effects; //00931a58
    std::int32_t& vertexLimit; //0092a7b8,initial8000
    float& verticalOffset; //0092a7bc,initial bits3d75c28f
    float& halfWidth; //0092a7c0,initial bits3eb33333
    float& textureScale; //0092a7c4,initial bits3b03126f
    std::int32_t& storageLimit; //0092a7c8,initial100
    float& finalizeTime; //0092a7cc
    std::uint8_t& colorInitialized; //009b8b8c,bit1
    std::int32_t& colorMinimum; //009b8b90,first-use50
    std::int32_t& colorMaximum; //009b8b94,first-use255
};

class GameVehicleWheelEffects {
public:
    explicit GameVehicleWheelEffects(NativeWheelEffectState) noexcept;
    ~GameVehicleWheelEffects();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleWheelEffects& Required();
    NativeWheelEffectState state;
};

NativeWheelEffect* CreatePhysicalWheelEffect(); //004cc364
void __fastcall ReleasePhysicalWheelEffect(NativeWheelEffect*); //004cc470
void __fastcall InitializePhysicalWheel(NativeScoreWheel*, void*,
    NativeScoreVehicle*); //004ad224,ECX=wheel,RET04 vehicle argument
void DestroyPhysicalWheelEffectStorage(NativeWheelEffectStorage*, std::uint32_t); //004cc2d0
void ResetPhysicalWheelEffects(); //004cc6fc,flush effects and return occupied storage
void UpdatePhysicalWheelEffects(float deltaTime); //004cc8b8

}

static_assert(sizeof(lrc::game::NativeWheelEffectVertex) == 0x18);
static_assert(sizeof(lrc::game::NativeWheelEffectStorage) == 0x50);
static_assert(offsetof(lrc::game::NativeWheelEffectStorage, vertices) == 0x2c);
static_assert(offsetof(lrc::game::NativeWheelEffectStorage, indices) == 0x3c);
static_assert(sizeof(lrc::game::NativeWheelEffectMethods) == 0x0c);
static_assert(sizeof(lrc::game::NativeWheelEffect) == 0x44);
static_assert(offsetof(lrc::game::NativeWheelEffect, elapsed) == 0x34);
static_assert(offsetof(lrc::game::NativeWheelEffect, color) == 0x38);
