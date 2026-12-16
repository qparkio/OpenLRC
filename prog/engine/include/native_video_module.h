#pragma once
#include "native_dx9_driver_dispatch.h"
#include "../core/RecoveredWindowModules.h"
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_diagnostics.h"

namespace dagor_native::dx9 {
// The higher engine's current Driver3d (009B560C) is distinct from the DX9
// implementation's activeDriver (009B7D90). Callbacks may replace either.
struct VideoDriverRuntime {
    InitializingDriver*& current;
    DriverLifetimeRuntime& lifetime;
    DriverModuleStrings& strings;
    DriverDiagnosticState& diagnostics;
};
void ShutdownVideoDriver(VideoDriverRuntime&); //00703004
bool LoadVideoDriver(VideoDriverRuntime&,const char* ignoredFilename); //00703024
const char* VideoDriverError(VideoDriverRuntime&); //0070304C

// Original local object at006CBF0F, vtable009FE998. The depth preferences are
// initialized by BeginDepthSelection, not by construction of this record.
struct VideoDevicePolicy:DeviceCreationPolicy {
    std::int32_t selectedDepthBits;
    std::int32_t selectedStencilBits;
};
const DeviceCreationPolicyMethods& VideoDevicePolicyDispatch();
std::uint32_t AcceptVideoAdapter(const DriverCapabilities&); //006D091C
std::int32_t CompareVideoAdapters(const DriverCapabilities&,const DriverCapabilities&); //006D08E4
void BeginVideoDepthSelection(VideoDevicePolicy&); //006D08D8
std::uint32_t AcceptVideoDepthFormat(VideoDevicePolicy&,std::int32_t depth,std::int32_t stencil); //006D087C

struct VideoFramePainter;
struct VideoFramePainterMethods {
    OpaqueMethod beforeDraw[2];
    void (LRC_DX9_THISCALL* Draw)(VideoFramePainter*); //+08
    void (LRC_DX9_THISCALL* Prepare)(VideoFramePainter*,std::uint32_t zero); //+0C
};
struct VideoFramePainter {const VideoFramePainterMethods* methods;};

// Relocated process globals, deliberately references rather than a fabricated
// native class. Existing window/input/resource runtimes can share these words.
struct VideoModuleGlobals {
    float& gamma; //0092D2E4
    float& anisotropy; //0092D178
    std::uint8_t& windowed; //009A1234, mutated by Driver3d::Initialize
    std::uint8_t& requestedWindowed; //0092D188, retains the pre-initialize choice
    std::uint8_t& unlimitedFrameRate; //009A1204, !settings.graphics.limitfps
    std::uint8_t& capability02000000; //009A1218
    std::uint8_t& capabilityFlags2Bit3; //009B5610
    lrc::foundation::StringBuffer& textureQuality; //009A11E8, String
    std::int32_t& textureQualityLevel; //009A11F8, high=0/medium=1/low=2
};
struct VideoModuleDiagnostics {
    void* context=nullptr;
    void (*setContext)(void*,const char*,std::int32_t)=nullptr; //0079455C
    void (*fatal)(void*,const char* format,const char* first,const char* second)=nullptr; //0079429C
};
void ConnectVideoModuleDiagnostics(VideoModuleDiagnostics&,lrc::foundation::EngineDiagnostics&);
struct VideoModuleDependencies {
    void* context=nullptr;
    void (*checkDevice)(void*)=nullptr; //00690B28; optional painter path only
    void (*pumpMessages)(void*)=nullptr; //0068EB58; optional painter path only
    //007ABF20 float CRT dependency. This is not a claim that host libm is the
    // original CRT. All inputs and output-to-ramp conversions are observable.
    float (*power)(void*,float base,float exponent)=nullptr;
};
struct VideoModuleRuntime {
    VideoDriverRuntime& driver;
    VideoModuleGlobals globals;
    lrc::foundation::IniFileReader& files;
    lrc::input::GuiInputSources& windows;
    lrc::input::DirectInputRuntimeState& input;
    void*& deviceWindow; //009A11E4
    std::int32_t& argumentCount; //009B6F84
    const char* const*& arguments; //009B6F88
    VideoFramePainter*& painter; //009A120C
    DriverWindowCallback windowCallback; //006D0370, fastcall
    VideoModuleDependencies dependencies;
    VideoModuleDiagnostics diagnostics;
};
// Original unbounded driver-name copy is defined only when name+'.3dd'+NUL
// fits256 bytes. Malformed longer names stop at an explicit host boundary.
struct VideoDriverNameOverflow {};
void InitializeVideoModule(VideoModuleRuntime&,lrc::input::VideoModuleRecord&); //006CBD64
void ShutdownVideoModule(VideoModuleRuntime&); //006CC4E0

#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(VideoDevicePolicy)==12 && offsetof(VideoDevicePolicy,selectedStencilBits)==8);
static_assert(offsetof(VideoFramePainterMethods,Draw)==8 && offsetof(VideoFramePainterMethods,Prepare)==12);
#endif
} //namespace dagor_native::dx9
