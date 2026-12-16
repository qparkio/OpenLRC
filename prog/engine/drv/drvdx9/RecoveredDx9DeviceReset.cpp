#include "../../include/native_dx9_device_reset.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace dagor_native::dx9 {
namespace {
template<class T>T* Device(DeviceLifecycleRuntime& r){return reinterpret_cast<T*>(r.blocks->state->render->device);}
bool Failure(DeviceResetRuntime& r,DeviceResetFailure kind,Result result,std::uint32_t line){if(r.report)r.report(r.diagnosticContext,kind,result,line);return false;}
}
Result WaitForDeviceReset(DeviceResetRuntime& r,ResettingDevice9& device){
    for(;;){
        const auto result=device.methods->TestCooperativeLevel(&device);
        const auto code=static_cast<std::uint32_t>(result);
        if(code==0 || code==0x88760869u)return 0; // S_OK / D3DERR_DEVICENOTRESET
        if(code!=0x88760868u)return result; // terminal error, not a lost-device wait
        if(r.waitForReset){
            if(!r.waitForReset(r.waitContext))return static_cast<Result>(0x80004004u); // E_ABORT
        }else ::Sleep(10);
    }
}
bool ResetDevice(DeviceResetRuntime& r){
    auto& creation=*r.creation;auto& resources=*creation.resources;auto& target=*resources.targets;
    if(target.backbuffer){
        auto* device=Device<TargetDevice9>(resources);device->methods->SetRenderTarget(device,0,target.backbuffer);
        target.backbuffer->methods->Release(target.backbuffer);PublishBackbufferPointer(resources,nullptr);
    }
    if(target.depthStencil){
        auto* device=Device<TargetDevice9>(resources);device->methods->SetDepthStencilSurface(device,nullptr);
        target.depthStencil->methods->Release(target.depthStencil);target.depthStencil=nullptr;
        resources.blocks->state->render->depthStencilAvailable=false;
    }
    //Native453994 is an actual RET-only body, not an unresolved callback.
    ReleaseBuffersForReset(*resources.buffers);ReleaseTexturesForReset(*resources.textures);
    ReleaseStateBlocksForReset(*resources.blocks);ResetRenderStateCache(*resources.blocks->state,*resources.blocks->caches);
    const auto ready=WaitForDeviceReset(r,*Device<ResettingDevice9>(resources));
    if(ready!=0)return Failure(r,DeviceResetFailure::Reset,ready,0x147);
    auto* device=Device<ResettingDevice9>(resources);const auto result=device->methods->Reset(device,&creation.presentation);
    r.resetFloatingPoint();if(result!=0)return Failure(r,DeviceResetFailure::Reset,result,0x147);
    const auto depthFormat=creation.formats->depthFormat;
    if(depthFormat){
        auto* creating=Device<CreatingDevice9>(resources);
        const auto depthResult=creating->methods->CreateDepthStencilSurface(creating,static_cast<std::uint32_t>(target.backbufferWidth),static_cast<std::uint32_t>(target.backbufferHeight),depthFormat,creation.presentation.multisampleType,0,depthFormat!=70 && depthFormat!=82,&target.depthStencil,nullptr);
        resources.blocks->state->render->depthStencilAvailable=target.depthStencil!=nullptr;
        if(depthResult!=0)return Failure(r,DeviceResetFailure::CreateDepthSurface,depthResult,0x137);
        creating=Device<CreatingDevice9>(resources);const auto setResult=creating->methods->SetDepthStencilSurface(creating,target.depthStencil);
        if(setResult!=0)return Failure(r,DeviceResetFailure::SetDepthSurface,setResult,0x139);
    }
    PublishBackbufferPointer(resources,nullptr);auto* creating=Device<CreatingDevice9>(resources);
    const auto backResult=creating->methods->GetRenderTarget(creating,0,&target.backbuffer);
    PublishBackbufferPointer(resources,target.backbuffer);
    if(backResult!=0 || !target.backbuffer)return Failure(r,DeviceResetFailure::Backbuffer,backResult,0x13d);
    resources.textures->renderTarget=nullptr;target.width=static_cast<std::uint32_t>(target.backbufferWidth);target.height=static_cast<std::uint32_t>(target.backbufferHeight);target.format=target.backbufferFormat;
    //Native525288 is exactly MOV EAX,1 / RET. Its success is unconditional.
    if(!RestoreAllBuffers(*resources.buffers) || !RestoreTexturesAfterReset(*resources.textures))return false;
    RestoreDeviceState(*resources.blocks,reinterpret_cast<DeviceStateDriver*>(resources.activeDriver));
    r.resetFloatingPoint();return true;
}
} //namespace dagor_native::dx9
