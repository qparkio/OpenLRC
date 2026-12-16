#define _CRT_SECURE_NO_WARNINGS
#include "../../include/native_video_module.h"
#include "LrcLog.h"
#include <cmath>
#include <cstring>
#include <limits>

namespace dagor_native::dx9 {
namespace {
const DriverMethods& Methods(InitializingDriver* driver){return *reinterpret_cast<const DriverMethods*>(driver->methods);}
bool EqualAscii(const char* a,const char* b){
    for(;;++a,++b){auto x=static_cast<unsigned char>(*a),y=static_cast<unsigned char>(*b);if(x>='A' && x<='Z')x+='a'-'A';if(y>='A' && y<='Z')y+='a'-'A';if(x!=y)return false;if(!x)return true;}
}
std::int32_t RoundRamp(float value){
#if defined(_MSC_VER) && defined(_M_IX86)
    std::int32_t result;
    __asm {
        fld value
        fistp result
    }
    return result;
#else
    const auto rounded=std::nearbyint(static_cast<double>(value));
    if(!(rounded>=-2147483648.0 && rounded<2147483648.0))return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(rounded);
#endif
}
void DiagnosticContext(void* context,const char* source,std::int32_t line){static_cast<lrc::foundation::EngineDiagnostics*>(context)->SetContext(source,line);}
void DiagnosticFatal(void* context,const char* format,const char* first,const char* second){static_cast<lrc::foundation::EngineDiagnostics*>(context)->FatalWithShutdown(format,first,second);}
#if defined(_MSC_VER)
#define LRC_VIDEO_FASTCALL __fastcall
#else
#define LRC_VIDEO_FASTCALL __attribute__((fastcall))
#endif
std::uint32_t LRC_VIDEO_FASTCALL AcceptPolicy(AdapterSelectionPolicy*,void*,DriverCapabilities* caps){return AcceptVideoAdapter(*caps);}
std::int32_t LRC_VIDEO_FASTCALL ComparePolicy(AdapterSelectionPolicy*,void*,DriverCapabilities* candidate,DriverCapabilities* selected){return CompareVideoAdapters(*candidate,*selected);}
void LRC_VIDEO_FASTCALL BeginPolicy(DeviceCreationPolicy* policy,void*){BeginVideoDepthSelection(*static_cast<VideoDevicePolicy*>(policy));}
std::uint32_t LRC_VIDEO_FASTCALL DepthPolicy(DeviceCreationPolicy* policy,void*,std::uint32_t depth,std::uint32_t stencil){return AcceptVideoDepthFormat(*static_cast<VideoDevicePolicy*>(policy),static_cast<std::int32_t>(depth),static_cast<std::int32_t>(stencil));}
}

void ShutdownVideoDriver(VideoDriverRuntime& r){
    if(auto* driver=r.current){Methods(driver).DestroyDriverIfPresent(driver);r.current=nullptr;}
    //The following original453994 is a one-byte RET with no side effect.
}
bool LoadVideoDriver(VideoDriverRuntime& r,const char*){
    ShutdownVideoDriver(r);r.current=CreateDriver(r.lifetime);
    if(!r.current)return false;
    GetDriverName(r.strings);GetDriverBuildDescription(r.strings);return true;
}
const char* VideoDriverError(VideoDriverRuntime& r){
    if(auto* driver=r.current)return Methods(driver).GetDriverDiagnostic(driver);
    return GetDriverDiagnostic(r.diagnostics);
}
const DeviceCreationPolicyMethods& VideoDevicePolicyDispatch(){
    static const DeviceCreationPolicyMethods methods{
        reinterpret_cast<OpaqueMethod>(AcceptPolicy),reinterpret_cast<OpaqueMethod>(ComparePolicy),
        reinterpret_cast<decltype(DeviceCreationPolicyMethods::BeginDepthSelection)>(BeginPolicy),
        reinterpret_cast<decltype(DeviceCreationPolicyMethods::AcceptDepthFormat)>(DepthPolicy)};
    return methods;
}
std::uint32_t AcceptVideoAdapter(const DriverCapabilities& caps){return (caps.flags&0x20000110u)!=0;}
std::int32_t CompareVideoAdapters(const DriverCapabilities& candidate,const DriverCapabilities& selected){
    if(candidate.flags&0x04000000u)return selected.flags&0x04000000u?0:-1;
    return selected.flags&0x04000000u?1:0;
}
void BeginVideoDepthSelection(VideoDevicePolicy& policy){policy.selectedDepthBits=0;policy.selectedStencilBits=0;}
std::uint32_t AcceptVideoDepthFormat(VideoDevicePolicy& policy,std::int32_t depth,std::int32_t stencil){
    const auto old=policy.selectedStencilBits;
    if((old<8 && stencil>old) || (old>=8 && stencil<old && stencil>=8) || (stencil==old && depth>policy.selectedDepthBits)){
        policy.selectedDepthBits=depth;policy.selectedStencilBits=stencil;return 1;
    }
    return 0;
}
void ConnectVideoModuleDiagnostics(VideoModuleDiagnostics& out,lrc::foundation::EngineDiagnostics& diagnostics){out={&diagnostics,DiagnosticContext,DiagnosticFatal};}

void InitializeVideoModule(VideoModuleRuntime& r,lrc::input::VideoModuleRecord& module){
    std::int32_t windowed;
    {
        lrc::foundation::IniReader settings;
        bool loaded = settings.LoadFileAndSelect("settings.ini","video",r.files);
        const char* winStr = settings.GetString("windowed", "(null)");
        r.globals.gamma=settings.GetReal("gamma",1.0f);
        windowed=settings.GetBool("windowed",false);
        LrcLog("[VIDEO_MODULE] settings.ini loaded=%d, windowed string='%s', windowed bool=%d, gamma=%f\n",
            loaded, winStr, windowed, r.globals.gamma);
        settings.SelectSection("graphics");r.globals.unlimitedFrameRate=!settings.GetBool("limitfps",true);
    }
    for(std::int32_t i=1;i<r.argumentCount;++i){
        const char* argument=r.arguments[i];
        if(*argument=='/' || *argument=='-'){
            if(EqualAscii(argument+1,"win"))windowed=1;
            else if(EqualAscii(argument+1,"fullscr"))windowed=0;
        }
    }
    r.globals.windowed=static_cast<std::uint8_t>(windowed);r.globals.requestedWindowed=windowed!=0;
    char driverName[256]="directx";
    {
        lrc::foundation::IniReader config;config.LoadFileAndSelect(module.configFilename,"video",r.files);
        if(const char* name=config.GetString("driver3d",nullptr)){
            if(std::strlen(name)>251)throw VideoDriverNameOverflow{};
            std::strcpy(driverName,name);
        }
        std::strcat(driverName,".3dd");
    }
    if(!LoadVideoDriver(r.driver,driverName)){
        //The source context precedes diagnostic retrieval in the original.
        if(r.diagnostics.setContext)r.diagnostics.setContext(r.diagnostics.context,"../..\\prog/engine/core\\misc.cpp",298);
        const char* error=VideoDriverError(r.driver);
        if(r.diagnostics.fatal)r.diagnostics.fatal(r.diagnostics.context,"Error initializing 3D driver \"%s\":\n%s",driverName,error);
    }
    VideoDevicePolicy policy;policy.methods=&VideoDevicePolicyDispatch();
    if(module.windowedOverride>=0){r.globals.windowed=static_cast<std::uint8_t>(module.windowedOverride);r.globals.requestedWindowed=module.windowedOverride!=0;}
    auto* driver=r.driver.current;
    if(!Methods(driver).InitializeDriver(driver,reinterpret_cast<void*>(r.input.applicationInstance),r.windowCallback,&r.globals.windowed,
            module.className,module.showCommand,&r.windows.currentWindow,r.deviceWindow,module.icon,module.title,&policy,module.rectangle)){
        if(r.diagnostics.setContext)r.diagnostics.setContext(r.diagnostics.context,"../..\\prog/engine/core\\misc.cpp",312);
        driver=r.driver.current;const char* name=Methods(driver).GetDriverName(driver);
        driver=r.driver.current;const char* error=Methods(driver).GetDriverDiagnostic(driver);
        if(r.diagnostics.fatal)r.diagnostics.fatal(r.diagnostics.context,"Error initializing video (%s):\n%s",name,error);
    }
    driver=r.driver.current;r.globals.capability02000000=(Methods(driver).GetDriverCapabilities(driver)->flags&0x02000000u)!=0;
    driver=r.driver.current;r.globals.capabilityFlags2Bit3=(Methods(driver).GetDriverCapabilities(driver)->flags2&8)!=0;
    driver=r.driver.current;Methods(driver).EnableLighting(driver,0);
    driver=r.driver.current;Methods(driver).SetVertexColorMaterialSource(driver,0);
    if(auto* painter=r.painter){
        painter->methods->Prepare(painter,0);r.dependencies.checkDevice(r.dependencies.context);
        driver=r.driver.current;
        if(Methods(driver).BeginScene(driver)){
            painter=r.painter;painter->methods->Draw(painter);
            driver=r.driver.current;Methods(driver).EndScene(driver);
            driver=r.driver.current;Methods(driver).Present(driver,true);
        }
        r.dependencies.pumpMessages(r.dependencies.context);
    }
    //The configured word is preserved even when nonpositive/NaN uses a linear
    //ramp. FST32 occurs after reciprocal, each base, and each scaled power.
    float gamma=r.globals.gamma;
    if(r.driver.current){
        if(!(gamma>0))gamma=1;
        volatile float exponent=static_cast<float>(1.0/static_cast<double>(gamma));
        std::uint16_t red[256],green[256],blue[256];
        for(std::int32_t i=0;i<256;++i){
            volatile float base=static_cast<float>(static_cast<double>(i)/255.0);
            const float power=r.dependencies.power(r.dependencies.context,base,exponent);
            volatile float scaled=static_cast<float>(static_cast<double>(power)*65535.0);
            const auto value=static_cast<std::uint16_t>(RoundRamp(scaled));red[i]=value;green[i]=value;blue[i]=value;
        }
        driver=r.driver.current;Methods(driver).SetGammaRamp(driver,red,green,blue);
    }
    lrc::foundation::IniReader settings;settings.LoadFileAndSelect("settings.ini","graphics",r.files);
    r.globals.anisotropy=settings.GetReal("anisotropy",1.0f);
    if(settings.GetString("texquality",nullptr)){
        r.globals.textureQuality.Assign(settings.GetString("texquality",nullptr));
        driver=r.driver.current;
        if(static_cast<std::int32_t>(Methods(driver).GetDriverCapabilities(driver)->maxSimultaneousTextures)<=2 && EqualAscii(r.globals.textureQuality.CStr(),"high"))r.globals.textureQuality.Assign("medium");
        if(EqualAscii(r.globals.textureQuality.CStr(),"low"))r.globals.textureQualityLevel=2;
        else if(EqualAscii(r.globals.textureQuality.CStr(),"medium"))r.globals.textureQualityLevel=1;
        else if(EqualAscii(r.globals.textureQuality.CStr(),"high"))r.globals.textureQualityLevel=0;
    }
}
void ShutdownVideoModule(VideoModuleRuntime& r){ShutdownVideoDriver(r.driver);}
} //namespace dagor_native::dx9
