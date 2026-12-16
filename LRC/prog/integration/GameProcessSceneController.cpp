#include "GameProcessSceneController.h"
#include "GameApplicationWorld.h"
#include "game/GameTrackStorage.h"
#include <algorithm>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <stdexcept>
#include <unordered_map>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include "LrcLog.h"

namespace lrc::game {
namespace {
std::unordered_map<NativeProcessSceneController*,GameProcessSceneController*> controllers;
std::unordered_map<NativeProcessSceneLoadingJob*,void*> jobs;
//009a1ae8 is process-resident in the original. It is NOT a worker thread or
//a second async/APC pool. Native has no ConvertFiberToThread teardown here.
void* mainFiber009A1AE8=nullptr;
std::uint32_t mainFiberThread=0;

GameProcessSceneController& Owner(NativeProcessSceneController* value) {
    const auto at=controllers.find(value);
    if(at==controllers.end())throw std::logic_error("Scene controller pointer is not an owned native0x34 record");
    return *at->second;
}
void __fastcall DestroyController(NativeProcessSceneController* value,void*) {
    if(value)Owner(value).Shutdown(); //006d2864 calls scalar dtor with bit0=1
}
void __fastcall UpdateController(NativeProcessSceneController* value,void*) {Owner(value).Update();}
std::int32_t __fastcall RequestSync(NativeProcessSceneController* value,void*,const char* name) {
    return Owner(value).RequestSynchronous(name);
}
void __fastcall ReleaseName(NativeProcessSceneController* value,void*,const char* name) {Owner(value).ReleaseByName(name);}
void __fastcall ClearController(NativeProcessSceneController* value,void*) {Owner(value).Clear();}
const NativeProcessSceneControllerMethods fullMethods{
    reinterpret_cast<decltype(fullMethods.destroy)>(&DestroyController),
    reinterpret_cast<decltype(fullMethods.bindWorld)>(&BindSceneControllerWorldData),
    reinterpret_cast<decltype(fullMethods.update)>(&UpdateController),
    reinterpret_cast<decltype(fullMethods.requestSynchronous)>(&RequestSync),
    reinterpret_cast<decltype(fullMethods.requestAsynchronous)>(&EnqueueSceneControllerData),
    reinterpret_cast<decltype(fullMethods.releaseName)>(&ReleaseName),
    reinterpret_cast<decltype(fullMethods.clear)>(&ClearController),
    reinterpret_cast<decltype(fullMethods.requested)>(&SceneControllerRequestedData),
    reinterpret_cast<decltype(fullMethods.ready)>(&SceneControllerReadyData),
    reinterpret_cast<decltype(fullMethods.setContext)>(&BindSceneControllerContextData),
    reinterpret_cast<decltype(fullMethods.context)>(&SceneControllerContextData)
};

const char* Text(const NativeScoreString& name) noexcept {return track_storage::Text(name);}
bool HasName(const NativeScoreString& name) noexcept {return name.count>1;}
void AddDebt(NativeProcessSceneLoadingJob& job,std::int32_t elapsed) noexcept {
    //Original32-bit ADD wraps; signed C++ overflow is not used as an oracle.
    job.debtMicroseconds=static_cast<std::int32_t>(
        static_cast<std::uint32_t>(job.debtMicroseconds)+static_cast<std::uint32_t>(elapsed));
}
}

struct GameProcessSceneController::State {
    struct ProviderAdapter final:streaming::ConfigurationProvider {
        GameProcessSceneController& owner;
        explicit ProviderAdapter(GameProcessSceneController& value):owner(value) {}
        void PrepareNamedResources() override {owner.Clear();}
        std::int32_t RequestSynchronous(const char* name) override {return owner.RequestSynchronous(name);}
        std::int32_t RequestAsynchronous(const char* name) override {return owner.EnqueueAsync(name);}
        void ReleaseByName(const char* name) override {owner.ReleaseByName(name);}
        bool IsRequested(std::int32_t handle) override {return owner.IsRequested(handle);}
        bool IsReady(std::int32_t handle) override {return owner.IsReady(handle);}
        void BindResourceContext(const void* context) override {
            if(!context)throw std::invalid_argument("Scene provider context requires the address of two words");
            owner.BindResourceContext(*static_cast<const NativeSceneFlareTextureMap*>(context));
        }
    } provider;
    struct SavedCallbacks {
        void* context;
        void (*source)(void*,const char*,std::int32_t);
        void (*wait)(void*,std::int32_t);
    } saved{};
    GameProcessSceneController& host;
    GameProcessFoundation& foundation;
    GameVideoClockServices& clock;
    resources::ResourceLoadingRuntime& loading;
    GameSceneControllerBinaryDumpBackend* backend=nullptr;
    NativeProcessSceneController* data=nullptr;
    std::uint32_t thread=0;
    bool retired=false,loadingStarted=false,firstSuspended=false,callbacksInstalled=false;
    std::exception_ptr jobFailure;

    State(GameProcessSceneController& owner,GameProcessFoundation& f,
        GameVideoClockServices& videoClock,resources::ResourceLoadingRuntime& callbacks)
        :provider(owner),host(owner),foundation(f),clock(videoClock),loading(callbacks) {}
    void RequireCold() const {
        if(!data||retired)throw std::logic_error("Native scene controller cold storage is unavailable");
        if(thread!=::GetCurrentThreadId())throw std::logic_error("Scene controller and fibers require their initiating thread");
        if(&GameFoundationBridge::Required()!=&foundation.Bridge()||&GameVideoClockServices::Required()!=&clock)
            throw std::logic_error("Scene controller requires its canonical Foundation/video-clock owners");
    }
    void RequireBackend() const {
        RequireCold();
        if(!backend||data->methods!=&fullMethods)
            throw std::logic_error("Complete DBLD backend is required before publishing or advancing the scene controller");
        backend->ValidateBorrowedOwners(foundation,clock,loading);
        if(data->world&&(!data->world->methods||!data->world->methods->removeScene||!data->world->methods->environmentScalar))
            throw std::logic_error("Scene controller requires the real World removeScene/environmentScalar callbacks");
    }
    std::int32_t Find(const char* name) const {
        if(!name)throw std::invalid_argument("A native scene resource name must be a non-null string");
        for(std::int32_t at=0;at<data->records.count;++at)
            if(::_stricmp(Text(data->records.entries[at].name),name)==0)return at; //007ce5cd
        return -1;
    }
    std::int32_t AppendRecord() {
        auto& table=data->records;
        const auto at=table.count;
        if(at==std::numeric_limits<std::int32_t>::max())throw std::overflow_error("Scene controller record count overflow");
        const auto required=at+1;
        if(table.capacity>=required){table.count=required;return at;}
        const auto requested=std::max<std::int64_t>(required,static_cast<std::int64_t>(table.capacity)+8);
        if(requested>std::numeric_limits<std::int32_t>::max()/sizeof(NativeProcessSceneControllerEntry))
            throw std::overflow_error("Scene controller record byte count overflow");
        auto* previous=table.entries;
        const auto fits=table.allocator->methods->hasCapacity(table.allocator,previous,
            static_cast<std::uint32_t>(requested*sizeof(NativeProcessSceneControllerEntry)));
        const auto bytes=table.allocator->methods->blockSize(table.allocator,previous);
        if(fits) {
            //006d349f..34b7 literally stores AL(1) in the unreachable BOOL
            //capacity branch. Keep the allocation if host metadata enters it.
            if(!previous||bytes/sizeof(NativeProcessSceneControllerEntry)<static_cast<std::uint32_t>(required))
                throw std::logic_error("Native scene record allocator capacity is inconsistent");
            table.entries=previous;table.capacity=bytes/sizeof(NativeProcessSceneControllerEntry);table.count=required;
            return at;
        }
        const auto inserted=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity,&table.count,table.allocator,at,1,sizeof(NativeProcessSceneControllerEntry),nullptr,8);
        if(inserted<0)throw std::bad_alloc();
        return inserted;
    }
    std::int32_t AllocateName(const char* name) {
        auto at=Find(name);
        if(at!=-1)return at;
        for(at=0;at<data->records.count;++at)
            if(!data->records.entries[at].binaryDump&&!HasName(data->records.entries[at].name))break;
        if(at==data->records.count) {
            at=AppendRecord();
            auto& row=data->records.entries[at];
            track_storage::Initialize(row.name,true);row.binaryDump=nullptr;
        }
        auto& row=data->records.entries[at];
        lrc_score_host::assignString(&row.name,name);
        if(row.name.count!=static_cast<std::int32_t>(std::strlen(name)+1)||!row.name.characters)
            throw std::bad_alloc();
        row.binaryDump=nullptr;
        return at;
    }
    void RestoreCallbacks() noexcept {
        if(!callbacksInstalled)return;
        loading.callbackContext=saved.context;loading.source=saved.source;loading.wait=saved.wait;
        callbacksInstalled=false;
    }
    void InstallCallbacks() {
        if(callbacksInstalled)throw std::logic_error("Scene loading callbacks cannot nest on the same native job");
        saved={loading.callbackContext,loading.source,loading.wait};
        loading.callbackContext=this;loading.source=&SourceRuntime;loading.wait=&WaitRuntime;
        callbacksInstalled=true;
    }
    static State& JobOwner(NativeProcessSceneLoadingJob* job) {
        const auto at=jobs.find(job);
        if(at==jobs.end())throw std::logic_error("Scene progress callback is not an owned native job");
        auto& self=*static_cast<State*>(at->second);
        self.RequireCold();
        if(self.data->job!=job||job->controller!=self.data)
            throw std::logic_error("Native scene job lost its controller ownership");
        return self;
    }
    void YieldToMain(NativeProcessSceneLoadingJob& job) {
        if(::GetCurrentFiber()!=job.fiber)
            throw std::logic_error("Scene loading progress cannot yield from a different fiber");
        RestoreCallbacks(); //0068e1ac(null); restore borrowed host callback fields
        ::SwitchToFiber(job.mainFiber);
    }
    static std::int32_t __fastcall Source(NativeProcessSceneLoadingJob* job,void*,const char*,std::int32_t) {
        auto& self=JobOwner(job);
        const auto elapsed=GameVideoElapsedMicroseconds(job->referenceTicks);
        constexpr int budget=5000;
        if(elapsed>=budget){AddDebt(*job,elapsed);self.YieldToMain(*job);}
        return 1; //006d2810 ignores source/line and always returns1
    }
    static void __fastcall Wait(NativeProcessSceneLoadingJob* job,void*,std::int32_t) {
        auto& self=JobOwner(job);
        AddDebt(*job,GameVideoElapsedMicroseconds(job->referenceTicks));
        self.YieldToMain(*job); //006d2840 ignores ms; no substitute SleepEx here
    }
    static void SourceRuntime(void* context,const char* file,std::int32_t line) {
        auto& self=*static_cast<State*>(context);Source(self.data->job,nullptr,file,line);
    }
    static void WaitRuntime(void* context,std::int32_t ms) {
        auto& self=*static_cast<State*>(context);Wait(self.data->job,nullptr,ms);
    }
    static const NativeProcessSceneLoadingJobMethods& JobMethods() {
        static const NativeProcessSceneLoadingJobMethods methods{
            reinterpret_cast<decltype(methods.source)>(&Source),
            reinterpret_cast<decltype(methods.wait)>(&Wait)};
        return methods;
    }
    static void __stdcall FiberEntry(void* context) { //006d2c1c,RET4
        auto* job=static_cast<NativeProcessSceneLoadingJob*>(context);
        auto& self=JobOwner(job);
        self.firstSuspended=true;
        //Original first callback yields BEFORE accessing the name or DBLD.
        ::SwitchToFiber(job->mainFiber);
        try {
            self.RequireBackend();
            self.loadingStarted=true;
            const auto id=job->resourceId;
            if(id<0||id>=self.data->records.count)throw std::logic_error("Native scene job has an invalid resource index");
            void* dump=self.backend->Load(Text(self.data->records.entries[id].name),
                self.data->world,self.data->textures,id,job);
            self.YieldToMain(*job); //native yields after Load BEFORE storing the result
            self.data->records.entries[id].binaryDump=dump;
        } catch(...) {
            //A C++ exception cannot cross SwitchToFiber stacks. Preserve it on
            //the host, complete only the infrastructure task, then rethrow on
            //the initiating stack. No failed DBLD is marked ready.
            self.jobFailure=std::current_exception();
        }
        self.RestoreCallbacks();
        job->resourceId=-1;
        ::SwitchToFiber(job->mainFiber);
        //A completed job must be deleted, never resumed past its final yield.
        std::terminate();
    }
    void SwitchJob() {
        auto* job=data->job;
        if(!job||!job->fiber||job->resourceId==-1)
            throw std::logic_error("Cannot switch to an absent/completed native scene job");
        if(::GetCurrentFiber()!=job->mainFiber)
            throw std::logic_error("Scene loading jobs can resume only from their captured main fiber");
        InstallCallbacks();
        ::SwitchToFiber(job->fiber);
        //The original source/wait/final yield resets default callbacks. The
        //initial pre-Load suspension alone leaves the native job installed.
        //Restore that borrowed host state too: cold inspection must not leave
        //a callback that could SwitchToFiber(main) while already on main.
        RestoreCallbacks();
    }
    void DeleteJob() {
        auto* job=data->job;if(!job)return;
        RestoreCallbacks();
        if(job->fiber)::DeleteFiber(job->fiber);
        jobs.erase(job);data->job=nullptr;
        foundation.Bridge().ReleaseAnyMemory(job); //original007a792c
        loadingStarted=firstSuspended=false;
    }
    bool CreateJob() {
        if(data->job)return true;
        if(data->queue.count==0)return false;
        if(!mainFiber009A1AE8) {
            mainFiber009A1AE8=::ConvertThreadToFiber(nullptr); //00753c34 is NOT Ex
            if(!mainFiber009A1AE8)return false;
            mainFiberThread=thread;
        }
        if(mainFiberThread!=thread||::GetCurrentFiber()!=mainFiber009A1AE8)
            throw std::logic_error("Canonical scene main fiber belongs to a different thread/fiber");
        auto* allocator=foundation.Bridge().TemporaryAllocator(); //direct009b6a38
        if(!allocator)throw std::logic_error("Native scene loading job requires the real temporary allocator");
        auto* job=static_cast<NativeProcessSceneLoadingJob*>(allocator->methods->allocate(allocator,0x28));
        if(!job)throw std::bad_alloc();
        job->methods=&JobMethods();job->referenceTicks=0;job->debtMicroseconds=0;
        job->fiber=nullptr;job->mainFiber=mainFiber009A1AE8;job->controller=data;
        job->resourceId=data->queue.entries[0];
        //+04/+24 remain native untouched allocation words.
        data->job=job;loadingStarted=firstSuspended=false;jobFailure=nullptr;
        try {jobs.emplace(job,this);}
        catch(...){data->job=nullptr;foundation.Bridge().ReleaseAnyMemory(job);throw;}
        job->fiber=::CreateFiberEx(0x2000,0x100000,FIBER_FLAG_FLOAT_SWITCH,&FiberEntry,job);
        if(!job->fiber){DeleteJob();return false;}
        return true;
    }
    void TickJob() {
        auto& job=*data->job;
        const auto debt=std::min<std::int32_t>(job.debtMicroseconds,80000);
        if(debt>6000)job.debtMicroseconds=debt-6000;
        else {
            job.debtMicroseconds=0;job.referenceTicks=GameVideoReferenceTicks();
            SwitchJob();
        }
    }
    void FinishJob(bool removeQueue) {
        auto failure=jobFailure;
        DeleteJob();jobFailure=nullptr;
        if(removeQueue&&data->queue.count>0)data->queue.erase(0);
        if(failure)std::rethrow_exception(failure);
    }
    void DrainJob() {
        if(!data->job)return;
        if(!loadingStarted&&firstSuspended&&!backend) {
            //Named cold stage: no resource or OS buffer was borrowed. Delete
            //the never-started Load stack rather than fabricate a backend.
            DeleteJob();return;
        }
        RequireBackend();
        while(data->job->resourceId!=-1)TickJob();
        FinishJob(false);
    }
    void LoadSynchronously(std::int32_t id) {
        if(id<0||id>=data->records.count||data->records.entries[id].binaryDump)return;
        auto* dump=backend->Load(Text(data->records.entries[id].name),data->world,data->textures,id,nullptr);
        data->records.entries[id].binaryDump=dump;
    }
};

GameProcessSceneController::GameProcessSceneController(GameProcessFoundation& f,
    GameVideoClockServices& clock,resources::ResourceLoadingRuntime& loading)
    :state_(std::make_unique<State>(*this,f,clock,loading)) {}
GameProcessSceneController::~GameProcessSceneController() {
    try {Shutdown();}
    catch(...) {
        //Do not delete a fiber that may still borrow real backend/APC buffers.
        //Retire externally callable identity while retaining that storage.
        if(state_->data)controllers.erase(state_->data);
        (void)state_.release();
    }
}
void GameProcessSceneController::PrepareColdStorage() {
    auto& s=*state_;
    if(s.retired)throw std::logic_error("Cannot reactivate a retired scene controller owner");
    if(s.data){s.RequireCold();return;}
    if(&GameFoundationBridge::Required()!=&s.foundation.Bridge()||&GameVideoClockServices::Required()!=&s.clock)
        throw std::logic_error("Scene controller needs its existing Foundation and video clock");
    CalibrateGameVideoClock(); //same native00702b98,shared clock/RNG
    auto* allocator=s.foundation.Bridge().Manager2Allocator();
    if(!allocator)throw std::logic_error("Native scene controller requires the current Manager2 allocator");
    auto* data=static_cast<NativeProcessSceneController*>(allocator->methods->allocate(allocator,0x34));
    if(!data)throw std::bad_alloc();
    try {
        data->methods=nullptr;
        data->records.initialize(s.foundation.Bridge().RequiredScoreAllocator());
        data->queue.initialize(s.foundation.Bridge().RequiredDefaultAllocator());
        data->textures={nullptr,0};data->world=nullptr;data->job=nullptr;
        controllers.emplace(data,this);
    }catch(...){s.foundation.Bridge().ReleaseAnyMemory(data);throw;}
    s.thread=::GetCurrentThreadId();s.data=data;
}
void GameProcessSceneController::BindWorld(NativeGameApplicationWorldIdentity* world) {
    state_->RequireCold();state_->data->world=world;
}
void GameProcessSceneController::BindResourceContext(const NativeSceneFlareTextureMap& textures) {
    state_->RequireCold();state_->data->textures=textures; //original two-word copy
}
std::int32_t GameProcessSceneController::EnqueueAsync(const char* name) {
    auto& s=*state_;s.RequireCold();
    const auto existing=s.Find(name);if(existing!=-1)return existing;
    const auto id=s.AllocateName(name);
    if(s.data->queue.append(id)<0)throw std::bad_alloc();
    return id;
}
bool GameProcessSceneController::IsRequested(std::int32_t id) const {
    auto& s=*state_;s.RequireCold();
    return id>=0&&id<s.data->records.count&&
        (s.data->records.entries[id].binaryDump||HasName(s.data->records.entries[id].name));
}
bool GameProcessSceneController::IsReady(std::int32_t id) const {
    auto& s=*state_;s.RequireCold();
    return id>=0&&id<s.data->records.count&&s.data->records.entries[id].binaryDump;
}
const NativeProcessSceneController& GameProcessSceneController::ColdData() const {
    state_->RequireCold();return *state_->data;
}
bool GameProcessSceneController::PrepareFirstJobSuspension() {
    auto& s=*state_;s.RequireCold();
    if(s.data->job)return true;
    if(!s.CreateJob())return false;
    s.data->job->referenceTicks=GameVideoReferenceTicks();
    s.SwitchJob(); //the actual initial SwitchToFiber(main),no DBLD yet
    return s.firstSuspended&&!s.loadingStarted;
}
bool GameProcessSceneController::JobLoadStarted() const noexcept {return state_->loadingStarted;}
void GameProcessSceneController::CompleteWithBackend(GameSceneControllerBinaryDumpBackend& backend) {
    auto& s=*state_;s.RequireCold();
    if(s.backend&&s.backend!=&backend)throw std::logic_error("A complete scene backend cannot be replaced while borrowed");
    backend.ValidateBorrowedOwners(s.foundation,s.clock,s.loading);
    if(s.data->world&&(!s.data->world->methods||!s.data->world->methods->removeScene||!s.data->world->methods->environmentScalar))
        throw std::logic_error("Complete scene controller requires real World callbacks");
    //Only after mandatory validation succeeds are all11 actual methods exposed.
    s.backend=&backend;s.data->methods=&fullMethods;
}
bool GameProcessSceneController::BackendBound() const noexcept {return state_->backend&&state_->data;}
NativeProcessSceneController& GameProcessSceneController::Native() {state_->RequireBackend();return *state_->data;}
streaming::ConfigurationProvider& GameProcessSceneController::Provider() {state_->RequireBackend();return state_->provider;}
void GameProcessSceneController::Update() {
    auto& s=*state_;s.RequireBackend();
    if(s.data->queue.count==0)return;
    if(!s.data->job) {
        if(s.data->queue.count>1&&s.data->world) {
            std::int32_t nearest=0;
            float distance=s.data->world->methods->environmentScalar(s.data->world,s.data->queue.entries[0]);
            for(std::int32_t at=1;at<s.data->queue.count;++at) {
                const auto value=s.data->world->methods->environmentScalar(s.data->world,s.data->queue.entries[at]);
                if(value<distance){distance=value;nearest=at;}
            }
            if(nearest)std::swap(s.data->queue.entries[0],s.data->queue.entries[nearest]);
        }
        if(!s.CreateJob()) {
            s.LoadSynchronously(s.data->queue.entries[0]);s.data->queue.erase(0);return;
        }
    }
    s.TickJob();
    if(s.data->job->resourceId==-1)s.FinishJob(true);
}
std::int32_t GameProcessSceneController::RequestSynchronous(const char* name) {
    auto& s=*state_;s.RequireBackend();
    if(s.data->queue.count&&s.data->job)s.DrainJob(); //native leaves queue entry
    const auto existing=s.Find(name);if(existing!=-1)return existing;
    const auto id=s.AllocateName(name);s.LoadSynchronously(id);return id;
}
void GameProcessSceneController::ReleaseByName(const char* name) {
    auto& s=*state_;s.RequireBackend();const auto id=s.Find(name);if(id==-1)return;
    //A yielded Load still borrows this name/ID and may publish its scene or
    //store the resulting DBLD after returning to its fiber. Clearing the row
    //now permits another request to reuse the ID, leaving two live scenes
    //under one World registry key. Finish ONLY this row's in-flight job before
    //removing its publications; unrelated background loads remain suspended.
    //Also covers the native post-Load yield before row.binaryDump is stored.
    if(s.data->job&&s.data->job->resourceId==id) {
        LrcLog("[SCENE_RELEASE_DRAIN] id=%d name='%s'\n",id,Text(s.data->records.entries[id].name));
        s.DrainJob();
    }
    //006d3024..3086 removes matching pending indices BACKWARD except index0;
    //index0 is separately removed only when no active job is borrowing it.
    for(std::int32_t at=s.data->queue.count-1;at>0;--at)
        if(s.data->queue.entries[at]==id)s.data->queue.erase(at);
    if(!s.data->job&&s.data->queue.count&&s.data->queue.entries[0]==id)s.data->queue.erase(0);
    const auto reference=GameVideoReferenceTicks();
    if(s.data->world)s.data->world->methods->removeScene(s.data->world,id);
    auto& row=s.data->records.entries[id];
    s.backend->Release(row.binaryDump,0); //original calls release even for null
    (void)GameVideoElapsedMicroseconds(reference);
    lrc_score_host::assignString(&row.name,"");row.binaryDump=nullptr;
}
void GameProcessSceneController::Clear() {
    auto& s=*state_;s.RequireCold();
    s.data->queue.count=0; //before draining the actual job,as006d2e54
    s.DrainJob();
    for(std::int32_t at=s.data->records.count-1;at>=0;--at) {
        auto& row=s.data->records.entries[at];
        if(row.binaryDump) {
            s.RequireBackend();
            if(s.data->world)s.data->world->methods->removeScene(s.data->world,at);
            s.backend->Release(row.binaryDump,0);row.binaryDump=nullptr;
        }
    }
    for(std::int32_t at=0;at<s.data->records.count;++at) {
        auto& row=s.data->records.entries[at];track_storage::Release(row.name);
        row.name={0,0,nullptr,row.name.allocator};row.binaryDump=nullptr;
    }
    s.data->records.count=0;s.RestoreCallbacks();
}
void GameProcessSceneController::Shutdown() {
    auto& s=*state_;if(s.retired)return;
    if(s.data) {
        Clear();s.data->world=nullptr;s.data->methods=nullptr;
        s.data->queue.release();s.data->records.release();
        controllers.erase(s.data);s.foundation.Bridge().ReleaseAnyMemory(s.data);s.data=nullptr;
    }
    s.backend=nullptr;s.retired=true;
}
void __fastcall BindSceneControllerWorldData(NativeProcessSceneController* value,void*,NativeGameApplicationWorldIdentity* world) {
    Owner(value).BindWorld(world);
}
void __fastcall BindSceneControllerContextData(NativeProcessSceneController* value,void*,const NativeSceneFlareTextureMap* context) {
    if(!context)throw std::invalid_argument("Native resource context setter requires two readable words");
    Owner(value).BindResourceContext(*context);
}
std::uint32_t __fastcall SceneControllerRequestedData(NativeProcessSceneController* value,void*,std::int32_t id) {
    return Owner(value).IsRequested(id)?1u:0u;
}
std::uint32_t __fastcall SceneControllerReadyData(NativeProcessSceneController* value,void*,std::int32_t id) {
    return Owner(value).IsReady(id)?1u:0u;
}
NativeSceneFlareTextureMap* __fastcall SceneControllerContextData(NativeProcessSceneController* value,void*) {
    return &const_cast<NativeProcessSceneController&>(Owner(value).ColdData()).textures;
}
std::int32_t __fastcall EnqueueSceneControllerData(NativeProcessSceneController* value,void*,const char* name) {
    return Owner(value).EnqueueAsync(name);
}
}
