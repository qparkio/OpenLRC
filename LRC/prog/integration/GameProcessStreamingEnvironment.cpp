#include "GameProcessStreamingEnvironment.h"
#include "GameProcessFoundation.h"
#include <stdexcept>
#include <cstdio>

namespace lrc::game {
namespace {
double DistanceSquared(const streaming::Position& a,const streaming::Position& b) {
    const double x=double(a.x)-b.x,y=double(a.y)-b.y,z=double(a.z)-b.z;
    return (x*x+y*y)+z*z;
}
std::uint32_t Identity(const NativeStreamingEnvironmentListenerData* listener) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(listener));
}
[[noreturn]]void Fail(const char* reason) {
    throw std::logic_error(std::string("Original live streaming Environment: ")+reason);
}
}

struct GameProcessStreamingEnvironment::State {
    static State* canonical;
    static GameProcessStreamingEnvironment* canonicalOuter;
    GameProcessFoundation& foundation;
    GameProcessStreamingEnvironmentData& storage;
    GameProcessSceneController& controller;
    NativeStreamingEnvironmentData* data=nullptr;
    //Original006A39CC's lazily captured Default Tab009A1548. This one process
    //runtime retains capacity across callbacks/configurations. Host Shutdown
    //reclaims it while the captured allocator is live instead of CRT exit.
    ScoreNativeTable<std::int32_t> pendingUnloads{};
    bool pendingInitialized=false,active=false,retired=false;

    State(GameProcessFoundation& f,GameProcessStreamingEnvironmentData& d,GameProcessSceneController& c)
        :foundation(f),storage(d),controller(c) {}
    NativeProcessSceneController& Provider()const {
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())Fail("canonical Foundation changed");
        auto& provider=controller.Native(); //requires the complete,validated real backend
        if(data&&data->provider!=&provider)Fail("configuration and callbacks borrow different controllers");
        return provider;
    }
    void Require()const {
        if(!active||!data||canonical!=this||!storage.ListenerRuntimeBorrowed())Fail("live listener owner is unavailable");
        (void)Provider();
    }
    static State& Owner(NativeStreamingEnvironmentData* data) {
        if(!canonical||canonical->data!=data)Fail("native Environment is not this process owner's storage");
        canonical->Require();return *canonical;
    }
    static State& Owner(NativeStreamingEnvironmentListenerData* listener) {
        if(!listener||!listener->environment)Fail("listener has no native Environment");
        auto& self=Owner(listener->environment);
        bool found=false;
        for(std::int32_t at=0;at<self.data->listeners.count;++at)
            if(self.data->listeners.entries[at]==listener){found=true;break;}
        if(!found)Fail("callback belongs to a different listener graph");
        return self;
    }
    const char* Name(std::int32_t id)const {return storage.ResourceName(id);}
    std::int32_t Request(std::int32_t id,bool asynchronous) {
        auto& provider=Provider();const auto* name=Name(id);
        const auto handle=asynchronous?provider.methods->requestAsynchronous(&provider,name):
            provider.methods->requestSynchronous(&provider,name);
        return handle;
    }
    void Release(std::int32_t id) {
        auto& provider=Provider();provider.methods->releaseName(&provider,Name(id));
    }
    void RegionChanged(NativeStreamingEnvironmentListenerData* listener) { //006A39CC
        if(!pendingInitialized) {
            pendingUnloads.initialize(foundation.Bridge().RequiredDefaultAllocator());
            pendingInitialized=true;
        }
        const auto identity=Identity(listener);
        for(std::int32_t remaining=data->regions.count;remaining>0;--remaining) {
            const auto at=remaining-1;const auto& region=data->regions.entries[at];
            if(region.selectorId==identity&&region.resourceHandle!=-1&&
                DistanceSquared(data->observer,region.center)>region.unloadRadiusSquared)
                if(pendingUnloads.append(at)<0)throw std::bad_alloc();
        }
        for(std::int32_t remaining=data->regions.count;remaining>0;--remaining) {
            const auto at=remaining-1;const auto& region=data->regions.entries[at];
            //FCOM/JAE rejects ordered >= and accepts unordered values.
            if(region.selectorId!=identity||region.resourceHandle!=-1||
                DistanceSquared(data->observer,region.center)>=region.loadRadiusSquared)continue;
            const auto handle=Request(region.nameIndex,true);
            data->regions.entries[at].resourceHandle=handle;
            for(std::int32_t pending=pendingUnloads.count;pending>0;--pending)
                if(data->regions.entries[pendingUnloads.entries[pending-1]].resourceHandle==
                    data->regions.entries[at].resourceHandle)pendingUnloads.erase(pending-1);
        }
        for(std::int32_t at=0;at<pendingUnloads.count;++at) {
            const auto index=pendingUnloads.entries[at];
            Release(data->regions.entries[index].nameIndex);
            data->regions.entries[index].resourceHandle=-1;
        }
        pendingUnloads.count=0;
    }
    void RegionPreload(NativeStreamingEnvironmentListenerData* listener,float margin) { //006A3D10
        const auto identity=Identity(listener);
        for(std::int32_t remaining=data->regions.count;remaining>0;--remaining) {
            const auto at=remaining-1;const auto& region=data->regions.entries[at];
            const double radius=double(region.radius)-margin;
            if(region.selectorId==identity&&region.resourceHandle==-1&&
                radius*radius>DistanceSquared(data->observer,region.center)) {
                const auto handle=Request(region.nameIndex,false);
                data->regions.entries[at].resourceHandle=handle;
            }
        }
    }
    void LodChanged(NativeStreamingLodSelectorData* selector,bool asynchronous) { //006A3DC8
        if(selector->levels.count==0)return;
        bool outsideEveryRegion=true,insideLoadRegion=false;
        for(std::int32_t remaining=data->regions.count;remaining>0;--remaining) {
            const auto& region=data->regions.entries[remaining-1];
            if(region.selectorId!=Identity(&selector->listener))continue;
            const auto distance=DistanceSquared(data->observer,region.center);
            outsideEveryRegion=outsideEveryRegion&&distance>region.unloadRadiusSquared;
            insideLoadRegion=insideLoadRegion||!(distance>=region.loadRadiusSquared);
        }
        if(outsideEveryRegion) {
            for(std::int32_t at=0;at<selector->levels.count;++at) {
                if(selector->levels.entries[at].resourceHandle==-1)continue;
                Release(selector->levels.entries[at].nameIndex);
                selector->levels.entries[at].resourceHandle=-1;
                selector->levels.entries[at].transitionFinished=0;
            }
            selector->currentLevel=-1;
        }
        if(insideLoadRegion) {
            const auto distance=DistanceSquared(data->observer,selector->center);
            bool retain=false;
            if(selector->currentLevel==0)
                retain=!(distance>=selector->levels.entries[0].unloadRadiusSquared);
            else if(selector->currentLevel>0) {
                const auto current=selector->currentLevel;
                retain=!(distance>=selector->levels.entries[current].unloadRadiusSquared)&&
                    distance>selector->levels.entries[current-1].loadRadiusSquared;
            }
            if(retain&&selector->levels.entries[selector->currentLevel].transitionFinished)retain=false;
            if(!retain) {
                auto selected=selector->levels.count-1;
                for(std::int32_t remaining=selector->levels.count;remaining>0;--remaining)
                    if(!(distance>=selector->levels.entries[remaining-1].loadRadiusSquared))selected=remaining-1;
                if(selected!=selector->currentLevel) {
                    selector->currentLevel=selected;
                    const auto handle=Request(selector->levels.entries[selected].nameIndex,asynchronous);
                    selector->levels.entries[selector->currentLevel].resourceHandle=handle;
                    selector->levels.entries[selector->currentLevel].transitionFinished=0;
                }
            }
        }
        if(selector->currentLevel!=-1&&!selector->levels.entries[selector->currentLevel].transitionFinished) {
            auto& provider=Provider();
            if(provider.methods->ready(&provider,selector->levels.entries[selector->currentLevel].resourceHandle)) {
                for(std::int32_t at=0;at<selector->levels.count;++at) {
                    if(at==selector->currentLevel)continue;
                    //Native releases every other name,including handles==-1.
                    Release(selector->levels.entries[at].nameIndex);
                    selector->levels.entries[at].resourceHandle=-1;
                    selector->levels.entries[at].transitionFinished=0;
                }
                selector->levels.entries[selector->currentLevel].transitionFinished=1;
            }
        }
    }
    static void __fastcall RegionObserver(NativeStreamingEnvironmentListenerData* listener,void*) {
        Owner(listener).RegionChanged(listener);
    }
    static void __fastcall RegionPreloader(NativeStreamingEnvironmentListenerData* listener,void*,float margin) {
        Owner(listener).RegionPreload(listener,margin);
    }
    static void __fastcall LodObserver(NativeStreamingEnvironmentListenerData* listener,void*) {
        Owner(listener).LodChanged(reinterpret_cast<NativeStreamingLodSelectorData*>(listener),true);
    }
    static void __fastcall LodPreloader(NativeStreamingEnvironmentListenerData* listener,void*,float) {
        Owner(listener).LodChanged(reinterpret_cast<NativeStreamingLodSelectorData*>(listener),false);
    }
    static const NativeStreamingEnvironmentListenerMethods& RegionMethods() {
        static const NativeStreamingEnvironmentListenerMethods methods{
            reinterpret_cast<decltype(methods.observerChanged)>(&RegionObserver),
            reinterpret_cast<decltype(methods.preloadRequested)>(&RegionPreloader)};return methods;
    }
    static const NativeStreamingEnvironmentListenerMethods& LodMethods() {
        static const NativeStreamingEnvironmentListenerMethods methods{
            reinterpret_cast<decltype(methods.observerChanged)>(&LodObserver),
            reinterpret_cast<decltype(methods.preloadRequested)>(&LodPreloader)};return methods;
    }
};
GameProcessStreamingEnvironment::State* GameProcessStreamingEnvironment::State::canonical=nullptr;
GameProcessStreamingEnvironment* GameProcessStreamingEnvironment::State::canonicalOuter=nullptr;

GameProcessStreamingEnvironment::GameProcessStreamingEnvironment(GameProcessFoundation& f,
    GameProcessStreamingEnvironmentData& d,GameProcessSceneController& c):state_(std::make_unique<State>(f,d,c)) {}
GameProcessStreamingEnvironment::~GameProcessStreamingEnvironment() {
    try{Shutdown();}catch(...){(void)state_.release();}
}
void GameProcessStreamingEnvironment::ActivatePreparedConfiguration() {
    auto& s=*state_;if(s.retired)Fail("runtime has already been retired");
    if(s.active){s.Require();return;}
    if(State::canonical&&State::canonical!=&s)Fail("another canonical live Environment is active");
    auto& provider=s.Provider();
    auto& data=s.storage.AcquireListenerRuntime(&s);
    if(data.provider!=&provider||data.listeners.count!=static_cast<std::int32_t>(s.storage.SelectorCount())+1) {
        s.storage.ReleaseListenerRuntime(&s);Fail("configuration listener/provider graph does not match");
    }
    for(std::int32_t at=0;at<data.listeners.count;++at) {
        auto* listener=data.listeners.entries[at];
        if(!listener||listener->environment!=&data||listener->methods) {
            s.storage.ReleaseListenerRuntime(&s);Fail("listener DATA already has callbacks or a different Environment");
        }
    }
    s.data=&data;s.active=true;State::canonical=&s;State::canonicalOuter=this;
    try {
        const auto context=s.storage.BorrowedPackContextData();
        provider.methods->setContext(&provider,&context);
        for(const auto& request:s.storage.StartupRequests())
            (void)s.Request(request.nameIndex,request.kind==StreamingStartupRequestKind::Asynchronous);
        for(std::int32_t at=0;at<data.listeners.count;++at)
            data.listeners.entries[at]->methods=at?&State::LodMethods():&State::RegionMethods();
    }catch(...) {
        //The original constructor propagates failure. Host rollback also
        //detaches the borrowed pair and unpublishes every partial callback.
        Detach();throw;
    }
}
bool GameProcessStreamingEnvironment::Active()const noexcept{return state_->active&&State::canonical==state_.get();}
GameProcessStreamingEnvironment* GameProcessStreamingEnvironment::ActiveOwner() noexcept{
    return State::canonicalOuter&&State::canonicalOuter->Active()?State::canonicalOuter:nullptr;
}
NativeStreamingEnvironmentData& GameProcessStreamingEnvironment::Native(){state_->Require();return *state_->data;}
void GameProcessStreamingEnvironment::MoveObserver(const streaming::Position& position) {
    auto& data=Native();data.observer=position;data.observer.y=0;
    for(std::int32_t at=0;at<data.listeners.count;++at)
        data.listeners.entries[at]->methods->observerChanged(data.listeners.entries[at]);
}
void GameProcessStreamingEnvironment::PreloadAt(const streaming::Position& position,float margin) {
    auto& data=Native();data.observer=position;data.observer.y=0;
    for(std::int32_t at=0;at<data.listeners.count;++at)
        data.listeners.entries[at]->methods->preloadRequested(data.listeners.entries[at],margin);
}
void GameProcessStreamingEnvironment::PrimeResources() {
    auto& s=*state_;s.Require();auto& provider=s.Provider();
    provider.methods->clear(&provider);
    for(std::int32_t at=0;at<s.data->regions.count;++at) {
        const auto handle=s.Request(s.data->regions.entries[at].nameIndex,false);
        s.data->regions.entries[at].resourceHandle=handle;
        s.Release(s.data->regions.entries[at].nameIndex);
    }
}
bool GameProcessStreamingEnvironment::Value(const char* path)const {state_->Require();return state_->storage.Value(path);}
float GameProcessStreamingEnvironment::Scalar(std::int32_t id)const {state_->Require();return state_->storage.Scalar(id);}
void GameProcessStreamingEnvironment::Detach() {
    auto& s=*state_;if(!s.active)return;s.Require();
    auto& provider=s.Provider();const NativeSceneFlareTextureMap empty{nullptr,0};
    provider.methods->setContext(&provider,&empty); //actual two-word ADDRESS,not NULL
    for(std::int32_t at=0;at<s.data->listeners.count;++at)s.data->listeners.entries[at]->methods=nullptr;
    s.storage.ReleaseListenerRuntime(&s);s.data=nullptr;s.active=false;
    s.pendingUnloads.count=0;if(State::canonical==&s){State::canonical=nullptr;State::canonicalOuter=nullptr;}
}
void GameProcessStreamingEnvironment::ClearConfiguration() {
    auto& s=*state_;if(s.retired)Fail("runtime has already been retired");
    //A cold second owner cannot clear another runtime's live configuration.
    if(s.storage.ListenerRuntimeBorrowed()&&!s.active)Fail("configuration belongs to another live runtime");
    Detach();s.storage.ClearData();
}
void GameProcessStreamingEnvironment::Shutdown() {
    auto& s=*state_;if(s.retired)return;Detach();
    //A rejected cold second instance never owns another runtime's graph.
    if(!s.storage.ListenerRuntimeBorrowed())s.storage.ClearData();
    if(s.pendingInitialized)s.pendingUnloads.release();s.retired=true;
}
void __fastcall MoveNativeStreamingObserver(NativeStreamingEnvironmentData* data,void*,const streaming::Position* p) {
    auto& s=GameProcessStreamingEnvironment::State::Owner(data);
    if(!p)Fail("observer requires a real three-float position");
    data->observer=*p;data->observer.y=0;
    for(std::int32_t at=0;at<data->listeners.count;++at)
        data->listeners.entries[at]->methods->observerChanged(data->listeners.entries[at]);
}
void __fastcall PreloadNativeStreamingObserver(NativeStreamingEnvironmentData* data,void*,const streaming::Position* p,float margin) {
    (void)GameProcessStreamingEnvironment::State::Owner(data);
    if(!p)Fail("preload requires a real three-float position");
    data->observer=*p;data->observer.y=0;
    for(std::int32_t at=0;at<data->listeners.count;++at)
        data->listeners.entries[at]->methods->preloadRequested(data->listeners.entries[at],margin);
}
void __fastcall PrimeNativeStreamingResources(NativeStreamingEnvironmentData* data,void*) {
    auto& s=GameProcessStreamingEnvironment::State::Owner(data);auto& provider=s.Provider();
    provider.methods->clear(&provider);
    for(std::int32_t at=0;at<data->regions.count;++at) {
        const auto handle=s.Request(data->regions.entries[at].nameIndex,false);
        data->regions.entries[at].resourceHandle=handle;s.Release(data->regions.entries[at].nameIndex);
    }
}
}
