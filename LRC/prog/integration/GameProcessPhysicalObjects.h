#pragma once

#include "game/ScoreGameplayNative.h"
#include "recovery/foundation_ini.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessPhysics;
struct NativePlacementObjectClass;
struct NativePlacementObjectFactory;

//The generic object-class ABI consumed by the original scene placement loader.
//The fourth Instantiate argument is passed natively but unused by004ad4ac.
struct NativePlacementObjectClassMethods {
    void (__thiscall* destroy)(NativePlacementObjectClass*); //+00,004ad4a0,RET0
    std::uint32_t (__thiscall* query04)(NativePlacementObjectClass*,void*,void*,void*); //00492ed0,RET0c
    void* (__thiscall* instantiate)(NativePlacementObjectClass*,
        const NativeScoreTransform*,const foundation::IniSection*,const char*,std::uint32_t); //004ad4ac,RET10
    std::uint32_t (__thiscall* query0c)(NativePlacementObjectClass*,void*,void*,void*); //0069a658,RET0c
    const char* (__thiscall* name)(NativePlacementObjectClass*); //004ad884,RET0
};
struct NativePlacementObjectClass { const NativePlacementObjectClassMethods* methods; };
struct NativePlacementObjectFactoryMethods {
    void (__thiscall* release)(NativePlacementObjectFactory*); //+00,00453994,RET0
    NativePlacementObjectClass* (__thiscall* query)(NativePlacementObjectFactory*,
        const char* type,const char* name,const foundation::IniSection*); //004ad898,RET0c
    std::uint32_t (__thiscall* applyNamed)(NativePlacementObjectFactory*,
        const char* name,std::uintptr_t nativeArgument); //004ade60,RET8; argument meaning unclassified
    void (__thiscall* queueRegistered)(NativePlacementObjectFactory*,std::uint32_t); //004adef8,RET4
};
struct NativePlacementObjectFactory { const NativePlacementObjectFactoryMethods* methods; };

//Native phys_shared definition; three captured-allocator strings and no model.
struct NativeSharedPhysicalObjectClass : NativePlacementObjectClass {
    NativeScoreString className; //+04
    NativeScoreString configuration; //+14,cfg
    NativeScoreString visualResource; //+24,div
    std::int32_t subtype; //+34,bpo0/grenade1
    std::uint8_t active; //+38
    std::uint8_t traceClip; //+39
    std::uint8_t padding3a[2]; //unwritten by the original constructor/query
    float minimumImpulse; //+3c,min_imp
    float firstMinimumImpulse; //+40,first_min_imp defaults to rounded+3c
    float touchActivationRadius; //+44
};
struct NativePlacementObjectRegistryState {
    ScoreNativeTable<NativePlacementObjectClass*>& classes; //009a1500
    ScoreNativeTable<NativePlacementObjectFactory*>& factories; //009a1510
};

//Sole process composition of the original generic placement registry and the
//physical definition factory00931860. Other original factories (spectator,
//etc.) borrow Registry() through RegisterFactory; they do not own another Tab.
//No vehicle is constructed and Instantiate has an explicit missing-owner
//boundary until real Car/model/scene resource consumers are composed.
class GameProcessPhysicalObjects final {
public:
    GameProcessPhysicalObjects(GameProcessFoundation&,GameProcessPhysics&);
    ~GameProcessPhysicalObjects();
    GameProcessPhysicalObjects(const GameProcessPhysicalObjects&) = delete;
    GameProcessPhysicalObjects& operator=(const GameProcessPhysicalObjects&) = delete;
    void Activate();
    void Shutdown(); //after native object instances; before physics/heap storage
    static GameProcessPhysicalObjects& Required();
    NativePlacementObjectRegistryState Registry() noexcept;
    NativePlacementObjectFactory& Factory() noexcept; //one00931860 identity
    void RegisterFactory(NativePlacementObjectFactory*); //00699ba0,dedup/insert0/grow16
    void RegisterSpectatorFactory();
    bool LoadObjectPlacements(foundation::ByteInput&);
    void PlaceObject(const foundation::IniSection&, const NativeScoreTransform&, const char*, std::int32_t);
    void RegisterPhysicalFactory(); //004adf34
    bool AddClass(const foundation::IniSection&); //00699ca8,first matching factory
    void AddClasses(foundation::IniReader&); //00699c58,whole document
    NativePlacementObjectClass* FindClass(const char*) noexcept;
    NativeSharedPhysicalObjectClass* Query(const char* type,const char* name,
        const foundation::IniSection&); //004ad898; caller owns result until AddClass
    void ClearClasses(); //00699bf8
private:
    struct State;
    std::unique_ptr<State> state_;
};

const NativePlacementObjectClassMethods& SharedPhysicalObjectClassMethods() noexcept; //009caaa0
const NativePlacementObjectFactoryMethods& PhysicalObjectFactoryMethods() noexcept; //009caab4
}

static_assert(sizeof(lrc::game::NativePlacementObjectFactory)==4);
static_assert(sizeof(lrc::game::NativePlacementObjectFactoryMethods)==0x10);
static_assert(sizeof(lrc::game::NativePlacementObjectClassMethods)==0x14);
static_assert(sizeof(lrc::game::NativeSharedPhysicalObjectClass)==0x48);
static_assert(offsetof(lrc::game::NativeSharedPhysicalObjectClass,configuration)==0x14);
static_assert(offsetof(lrc::game::NativeSharedPhysicalObjectClass,subtype)==0x34);
static_assert(offsetof(lrc::game::NativeSharedPhysicalObjectClass,minimumImpulse)==0x3c);
