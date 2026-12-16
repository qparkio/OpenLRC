#include "../../include/native_dx9_targets.h"
#include <cstring>

#if defined(_MSC_VER)
#define LRC_TARGET_FASTCALL __fastcall
#else
#define LRC_TARGET_FASTCALL __attribute__((fastcall))
#endif

namespace dagor_native::dx9 {
namespace {
bool Report(RenderTargetRuntime& r,RenderTargetFailure failure,Result result=0) {
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,failure,result);
    return false;
}
}
bool RestoreBackbuffer(RenderTargetRuntime& r) {
    if(!r.textures->renderTarget)return true;
    auto* device=r.device;
    const auto result=device->methods->SetRenderTarget(device,0,r.backbuffer);
    device=r.device;device->methods->SetDepthStencilSurface(device,r.depthStencil); // HRESULT ignored
    if(result!=0)return Report(r,RenderTargetFailure::SetSurface,result);
    r.textures->renderTarget=nullptr;r.width=r.backbufferWidth;r.height=r.backbufferHeight;
    r.format=r.backbufferFormat;return true; // level/face/depthEnabled remain unchanged
}
std::uint32_t SetPrimaryTextureRenderTarget(TargetDriver* driver,Texture2DRecord* texture,
    std::uint32_t level,std::uint32_t depthEnabled) {
    const auto result=driver->methods->SetTexture2D(driver,0,texture,level,depthEnabled!=0);
    return static_cast<std::uint8_t>(result); // original tests/returns AL, not result!=0
}
bool SetTextureRenderTarget(RenderTargetRuntime& r,std::uint32_t slot,Texture2DRecord* texture,
    std::uint32_t level,std::uint8_t depthEnabled) {
    if(!texture) {
        if(slot==0)return Report(r,RenderTargetFailure::NullTexture);
        auto* device=r.device;const auto result=device->methods->SetRenderTarget(device,slot,nullptr);
        return result==0 || Report(r,RenderTargetFailure::SetSurface,result);
    }
    SurfaceDescription9 description; // successful COM call must initialize the description
    auto* resource=texture->texture;
    auto result=resource->methods->GetLevelDescription(resource,level,&description);
    if(result!=0)return Report(r,RenderTargetFailure::GetDescription,result);
    Surface9* surface=nullptr;
    resource=texture->texture;result=resource->methods->GetSurfaceLevel(resource,level,&surface);
    // Preserve stock ownership on failure: a nonnull failure output is leaked.
    if(!surface || result!=0)return Report(r,RenderTargetFailure::GetTextureSurface,result);
    auto* device=r.device;result=device->methods->SetRenderTarget(device,slot,surface);
    if(slot==0) {
        device=r.device;device->methods->SetDepthStencilSurface(device,depthEnabled?r.depthStencil:nullptr);
    }
    surface->methods->Release(surface); // always after bind, even if binding failed
    if(result!=0)return Report(r,RenderTargetFailure::SetSurface,result);
    r.textures->renderTarget=texture;r.width=description.width;r.height=description.height;
    r.format=description.format;r.level=level;
    if(slot==0) {
        // This native check is after the COM bind and after snapshot mutation.
        // It tests the base-level 16-bit size, not the selected mip description.
        if(depthEnabled && !(texture->sampler.flags&0x1000) &&
           (std::int32_t(texture->width)>r.backbufferWidth || std::int32_t(texture->height)>r.backbufferHeight))
            return Report(r,RenderTargetFailure::DepthSize,result);
        r.depthEnabled=depthEnabled;
    }
    return true; // nonzero MRT slot also updates the shared snapshot, as native
}
bool SetCubeRenderTarget(RenderTargetRuntime& r,CubeTextureRecord* texture,std::uint32_t face,
    std::uint32_t level,std::uint32_t depthEnabled) {
    if(!texture)return Report(r,RenderTargetFailure::NullTexture);
    SurfaceDescription9 description;
    auto* resource=reinterpret_cast<TargetCube9*>(texture->texture);
    auto result=resource->methods->GetLevelDescription(resource,level,&description);
    if(result!=0)return Report(r,RenderTargetFailure::GetDescription,result);
    Surface9* surface=nullptr;
    resource=reinterpret_cast<TargetCube9*>(texture->texture);
    result=resource->methods->GetCubeSurface(resource,face,level,&surface);
    if(!surface || result!=0)return Report(r,RenderTargetFailure::GetCubeSurface,result);
    auto* device=r.device;result=device->methods->SetRenderTarget(device,0,surface);
    device=r.device;device->methods->SetDepthStencilSurface(device,depthEnabled?r.depthStencil:nullptr);
    surface->methods->Release(surface);
    if(result!=0)return Report(r,RenderTargetFailure::SetSurface,result);
    r.textures->renderTarget=reinterpret_cast<TextureResourceRecord*>(texture);
    r.width=description.width;r.height=description.height;r.format=description.format;
    r.level=level;r.face=face;r.depthEnabled=depthEnabled;return true;
}
bool GetRenderTargetSize(const RenderTargetRuntime& r,std::uint32_t& width,std::uint32_t& height) {
    width=r.width;height=r.height;return true;
}
void SaveRenderTarget(const RenderTargetRuntime& r,SavedRenderTarget& saved) {
    saved.texture=r.textures->renderTarget;saved.level=r.level;saved.face=r.face;saved.depthEnabled=r.depthEnabled;
}
std::uint32_t ApplySavedRenderTarget(TargetDriver* driver,const SavedRenderTarget& saved) {
    auto* resource=saved.texture;
    if(!resource)return driver->methods->RestoreBackbuffer(driver);
    if(resource->methods->ResourceType(resource)==0)
        return driver->methods->SetPrimaryTexture2D(driver,static_cast<Texture2DRecord*>(saved.texture),saved.level,saved.depthEnabled);
    resource=saved.texture;
    if(resource->methods->ResourceType(resource)!=1)return 0;
    return driver->methods->SetCube(driver,reinterpret_cast<CubeTextureRecord*>(saved.texture),saved.face,saved.level,saved.depthEnabled);
}
namespace {
RenderTargetRuntime& Runtime(TargetDriver* driver) {return *static_cast<RenderTargetDriverBindings*>(driver)->runtime;}
std::uint32_t LRC_TARGET_FASTCALL Apply(TargetDriver* d,void*,const SavedRenderTarget* saved) {return ApplySavedRenderTarget(d,*saved);}
std::uint32_t LRC_TARGET_FASTCALL Texture2D(TargetDriver* d,void*,std::uint32_t slot,Texture2DRecord* texture,std::uint32_t level,std::uint8_t depth) {return SetTextureRenderTarget(Runtime(d),slot,texture,level,depth);}
std::uint32_t LRC_TARGET_FASTCALL Cube(TargetDriver* d,void*,CubeTextureRecord* texture,std::uint32_t face,std::uint32_t level,std::uint32_t depth) {return SetCubeRenderTarget(Runtime(d),texture,face,level,depth);}
std::uint32_t LRC_TARGET_FASTCALL Primary(TargetDriver* d,void*,Texture2DRecord* texture,std::uint32_t level,std::uint32_t depth) {return SetPrimaryTextureRenderTarget(d,texture,level,depth);}
std::uint32_t LRC_TARGET_FASTCALL Restore(TargetDriver* d,void*) {return RestoreBackbuffer(Runtime(d));}
template<class Native,class Thunk> void Slot(Native& destination,Thunk thunk) {
    static_assert(sizeof(destination)==sizeof(thunk),"x86 native method pointer");std::memcpy(&destination,&thunk,sizeof(destination));
}
}
void ConnectRenderTargetDriver(RenderTargetDriverBindings& binding,RenderTargetRuntime& runtime) {
    static const auto methods=[] {
        TargetDriverMethods m{};Slot(m.Apply,Apply);Slot(m.SetTexture2D,Texture2D);Slot(m.SetCube,Cube);
        Slot(m.SetPrimaryTexture2D,Primary);Slot(m.RestoreBackbuffer,Restore);return m;
    }();
    binding.methods=&methods;binding.runtime=&runtime;
}
} // namespace dagor_native::dx9
