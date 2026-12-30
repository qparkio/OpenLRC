#include "GameDebugDrawing.h"
#include "game/ScoreAffineTransform.h"
#include "include/native_dx9_driver_dispatch.h"
#include "game/GameAIDebug.h"
#include "GameProcessVideo.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <cstring>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
GameDebugDrawingServices* active;
}
GameDebugDrawingServices::GameDebugDrawingServices(std::uint8_t& swapRedBlue,
    dx9::DebugRendererResources& resources) noexcept : state{swapRedBlue}, resources(resources) {}
GameDebugDrawingServices::~GameDebugDrawingServices() { Deactivate(); }
void GameDebugDrawingServices::Activate() {
    if (active && active != this) throw std::logic_error("Game debug drawing is already active");
    active = this;
}
void GameDebugDrawingServices::Deactivate() noexcept {
    if (active == this) active = nullptr;
    state.lines.clear();
    state.lineFrame = 0;
}
GameDebugDrawingServices& GameDebugDrawingServices::Required() {
    if (active) return *active;
    static std::uint8_t swapRedBlue = 0;
    static GameDebugDrawingServices fallback(swapRedBlue, GameProcessVideo::Required().DebugResources());
    return fallback;
}

namespace {
std::uint32_t vertexColor(std::uint32_t color, bool swap) {
    if (!swap) return color;
    return (color & 0xff00ff00u) | ((color & 0xff) << 16) | ((color >> 16) & 0xff);
}

void useLineFactor(dx9::InitializingDriver* driver) {
    const auto& api = dx9::Methods(*driver);
    api.SetTextureColorOperation(driver, 0, 2);
    api.SetTextureColorArgument1(driver, 0, 3);
    api.SetTextureAlphaOperation(driver, 0, 2);
    api.SetTextureAlphaArgument1(driver, 0, 3);
    api.SetTextureColorOperation(driver, 1, 1);
}

void drawLineStrip(const NativeScoreVector* points, int count, std::uint32_t color) {
    if (!points || count < 2) return;
    auto* driver = GameDebugDrawingServices::Required().resources.images.driver;
    if (!driver) return;
    const auto& api = dx9::Methods(*driver);
    api.SetFixedVertexFormat(driver, 2);
    api.SetTextureFactor(driver, color);
    useLineFactor(driver);
    api.EnableAlphaBlend(driver, 0);
    api.EnableAlphaTest(driver, 0);
    api.DrawUP(driver, 3, count - 1, points, sizeof(*points));
}

std::int32_t remainingFrames(const NativeDebugQueuedLine& line, std::uint32_t now) {
    return static_cast<std::int32_t>(std::uint32_t(line.frame) - now + 10u);
}

void drawFadingLine(dx9::InitializingDriver* driver, const NativeDebugQueuedLine& line,
                    std::uint32_t color, std::uint32_t now) {
    const auto remaining = static_cast<std::uint32_t>(remainingFrames(line, now));
    const auto alpha = static_cast<std::int32_t>((color >> 24) * remaining * remaining) / 100;
    const auto& api = dx9::Methods(*driver);
    api.SetTextureFactor(driver, (color & 0xffffffu) | (std::uint32_t(alpha) << 24));
    static_assert(offsetof(NativeDebugQueuedLine, second) == sizeof(NativeScoreVector));
    api.DrawUP(driver, 3, 1, &line.first, sizeof(line.first));
}
}

void DrawGameDebugGeometry() {
    auto& drawing = GameDebugDrawingServices::Required();
    auto& state = drawing.state;
    auto& lines = state.lines;
    auto* driver = drawing.resources.images.driver;
    if (lines.empty() || !driver) return;
    const auto& api = dx9::Methods(*driver);
    api.SetFixedVertexFormat(driver, 2);
    useLineFactor(driver);
    api.EnableAlphaTest(driver, 0);
    api.SetAlphaBlend(driver, 5, 6);
    api.EnableDepth(driver, 1);
    api.EnableDepthWrite(driver, 0);
    // Faint blue behind geometry, then the original color on the visible part.
    api.SetDepthFunction(driver, 5);
    lines.erase(std::remove_if(lines.begin(), lines.end(), [&](const NativeDebugQueuedLine& line) {
        return remainingFrames(line, state.lineFrame) <= 0;
    }), lines.end());
    for (const auto& line : lines) drawFadingLine(driver, line, 0x200000ffu, state.lineFrame);
    api.SetDepthFunction(driver, 4);
    for (const auto& line : lines) drawFadingLine(driver, line, line.color, state.lineFrame);
    ++state.lineFrame;
    api.EnableAlphaBlend(driver, 0);
    api.EnableDepthWrite(driver, 1);
}

void __fastcall EngineDrawDebugPolyline0067f820(const NativeScoreVector* points,
                                                std::int32_t count, std::uint32_t color) {
    drawLineStrip(points, count, color);
}

void __fastcall DrawAIPlannerPolyline(const NativeScoreVector* points, std::int32_t count,
                                      std::uint32_t color) {
    drawLineStrip(points, count, color);
}

void __stdcall EngineDrawDebugLine0067f8e8(float x0, float y0, float z0,
                                           float x1, float y1, float z1, std::uint32_t color) {
    const NativeScoreVector points[] = {{x0, y0, z0}, {x1, y1, z1}};
    drawLineStrip(points, 2, color);
}

void __fastcall EngineDrawDebugBox0067f288(const NativeScoreBoundingBox* box, void*, std::uint32_t color) {
    if (!box) return;
    const auto& lo = box->minimum;
    const auto& hi = box->maximum;
    if (lo.x > hi.x || lo.y > hi.y || lo.z > hi.z) return;
    auto& drawing = GameDebugDrawingServices::Required();
    auto* driver = drawing.resources.images.driver;
    if (!driver) return;
    color = vertexColor(color, drawing.state.swapRedBlue != 0);
    NativeDebugColoredVertex vertices[8];
    // Bit 0 selects X, bit 1 Y and bit 2 Z. Each edge changes exactly one bit.
    for (unsigned i = 0; i < 8; ++i)
        vertices[i] = {{i & 1 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 4 ? hi.z : lo.z}, color};
    static constexpr std::uint16_t edges[] = {
        0,1, 1,3, 3,2, 2,0,
        0,4, 1,5, 3,7, 2,6,
        4,5, 5,7, 7,6, 6,4
    };
    const auto& api = dx9::Methods(*driver);
    api.BindVertexDeclaration(driver, drawing.resources.coloredDeclaration);
    api.SetTextureColorOperation(driver, 0, 1);
    api.DrawIndexedUP(driver, 2, 0, 8, 12, edges, vertices, sizeof(vertices[0]));
}

void __fastcall EngineDrawDebugSphere0067f3fc(const NativeScoreVector* center, void*, float radius,
                                             std::uint32_t color) {
    if (!center || !(radius >= 0)) return;
    auto& drawing = GameDebugDrawingServices::Required();
    auto* driver = drawing.resources.images.driver;
    if (!driver) return;
    const auto& api = dx9::Methods(*driver);
    api.SetFixedVertexFormat(driver, 2);
    api.SetTextureFactor(driver, vertexColor(color, drawing.state.swapRedBlue != 0));
    api.SetTextureColorOperation(driver, 0, 3);
    api.SetTextureColorArgument2(driver, 0, 3);
    api.SetTextureAlphaOperation(driver, 0, 3);
    api.SetTextureAlphaArgument2(driver, 0, 3);
    api.SetTextureColorOperation(driver, 1, 1);
    api.SetAlphaBlend(driver, 2, 6);
    api.EnableAlphaTest(driver, 0);

    constexpr int segments = 24;
    constexpr float step = 0.2617993950843811f;
    using Axis = float NativeScoreVector::*;
    constexpr Axis x = &NativeScoreVector::x, y = &NativeScoreVector::y, z = &NativeScoreVector::z;
    NativeScoreVector points[segments+1];
    const auto circle = [&](Axis a, Axis b) {
        double angle = 0;
        for (auto& point : points) {
            point = *center;
            const double cosine = std::cos(angle), sine = std::sin(angle);
            // At a quadrant boundary scale the distance from the extremum
            // before subtracting it. Rounding the cosine first loses a bit.
            const auto component = [&](double v, double complement) {
                if (std::abs(v) < 0.999999) return radius * v;
                const double halfSine = complement / (1.0 + std::abs(v));
                return std::copysign(radius - (radius * complement) * halfSine, v);
            };
            point.*a = float(center->*a + component(cosine, sine));
            point.*b = float(center->*b + component(sine, cosine));
            angle += step;
        }
        api.DrawUP(driver, 3, segments, points, sizeof(points[0]));
    };
    circle(x, z);
    circle(y, z);
    circle(x, y);
    for (const auto axis : {x, y, z}) {
        points[0] = points[1] = *center;
        points[0].*axis -= radius;
        points[1].*axis += radius;
        api.DrawUP(driver, 3, 1, points, sizeof(points[0]));
    }
}

namespace {
void drawDebugBillboard(GameDebugDrawingServices& drawing, unsigned face,
                        float x, float y, float z, float radius, std::uint32_t color) {
    auto& state = drawing.state;
    auto& resources = drawing.resources;
    auto* driver = resources.images.driver;
    if (!driver) return;
    const auto& api = dx9::Methods(*driver);
    dx9::AffineTransform view{};
    api.GetWorldView(driver, &view);
    NativeScoreTransform transform;
    static_assert(sizeof(transform.columns) == sizeof(view.value));
    std::memcpy(transform.columns, view.value, sizeof(view.value));
    const auto inverse = inverseAxes(transform);
    color = vertexColor(color, state.swapRedBlue != 0);

    // Inverse view X and Y span the facing quad. The native strip starts at
    // bottom left and alternates vertically. The right axis is stored first.
    const double center[] = {x, y, z};
    NativeDebugBillboardVertex quad[4];
    for (unsigned i = 0; i < 4; ++i) {
        const bool right = (i & 2) != 0, top = (i & 1) != 0;
        auto component = [&](int j) {
            const float dx = float(float(inverse[j]) * double(radius));
            double dy = float(inverse[j + 3]) * double(radius);
            if (i == 1 && j == 2) dy = float(dy);
            return float((center[j] + (right ? dx : -dx)) + (top ? dy : -dy));
        };
        quad[i] = {{component(0), component(1), component(2)}, color,
                   right ? 1.f : 0.f, top ? 0.f : 1.f};
    }
    api.BindVertexDeclaration(driver, resources.texturedDeclaration);
    api.BindTexture(driver, 0, resources.faces[face < 4 ? face : 0]);
    api.SetAlphaTest(driver, 5, 0);
    api.SetAlphaBlend(driver, 2, 6);
    api.SetTextureColorOperation(driver, 0, 4);
    api.SetTextureColorArgument1(driver, 0, 2);
    api.SetTextureColorArgument2(driver, 0, 0);
    api.SetTextureAlphaOperation(driver, 0, 4);
    api.SetTextureAlphaArgument1(driver, 0, 2);
    api.SetTextureAlphaArgument2(driver, 0, 0);
    api.SetTextureColorOperation(driver, 1, 1);
    api.SetTextureCoordinateIndex(driver, 0, 0);
    api.SetTextureTransformFlags(driver, 0, 0);
    api.EnableLighting(driver, 0);
    api.DrawUP(driver, 5, 2, quad, sizeof(quad[0]));
}
} // namespace
void EngineDrawDebugSphere0067eb70(float x, float y, float z, float radius,
    std::uint32_t color) {
    drawDebugBillboard(GameDebugDrawingServices::Required(), 0, x, y, z, radius, color);
}
void InitializeGameDebugRenderer() {
    dx9::InitializeDebugRenderer(GameDebugDrawingServices::Required().resources);
}
void ShutdownGameDebugRenderer() {
    auto& drawing = GameDebugDrawingServices::Required();
    drawing.state.lines.clear();
    drawing.state.lineFrame = 0;
    dx9::ShutdownDebugRenderer(drawing.resources);
}
}
