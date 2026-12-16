#include "postfx.h"
#include "GamePostFXNativeDependencies.h"
#include "game/GameCarPlayer.h"
#include "game/GamePlayerCar.h"
#include "game/GameRendererRoutines.h"
#include "game/ScoreReplayServices.h"
#include "game/GameVehicleNativeException.h"
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GamePostFXServices* activePostFX;
NativeGamePostFXRenderer** postfxOwnerCell;
std::uint8_t* postfxInitializedCell;
NativeScoreString* postfxFilenameCell;
NativePostFXRenderModule* postfxModuleCell;
NativePostFXGaussian* postfxGaussianCells;
ScoreNativeTable<NativePostFXPoint2>* postfxHorizontalOffsetsCell;
ScoreNativeTable<NativePostFXColor>* postfxHorizontalWeightsCell;
ScoreNativeTable<NativePostFXPoint2>* postfxVerticalOffsetsCell;
ScoreNativeTable<NativePostFXColor>* postfxVerticalWeightsCell;
std::uint32_t* postfxTagsCell;
std::uint32_t* postfxInstancesCell;
NativeGameCamera* postfxCameraCell;
NativePostFXTarget** postfxTargetCell;
NativeGameMeshColorTransform* postfxMeshColorTransformCell;
NativeGameHdrTextureOwner** postfxHdrCell;
NativeGameWaterRenderer** postfxWaterCell;
std::uint8_t* postfxRestorePipelineCell;
std::uint8_t* postfxReloadHdrCell;
NativeGameRenderModules* postfxRenderModulesCell;
NativeGamePostFXRenderer** postfxActiveRendererCell;
dagor_native::dx9::InitializingDriver** postfxDriverCell;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
using lrc_score_host::temporaryAllocator;

void postfxNative004279b8();
void postfxNative004279d0();
void postfxNative00427a54();
void postfxNative00427914();
void postfxNative00428140();
void postfxNative00427a5c();
__declspec(naked) void postfxNativeRet() { __asm { ret } }
// Lifecycle slot +04 receives elapsed milliseconds on the stack. Even when
// PostFX has no work here, the x86 callee must discard that argument (RET 4).
void __fastcall postfxBeginFrame(NativeGameRenderModule*, void*, std::int32_t) {}
int __cdecl postfxPureCall() { return ::_purecall(); }
const std::uintptr_t postfxBaseRendererMethods[]{reinterpret_cast<std::uintptr_t>(&postfxPureCall)};
const std::uintptr_t postfxBaseSingletonMethods[]{reinterpret_cast<std::uintptr_t>(&postfxNative004279d0)};
const std::uintptr_t postfxRendererMethods[]{reinterpret_cast<std::uintptr_t>(&postfxNative00428140)};
const std::uintptr_t postfxSingletonMethods[]{reinterpret_cast<std::uintptr_t>(&postfxNative00427914)};
const std::uintptr_t postfxRenderModuleMethods[]{
    reinterpret_cast<std::uintptr_t>(&postfxNative00427a5c),
    reinterpret_cast<std::uintptr_t>(&postfxBeginFrame),
    reinterpret_cast<std::uintptr_t>(&postfxNativeRet),
    reinterpret_cast<std::uintptr_t>(&postfxNativeRet),
    reinterpret_cast<std::uintptr_t>(&postfxNativeRet),
    reinterpret_cast<std::uintptr_t>(&postfxNativeRet),
    reinterpret_cast<std::uintptr_t>(&postfxNative00427a54)};

NativeScorePlayer* __cdecl postfxLocalPlayer() { return lrc_score_players::getLocalPlayer(); }
NativeScoreVehicle* __fastcall postfxPlayerVehicle(const NativeScorePlayer* player) {
    return PhysicalPlayerVehicle(player);
}
std::uint8_t __fastcall postfxPlayerIsLocal(const NativeScorePlayer* player) { return player->isLocal(); }
std::uint32_t __cdecl postfxReplayEnabled() { return ScoreReplayServices::Required().PlaybackEnabled(); }
void __fastcall postfxDiagnosticContext(const char* filename,std::int32_t line) {
    GamePostFXServices::Required().foundation.Diagnostics().SetContext(filename,line);
}
void __cdecl postfxDiagnosticImmediate(const char* format,...) {
    va_list args; va_start(args,format);
    try { GamePostFXServices::Required().foundation.Diagnostics().VFatal(0,format,
        reinterpret_cast<const unsigned char*>(args)); }
    catch(...) { va_end(args); throw; }
    va_end(args);
}
void __fastcall postfxFreeAny(void* storage) {
    GamePostFXServices::Required().foundation.ReleaseAnyMemory(storage);
}
void __cdecl postfxDeleteTemporary(void* storage) { postfxFreeAny(storage); }
NativeScoreAllocator* __cdecl postfxScoreAllocator() {
    return GamePostFXServices::Required().foundation.RequiredScoreAllocator();
}
NativeScoreAllocator* __cdecl postfxStringAllocator() {
    return GamePostFXServices::Required().foundation.RequiredStringAllocator();
}
void* __fastcall postfxAllocateRenderer(NativeScoreAllocator* allocator,void*,std::uint32_t bytes) {
    auto* storage=allocator->methods->allocate(allocator,bytes);
    if(storage) ::new(storage) NativeGamePostFXRenderer;
    return storage;
}
void __fastcall postfxRawTabDestroy(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries) table->allocator->methods->release(table->allocator,table->entries);
}
void* __cdecl postfxCopyMemory(void* destination,const void* source,std::uint32_t bytes) {
    return std::memcpy(destination,source,bytes);
}
float __cdecl postfxExpFloat(float value) { return math::ExpFloat(GamePostFXServices::Required().math,value); }
void postfxExitCall(void* function) { reinterpret_cast<void (__cdecl*)()>(function)(); }
std::int32_t __cdecl postfxRegisterExit(void (__cdecl* function)()) {
    auto& exits=GamePostFXServices::Required().exits;
    exits.add(exits.context,&postfxExitCall,reinterpret_cast<void*>(function));
    return 0;
}
// The native CRT iterator destroys from the end and unwinds remaining entries
// if one destructor throws. A second exception during that unwind terminates.
void __cdecl postfxVectorDestroy(void* first,std::uint32_t stride,std::uint32_t count,
    void (__thiscall* destructor)(void*)) {
    auto* cursor=static_cast<std::uint8_t*>(first)+stride*count;
    while(count) {
        cursor-=stride; --count;
        try { destructor(cursor); }
        catch(...) {
            try { while(count) { cursor-=stride; --count; destructor(cursor); } }
            catch(...) { std::terminate(); }
            throw;
        }
    }
}
void __fastcall postfxMaterialAddReference(NativePostFXMaterial* material) {
    AddActorReference(reinterpret_cast<NativeActorReferenceObject*>(material));
}
void __fastcall postfxMaterialRelease(NativePostFXMaterial* material) {
    ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(material));
}
void __fastcall postfxReleaseMaterialPointer(NativePostFXMaterial** field) {
    auto* material=*field; *field=nullptr;
    if(material) postfxMaterialRelease(material);
}
std::uint32_t __fastcall postfxHdrFlags(const NativeGameHdrTextureOwner* hdr) {
    return EngineHdrTextureFlags00657188(hdr);
}
std::int32_t __fastcall postfxShaderVariable(const char* name) {
    return dagor_native::shaders::FindMaterialShaderName(GamePostFXServices::Required().names,name);
}
std::int32_t __fastcall postfxRegisterTexture(const char*,std::int32_t,const char* name) {
    return resources::RegisterManagedTextureName(GamePostFXServices::Required().textures,name);
}
//0068dfcc: ECX/EDX carry the allocation-site file/line, name and texture are the two stack
//words and the callee pops them (RET 8). Declaring only (name,texture) as fastcall read the
//file/line registers as arguments and left the stack unbalanced.
std::int32_t __fastcall postfxRegisterTextureObject(const char*,std::int32_t,const char* name,
    dagor_native::dx9::Texture2DRecord* texture) {
    return resources::RegisterManagedTexture(GamePostFXServices::Required().textures,name,
        reinterpret_cast<resources::RawTexture>(texture));
}
void __fastcall postfxReleaseTexture(const char*,std::int32_t,std::int32_t id) {
    resources::UnregisterManagedTexture(GamePostFXServices::Required().textures,id);
}
void __fastcall postfxRegisterModule(NativeGameRenderModules* registry,void*,NativeGameRenderModule* module) {
    RegisterGameRenderModule(*registry,module);
}
void __fastcall postfxRemoveModule(NativeGameRenderModules* registry,void*,NativeGameRenderModule* module) {
    RemoveGameRenderModule(*registry,module);
}
void __fastcall postfxBeforeDrawModules(NativeGameRenderModules* modules) {
    BeforeDrawGameRenderModules(*modules);
}
void __fastcall postfxDrawModules(NativeGameRenderModules* modules) {
    DrawGameRenderModulePass(*modules);
}

// A separate 0x28-byte ABI token adapts stack INI ownership. Only the observed
// filename fields are mirrored; the Engine parser is owned separately.
struct NativePostFXIniToken {
    foundation::IniReader* parser;
    std::uint8_t unknown04[0x10];
    NativeScoreString filename; //+14, count+18/characters+1c
    std::uint32_t unknown24;
};
static_assert(sizeof(NativePostFXIniToken)==0x28);
void refreshIniFilename(NativePostFXIniToken* token) {
    const auto& name=token->parser->Filename();
    token->filename.count=static_cast<std::int32_t>(name.size()+1);
    token->filename.characters=const_cast<char*>(name.c_str());
}
NativePostFXIniToken* __fastcall postfxIniDefaultConstruct(NativePostFXIniToken* token) {
    auto parser=std::make_unique<foundation::IniReader>();
    ::new(token) NativePostFXIniToken;
    token->parser=parser.release(); refreshIniFilename(token);
    return token;
}
NativePostFXIniToken* __fastcall postfxIniFileConstruct(NativePostFXIniToken* token,void*,
    const char* filename,const char* section) {
    auto parser=std::make_unique<foundation::IniReader>();
    parser->LoadFileAndSelect(filename,section,GamePostFXServices::Required().files);
    ::new(token) NativePostFXIniToken;
    token->parser=parser.release(); refreshIniFilename(token);
    return token;
}
void __fastcall postfxIniDestroy(NativePostFXIniToken* token) { delete token->parser; }
std::uint8_t __fastcall postfxIniLoad(NativePostFXIniToken* token,void*,const char* name,std::uint8_t clear) {
    const auto result=token->parser->LoadFile(name,GamePostFXServices::Required().files,clear!=0);
    refreshIniFilename(token); return result;
}
std::uint8_t __fastcall postfxIniSelect(NativePostFXIniToken* token,void*,const char* name) {
    return token->parser->SelectSection(name);
}
const char* __fastcall postfxIniString(const NativePostFXIniToken* token,void*,const char* key,const char* fallback) {
    return token->parser->GetString(key,fallback);
}
std::uint8_t __fastcall postfxIniBoolean(const NativePostFXIniToken* token,void*,const char* key,std::uint8_t fallback) {
    return token->parser->GetBool(key,fallback!=0);
}
double __fastcall postfxIniFloat(const NativePostFXIniToken* token,void*,const char* key,float fallback) {
    return ScoreIniReal(*token->parser,key,fallback);
}
foundation::IntVector2* __fastcall postfxIniIntPoint2(const NativePostFXIniToken* token,void*,
    foundation::IntVector2* result,const char* key,const foundation::IntVector2* fallback) {
    *result=token->parser->GetIPoint2(key,*fallback); return result;
}
foundation::Vector2* __fastcall postfxIniPoint2(const NativePostFXIniToken* token,void*,
    foundation::Vector2* result,const char* key,const foundation::Vector2* fallback) {
    *result=token->parser->GetPoint2(key,*fallback); return result;
}
foundation::Vector4* __fastcall postfxIniColor(const NativePostFXIniToken* token,void*,
    foundation::Vector4* result,const char* key,const foundation::Vector4* fallback) {
    *result=token->parser->GetColor4(key,*fallback); return result;
}
struct NativePostFXBlockToken { foundation::DataBlock* parser; std::uint8_t unused04[0x2c]; };
NativePostFXBlockToken* __fastcall postfxDataBlockConstruct(NativePostFXBlockToken* token,void*,const char* filename) {
    auto block=std::make_unique<foundation::DataBlock>();
    LoadGameDataBlockFile(*block,filename);
    ::new(token) NativePostFXBlockToken;
    token->parser=block.release(); return token;
}
void __fastcall postfxDataBlockDestroy(NativePostFXBlockToken* token) { delete token->parser; }
const foundation::DataBlock* __fastcall postfxDataBlockChild(const NativePostFXBlockToken* token,void*,const char* name) {
    const auto* child=token->parser->GetBlockByName(name);
    return child ? child : &GamePlayerCarServices::Required().EmptyBlock();
}

extern "C" {
void __cdecl lrcPostFXHandler00427914(); void __cdecl lrcPostFXHandler004279f8();
void __cdecl lrcPostFXHandler00427d94(); void __cdecl lrcPostFXHandler00427f98();
void __cdecl lrcPostFXHandler00428034(); void __cdecl lrcPostFXHandler00428140();
void __cdecl lrcPostFXHandler0042883c(); void __cdecl lrcPostFXHandler00428c1c();
void __cdecl lrcPostFXHandler00428c7c(); void __cdecl lrcPostFXHandler00428f4c();
void __cdecl lrcPostFXHandler00428fa8(); void __cdecl lrcPostFXHandler00429360();
void __cdecl lrcPostFXHandler00429a50();
}
#include "GamePostFXBodies.inc"
#include "GamePostFXUnwindActions.inc"
#include "GamePostFXUnwindInfo.inc"
}

GamePostFXServices::GamePostFXServices(NativeGamePostFXState state,GameFoundationBridge& foundation,
    GameIniFiles& files,resources::ManagedTextureManager& textures,
    dagor_native::shaders::ShaderNameRegistry& names,math::MathDispatchProvider& math,
    foundation::LifecycleExitRegistration exits) noexcept
    :state(state),foundation(foundation),files(files),textures(textures),names(names),math(math),
     exits(exits) {}
GamePostFXServices::~GamePostFXServices() { Deactivate(); }
void GamePostFXServices::Activate() {
    if(activePostFX && activePostFX!=this) throw std::logic_error("Different PostFX owners are active");
    activePostFX=this;
    postfxOwnerCell=&state.owner; postfxInitializedCell=&state.initialized;
    postfxFilenameCell=&state.filename; postfxModuleCell=&state.module;
    postfxGaussianCells=state.gaussian;
    postfxHorizontalOffsetsCell=&state.horizontalOffsets; postfxHorizontalWeightsCell=&state.horizontalWeights;
    postfxVerticalOffsetsCell=&state.verticalOffsets; postfxVerticalWeightsCell=&state.verticalWeights;
    postfxTagsCell=state.tags; postfxInstancesCell=&state.instances;
    postfxCameraCell=&state.camera; postfxTargetCell=&state.target;
    postfxMeshColorTransformCell=&state.meshColorTransform;
    postfxHdrCell=&state.hdr; postfxWaterCell=&state.water;
    postfxRestorePipelineCell=&state.restorePipeline; postfxReloadHdrCell=&state.reloadHdr;
    postfxRenderModulesCell=&state.renderModules; postfxActiveRendererCell=&state.activeRenderer;
    postfxDriverCell=&state.driver;
}
void GamePostFXServices::Deactivate() noexcept {
    if(activePostFX==this) activePostFX=nullptr;
}
GamePostFXServices& GamePostFXServices::Required() {
    if(!activePostFX) throw std::logic_error("Canonical PostFX owners and rendering adapters are required");
    return *activePostFX;
}
void InitializeGamePostFXStatics() { postfxNative0042883c(); }
__declspec(naked) NativeGamePostFXRenderer* RequiredGamePostFXRenderer() {
    __asm { jmp postfxNative00428034 }
}
void __fastcall InitializeGamePostFX(foundation::IniReader& parser) {
    NativePostFXIniToken token; token.parser=&parser; refreshIniFilename(&token);
    __asm { lea ecx,token
            call postfxNative0042a128 }
}
void ReleaseGamePostFX() { postfxNative00427ca8(); }
void ResetGamePostFX() { postfxNative00427f98(); }
__declspec(naked) void __fastcall ActGamePostFX(NativePostFXRenderModule*,void*,std::int32_t) {
    __asm { jmp postfxNative00427a5c }
}
__declspec(naked) void __fastcall RenderGamePostFX(NativeGamePostFXRenderer*,void*,std::uint32_t) {
    __asm { jmp postfxNative00428140 }
}
__declspec(naked) void __fastcall BuildGamePostFXGaussianSamples(ScoreNativeTable<NativePostFXPoint2>*,
    ScoreNativeTable<NativePostFXColor>*,std::int32_t,float,float,const NativePostFXPoint2*) {
    __asm { jmp postfxNative0042a23c }
}
namespace postfx_native_bindings {
__declspec(naked) void postfxSource004278d4() { __asm jmp postfxNative004278d4 }
__declspec(naked) void postfxSource004279f8() { __asm jmp postfxNative004279f8 }
__declspec(naked) void postfxSource00428c7c() { __asm jmp postfxNative00428c7c }
__declspec(naked) void postfxSource00428f4c() { __asm jmp postfxNative00428f4c }
__declspec(naked) void postfxSource00428fa8() { __asm jmp postfxNative00428fa8 }
__declspec(naked) void postfxSource004398b4() { __asm jmp postfxNative004398b4 }
__declspec(naked) void postfxSourceVectorDestroy() { __asm jmp postfxVectorDestroy }
}
}
#include "postfx.lifted_thunks.inc"
