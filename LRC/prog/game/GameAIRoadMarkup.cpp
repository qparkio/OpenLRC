#include "GameAIRoadMarkup.h"
#include "GameAIStrategy.h"
#include "GameAIBehavior.h"
#include "GameAISourceBindings.h"
#include "GameCarPlayerPaths.h"
#include "GameVehicleFactory.h"
#include "GameAIDebug.h"
#include "integration/GameDebugDrawing.h"
#include "car/VehicleScoreDamage.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "recovery/physical_materials.h"
#include "GamePhysicalVector.h"
#include "GameRoadSpline.h"
#include <vector>
#include <cmath>
#include <new>
#include <initializer_list>

namespace lrc::game {
//Definitions belong to the single native renderer adapter owned by root.
namespace {
struct RoadMarkupParameters {
    float straightCurvature, minimumStraightLength, handbrakeCurvature;
    float handbrakeExtent, handbrakeMinimumLength;
    std::int32_t jumpFilterOrder;
    float jumpHeight, jumpReserve;
};
struct RoadDrawingLifetime {
    ScoreNativeTable<NativeScoreVector> points;
    ~RoadDrawingLifetime() {
        if (points.entries) points.allocator->methods->release(points.allocator, points.entries);
    }
};
NativeAIRoadMarkupCache* nativeRoadCache = nullptr;
NativeAIJumpMarkupCache* nativeJumpCache = nullptr;
void __cdecl destroyRoadCache() {
    if (!nativeRoadCache) return;
    nativeRoadCache->handbrakeSections.release();
    nativeRoadCache->straightSections.release();
    nativeRoadCache->groundGapSections.release();
}
void __cdecl destroyJumpCache() {
    if (nativeJumpCache) nativeJumpCache->sections.release();
}
NativeScoreAllocator* roadMarkupScoreAllocator() { //007a7e44
    return GameFoundationBridge::Required().RequiredScoreAllocator();
}
// Moving windows start with zero samples at each road entrance.
class RollingAverage {
    std::vector<float> samples;
    std::size_t next = 0;
    float sum = 0;
public:
    explicit RollingAverage(int count) : samples(count, 0) {}
    double push(double sample) {
        sum = float((double(sum) - samples[next]) + sample);
        samples[next] = float(sample);
        if (++next == samples.size()) next = 0;
        return double(sum) / samples.size();
    }
};

float heightAboveRoad(const NativeScoreVector& point) {
    constexpr float maxHeight = 50;
    const NativeScoreVector down{0, -1, 0};
    float distance = maxHeight;
    int material = 0;
    if (TracePhysicalGround(&point, &down, &distance, &material) &&
        car::VehicleScoreDamageServices::Required().materials.Material(material).autoReset < 0)
        return distance;
    return maxHeight;
}

// The original filter only emits a run when the next sample ends it.
void markSection(ScoreNativeTable<NativeAIRoadMarkupSection>& table, float& run, bool inside,
                 int road, double end, float minimum, double extension = 0) {
    if (inside) {
        run += .5f;
        return;
    }
    if (run > minimum) {
        const NativeAIRoadMarkupSection section{road, float(end - (run + extension)), float(end)};
        if (table.append(section) < 0) throw std::bad_alloc();
    }
    run = 0;
}

void markRoads(NativeAIRoadMarkupCache& cache, const RoadMarkupParameters& params,
               NativeScoreRoadRegistry& roads) {
    // All branches use the main route for curvature. Ground checks use the
    // branch itself so elevated roads and tunnels can have distinct gaps.
    const auto* main = roads.findSpline(-1);
    if (!main || !main->segments || main->segmentCount < 1 || !(main->length > 0)) return;
    const int order = (std::max)(1, params.jumpFilterOrder);
    for (int road = 0; road < roads.roads.count; ++road) {
        const float length = roads.TrackLength(road);
        if (!(length > 0) || !std::isfinite(length)) continue;
        RollingAverage heights(order), bends(10);
        float gap = 0, straight = 0, turn = 0;
        for (float distance = 0; distance < length; distance += .5f) {
            NativeScoreVector point, tangent;
            if (!WriteGameRoadFrame(&roads, nullptr, distance, &point, &tangent, road)) break;
            const auto height = heights.push(heightAboveRoad(point));
            const double gapEnd = (-.25 * order - params.jumpReserve) + distance;
            markSection(cache.groundGapSections, gap, height > params.jumpHeight, road, gapEnd, 10);

            const auto bend = bends.push(SampleRoadCurvature(*main, distance));
            const double end = double(distance) - 2.5;
            markSection(cache.straightSections, straight, bend < params.straightCurvature,
                        road, end, params.minimumStraightLength);
            markSection(cache.handbrakeSections, turn, float(bend) > params.handbrakeCurvature,
                        road, end, params.handbrakeMinimumLength, params.handbrakeExtent);
            if (!(distance + .5f > distance)) break;
        }
    }
}

NativeAIJumpMarkupRecord jumpRecord(NativeScoreVector first, NativeScoreVector second, float radius) {
    using vehicle_math::Vector;
    const Vector displacement = Vector(second) - first;
    const double squared = (std::max)(double(1.e-10f), displacement.squared());
    const double length = std::sqrt(squared);
    const auto axis = displacement / length;
    NativeAIJumpMarkupRecord record{};
    record.first = record.firstCopy = first;
    record.second = record.secondCopy = second;
    record.direction = record.normalizedDisplacement = axis.store();
    record.displacement = displacement.store();
    record.inverseLengthDisplacement = (displacement / squared).store();
    record.radius = radius;
    record.radiusSquared = radius * radius;
    record.length = float(length);
    record.lengthSquared = float(squared);
    record.firstPlane = float((-axis).dot(first));
    record.secondPlane = float(axis.dot(second));
    // The clipping test uses a second pair computed after storing the axis.
    const Vector stored = record.direction;
    record.firstPlaneCopy = float((-stored).dot(first));
    record.secondPlaneCopy = float(stored.dot(second));
    record.minimum = {(std::min)(first.x, second.x) - radius, (std::min)(first.y, second.y) - radius,
                      (std::min)(first.z, second.z) - radius};
    record.maximum = {(std::max)(first.x, second.x) + radius, (std::max)(first.y, second.y) + radius,
                      (std::max)(first.z, second.z) + radius};
    return record;
}

void drawRoadLayer(const ScoreNativeTable<NativeAIRoadMarkupSection>& sections,
                   ScoreNativeTable<NativeScoreVector>& points, float height, std::uint32_t color) {
    for (int i = 0; i < sections.count; ++i) {
        const auto& section = sections.entries[i];
        points.count = 0;
        auto sample = [&](float distance) {
            NativeScoreVector position{}, tangent{};
            WriteGameRoadFrame(aiRoadRegistry(), nullptr, distance, &position, &tangent, section.road);
            position.y += height;
            if (points.append(position) < 0) throw std::bad_alloc();
        };
        // Include the end exactly once, including for a zero-length interval.
        for (float distance = section.begin; distance < section.end;) {
            sample(distance);
            const auto next = double(distance) + 1;
            if (!(next < section.end) || float(next) <= distance) break;
            distance = float(next);
        }
        sample(section.end);
        DrawAIPlannerPolyline(points.entries, points.count, color);
    }
}

bool jumpInUse(const NativeAIJumpMarkupRecord& jump) {
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* player = aiActivePlayer(i);
        if (!player || !player->liveCar) continue;
        auto* car = GameCarPlayerStorage(player->liveCar);
        if ((car->methods->query(player->liveCar, 0x24f815d4u) & 0xffu) &&
            reinterpret_cast<const NativeAIPlayer*>(car)->targets.jump == &jump)
            return true;
    }
    return false;
}

void drawJumpVolume(const NativeAIJumpMarkupRecord& jump, std::uint32_t color) {
    const auto& a = jump.firstCopy;
    const auto& b = jump.secondCopy;
    const auto& axis = jump.normalizedDisplacement;
    const double radius = jump.radius;
    EngineDrawDebugSphere0067f3fc(&a, nullptr, jump.radius, color);
    EngineDrawDebugSphere0067f3fc(&b, nullptr, jump.radius, color);
    auto line = [&](const NativeScoreVector& offset) {
        EngineDrawDebugLine0067f8e8(a.x + offset.x, a.y + offset.y, a.z + offset.z,
                                    b.x + offset.x, b.y + offset.y, b.z + offset.z, color);
    };
    line({});
    // Choose a perpendicular even when the axis is parallel to X. The original
    // renderer normalizes before scaling and rounds the two axes separately.
    NativeScoreVector side = std::abs(axis.x) < .999f
        ? NativeScoreVector{0, axis.z, -axis.y} : NativeScoreVector{axis.z, 0, -axis.x};
    const double length = std::sqrt(double(side.x)*side.x + double(side.y)*side.y + double(side.z)*side.z);
    const double x = length ? float(side.x / length) * radius : 0;
    const double y = length ? float(side.y / length) * radius : 0;
    const double z = length ? float(side.z / length) * radius : 0;
    side = {float(x), float(y), float(z)};
    const double nx = y*axis.z - z*axis.y;
    const double ny = z*axis.x - x*axis.z;
    const double nz = x*axis.y - y*axis.x;
    const double magnitude = std::sqrt(nx*nx + ny*ny + nz*nz);
    NativeScoreVector up{};
    if (magnitude) {
        // Only X is kept at full precision across normalization.
        const auto scale = [&](double component) {
            return float(float(component / magnitude) * radius);
        };
        up = {scale(nx), scale(float(ny)), scale(float(nz))};
    }
    for (const auto& offset : {side, up}) {
        line(offset);
        line({-offset.x, -offset.y, -offset.z});
    }
}

}
void BuildAIRoadMarkup() { //0045b26c,semantic DataBlock boundary precedes native math
    foundation::DataBlock block;
    LoadActorDataBlock(block, "resources/game/ai.blk");
    const auto& values = AIBehaviorChild(block, "autoMarkup");
    RoadMarkupParameters parameters;
    parameters.straightCurvature = values.GetReal("straightCurvThreshold", 0.001f);
    parameters.minimumStraightLength = values.GetReal("minStraightLen", 20);
    parameters.handbrakeCurvature = values.GetReal("hbrCurvThreshold", 0.005f);
    parameters.handbrakeExtent = values.GetReal("hbrExtent", 20);
    parameters.handbrakeMinimumLength = values.GetReal("hbrMinLen", 5);
    parameters.jumpFilterOrder = values.GetInt("jumpFilterOrder", 5);
    parameters.jumpHeight = values.GetReal("jumpHeightVal", 2);
    parameters.jumpReserve = values.GetReal("jumpReserve", 4);
    markRoads(GameAIStrategyServices::Required().state.roadMarkup, parameters, *aiRoadRegistry());
}
void LoadAIJumpMarkup(foundation::IniReader& reader) { //0045d088→0045ca4c
    ClearAIJumpMarkup();
    const auto* helpers = reader.GetString("aihelpers", nullptr);
    if (helpers) {
        foundation::DataBlock block;
        LoadActorDataBlock(block, helpers);
        //The original gates on FindName then visits every child, without a
        //second name comparison. A block named wallJump need not be the child.
        if (block.FindName("wallJump") >= 0) {
            for (std::int32_t index = 0; index < block.BlockCount(); ++index) {
                const auto* child = block.GetBlock(index);
                const auto first = child->GetPoint3("s", {0,0,0});
                const auto second = child->GetPoint3("t", {0,0,0});
                const auto record = jumpRecord({first.x, first.y, first.z}, {second.x, second.y, second.z},
                                               child->GetReal("r", 10));
                auto& sections = GameAIStrategyServices::Required().state.jumpMarkup.sections;
                if (sections.append(record) < 0) throw std::bad_alloc();
            }
        }
    } //native helper DataBlock dies before IniReader section selection
    reader.SelectSection("ai");
    const auto input = ScoreIniReal(reader, "minJumpSpeed", 100);
    GameAIStrategyServices::Required().state.jumpMarkup.parameter = float(input / 3.6f);
}
void __fastcall DrawRoadSections(const NativeAIRoadMarkupCache* cache) { //0045bf38
    RoadDrawingLifetime lifetime;
    auto& points = lifetime.points;
    points.initialize(lrc_score_host::defaultAllocator);
    drawRoadLayer(cache->groundGapSections, points, .5f, 0xff00c800u);
    drawRoadLayer(cache->straightSections, points, .8f, 0xff0000c8u);
    drawRoadLayer(cache->handbrakeSections, points, 1.1f, 0xffc80000u);
}
void __fastcall DrawJumpSections(const NativeAIJumpMarkupCache* cache) { //0045c310
    for (int i = 0; i < cache->sections.count; ++i) {
        const auto& jump = cache->sections.entries[i];
        drawJumpVolume(jump, jumpInUse(jump) ? 0xffff7800u : 0xffc8c800u);
    }
}
void DrawAIRoadMarkup() {
    DrawRoadSections(&GameAIStrategyServices::Required().state.roadMarkup);
}
void DrawAIJumpMarkup() {
    DrawJumpSections(&GameAIStrategyServices::Required().state.jumpMarkup);
}
void InitializeAIBehaviorRoadCaches() { //0045c824/0045c908
    auto& state = GameAIStrategyServices::Required().state;
    state.roadMarkupControl = 0;
    state.roadMarkupDisplay = 1;
    nativeRoadCache = &state.roadMarkup;
    nativeJumpCache = &state.jumpMarkup;
    auto* allocator = roadMarkupScoreAllocator();
    nativeRoadCache->groundGapSections.initialize(allocator);
    nativeRoadCache->straightSections.initialize(allocator);
    nativeRoadCache->handbrakeSections.initialize(allocator);
    aiRegisterExit(&destroyRoadCache); //original entry007be280
    nativeJumpCache->sections.initialize(roadMarkupScoreAllocator()); //preserves parameter
    aiRegisterExit(&destroyJumpCache);
}
void DestroyAIBehaviorRoadCaches() { //same order as the two CRT callbacks
    destroyJumpCache();
    destroyRoadCache();
}
void ClearAIRoadMarkup() {
    auto& cache = GameAIStrategyServices::Required().state.roadMarkup;
    cache.groundGapSections.release();
    cache.straightSections.release();
    cache.handbrakeSections.release();
}
void ClearAIJumpMarkup() {
    GameAIStrategyServices::Required().state.jumpMarkup.sections.release();
}
void ClearAIBehaviorRoadCaches() { //00450e48
    ClearAIRoadMarkup();
    ClearAIJumpMarkup();
}
}
