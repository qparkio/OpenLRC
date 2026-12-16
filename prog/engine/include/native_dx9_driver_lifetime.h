#pragma once
#include "native_dx9_initialization.h"
#include "native_dx9_transforms.h"

namespace dagor_native::dx9 {
struct DriverModuleStrings {
    char name[12]="DirectX 9"; //0092F100
    char buildDescription[32]="alpha v0.5 Mar 29 2006 14:02:54"; //0092F240
};
struct DriverDiagnosticState {
    char text[1024]{}; //009B7980; native formatting and append require room
    const char* sourceFile=nullptr; //009B7EC0
    std::int32_t sourceLine=0; //009B7EC4
};
enum class DriverCreationNotice:std::uint32_t {Created,AlreadyCreated,OutOfMemory};
struct DriverLifetimeRuntime {
    DriverInitializationRuntime* initialization=nullptr;
    TransformRuntime* transforms=nullptr;
    // Relocated native A106A0. Caller provides the complete recovered dispatch
    // table; the prefix type exposes only the slot needed by initialization.
    const InitializingDriverMethods* methods=nullptr;
    BufferAllocator objectAllocator; //009B6A2C, allocate slot+10, request16
    void* hostContext=nullptr;
    void (*deleteStorage)(void*,void*)=nullptr; //007A792C, required for flags&1
    std::int32_t (LRC_DX9_STDCALL* DestroyWindow)(void*)=nullptr;
    void (*report)(void*,DriverCreationNotice,std::uint32_t sourceLine)=nullptr;
};
InitializingDriver* ConstructDriver(DriverLifetimeRuntime&,InitializingDriver*); //007E0F44
InitializingDriver* CreateDriver(DriverLifetimeRuntime&); //007E0EB4
void DestroyDriver(DriverLifetimeRuntime&,InitializingDriver*); //007E0E7C
void DeleteDriver(DriverLifetimeRuntime&,InitializingDriver*,std::uint32_t flags); //007E0E5C
const char* GetDriverName(const DriverModuleStrings&); //007E0F84
const char* GetDriverBuildDescription(const DriverModuleStrings&); //007E0F8C
DriverCapabilities* GetDriverCapabilities(DeviceCreationRuntime&); //007E1178
Device9* GetDriverDevice(DeviceLifecycleRuntime&); //007E1180
const char* GetDriverAdapterName(const DeviceCreationRuntime&); //007E21D4
const char* GetDriverVersion(const DeviceCreationRuntime&); //007E21DC
void SetDriverDiagnosticSource(DriverDiagnosticState&,const char*,std::int32_t); //007E1694
// Appends " in %s,%d" on every call, as original sprintf. The caller must
// provide enough remaining space; native has no truncation here.
const char* GetDriverDiagnostic(DriverDiagnosticState&); //007E2194
} //namespace dagor_native::dx9
