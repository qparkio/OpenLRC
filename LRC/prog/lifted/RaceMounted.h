#pragma once
#include "RaceFollow.h"

namespace {
namespace camera_state {
// Retain the game's vertical weighting before normalizing the view vector.
Vector mountedTarget(const SmoothedFollow& camera, const Vector& origin, const Vector& eye) {
    const double x = double(origin.x)-eye.x, y = double(origin.y)-eye.y, z = double(origin.z)-eye.z;
    const double dx = x - x*y, dy = y - y*y, dz = z - z*y;
    const double norm = std::sqrt(dx*dx + dy*dy + dz*dz);
    const auto& d = camera.targetOffset;
    return {float(origin.x - (norm ? dx/norm : 0)*d.z),
            float(origin.y - (norm ? dy/norm : 0)*d.z + d.y),
            float(origin.z - (norm ? dz/norm : 0)*d.z)};
}

bool testEye(const Vector& center, float radius) {
    lrc::game::NativePhysicalSegmentElement sphere{};
    sphere.firstCopy = sphere.secondCopy = center;
    sphere.minimum = {center.x-radius, center.y-radius, center.z-radius};
    sphere.maximum = {center.x+radius, center.y+radius, center.z+radius};
    sphere.radius = radius;
    sphere.radiusSquared = radius*radius;
    sphere.lengthSquared = 1.e-10f;
    sphere.length = std::sqrt(sphere.lengthSquared);
    Vector contact{}, surface{}, direction{};
    float separation = 0;
    auto& meshes = raceVideo.get<NativeVehicleGroundMeshes, 0x450>();
    return (lrc::game::TraceGroundElements(&meshes, nullptr, &sphere, &contact, &surface, &separation, &direction)&0xff) != 0;
}

void __fastcall advanceMounted(SmoothedFollow* camera, void*, float dt) {
    auto& state = camera->state;
    if (!state.target) return;
    updateAlternate(state, camera->alternate);
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    const auto velocity = controllerVector(state, 8), angular = controllerVector(state, 0xc);
    const auto* m = basis.columns;
    const double speed = double(velocity.x)*m[6] + double(velocity.y)*m[7] + double(velocity.z)*m[8];
    camera->angle = speed > 2.777778f ? (std::min)(1.f, camera->angle + dt)
                                     : (std::max)(0.f, camera->angle - dt);
    updateFollowLimits(camera, nullptr, dt, &basis, &velocity, &angular);
    const Vector origin{m[9],m[10],m[11]};
    const auto relative = [&](Vector point) {
        return Vector{point.x-origin.x,point.y-origin.y,point.z-origin.z};
    };
    const auto absolute = [&](Vector delta) {
        return Vector{delta.x+origin.x,delta.y+origin.y,delta.z+origin.z};
    };
    const auto separation = relative(cameraPosition(state));
    if (double(separation.x)*separation.x + double(separation.y)*separation.y + double(separation.z)*separation.z > 6400)
        guiMethod<void (__thiscall*)(SmoothedFollow*)>(camera, 0x10)(camera);

    Vector eye;
    if (camera->active) smoothOffset(camera, nullptr, &eye, &camera->cameraOffset, &basis, &velocity);
    else eye = absolute({camera->weight, camera->history[0], camera->history[1]});
    Vector target = mountedTarget(*camera, origin, eye);
    const auto clip = [&] {
        if (!camera->clip) return;
        traceMountedCamera(camera, nullptr, &eye, &target);
        avoidMountedVehicles(camera, nullptr, &eye, &target);
    };
    clip();
    auto offset = relative(eye);
    const Vector focus = relative(target);
    smoothOrbit(camera, nullptr, &offset, &focus, dt);
    eye = absolute(offset);
    target = absolute(focus);
    const float rate = testEye(eye, camera->clipAdjustment) ? -1.2f : 1.2f;
    camera->scale = (std::clamp)(float(rate*double(dt) + camera->scale), .2f, 1.f);
    clip();
    std::memcpy(state.transform.columns+9, &eye, sizeof eye);
    target = mountedTarget(*camera, origin, eye);
    if (camera->active) {
        const auto current = relative(eye);
        camera->weight = current.x;
        camera->history[0] = current.y;
        camera->history[1] = current.z;
    }
    auto& history = camera->distance;
    pushSample(history, followRoll(state, camera->rotation, camera->rotationThreshold));
    const float roll = history.total/history.size;
    lrc::foundation::Vector4 shake{};
    using Speed = float (__thiscall*)(NativeScoreVehicleController*);
    const bool active = camera->active &&
        interpolateShake(camera->shakes, guiMethod<Speed>(state.target, 0x18)(state.target), &shake);
    finishFollow(state, eye, target, roll, dt, active ? &shake : nullptr);
    camera->enabled = 0;
    const auto* car = reinterpret_cast<const NativePhysicalVehicleStorage*>(
        reinterpret_cast<const Byte*>(state.target) - offsetof(NativeScoreVehicle, controller));
    const float boost = (std::max)(car->torqueBoost, readMember<float>(car, 0x824));
    setPerspective(float(state.scale + double(boost)*camera->angle*(double(camera->nitroScale)-state.scale)));
}
} // namespace camera_state
} // namespace
