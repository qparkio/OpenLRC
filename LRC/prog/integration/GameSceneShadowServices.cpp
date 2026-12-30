#include "GameSceneShadowServices.h"
#include "GameProcessCityShadowRenderer.h"
#include "GameProcessCityShadowTree.h"
#include "GameApplicationWorld.h"
#include "GameProcessFoundation.h"
#include "GameRenderBatch.h"
#include "GameApplicationScene.h"
#include "game/GameCubemap.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehicleNativeException.h"
#include "game/GamePlayerCar.h"
#include "game/GameRendererRoutines.h"
#include "recovery/foundation_sort.h"
#include "include/native_shader_globals.h"
#include "Shaders/MaterialElement.h"
#include <windows.h>
#include <mmsystem.h>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace shaders=dagor_native::shaders;
GameSceneShadowServices* activeShadows;
GameProcessCityShadowRenderer* activeRendererLeaf;
std::uint8_t* shadowEnabledCell;
NativeGameHdrTextureOwner** shadowHdrCell;
NativeGameOpaqueRenderGate** shadowRenderGateCell;
std::uint8_t* shadowScratchInitializedCell;
ScoreNativeTable<NativeGameSceneShadowSourceGeometry*>* shadowScratchBase;
NativeGameSceneShadowRenderer** shadowRendererCell;
const std::uint32_t* shadowSqrtBase;
dagor_native::dx9::InitializingDriver** shadowDriverCell;
NativeScoreAllocator** shadowDefaultAllocatorCell;
NativeScoreAllocator** shadowScoreAllocatorCell;
NativeScoreAllocator** shadowTemporaryAllocatorCell;
using lrc_score_host::insertArray;

GameProcessFoundation& rendererProcess() {
    return activeRendererLeaf?activeRendererLeaf->Foundation():GameSceneShadowServices::Required().process;
}
GameShaderMaterialServices& rendererMaterials() {
    return activeRendererLeaf?activeRendererLeaf->Materials():GameSceneShadowServices::Required().materials;
}
GameRenderCacheServices& rendererCache() {
    return activeRendererLeaf?activeRendererLeaf->RenderCache():GameSceneShadowServices::Required().render;
}
bool sameRendererOwners(GameSceneShadowServices& full,GameProcessCityShadowRenderer& leaf) {
    return &full.state.renderer==&leaf.RendererCell() && &full.process==&leaf.Foundation() &&
        &full.materials==&leaf.Materials() && &full.render==&leaf.RenderCache();
}
void bindRendererCells(GameProcessCityShadowRenderer& owner) {
    shadowRendererCell=&owner.RendererCell();shadowDriverCell=&owner.RenderCache().declarations.driver;
    shadowDefaultAllocatorCell=&lrc_score_host::defaultAllocator;
    shadowScoreAllocatorCell=&lrc_score_host::scoreAllocator;
    shadowTemporaryAllocatorCell=&lrc_score_host::temporaryAllocator;
}

void __fastcall shadowReleaseMemory(void* memory){lrc_score_host::releaseAnyMemory(memory);}
void __cdecl shadowReleaseStackMemory(void* memory){lrc_score_host::releaseAnyMemory(memory);}
void __fastcall shadowReleaseTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall shadowAddReference(NativeActorReferenceObject* object){AddActorReference(object);}
void __fastcall shadowReleaseReference(NativeActorReferenceObject* object){ReleaseActorReference(object);}
void __fastcall shadowReleaseReferenceHandle(NativeActorReferenceObject** handle) {
    auto* previous=*handle;
    *handle=nullptr;
    if(previous)ReleaseActorReference(previous);
}
void* __cdecl shadowMemoryMove(void* destination,const void* source,std::uint32_t size) {
    return std::memmove(destination,source,size);
}
std::int32_t __cdecl shadowCrtRandom(){return std::rand();} //007be1aa, linked CRT TLS seed
void __fastcall shadowDiagnosticContext(const char* source,std::int32_t line) {
    rendererProcess().Diagnostics().SetContext(source,line);
}
void __cdecl shadowDiagnosticFatal(const char* format,...) {
    va_list args;va_start(args,format);
    try {rendererProcess().Diagnostics().VFatal(1,format,
        reinterpret_cast<const unsigned char*>(args));}
    catch(...){va_end(args);throw;}
    va_end(args);
}
using ShadowExit=void (__cdecl*)();
void __cdecl shadowNative0066a88c();
void runShadowExit(void* callback){reinterpret_cast<ShadowExit>(callback)();}
std::int32_t __cdecl shadowRegisterExit(ShadowExit callback) {
    auto& service=GameSceneShadowServices::Required();
    auto exits=service.process.Exits();
    if (callback==&shadowNative0066a88c) {
        //0066A88C frees only the process scratch Tab. Capture that table's
        //identity now: scene deactivation clears the rendering asm bindings
        //before CRT exits run, but the table and its allocator still live.
        exits.add(exits.context,[](void* context) {
            auto* table=static_cast<ScoreNativeTable<NativeGameSceneShadowSourceGeometry*>*>(context);
            if (table->entries) table->allocator->methods->release(table->allocator,table->entries);
            table->entries=nullptr;
            table->capacity=table->count=0;
        },&service.state.scratch);
    } else exits.add(exits.context,runShadowExit,reinterpret_cast<void*>(callback));
    return 0;
}
using ShadowCompare=std::int32_t (__fastcall*)(const void*,const void*);
int compareShadow(void* context,const void* first,const void* second) {
    return reinterpret_cast<ShadowCompare>(context)(first,second);
}
void __fastcall shadowSort(void* entries,std::int32_t count,std::uint32_t stride,ShadowCompare compare) {
    foundation::SortRecords(entries,count,stride,compareShadow,reinterpret_cast<void*>(compare));
}
foundation::DataBlock* __fastcall shadowLoadBlock(void* storage,void*,const char* path) {
    static_assert(sizeof(foundation::DataBlock)<=0x30);
    auto* block=new(storage) foundation::DataBlock;
    try {LoadGameDataBlockFile(*block,path);}
    catch(...){block->~DataBlock();throw;}
    return block;
}
void __fastcall shadowDestroyBlock(foundation::DataBlock* block){block->~DataBlock();}
foundation::DataBlock* __fastcall shadowGetOrAddBlock(foundation::DataBlock* block,void*,const char* name) {
    return &block->GetOrAddBlock(name);
}
std::uint8_t __fastcall shadowGetBool(const foundation::DataBlock* block,void*,const char* key,std::uint8_t value) {
    return block->GetBool(key,value!=0)?1u:0u;
}
float __fastcall shadowGetReal(const foundation::DataBlock* block,void*,const char* key,float fallback) {
    return block->GetReal(key,fallback);
}
//0068dfcc: ECX source,EDX line; name and raw texture are stack arguments.
//The two original ctor calls require RET8,not a two-register signature.
std::int32_t __fastcall shadowRegisterTexture(const char* source,std::int32_t line,
    const char* name,dagor_native::dx9::Texture2DRecord* texture) {
    rendererProcess().Diagnostics().SetContext(source,line);
    return resources::RegisterManagedTexture(rendererMaterials().textures,name,
        reinterpret_cast<resources::RawTexture>(texture));
}
//0068e124 unregisters the managed name; the raw texture is released by the
//next original virtual+04 call. It is not the0068e150 variant Release API.
void __fastcall shadowReleaseManagedTexture(const char* source,std::int32_t line,std::int32_t id) {
    rendererProcess().Diagnostics().SetContext(source,line);
    resources::UnregisterManagedTexture(rendererMaterials().textures,id);
}
std::int32_t __fastcall shadowFindShaderName(const char* name) {
    return shaders::FindMaterialShaderName(rendererMaterials().names,name);
}
bool __fastcall shadowShaderInteger(std::int32_t id,std::int32_t value) {
    return shaders::SetShaderGlobalInteger(rendererMaterials().globals,id,value);
}
bool __fastcall shadowShaderVector(std::int32_t id,const std::uint32_t* value) {
    return shaders::SetShaderGlobalVector(rendererMaterials().globals,id,value);
}
bool __fastcall shadowShaderTexture(std::int32_t id,std::int32_t value) {
    return shaders::SetShaderGlobalTexture(rendererMaterials().globals,id,value);
}
bool __fastcall shadowShaderReal(std::int32_t id,void*,float value) {
    return shaders::SetShaderGlobalReal(rendererMaterials().globals,id,value);
}
std::int32_t __fastcall shadowDeclaration(const shaders::ShaderVertexChannel* channels,std::int32_t count,
    std::int32_t stride) {
    auto& declarations=rendererCache().declarations;
    if(stride<0)stride=shaders::ShaderMeshChannelStride(channels,count);
    const auto index=shaders::FindOrCreateShaderMeshDeclaration(declarations,channels,count,stride);
    return declarations.declarations[index].driverHandle; //006650b0 returns driver handle
}
std::int32_t __fastcall shadowChannelStride(const shaders::ShaderVertexChannel* channels,std::int32_t count) {
    return shaders::ShaderMeshChannelStride(channels,count);
}
void bindShadowMath() {
    shadowSqrtBase=GameSceneShadowServices::Required().process.MathTables().SqrtMantissas().data();
}

#include "GameSceneShadowsDeclarations.inc"
#include "GameSceneShadowsUnwindActions.inc"
#include "GameSceneShadowsUnwindInfo.inc"
#include "GameSceneShadowsMath.inc"
}
void BindNativeCityShadowRendererLeaf(GameProcessCityShadowRenderer& owner) {
    if(activeRendererLeaf&&activeRendererLeaf!=&owner)
        throw std::logic_error("A different canonical native shadow renderer leaf is already active");
    if(activeShadows&&!sameRendererOwners(*activeShadows,owner))
        throw std::logic_error("Full scene shadows must borrow the same native renderer leaf cell and owners");
    activeRendererLeaf=&owner;bindRendererCells(owner);
}
void UnbindNativeCityShadowRendererLeaf(GameProcessCityShadowRenderer& owner) {
    if(activeRendererLeaf!=&owner)return;
    if(activeShadows)
        throw std::logic_error("Detach full scene shadow services before shutting down their renderer leaf");
    activeRendererLeaf=nullptr;shadowRendererCell=nullptr;shadowDriverCell=nullptr;
    shadowDefaultAllocatorCell=nullptr;shadowScoreAllocatorCell=nullptr;shadowTemporaryAllocatorCell=nullptr;
}
GameSceneShadowServices::GameSceneShadowServices(NativeGameSceneShadowState nativeState,
    GameProcessFoundation& process,GameApplicationWorldServices& world,
    GameVehiclePhysicalRuntime& physical,GameRenderCacheServices& render,
    GameShaderMaterialServices& materials) noexcept
    :state(nativeState),process(process),world(world),physical(physical),render(render),materials(materials){}
GameSceneShadowServices::~GameSceneShadowServices(){Deactivate();}
void GameSceneShadowServices::Activate() {
    if(activeShadows&&activeShadows!=this)throw std::logic_error("Scene shadow owner already active");
    if(activeRendererLeaf&&!sameRendererOwners(*this,*activeRendererLeaf))
        throw std::logic_error("Full scene shadows must borrow the canonical native renderer leaf cell and owners");
    activeShadows=this;
    shadowEnabledCell=&physical.state.sceneShadowsEnabled;
    shadowHdrCell=&physical.cubemap.state.hdr;
    shadowRenderGateCell=&physical.applicationScene.state.renderGate;
    shadowScratchInitializedCell=&state.scratchInitialized;
    shadowScratchBase=&state.scratch;shadowRendererCell=&state.renderer;
    shadowDriverCell=&render.declarations.driver;
    shadowDefaultAllocatorCell=&lrc_score_host::defaultAllocator;
    shadowScoreAllocatorCell=&lrc_score_host::scoreAllocator;
    shadowTemporaryAllocatorCell=&lrc_score_host::temporaryAllocator;
}
void GameSceneShadowServices::Deactivate() noexcept {
    if(activeShadows==this){
        activeShadows=nullptr;shadowEnabledCell=nullptr;shadowHdrCell=nullptr;shadowRenderGateCell=nullptr;
        shadowScratchInitializedCell=nullptr;shadowScratchBase=nullptr;shadowSqrtBase=nullptr;
        if(activeRendererLeaf)bindRendererCells(*activeRendererLeaf);
        else {
            shadowRendererCell=nullptr;shadowDriverCell=nullptr;shadowDefaultAllocatorCell=nullptr;
            shadowScoreAllocatorCell=nullptr;shadowTemporaryAllocatorCell=nullptr;
        }
    }
}
GameSceneShadowServices& GameSceneShadowServices::Required() {
    if(!activeShadows)throw std::logic_error("Canonical native scene shadow owner required");
    return *activeShadows;
}
void __fastcall QueueGameSceneShadow(streaming::StreamingScene* scene,void*,NativePhysicalSecondaryController* caster) {
    auto& nativeScene=GameSceneShadowServices::Required().world.engine.ShaderScene(*scene);
    QueueNativeGameSceneShadow(&nativeScene,nullptr,caster);
}
void __fastcall DrawGameSceneShadows(streaming::StreamingScene* scene) {
    auto& nativeScene=GameSceneShadowServices::Required().world.engine.ShaderScene(*scene);
    DrawNativeGameSceneShadows(&nativeScene);
}
__declspec(naked) void __fastcall QueueNativeGameSceneShadow(NativeGameShaderScene*,void*,NativePhysicalSecondaryController*) {
    __asm {
        PUSHFD
        PUSHAD
        CALL bindShadowMath
        POPAD
        POPFD
        JMP shadowNative0066af2c
    }
}
__declspec(naked) void __fastcall DrawNativeGameSceneShadows(NativeGameShaderScene*) {__asm {JMP shadowNative0066b664}}
__declspec(naked) void __fastcall ClearNativeGameSceneShadows(NativeGameShaderScene*) {__asm {JMP shadowNative0066d6c8}}
__declspec(naked) void __fastcall ClearNativeCitySceneShadowTreeMembers(NativeCityShadowTreeMemberData*) {__asm {JMP shadowNative0066d6c8}}
__declspec(naked) NativeGameSceneShadowRenderer* AcquireGameSceneShadowRenderer() {__asm {JMP shadowNative0066e1fc}}
__declspec(naked) void __fastcall DestroyGameSceneShadowRenderer(NativeGameSceneShadowRenderer*,void*,std::uint32_t) {
    __asm {JMP shadowNative0066e2a0}
}
}
#include "GameSceneShadowServices.lifted_thunks.inc"
