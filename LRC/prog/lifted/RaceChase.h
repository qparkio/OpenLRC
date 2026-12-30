#pragma once
#include "RaceCameraAim.h"

namespace {
namespace camera_state {
Vector controllerVector(const State& state, unsigned slot) {
    Vector result{};
    using Get = void (__thiscall*)(NativeScoreVehicleController*, Vector*);
    guiMethod<Get>(state.target, slot)(state.target, &result);
    return result;
}

void turnChase(Chase& camera, const Vector& motion) {
    auto& angle = camera.rotation[0];
    auto& cosine = camera.rotation[1];
    auto& sine = camera.rotation[2];
    auto& direction = camera.rotation[3];
    const bool reverse = cosine >= 0 ? motion.x > camera.reverseThreshold : motion.x >= camera.forwardThreshold;
    if ((reverse && cosine >= 1) || (!reverse && cosine <= -1)) return;
    if (cosine == (reverse ? -1 : 1)) {
        if (motion.z > 0) direction = -camera.elasticity;
        else if (motion.z < 0) direction = camera.elasticity;
    }
    const double next = double(angle) + (reverse ? camera.rotateSpeed : -camera.rotateSpeed);
    if ((reverse && next > 0) || (!reverse && next < -3.1415927f)) {
        angle = reverse ? 0 : -3.1415927f;
        cosine = reverse ? 1 : -1;
        sine = 0;
        direction = -direction;
    } else {
        angle = float(next);
        cosine = float(std::cos(next));
        sine = float(direction*std::sin(next));
    }
}

Vector fromCar(const Transform& basis, const lrc::foundation::Vector2& offset) {
    const auto* m = basis.columns;
    const auto get = [&](int row) {
        return float(double(m[6+row])*offset.x + m[9+row] + double(m[3+row])*offset.y);
    };
    return {get(0), get(1), get(2)};
}

// The original chase camera has an uncapped spring. Its velocity is damped
// in the previous view basis, then integrated in world space.
Vector integrateChase(Chase& camera, const Vector& desired, float step) {
    const auto& transform = camera.state.transform;
    const auto* m = transform.columns;
    const double x = double(desired.x) - m[9], y = double(desired.y) - m[10], z = double(desired.z) - m[11];
    const float distance = float(std::sqrt(x*x + y*y + z*z));
    const auto axes = lrc::game::inverseAxes(transform);
    const auto project = [&](const Vector& d, int i, bool speed = false) {
        const double xx = speed && i ? axes[i] : float(axes[i]);
        const double zz = speed || i == 1 ? axes[i+6] : float(axes[i+6]);
        return d.x*xx + d.y*double(float(axes[i+3])) + d.z*zz;
    };
    const auto world = [&](int i, double a, double b, double c) {
        if (i) return m[i]*double(float(a)) + m[i+3]*double(float(b)) + m[i+6]*double(float(c));
        return m[i]*a + m[i+3]*b + m[i+6]*c;
    };
    const Vector delta{float(x), float(y), float(z)};
    const double vx = project(camera.velocity, 0, true)*camera.friction.x;
    const double vy = double(float(project(camera.velocity, 1, true)))*camera.friction.y;
    const double vz = double(float(project(camera.velocity, 2, true)))*camera.friction.z;
    const double ax = project(delta, 0)*(double(step)*camera.spring.x);
    const double ay = float(project(delta, 1))*(double(step)*camera.spring.y);
    const double az = float(project(delta, 2))*(double(step)*camera.spring.z);
    const double strength = distance < camera.linearSpring ? 1 : double(distance)+1-camera.linearSpring;
    const auto update = [&](int row) {
        const float damping = float(world(row,vx,vy,vz));
        const double acceleration = world(row, ax, ay, az);
        return damping + (row ? float(acceleration) : acceleration)*strength;
    };
    const double dx = update(0), dy = update(1), dz = update(2);
    camera.velocity = {float(dx), float(dy), float(dz)};
    return {float(m[9]+step*float(dx)), float(m[10]+step*dy), float(m[11]+step*dz)};
}

void __fastcall advanceChase(Chase* camera, void*, float dt) {
    auto& state = camera->state;
    if (!state.target) return;
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    const auto* m = basis.columns;
    const auto* old = state.transform.columns;
    const double x = double(old[9])-m[9], y = double(old[10])-m[10], z = double(old[11])-m[11];
    if (x*x + y*y + z*z > 400) guiMethod<void (__thiscall*)(Chase*)>(camera, 0x10)(camera);
    if (camera->rotatable) turnChase(*camera, controllerVector(state, 8));

    Vector desired;
    chasePosition(camera, nullptr, &desired, &basis);
    const auto clip = [&](Vector& eye, float radius) {
        if (!camera->clip) return;
        const Vector center = fromCar(basis, camera->clipTarget);
        traceCameraGround(&eye, &center, radius);
        copyCameraResult(&eye);
    };
    clip(desired, camera->verticalRadius);
    const float step = dt/camera->timeDivisor;
    auto eye = integrateChase(*camera, desired, step);
    clip(eye, camera->radius);

    const Vector target = fromCar(basis, camera->target);
    float roll = float((double(m[3])*m[8] - double(m[5])*m[6])*camera->turnDiv);
    if (camera->turnRotation) {
        const double turn = double(controllerVector(state, 0xc).y)*camera->turnRotation;
        if (std::abs(turn) > camera->turnThreshold)
            roll = float((roll + turn) + (turn < 0 ? camera->turnThreshold : -camera->turnThreshold));
    }
    const double weight = (std::min)(1.0, (1.0-camera->rollInertia)*step/.01);
    camera->roll = float(roll*weight + camera->roll*(1-weight));
    aimCamera(&state, nullptr, &eye, &target, camera->roll);
}
} // namespace camera_state
} // namespace
