#include "GameProcessCameraGate.h"
#include "GameProcessFoundation.h"
#include "GameState.h"
#include <limits>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessCameraGate* activeGate=nullptr;
NativeScoreAllocator** gateScoreAllocatorCell=&lrc_score_host::scoreAllocator;
struct GroupCreateFrame {GroupCreateFrame* previous;NativeReplaySceneGroup* candidate=nullptr;};
thread_local GroupCreateFrame* groupCreateFrame=nullptr;
NativeScoreAllocator* __fastcall gateRequiredScore(NativeReplaySceneGroup* group) {
    //The original getter ignores ECX, which still carries the allocated group
    //at006E028F. Remember only that existing allocation for host containment;
    //normal native fields and the same actual getter result are unchanged.
    if(groupCreateFrame)groupCreateFrame->candidate=group;
    return GameFoundationBridge::Required().RequiredScoreAllocator(); //007A7E44,009B6A30
}
void __stdcall gateGuardNullGroup(std::uint32_t select) {
    if(select&0xff)throw std::bad_alloc(); //original null+select dereferences null
}
std::int32_t __fastcall gateInsertArray(void** entries,std::int32_t* capacity,
    std::int32_t* count,NativeScoreAllocator* allocator,std::int32_t at,
    std::int32_t added,std::int32_t itemBytes,const void* items,std::int32_t growth) {
    return lrc_score_host::insertArray(entries,capacity,count,allocator,at,added,itemBytes,items,growth);
}
//006E0264, the same selected-group query used by GameCameraSelection.
__declspec(naked) NativeReplaySceneStage* __fastcall gateCurrentGroupStage(NativeReplaySceneGroup*) {
    __asm {
        mov eax,dword ptr [ecx+10h]
        test eax,eax
        jl negative
        cmp eax,dword ptr [ecx+4]
        jge outside
        mov edx,1
        jmp valid
    outside:
        xor edx,edx
        jmp valid
    negative:
        xor edx,edx
    valid:
        test edx,edx
        jne present
        xor eax,eax
        ret
    present:
        mov edx,dword ptr [ecx+8]
        mov eax,dword ptr [edx+eax*4]
        ret
    }
}
void destroyCameraGroup(NativeReplaySceneGroup* group) {
    // The table is released during unwinding as well. The outer allocation
    // is freed only after successful destruction of all the stages.
    try {
        for (int i = 0; i < group->count; ++i) {
            if (auto* stage = group->entries[i]) stage->methods->release(stage);
        }
    } catch (...) {
        if (group->entries) group->allocator->methods->release(group->allocator, group->entries);
        throw;
    }
    if (group->entries) group->allocator->methods->release(group->allocator, group->entries);
    group->entries = nullptr;
    group->count = group->capacity = 0;
    group->selected = -1;
    GameFoundationBridge::Required().ReleaseAnyMemory(group);
}
#include "GameProcessCameraGateNative.inc"
void __fastcall gateDestroy(NativeCameraGateBacking* value,void*,std::uint32_t flags) {
    GameProcessCameraGate::Required().DestroyStaticMembers(value,flags);
}
__declspec(naked) void __fastcall gateUnused0C(NativeCameraGateBacking*) {
    __asm { _emit 0c3h } //actual00453994 C3; no RET-immediate-zero encoding
}
__declspec(naked) void __fastcall gateUnusedWord(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm { ret 4 } //actual004010C4
}
#define GATE_METHOD(slot,body) reinterpret_cast<decltype(NativeCameraGateMethods::slot)>(&body)
const NativeCameraGateMethods gateMethods={
    GATE_METHOD(destroy,gateDestroy),GATE_METHOD(forward04,gateForward04),
    GATE_METHOD(controller,gateController),GATE_METHOD(unused0C,gateUnused0C),
    GATE_METHOD(start,gateStart),GATE_METHOD(stop,gateStop),
    GATE_METHOD(forward18,gateForward18),GATE_METHOD(forward1C,gateForward1C),
    GATE_METHOD(forward20,gateForward20),GATE_METHOD(unused24,gateUnusedWord),
    GATE_METHOD(unused28,gateUnusedWord),GATE_METHOD(forward2C,gateForward2C),
    GATE_METHOD(forward30,gateForward30)};
#undef GATE_METHOD
void CheckTable(std::int32_t capacity,std::int32_t count,const void* entries,
    NativeScoreAllocator* allocator) {
    if(capacity<0||count<0||count>capacity||!allocator||(!entries&&(capacity||count)))
        throw std::logic_error("Invalid captured camera gate Tab");
    if(entries&&capacity!=static_cast<std::int32_t>(allocator->methods->blockSize(allocator,entries)/4))
        throw std::logic_error("Camera gate Tab capacity differs from captured allocator block");
}
void CheckStage(const NativeReplaySceneStage* value) {
    if(!value||!value->methods)throw std::logic_error("Camera gate stage has no native interface");
    //The public contract is the complete original13-slot family. The old
    //NativeReplaySceneStageMethods declaration is only its observed prefix.
    const auto* slots=reinterpret_cast<const std::uintptr_t*>(value->methods);
    for(unsigned at=0;at<13;++at)if(!slots[at])
        throw std::logic_error("Camera gate stage requires a complete native13-slot family");
}
}

struct GameProcessCameraGate::State {
    struct ExitTicket {GameProcessCameraGate* owner;};
    GameProcessFoundation& foundation;
    NativeCameraGateBacking& backing=raceVehiclePhysics.get<NativeCameraGateBacking, 0x120>();
    GameCameraSelectionServices selection;
    ExitTicket* ticket=nullptr;
    bool active=false,retired=false;
    explicit State(GameProcessFoundation& process):foundation(process),
        selection(*reinterpret_cast<NativeReplaySceneGate*>(&backing)) {}
    void Require()const {
        if(!active||retired||activeGate==nullptr
            ||&GameFoundationBridge::Required()!=&foundation.Bridge())
            throw std::logic_error("Canonical native camera gate is not active");
        if(&GameCameraSelectionServices::Required()!=&selection)
            throw std::logic_error("Camera selection does not borrow the canonical gate");
    }
    static void Exit(void* context) {
        std::unique_ptr<ExitTicket> ticket(static_cast<ExitTicket*>(context));
        if(!ticket->owner)return;
        auto& owner=*ticket->owner;
        owner.state_->ticket=nullptr;
        //The actual004A97F8 static exit only releases raw Tabs. The module
        //must already have called006E0064; no child lifetime is invented here.
        owner.DestroyStaticMembers(&owner.state_->backing,0);
    }
};

GameProcessCameraGate::GameProcessCameraGate(GameProcessFoundation& process)
    :state_(std::make_unique<State>(process)) {}
GameProcessCameraGate::~GameProcessCameraGate(){Shutdown();}
void GameProcessCameraGate::Activate() {
    auto& self=*state_;
    if(self.retired)throw std::logic_error("Canonical static camera gate was retired");
    if(self.active)return;
    if(activeGate&&activeGate!=this)throw std::logic_error("Another canonical camera gate is active");
    if(&GameFoundationBridge::Required()!=&self.foundation.Bridge())
        throw std::logic_error("Camera gate must borrow the canonical Foundation");
    //006DFF18 fields and captured Tabs. No second allocator/string manager.
    auto* strings=lrc_score_host::stringAllocator;
    self.backing.eventRecords.initialize(strings?strings:self.foundation.Bridge().RequiredStringAllocator());
    self.backing.field04=0;self.backing.field08=-1;
    self.backing.enabled0C=self.backing.enabled0D=1;
    self.backing.field10=self.backing.field14=0xffff;
    self.backing.groupRecords.initialize(self.foundation.Bridge().RequiredScoreAllocator());
    self.backing.selected=-1;self.backing.current=nullptr;self.backing.methods=&gateMethods;
    self.selection.Activate();
    try {
        auto ticket=std::make_unique<State::ExitTicket>();ticket->owner=this;
        const auto exits=self.foundation.Exits();exits.add(exits.context,&State::Exit,ticket.get());
        self.ticket=ticket.release();self.active=true;activeGate=this;
    } catch(...) {self.selection.Deactivate();self.backing.methods=nullptr;throw;}
}
bool GameProcessCameraGate::Active()const noexcept{return state_->active&&!state_->retired;}
GameProcessCameraGate& GameProcessCameraGate::Required() {
    if(!activeGate)throw std::logic_error("Native camera gate owner is not active");
    return *activeGate;
}
NativeReplaySceneGate& GameProcessCameraGate::Native(){state_->Require();return state_->selection.gate;}
NativeCameraGateBacking& GameProcessCameraGate::Backing(){state_->Require();return state_->backing;}
GameCameraSelectionServices& GameProcessCameraGate::Selection(){state_->Require();return state_->selection;}
void GameProcessCameraGate::Validate()const {
    const auto& self=*state_;self.Require();const auto& tab=self.backing.groupRecords;
    if(self.backing.methods!=&gateMethods)throw std::logic_error("Canonical camera gate interface changed");
    CheckTable(tab.capacity,tab.count,tab.entries,tab.allocator);
    const auto& events=self.backing.eventRecords;
    CheckTable(events.capacity,events.count,events.entries,events.allocator);
    if(self.backing.selected<-1||self.backing.selected>=tab.count)
        throw std::logic_error("Camera gate group selection is outside its native Tab");
    for(std::int32_t at=0;at<tab.count;++at) {
        const auto* group=tab.entries[at];
        if(!group)continue; //literal006E00C4 can append null when native allocation fails
        CheckTable(group->capacity,group->count,group->entries,group->allocator);
        if(group->selected<-1||group->selected>=group->count)
            throw std::logic_error("Camera stage selection is outside its native Tab");
        for(std::int32_t stage=0;stage<group->count;++stage)if(group->entries[stage])CheckStage(group->entries[stage]);
    }
}
NativeReplaySceneGroup* GameProcessCameraGate::CreateGroup(std::uint32_t select) {
    Validate();
    const auto& tab=state_->backing.groupRecords;
    if(tab.count>(std::numeric_limits<std::int32_t>::max()/4)-8)
        throw std::length_error("Camera group Tab byte capacity overflow");
    if(!lrc_score_host::scoreAllocator)
        throw std::logic_error("Current native camera group allocation manager is absent");
    GroupCreateFrame frame{groupCreateFrame};groupCreateFrame=&frame;
    try {
        const auto before=tab.count;
        auto* result=gateCreateGroup(&state_->backing,nullptr,select);
        if(tab.count!=before+1)throw std::bad_alloc();
        groupCreateFrame=frame.previous;return result;
    } catch(...) {
        groupCreateFrame=frame.previous;
        bool published=false;
        for(std::int32_t at=0;at<tab.count;++at)if(tab.entries[at]==frame.candidate)published=true;
        if(frame.candidate&&!published)state_->foundation.Bridge().ReleaseAnyMemory(frame.candidate);
        throw;
    }
}
void GameProcessCameraGate::AddStage(NativeReplaySceneGroup& group,NativeReplaySceneStage* stage,
    std::uint32_t select) {
    Validate();const auto& tab=state_->backing.groupRecords;bool owned=false;
    for(std::int32_t at=0;at<tab.count;++at)if(tab.entries[at]==&group)owned=true;
    if(!owned)throw std::logic_error("Camera stage group is not owned by the canonical gate");
    if(!stage){gateAddStage(&group,nullptr,nullptr,select);return;}
    CheckStage(stage);
    for(std::int32_t at=0;at<tab.count;++at)if(auto* existing=tab.entries[at])
        for(std::int32_t index=0;index<existing->count;++index)if(existing->entries[index]==stage)
            throw std::logic_error("Camera stage already has an owning group");
    if(group.count>(std::numeric_limits<std::int32_t>::max()/4)-8)
        throw std::length_error("Camera stage Tab byte capacity overflow");
    const auto before=group.count;gateAddStage(&group,nullptr,stage,select);
    if(group.count!=before+1)throw std::bad_alloc();
}
void GameProcessCameraGate::Select(std::int32_t group,std::uint32_t mask) {
    Validate();const auto& tab=state_->backing.groupRecords;
    if(group<0||group>=tab.count||!tab.entries[group])
        throw std::out_of_range("Camera group must refer to a genuine native group");
    SelectGameCamera(&state_->selection.gate,nullptr,group,mask);
}
NativeReplaySceneStage* GameProcessCameraGate::Current() {
    Validate();return CurrentGameCameraStage(&state_->selection.gate);
}
void __fastcall ClearCameraGroups(NativeCameraGateBacking* gate) {
    gate->selected = -1;
    auto& groups = gate->groupRecords;
    for (int i = 0; i < groups.count; ++i) {
        if (groups.entries[i]) destroyCameraGroup(groups.entries[i]);
    }
    groups.release();
    gate->current = nullptr;
}
void GameProcessCameraGate::Clear() {
    Validate();
    ClearCameraGroups(&state_->backing);
}
void GameProcessCameraGate::DestroyStaticMembers(NativeCameraGateBacking* backing,std::uint32_t flags) {
    auto& self=*state_;self.Require();
    if(backing!=&self.backing||flags)
        throw std::logic_error("Canonical static camera gate cannot be scalar-deleted");
    if(backing->groupRecords.count||backing->current||backing->selected!=-1)
        throw std::logic_error("Camera gate Clear must precede native static member destruction");
    //004A97F8/006DFCC4 release raw groups, then base event storage. The host
    //retires its exposed interface/header afterward to prevent a second C++
    //destructor from calling the already-released static storage.
    if(backing->groupRecords.entries)
        backing->groupRecords.allocator->methods->release(backing->groupRecords.allocator,backing->groupRecords.entries);
    if(backing->eventRecords.entries)
        backing->eventRecords.allocator->methods->release(backing->eventRecords.allocator,backing->eventRecords.entries);
    backing->groupRecords.entries=nullptr;backing->groupRecords.count=backing->groupRecords.capacity=0;
    backing->eventRecords.entries=nullptr;backing->eventRecords.count=backing->eventRecords.capacity=0;
    backing->methods=nullptr;self.selection.Deactivate();self.active=false;self.retired=true;
    if(self.ticket){self.ticket->owner=nullptr;self.ticket=nullptr;}
    if(activeGate==this)activeGate=nullptr;
}
void GameProcessCameraGate::Shutdown() {
    if(!state_->active||state_->retired)return;
    Clear();DestroyStaticMembers(&state_->backing,0);
}

// Original thiscall ECX is the native gate/group, not the C++ service object.
// The lifted race camera builder must use these adapters instead of mapping
// its calls directly to GameProcessCameraGate member functions.
extern "C" NativeReplaySceneGroup* __fastcall lrcCameraGateCreateGroup(
    NativeCameraGateBacking* backing,void*,std::uint32_t select) { //006E00C4
    auto& owner=GameProcessCameraGate::Required();
    if(backing!=&owner.Backing())
        throw std::logic_error("Native camera group creation requires the canonical gate backing");
    return owner.CreateGroup(select);
}
extern "C" void __fastcall lrcCameraGateAddStage(NativeReplaySceneGroup* group,
    void*,NativeReplaySceneStage* stage,std::uint32_t select) { //006E02AC
    if(!group)throw std::invalid_argument("Native camera stage insertion requires a group");
    GameProcessCameraGate::Required().AddStage(*group,stage,select);
}
}
