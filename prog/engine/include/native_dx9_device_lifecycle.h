#pragma once
#include "native_dx9_vertex.h"
#include "native_dx9_pixel.h"
#include "native_dx9_targets.h"
#include "native_dx9_readback.h"

namespace dagor_native::dx9 {
struct DeviceStateDriver;
struct DeviceStateDriverMethods {
    OpaqueMethod beforeFog[101];
    std::uint32_t (LRC_DX9_THISCALL* SetFogPipeline)(DeviceStateDriver*,std::uint32_t); //+194
    OpaqueMethod beforeCull[12];
    std::uint32_t (LRC_DX9_THISCALL* SetCullMode)(DeviceStateDriver*,std::uint32_t); //+1C8
    OpaqueMethod beforeDepth[3];
    std::uint32_t (LRC_DX9_THISCALL* EnableDepth)(DeviceStateDriver*,std::uint32_t); //+1D8
    std::uint32_t (LRC_DX9_THISCALL* EnableDepthWrite)(DeviceStateDriver*,std::uint32_t);
    OpaqueMethod beforeLighting[10];
    std::uint32_t (LRC_DX9_THISCALL* EnableLighting)(DeviceStateDriver*,std::uint32_t); //+208
    std::uint32_t (LRC_DX9_THISCALL* EnableClipping)(DeviceStateDriver*,std::uint32_t);
    OpaqueMethod beforeNormalize[10];
    std::uint32_t (LRC_DX9_THISCALL* EnableNormalizeNormals)(DeviceStateDriver*,std::uint32_t); //+238
    OpaqueMethod beforeDelete[9];
    void (LRC_DX9_THISCALL* Delete)(DeviceStateDriver*,std::uint32_t); //+260
};
struct DeviceStateDriver {const DeviceStateDriverMethods* methods;};

// Composition of already recovered modules. The original has one process
// global device pointer; this host adapter publishes it to the typed views.
// Canonical device: blocks->state->render; surfaces: targets; API: support.
// All referenced runtimes must exist for the lifetime of this composition.
struct DeviceLifecycleRuntime {
    StateBlockRuntime* blocks=nullptr;
    VertexRuntime* vertex=nullptr;
    PixelRuntime* pixel=nullptr;
    BufferRuntime* buffers=nullptr;
    TextureObjectRuntime* textures=nullptr;
    RenderTargetRuntime* targets=nullptr;
    TextureSupportContext* support=nullptr;
    ReadbackRuntime* readback=nullptr;
    ReadbackDriver* activeDriver=nullptr; //009B7D90, reloaded after virtual call
};
void RestoreDeviceState(StateBlockRuntime&,DeviceStateDriver*); //007E0F94
void DestroyDriverIfPresent(DeviceStateDriver*); //007E1148
void DetachDriverWindow(ReadbackRuntime&,void* window); //007E1158
void ReleaseDeviceResources(DeviceLifecycleRuntime&); //007E21E4

// Explicit relocated-global host glue, no original-address claims. When a
// callback replaces009B7DC8, use this setter rather than changing one view.
void PublishDevicePointer(DeviceLifecycleRuntime&,Device9*);
void PublishBackbufferPointer(DeviceLifecycleRuntime&,Surface9*);
void PublishActiveDriver(DeviceLifecycleRuntime&,ReadbackDriver*);

// Only the seven restoration state slots are installed; Delete remains a host
// responsibility until the native full driver destructor is recovered.
struct DeviceStateDriverBindings:DeviceStateDriver {RenderStateContext* state=nullptr;};
void ConnectDeviceStateDriver(DeviceStateDriverBindings&,RenderStateContext&);
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(DeviceStateDriverMethods,SetFogPipeline)==0x194 && offsetof(DeviceStateDriverMethods,EnableLighting)==0x208,"native state-restoration slots");
static_assert(offsetof(DeviceStateDriverMethods,EnableNormalizeNormals)==0x238 && offsetof(DeviceStateDriverMethods,Delete)==0x260,"native state/destructor slots");
#endif
} // namespace dagor_native::dx9
