#pragma once
#include "GameProcessFoundation.h"
#include "native_dx9_driver_dispatch.h"
#include "native_shader_diagnostics.h"

namespace lrc::game {
//Explicit diagnostic adapter for the complete recovered DX9 runtime. Enum
//callbacks retain the original driver's diagnostic-string ownership.
class GameDx9Diagnostics final {
public:
    GameDx9Diagnostics(GameProcessFoundation&,
        dagor_native::dx9::DriverDiagnosticState&) noexcept;
    ~GameDx9Diagnostics();
    void Connect(dagor_native::dx9::DriverDispatchRuntime&,
        dagor_native::dx9::VertexTokenTranslator&,
        dagor_native::dx9::PixelTokenTranslator&);
    GameProcessFoundation& foundation;
    dagor_native::dx9::DriverDiagnosticState& driver;
    dagor_native::dx9::ShaderDiagnosticRuntime shader;
    dagor_native::dx9::DriverDispatchRuntime* runtime=nullptr;
};
}
