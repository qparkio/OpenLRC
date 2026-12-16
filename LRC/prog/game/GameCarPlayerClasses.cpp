#include "GameCarPlayerClasses.h"
#include "GameLocalCarPlayer.h"
#include "GameAIPlayer.h"
#include <cstring>
#include <stdexcept>

extern "C" int __cdecl _purecall(void);

namespace lrc::game {
namespace {
GameCarPlayerClassServices* activeClasses;
void __fastcall destroyClass(NativeGameCarPlayerClass* value,void*,std::uint32_t flags);
NativeGameCarPlayer* __fastcall pureCreate(NativeGameCarPlayerClass*,void*,NativeScoreVehicle*,
    NativeScorePlayer*,const char*) {
    return reinterpret_cast<NativeGameCarPlayer*>(static_cast<std::uintptr_t>(_purecall()));
}
const char* __fastcall pureName(NativeGameCarPlayerClass*,void*) {
    return reinterpret_cast<const char*>(static_cast<std::uintptr_t>(_purecall()));
}
NativeGameCarPlayer* __fastcall createLocal(NativeGameCarPlayerClass*,void*,NativeScoreVehicle* vehicle,
    NativeScorePlayer* player,const char*) { //00467e54's third word is ignored
    auto* value=CreateLocalCarPlayer(vehicle,player);
    return value?&value->base:nullptr;
}
const char* __fastcall localName(NativeGameCarPlayerClass*,void*) {return "local";} //00467e4c
NativeGameCarPlayer* __fastcall createAI(NativeGameCarPlayerClass*,void*,NativeScoreVehicle* vehicle,
    NativeScorePlayer* player,const char* definition) { //0046aea0,RET0c
    //Do not substitute CreateAIPlayer: that different helper captures SCORE.
    //The registered original factory allocates0x18c through TEMP009b6a38.
    auto* allocator=GameCarPlayerClassServices::Required().foundation.TemporaryAllocator();
    auto* value=static_cast<NativeAIPlayer*>(allocator->methods->allocate(allocator,0x18c));
    if(!value)return nullptr;
    try {return &ConstructAIPlayer(value,vehicle,player,definition)->base;}
    catch(...){allocator->methods->release(allocator,value);throw;}
}
const char* __fastcall aiName(NativeGameCarPlayerClass*,void*) {return "deathdrive";} //0046af34
const NativeGameCarPlayerClassMethods baseClassMethods{ //009c7370
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::destroy)>(&destroyClass),
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::create)>(&pureCreate),
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::name)>(&pureName)};
const NativeGameCarPlayerClassMethods localClassMethods{ //009c737c
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::destroy)>(&destroyClass),
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::create)>(&createLocal),
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::name)>(&localName)};
const NativeGameCarPlayerClassMethods aiClassMethods{ //009c7708
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::destroy)>(&destroyClass),
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::create)>(&createAI),
    reinterpret_cast<decltype(NativeGameCarPlayerClassMethods::name)>(&aiName)};
void __fastcall destroyClass(NativeGameCarPlayerClass* value,void*,std::uint32_t flags) { //00467e0c
    value->methods=&baseClassMethods;
    if(flags&1u)GameCarPlayerClassServices::Required().foundation.ReleaseAnyMemory(value);
}
void destroyStaticClass(void* value) { //00469f64, never deleting static storage
    static_cast<NativeGameCarPlayerClass*>(value)->methods=&baseClassMethods;
}
}
GameCarPlayerClassServices::GameCarPlayerClassServices(NativeGameCarPlayerClassState value,
    GameFoundationBridge& foundation,foundation::LifecycleExitRegistration exits) noexcept
    :state(value),foundation(foundation),exits(exits) {}
GameCarPlayerClassServices::~GameCarPlayerClassServices() {Deactivate();}
void GameCarPlayerClassServices::Activate() {
    if(activeClasses&&activeClasses!=this)throw std::logic_error("Game CarPlayer class registry already composed");
    if(!exits.add)throw std::logic_error("Game CarPlayer class CRT exit registry is missing");
    activeClasses=this;
}
void GameCarPlayerClassServices::Deactivate() noexcept {if(activeClasses==this)activeClasses=nullptr;}
GameCarPlayerClassServices& GameCarPlayerClassServices::Required() {
    if(!activeClasses)throw std::logic_error("Game CarPlayer class registry is not composed");return *activeClasses;
}
const NativeGameCarPlayerClassMethods& LocalCarPlayerClassMethods() {return localClassMethods;}
const NativeGameCarPlayerClassMethods& AIRacePlayerClassMethods() {return aiClassMethods;}
void InitializeAIRacePlayerClassIdentity() { //0046ec66..70
    auto& self=GameCarPlayerClassServices::Required();
    self.state.ai.methods=&aiClassMethods;
    self.exits.add(self.exits.context,destroyStaticClass,&self.state.ai);
}
void DestroyAIRacePlayerClassIdentity() { //0046ece0
    destroyStaticClass(&GameCarPlayerClassServices::Required().state.ai);
}
void InitializeLocalCarPlayerClass() { //00469f4c
    auto& self=GameCarPlayerClassServices::Required();
    self.state.local.methods=&localClassMethods;
    self.exits.add(self.exits.context,destroyStaticClass,&self.state.local);
}
void DestroyLocalCarPlayerClass() { //00469f64
    destroyStaticClass(&GameCarPlayerClassServices::Required().state.local);
}
void __fastcall RegisterGameCarPlayerClass(NativeGameCarPlayerClass* value) { //0046e904
    auto& table=GameCarPlayerClassServices::Required().state.classes;
    const auto count=table.count;
    auto* entries=table.entries; //0046e90c..92d captures both before identity loop
    for(std::int32_t i=0;i<count;++i)if(entries[i]==value)return;
    if(table.capacity<table.count+1) {
        auto* allocator=table.allocator;
        const auto bytes=std::uint32_t((table.count+8)/8)*32;
        auto* next=static_cast<NativeGameCarPlayerClass**>(
            allocator->methods->reallocate(allocator,table.entries,bytes));
        const auto actual=allocator->methods->blockSize(allocator,next);
        if(!next) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),&table.capacity,
                &table.count,table.allocator,table.count,1,4,&value,8);
            return;
        }
        table.capacity=actual/4;table.entries=next;
    }
    table.entries[table.count]=value;
    ++table.count;
}
void __fastcall RemoveGameCarPlayerClass(NativeGameCarPlayerClass* value) { //0046ea00
    auto& table=GameCarPlayerClassServices::Required().state.classes;
    for(std::int32_t i=0;i<table.count;++i) {
        if(table.entries[i]!=value)continue;
        const auto remaining=table.count-i-1;
        if(remaining>0)std::memmove(table.entries+i,table.entries+i+1,remaining*4);
        --table.count;
        return; //first same identity only; retained storage/allocator/capacity
    }
}
void UnregisterLocalCarPlayerClass() { //00469f70
    RemoveGameCarPlayerClass(&GameCarPlayerClassServices::Required().state.local);
}
void RegisterLocalCarPlayerClass() { //0046a43c
    UnregisterLocalCarPlayerClass();
    RegisterGameCarPlayerClass(&GameCarPlayerClassServices::Required().state.local);
}
}
