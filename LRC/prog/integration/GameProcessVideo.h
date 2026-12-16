#pragma once
#include "GameProcessFoundation.h"
#include "GameProcessInput.h"
#include "renderer_image_codecs.h"
#include "native_video_module.h"
#include "native_shader_state.h"
#include <memory>

namespace lrc::game {
input::WindowModuleCallbacks GameProcessVideoWindowCallbacks() noexcept;
//The process owns one complete DX9 dispatch and its resource registries.
//Game shader/material/GUI services borrow this driver and these same globals.
class GameProcessVideo final {
public:
    GameProcessVideo(GameProcessFoundation&,GameProcessInput&,
        dagor_native::shaders::ShaderStateRuntime&);
    ~GameProcessVideo();
    GameProcessVideo(const GameProcessVideo&)=delete;
    GameProcessVideo& operator=(const GameProcessVideo&)=delete;
    void Activate();
    void Deactivate() noexcept;
    void InitializeClassStorage(); //original DX9 CRT registries/finalizers
    void InitializeVideo(input::VideoModuleRecord&);
    void ShutdownVideo();
    void InitializeRenderer();
    void ShutdownRenderer();
    input::WindowModuleCallbacks WindowCallbacks() noexcept;
    static GameProcessVideo& Required();

    dagor_native::dx9::VideoDriverRuntime& Driver() noexcept;
    dagor_native::dx9::DriverDispatchRuntime& Dispatch() noexcept;
    dagor_native::dx9::VideoModuleRuntime& VideoModule() noexcept;
    dagor_native::dx9::VideoModuleGlobals Globals() noexcept;
    dagor_native::dx9::RendererModuleRuntime& RendererModule() noexcept;
    dagor_native::dx9::DebugRendererResources& DebugResources() noexcept;
    dagor_native::dx9::ImageTextureRuntime& Images() noexcept;
    dagor_native::dx9::RendererImageCodecs& ImageCodecs() noexcept;
    dagor_native::dx9::VideoFramePainter*& Painter() noexcept; //009a120c
    dagor_native::dx9::DriverWindowRuntime& Window() noexcept;
    dagor_native::dx9::BufferAllocator*& TemporaryCell() noexcept;
    std::uint8_t& ClockInitialized() noexcept; //009a225c,also Ogg clock
    std::int32_t& CyclesPerMicrosecond() noexcept; //0092d3a4
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
