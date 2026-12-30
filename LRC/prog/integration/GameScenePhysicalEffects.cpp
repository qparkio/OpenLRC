#include "GameApplicationSceneLoadingCalls.h"
#include "GameState.h"
#include "GameRaceShockwave.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehicleFactoryEffects.h"
#include "game/GameVehicleEffectServices.h"
#include "game/GamePlayerCar.h"
#include <cstddef>
#include <cstdint>
#include <array>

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

void configureShockwave(foundation::DataBlock& block, PhysicalShockwaveState& settings) {
    const auto* name = block.GetStr("classname", "JeepDustEntity");
    const auto* resource = block.GetStr("file", "resources/ps/ShockwaveDust.ps");
    auto* effect = GameVehicleEffectServices::Required().Create(name, resource, "ShockwaveDustFX", 1);
    if (settings.entity) settings.entity->methods->release(settings.entity);
    settings.entity = effect;
    settings.amount = block.GetInt("amount", 10);
    settings.radius = block.GetReal("ringRad", 4);
    ConfigureGameEffectValueVariation(settings.velocity, block.GetOrAddBlock("ringVel"), 0, 0);
    const auto rgba = [](foundation::Color32 c) { return std::array<unsigned, 4>{c.r, c.g, c.b, c.a}; };
    const auto start = rgba(block.GetColor("color1", {255, 0, 0, 255}));
    const auto end = rgba(block.GetColor("color2", {0, 0, 255, 255}));
    for (int i = 0; i < 4; ++i) {
        settings.color[i] = float(start[i] / 255.0);
        settings.colorDelta[i] = float(end[i] / 255.0 - settings.color[i]);
    }
    settings.downOffset = block.GetReal("downOfs", 0);
}
}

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
    configureShockwave(effects.GetOrAddBlock("ShockwaveDust"), raceVinyls.get<PhysicalShockwaveState, 0x384>());
}

void ReleasePhysicalEffects0046530c() {
    auto& shockwave = raceVinyls.get<PhysicalShockwaveState, 0x384>();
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
