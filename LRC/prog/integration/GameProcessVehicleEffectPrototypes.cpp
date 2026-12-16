#include "GameProcessVehicleEffectPrototypes.h"
#include "GameProcessFoundation.h"
#include "game/ScoreNativeString.h"
#include <cstring>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
GameProcessVehicleEffectPrototypes* activePrototypeOwner=nullptr;
using PrototypeClassGetter=void (__thiscall*)(NativeVehicleEffectPrototype*,NativeVehicleEffectClassId*);
}

struct GameProcessVehicleEffectPrototypes::State {
    struct ExitTicket { State* owner; };
    GameProcessFoundation& foundation;
    GameProcessVehicleEffectPrototypes* process;
    ScoreNativeTable<NativeVehicleEffectPrototypeGroup*> groups{}; //sole009A1A00
    std::vector<NativeVehicleEffectPrototypeGroup*> ownedGroups;
    ExitTicket* ticket=nullptr;
    bool active=false,retired=false;

    State(GameProcessFoundation& source,GameProcessVehicleEffectPrototypes* owner)
        :foundation(source),process(owner) {}
    ~State(){Destroy();}
    void Check() const {
        if(!active||retired||activePrototypeOwner!=process)
            throw std::logic_error("Native effect prototype CRT storage is not active");
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Native effect prototype storage lost its canonical Foundation");
    }
    static void NativeOuterExit(State& self) {
        //006D1100 does only this captured-allocator release. It does not
        //iterate groups/prototypes or reset the native header after freeing.
        if(self.groups.entries)
            self.groups.allocator->methods->release(self.groups.allocator,self.groups.entries);
    }
    void ClearOwnedGroups() {
        //Explicit host containment for allocations made by RegisterBorrowed.
        //The EXE006D1100 has no group loop; do not attribute this scope cleanup
        //to it. Each inner Tab uses its actual captured allocator, and the
        //0x10 allocation uses native007A792C. Borrowed prototypes are untouched.
        while(!ownedGroups.empty()) {
            auto* group=ownedGroups.back();
            group->entries.release();
            foundation.Bridge().ReleaseAnyMemory(group);
            ownedGroups.pop_back();
        }
    }
    void Retire() noexcept {
        active=false;retired=true;
        if(activePrototypeOwner==process)activePrototypeOwner=nullptr;
    }
    static void Exit(void* value) {
        std::unique_ptr<ExitTicket> completed(static_cast<ExitTicket*>(value));
        if(!completed->owner)return;
        auto& self=*completed->owner;
        self.ticket=nullptr;
        self.ClearOwnedGroups();
        NativeOuterExit(self);
        self.Retire();
    }
    void Destroy() {
        if(retired)return;
        if(ticket){ticket->owner=nullptr;ticket=nullptr;}
        ClearOwnedGroups();
        NativeOuterExit(*this);
        Retire();
    }
};

GameProcessVehicleEffectPrototypes::GameProcessVehicleEffectPrototypes(GameProcessFoundation& source)
    :state_(std::make_unique<State>(source,this)) {}
GameProcessVehicleEffectPrototypes::~GameProcessVehicleEffectPrototypes()=default;
void GameProcessVehicleEffectPrototypes::Activate() {
    auto& self=*state_;
    if(self.retired)throw std::logic_error("Native effect prototype CRT storage was already retired");
    if(self.active)return;
    if(activePrototypeOwner&&activePrototypeOwner!=this)
        throw std::logic_error("Another canonical native effect prototype registry is active");
    if(&GameFoundationBridge::Required()!=&self.foundation.Bridge())
        throw std::logic_error("Native effect prototype CRT requires its canonical Foundation");
    self.groups.initialize(self.foundation.Bridge().RequiredManager2Allocator()); //007A7E38
    auto ticket=std::make_unique<State::ExitTicket>();
    ticket->owner=&self;
    const auto exits=self.foundation.Exits();
    exits.add(exits.context,&State::Exit,ticket.get()); //006D10CF,actual006D1100 body
    self.ticket=ticket.release();
    activePrototypeOwner=this;self.active=true;
}
void GameProcessVehicleEffectPrototypes::Shutdown(){state_->Destroy();}
bool GameProcessVehicleEffectPrototypes::Active() const noexcept{return state_->active&&!state_->retired;}
GameProcessVehicleEffectPrototypes& GameProcessVehicleEffectPrototypes::Required() {
    if(!activePrototypeOwner)throw std::logic_error("Canonical native effect prototype registry is not active");
    activePrototypeOwner->state_->Check();return *activePrototypeOwner;
}
ScoreNativeTable<NativeVehicleEffectPrototypeGroup*>& GameProcessVehicleEffectPrototypes::Groups() {
    state_->Check();return state_->groups;
}
const ScoreNativeTable<NativeVehicleEffectPrototypeGroup*>& GameProcessVehicleEffectPrototypes::Groups() const {
    state_->Check();return state_->groups;
}
void GameProcessVehicleEffectPrototypes::RegisterBorrowed(NativeVehicleEffectPrototype* prototype) {
    auto& self=*state_;self.Check();
    //Native callers supply genuine complete prototypes. Reject missing method
    //tables before mutation; this owner supplies no Create/destroy substitutes.
    if(!prototype||!prototype->methods||!prototype->methods->unknown00||
       !prototype->methods->name||!prototype->methods->unknown08||
       !prototype->methods->isClass||!prototype->methods->create)
        throw std::invalid_argument("Effect registry requires a borrowed complete native prototype");
    auto* allocationMemory=lrc_score_host::scoreAllocator; //006D09F9,current009B6A30,direct capture
    if(!allocationMemory)throw std::logic_error("Native effect group requires current score allocator");
    self.ownedGroups.reserve(self.ownedGroups.size()+1); //host containment before native mutation
    auto* group=static_cast<NativeVehicleEffectPrototypeGroup*>(
        allocationMemory->methods->allocate(allocationMemory,0x10));
    if(!group)throw std::bad_alloc(); //native null dereference is not emitted by the host boundary
    group->entries.initialize(lrc_score_host::scoreAllocator); //006D0A22 recaptures after allocate
    const auto previousCount=self.groups.count;
    try {
        if(!group->entries.allocator)
            throw std::logic_error("Native effect inner Tab lost its captured score allocator");
        const auto at=self.groups.append(group); //outer first,exact native growth8/blockSize/capture
        if(at!=previousCount||self.groups.count!=previousCount+1||self.groups.entries[at]!=group)
            throw std::bad_alloc();
        const auto inner=group->entries.append(prototype);
        if(inner!=0||group->entries.count!=1||group->entries.entries[0]!=prototype)
            throw std::bad_alloc();
        self.ownedGroups.push_back(group);
    }catch(...) {
        //No prototype lifecycle operation. Restore logical outer publication;
        //retain any native Tab capacity grown before the exception.
        self.groups.count=previousCount;
        group->entries.release();
        self.foundation.Bridge().ReleaseAnyMemory(group);
        throw;
    }
}
NativeVehicleEffectPrototype* GameProcessVehicleEffectPrototypes::Find(const char* name) {
    auto& self=*state_;self.Check();
    if(!name)throw std::invalid_argument("Effect prototype name is null");
    ScoreLocalString actualName; //006D0C7D; uses lazy007A7E50 only when current strings is null
    auto count=self.groups.count;
    for(std::int32_t groupIndex=0;groupIndex<count;++groupIndex) {
        auto* group=self.groups.entries[groupIndex];
        if(!group)continue;
        for(std::int32_t index=0;index<group->entries.count;++index) {
            auto* prototype=group->entries.entries[index];
            prototype->methods->name(prototype,&actualName.value);
            if(std::strcmp(name,actualName.text())==0)return group->entries.entries[index];
            count=self.groups.count; //original reload after virtual name call
        }
    }
    return nullptr;
}
NativeVehicleEffectPrototype* GameProcessVehicleEffectPrototypes::FindClass(NativeVehicleEffectClassId id) {
    auto& self=*state_;self.Check();
    auto count=self.groups.count;
    for(std::int32_t groupIndex=0;groupIndex<count;++groupIndex) {
        auto* group=self.groups.entries[groupIndex];
        if(!group)continue;
        for(std::int32_t index=0;index<group->entries.count;++index) {
            auto* prototype=group->entries.entries[index];
            NativeVehicleEffectClassId actual;
            reinterpret_cast<PrototypeClassGetter>(prototype->methods->unknown08)(prototype,&actual);
            if(actual.first==id.first&&actual.second==id.second)return group->entries.entries[index];
            count=self.groups.count; //006D0E5C reloads009A1A04 after class getter
        }
    }
    return nullptr;
}
}
