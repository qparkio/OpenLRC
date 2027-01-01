#pragma once
#include "gui/GuiQuadPrimitives.h"
#include "GameProcessMovies.h"
#include "GameGuiPictureCatalog.h"
#include "gui/StdGuiSimpleTextVisualLua.h"
#include "gui/GuiTextSizeLua.h"
#include "gui/GuiGlyphDrawing.h"
#include "gui/GuiClippingTransforms.h"
#include "gui/WidgetLayoutNode.h"
#include "gui/ScreenLogRenderer.h"
#include <memory>

namespace lrc::game {
// Host presentation of the original GUI glyphs, atlas pictures and geometry.
// Fonts, measurement, Lua visuals and the frame receiver borrow this owner.
class GameProcessGuiDrawing final {
public:
    struct ImageReloadResult { std::uint32_t reloaded=0, resized=0, failed=0; };
    GameProcessGuiDrawing(GameProcessFoundation&,GameProcessVideo&,GameProcessMovies&);
    ~GameProcessGuiDrawing();
    void Activate();
    void Shutdown();
    void LoadFonts(const char* path);
    gui::GuiTextFontState Fonts() noexcept;
    gui::GuiSimpleTextLuaContext& Text() noexcept;
    gui::GuiTextSizeLuaContext& TextSize() noexcept;
    gui::GuiPictureResources& Pictures() noexcept;
    gui::GuiPictureDrawing& PicturesDrawing() noexcept;
    gui::GuiRendererParameters Parameters() noexcept;
    gui::WidgetLayoutContext& Layout() noexcept;
    gui::ScreenLogDrawBindings& Drawing() noexcept;
    gui::GuiTextDrawingState& TextDrawing() noexcept;
    gui::GuiTextDrawingBindings& TextBindings() noexcept;
    gui::GuiTextMeasurementState Measurement() noexcept;
    gui::GuiClipStackState Clips() noexcept;
    gui::GuiClipStackBindings& ClipBindings() noexcept;
    gui::GuiDrawState DrawGlobals() noexcept;
    gui::GuiQuadPrimitiveState QuadPrimitives() noexcept;
    void Begin(std::int32_t width,std::int32_t height);
    void End();
    void DrawBox(const gui::WidgetGeometryRectangle&,std::uint32_t color,
        std::uint32_t border,float thickness);
    void DrawGraph(const gui::WidgetGeometryRectangle&, const gui::GuiGraph&);
    void DrawMovie(dagor_native::dx9::Texture2DRecord*,const gui::WidgetGeometryRectangle&);
    void DrawTextureQuad(dagor_native::dx9::Texture2DRecord*,float left,float top,float right,float bottom,
        float baseU,float baseV,float axisXU,float axisXV,float axisYU,float axisYV);
    void BeforeReset();
    void AfterReset();
    ImageReloadResult ReloadFileImages();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
