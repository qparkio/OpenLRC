#include "GameSceneTiming.h"
#include "GameProcessFoundation.h"
#include "GameState.h"
#include "GameGarageTextureCapture.h"
#include "GameNativeConsoleProcessors.h"
#include "GameHudState.h"
#include "LrcLog.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
struct NativeSceneTimingRecord {
    NativeGameRenderModule module;
    NativeHudSceneTiming* selected; //009a1a40, also the HUD's borrowed timing
};
static_assert(offsetof(NativeSceneTimingRecord, selected) == 0x14);

__declspec(naked) void __fastcall TimingUnusedWord(NativeGameRenderModule*,void*,std::uint32_t) {
    __asm { ret 4 } //004010c4
}
__declspec(naked) void __fastcall TimingUnused(NativeGameRenderModule*,void*) {
    __asm { ret } //00453994
}
const char* __fastcall TimingName(NativeGameRenderModule*,void*) {return "network";} //006d1240
void __fastcall TickSceneTiming(NativeGameRenderModule* module,void*) { //006d122c
    auto* selected = reinterpret_cast<NativeSceneTimingRecord*>(module)->selected;
    if (!selected) return;
    using Tick = void (__thiscall*)(NativeHudSceneTiming*,float);
    const auto tick = reinterpret_cast<Tick>(selected->methods->unknown00[1]);
    tick(selected,0.01f); //original fixed step, not presentation elapsed time
}
const NativeGameRenderModuleLifecycleMethods timingMethods{
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beforeFrame)>(TimingUnusedWord),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beginFrame)>(TimingUnusedWord),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beforeDraw)>(TimingUnused),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::draw)>(TimingUnused),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beginTick)>(TimingUnused),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::act)>(TickSceneTiming),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::name)>(TimingName)};

void __fastcall DestroyTimingConsole(NativeGameConsoleProcessor* processor,void*,std::uint32_t flags) {
    DestroyGameNativeConsoleProcessorBase(processor); //006d1160
    if(flags&1u) GameNativeConsoleProcessorBindings::Required().process.Bridge().ReleaseAnyMemory(processor);
}
void __fastcall ConsoleRemoved(NativeGameConsoleProcessor*,void*) {} //00453994
__declspec(naked) void __fastcall ConsoleUnused(NativeGameConsoleProcessor*,void*,std::uint32_t) {
    __asm { ret 4 } //004010c4
}
std::uint32_t __fastcall ConsoleFalse(NativeGameConsoleProcessor*,void*,char* const*,std::int32_t) {
    return 0; //0049627c, RET8
}
const NativeGameConsoleProcessorMethods consoleMethods{
    reinterpret_cast<decltype(NativeGameConsoleProcessorMethods::destroy)>(DestroyTimingConsole),
    reinterpret_cast<decltype(NativeGameConsoleProcessorMethods::removed)>(ConsoleRemoved),
    {reinterpret_cast<std::uintptr_t>(ConsoleUnused),reinterpret_cast<std::uintptr_t>(ConsoleFalse)},
    reinterpret_cast<decltype(NativeGameConsoleProcessorMethods::command)>(ConsoleFalse)};

struct SceneTimingOwner {
    GameProcessFoundation& process;
    NativeSceneTimingRecord& render = raceSceneTiming.get<NativeSceneTimingRecord, 0xc>();
    NativeGameConsoleProcessor& console = raceControllers.get<NativeGameConsoleProcessor, 0x64>();
    foundation::ModuleRecord& record = raceSceneTiming.get<foundation::ModuleRecord, 0x24>();
    foundation::InitializationModule binding;
    bool initialized = false;

    explicit SceneTimingOwner(GameProcessFoundation& owner)
        :process(owner),binding{record,this,
            [](foundation::InitializationModule&){return "network";},
            [](foundation::InitializationModule& m){static_cast<SceneTimingOwner*>(m.context)->Initialize();},
            [](foundation::InitializationModule& m){static_cast<SceneTimingOwner*>(m.context)->Shutdown();}} {
        //006d12b0, the original static constructor. The selected pointer is
        //shared with SelectRaceSceneTiming and every hud.getStartDelay call.
        const std::int32_t priority = 300;
        std::memcpy(render.module.unknown04,&priority,4);
        render.module.methods = reinterpret_cast<const NativeGameRenderModuleMethods*>(&timingMethods);
        render.module.mask = 3;
        const std::uint32_t flags = 3;
        std::memcpy(&render.module.flags,&flags,4);
        render.selected = nullptr;
        ConstructGameNativeConsoleProcessor(&console,nullptr,1000);
        console.virtualTable = reinterpret_cast<std::uint32_t>(&consoleMethods);
        foundation::ConstructMaskedModule(record,0xa0,100); //007a3224
        record.virtualTable = 0x009fefa8u;
        const auto exits = process.Exits();
        exits.add(exits.context,[](void* p){
            auto& self=*static_cast<SceneTimingOwner*>(p);
            DestroyGameNativeConsoleProcessorBase(&self.console); //006d1328
        },this);
        exits.add(exits.context,[](void* p){
            foundation::DestroyModuleBase(static_cast<SceneTimingOwner*>(p)->record); //006d137c
        },this);
    }
    void Initialize() { //006d13e0
        if(initialized) return;
        RegisterGameRenderModule(raceRenderModules.get<NativeGameRenderModules, 0x8>(),&render.module);
        RegisterGameNativeConsoleProcessor(&console);
        initialized = true;
        LrcLog("[SCENE_TIMING] Original network timing module registered: fixed step=0.01\n");
    }
    void Shutdown() { //006d1258, console before render record
        if(!initialized) return;
        RemoveAndNotifyGameNativeConsoleProcessor(&console);
        RemoveGameRenderModule(raceRenderModules.get<NativeGameRenderModules, 0x8>(),&render.module);
        initialized = false;
    }
};
}
void RegisterGameSceneTiming(GameProcessFoundation& process) {
    static SceneTimingOwner owner(process);
    if(&owner.process!=&process) throw std::logic_error("Scene timing belongs to another process foundation");
    process.Modules().Register(&owner.binding);
}
}
