#pragma once
#include "native_dx9_blocks.h"

namespace dagor_native::dx9 {
struct ReadbackDevice9;
struct ReadbackDevice9Methods {
    OpaqueMethod beforeBackBuffer[18];
    Result (LRC_DX9_STDCALL* GetBackBuffer)(ReadbackDevice9*,std::uint32_t,std::uint32_t,std::uint32_t,Surface9**); // +48
    OpaqueMethod beforeRenderTargetData[13];
    Result (LRC_DX9_STDCALL* GetRenderTargetData)(ReadbackDevice9*,Surface9*,Surface9*); // +80
    Result (LRC_DX9_STDCALL* GetFrontBufferData)(ReadbackDevice9*,std::uint32_t,Surface9*); // +84
    OpaqueMethod StretchRect,ColorFill;
    Result (LRC_DX9_STDCALL* CreateOffscreenPlainSurface)(ReadbackDevice9*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,Surface9**,void**); // +90
};
struct ReadbackDevice9 {const ReadbackDevice9Methods* methods;};
struct ScreenPoint {std::int32_t x,y;};
enum class ReadbackFailure {CreateSurface,OutsideScreen,GetFrontBuffer,LockFrontBuffer};
struct ReadbackDiagnostics {void* context=nullptr;void (*report)(void*,ReadbackFailure,Result)=nullptr;};
struct ReadbackRuntime {
    ReadbackDevice9* device=nullptr; //009B7DC8
    SurfaceDescription9 description{}; //009B7540, backbuffer COM output remains persistent
    Surface9* backbufferCopy=nullptr; //009B7D80, system-memory staging surface
    std::uint8_t backbufferLocked=0; //009B7D84
    Surface9* frontbufferCopy=nullptr; //009B7D88, scratch surface
    std::uint8_t windowed=0; //009B7D94
    void* window=nullptr; //009B7DBC
    std::int32_t backbufferWidth=0,backbufferHeight=0; //0092F114/118
    std::int32_t screenWidth=0,screenHeight=0; //0092F128/12C
    void* screenContext=nullptr;
    std::int32_t (*clientToScreen)(void*,void* window,ScreenPoint*)=nullptr; //Win32 BOOL result is ignored
    ReadbackDiagnostics diagnostics;
};
struct ReadbackDriver;
struct ReadbackDriverMethods {
    OpaqueMethod beforeReadback[60];
    void* (LRC_DX9_THISCALL* CaptureBackbuffer)(ReadbackDriver*,std::int32_t*,std::int32_t*,std::int32_t*,std::uint32_t*); //+F0
    void (LRC_DX9_THISCALL* ReleaseBackbuffer)(ReadbackDriver*); //+F4
    void* (LRC_DX9_THISCALL* CaptureFrontbuffer)(ReadbackDriver*,std::int32_t*,std::int32_t*,std::int32_t*); //+F8
    void (LRC_DX9_THISCALL* ReleaseFrontbuffer)(ReadbackDriver*); //+FC
};
struct ReadbackDriver {const ReadbackDriverMethods* methods;};

// reservedOutput is always zeroed at entry; its semantic name is not proved.
// Backbuffer capture accepts only native D3DFMT_A8R8G8B8(21), preserving stock
// ownership of failure-returned COM objects. Returned memory remains locked.
void* CaptureBackbuffer(ReadbackRuntime&,std::int32_t& width,std::int32_t& height,
    std::int32_t& pitch,std::uint32_t& reservedOutput); //007E1188
void ReleaseBackbufferCapture(ReadbackRuntime&); //007E1344
void* CaptureFrontbuffer(ReadbackRuntime&,ReadbackDriver*,std::int32_t& width,
    std::int32_t& height,std::int32_t& pitch); //007E137C
void ReleaseFrontbufferCapture(ReadbackRuntime&); //007E1574

// Host composition of relocated globals, not original Driver3d object layout.
struct ReadbackDriverBindings:ReadbackDriver {ReadbackRuntime* runtime=nullptr;};
void ConnectReadbackDriver(ReadbackDriverBindings&,ReadbackRuntime&);

#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ReadbackDevice9Methods,GetBackBuffer)==0x48 && offsetof(ReadbackDevice9Methods,GetRenderTargetData)==0x80,"native readback COM slots");
static_assert(offsetof(ReadbackDevice9Methods,CreateOffscreenPlainSurface)==0x90 && offsetof(ReadbackDriverMethods,ReleaseFrontbuffer)==0xfc,"native readback slots");
#endif
} // namespace dagor_native::dx9
