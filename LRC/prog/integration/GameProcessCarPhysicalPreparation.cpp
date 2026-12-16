#include "GameProcessCarPhysicalPreparation.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleDamageMaterials.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehiclePhysicalMethods.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "game/GamePlayer.h"
#include "recovery/physical_materials.h"
#include <new>
#include <stdexcept>

namespace lrc::game {
struct GameProcessCarPhysicalPreparation::Storage {
    GameProcessFoundation& foundation;
    GameVehicleFactory& factory;
    GameProcessVehicleDamageMaterials& damage;
    GamePlayerServices& players;
    GamePlayerCarServices& garage;
    NativePhysicalCarStorage* base=nullptr;
    Storage(GameProcessFoundation& memory,GameVehicleFactory& vehicles,
        GameProcessVehicleDamageMaterials& damageOwner,GamePlayerServices& pilotNames,
        GamePlayerCarServices& constructedVehicles)
        :foundation(memory),factory(vehicles),damage(damageOwner),players(pilotNames),garage(constructedVehicles) {}
    void Check() const {
        if(&GameFoundationBridge::Required()!=&foundation.Bridge() ||
            &GameVehicleFactory::Required()!=&factory || &GamePlayerServices::Required()!=&players ||
            &GamePlayerCarServices::Required()!=&garage || !players.names || !damage.Active() ||
            &car::VehicleScoreDamageServices::Required()!=&damage.Services())
            throw std::logic_error("BaseCar preparation requires its canonical Foundation/Factory/Garage/player names/damage owners");
        if(damage.Services().materials.ClassCount()<=0)
            throw std::logic_error("BaseCar004a2558 requires loaded genuine PhysicalMaterials class selectors");
    }
};
GameProcessCarPhysicalPreparation::GameProcessCarPhysicalPreparation(GameProcessFoundation& foundation,
    GameVehicleFactory& factory,GameProcessVehicleDamageMaterials& damage,GamePlayerServices& players,
    GamePlayerCarServices& garage):storage_(std::make_unique<Storage>(foundation,factory,damage,players,garage)) {}
GameProcessCarPhysicalPreparation::~GameProcessCarPhysicalPreparation() {Clear();}
void GameProcessCarPhysicalPreparation::PrepareBase(std::uint8_t mode) {
    auto& s=*storage_;s.Check();
    if(s.base) throw std::logic_error("The original BaseCar storage is already prepared");
    //Make original lazy file I/O finish before allocating an owning native
    //block.004a2558 still performs its real drift reads from that same reader.
    if(!s.factory.EnsurePhysicsConfiguration())
        throw std::logic_error("BaseCar drift preparation requires actual lazy carcommon.cfg");
    auto* allocator=s.foundation.Bridge().RequiredScoreAllocator();
    auto* base=static_cast<NativePhysicalCarStorage*>(allocator->methods->allocate(allocator,0xa20));
    if(!base) throw std::bad_alloc();
    try {
        ConstructPhysicalCarStorage(base,mode,PhysicalCarConstructionDispatch(),s.damage.Services().materials);
    } catch(...) {
        //The ClassId acquisition stage unwinds its IDs/BaseVehicle members
        //inside004a2558. This host owns the outer native allocation.
        lrc_score_host::releaseAnyMemory(base);throw;
    }
    s.base=base;
}
bool GameProcessCarPhysicalPreparation::BasePrepared() const noexcept {return storage_->base!=nullptr;}
const NativePhysicalCarStorage* GameProcessCarPhysicalPreparation::BaseStorage() const noexcept {return storage_->base;}
void GameProcessCarPhysicalPreparation::Clear() {
    auto& s=*storage_;if(!s.base) return;s.Check();
    auto* vehicle=reinterpret_cast<NativeScoreVehicle*>(s.base);
    s.garage.RemoveVehicle(vehicle); //native construction registry,not active/world registration
    DestroyPhysicalCar(vehicle,nullptr,1); //0048e0e4,actual full member/deleting lifetime
    s.base=nullptr;
}
}
