#pragma once
#include "game/ScoreGameplayNative.h"
#include "include/renderer_bootstrap.h"
#include <vector>

namespace lrc::game {
struct NativeDebugBillboardVertex {
    NativeScoreVector position;
    std::uint32_t color;
    float u, v;
};
struct NativeDebugColoredVertex { NativeScoreVector position; std::uint32_t color; };
struct NativeDebugQueuedLine {
    NativeScoreVector first,second;
    std::uint32_t color;
    std::int32_t frame;
};
struct NativeGameDebugDrawingState {
    std::uint8_t& swapRedBlue;
    std::vector<NativeDebugQueuedLine> lines{};
    std::uint32_t lineFrame = 0;
};
class GameDebugDrawingServices {
public:
    GameDebugDrawingServices(std::uint8_t& swapRedBlue, dagor_native::dx9::DebugRendererResources&) noexcept;
    ~GameDebugDrawingServices();
    void Activate();
    void Deactivate() noexcept;
    static GameDebugDrawingServices& Required();
    NativeGameDebugDrawingState state;
    dagor_native::dx9::DebugRendererResources& resources; //existing Engine owner
};
void __fastcall EngineDrawDebugPolyline0067f820(const NativeScoreVector*, std::int32_t,
    std::uint32_t); //RET04
void __fastcall EngineDrawDebugSphere0067f3fc(const NativeScoreVector*, void*, float,
    std::uint32_t); //three circles and three axes,RET08
void __stdcall EngineDrawDebugLine0067f8e8(float, float, float, float, float, float,
    std::uint32_t); //RET1c
void __fastcall EngineDrawDebugBox0067f288(const NativeScoreBoundingBox*,void*,
    std::uint32_t); //eight vertices,twelve lines,RET04
void EngineDrawDebugSphere0067eb70(float, float, float, float, std::uint32_t);
void InitializeGameDebugRenderer(); //00680334,existing Engine implementation
void ShutdownGameDebugRenderer(); //0067eb0c,existing Engine implementation
void DrawGameDebugGeometry(); //0067f9d0,complete queued-line/fade passes
}
static_assert(sizeof(lrc::game::NativeDebugBillboardVertex) == 0x18);
static_assert(offsetof(lrc::game::NativeDebugBillboardVertex, color) == 0x0c);
static_assert(sizeof(lrc::game::NativeDebugColoredVertex)==0x10);
static_assert(sizeof(lrc::game::NativeDebugQueuedLine)==0x20);
