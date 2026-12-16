#include "integration/GameSceneShadowServices.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleFactory.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleFlareRenderer.h"
#include "GameVehicleFactoryEffects.h"
#include "GameVehicleAttachedEffects.h"
#include "GameVehiclePhysicalStorage.h"
#include "GameVehicleSceneServices.h"
#include "GameVehicleObjectSounds.h"
#include "GameVehicleEffectServices.h"
#include "GameLegacyMaterialTextures.h"
#include "GameNativeMemoryWriter.h"
#include "GamePhysicalIniBindings.h"
#include "GamePlayerParameters.h"
#include "GameSavedProfiles.h"
#include "TrackInfo.h"
#include "EndRace.h"
#include "ScorePlayerRanking.h"
#include "GameCubemap.h"
#include "GameVehicleGroundClone.h"
#include "GameCarDynamics.h"
#include "GameCarPlayerPaths.h"
#include "GameCarPlayerClasses.h"
#include "GameParticles.h"
#include "GameAIPlayer.h"
#include "GameAISourceBindings.h"
#include "GameRendererRoutines.h"
#include "ScoreContactEvents.h"
#include "ScoreContactModifiers.h"
#include "ScoreGameplayContext.h"
#include "scoremods.h"
#include "integration/GameActorEngine.h"
#include "integration/GameApplicationWorld.h"
#include "integration/GameCameraSelection.h"
#include "integration/GameDataBlockFiles.h"
#include "integration/GameDebugDrawing.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameState.h"
#include "integration/GameInputShortcuts.h"
#include "integration/GameNativeInverseMath.h"
#include "integration/GameNativeNoise.h"
#include "integration/GameNativeShaderBuffer.h"
#include "integration/GameRenderBatch.h"
#include "integration/GameShaderMeshBridge.h"
#include "integration/GameTrackCamera.h"
#include "core/GuiShortcuts.h"
#include "SparkTrails.h"
#include "projector.h"
#include "UserPrefs.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "memory/MathExponentialLogarithm.h"
#include "net/GameNetworkGameThread.h"
#include <windows.h>
#include <mmsystem.h>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <new>

namespace lrc::game::physical_native {
namespace {
// These are native ABI leaves over concrete, canonical source owners. No
// function address is supplied by an external provider or the original EXE.
void __fastcall releaseRawTable(const NativePhysicalRawTable* table) {
    if(table->entries) table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall destroyScratch(NativePhysicalScratch* self) { DestroyPhysicalScratch(self); }
void __fastcall releaseTrash(NativeVehicleImpactEffects* self) { ReleaseVehicleAttachedTrash(self); }
void __fastcall releaseParticles(NativeVehicleImpactEffects* self) { ReleaseVehicleAttachedParticles(self); }
NativeReplaySegment* __fastcall constructSegment(NativeReplaySegment* self) {
    return ConstructPhysicalSegment(self);
}
const char* __fastcall segmentName(const NativeReplaySegment* self) {
    return self->name.count>0 && self->name.characters ? self->name.characters : ""; //0046f64c
}
std::int32_t __fastcall indexInRange(const NativePhysicalRawTable* table,std::int32_t index) {
    return index>=0 && index<table->count; //0048a530
}
void __fastcall configureNeon(NativeVehicleImpactEffects* self,void*,const foundation::DataBlock* block) {
    ConfigurePhysicalNeon(self,*block);
}
void __fastcall configureBurnSmoke(NativeVehicleImpactEffects* self,void*,const foundation::DataBlock* block) {
    ConfigurePhysicalBurnSmoke(self,*block);
}
void __fastcall configureTrash(NativeVehicleImpactEffects* self,void*,foundation::DataBlock* block) {
    ConfigurePhysicalAttachedTrash(self,*block);
}
std::uint8_t __fastcall traceGround(const NativeScoreVector* position,const NativeScoreVector* direction,
    float* distance,std::int32_t* material) {
    return TracePhysicalGround(position,direction,distance,material);
}
void __fastcall clearContact(ScoreContactEvents* self) { self->clear(); }
void __fastcall processContact(ScoreContactEvents* self) { self->process(); }
void __fastcall accumulateContact(ScoreContactEvents* self,void*,NativeScoreVehicle* vehicle,
    const NativeScoreVector* first,const NativeScoreVector* second) { self->accumulate(vehicle,first,second); }
void __fastcall accumulateAmbient(ScoreContactEvents* self,void*,const NativeScoreVector* value,
    std::uint8_t flag) { self->accumulateAmbient(value,flag); }
ScoreModifier* __fastcall findModifier(const ScoreMods* self,void*,const char* name) {
    return self->find(name);
}
void __fastcall resetModifiers(ScoreMods* self) { self->resetModifiers(); }
void __fastcall resetKnockout(ScoreKnockoutModifier* self,void*,NativeScoreVehicle* vehicle) {
    self->onVehicleReset(vehicle);
}
ScoreMods* __fastcall controllerModifiers(NativeScoreModifierOwner* self) { return self->modifiers; }
std::uint32_t __cdecl playbackEnabled() { return ScoreReplayServices::Required().PlaybackEnabled(); }
std::uint32_t __cdecl recordingEnabled() { return ScoreReplayServices::Required().RecordingEnabled(); }
std::int32_t __fastcall replayVehicleIndex(NativeScoreVehicle* vehicle) {
    return ScoreReplayServices::Required().VehicleIndex(vehicle);
}
NativeReplaySample* __fastcall replayStorageSample(NativeReplayStorage* storage,void*,
    std::int32_t frame,NativeScoreVehicle* vehicle,std::uint32_t parameter) {
    return ScoreReplayServices::Required().SampleFromStorage(storage,frame,vehicle,parameter);
}
std::int32_t __fastcall replayResetTransition(NativeScoreVehicle* vehicle) {
    return ScoreReplayServices::Required().ResetTransition(vehicle);
}
void __fastcall replayEmit(std::uint32_t tag,const void* data,std::int32_t bytes) {
    ScoreReplayServices::Required().Emit(tag,data,bytes);
}
void __fastcall releaseMemory(void* storage) { lrc_score_host::releaseAnyMemory(storage); }
void __cdecl releaseStackMemory(void* storage) { lrc_score_host::releaseAnyMemory(storage); } //00401000
void __fastcall releaseAllocatorMemory(void* storage,void*) { lrc_score_host::releaseAnyMemory(storage); } //00703408
void __fastcall nativeFormatString(NativeScoreString* self,void*,std::int32_t size,
    const char* format,const std::int32_t* args) { lrc_score_host::formatString(self,size,format,args); }
void __cdecl nativeFormatVariadic(NativeScoreString* self,std::int32_t size,const char* format,...) {
    va_list args; va_start(args,format);
    try { lrc_score_host::formatString(self,size,format,reinterpret_cast<const std::int32_t*>(args)); }
    catch(...) { va_end(args); throw; }
    va_end(args);
}
std::uint32_t __fastcall reweightVehicle(NativeScoreVehicle* self,void*,float value) {
    return lrc::car::ReweightVehicle(self,value);
}
float* __cdecl raceElapsedAddress() { return &GameCarPlayerServices::Required().state.raceElapsed; }
__declspec(naked) void __cdecl loadRaceElapsed() {
    __asm {
        PUSHFD
        PUSHAD
        CALL raceElapsedAddress
        FLD dword ptr [EAX]
        POPAD
        POPFD
        RET
    }
}
foundation::DataBlock* __fastcall constructFileBlock(foundation::DataBlock* storage,void*,const char* path) {
    static_assert(sizeof(foundation::DataBlock)<=0x30);
    auto* block=new(storage) foundation::DataBlock();
    try { LoadGameDataBlockFile(*block,path); }
    catch(...) { block->~DataBlock(); throw; }
    return block;
}
NativeVehicleObjectSound* __fastcall loadObjectSound(const char* path,std::uint8_t looping) {
    return GameVehicleObjectSounds::Required().Load(path,looping);
}
std::int32_t __stdcall soundPlay(NativeAudioSystem* system,std::int32_t index,
    NativeAudioSound* sound,bool paused,NativePreferenceChannel** channel) {
    return GameVehicleObjectSounds::Required().imports.playSound(system,index,sound,paused,channel);
}
std::int32_t __stdcall soundIsPlaying(NativePreferenceChannel* channel,bool* playing) {
    return GameVehicleObjectSounds::Required().imports.isChannelPlaying(channel,playing);
}
std::int32_t __stdcall soundStop(NativePreferenceChannel* channel) {
    return GameVehicleObjectSounds::Required().imports.stopChannel(channel);
}
std::int32_t __stdcall soundPaused(NativePreferenceChannel* channel,bool paused) {
    return GameVehicleObjectSounds::Required().imports.setChannelPaused(channel,paused);
}
std::int32_t __stdcall soundVolume(NativePreferenceChannel* channel,float volume) {
    return GameVehicleObjectSounds::Required().imports.preferences.setChannelVolume(channel,volume);
}
std::int32_t __stdcall soundCallback(NativePreferenceChannel* channel,std::int32_t type,
    GameAudioChannelCallback callback,std::int32_t argument) {
    return GameVehicleObjectSounds::Required().imports.setChannelCallback(channel,type,callback,argument);
}
std::int32_t __stdcall soundSetUserData(NativePreferenceChannel* channel,void* data) {
    return GameVehicleObjectSounds::Required().imports.setChannelUserData(channel,data);
}
std::int32_t __stdcall soundGetUserData(NativePreferenceChannel* channel,void** data) {
    return GameVehicleObjectSounds::Required().imports.getChannelUserData(channel,data);
}
std::int32_t __stdcall sound3DAttributes(NativePreferenceChannel* channel,
    const NativeScoreVector* position,const NativeScoreVector* velocity) {
    return GameVehicleObjectSounds::Required().imports.setChannel3DAttributes(channel,position,velocity);
}
void __fastcall soundEnded(NativeVehicleObjectSound* self,void*,NativePreferenceChannel* channel) {
    //00692684 only removes the channel if it is still the sound's current one.
    if(self->channel==channel) self->channel=nullptr;
}
const char* __fastcall soundError(std::int32_t error) { //00692730, same68 strings as00437240
    return GameAudioErrorString(error);
}
NativeVehicleEffectEntity* __fastcall createEffect(const char* prototype,const char* resource,
    const char* texture,std::uint8_t addToWorld) {
    return GameVehicleEffectServices::Required().Create(prototype,resource,texture,addToWorld);
}
dagor_native::dx9::TextureResourceRecord* __fastcall legacyTexture(std::uint16_t id,
    std::int32_t kind,std::uint8_t fatal) {
    return AcquireLegacyMaterialTexture2D(id,kind,fatal);
}
std::uint8_t __fastcall ensurePhysics(void* nativeOwner) {
    auto& factory = GameVehicleFactory::Required();
    // Relocated native bodies use 00930C54; typed bodies supply the canonical
    // factory directly. Neither address is a second C++ factory instance.
    if (nativeOwner != &factory && nativeOwner != &raceVinyls.get<std::uint32_t, 0x44>())
        throw std::logic_error("Lazy physical INI does not belong to the canonical vehicle factory");
    return factory.EnsurePhysicsConfiguration();
}
std::uint8_t __fastcall playerWentBack(const NativeScoreModifierOwner* self) {
    auto& context=ScoreGameplayContext::Required();
    return PlayerWentBack(*self,context.races,context.parameters);
}
enum class NativeFloatOperation { Exponential,Logarithm,Cosine,Sine };
float nativeFloatOperation(float value,NativeFloatOperation operation) {
    auto& owner=UserPreferenceServices::Required();
    auto selected=math::SelectMathBackend(owner.mathCpuClassification);
    if(selected==math::MathBackend::Initialize) {
        math::InitializeMathCpu(owner.mathCpuClassification);
        selected=math::SelectMathBackend(owner.mathCpuClassification);
    }
    std::uint32_t bits;
    std::memcpy(&bits,&value,4);
    if(operation==NativeFloatOperation::Exponential)
        bits=selected==math::MathBackend::Simd ? math::ExpFloatSimd(bits,owner.mathErrors)
            : math::ExpFloatBaseline(bits,owner.mathErrors);
    else if(operation==NativeFloatOperation::Logarithm)
        bits=selected==math::MathBackend::Simd ? math::LogFloatSimd(bits,owner.mathErrors)
            : math::LogFloatBaseline(bits,owner.mathErrors);
    else if(operation==NativeFloatOperation::Cosine)
        bits=selected==math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
    else bits=selected==math::MathBackend::Simd ? math::SinFloatSimd(bits) : math::SinFloatBaseline(bits);
    std::memcpy(&value,&bits,4);
    return value;
}
float __cdecl nativeExp(float value) { return nativeFloatOperation(value,NativeFloatOperation::Exponential); }
float __cdecl nativeLog(float value) { return nativeFloatOperation(value,NativeFloatOperation::Logarithm); }
float __cdecl nativeCos(float value) { return nativeFloatOperation(value,NativeFloatOperation::Cosine); }
float __cdecl nativeSin(float value) { return nativeFloatOperation(value,NativeFloatOperation::Sine); }
std::int32_t __fastcall registerTexture(const char*,std::int32_t,const char* name) {
    return resources::RegisterManagedTextureName(GameVehiclePhysicalRuntime::Required().cubemap.textures,name);
}
dagor_native::dx9::TextureResourceRecord* __fastcall acquireTexture(const char*,std::int32_t,
    std::int32_t id,std::int32_t variant) {
    return reinterpret_cast<dagor_native::dx9::TextureResourceRecord*>(
        resources::AcquireManagedTexture(GameVehiclePhysicalRuntime::Required().cubemap.textures,id,variant));
}
NativeVehicleGroundCollectionClone* __fastcall createGroundCollection(NativeVehicleGroundMeshes* source) {
    return CreateVehicleGroundCollectionClone(*source,GameVehicleFactory::Required().state.groundRevision);
}
NativeVehicleGroundMeshClone* __fastcall createGroundMesh(NativeVehicleGroundMesh* source) {
    return CreateVehicleGroundMeshClone(source);
}
NativeScoreAllocator* __cdecl stringAllocator() { return GameFoundationBridge::Required().RequiredStringAllocator(); }
NativeScoreAllocator* __cdecl scoreAllocator() { return GameFoundationBridge::Required().RequiredScoreAllocator(); }
NativeScoreRaceRegistry* __cdecl trackCatalog() { return &NativeTrackCatalog(); }
NativeScoreRace* __fastcall currentRace(const NativeScoreRaceRegistry* registry) {
    return registry->getCurrentRace();
}
void __fastcall diagnosticContext(const char* path,std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path,line);
}
void __cdecl diagnosticImmediate(const char* format,...) {
    va_list args; va_start(args,format);
    try { GameFoundationBridge::Required().Diagnostics().VFatal(0,format,
        reinterpret_cast<const unsigned char*>(args)); }
    catch(...) { va_end(args); throw; }
    va_end(args);
}
void __cdecl diagnosticShutdown(const char* format,...) {
    va_list args; va_start(args,format);
    try { GameFoundationBridge::Required().Diagnostics().VFatal(1,format,
        reinterpret_cast<const unsigned char*>(args)); }
    catch(...) { va_end(args); throw; }
    va_end(args);
}
GamePhysicalMaterialViews& materialViews() {return GameVehiclePhysicalRuntime::Required().materialViews;}
std::int32_t __cdecl physicalMaterialCount() {return materialViews().MaterialCount();}
std::int32_t __cdecl physicalMaterialClassCount() {return materialViews().ClassCount();}
std::int32_t __fastcall findPhysicalMaterial(const char* name) {return materialViews().FindMaterial(name);}
const NativePhysicalMaterial* __fastcall physicalMaterial(std::int32_t index) {
    if(index<0) {
        diagnosticContext("../..\\prog/engine/core\\physmat.cpp",0x200);
        diagnosticShutdown("invalid phys-material: %d",index);
    }
    return materialViews().Material(index);
}
const NativePhysicalMaterialInteraction* __fastcall physicalInteractionByPair(std::int32_t index) {
    return materialViews().Interaction(index);
}
const NativePhysicalMaterialInteraction* __fastcall physicalInteraction(std::int32_t first,std::int32_t second) {
    return materialViews().Interaction(first,second);
}
std::int32_t __fastcall physicalMaterialPair(std::int32_t first,std::int32_t second) {
    return materialViews().PairId(first,second);
}
void* __cdecl copyBytes(void* to,const void* from,std::uint32_t size) { return std::memmove(to,from,size); }
void* __cdecl setBytes(void* to,std::int32_t value,std::uint32_t size) { return std::memset(to,value,size); }
const char* __cdecl findCharacter(const char* source,std::int32_t ch) { return std::strchr(source,ch); }
double __cdecl parseDouble(const char* source,char** end) { return std::strtod(source,end); }
std::int32_t __cdecl comparePrefix(const char* first,const char* second,std::uint32_t size) {
    return std::strncmp(first,second,size);
}
std::int32_t __cdecl compareInsensitive(const char* first,const char* second) { return _stricmp(first,second); }
char* __cdecl copyBoundedString(char* to,const char* from,std::uint32_t count) {
    return std::strncpy(to,from,count);
}
using NativeRuntimeExit=void (__cdecl*)();
void runRuntimeExit(void* callback) {
    reinterpret_cast<NativeRuntimeExit>(callback)();
}
std::int32_t __cdecl registerRuntimeExit(NativeRuntimeExit callback) {
    //The same CRT-exit owner used by the canonical CarPlayer class registry
    //keeps native bindings alive while these static destructors execute.
    auto& exits=GameCarPlayerClassServices::Required().exits;
    exits.add(exits.context,runRuntimeExit,reinterpret_cast<void*>(callback));
    return 0; //0046ac84 discards the atexit status
}
std::uint8_t __fastcall shortcutPressed(const std::int32_t* classId) {
    return input::IsGuiShortcutPressed(*classId,GameInputShortcutServices::Required().runtime);
}
void __fastcall destroyDataBlock(foundation::DataBlock* self) { self->~DataBlock(); }
foundation::DataBlock* __fastcall getOrAddBlock(foundation::DataBlock* self,void*,const char* name) {
    return &self->GetOrAddBlock(name);
}
void __fastcall constructSceneInstance(NativeActorSceneInstance* self,void*,NativeActorSceneResource* resource) {
    ConstructActorSceneInstance(self,resource);
}
std::int32_t __fastcall findSceneNode(NativeActorSceneInstance* self,void*,const char* name) {
    return FindActorSceneNode(self,name);
}
void __fastcall flushShaderBuffer(NativeGameShaderBuffer* self) {
    FlushNativeShaderBuffer(self);
}
void __fastcall appendShaderGeometry(NativeGameShaderBuffer* self,void*,const void* vertices,
    std::int32_t vertexCount,const std::int32_t* indices,std::int32_t faceCount) {
    AppendNativeShaderBufferGeometry(self,vertices,vertexCount,indices,faceCount);
}
void __cdecl resetShaderMatrices() {
    dagor_native::shaders::ResetShaderMatrixState(GameRenderBatchServices::Required().matrices);
}
const float* __cdecl shaderProjectionExtents() {
    return dagor_native::shaders::GetCachedShaderProjectionAxisExtents(GameRenderBatchServices::Required().matrices);
}
const dagor_native::shaders::ShaderMatrix* __cdecl shaderWorldViewProjection() {
    return dagor_native::shaders::GetCachedShaderWorldViewProjection(GameRenderBatchServices::Required().matrices);
}
}

// All aliases preserve the caller's ECX/EDX, stack arguments and live x87
// values. Their C++ declarations intentionally contain no guessed parameters:
// the exact native ABI belongs to the concrete typed target below.
#define LRC_PHYSICAL_ALIAS(address,target) \
    __declspec(naked) void __cdecl physicalRuntimeDependency##address() { __asm { JMP target } }

LRC_PHYSICAL_ALIAS(00401cac,destroyScratch)
LRC_PHYSICAL_ALIAS(00401000,releaseStackMemory)
LRC_PHYSICAL_ALIAS(00402470,releaseRawTable)
LRC_PHYSICAL_ALIAS(0066e2c0,resetShaderMatrices)
LRC_PHYSICAL_ALIAS(0066e7f0,shaderProjectionExtents)
LRC_PHYSICAL_ALIAS(0066e808,shaderWorldViewProjection)
LRC_PHYSICAL_ALIAS(004152a4,SpawnGameCarContinuousFlame)
LRC_PHYSICAL_ALIAS(0041584c,SpawnGameCarExplosionBurst)
LRC_PHYSICAL_ALIAS(00415b48,SpawnGameCarTurboFlame)
LRC_PHYSICAL_ALIAS(00415f24,SpawnGameCarJumpFlame)
LRC_PHYSICAL_ALIAS(00416300,SpawnGameCarAttackFlame)
LRC_PHYSICAL_ALIAS(00417f44,SpawnGameCarSlideSparks)
LRC_PHYSICAL_ALIAS(004185d0,SpawnGameCarExplosionSparks)
LRC_PHYSICAL_ALIAS(004188e4,SpawnGameCarRegenSparks)
LRC_PHYSICAL_ALIAS(00420ae0,SetGameVehicleProjectorEnabled)
LRC_PHYSICAL_ALIAS(00420af0,SelectGameVehicleProjector)
LRC_PHYSICAL_ALIAS(00420af8,IsSelectedGameVehicleProjector)
LRC_PHYSICAL_ALIAS(00420b5c,VehicleProjectorRenderer)
LRC_PHYSICAL_ALIAS(0043572c,SnapshotGameWorldScenes)
LRC_PHYSICAL_ALIAS(0043d018,CurrentGameCarPlayerPaths)
LRC_PHYSICAL_ALIAS(0043d11c,WriteGameCarPathTangent)
LRC_PHYSICAL_ALIAS(0043d400,FindGameCarPathParameter)
LRC_PHYSICAL_ALIAS(0044301c,releaseRawTable)
LRC_PHYSICAL_ALIAS(00452a40,CanAIPlayerUseStyle)
LRC_PHYSICAL_ALIAS(004566d0,aiRoadCount)
LRC_PHYSICAL_ALIAS(004566a0,aiRoadRegistry)
LRC_PHYSICAL_ALIAS(004566d4,aiRoadParameter)
LRC_PHYSICAL_ALIAS(004568f4,WriteGameRoadFrame)
LRC_PHYSICAL_ALIAS(00456c1c,aiTrackLength)
LRC_PHYSICAL_ALIAS(00456d88,FindGameCarPlayerNearestRoad)
LRC_PHYSICAL_ALIAS(00461170,releaseTrash)
LRC_PHYSICAL_ALIAS(0046119c,releaseParticles)
LRC_PHYSICAL_ALIAS(00461010,DestroyPhysicalFactoryFlareMembers)
LRC_PHYSICAL_ALIAS(00462598,UpdateVehicleAttachedProjector)
LRC_PHYSICAL_ALIAS(0046317c,AddPhysicalShadowHelper)
LRC_PHYSICAL_ALIAS(00463000,AddPhysicalExhaustHelper)
LRC_PHYSICAL_ALIAS(00463bb4,EmitNativeVehicleTrash)
LRC_PHYSICAL_ALIAS(00466878,configureNeon)
LRC_PHYSICAL_ALIAS(00466934,configureBurnSmoke)
LRC_PHYSICAL_ALIAS(00466ab8,configureTrash)
LRC_PHYSICAL_ALIAS(00467bc4,TracePhysicalGroundDistance)
LRC_PHYSICAL_ALIAS(00467c48,traceGround)
LRC_PHYSICAL_ALIAS(00469f70,UnregisterLocalCarPlayerClass)
LRC_PHYSICAL_ALIAS(0046a43c,RegisterLocalCarPlayerClass)
LRC_PHYSICAL_ALIAS(0046e904,RegisterGameCarPlayerClass)
LRC_PHYSICAL_ALIAS(0046ea00,RemoveGameCarPlayerClass)
LRC_PHYSICAL_ALIAS(0046eeec,constructSegment)
LRC_PHYSICAL_ALIAS(0046f64c,segmentName)
LRC_PHYSICAL_ALIAS(0046f6b0,ComposePhysicalSegmentTransform)
LRC_PHYSICAL_ALIAS(00470df0,VehicleBodyTransform)
LRC_PHYSICAL_ALIAS(004710bc,InitializePhysicalSegment)
LRC_PHYSICAL_ALIAS(00471aa0,InvalidatePhysicalSegmentTransform)
LRC_PHYSICAL_ALIAS(00472388,PlacePhysicalVehicle)
LRC_PHYSICAL_ALIAS(0047418c,FindPhysicalSpatialLeaf)
LRC_PHYSICAL_ALIAS(00482614,VehicleWeightedState)
LRC_PHYSICAL_ALIAS(0048297c,aiVehiclePosition)
LRC_PHYSICAL_ALIAS(00482cd4,ProcessVehicleScoreCollision)
LRC_PHYSICAL_ALIAS(004864e8,SetPhysicalVehicleTransform)
LRC_PHYSICAL_ALIAS(00487ac4,reweightVehicle)
LRC_PHYSICAL_ALIAS(0048a530,indexInRange)
LRC_PHYSICAL_ALIAS(0048a548,BuildPhysicalSegmentElement)
LRC_PHYSICAL_ALIAS(0048acb8,VehicleSelectedSegment)
LRC_PHYSICAL_ALIAS(00492c24,SetPhysicalVehicleResetValue)
LRC_PHYSICAL_ALIAS(0049cf54,PhysicalVehicleTorque)
LRC_PHYSICAL_ALIAS(004a2074,SetPhysicalVehicleResetRates)
LRC_PHYSICAL_ALIAS(004a7784,VehicleTransferValue)
LRC_PHYSICAL_ALIAS(004a9a70,aiTorqueCoefficients)
LRC_PHYSICAL_ALIAS(004c5708,DrawGameRoadCubemapMarkers)
LRC_PHYSICAL_ALIAS(004c76f4,ProcessNativeVehicleScoreDamage)
LRC_PHYSICAL_ALIAS(004cd54c,IsCarDynamicsActive)
LRC_PHYSICAL_ALIAS(004cf92c,clearContact)
LRC_PHYSICAL_ALIAS(004cf9d8,processContact)
LRC_PHYSICAL_ALIAS(004d00fc,accumulateContact)
LRC_PHYSICAL_ALIAS(004d027c,accumulateAmbient)
LRC_PHYSICAL_ALIAS(004d11b4,findModifier)
LRC_PHYSICAL_ALIAS(004d1d30,resetModifiers)
LRC_PHYSICAL_ALIAS(004d1fcc,playerWentBack)
LRC_PHYSICAL_ALIAS(004d5c3c,resetKnockout)
LRC_PHYSICAL_ALIAS(004dad78,aiLocalPlayer)
LRC_PHYSICAL_ALIAS(004daba4,loadRaceElapsed)
LRC_PHYSICAL_ALIAS(004dcc88,lrc_score_players::SortRegisteredPlayers)
LRC_PHYSICAL_ALIAS(004de268,lrc_score_players::RefreshRanking)
LRC_PHYSICAL_ALIAS(004deaa0,aiActivePlayer)
LRC_PHYSICAL_ALIAS(004deab4,aiActivePlayerCount)
LRC_PHYSICAL_ALIAS(004dfb9c,GetGamePlayerParameters)
LRC_PHYSICAL_ALIAS(004f5584,aiPlayerVehicle)
LRC_PHYSICAL_ALIAS(00500504,trackCatalog)
LRC_PHYSICAL_ALIAS(00500b94,currentRace)
LRC_PHYSICAL_ALIAS(00509208,ReplayPhysicalVehicleTransform)
LRC_PHYSICAL_ALIAS(00509860,replayStorageSample)
LRC_PHYSICAL_ALIAS(00509bbc,ReplayVehicleRoadPosition)
LRC_PHYSICAL_ALIAS(0050c980,playbackEnabled)
LRC_PHYSICAL_ALIAS(0050c9a0,recordingEnabled)
LRC_PHYSICAL_ALIAS(0050c9c8,replayVehicleIndex)
LRC_PHYSICAL_ALIAS(0050c9f4,replayEmit)
LRC_PHYSICAL_ALIAS(0050d7cc,replayResetTransition)
LRC_PHYSICAL_ALIAS(0053ea18,SavedProfileNetworkActive)
LRC_PHYSICAL_ALIAS(0051239c,FinalizeGameRaceScores)
LRC_PHYSICAL_ALIAS(005124b8,FinishGameRace)
LRC_PHYSICAL_ALIAS(0054074c,FinishGameNetworkRace)
LRC_PHYSICAL_ALIAS(005440cc,GameNetworkRaceFinished)
LRC_PHYSICAL_ALIAS(005440e0,GameNetworkLeaveRace)
LRC_PHYSICAL_ALIAS(0059c860,soundIsPlaying)
LRC_PHYSICAL_ALIAS(0059c86c,soundPlay)
LRC_PHYSICAL_ALIAS(0059c87e,soundVolume)
LRC_PHYSICAL_ALIAS(0059c890,soundPaused)
LRC_PHYSICAL_ALIAS(0059c8a2,soundStop)
LRC_PHYSICAL_ALIAS(0059c8c6,soundCallback)
LRC_PHYSICAL_ALIAS(0064d138,EngineBeginRenderCall0064d138)
LRC_PHYSICAL_ALIAS(0064ce00,SubmitFirstGameShaderMesh)
LRC_PHYSICAL_ALIAS(0064d084,SubmitSecondGameShaderMesh)
LRC_PHYSICAL_ALIAS(0064d7ec,EngineEndRenderCall0064d7ec)
LRC_PHYSICAL_ALIAS(0064e148,flushShaderBuffer)
LRC_PHYSICAL_ALIAS(0064e338,appendShaderGeometry)
LRC_PHYSICAL_ALIAS(0064ff38,SetGameShaderWorldTransform)
LRC_PHYSICAL_ALIAS(006b78e4,physicalMaterialCount)
LRC_PHYSICAL_ALIAS(006b7c10,physicalMaterialClassCount)
LRC_PHYSICAL_ALIAS(006b7c18,findPhysicalMaterial)
LRC_PHYSICAL_ALIAS(006b7c8c,physicalMaterial)
LRC_PHYSICAL_ALIAS(006b7cd8,physicalInteraction)
LRC_PHYSICAL_ALIAS(006b7ce8,physicalMaterialPair)
LRC_PHYSICAL_ALIAS(006b7d24,physicalInteractionByPair)
LRC_PHYSICAL_ALIAS(0067eb70,EngineDrawDebugSphere0067eb70)
LRC_PHYSICAL_ALIAS(0067f288,EngineDrawDebugBox0067f288)
LRC_PHYSICAL_ALIAS(0067f3fc,EngineDrawDebugSphere0067f3fc)
LRC_PHYSICAL_ALIAS(0067f8e8,EngineDrawDebugLine0067f8e8)
LRC_PHYSICAL_ALIAS(00680464,destroyDataBlock)
LRC_PHYSICAL_ALIAS(00682000,constructFileBlock)
LRC_PHYSICAL_ALIAS(00686cb0,getOrAddBlock)
LRC_PHYSICAL_ALIAS(0068cc84,constructSceneInstance)
LRC_PHYSICAL_ALIAS(0068d078,findSceneNode)
LRC_PHYSICAL_ALIAS(0068c814,SetPhysicalVisualNodeExcluded)
LRC_PHYSICAL_ALIAS(0068df9c,registerTexture)
LRC_PHYSICAL_ALIAS(0068e138,acquireTexture)
LRC_PHYSICAL_ALIAS(006921b0,loadObjectSound)
LRC_PHYSICAL_ALIAS(00692684,soundEnded)
LRC_PHYSICAL_ALIAS(00692730,soundError)
LRC_PHYSICAL_ALIAS(00697e58,legacyTexture)
LRC_PHYSICAL_ALIAS(006dbcd4,shortcutPressed)
LRC_PHYSICAL_ALIAS(006d46dc,createGroundCollection)
LRC_PHYSICAL_ALIAS(006df378,ensurePhysics)
LRC_PHYSICAL_ALIAS(006e0bc4,CurrentGameCameraStage)
LRC_PHYSICAL_ALIAS(006e053c,SelectGameCamera)
LRC_PHYSICAL_ALIAS(006e5fe0,createEffect)
LRC_PHYSICAL_ALIAS(006e84b0,GameSectorNodeGeometry)
LRC_PHYSICAL_ALIAS(00703408,releaseAllocatorMemory)
LRC_PHYSICAL_ALIAS(007db6d0,createGroundMesh)
LRC_PHYSICAL_ALIAS(007ddcd8,FindVehicleGroundTreeLeaf)
LRC_PHYSICAL_ALIAS(00741e9c,controllerModifiers)
LRC_PHYSICAL_ALIAS(00793d3c,timeGetTime)
LRC_PHYSICAL_ALIAS(00794288,diagnosticImmediate)
LRC_PHYSICAL_ALIAS(0079429c,diagnosticShutdown)
LRC_PHYSICAL_ALIAS(0079455c,diagnosticContext)
LRC_PHYSICAL_ALIAS(00795b3c,nativeFormatVariadic)
LRC_PHYSICAL_ALIAS(00795b54,nativeFormatString)
LRC_PHYSICAL_ALIAS(00796d70,lrc_score_host::insertArray)
LRC_PHYSICAL_ALIAS(00797934,ConstructPhysicalIni)
LRC_PHYSICAL_ALIAS(00797bd8,ConstructPhysicalIniFile)
LRC_PHYSICAL_ALIAS(00797dc0,DestroyPhysicalIni)
LRC_PHYSICAL_ALIAS(00798720,LoadPhysicalIniText)
LRC_PHYSICAL_ALIAS(007990a8,SelectPhysicalIniSection)
LRC_PHYSICAL_ALIAS(00799114,LoadAndSelectPhysicalIni)
LRC_PHYSICAL_ALIAS(007991b4,PhysicalIniString)
LRC_PHYSICAL_ALIAS(00799358,PhysicalIniSectionString)
LRC_PHYSICAL_ALIAS(0079939c,PhysicalIniSectionBool)
LRC_PHYSICAL_ALIAS(00799384,PhysicalIniBool)
LRC_PHYSICAL_ALIAS(00799490,PhysicalIniInt)
LRC_PHYSICAL_ALIAS(007994f8,PhysicalIniSectionReal)
LRC_PHYSICAL_ALIAS(007994e0,PhysicalIniReal)
LRC_PHYSICAL_ALIAS(00799834,PhysicalIniColor)
LRC_PHYSICAL_ALIAS(0079997c,PhysicalIniPoint2)
LRC_PHYSICAL_ALIAS(00799c80,PhysicalIniPoint3)
LRC_PHYSICAL_ALIAS(00799ca0,PhysicalIniColor4)
LRC_PHYSICAL_ALIAS(007a19bc,DestroyGeneralSaveWriter)
LRC_PHYSICAL_ALIAS(007a2550,ConstructGeneralSaveWriter)
LRC_PHYSICAL_ALIAS(007a2754,GeneralSaveWriterLength)
LRC_PHYSICAL_ALIAS(007a792c,releaseMemory)
LRC_PHYSICAL_ALIAS(007a7e44,scoreAllocator)
LRC_PHYSICAL_ALIAS(007a7e50,stringAllocator)
LRC_PHYSICAL_ALIAS(007abc00,nativeExp)
LRC_PHYSICAL_ALIAS(007abc28,nativeLog)
LRC_PHYSICAL_ALIAS(007abc50,nativeCos)
LRC_PHYSICAL_ALIAS(007abc78,nativeSin)
LRC_PHYSICAL_ALIAS(0066af2c,QueueGameSceneShadow)
LRC_PHYSICAL_ALIAS(0066b664,DrawGameSceneShadows)
LRC_PHYSICAL_ALIAS(006795f8,NativeGameNoise1D)
LRC_PHYSICAL_ALIAS(007abdb8,NativeGameAcosDouble)
LRC_PHYSICAL_ALIAS(007bde60,copyBytes)
LRC_PHYSICAL_ALIAS(007be280,registerRuntimeExit)
LRC_PHYSICAL_ALIAS(007be020,setBytes)
LRC_PHYSICAL_ALIAS(007be910,findCharacter)
LRC_PHYSICAL_ALIAS(007be9d0,copyBoundedString)
LRC_PHYSICAL_ALIAS(007beaf4,parseDouble)
LRC_PHYSICAL_ALIAS(007bee4d,comparePrefix)
LRC_PHYSICAL_ALIAS(007ce5cd,compareInsensitive)
LRC_PHYSICAL_ALIAS(008006f0,soundSetUserData)
LRC_PHYSICAL_ALIAS(008006f6,sound3DAttributes)
LRC_PHYSICAL_ALIAS(00800708,soundGetUserData)

#undef LRC_PHYSICAL_ALIAS
}
