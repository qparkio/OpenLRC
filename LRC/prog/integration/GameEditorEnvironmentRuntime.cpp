#include "GameEditorEnvironmentRuntime.h"
#include "GameProcessEditorEnvironment.h"
#include "GameProcessInput.h"
#include "GameProcessVideo.h"
#include "GameApplicationFrame.h"
#include "GameConsoleCommandNames.h"
#include "GameDebugDrawing.h"
#include "GameFlyScene.h"
#include "game/LadaGameMode.h"
#include "core/RecoveredAcceleratorRegistry.h"
#include "core/ConsoleValues.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "memory/MathArctangent.h"
#include "drv/input/RecoveredDirectInputMouse.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
GameEditorEnvironmentRuntime* activeEditorRuntime=nullptr;
NativeReplaySceneActivation** editorRuntimeCurrentScene=nullptr;
NativeEditorViewportCameraContext** editorRuntimeCurrentViewport=nullptr;
void** editorRuntimeStereoContext=nullptr;

struct NativeEditorCollectedEvents {
    std::int32_t capacity,count;
    std::uint32_t* data;
    NativeScoreAllocator* allocator;
};
static_assert(sizeof(NativeEditorCollectedEvents)==16);
//The original SEH temporary is inside the naked frame. Only its exception
//cleanup is externalized: the same captured allocation is tracked here, not
//copied into another owning Tab. The normal release remains at006f5903.
struct CollectedEventLease {
    NativeScoreAllocator* allocator=nullptr;
    void* block=nullptr;
    ~CollectedEventLease() {if(block)allocator->methods->release(allocator,block);}
};
thread_local CollectedEventLease* currentEventLease=nullptr;

void __fastcall NativeEditorActModules(NativeGameRenderModules* p,void*) {ActGameRenderModules(*p);}
void __fastcall NativeEditorPrepareModules(NativeGameRenderModules* p,void*,std::int32_t n) {PrepareGameRenderModules(*p,n);}
void __fastcall NativeEditorDrawModules(NativeGameRenderModules* p,void*) {DrawGameRenderModules(*p);}
void __cdecl NativeEditorDrawDebug() {DrawGameDebugGeometry();}
__declspec(naked) NativeReplaySceneActivation* __cdecl NativeEditorCurrentScene() {
    __asm {
        mov eax,editorRuntimeCurrentScene
        mov eax,[eax]
        ret
    }
}
__declspec(naked) NativeEditorCameraSource* __cdecl NativeEditorPrimaryCamera() {
    __asm {
        mov eax,editorRuntimeCurrentViewport
        mov eax,[eax]
        test eax,eax
        jz editor_primary_return
        mov eax,[eax+06ch]
    editor_primary_return:
        ret
    }
}
__declspec(naked) NativeEditorCameraSource* __cdecl NativeEditorOverrideCamera() {
    __asm {
        mov eax,editorRuntimeCurrentViewport
        mov eax,[eax]
        test eax,eax
        jz editor_override_return
        mov eax,[eax+070h]
    editor_override_return:
        ret
    }
}
std::uint32_t __fastcall NativeEditorSceneCamera(NativeReplaySceneActivation* p,void*,NativeScoreTransform* out) {
    return GameExtendedSceneDispatch(*p).getCamera(p,out);
}
void __fastcall NativeEditorCollectAccelerators(NativeEditorCollectedEvents* out,void*) {
    if(!currentEventLease)throw std::logic_error("Editor accelerator collection requires its native frame lease");
    auto& runtime=GameEditorEnvironmentRuntime::Required();
    auto& bridge=runtime.Bindings().consoleBindings.process.Bridge();
    input::EventIdList view{{out->capacity,out->count,reinterpret_cast<unsigned char*>(out->data)},
        &bridge.CapturedAllocator(out->allocator)};
    const auto publish=[&] {
        out->capacity=view.storage.capacity;out->count=view.storage.count;
        out->data=reinterpret_cast<std::uint32_t*>(view.storage.data);
        currentEventLease->allocator=out->allocator;currentEventLease->block=out->data;
    };
    try {input::CollectActiveAccelerators(runtime.Accelerators(),view);}
    catch (...) {publish();throw;}
    publish();
}
std::uint32_t __fastcall NativeEditorContainsAccelerator(const NativeEditorCollectedEvents* p,void*,std::uint32_t id) {
    for(std::int32_t i=0;i<p->count;++i)if(p->data[i]==id)return 1;
    return 0;
}
void __fastcall NativeEditorReleaseCollectedBlock(NativeScoreAllocator* a,void*,void* block) {
    a->methods->release(a,block);
    if(currentEventLease&&currentEventLease->block==block)currentEventLease->block=nullptr;
}
std::uint32_t __cdecl NativeEditorHasStereo() {return *editorRuntimeStereoContext!=nullptr;}
void __fastcall NativeEditorStereoDraw(NativeGameEditorRenderCallback*,void*);
[[noreturn]] void __cdecl UnavailableEditorViewportCacheBegin() {
    throw std::logic_error("Editor multiple-viewport cache0075c208 is not composed");
}
[[noreturn]] void __cdecl UnavailableEditorViewportCacheEnd() {
    throw std::logic_error("Editor multiple-viewport cache0075c3b4 is not composed");
}
[[noreturn]] std::uint32_t __fastcall UnavailableEditorViewportStart(void*,void*) {
    throw std::logic_error("Editor viewport0075bd3c native0x8c owner is not composed");
}
[[noreturn]] void __fastcall UnavailableEditorViewportEnd(void*,void*) {
    throw std::logic_error("Editor viewport0075c1d4 native0x8c owner is not composed");
}
float __cdecl NativeEditorSine(float value) {
    auto& cpu=GameEditorEnvironmentRuntime::Required().Bindings().consoleBindings.process.MathCpuClassification();
    if(math::SelectMathBackend(cpu)==math::MathBackend::Initialize)math::InitializeMathCpu(cpu);
    std::uint32_t bits;std::memcpy(&bits,&value,4);
    bits=math::SelectMathBackend(cpu)==math::MathBackend::Simd?math::SinFloatSimd(bits):math::SinFloatBaseline(bits);
    std::memcpy(&value,&bits,4);return value;
}
void __fastcall NativeEditorBegin(NativeGameEditorEnvironment*,void*);
void __fastcall NativeEditorRebuildTransform(NativeGameEditorEnvironment*,void*);
void __fastcall NativeEditorDraw(NativeGameEditorEnvironment*,void*);
void __fastcall NativeEditorBeforeRender(NativeGameEditorRenderCallback*,void*);
void __fastcall NativeEditorAfterRender(NativeGameEditorRenderCallback*,void*);
void __cdecl NativeEditorApplyFog();
void __cdecl NativeEditorConfigureFog();
void __stdcall NativeEditorSetPositionInverse(float,float,float);
void __fastcall NativeEditorModuleBeforeFrame(NativeGameRenderModule*,void*,std::int32_t);
void __fastcall NativeEditorModuleBeforeDraw(NativeGameRenderModule*,void*);
void __fastcall NativeEditorModuleDraw(NativeGameRenderModule*,void*);
void __stdcall NativeEditorDrawMarker(float,float,float,float,std::uint32_t);
void __fastcall NativeEditorViewportBeforeDraw(const NativeScoreTransform*,const NativeScoreTransform*);
void __fastcall NativeEditorViewportDraw(const NativeScoreTransform*,const NativeScoreTransform*);
void __cdecl NativeEditorViewportBeforeFrame();
#include "GameEditorEnvironmentFrameNative.inc"

void __fastcall NativeEditorStereoDraw(NativeGameEditorRenderCallback* p,void*) {
    const auto& settings=GameEditorEnvironmentRuntime::Required().Settings();
    if(settings.stereoContext&&!settings.stereoSuppressed)
        throw std::logic_error("Editor stereo00800ac8 requires its actual stereo/cutscene renderer");
    NativeEditorBeforeRender(p,nullptr);NativeEditorAfterRender(p,nullptr); //00800ab6..ac4
}
void __fastcall painterBegin(NativeGameEditorEnvironment* p,void*) {GameEditorEnvironmentRuntime::Required().Begin(*p);}
__declspec(naked) void __fastcall empty0(void*,void*) {__asm ret} //00453994
__declspec(naked) void __fastcall empty1(void*,void*,std::uint32_t) {__asm ret 4} //004010c4
__declspec(naked) void __fastcall empty2(void*,void*,std::uint32_t,std::uint32_t) {__asm ret 8} //0070310c
void __fastcall painterDraw(NativeGameEditorEnvironment* p,void*) {GameEditorEnvironmentRuntime::Required().Draw(*p);}
void __fastcall painterDestroy(NativeGameEditorEnvironment* p,void*,std::uint32_t flags) {
    GameProcessEditorEnvironment::Required().DestroyNativeController(p,flags);
}
struct EditorPainterMethods {
    void (__thiscall* begin)(NativeGameEditorEnvironment*);
    void (__thiscall* unused)(NativeGameEditorEnvironment*,std::uint32_t,std::uint32_t);
    void (__thiscall* draw)(NativeGameEditorEnvironment*);
    void (__thiscall* prepare)(NativeGameEditorEnvironment*,std::int32_t);
    void (__thiscall* bind)(NativeGameEditorEnvironment*);
    void (__thiscall* replaced)(NativeGameEditorEnvironment*,std::uint32_t);
    void (__thiscall* destroy)(NativeGameEditorEnvironment*,std::uint32_t);
};
const EditorPainterMethods editorPainterTable{
    reinterpret_cast<decltype(EditorPainterMethods::begin)>(painterBegin),
    reinterpret_cast<decltype(EditorPainterMethods::unused)>(empty2),
    reinterpret_cast<decltype(EditorPainterMethods::draw)>(painterDraw),
    reinterpret_cast<decltype(EditorPainterMethods::prepare)>(PrepareGameEditorEnvironmentCamera),
    reinterpret_cast<decltype(EditorPainterMethods::bind)>(BindGameEditorEnvironmentCamera),
    reinterpret_cast<decltype(EditorPainterMethods::replaced)>(empty1),
    reinterpret_cast<decltype(EditorPainterMethods::destroy)>(painterDestroy)};
struct EditorCallbackMethods {
    void (__thiscall* before)(NativeGameEditorRenderCallback*);
    void (__thiscall* after)(NativeGameEditorRenderCallback*);
};
const EditorCallbackMethods editorCallbackTable{
    reinterpret_cast<decltype(EditorCallbackMethods::before)>(NativeEditorBeforeRender),
    reinterpret_cast<decltype(EditorCallbackMethods::after)>(NativeEditorAfterRender)};
const char* __fastcall moduleName(NativeGameRenderModule*,void*) {return "editmode";}
const NativeGameRenderModuleLifecycleMethods editorModuleTable{
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beforeFrame)>(NativeEditorModuleBeforeFrame),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beginFrame)>(empty1),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beforeDraw)>(NativeEditorModuleBeforeDraw),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::draw)>(NativeEditorModuleDraw),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::beginTick)>(empty0),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::act)>(empty0),
    reinterpret_cast<decltype(NativeGameRenderModuleLifecycleMethods::name)>(moduleName)};
struct EditorModuleRecord {
    NativeGameRenderModule prefix;
    std::uint32_t words14[4];
    std::uint8_t markerFrames,padding25[3];
};
static_assert(sizeof(EditorModuleRecord)==0x28&&offsetof(EditorModuleRecord,markerFrames)==0x24);
static_assert(sizeof(EditorPainterMethods)==0x1c&&offsetof(EditorPainterMethods,destroy)==0x18);
static_assert(sizeof(EditorCallbackMethods)==8);

constexpr const char* acceleratorNames[10]={"forward","backward","left","right","up","down",
    "world_up","world_down","turbo","hand_brakes"};
const char* eventName(std::uint16_t command) {return command<10?acceleratorNames[command]:nullptr;}
void enumerateEvents(input::EventIdList& list,std::uint32_t base) {
    auto& tab=list.storage;const auto old=tab.count;const auto limit=old+10;
    if(tab.capacity<limit) {
        const auto capacity=(limit+7)&~7;
        auto& a=*list.allocator;auto* block=a.reallocate(a.context,tab.data,static_cast<std::uint32_t>(capacity)*4);
        const auto bytes=a.getSize(a.context,block); //original calls even after failure
        if(!block) {
            const auto index=foundation::InsertRecords(tab,a,tab.count,10,4,nullptr,8);
            //Original stops at invalid native memory after a terminal append
            //failure. Do not manufacture ten accelerators or an owning buffer.
            if(index<0)throw foundation::StreamError("Editor accelerator006f1acc allocation failure");
            for(std::int32_t i=index;i<tab.count;++i)
                reinterpret_cast<std::uint32_t*>(tab.data)[i]=base|static_cast<std::uint32_t>(i-index);
            return;
        }
        tab.capacity=static_cast<std::int32_t>(bytes/4);tab.data=static_cast<unsigned char*>(block);
    }
    tab.count=limit;
    for(std::int32_t i=old;i<tab.count;++i)reinterpret_cast<std::uint32_t*>(tab.data)[i]=base|static_cast<std::uint32_t>(i-old);
}
input::AcceleratorLocalization& localization() {
    auto* p=GameEditorEnvironmentRuntime::Required().Bindings().localization;
    if(!p||!p->selectScope||!p->acquire||!p->text||!p->release)
        throw std::logic_error("Original accelerator localization catalog006dcb6c is not composed");
    return *p;
}
void assignLocalized(NativeScoreString& out,const char* key) {
    auto& locale=localization();const auto token=locale.acquire(locale.context,key,true);
    try {
        auto& bridge=GameProcessEditorEnvironment::Required().Foundation().Bridge();
        auto storage=foundation::RawStorage{out.capacity,out.count,reinterpret_cast<unsigned char*>(out.characters)};
        foundation::AssignStringStorage(storage,bridge.CapturedAllocator(out.allocator),locale.text(locale.context,token));
        out.capacity=storage.capacity;out.count=storage.count;out.characters=reinterpret_cast<char*>(storage.data);
    } catch (...) {locale.release(locale.context,token);throw;}
    locale.release(locale.context,token);
}
std::uint32_t* __fastcall groupBase(input::AcceleratorGroupRecord*,void*,std::uint32_t* out) {*out=0xb65b0000;return out;}
void __fastcall groupScope(input::AcceleratorGroupRecord*,void*) {
    auto& l=localization();l.selectScope(l.context,"/accgrp",true);l.selectScope(l.context,"flymode",true);
}
void __fastcall groupTitle(input::AcceleratorGroupRecord*,void*,NativeScoreString* out) {assignLocalized(*out,"_group");}
std::uint32_t __fastcall groupCommandTitle(input::AcceleratorGroupRecord*,void*,std::uint32_t command,NativeScoreString* out) {
    if(const auto* key=eventName(static_cast<std::uint16_t>(command))){assignLocalized(*out,key);return 1;}return 0;
}
std::uint32_t __fastcall groupShortTitle(input::AcceleratorGroupRecord*,void*,std::uint32_t command,NativeScoreString* out) {
    if(const auto* key=eventName(static_cast<std::uint16_t>(command))) {
        const auto path=std::string("_short/")+key;assignLocalized(*out,path.c_str());return 1;
    }return 0;
}
const char* __fastcall groupName(input::AcceleratorGroupRecord*,void*) {return "flymode";}
const char* __fastcall groupEventName(input::AcceleratorGroupRecord*,void*,std::uint32_t command) {
    return eventName(static_cast<std::uint16_t>(command));
}
void __fastcall groupEnumerate(input::AcceleratorGroupRecord*,void*,NativeEditorCollectedEvents* out,std::uint32_t base) {
    auto& bridge=GameProcessEditorEnvironment::Required().Foundation().Bridge();
    input::EventIdList view{{out->capacity,out->count,reinterpret_cast<unsigned char*>(out->data)},&bridge.CapturedAllocator(out->allocator)};
    enumerateEvents(view,base);out->capacity=view.storage.capacity;out->count=view.storage.count;
    out->data=reinterpret_cast<std::uint32_t*>(view.storage.data);
}
const std::uintptr_t editorAcceleratorTable[9]={
    reinterpret_cast<std::uintptr_t>(groupBase),reinterpret_cast<std::uintptr_t>(groupScope),
    reinterpret_cast<std::uintptr_t>(groupTitle),reinterpret_cast<std::uintptr_t>(groupCommandTitle),
    reinterpret_cast<std::uintptr_t>(groupShortTitle),reinterpret_cast<std::uintptr_t>(groupName),
    reinterpret_cast<std::uintptr_t>(groupEventName),reinterpret_cast<std::uintptr_t>(groupEnumerate),
    reinterpret_cast<std::uintptr_t>(empty1)};
struct NativeEditorAcceleratorMethods {
    std::uint32_t* (__thiscall* base)(input::AcceleratorGroupRecord*,std::uint32_t*);
    void (__thiscall* scope)(input::AcceleratorGroupRecord*);
    void (__thiscall* title)(input::AcceleratorGroupRecord*,NativeScoreString*);
    std::uint32_t (__thiscall* commandTitle)(input::AcceleratorGroupRecord*,std::uint32_t,NativeScoreString*);
    std::uint32_t (__thiscall* shortTitle)(input::AcceleratorGroupRecord*,std::uint32_t,NativeScoreString*);
    const char* (__thiscall* name)(input::AcceleratorGroupRecord*);
    const char* (__thiscall* event)(input::AcceleratorGroupRecord*,std::uint32_t);
    void (__thiscall* enumerate)(input::AcceleratorGroupRecord*,NativeEditorCollectedEvents*,std::uint32_t);
    void (__thiscall* dispatch)(input::AcceleratorGroupRecord*,std::uint32_t);
};
static_assert(sizeof(NativeEditorAcceleratorMethods)==0x24);
static_assert(offsetof(NativeEditorAcceleratorMethods,name)==0x14);
static_assert(offsetof(NativeEditorAcceleratorMethods,enumerate)==0x1c);
const NativeEditorAcceleratorMethods& acceleratorMethods(const input::AcceleratorGroupRecord& value) {
    if(!value.virtualTable)throw std::logic_error("Native accelerator group has no callable method table");
    return *reinterpret_cast<const NativeEditorAcceleratorMethods*>(value.virtualTable);
}
void __fastcall consoleCollect(NativeGameConsoleProcessor*,void*,NativeConsoleCommandNameArray*);
std::uint32_t __fastcall consoleHelp(NativeGameConsoleProcessor*,void*,char* const* args,std::int32_t count) {
    return GameEditorEnvironmentRuntime::Required().Help(args,count);
}
std::uint32_t __fastcall consoleCommand(NativeGameConsoleProcessor*,void*,char* const* args,std::int32_t count) {
    return GameEditorEnvironmentRuntime::Required().Command(args,count);
}
const NativeGameConsoleProcessorMethods editorConsoleTable{
    reinterpret_cast<decltype(NativeGameConsoleProcessorMethods::destroy)>(DeleteGameNativeConsoleProcessor),
    reinterpret_cast<decltype(NativeGameConsoleProcessorMethods::removed)>(empty0),
    {reinterpret_cast<std::uintptr_t>(consoleCollect),reinterpret_cast<std::uintptr_t>(consoleHelp)},
    reinterpret_cast<decltype(NativeGameConsoleProcessorMethods::command)>(consoleCommand)};

float bitsFloat(std::uint32_t bits) {float result;std::memcpy(&result,&bits,4);return result;}
foundation::Color32 colorFromBits(std::uint32_t bits) {foundation::Color32 value;std::memcpy(&value,&bits,4);return value;}
std::uint32_t colorBits(foundation::Color32 value) {std::uint32_t bits;std::memcpy(&bits,&value,4);return bits;}
//006f89fe..8a4b plus006f8f7a..92: preserve the native x*x+y*y,
//then+z*z order and its actual x87 stack, including the zero branch.
void normalizeLight(NativeScoreVector& out,double z) {
    auto* p=&out;const float zero=0.0f;
    __asm {
        mov ecx,p
        fld qword ptr z
        fld dword ptr [ecx]
        fld st(0)
        fmul st,st
        fld dword ptr [ecx+4]
        fld st(0)
        fmul st,st
        faddp st(2),st
        fld st(3)
        fmul st,st
        faddp st(2),st
        fxch st(1)
        fsqrt
        fld dword ptr zero
        fcom st(1)
        fnstsw ax
        sahf
        jz editor_light_zero
        fstp st(0)
        fdiv st(2),st
        fdiv st(1),st
        fdivp st(3),st
        jmp editor_light_store
    editor_light_zero:
        fstp st(4)
        fstp st(2)
        fstp st(1)
        fstp st(0)
        fld dword ptr zero
        fld dword ptr zero
        fxch st(2)
        fxch st(1)
    editor_light_store:
        fxch st(1)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}
float periodStep(double period) {
    const auto numerator=bitsFloat(0x40c90fdb),denominator=100.0f;float result;
    __asm {
        fld qword ptr period
        fmul dword ptr denominator
        fld dword ptr numerator
        fdivrp st(1),st
        fstp result
    }
    return result;
}
}

struct GameEditorEnvironmentRuntime::State {
    GameProcessEditorEnvironment& owner;
    NativeEditorEnvironmentRuntimeBindings bindings;
    NativeEditorEnvironmentSettings settings;
    std::array<std::uint8_t,256> pressedKeys{}; //the separate original009b28a0,notGUIbitset
    input::AcceleratorRuntime accelerators;
    input::AcceleratorStartupState acceleratorStartup{};
    NativeScoreAllocator* nativeDefault=nullptr;
    foundation::ContainerAllocator* defaultView=nullptr;
    NativeGameConsoleProcessor* console=nullptr; //009a1ee4
    EditorModuleRecord* module=nullptr; //009a1ee8
    dx::Texture2DRecord* grid=nullptr; //009a1eec
    input::AcceleratorGroupRecord* group=nullptr; //009a1f7c
    bool initialized=false,shuttingDown=false;
    bool consoleRegistered=false,moduleRegistered=false,groupRegistered=false;
    bool groupExit=false,bindingExit=false;
    State(GameProcessEditorEnvironment& o,NativeEditorEnvironmentRuntimeBindings b)
        :owner(o),bindings(b),accelerators{{{},nullptr},{},nullptr,pressedKeys,
            {this,BaseId,Name,EventName,Enumerate,Dispatch},this,Diagnostic} {}
    static State& At(void* p){return *static_cast<State*>(p);}
    //The sole registry can contain other genuine native EventGroups. Forward
    //the original slots; do not relabel every registered group as flymode.
    static std::uint32_t BaseId(void*,input::AcceleratorGroupRecord& group){
        std::uint32_t value;acceleratorMethods(group).base(&group,&value);return value;}
    static const char* Name(void*,input::AcceleratorGroupRecord& group){return acceleratorMethods(group).name(&group);}
    static const char* EventName(void*,input::AcceleratorGroupRecord& group,std::uint16_t v){return acceleratorMethods(group).event(&group,v);}
    static void Enumerate(void* context,input::AcceleratorGroupRecord& group,input::EventIdList& out,std::uint32_t base){
        auto& bridge=At(context).owner.Foundation().Bridge();
        NativeEditorCollectedEvents view{out.storage.capacity,out.storage.count,
            reinterpret_cast<std::uint32_t*>(out.storage.data),bridge.NativeAllocatorForBackend(*out.allocator)};
        const auto publish=[&]{out.storage={view.capacity,view.count,reinterpret_cast<unsigned char*>(view.data)};
            out.allocator=&bridge.CapturedAllocator(view.allocator);};
        try{acceleratorMethods(group).enumerate(&group,&view,base);}catch(...){publish();throw;}
        publish();
    }
    static void Dispatch(void*,input::AcceleratorGroupRecord& group,std::uint16_t v){acceleratorMethods(group).dispatch(&group,v);}
    static void Diagnostic(void*,input::AcceleratorDiagnostic,std::uint32_t,const char*,const char*) {
        throw foundation::StreamError("Native accelerator diagnostic reached in editor key registry");
    }
    static foundation::ContainerAllocator& StartupAllocator(void* p){return At(p).owner.Foundation().Manager2Backend();} //007a7e38/M2
    static void RegisterExit(void* p,input::AcceleratorExitOperation operation) {
        auto& self=At(p);auto exits=self.owner.Foundation().Exits();
        if(operation==input::AcceleratorExitOperation::ReleaseGroups)
            exits.add(exits.context,ExitGroups,p);
        else exits.add(exits.context,ExitBindings,p);
    }
    static void ExitGroups(void* p) {
        auto& self=At(p);if(self.groupExit)return;
        input::ReleaseAcceleratorGroupsAtExit(self.accelerators);
        self.accelerators.groups.storage={};self.groupExit=true; //hostretire after genuine release
    }
    static void ExitBindings(void* p) {
        auto& self=At(p);if(self.bindingExit)return;
        input::ReleaseAcceleratorBindingsAtExit(self.accelerators);
        self.accelerators.bindings={};self.bindingExit=true;
    }
    static void Shrink(void* context,void* block,std::uint32_t bytes) {
        auto& runtime=GameEditorEnvironmentRuntime::Required();auto& f=runtime.Bindings().consoleBindings.process;
        //Both tabs capture getter007a7e38/M2. M2 is an actual global allocator
        //whose native+18 is007a7c64. Do not use the bridge's opaque zero slot.
        if(context!=f.Manager2Backend().context)
            throw std::logic_error("Editor accelerator shrink has a foreign captured allocator");
        memory::ShrinkGlobal(f.MemoryState(),f.MemoryPlatform(),block,bytes);
    }
    input::AcceleratorConfiguration Configuration() {
        return {owner.Foundation().IniFiles(),owner.Foundation().IniFiles(),defaultView,bindings.savesDisabled,Shrink};
    }
    void Check() const {
        if(shuttingDown)throw std::logic_error("Editor runtime has been retired");
        if(activeEditorRuntime!=&owner.Runtime())throw std::logic_error("Editor runtime lost its canonical binding");
    }
    void ValidateController(const NativeGameEditorEnvironment& value) const {
        if(!initialized||owner.CameraState().controller!=&value||!owner.OwnsPreparedController(&value)||value.methods!=&editorPainterTable)
            throw std::logic_error("Editor painter is not the actual published native controller");
        if(!value.renderCallback||value.renderCallback->methods!=&editorCallbackTable||value.renderCallback->environment!=&value)
            throw std::logic_error("Editor painter has no genuine two-slot rendering callback");
    }
    void BindCells();
};

GameEditorEnvironmentRuntime::GameEditorEnvironmentRuntime(GameProcessEditorEnvironment& owner,
    NativeEditorEnvironmentRuntimeBindings bindings):state_(std::make_unique<State>(owner,bindings)) {
    if(activeEditorRuntime)throw std::logic_error("Only one canonical EditorEnvironment/accelerator runtime is allowed");
    if(&bindings.consoleBindings.process!=&owner.Foundation()||&bindings.camera.state.driver!=&bindings.video.Driver().current)
        throw std::logic_error("Editor environment must borrow the sole Foundation and video driver");
    if(&GameEditorEnvironmentCameraServices::Required()!=&bindings.camera)
        throw std::logic_error("Editor camera bodies must have their same canonical active binding");
    auto& state=*state_;state.BindCells();
    input::AcceleratorStartupBindings startup{&state,State::StartupAllocator,State::RegisterExit};
    input::InitializeAccelerators(state.accelerators,state.acceleratorStartup,startup);
    activeEditorRuntime=this;
}
GameEditorEnvironmentRuntime::~GameEditorEnvironmentRuntime() {
    //The process must keep this owner alive through Foundation.RunProcessExits.
    //After explicit Shutdown the native exit callbacks still address this State.
    Shutdown();if(activeEditorRuntime==this)activeEditorRuntime=nullptr;
}
GameEditorEnvironmentRuntime& GameEditorEnvironmentRuntime::Required() {
    if(!activeEditorRuntime)throw std::logic_error("Full native EditorEnvironment runtime is not composed");
    return *activeEditorRuntime;
}
bool GameEditorEnvironmentRuntime::Initialized()const noexcept{return state_->initialized;}
NativeEditorEnvironmentSettings& GameEditorEnvironmentRuntime::Settings()noexcept{return state_->settings;}
input::AcceleratorRuntime& GameEditorEnvironmentRuntime::Accelerators()noexcept{return state_->accelerators;}
std::array<std::uint8_t,256>& GameEditorEnvironmentRuntime::AcceleratorPressedKeys()noexcept{return state_->pressedKeys;}
const NativeEditorEnvironmentRuntimeBindings& GameEditorEnvironmentRuntime::Bindings()const noexcept{return state_->bindings;}

void GameEditorEnvironmentRuntime::Initialize() {
    auto& s=*state_;s.Check();
    if(s.initialized||s.owner.CameraState().controller)throw std::logic_error("Editor initialization would replace a live native controller");
    auto& f=s.owner.Foundation();auto* a=f.Bridge().RequiredManager2Allocator();
    if(!s.console) {
        s.console=static_cast<NativeGameConsoleProcessor*>(a->methods->allocate(a,8));
        if(s.console) {
            ConstructGameNativeConsoleProcessor(s.console,nullptr,1000);
            s.console->virtualTable=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&editorConsoleTable));
        }
    }
    RegisterGameNativeConsoleProcessor(s.console);s.consoleRegistered=s.console!=nullptr;
    try {
        foundation::IniReader ini;ini.LoadFileAndSelect("land.cfg","light",f.IniFiles());
        s.settings.lightDirection.x=static_cast<float>(ScoreIniReal(ini,"dirx",-0.2f));
        s.settings.lightDirection.y=static_cast<float>(ScoreIniReal(ini,"diry",-2.0f));
        normalizeLight(s.settings.lightDirection,ScoreIniReal(ini,"dirz",1.0f));
        s.settings.sunColor={static_cast<float>(ScoreIniReal(ini,"sunr",1)),static_cast<float>(ScoreIniReal(ini,"sung",0.9f)),static_cast<float>(ScoreIniReal(ini,"sunb",0.8f))};
        s.settings.ambientColor={static_cast<float>(ScoreIniReal(ini,"ambr",0.1f)),static_cast<float>(ScoreIniReal(ini,"ambg",0.17f)),static_cast<float>(ScoreIniReal(ini,"ambb",0.2f))};
        s.settings.backgroundColor=0xff000000u|static_cast<std::uint32_t>(ini.GetInt("backr",50))<<16|
            static_cast<std::uint32_t>(ini.GetInt("backg",150))<<8|static_cast<std::uint32_t>(ini.GetInt("backb",200));
        NativeEditorConfigureFog();ini.Clear();
        ini.LoadFileAndSelect("editor.cfg","grid",f.IniFiles());
        if(const auto* name=ini.GetString("tex"))s.grid=dx::LoadRendererTexture(s.bindings.video.Images(),name,0x481,0,1);
        s.settings.gridStep=static_cast<float>(ScoreIniReal(ini,"step",2));
        s.settings.pointRadius=static_cast<float>(ScoreIniReal(ini,"ptrad",0.5f));
        s.settings.drawHiddenGrid=ini.GetBool("drawhidden",true);
        s.settings.gridColors[0]=colorBits(ini.GetColor("color1",colorFromBits(0xffffff00)));s.settings.gridColors[1]=colorBits(ini.GetColor("color2",colorFromBits(0xff0080ff)));
        s.settings.hiddenGridColors[0]=colorBits(ini.GetColor("hcolor1",colorFromBits(0xff000000)));s.settings.hiddenGridColors[1]=colorBits(ini.GetColor("hcolor2",colorFromBits(0xffffffff)));
        s.settings.pointColors[0]=colorBits(ini.GetColor("ptcolor1",colorFromBits(0xff0080ff)));s.settings.pointColors[1]=colorBits(ini.GetColor("ptcolor2",colorFromBits(0xffffff00)));
        s.settings.handlePointSize=static_cast<float>(ScoreIniReal(ini,"hpsize",0.01f));
        s.settings.handlePointColors[0]=colorBits(ini.GetColor("hpcolor1",colorFromBits(0xff64ff64)));s.settings.handlePointColors[1]=colorBits(ini.GetColor("hpcolor2",colorFromBits(0x64000000)));
        s.settings.pointPeriodStep=periodStep(ScoreIniReal(ini,"period",2));
        ini.LoadFileAndSelect("editor.cfg","freelook",f.IniFiles());
        auto& defaults=s.owner.Defaults();
        const auto pos=ini.GetPoint3("pos",{defaults.position.x,defaults.position.y,defaults.position.z});
        defaults.position={pos.x,pos.y,pos.z};
        const auto radians=bitsFloat(0x3c8efa35);
        defaults.horizontalAngle=static_cast<float>(ScoreIniReal(ini,"hangle",0)*radians);
        defaults.verticalAngle=static_cast<float>(ScoreIniReal(ini,"vangle",0)*radians);
        ini.Clear();
        auto* controller=s.owner.PrepareControllerData();
        if(controller) {
            controller->methods=&editorPainterTable;
            if(controller->renderCallback)controller->renderCallback->methods=&editorCallbackTable;
        }
        s.owner.CameraState().controller=controller;
        SetGameVideoFramePainter(reinterpret_cast<dx::VideoFramePainter*>(controller)); //same verified+00 identity
        if(!s.group) {
            s.group=static_cast<input::AcceleratorGroupRecord*>(a->methods->allocate(a,8));
            if(s.group){s.group->virtualTable=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(editorAcceleratorTable));s.group->dirty=0;}
        }
        auto config=s.Configuration();input::RegisterAcceleratorGroup(s.accelerators,config,s.group);s.groupRegistered=s.group!=nullptr;
        if(!s.module) {
            s.module=static_cast<EditorModuleRecord*>(a->methods->allocate(a,0x28));
            if(s.module) {
                s.module->prefix.methods=reinterpret_cast<const NativeGameRenderModuleMethods*>(&editorModuleTable);
                const std::int32_t priority=1000;const std::uint32_t flags=0x13;
                std::memcpy(s.module->prefix.unknown04,&priority,4);s.module->prefix.mask=1;
                std::memcpy(&s.module->prefix.flags,&flags,4);s.module->markerFrames=0;
            }
        }
        RegisterGameRenderModule(s.bindings.camera.state.renderModules,s.module?&s.module->prefix:nullptr);
        s.moduleRegistered=s.module!=nullptr;s.initialized=true;
    } catch (...) {Release();throw;}
}
void GameEditorEnvironmentRuntime::Release() {
    auto& s=*state_;if(s.shuttingDown)return;
    if(s.consoleRegistered){RemoveAndNotifyGameNativeConsoleProcessor(s.console);s.consoleRegistered=false;}
    if(s.moduleRegistered){RemoveGameRenderModule(s.bindings.camera.state.renderModules,&s.module->prefix);s.moduleRegistered=false;}
    if(s.groupRegistered) {
        auto config=s.Configuration();input::UnregisterAcceleratorGroups(s.accelerators,config,0xb65b0000,true);s.groupRegistered=false;
    }
    auto state=s.owner.CameraState();auto* controller=state.controller;
    if(reinterpret_cast<dx::VideoFramePainter*>(controller)==s.bindings.video.Painter())SetGameVideoFramePainter(nullptr);
    if(controller){s.owner.DestroyNativeController(controller,1);state.controller=nullptr;}
    if(s.grid){dx::ReleaseRendererTexture(s.grid);s.grid=nullptr;} //hostretire sole freed pointer for repeatinit
    s.initialized=false;
}
void GameEditorEnvironmentRuntime::Shutdown() {
    auto& s=*state_;if(s.shuttingDown)return;Release();
    //006f4b60 leaves its three lazy auxiliary cells allocated. Their storage is
    //owned here until final process shutdown; remove all published borrowers
    //before reclaiming the captured allocations. Accelerator Tabs themselves
    //remain owned by their original CRT finalizers and outlive this call.
    auto& bridge=s.owner.Foundation().Bridge();
    if(s.console){DestroyGameNativeConsoleProcessorBase(s.console);bridge.ReleaseAnyMemory(s.console);s.console=nullptr;}
    if(s.group){bridge.ReleaseAnyMemory(s.group);s.group=nullptr;}
    if(s.module){bridge.ReleaseAnyMemory(s.module);s.module=nullptr;}
    s.shuttingDown=true;
}
void GameEditorEnvironmentRuntime::Begin(NativeGameEditorEnvironment& value) {
    auto& s=*state_;s.Check();s.ValidateController(value);s.BindCells();
    if(currentEventLease)throw std::logic_error("Nested editor native BeginFrame is not an original caller contract");
    CollectedEventLease lease;currentEventLease=&lease;
    try {NativeEditorBegin(&value,nullptr);}catch (...){currentEventLease=nullptr;throw;}
    currentEventLease=nullptr;
}
void GameEditorEnvironmentRuntime::Draw(NativeGameEditorEnvironment& value) {
    auto& s=*state_;s.Check();s.ValidateController(value);s.BindCells();
    if(s.settings.stereoContext&&!s.settings.stereoSuppressed)
        throw std::logic_error("Editor stereo00800ac8 full cutscene context is unresolved");
    if(!s.settings.stereoContext&&s.settings.viewportCount)
        throw std::logic_error("Editor multiple-viewport0075bd3c/0075c1d4/cache family is unresolved");
    NativeEditorDraw(&value,nullptr);
}
void GameEditorEnvironmentRuntime::SetAngles(float h,float v) {
    auto& s=*state_;s.Check();if(auto* p=s.owner.CameraState().controller){p->horizontalAngle=h;p->verticalAngle=v;}
    //006f48c4 returns without changing the five defaults when no controller exists.
}
void GameEditorEnvironmentRuntime::SetPosition(float x,float y,float z) {
    auto& s=*state_;s.Check();if(auto* p=s.owner.CameraState().controller)p->position={x,y,z};
    //006f7c1c returns when null; only006f48e0 has a default-position branch.
}
void GameEditorEnvironmentRuntime::SetPositionAndInverse(float x,float y,float z) {
    state_->Check();state_->BindCells();NativeEditorSetPositionInverse(x,y,z);
}

void GameEditorEnvironmentRuntime::State::BindCells() {
    auto& camera=bindings.camera.state;auto& defaults=owner.Defaults();
    nativeDefault=owner.Foundation().Bridge().DefaultAllocator();
    defaultView=&owner.Foundation().Bridge().CapturedAllocator(nativeDefault);
    editorRuntimeCurrentScene=&camera.currentScene;editorRuntimeCurrentViewport=&camera.currentViewport;
    editorRuntimeStereoContext=&settings.stereoContext;
    editorRuntimeModules=&camera.renderModules;
    editorRuntimeSqrtMantissas=owner.Foundation().MathTables().SqrtMantissas().data();
#define EDITOR_CELL(address,value) editorRuntimeCell##address=&(value)
    EDITOR_CELL(0092CFEC,camera.farPlane);EDITOR_CELL(0092CFFC,camera.nearPlane);
    EDITOR_CELL(0092D000,settings.fogStartFactor);EDITOR_CELL(0092D004,settings.fogDistance);
    EDITOR_CELL(0092D17C,bindings.useFog);EDITOR_CELL(0092D310,settings.pointRadius);
    EDITOR_CELL(0092D320,settings.flyInertia);EDITOR_CELL(0092D324,settings.superZoom);
    EDITOR_CELL(0092D328,settings.maximumZoom);EDITOR_CELL(0092D32C,settings.stopInertia);
    EDITOR_CELL(0092D330,settings.flySpeed);EDITOR_CELL(0092D33C,settings.turboSpeed);
    EDITOR_CELL(0092D348,camera.overridePreparation);EDITOR_CELL(0092D34C,settings.pointPeriodStep);
    EDITOR_CELL(0092D358,camera.perspective);EDITOR_CELL(0092D35C,camera.viewportScaleX);
    EDITOR_CELL(0092D360,camera.viewportScaleY);
    EDITOR_CELL(00979A2C,bindings.fogColor);EDITOR_CELL(00979A30,bindings.fogPipeline);
    EDITOR_CELL(00979A34,bindings.appliedFogMode);EDITOR_CELL(00979A38,settings.appliedLinearFogStart);
    EDITOR_CELL(00979A3C,settings.appliedLinearFogEnd);EDITOR_CELL(00979A40,bindings.appliedFogDensity);
    EDITOR_CELL(009A1218,bindings.video.Globals().capability02000000);
    EDITOR_CELL(009A1EC8,defaults.position.x);EDITOR_CELL(009A1ECC,defaults.position.y);
    EDITOR_CELL(009A1ED0,defaults.position.z);EDITOR_CELL(009A1ED4,owner.CameraState().controller);
    EDITOR_CELL(009A1ED8,settings.pointColors[0]);EDITOR_CELL(009A1EDC,settings.pointColors[1]);
    EDITOR_CELL(009A1EE0,settings.backgroundColor);EDITOR_CELL(009A1F80,settings.positionFilter);
    EDITOR_CELL(009A1F88,settings.viewportOriginX);EDITOR_CELL(009A1F8C,settings.viewportOriginY);
    EDITOR_CELL(009B2D04,camera.currentViewport);EDITOR_CELL(009B2DE4,settings.viewportCount);
    EDITOR_CELL(009B2DE8,settings.viewportData);EDITOR_CELL(009B560C,camera.driver);
    EDITOR_CELL(009B5610,bindings.video.Globals().capabilityFlags2Bit3);
    EDITOR_CELL(009B6A28,nativeDefault);EDITOR_CELL(009B8840,bindings.input.Mouse().state.buttons);
#undef EDITOR_CELL
    //The camera is the verified single0x6c object. These words are views into
    //that same object, not independent camera/projection or shadow matrices.
    auto* cameraBytes=reinterpret_cast<unsigned char*>(&camera.camera);
    editorRuntimeCell009799C0=cameraBytes+0x00;editorRuntimeCell009799C4=cameraBytes+0x04;
    editorRuntimeCell009799C8=cameraBytes+0x08;editorRuntimeCell009799CC=cameraBytes+0x0c;
    editorRuntimeCell009799D0=cameraBytes+0x10;editorRuntimeCell009799D4=cameraBytes+0x14;
    editorRuntimeCell009799D8=cameraBytes+0x18;editorRuntimeCell009799DC=cameraBytes+0x1c;
    editorRuntimeCell009799E0=cameraBytes+0x20;editorRuntimeCell009799E4=cameraBytes+0x24;
    editorRuntimeCell009799E8=cameraBytes+0x28;editorRuntimeCell009799EC=cameraBytes+0x2c;
    editorRuntimeCell009799F0=cameraBytes+0x30;editorRuntimeCell009799F4=cameraBytes+0x34;
    editorRuntimeCell009799F8=cameraBytes+0x38;editorRuntimeCell009799FC=cameraBytes+0x3c;
    editorRuntimeCell00979A00=cameraBytes+0x40;editorRuntimeCell00979A04=cameraBytes+0x44;
    editorRuntimeCell00979A08=cameraBytes+0x48;editorRuntimeCell00979A0C=cameraBytes+0x4c;
    editorRuntimeCell00979A10=cameraBytes+0x50;editorRuntimeCell00979A14=cameraBytes+0x54;
    editorRuntimeCell00979A18=cameraBytes+0x58;editorRuntimeCell00979A1C=cameraBytes+0x5c;
    editorRuntimeCell00979A20=cameraBytes+0x60;editorRuntimeCell00979A24=cameraBytes+0x64;
    editorRuntimeCell00979A28=cameraBytes+0x68;
    editorRuntimeCell009A1ED9=reinterpret_cast<unsigned char*>(&settings.pointColors[0])+1;
    editorRuntimeCell009A1EDA=reinterpret_cast<unsigned char*>(&settings.pointColors[0])+2;
    editorRuntimeCell009A1EDD=reinterpret_cast<unsigned char*>(&settings.pointColors[1])+1;
    editorRuntimeCell009A1EDE=reinterpret_cast<unsigned char*>(&settings.pointColors[1])+2;
}

namespace {
constexpr const char* consoleNames[10]={"pos","flyspeed","turbospeed","anginert","angstopinert",
    "flyinert","stopinert","maxzoom","superzoom","fov"};
constexpr const char* consoleHelpText[10]={
    "\npos [{<y>|<x> <z>|<x> <y> <z>}]","\nflyspeed [<speed_kph>]","\nturbospeed [<speed_kph>]",
    "\nanginert [<anginertia_k(one or both)>]","\nangstopinert [<angstopinertia_k(one or both)>]",
    "\nflyinert [<fly_inertia_k>]","\nstopinert [<stop_inertia_k>]","\nmaxzoom [<zoom_factor>]",
    "\nsuperzoom [<zoom_factor>]","\nfov [<cotg>]"}; //actual00a01bc0..ce4
// Native +08 uses IMemAlloc pointers in the array and each String.
void __fastcall consoleCollect(NativeGameConsoleProcessor*, void*, NativeConsoleCommandNameArray* out) {
    auto& bridge=GameProcessEditorEnvironment::Required().Foundation().Bridge();
    for (const auto* name : consoleNames) {
        AppendConsoleCommandName(*out, bridge, bridge.StringAllocator(), name);
    }
}
float originalAtan(GameProcessFoundation& foundation,float value) {
    auto& cpu=foundation.MathCpuClassification();
    if(math::SelectMathBackend(cpu)==math::MathBackend::Initialize)math::InitializeMathCpu(cpu);
    std::uint32_t bits;std::memcpy(&bits,&value,4);
    bits=math::SelectMathBackend(cpu)==math::MathBackend::Simd?math::AtanFloatSimd(bits):math::AtanFloatBaseline(bits);
    std::memcpy(&value,&bits,4);return value;
}
//0079b8e4/0079bb2c use the original CRT %g formatting then SetString.
//These leaves are not a new INI parser; the sole recovered writer owns IO.
void writeReal(foundation::IniWriter& ini,const char* key,float value) {
    char text[80];std::snprintf(text,sizeof text,"%g",static_cast<double>(value));ini.SetString(key,text,-1);
}
void writePoint(foundation::IniWriter& ini,const char* key,const NativeScoreVector& p) {
    char text[160];std::snprintf(text,sizeof text,"%g,%g,%g",static_cast<double>(p.x),static_cast<double>(p.y),static_cast<double>(p.z));
    ini.SetString(key,text,-1);
}
}
void GameEditorEnvironmentRuntime::CollectCommands(console::ConsoleStringArray& out) {
    state_->Check();
    auto& foundation = state_->owner.Foundation();
    for (const auto* name : consoleNames) {
        AppendConsoleCommandName(out, foundation.StringBackend(), name);
    }
}
std::uint32_t GameEditorEnvironmentRuntime::Help(char* const* args,std::int32_t count) {
    state_->Check();if(count<1)return 0;
    for(std::int32_t i=0;i<10;++i)if(!::_stricmp(args[0],consoleNames[i])) {
        console::WriteConsoleText(state_->bindings.console,consoleHelpText[i]);return 1;
    }
    return 0;
}
std::uint32_t GameEditorEnvironmentRuntime::Command(char* const* args,std::int32_t count) {
    auto& s=*state_;s.Check();if(count<1)return 0;
    const auto is=[&](const char* name){return !::_stricmp(args[0],name);};
    const auto real=[&](std::int32_t index){return console::ParseReal(args[index]);};
    auto& target=s.bindings.console;const auto format=s.bindings.consoleFormat;
    if(is("pos")) {
        NativeScoreVector pos{};if(auto* p=s.owner.CameraState().controller)pos=p->position;
        if(count==2)pos.y=static_cast<float>(real(1));
        else if(count==3){pos.x=static_cast<float>(real(1));pos.z=static_cast<float>(real(2));}
        else if(count==4){pos.x=static_cast<float>(real(1));pos.y=static_cast<float>(real(2));pos.z=static_cast<float>(real(3));}
        SetPositionAndInverse(pos.x,pos.y,pos.z);MoveGameFlySceneOrigin(&pos);
        console::PrintConsole(target,format,"\n(%.2f %.2f %.2f)",static_cast<double>(pos.x),static_cast<double>(pos.y),static_cast<double>(pos.z));
    } else if(is("logpos")) {
        NativeScoreVector read{};if(auto* p=s.owner.CameraState().controller)read=p->position; //native has no print call
    } else if(is("savepos")) {
        if(auto* p=s.owner.CameraState().controller) {
            auto& defaults=s.owner.Defaults();defaults.position=p->position;
            defaults.horizontalAngle=p->horizontalAngle;defaults.verticalAngle=p->verticalAngle;
            foundation::IniWriter ini(s.owner.Foundation().IniFiles());
            if(!s.bindings.savesDisabled&&ini.Open("editor.cfg")&&ini.SelectSection("freelook")) {
                writePoint(ini,"pos",defaults.position);
                const auto degrees=bitsFloat(0x42652ee0);
                writeReal(ini,"hangle",defaults.horizontalAngle*degrees);writeReal(ini,"vangle",defaults.verticalAngle*degrees);
            }
        }
    } else if(is("view")) {
        if(count==3){const auto h=static_cast<float>(real(1))*bitsFloat(0x3c8efa35);const auto v=static_cast<float>(real(2)*bitsFloat(0x3c8efa35));SetAngles(h,v);}
    } else if(is("flyspeed")||is("turbospeed")) {
        auto& value=is("flyspeed")?s.settings.flySpeed:s.settings.turboSpeed;
        double diagnostic=static_cast<double>(value)*360.0;
        if(count>1){const auto parsed=real(1)/360.0;
            value=parsed>0?static_cast<float>(parsed):(is("flyspeed")?0.04f:0.5f);
            //006f4042/40c6 use FST,not FSTP: printing keeps the original
            //parsed value before its float store rounding.
            diagnostic=(parsed>0?parsed:static_cast<double>(value))*360.0;}
        console::PrintConsole(target,format,is("flyspeed")?"\nflyspeed=%.2f kph":"\nturbospeed=%.2f kph",diagnostic);
    } else if(is("anginert")||is("angstopinert")) {
        auto& a=is("anginert")?s.settings.angularInertiaX:s.settings.angularStopInertiaX;
        auto& b=is("anginert")?s.settings.angularInertiaY:s.settings.angularStopInertiaY;
        if(count>1){float parsed=static_cast<float>(real(1));if(!(parsed>0))parsed=0;else if(parsed>=1)parsed=bitsFloat(0x3f7fff58);
            if(count>2)(void)real(2);a=b=parsed;} //original discards second parser result
        console::PrintConsole(target,format,is("anginert")?"\nanginert=%.5f %.5f":"\nangstopinert=%.5f %.5f",static_cast<double>(a),static_cast<double>(b));
    } else if(is("flyinert")||is("stopinert")) {
        auto& value=is("flyinert")?s.settings.flyInertia:s.settings.stopInertia;
        if(count>1){const auto parsed=real(1);value=parsed>0?(parsed<1?static_cast<float>(parsed):bitsFloat(0x3f7fff58)):0;}
        console::PrintConsole(target,format,is("flyinert")?"\nflyinert=%.5f":"\nstopinert=%.5f",static_cast<double>(value));
    } else if(is("maxzoom")||is("superzoom")) {
        auto& value=is("maxzoom")?s.settings.maximumZoom:s.settings.superZoom;
        if(count>1){const auto parsed=real(1);value=static_cast<float>(parsed<1?1:parsed);}
        console::PrintConsole(target,format,is("maxzoom")?"\nmaxzoom=%.1f":"\nsuperzoom=%.1f",static_cast<double>(value));
    } else if(is("fog")) {
        if(count>1)s.bindings.useFog=console::ParseBoolean(args[1]);
        console::PrintConsole(target,format,"\nfog=%d",static_cast<std::uint32_t>(s.bindings.useFog));
    } else if(is("fogcol")) {
        if(count<4)console::WriteConsoleText(target,"\nfogcol r g b [a] (0...255)");
        else {
            const auto r=static_cast<std::uint32_t>(console::ParseInteger(args[1]))&255u;
            const auto g=static_cast<std::uint32_t>(console::ParseInteger(args[2]))&255u;
            const auto b=static_cast<std::uint32_t>(console::ParseInteger(args[3]))&255u;
            const auto a=count<5?255u:static_cast<std::uint32_t>(console::ParseInteger(args[4]));
            s.settings.backgroundColor=r<<16|g<<8|b|a<<24;NativeEditorConfigureFog();
        }
    } else if(is("edmode")) {
        if(count<2) {
            auto* source=OverrideGameEditorCameraSource();if(!source)source=PrimaryGameEditorCameraSource();
            const char* name="<none>";
            if(source) {
                //Actual viewport source+04 name,not a semantic C++ vtable.
                using Name=const char* (__thiscall*)(NativeEditorCameraSource*);
                auto method=reinterpret_cast<const Name*>(source->methods)[1];name=method(source);
            }
            console::PrintConsole(target,format,"\nCurrent mode: %s",name);
        } else throw std::logic_error("Editor edmode0075b8e4/0075b74c/0075b7b4 viewport registry is unresolved");
    } else if(is("fov")) {
        double perspective=s.bindings.camera.state.perspective;
        if(count>1){perspective=real(1);s.bindings.camera.state.perspective=static_cast<float>(perspective);
            s.bindings.projectionHalfFov=originalAtan(s.owner.Foundation(),static_cast<float>(1.0/perspective));}
        console::PrintConsole(target,format,"\nPersp ctg=%g (%.4f deg)",perspective,
            static_cast<double>(s.bindings.projectionHalfFov)*2.0*57.3); //actualdouble00904b60
    } else return 0;
    return 1;
}
}
