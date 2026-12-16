#pragma once
#include "gui/GuiQuadPrimitives.h"
#include "gui/GuiClippingTransforms.h"

namespace lrc::game {
// All storage is borrowed from the same renderer used by Engine text/widgets.
// The extra points are actual globals, not a second copy of its draw state.
class GameGuiDrawPrimitivesServices {
public:
    GameGuiDrawPrimitivesServices(gui::GuiQuadPrimitiveState,
        const gui::GuiTextDrawingBindings&, gui::GuiTextPoint& translation,
        gui::GuiTextPoint& unitTextureCoordinate);
    ~GameGuiDrawPrimitivesServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiDrawPrimitivesServices& Required();
    gui::GuiQuadPrimitiveState state;
    const gui::GuiTextDrawingBindings& drawing;
    gui::GuiTextPoint& translation; //00933ab0/ab4
    gui::GuiTextPoint& unitTextureCoordinate; //00933af8/afc
};
void __fastcall DrawGameGuiTexturedRectangle(const gui::GuiTextPoint* firstUV,
    const gui::GuiTextPoint* lastUV, float left, float top, float right,
    float bottom); //005ce0cc,RET10
void __stdcall DrawGameGuiThickLine(float firstX, float firstY, float lastX,
    float lastY, float thickness); //005ce68c,RET14
void __fastcall DrawGameGuiQuad(const gui::GuiTextPoint* first,
    const gui::GuiTextPoint* second, const gui::GuiTextPoint* third,
    const gui::GuiTextPoint* fourth, const gui::GuiTextPoint* firstUV,
    const gui::GuiTextPoint* secondUV, const gui::GuiTextPoint* thirdUV,
    const gui::GuiTextPoint* fourthUV); //005ce858,RET18
}
