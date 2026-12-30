#include "GameVehiclePhysicalCallbacks.h"
#include "integration/GameFoundationBridge.h"
#include "GameVehiclePhysicalInertia.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehiclePhysicsControls.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"

namespace lrc::game {
namespace {
using vehicle_math::Vector;

// A vehicle samples all its points in order. A segment indexes a subset
// of the same array. Their recorded tensors have different rounding at
// the partial sums: XY for the vehicle, ZZ for the segment.
template<bool segment>
void massProperties(const NativeReplayBody* bodies, const int* indices, int count,
                    double inverseMass, NativeScoreVector& center, NativeScoreVector& previous,
                    float* inertia, NativeScoreVector& momentum) {
    auto point = [&](int i) -> const NativeReplayBody& {
        return bodies[segment ? indices[i] : i];
    };
    center = previous = {};
    for (int i = 0; i < count; ++i) {
        const auto& p = point(i);
        center = (Vector(center) + Vector(p.position) * p.weight).store();
        previous = (Vector(previous) + Vector(p.previous) * p.weight).store();
    }
    center = (Vector(center) * inverseMass).store();
    previous = (Vector(previous) * inverseMass).store();

    double xx = 0, yy = 0, zz = 0, xy = 0, xz = 0, yz = 0;
    momentum = {};
    for (int i = 0; i < count; ++i) {
        const auto& p = point(i);
        const auto r = Vector(p.position) - center;
        const double w = p.weight;
        const auto [x,y,z] = r;
        xx = float(xx + w * (y*y + z*z));
        yy += w * (z*z + x*x);
        zz += w * (x*x + y*y);
        xy -= w * x * y;
        if constexpr (segment) zz = float(zz);
        else xy = float(xy);
        xz = float(xz - w * x * float(z));
        yz = float(yz - w * y * float(z));
        const auto displacement = Vector(p.position) - p.previous;
        momentum = (Vector(momentum) + r.cross(displacement) * w).store();
    }
    inertia[0] = float(xx);
    inertia[4] = float(yy);
    inertia[8] = float(zz);
    inertia[1] = inertia[3] = float(xy);
    inertia[2] = inertia[6] = float(xz);
    inertia[5] = inertia[7] = float(yz);
}

Vector angularStep(const NativeScoreTransform& tensor, const NativeScoreVector& momentum) {
    const auto m = inverseAxes(tensor);
    return {
        m[6] * momentum.z + float(m[3]) * double(momentum.y) + float(m[0]) * double(momentum.x),
        m[7] * momentum.z + m[4] * momentum.y + float(m[1]) * double(momentum.x),
        m[8] * momentum.z + m[5] * momentum.y + float(m[2]) * double(momentum.x)
    };
}
} // namespace

void __fastcall VehicleWeightedState(NativeScoreVehicle* vehicle, void*, NativeScoreVector* center,
        NativeScoreVector* previous, float* inertia, NativeScoreVector* momentum) {
    massProperties<false>(vehicle->bodies, nullptr, vehicle->bodyCount, vehicle->inverseTotalWeight,
                          *center, *previous, inertia, *momentum);
}

void __fastcall SegmentWeightedState(const NativeReplaySegment* segment, void*, NativeScoreVector* center,
        NativeScoreVector* previous, float* inertia, NativeScoreVector* momentum, const NativeReplayBody* bodies) {
    massProperties<true>(bodies, segment->bodyIndices, segment->bodyIndexCount, segment->inverseWeight,
                         *center, *previous, inertia, *momentum);
}

void __fastcall UpdatePhysicalVelocities(NativeScoreVehicle* vehicle, void*, float dt) {
    NativeScoreVector center, previous, momentum;
    NativeScoreTransform tensor{};
    SegmentWeightedState(VehicleSelectedSegment(vehicle), nullptr, &center, &previous, tensor.columns,
                         &momentum, vehicle->bodies);
    vehicle->velocity = ((Vector(center) - previous) / dt).store();
    auto& object = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
    object.angularVelocity = (angularStep(tensor, momentum) / dt).store();
}

void __fastcall IntegrateWheelSpeed(NativePhysicalVehicleStorage* vehicle) {
    const auto& state = GameVehiclePhysicsControls::Required().state;
    const double step = state.timestep;
    auto* wheels = reinterpret_cast<NativePhysicalFactoryWheel*>(vehicle->wheels.entries);
    for (int i = 0; i < vehicle->wheels.count; ++i) {
        auto& wheel = wheels[i];
        double speed = double(wheel.driveImpulse) / wheel.inertia + wheel.replayValueD4;
        const double brake = i < 8 ? vehicle->resetRates[i] : 0;
        if (brake > 0) {
            double resistance = (vehicle->brakeTorque * step) / (double(wheel.inertia) * state.physicalMode);
            if (vehicle->field4d8) resistance *= vehicle->handBrakeTorqueMultiplier;
            resistance *= brake;
            if (speed > resistance) speed -= resistance;
            else if (speed < -resistance) speed += resistance;
            else speed = 0;
        }
        const double limit = wheel.maximumSpeed;
        wheel.replayValueD4 = float(speed > limit ? limit : speed < -limit ? -limit : speed);
    }
}

// Split torque equally at each differential, even if a branch has no wheel.
// The left branch recurses and the right branch continues the traversal.
void __fastcall ApplyPhysicalWheelTorque(NativeScoreVehicle* vehicle, void*, float impulse, int index) {
    while (index >= 0) {
        const auto& node = vehicle->transferNodes[index];
        impulse *= .5f;
        if (node.leftKind == 2) ApplyPhysicalWheelTorque(vehicle, nullptr, impulse, node.left);
        else if (node.leftKind == 1) vehicle->wheels[node.left].driveImpulse += impulse;
        if (node.rightKind == 1) vehicle->wheels[node.right].driveImpulse += impulse;
        if (node.rightKind != 2) break;
        index = node.right;
    }
}
namespace {
using Vehicle = NativePhysicalVehicleStorage;

void adjustDrivenWheels(Vehicle& car, double correction) {
    auto* wheels = reinterpret_cast<NativePhysicalFactoryWheel*>(car.wheels.entries);
    for (int i = 0; i < car.wheels.count; ++i) {
        auto& wheel = wheels[i];
        if (wheel.powered) wheel.replayValueD4 = float(wheel.replayValueD4 + correction);
    }
}

double availableTorque(const Vehicle& car, double rpm, double torque) {
    torque -= rpm * (car.engineFrictionX + std::abs(rpm) * car.engineFrictionY);
    const double limit = car.torqueFadeStart;
    const auto speedSquared = Vector(car.base.velocity).squared();
    if (car.replayMultiplier > 0 && speedSquared > limit * limit) {
        const double fade = (car.torqueFadeEnd - std::sqrt(speedSquared)) / (car.torqueFadeEnd - limit);
        torque *= fade > 0 ? fade : 0;
    }
    return torque;
}

void updateGear(Vehicle& car, float rpm, double step, int substeps) {
    const auto& gears = car.working;
    const int oldGear = int(car.gearboxRatioIndex);
    int gear = oldGear;
    float ratio = std::abs(car.replayMultiplier);
    if (gears.count) {
        if (car.gearShiftRemaining > 0) {
            car.gearShiftRemaining = float(car.gearShiftRemaining - step / substeps);
        } else {
            // Each configured gear stores ratio, downshift and upshift thresholds.
            const auto& range = gears.entries[gear];
            bool change = false;
            if (rpm < range.y) {
                if (gear > 0) { --gear; change = true; }
            } else if (rpm > range.z) {
                if (gears.count < car.gearLimit) {
                    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
                    diagnostics.SetContext("../..\\LRC/prog/car\\vehicle.cpp", 0x65a);
                    diagnostics.FatalWithShutdown("gear count %d, limit gear %g",
                        gears.count, double(car.gearLimit));
                }
                if (double(car.gearLimit) - 1 > gear && gear + 1 < gears.count) {
                    // In reverse the shift timer restarts even if we stay in first gear.
                    gear = car.replayMultiplier < 0 ? 0 : gear + 1;
                    change = true;
                }
            }
            if (change) {
                car.gearboxRatioIndex = gear;
                ratio = gears.entries[gear].x;
                car.gearShiftRemaining = car.gearboxSwitchTime;
            }
        }
    } else {
        // With no discrete ratios the original continuously tracks the best engine speed.
        const double low = double(car.engineMinimumRpm) * .01f;
        if (rpm < car.engineMinimumRpm && rpm < low) rpm = float(low);
        const double change = (double(car.engineBestRpm) / rpm - 1) * ratio;
        const double next = ratio + change * car.gearboxTransmissionSpeed * step / substeps;
        ratio = next < car.gearboxMinimumTransmission ? car.gearboxMinimumTransmission :
            (float(next) > car.gearboxMaximumTransmission ? car.gearboxMaximumTransmission : float(next));
    }
    car.replayMultiplier = car.replayMultiplier < 0 ? -ratio : ratio;
    if (gear != oldGear) PlayPhysicalShiftSound(&car, nullptr, gear > oldGear);
}
} // namespace

void __fastcall AdvancePhysicalTransmission(NativeScoreVehicle* vehicle) {
    auto& car = *reinterpret_cast<Vehicle*>(vehicle);
    const auto& state = GameVehiclePhysicsControls::Required().state;
    const double step = state.timestep;
    const int substeps = state.physicalMode;
    for (int i = 0; i < car.wheels.count; ++i) {
        auto& wheel = car.wheels.entries[i];
        const double omega = wheel.replayValueD4;
        const double friction = (std::abs(omega) * car.gearboxFrictionY + car.gearboxFrictionX) * omega;
        wheel.driveImpulse = float(wheel.driveImpulse + friction * step / -substeps);
    }
    const auto engineSpeed = [&] {
        return VehicleTransferValue(vehicle, nullptr, car.transferNode) * car.replayMultiplier;
    };
    float rpm = float(engineSpeed());
    if (rpm < 0) {
        adjustDrivenWheels(car, float(-double(rpm) / car.replayMultiplier));
        rpm = 0;
    } else if (rpm > car.engineMaximumRpm) {
        adjustDrivenWheels(car, float((double(car.engineMaximumRpm) - rpm) / car.replayMultiplier));
        rpm = car.engineMaximumRpm;
    }
    if (rpm < 0) rpm = 0;
    const double engine = PhysicalVehicleTorque(vehicle, nullptr, rpm);
    const double torque = availableTorque(car, rpm, engine * car.resetValue);
    const float impulse = float(torque * car.replayMultiplier * step / substeps);
    ApplyPhysicalWheelTorque(vehicle, nullptr, impulse, car.transferNode);
    IntegrateWheelSpeed(&car);
    if (car.automaticGearbox) updateGear(car, rpm, step, substeps);

    // Check the speed again using the new transmission ratio.
    const double after = engineSpeed();
    if (after < 0) adjustDrivenWheels(car, -after / car.replayMultiplier);
    else if (after > car.engineMaximumRpm)
        adjustDrivenWheels(car, (car.engineMaximumRpm - after) / car.replayMultiplier);
}
} // namespace lrc::game
