#pragma once
#include "ScoreNativeStorage.h"
#include "integration/GameFoundationBridge.h"
#include "include/native_dx9_driver_dispatch.h"

namespace lrc::game {
struct NativePostFXPoint2;
struct NativePostFXColor;
struct NativeGameGaussianPass { std::int32_t pixelProgram,stateBlock; };
// Native0x1c, no vtable. Construction leaves maxSamplesPerPass untouched.
struct NativeGameGaussianKernel {
    std::int32_t sampleCount,maxSamplesPerPass;
    ScoreNativeTable<NativeGameGaussianPass> passes;
    std::int32_t declarationHandle;
};
struct NativeGameGaussianState {
    NativeGameGaussianKernel (&kernels)[3]; //0093075c/778/794, same PostFX records
    dagor_native::dx9::VertexBufferRecord*& vertices; //00934e50, shared quad buffer
    std::int32_t& references; //00934e54
    std::int32_t& vertexProgram; //0092b770, initial native=-1
};
class GameGaussianServices {
public:
    GameGaussianServices(NativeGameGaussianState,GameFoundationBridge&,
        dagor_native::dx9::InitializingDriver*&) noexcept;
    ~GameGaussianServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGaussianServices& Required();
    NativeGameGaussianState state;
    GameFoundationBridge& foundation;
    dagor_native::dx9::InitializingDriver*& driver;
};
NativeGameGaussianKernel* __fastcall ConstructGameGaussian(NativeGameGaussianKernel*); //00659eb0
void __fastcall DestroyGameGaussian(NativeGameGaussianKernel*); //00659f54
void __fastcall ReleaseGameGaussian(NativeGameGaussianKernel*); //0065a008
void __fastcall BuildGameGaussian(NativeGameGaussianKernel*,void*,std::int32_t samples); //0065a354,RET04
void __fastcall ApplyGameGaussian(NativeGameGaussianKernel*,void*,
    dagor_native::dx9::TextureResourceRecord* source,dagor_native::dx9::TextureResourceRecord* destination,
    const NativePostFXPoint2* offsets,const NativePostFXColor* weights); //0065a118,RET10
}
static_assert(sizeof(lrc::game::NativeGameGaussianPass)==8);
static_assert(sizeof(lrc::game::NativeGameGaussianKernel)==0x1c);
static_assert(offsetof(lrc::game::NativeGameGaussianKernel,passes)==8);
static_assert(offsetof(lrc::game::NativeGameGaussianKernel,declarationHandle)==0x18);
