#pragma once
#include "native_dx9_device_creation.h"

namespace dagor_native::dx9 {
struct ResettingDevice9;
struct ResettingDevice9Methods {
    OpaqueMethod beforeTest[3];
    Result (LRC_DX9_STDCALL* TestCooperativeLevel)(ResettingDevice9*); //+0C
    OpaqueMethod beforeReset[12];
    Result (LRC_DX9_STDCALL* Reset)(ResettingDevice9*,PresentationParameters9*); //+40
};
struct ResettingDevice9 {const ResettingDevice9Methods* methods;};
enum class DeviceResetFailure:std::uint32_t {Reset,CreateDepthSurface,SetDepthSurface,Backbuffer};
struct DeviceResetRuntime {
    DeviceCreationRuntime* creation=nullptr;
    void (*resetFloatingPoint)()=nullptr; //native CRT007BE6D6, cdecl
    void* diagnosticContext=nullptr;
    void (*report)(void*,DeviceResetFailure,Result,std::uint32_t sourceLine)=nullptr;
    void* waitContext=nullptr;
    // Host pumps close/focus messages and yields while a device remains lost.
    // False cancels recovery. The native resources still belong to their owners.
    bool (*waitForReset)(void*)=nullptr;
};
// Window compatibility repair for the native007E72E8 busy wait. Both S_OK and
// DEVICENOTRESET permit Reset; DEVICELOST waits without blocking the message pump.
Result WaitForDeviceReset(DeviceResetRuntime&,ResettingDevice9&);
bool ResetDevice(DeviceResetRuntime&);
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ResettingDevice9Methods,Reset)==0x40);
#endif
} //namespace dagor_native::dx9
