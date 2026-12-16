#include "../../include/video_frame_services.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace dagor_native::dx9 {
namespace {
const DriverMethods& Methods(InitializingDriver* driver){return *reinterpret_cast<const DriverMethods*>(driver->methods);}
void Check(void* context){CheckVideoDevice(static_cast<VideoFrameServices*>(context)->device);}
void Pump(void* context){PumpVideoMessages(static_cast<VideoFrameServices*>(context)->messages);}
float Power(void* context,float base,float exponent){auto& services=*static_cast<VideoFrameServices*>(context);return services.power(services.powerContext,base,exponent);}
}
void PublishVideoFrameDriver(VideoDeviceRecovery& r,InitializingDriver* driver){r.driver=driver;r.shaders.driver=reinterpret_cast<shaders::Driver3d*>(driver);}
void CheckVideoDevice(VideoDeviceRecovery& r){
    //Native IsDeviceLost always writes the output when returning nonzero.
    std::int32_t mayReset;
    auto* driver=r.driver;
    if(Methods(driver).IsDeviceLost(driver,&mayReset) && mayReset){
        if(auto* client=r.client)client->methods->BeforeReset(client);
        driver=r.driver;Methods(driver).ResetDevice(driver); //result ignored
        r.shaders.driver=reinterpret_cast<shaders::Driver3d*>(r.driver);
        shaders::InvalidateRecordedShaderStateBlocks(r.shaders);
        if(auto* client=r.client)client->methods->AfterReset(client);
    }
}
void PumpVideoMessages(VideoMessagePump& r){
    if(!r.enabled)return;
    while(r.platform.Peek(r.message)){
        if(!r.platform.Get(r.message))r.diagnostics.Exit(static_cast<std::int32_t>(r.message.wparam));
        //Keep these calls even if a host Exit callback returns.
        r.platform.Translate(r.message);r.platform.Dispatch(r.message);
    }
    if(r.sleepWhenInactive && !r.active)lrc::resources::SleepForResourceLoading(r.loading,100);
}
void ConnectVideoFrameServices(VideoModuleRuntime& module,VideoFrameServices& services){
    if(module.dependencies.context==&services && module.dependencies.checkDevice==Check)return;
    services.powerContext=module.dependencies.context;services.power=module.dependencies.power;
    module.dependencies={&services,Check,Pump,Power};
}
static_assert(sizeof(MSG)==sizeof(VideoWindowMessage) && offsetof(MSG,pt)==offsetof(VideoWindowMessage,cursorX));
std::int32_t Win32VideoMessagePlatform::Peek(VideoWindowMessage& message){return ::PeekMessageA(reinterpret_cast<MSG*>(&message),nullptr,0,0,PM_NOREMOVE);}
std::int32_t Win32VideoMessagePlatform::Get(VideoWindowMessage& message){return ::GetMessageA(reinterpret_cast<MSG*>(&message),nullptr,0,0);}
void Win32VideoMessagePlatform::Translate(VideoWindowMessage& message){::TranslateMessage(reinterpret_cast<MSG*>(&message));}
void Win32VideoMessagePlatform::Dispatch(VideoWindowMessage& message){::DispatchMessageA(reinterpret_cast<MSG*>(&message));}
} //namespace dagor_native::dx9
