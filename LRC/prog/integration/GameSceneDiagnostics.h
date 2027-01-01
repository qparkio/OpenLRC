#pragma once
#include "game/ScoreGameplayNative.h"

namespace lrc::game {
struct NativeStreamingEnvironmentData;
void __fastcall SetSceneLineTransform(const NativeScoreTransform*);
void BeginSceneLines(bool depth, bool writeDepth);
void EndSceneLines();
void __fastcall AddSceneLine(const NativeScoreVector* start, const NativeScoreVector* end,
    std::uint32_t color);
void __stdcall AddTrafficLine(const NativeScoreVector* start, const NativeScoreVector* end,
    std::uint32_t color);
void DrawStreamingRegions(NativeStreamingEnvironmentData& environment);
void DrawGameStreamingRegions();
void DrawGameRoadDiagnostics();
void DrawGamePhysicalDebugGeometry();
void ConfigureGroundOverlay(bool enabled, bool depth, float radius, float lift, bool wire = false);
void SetWheelOverlay(bool enabled);
void GroundOverlayCommand(char* const* args, int count);
}
