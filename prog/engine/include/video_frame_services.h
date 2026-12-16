#pragma once
#include "native_video_module.h"
#include "native_shader_state.h"
#include "../recovery/resource_loading.h"

namespace dagor_native::dx9 {
struct DeviceResetClient;
struct DeviceResetClientMethods {
    void (LRC_DX9_THISCALL* BeforeReset)(DeviceResetClient*); //+00
    void (LRC_DX9_THISCALL* AfterReset)(DeviceResetClient*); //+04
};
struct DeviceResetClient {const DeviceResetClientMethods* methods;};
struct VideoDeviceRecovery {
    InitializingDriver*& driver; //009B560C
    shaders::ShaderStateRuntime& shaders;
    DeviceResetClient*& client; //009A12E0, reloaded after callbacks
};
// Publishes both typed views of009B560C. External callbacks replacing the
// shared driver while shader invalidation executes must use this helper.
void PublishVideoFrameDriver(VideoDeviceRecovery&,InitializingDriver*);
void CheckVideoDevice(VideoDeviceRecovery&); //00690B28

struct VideoWindowMessage {
    void* window;
    std::uint32_t message,wparam;
    std::int32_t lparam;
    std::uint32_t time;
    std::int32_t cursorX,cursorY;
};
static_assert(sizeof(VideoWindowMessage)==28);
class VideoMessagePlatform {
public:
    virtual ~VideoMessagePlatform()=default;
    // All three filters are0; Peek uses PM_NOREMOVE. A Get result of-1 is
    // nonzero in the original and still goes through Translate/Dispatch.
    virtual std::int32_t Peek(VideoWindowMessage&)=0;
    virtual std::int32_t Get(VideoWindowMessage&)=0;
    virtual void Translate(VideoWindowMessage&)=0;
    virtual void Dispatch(VideoWindowMessage&)=0;
};
class Win32VideoMessagePlatform final:public VideoMessagePlatform {
public:
    std::int32_t Peek(VideoWindowMessage&)override;
    std::int32_t Get(VideoWindowMessage&)override;
    void Translate(VideoWindowMessage&)override;
    void Dispatch(VideoWindowMessage&)override;
};
struct VideoMessagePump {
    std::uint8_t& enabled; //0092D1C0
    std::uint8_t& sleepWhenInactive; //009A1224
    const std::uint8_t& active; //0092D184, ApplicationWindowState::active
    VideoWindowMessage& message; //009A12B4, also retained between calls
    VideoMessagePlatform& platform;
    lrc::foundation::EngineDiagnostics& diagnostics;
    lrc::resources::ResourceLoadingRuntime& loading;
};
void PumpVideoMessages(VideoMessagePump&); //0068EB58

// Composition for the VideoModule's single callback context. The existing
// power provider keeps its own context; Check/Pump call the recovered bodies.
// This object must outlive module initialization and must not be relocated.
struct VideoFrameServices {
    VideoDeviceRecovery& device;
    VideoMessagePump& messages;
    void* powerContext=nullptr;
    float (*power)(void*,float,float)=nullptr;
};
void ConnectVideoFrameServices(VideoModuleRuntime&,VideoFrameServices&);
} //namespace dagor_native::dx9
