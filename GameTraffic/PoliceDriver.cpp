#include "PoliceDriver.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace {
using V = Vector2D;
V operator+(V a, V b) { return {a.x + b.x, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.z - b.z}; }
V operator*(V a, float k) { return {a.x * k, a.z * k}; }
float dot(V a, V b) { return a.x * b.x + a.z * b.z; }
float length(V a) { return std::hypot(a.x, a.z); }
V right(V forward) { return {forward.z, -forward.x}; }
V local(V forward, V vector) { return {dot(right(forward), vector), dot(forward, vector)}; }
V world(V forward, V vector) { return right(forward) * vector.x + forward * vector.z; }
float sign(float n) { return float((n > 0) - (n < 0)); }
bool finite(V value) { return std::isfinite(value.x) && std::isfinite(value.z); }
bool enabled(const TrafficPoliceBehavior& behavior) { return behavior.scale >= 0.01f; }

V seek(const PoliceFrame& frame, V target, float speed, float weight) {
    const auto offset = target - frame.position;
    const auto distance = length(offset);
    const auto desired = distance > 1e-6f ? offset * (speed / distance) : V{};
    return (desired - frame.velocity) * weight;
}

V pursuit(const PoliceFrame& frame, int mode, float speed, const TrafficPoliceBehavior& behavior) {
    if (!enabled(behavior)) return {};
    // 10029cf0 and AIBhPursuitOffset. Select one end of the interception
    // zone in the target's basis according to which side the player is on.
    static constexpr struct Zone { float left, right, ahead; } zones[] = {
        {-1, 1, -2}, {-2, 2, 5}, {-2, 2, 2}, {-2, -2, 2}, {2, 2, 2}
    };
    const auto& zone = zones[mode - 1];
    const bool toRight = dot(frame.player - frame.position, right(frame.forward)) > 0;
    const V offset{toRight ? zone.left : zone.right, zone.ahead};
    return seek(frame, frame.player + world(frame.playerForward, offset), speed, behavior.scale);
}

V followPath(const PoliceFrame& frame, float speed, const TrafficPoliceBehavior& behavior) {
    if (!enabled(behavior)) return {};
    // Mode 7 carries a three-point path that moves with the player's frame.
    const std::array<V, 4> points{{{-10, 40}, {-5, 30}, {5, 30}, {-10, 40}}};
    const int count = behavior.openPath ? 2 : 3;
    const auto relative = local(frame.playerForward, frame.position - frame.player);
    float closest = (std::numeric_limits<float>::max)(), distance = 0, total = 0;
    float lengths[3]{};
    for (int i = 0; i < count; ++i) {
        const auto edge = points[i + 1] - points[i];
        const float u = std::clamp(dot(relative - points[i], edge) / dot(edge, edge), 0.f, 1.f);
        const auto diff = relative - (points[i] + edge * u);
        lengths[i] = length(edge);
        if (dot(diff, diff) < closest) {
            closest = dot(diff, diff);
            distance = total + u * lengths[i];
        }
        total += lengths[i];
    }
    auto point = [&](float offset) {
        if (!behavior.openPath) offset = std::fmod(offset, total);
        for (int i = 0; i < count; ++i) {
            if (offset <= lengths[i])
                return points[i] + (points[i + 1] - points[i]) * (offset / lengths[i]);
            offset -= lengths[i];
        }
        return points[count];
    };
    float advance = length(frame.velocity) * behavior.decelTime;
    if (advance < behavior.pointZone) advance = length(point(distance + 3) - relative);
    const auto ahead = point(distance + advance);
    return seek(frame, frame.player + world(frame.playerForward, ahead), speed, behavior.scale);
}

struct NeighbourForces {
    V separation{}, avoidance{};
};
NeighbourForces neighbours(const PoliceFrame& frame, const TrafficPoliceSteering& cfg, float maxSpeed) {
    // Both behaviours explicitly exclude self and the pursuit target. Only
    // the closest forward intersection contributes to SmartAvoidObstacle.
    if (!frame.neighbours) return {};
    V separation{}, avoid{};
    const float speed = length(frame.velocity);
    const float reach = speed * cfg.avoid.decelTime + frame.radius;
    const float range = speed * cfg.separation.decelTime + frame.radius;
    float nearest = (std::numeric_limits<float>::max)();
    for (const auto& other : *frame.neighbours) {
        if (other.identity && (other.identity == frame.self || other.identity == frame.target)) continue;
        if (!TrafficDrivingGeometry::Finite(other.position) || !TrafficDrivingGeometry::Finite(other.velocity)
            || std::abs(other.position.y - frame.height) > 3.0f) continue;
        const V delta{other.position.x - frame.position.x, other.position.z - frame.position.z};
        const auto d2 = dot(delta, delta);
        const float radius = other.drivingRadius > 0 ? other.drivingRadius : other.width * 0.5f;
        const float combined = frame.radius + radius;
        const float clearance = combined + cfg.separation.minDistance;
        if (enabled(cfg.separation) && d2 < (range + radius)*(range + radius) && d2 < clearance*clearance && d2 >= 0.0001f)
            separation = separation - delta * (1.0f / d2);
        if (!enabled(cfg.avoid) || d2 >= (reach + radius)*(reach + radius)) continue;
        const auto p = local(frame.forward, delta);
        if (p.z <= 0 || p.z - radius > reach || std::abs(p.x) >= combined) continue;
        const float hit = p.z - std::sqrt((std::max)(0.f, combined*combined - p.x*p.x));
        if (hit < 0 || hit >= nearest) continue;
        nearest = hit;
        if (hit <= reach * 0.1f) {
            const float urgency = 1 - hit / reach;
            const float lateral = urgency * std::abs(p.x / frame.radius);
            avoid = {-sign(p.x)*lateral*lateral, -0.5f*urgency*urgency};
        } else {
            const auto v = local(frame.forward, {other.velocity.x, other.velocity.z});
            avoid = {-sign(v.x), 0};
        }
    }
    return {separation * cfg.separation.scale, world(frame.forward, avoid) * (maxSpeed * cfg.avoid.scale)};
}

V wallForce(const PoliceFrame& frame, const TrafficPoliceSteering& cfg,
            float speed, bool initialized) {
    if (!frame.walls || !enabled(cfg.wall) || !frame.walls->SegmentCount()) return {};
    V result{};
    for (std::size_t i = 0; i < cfg.sensors.size(); ++i) {
        const auto& sensor = cfg.sensors[i];
        const auto from = frame.position + world(frame.forward, {sensor.ax, sensor.az});
        const float z = i == 0 && initialized ? 3.0f + speed*speed / cfg.maxForce : sensor.bz;
        const auto to = frame.position + world(frame.forward, {sensor.bx, z});
        V normal{};
        float t = 0;
        if (frame.walls->Trace(from, to, normal, t)) {
            const auto k = (1 - t) * cfg.wall.scale;
            result = result + normal * (k*k*k);
        } else if (frame.walls->Outside(from, to, cfg.radius, normal)) {
            const auto k = cfg.wall.scale;
            result = result + normal * (1.5f*k*k*k);
        }
    }
    return result * speed;
}

// AIPhysVehicle progressively narrows the acceleration cone at low speed.
// A collinear force has no perpendicular direction; preserve a pure brake.
V constrainForce(V force, V forward, float speed, float maxSpeed) {
    const auto magnitude = length(force);
    if (speed > maxSpeed * 0.2f || magnitude < 1e-7f) return force;
    const auto cosine = 1 - 2*std::pow(speed / (0.2f*maxSpeed), 20.0f);
    const auto projected = local(forward, force);
    if (projected.z >= magnitude * cosine || std::abs(projected.x) < 1e-7f) return force;
    const float sine = std::sqrt((std::max)(0.f, 1 - cosine*cosine));
    return world(forward, {sign(projected.x)*sine, cosine}) * magnitude;
}

PoliceCommand drive(const PoliceFrame& frame, const TrafficPoliceSteering& cfg, V force,
                    float maxSpeed, float dt, float& speed, int mode) {
    // 10027d50 reads the real vehicle pose before every fixed step. The
    // prediction supplies a steering target only, never a new physics pose.
    if (mode != PoliceDriver::Path && mode != PoliceDriver::Stop)
        force = constrainForce(force, frame.forward, speed, maxSpeed);
    if (const float magnitude = length(force); magnitude > cfg.maxForce)
        force = force * (cfg.maxForce / magnitude);
    const auto gain = std::clamp(9.0f * dt, 0.15f, 0.4f);
    const auto acceleration = local(frame.forward, force) * (gain / cfg.mass);
    const float velocity = dot(frame.velocity, frame.forward) + acceleration.z;
    speed = (std::min)(std::abs(velocity), maxSpeed);
    float angle = gain * acceleration.x;
    V forward = frame.forward;
    if (std::abs(angle) >= 0.001f && velocity >= 0.1f && speed > 0) {
        const auto limit = std::asin((std::min)(1.f,
            2 * frame.radius * cfg.maxAngularAcceleration / (speed * speed)));
        angle = std::clamp(angle, -limit, limit);
        const float turn = speed * std::sin(angle) * dt / (2 * frame.radius);
        forward = world(frame.forward, {std::sin(turn), std::cos(turn)});
    }
    const auto sine = std::sin(angle);
    const auto aim = frame.position + world(forward, {sine, 1 - std::abs(sine)}) * 10.f;
    float effort = (std::min)(1.f, length(force) / cfg.maxForce);
    const bool brake = dot(force, forward) <= 0 && std::abs(angle) <= 0.31415927f;
    if (!finite(aim) || !std::isfinite(effort)) return {frame.position, 0, 1, true};
    if (mode == PoliceDriver::Stop) return {aim, 0, effort, true};
    return {aim, brake ? 0 : effort, brake ? effort : 0, false};
}
} // namespace

void PoliceDriver::Reset(int mode) {
    mode_ = mode >= Rear && mode <= Path ? static_cast<Mode>(mode) : Front;
    previous_ = mode_ == Stop ? Front : mode_;
    elapsed_ = predictedSpeed_ = 0;
    sensorInitialized_ = false;
}

void PoliceDriver::SetMode(Mode mode) {
    if (mode == mode_) return;
    previous_ = mode_;
    mode_ = mode;
    elapsed_ = 0;
}

PoliceCommand PoliceDriver::Step(const TrafficPoliceModelConfig& model, const PoliceFrame& frame,
                                 bool pursuing, float dt) {
    const auto& cfg = model.steering;
    if (!finite(frame.forward) || !finite(frame.velocity) || !finite(frame.player) ||
        !finite(frame.playerForward) || !finite(frame.playerVelocity) || !finite(frame.position) ||
        !(frame.radius > 0 && model.maxSpeed > 0 && cfg.mass > 0 && cfg.maxForce > 0 && dt > 0))
        return {frame.position, 0, 1, true};

    elapsed_ += dt;
    const auto relative = local(frame.playerForward, frame.position - frame.player);
    // 10029540, 1002a0e0 and 1002a250: block the player's path, wait at
    // least two seconds, then return to the exact mode which entered Stop.
    const auto horizon = std::clamp(sign(dot(frame.playerVelocity, frame.playerForward)) * dt, 20.f, 40.f);
    const bool blocking = std::abs(relative.x) <= 2.5f && relative.z >= 3 && relative.z <= horizon;
    if (!pursuing || blocking) SetMode(Stop);
    else if (mode_ == Stop && elapsed_ > 2.0f) SetMode(previous_);

    float maxSpeed = model.maxSpeed;
    if (mode_ != Stop && length(relative) < 10.f) {
        const bool hard = model.scene == "traffic2110_gai";
        const float cap = 2.5f + (hard ? 1.5f : 1.f) * dt;
        maxSpeed = (std::min)(maxSpeed, (std::max)(predictedSpeed_, cap));
    }
    V force = wallForce(frame, cfg, predictedSpeed_, sensorInitialized_);
    sensorInitialized_ = true;
    if (mode_ == Stop) {
        if (enabled(cfg.brake))
            force = force - frame.forward * (sign(dot(frame.velocity, frame.forward)) *
                predictedSpeed_ * predictedSpeed_ * cfg.brake.scale);
    } else {
        const auto response = neighbours(frame, cfg, maxSpeed);
        // Keep the addition order of each behaviour list (10029cf0).
        if (mode_ == Rear) force = force + pursuit(frame, mode_, maxSpeed, cfg.pursuit);
        force = force + response.avoidance;
        if (mode_ != Rear && mode_ != Path)
            force = force + pursuit(frame, mode_, maxSpeed, cfg.pursuit);
        force = force + response.separation;
        if (mode_ == Path) force = force + followPath(frame, maxSpeed, cfg.path);
    }
    return drive(frame, cfg, force, maxSpeed, dt, predictedSpeed_, mode_);
}
