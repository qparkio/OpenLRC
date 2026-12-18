#include "GameDebugDrawing.h"
#include "game/ScoreAffineTransform.h"
#include "include/native_dx9_driver_dispatch.h"
#include "game/GameAIDebug.h"
#include "GameProcessVideo.h"
#include "GameFoundationBridge.h"
#include "LrcLog.h"
#include <stdexcept>
#include <cstring>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
GameDebugDrawingServices* active;
dx9::InitializingDriver** debugDriverCell;
std::uint8_t* debugSwapCell;
std::uint8_t* debugWireInitializedCell;
NativeScoreVector* debugWireBase;
std::uint8_t* debugBoxInitializedCell;
NativeDebugColoredVertex* debugBoxBase;
std::uint16_t* debugBoxIndicesBase;
std::int32_t* debugColoredDeclarationCell;
std::int32_t* debugLineCountCell;
NativeDebugQueuedLine** debugLineDataCell;
std::uint32_t* debugLineFrameCell;
void* __cdecl debugMoveMemory(void* target,const void* source,std::uint32_t bytes) {
    return std::memmove(target,source,bytes);
}
void requireDebugDrawing() { (void)GameDebugDrawingServices::Required(); }
#include "GameDebugDrawingMath.inc"
}
GameDebugDrawingServices::GameDebugDrawingServices(NativeGameDebugDrawingState state,
    dx9::DebugRendererResources& resources) noexcept : state(state), resources(resources) {}
GameDebugDrawingServices::~GameDebugDrawingServices() { Deactivate(); }
void GameDebugDrawingServices::Activate() {
    if (active && active != this) throw std::logic_error("Game debug drawing is already active");
    active = this;
    debugDriverCell = &resources.images.driver;
    debugSwapCell = &state.swapRedBlue;
    debugWireInitializedCell = &state.wireSphereInitialized;
    debugWireBase = state.wirePoints;
    debugBoxInitializedCell = &state.boxInitialized;
    debugBoxBase = state.boxVertices;
    debugBoxIndicesBase = state.boxIndices;
    debugColoredDeclarationCell = &resources.coloredDeclaration;
    debugLineCountCell=&state.lines.count;
    debugLineDataCell=&state.lines.entries;
    debugLineFrameCell=&state.lineFrame;
}
void GameDebugDrawingServices::Deactivate() noexcept {
    if (active == this) {
        active = nullptr;
        debugDriverCell = nullptr;
        debugSwapCell = nullptr;
        debugWireInitializedCell = nullptr;
        debugWireBase = nullptr;
        debugBoxInitializedCell = nullptr;
        debugBoxBase = nullptr;
        debugBoxIndicesBase = nullptr;
        debugColoredDeclarationCell = nullptr;
        debugLineCountCell=nullptr;
        debugLineDataCell=nullptr;
        debugLineFrameCell=nullptr;
    }
}
GameDebugDrawingServices& GameDebugDrawingServices::Required() {
    if (!active) {
        LrcLog("[DEBUG_DRAWING] GameDebugDrawingServices::Required() fallback lazy initialization\n");
        static std::uint8_t s_swapRedBlue = 0;
        static std::uint8_t s_billboardInitialized = 0;
        static std::uint8_t s_wireSphereInitialized = 0;
        static NativeDebugBillboardVertex s_billboard[4]{};
        static NativeScoreVector s_wirePoints[25]{};
        static std::uint8_t s_boxInitialized = 0;
        static NativeDebugColoredVertex s_boxVertices[8]{};
        static std::uint16_t s_boxIndices[24] = {
            0, 1, 1, 2, 2, 3, 3, 0,
            4, 5, 5, 6, 6, 7, 7, 4,
            0, 4, 1, 5, 2, 6, 3, 7
        };
        static ScoreNativeTable<NativeDebugQueuedLine> s_lines{};
        s_lines.initialize(GameFoundationBridge::Required().ScoreAllocator());
        static std::uint32_t s_lineFrame = 0;

        static NativeGameDebugDrawingState s_state{
            s_swapRedBlue,
            s_billboardInitialized,
            s_wireSphereInitialized,
            s_billboard,
            s_wirePoints,
            s_boxInitialized,
            s_boxVertices,
            s_boxIndices,
            s_lines,
            s_lineFrame
        };

        static GameDebugDrawingServices s_fallback(s_state, GameProcessVideo::Required().DebugResources());
        s_fallback.Activate();
    }
    return *active;
}
__declspec(naked) void DrawGameDebugGeometry() {
    __asm {
        call requireDebugDrawing
        jmp nativeQueuedDebugLines
    }
}
__declspec(naked) void __fastcall EngineDrawDebugPolyline0067f820(const NativeScoreVector*,
    std::int32_t, std::uint32_t) {
    __asm {
        push ecx
        push edx
        call requireDebugDrawing
        pop edx
        pop ecx
        jmp nativeDebugPolyline
    }
}
__declspec(naked) void __fastcall DrawAIPlannerPolyline(const NativeScoreVector*,
    std::int32_t, std::uint32_t) {
    __asm { jmp EngineDrawDebugPolyline0067f820 }
}
__declspec(naked) void __fastcall EngineDrawDebugSphere0067f3fc(const NativeScoreVector*,
    void*, float, std::uint32_t) {
    __asm {
        push ecx
        push edx
        call requireDebugDrawing
        pop edx
        pop ecx
        jmp nativeDebugWireSphere
    }
}
__declspec(naked) void __stdcall EngineDrawDebugLine0067f8e8(float, float, float, float,
    float, float, std::uint32_t) {
    __asm {
        call requireDebugDrawing
        jmp nativeDebugLine
    }
}
__declspec(naked) void __fastcall EngineDrawDebugBox0067f288(const NativeScoreBoundingBox*,
    void*,std::uint32_t) {
    __asm {
        push ecx
        push edx
        call requireDebugDrawing
        pop edx
        pop ecx
        jmp nativeDebugBox
    }
}
namespace {
void drawDebugBillboard(GameDebugDrawingServices& drawing, unsigned face,
                        float x, float y, float z, float radius, std::uint32_t color) {
    auto& state = drawing.state;
    auto& resources = drawing.resources;
    auto* driver = resources.images.driver;
    const auto& api = dx9::Methods(*driver);
    dx9::AffineTransform view{};
    api.GetWorldView(driver, &view);
    NativeScoreTransform transform;
    static_assert(sizeof(transform.columns) == sizeof(view.value));
    std::memcpy(transform.columns, view.value, sizeof(view.value));
    const auto inverse = inverseAxes(transform);
    if (state.swapRedBlue)
        color = (color & 0xff00ff00u) | ((color & 0xff) << 16) | ((color >> 16) & 0xff);

    // Inverse view X and Y span the facing quad. The native strip starts at
    // bottom left and alternates vertically. The right axis is stored first.
    const double center[] = {x, y, z};
    auto& quad = state.billboard;
    state.billboardInitialized |= 1;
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
    dx9::ShutdownDebugRenderer(GameDebugDrawingServices::Required().resources);
}
}
