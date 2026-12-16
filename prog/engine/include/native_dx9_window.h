#pragma once
#include "native_dx9_readback.h"

namespace dagor_native::dx9 {
#if defined(_MSC_VER)
#define LRC_WINDOW_FASTCALL __fastcall
#else
#define LRC_WINDOW_FASTCALL __attribute__((fastcall))
#endif
using WindowResult=std::int32_t;
using DriverWindowCallback=WindowResult (LRC_WINDOW_FASTCALL*)(void* window,std::uint32_t message,std::uint32_t wparam,std::int32_t lparam);
using WindowProcedure=WindowResult (LRC_DX9_STDCALL*)(void* window,std::uint32_t message,std::uint32_t wparam,std::int32_t lparam);
struct WindowRectangle {std::int32_t left,top,right,bottom;};
struct WindowPaintState {
    void* dc;std::int32_t erase;WindowRectangle rectangle;
    std::int32_t restore,incrementalUpdate;std::uint8_t reserved[32];
};
struct DriverWindowApi {
    void* (LRC_DX9_STDCALL* SetCursor)(void*);
    void* (LRC_DX9_STDCALL* BeginPaint)(void*,WindowPaintState*);
    std::int32_t (LRC_DX9_STDCALL* EndPaint)(void*,const WindowPaintState*);
    WindowProcedure DefaultWindowProcedure;
};
struct DriverWindowRuntime {
    ReadbackRuntime* readback=nullptr; //windowed byte009B7D94
    DriverWindowApi platform{};
    DriverWindowCallback callback=nullptr; //009B7EC8; fastcall, unlike Win32 WNDPROC
    std::uint8_t initializing=0; //0092F10C
    std::uint8_t flag92D184=0,pending9A1230=0; //role outside this procedure remains unproved
};
WindowResult ProcessDriverWindowMessage(DriverWindowRuntime&,void*,std::uint32_t,std::uint32_t,std::int32_t); //007E159C

// Explicit host binding for the process-wide original callback state. It is
// not an additional native-address claim. Keep runtime alive while registered.
WindowProcedure ConnectDriverWindowProcedure(DriverWindowRuntime&);
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(WindowPaintState)==64 && offsetof(WindowPaintState,reserved)==32);
#endif
} //namespace dagor_native::dx9
