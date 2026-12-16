#include "../../include/native_dx9_readback.h"
#include <cstring>

#if defined(_MSC_VER)
#define LRC_READBACK_FASTCALL __fastcall
#else
#define LRC_READBACK_FASTCALL __attribute__((fastcall))
#endif

namespace dagor_native::dx9 {
namespace {
void Report(ReadbackRuntime& r,ReadbackFailure failure,Result result=0) {
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,failure,result);
}
std::int32_t Add(std::int32_t a,std::int32_t b) {return std::int32_t(std::uint32_t(a)+std::uint32_t(b));}
std::int32_t Subtract(std::int32_t a,std::int32_t b) {return std::int32_t(std::uint32_t(a)-std::uint32_t(b));}
}
void* CaptureBackbuffer(ReadbackRuntime& r,std::int32_t& width,std::int32_t& height,
    std::int32_t& pitch,std::uint32_t& reservedOutput) {
    reservedOutput=0;Surface9* source=nullptr;
    if(auto* old=r.backbufferCopy) {
        if(r.backbufferLocked)old->methods->UnlockRect(old);
        r.backbufferLocked=0;
    }
    auto* device=r.device;
    if(device->methods->GetBackBuffer(device,0,0,0,&source)!=0 || !source)return nullptr;
    if(source->methods->GetDescription(source,&r.description)!=0 || r.description.format!=21) {
        source->methods->Release(source);return nullptr;
    }
    if(!r.backbufferCopy) {
        device=r.device;
        const auto result=device->methods->CreateOffscreenPlainSurface(device,r.description.width,
            r.description.height,r.description.format,2,&r.backbufferCopy,nullptr);
        if(result!=0 || !r.backbufferCopy) {
            Report(r,ReadbackFailure::CreateSurface,result);source->methods->Release(source);return nullptr;
        }
    }
    device=r.device;
    if(device->methods->GetRenderTargetData(device,source,r.backbufferCopy)!=0) {
        source->methods->Release(source);return nullptr;
    }
    if(source) {source->methods->Release(source);source=nullptr;}
    LockedRectangle9 locked;auto* surface=r.backbufferCopy;
    if(surface->methods->LockRect(surface,&locked,nullptr,0x10)!=0) {
        surface=r.backbufferCopy;surface->methods->Release(surface);r.backbufferCopy=nullptr;return nullptr;
    }
    r.backbufferLocked=1;pitch=locked.pitch;width=r.description.width;height=r.description.height;
    return locked.bits;
}
void ReleaseBackbufferCapture(ReadbackRuntime& r) {
    auto* surface=r.backbufferCopy;if(!surface)return;
    if(r.backbufferLocked) {surface->methods->UnlockRect(surface);surface=r.backbufferCopy;}
    r.backbufferLocked=0;surface->methods->Release(surface);r.backbufferCopy=nullptr;
}
void* CaptureFrontbuffer(ReadbackRuntime& r,ReadbackDriver* driver,std::int32_t& width,
    std::int32_t& height,std::int32_t& pitch) {
    driver->methods->ReleaseFrontbuffer(driver);
    ScreenPoint point{0,0};
    if(r.windowed)r.clientToScreen(r.screenContext,r.window,&point);
    auto x=point.x,y=point.y,w=r.backbufferWidth,h=r.backbufferHeight;
    if(r.windowed) {
        if(x<0){w=Add(w,x);x=0;}
        if(y<0){h=Add(h,y);y=0;}
        if(Add(x,w)>r.screenWidth)w=Subtract(r.screenWidth,x);
        if(Add(y,h)>r.screenHeight)h=Subtract(r.screenHeight,y);
        if(w<=0 || h<=0){Report(r,ReadbackFailure::OutsideScreen);return nullptr;}
    }
    width=w;height=h;r.frontbufferCopy=nullptr;auto* device=r.device;
    auto result=device->methods->CreateOffscreenPlainSurface(device,r.screenWidth,r.screenHeight,
        21,3,&r.frontbufferCopy,nullptr);
    if(result!=0 || !r.frontbufferCopy){Report(r,ReadbackFailure::CreateSurface,result);return nullptr;}
    device=r.device;result=device->methods->GetFrontBufferData(device,0,r.frontbufferCopy);
    if(result!=0) {
        Report(r,ReadbackFailure::GetFrontBuffer,result);
        auto* surface=r.frontbufferCopy;surface->methods->Release(surface);r.frontbufferCopy=nullptr;return nullptr;
    }
    LockedRectangle9 locked;auto* surface=r.frontbufferCopy;
    result=surface->methods->LockRect(surface,&locked,nullptr,0x10);
    if(result!=0) {
        Report(r,ReadbackFailure::LockFrontBuffer,result);
        surface=r.frontbufferCopy;surface->methods->Release(surface);r.frontbufferCopy=nullptr;return nullptr;
    }
    pitch=locked.pitch;
    const std::uint32_t offset=std::uint32_t(x)*4+std::uint32_t(y)*std::uint32_t(pitch);
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(locked.bits)+offset);
}
void ReleaseFrontbufferCapture(ReadbackRuntime& r) {
    auto* surface=r.frontbufferCopy;if(!surface)return;
    surface->methods->UnlockRect(surface);surface=r.frontbufferCopy;
    surface->methods->Release(surface);r.frontbufferCopy=nullptr;
}
namespace {
ReadbackRuntime& Runtime(ReadbackDriver* p) {return *static_cast<ReadbackDriverBindings*>(p)->runtime;}
void* LRC_READBACK_FASTCALL Back(ReadbackDriver* p,void*,std::int32_t* w,std::int32_t* h,std::int32_t* pitch,std::uint32_t* extra) {return CaptureBackbuffer(Runtime(p),*w,*h,*pitch,*extra);}
void LRC_READBACK_FASTCALL ReleaseBack(ReadbackDriver* p,void*) {ReleaseBackbufferCapture(Runtime(p));}
void* LRC_READBACK_FASTCALL Front(ReadbackDriver* p,void*,std::int32_t* w,std::int32_t* h,std::int32_t* pitch) {return CaptureFrontbuffer(Runtime(p),p,*w,*h,*pitch);}
void LRC_READBACK_FASTCALL ReleaseFront(ReadbackDriver* p,void*) {ReleaseFrontbufferCapture(Runtime(p));}
template<class Native,class Thunk>void Slot(Native& target,Thunk pointer) {static_assert(sizeof(Native)==sizeof(Thunk),"x86 native method pointer");std::memcpy(&target,&pointer,sizeof(Native));}
}
void ConnectReadbackDriver(ReadbackDriverBindings& binding,ReadbackRuntime& runtime) {
    static const auto table=[] {
        ReadbackDriverMethods m{};Slot(m.CaptureBackbuffer,Back);Slot(m.ReleaseBackbuffer,ReleaseBack);
        Slot(m.CaptureFrontbuffer,Front);Slot(m.ReleaseFrontbuffer,ReleaseFront);return m;
    }();
    binding.methods=&table;binding.runtime=&runtime;
}
} // namespace dagor_native::dx9
