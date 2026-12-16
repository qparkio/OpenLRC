#include "GameDebugDrawing.h"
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
std::uint8_t* debugBillboardInitializedCell;
std::uint8_t* debugWireInitializedCell;
NativeDebugBillboardVertex* debugBillboardBase;
NativeScoreVector* debugWireBase;
dx9::Texture2DRecord** debugTexturesBase;
std::int32_t* debugDeclarationCell;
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
    debugBillboardInitializedCell = &state.billboardInitialized;
    debugWireInitializedCell = &state.wireSphereInitialized;
    debugBillboardBase = state.billboard;
    debugWireBase = state.wirePoints;
    debugTexturesBase = resources.faces;
    debugDeclarationCell = &resources.texturedDeclaration;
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
        debugBillboardInitializedCell = nullptr;
        debugWireInitializedCell = nullptr;
        debugBillboardBase = nullptr;
        debugWireBase = nullptr;
        debugTexturesBase = nullptr;
        debugDeclarationCell = nullptr;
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
void EngineDrawDebugSphere0067eb70(float x, float y, float z, float radius,
    std::uint32_t color) {
    (void)GameDebugDrawingServices::Required();
    nativeDebugBillboard(0, nullptr, x, y, z, radius, color);
}
void InitializeGameDebugRenderer() {
    dx9::InitializeDebugRenderer(GameDebugDrawingServices::Required().resources);
}
void ShutdownGameDebugRenderer() {
    dx9::ShutdownDebugRenderer(GameDebugDrawingServices::Required().resources);
}
}
