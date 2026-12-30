#pragma once

#include "GameVehicleAttachedEffects.h"
#include "integration/GameFoundationBridge.h"

struct NativeVehicleEffectClassId { std::uint32_t first, second; };
namespace lrc::game { struct NativeVehicleEffectPropertyBlockData; struct NativeGamePortalVisibilityTag; }
struct NativeVehicleEffectEntity;
struct NativeVehicleEffectManager;
struct NativeVehicleEffectEntityMethods {
    std::uintptr_t unknown00[2];
    void (__thiscall* release)(NativeVehicleEffectEntity*); //+08
    NativeVehicleEffectClassId* (__thiscall* classId)(NativeVehicleEffectEntity*,
        NativeVehicleEffectClassId*); //+0c,00739864
    std::uint8_t (__thiscall* isClass)(NativeVehicleEffectEntity*, std::uint32_t,
        std::uint32_t); //+10
    NativeScoreString* (__thiscall* typeName)(NativeVehicleEffectEntity*, NativeScoreString*);
    std::uintptr_t unknown18;
    std::uint8_t (__thiscall* load)(NativeVehicleEffectEntity*, NativeScoreFile*); //+1c
    std::uintptr_t unknown20[2];
    NativeVehicleEffectManager* (__thiscall* manager)(NativeVehicleEffectEntity*); //+28
    void (__thiscall* setManager)(NativeVehicleEffectEntity*, NativeVehicleEffectManager*); //+2c
    void (__thiscall* advance)(NativeVehicleEffectEntity*, float);
    void (__thiscall* prepare)(NativeVehicleEffectEntity*);
    void (__thiscall* renderOpaque)(NativeVehicleEffectEntity*);
    void (__thiscall* renderTransparent)(NativeVehicleEffectEntity*);
    NativeScoreString* (__thiscall* copyTexture)(NativeVehicleEffectEntity*, NativeScoreString*);
    void (__thiscall* setTexture)(NativeVehicleEffectEntity*, const NativeScoreString*); //+44
    std::uint8_t (__thiscall* bounds)(NativeVehicleEffectEntity*, NativeScoreVector*, float*);
    std::uint32_t (__thiscall* initialize)(NativeVehicleEffectEntity*); //+4c
    lrc::game::NativeVehicleEffectPropertyBlockData* (__thiscall* parameterBlock)(
        NativeVehicleEffectEntity*, std::uint32_t channel); //+50 RET4; channel0 is emitter
    void (__thiscall* parametersChanged)(NativeVehicleEffectEntity*,
        lrc::game::NativeVehicleEffectPropertyBlockData*); //+54 RET4
    void (__thiscall* command)(NativeVehicleEffectEntity*,std::uint32_t,void*); //+58 RET8
    std::uint8_t (__thiscall* applyTransform)(NativeVehicleEffectEntity*, const NativeScoreTransform*);
    std::uint8_t (__thiscall* applyTranslation)(NativeVehicleEffectEntity*, float, float, float);
};
struct NativeVehicleEffectEntity { const NativeVehicleEffectEntityMethods* methods; };
struct NativeVehicleEffectPrototype;
struct NativeVehicleEffectPrototypeMethods {
    std::uintptr_t unknown00;
    NativeScoreString* (__thiscall* name)(NativeVehicleEffectPrototype*, NativeScoreString*); //+04
    std::uintptr_t unknown08;
    std::uint8_t (__thiscall* isClass)(NativeVehicleEffectPrototype*, std::uint32_t,
        std::uint32_t); //+0c
    NativeVehicleEffectEntity* (__thiscall* create)(NativeVehicleEffectPrototype*); //+10
};
struct NativeVehicleEffectPrototype { const NativeVehicleEffectPrototypeMethods* methods; };
struct NativeVehicleEffectPrototypeGroup { ScoreNativeTable<NativeVehicleEffectPrototype*> entries; };
struct NativeVehicleEffectWorldRecord {
    lrc::game::NativeGamePortalVisibilityTag* tag;
    NativeVehicleEffectEntity* entity;
    char name[0x100]; //006c4fe4 writes only "Unknown" including NUL
    std::uint8_t enabled, applyWorldTransform, placed, ownsEntity;
    NativeScoreTransform transform;
};
struct NativeVehicleEffectManagerMethods {
    std::uintptr_t unknown00[9];
    void (__thiscall* add)(NativeVehicleEffectManager*, NativeVehicleEffectEntity*); //+24,006c4fe4
};
struct NativeVehicleEffectManager {
    const NativeVehicleEffectManagerMethods* methods;
    float timeScale; //006c8e20 allocation0x08, default1
};

namespace lrc::game {

struct NativeVehicleEffectState {
    ScoreNativeTable<NativeVehicleEffectPrototypeGroup*>& prototypes; //009a1a00
    ScoreNativeTable<NativeVehicleEffectWorldRecord>& world; //009a1880
    NativeVehicleEffectManager*& manager; //009a1890
    const NativeVehicleEffectManagerMethods& managerMethods; //actual009fdc80 world dispatch
};

class GameVehicleEffectServices {
public:
    GameVehicleEffectServices(NativeVehicleEffectState, GameFoundationBridge&) noexcept;
    ~GameVehicleEffectServices();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleEffectServices& Required();
    NativeVehicleEffectPrototype* FindPrototype(const char*); //006d0c48
    NativeVehicleEffectEntity* Create(const char* prototype, const char* resourcePath,
        const char* texture, std::uint8_t addToWorld); //006e5fe0
    bool LoadEntityResource(NativeVehicleEffectEntity*, const NativeScoreString&); //00739864
    NativeVehicleEffectManager* Manager(); //006c8e20
    void AddToWorld(NativeVehicleEffectManager*, NativeVehicleEffectEntity*); //006c4fe4
    NativeVehicleEffectState state;
private:
    GameFoundationBridge& foundation_;
};

}

static_assert(sizeof(NativeVehicleEffectClassId) == 8);
static_assert(offsetof(NativeVehicleEffectEntityMethods, classId) == 0x0c);
static_assert(offsetof(NativeVehicleEffectEntityMethods, load) == 0x1c);
static_assert(offsetof(NativeVehicleEffectEntityMethods, manager) == 0x28);
static_assert(offsetof(NativeVehicleEffectEntityMethods, setTexture) == 0x44);
static_assert(offsetof(NativeVehicleEffectEntityMethods, initialize) == 0x4c);
static_assert(offsetof(NativeVehicleEffectEntityMethods, parameterBlock) == 0x50);
static_assert(offsetof(NativeVehicleEffectEntityMethods, command) == 0x58);
static_assert(offsetof(NativeVehicleEffectEntityMethods, advance) == 0x30);
static_assert(offsetof(NativeVehicleEffectEntityMethods, bounds) == 0x48);
static_assert(sizeof(NativeVehicleEffectEntityMethods) == 0x64);
static_assert(offsetof(NativeVehicleEffectPrototypeMethods, create) == 0x10);
static_assert(sizeof(NativeVehicleEffectWorldRecord) == 0x13c);
static_assert(offsetof(NativeVehicleEffectWorldRecord, transform) == 0x10c);
static_assert(sizeof(NativeVehicleEffectManager) == 8);
static_assert(offsetof(NativeVehicleEffectManagerMethods, add) == 0x24);

static_assert(offsetof(NativeVehicleEffectEntityMethods, copyTexture) == 0x40);
static_assert(offsetof(NativeVehicleEffectEntityMethods, applyTranslation) == 0x60);
