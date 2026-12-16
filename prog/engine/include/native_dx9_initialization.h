#pragma once
#include "native_dx9_device_creation.h"
#include "native_dx9_window.h"

namespace dagor_native::dx9 {
struct DriverWindowClass {
    std::uint32_t style;WindowProcedure procedure;
    std::int32_t classExtra,windowExtra;
    void* instance;void* icon;void* cursor;void* backgroundBrush;
    const char* menuName;const char* className;
};
struct InitializingDriver;
struct InitializingDriverMethods {
    OpaqueMethod beforeGetCapabilities[8];
    DriverCapabilities* (LRC_ADAPTER_THISCALL* GetCapabilities)(InitializingDriver*); //+20,007E1178
};
struct InitializingDriver {
    const InitializingDriverMethods* methods;
    std::uint32_t field4,field8;
    std::uint8_t textureDebugEnabled,reserved[3]; //+0C is changed by command7/8
};
// Native Win32/CRT/import boundaries. Call shapes are the actual stdcall
// imports; the loader and diagnostics are not substitutes for init logic.
struct DriverInitializationPlatform {
    void* (LRC_DX9_STDCALL* LoadCursor)(void*,const char*);
    void* (LRC_DX9_STDCALL* GetStockObject)(std::int32_t);
    void* (LRC_DX9_STDCALL* LoadLibrary)(const char*);
    void* (LRC_DX9_STDCALL* GetProcAddress)(void*,const char*);
    std::uint16_t (LRC_DX9_STDCALL* RegisterClass)(const DriverWindowClass*);
    std::uint32_t (LRC_DX9_STDCALL* GetLastError)();
    std::int32_t (LRC_DX9_STDCALL* SystemParametersInfo)(std::uint32_t,std::uint32_t,void*,std::uint32_t);
    std::int32_t (LRC_DX9_STDCALL* GetSystemMetrics)(std::int32_t);
    std::int32_t (LRC_DX9_STDCALL* SetWindowLong)(void*,std::int32_t,std::int32_t);
    std::int32_t (LRC_DX9_STDCALL* GetClientRect)(void*,WindowRectangle*);
    void* (LRC_DX9_STDCALL* CreateWindowEx)(std::uint32_t,const char*,const char*,std::uint32_t,
        std::int32_t,std::int32_t,std::int32_t,std::int32_t,void*,void*,void*,void*);
    std::int32_t (LRC_DX9_STDCALL* ShowWindow)(void*,std::int32_t);
    std::int32_t (LRC_DX9_STDCALL* UpdateWindow)(void*);
    std::int32_t (LRC_DX9_STDCALL* AdjustWindowRectEx)(WindowRectangle*,std::uint32_t,std::int32_t,std::uint32_t);
    Direct3D9* (LRC_DX9_STDCALL* Direct3DCreate9)(std::uint32_t);
    void (*ResetFloatingPoint)(); //007BE6D6: CRT _fpreset, cdecl
};
struct DriverInitializationArguments {
    void* instance;DriverWindowCallback callback;std::uint8_t* windowed;
    const char* className;std::int32_t showCommand;void** window;
    void* deviceWindow;void* icon;const char* title;
    DeviceCreationPolicy* policy;const WindowRectangle* rectangle;
};
enum class DriverInitializationFailure:std::uint32_t {WindowClass,CreateWindow,Direct3D};
struct DriverInitializationRuntime {
    DeviceCreationRuntime* creation=nullptr;
    DriverWindowRuntime* window=nullptr; //readback must be the creation's same view
    DriverInitializationPlatform platform{};
    lrc::foundation::IniFileReader* files=nullptr;
    BufferAllocator temporaryAllocator; //009B6A34, native String resolution copy
    AdapterSelectionRuntime adapter; //selection-phase view; host+sleep required
    std::uint8_t ownsWindow=0; //009B7DB8
    std::uint8_t forceExactFvf=0,disableVertexCache=0; //009B7DAC/DA4
    void* diagnosticContext=nullptr;
    void (*report)(void*,DriverInitializationFailure,std::uint32_t error,std::uint32_t line)=nullptr;
};
bool InitializeDriver(DriverInitializationRuntime&,InitializingDriver*,const DriverInitializationArguments&); //007E1714
void* LoadImageWindowIcon(const DriverInitializationPlatform&); //008A2948 semantic body; native uses caller-frame stores

#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(DriverWindowClass)==40 && offsetof(DriverWindowClass,className)==36);
static_assert(sizeof(InitializingDriver)==16 && offsetof(InitializingDriver,textureDebugEnabled)==12);
#endif
} //namespace dagor_native::dx9
