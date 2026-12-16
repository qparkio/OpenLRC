#include "../../include/native_dx9_device_lifecycle.h"
#include <cstring>

#if defined(_MSC_VER)
#define LRC_DEVICE_FASTCALL __fastcall
#else
#define LRC_DEVICE_FASTCALL __attribute__((fastcall))
#endif
namespace dagor_native::dx9 {
namespace {
struct ReleasableCom;
struct ReleasableMethods {OpaqueMethod beforeRelease[2];std::uint32_t (LRC_DX9_STDCALL* Release)(ReleasableCom*);};
struct ReleasableCom {const ReleasableMethods* methods;};
template<class T>void ReleaseCom(T* pointer){auto* object=reinterpret_cast<ReleasableCom*>(pointer);object->methods->Release(object);}
}

//007E0F94. All120 direct COM writes are issued, regardless of HRESULT. Each
// call reloads the current device, and cached values are read at their use.
void RestoreDeviceState(StateBlockRuntime& runtime,DeviceStateDriver* driver) {
    auto& render=*runtime.state->render;
    for(unsigned stage=0;stage<16;++stage) {
        auto* device=render.device;device->methods->SetSamplerState(device,stage,8,runtime.caches->mipLodBiasBits[stage]);
        device=render.device;device->methods->SetSamplerState(device,stage,10,runtime.caches->maxAnisotropy[stage]);
        device=render.device;device->methods->SetSamplerState(device,stage,9,runtime.caches->maxMipLevel[stage]);
        device=render.device;device->methods->SetSamplerState(device,stage,4,runtime.caches->borderColor[stage]);
    }
    for(unsigned stage=0;stage<8;++stage) {
        auto* device=render.device;device->methods->SetTextureStageState(device,stage,1,1);
        device=render.device;device->methods->SetTextureStageState(device,stage,11,stage);
        device=render.device;device->methods->SetTextureStageState(device,stage,24,0);
        device=render.device;device->methods->SetTextureStageState(device,stage,7,0x3ccccccdu);
        device=render.device;device->methods->SetTextureStageState(device,stage,8,0);
        device=render.device;device->methods->SetTextureStageState(device,stage,9,0);
        device=render.device;device->methods->SetTextureStageState(device,stage,10,0x3ccccccdu);
    }
    driver->methods->EnableLighting(driver,runtime.state->lighting);
    driver->methods->EnableClipping(driver,runtime.state->clipping);
    driver->methods->EnableNormalizeNormals(driver,runtime.state->normalizeNormals);
    driver->methods->SetCullMode(driver,runtime.state->cullMode);
    driver->methods->EnableDepth(driver,1);
    driver->methods->EnableDepthWrite(driver,1);
    driver->methods->SetFogPipeline(driver,runtime.state->fogPipeline);
}

//007E1148, Driver3d+00. Destruction is still a virtual+260 call.
void DestroyDriverIfPresent(DeviceStateDriver* driver){if(driver)driver->methods->Delete(driver,1);}
//007E1158, Driver3d+18. Only a matching non-null HWND is detached.
void DetachDriverWindow(ReadbackRuntime& runtime,void* window){if(window && window==runtime.window)runtime.window=nullptr;}

void PublishDevicePointer(DeviceLifecycleRuntime& runtime,Device9* device) {
    runtime.blocks->state->render->device=device;
    runtime.vertex->device=reinterpret_cast<VertexDevice9*>(device);
    runtime.pixel->device=reinterpret_cast<PixelDevice9*>(device);
    runtime.buffers->device=device;
    runtime.targets->device=reinterpret_cast<TargetDevice9*>(device);
    runtime.readback->device=reinterpret_cast<ReadbackDevice9*>(device);
}
void PublishBackbufferPointer(DeviceLifecycleRuntime& runtime,Surface9* surface) {
    runtime.targets->backbuffer=surface;
    runtime.textures->shared->backbuffer=surface;
}
void PublishActiveDriver(DeviceLifecycleRuntime& runtime,ReadbackDriver* driver) {
    runtime.activeDriver=driver;
    runtime.textures->driverPresent=driver!=nullptr;
}

//007E21E4. Direct dependencies are the already recovered original bodies,
// preserving their order and their own resource/allocator callbacks.
void ReleaseDeviceResources(DeviceLifecycleRuntime& runtime) {
    if(auto* driver=runtime.activeDriver)driver->methods->ReleaseFrontbuffer(driver);
    if(runtime.activeDriver)ReleaseDebugTextures(*runtime.blocks);
    ClearVertexRegistries(*runtime.vertex);
    ClearPixelRegistries(*runtime.pixel);
    ReleaseAllBuffers(*runtime.buffers);
    ClearTextureRegistries(*runtime.textures);
    ClearStateBlockRegistries(*runtime.blocks);
    if(auto* surface=runtime.targets->depthStencil) {
        surface->methods->Release(surface);
        runtime.targets->depthStencil=nullptr;
        runtime.blocks->state->render->depthStencilAvailable=false;
    }
    if(auto* surface=runtime.targets->backbuffer) {
        surface->methods->Release(surface);
        PublishBackbufferPointer(runtime,nullptr);
    }
    if(auto* device=runtime.blocks->state->render->device) {
        ReleaseCom(device);
        PublishDevicePointer(runtime,nullptr);
    }
    if(auto* api=runtime.support->api) {
        ReleaseCom(api);
        runtime.support->api=nullptr;
    }
}

namespace {
RenderStateContext& State(DeviceStateDriver* driver){return *static_cast<DeviceStateDriverBindings*>(driver)->state;}
std::uint32_t LRC_DEVICE_FASTCALL Lighting(DeviceStateDriver* d,void*,std::uint32_t value){return EnableLighting(State(d),value);}
std::uint32_t LRC_DEVICE_FASTCALL Clipping(DeviceStateDriver* d,void*,std::uint32_t value){return EnableClipping(State(d),value);}
std::uint32_t LRC_DEVICE_FASTCALL Normalize(DeviceStateDriver* d,void*,std::uint32_t value){return EnableNormalizeNormals(State(d),value);}
std::uint32_t LRC_DEVICE_FASTCALL Cull(DeviceStateDriver* d,void*,std::uint32_t value){return SetCullMode(State(d),value);}
std::uint32_t LRC_DEVICE_FASTCALL Depth(DeviceStateDriver* d,void*,std::uint32_t value){return EnableDepth(State(d),value);}
std::uint32_t LRC_DEVICE_FASTCALL DepthWrite(DeviceStateDriver* d,void*,std::uint32_t value){return EnableDepthWrite(State(d),value);}
std::uint32_t LRC_DEVICE_FASTCALL Fog(DeviceStateDriver* d,void*,std::uint32_t value){return SetFogPipeline(State(d),value);}
template<class Native,class Host>void Slot(Native& destination,Host thunk){static_assert(sizeof(destination)==sizeof(thunk));std::memcpy(&destination,&thunk,sizeof(destination));}
const DeviceStateDriverMethods& Methods(){
    static const auto table=[] {
        DeviceStateDriverMethods methods{};Slot(methods.EnableLighting,Lighting);Slot(methods.EnableClipping,Clipping);Slot(methods.EnableNormalizeNormals,Normalize);
        Slot(methods.SetCullMode,Cull);Slot(methods.EnableDepth,Depth);Slot(methods.EnableDepthWrite,DepthWrite);Slot(methods.SetFogPipeline,Fog);return methods;
    }();return table;
}
}
void ConnectDeviceStateDriver(DeviceStateDriverBindings& binding,RenderStateContext& state){binding.methods=&Methods();binding.state=&state;}
} // namespace dagor_native::dx9
