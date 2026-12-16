#include "../../include/native_dx9_initialization.h"
#include "LrcLog.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
std::int32_t Signed(std::uint32_t v){std::int32_t r;std::memcpy(&r,&v,4);return r;}
std::uint32_t Unsigned(std::int32_t v){return static_cast<std::uint32_t>(v);}
std::int32_t Difference(std::int32_t a,std::int32_t b){return Signed(Unsigned(a)-Unsigned(b));}
std::int32_t Sum(std::int32_t a,std::int32_t b){return Signed(Unsigned(a)+Unsigned(b));}
//The original atoi007BE6D1 wraps32 without saturation, including thousands of
//digits. This is a fixed consumer contract, not a claimed general CRT recovery.
std::int32_t ResolutionInteger(const char* text){
    while(*text==' ' || (*text>='\t' && *text<='\r'))++text;
    bool negative=false;if(*text=='-' || *text=='+')negative=*text++=='-';
    std::uint32_t value=0;while(*text>='0' && *text<='9')value=value*10+static_cast<unsigned>(*text++-'0');
    return Signed(negative?0u-value:value);
}
char* ResolutionToken(char*& cursor){
    if(!cursor)return nullptr;while(*cursor==' ' || *cursor=='x')++cursor;
    if(!*cursor){cursor=nullptr;return nullptr;}
    char* start=cursor;while(*cursor && *cursor!=' ' && *cursor!='x')++cursor;
    if(*cursor)*cursor++=0;else cursor=nullptr;return start;
}
WindowRectangle WorkArea(const DriverInitializationPlatform& api){
    WindowRectangle rect;
    if(!api.SystemParametersInfo(0x30,0,&rect,0))rect={0,0,api.GetSystemMetrics(0),api.GetSystemMetrics(1)};
    return rect;
}
bool Failure(DriverInitializationRuntime& r,DriverInitializationFailure kind,std::uint32_t error,std::uint32_t line){
    if(r.report)r.report(r.diagnosticContext,kind,error,line);r.window->initializing=0;return false;
}
struct ReleasableApi;
struct ReleasableApiMethods {OpaqueMethod unused[2];std::uint32_t (LRC_DX9_STDCALL* Release)(ReleasableApi*);};
struct ReleasableApi {const ReleasableApiMethods* methods;};
void ExportSelection(DriverInitializationRuntime& r){
    auto& c=*r.creation;auto& s=*c.resources->support;auto& a=r.adapter;
    s.api=reinterpret_cast<Direct3D9*>(a.api);s.adapter=static_cast<std::uint32_t>(a.selectedAdapter);s.deviceType=a.deviceType;
    c.resources->readback->windowed=a.windowed;c.capabilities=a.capabilities;
    c.policy=reinterpret_cast<DeviceCreationPolicy*>(a.policy);PublishDeviceCreationCapabilities(c);
}
}

//008A2948 is a small image-specific helper with a caller-frame ABI. Its
//className store belongs to WNDCLASS preparation below; this is its actual
//icon-loading body. The loaded library reference is retained as in the image.
void* LoadImageWindowIcon(const DriverInitializationPlatform& api){
    auto* module=api.LoadLibrary("user32.dll");if(!module)return nullptr;
    auto* address=api.GetProcAddress(module,"LoadIconA");if(!address)return nullptr;
    void* (LRC_DX9_STDCALL* loadIcon)(void*,const char*);static_assert(sizeof(loadIcon)==sizeof(address));std::memcpy(&loadIcon,&address,sizeof(address));
    return loadIcon(reinterpret_cast<void*>(std::uintptr_t(0x400000)),reinterpret_cast<const char*>(std::uintptr_t(1)));
}

//007E1714. Typed Win32 calls and real recovered INI/adapter/device/resource
//functions retain the original order. Window destruction belongs to the
//driver destructor; failure here deliberately retains the created HWND.
bool InitializeDriver(DriverInitializationRuntime& r,InitializingDriver* driver,const DriverInitializationArguments& a){
    auto& c=*r.creation;auto& resources=*c.resources;auto& screen=*resources.readback;auto& support=*resources.support;
    auto& w=*r.window;auto& api=r.platform;
    w.initializing=1;w.callback=a.callback;screen.windowed=*a.windowed;r.ownsWindow=a.deviceWindow==nullptr;
    if(a.className){
        DriverWindowClass cls{};cls.procedure=ConnectDriverWindowProcedure(w);cls.instance=a.instance;cls.icon=a.icon;
        cls.cursor=api.LoadCursor(nullptr,reinterpret_cast<const char*>(std::uintptr_t(0x7f03)));
        cls.backgroundBrush=api.GetStockObject(5);cls.className=a.className;cls.icon=LoadImageWindowIcon(api);
        if(!api.RegisterClass(&cls)) {
            const auto error=api.GetLastError();
            if(error && error!=183 && error!=1410)return Failure(r,DriverInitializationFailure::WindowClass,error,0xff);
        }
    }
    lrc::foundation::IniReader video;video.LoadFileAndSelect("settings.ini","video",*r.files);
    PublishDeviceCreationSize(c,800,600);auto work=WorkArea(api);
    std::int32_t requestedWidth=Difference(work.right,work.left),requestedHeight=Difference(work.bottom,work.top);
    PublishDeviceCreationSize(c,requestedWidth,requestedHeight);
    if(video.GetString("resolution",nullptr)) {
        const auto* text=video.GetString("resolution",nullptr);
        auto& allocator=r.temporaryAllocator;const auto size=static_cast<std::uint32_t>(std::strlen(text)+1);
        auto* copy=static_cast<char*>(allocator.reallocate(allocator.context,nullptr,size));
        allocator.getSize(allocator.context,copy); //called even for failed reallocation
        if(copy) {
            std::memcpy(copy,text,size);char* cursor=copy;
            if(auto* first=ResolutionToken(cursor)) {
                const auto width=ResolutionInteger(first);
                if(auto* second=ResolutionToken(cursor)) {
                    const auto height=ResolutionInteger(second);
                    if(width>0 && height>0 && width<=4096 && height<=4096) {
                        requestedWidth=width;requestedHeight=height;PublishDeviceCreationSize(c,width,height);
                    }
                }
            }
            allocator.release(allocator.context,copy);
        }
    }
    resources.textures->backbufferWidth=resources.targets->backbufferWidth;resources.textures->backbufferHeight=resources.targets->backbufferHeight;
    const auto minimum=video.GetInt("min_target_size",0);
    if(minimum>resources.textures->backbufferWidth)resources.textures->backbufferWidth=minimum;
    if(minimum>resources.textures->backbufferHeight)resources.textures->backbufferHeight=minimum;
    c.colorBits=video.GetBool("bits16",false)?16:32;
    const auto forceCaption=video.GetBool("force_window_caption_visible",false);
    const auto lod=video.GetReal("texturelod",0);std::memcpy(&resources.textures->defaultMipLodBiasBits,&lod,4);
    lrc::foundation::IniReader directx;directx.LoadFileAndSelect("directx.cfg","directx",*r.files);
    c.requestedMultisample=static_cast<std::uint32_t>(directx.GetInt("maxaa",0));
    c.formats->matchDepthBitCount=directx.GetBool("zbits_same_as_render",false);
    c.immediatePresentation=directx.GetBool("novsync",true);
    c.lockableBackbuffer=directx.GetBool("backbuf_lockable",false);
    c.enableWBuffer=directx.GetBool("usewbuf",false);
    resources.textures->clampRenderTargets=directx.GetBool("limit_rtarget_size",false);
    r.forceExactFvf=directx.GetBool("force_exact_fvf",false);r.disableVertexCache=directx.GetBool("novcache",false);
    const char* mode=directx.GetString("vpmode",nullptr);
    PublishVertexProcessingMode(c,!mode || *mode=='h' || *mode=='H'?2:*mode=='s' || *mode=='S'?0:1);
    const std::uint32_t style=screen.windowed?0x80ca0000u:0x80000000u;
    WindowRectangle rectangle;
    if(a.rectangle)rectangle=*a.rectangle;
    else {
        work=WorkArea(api);
        rectangle.left=Sum(Difference(Difference(work.right,work.left),requestedWidth)/2,work.left);
        rectangle.top=Sum(Difference(Difference(work.bottom,work.top),requestedHeight)/2,work.top);
        rectangle.right=Sum(rectangle.left,requestedWidth);rectangle.bottom=Sum(rectangle.top,requestedHeight);
        api.AdjustWindowRectEx(&rectangle,style,0,0x40000);
        if(forceCaption && rectangle.top<-3) {
            const auto oldTop=rectangle.top,height=resources.targets->backbufferHeight;
            const auto adjusted=Signed((Unsigned(height)+Unsigned(oldTop)+3)&0xfffffff0u);
            const auto delta=Difference(height,adjusted);
            PublishDeviceCreationSize(c,resources.targets->backbufferWidth,adjusted);
            rectangle.top=-3;rectangle.bottom=Difference(rectangle.bottom,Sum(Sum(delta,oldTop),3));
        }
    }
    if(a.deviceWindow) {
        screen.window=*a.window;c.deviceWindow=a.deviceWindow;
        if(!screen.windowed)api.SetWindowLong(c.deviceWindow,-16,static_cast<std::int32_t>(0x90080000u));
    } else {
        const auto handle=api.CreateWindowEx(0x40000,a.className,a.title,style,rectangle.left,rectangle.top,
            Difference(rectangle.right,rectangle.left),Difference(rectangle.bottom,rectangle.top),nullptr,nullptr,a.instance,nullptr);
        c.deviceWindow=handle;screen.window=handle;*a.window=handle;
        if(!screen.window)return Failure(r,DriverInitializationFailure::CreateWindow,api.GetLastError(),0x18b);
        api.ShowWindow(screen.window,a.showCommand);api.UpdateWindow(screen.window);
    }
    if(a.rectangle) {
        WindowRectangle client;
        if(api.GetClientRect(screen.window,&client))PublishDeviceCreationSize(c,client.right,client.bottom);
    }
    support.api=api.Direct3DCreate9(32);
    if(!support.api) {
        LrcLog("[DX9 FATAL] Direct3DCreate9 failed!\n");
        return Failure(r,DriverInitializationFailure::Direct3D,0,0x1a4);
    }
    if(!support.deviceType) support.deviceType = 1;
    LrcLog("[DX9] support.api=%p, support.deviceType=%u, screen.windowed=%d\n", support.api, support.deviceType, screen.windowed);
    auto& selection=r.adapter;
    selection.api=reinterpret_cast<AdapterApi9*>(support.api);selection.windowed=screen.windowed;selection.deviceType=support.deviceType;
    selection.selectedAdapter=Signed(support.adapter);selection.capabilities=c.capabilities;
    const auto selected=SelectAdapter(selection,reinterpret_cast<AdapterSelectionPolicy*>(a.policy),directx);
    ExportSelection(r);
    if(!selected) {
        LrcLog("[DX9 FATAL] SelectAdapter failed!\n");
        auto* object=reinterpret_cast<ReleasableApi*>(support.api);object->methods->Release(object);support.api=nullptr;w.initializing=0;return false;
    }
    LrcLog("[DX9] SelectAdapter succeeded! selectedAdapter=%d. Calling CreateDevice...\n", selection.selectedAdapter);
    if(!CreateDevice(c,a.policy)) {
        LrcLog("[DX9 FATAL] CreateDevice failed!\n");
        ReleaseDeviceResources(resources);w.initializing=0;return false;
    }
    LrcLog("[DX9] CreateDevice succeeded!\n");
    if(!screen.windowed)w.platform.SetCursor(nullptr);
    *a.windowed=screen.windowed;api.ResetFloatingPoint();driver->methods->GetCapabilities(driver);
    driver->textureDebugEnabled=0;resources.blocks->debugTexturesEnabled=0;w.initializing=0;return true;
}
} //namespace dagor_native::dx9
