#pragma once
#include "RaceCameraFactory.h"
#include "RaceCameraMotion.h"
#include <cmath>
#include "game/ScoreAffineTransform.h"
#include "game/ScoreReplayServices.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "integration/GameCameraSelection.h"

namespace {
namespace camera_state {
// Both scene_follow and view look at the vehicle from a fixed point.
// Keep a horizontal right axis, even for a target directly overhead.
void __fastcall aimCamera(State* camera, void*, const Vector* eye, const Vector* target, float roll) {
    const double x = double(target->x) - eye->x;
    const double y = double(target->y) - eye->y;
    const double z = double(target->z) - eye->z;
    const double length = std::sqrt(x*x + y*y + z*z);
    const Vector forward = length ? Vector{float(x/length), float(y/length), float(z/length)} : Vector{};
    const double horizontal = std::sqrt(double(forward.z)*forward.z + double(forward.x)*forward.x);
    const Vector right = horizontal ? Vector{float(forward.z/horizontal), 0, float(-forward.x/horizontal)}
                                    : Vector{1, 0, 0};
    const Vector up{float(double(forward.y)*right.z),
                    float(double(forward.z)*right.x - double(forward.x)*right.z),
                    float(-double(forward.y)*right.x)};
    auto* m = camera->transform.columns;
    const double cosine = std::cos(double(roll));
    const double sine = std::sin(double(roll));
    const float r[] = {right.x, right.y, right.z}, u[] = {up.x, up.y, up.z};
    for (int i = 0; i < 3; ++i) {
        // The first row uses the trig results before the rotation matrix
        // is stored as floats. The other rows read the stored coefficients.
        const double c = i == 0 ? cosine : float(cosine);
        m[i] = float(r[i]*c - u[i]*double(float(sine)));
        m[i+3] = float(u[i]*c + r[i]*(i == 0 ? sine : double(float(sine))));
    }
    m[6] = forward.x; m[7] = forward.y; m[8] = forward.z;
    m[9] = eye->x; m[10] = eye->y; m[11] = eye->z;
    camera->inverseValid = 0;
}
void __fastcall lookAtVehicle(State* camera, void*, float) {
    if (!camera->target) return;
    Transform transform;
    camera->target->methods->writeTransform(camera->target, &transform);
    const auto* t = transform.columns + 9;
    const Vector target{t[0], t[1], t[2]};
    const auto eye = readMember<Vector>(camera, 0x94);
    aimCamera(camera, nullptr, &eye, &target, 0);
}

struct FirstPerson {
    State state;
    Vector offset;
    Transform mount;
    State* alternate;
};
static_assert(sizeof(FirstPerson) == 0xd4);
void __fastcall updateFirstPerson(FirstPerson* camera, void*, float) {
    auto& state = camera->state;
    if (!state.target) return;
    if (camera->alternate) {
        if (state.enabled) camera->alternate->enabled = 0;
        else state.enabled = 1;
    }
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    state.transform = lrc::game::ComposeLocalTransform(basis, camera->mount);
    for (int i = 6; i < 9; ++i) state.transform.columns[i] = -state.transform.columns[i];
    state.inverseValid = 0;
}

void __fastcall chasePosition(const Chase* camera, void*, Vector* output, const Transform* transform) {
    const auto* m = transform->columns;
    const auto forward = [&](int row) {
        return double(m[row+6])*camera->rotation[1] + double(m[row])*camera->rotation[2];
    };
    const double x = forward(0), y = forward(1), z = forward(2);
    const float horizontal = float(std::sqrt(z*z + x*x));
    const double sideX = horizontal ? -z / horizontal : 0;
    const double sideZ = horizontal ? x / horizontal : 0;
    const double ux = -y*sideZ, uy = x*sideZ - z*sideX, uz = sideX*y;
    const double length = std::sqrt(ux*ux + uy*uy + uz*uz);
    const auto position = [&](int row, double axis, double up) {
        return float(axis*camera->position.x + m[9+row] + (length ? up/length : 0)*camera->position.y);
    };
    *output = {position(0, x, float(ux)), position(1, y, uy), position(2, z, uz)};
}
void setPerspective(float scale);
void __fastcall resetChase(Chase* camera) {
    auto& state = camera->state;
    race_view::refreshMode(reinterpret_cast<race_view::Camera*>(&state));
    if (!state.target) return;
    camera->velocity = {};
    state.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    Vector eye;
    chasePosition(camera, nullptr, &eye, &basis);
    std::memcpy(state.transform.columns + 9, &eye, sizeof(eye));
    setPerspective(state.scale);
}

void __fastcall followOffset(void*, void*, Vector* output, const Vector* offset, const Transform* basis) {
    const auto* m = basis->columns;
    const double x = m[6], y = m[7], z = m[8];
    const double squared = z*z + x*x;
    double rx, ry, rz, ux, uy, uz;
    if (squared < .001f) {
        rx = -y; ry = x; rz = 0;
        ux = 0; uy = 0; uz = 1;
    } else {
        const double length = std::sqrt(squared);
        rx = z / length; ry = 0; rz = -x / length;
        ux = y*rz; uy = z*rx - x*rz; uz = -y*rx;
        const float scale = float(std::sqrt(ux*ux + uy*uy + uz*uz));
        ux = float(ux) / double(scale);
        uy = float(float(uy) / double(scale));
        uz /= scale;
    }
    const auto point = [&](int row, double right, double up) {
        return float(m[9+row] - right*offset->x + up*offset->y + double(m[6+row])*offset->z);
    };
    *output = {point(0, rx, ux), point(1, ry, uy), point(2, rz, uz)};
}

int interpolateShake(const Shakes& keys, float value, lrc::foundation::Vector4* result) {
    if (keys.count <= 0 || value < keys.entries[0].x) return 0;
    for (int i = 1; i < keys.count; ++i) {
        const auto& a = keys.entries[i-1];
        const auto& b = keys.entries[i];
        if (value < a.x || value > b.x) continue;
        if (value == a.x) *result = a;
        else {
            // The caller supplies the key in x. Only the three amplitudes change.
            const double left = 1.0 - (double(value) - a.x) / (double(b.x) - a.x);
            const double right = 1.0 - left;
            result->y = float(left*a.y + right*b.y);
            result->z = float(left*a.z + right*b.z);
            result->w = float(left*a.w + right*b.w);
        }
        return 1;
    }
    *result = keys.entries[keys.count - 1];
    return 1;
}

int __fastcall sampleShake(const Follow* camera, void*, float value, lrc::foundation::Vector4* result) {
    return interpolateShake(camera->shakes, value, result);
}

void pushSample(Average& history, float value) {
    auto& previous = history.samples[history.cursor];
    history.total = float(double(history.total) - previous + value);
    previous = value;
    if (++history.cursor == history.size) history.cursor = 0;
}
void __fastcall updateFollowLimits(SmoothedFollow* camera, void*, float dt, const Transform* basis,
                                    const Vector* velocity, const Vector* angular) {
    auto& x = camera->horizontal;
    auto& y = camera->vertical;
    for (double t = dt; t > 0; t -= .01) {
        pushSample(x, angular->x);
        pushSample(y, angular->y);
    }
    const double speedSquared = double(velocity->x)*velocity->x + double(velocity->y)*velocity->y
                              + double(velocity->z)*velocity->z;
    if (std::abs(double(x.total) / x.size) > camera->angularVelocityLimit.x ||
        (std::abs(double(y.total) / y.size) > camera->angularVelocityLimit.y &&
         speedSquared < camera->turnVelocitySquared) ||
        std::abs(basis->columns[7]) > camera->tiltCosine) {
        camera->dampingLeft = camera->damping;
        camera->active = 0;
    } else if (!camera->active) {
        const double remaining = double(camera->dampingLeft) - dt;
        camera->dampingLeft = float(remaining);
        if (remaining <= 0) camera->active = 1;
    }
}

void setPerspective(float scale) {
    racePerspectiveScale = scale;
    raceProjection.get<float, 4>() = std::atan(1.f / scale);
}
void startAlternate(State& state, lrc::game::NativeReplaySceneStage*& stage) {
    if (state.identifier != -1)
        stage = lrc::game::LookupCameraStage(lrc::game::aiSceneGate(), nullptr, state.identifier);
    if (!stage) return;
    if (!state.enabled) state.enabled = 1;
    else {
        writeMember(stage, 0xc, Byte{0});
        stage->methods->start(stage);
    }
}
void resetHistory(float*& samples, int& size, int& cursor, float& total) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    auto* replacement = static_cast<float*>(heap->methods->allocate(heap, 5 * sizeof(float)));
    if (!replacement) throw std::bad_alloc();
    std::fill_n(replacement, 5, 0.f);
    if (samples) lrc_score_host::releaseAnyMemory(samples);
    samples = replacement;
    size = 5;
    cursor = 0;
    total = 0;
}
void __fastcall resetFollow(Follow* camera) {
    auto& state = camera->state;
    race_view::refreshMode(reinterpret_cast<race_view::Camera*>(&state));
    if (!state.target) return;
    if (state.visible) {
        startAlternate(state, camera->alternate);
        camera->velocity = {};
        state.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
        state.inverseValid = 0;
        Transform basis;
        state.target->methods->writeTransform(state.target, &basis);
        if (camera->boundToCar) {
            auto mount = raceWorldTransform.get<Transform, 0xe8>();
            const auto* driver = readMember<const Transform*>(state.target, 0x424);
            std::copy_n(driver->columns + 9, 3, mount.columns + 9);
            basis = lrc::game::ComposeLocalTransform(basis, mount);
        }
        Vector position;
        followOffset(camera, nullptr, &position, &camera->cameraOffset, &basis);
        std::memcpy(state.transform.columns + 9, &position, sizeof(position));
        resetHistory(camera->samples, camera->size, camera->cursor, camera->total);
    }
    state.visible = 1;
    setPerspective(state.scale);
}

struct TrackSample { int key; double fraction; };
TrackSample findSample(const Track& track, int tick) {
    const auto* ticks = track.ticks;
    int first = 0, last = track.count - 1;
    if (ticks[first] >= tick) last = first;
    else if (ticks[last] <= tick) first = last;
    while (last - first > 1) {
        int mid = first + (last - first) / 2;
        if (ticks[mid] == tick) { first = last = mid; break; }
        if (ticks[mid] < tick) first = mid;
        else last = mid;
    }
    if (first == last) return {first, 0};
    return {first, (double(tick)-ticks[first]) / (double(ticks[last]) - ticks[first])};
}
Vector sampleOffset(const Track& track, int tick) {
    const auto [first, t] = findSample(track, tick);
    const auto* v = track.keys.vectors[first].coefficients;
    if (t == 0) return {v[0], v[1], v[2]};
    auto at = [&](int i) {
        return float(((v[i+9]*t + v[i+6])*t + v[i+3])*t + v[i]);
    };
    return {at(0), at(1), at(2)};
}
Vector initialOffset(const Track& track) { return sampleOffset(track, 0); }
void __fastcall resetAnimated(Animated* camera) {
    auto& follow = camera->follow;
    auto& state = follow.state;
    if (!state.target) return;
    resetFollow(&follow);
    auto* track = camera->tracks.camera;
    if (!hasTicks(track) || !track->keys.vectors) return;
    state.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    const auto offset = initialOffset(*track);
    Vector position;
    followOffset(camera, nullptr, &position, &offset, &basis);
    std::memcpy(state.transform.columns + 9, &position, sizeof(position));
    using Velocity = void (__thiscall*)(NativeScoreVehicleController*, Vector*);
    guiMethod<Velocity>(state.target, 8)(state.target, &follow.velocity);
    setPerspective(camera->scale);
    camera->time = 0;
}

// Apply damping along the camera's own axes, then add a bounded restoring
// impulse. Integration uses the unrounded velocity for the current tick.
void __fastcall followSpring(Follow* camera, void*, Vector* output, const Vector* from,
                             const Vector* target, float dt) {
    const auto& basis = camera->state.transform;
    const auto* m = basis.columns;
    const auto inverse = lrc::game::inverseAxes(basis);
    const auto local = [&](int row, const Vector& v, bool velocity) {
        const double y = velocity && row != 0 ? inverse[row+3] : float(inverse[row+3]);
        const double z = velocity || row == 0 ? inverse[row+6] : float(inverse[row+6]);
        return v.z*z + v.y*y + double(v.x)*float(inverse[row]);
    };
    const auto world = [&](int row, double x, double y, double z) {
        return m[row]*x + m[row+3]*y + m[row+6]*z;
    };
    const double x = double(target->x)-from->x, y = double(target->y)-from->y, z = double(target->z)-from->z;
    const float distance = float(std::sqrt(x*x + y*y + z*z));
    const Vector difference{float(x), float(y), float(z)};
    const float step = dt / camera->timeDivisor;
    const auto& v = camera->velocity;
    const double vx = local(0, v, true)*camera->friction.x;
    const double vy = local(1, v, true)*camera->friction.y;
    const double vz = local(2, v, true)*camera->friction.z;
    const double sx = local(0, difference, false)*step*camera->spring.x;
    const double sy = double(float(local(1, difference, false)*step))*camera->spring.y;
    const double sz = double(float(local(2, difference, false)*step))*camera->spring.z;
    const double force = distance > camera->linearSpring ? double(distance)+1-camera->linearSpring : 1;
    double dx = world(0, sx, sy, sz)*force;
    double dy = world(1, sx, sy, sz)*force;
    double dz = world(2, sx, sy, sz)*force;
    const double squared = dx*dx + dy*dy + dz*dz;
    const double limit = 100.0*camera->timeDivisor;
    if (squared > limit*limit) {
        const double length = std::sqrt(squared);
        dx = dx/length*limit;
        dy = dy/length*limit;
        dz = dz/length*limit;
    }
    const double nextX = float(world(0,vx,vy,vz)) + dx;
    const double nextY = double(float(world(1,vx,vy,vz))) + float(dy);
    const double nextZ = double(float(world(2,vx,vy,vz))) + float(dz);
    camera->velocity = {float(nextX), float(nextY), float(nextZ)};
    *output = {float(from->x + nextX*step), float(from->y + nextY*step), float(from->z + nextZ*step)};
}

void __fastcall smoothOffset(SmoothedFollow* camera, void*, Vector* output, const Vector* offset,
                              const Transform* transform, const Vector* velocity) {
    const auto* car = reinterpret_cast<const NativePhysicalVehicleStorage*>(
        reinterpret_cast<Byte*>(camera->state.target) - offsetof(NativeScoreVehicle, controller));
    const auto* m = transform->columns;
    auto length = [](double x, double y, double z) { return std::sqrt(x*x + y*y + z*z); };
    const float speed = float(length(velocity->x, velocity->y, velocity->z));
    float weight = 0;
    if (speed > camera->minVelocity) {
        weight = speed >= camera->maxVelocity ? camera->directionWeight :
            float((double(speed) - camera->minVelocity)*camera->directionWeight /
                  (double(camera->maxVelocity) - camera->minVelocity));
    }
    if (car->replayMultiplier < 0) {
        Transform facing;
        auto* controller = camera->state.target;
        controller->methods->writeTransform(controller, &facing);
        const auto& v = car->base.velocity;
        const double norm = length(v.x,v.y,v.z);
        const auto* axis = facing.columns + 6;
        const double alignment = norm ? v.x/norm*axis[0] + v.y/norm*axis[1] + v.z/norm*axis[2] : 0;
        weight = alignment < 0 ? 0 : float(weight*alignment);
    }
    Vector forward{m[6],m[7],m[8]}, right, up;
    if (weight > 0) {
        const auto mix = [&](double axis, double v) {
            return axis*(1.0-weight) + v*(double(weight)/speed);
        };
        const double x = mix(m[6],velocity->x), y = mix(m[7],velocity->y), z = mix(m[8],velocity->z);
        const double norm = length(x,y,z);
        forward = norm ? Vector{float(float(x)/norm),float(float(y)/norm),float(float(z)/norm)} : Vector{};
    }
    const double x = forward.x, y = forward.y, z = forward.z;
    const double horizontal = x*x + z*z;
    if (horizontal < .001f) {
        up = {0,0,1};
        const double norm = length(x,y,0);
        right = norm ? Vector{float(-y/norm),float(x/norm),0} : Vector{};
    } else {
        const double norm = std::sqrt(horizontal);
        right = {float(z/norm),0,float(-x/norm)};
        const double ux = y*right.z, uy = z*right.x - x*right.z, uz = -y*right.x;
        const double vertical = length(ux,uy,uz);
        up = {float(ux/vertical),float(float(uy)/vertical),float(float(uz)/vertical)};
    }
    const float boost = (std::max)(car->torqueBoost, readMember<float>(car, 0x824));
    const double factor = double(boost)*camera->angle;
    const double lateral = double(camera->nitroOffset.x)*factor + offset->x;
    const double height = double(camera->nitroOffset.y)*factor + offset->y;
    const double depth = double(camera->nitroOffset.z)*factor + offset->z;
    auto point = [&](int row, double side, double vertical, double axis) {
        return float(side*lateral*camera->scale + m[9+row] + vertical*height*camera->scale + axis*depth);
    };
    *output = {point(0,right.x,up.x,x),point(1,right.y,up.y,y),point(2,right.z,up.z,z)};
}
// 004c3c18 integrates range, pitch and yaw. The legacy call also
// supplies a second vector, unused by this stage of the spring.
void __fastcall smoothOrbit(SmoothedFollow* camera, void*, Vector* offset, const Vector*, float dt) {
    const double x = offset->x, y = offset->y, z = offset->z;
    const float range = float(std::sqrt(x*x + y*y + z*z));
    const float pitch = float(std::atan2(y, std::sqrt(x*x + z*z)));
    const double yaw = std::atan2(z, x);
    auto& previous = camera->orbit;
    if (camera->enabled || range <= 0.1) {
        previous = {range, pitch, float(yaw)};
        return;
    }
    auto shortest = [](double angle) {
        constexpr float pi = 3.1415927f;
        if (std::abs(angle) > 1024*pi) angle = std::fmod(angle, 2*pi);
        while (angle > pi) angle -= 2*pi;
        while (angle < -pi) angle += 2*pi;
        return angle;
    };
    auto& speed = camera->velocity;
    const auto& spring = camera->spring;
    const auto& drag = camera->friction;
    const auto& accel = camera->accelerationLimit;
    const auto& limit = camera->velocityLimit;
    auto clamp = [](double value, float bound) {
        return value > bound ? bound : value < -bound ? -bound : value;
    };
    auto advance = [&](double delta, float stiffness, float damping, float maxForce,
                       float maxSpeed, float current, bool retainPrecision) {
        const double change = delta * stiffness * dt;
        const double force = clamp(retainPrecision ? change : float(change), maxForce);
        return clamp(double(current) * damping + force, maxSpeed);
    };
    const float dr = float(double(range) - previous.x);
    const float dp = float(shortest(float(double(pitch) - previous.y)));
    const double dy = shortest(yaw - previous.z);
    speed.x = float(advance(dr, spring.x, drag.x, accel.x, limit.x, speed.x, false));
    speed.y = float(advance(dp, spring.y, drag.y, accel.y, limit.y, speed.y, false));
    const auto turn = advance(dy, spring.z, drag.z, accel.z, limit.z, speed.z, true);
    speed.z = float(turn);
    const double radius = double(speed.x)*dt + previous.x;
    const double elevation = double(speed.y)*dt + previous.y;
    const double heading = double(speed.z)*dt + previous.z;
    previous = {float(radius),float(elevation),float(heading)};
    const double vertical = std::sin(elevation);
    const double horizontal = std::cos(elevation);
    *offset = {float(std::cos(heading)*radius*horizontal), float(radius*vertical),
               float(std::sin(heading)*radius*horizontal)};
}

void __fastcall resetSmoothed(SmoothedFollow* camera) {
    auto& state = camera->state;
    if (!state.target) return;
    race_view::refreshMode(reinterpret_cast<race_view::Camera*>(&state));
    camera->active = camera->enabled = 1;
    camera->angle = 0;
    auto reset = [](Average& average) {
        resetHistory(average.samples, average.size, average.cursor, average.total);
    };
    reset(camera->horizontal);
    reset(camera->vertical);
    if (state.visible) {
        startAlternate(state, camera->alternate);
        state.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
        state.inverseValid = 0;
        Transform basis;
        state.target->methods->writeTransform(state.target, &basis);
        Vector velocity, position;
        using Velocity = void (__thiscall*)(NativeScoreVehicleController*, Vector*);
        guiMethod<Velocity>(state.target, 8)(state.target, &velocity);
        smoothOffset(camera, nullptr, &position, &camera->cameraOffset, &basis, &velocity);
        std::memcpy(state.transform.columns + 9, &position, sizeof(position));
        reset(camera->distance);
    }
    state.visible = 1;
    camera->velocity = {};
    setPerspective(state.scale);
    camera->scale = 1;
}

struct ClipSweep {
    Byte base[0x24];
    Vector start, end, delta, direction, inverseLengthDelta;
    float radius, radiusSquared, length, lengthSquared;
    Word reserved[2];
    float startPlane, endPlane;
    Vector minimum, maximum;
};
static_assert(offsetof(ClipSweep, radius) == 0x60 && sizeof(ClipSweep) == 0x98);
void buildClipSweep(ClipSweep& sweep, float radius, const Vector& from, const Vector& to) {
    double x = double(to.x) - from.x, y = double(to.y) - from.y, z = double(to.z) - from.z;
    const double distance = std::sqrt(x*x + y*y + z*z);
    if (distance) {
        x = x / distance * .2f;
        y = y / distance * .2f;
        z = z / distance * .2f;
    }
    const double px = from.x + x, py = from.y + y, pz = from.z + z;
    sweep.start = from;
    sweep.end = {float(px), float(py), float(pz)};
    x = px - from.x; y = py - from.y; z = pz - from.z;
    sweep.delta = {float(x), float(y), float(z)};
    sweep.radius = radius;
    sweep.radiusSquared = radius*radius;
    const double square = (std::max)(double(1.e-10f), x*x + y*y + z*z);
    const double length = std::sqrt(square);
    sweep.lengthSquared = float(square);
    sweep.length = float(length);
    const auto& d = sweep.delta;
    sweep.direction = {float(d.x/length), float(d.y/length), float(d.z/length)};
    sweep.inverseLengthDelta = {float(d.x/double(sweep.lengthSquared)), float(d.y/double(sweep.lengthSquared)),
                                float(d.z/double(sweep.lengthSquared))};
    const auto& end = sweep.end;
    sweep.minimum = {(std::min)(from.x,end.x)-radius, (std::min)(from.y,end.y)-radius, (std::min)(from.z,end.z)-radius};
    sweep.maximum = {(std::max)(from.x,end.x)+radius, (std::max)(from.y,end.y)+radius, (std::max)(from.z,end.z)+radius};
    auto dot = [&](const Vector& v) {
        return float(double(sweep.direction.x)*v.x + double(sweep.direction.y)*v.y + double(sweep.direction.z)*v.z);
    };
    sweep.startPlane = -dot(sweep.start);
    sweep.endPlane = dot(sweep.end);
}
void __fastcall followSweep(const Follow* camera, void*, ClipSweep* sweep, const Vector* from, const Vector* to) {
    buildClipSweep(*sweep, camera->collisionRadius, *from, *to);
}
void __fastcall smoothSweep(const SmoothedFollow* camera, void*, ClipSweep* sweep, const Vector* from, const Vector* to) {
    buildClipSweep(*sweep, camera->collisionRadius, *from, *to);
}
// Camera and vehicle each carry a capsule. Project the closest point on
// the body onto the camera path, then back onto the finite body segment.
void separateCamera(Vector& eye, const ClipSweep& sweep, const lrc::game::NativeReplaySegment& body) {
    auto overlaps = [](float low, float high, float a, float b) {
        return low <= high && low <= b && high >= a;
    };
    const auto& lo = body.capsule.minimum;
    const auto& hi = body.capsule.maximum;
    if (!overlaps(sweep.minimum.x, sweep.maximum.x, lo.x, hi.x) ||
        !overlaps(sweep.minimum.y, sweep.maximum.y, lo.y, hi.y) ||
        !overlaps(sweep.minimum.z, sweep.maximum.z, lo.z, hi.z)) return;

    const auto& a = body.capsule.firstCopy;
    const auto& u = body.capsule.normalizedDisplacement;
    const auto& b = sweep.start;
    const auto& v = sweep.direction;
    auto dot = [](const Vector& d, double x, double y, double z) {
        return d.x*x + d.y*y + d.z*z;
    };
    auto onSegment = [](double t, float length) {
        return t < 0 ? 0.0 : t > length ? double(length) : t;
    };
    const double alignment = dot(u, v.x, v.y, v.z);
    const double denominator = 1 - alignment*alignment;
    const double numerator = (u.x - v.x*alignment)*float(b.x-a.x)
                           + (u.y - v.y*alignment)*float(b.y-a.y)
                           + (u.z - v.z*alignment)*(double(b.z)-a.z);
    const double initial = onSegment(denominator ? numerator/denominator : .5, body.capsule.length);
    const double t = onSegment(dot(v, a.x+initial*u.x-b.x, a.y+initial*u.y-b.y, a.z+initial*u.z-b.z),
                               sweep.length);
    const double bx = b.x + t*v.x, by = b.y + t*v.y, bz = b.z + t*v.z;
    const double s = onSegment(dot(u, bx-a.x, by-a.y, bz-a.z), body.capsule.length);
    const double ax = a.x + s*u.x, ay = a.y + s*u.y, az = a.z + s*u.z;
    const double dx = bx-ax, dy = by-ay, dz = bz-az;
    const double distance = std::sqrt(dx*dx + dy*dy + dz*dz);
    if (float(distance - (double(body.capsule.radius) + sweep.radius)) >= 0) return;

    // Match the single precision contact points used by the physics solver.
    Vector normal{};
    if (distance) {
        normal = {float((bx-float(ax))/distance), float((by-float(ay))/distance), float(dz/distance)};
    } else {
        const double x = double(u.y)*v.z - double(v.y)*u.z;
        const double y = double(u.z)*v.x - double(v.z)*u.x;
        const double z = double(u.x)*v.y - double(v.x)*u.y;
        const float length = float(std::sqrt(x*x+y*y+z*z));
        if (length) normal = {float(x)/length, float(y)/length, float(z)/length};
    }
    auto shift = [&](float value, double p, double q, double n) {
        const float outside = float(p + n*body.capsule.radius);
        const float inside = float(q - n*sweep.radius);
        return float(value + (double(outside) - inside));
    };
    eye.x = shift(eye.x, float(ax), bx, normal.x);
    eye.y = shift(eye.y, float(ay), float(by), normal.y);
    eye.z = shift(eye.z, distance ? az : float(az), float(bz), normal.z);
}

void __fastcall avoidChaseVehicles(const Follow* camera, void*, Vector* eye, const Vector* target) {
    const auto& vehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    ClipSweep sweep;
    for (int i = 0; i < vehicles.count; ++i) {
        const auto* vehicle = vehicles.entries[i];
        if (!vehicle || !vehicle->segments) continue;
        for (int part = 0; part < vehicle->segmentCount; ++part) {
            // The previous contact can shift the start of the next sweep.
            followSweep(camera, nullptr, &sweep, eye, target);
            separateCamera(*eye, sweep, vehicle->segments[part]);
        }
    }
}

void __fastcall avoidMountedVehicles(const SmoothedFollow* camera, void*, Vector* eye, const Vector* target) {
    const auto& vehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    ClipSweep sweep;
    for (int i = 0; i < vehicles.count; ++i) {
        const auto* vehicle = vehicles.entries[i];
        if (!vehicle || !vehicle->segments || vehicle->segmentCount <= 0 ||
            vehicle->replayParameter >= static_cast<unsigned>(vehicle->segmentCount)) continue;
        const auto& p = vehicle->position;
        const double x = double(eye->x)-p.x, y = double(eye->y)-p.y, z = double(eye->z)-p.z;
        const double radius = 2.0*camera->collisionRadius + vehicle->boundingRadius;
        if (x*x + y*y + z*z >= radius*radius) continue;
        smoothSweep(camera, nullptr, &sweep, eye, target);
        separateCamera(*eye, sweep, vehicle->segments[vehicle->replayParameter]);
    }
}
} // namespace camera_state
using camera_state::followSweep;
using camera_state::smoothSweep;
using camera_state::avoidChaseVehicles;
using camera_state::avoidMountedVehicles;
using camera_state::followSpring;
using camera_state::smoothOffset;
using camera_state::smoothOrbit;
using camera_state::aimCamera;
using camera_state::chasePosition;
using camera_state::followOffset;
using camera_state::sampleShake;
using camera_state::updateFollowLimits;
}

void __fastcall UpdateFixedRaceCamera(void* self, void*, float) {
    auto* state = static_cast<camera_state::State*>(self);
    if (!state->target) return;
    NativeScoreTransform basis;
    state->target->methods->writeTransform(state->target, &basis);
    const auto eye = lrc::game::TransformLocalPoint(basis, readMember<NativeScoreVector>(self, 0x94));
    const auto target = lrc::game::TransformLocalPoint(basis, readMember<NativeScoreVector>(self, 0xa0));
    camera_state::aimCamera(state, nullptr, &eye, &target, 0);
}
