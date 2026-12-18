#pragma once
#include "integration/GameState.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_shader_matrices.h"

namespace {
// The race table has a native allocator, unlike the host registry. The scalar
// and vector setters only need the live rows and never change their capacity.
dagor_native::shaders::ShaderGlobalRuntime raceShaderParameters() {
    namespace sh = dagor_native::shaders;
    static_assert(sizeof(sh::ShaderGlobalVariable) == 0x28);
    sh::ShaderGlobalRuntime view{};
    view.variables.capacity = raceDialogs.get<int, 0x1830>();
    view.variables.count = raceDialogs.get<int, 0x1834>();
    view.variables.entries = raceDialogs.get<sh::ShaderGlobalVariable*, 0x1838>();
    return view;
}
unsigned __fastcall setRaceShaderVector(int id, const std::uint32_t* values) {
    auto params = raceShaderParameters();
    return dagor_native::shaders::SetShaderGlobalVector(params, id, values);
}
unsigned __fastcall setRaceShaderReal(int id, void*, float value) {
    auto params = raceShaderParameters();
    return dagor_native::shaders::SetShaderGlobalReal(params, id, value);
}

void __fastcall setRaceWorldTransform(const dagor_native::shaders::ShaderAffineMatrix* matrix) {
    using Matrix = dagor_native::shaders::ShaderAffineMatrix;
    namespace dx9 = dagor_native::dx9;
    if (!raceShaderFlag) {
        auto* driver = raceEditor.get<dx9::InitializingDriver*, 0x300c>();
        dx9::Methods(*driver).SetAffineTransform(driver, 0x100,
            reinterpret_cast<const dx9::AffineTransform*>(matrix));
        return;
    }
    auto& key = raceDialogs.get<std::uint32_t, 0x17e0>();
    // Only the canonical identity pointer bypasses the matrix cache.
    if (matrix == &raceWorldTransform.get<Matrix, 0xe8>()) {
        key = 0;
    } else {
        key = ++raceDialogs.get<std::uint32_t, 0x17e4>();
        raceDialogs.get<Matrix, 0x17b0>() = *matrix;
    }
}
} // namespace
