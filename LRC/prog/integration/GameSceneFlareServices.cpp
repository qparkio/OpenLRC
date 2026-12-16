#include "GameSceneFlareServices.h"
#include "GameApplicationSceneLoading.h"
#include "GameActorEngine.h"
#include "game/GameTrackStorage.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GameVehicleNativeException.h"
#include "recovery/foundation_sort.h"
#include "recovery/foundation_lifecycle.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "memory/MathDoubleSineCosine.h"
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameSceneFlareServices* activeFlares;
NativeGameSceneFlares** flarePrimaryCell;
NativeGameSceneFlares** flareSecondaryCell;
NativeGameCamera* flareCameraCell;
dagor_native::dx9::MatrixTransform* flareWorldCell;
dagor_native::dx9::InitializingDriver** flareDriverCell;
std::uint32_t* flareFogPipelineCell;
std::uint8_t* flareSwapRedBlueCell;
NativeScoreAllocator** flareScoreAllocatorCell;
NativeScoreAllocator** flareStringAllocatorCell;
NativeScoreAllocator** flareTemporaryAllocatorCell;
const NativeGamePortalVisibilityTagMethods* flareTagMethodsCell;
using lrc_score_host::insertArray;

void __fastcall flareReleaseMemory(void* value){lrc_score_host::releaseAnyMemory(value);}
void __cdecl flareReleaseStackMemory(void* value){lrc_score_host::releaseAnyMemory(value);}
void __fastcall flareReleaseString(NativeScoreString* value){track_storage::Release(*value);}
void __fastcall flareReleaseTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall flareReleaseStringTable(ScoreNativeTable<NativeScoreString>* table) {
    for(std::int32_t index=0;index<table->count;++index)track_storage::Release(table->entries[index]);
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
NativeScoreString* __fastcall flareAssignString(NativeScoreString* destination,void*,const NativeScoreString* source) {
    AssignActorString(*destination,track_storage::Text(*source));return destination;
}
NativeScoreAllocator* __cdecl flareDefaultAllocator(){return GameSceneFlareServices::Required().process.Bridge().RequiredDefaultAllocator();}
NativeScoreAllocator* __cdecl flareStringAllocator(){return GameSceneFlareServices::Required().process.Bridge().RequiredStringAllocator();}
void __fastcall flareFormatString(NativeScoreString* text,void*,std::int32_t size,
    const char* pattern,const std::int32_t* args){lrc_score_host::formatString(text,size,pattern,args);}
resources::RawTexture __fastcall flareAcquireTexture(const char*,std::int32_t,std::int32_t id,std::int32_t variant) {
    return resources::AcquireManagedTexture(GameSceneFlareServices::Required().textures,id,variant);
}
void __fastcall flareReleaseTexture(const char*,std::int32_t,std::int32_t id,std::uint32_t variant) {
    resources::ReleaseManagedTexture(GameSceneFlareServices::Required().textures,id,variant);
}
std::int32_t __fastcall flareFindTexture(std::uint32_t token,std::uint8_t embm) {
    return resources::RegisterManagedTextureToken(GameSceneFlareServices::Required().textures,token,embm!=0);
}
std::uint32_t __cdecl flareClock(){return foundation::ReadEngineMilliseconds(GameSceneFlareServices::Required().process.Clock());}
void __fastcall flareDiagnosticContext(const char* file,std::int32_t line) {
    GameSceneFlareServices::Required().process.Diagnostics().SetContext(file,line);
}
void __cdecl flareDiagnosticFatal(const char* pattern,...) {
    va_list args;va_start(args,pattern);
    try {GameSceneFlareServices::Required().process.Diagnostics().VFatal(1,pattern,
        reinterpret_cast<const unsigned char*>(args));}
    catch(...){va_end(args);throw;}
    va_end(args);
}
void* __cdecl flareMemoryMove(void* destination,const void* source,std::uint32_t size) {
    return std::memmove(destination,source,size);
}
std::int32_t __cdecl flareCompareText(const char* first,const char* second){return std::strcmp(first,second);}
std::int32_t __cdecl flareCrtRandom(){return std::rand();} //007be1aa uses linked CRT TLS seed
using FlareCompare=std::int32_t (__fastcall*)(const void*,const void*);
int compareFlare(void* context,const void* first,const void* second) {
    return reinterpret_cast<FlareCompare>(context)(first,second);
}
void __fastcall flareSort(void* entries,std::int32_t count,std::uint32_t stride,FlareCompare compare) {
    foundation::SortRecords(entries,count,stride,compareFlare,reinterpret_cast<void*>(compare));
}
float __cdecl flareCosFloat(float value) {
    auto& classification=GameSceneFlareServices::Required().process.MathCpuClassification();
    auto backend=math::SelectMathBackend(classification);
    if(backend==math::MathBackend::Initialize){math::InitializeMathCpu(classification);backend=math::SelectMathBackend(classification);}
    std::uint32_t bits;std::memcpy(&bits,&value,4);
    bits=backend==math::MathBackend::Simd?math::CosFloatSimd(bits):math::CosFloatBaseline(bits);
    std::memcpy(&value,&bits,4);return value;
}
double __cdecl flareSinDouble(double value) {
    auto& classification=GameSceneFlareServices::Required().process.MathCpuClassification();
    auto backend=math::SelectMathBackend(classification);
    if(backend==math::MathBackend::Initialize){math::InitializeMathCpu(classification);backend=math::SelectMathBackend(classification);}
    std::uint64_t bits;std::memcpy(&bits,&value,8);
    bits=backend==math::MathBackend::Simd?math::SinDoubleSimd(bits):math::SinDoubleBaseline(bits);
    std::memcpy(&value,&bits,8);return value;
}
// The same scene-file graph operations used by TrackCamera/SceneLoading.
NativeGameSectorTree* __fastcall flareConstructSectorTree(NativeGameSectorTree* tree) {
    GameApplicationSceneLoadingServices::Required().engine.InitializeSectorTree(*tree);return tree;
}
std::int32_t __fastcall flareLoadSectorTree(const char* path,NativeGameSectorTree* tree,
    std::uint32_t flags,std::uint32_t mode) {
    return GameApplicationSceneLoadingServices::Required().engine.LoadSectorTree(path,*tree,flags,mode);
}
void __fastcall flareUpdateSectorTree(NativeGameSectorNode* node) {
    GameApplicationSceneLoadingServices::Required().engine.UpdateSectorTree(node);
}
void __fastcall flareDestroySectorTree(NativeGameSectorTree* tree) {
    GameApplicationSceneLoadingServices::Required().engine.DestroySectorTree(*tree);
}
#include "GameSceneFlareDeclarations.inc"
#include "GameSceneFlareUnwindActions.inc"
#include "GameSceneFlareUnwindInfo.inc"
#include "GameSceneFlareBodies.inc"

struct FlareInput : NativeCameraInput {foundation::ByteInput* source;};
void __fastcall readFlareInput(NativeCameraInput* input,void*,void* target,std::int32_t bytes) {
    static_cast<FlareInput*>(input)->source->Read(target,bytes);
}
void __fastcall seekFlareInput(NativeCameraInput* input,void*,std::int32_t bytes) {
    GameApplicationWorldServices::Required().engine.SeekInputRelative(*static_cast<FlareInput*>(input)->source,bytes);
}
const NativeCameraInputMethods flareInputMethods{0,
    reinterpret_cast<decltype(NativeCameraInputMethods::read)>(&readFlareInput),{0,0,0},
    reinterpret_cast<decltype(NativeCameraInputMethods::seekRelative)>(&seekFlareInput)};
}
GameSceneFlareServices::GameSceneFlareServices(NativeGameSceneFlareState state,
    GameProcessFoundation& process,resources::ManagedTextureManager& textures,
    GamePortalVisibilityServices& visibility) noexcept
    :state(state),process(process),textures(textures),visibility(visibility){}
GameSceneFlareServices::~GameSceneFlareServices(){Deactivate();}
void GameSceneFlareServices::Activate() {
    if(activeFlares&&activeFlares!=this)throw std::logic_error("Scene flare owner already active");
    activeFlares=this;
    flarePrimaryCell=&state.primary;flareSecondaryCell=&state.secondary;
    flareCameraCell=&state.camera;flareWorldCell=&state.world;flareDriverCell=&state.driver;
    flareFogPipelineCell=&state.fogPipeline;flareSwapRedBlueCell=&state.swapRedBlue;
    flareScoreAllocatorCell=&lrc_score_host::scoreAllocator;
    flareStringAllocatorCell=&lrc_score_host::stringAllocator;
    flareTemporaryAllocatorCell=&lrc_score_host::temporaryAllocator;
    flareTagMethodsCell=&GamePortalVisibilityTagMethods();
}
void GameSceneFlareServices::Deactivate() noexcept {
    if(activeFlares==this){activeFlares=nullptr;flarePrimaryCell=nullptr;flareSecondaryCell=nullptr;
        flareCameraCell=nullptr;flareWorldCell=nullptr;flareDriverCell=nullptr;
        flareFogPipelineCell=nullptr;flareSwapRedBlueCell=nullptr;flareScoreAllocatorCell=nullptr;
        flareStringAllocatorCell=nullptr;flareTemporaryAllocatorCell=nullptr;flareTagMethodsCell=nullptr;}
}
GameSceneFlareServices& GameSceneFlareServices::Required() {
    if(!activeFlares)throw std::logic_error("Scene flare owner is not active");return *activeFlares;
}
__declspec(naked) std::uint32_t __fastcall LoadNativeGameSceneFlares(NativeCameraInput*,const NativeSceneFlareTextureMap*) {
    __asm {jmp flareNative006a1fd4}
}
std::uint32_t LoadGameSceneFlares(foundation::ByteInput& input,const NativeSceneFlareTextureMap& textures) {
    FlareInput adapter{{&flareInputMethods},&input};return LoadNativeGameSceneFlares(&adapter,&textures);
}
__declspec(naked) void __fastcall ConfigureGameSceneFlares(const foundation::IniSection*) {
    __asm {jmp flareNative006a1544}
}
__declspec(naked) void __fastcall RebuildGameSceneFlareBuffers(NativeGameSceneFlares*) {
    __asm {jmp flareNative006a0688}
}
__declspec(naked) void __fastcall DestroyGameSceneFlares(NativeGameSceneFlares*,void*,std::uint32_t) {
    __asm {jmp flareNative0069fb1c}
}
__declspec(naked) void ClearGameSceneFlares(){__asm {jmp flareNative006a088c}}
__declspec(naked) void DrawGameSceneFlares(){__asm {jmp flareNative0069fcd0}}
__declspec(naked) void DrawGameReflectionFlares(){__asm {jmp flareNative006a31f8}}
}
namespace lrc::game {
__declspec(naked) void __cdecl EngineRenderCall0069fcd0(){__asm {jmp DrawGameSceneFlares}}
}
#include "GameSceneFlareServices.lifted_thunks.inc"
