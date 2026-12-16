#include "GamePortalVisibility.h"
#include "GameApplicationWorld.h"
#include "GameMeshDagExport.h"
#include "GameShaderMeshPackingBindings.h"
#include "GameDebugDrawing.h"
#include "GamePostFXNativeDependencies.h"
#include "game/GameVehicleParameterBindings.h"
#include "game/GamePhysicalMaterialViews.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include "game/GameVehicleNativeException.h"
#include "game/GameTrackStorage.h"
#include "game/GameCubemap.h"
#include "recovery/foundation_sort.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GamePortalVisibilityServices* activeVisibility;
std::uint32_t* portalMeshOrderCell;
const dagor_native::shaders::ShaderAffineMatrix* portalIdentityCell;
NativeGameCamera* portalCameraCell;
NativeGameRenderModules* portalRenderModulesCell;
NativeGamePortalVisibilityStorage* portalStateCell;
dagor_native::dx9::InitializingDriver** portalDriverCell;
NativeScoreAllocator** portalDefaultAllocatorCell;
NativeScoreAllocator** portalManager2AllocatorCell;
NativeScoreAllocator** portalScoreAllocatorCell;
NativeScoreAllocator** portalStringAllocatorCell;
const void* portalMethods009fb960Cell;
const void* portalMethods009fb974Cell;
const void* portalMethods009f4d08Cell;
const void* portalMethods009fb990Cell;
const void* portalMethods009fb998Cell;
const void* portalMethods009fb9a0Cell;
const void* portalMethods009fb9a8Cell;
const void* portalMethods009fb9b0Cell;
const void* portalMethods009fb9b8Cell;
const void* portalMethods009fb9c0Cell;
const void* portalMethods009fb9dcCell;
const void* portalMethods009fb9f0Cell;
using lrc_score_host::insertArray;
using postfx_native_bindings::postfxSource00428f4c;
using postfx_native_bindings::postfxSource00428fa8;

void __fastcall portalReleaseMemory(void* block){lrc_score_host::releaseAnyMemory(block);}
void __cdecl portalReleaseStackMemory(void* block){lrc_score_host::releaseAnyMemory(block);}
void __fastcall portalReleaseString(NativeScoreString* value){track_storage::Release(*value);}
void __fastcall portalReleaseTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall portalReleaseStringTable(ScoreNativeTable<NativeScoreString>* table) {
    for(std::int32_t index=0;index<table->count;++index)track_storage::Release(table->entries[index]);
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall portalFormatString(NativeScoreString* text,void*,std::int32_t size,
    const char* pattern,const std::int32_t* args){lrc_score_host::formatString(text,size,pattern,args);}
void __fastcall portalAppendFormatString(NativeScoreString* text,void*,std::int32_t size,
    const char* pattern,const std::int32_t* args) {
    GamePortalVisibilityServices::Required().process.Bridge().AppendFormatString(
        *text,size,pattern,{reinterpret_cast<const unsigned char*>(args)});
}
void __fastcall portalDiagnosticContext(const char* file,std::int32_t line) {
    GamePortalVisibilityServices::Required().process.Diagnostics().SetContext(file,line);
}
void __cdecl portalDiagnosticFatal(const char* pattern,...) {
    va_list args;va_start(args,pattern);
    try {GamePortalVisibilityServices::Required().process.Diagnostics().VFatal(1,pattern,
        reinterpret_cast<const unsigned char*>(args));}
    catch(...){va_end(args);throw;}
    va_end(args);
}
void __cdecl portalConsolePrint(const char* pattern,...) {
    auto& owner=GamePortalVisibilityServices::Required();
    va_list args;va_start(args,pattern);
    try {console::VPrintConsole(owner.console,owner.consoleFormatting,pattern,
        {reinterpret_cast<const unsigned char*>(args)});}
    catch(...){va_end(args);throw;}
    va_end(args);
}
void __fastcall portalRegisterRenderModule(NativeGameRenderModules* registry,void*,NativeGameRenderModule* module) {
    RegisterGameRenderModule(*registry,module);
}
void __fastcall portalRemoveRenderModule(NativeGameRenderModules* registry,void*,NativeGameRenderModule* module) {
    RemoveGameRenderModule(*registry,module);
}
NativeScoreAllocator* __cdecl portalScoreAllocator() {
    return GamePortalVisibilityServices::Required().process.Bridge().RequiredScoreAllocator();
}
std::int32_t __cdecl portalPhysicalMaterialCount(){return GamePortalVisibilityServices::Required().materials.MaterialCount();}
std::int32_t __cdecl portalRegisterExit(void (__cdecl* callback)()) {
    GamePortalVisibilityServices::Required().RegisterExit(callback);return 0;
}
void* __cdecl portalMemoryMove(void* destination,const void* source,std::uint32_t size) {
    return std::memmove(destination,source,size);
}
void* __cdecl portalMemorySet(void* destination,std::int32_t value,std::uint32_t size) {
    return std::memset(destination,value,size);
}
std::int32_t __cdecl portalCompareText(const char* first,const char* second){return ::_stricmp(first,second);}
using PortalCompare=std::int32_t (__fastcall*)(const void*,const void*);
int comparePortal(void* context,const void* first,const void* second) {
    return reinterpret_cast<PortalCompare>(context)(first,second);
}
void __fastcall portalSort(void* entries,std::int32_t count,std::uint32_t stride,PortalCompare compare) {
    foundation::SortRecords(entries,count,stride,comparePortal,reinterpret_cast<void*>(compare));
}
#include "GamePortalVisibilityDeclarations.inc"
#include "GamePortalVisibilityUnwindActions.inc"
#include "GamePortalVisibilityUnwindInfo.inc"
#include "GamePortalVisibilityBodies.inc"

const NativeGamePortalVisibilityTagMethods tagMethods={
    reinterpret_cast<decltype(tagMethods.destroy)>(&portalNative0065c208)};
const NativeGamePortalComplexMethods complexMethods={
    reinterpret_cast<decltype(complexMethods.destroy)>(&portalNative006b5d18),
    reinterpret_cast<decltype(complexMethods.findSector)>(&portalNative006b5d88),
    reinterpret_cast<decltype(complexMethods.bindTag)>(&portalNative006b6064),
    reinterpret_cast<decltype(complexMethods.removeTag)>(&portalNative006b6154),
    reinterpret_cast<decltype(complexMethods.query)>(&portalNative006a8f60)};
const NativeGamePortalQueryMethods queryMethods={{
    reinterpret_cast<std::uintptr_t>(&portalNative006b6208),
    reinterpret_cast<std::uintptr_t>(&portalNative006b68d8),
    reinterpret_cast<std::uintptr_t>(&portalNative006b6b00),
    reinterpret_cast<std::uintptr_t>(&portalNative006b6bec),
    reinterpret_cast<std::uintptr_t>(&portalNative006b6d28),
    reinterpret_cast<std::uintptr_t>(&portalNative006b6e2c),
    reinterpret_cast<std::uintptr_t>(&portalNative006b6fb0)}};
const std::uintptr_t classifierMethods[6][2]={
    {reinterpret_cast<std::uintptr_t>(&portalNative006a9984),reinterpret_cast<std::uintptr_t>(&portalNative006a8f68)},
    {reinterpret_cast<std::uintptr_t>(&portalNative006a9c58),reinterpret_cast<std::uintptr_t>(&portalNative006a9a2c)},
    {reinterpret_cast<std::uintptr_t>(&portalNative006a9cc4),reinterpret_cast<std::uintptr_t>(&portalNative006a9db8)},
    {reinterpret_cast<std::uintptr_t>(&portalNative006a9984),reinterpret_cast<std::uintptr_t>(&portalNative006a9ed0)},
    {reinterpret_cast<std::uintptr_t>(&portalNative006a9c58),reinterpret_cast<std::uintptr_t>(&portalNative006aa92c)},
    {reinterpret_cast<std::uintptr_t>(&portalNative006aab98),reinterpret_cast<std::uintptr_t>(&portalNative004010c4)}};
const NativeGameRenderModuleLifecycleMethods renderMethods={
    reinterpret_cast<decltype(renderMethods.beforeFrame)>(&portalNative004010c4),
    reinterpret_cast<decltype(renderMethods.beginFrame)>(&portalNative004010c4),
    reinterpret_cast<decltype(renderMethods.beforeDraw)>(&portalNative00453994),
    reinterpret_cast<decltype(renderMethods.draw)>(&portalNative006aac88),
    reinterpret_cast<decltype(renderMethods.beginTick)>(&portalNative00453994),
    reinterpret_cast<decltype(renderMethods.act)>(&portalNative00453994),
    reinterpret_cast<decltype(renderMethods.name)>(&portalNative006aac80)};
const NativeGameConsoleProcessorMethods consoleMethods={
    reinterpret_cast<decltype(consoleMethods.destroy)>(&portalNative006a8e94),
    reinterpret_cast<decltype(consoleMethods.removed)>(&portalNative00453994),
    {reinterpret_cast<std::uintptr_t>(&portalNative006aaff0),reinterpret_cast<std::uintptr_t>(&portalNative0049627c)},
    reinterpret_cast<decltype(consoleMethods.command)>(&portalNative006ab240)};
const NativeGameModuleMethods moduleMethods={
    reinterpret_cast<decltype(moduleMethods.destroy)>(&portalNative006a8ef4),
    reinterpret_cast<decltype(moduleMethods.forceShutdown)>(&ForceShutdownGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.initializeMasked)>(&InitializeGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.shutdownMasked)>(&ShutdownGameNativeModule),
    reinterpret_cast<decltype(moduleMethods.name)>(&portalNative006aac80),
    reinterpret_cast<decltype(moduleMethods.initialize)>(&portalNative006ab63c),
    reinterpret_cast<decltype(moduleMethods.shutdown)>(&portalNative006ab6e0)};

struct PortalInput : NativeCameraInput {
    foundation::ByteInput* source;
    foundation::FileInput* framed;
};
void __fastcall readPortalInput(NativeCameraInput* input,void*,void* target,std::int32_t bytes) {
    static_cast<PortalInput*>(input)->source->Read(target,bytes);
}
void __fastcall seekPortalInput(NativeCameraInput* input,void*,std::int32_t bytes) {
    auto& adapter=*static_cast<PortalInput*>(input);
    if(adapter.framed) adapter.framed->SeekRelative(bytes);
    else GameApplicationWorldServices::Required().engine.SeekInputRelative(*adapter.source,bytes);
}
const NativeCameraInputMethods portalInputMethods{0,
    reinterpret_cast<decltype(NativeCameraInputMethods::read)>(&readPortalInput),{0,0,0},
    reinterpret_cast<decltype(NativeCameraInputMethods::seekRelative)>(&seekPortalInput)};
}
GamePortalVisibilityServices::GamePortalVisibilityServices(NativeGamePortalVisibilityState state,
    GameProcessFoundation& process,console::ConsoleDisplayState& console,
    console::ConsoleFormatApi consoleFormatting,GamePhysicalMaterialViews& materials) noexcept
    :state(state),process(process),console(console),consoleFormatting(consoleFormatting),materials(materials){}
GamePortalVisibilityServices::~GamePortalVisibilityServices(){Deactivate();}
void GamePortalVisibilityServices::Activate() {
    if(activeVisibility&&activeVisibility!=this)throw std::logic_error("Portal visibility owner already active");
    activeVisibility=this;
    portalStateCell=&state.registry;portalMeshOrderCell=&state.meshOrder;
    portalIdentityCell=&state.identity;portalCameraCell=&state.camera;
    portalRenderModulesCell=&state.renderModules;portalDriverCell=&state.driver;
    portalDefaultAllocatorCell=&lrc_score_host::defaultAllocator;
    portalManager2AllocatorCell=&lrc_score_host::manager2Allocator;
    portalScoreAllocatorCell=&lrc_score_host::scoreAllocator;
    portalStringAllocatorCell=&lrc_score_host::stringAllocator;
    portalMethods009fb960Cell=&complexMethods;portalMethods009fb974Cell=&queryMethods;
    portalMethods009f4d08Cell=&tagMethods;
    portalMethods009fb990Cell=classifierMethods[0];portalMethods009fb998Cell=classifierMethods[1];
    portalMethods009fb9a0Cell=classifierMethods[2];portalMethods009fb9a8Cell=classifierMethods[3];
    portalMethods009fb9b0Cell=classifierMethods[4];portalMethods009fb9b8Cell=classifierMethods[5];
    portalMethods009fb9c0Cell=&renderMethods;portalMethods009fb9dcCell=&consoleMethods;
    portalMethods009fb9f0Cell=&moduleMethods;
}
void GamePortalVisibilityServices::Deactivate() noexcept {
    if(activeVisibility!=this)return;
    activeVisibility=nullptr;portalStateCell=nullptr;portalMeshOrderCell=nullptr;
    portalIdentityCell=nullptr;portalCameraCell=nullptr;portalRenderModulesCell=nullptr;portalDriverCell=nullptr;
    portalDefaultAllocatorCell=nullptr;portalManager2AllocatorCell=nullptr;
    portalScoreAllocatorCell=nullptr;portalStringAllocatorCell=nullptr;
}
GamePortalVisibilityServices& GamePortalVisibilityServices::Required() {
    if(!activeVisibility)throw std::logic_error("Portal visibility owner is not active");return *activeVisibility;
}
void GamePortalVisibilityServices::RegisterExit(void (__cdecl* callback)()) {
    exits_.push_back(callback);
    const auto registration=process.Exits();
    registration.add(registration.context,[](void* value) {
        (*static_cast<void (__cdecl**)()>(value))();
    },&exits_.back());
}
const NativeGamePortalVisibilityTagMethods& GamePortalVisibilityTagMethods(){return tagMethods;}
const NativeGamePortalComplexMethods& GamePortalVisibilityComplexMethods(){return complexMethods;}
__declspec(naked) void InitializeGamePortalVisibilityStorage(){__asm {jmp portalNative006b6fb8}}
__declspec(naked) void RegisterGamePortalVisibilityModule(){__asm {jmp portalNative006b5cd0}}
__declspec(naked) void ClearGamePortalVisibility(){__asm {jmp portalNative006ab704}}
__declspec(naked) NativeGamePortalComplex* __fastcall LoadNativeGamePortalVisibility(NativeCameraInput*) {
    __asm {jmp portalNative006b06b4}
}
NativeGamePortalComplex* LoadGamePortalVisibility(foundation::ByteInput& input) {
    PortalInput adapter{{&portalInputMethods},&input,nullptr};return LoadNativeGamePortalVisibility(&adapter);
}
NativeGamePortalComplex* LoadGamePortalVisibility(foundation::FileInput& input) {
    PortalInput adapter{{&portalInputMethods},&input,&input};return LoadNativeGamePortalVisibility(&adapter);
}
__declspec(naked) NativeGamePortalComplex* __fastcall CreateGamePortalVisibilityComplex(NativeGameSectorGeometry*) {
    __asm {jmp portalNative006ac0ac}
}
__declspec(naked) void __fastcall DestroyGamePortalVisibilityComplex(NativeGamePortalComplex*) {
    __asm {jmp portalNative006b5d18}
}
__declspec(naked) void __fastcall DeleteGamePortalVisibilityComplex(NativeGamePortalComplex*,void*,std::uint32_t) {
    __asm {jmp portalNative006a8900}
}
__declspec(naked) void __fastcall DestroyGamePortalVisibilityTag(NativeGamePortalVisibilityTag*,void*,std::uint32_t) {
    __asm {jmp portalNative0065c208}
}
__declspec(naked) void __fastcall BindGamePortalVisibilityTag(NativeGamePortalVisibilityTag*,
    const NativeScoreVector*,float,const NativeScoreBoundingBox*) {__asm {jmp portalNative006abe94}}
__declspec(naked) void __fastcall RegisterGamePortalVisibilityTagGeometry(
    NativeGamePortalVisibilityTag*,const NativeScoreVector*,float,const NativeScoreBoundingBox*,
    const ScoreNativeTable<NativeScoreVector>*,
    const ScoreNativeTable<std::array<std::uint32_t,3>>*,std::uint8_t) {
    __asm {jmp portalNative006ab8f0}
}
__declspec(naked) void __fastcall UnregisterGamePortalVisibilityTag(NativeGamePortalVisibilityTag*) {
    __asm {jmp portalNative006ac024}
}
__declspec(naked) void __fastcall SetGamePortalCameraFrustum(const NativeScoreTransform*,
    const NativeScoreVector*,float,float,float,std::uint32_t) {
    __asm {jmp portalNative006b1c3c}
}
}
#include "GamePortalVisibility.lifted_thunks.inc"
