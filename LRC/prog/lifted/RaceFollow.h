#pragma once
#include "RaceChase.h"

namespace {
namespace camera_state {
void updateAlternate(State& state, lrc::game::NativeReplaySceneStage* alternate) {
    if (!alternate) return;
    if (state.enabled) writeMember(alternate, 0xc, Byte{0});
    else state.enabled = 1;
}

Vector cameraPosition(const State& state) {
    const auto* m = state.transform.columns;
    return {m[9], m[10], m[11]};
}

bool needsReset(const State& camera, const Transform& basis) {
    const auto* a = camera.transform.columns;
    const auto* b = basis.columns;
    const double x = double(a[9])-b[9], y = double(a[10])-b[10], z = double(a[11])-b[11];
    return x*x + y*y + z*z > 1600;
}

Vector steeringTarget(const Follow& camera, const Transform& basis) {
    const auto* control = camera.state.target;
    const auto* vehicle = reinterpret_cast<const Byte*>(control) - offsetof(NativeScoreVehicle, controller);
    const double angle = (double(readMember<float>(vehicle, 0x2a8)) /
                          readMember<float>(vehicle, 0x2ac) + .5) * camera.wheelAngle;
    const double c = std::cos(angle), s = std::sin(angle);
    const auto* m = basis.columns;
    const auto& d = camera.targetOffset;
    const auto row = [&](int i) {
        const float side = float(m[i]*c + m[i+6]*s);
        const float forward = float(m[i+6]*c - m[i]*s);
        return float(double(forward)*d.z + m[i+9] + double(m[i+3])*d.y + double(side)*d.x);
    };
    return {row(0), row(1), row(2)};
}

float followRoll(const State& camera, float rotation, float threshold) {
    if (!rotation) return 0;
    const double yaw = double(controllerVector(camera, 0xc).y)*rotation;
    if (std::abs(yaw) <= threshold) return 0;
    return float((yaw + (yaw < 0 ? threshold : -threshold)) * std::abs(yaw + (yaw < 0 ? threshold : -threshold)));
}

void finishFollow(State& state, Vector eye, Vector target, float roll, float dt,
                  const lrc::foundation::Vector4* shake) {
    if (shake) {
        aimCamera(&state, nullptr, &eye, &target, 0);
        const float offset = cameraNoise()*shake->z;
        applyCameraShake(&state.transform, &eye, &target, shake->y, float(.1*shake->y));
        roll += offset;
    }
    aimCamera(&state, nullptr, &eye, &target, roll);
    if (shake) advanceCameraNoise(shake->w*dt);
}

void __fastcall advanceFollow(Follow* camera, void*, float dt) {
    auto& state = camera->state;
    if (!state.target) return;
    updateAlternate(state, camera->alternate);
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    if (camera->boundToCar) {
        auto mount = raceWorldTransform.get<Transform, 0xe8>();
        const auto* driver = readMember<const Transform*>(state.target, 0x424);
        std::copy_n(driver->columns+9, 3, mount.columns+9);
        basis = lrc::game::ComposeLocalTransform(basis, mount);
    }
    if (needsReset(state, basis)) guiMethod<void (__thiscall*)(Follow*)>(camera, 0x10)(camera);

    Vector target = steeringTarget(*camera, basis), desired;
    followOffset(camera, nullptr, &desired, &camera->cameraOffset, &basis);
    auto clip = [&](Vector& eye) {
        if (!camera->clip) return;
        traceChaseCamera(camera, nullptr, &eye, &target);
        avoidChaseVehicles(camera, nullptr, &eye, &target);
    };
    clip(desired);
    const Vector from = cameraPosition(state);
    Vector eye;
    followSpring(camera, nullptr, &eye, &from, &desired, dt);
    clip(eye);
    std::memcpy(state.transform.columns+9, &eye, sizeof eye);
    const float sample = followRoll(state, camera->rotation, camera->rotationThreshold);
    auto& previous = camera->samples[camera->cursor];
    camera->total = float(double(camera->total)-previous+sample);
    previous = sample;
    if (++camera->cursor >= camera->size) camera->cursor = 0;
    const float roll = camera->total/camera->size;
    using Speed = float (__thiscall*)(NativeScoreVehicleController*);
    const float speed = guiMethod<Speed>(state.target, 0x18)(state.target);
    lrc::foundation::Vector4 shake{};
    const bool active = sampleShake(camera, nullptr, speed, &shake) != 0;
    finishFollow(state, eye, target, roll, dt, active ? &shake : nullptr);
}
} // namespace camera_state
} // namespace
