#pragma once
#include "native_dx9.h"
#include "native_dx9_blocks.h" // original thiscall convention

namespace dagor_native::dx9 {
struct AffineTransform {float value[12];};
struct MatrixTransform {float value[16];};
struct TransformDevice9;
struct TransformDevice9Methods {
    OpaqueMethod beforeSetTransform[44];
    Result (LRC_DX9_STDCALL* SetTransform)(TransformDevice9*,std::uint32_t,const MatrixTransform*); // +B0
    Result (LRC_DX9_STDCALL* GetTransform)(TransformDevice9*,std::uint32_t,MatrixTransform*); // +B4
};
struct TransformDevice9 {const TransformDevice9Methods* methods;};
struct TransformDriver;
struct TransformDriverMethods {
    OpaqueMethod beforeTransforms[64];
    std::uint32_t (LRC_DX9_THISCALL* SetAffineTransform)(TransformDriver*,std::uint32_t,const AffineTransform*); // +100
    std::uint32_t (LRC_DX9_THISCALL* SetMatrixTransform)(TransformDriver*,std::uint32_t,const MatrixTransform*); // +104
    std::uint32_t (LRC_DX9_THISCALL* GetAffineTransform)(TransformDriver*,std::uint32_t,AffineTransform*); // +108
    std::uint32_t (LRC_DX9_THISCALL* GetMatrixTransform)(TransformDriver*,std::uint32_t,MatrixTransform*); // +10C
    void (LRC_DX9_THISCALL* GetWorldView)(TransformDriver*,AffineTransform*); // +110
    void (LRC_DX9_THISCALL* GetWorldViewProjection)(TransformDriver*,MatrixTransform*,float* optionalExtents); // +114
    std::uint32_t (LRC_DX9_THISCALL* SetPerspective)(TransformDriver*,float,float,float,float); // +118
    std::uint32_t (LRC_DX9_THISCALL* GetPerspective)(TransformDriver*,float*,float*,float*,float*); // +11C
};
struct TransformDriver {const TransformDriverMethods* methods;};
enum class TransformFailure {SetTransform,GetTransform,NullOutput,PerspectiveUnavailable};
struct TransformDiagnostics {
    void* context=nullptr;
    // Carries the native source-line selection and HRESULT. Original formatting
    // and global diagnostic-string ownership remain at this typed boundary.
    void (*report)(void*,TransformFailure,Result,std::uint32_t sourceLine)=nullptr;
};
struct TransformRuntime {
    RenderContext* render=nullptr; // shared device pointer009B7DC8
    float perspective[4]{}; //009B7DD4..E0: scaleX,scaleY,near,far
    AffineTransform worldView{}; //009B7DE4
    float projectionAxisExtents[4]{}; //009B7E14
    MatrixTransform worldViewProjection{}; //009B7600
    std::uint8_t perspectiveValid=0,projectionValid=0,worldViewValid=0; //009B7E84/88/8C
    TransformDiagnostics diagnostics;
};
bool SetMatrixTransform(TransformRuntime&,std::uint32_t,const MatrixTransform*); //007E66BC
bool GetMatrixTransform(TransformRuntime&,std::uint32_t,MatrixTransform*); //007E6738
bool SetAffineTransform(TransformRuntime&,std::uint32_t,const AffineTransform*); //007E67A8
bool GetAffineTransform(TransformRuntime&,std::uint32_t,AffineTransform*); //007E6868
void GetWorldView(TransformRuntime&,TransformDriver*,AffineTransform*); //007E690C
void UpdateWorldView(TransformRuntime&,TransformDriver*); //007E6990
void GetWorldViewProjection(TransformRuntime&,TransformDriver*,MatrixTransform*,float* optionalExtents); //007E6C3C
void UpdateWorldViewProjection(TransformRuntime&,TransformDriver*); //007E6D08
bool SetPerspective(TransformRuntime&,float scaleX,float scaleY,float nearPlane,float farPlane); //007E7028
bool GetPerspective(TransformRuntime&,float* scaleX,float* scaleY,float* nearPlane,float* farPlane); //007E7104

// Host binding, not a native object-layout claim. All eight Driver3d slots
// route to the recovered bodies above; COM and diagnostic providers are hosts.
struct TransformDriverBindings:TransformDriver {TransformRuntime* runtime=nullptr;};
void ConnectTransformDriver(TransformDriverBindings&,TransformRuntime&);
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(AffineTransform)==48 && sizeof(MatrixTransform)==64,"native transform sizes");
static_assert(offsetof(TransformDevice9Methods,SetTransform)==0xb0 && offsetof(TransformDevice9Methods,GetTransform)==0xb4,"native D3D9 transform slots");
static_assert(offsetof(TransformDriverMethods,SetAffineTransform)==0x100 && offsetof(TransformDriverMethods,GetPerspective)==0x11c,"native Driver3d transform slots");
#endif
} // namespace dagor_native::dx9
