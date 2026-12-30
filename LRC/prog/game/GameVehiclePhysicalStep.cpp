#include "GameVehiclePhysicalStep.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalDamage.h"
#include "GameVehiclePhysicsControls.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameCarDynamics.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include <algorithm>
#include <cmath>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Vehicle = NativePhysicalVehicleStorage;

void applyBodyControl(Vehicle& vehicle, float squaredStep) {
    auto* v = reinterpret_cast<NativeScoreVehicle*>(&vehicle);
    using Query = int (__thiscall*)(NativeScoreVehicle*);
    if (std::uint8_t(reinterpret_cast<Query>(v->methods->unknown58[6])(v))) return;
    auto& bodies = vehicle.base.bodies;
    const auto& input = vehicle.turning;
    if (input.jump > 0) {
        const double lift = double(input.jump) * vehicle.jumpAcceleration * squaredStep;
        for (int i = 0; i < bodies.count; ++i) {
            auto& p = bodies.entries[i].position;
            p.y = float(p.y + lift);
        }
    }

    // A nonzero roll takes priority over pitch for this simulation step.
    const int axis = input.roll != 0 ? 2 : 0;
    const auto control = axis == 2 ? input.roll : input.pitch;
    if (control != 0) {
        auto* segment = VehicleSelectedSegment(v);
        NativeScoreTransform basis;
        VehicleBodyTransform(segment, nullptr, &basis, bodies.entries);
        const auto pose = ComposeLocalTransform(basis, segment->captureTransform);
        const Vector origin = vehicle_math::axis(pose, 3);
        Vector omega = vehicle_math::axis(pose, axis).unit() *
            (-double(vehicle.rollAcceleration) * control * squaredStep);
        omega.x = float(omega.x);
        omega.y = float(omega.y);
        for (int i = 0; i < bodies.count; ++i) {
            auto& p = bodies.entries[i].position;
            const Vector delta = Vector(p) - origin;
            p = (Vector(p) + omega.cross(delta)).store();
        }
    }
}

void advanceWheels(Vehicle& vehicle, float step) {
    const float turn = vehicle.turning.steeringAngle;
    if (vehicle.wheelAngleSampleCount > 0) {
        auto& sample = vehicle.wheelAngleSamples[vehicle.wheelAngleSampleCursor];
        vehicle.wheelAngleSampleValue = float(double(vehicle.wheelAngleSampleValue) - sample + turn);
        sample = turn;
        if (++vehicle.wheelAngleSampleCursor >= vehicle.wheelAngleSampleCount)
            vehicle.wheelAngleSampleCursor = 0;
    }
    const float s = float(std::sin(double(turn)));
    const float c = float(std::cos(double(turn)));
    constexpr float fullTurn = 6.28318530718f;
    const auto& list = vehicle.wheels;
    auto* wheels = reinterpret_cast<NativePhysicalFactoryWheel*>(list.entries);
    for (int i = 0; i < list.count; ++i) {
        auto& wheel = wheels[i];
        if (wheel.steerable) {
            const Vector v = wheel.relativePosition;
            wheel.position = Vector{c * v.x - s * v.z, v.y, s * v.x + c * v.z}.store();
        }
        const double turns = (double(wheel.replayValueD4) * step + wheel.replayValueCC) / fullTurn;
        wheel.replayValueCC = float((turns - std::floor(turns)) * fullTurn);
    }
    using WheelContact = int (__thiscall*)(NativeScoreVehicle*, int, const NativeScoreVector*, NativeScoreVector*);
    auto* v = reinterpret_cast<NativeScoreVehicle*>(&vehicle);
    for (int i = 0; i < list.count; ++i)
        reinterpret_cast<WheelContact>(v->methods->unknown24[5])(v, i, nullptr, nullptr);
}
} // namespace

int __fastcall ResolvePhysicalWheelContact(NativePhysicalVehicleStorage* vehicle, void*, int index,
        const NativeScoreVector* from, NativeScoreVector* to) {
    auto& contact = vehicle->wheels.entries[index].contact;
    if (!from || !to) {
        contact = 0;
        return 0;
    }
    const auto delta = Vector(*to) - *from;
    const double limit = vehicle->wheelMaximumDeformation;
    const double length = delta.length();
    const double fraction = length / limit;
    if (fraction > 1) {
        const Vector direction = length == 0 ? Vector{} : delta / float(length);
        *to = (Vector(*to) - direction * limit).store();
        contact = 1;
        return 0;
    }
    const double response = fraction > 0.5 ? (fraction + 0.5) / 1.5 : fraction * 1.3333333730697632f;
    if (response > contact) contact = float(response);
    return 1;
}

void __fastcall BeginPhysicalVehicleStep(NativePhysicalVehicleStorage* vehicle) {
    auto* v = reinterpret_cast<NativeScoreVehicle*>(vehicle);
    const auto& clock = GameVehiclePhysicsControls::Required().state;
    const float dt = clock.timestep, squared = clock.timestepSquared;
    if (!IsCarDynamicsActive()) {
        v->methods->impactEffects(v);
        auto& control = vehicle->materialControl;
        control.materialClass = control.rollingWheel = -1;
        control.contactValue = -1;
    }
    auto& classes = vehicle->peakImpacts;
    if (classes.count > 0) std::fill_n(classes.entries, classes.count, 0.0f);
    vehicle->airborne = vehicle->field5ad = vehicle->cleanLandingAirborne = 1;
    if (vehicle->base.flags & 1) return;
    FilterPhysicalVelocity(vehicle);
    if (!(vehicle->base.flags & 0x10000)) {
        applyBodyControl(*vehicle, squared);
        advanceWheels(*vehicle, dt);
    }
    vehicle->skidValue = 0;
    vehicle->shakeFactor = 0;
    vehicle->shakeSamples = 0;
    const double distance = Vector(vehicle->base.velocity).length() * dt;
    vehicle->travelDistance = float(vehicle->travelDistance + distance);
    vehicle->accumulatedDistance = float(vehicle->accumulatedDistance + distance);
    auto* wheels = reinterpret_cast<NativePhysicalFactoryWheel*>(vehicle->wheels.entries);
    for (int i = 0; i < vehicle->wheels.count; ++i) {
        auto& wheel = wheels[i];
        wheel.stepValue = 0;
        wheel.travelDistance += float(distance);
        wheel.accumulatedDistance += float(distance);
    }
}
} // namespace lrc::game
