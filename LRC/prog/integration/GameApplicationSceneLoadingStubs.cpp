#include "GameApplicationSceneLoadingCalls.h"
#include "GameState.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehicleFactoryEffects.h"
#include "game/GameVehicleEffectServices.h"
#include "game/GamePlayerCar.h"
#include <cstddef>
#include <cstdint>
#include <cstring>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
//The original game-owned explosion factory is an opaque interface. In the
//donor it has no producer and remains null; retain its real optional branch.
//Its+50 result is a second effect interface, not an invented PBlock overlay.
struct PhysicalExplosionObject;
struct PhysicalExplosionMethods {
    std::uintptr_t unused00[2];
    void (__thiscall* release)(PhysicalExplosionObject*); //+08
    std::uintptr_t unused0c[17];
    PhysicalExplosionObject* (__thiscall* create)(PhysicalExplosionObject*,std::uint32_t); //+50,RET4
    std::uintptr_t unused54;
    void (__thiscall* command)(PhysicalExplosionObject*,std::uint32_t,void*); //+58,RET8
};
struct PhysicalExplosionObject {const PhysicalExplosionMethods* methods;};
static_assert(offsetof(PhysicalExplosionMethods,create)==0x50);
static_assert(offsetof(PhysicalExplosionMethods,command)==0x58);

struct PhysicalExplosionCallback {const std::uintptr_t* methods;};
extern const std::uintptr_t physicalExplosionBaseMethods[4];
void __fastcall physicalExplosionCallbackDestroy(PhysicalExplosionCallback* self,void*,std::uint32_t flags) { //00739e80
    self->methods=physicalExplosionBaseMethods;
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(self);
}
std::uint32_t __fastcall physicalExplosionCallbackZero(PhysicalExplosionCallback*,void*) {return 0;} //007ef7e8
void __fastcall physicalExplosionCallbackUnused(PhysicalExplosionCallback*,void*) {} //00453994
NativeVehicleEffectClassId* __fastcall physicalExplosionBaseClass(PhysicalExplosionCallback*,void*,NativeVehicleEffectClassId* out) { //004611f0
    out->first=0;out->second=1;return out;
}
NativeVehicleEffectClassId* __fastcall physicalExplosionCallbackClass(PhysicalExplosionCallback*,void*,NativeVehicleEffectClassId* out) { //00466e28
    //Original CRT004654c9/4654d3 supplies this immutable class ID.
    out->first=0x1c66a25cu;out->second=0xaea64484u;return out;
}
const std::uintptr_t physicalExplosionBaseMethods[4]={
    reinterpret_cast<std::uintptr_t>(&physicalExplosionCallbackDestroy),
    reinterpret_cast<std::uintptr_t>(&_purecall),reinterpret_cast<std::uintptr_t>(&_purecall),
    reinterpret_cast<std::uintptr_t>(&physicalExplosionBaseClass)};
const std::uintptr_t physicalExplosionCallbackMethods[4]={
    reinterpret_cast<std::uintptr_t>(&physicalExplosionCallbackDestroy),
    reinterpret_cast<std::uintptr_t>(&physicalExplosionCallbackZero),
    reinterpret_cast<std::uintptr_t>(&physicalExplosionCallbackUnused),
    reinterpret_cast<std::uintptr_t>(&physicalExplosionCallbackClass)};

//Actual continuous00930f94..00930fcb storage consumed by original00462614.
struct PhysicalShockwaveState {
    NativeVehicleEffectEntity* entity;
    std::int32_t amount;
    float radius,velocity[2],color[4],colorDelta[4],downOffset;
};
static_assert(sizeof(PhysicalShockwaveState)==0x38);
static_assert(offsetof(PhysicalShockwaveState,color)==0x14);
static PhysicalShockwaveState* const physicalEffectsShockwaveStorage=
    &raceVinyls.get<PhysicalShockwaveState, 0x384>();
#include "GamePhysicalSceneEffectConstants.inc"

const char* __fastcall physicalEffectsBlockString(const foundation::DataBlock* block,void*,const char* key,const char* fallback) {
    return block->GetStr(key,fallback);
}
std::int32_t __fastcall physicalEffectsBlockInteger(const foundation::DataBlock* block,void*,const char* key,std::int32_t fallback) {
    return block->GetInt(key,fallback);
}
float __fastcall physicalEffectsBlockReal(const foundation::DataBlock* block,void*,const char* key,float fallback) {
    return block->GetReal(key,fallback);
}
foundation::DataBlock* __fastcall physicalEffectsChild(foundation::DataBlock* block,void*,const char* key) {
    return &block->GetOrAddBlock(key);
}
void __fastcall physicalEffectsVariation(float* destination,void*,const foundation::DataBlock* block,float value,float variation) {
    ConfigureGameEffectValueVariation(destination,*block,value,variation);
}
std::uint32_t* __fastcall physicalEffectsBlockColor(const foundation::DataBlock* block,void*,std::uint32_t* result,const char* key,std::uint32_t fallback) {
    foundation::Color32 color;
    std::memcpy(&color,&fallback,4);
    color=block->GetColor(key,color);
    std::memcpy(result,&color,4);return result;
}
NativeVehicleEffectEntity* __fastcall physicalEffectsCreate(const char* name,const char* resource,const char* texture,std::uint8_t add) {
    return GameVehicleEffectServices::Required().Create(name,resource,texture,add);
}
__declspec(naked) void __fastcall ConfigurePhysicalShockwave0046572c(foundation::DataBlock*) {
    __asm {
#include "GamePhysicalSceneEffect0046572c.inc"
    }
}
}

//This remaining resource endpoint is outside the physical-effects lifecycle.
NativeScoreVehicle* __fastcall SceneVehicleResource005489ec(const char*) {return nullptr;}

void __fastcall ConfigurePhysicalEffects00465910(foundation::IniReader& reader) {
    reader.SelectSection("car_explosion"); //00465939..40,selection retained even with a null factory
    auto*& factory=raceVinyls.get<PhysicalExplosionObject*, 0x3d0>();
    auto*& instance=raceFactories.get<PhysicalExplosionObject*, 0x4>();
    if(factory) {
        instance=factory->methods->create(factory,0);
        if(!instance) {
            factory->methods->release(factory);
            factory=nullptr;
        } else {
            auto& callback=raceFactories.get<PhysicalExplosionCallback, 0x88>();
            callback.methods=physicalExplosionCallbackMethods; //relocated original004653cc CRT table
            instance->methods->command(instance,0x63727472u,&callback);
        }
    }
    //Exact seven stores00465978..96. Counter00931050 is shared with runtime.
    auto& counters=raceFactories.get<std::uint32_t[7], 0x6c>();
    for(auto& counter:counters)counter=0;
    ConfigurePhysicalNitroNode00466bf4(reader);
    foundation::DataBlock effects;
    LoadGameDataBlockFile(effects,"resources/game/fx.blk"); //00682000,return ignored by donor
    ConfigurePhysicalShockwave0046572c(&effects.GetOrAddBlock("ShockwaveDust"));
}

void ReleasePhysicalEffects0046530c() {
    auto& shockwave=*physicalEffectsShockwaveStorage;
    if(shockwave.entity) {
        shockwave.entity->methods->release(shockwave.entity);
        shockwave.entity=nullptr;
    }
    ReleasePhysicalNitroNode00465348();
    auto*& factory=raceVinyls.get<PhysicalExplosionObject*, 0x3d0>();
    if(factory) {
        factory->methods->release(factory);
        factory=nullptr;
        raceFactories.get<PhysicalExplosionObject*, 0x4>()=nullptr;
    }
}
}
