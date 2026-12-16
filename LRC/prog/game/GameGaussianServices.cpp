#include "GameGaussianServices.h"
#include "game/GameVehicleNativeException.h"
#include <cstdarg>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGaussianServices* activeGaussian;
dagor_native::dx9::VertexBufferRecord** gaussianVerticesCell;
std::int32_t* gaussianReferencesCell;
std::int32_t* gaussianVertexProgramCell;
dagor_native::dx9::InitializingDriver** gaussianDriverCell;
NativeScoreAllocator** gaussianDefaultAllocatorCell;
using lrc_score_host::insertArray;

void __fastcall gaussianReleaseTable(const ScoreNativeTable<std::uint8_t>* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
void __fastcall gaussianDiagnosticContext(const char* source,std::int32_t line) {
    GameGaussianServices::Required().foundation.Diagnostics().SetContext(source,line);
}
void __cdecl gaussianDiagnosticFatal(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {GameGaussianServices::Required().foundation.Diagnostics().VFatal(1,format,
        reinterpret_cast<const unsigned char*>(arguments));}
    catch(...){va_end(arguments);throw;}
    va_end(arguments);
}
NativeScoreAllocator* __cdecl gaussianScoreAllocator() {
    return GameGaussianServices::Required().foundation.RequiredScoreAllocator();
}
void* __cdecl gaussianMoveMemory(void* destination,const void* source,std::uint32_t bytes) {
    return std::memmove(destination,source,bytes);
}

#include "GameGaussianDeclarations.inc"
#include "GameGaussianUnwindActions.inc"
#include "GameGaussianUnwindInfo.inc"
#include "GameGaussianBodies.inc"
}

GameGaussianServices::GameGaussianServices(NativeGameGaussianState nativeState,
    GameFoundationBridge& foundation,dagor_native::dx9::InitializingDriver*& driver) noexcept
    :state(nativeState),foundation(foundation),driver(driver){}
GameGaussianServices::~GameGaussianServices(){Deactivate();}
void GameGaussianServices::Activate() {
    if(activeGaussian&&activeGaussian!=this)throw std::logic_error("Gaussian owner already active");
    activeGaussian=this;
    gaussianVerticesCell=&state.vertices;gaussianReferencesCell=&state.references;
    gaussianVertexProgramCell=&state.vertexProgram;gaussianDriverCell=&driver;
    gaussianDefaultAllocatorCell=&lrc_score_host::defaultAllocator;
}
void GameGaussianServices::Deactivate() noexcept {
    if(activeGaussian==this){
        activeGaussian=nullptr;gaussianVerticesCell=nullptr;gaussianReferencesCell=nullptr;
        gaussianVertexProgramCell=nullptr;gaussianDriverCell=nullptr;gaussianDefaultAllocatorCell=nullptr;
    }
}
GameGaussianServices& GameGaussianServices::Required() {
    if(!activeGaussian)throw std::logic_error("Gaussian owner is not active");
    return *activeGaussian;
}
__declspec(naked) NativeGameGaussianKernel* __fastcall ConstructGameGaussian(NativeGameGaussianKernel*) {
    __asm { jmp gaussianNative00659eb0 }
}
__declspec(naked) void __fastcall DestroyGameGaussian(NativeGameGaussianKernel*) {
    __asm { jmp gaussianNative00659f54 }
}
__declspec(naked) void __fastcall ReleaseGameGaussian(NativeGameGaussianKernel*) {
    __asm { jmp gaussianNative0065a008 }
}
__declspec(naked) void __fastcall BuildGameGaussian(NativeGameGaussianKernel*,void*,std::int32_t) {
    __asm { jmp gaussianNative0065a354 }
}
__declspec(naked) void __fastcall ApplyGameGaussian(NativeGameGaussianKernel*,void*,
    dagor_native::dx9::TextureResourceRecord*,dagor_native::dx9::TextureResourceRecord*,
    const NativePostFXPoint2*,const NativePostFXColor*) {
    __asm { jmp gaussianNative0065a118 }
}
namespace postfx_native_bindings {
__declspec(naked) void postfxDependency00659eb0(){__asm { jmp gaussianNative00659eb0 }}
__declspec(naked) void postfxDependency00659f54(){__asm { jmp gaussianNative00659f54 }}
__declspec(naked) void postfxDependency0065a008(){__asm { jmp gaussianNative0065a008 }}
__declspec(naked) void postfxDependency0065a118(){__asm { jmp gaussianNative0065a118 }}
__declspec(naked) void postfxDependency0065a354(){__asm { jmp gaussianNative0065a354 }}
}
}
#include "GameGaussianServices.lifted_thunks.inc"
