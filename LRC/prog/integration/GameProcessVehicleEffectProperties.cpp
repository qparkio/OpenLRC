#include "GameProcessVehicleEffectProperties.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleEffectCurves.h"
#include "game/ScoreNativeString.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
GameProcessVehicleEffectProperties* activeProperties=nullptr;
const char* NativeText(const NativeScoreString& value) {
    return value.characters&&value.count>0?value.characters:"";
}
void ReleaseString(NativeScoreString& value) {
    if(value.characters)value.allocator->methods->release(value.allocator,value.characters);
    value.characters=nullptr;value.capacity=value.count=0;
}
NativeScoreAllocator* CurrentStrings() {
    auto* memory=lrc_score_host::stringAllocator;
    return memory?memory:lrc_score_host::requiredStringAllocator();
}
void CheckPropertyTable(const ScoreNativeTable<NativeVehicleEffectProperty>& tab) {
    if(tab.count<0||tab.capacity<tab.count||!tab.allocator
        ||(!tab.entries&&(tab.capacity||tab.count)))
        throw std::logic_error("Invalid native PBlock parameter Tab");
    if(tab.entries&&tab.capacity!=static_cast<std::int32_t>(
        tab.allocator->methods->blockSize(tab.allocator,tab.entries)/0x2c))
        throw std::logic_error("Native PBlock capacity differs from captured block size");
}
NativeVehicleEffectProperty* Find(ScoreNativeTable<NativeVehicleEffectProperty>& tab,std::uint32_t id) {
    for(std::int32_t at=0;at<tab.count;++at)if(tab.entries[at].id==id)return tab.entries+at;
    return nullptr;
}
}

struct GameProcessVehicleEffectProperties::State {
    GameProcessFoundation& foundation;
    memory::GlobalAllocatorContext manager6Context;
    foundation::ContainerAllocator manager6Backend;
    NativeScoreAllocator* manager6=nullptr;
    std::vector<NativeVehicleEffectPropertyBlockData*> blocks;
    std::vector<NativeVehicleEffectPropertyBlockData*> deadBlocks; //flags0 raw reservations
    std::vector<NativeVehicleEffectCurve*> ownedCurves;
    GameProcessVehicleEffectCurves* curves=nullptr;
    const NativeVehicleEffectPropertyMethods* callableMethods=nullptr;
    bool active=false;
    explicit State(GameProcessFoundation& process):foundation(process),
        manager6Backend(memory::GlobalContainerAllocator(process.MemoryState(),
            process.MemoryPlatform(),manager6Context)) {}
    void Require() const {
        if(!active||activeProperties==nullptr
            ||&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Native effect property DATA owner is not active");
    }
    void RequireOwned(const NativeVehicleEffectPropertyBlockData& value) const {
        Require();
        if(std::find(blocks.begin(),blocks.end(),&value)==blocks.end())
            throw std::logic_error("PBlock is not owned by the canonical effect property owner");
        if(value.originalTableToken00A0CC20!=0x00a0cc20
            &&(!callableMethods||value.methods!=callableMethods))
            throw std::logic_error("Native effect PBlock has an unregistered method identity");
        CheckPropertyTable(value.parameters);
    }
    void RequireColdController(const NativeVehicleEffectPropertyBlockData& value) const {
        auto* controller=value.controller;
        if(!controller)return;
        if(controller->originalTableToken00A0CCA0!=0x00a0cca0||controller->block!=&value
            ||controller->editor||controller->controls.count||controller->names.count
            ||controller->links.count||controller->text)
            throw std::logic_error("Native effect controller entered unsupported live GUI state");
    }
};

GameProcessVehicleEffectProperties::GameProcessVehicleEffectProperties(GameProcessFoundation& process)
    :state_(std::make_unique<State>(process)) {}
GameProcessVehicleEffectProperties::~GameProcessVehicleEffectProperties(){Shutdown();}
void GameProcessVehicleEffectProperties::Activate() {
    if(activeProperties&&activeProperties!=this)
        throw std::logic_error("Another native effect property owner is active");
    if(&GameFoundationBridge::Required()!=&state_->foundation.Bridge())
        throw std::logic_error("Effect properties must borrow the canonical Foundation");
    activeProperties=this;state_->active=true;
}
bool GameProcessVehicleEffectProperties::Active()const noexcept{return state_->active;}
GameProcessVehicleEffectProperties& GameProcessVehicleEffectProperties::Required(){
    if(!activeProperties)throw std::logic_error("Native effect properties are not active");
    return *activeProperties;
}
GameProcessFoundation& GameProcessVehicleEffectProperties::Foundation()noexcept{return state_->foundation;}
void GameProcessVehicleEffectProperties::ValidateOwned(const NativeVehicleEffectPropertyBlockData& value)const{
    state_->RequireOwned(value);
}
void GameProcessVehicleEffectProperties::BindCurves(GameProcessVehicleEffectCurves& curves){
    state_->Require();
    if(!curves.Active()||&curves.Foundation()!=&state_->foundation
        ||&GameProcessVehicleEffectCurves::Required()!=&curves)
        throw std::logic_error("PBlock curves must borrow the same active Foundation/curve owner");
    if(state_->curves&&state_->curves!=&curves)
        throw std::logic_error("PBlock curve owner cannot be replaced while bound");
    state_->curves=&curves;
}
void GameProcessVehicleEffectProperties::AttachCallableMethods(NativeVehicleEffectPropertyBlockData& value,
    const NativeVehicleEffectPropertyMethods& methods){
    state_->RequireOwned(value);state_->RequireColdController(value);
    if(value.controller)throw std::logic_error("A DATA controller cannot be attached to a callable game PBlock");
    if(state_->callableMethods&&state_->callableMethods!=&methods)
        throw std::logic_error("Another PBlock callable table is already registered");
    state_->callableMethods=&methods;value.methods=&methods;
}
void GameProcessVehicleEffectProperties::DetachCallableMethods(const NativeVehicleEffectPropertyMethods& methods){
    state_->Require();
    if(state_->callableMethods!=&methods)throw std::logic_error("PBlock callable table is not registered");
    for(auto* value:state_->blocks)if(value->methods==&methods)
        throw std::logic_error("Callable PBlocks must be destroyed before detaching their table");
    state_->callableMethods=nullptr;
}
NativeVehicleEffectPropertyBlockData* GameProcessVehicleEffectProperties::CreateData(const NativeScoreString& name) {
    state_->Require();
    auto* allocation=lrc_score_host::scoreAllocator;
    if(!allocation)throw std::logic_error("Current native score allocator009B6A30 is absent");
    auto* value=static_cast<NativeVehicleEffectPropertyBlockData*>(
        allocation->methods->allocate(allocation,0x34));
    if(!value)return nullptr; //literal00775154 null allocation return
    value->originalTableToken00A0CC20=0x00a0cc20;
    value->parameters.initialize(nullptr);
    value->name={0,0,nullptr,nullptr};
    value->editorState24=value->editorState28=0;value->observer=nullptr;value->controller=nullptr;
    try {
        value->parameters.allocator=lrc_score_host::scoreAllocator?
            lrc_score_host::scoreAllocator:lrc_score_host::requiredScoreAllocator();
        value->name.allocator=CurrentStrings();
        lrc_score_host::assignString(&value->name,NativeText(name));
        state_->blocks.push_back(value);
        return value;
    } catch(...) {
        ReleaseString(value->name);
        if(value->parameters.entries)value->parameters.release();
        state_->foundation.Bridge().ReleaseAnyMemory(value);
        throw;
    }
}
void GameProcessVehicleEffectProperties::CopyName(const NativeVehicleEffectPropertyBlockData& value,
    NativeScoreString& destination)const {
    state_->RequireOwned(value);
    lrc_score_host::assignString(&destination,NativeText(value.name));
}
const NativeVehicleEffectProperty* GameProcessVehicleEffectProperties::FindParameter(
    const NativeVehicleEffectPropertyBlockData& value,std::uint32_t id)const {
    state_->RequireOwned(value);
    return Find(const_cast<ScoreNativeTable<NativeVehicleEffectProperty>&>(value.parameters),id);
}
void GameProcessVehicleEffectProperties::DefineParameter(NativeVehicleEffectPropertyBlockData& block,
    std::uint32_t id,std::int32_t type,const NativeScoreString& name,float factor) {
    state_->RequireOwned(block);
    if(auto* existing=Find(block.parameters,id)) {
        if(static_cast<std::int32_t>(existing->type)!=type) {
            auto& diagnostic=state_->foundation.Diagnostics();
            diagnostic.SetContext("..\\..\\prog\\engine\\core\\pblock.cpp",0x8e);
            diagnostic.FatalWithShutdown("parameter id #%d conflict in pblock <%s>",
                static_cast<std::int32_t>(id),NativeText(name));
        }
        return; //native same id/type keeps original name, factor and value
    }
    //A real type10 definition immediately allocates0x6C, calls0077C300,
    //curve+54('S')->0077CEC8 and+1C(1). Null/identity-only curves are invalid.
    if(type==10&&(!state_->curves||!state_->curves->Active()))throw std::logic_error(
        "Native PBlock type10 requires the same active FunctionTemplate curve owner");
    auto& tab=block.parameters;
    const auto previous=tab.count;
    if(previous==std::numeric_limits<std::int32_t>::max())throw std::length_error("PBlock count overflow");
    if(tab.capacity<previous+1) {
        if(tab.capacity>(std::numeric_limits<std::int32_t>::max()/0x2c)-8)
            throw std::length_error("PBlock byte capacity overflow");
        const auto requested=static_cast<std::uint32_t>(tab.capacity+8)*0x2c;
        //7756AD tests +1C(bool), then its unreachable true branch stores the
        //boolean as a pointer. Captured block-size invariant above guarantees
        //requested>actualSize. Reject a violating allocator before mutation.
        if(tab.allocator->methods->hasCapacity(tab.allocator,tab.entries,requested))
            throw std::logic_error("Native PBlock allocator violated capacity invariant");
        const auto inserted=lrc_score_host::insertArray(reinterpret_cast<void**>(&tab.entries),
            &tab.capacity,&tab.count,tab.allocator,previous,1,0x2c,nullptr,8);
        if(inserted<0)throw std::bad_alloc(); //host exception containment of failed insertion
    } else ++tab.count;
    auto& entry=tab.entries[previous];
    entry.name={0,0,nullptr,nullptr};entry.type=0;
    NativeVehicleEffectCurve* newCurve=nullptr;
    try {
        entry.name.allocator=CurrentStrings();
        entry.id=id;entry.type=static_cast<std::uint8_t>(type);
        lrc_score_host::assignString(&entry.name,NativeText(name));
        //Native x87 compares against+0 at009069F8. Unordered/negative ->+0.
        entry.factor=factor>=0.0f?factor:0.0f;
        switch(type) {
        case 0:case 1:case 6:case 8:case 9:entry.value[0]=0;break;
        case 2:case 5:entry.value[0]=entry.value[1]=0;break;
        case 3:entry.value[0]=entry.value[1]=entry.value[2]=0;break;
        case 4:entry.value[0]=entry.value[1]=entry.value[2]=entry.value[3]=0;break;
        case 10:
            entry.value[0]=0;
            newCurve=state_->curves->CreateType10Default();
            if(!newCurve)throw std::bad_alloc();
            state_->ownedCurves.push_back(newCurve);
            entry.value[0]=reinterpret_cast<std::uint32_t>(newCurve);break;
        default:break; //native type7/unknown leaves value bytes untouched
        }
    } catch(...) {
        if(newCurve){
            auto at=std::find(state_->ownedCurves.begin(),state_->ownedCurves.end(),newCurve);
            if(at!=state_->ownedCurves.end())state_->ownedCurves.erase(at);
            state_->curves->Destroy(newCurve,1);
        }
        ReleaseString(entry.name);tab.count=previous;
        throw; //capacity remains genuinely allocated, like other native Tabs
    }
}
bool GameProcessVehicleEffectProperties::BindEntity(NativeVehicleEffectPropertyBlockData& value,
    std::uint32_t id,NativeVehicleEffectEntity** external) {
    state_->RequireOwned(value);
    auto* entry=Find(value.parameters,id);
    if(!entry||entry->type!=5)return false;
    entry->value[1]=reinterpret_cast<std::uint32_t>(external);return true;
}
void GameProcessVehicleEffectProperties::BindObserver(NativeVehicleEffectPropertyBlockData& value,void* observer) {
    state_->RequireOwned(value);value.observer=observer;
}
NativeScoreAllocator* GameProcessVehicleEffectProperties::Manager6Allocator() {
    state_->Require();
    auto* record=state_->foundation.MemoryState().manager6;
    if(!record)throw std::logic_error("Current original manager6 record009B6A3C is absent");
    if(record->virtualTable!=0x00a0ffb8)
        throw std::logic_error("Effect controller manager6 is not the recovered global allocator");
    if(!state_->manager6)state_->manager6=state_->foundation.Bridge().NativeAllocatorForBackend(state_->manager6Backend);
    return state_->manager6;
}
NativeVehicleEffectPropertyControllerData* GameProcessVehicleEffectProperties::PrepareControllerData(
    NativeVehicleEffectPropertyBlockData& value) {
    state_->RequireOwned(value);state_->RequireColdController(value);
    if(value.controller)return value.controller;
    auto* memory=Manager6Allocator();
    auto* result=static_cast<NativeVehicleEffectPropertyControllerData*>(memory->methods->allocate(memory,0x48));
    if(!result)throw std::bad_alloc();
    result->originalTableToken00A0CCA0=0x00a0cca0;
    result->controls.initialize(memory);result->names.initialize(memory);result->links.initialize(memory);
    result->originalFunctionToken00754470=0x00754470;
    result->originalFunctionToken0075EA58=0x0075ea58;
    result->text=nullptr;result->block=&value;result->editor=nullptr;
    //Native00775414 calls real+08/+2C to construct UI. This separate DATA
    //API retains the original prefix without inventing either callback.
    value.controller=result;return result;
}
void GameProcessVehicleEffectProperties::DestroyControllerData(NativeVehicleEffectPropertyBlockData& value) {
    state_->RequireOwned(value);state_->RequireColdController(value);
    auto* controller=value.controller;if(!controller)return;
    //Cold scalar destruction00773C50->0075C7C0 subset: all control/name/link
    //counts/text are checked above; free retained backing in native order.
    controller->originalTableToken00A0CCA0=0x00a0a880;
    controller->links.release();controller->names.release();controller->controls.release();
    state_->foundation.Bridge().ReleaseAnyMemory(controller);value.controller=nullptr;
}
void GameProcessVehicleEffectProperties::DestroyData(NativeVehicleEffectPropertyBlockData* value,std::uint32_t flags) {
    if(!value)return;
    state_->Require();
    auto dead=std::find(state_->deadBlocks.begin(),state_->deadBlocks.end(),value);
    if(dead!=state_->deadBlocks.end()){
        if(flags&1){state_->foundation.Bridge().ReleaseAnyMemory(value);state_->deadBlocks.erase(dead);}
        return;
    }
    state_->RequireOwned(*value);state_->RequireColdController(*value);
    //Validate the whole type10 boundary before releasing any earlier value.
    for(std::int32_t at=0;at<value->parameters.count;++at)
        if(value->parameters.entries[at].type==10&&value->parameters.entries[at].value[0]){
            auto* curve=reinterpret_cast<NativeVehicleEffectCurve*>(value->parameters.entries[at].value[0]);
            if(!state_->curves||!state_->curves->Active()
                ||std::find(state_->ownedCurves.begin(),state_->ownedCurves.end(),curve)==state_->ownedCurves.end())
                throw std::logic_error("Native PBlock curve value is not owned by the bound curve owner");
        }
        else if(value->parameters.entries[at].type==6&&value->parameters.entries[at].value[0]
            &&!lrc_score_host::stringAllocator)
            throw std::logic_error("Current native string allocator009B6A34 is absent");
    if(!(flags&1))state_->deadBlocks.push_back(value); //host index may throw before native destruction
    for(std::int32_t at=0;at<value->parameters.count;++at) {
        auto& entry=value->parameters.entries[at];
        if(entry.type==5&&entry.value[0]) {
            auto* entity=reinterpret_cast<NativeVehicleEffectEntity*>(entry.value[0]);
            entity->methods->release(entity);
        } else if(entry.type==6&&entry.value[0]) {
            auto* strings=lrc_score_host::stringAllocator;
            strings->methods->release(strings,reinterpret_cast<void*>(entry.value[0]));entry.value[0]=0;
        } else if(entry.type==10&&entry.value[0]) {
            auto* curve=reinterpret_cast<NativeVehicleEffectCurve*>(entry.value[0]);
            state_->curves->Destroy(curve,1);
            state_->ownedCurves.erase(std::find(state_->ownedCurves.begin(),state_->ownedCurves.end(),curve));
        }
    }
    //DATA orchestration deletes cold controller explicitly at the native
    //cleanup position, after values. Literal live00773968 instead calls+0C
    //to enqueue into deferred GUI collector009B2A38.
    DestroyControllerData(*value);
    ReleaseString(value->name);
    for(std::int32_t at=0;at<value->parameters.count;++at)ReleaseString(value->parameters.entries[at].name);
    value->parameters.release();value->originalTableToken00A0CC20=0x00a0cba0;
    state_->blocks.erase(std::find(state_->blocks.begin(),state_->blocks.end(),value));
    if(flags&1)state_->foundation.Bridge().ReleaseAnyMemory(value);
}
std::uint32_t GameProcessVehicleEffectProperties::LiveBlocks()const noexcept{
    return static_cast<std::uint32_t>(state_->blocks.size());
}
void GameProcessVehicleEffectProperties::Shutdown(){
    if(!state_->active)return;
    while(!state_->blocks.empty())DestroyData(state_->blocks.back());
    while(!state_->deadBlocks.empty())DestroyData(state_->deadBlocks.back(),1);
    state_->callableMethods=nullptr;state_->curves=nullptr;
    state_->active=false;if(activeProperties==this)activeProperties=nullptr;
}
}
