#pragma once
#include "RaceMounted.h"

namespace {
namespace camera_state {
double distanceSquared(const Vector& a, const Vector& b) {
    const double x = double(a.x)-b.x, y = double(a.y)-b.y, z = double(a.z)-b.z;
    return x*x + y*y + z*z;
}

// Probe from just behind the moving camera towards the focus point.
bool obstructed(const Vector& eye, const Vector& target) {
    const double squared = distanceSquared(eye, target);
    if (squared <= 9) return false;
    const double range = std::sqrt(squared);
    auto extend = [&](float e, float t) { return float(e + (double(e)-t)/range*1.5); };
    const Vector start{extend(eye.x,target.x), extend(eye.y,target.y), extend(eye.z,target.z)};
    lrc::game::NativePhysicalSegmentElement sweep{};
    sweep.firstCopy = start;
    sweep.secondCopy = target;
    const double x = double(target.x)-start.x, y = double(target.y)-start.y, z = double(target.z)-start.z;
    sweep.displacement = {float(x), float(y), float(z)};
    const double square = x*x+y*y+z*z;
    const double length = std::sqrt(square);
    sweep.lengthSquared = float(square);
    sweep.length = float(length);
    sweep.radius = sweep.radiusSquared = 1;
    auto& axis = sweep.normalizedDisplacement;
    axis = {float(x/length), float(y/length), float(z/length)};
    sweep.inverseLengthDisplacement = {float(x/square),float(y/square),float(z/square)};
    const auto plane = [&](const Vector& v) {
        return float(double(v.x)*axis.x + double(v.y)*axis.y + double(v.z)*axis.z);
    };
    sweep.localStartPlane = -plane(start);
    sweep.localEndPlane = plane(target);
    sweep.minimum = {(std::min)(start.x,target.x)-1,(std::min)(start.y,target.y)-1,(std::min)(start.z,target.z)-1};
    sweep.maximum = {(std::max)(start.x,target.x)+1,(std::max)(start.y,target.y)+1,(std::max)(start.z,target.z)+1};
    Vector contact{}, surface{}, direction{};
    float separation = 0;
    auto& meshes = raceVideo.get<NativeVehicleGroundMeshes, 0x450>();
    return (lrc::game::TraceGroundElements(&meshes, nullptr, &sweep, &contact, &surface, &separation, &direction)&0xff) != 0;
}

double advanceTime(float& time, float duration, bool loop, float dt) {
    if (!(duration > 0)) { time = 0; return 0; }
    double next = double(time)+dt;
    if (next >= duration) {
        if (!loop) next = duration;
        else if (next > 1024.0*duration) next = std::fmod(next, double(duration));
        else while (next >= duration) next -= duration;
    }
    time = float(next);
    return next/duration;
}

void __fastcall advanceAnimated(Animated* camera, void*, float dt) {
    auto& follow = camera->follow;
    auto& state = follow.state;
    auto& tracks = camera->tracks;
    if (!state.target || !hasTicks(tracks.camera)) return;
    const double phase = advanceTime(camera->time, camera->duration, camera->loop != 0, dt);
    auto target = hasTicks(tracks.secondary)
        ? sampleOffset(*tracks.secondary, int(phase*camera->secondaryEnd)) : follow.targetOffset;
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    target.x += basis.columns[9];
    target.y += basis.columns[10];
    target.z += basis.columns[11];
    const double roundedPhase = camera->duration > 0 ? double(camera->time)/camera->duration : 0;
    auto offset = sampleOffset(*tracks.camera, int(roundedPhase*camera->cameraEnd));
    if (camera->moveCloser) {
        const double weight = camera->weight;
        offset.x = float(offset.x*weight);
        offset.y = float(offset.y*weight + 2*(1-weight));
        offset.z = float(offset.z*weight);
    }
    Vector desired;
    followOffset(camera, nullptr, &desired, &offset, &basis);
    if (distanceSquared(desired, cameraPosition(state)) > 10000) {
        aimCamera(&state, nullptr, &desired, &target, 0);
        return;
    }
    if (follow.clip) {
        traceChaseCamera(&follow, nullptr, &desired, &target);
        avoidChaseVehicles(&follow, nullptr, &desired, &target);
    }
    Vector eye;
    const auto previous = cameraPosition(state);
    followSpring(&follow, nullptr, &eye, &previous, &desired, dt);
    if (follow.clip) {
        avoidChaseVehicles(&follow, nullptr, &eye, &target);
        traceChaseCamera(&follow, nullptr, &eye, &target);
    } else if (camera->moveCloser) {
        const float rate = obstructed(eye, target) ? -1.5f : 1.2f;
        camera->weight = limitAnalogValue(float(camera->weight + rate*double(dt)), .1f, 1.f);
    }
    aimCamera(&state, nullptr, &eye, &target, 0);
}
} // namespace camera_state
} // namespace
