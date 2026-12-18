#pragma once
#include "integration/GameRoadSplineLoadingNative.inc"
#include "integration/GameProcessRoadGeometry.h"
#include "integration/GameState.h"

namespace {
namespace road = lrc::game::road_splines;
using road::destroySpline;
using lrc::game::ConfigureGameRoadDataBlock00457844;

const std::uint32_t* roadRootTable() {
    return &raceSceneShadows.get<std::uint32_t, 0x35c0>();
}
void __fastcall transformRoadKnots(road::Curves* curves, void*, const NativeScoreTransform* matrix) {
    road::transform(*curves, *matrix);
}
void __fastcall importRoadSplines(road::Owner* owner, void*, const road::Curves* curves) {
    road::importCurves(owner->splines, curves, roadRootTable());
}
unsigned __fastcall findRoadSplines(lrc::game::NativeGameSectorNode* root, const char* name,
        road::Owner* owner, unsigned char /*clearExisting*/) {
    return road::findAndImport(root, name, owner->splines, roadRootTable());
}
void __fastcall destroyRoadSplines(road::Owner* owner, void*, unsigned flags) {
    owner->methods = lrcVt_009c6160;
    road::clear(owner->splines);
    if (flags & 1) lrc_score_host::releaseAnyMemory(owner);
}
void __fastcall clearRaceTrack(NativeScoreRoadRegistry* registry) {
    road::clearTrack(*registry);
}
NativeScoreRoadRegistry* __fastcall initRaceTrack(NativeScoreRoadRegistry* registry) {
    registry->initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    return registry;
}
void __cdecl shutdownRaceTrack() {
    auto& registry = raceVinyls.get<NativeScoreRoadRegistry, 0x2b0>();
    road::clearTrack(registry);
    registry.field24.release();
}
} // namespace
