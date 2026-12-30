#include "GameAIPathPlanner.h"
#include "GameAISourceBindings.h"
#include "GameCarPlayerPaths.h"
#include "GameAIDebug.h"
#include "ScoreAffineTransform.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace lrc::game {
using lrc_score_host::defaultAllocator;
namespace {
template<class T, class F> T slot(F value) { return reinterpret_cast<T>(value); }
void __fastcall destroyCallback(NativeAIPathCallback* value, void*, std::uint32_t flags) { //00450d90,empty body0044016c
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
const NativeAIPathCallbackMethods callbackMethods = { //009c5b48
    slot<decltype(NativeAIPathCallbackMethods::destroy)>(&destroyCallback),
    slot<decltype(NativeAIPathCallbackMethods::choose)>(&AIPathCallbackChoose),
    slot<decltype(NativeAIPathCallbackMethods::minimum)>(&AIPathCallbackMinimum)};
}
const NativeAIPathCallbackMethods& AIPathCallbackMethods() { return callbackMethods; }
NativeAIPathPlanner* ConstructAIPathPlanner(NativeAIPathPlanner* value, NativeAIPathCallback* callback, std::uint32_t flags) { //00453998
    value->directions = flags;
    value->callback = callback;
    callback->planner = value; //original unchecked callback pointer
    value->velocity = {};
    value->halfWidth = value->range = value->parameter = 0;
    value->ownerOffset = 0;
    value->owner = nullptr;
    value->roadId = -1;
    value->positiveLimit = 200;
    value->negativeLimit = 100;
    for (std::int32_t i = 0; i < 100; ++i) {
        auto& positive = value->forward[i];
        auto& negative = value->reverse[i];
        positive.cost = static_cast<float>(value->positiveLimit);
        positive.coefficient = 0;
        positive.active = 0;
        negative.cost = -static_cast<float>(value->negativeLimit);
        negative.coefficient = 0;
        negative.active = 0;
        //linkedIndex and interval are not initialized by00453998.
    }
    return value;
}
void DestroyAIPathPlanner(NativeAIPathPlanner* value, std::uint32_t flags) { //00453a58/00450bbc
    if (value->callback) { value->callback->methods->destroy(value->callback, 1); value->callback = nullptr; }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}

namespace {
float vehiclePathWidth(const NativeScoreVehicle& vehicle) {
    float halfWidth;
    static_assert(offsetof(NativeScoreVehicle, unknown2e1) + 3 == 0x2e4);
    std::memcpy(&halfWidth, vehicle.unknown2e1 + 3, sizeof(halfWidth));
    return halfWidth;
}
}

void __fastcall SetAIPathPlannerOwner(NativeAIPathPlanner* planner, void*, NativeAIPlayer* player) {
    float offset;
    std::memcpy(&offset, &player->wordf8, sizeof(offset));
    const float range = float((1.0 - offset) * vehiclePathWidth(*player->base.vehicle));
    SetAIPathPlannerOwnerAndRange(planner, nullptr, &player->base, range);
}

void __fastcall SetAIPathPlannerOwnerAndRange(NativeAIPathPlanner* planner, void*,
        NativeGameCarPlayer* owner, float range) {
    auto* modifier = reinterpret_cast<NativeScoreModifierOwner*>(owner);
    const float parameter = owner->methods->roadParameter(modifier);
    SetAIPathPlannerVehicleState(planner, nullptr, owner, parameter, range);
}

void __fastcall SetAIPathPlannerVehicleState(NativeAIPathPlanner* planner, void*,
        NativeGameCarPlayer* owner, float parameter, float range) {
    planner->owner = owner;
    planner->halfWidth = vehiclePathWidth(*owner->vehicle);
    owner->vehicle->methods->writeVelocity(owner->vehicle, &planner->velocity);
    planner->ownerOffset = owner->lateralOffset;
    planner->range = range;
    if (owner->path) {
        planner->parameter = owner->pathParameter;
        planner->roadId = -1;
    } else {
        planner->parameter = parameter;
        planner->roadId = owner->methods->roadId(reinterpret_cast<NativeScoreModifierOwner*>(owner));
    }
}

NativeAIPathInterval* __stdcall WriteAIPathInterval(NativeAIPathInterval* interval, float center, float radius) {
    // Keep a fully off-road interval empty. Clamping both ends would select an edge probe.
    constexpr double step = 0.3f, halfStep = 0.15f;
    interval->first = int(std::floor((center - halfStep - radius) / step) + 50);
    interval->last = int(std::ceil((center + halfStep + radius) / step) + 50);
    if (interval->first < 0) interval->first = 0;
    if (interval->last > 99) interval->last = 99;
    return interval;
}

void __fastcall ApplyAIPathPenalty(NativeAIPathPlanner* planner, void*, NativeAIPathInterval* interval,
        float distance, std::uint32_t object, float coefficient, float trackLength) {
    if (interval->first > interval->last) return;
    const double ahead = distance < 0 ? double(trackLength) + distance : distance;
    const double behind = distance > 0 ? double(distance) - trackLength : distance;
    const bool forward = ahead >= 0 && (planner->directions & 1);
    if (!forward && !(planner->directions & 2)) return;
    auto* probes = forward ? planner->forward : planner->reverse;
    const double cost = forward ? ahead : behind;
    for (int i = interval->first; i <= interval->last; ++i) {
        auto& probe = probes[i];
        if (forward ? cost >= probe.cost : cost <= probe.cost) {
            probe.active = 0;
            continue;
        }
        probe.cost = float(cost);
        probe.coefficient = coefficient;
        probe.linkedIndex = (interval->first + interval->last) / 2;
        probe.interval = (interval->last - interval->first) / 2;
        probe.active = object ? object : 0xffffffffu;
    }
}

std::uint32_t __fastcall ChooseAIPathPlannerTarget(NativeAIPathPlanner* planner, void*, float* x, float* y) {
    auto* callback = planner->callback;
    return callback->methods->choose(callback, x, y);
}

namespace {
// The vehicle footprint is projected onto the horizontal road normal.
// Its width is the larger of the two projected diagonals.
float projectedHalfWidth(const NativeScoreBoundingBox& bounds, const NativeScoreTransform& pose,
                         const NativeScoreVector& normal) {
    const auto& lo = bounds.minimum;
    const auto& hi = bounds.maximum;
    auto projected = [&](float left, float right, bool crossed) {
        const auto start = TransformLocalPoint(pose, {left, 0, lo.z});
        const auto end = TransformLocalPoint(pose, {right, 0, hi.z});
        const double x = double(end.x) - start.x, z = double(end.z) - start.z;
        const float length = float(std::sqrt(x*x + z*z));
        if (length == 0) return 0.0;
        // The second diagonal passed through a pair of single-precision temporaries.
        const double nx = (crossed ? double(float(x)) : x) / length;
        const double nz = crossed ? double(float(double(float(z)) / length)) : z / length;
        return std::abs(nx * normal.x + nz * normal.z) * length;
    };
    return float(0.5 * (std::max)(projected(lo.x, hi.x, false), projected(hi.x, lo.x, true)));
}

NativeAIPathInterval footprint(float offset, const NativeScoreBoundingBox& box,
                               const NativeScoreTransform& pose, const NativeScoreVector& normal) {
    NativeAIPathInterval result;
    WriteAIPathInterval(&result, offset, projectedHalfWidth(box, pose, normal));
    return result;
}

double minimumClearance(const NativeAIPathPlanner& planner, NativeAIPathInterval bounds) {
    double minimum = bounds.last < 0 || bounds.first >= 100 ? 0.0 : double(planner.positiveLimit);
    for (int i = bounds.first; i <= bounds.last; ++i) {
        const auto& probe = planner.forward[i];
        int index = i;
        if (probe.active) {
            const double span = double(probe.interval) - planner.range;
            if (i >= probe.linkedIndex - span || i <= probe.linkedIndex + span)
                index = probe.linkedIndex;
        }
        double cost = 0;
        if (index >= 0 && index < 100) {
            const auto& candidate = planner.forward[index];
            cost = candidate.cost + 0.8 * candidate.coefficient;
        }
        if (cost < minimum) minimum = cost;
    }
    return minimum;
}
}

std::uint32_t __fastcall AIPathCallbackMinimum(NativeAIPathCallback* callback, void*, float center, float* output) {
    const auto& planner = *callback->planner;
    NativeAIPathInterval bounds;
    WriteAIPathInterval(&bounds, center, planner.halfWidth);
    const double minimum = minimumClearance(planner, bounds);
    *output = float(minimum);
    return minimum == planner.positiveLimit;
}

std::uint32_t __fastcall AIPathCallbackChoose(NativeAIPathCallback* callback, void*, float* target, float* distance) {
    const auto& planner = *callback->planner;
    const float center = planner.ownerOffset;
    if (AIPathCallbackMinimum(callback, nullptr, center, distance)) {
        *target = center;
        return 1;
    }
    constexpr double step = 0.3f;
    auto& config = GameAIPlayerServices::Required().state;
    if (!(config.choiceFlags & 1)) {
        config.choiceFlags |= 1;
        config.choiceMinimum = -15.000001f;
        config.choiceMaximum = 15.000001f;
        aiRegisterExit(aiChoiceExit);
    }
    const auto lower = (std::min)(config.choiceMinimum, config.choiceMaximum);
    const auto upper = (std::max)(config.choiceMinimum, config.choiceMaximum);
    const float left = -0.15f - planner.halfWidth;
    const float right = 0.15f + planner.halfWidth;
    double best = 0;
    *target = 0;
    // Visit the right probe first so equal clearances retain the original tie break.
    double delta = 0;
    const auto consider = [&](double candidate) {
        if (candidate < lower || candidate > upper) return;
        NativeAIPathInterval bounds{
            (std::max)(0, int(std::floor((candidate + left) / step) + 50)),
            (std::min)(99, int(std::ceil((candidate + right) / step) + 50))};
        if (bounds.first <= bounds.last) {
            // The probe scan spills the search position and score to floats.
            delta = float(delta);
            best = float(best);
        }
        const double cost = minimumClearance(planner, bounds);
        if (cost > best) {
            best = cost;
            *target = float(candidate);
        }
    };
    for (; delta < config.choiceSearchLimit && delta <= std::abs(double(center)) +
            (std::max)(std::abs(lower),std::abs(upper)); delta += step) {
        consider(center + delta);
        consider(center - delta);
    }
    return float(best) >= 10;
}

std::int32_t __fastcall FindAIPathObstruction(NativeAIPathPlanner* planner, void*, int index,
        int position, int step, int road, int limit) {
    const float lateral = float((index - 50) * 0.3f);
    const int stride = step < 0 ? -step : step;
    if (!stride) return limit;
    const auto* owner = planner->owner;
    const int length = int(owner->path ? owner->path->length : aiTrackLength(aiRoadRegistry(), nullptr, road));
    for (int travelled = 0; travelled <= limit / stride; travelled += stride) {
        position += step;
        if (position >= length) position = length - 1;
        else if (position < 0) position = 0;
        if (owner->path) {
            NativeCarPathWidth width;
            WriteGameCarPathWidth(owner->path, nullptr, &width, owner->roadSegment, owner->pathParameter);
            if (lateral < width.first || lateral > width.second) return travelled;
        } else {
            const auto* width = aiRoadCurve(aiRoadRegistry(), nullptr, float(position), road);
            if (lateral < width->left || lateral > width->right) return travelled;
        }
    }
    return limit;
}
namespace {
template<class T> struct PlannerBuffer {
    ScoreNativeTable<T> table{0, 0, nullptr, defaultAllocator};
    ~PlannerBuffer() { table.release(); }
};

NativeScoreVector roadNormal(const NativeScoreVector& tangent) {
    const double x = tangent.x, z = tangent.z;
    const double length = std::sqrt(z*z + x*x);
    if (!length) return {};
    return {float(-z / length), 0, float(x / length)};
}

double alongPath(const NativeScoreVector& tangent, const NativeScoreVector& velocity, bool traffic = false) {
    const double x = tangent.x, y = tangent.y, z = tangent.z;
    const double length = std::sqrt(x*x + y*y + z*z);
    if (!length) return 0.0 * velocity.x + 0.0 * velocity.y + 0.0 * velocity.z;
    const double dx = traffic ? x / length : double(float(x / length));
    return dx * velocity.x + y / length * velocity.y + z / length * velocity.z;
}

NativeScoreVector pathTangent(NativeScorePath* path, int segment, float parameter, int road) {
    NativeScoreVector tangent;
    if (path) WriteGameCarPathTangent(path, nullptr, &tangent, segment, parameter);
    else aiRoadTangent(aiRoadRegistry(), nullptr, &tangent, parameter, road);
    return tangent;
}

int obstacleGroup(NativeScorePath* path, int index) {
    if (!path || index < 0 || index >= path->segments.count) return -1;
    auto* segment = path->segments.entries[index];
    return segment->obstacleGroup();
}

void considerRacer(NativeAIPathPlanner& planner, NativeGameCarPlayer& other, float speed, float length) {
    const auto& owner = *planner.owner;
    auto* identity = reinterpret_cast<NativeScoreModifierOwner*>(&other);
    if (owner.path) {
        if (owner.path != other.path) {
            const int group = obstacleGroup(owner.path, owner.roadSegment);
            if (group < 0 || group != obstacleGroup(other.path, other.roadSegment)) return;
        }
    } else if (other.methods->roadId(identity) != planner.roadId) return;

    auto* vehicle = other.vehicle;
    NativeScoreTransform pose;
    vehicle->methods->writeTransform(vehicle, &pose);
    auto roadDirection = [&]() {
        const float parameter = other.methods->roadParameter(identity);
        return pathTangent(nullptr, 0, parameter, other.methods->roadId(identity));
    };
    const auto axis = owner.path ? pathTangent(owner.path, owner.roadSegment, owner.pathParameter, -1)
                                 : roadDirection();
    auto interval = footprint(other.lateralOffset, *vehicle->methods->segmentBounds(vehicle),
                              pose, roadNormal(axis));
    for (int i = interval.first; i <= interval.last; ++i) {
        if (planner.forward[i].cost <= 0 && planner.reverse[i].cost >= 0) continue;
        NativeScoreVector velocity;
        vehicle->methods->writeVelocity(vehicle, &velocity);
        const auto direction = owner.path ? pathTangent(other.path, other.roadSegment, other.pathParameter, -1)
                                          : roadDirection();
        const float relative = float(alongPath(direction, velocity) - speed);
        const float offset = float(other.methods->roadParameter(identity) - planner.parameter);
        ApplyAIPathPenalty(&planner, nullptr, &interval, offset, reinterpret_cast<std::uint32_t>(&other),
                           relative, length);
        break;
    }
}

void considerTraffic(NativeAIPathPlanner& planner, const NativeAITrafficBox& box, float speed, float length) {
    auto* path = planner.owner->path;
    const auto* origin = box.transform.columns + 9;
    const NativeScoreVector position{origin[0], origin[1], origin[2]};
    NativeScoreVector closest;
    float distance;
    const int segment = FindGameCarPathParameter(path, nullptr, &position, &closest, &distance);
    const auto tangent = pathTangent(path, segment, distance, -1);
    const double x = double(closest.x) - position.x;
    const double y = double(closest.y) - position.y;
    const double z = double(closest.z) - position.z;
    double offset = std::sqrt(x*x + y*y + z*z);
    if (-tangent.z * x + tangent.x * z > 0) offset = -offset;
    auto interval = footprint(float(offset), {box.minimum, box.maximum}, box.transform, roadNormal(tangent));
    if (interval.first <= interval.last)
        ApplyAIPathPenalty(&planner, nullptr, &interval, distance - planner.parameter, 0,
                           float(alongPath(tangent, box.velocity, true) - speed), length);
}

void considerObstacles(NativeAIPathPlanner& planner, float length) {
    const auto& owner = *planner.owner;
    auto* path = owner.path;
    for (int i = owner.roadSegment; i >= 0 && i < path->segments.count; ++i) {
        const float start = path->distances.entries[i];
        if (double(planner.positiveLimit) + planner.parameter <= start) break;
        const int group = obstacleGroup(path, i);
        if (group < 0) continue;
        const auto& groups = CurrentGameCarPlayerPaths()->obstacleGroups;
        if (group >= groups.count) continue;
        const auto& obstacles = groups.entries[group];
        for (int j = 0; j < obstacles.count; ++j) {
            const auto& obstacle = obstacles.entries[j];
            NativeAIPathInterval interval;
            WriteAIPathInterval(&interval, obstacle.offset, obstacle.radius);
            if (interval.first >= interval.last) continue;
            const double distance = double(obstacle.distance) - planner.parameter + start;
            ApplyAIPathPenalty(&planner, nullptr, &interval, float(distance), 0, 0, length);
        }
    }
}
}

void __fastcall AdvanceAIPathPlanner(NativeAIPathPlanner* planner, void*) {
    // Preserve the links from the preceding pass until each covered probe is updated.
    for (int i = 0; i < 100; ++i) {
        auto clearance = [&](int direction, int limit) {
            return FindAIPathObstruction(planner, nullptr, i, int(planner->parameter),
                                         direction, planner->roadId, limit);
        };
        auto& forward = planner->forward[i];
        forward.cost = float((planner->directions & 1) ? clearance(1, planner->positiveLimit) : planner->positiveLimit);
        forward.coefficient = 0;
        if (planner->directions & 2) {
            planner->reverse[i].cost = float(-clearance(-1, planner->negativeLimit));
            planner->reverse[i].coefficient = 0;
        }
    }
    const auto& owner = *planner->owner;
    const auto axis = pathTangent(owner.path, owner.roadSegment, planner->parameter, planner->roadId);
    const float speed = float(alongPath(axis, planner->velocity));
    const float length = owner.path ? owner.path->length : aiTrackLength(aiRoadRegistry(), nullptr, planner->roadId);
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* player = aiActivePlayer(i);
        auto* other = player ? reinterpret_cast<NativeGameCarPlayer*>(player->liveCar) : nullptr;
        if (other && other != &owner) considerRacer(*planner, *other, speed, length);
    }
    if (!owner.path) return;
    PlannerBuffer<NativeAITrafficBox> traffic;
    GameAIPlayerServices::Required().traffic.QueryBoxes(owner.vehicle->position, 200, traffic.table);
    for (int i = 0; i < traffic.table.count; ++i)
        considerTraffic(*planner, traffic.table.entries[i], speed, length);
    considerObstacles(*planner, length);
}

void __fastcall DrawAIPathPlanner(NativeAIPathPlanner* planner, void*) {
    const auto& owner = *planner->owner;
    const int stride = planner->positiveLimit / 20;
    if (stride <= 0) return;
    const int length = int(owner.path ? owner.path->length : aiTrackLength(aiRoadRegistry(), nullptr, planner->roadId));
    PlannerBuffer<NativeScoreVector> buffer;
    auto& points = buffer.table;
    auto draw = [&](const NativeAIPathProbe* probes, int sign, std::uint32_t color) {
        for (int i = 0; i < 100; ++i) {
            const float distance = sign > 0 ? probes[i].cost : std::abs(probes[i].cost);
            if (distance <= 0.1f) continue;
            points.count = 0;
            const int samples = int(double(distance) / stride);
            for (int j = 0; j < samples; ++j) {
                int parameter = int(double(planner->parameter) + sign * j * stride);
                if (parameter > length || (sign < 0 && parameter < 0)) {
                    if (!owner.path && planner->roadId > 0) break;
                    parameter += parameter < 0 ? length : -length;
                }
                NativeScoreVector position, tangent;
                if (owner.path) {
                    WriteGameCarPathPosition(owner.path, nullptr, &position, owner.roadSegment, float(parameter));
                    WriteGameCarPathTangent(owner.path, nullptr, &tangent, owner.roadSegment, float(parameter));
                } else {
                    WriteGameRoadFrame(aiRoadRegistry(), nullptr, float(parameter), &position, &tangent, planner->roadId);
                }
                const auto normal = roadNormal(tangent);
                const double offset = double(0.3f) * (i - 49);
                position.x = float(position.x + normal.x * offset);
                position.y += 0.1f;
                position.z = float(position.z + normal.z * offset);
                points.append(position);
            }
            DrawAIPlannerPolyline(points.entries, points.count, color);
        }
    };
    if (planner->directions & 1) draw(planner->forward, 1, 0xffff0000u);
    if (planner->directions & 2) draw(planner->reverse, -1, 0xffffff00u);
}
}
