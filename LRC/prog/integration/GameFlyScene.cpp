#include "GameFlyScene.h"
#include "GameEditorEnvironment.h"
#include "GameNativeInverseMath.h"
#include "game/LadaGameMode.h"
#include <cstring>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
GameFlySceneServices* activeFlyScene;
float* flyMovementParameters;
void __fastcall destroyFly(NativeReplaySceneActivation* self,void*,std::uint32_t flags) {
    GameFlySceneServices::Required().Destroy(static_cast<NativeGameFlyScene*>(self),flags);
}
const char* __fastcall flyName(NativeReplaySceneActivation*,void*) { return "flymode"; } //006d14f0
void __fastcall emptyScene(NativeReplaySceneActivation*,void*) {} //00453994
std::uint8_t __fastcall flyMouse(NativeReplaySceneActivation*,void*,float,float,
    std::uint32_t,std::uint32_t,events::EventRecord*) { return 1; } //006d14f8,RET14
std::uint8_t __fastcall baseKey(NativeReplaySceneActivation*,void*,std::int32_t,
    std::uint32_t,events::EventRecord*) { return 0; } //00492ed0,RET0c
std::uint8_t __fastcall baseShortcut(NativeReplaySceneActivation*,void*,const std::int32_t*) { return 0; } //0048fda8,RET4
std::uint8_t __fastcall hiddenCursor(NativeReplaySceneActivation*,void*) { return 0; } //007ef7e8
std::uint8_t __cdecl flyConsoleVisible() {
    auto& controls=GameFlySceneServices::Required().console;
    auto* display=console::GetConsoleDisplay(controls.display); //0067d06c
    return display?static_cast<std::uint8_t>(controls.renderer.visible(controls.renderer.context,display)):0;
}
std::uint8_t __fastcall flyShortcutPressed(const std::int32_t* id) {
    return input::IsGuiShortcutPressed(*id,GameFlySceneServices::Required().shortcuts.runtime);
}
void __stdcall flySetEnvironmentAngles(float horizontal,float vertical) {
    SetGameEditorCameraAngles(horizontal,vertical); //006f48c4, original RET8
}
void __stdcall flySetEnvironmentPosition(float x,float y,float z) {
    SetGameEditorCameraPosition(x,y,z); //006f7c1c, original RET0c
}
#include "GameFlySceneKernels.inc"
const NativeGameExtendedSceneMethods flyMethods{
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::destroy)>(&destroyFly),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::name)>(&flyName),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::activate)>(&emptyScene),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::deactivate)>(&emptyScene),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::mouse)>(&flyMouse),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::key)>(&baseKey),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::shortcut)>(&baseShortcut),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::beginFrame)>(&flyBeginFrame),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::update)>(&emptyScene),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::render)>(&emptyScene),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::getCamera)>(&flyGetCamera),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::setCamera)>(&flySetCamera),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::showCursor)>(&hiddenCursor)};
const char* moduleName(foundation::InitializationModule&) { return "flymode"; } //006d1d90
void moduleInitialize(foundation::InitializationModule& m) { static_cast<GameFlySceneServices*>(m.context)->Initialize(); }
void moduleShutdown(foundation::InitializationModule& m) { static_cast<GameFlySceneServices*>(m.context)->Shutdown(); }
//006d13fc installs009c93d8 after destroying the nine ClassIds. Its observed
//base activation prefix is maintained solely as the native destructor token.
void __fastcall destroyBaseScene(NativeReplaySceneActivation* self,void*,std::uint32_t flags);
const NativeGameExtendedSceneMethods destroyedSceneMethods{
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::destroy)>(&destroyBaseScene),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::name)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::activate)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::deactivate)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::mouse)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::key)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::shortcut)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::beginFrame)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::update)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::render)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::getCamera)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::setCamera)>(&_purecall),
    reinterpret_cast<decltype(NativeGameExtendedSceneMethods::showCursor)>(&_purecall)}; //009c93d8
void __fastcall destroyBaseScene(NativeReplaySceneActivation* self,void*,std::uint32_t flags) { //0048e0ac
    self->methods=reinterpret_cast<const NativeReplaySceneActivationMethods*>(&destroyedSceneMethods);
    if(flags&1) GameFlySceneServices::Required().foundation.ReleaseAnyMemory(self);
}
}
GameFlySceneServices::GameFlySceneServices(GameFlySceneState state,GameFoundationBridge& foundation,
    foundation::ModuleRegistry& modules,input::GuiShortcutCreationContext& shortcuts,
    console::ConsoleControlsContext& console,NativeGameCamera& camera)
    : state(state),foundation(foundation),modules(modules),shortcuts(shortcuts),console(console),camera(camera) {}
GameFlySceneServices::~GameFlySceneServices() { Deactivate(); }
void GameFlySceneServices::Activate() {
    if(activeFlyScene&&activeFlyScene!=this) throw std::logic_error("FlyScene services are already active");
    activeFlyScene=this; flyMovementParameters=state.movementParameters;
}
void GameFlySceneServices::Deactivate() noexcept {
    if(activeFlyScene==this) { activeFlyScene=nullptr; flyMovementParameters=nullptr; }
}
GameFlySceneServices& GameFlySceneServices::Required() {
    if(!activeFlyScene) throw std::logic_error("FlyScene services are required");
    return *activeFlyScene;
}
void GameFlySceneServices::RegisterModule() { //006d2444
    if(!state.module) {
        auto* memory=foundation.Manager2Allocator();
        state.module=static_cast<foundation::ModuleRecord*>(memory->methods->allocate(memory,0x10));
        if(state.module) {
            foundation::ConstructMaskedModule(*state.module,0x11,100);
            state.module->virtualTable=0x9ff090u;
        }
    }
    if(state.module&&!binding_) binding_=std::make_unique<foundation::InitializationModule>(
        foundation::InitializationModule{*state.module,this,&moduleName,&moduleInitialize,&moduleShutdown});
    modules.Register(binding_.get());
}
void GameFlySceneServices::Initialize() { //006d1d98
    InitializeGameEditorEnvironment(); //006f8958
    if(!state.fly) {
        auto* allocator=foundation.Manager2Allocator();
        state.fly=static_cast<NativeGameFlyScene*>(allocator->methods->allocate(allocator,0x78));
        if(state.fly) {
            state.fly->methods=reinterpret_cast<const NativeReplaySceneActivationMethods*>(&flyMethods);
            for(auto& id:state.fly->shortcutClasses) id=-1;
        }
    }
    auto& fly=*state.fly; //native allocation failure also dereferences the publishedNULL
    std::memset(&fly.camera,0,sizeof(fly.camera));
    fly.camera.columns[0]=fly.camera.columns[4]=fly.camera.columns[8]=1.0f;
    std::memset(&fly.velocity,0,0x1c); //+2c..44 only
    static const char* const names[]{"fly/move_left","fly/move_right","fly/move_up","fly/move_down",
        "fly/move_forw","fly/move_rev","fly/turbo","fly/move_w_up","fly/move_w_down"};
    for(std::int32_t index=0;index<9;++index) {
        const auto previous=fly.shortcutClasses[index];
        fly.shortcutClasses[index]=shortcuts.runtime.names->Acquire(names[index]);
        if(previous!=-1) shortcuts.runtime.names->Release(previous);
    }
    fly.shortcutSet=input::CreateGuiShortcutSet("flymode",fly.shortcutClasses,9,shortcuts);
    input::EnableGuiShortcutSet(fly.shortcutSet,shortcuts.runtime);
    RegisterScene(&fly);
    SetGameSceneActivation(&fly);
}
void GameFlySceneServices::Shutdown() { //006d2140
    ReleaseGameEditorEnvironment();
    auto* fly=state.fly;
    if(fly) {
        if(GameCurrentScene()==fly&&GameCurrentScene()) SetGameSceneActivation(nullptr);
        for(std::int32_t index=0;index<state.scenes.count;++index)
            if(state.scenes.entries[index]==fly) state.scenes.entries[index]=nullptr;
    }
    input::RemoveGuiShortcutSet(fly->shortcutSet,shortcuts.runtime);
    fly->shortcutSet=nullptr;
    state.scenes.release();
}
void GameFlySceneServices::RegisterScene(NativeReplaySceneActivation* scene) { //006d21d4
    if(!scene) return;
    for(std::int32_t index=0;index<state.scenes.count;++index)
        if(state.scenes.entries[index]==scene) return;
    state.scenes.append(scene);
}
NativeReplaySceneActivation* GameFlySceneServices::FindScene(const char* name) { //006d22e0
    if(name) for(std::int32_t index=0;index<state.scenes.count;++index) {
        auto* scene=state.scenes.entries[index];
        if(!::_stricmp(name,GameExtendedSceneDispatch(*scene).name(scene))) return state.scenes.entries[index];
    }
    return nullptr;
}
void GameFlySceneServices::Toggle() { //006d2334
    if(GameCurrentScene()==state.fly) {
        if(state.previous) { SetGameSceneActivation(state.previous); state.previous=nullptr; }
    } else {
        state.previous=GameCurrentScene();
        if(state.fly) flyMethods.setCamera(state.fly,&camera.inverse);
        SetGameSceneActivation(state.fly);
    }
}
void GameFlySceneServices::MoveOrigin(const NativeScoreVector& origin) { //006d23a8
    if(!state.fly||state.fly!=GameCurrentScene()) return;
    NativeScoreTransform captured;
    flyMethods.getCamera(state.fly,&captured);
    std::memcpy(captured.columns+9,&origin,12);
    std::memcpy(&state.fly->camera,&captured,48);
}
void GameFlySceneServices::Destroy(NativeGameFlyScene* fly,std::uint32_t flags) { //006d13fc
    for(auto index=8;index>=0;--index) {
        const auto id=fly->shortcutClasses[index];
        if(id!=-1) shortcuts.runtime.names->Release(id);
    }
    fly->methods=reinterpret_cast<const NativeReplaySceneActivationMethods*>(&destroyedSceneMethods);
    if(flags&1) foundation.ReleaseAnyMemory(fly);
}
void ToggleGameFlyScene() { GameFlySceneServices::Required().Toggle(); }
void __fastcall RegisterGameScene(NativeReplaySceneActivation* scene) { GameFlySceneServices::Required().RegisterScene(scene); }
NativeReplaySceneActivation* __fastcall FindGameScene(const char* name) { return GameFlySceneServices::Required().FindScene(name); }
void __fastcall MoveGameFlySceneOrigin(const NativeScoreVector* origin) { GameFlySceneServices::Required().MoveOrigin(*origin); }
const NativeGameExtendedSceneMethods& GameFlySceneMethods() noexcept { return flyMethods; }
}
