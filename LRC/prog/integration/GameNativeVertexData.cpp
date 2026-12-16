#include "GameNativeVertexData.h"
#include "game/GameVehicleNativeException.h"
#include "include/native_shader_functions.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNativeVertexDataServices* activeVertexData;
const NativeGameVertexDataMethods* vertexSourceMethodsCell;
const NativeGameVertexDataMethods* vertexDataMethodsCell;
std::int32_t* vertexSerializedCountCell;
dagor_native::dx9::InitializingDriver** vertexDriverCell;
NativeScoreAllocator** vertexDefaultAllocatorCell;

void __fastcall vertexConstructReference(NativeActorReferenceObject* object) {
    ConstructActorReference(*object);
}
void __fastcall vertexDestroyReference(NativeActorReferenceObject* object) {
    DestroyActorReference(*object);
}
void __fastcall vertexReleaseMemory(void* object){lrc_score_host::releaseAnyMemory(object);}
void __fastcall vertexReleaseTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void* __cdecl vertexMoveMemory(void* destination,const void* source,std::uint32_t bytes) {
    return std::memmove(destination,source,bytes);
}
std::int32_t __fastcall vertexChannelSize(std::uint32_t type) {
    return dagor_native::shaders::ShaderParameterStorageSize(type);
}
std::int32_t __fastcall vertexDeclarationIndex(
    const dagor_native::shaders::ShaderVertexChannel* channels,std::int32_t count,std::int32_t stride) {
    return dagor_native::shaders::FindOrCreateShaderMeshDeclaration(
        GameNativeVertexDataServices::Required().declarations,channels,count,stride);
}
void __fastcall vertexDiagnosticContext(const char* source,std::int32_t line) {
    GameNativeVertexDataServices::Required().foundation.Diagnostics().SetContext(source,line);
}
void __cdecl vertexDiagnosticFatal(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {GameNativeVertexDataServices::Required().foundation.Diagnostics().VFatal(1,format,
        reinterpret_cast<const unsigned char*>(arguments));}
    catch(...){va_end(arguments);throw;}
    va_end(arguments);
}

#include "GameNativeVertexDataDeclarations.inc"
#include "GameNativeVertexDataUnwindActions.inc"
#include "GameNativeVertexDataUnwindInfo.inc"
#include "GameNativeVertexDataBodies.inc"

__declspec(naked) const char* __fastcall vertexSourceName(NativeActorReferenceObject*,void*) {
    __asm { jmp vertexNative00647220 }
}
__declspec(naked) const char* __fastcall vertexDataName(NativeActorReferenceObject*,void*) {
    __asm { jmp vertexNative00647228 }
}
__declspec(naked) std::uint32_t __fastcall vertexQuery18(NativeActorReferenceObject*,void*,std::uint32_t) {
    __asm {
        xor eax,eax
        ret 4
    } //0048fda8: one stack word, no read
}
NativeGameVertexDataMethods makeVertexMethods(bool source) {
    NativeGameVertexDataMethods methods{ActorReferenceMethods(),
        reinterpret_cast<decltype(NativeGameVertexDataMethods::query18)>(&vertexQuery18)};
    methods.reference.destroy=source?
        reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&DestroyGameGlobalVertexDataSource):
        reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&DestroyGameGlobalVertexData);
    methods.reference.className=source?
        reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&vertexSourceName):
        reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&vertexDataName);
    return methods;
}
struct VertexInputAdapter {
    NativeGameVertexDataInput input;
    foundation::ByteInput* source;
};
void __fastcall readVertexInput(NativeGameVertexDataInput* input,void*,void* destination,std::int32_t bytes) {
    reinterpret_cast<VertexInputAdapter*>(input)->source->Read(destination,bytes);
}
const NativeGameVertexDataInputMethods vertexInputMethods{
    0,reinterpret_cast<decltype(NativeGameVertexDataInputMethods::read)>(&readVertexInput)
};
}

GameNativeVertexDataServices::GameNativeVertexDataServices(NativeGameVertexDataState nativeState,
    GameFoundationBridge& foundation,GameActorEngineServices& actors,
    dagor_native::shaders::ShaderMeshDeclarationRuntime& declarations) noexcept
    :state(nativeState),foundation(foundation),actors(actors),declarations(declarations){}
GameNativeVertexDataServices::~GameNativeVertexDataServices(){Deactivate();}
void GameNativeVertexDataServices::Activate() {
    if(activeVertexData&&activeVertexData!=this)throw std::logic_error("Native vertex data owner already active");
    activeVertexData=this;
    vertexSerializedCountCell=&state.serializedCount;
    vertexDriverCell=&declarations.driver;
    vertexDefaultAllocatorCell=&lrc_score_host::defaultAllocator;
    NativeGameGlobalVertexDataSourceMethods();
    NativeGameGlobalVertexDataMethods();
}
void GameNativeVertexDataServices::Deactivate() noexcept {
    if(activeVertexData==this){
        activeVertexData=nullptr;vertexSerializedCountCell=nullptr;
        vertexDriverCell=nullptr;vertexDefaultAllocatorCell=nullptr;
    }
}
GameNativeVertexDataServices& GameNativeVertexDataServices::Required() {
    if(!activeVertexData)throw std::logic_error("Native vertex data owner is not active");
    return *activeVertexData;
}
const NativeGameVertexDataMethods& NativeGameGlobalVertexDataSourceMethods() {
    static const NativeGameVertexDataMethods methods=makeVertexMethods(true);
    vertexSourceMethodsCell=&methods;
    return methods;
}
const NativeGameVertexDataMethods& NativeGameGlobalVertexDataMethods() {
    static const NativeGameVertexDataMethods methods=makeVertexMethods(false);
    vertexDataMethodsCell=&methods;
    return methods;
}
__declspec(naked) NativeGameGlobalVertexData* __fastcall ConstructGameGlobalVertexData(
    NativeGameGlobalVertexData*) { __asm { jmp vertexNative00647230 } }
__declspec(naked) void __fastcall ReleaseGameGlobalVertexData(NativeGameGlobalVertexData*) {
    __asm { jmp vertexNative00647178 }
}
__declspec(naked) void __fastcall DestroyGameGlobalVertexData(NativeGameGlobalVertexData*,void*,std::uint32_t) {
    __asm { jmp vertexNative00647158 }
}
__declspec(naked) void __fastcall UploadGameGlobalVertexData(NativeGameGlobalVertexData*,void*,
    NativeGameGlobalVertexDataSource*,NativeGameMaterialElementProgress*) {
    __asm { jmp vertexNative00647254 }
}
__declspec(naked) NativeGameGlobalVertexDataSource* __fastcall ConstructGameGlobalVertexDataSourceAt(
    NativeGameGlobalVertexDataSource*) { __asm { jmp vertexNative006479b0 } }
__declspec(naked) NativeGameGlobalVertexDataSource* __fastcall ConstructGameGlobalVertexDataSourceWithChannels(
    NativeGameGlobalVertexDataSource*,void*,const dagor_native::shaders::ShaderVertexChannel*,std::int32_t) {
    __asm { jmp vertexNative00647a18 }
}
__declspec(naked) void __fastcall ReleaseGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource*) {
    __asm { jmp vertexNative00647074 }
}
__declspec(naked) void __fastcall DestroyGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource*,void*,std::uint32_t) {
    __asm { jmp vertexNative00647054 }
}
__declspec(naked) void __fastcall LoadNativeGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource*,void*,
    NativeGameVertexDataInput*) { __asm { jmp vertexNative00647b9c } }
void LoadGameGlobalVertexDataSource(NativeGameGlobalVertexDataSource& source,foundation::ByteInput& input) {
    VertexInputAdapter borrowed{{&vertexInputMethods},&input};
    LoadNativeGameGlobalVertexDataSource(&source,nullptr,&borrowed.input);
}
}
#include "GameNativeVertexData.lifted_thunks.inc"
