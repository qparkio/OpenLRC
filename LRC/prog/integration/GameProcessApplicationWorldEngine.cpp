#include "GameProcessApplicationWorldEngine.h"
#include "GameProcessFoundation.h"
#include "GameProcessScenePreparation.h"
#include "GameProcessPortalVisibility.h"
#include "GameProcessStreamingEnvironmentData.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameShaderSceneGeometry.h"
#include "game/GamePlayerCar.h"
#include "projector.h"
#include <exception>
#include <stdexcept>

namespace lrc::game {
namespace {
[[noreturn]]void Fail(const char* text){throw std::logic_error(std::string("Original application World composition: ")+text);}
foundation::FileInput& ActualFileInput(foundation::ByteInput& input){
    if(auto* file=dynamic_cast<foundation::FileInput*>(&input))return *file;
    return BinaryDumpFileInput(input);
}
}
struct GameProcessApplicationWorldEngine::State {
    struct ExitTicket {State* owner;};
    GameProcessApplicationWorldEngine& api;
    GameProcessFoundation& foundation;
    resources::ManagedTextureManager& textures;
    resources::ResourceLoadingRuntime& loading;
    GameProcessSceneController& controller;
    GameProcessStreamingEnvironmentData& environmentData;
    GameProcessStreamingEnvironment& environment;
    GameProcessBinaryDumpResources& dumps;
    GameProcessScenePreparation& preparation;
    GameProcessPortalVisibility& portals;
    GameBinaryDumpSceneProvider& provider;
    GameApplicationWorldSceneHost& host;
    streaming::SceneRegistry registry;
    GameApplicationWorldServices* world=nullptr;
    NativeProcessSceneController* controllerStorage=nullptr;
    streaming::StreamingScene* semanticSky=nullptr;
    ExitTicket* ticket=nullptr;
    void(*nativeExit)(void*)=nullptr;
    void* nativeExitContext=nullptr;
    bool initializing=false,initialized=false,retired=false;

    State(GameProcessApplicationWorldEngine& a,GameProcessFoundation& f,
        resources::ManagedTextureManager& t,resources::ResourceLoadingRuntime& l,
        GameProcessSceneController& c,GameProcessStreamingEnvironmentData& d,
        GameProcessStreamingEnvironment& e,GameProcessBinaryDumpResources& b,
        GameProcessScenePreparation& p,GameProcessPortalVisibility& v,
        GameBinaryDumpSceneProvider& scene,GameApplicationWorldSceneHost& h)
        :api(a),foundation(f),textures(t),loading(l),controller(c),environmentData(d),
        environment(e),dumps(b),preparation(p),portals(v),provider(scene),host(h),registry(h){}
    ~State(){if(ticket)ticket->owner=nullptr;}

    void Foundation()const{
        if(retired)Fail("the World engine has been retired");
        if(&GameFoundationBridge::Required()!=&foundation.Bridge())Fail("different canonical Foundation is active");
    }
    GameApplicationWorldServices& World()const{
        Foundation();if(!world||(!initializing&&!initialized))Fail("actual World storage has not been initialized");
        return *world;
    }
    void Ground(NativeVehicleGroundMeshes& meshes,ScoreNativeTable<std::int32_t>& ids,std::int32_t& revision)const{
        auto& canonical=preparation.GroundRegistry();
        if(&meshes!=&canonical.meshes||&ids!=&canonical.resourceIds||&revision!=&canonical.revision)
            Fail("World/Factory supplied different canonical native ground cells");
    }
    void Controller(void* value)const{
        Foundation();if(!value||value!=controllerStorage)Fail("controller is not this World's borrowed0x34 owner");
    }
    void Environment(void* value)const{
        Foundation();
        if(!value||!environmentData.Prepared()||value!=&environmentData.Data()||
            !environmentData.BorrowsOuterStorage())Fail("World Environment is not its caller-allocated borrowed0x5C graph");
    }
    void Lighting()const{
        auto& projector=GameProjectorServices::Required();
        if(&projector.foundation!=&foundation.Bridge()||&projector.textures!=&textures)
            Fail("World L2D callback does not borrow the canonical lighting/Foundation/texture owners");
    }
    void Cubemap()const{
        auto& cube=GameCubemapServices::Required();
        if(&cube.foundation!=&foundation.Bridge()||&cube.textures!=&textures)
            Fail("World HDR callbacks do not borrow the canonical Cubemap/Foundation/texture owners");
    }
    bool PortalOwns(const NativeGamePortalComplex* value)const noexcept{
        const auto& entries=portals.Storage().complexes;
        for(std::int32_t at=0;at<entries.count;++at)if(entries.entries[at]==value)return true;
        return false;
    }
    static void RunExit(void* context){
        std::unique_ptr<ExitTicket> ticket(static_cast<ExitTicket*>(context));
        if(!ticket->owner)return;
        auto& self=*ticket->owner;self.ticket=nullptr;
        if(self.initialized){
            //Execute the genuine registered00436940 callback while Required
            //World and all borrowed owners still live, exactly once.
            self.nativeExit(self.nativeExitContext);
            self.initialized=false;self.retired=true;self.semanticSky=nullptr;
            self.world->Deactivate();self.world=nullptr;
        }
    }
    static void RegisterExit(void* context,void(*body)(void*),void* argument){
        auto& self=*static_cast<State*>(context);
        if(!self.initializing||self.ticket||!body)Fail("unexpected or duplicate native World exit registration");
        auto ticket=std::make_unique<ExitTicket>();ticket->owner=&self;
        const auto exits=self.foundation.Exits();exits.add(exits.context,&State::RunExit,ticket.get());
        self.nativeExit=body;self.nativeExitContext=argument;self.ticket=ticket.release();
    }
};

GameProcessApplicationWorldEngine::GameProcessApplicationWorldEngine(GameProcessFoundation& f,
    resources::ManagedTextureManager& t,resources::ResourceLoadingRuntime& l,
    GameProcessSceneController& c,GameProcessStreamingEnvironmentData& d,
    GameProcessStreamingEnvironment& e,GameProcessBinaryDumpResources& b,
    GameProcessScenePreparation& p,GameProcessPortalVisibility& v,
    GameBinaryDumpSceneProvider& scene,GameApplicationWorldSceneHost& h)
    :state_(std::make_unique<State>(*this,f,t,l,c,d,e,b,p,v,scene,h)){}
GameProcessApplicationWorldEngine::~GameProcessApplicationWorldEngine(){
    try{Shutdown();}catch(...){(void)state_.release();} //never drop live registry resources on failed teardown
}
streaming::SceneRegistry& GameProcessApplicationWorldEngine::Registry()noexcept{return state_->registry;}
foundation::LifecycleExitRegistration GameProcessApplicationWorldEngine::WorldExitRegistration()noexcept{
    return {state_.get(),&State::RegisterExit};
}
void GameProcessApplicationWorldEngine::InitializeWorld(GameApplicationWorldServices& world){
    auto& s=*state_;s.Foundation();
    if(s.initialized){if(s.world!=&world)Fail("another World is already initialized");return;}
    if(s.initializing)Fail("recursive World construction");
    if(&world.engine!=static_cast<GameApplicationWorldEngine*>(this)||&world.foundation!=&s.foundation.Bridge()||
        &world.state.scenes!=&s.registry||world.exits.context!=&s||world.exits.add!=&State::RegisterExit)
        Fail("World state/registry/exit registration is not this single engine composition");
    s.Ground(world.state.groundMeshes,world.state.groundResourceIds,world.state.groundRevision);
    if(world.state.sky||world.state.environment||world.state.binaryDump||world.state.sceneController||
        world.state.visibility||world.state.streamConfiguration||world.state.streamName||
        !s.registry.Scenes().empty()||world.state.groundMeshes.count||world.state.groundResourceIds.count)
        Fail("World construction would overwrite existing resource owners");
    //No complete controller/World is exposed if the true scene/host provider
    //declines its concrete native rendering and lifecycle prerequisites.
    ValidateBorrowedOwners(s.foundation,s.textures,s.loading);
    s.world=&world;s.initializing=true;
    try{
        world.Activate();s.dumps.BindFullSceneProvider(s.provider,*this);
        world.Initialize(); //actual004360BC source, same canonical registry/ground
        s.initialized=true;s.initializing=false;
    }catch(...){
        const auto failure=std::current_exception();
        if(s.controllerStorage)try{world.Destroy();}catch(...){s.initializing=false;throw;}
        s.initializing=false;world.Deactivate();s.world=nullptr;
        std::rethrow_exception(failure);
    }
}
bool GameProcessApplicationWorldEngine::Initialized()const noexcept{return state_->initialized;}
void GameProcessApplicationWorldEngine::ReleaseCurrentLevel(){
    auto& s=*state_;auto& world=s.World();s.Lighting();
    world.ReleaseCurrentLevel();SynchronizeSkyIdentity();
}
void GameProcessApplicationWorldEngine::Shutdown(){
    if(!state_||state_->retired)return;auto& s=*state_;
    if(s.initializing)Fail("World shutdown inside its constructor");
    if(s.initialized){
        s.World().Destroy(); //ground first; base controller/env/registry/sky/dump
        s.initialized=false;s.world->Deactivate();s.world=nullptr;
    }
    s.semanticSky=nullptr;s.retired=true;
}
void GameProcessApplicationWorldEngine::SynchronizeSkyIdentity(){
    auto& s=*state_;auto* native=static_cast<NativeGameShaderScene*>(s.World().state.sky);
    if(!native){s.semanticSky=nullptr;return;}
    auto* semantic=s.host.FindIdentity(native);
    if(!s.provider.OwnsScene(*native)||!semantic)Fail("native sky lacks its genuine semantic identity sidecar");
    s.semanticSky=semantic;
}
streaming::StreamingScene*& GameProcessApplicationWorldEngine::RenderSkyIdentity()noexcept{return state_->semanticSky;}
void* GameProcessApplicationWorldEngine::CreateSceneController(){
    auto& s=*state_;s.World();if(s.controllerStorage)Fail("World controller was constructed twice");
    s.controller.PrepareColdStorage();
    const auto& cold=s.controller.ColdData();
    if(cold.world||cold.records.count||cold.queue.count||cold.job)
        Fail("World constructor cannot adopt a controller already bound or holding jobs/resources");
    s.controller.CompleteWithBackend(s.dumps.ControllerBackend());
    s.controllerStorage=&s.controller.Native();return s.controllerStorage;
}
void GameProcessApplicationWorldEngine::BindSceneController(void* value,NativeGameApplicationWorldIdentity& world){
    auto& s=*state_;s.Controller(value);if(&world!=&s.World().state.identity)Fail("controller bound to a different World identity");
    s.controller.BindWorld(&world);
}
void GameProcessApplicationWorldEngine::ShutdownSceneController(void* value){
    if(!value)return;state_->Controller(value);state_->controller.Clear(); //006D2E54 +18 retains storage/context
}
void GameProcessApplicationWorldEngine::DestroySceneController(void* value){
    if(!value)return;auto& s=*state_;s.Controller(value);s.controller.Shutdown();s.controllerStorage=nullptr;
}
void GameProcessApplicationWorldEngine::InitializeGroundRegistry(NativeVehicleGroundMeshes& meshes,ScoreNativeTable<std::int32_t>& ids,std::int32_t& revision){
    auto& s=*state_;s.Ground(meshes,ids,revision);s.preparation.GroundServices().Initialize();
}
void GameProcessApplicationWorldEngine::DestroyGroundRegistry(NativeVehicleGroundMeshes& meshes,ScoreNativeTable<std::int32_t>& ids,std::int32_t& revision){
    auto& s=*state_;s.Ground(meshes,ids,revision);s.preparation.GroundServices().Destroy();
}
void GameProcessApplicationWorldEngine::ClearGroundRegistry(NativeVehicleGroundMeshes& meshes,ScoreNativeTable<std::int32_t>& ids,std::int32_t& revision){
    auto& s=*state_;s.Ground(meshes,ids,revision);s.preparation.GroundServices().Clear();
}
void GameProcessApplicationWorldEngine::RemoveGroundResource(NativeVehicleGroundMeshes& meshes,ScoreNativeTable<std::int32_t>& ids,std::int32_t& revision,std::int32_t id){
    auto& s=*state_;s.Ground(meshes,ids,revision);s.preparation.GroundServices().Remove(id);
}
std::int32_t GameProcessApplicationWorldEngine::LoadGroundResource(NativeVehicleGroundMeshes& meshes,ScoreNativeTable<std::int32_t>& ids,std::int32_t& revision,foundation::ByteInput& input,std::int32_t id){
    auto& s=*state_;s.Ground(meshes,ids,revision);return s.preparation.GroundServices().Load(ActualFileInput(input),id);
}
void GameProcessApplicationWorldEngine::ClearSceneRegistry(streaming::SceneRegistry& registry){
    if(&registry!=&state_->registry)Fail("cannot clear another scene registry");registry.Clear();
}
void GameProcessApplicationWorldEngine::DestroyEnvironment(void* value){
    auto& s=*state_;s.Environment(value);s.environment.ClearConfiguration();
    //PrepareConfigurationAt borrows the exact caller's outer. World's scalar
    //adapter, not this native body, performs the one Manager2 outer release.
}
std::uint32_t GameProcessApplicationWorldEngine::EnvironmentValue(void* value,std::uint32_t name){
    auto& s=*state_;s.Environment(value);return s.environment.Value(reinterpret_cast<const char*>(name))?1u:0u;
}
float GameProcessApplicationWorldEngine::EnvironmentScalar(void* value,std::uint32_t handle){
    auto& s=*state_;s.Environment(value);return s.environment.Scalar(static_cast<std::int32_t>(handle));
}
void GameProcessApplicationWorldEngine::DestroySky(void* value){
    if(!value)return;auto& s=*state_;auto* scene=static_cast<NativeGameShaderScene*>(value);
    if(!s.provider.OwnsScene(*scene))Fail("sky storage is not owned by the full native scene provider");
    // 0042df98 also retires resident scenes when a streaming slot is erased.
    const bool wasSky = s.semanticSky && s.host.FindIdentity(scene) == s.semanticSky;
    s.provider.DestroyScene(scene,0); //BODY only; transfers actual0xDC reservation
    if(s.provider.OwnsScene(*scene)||s.host.FindIdentity(scene))Fail("scene body did not retire its owned members/identity");
    if(wasSky)s.semanticSky=nullptr;
}
void GameProcessApplicationWorldEngine::ReleaseBinaryDump(void* value,std::uint32_t flags){
    state_->dumps.Release(value,static_cast<std::uint8_t>(flags));
}
void GameProcessApplicationWorldEngine::SeekInputRelative(foundation::ByteInput& input,std::int32_t bytes){
    if(auto* pack=dynamic_cast<resources::ResourcePackInput*>(&input)){pack->SeekRelative(bytes);return;}
    ActualFileInput(input).SeekRelative(bytes);
}
void* GameProcessApplicationWorldEngine::LoadVisibility(foundation::ByteInput& input){
    return state_->portals.Load(ActualFileInput(input));
}
void GameProcessApplicationWorldEngine::DestroyVisibility(void* value){
    if(!value)return;auto& s=*state_;auto* complex=static_cast<NativeGamePortalComplex*>(value);
    if(!s.PortalOwns(complex)||complex->methods!=&GamePortalVisibilityComplexMethods())Fail("visibility is not the sole native Portal owner");
    complex->methods->destroy(complex); //true006B5D18 RET0; no duplicate scalar free
}
NativeGameShaderScene& GameProcessApplicationWorldEngine::ShaderScene(streaming::StreamingScene& scene){
    auto& s=*state_;auto& native=s.host.NativeScene(scene);
    if(!s.provider.OwnsScene(native)||s.host.FindIdentity(&native)!=&scene)Fail("native/semantic ShaderScene identity is inconsistent");return native;
}
void GameProcessApplicationWorldEngine::ValidateBorrowedOwners(GameProcessFoundation& f,resources::ManagedTextureManager& textures,resources::ResourceLoadingRuntime& loading)const{
    auto& s=*state_;s.Foundation();
    if(&f!=&s.foundation||&textures!=&s.textures||&loading!=&s.loading)Fail("different Foundation/texture/resource-loading owners supplied");
    if(&GamePortalVisibilityServices::Required()!=&s.portals.Services())Fail("different Portal registry is active");
    //Derived +00/+04 read the genuine Cubemap HDR cell; derived +34 clears
    //the real projector list. Require both cold owners before publication,
    //rather than discover a missing service after scene/ground mutations.
    s.Cubemap();s.Lighting();
    s.provider.ValidateBorrowedOwners(f,textures,loading);s.host.ValidateBorrowedOwners(f,textures,loading);
}
void GameProcessApplicationWorldEngine::ValidateWorld(NativeGameApplicationWorldIdentity& identity)const{
    auto& s=*state_;auto& world=s.World();if(&identity!=&world.state.identity||&world.state.scenes!=&s.registry)
        Fail("DBLD callback uses a different canonical World/registry identity");
    s.Ground(world.state.groundMeshes,world.state.groundResourceIds,world.state.groundRevision);
    if(&GameApplicationWorldServices::Required()!=&world)Fail("another World service is active");
}
void GameProcessApplicationWorldEngine::ValidateExtraBlock(NativeGameApplicationWorldIdentity& identity,std::int32_t id,const NativeCityDbldBlock& block)const{
    ValidateWorld(identity);auto& s=*state_;
    if(block.tag==0x4D525453u&&id==-1){(void)GamePlayerCarServices::Required();return;} //STRM actual VFS/BLK loader
    if(block.tag==0x54524600u){
        if(!s.preparation.Initialized()||!s.preparation.GroundServices().Initialized())Fail("FRT requires the genuine initialized physical-material/ground owners");return;
    }
    if(block.tag==0x53495650u&&id==-1){
        if(&GamePortalVisibilityServices::Required()!=&s.portals.Services())Fail("PVIS requires the canonical Portal service");return;
    }
    if(block.tag==0x44324C00u&&id==-1){s.Lighting();return;} //L2D actual00423708
    //00439254 explicitly accepts all other tags without processing them.
    //ENVP/M_RT/NL2D are native intentional ignores here; application listener
    //00435580 has its separate policy and must not borrow this decision.
}
void GameProcessApplicationWorldEngine::UndoPublication(NativeGameApplicationWorldIdentity& identity,std::int32_t id,NativeGameShaderScene& scene,bool sky){
    ValidateWorld(identity);auto& s=*state_;auto& world=*s.world;
    if(sky){if(world.state.sky==&scene)world.state.sky=nullptr;SynchronizeSkyIdentity();return;}
    auto* semantic=s.host.FindIdentity(&scene);if(!semantic)return;
    const auto& entries=s.registry.Scenes();const auto& ids=s.registry.ResourceIds();
    for(std::size_t at=0;at<entries.size();++at){
        if(!entries[at]||ids[at]!=id)continue;
        if(entries[at]!=semantic)Fail("partial publication is not the first native resource-ID registry slot");
        world.state.identity.methods->removeScene(&identity,id);return;
    }
}
}
