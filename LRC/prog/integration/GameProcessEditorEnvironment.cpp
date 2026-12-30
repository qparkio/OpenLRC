#include "GameProcessEditorEnvironment.h"
#include "GameProcessFoundation.h"
#include "game/ScoreAffineTransform.h"
#include "GameEditorEnvironmentRuntime.h"
#include <cstring>
#include <new>
#include <stdexcept>
#include <unordered_set>

namespace lrc::game {
namespace {
GameProcessEditorEnvironment* activeEditorEnvironment=nullptr;
template<class T> void copyWords(T& destination,const T& source) noexcept {
    std::memcpy(&destination,&source,sizeof(T));
}
}
void NativePhysicalSceneEnvironmentState::SetPositionAndInverse(NativeScoreVector position) const {
    if (!controller) {
        defaultPosition = position;
        return;
    }
    controller->position = position;
    auto* translation = controller->transform.columns + 9;
    translation[0] = position.x;
    translation[1] = position.y;
    translation[2] = position.z;
    controller->inverse = InverseCameraTransform(controller->transform);
}

struct GameProcessEditorEnvironment::State {
    GameProcessFoundation& foundation;
    NativeEditorEnvironmentDefaults defaults{}; //five verified zero BSS words
    NativeGameEditorEnvironment* controller=nullptr; //canonical009a1ed4 BSS
    std::unordered_set<NativeGameEditorEnvironment*> prepared;
    std::unordered_set<NativeGameEditorEnvironment*> retiredBodies;
    bool active=false,retired=false;
    explicit State(GameProcessFoundation& f):foundation(f) {}
    void Check() const {
        if(!active||retired)throw std::logic_error("Editor environment DATA cell owner is not active");
    }
    void CheckUnpublished() const {
        if(controller)throw std::logic_error("Editor environment DATA owner cannot release a published native controller");
    }
    void Initialize(NativeGameEditorEnvironment& value) {
        //006f8834 numerical/storage prefix. Missing real7/2-slot dispatch writes
        //are held explicitly; neither this nor its helper is a callable object.
        //No memset of inverse+04/transform+34 or padding+dd is permitted.
        value.methods=nullptr;
        std::memset(&value.identityAffine,0,sizeof value.identityAffine);
        value.identityAffine.columns[0]=1.0f;
        value.identityAffine.columns[4]=1.0f;
        value.identityAffine.columns[8]=1.0f;
        copyWords(value.horizontalAngle,defaults.horizontalAngle);
        copyWords(value.verticalAngle,defaults.verticalAngle);
        value.words64[0]=value.words64[1]=0;
        value.markerPhase = 0;
        value.rollAngle = 0;
        copyWords(value.previousPosition,defaults.position);
        copyWords(value.position,defaults.position);
        value.flyVelocity = {};
        value.zoom=1.0f;
        std::memset(value.flyKeys,0,sizeof value.flyKeys);
        //Original current temporary slot009b6a38 is reloaded here. The named
        //manager5 slot(+3c) is different. The allocation's captured manager
        //header is used by007a792c at destruction, not the current manager.
        auto* allocator=foundation.Bridge().TemporaryAllocator();
        if(!allocator)throw std::logic_error("Editor callback allocation requires canonical temporary slot009b6a38");
        auto* callback=static_cast<NativeGameEditorRenderCallback*>(allocator->methods->allocate(allocator,8));
        if(callback) {
            callback->methods=nullptr; //unpublished DATA, original token00a01b1c above
            callback->environment=&value;
        }
        value.renderCallback=callback; //native retains null on allocation failure
        value.fieldE0=nullptr;
    }
    void DestroyData(NativeGameEditorEnvironment& value) {
        //006f1994: restore primary dispatch (held here), free/clear helper,
        //then persist the five raw words. No virtual helper destructor or refs.
        value.methods=nullptr;
        if(value.renderCallback) {
            foundation.Bridge().ReleaseAnyMemory(value.renderCallback);
            value.renderCallback=nullptr;
        }
        copyWords(defaults.horizontalAngle,value.horizontalAngle);
        copyWords(defaults.verticalAngle,value.verticalAngle);
        copyWords(defaults.position,value.position);
    }
};
GameProcessEditorEnvironment::GameProcessEditorEnvironment(GameProcessFoundation& foundation)
    :state_(std::make_unique<State>(foundation)) {}
GameProcessEditorEnvironment::~GameProcessEditorEnvironment() {
    runtime_.reset(); //full006f4b60 while the sole cells/allocator still exist
    for(auto* value:state_->prepared) {
        if(!state_->retiredBodies.count(value))state_->DestroyData(*value);
        state_->foundation.Bridge().ReleaseAnyMemory(value);
    }
    if(activeEditorEnvironment==this)activeEditorEnvironment=nullptr;
}
void GameProcessEditorEnvironment::ActivateBindings() {
    if(state_->retired)throw std::logic_error("Editor environment DATA owner has been retired");
    if(activeEditorEnvironment&&activeEditorEnvironment!=this)
        throw std::logic_error("Another canonical editor environment cell owner is active");
    state_->active=true;activeEditorEnvironment=this;
}
void GameProcessEditorEnvironment::Shutdown() {
    if(state_->retired)return;
    if(runtime_)runtime_->Shutdown();
    state_->CheckUnpublished();
    for(auto* value:state_->prepared) {
        if(!state_->retiredBodies.count(value))state_->DestroyData(*value);
        state_->foundation.Bridge().ReleaseAnyMemory(value);
    }
    state_->prepared.clear();state_->retired=true;state_->active=false;
    if(activeEditorEnvironment==this)activeEditorEnvironment=nullptr;
}
NativePhysicalSceneEnvironmentState GameProcessEditorEnvironment::CameraState() {
    state_->Check();return {state_->controller,state_->defaults.position};
}
NativeEditorEnvironmentDefaults& GameProcessEditorEnvironment::Defaults(){state_->Check();return state_->defaults;}
GameProcessFoundation& GameProcessEditorEnvironment::Foundation() noexcept {return state_->foundation;}
void GameProcessEditorEnvironment::InitializeControllerData(NativeGameEditorEnvironment& value) {
    state_->Check();state_->CheckUnpublished();
    if(state_->prepared.find(&value)!=state_->prepared.end())
        throw std::logic_error("Editor controller DATA record is already initialized");
    //Host exception safety only: the native normal path writes this after the
    //temporary allocation, and a successful result is identical at this offset.
    value.renderCallback=nullptr;
    try { state_->Initialize(value);state_->prepared.insert(&value); }
    catch (...) {
        if(value.renderCallback) {
            state_->foundation.Bridge().ReleaseAnyMemory(value.renderCallback);
            value.renderCallback=nullptr;
        }
        throw;
    }
}
NativeGameEditorEnvironment* GameProcessEditorEnvironment::PrepareControllerData() {
    state_->Check();state_->CheckUnpublished();
    auto* allocator=state_->foundation.Bridge().RequiredManager2Allocator();
    auto* value=static_cast<NativeGameEditorEnvironment*>(allocator->methods->allocate(allocator,0xe8));
    if(!value)return nullptr; //original allocation policy; no invented record
    try { InitializeControllerData(*value); }
    catch (...) {
        state_->foundation.Bridge().ReleaseAnyMemory(value);throw;
    }
    return value;
}
void GameProcessEditorEnvironment::DestroyPreparedControllerData(NativeGameEditorEnvironment* value) {
    state_->Check();state_->CheckUnpublished();
    const auto found=state_->prepared.find(value);
    if(found==state_->prepared.end())throw std::logic_error("Editor controller DATA does not belong to this owner");
    DestroyNativeController(value,1);
}
void GameProcessEditorEnvironment::DestroyNativeController(NativeGameEditorEnvironment* value,std::uint32_t flags) {
    state_->Check();
    const auto found=state_->prepared.find(value);
    if(found==state_->prepared.end())throw std::logic_error("Editor controller destructor has no owning allocation");
    if(!state_->retiredBodies.count(value)) {
        const auto* table=value->methods;
        state_->DestroyData(*value); //006f1994 body,callback then five default words
        value->methods=table; //original body restores its genuine table
        state_->retiredBodies.insert(value);
    }
    if(flags&1u) {
        state_->foundation.Bridge().ReleaseAnyMemory(value);
        state_->prepared.erase(found);state_->retiredBodies.erase(value);
    }
}
void GameProcessEditorEnvironment::ComposeRuntime(NativeEditorEnvironmentRuntimeBindings bindings) {
    state_->Check();
    if(runtime_)throw std::logic_error("Editor environment runtime is already composed");
    runtime_=std::make_unique<GameEditorEnvironmentRuntime>(*this,bindings);
}
GameEditorEnvironmentRuntime& GameProcessEditorEnvironment::Runtime() {
    state_->Check();if(!runtime_)throw std::logic_error("Full native EditorEnvironment runtime is not composed");
    return *runtime_;
}
GameProcessEditorEnvironment& GameProcessEditorEnvironment::Required() {
    if(!activeEditorEnvironment)throw std::logic_error("Canonical editor environment owner is not active");
    return *activeEditorEnvironment;
}
bool GameProcessEditorEnvironment::OwnsPreparedController(const NativeGameEditorEnvironment* value)const noexcept {
    return state_->prepared.find(const_cast<NativeGameEditorEnvironment*>(value))!=state_->prepared.end();
}
std::uint32_t GameProcessEditorEnvironment::PreparedControllerCount()const noexcept {
    return static_cast<std::uint32_t>(state_->prepared.size());
}
}
