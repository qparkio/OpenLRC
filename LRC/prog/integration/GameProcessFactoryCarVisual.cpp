#include "GameProcessFactoryCarVisual.h"
#include "GameProcessFoundation.h"
#include "GameProcessFactoryCarPreparation.h"
#include "GameProcessVehicleLighting.h"
#include "GameProcessCarModelVisual.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehicleFactoryPreparation.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
NativeActorReferenceObject* Reference(NativeVehicleParameterOwner* owner) {
    return reinterpret_cast<NativeActorReferenceObject*>(owner);
}
const foundation::DataBlock& Child(const foundation::DataBlock& parent,const char* name) {
    //The existing native full constructor resets/obtains this same empty BLK
    //before each lookup, including successful lookups. No new empty owner.
    auto& empty=GamePlayerCarServices::Required().EmptyBlock();
    const auto* block=parent.GetBlockByName(name);
    return block?*block:empty;
}
}

FactoryCarVisualStorage::FactoryCarVisualStorage(GameProcessFoundation& foundation,
    NativePhysicalFactoryCar& car):foundation_(foundation),car_(&car) {}
FactoryCarVisualStorage::~FactoryCarVisualStorage(){Clear();}
bool FactoryCarVisualStorage::Prepared()const noexcept{return car_&&prepared_;}
NativeFactoryVisualSetup* FactoryCarVisualStorage::Setup()const noexcept{return setup_;}
const NativePhysicalFactoryCar* FactoryCarVisualStorage::CarStorage()const noexcept{return car_;}
void FactoryCarVisualStorage::CaptureBindings() {
    std::memcpy(previousBindings_,car_->base.bindings,sizeof previousBindings_);
    //These saved references permit exact restoration if a native binder
    //replaces a previous owner. The successful calls still execute the
    //original binder's AddRef/assign/Release order in their original order.
    unsigned retained=0;
    try {
        for(;retained<23;++retained)if(previousBindings_[retained].owner)
            AddActorReference(Reference(previousBindings_[retained].owner));
    }catch(...){
        while(retained)if(previousBindings_[--retained].owner)
            ReleaseActorReference(Reference(previousBindings_[retained].owner));
        throw;
    }
    bindingsCaptured_=true;
}
void FactoryCarVisualStorage::Prepare() {
    auto* allocator=foundation_.Bridge().RequiredScoreAllocator();
    auto* storage=static_cast<NativeFactoryVisualSetup*>(allocator->methods->allocate(allocator,0xd4));
    if(!storage)throw std::bad_alloc();
    try {ConstructFactoryVisualSetup(storage,car_->visual);}
    catch(...){foundation_.Bridge().ReleaseAnyMemory(storage);throw;}
    setup_=storage;
    //Original publication precedes indicator binding. Every later failure
    //can therefore unwind through this genuine SceneInstance's own table.
    car_->base.base.base.setup=setup_;
    const auto& properties=Child(ProfileObject(*car_->definition),GameVehicleFactory::Required().state.propertyName);
    const auto& range=Child(properties,"IndicatorsRange");
    CaptureBindings();
    ConfigurePhysicalIndicators(car_,&setup_->base,range);
    setup_->base.renderOwner=VehicleProjectorRenderer();
    prepared_=true;
}
void FactoryCarVisualStorage::Clear() {
    if(!car_)return;
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge())
        throw std::logic_error("Factory visual cleanup requires its same live Foundation");
    if(setup_&&car_->base.base.base.setup!=setup_)
        throw std::logic_error("Clear the factory visual lease before replacing or destroying the borrowed native Car setup");
    if(bindingsCaptured_) {
        for(unsigned index=0;index<23;++index) {
            auto* current=car_->base.bindings[index].owner;
            if(current)ReleaseActorReference(Reference(current));
            car_->base.bindings[index]=previousBindings_[index];
            //The retained snapshot reference now belongs to the Car field.
            previousBindings_[index].owner=nullptr;
        }
        bindingsCaptured_=false;
    }
    if(setup_) {
        car_->base.base.base.setup=nullptr;
        setup_->base.methods->destroy(&setup_->base,1);
        setup_=nullptr;
    }
    car_=nullptr;prepared_=false;
}

GameProcessFactoryCarVisual::GameProcessFactoryCarVisual(GameProcessFoundation& foundation,
    GameVehicleFactory& factory,GameProcessVehicleLighting& lighting,GameProcessCarModelVisual& models)noexcept
    :foundation_(foundation),factory_(factory),lighting_(lighting),models_(models) {}
std::unique_ptr<FactoryCarVisualStorage> GameProcessFactoryCarVisual::PrepareVisualSetup(
    GameProcessFactoryCarPreparation& prepared) {
    if(!prepared.BodyWheelPrepared()||!prepared.BodyWheelStorage())
        throw std::logic_error("Factory visual setup requires the real body/wheel preparation owner to retain its mutable storage");
    return PrepareVisualSetup(*const_cast<NativePhysicalFactoryCar*>(prepared.BodyWheelStorage()));
}
std::unique_ptr<FactoryCarVisualStorage> GameProcessFactoryCarVisual::PrepareVisualSetup(NativePhysicalFactoryCar& car) {
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge()||&GameVehicleFactory::Required()!=&factory_||
        !lighting_.Active()||!models_.NativeDriverBound())
        throw std::logic_error("Factory visual setup requires its genuine Foundation/Factory/VehicleLighting and live native GPU model owners");
    if(&GameVehicleSceneServices::Required()!=&lighting_.Scene())
        throw std::logic_error("Factory visual setup requires the existing canonical vehicle-scene identity/projector owner");
    if(!car.visual||!car.definition||!car.base.base.base.segments.count||
        !car.base.base.base.segments.entries||car.base.base.base.setup)
        throw std::logic_error("Factory visual setup requires the loaded Car visual/BLK/segments and an unborrowed setup field");
    auto result=std::unique_ptr<FactoryCarVisualStorage>(new FactoryCarVisualStorage(foundation_,car));
    result->Prepare();
    return result;
}
}
