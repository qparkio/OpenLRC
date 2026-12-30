#include "GameGuiDrawPrimitives.h"
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace lrc::game {
namespace {
GameGuiDrawPrimitivesServices* activeGuiPrimitives = nullptr;
}
GameGuiDrawPrimitivesServices::GameGuiDrawPrimitivesServices(gui::GuiQuadPrimitiveState state,
    const gui::GuiTextDrawingBindings& drawing, gui::GuiTextPoint& translation,
    gui::GuiTextPoint& unitTextureCoordinate)
    : state(state), drawing(drawing), translation(translation),
      unitTextureCoordinate(unitTextureCoordinate) {
    if (!drawing.submit) throw std::invalid_argument("GUI primitives require the actual renderer submission");
}
GameGuiDrawPrimitivesServices::~GameGuiDrawPrimitivesServices() { Deactivate(); }
void GameGuiDrawPrimitivesServices::Activate() {
    if (activeGuiPrimitives && activeGuiPrimitives != this)
        throw std::logic_error("GUI primitives already composed");
    activeGuiPrimitives = this;
}
void GameGuiDrawPrimitivesServices::Deactivate() noexcept {
    if (activeGuiPrimitives == this) activeGuiPrimitives = nullptr;
}
GameGuiDrawPrimitivesServices& GameGuiDrawPrimitivesServices::Required() {
    if (!activeGuiPrimitives) throw std::logic_error("GUI primitives are not composed");
    return *activeGuiPrimitives;
}
void __fastcall DrawGameGuiTexturedRectangle(const gui::GuiTextPoint* firstUV,
    const gui::GuiTextPoint* lastUV, float left, float top, float right, float bottom) {
    auto& service = GameGuiDrawPrimitivesServices::Required();
    auto& s = service.state;
    if (s.draw.textureIndex == -1) {
        gui::DrawGuiRectangle(s, service.drawing, left, top, right, bottom);
        return;
    }
    // Flipping a rectangle must flip the corresponding texture axis too.
    auto uv0 = *firstUV;
    auto uv1 = *lastUV;
    double x0 = double(left) + service.translation.x;
    double y0 = double(top) + service.translation.y;
    double x1 = double(right) + service.translation.x;
    double y1 = double(bottom) + service.translation.y;
    if (x0 > x1) {
        std::swap(x0, x1);
        std::memcpy(&s.swapScratch, &uv0.x, sizeof(float));
        std::swap(uv0.x, uv1.x);
    }
    if (y0 > y1) {
        std::swap(y0, y1);
        std::memcpy(&s.swapScratch, &uv0.y, sizeof(float));
        std::swap(uv0.y, uv1.y);
    }
    if (!(x1 >= s.clip.left && y1 >= s.clip.top) ||
        float(x0) > s.clip.right || y0 > s.clip.bottom) return;

    const auto color = s.draw.color;
    s.quad[0] = {float(x0), float(y0), color, uv0.x, uv0.y};
    s.quad[1] = {float(x0), float(y1), color, uv0.x, uv1.y};
    s.quad[2] = {float(x1), float(y1), color, uv1.x, uv1.y};
    s.quad[3] = {float(x1), float(y0), color, uv1.x, uv0.y};
    gui::SubmitGuiQuad(s, service.drawing);
}

void __stdcall DrawGameGuiThickLine(float firstX, float firstY, float lastX,
    float lastY, float thickness) {
    if (!thickness || std::isnan(thickness)) return;
    auto& service = GameGuiDrawPrimitivesServices::Required();
    auto& s = service.state;
    const float half = thickness * 0.5f;
    if (firstX == lastX) {
        gui::DrawGuiRectangle(s, service.drawing, firstX - half, firstY, firstX + half, lastY);
        return;
    }
    if (firstY == lastY) {
        gui::DrawGuiRectangle(s, service.drawing, firstX, firstY - half, lastX, firstY + half);
        return;
    }
    if (s.draw.textureIndex != -1) {
        s.draw.textureNeedsBlending = 0;
        s.draw.textureIndex = -1;
        gui::UpdateGuiBlendMode(s.draw);
    }
    const double dx = double(lastX) - firstX;
    const double dy = double(lastY) - firstY;
    const double length = std::sqrt(dx * dx + dy * dy);
    const double nx = length > 0 ? -dy / length * half : 0;
    const double ny = length > 0 ? dx / length * half : 0;
    const gui::GuiTextPoint a{float(firstX - nx), float(firstY - ny)};
    const gui::GuiTextPoint b{float(lastX - nx), float(lastY - ny)};
    const gui::GuiTextPoint c{float(lastX + nx), float(lastY + ny)};
    const gui::GuiTextPoint d{float(firstX + nx), float(firstY + ny)};
    const gui::GuiTextPoint uv01{0, 1}, uv10{1, 0};
    DrawGameGuiQuad(&a, &b, &c, &d, &s.reference, &uv01, &service.unitTextureCoordinate, &uv10);
}

void __fastcall DrawGameGuiQuad(const gui::GuiTextPoint* first, const gui::GuiTextPoint* second,
    const gui::GuiTextPoint* third, const gui::GuiTextPoint* fourth,
    const gui::GuiTextPoint* firstUV, const gui::GuiTextPoint* secondUV,
    const gui::GuiTextPoint* thirdUV, const gui::GuiTextPoint* fourthUV) {
    auto& gui = GameGuiDrawPrimitivesServices::Required();
    // The visibility test uses the supplied coordinates before translation.
    if (!lrc::gui::GuiQuadBoundsOverlap(gui.state.clip, *first, *second, *third, *fourth))
        return;
    const lrc::gui::GuiTextPoint* points[] = {first, second, third, fourth};
    const lrc::gui::GuiTextPoint* uv[] = {firstUV, secondUV, thirdUV, fourthUV};
    for (int i = 0; i < 4; ++i) {
        gui.state.quad[i] = {gui.translation.x + points[i]->x, gui.translation.y + points[i]->y,
            gui.state.draw.color, uv[i]->x, uv[i]->y};
    }
    lrc::gui::SubmitGuiQuad(gui.state, gui.drawing);
}
}
