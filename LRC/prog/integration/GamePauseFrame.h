#pragma once
#include "GameAudioScene.h"
#include <stdexcept>

namespace lrc::game::pause_frame {
namespace dx9 = dagor_native::dx9;
using Modules = ScoreNativeTable<NativeGameRenderModule*>;

inline void toggleDrawing(Modules& modules, bool enabled) {
    for (int i = 0; i < modules.count; ++i) {
        auto* module = modules.entries[i];
        if (!module) continue;
        if (enabled) module->flags |= 2;
        else module->flags &= ~2u;
    }
}

inline void suspend(NativeGameAudioSceneState& state, NativeGameRenderModules& modules) {
    auto& overlay = state.overlay.module;
    RegisterGameRenderModule(modules, &overlay);
    for (int i = 0; i < modules.entries.count; ++i) {
        auto* module = modules.entries.entries[i];
        if (!module || module == &overlay) continue;
        if (module->flags & 1) {
            state.updating.append(module);
            module->flags &= ~1u;
        }
        if (module->flags & 2) {
            state.drawing.append(module);
            module->flags &= ~2u;
        }
    }
}

inline void resume(Modules& modules, unsigned mask) {
    for (int i = 0; i < modules.count; ++i)
        if (auto* module = modules.entries[i]) module->flags |= mask;
    modules.release();
}

template<class Capture>
void refresh(NativeGameAudioSceneState& state, Capture capture) {
    if (!state.paused) return;
    auto& overlay = state.overlay;
    toggleDrawing(state.drawing, true);
    overlay.module.flags &= ~2u;
    struct Restore {
        NativeGameAudioSceneState& state;
        ~Restore() {
            state.overlay.module.flags |= 2;
            toggleDrawing(state.drawing, false);
        }
    } restore{state};
    capture(overlay);
}

template<class TextureMethods, class Render>
void capture(NativePauseOverlay& overlay, dx9::InitializingDriver* driver, const TextureMethods& textures,
    const dx9::AffineTransform& view, const dx9::AffineTransform& world, Render render) {
    const auto& api = dx9::Methods(*driver);
    auto* capabilities = api.GetDriverCapabilities(driver);
    dx9::SavedRenderTarget saved{};
    api.SaveRenderTarget(driver, &saved);
    std::uint32_t width = 0, height = 0;
    api.GetRenderTargetSize(driver, &width, &height);
    const auto flags = (capabilities->flags2 & 0x40 ? 0x2000u : 0u) | 0x1036u;
    auto* texture = api.CreateTextureImage(driver, nullptr, width, height, flags, 1);
    if (!texture) throw std::runtime_error("Unable to create the pause render target");
    bool bound = false, drawing = false;
    dx9::TextureLevelInfo info{};
    try {
        textures.SetAddress(texture, 3);
        if (!textures.GetLevelInfo(texture, &info, 0) || !info.width || !info.height)
            throw std::runtime_error("Unable to read the pause render target dimensions");
        if (!api.SetPrimaryTextureRenderTarget(driver, texture, 0, 1))
            throw std::runtime_error("Unable to bind the pause render target");
        bound = true;
        const bool begun = api.BeginScene(driver) != 0;
        drawing = true;
        if (begun) {
            api.ClearViewport(driver, 1, 0, 1, 0);
            api.SetAffineTransform(driver, 2, &view);
            api.SetAffineTransform(driver, 0x100, &world);
            float x, y, nearPlane, farPlane;
            api.GetPerspective(driver, &x, &y, &nearPlane, &farPlane);
            api.SetPerspective(driver, x, y, nearPlane, farPlane);
            render();
        } else api.ClearViewport(driver, 1, 0x141428, 1, 0);
        drawing = false;
        api.EndScene(driver);
        api.ApplySavedRenderTarget(driver, &saved);
    } catch (...) {
        if (drawing) api.EndScene(driver);
        if (bound) api.ApplySavedRenderTarget(driver, &saved);
        textures.Release(texture);
        throw;
    }
    overlay.texture = texture;
    overlay.width = info.width;
    overlay.height = info.height;
}

template<class Begin, class Quad>
void draw(NativePauseOverlay* overlay, dx9::InitializingDriver* driver, Begin begin, Quad quad) {
    if (!overlay->texture || !overlay->width || !overlay->height) return;
    const auto& api = dx9::Methods(*driver);
    dx9::MatrixTransform view, world;
    api.GetMatrixTransform(driver, 2, &view);
    api.GetMatrixTransform(driver, 0x100, &world);
    begin();
    api.EnableAlphaBlend(driver, 0);
    quad(overlay->texture, 0.5f / overlay->width, 0.5f / overlay->height);
    api.EnableAlphaBlend(driver, 1);
    api.SetMatrixTransform(driver, 2, &view);
    api.SetMatrixTransform(driver, 0x100, &world);
}
} // namespace lrc::game::pause_frame
