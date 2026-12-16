#pragma once
#include "native_shader_state.h"
#include "native_dx9_vertex.h"
#include "native_dx9_pixel.h"

namespace dagor_native::shaders {
// Host composition of relocated renderer globals. This is not the original
// Driver3d object layout and claims no new native function. Its Driver3d base
// exposes only the verified slots; callers must not use the opaque slots.
// The three runtimes and their COM interfaces must outlive this binding.
struct ShaderDriverBindings : Driver3d {
    dx9::VertexRuntime* vertex=nullptr;
    dx9::PixelRuntime* pixel=nullptr;
    dx9::StateBlockRuntime* blocks=nullptr;
    void* errorContext=nullptr;
    const char* (*lastError)(void*)=nullptr;
};

// Installs actual native thiscall slot signatures, dispatching to the recovered
// bodies. Diagnostics still belong to the runtimes. The LastError provider is
// required because the native global error-string ownership is not reconstructed.
void ConnectShaderDriver(ShaderDriverBindings&,dx9::VertexRuntime&,
    dx9::PixelRuntime&,dx9::StateBlockRuntime&,void* errorContext,
    const char* (*lastError)(void*));
} // namespace dagor_native::shaders
