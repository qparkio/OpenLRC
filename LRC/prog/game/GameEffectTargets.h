#pragma once
#include "postfx.h"
#include "integration/GameShaderMaterialBridge.h"
#include "include/native_dx9_texture_dispatch.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game::effect {
namespace dx9 = dagor_native::dx9;
namespace shaders = dagor_native::shaders;
using Texture = dx9::Texture2DRecord;
inline GamePostFXServices& host() {
    return GamePostFXServices::Required();
}
inline dx9::InitializingDriver* driver() {
    return host().state.driver;
}
inline const dx9::DriverMethods& api() {
    return dx9::Methods(*driver());
}
inline int shaderName(const char* name) {
    return shaders::FindMaterialShaderName(host().names, name);
}
inline auto& globals() {
    return GameShaderMaterialServices::Required().globals;
}
inline shaders::MaterialStaticValue vector(float x, float y, float z, float w) {
    shaders::MaterialStaticValue v;
    const float data[] = {x, y, z, w};
    static_assert(sizeof(data) == sizeof(v.words));
    std::memcpy(v.words.data(), data, sizeof(data));
    return v;
}
inline void setVector(int name, float x, float y, float z, float w) {
    const auto value = vector(x, y, z, w);
    shaders::SetShaderGlobalVector(globals(), name, value.words.data());
}
inline void setReal(int name, float value) {
    shaders::SetShaderGlobalReal(globals(), name, value);
}
inline void setInteger(int name, int value) {
    shaders::SetShaderGlobalInteger(globals(), name, value);
}
inline void setTexture(int name, int id) {
    shaders::SetShaderGlobalTexture(globals(), name, id);
}
inline void check(bool ok, const char* file, int line) {
    if (ok) return;
    auto& d = host().foundation.Diagnostics();
    d.SetContext(file, line);
    d.FatalImmediate("Driver3d error:\n%s", api().GetDriverDiagnostic(driver()));
    throw std::runtime_error("Effect render target failed");
}
inline const dx9::TextureCommonMethods& textureMethods(const Texture* texture) {
    return *static_cast<const dx9::TextureCommonMethods*>(texture->methods);
}
inline int registerTarget(const char* name, Texture* texture) {
    return resources::RegisterManagedTexture(host().textures, name,
                                             reinterpret_cast<resources::RawTexture>(texture));
}
inline void releaseTarget(Texture*& texture, int& id) {
    if (texture) texture->methods->Release(texture);
    texture = nullptr;
    if (id >= 0) resources::UnregisterManagedTexture(host().textures, id);
    id = -1;
}
inline void setTarget(Texture* texture, bool depth, const char* file, int line) {
    check(api().SetPrimaryTextureRenderTarget(driver(), texture, 0, depth) != 0, file, line);
}
inline void targetViewport() {
    std::uint32_t width = 0, height = 0;
    api().GetRenderTargetSize(driver(), &width, &height);
    api().SetViewport(driver(), 0, 0, width, height, 0, 1);
}
} // namespace lrc::game::effect
