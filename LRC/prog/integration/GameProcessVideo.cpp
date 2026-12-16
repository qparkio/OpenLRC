#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <float.h>
#include <stdlib.h>
#include "GameProcessVideo.h"
#include "GameDx9Diagnostics.h"
#include "GameApplicationFrame.h"
#include "GameNativeInverseMath.h"
#include "GameState.h"
#include <stdexcept>
#include <d3d9.h>
#include "LrcLog.h"

static dagor_native::dx9::Direct3D9* __stdcall CreateD3D9Instance(std::uint32_t version) {
    // Original IAT 008F92E8 imports Direct3DCreate9. Its ordinary texture
    // creators use D3DPOOL_MANAGED, which is unavailable on a 9Ex device.
    IDirect3D9* pD3D = ::Direct3DCreate9(version);
    LrcLog("[DX9 INIT] Original Direct3DCreate9 instance: %p\n", pD3D);
    return reinterpret_cast<dagor_native::dx9::Direct3D9*>(pD3D);
}

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
GameProcessVideo* activeVideo;
dx::BufferAllocator capture(GameFoundationBridge& bridge,NativeScoreAllocator* native) {
    auto& backend=bridge.CapturedAllocator(native);
    return {&backend,
        [](void* p,std::uint32_t n) {auto& a=*static_cast<foundation::ContainerAllocator*>(p);return a.allocate(a.context,n);},
        [](void* p,void* v) {auto& a=*static_cast<foundation::ContainerAllocator*>(p);return a.getSize(a.context,v);},
        [](void* p,void* v,std::uint32_t n) {auto& a=*static_cast<foundation::ContainerAllocator*>(p);return a.reallocate(a.context,v,n);},
        [](void* p,void* v) {auto& a=*static_cast<foundation::ContainerAllocator*>(p);a.release(a.context,v);}};
}
void deleteAny(void* context,void* block) {static_cast<GameProcessFoundation*>(context)->Bridge().ReleaseAnyMemory(block);}
dx::DriverInitializationPlatform nativePlatform() {
    // Game resolutions describe framebuffer pixels, independent of desktop
    // scaling. Establish awareness before this platform creates its HWND.
    static const bool dpiConfigured=[] {
        using SetAwareness=BOOL (WINAPI*)(HANDLE);
        auto user=::GetModuleHandleW(L"user32.dll");
        auto set=reinterpret_cast<SetAwareness>(::GetProcAddress(user,"SetProcessDpiAwarenessContext"));
        const BOOL modern=set?set(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4))):FALSE;
        if(!modern)::SetProcessDPIAware(); // older Windows or an existing manifest policy
        LrcLog("[VIDEO_DPI] framebuffer sizes use physical pixels; per-monitor-v2 request=%u\n",unsigned(modern));
        return true;
    }();
    (void)dpiConfigured;
    return {
        [](void* i,const char* n)->void* {return ::LoadCursorA(static_cast<HINSTANCE>(i),n);},
        [](std::int32_t n)->void* {return ::GetStockObject(n);},
        [](const char* n)->void* {return ::LoadLibraryA(n);},
        [](void* i,const char* n)->void* {return reinterpret_cast<void*>(::GetProcAddress(static_cast<HMODULE>(i),n));},
        [](const dx::DriverWindowClass* c)->std::uint16_t {
            WNDCLASSA native{c->style,reinterpret_cast<WNDPROC>(c->procedure),c->classExtra,c->windowExtra,
                static_cast<HINSTANCE>(c->instance),static_cast<HICON>(c->icon),static_cast<HCURSOR>(c->cursor),
                static_cast<HBRUSH>(c->backgroundBrush),c->menuName,c->className};
            return ::RegisterClassA(&native);
        },
        []()->std::uint32_t {return ::GetLastError();},
        [](std::uint32_t a,std::uint32_t b,void* p,std::uint32_t f)->std::int32_t {return ::SystemParametersInfoA(a,b,p,f);},
        [](std::int32_t n)->std::int32_t {return ::GetSystemMetrics(n);},
        [](void* w,std::int32_t n,std::int32_t v)->std::int32_t {return ::SetWindowLongA(static_cast<HWND>(w),n,v);},
        [](void* w,dx::WindowRectangle* r)->std::int32_t {return ::GetClientRect(static_cast<HWND>(w),reinterpret_cast<RECT*>(r));},
        [](std::uint32_t e,const char* c,const char* n,std::uint32_t s,std::int32_t x,std::int32_t y,
            std::int32_t width,std::int32_t height,void* parent,void* menu,void* instance,void* param)->void* {
            return ::CreateWindowExA(e,c,n,s,x,y,width,height,static_cast<HWND>(parent),static_cast<HMENU>(menu),
                static_cast<HINSTANCE>(instance),param);
        },
        [](void* w,std::int32_t n)->std::int32_t {return ::ShowWindow(static_cast<HWND>(w),n);},
        [](void* w)->std::int32_t {return ::UpdateWindow(static_cast<HWND>(w));},
        [](dx::WindowRectangle* r,std::uint32_t s,std::int32_t menu,std::uint32_t e)->std::int32_t {
            // Initialization centers this client rectangle in the primary
            // work area. Use its current system DPI for the physical frame.
            using AdjustForDpi=BOOL (WINAPI*)(LPRECT,DWORD,BOOL,DWORD,UINT);
            using SystemDpi=UINT (WINAPI*)();
            auto user=::GetModuleHandleW(L"user32.dll");
            auto adjust=reinterpret_cast<AdjustForDpi>(::GetProcAddress(user,"AdjustWindowRectExForDpi"));
            auto getDpi=reinterpret_cast<SystemDpi>(::GetProcAddress(user,"GetDpiForSystem"));
            const UINT dpi=getDpi?getDpi():0;
            if(adjust && dpi)return adjust(reinterpret_cast<RECT*>(r),s,menu,e,dpi);
            return ::AdjustWindowRectEx(reinterpret_cast<RECT*>(r),s,menu,e);
        },
        &CreateD3D9Instance,&::_fpreset};
}
dx::DriverWindowApi nativeWindowPlatform() {
    return {
        [](void* c)->void* {return ::SetCursor(static_cast<HCURSOR>(c));},
        [](void* w,dx::WindowPaintState* p)->void* {return ::BeginPaint(static_cast<HWND>(w),reinterpret_cast<PAINTSTRUCT*>(p));},
        [](void* w,const dx::WindowPaintState* p)->std::int32_t {return ::EndPaint(static_cast<HWND>(w),reinterpret_cast<const PAINTSTRUCT*>(p));},
        [](void* w,std::uint32_t m,std::uint32_t a,std::int32_t b)->std::int32_t {return ::DefWindowProcA(static_cast<HWND>(w),m,a,b);}};
}
template<class Registry> void releaseRegistryOnly(Registry& registry) {
    if(registry.entries) registry.allocator.release(registry.allocator.context,registry.entries);
    //Original CRT finalizers retain the pointer/count/capacity words.
}
}

struct GameProcessVideo::State {
    GameProcessFoundation& foundation;
    GameProcessInput& input;
    dagor_native::shaders::ShaderStateRuntime& shaderStates;
    dx::InitializingDriver*& currentDriver=raceEditor.get<dx::InitializingDriver*, 0x300c>();
    dx::BufferRuntime buffers;
    dx::RenderContext render;
    dx::RenderStateContext renderState;
    dx::RenderCaches renderCaches;
    dx::ClipPlane9 clipPlanes[32]{}; //009b7740..793f
    dx::StateBlockRuntime blocks;
    dx::VertexTokenTranslator vertexTokens;
    dx::PixelTokenTranslator pixelTokens;
    dx::VertexRuntime vertices;
    dx::PixelRuntime pixels;
    dx::TextureRuntime textures;
    dx::TextureObjectRuntime objects;
    dx::TexturePixelRuntime imagePixels;
    dx::TextureChannelRuntime channels;
    dx::TextureAccessRuntime access;
    dx::TextureSupportContext support;
    dx::TextureFormatPriorities formatPriorities;
    dx::TextureFormatRuntime formats;
    dx::RenderTargetRuntime targets;
    dx::ReadbackRuntime readback;
    dx::TransformRuntime transforms;
    dx::DriverWindowRuntime window;
    dx::DeviceLifecycleRuntime resources;
    dx::DeviceCreationData creationData;
    dx::DeviceCreationRuntime creation;
    dx::DriverInitializationRuntime initialization;
    dx::DriverLifetimeRuntime lifetime;
    dx::DeviceResetRuntime reset;
    dx::DriverCommandRuntime commands;
    dx::CubeTextureFactoryRuntime cube;
    dx::VolumeTextureFactoryRuntime volume;
    dx::TextureDispatchRuntime textureDispatch;
    dx::DriverDispatchRuntime dispatch;
    GameDx9Diagnostics diagnostics;
    dx::VideoDriverRuntime videoDriver;

    float gamma=1.0f,anisotropy=1.0f; //PE0092d2e4/0092d178
    std::uint8_t windowed=0,requestedWindowed=1,unlimited=0,rangeFog=0,flags2Bit3=0;
    foundation::StringBuffer textureQuality;
    std::int32_t textureQualityLevel=0;
    dx::VideoFramePainter*& painter=raceScene.get<dx::VideoFramePainter*, 0x12c>();
    dx::VideoModuleRuntime video;

    dx::BufferAllocator currentTemporary;
    dx::BufferAllocator* temporary=&currentTemporary;
    dx::TgaHeader tgaHeader{}; //009b24c8
    dx::TgaImageRuntime tgaDecoder;
    dx::TgaFileRuntime tga;
    dx::JpegRuntime jpeg;
    dx::RendererImageCodecs codecs;
    dx::ImageTextureRuntime imageTextures;
    std::uint8_t clockInitialized=0;
    std::int32_t cyclesPerMicrosecond=1,cycleScale=1;
    dx::Win32RendererCalibrationPlatform calibrationPlatform;
    dx::RendererCalibration calibration;
    dx::Texture2DRecord* debugFaces[4]{};
    std::int32_t texturedDeclaration=-1,coloredDeclaration=-1;
    dx::DebugRendererResources debug;
    std::int32_t timing0=-1,timing1=-1,timing2=-1;
    dx::RendererModuleRuntime renderer;
    std::uint8_t classStorageInitialized=0;

    State(GameProcessFoundation& f,GameProcessInput& i,dagor_native::shaders::ShaderStateRuntime& s)
        :foundation(f),input(i),shaderStates(s),diagnostics(f,dispatch.diagnostic),
        videoDriver{currentDriver,lifetime,dispatch.strings,dispatch.diagnostic},
        textureQuality(f.StringBackend()),
        video{videoDriver,{gamma,anisotropy,windowed,requestedWindowed,unlimited,rangeFog,flags2Bit3,
                textureQuality,textureQualityLevel},f.IniFiles(),i.Windows(),i.DirectInput(),i.DeviceWindow(),
            f.ArgumentCount(),f.Arguments(),painter,&GameApplicationWindowCallback,
            {nullptr,[](void*) {CheckGameVideoDevice();},[](void*) {PumpGameWindowMessages();},
                [](void*,float x,float y) {return NativeGamePowFloat007abf20(x,y);}},{}},
        tgaDecoder{tgaHeader,temporary},tga{tgaDecoder,dx::TgaFilesFromRegistry(f.Files())},
        jpeg{temporary,dx::TgaFilesFromRegistry(f.Files())},codecs{tga,jpeg},
        imageTextures{currentDriver,temporary,codecs.Readers(),{}},
        calibration{clockInitialized,cyclesPerMicrosecond,f.AnimationRandom(),calibrationPlatform},
        debug{imageTextures,debugFaces,texturedDeclaration,coloredDeclaration},
        renderer{debug,calibration,cycleScale,timing0,timing1,timing2} {
        render.bindings=&buffers.bindings;render.clearMask=7; //PE0092f134
        renderState.render=&render;renderState.clipPlanes=clipPlanes;
        renderState.pointScaleA=0x3f800000;renderState.pointSize=0x3f800000;
        renderState.pointSizeMin=0x3f800000;renderState.pointSizeMax=0x501502f9; //PE0092f230..23f
        blocks.state=&renderState;blocks.caches=&renderCaches;
        vertices.translator=&vertexTokens;pixels.translator=&pixelTokens;
        textures.blocks=&blocks;objects.shared=&textures;
        targets.textures=&objects;formats.support=&support;formats.priorities=&formatPriorities;
        transforms.render=&render;
        window.readback=&readback;window.platform=nativeWindowPlatform();
        resources.blocks=&blocks;resources.vertex=&vertices;resources.pixel=&pixels;
        resources.buffers=&buffers;resources.textures=&objects;resources.targets=&targets;
        resources.support=&support;resources.readback=&readback;
        creation.resources=&resources;creation.formats=&formats;creation.data=&creationData;
        initialization.creation=&creation;initialization.window=&window;
        initialization.platform=nativePlatform();initialization.files=&f.IniFiles();
        initialization.adapter.host.context=&f;
        initialization.adapter.host.sleep=[](void*,std::uint32_t milliseconds) {::Sleep(milliseconds);};
        lifetime.initialization=&initialization;lifetime.transforms=&transforms;
        lifetime.hostContext=&f;lifetime.deleteStorage=&deleteAny;
        lifetime.DestroyWindow=[](void* w)->std::int32_t {return ::DestroyWindow(static_cast<HWND>(w));};
        buffers.deleteContext=&f;buffers.deleteObject=&deleteAny;
        objects.deleteContext=&f;objects.deleteObject=&deleteAny;
        reset.creation=&creation;reset.resetFloatingPoint=&::_fpreset;
        reset.waitContext=this;
        reset.waitForReset=[](void* context) {
            auto& owner=*static_cast<State*>(context);
            PumpGameWindowMessages();
            auto& frame=GameApplicationFrameServices::Required();
            owner.input.PumpAcquisitions(frame.window.state.active != 0);
            if(frame.window.state.closing)return false;
            ::MsgWaitForMultipleObjectsEx(0,nullptr,10,QS_ALLINPUT,MWMO_ALERTABLE);
            return true;
        };
        commands.resources=&resources;commands.pixels=&imagePixels;
        cube.objects=&objects;volume.objects=&objects;
        textureDispatch.objects=&objects;textureDispatch.pixels=&imagePixels;
        textureDispatch.channels=&channels;textureDispatch.access=&access;
        textureDispatch.cube=&cube;textureDispatch.volume=&volume;
        textureDispatch.shaderStates=&s;textureDispatch.pureVirtual=[](void*) {::_purecall();};
        access.render=&render;access.invalidationContext=this;
        access.invalidateTextureStateBlocks=[](void* p) {
            auto& state=*static_cast<State*>(p);
            state.shaderStates.driver=reinterpret_cast<dagor_native::shaders::Driver3d*>(state.currentDriver);
            dagor_native::shaders::InvalidateRecordedShaderStateBlocks(state.shaderStates);
        };
        readback.clientToScreen=[](void*,void* w,dx::ScreenPoint* p)->std::int32_t {
            return ::ClientToScreen(static_cast<HWND>(w),reinterpret_cast<POINT*>(p));};
        dispatch.lifetime=&lifetime;dispatch.reset=&reset;dispatch.commands=&commands;
        dispatch.cube=&cube;dispatch.volume=&volume;dispatch.textureDispatch=&textureDispatch;
        diagnostics.Connect(dispatch,vertexTokens,pixelTokens);
        dx::ConnectVideoModuleDiagnostics(video.diagnostics,f.Diagnostics());
        dx::ConnectRendererDiagnostics(imageTextures.diagnostics,f.Diagnostics());
    }
    void InitializeClassStorage() {
        if(classStorageInitialized) throw std::logic_error("DX9 CRT storage was initialized twice");
        auto& bridge=foundation.Bridge();
        currentTemporary=capture(bridge,bridge.RequiredDefaultAllocator());
        initialization.temporaryAllocator=capture(bridge,bridge.RequiredStringAllocator());
        lifetime.objectAllocator=capture(bridge,bridge.RequiredManager2Allocator());
        buffers.objectAllocator=capture(bridge,bridge.RequiredScoreAllocator());
        objects.objectAllocator=capture(bridge,bridge.RequiredScoreAllocator());
        vertices.temporaryAllocator=currentTemporary;textures.temporaryAllocator=currentTemporary;
        imagePixels.temporaryAllocator=currentTemporary;channels.temporaryAllocator=currentTemporary;
        const auto allocator=[](void* p) {
            auto& f=*static_cast<GameProcessFoundation*>(p);
            return capture(f.Bridge(),f.Bridge().RequiredScoreAllocator());
        };
        const auto defaultAllocator=[](void* p) {
            auto& f=*static_cast<GameProcessFoundation*>(p);
            return capture(f.Bridge(),f.Bridge().RequiredDefaultAllocator());
        };
        dx::InitializeStateRegistries(blocks,{this,
            [](void* p) {auto& s=*static_cast<State*>(p);return capture(s.foundation.Bridge(),s.foundation.Bridge().RequiredScoreAllocator());},
            [](void* p,dx::StateRegistryFinalizer kind) {
                auto& s=*static_cast<State*>(p);auto exits=s.foundation.Exits();
                switch(kind) {
                case dx::StateRegistryFinalizer::EnabledLights:
                    exits.add(exits.context,[](void* q) {dx::FinalizeEnabledLights(*static_cast<dx::RenderStateContext*>(q));},&s.renderState);break;
                case dx::StateRegistryFinalizer::StateBlocks:
                    exits.add(exits.context,[](void* q) {dx::FinalizeStateBlocks(*static_cast<dx::StateBlockRuntime*>(q));},&s.blocks);break;
                case dx::StateRegistryFinalizer::FreeStateBlockHandles:
                    exits.add(exits.context,[](void* q) {dx::FinalizeFreeStateBlockHandles(*static_cast<dx::StateBlockRuntime*>(q));},&s.blocks);break;
                }
            }});
        dx::InitializePixelRegistries(pixels,{&foundation,defaultAllocator,allocator,
            [](void* p,dx::PixelRuntime* runtime,dx::PixelFinalizer kind) {
                auto exits=static_cast<GameProcessFoundation*>(p)->Exits();
                switch(kind) {
                case dx::PixelFinalizer::Translator:exits.add(exits.context,[](void* q) {dx::FinalizePixelTranslator(*static_cast<dx::PixelRuntime*>(q));},runtime);break;
                case dx::PixelFinalizer::Programs:exits.add(exits.context,[](void* q) {dx::FinalizePixelPrograms(*static_cast<dx::PixelRuntime*>(q));},runtime);break;
                case dx::PixelFinalizer::FreeHandles:exits.add(exits.context,[](void* q) {dx::FinalizePixelFreeHandles(*static_cast<dx::PixelRuntime*>(q));},runtime);break;
                }
            }});
        dx::InitializeVertexRegistries(vertices,{&foundation,allocator,
            [](void* p,dx::VertexRuntime* runtime,dx::VertexFinalizer kind) {
                auto exits=static_cast<GameProcessFoundation*>(p)->Exits();
                exits.add(exits.context,kind==dx::VertexFinalizer::Declarations?
                    +[](void* q) {dx::FinalizeVertexDeclarations(*static_cast<dx::VertexRuntime*>(q));}:
                    +[](void* q) {dx::FinalizeVertexPrograms(*static_cast<dx::VertexRuntime*>(q));},runtime);
            }});
        dx::InitializeVertexTokenTranslator(vertexTokens,{&foundation,defaultAllocator,
            [](void* p,dx::VertexTokenTranslator* runtime) {auto exits=static_cast<GameProcessFoundation*>(p)->Exits();
                exits.add(exits.context,[](void* q) {dx::FinalizeVertexTokenTranslator(*static_cast<dx::VertexTokenTranslator*>(q));},runtime);}});
        auto exits=foundation.Exits();
        //007f1a8c/007f1ae0/007f1af8: two captured allocators and raw-array exits.
        objects.textures.allocator=allocator(&foundation);
        exits.add(exits.context,[](void* p) {releaseRegistryOnly(static_cast<State*>(p)->objects.textures);},this);
        textures.palettes.allocator=allocator(&foundation);
        exits.add(exits.context,[](void* p) {releaseRegistryOnly(static_cast<State*>(p)->textures.palettes);},this);
        //007f9b48/007f9b9c/007f9bb4: vertex/index registry CRT ownership.
        buffers.vertices.allocator=allocator(&foundation);
        exits.add(exits.context,[](void* p) {releaseRegistryOnly(static_cast<State*>(p)->buffers.vertices);},this);
        buffers.indices.allocator=allocator(&foundation);
        exits.add(exits.context,[](void* p) {releaseRegistryOnly(static_cast<State*>(p)->buffers.indices);},this);
        classStorageInitialized=1;
    }
};

GameProcessVideo::GameProcessVideo(GameProcessFoundation& f,GameProcessInput& i,dagor_native::shaders::ShaderStateRuntime& s)
    :state_(std::make_unique<State>(f,i,s)) {}
GameProcessVideo::~GameProcessVideo() {Deactivate();}
void GameProcessVideo::Activate() {
    if(activeVideo&&activeVideo!=this) throw std::logic_error("The process video runtime is already active");
    activeVideo=this;dx::ActivateDriverDispatch(&state_->dispatch);
}
void GameProcessVideo::Deactivate() noexcept {
    if(activeVideo==this) {dx::ActivateDriverDispatch(nullptr);activeVideo=nullptr;}
}
GameProcessVideo& GameProcessVideo::Required() {
    if(!activeVideo) throw std::logic_error("The process video runtime is required");
    return *activeVideo;
}
void GameProcessVideo::InitializeClassStorage() {state_->InitializeClassStorage();}
void GameProcessVideo::InitializeVideo(input::VideoModuleRecord& module) {
    dx::InitializeVideoModule(state_->video,module);
    state_->shaderStates.driver=reinterpret_cast<dagor_native::shaders::Driver3d*>(state_->currentDriver);
}
void GameProcessVideo::ShutdownVideo() {
    dx::ShutdownVideoModule(state_->video);
    state_->shaderStates.driver=reinterpret_cast<dagor_native::shaders::Driver3d*>(state_->currentDriver);
}
void GameProcessVideo::InitializeRenderer() {dx::InitializeRendererModule(state_->renderer);}
void GameProcessVideo::ShutdownRenderer() {dx::ShutdownRendererModule(state_->renderer);}
input::WindowModuleCallbacks GameProcessVideo::WindowCallbacks() noexcept {
    return GameProcessVideoWindowCallbacks();
}
input::WindowModuleCallbacks GameProcessVideoWindowCallbacks() noexcept {
    return {nullptr,
        [](void*) {return "video";}, //006cbd5c,PE009bd808
        [](void*,input::VideoModuleRecord& m) {GameProcessVideo::Required().InitializeVideo(m);},
        [](void*,input::VideoModuleRecord&) {GameProcessVideo::Required().ShutdownVideo();},
        [](void*) {return dx::RendererModuleName();},
        [](void*,foundation::ModuleRecord&) {GameProcessVideo::Required().InitializeRenderer();},
        [](void*,foundation::ModuleRecord&) {GameProcessVideo::Required().ShutdownRenderer();}};
}
dx::VideoDriverRuntime& GameProcessVideo::Driver() noexcept {return state_->videoDriver;}
dx::DriverDispatchRuntime& GameProcessVideo::Dispatch() noexcept {return state_->dispatch;}
dx::VideoModuleRuntime& GameProcessVideo::VideoModule() noexcept {return state_->video;}
dx::VideoModuleGlobals GameProcessVideo::Globals() noexcept {return state_->video.globals;}
dx::RendererModuleRuntime& GameProcessVideo::RendererModule() noexcept {return state_->renderer;}
dx::DebugRendererResources& GameProcessVideo::DebugResources() noexcept {return state_->debug;}
dx::ImageTextureRuntime& GameProcessVideo::Images() noexcept {return state_->imageTextures;}
dx::RendererImageCodecs& GameProcessVideo::ImageCodecs() noexcept {return state_->codecs;}
dx::VideoFramePainter*& GameProcessVideo::Painter() noexcept {return state_->painter;}
dx::DriverWindowRuntime& GameProcessVideo::Window() noexcept {return state_->window;}
dx::BufferAllocator*& GameProcessVideo::TemporaryCell() noexcept {return state_->temporary;}
std::uint8_t& GameProcessVideo::ClockInitialized() noexcept {return state_->clockInitialized;}
std::int32_t& GameProcessVideo::CyclesPerMicrosecond() noexcept {return state_->cyclesPerMicrosecond;}
}
