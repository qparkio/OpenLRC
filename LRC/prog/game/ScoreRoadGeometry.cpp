#include "GameRoadSpline.h"

void NativeScoreRoadRegistry::initialize(NativeScoreAllocator* allocator) {
    resetAreas.initialize(allocator);
    roads.initialize(allocator);
    field24.initialize(allocator);
    defaultWidths = {3.5f, 3.5f};
    startParameter = 0.0f;
    // Original 00458e14 leaves +20 as its existing global/object state.
}

NativeScoreRoad* NativeScoreRoadRegistry::getRoad(std::int32_t roadId) const {
    if (roadId < 1) return defaultRoad;
    return roadId < roads.count ? roads.entries[roadId] : nullptr;
}

NativeScoreSpline* NativeScoreRoadRegistry::findSpline(std::int32_t roadId) const {
    const auto* road = getRoad(roadId);
    return road && road->splines.count != 0 ? road->splines.entries[0] : nullptr;
}

float NativeScoreRoadRegistry::TrackLength(std::int32_t roadId) const {
    const auto* spline = findSpline(roadId);
    return spline ? spline->length : 0;
}

int NativeScorePath::segmentAt(int hint, float distance) const {
    const auto count = (std::min)(segments.count, distances.count);
    if (count <= 0 || !segments.entries || !distances.entries) return -1;
    const auto contains = [&](int i) {
        if (i < 0 || i >= count) return false;
        auto* segment = segments.entries[i];
        const double start = distances.entries[i];
        return segment && distance >= start && distance <= start + segment->length();
    };
    int index = hint;
    if (!contains(hint)) {
        if (distance < 0) index = 0;
        else if (distance >= length) index = count - 1;
        else {
            for (index = 0; index < count && !contains(index); ++index) {}
            if (index == count) index = 0;
        }
    }
    return segments.entries[index] ? index : -1;
}

float __thiscall NativeScorePath::curvature(std::int32_t hint, float distance) {
    const int index = segmentAt(hint, distance);
    if (index < 0) return 0;
    auto* segment = segments.entries[index];
    return segment->curvature(distance - distances.entries[index]);
}

void __thiscall NativeScoreRoadRegistry::WriteTangent(NativeScoreVector* output,
    float parameter, std::int32_t roadId) const { // 0045672c
    if (const auto* spline = findSpline(roadId)) {
        const auto point = lrc::game::LocateRoadSplinePoint(*spline, parameter);
        if (point.segment) {
            *output = point.tangent();
            return;
        }
    }
    *output = {1, 0, 0};
}

namespace lrc::game {
double __fastcall RoadSplineCurvature(NativeScoreSpline* spline, NativeScoreModifierOwner* owner) {
    double distance = owner->methods->roadParameter(owner);
    if (!spline || !(spline->length > 0) || !std::isfinite(distance)) return 0;
    return SampleRoadCurvature(*spline, distance);
}
} // namespace lrc::game
