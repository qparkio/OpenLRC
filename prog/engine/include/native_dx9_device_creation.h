#pragma once
#include "native_dx9_adapter.h"
#include "native_dx9_device_lifecycle.h"
#include "native_dx9_texture_formats.h"

namespace dagor_native::dx9 {
struct PresentationParameters9 {
    std::uint32_t width,height,format,backbufferCount,multisampleType,multisampleQuality,swapEffect;
    void* deviceWindow;
    std::int32_t windowed,enableAutoDepthStencil;
    std::uint32_t autoDepthStencilFormat,flags,refreshRate,presentationInterval;
};
struct DeviceCreationApi;
struct DeviceCreationApiMethods {
    OpaqueMethod beforeAdapterCount[4];
    std::uint32_t (LRC_DX9_STDCALL* GetAdapterCount)(DeviceCreationApi*); //+10
    Result (LRC_DX9_STDCALL* GetAdapterIdentifier)(DeviceCreationApi*,std::uint32_t,std::uint32_t,AdapterIdentifier9*);
    std::uint32_t (LRC_DX9_STDCALL* GetAdapterModeCount)(DeviceCreationApi*,std::uint32_t,std::uint32_t); //+18
    Result (LRC_DX9_STDCALL* EnumAdapterModes)(DeviceCreationApi*,std::uint32_t,std::uint32_t,std::uint32_t,DisplayMode9*);
    Result (LRC_DX9_STDCALL* GetAdapterDisplayMode)(DeviceCreationApi*,std::uint32_t,DisplayMode9*);
    OpaqueMethod CheckDeviceType,CheckDeviceFormat; //same typed slots as Direct3D9
    Result (LRC_DX9_STDCALL* CheckDeviceMultiSampleType)(DeviceCreationApi*,std::uint32_t,std::uint32_t,std::uint32_t,std::int32_t,std::uint32_t,std::uint32_t*);
    OpaqueMethod CheckDepthStencilMatch,CheckDeviceFormatConversion;
    Result (LRC_DX9_STDCALL* GetDeviceCaps)(DeviceCreationApi*,std::uint32_t,std::uint32_t,AdapterCaps9*);
    OpaqueMethod GetAdapterMonitor;
    Result (LRC_DX9_STDCALL* CreateDevice)(DeviceCreationApi*,std::uint32_t,std::uint32_t,void*,std::uint32_t,PresentationParameters9*,Device9**); //+40
};
struct DeviceCreationApi {const DeviceCreationApiMethods* methods;};
struct CreatingDevice9;
struct CreatingDevice9Methods {
    OpaqueMethod beforeGetCapabilities[7];
    Result (LRC_DX9_STDCALL* GetDeviceCaps)(CreatingDevice9*,AdapterCaps9*); //+1C
    OpaqueMethod beforeCreateDepth[21];
    Result (LRC_DX9_STDCALL* CreateDepthStencilSurface)(CreatingDevice9*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::int32_t,Surface9**,void*); //+74
    OpaqueMethod beforeGetRenderTarget[8];
    Result (LRC_DX9_STDCALL* GetRenderTarget)(CreatingDevice9*,std::uint32_t,Surface9**); //+98
    Result (LRC_DX9_STDCALL* SetDepthStencilSurface)(CreatingDevice9*,Surface9*); //+9C
};
struct CreatingDevice9 {const CreatingDevice9Methods* methods;};
struct DeviceCreationPolicy;
struct DeviceCreationPolicyMethods {
    OpaqueMethod AcceptAdapter,CompareAdapters; //same first two slots as AdapterSelectionPolicy
    void (LRC_ADAPTER_THISCALL* BeginDepthSelection)(DeviceCreationPolicy*); //+08, return ignored
    std::uint32_t (LRC_ADAPTER_THISCALL* AcceptDepthFormat)(DeviceCreationPolicy*,std::uint32_t depthBits,std::uint32_t stencilBits); //+0C
};
struct DeviceCreationPolicy {const DeviceCreationPolicyMethods* methods;};
struct DepthFormatCandidate {std::uint32_t format,depthBits,stencilBits,storageBits;};
struct DeviceCreationData {
    DepthFormatCandidate depths[7]{{71,32,0,32},{73,15,1,16},{75,24,8,32},{80,16,0,16},{77,24,0,32},{79,24,4,32},{70,16,0,16}}; //00925E60
    const char* vertexProcessingNames[3]{"SW T&L","Mixed T&L","HW T&L"}; //00925F30
};
enum class DeviceCreationFailure:std::uint32_t {NoDisplayMode,DisplayMode,CreateDevice,Backbuffer,NoDepthFormat,CreateDepthSurface,SetDepthSurface,DeviceCapabilities};
struct DeviceCreationDiagnostics {void* context=nullptr;void (*report)(void*,DeviceCreationFailure,Result,std::uint32_t sourceLine)=nullptr;};

// Explicit composition of relocated process globals. It is not a recreated
// native Driver3d object. resources/support owns API+adapter+device type;
// targets owns backbuffer dimensions/format; readback owns HWND/windowed and
// screen size; textures owns the maximum allocated depth dimensions.
struct DeviceCreationRuntime {
    DeviceLifecycleRuntime* resources=nullptr;
    TextureFormatRuntime* formats=nullptr; //must reference resources->support
    DeviceCreationData* data=nullptr;
    DriverCapabilities capabilities{}; //009B7560, published to typed views
    DeviceCreationPolicy* policy=nullptr; //009B7EE0, reloaded during callbacks
    PresentationParameters9 presentation{}; //009B7EF4
    std::int32_t colorBits=0; //0092F11C, color precision (not storage width)
    std::uint32_t requestedMultisample=0,backbufferStorageBits=0,stencilBits=0; //0092F130,009B7EB8,009B7DB4
    std::uint8_t lockableBackbuffer=0,immediatePresentation=0,enableWBuffer=0; //009B7DB0,009B7D9C,0092F110
    std::uint8_t softwareVertexFallback=0; //009B7F94, paired with VertexRuntime::pointSizeFallback
    void* deviceWindow=nullptr; //009B7DC0; focus HWND is readback->window
    char adapterName[128]{},driverVersion[64]{}; //0092F140/1C0; old _snprintf truncation
    DeviceCreationDiagnostics diagnostics;
};
bool CreateDevice(DeviceCreationRuntime&,DeviceCreationPolicy*); //007E2600
void SetSoftwareVertexFallbacks(DeviceCreationRuntime&,std::uint8_t); //007E79DC

// Publication helpers bind multiple typed views of the same original global.
// A host replacing those globals during a callback must use these helpers.
void PublishDeviceCreationSize(DeviceCreationRuntime&,std::int32_t width,std::int32_t height);
void PublishDeviceCreationCapabilities(DeviceCreationRuntime&);
void PublishVertexProcessingMode(DeviceCreationRuntime&,std::uint8_t);

#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(PresentationParameters9)==56 && offsetof(PresentationParameters9,flags)==0x2c);
static_assert(offsetof(DeviceCreationApiMethods,CreateDevice)==0x40 && offsetof(DeviceCreationApiMethods,CheckDeviceMultiSampleType)==0x2c);
static_assert(offsetof(CreatingDevice9Methods,CreateDepthStencilSurface)==0x74 && offsetof(CreatingDevice9Methods,GetRenderTarget)==0x98);
static_assert(offsetof(DeviceCreationPolicyMethods,AcceptDepthFormat)==0x0c);
#endif
} //namespace dagor_native::dx9
