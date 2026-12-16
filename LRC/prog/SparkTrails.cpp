#include "SparkTrails.h"
#include "game/GamePlayerCar.h"
#include "game/GameRendererRoutines.h"
#include "game/GameVehicleFactoryEffects.h"
#include "game/GameVehicleNativeException.h"
#include "integration/GameActorEngine.h"
#include "integration/GameDataBlockFiles.h"
#include "integration/GameRenderCache.h"
#include <cstdarg>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace shaders=dagor_native::shaders;
GameSparkTrailsServices* activeSparks;
NativeGameSparkStorage* sparkStorageBase;
std::uint32_t* sparkRandomCell;
NativeScoreTransform* sparkViewBase;
NativeScoreTransform* sparkInverseBase;
shaders::ShaderAffineMatrix* sparkIdentityBase;
shaders::ShaderVertexChannel* sparkChannelsBase;
std::int32_t* sparkTextureCell;
NativeScoreAllocator** sparkScoreAllocatorCell;
NativeScoreAllocator** sparkTemporaryAllocatorCell;
using lrc_score_host::insertArray;

void __fastcall sparkDiagnosticContext(const char* source,std::int32_t line) {
    GameSparkTrailsServices::Required().foundation.Diagnostics().SetContext(source,line);
}
void __cdecl sparkDiagnosticFatal(const char* format,...) {
    va_list arguments;
    va_start(arguments,format);
    try {
        GameSparkTrailsServices::Required().foundation.Diagnostics().VFatal(1,format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch(...) {va_end(arguments);throw;}
    va_end(arguments);
}
void* __cdecl sparkMemoryMove(void* to,const void* from,std::uint32_t bytes) {
    return std::memmove(to,from,bytes);
}
void __cdecl sparkDeleteStackMemory(void* memory) {lrc_score_host::releaseAnyMemory(memory);}
void __fastcall sparkDeleteRegisterMemory(void* memory) {lrc_score_host::releaseAnyMemory(memory);}
void __fastcall sparkReleaseCaptured(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall sparkAddReference(NativeActorReferenceObject* object) {AddActorReference(object);}
void __fastcall sparkReleaseReference(NativeActorReferenceObject* object) {ReleaseActorReference(object);}
void __fastcall sparkReleaseReferenceSlot(NativeActorReferenceObject** handle) {
    auto* previous=*handle;
    *handle=nullptr;
    if(previous)ReleaseActorReference(previous);
}
NativeScoreAllocator* __cdecl sparkDefaultAllocator() {
    return GameSparkTrailsServices::Required().foundation.RequiredDefaultAllocator();
}
using SparkExit=void(__cdecl*)();
void runSparkExit(void* callback) {reinterpret_cast<SparkExit>(callback)();}
std::int32_t __cdecl sparkRegisterExit(SparkExit callback) {
    auto& exits=GameSparkTrailsServices::Required().exits;
    exits.add(exits.context,runSparkExit,reinterpret_cast<void*>(callback));
    return 0; //The native constructor discards the CRT registration result.
}
foundation::DataBlock* __fastcall sparkLoadBlock(void* storage,void*,const char* path) {
    static_assert(sizeof(foundation::DataBlock)<=0x30);
    auto* block=new(storage) foundation::DataBlock;
    try {LoadGameDataBlockFile(*block,path);}
    catch(...) {block->~DataBlock();throw;}
    return block;
}
void __fastcall sparkDestroyBlock(foundation::DataBlock* block) {block->~DataBlock();}
foundation::DataBlock* __fastcall sparkGetOrAddBlock(foundation::DataBlock* block,void*,const char* name) {
    return &block->GetOrAddBlock(name);
}
const char* __fastcall sparkGetString(const foundation::DataBlock* block,void*,
    const char* name,const char* fallback) {return block->GetStr(name,fallback);}
float __fastcall sparkGetReal(const foundation::DataBlock* block,void*,const char* name,float fallback) {
    return block->GetReal(name,fallback);
}
std::int32_t __fastcall sparkGetInt(const foundation::DataBlock* block,void*,
    const char* name,std::int32_t fallback) {return block->GetInt(name,fallback);}
std::uint32_t* __fastcall sparkGetColor(const foundation::DataBlock* block,void*,std::uint32_t* result,
    const char* name,std::uint32_t fallback) {
    foundation::Color32 color;
    std::memcpy(&color,&fallback,4);
    color=block->GetColor(name,color);
    std::memcpy(result,&color,4);
    return result;
}
void __fastcall sparkConfigureVariation(float* destination,void*,const foundation::DataBlock* block,
    float defaultValue,float defaultVariation) {
    ConfigureGameEffectValueVariation(destination,*block,defaultValue,defaultVariation);
}
std::int32_t __fastcall sparkRegisterTexture(const char* source,std::int32_t line,const char* name) {
    (void)source;(void)line;
    return resources::RegisterManagedTextureName(GameSparkTrailsServices::Required().textures,name);
}
std::int32_t __fastcall sparkShaderName(const char* name) {
    return shaders::FindMaterialShaderName(GameSparkTrailsServices::Required().names,name);
}
void __fastcall sparkConstructBuffer(NativeGameShaderBuffer* buffer,void*,
    const shaders::ShaderVertexChannel* channels,std::int32_t channelCount,
    std::int32_t vertices,std::int32_t faces) {
    ConstructNativeShaderBuffer(buffer,channels,channelCount,vertices,faces);
}
void __fastcall sparkDeleteBuffer(NativeGameShaderBuffer* buffer,void*,std::uint32_t flags) {
    DestroyNativeShaderBuffer(buffer,flags);
}
void __fastcall sparkSetElement(NativeGameShaderBuffer* buffer,void*,NativeGameShaderElement* element) {
    SetNativeShaderBufferElement(buffer,element);
}
void __fastcall sparkFlushBuffer(NativeGameShaderBuffer* buffer) {FlushNativeShaderBuffer(buffer);}
void __fastcall sparkAppendGeometry(NativeGameShaderBuffer* buffer,void*,const void* vertices,
    std::int32_t vertexCount,const std::int32_t* indices,std::int32_t faceCount) {
    AppendNativeShaderBufferGeometry(buffer,vertices,vertexCount,indices,faceCount);
}

#include "SparkTrailsMath.inc"
#include "SparkTrailsUnwindActions.inc"
#include "SparkTrailsUnwindInfo.inc"
}

GameSparkTrailsServices::GameSparkTrailsServices(NativeGameSparkState nativeState,
    GameFoundationBridge& foundation,GameRenderBatchServices& rendering,
    resources::ManagedTextureManager& textures,shaders::ShaderNameRegistry& names,
    foundation::LifecycleExitRegistration exits) noexcept
    :state(nativeState),foundation(foundation),rendering(rendering),textures(textures),
     names(names),exits(exits) {}
GameSparkTrailsServices::~GameSparkTrailsServices(){Deactivate();}
void GameSparkTrailsServices::Activate() {
    if(activeSparks&&activeSparks!=this)throw std::logic_error("SparkTrails owner already composed");
    activeSparks=this;
    sparkStorageBase=&state.storage;
    sparkRandomCell=&state.randomState;
    sparkViewBase=&state.camera.view;
    sparkInverseBase=&state.camera.inverse;
    sparkIdentityBase=&rendering.matrices.identity;
    sparkChannelsBase=state.channels;
    sparkTextureCell=&state.textureId;
    sparkScoreAllocatorCell=&lrc_score_host::scoreAllocator;
    sparkTemporaryAllocatorCell=&lrc_score_host::temporaryAllocator;
}
void GameSparkTrailsServices::Deactivate() noexcept {
    if(activeSparks==this) {
        activeSparks=nullptr;
        sparkStorageBase=nullptr;sparkRandomCell=nullptr;
        sparkViewBase=nullptr;sparkInverseBase=nullptr;sparkIdentityBase=nullptr;
        sparkChannelsBase=nullptr;sparkTextureCell=nullptr;
        sparkScoreAllocatorCell=nullptr;sparkTemporaryAllocatorCell=nullptr;
    }
}
GameSparkTrailsServices& GameSparkTrailsServices::Required() {
    if(!activeSparks)throw std::logic_error("Canonical SparkTrails storage and Engine renderer required");
    return *activeSparks;
}
void __fastcall SpawnGameCarSlideSparks(const NativeScoreVector& position,
    const NativeScoreVector& normal,float intensity,const NativeScoreVector* velocity,float* remainder) {
    reinterpret_cast<void(__fastcall*)(const NativeScoreVector&,const NativeScoreVector&,
        float,const NativeScoreVector*,float*)>(&sparkNative00417f44)(position,normal,intensity,velocity,remainder);
}
__declspec(naked) void __fastcall SpawnGameSparkTrail(const NativeScoreVector&,
    const NativeScoreVector&,float,float,std::uint32_t) {__asm {jmp sparkNative00418380}}
__declspec(naked) void __fastcall SpawnGameCarExplosionSparks(const NativeScoreVector&,
    const NativeScoreVector&) {__asm {jmp sparkNative004185d0}}
__declspec(naked) void __fastcall SpawnGameCarRegenSparks(const NativeScoreVector&,
    const NativeScoreVector&,float,float*) {__asm {jmp sparkNative004188e4}}
void AdvanceGameSparkTrails(float deltaTime) {
    (void)GameSparkTrailsServices::Required();
    reinterpret_cast<void(__stdcall*)(float)>(&sparkNative00418c50)(deltaTime);
}
void PrepareGameSparkTrails(float deltaTime) {
    (void)GameSparkTrailsServices::Required();
    reinterpret_cast<void(__stdcall*)(float)>(&sparkNative00418d40)(deltaTime);
}
void DrawGameSparkTrails() {
    (void)GameSparkTrailsServices::Required();
    sparkNative00419364();
}
void __fastcall ConfigureGameSparkSlide(const foundation::DataBlock& block) {
    reinterpret_cast<void(__fastcall*)(const foundation::DataBlock&)>(&sparkNative0041a788)(block);
}
__declspec(naked) void __fastcall ConfigureGameSparkExplosion(const foundation::DataBlock&) {
    __asm {jmp sparkNative0041a5e0}
}
__declspec(naked) void __fastcall ConfigureGameSparkRegen(const foundation::DataBlock&) {
    __asm {jmp sparkNative0041a434}
}
void ReleaseGameSparkTrails() {(void)GameSparkTrailsServices::Required();sparkNative00419ad4();}
void ReloadGameSparkTrailsConfiguration() {(void)GameSparkTrailsServices::Required();sparkNative00419c80();}
void InitializeGameSparkTrails() {(void)GameSparkTrailsServices::Required();sparkNative00419f74();}
void InitializeGameSparkTrailsCRT() {(void)GameSparkTrailsServices::Required();sparkNative00419de0();}
}
#include "SparkTrails.lifted_thunks.inc"
