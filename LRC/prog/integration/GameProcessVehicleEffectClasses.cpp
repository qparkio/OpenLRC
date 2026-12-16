#include "GameProcessVehicleEffectClasses.h"
#include "GameProcessFoundation.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "GameProcessVehicleEffectRuntime.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessVehicleEffectClasses* activeClassOwner=nullptr;
static_assert(sizeof(NativeVehicleEffectPrototype)==4,"Original inline class stride");
}

struct GameProcessVehicleEffectClasses::State {
    struct ExitTicket { State* owner; };
    GameProcessFoundation& foundation;
    GameProcessVehicleEffectPrototypes& prototypes;
    GameProcessVehicleEffectClasses* process;
    ScoreNativeTable<NativeVehicleEffectPrototype*> classes{}; //sole009A1A10
    foundation::ModuleRecord* module=nullptr; //sole009A1A20, no callable table
    std::uint8_t registrationInitialized=0; //009A19FC, original BSS
    NativeVehicleEffectRuntimeInterface* runtimeInterface=nullptr; //borrowed0092D940
    ExitTicket* ticket=nullptr;
    bool active=false,retired=false;

    State(GameProcessFoundation& source,GameProcessVehicleEffectPrototypes& groups,
          GameProcessVehicleEffectClasses* owner)
        :foundation(source),prototypes(groups),process(owner) {}
    ~State(){Destroy();}
    void Check() const {
        if(!active||retired||activeClassOwner!=process)
            throw std::logic_error("Native effect class CRT storage is not active");
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Native effect class storage lost its canonical Foundation");
        if(!prototypes.Active()||&GameProcessVehicleEffectPrototypes::Required()!=&prototypes)
            throw std::logic_error("Native effect classes require the same canonical prototype groups");
        if(registrationInitialized&&(!runtimeInterface||!runtimeInterface->methods
            ||!runtimeInterface->methods->registerPrototype))
            throw std::logic_error("Native effect class dispatch requires the complete emitter interface and six registrars");
    }
    static void NativeClassExit(State& self) {
        //006D10E8 releases the captured Tab allocation only. It neither
        //destroys borrowed prototypes nor resets the original header.
        if(self.classes.entries)
            self.classes.allocator->methods->release(self.classes.allocator,self.classes.entries);
    }
    void DestroyColdModule() {
        if(!module)return;
        //006D0938 scalar deleting destructor: base007A2CA4 then, flags1,
        //actual007A792C. There is no derived shutdown call in this body.
        foundation::DeleteModuleBase(module,1,{&foundation.Bridge(),
            [](void* context,void* memory){
                static_cast<GameFoundationBridge*>(context)->ReleaseAnyMemory(memory);
            }});
        module=nullptr;
    }
    void Retire() noexcept {
        active=false;retired=true;
        if(activeClassOwner==process)activeClassOwner=nullptr;
    }
    static void Exit(void* value) {
        std::unique_ptr<ExitTicket> completed(static_cast<ExitTicket*>(value));
        if(!completed->owner)return;
        auto& self=*completed->owner;self.ticket=nullptr;
        //Host containment for the cold, deliberately unregistered module.
        //This release is separate from the original CRT class-list exit.
        self.DestroyColdModule();
        NativeClassExit(self);self.Retire();
    }
    void Destroy() {
        if(retired)return;
        if(ticket){ticket->owner=nullptr;ticket=nullptr;}
        DestroyColdModule();NativeClassExit(*this);Retire();
    }
};

GameProcessVehicleEffectClasses::GameProcessVehicleEffectClasses(GameProcessFoundation& source,
    GameProcessVehicleEffectPrototypes& groups)
    :state_(std::make_unique<State>(source,groups,this)) {}
GameProcessVehicleEffectClasses::~GameProcessVehicleEffectClasses()=default;
void GameProcessVehicleEffectClasses::Activate() {
    auto& self=*state_;
    if(self.retired)throw std::logic_error("Native effect class CRT storage was already retired");
    if(self.active)return;
    if(activeClassOwner&&activeClassOwner!=this)
        throw std::logic_error("Another canonical native effect class list is active");
    if(&GameFoundationBridge::Required()!=&self.foundation.Bridge())
        throw std::logic_error("Native effect class CRT requires its canonical Foundation");
    if(!self.prototypes.Active()||&GameProcessVehicleEffectPrototypes::Required()!=&self.prototypes)
        throw std::logic_error("Native effect class CRT requires the canonical prototype registry");
    self.classes.initialize(self.foundation.Bridge().RequiredManager2Allocator()); //007A7E38
    auto ticket=std::make_unique<State::ExitTicket>();ticket->owner=&self;
    const auto exits=self.foundation.Exits();
    exits.add(exits.context,&State::Exit,ticket.get()); //006D10A6, actual006D10E8
    self.ticket=ticket.release();activeClassOwner=this;self.active=true;
}
void GameProcessVehicleEffectClasses::Shutdown(){state_->Destroy();}
bool GameProcessVehicleEffectClasses::Active() const noexcept{return state_->active&&!state_->retired;}
GameProcessVehicleEffectClasses& GameProcessVehicleEffectClasses::Required() {
    if(!activeClassOwner)throw std::logic_error("Canonical native effect class list is not active");
    activeClassOwner->state_->Check();return *activeClassOwner;
}
ScoreNativeTable<NativeVehicleEffectPrototype*>& GameProcessVehicleEffectClasses::Classes() {
    state_->Check();return state_->classes;
}
const ScoreNativeTable<NativeVehicleEffectPrototype*>& GameProcessVehicleEffectClasses::Classes() const {
    state_->Check();return state_->classes;
}
const std::uint8_t& GameProcessVehicleEffectClasses::RegistrationInitialized() const {
    state_->Check();return state_->registrationInitialized;
}
std::uint8_t& GameProcessVehicleEffectClasses::RegistrationInitialized() {
    state_->Check();return state_->registrationInitialized;
}
void GameProcessVehicleEffectClasses::BindRuntimeInterface(NativeVehicleEffectRuntimeInterface* value) {
    auto& self=*state_;self.Check();
    if(self.registrationInitialized&&value!=self.runtimeInterface)
        throw std::logic_error("Original codeman interface cannot be replaced during initialized class dispatch");
    if(value&&(!value->methods||!value->methods->registerPrototype))
        throw std::invalid_argument("Native effect class registrar requires the genuine eight-slot interface");
    self.runtimeInterface=value;
}
void GameProcessVehicleEffectClasses::RegisterBorrowed(NativeVehicleEffectPrototype* first,
    std::int32_t count) {
    auto& self=*state_;self.Check();
    if(count<=0)return; //006D0EF0 does not inspect first in this case
    if(!first)throw std::invalid_argument("Native effect class range is null");
    //The cold native path does not dereference prototype tables. A later
    //complete module must validate/bind all callbacks before any dispatch.
    for(std::int32_t index=0;index<count;++index) {
        auto* candidate=first+index; //native inline stride4, NOT first[index].methods
        std::int32_t found=0;
        while(found<self.classes.count&&self.classes.entries[found]!=candidate)++found;
        if(found<self.classes.count)continue;
        const auto previous=self.classes.count;
        const auto at=self.classes.append(candidate); //same native growth8/captured allocator/fallback
        if(at!=previous||self.classes.count!=previous+1||self.classes.entries[at]!=candidate)
            throw std::bad_alloc();
        //006D0FDC checks the same009A19FC after insertion. When the complete
        //module is initialized007A35F0 forwards to singleton+10 immediately.
        //A failed registration retains the native already-inserted class.
        if(self.registrationInitialized)
            self.runtimeInterface->methods->registerPrototype(self.runtimeInterface,candidate);
    }
}
foundation::ModuleRecord& GameProcessVehicleEffectClasses::EnsureModuleRecord() {
    auto& self=*state_;self.Check();
    if(self.module)return *self.module;
    auto* memory=lrc_score_host::manager2Allocator; //006D1054,current009B6A2C, no lazy getter here
    if(!memory)throw std::logic_error("Native codeman module requires current manager2 allocator");
    auto* record=static_cast<foundation::ModuleRecord*>(memory->methods->allocate(memory,0x10));
    if(!record)throw std::bad_alloc(); //host reports failed preparation instead of a null record
    try {
        foundation::ConstructMaskedModule(*record,0x20,200); //007A3224
        record->virtualTable=0x009feea0; //identity only; complete methods are not published
    }catch(...) {
        self.foundation.Bridge().ReleaseAnyMemory(record);throw;
    }
    self.module=record;return *record;
}
const foundation::ModuleRecord* GameProcessVehicleEffectClasses::ModuleRecordView() const noexcept {
    return state_->module;
}
}
