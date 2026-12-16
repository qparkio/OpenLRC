#include "../../include/native_dx9_window.h"

namespace dagor_native::dx9 {
WindowResult ProcessDriverWindowMessage(DriverWindowRuntime& r,void* window,std::uint32_t message,std::uint32_t wparam,std::int32_t lparam) {
    switch(message) {
    case 0x14: //WM_ERASEBKGND
        return 1;
    case 0x0f: { //WM_PAINT: no rendering; validate the paint region
        r.platform.SetCursor(nullptr);
        WindowPaintState paint;
        r.platform.BeginPaint(window,&paint);
        r.platform.EndPaint(window,&paint);
        return 1;
    }
    case 0x20: //WM_SETCURSOR; low word of LPARAM is the hit-test result
        if(!r.readback->windowed || (static_cast<std::uint32_t>(lparam)&0xffff)==1) {
            r.platform.SetCursor(nullptr);return 1;
        }
        break;
    case 0x1c: //WM_ACTIVATEAPP; native code tests the old global flags, not WPARAM
        if(!r.flag92D184 && !r.initializing)r.pending9A1230=1;
        break;
    }
    if(auto callback=r.callback)return callback(window,message,wparam,lparam);
    return r.platform.DefaultWindowProcedure(window,message,wparam,lparam);
}

namespace {
DriverWindowRuntime* processWindowRuntime=nullptr;
WindowResult LRC_DX9_STDCALL WindowThunk(void* window,std::uint32_t message,std::uint32_t wparam,std::int32_t lparam){
    return ProcessDriverWindowMessage(*processWindowRuntime,window,message,wparam,lparam);
}
}
WindowProcedure ConnectDriverWindowProcedure(DriverWindowRuntime& runtime){processWindowRuntime=&runtime;return WindowThunk;}
} //namespace dagor_native::dx9
