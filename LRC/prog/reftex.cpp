#include "reftex.h"
#include "game/GameCarPlayer.h"
#include "game/GamePlayerCar.h"
#include "game/GamePlayerParameters.h"
#include "game/GameRendererRoutines.h"
#include "game/GameVehicleGroundTrace.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehicleNativeException.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameReflectionServices* activeReflection;
float* reftexSmoothingCell;
std::int32_t* reftexShaderVariableCell;
std::int32_t* reftexTextureIdCell;
std::uint8_t* reftexForcePlaneCell;
std::uint8_t* reftexScratchInitializedCell;
dagor_native::dx9::Texture2DRecord** reftexTextureCell;
ScoreNativeTable<NativeScoreVector>* reftexPlanePointsCell;
ScoreNativeTable<NativeScoreVehicle*>* reftexVehiclesCell;
NativeLadaGameMode** reftexModeCell;
NativeGameCamera* reftexCameraCell;
NativeGameRenderModules* reftexRenderModulesCell;
dagor_native::dx9::InitializingDriver** reftexDriverCell;
using lrc_score_host::defaultAllocator;
using lrc_score_host::scoreAllocator;
using lrc_score_host::temporaryAllocator;
using lrc_score_host::insertArray;

void __fastcall reftexIniSelect(foundation::IniReader* reader,void*,const char* section) {
    reader->SelectSection(section);
}
std::uint32_t __fastcall reftexIniBoolean(const foundation::IniReader* reader,void*,
    const char* key,std::int32_t fallback) { return reader->GetBool(key,fallback!=0); }
std::int32_t __fastcall reftexShaderVariable(const char* name) {
    return dagor_native::shaders::FindMaterialShaderName(GameReflectionServices::Required().names,name);
}
std::int32_t __fastcall reftexRegisterTexture(const char* name,
    dagor_native::dx9::Texture2DRecord* texture) {
    return resources::RegisterManagedTexture(GameReflectionServices::Required().textures,name,
        reinterpret_cast<resources::RawTexture>(texture));
}
void __fastcall reftexUnregisterTexture(const char*,std::int32_t,std::int32_t id) {
    resources::UnregisterManagedTexture(GameReflectionServices::Required().textures,id);
}
bool __fastcall reftexSetTexture(std::int32_t variable,std::int32_t id) {
    return dagor_native::shaders::SetShaderGlobalTexture(GameReflectionServices::Required().shaders,
        variable,id);
}
void __fastcall reftexDiagnosticContext(const char* filename,std::int32_t line) {
    GameReflectionServices::Required().foundation.Diagnostics().SetContext(filename,line);
}
void __cdecl reftexDiagnosticImmediate(const char* format,...) {
    va_list args; va_start(args,format);
    try { GameReflectionServices::Required().foundation.Diagnostics().VFatal(0,format,
        reinterpret_cast<const unsigned char*>(args)); }
    catch(...) { va_end(args); throw; }
    va_end(args);
}
void __fastcall reftexFreeAny(void* storage) {
    GameReflectionServices::Required().foundation.ReleaseAnyMemory(storage);
}
void __fastcall reftexRawTabDestroy(ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries) table->allocator->methods->release(table->allocator,table->entries);
}
NativeScorePlayer* __cdecl reftexLocalPlayer() { return lrc_score_players::getLocalPlayer(); }
void reftexDrawSceneFlares() { DrawGameReflectionFlares(); }
std::uint8_t __fastcall reftexTraceGround(const NativeScoreVector* point,
    const NativeScoreVector* direction,float* distance,std::int32_t* material) {
    return TracePhysicalGround(point,direction,distance,material);
}
void reftexExitCall(void* function) { reinterpret_cast<void (__cdecl*)()>(function)(); }
std::int32_t __cdecl reftexRegisterExit(void (__cdecl* function)()) {
    auto& exits=GameReflectionServices::Required().exits;
    exits.add(exits.context,&reftexExitCall,reinterpret_cast<void*>(function));
    return 0;
}

extern "C" { void __cdecl lrcRefTexHandler0042b210(); }
#include "GameRefTexBodies.inc"
#include "GameRefTexUnwindActions.inc"
#include "GameRefTexUnwindInfo.inc"
}

GameReflectionServices::GameReflectionServices(NativeGameReflectionState state,
    GameFoundationBridge& foundation,resources::ManagedTextureManager& textures,
    dagor_native::shaders::ShaderNameRegistry& names,
    dagor_native::shaders::ShaderGlobalRuntime& shaders,GameSceneFlareServices& flares,
    foundation::LifecycleExitRegistration exits) noexcept
    :state(state),foundation(foundation),textures(textures),names(names),shaders(shaders),
     flares(flares),exits(exits) {}
GameReflectionServices::~GameReflectionServices() { Deactivate(); }
void GameReflectionServices::Activate() {
    if(activeReflection && activeReflection!=this)
        throw std::logic_error("Another native reflection adapter is active");
    activeReflection=this;
    reftexSmoothingCell=&state.smoothingCoefficient;
    reftexShaderVariableCell=&state.shaderVariable;
    reftexTextureIdCell=&state.textureId;
    reftexForcePlaneCell=&state.forcePlaneUpdate;
    reftexScratchInitializedCell=&state.scratchInitialized;
    reftexTextureCell=&state.texture;
    reftexPlanePointsCell=&state.planePoints;
    reftexVehiclesCell=&state.vehicles;
    reftexModeCell=&state.mode;
    reftexCameraCell=&state.camera;
    reftexRenderModulesCell=&state.renderModules;
    reftexDriverCell=&state.driver;
}
void GameReflectionServices::Deactivate() noexcept {
    if(activeReflection==this) {
        activeReflection=nullptr;
        reftexSmoothingCell=nullptr;reftexShaderVariableCell=nullptr;reftexTextureIdCell=nullptr;
        reftexForcePlaneCell=nullptr;reftexScratchInitializedCell=nullptr;reftexTextureCell=nullptr;
        reftexPlanePointsCell=nullptr;reftexVehiclesCell=nullptr;reftexModeCell=nullptr;
        reftexCameraCell=nullptr;reftexRenderModulesCell=nullptr;reftexDriverCell=nullptr;
    }
}
GameReflectionServices& GameReflectionServices::Required() {
    if(!activeReflection) throw std::logic_error("Native game reflection services required");
    return *activeReflection;
}
void ApplyGameReflectionParameters() {
    const auto* parameters = GetGamePlayerParameters();
    // Native0042a480 publishes a DWORD without an x87 conversion.
    std::memcpy(&GameReflectionServices::Required().state.smoothingCoefficient,
        &parameters->reflectionNormalSmoothing, sizeof(float));
}
__declspec(naked) void __fastcall ConfigureSceneTextures0042a490(foundation::IniReader&) {
    __asm { jmp reftexNative0042a490 }
}
void ReleaseSceneTextures0042a6fc() { reftexNative0042a6fc(); }
void UpdateGameSceneTextures() { reftexNative0042a74c(); }
void AdvanceGameSceneTextures(float deltaTime) { RenderGameReflectionTextures(deltaTime); }
__declspec(naked) void __stdcall RenderGameReflectionTextures(float) {
    __asm { jmp reftexNative0042a5b0 }
}
void RenderGameReflectionEnvironment() { reftexNative0042aec4(); }
__declspec(naked) void __fastcall RenderGameVehicleReflection(NativeScoreVehicle*,std::uint8_t) {
    __asm { jmp reftexNative0042b210 }
}
__declspec(naked) void __fastcall RenderGamePhysicalReflections(std::uint8_t,void*,float) {
    __asm { jmp reftexNative0042b9b0 }
}
__declspec(naked) std::uint32_t __fastcall FitGameReflectionPlane(
    ScoreNativeTable<NativeScoreVector>*,NativeScoreVector*,NativeScoreVector*) {
    __asm { jmp reftexNative0042ac34 }
}
__declspec(naked) std::int32_t __fastcall SolveGameReflectionJacobi(void*,float* const*,
    float*,float* const*) { __asm { jmp reftexNative0042a7d0 } }
void ReleaseGameReflectionScratch() { reftexNative0042a764(); }
}
#include "reftex.lifted_thunks.inc"
