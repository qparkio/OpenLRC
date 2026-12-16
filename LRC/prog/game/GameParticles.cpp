#include "GameParticles.h"
#include "GameCarPlayerClasses.h"
#include "GamePlayerCar.h"
#include "GameRendererRoutines.h"
#include "GameVehicleFactoryEffects.h"
#include "GameVehicleNativeException.h"
#include "integration/GameActorCacheLifetime.h"
#include "integration/GameActorResources.h"
#include "integration/GameRenderBatch.h"
#include "Shaders/MaterialElement.h"
#include <cstdarg>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace shaders=dagor_native::shaders;
GameParticleServices* activeParticles;
NativeGameParticleStorage* particleStorageBase;
std::uint32_t* particleRandomCell;
NativeScoreTransform* particleInverseBase;
NativeScoreTransform* particleIdentityBase;
shaders::ShaderVertexChannel* particleChannelsBase;
std::int32_t* particleFlameTextureCell;
std::int32_t* particleSmokeTextureCell;
ScoreNativeTable<NativeGameParticleSceneEntity*>* particleExplosionsBase;
NativeScoreAllocator** particleScoreAllocatorCell;
NativeScoreAllocator** particleTemporaryAllocatorCell;
using lrc_score_host::insertArray;

void __fastcall particleDiagnosticContext(const char* source,std::int32_t line) {
    GameParticleServices::Required().foundation.Diagnostics().SetContext(source,line);
}
void __cdecl particleDiagnosticFatal(const char* format,...) {
    va_list arguments;
    va_start(arguments,format);
    try {
        GameParticleServices::Required().foundation.Diagnostics().VFatal(1,format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch(...) {va_end(arguments);throw;}
    va_end(arguments);
}
void* __cdecl particleMemoryMove(void* to,const void* from,std::uint32_t bytes) {
    return std::memmove(to,from,bytes);
}
void __cdecl particleReleaseStackMemory(void* memory) {lrc_score_host::releaseAnyMemory(memory);}
void __fastcall particleReleaseRegisterMemory(void* memory) {lrc_score_host::releaseAnyMemory(memory);}
void __fastcall particleReleaseTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall particleAddReference(NativeActorReferenceObject* object) {AddActorReference(object);}
void __fastcall particleReleaseReference(NativeActorReferenceObject* object) {ReleaseActorReference(object);}
void __fastcall particleReleaseReferenceHandle(NativeActorReferenceObject** handle) {
    auto* previous=*handle;
    *handle=nullptr;
    if(previous)ReleaseActorReference(previous);
}
NativeScoreAllocator* __cdecl particleDefaultAllocator() {
    return GameParticleServices::Required().foundation.RequiredDefaultAllocator();
}
using ParticleExit=void (__cdecl*)();
void runParticleExit(void* callback) {reinterpret_cast<ParticleExit>(callback)();}
std::int32_t __cdecl particleRegisterExit(ParticleExit callback) {
    auto& exits=GameCarPlayerClassServices::Required().exits;
    exits.add(exits.context,runParticleExit,reinterpret_cast<void*>(callback));
    return 0; //The native constructor discards the CRT registration result.
}
foundation::DataBlock* __fastcall particleLoadBlock(void* storage,void*,const char* path) {
    static_assert(sizeof(foundation::DataBlock)<=0x30);
    auto* block=new(storage) foundation::DataBlock;
    try {LoadGameDataBlockFile(*block,path);}
    catch(...) {block->~DataBlock();throw;}
    return block;
}
void __fastcall particleDestroyBlock(foundation::DataBlock* block) {block->~DataBlock();}
foundation::DataBlock* __fastcall particleGetOrAddBlock(foundation::DataBlock* block,void*,const char* name) {
    return &block->GetOrAddBlock(name);
}
const char* __fastcall particleGetString(const foundation::DataBlock* block,void*,
    const char* name,const char* fallback) {return block->GetStr(name,fallback);}
std::int32_t __fastcall particleGetInt(const foundation::DataBlock* block,void*,
    const char* name,std::int32_t fallback) {return block->GetInt(name,fallback);}
float __fastcall particleGetReal(const foundation::DataBlock* block,void*,
    const char* name,float fallback) {return block->GetReal(name,fallback);}
void __fastcall particleConfigureVariation(float* values,void*,const foundation::DataBlock* block,
    float defaultValue,float defaultVariation) {
    ConfigureGameEffectValueVariation(values,*block,defaultValue,defaultVariation);
}
std::int32_t __fastcall particleRegisterTexture(const char* source,std::int32_t line,const char* name) {
    (void)source;(void)line;
    return resources::RegisterManagedTextureName(GameParticleServices::Required().textures,name);
}
std::int32_t __fastcall particleFindShaderName(const char* name) {
    return shaders::FindMaterialShaderName(GameParticleServices::Required().names,name);
}
void __fastcall particleConstructBuffer(NativeGameShaderBuffer* buffer,void*,
    const shaders::ShaderVertexChannel* channels,std::int32_t channelCount,
    std::int32_t vertices,std::int32_t faces) {
    ConstructNativeShaderBuffer(buffer,channels,channelCount,vertices,faces);
}
void __fastcall particleDeleteBuffer(NativeGameShaderBuffer* buffer,void*,std::uint32_t flags) {
    DestroyNativeShaderBuffer(buffer,flags);
}
void __fastcall particleSetElement(NativeGameShaderBuffer* buffer,void*,NativeGameShaderElement* element) {
    SetNativeShaderBufferElement(buffer,element);
}
void __fastcall particleFlushBuffer(NativeGameShaderBuffer* buffer) {FlushNativeShaderBuffer(buffer);}
void __fastcall particleAppendGeometry(NativeGameShaderBuffer* buffer,void*,const void* vertices,
    std::int32_t vertexCount,const std::int32_t* indices,std::int32_t faceCount) {
    AppendNativeShaderBufferGeometry(buffer,vertices,vertexCount,indices,faceCount);
}

#include "GameParticlesDeclarations.inc"
#include "GameParticlesUnwindActions.inc"
#include "GameParticlesUnwindInfo.inc"
#include "GameParticlesMath.inc"
}

GameParticleServices::GameParticleServices(NativeGameParticleState nativeState,
    GameFoundationBridge& foundation,resources::ManagedTextureManager& textures,
    shaders::ShaderNameRegistry& names) noexcept
    :state(nativeState),foundation(foundation),textures(textures),names(names) {}
GameParticleServices::~GameParticleServices(){Deactivate();}
void GameParticleServices::Activate() {
    if(activeParticles&&activeParticles!=this)throw std::logic_error("Particle owner already active");
    activeParticles=this;
    particleStorageBase=&state.storage;
    particleRandomCell=&state.random;
    particleInverseBase=&state.camera.inverse;
    particleIdentityBase=&state.identity;
    particleChannelsBase=state.channels;
    particleFlameTextureCell=&state.flameTexture;
    particleSmokeTextureCell=&state.smokeTexture;
    particleExplosionsBase=&state.sceneExplosions;
    particleScoreAllocatorCell=&lrc_score_host::scoreAllocator;
    particleTemporaryAllocatorCell=&lrc_score_host::temporaryAllocator;
}
void GameParticleServices::Deactivate() noexcept {
    if(activeParticles==this) {
        activeParticles=nullptr;
        particleStorageBase=nullptr;particleRandomCell=nullptr;particleInverseBase=nullptr;
        particleIdentityBase=nullptr;particleChannelsBase=nullptr;
        particleFlameTextureCell=nullptr;particleSmokeTextureCell=nullptr;particleExplosionsBase=nullptr;
        particleScoreAllocatorCell=nullptr;particleTemporaryAllocatorCell=nullptr;
    }
}
GameParticleServices& GameParticleServices::Required() {
    if(!activeParticles)throw std::logic_error("Canonical particle owner required");
    return *activeParticles;
}
__declspec(naked) void __cdecl InitializeGameParticlesCRT() {__asm {JMP particleNative004177e8}}
__declspec(naked) void __cdecl InitializeGameParticles() {__asm {JMP particleNative0041797c}}
__declspec(naked) void __cdecl ReleaseGameParticles() {__asm {JMP particleNative00417134}}
__declspec(naked) void __cdecl ReloadGameParticlesConfiguration() {__asm {JMP particleNative00417328}}
__declspec(naked) void __fastcall ConfigureGameParticles(foundation::DataBlock*) {__asm {JMP particleNative00417388}}
__declspec(naked) void __fastcall ConfigureGameParticleContinuousFlame(foundation::DataBlock*) {__asm {JMP particleNative00417e9c}}
__declspec(naked) void __fastcall ConfigureGameParticleExplosionBurst(foundation::DataBlock*) {__asm {JMP particleNative00417df4}}
__declspec(naked) void __stdcall AdvanceGameParticles(float) {__asm {JMP particleNative004166dc}}
__declspec(naked) void __cdecl DrawGameParticles() {__asm {JMP particleNative00416900}}
__declspec(naked) void __cdecl ClearGameSceneExplosions() {__asm {JMP particleNative00426e74}}
__declspec(naked) void __fastcall SpawnGameParticle(const NativeScoreVector*,const NativeScoreVector*,
    float,float) {__asm {JMP particleNative00415600}}
__declspec(naked) void __fastcall SpawnGameCarContinuousFlame(const NativeScoreVector*,const NativeScoreVector*,
    float,float*) {__asm {JMP particleNative004152a4}}
__declspec(naked) void __fastcall SpawnGameCarExplosionBurst(const NativeScoreVector*,const NativeScoreVector*) {
    __asm {JMP particleNative0041584c}
}
__declspec(naked) void __fastcall SpawnGameCarTurboFlame(const NativeScoreVector*,const NativeScoreVector*,
    float,const NativeScoreVector*,float*) {__asm {JMP particleNative00415b48}}
__declspec(naked) void __fastcall SpawnGameCarJumpFlame(const NativeScoreVector*,const NativeScoreVector*,
    float,const NativeScoreVector*,float*) {__asm {JMP particleNative00415f24}}
__declspec(naked) void __fastcall SpawnGameCarAttackFlame(const NativeScoreVector*,const NativeScoreVector*,
    float,const NativeScoreVector*,float*) {__asm {JMP particleNative00416300}}
}
#include "GameParticles.lifted_thunks.inc"
