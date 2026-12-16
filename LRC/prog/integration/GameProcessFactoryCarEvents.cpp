#include "GameProcessFactoryCarEvents.h"
#include "GameProcessFoundation.h"
#include "game/GameTrackStorage.h"
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
NativeActorReferenceObject* Reference(NativePhysicalFactoryEventSink* value) {
    return reinterpret_cast<NativeActorReferenceObject*>(value);
}
}
FactoryCarEventStorage::FactoryCarEventStorage(GameProcessFoundation& foundation,
    NativePhysicalFactoryCar& car):foundation_(foundation),car_(&car),
    first_(car.base.base.helpers.count),end_(first_){}
FactoryCarEventStorage::~FactoryCarEventStorage(){Clear();}
bool FactoryCarEventStorage::Prepared()const noexcept{return car_&&published_;}
NativePhysicalFactoryEventSink* FactoryCarEventStorage::Sink()const noexcept{return sink_;}
const NativePhysicalFactoryCar* FactoryCarEventStorage::CarStorage()const noexcept{return car_;}
std::int32_t FactoryCarEventStorage::AddedHelperCount()const noexcept{return car_?end_-first_:0;}
void FactoryCarEventStorage::Prepare(const foundation::DataBlock& helpers) {
    //0055fea2 captures CURRENT009B6A38. No new allocator/model/effect owner.
    auto* memory=lrc_score_host::temporaryAllocator;
    if(!memory||!memory->methods||!memory->methods->allocate)
        throw std::logic_error("Factory events require the actual current native Temporary allocator");
    sink_=static_cast<NativePhysicalFactoryEventSink*>(memory->methods->allocate(memory,0x60));
    if(!sink_)throw std::bad_alloc();
    try {
        ConstructPhysicalFactoryEventSink(sink_,car_,reinterpret_cast<NativeVehicleDamageMesh*>(car_->mesh),helpers);
        constructed_=true;
    }catch(...){
        //The native member constructor owns its embedded FH3 unwind; release
        //only the unpublished outer reservation, retaining raw helpers for
        //the scoped suffix cleanup below.
        foundation_.Bridge().ReleaseAnyMemory(sink_);sink_=nullptr;
        end_=car_->base.base.helpers.count;throw;
    }
    end_=car_->base.base.helpers.count;
    //Exact publication order of0055fec8..0055ff07. Preflight requires a NULL
    //old field, so no unrelated previous event owner is discarded here.
    AddActorReference(Reference(sink_));
    car_->base.eventSink=reinterpret_cast<NativeScoreVehicleEventSink*>(sink_);
    AddActorReference(Reference(sink_));
    ReleaseActorReference(Reference(sink_));
    published_=true;
}
void FactoryCarEventStorage::Emit(std::int32_t event,std::int32_t value) {
    if(!Prepared())throw std::logic_error("Factory event emission requires its genuine live native sink");
    const auto* table=reinterpret_cast<const NativePhysicalFactoryEventMethods*>(sink_->reference.methods);
    table->emit(sink_,event,value);
}
void FactoryCarEventStorage::Clear() {
    if(!car_)return;
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge())
        throw std::logic_error("Factory events cleanup requires its same live Foundation");
    auto& helpers=car_->base.base.helpers;
    if(helpers.count!=end_||end_<first_||helpers.capacity<end_||(end_&&!helpers.entries))
        throw std::logic_error("Clear later factory helper consumers before the native event-helper suffix");
    if(published_&&car_->base.eventSink!=reinterpret_cast<NativeScoreVehicleEventSink*>(sink_))
        throw std::logic_error("Clear the factory event lease before replacing or destroying its borrowed Car field");
    if(sink_) {
        if(published_){car_->base.eventSink=nullptr;ReleaseActorReference(Reference(sink_));}
        else if(constructed_)DestroyPhysicalFactoryEventSink(sink_,1);
        else foundation_.Bridge().ReleaseAnyMemory(sink_);
        sink_=nullptr;
    }
    //Native flare destruction releases its texture refs before these raw
    //borrowed0x60 helper records are freed in native ascending order.
    for(auto at=first_;at<end_;++at) {
        foundation_.Bridge().ReleaseAnyMemory(helpers.entries[at]);helpers.entries[at]=nullptr;
    }
    helpers.count=first_;car_=nullptr;constructed_=published_=false;
}
GameProcessFactoryCarEvents::GameProcessFactoryCarEvents(GameProcessFoundation& foundation,
    GameVehicleFactory& factory)noexcept:foundation_(foundation),factory_(factory){}
std::unique_ptr<FactoryCarEventStorage> GameProcessFactoryCarEvents::PrepareEvents(
    FactoryCarAttachedHelperStorage& attached) {
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge()||&GameVehicleFactory::Required()!=&factory_||
        !attached.AttachedWindowHelpersPrepared()||!attached.CarStorage())
        throw std::logic_error("Factory events require the same genuine Foundation/Factory and live Attached/Core Car owners");
    auto& car=*const_cast<NativePhysicalFactoryCar*>(attached.CarStorage());
    if(!car.mesh||!car.mesh->methods||!car.definition||car.base.eventSink||!car.base.base.base.segments.count)
        throw std::logic_error("Factory events require the actual mesh/BLK/segments and an unborrowed event field");
    //The source reads actual mesh slots+34/+4C/+50/+54. The concrete native
    //mesh was already constructed by the Car resource/backend, not a partial
    //host interface fabricated by this stage.
    const auto* methods=reinterpret_cast<const std::uintptr_t*>(car.mesh->methods);
    for(unsigned slot:{0x30u,0x34u,0x38u,0x4cu,0x50u,0x54u})
        if(!methods[slot/4])throw std::logic_error("Factory events require the complete native damage-mesh part callbacks");
    auto& empty=GamePlayerCarServices::Required().EmptyBlock();
    const auto* helpers=ProfileObject(*car.definition).GetBlockByName("helpers");
    auto result=std::unique_ptr<FactoryCarEventStorage>(new FactoryCarEventStorage(foundation_,car));
    result->Prepare(helpers?*helpers:empty);
    return result;
}
}
