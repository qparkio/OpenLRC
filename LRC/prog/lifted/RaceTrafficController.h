#pragma once
#include "RaceTrafficTypes.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/GameVehiclePhysicsControls.h"
#include "game/GamePlayerInput.h"
#include "game/ScoreReplayServices.h"
#include "integration/GameApplicationSceneLoadingCalls.h"
#include <new>
#include <cmath>

namespace {
namespace traffic {
float turnToPoint(const NativeScoreTransform& pose, const NativeScoreVector& target) {
    const auto* m = pose.columns;
    double x = double(target.x)-m[9], z = double(target.z)-m[11];
    double fx = m[6], fz = m[8];
    const double distance = std::sqrt(x*x+z*z);
    const double length = std::sqrt(fx*fx+fz*fz);
    if (distance) { x /= distance; z /= distance; }
    if (length) { fx /= length; fz /= length; }
    return float(std::atan2(x*fz-fx*z, x*fx+z*fz));
}

void driveVehicle(NativeScoreVehicle* car, const TrafficDriveCommand& cmd) {
    using namespace lrc::game;
    auto& vehicle = *reinterpret_cast<NativePhysicalVehicleStorage*>(car);
    SetPhysicalVehicleResetValue(car, nullptr, cmd.throttle);
    SetPhysicalVehicleResetRates(car, nullptr, cmd.brake);
    vehicle.field4d8 = cmd.handbrake ? 1 : 0;
    if (cmd.handbrake) {
        if (cmd.mode != 2) SetPhysicalVehicleTurn(car, nullptr, 0);
        SetPhysicalVehicleResetRate(car, nullptr, vehicle.field4cc, 1);
        SetPhysicalVehicleResetRate(car, nullptr, vehicle.field4d0, 1);
    } else if (cmd.mode == 2) {
        SetPhysicalVehicleTurn(car, nullptr, cmd.steering);
    } else {
        const auto turn = turnToPoint(vehicle.base.currentTransform, cmd.target);
        const bool reversing = (PhysicalVehicleDirectionNegative(car, nullptr) & 0xff) != 0;
        SetPhysicalVehicleTurn(car, nullptr, reversing ? -turn : turn);
    }
}

void rotateBodies(NativeScoreVehicle& car, float angle, bool aroundX) {
    if (!angle) return;
    auto* segment = lrc::game::VehicleSelectedSegment(&car);
    if (!segment) return;
    const double c = float(std::cos(double(angle))), s = float(std::sin(double(angle)));
    for (int i = 0; i < segment->bodyIndexCount; ++i) {
        const int index = segment->bodyIndices[i];
        if (index < 0 || index >= car.bodyCount) continue;
        auto& body = car.bodies[index];
        const auto& p = body.position;
        const NativeScoreVector rotated = aroundX
            ? NativeScoreVector{p.x, float(c*p.y+s*p.z), float(c*p.z-s*p.y)}
            : NativeScoreVector{float(c*p.x+s*p.y), float(c*p.y-s*p.x), p.z};
        body.position = body.previous = rotated;
    }
}

void applyTrafficPose(NativeScoreVehicle& car, const TrafficDriveCommand& cmd, float step) {
    auto& physical = *reinterpret_cast<NativePhysicalVehicleStorage*>(&car);
    auto transform = cmd.transform;
    // GameTraffic passes the opposite forward axis.
    for (int i = 6; i < 9; ++i) transform.columns[i] = -transform.columns[i];
    const auto& initial = physical.base.initialBodyPositions;
    if (initial.count < car.bodyCount) return;
    for (int i = 0; i < car.bodyCount; ++i) {
        auto& body = car.bodies[i];
        body.position = body.previous = initial.entries[i];
    }
    rotateBodies(car, cmd.firstParameter, false);
    rotateBodies(car, cmd.secondParameter, true);
    car.methods->applyTransform(&car, &transform);
    physical.turning.steeringAngle = cmd.steering;
    lrc::game::SetSceneVehicleMotion(car, cmd.velocity, step);
    const auto* forward = transform.columns + 6;
    const auto& v = cmd.velocity;
    const auto speed = double(v.x)*forward[0] + double(v.y)*forward[1] + double(v.z)*forward[2];
    for (int i = 0; i < physical.wheels.count; ++i)
        physical.wheels.entries[i].replayValueD4 = float(2*speed);
}

void __fastcall advanceTrafficController(TrafficCarController* controller, void*, float step) {
    auto* car = controller->player.vehicle;
    const auto& cmd = controller->command;
    if (!car || (car->flags250 & 0x10000) || !cmd.mode) return;
    if (controller->active) controller->elapsed += step;
    if (car->flags250 & 0x800) {
        if (cmd.mode == 3) {
            applyTrafficPose(*car, cmd, step);
        } else {
            auto& wheels = reinterpret_cast<NativePhysicalVehicleStorage*>(car)->wheels;
            for (int i = 0; i < wheels.count; ++i) {
                auto& wheel = wheels.entries[i];
                wheel.driveImpulse = wheel.replayValueD4 = 0;
            }
        }
    } else if (cmd.mode == 1 || cmd.mode == 2) {
        driveVehicle(car, cmd);
    }

    auto& samples = controller->previousPositions;
    samples.count = 0;
    if (samples.appendUninitialized(car->bodyCount) < 0) throw std::bad_alloc();
    for (int i = 0; i < samples.count; ++i) samples.entries[i] = car->bodies[i].position;
    controller->active = 1;
    controller->elapsed = 0;
}
} // namespace traffic
} // namespace
