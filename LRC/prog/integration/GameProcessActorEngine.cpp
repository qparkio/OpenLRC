#include "GameProcessActorEngine.h"
#include "GameProcessFoundation.h"
#include "GameActorCacheLifetime.h"
#include "GameActorSceneResources.h"
#include "GameActorResources.h"
#include "GameActorGraph.h"
#include "GameActorModuleHost.h"
#include "GameState.h"
#include "ScriptSys/NativeModuleLoader.h"
#include "include/native_dx9_transforms.h"
#include <stdexcept>

namespace lrc::game {
namespace {
template<class T> void releaseArrayOnly(ScoreNativeTable<T>& table) {
    // Native CRT array destructors retain their header words. Their callers
    // therefore keep an explicit host exit flag, rather than freeing twice or
    // trying to visit this stale header after the registered exit has run.
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void releaseStringOnly(NativeScoreString& text) {
    if (text.characters) text.allocator->methods->release(text.allocator, text.characters);
}
NativeActorGraphClassIds ActorGraphClassCells(){
    return {raceDialogs.get<std::uint32_t, 0x100>(),raceDialogs.get<std::uint32_t, 0x10c>(),
        raceDialogs.get<std::uint32_t, 0x110>(),raceDialogs.get<std::uint32_t, 0x170>(),
        raceDialogs.get<std::uint32_t, 0x178>(),raceDialogs.get<std::uint32_t, 0x108>(),
        raceDialogs.get<std::uint32_t, 0x114>(),raceDialogs.get<std::uint32_t, 0x118>(),
        raceDialogs.get<std::uint32_t, 0x11c>(),raceDialogs.get<std::uint32_t, 0x120>(),
        raceDialogs.get<std::uint32_t, 0x124>(),raceDialogs.get<std::uint32_t, 0x128>(),
        raceDialogs.get<std::uint32_t, 0x17c>(),raceDialogs.get<std::uint32_t, 0x104>(),
        raceDialogs.get<std::uint32_t, 0x12c>(),raceDialogs.get<std::uint32_t, 0x130>(),
        raceDialogs.get<std::uint32_t, 0x134>(),raceDialogs.get<std::uint32_t, 0x138>(),
        raceDialogs.get<std::uint32_t, 0x2a4>(),raceDialogs.get<std::uint32_t, 0x2a8>(),
        raceDialogs.get<std::uint32_t, 0x2ac>(),raceDialogs.get<std::uint32_t, 0x2b0>()};
}
void InitializeActorGraphClasses(NativeActorGraphClassIds& c){
    //Original CRT005A91C0,005B59CC,005C0260; copied hierarchy/alias
    //globals retain distinct storage even when their numeric IDs coincide.
    c.blendNode=0x20000001u;c.sequence=0x20000152u;c.fifo=0x20000153u;
    c.nullBase=0x20000001u;c.nullNode=0x20000101u;c.linear=0x20000151u;
    c.random=0x20000154u;c.hub=0x20000155u;c.directSync=0x20000156u;
    c.transition=0x20000157u;c.bitSwitch=0x20000158u;c.keyed=0x20000151u;
    c.fifoFactoryAlias=0x20000153u;c.leaf=0x20000002u;c.continuous=0x20000102u;
    c.single=0x20000105u;c.still=0x20000103u;c.parametric=0x20000104u;
    c.postBlendBase=0x20000001u;c.postBlend=0x20000003u;
    c.align=0x20000301u;c.rotate=0x20000302u;
}
}

struct GameProcessActorEngine::State {
    GameProcessFoundation& foundation;
    ScoreNativeTable<NativeActorReferenceObject*> objects{}; //009a10ec..f8
    std::uint32_t objectClass = 0; //009a10fc, initialized by00688228 below
    std::uint32_t graphClass = 0, fifoClass = 0;
    ScoreNativeTable<NativeActorResourceFactory*> factories{}; //009a1fa4..b0
    NativeScoreString directory{}; //009a1fc4..d0
    const char* loadingFilename = nullptr; //00934fd0, PE BSS
    ScoreNativeTable<NativeActorSceneCacheRecord> scenes{};
    std::uint32_t sceneClass = 0, sceneResourceClass = 0;
    ScoreNativeTable<NativeActorGraphCacheRecord> graphs{};
    ScoreNativeTable<NativeActorDirectorCacheRecord> directors{};
    NativeActorPdlTranslator* translator = nullptr;
    //0067ae9c initializes009787c8 to affine identity. Borrow the sole original
    //Foundation table's float storage through its explicit native48-byte view;
    //this reference owns no second transform or C++ semantic object/vtable.
    const NativeScoreTransform& invalidLocal;
    NativeScoreTransform invalidNode{}; //009b2580, actual zero CRT00719f38..9fb9
    dagor_native::dx9::MatrixTransform frustum{}; //00933120..5f
    float frustumPlaneScale[4]{}; //009331d8..e7, filled by native renderer
    GameActorModuleHost moduleHost;
    dagor::script::NativeModuleRegistry modules;
    dagor::script::NativeModuleLoader moduleLoader;
    GameActorEngineServices services;
    ScoreNativeTable<NativeActorAnimationCacheRecord>& animations=
        raceDialogs.get<ScoreNativeTable<NativeActorAnimationCacheRecord>, 0x1e0>();
    GameActorResourceServices animationResources{animations};
    GameActorGraphServices animationGraph;
    std::unique_ptr<GameActorSceneResources> sceneResources;
    bool initialized = false;
    bool objectsExited = false, scenesExited = false, graphsExited = false;
    bool directorsExited = false, factoriesExited = false, directoryExited = false;
    bool animationsExited = false;

    State(GameProcessFoundation& owner, resources::ManagedTextureManager& textures,
        dagor_native::shaders::RenderElementCache& cache, NativeScoreVector& camera,
        dagor_native::dx9::InitializingDriver*& driver,
        const dagor_native::dx9::MatrixTransform& world)
        : foundation(owner), invalidLocal(*reinterpret_cast<const NativeScoreTransform*>(
              owner.MathTables().IdentityAffine().data())), moduleHost(owner.Files()),modules(moduleHost,moduleHost.Core()),
          moduleLoader(modules, owner.Files(), owner.StringBackendCell(),
              owner.Bridge().FormatWorkspace(),moduleHost.Initializer()),
          services({objects, objectClass, graphClass, fifoClass, factories, directory,
              loadingFilename, scenes, sceneClass, sceneResourceClass, graphs, directors,
              translator, camera, invalidLocal, invalidNode, driver, world, frustum,
              frustumPlaneScale}, moduleLoader, modules, owner.Clock(), textures, cache),
          animationGraph(ActorGraphClassCells(),owner.AnimationRandom()) {}

    static void exitObjects(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.objectsExited) return;
        state.objectsExited = true;
        releaseArrayOnly(state.objects); //00688268: does NOT delete objects
    }
    static void exitScenes(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.scenesExited) return;
        state.scenesExited = true;
        ClearNativeActorSceneCache(); //005a3a38, release cached Ptr refs/names/Tab
    }
    static void exitGraphs(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.graphsExited) return;
        state.graphsExited = true;
        ClearNativeActorGraphCache(); //005b5aec, cached Ptr refs/names/Tab
    }
    static void exitDirectors(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.directorsExited) return;
        state.directorsExited = true;
        for (std::int32_t i = 0; i < state.directors.count; ++i)
            releaseStringOnly(state.directors.entries[i].name);
        releaseArrayOnly(state.directors); //005babd0; no invented module unload
    }
    static void exitFactories(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.factoriesExited) return;
        state.factoriesExited = true;
        releaseArrayOnly(state.factories); //006f9be4; registered factories borrowed
    }
    static void exitDirectory(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.directoryExited) return;
        state.directoryExited = true;
        releaseStringOnly(state.directory); //006f9c14, captured String allocator
    }
    static void exitAnimations(void* context){
        auto& state=*static_cast<State*>(context);
        if(state.animationsExited)return;
        state.animationsExited=true;ClearNativeActorAnimationCache();
    }
    void requireLiveRegistry() const {
        if (!initialized || objectsExited)
            throw std::logic_error("Native ActorEngine registry is unavailable before activation or after process exits");
    }
};

GameProcessActorEngine::GameProcessActorEngine(GameProcessFoundation& foundation,
    resources::ManagedTextureManager& textures, dagor_native::shaders::RenderElementCache& cache,
    NativeScoreVector& camera, dagor_native::dx9::InitializingDriver*& driver,
    const dagor_native::dx9::MatrixTransform& world)
    : state_(std::make_unique<State>(foundation, textures, cache, camera, driver, world)) {}
GameProcessActorEngine::~GameProcessActorEngine() = default;
void GameProcessActorEngine::Activate() {
    auto& state = *state_;
    if (state.objectsExited) throw std::logic_error("Cannot reactivate ActorEngine after native process exits");
    state.services.Activate();
    if (state.initialized) return;
    auto& bridge = state.foundation.Bridge();
    // Explicitly ordered original CRT slices. Each table captures its actual
    // getter's allocator; later current-manager changes do not alter cleanup.
    state.objectClass = 1; //00688232
    state.objects.initialize(bridge.RequiredManager2Allocator()); //0068823c..55
    auto exits = state.foundation.Exits();
    exits.add(exits.context, &State::exitObjects, &state); //0068825a..5f
    state.sceneResourceClass = 1; //005a3912
    state.sceneClass = 0xb885220d; //005a3a02
    state.scenes.initialize(bridge.RequiredScoreAllocator()); //005a3a0c..25
    exits.add(exits.context, &State::exitScenes, &state);
    state.graphClass = 0x20000004; //005b59fc
    state.graphs.initialize(bridge.RequiredScoreAllocator()); //005b5ac1..da
    exits.add(exits.context, &State::exitGraphs, &state);
    state.fifoClass = 0x20000153; //005bab56
    state.directors.initialize(bridge.RequiredScoreAllocator()); //005bab9c..b5
    state.translator = nullptr; //005babc5
    exits.add(exits.context, &State::exitDirectors, &state);
    state.factories.initialize(bridge.RequiredManager2Allocator()); //006f98ea..9903
    exits.add(exits.context, &State::exitFactories, &state);
    state.directory = {0, 0, nullptr, bridge.RequiredStringAllocator()}; //006f993c..997e
    exits.add(exits.context, &State::exitDirectory, &state);
    state.animations.initialize(bridge.RequiredScoreAllocator()); //005B91xx, canonical009332E0
    state.animationResources.Activate();
    InitializeActorGraphClasses(state.animationGraph.classes);
    state.animationGraph.Activate();
    exits.add(exits.context,&State::exitAnimations,&state);
    state.initialized = true;
}
void GameProcessActorEngine::RegisterSceneResourceFactories(GameProcessCarModelVisual& graph,
    GameProcessTextureResources& textures){
    auto& state=*state_;state.requireLiveRegistry();
    if(!state.sceneResources)state.sceneResources=std::make_unique<GameActorSceneResources>(graph,textures);
    state.sceneResources->Register();
}
void GameProcessActorEngine::Shutdown() {
    auto& state = *state_;
    if (!state.initialized || state.objectsExited) return;
    if (!state.graphsExited) ClearNativeActorGraphCache();
    if (!state.scenesExited) ClearNativeActorSceneCache();
    if (!state.animationsExited) ClearNativeActorAnimationCache();
    // Do not deactivate or free objects here. A CarModel may still own a DYNP
    // reference, and its real destructor must unregister from this same table.
}
GameActorEngineServices& GameProcessActorEngine::Services() noexcept { return state_->services; }
ScoreNativeTable<NativeActorReferenceObject*>& GameProcessActorEngine::Objects() {
    state_->requireLiveRegistry();
    return state_->objects;
}
const std::uint32_t& GameProcessActorEngine::ObjectClass() const noexcept { return state_->objectClass; }
const std::uint32_t& GameProcessActorEngine::SceneClass() const noexcept { return state_->sceneClass; }
const std::uint32_t& GameProcessActorEngine::SceneResourceClass() const noexcept { return state_->sceneResourceClass; }
std::int32_t GameProcessActorEngine::LiveObjects() const {
    state_->requireLiveRegistry();
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < state_->objects.count; ++i)
        if (state_->objects.entries[i]) ++count;
    return count;
}
}
