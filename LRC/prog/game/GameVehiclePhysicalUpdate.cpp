#include "GameVehiclePhysicsControls.h"
#include "GameVehiclePhysicalStep.h"
#include "GameVehiclePhysicalReset.h"
#include "GameVehiclePhysicalParticles.h"
#include "integration/GameCameraSelection.h"
#include "GameVehiclePhysicalUpdate.h"
#include "GameVehiclePhysicalMethods.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalFrame.h"
#include "GameVehiclePhysicalDamage.h"
#include "GameVehiclePhysicalCallbacks.h"
#include "GameAISourceBindings.h"
#include "GameAIPlayer.h"
#include "GameCarDynamics.h"
#include "GamePhysicalMath.h"
#include "GamePhysicalVector.h"
#include "integration/GameApplicationScene.h"
#include "integration/GameGarageTextureCapture.h"
#include "integration/GameActorEngine.h"
#include "integration/GameInputShortcuts.h"
#include "core/GuiShortcuts.h"
#include <algorithm>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Car = NativePhysicalCarStorage;
using Pose = NativeScoreTransform;

NativeScoreVehicle* asVehicle(Car& car) {
    return reinterpret_cast<NativeScoreVehicle*>(&car);
}

Pose transform(Car& car) {
    Pose pose;
    auto* v = asVehicle(car);
    v->methods->writeTransform(v, &pose);
    return pose;
}

bool counterSteering(Car& car, double yaw) {
    if (car.base.turning.steeringAngle * yaw < 0) return true;
    auto& owner = *car.gameOwner;
    if (std::uint8_t(owner.methods->query(&owner, 0x434364eb))) {
        if (!yaw) return false;
        int code = GameVehiclePhysicalRuntime::Required().state.inputCodes[yaw > 0 ? 0 : 1];
        return input::IsGuiShortcutPressed(code, GameInputShortcutServices::Required().runtime);
    }
    return std::uint8_t(owner.methods->query(&owner, 0x24f815d4)) &&
        std::uint8_t(CanAIPlayerUseStyle(reinterpret_cast<NativeAIPlayer*>(&owner), nullptr));
}

void applyDrift(Car& car, float dt) {
    if (!car.driftEnabled || !car.gameOwner) return;
    car.drifting = 0;
    const auto& limits = car.drift;
    if (car.contacts && Vector(car.contacts->total).length() > limits.impactLimit) return;

    const auto pose = transform(car);
    const auto up = vehicle_math::axis(pose, 1);
    auto& chassis = car.base;
    const Vector velocity(chassis.base.velocity);
    const double yaw = chassis.base.angularVelocity.y;
    const auto slopeLimit = nativeCos(.52359879f);
    const float sideways = float(vehicle_math::axis(pose, 0).dot(velocity));
    const bool correcting = counterSteering(car, yaw);
    if (!chassis.scratchCapacity || double(chassis.sampleSum) / chassis.scratchCapacity <= .01 ||
        std::abs(sideways) <= limits.sideSpeed || up.y <= slopeLimit || chassis.resetValue <= limits.gasLimit ||
        (!correcting && std::abs(chassis.turning.steeringAngle) >= limits.steeringLimit) ||
        std::abs(yaw) <= limits.yawLimit) return;

    const double turn = yaw * dt * (correcting ? limits.correction : limits.friction);
    if (!turn) return;
    // Ramp up from 30 to 70 km/h, rounding at the same two clipping points.
    const float speed = float((velocity.length() - 8.33333397f) / 11.11111164f);
    const double factor = 1.0 + (std::min)(0.f, (std::max)(0.f, speed) - 1.f);
    const auto rotation = (up * turn) * factor;
    const auto rounded = Vector(rotation.store());
    const auto center = vehicle_math::axis(pose, 3);
    auto& bodies = chassis.base.bodies;
    for (int i = 0; i < bodies.count; ++i) {
        auto& body = bodies.entries[i];
        const auto radius = Vector(body.position) - center;
        auto delta = rounded.cross(radius);
        delta.x = rounded.y * radius.z - rotation.z * radius.y;
        body.previous = (Vector(body.previous) + delta).store();
    }
    car.drifting = 1;
}

void advanceGesture(Car& car, float dt) {
    if (aiPlayerVehicle(aiLocalPlayer(), nullptr) != asVehicle(car)) return;
    const bool gesture = std::uint8_t(PhysicalWrongDirection(&car)) != 0;
    auto* control = car.driverControlState;
    if (!control) return;
    auto& stage = car.gestureStage;
    auto& elapsed = car.gestureElapsed;
    switch (stage) {
    case 0:
        if (gesture) {
            stage = 1;
            elapsed = 0;
            auto& state = GameVehiclePhysicalRuntime::Required().state;
            const auto scale = state.rendererPerspectiveScale;
            const auto halfFov = state.rendererProjectionHalfFov;
            control->methods->start(control);
            state.rendererPerspectiveScale = scale;
            state.rendererProjectionHalfFov = halfFov;
        }
        break;
    case 1:
        if (elapsed > car.gestureDelay) { stage = 2; elapsed = 0; }
        break;
    case 2:
        if (!gesture) { stage = 3; elapsed = 0; }
        break;
    case 3:
        if (elapsed > car.gestureDelay) { stage = 0; elapsed = 0; }
        break;
    }
    if (stage) {
        elapsed += dt;
        control->methods->advance(control, dt);
    }
}

void animateDriver(Car& car, const Pose& pose, float dt) {
    auto* driver = car.driver;
    if (!driver) return;
    advanceGesture(car, dt);
    auto* director = driver->methods->animationDirector(driver);
    auto& replay = ScoreReplayServices::Required();
    int index = -1;
    auto record = [&](int id, bool enabled) {
        if (index < 0) index = replay.VehicleIndex(asVehicle(car));
        struct DriverEvent {
            int car;
            std::uint8_t animation, active;
            std::uint16_t reserved;
        };
        const DriverEvent change{index, std::uint8_t(id), std::uint8_t(enabled), 0};
        replay.Emit(0x72767264, &change, sizeof(change));
    };
    const auto forward = vehicle_math::axis(pose, 2);
    if (car.contacts) {
        const Vector impulse(car.contacts->filtered);
        if (impulse.length() > 200 && impulse.unit().dot(forward) < -.5) {
            director->methods->activate(director, car.crashAnimation);
            if (replay.RecordingEnabled()) record(car.crashAnimation, true);
        }
    }

    auto update = [&](int animation, bool active, int flag) {
        if (replay.RecordingEnabled() && car.driverFlags[flag] != std::uint8_t(active)) record(animation, active);
        if (active) director->methods->activate(director, animation);
        else director->methods->deactivate(director, animation);
    };
    const Vector velocity(car.base.base.velocity);
    const double acceleration = (Vector(car.driverVelocity) - velocity).length() / dt;
    const bool fast = (acceleration > 40 && velocity.dot(forward) > .995f) || velocity.length() > 77.7777786f;
    update(car.accelerateAnimation, fast, 2);
    const bool gesture = std::uint8_t(PhysicalWrongDirection(&car)) != 0;
    update(car.gestureAnimation, gesture, 0);
    auto* state = driver->methods->animationState(driver);
    const float angle = float(double(car.base.turning.steeringAngle) * 180 / 3.14159274f);
    state->methods->setFloat(state, car.wheelAngleParameter, angle);
    car.driverFlags[0] = gesture;
    car.driverFlags[2] = fast;
    car.driverVelocity = car.base.base.velocity;
}

void updateSurfaceControls(Car& car, float dt) {
    if (car.contacts) car.contacts->process();
    const double time = double(car.offRoadTime) + (car.touchingResetSurface ? dt : -dt);
    car.offRoadTime = float(time);
    if (!car.touchingResetSurface && time < 0) {
        car.offRoadTime = 0;
        car.controlsDisabled = 0;
    } else if (time > 0 && car.controlsDisabled) {
        car.base.resetValue = 0;
        std::fill_n(car.base.resetRates, 8, 1.f);
    }
}

void updateResetLocation(Car& car, float dt) {
    auto* owner = car.gameOwner;
    if (!owner) {
        car.resetRoad = -1;
        return;
    }
    if (owner->player == aiLocalPlayer()) {
        const auto pose = transform(car);
        if (!car.base.airborne && pose.columns[4] < -nativeCos(1.04719758f)) {
            const double time = double(car.invertedTime) + dt;
            car.invertedTime = time > 2 ? 0 : float(time);
        } else if (car.invertedTime > 0) car.invertedTime -= dt;
    }
    if (car.base.airborne) return;
    car.resetRoad = owner->methods->roadId(owner);
    car.resetRoadParameter = owner->methods->roadParameter(owner);
    car.minimum9c4 = car.base.base.position;
}

void pushSample(float* values, int count, int& next, float& sum, double value) {
    if (!values || count <= 0) return;
    sum = float(double(sum) - values[next] + value);
    values[next] = float(value);
    if (++next >= count) next = 0;
}
} // namespace

void __fastcall StartPhysicalCarStep(NativePhysicalCarStorage* car) {
    auto* v = asVehicle(*car);
    if (!IsCarDynamicsActive()) {
        auto& runtime = GameVehiclePhysicalRuntime::Required();
        const float dt = runtime.controls.state.timestep;
        if (car->contacts) car->contacts->clear();
        car->touchingResetSurface = 0;
        BeginPhysicalVehicleStep(&car->base);
        if (car->base.offRoad) ResetPhysicalCar(v);
        if (car->resetting) AdvancePhysicalExplosion(car, nullptr, dt);

        constexpr unsigned hidden = 0x10000;
        auto& flags = car->base.base.flags;
        if (car->field9b8 && !(flags & hidden)) UpdatePhysicalAutoReset(car->field9b8, nullptr, dt);
        if (!(flags & hidden)) {
            AdvancePhysicalParticles(car->effects, nullptr, dt);
            auto* stage = CurrentGameCameraStage(&runtime.state.replayGate);
            if (car->gameOwner && (!stage || stage->methods->showsController(stage, &car->controller))) {
                const float damage = float(1.0 - double(car->gameOwner->durability) / 100);
                EmitPhysicalBurnSmoke(car->effects, nullptr, damage, dt);
            }
        }
        if (flags & 1) return;
    }
    SetPhysicalDriverVisible(v);
}

void __fastcall FinishPhysicalCarStep(NativePhysicalCarStorage* car) {
    auto& vehicle = car->base;
    RefreshPhysicalPose(&vehicle.base);
    const auto& modules = GameVehiclePhysicalRuntime::Required().applicationScene.state.renderModules;
    const float dt = .01f * modules.timeScale;
    if (!IsCarDynamicsActive()) updateSurfaceControls(*car, dt);
    double shake = vehicle.shakeFactor;
    if (vehicle.shakeSamples > 0) {
        shake /= vehicle.shakeSamples;
        vehicle.shakeFactor = float(shake);
    }
    pushSample(vehicle.scratchValues, vehicle.scratchCapacity, vehicle.sampleCursor, vehicle.sampleSum, shake);
    if (!IsCarDynamicsActive()) {
        applyDrift(*car, dt);
        CheckPhysicalGroundBelow(car, nullptr, dt);
    }
    const auto* methods = reinterpret_cast<const NativePhysicalCompleteCarMethods*>(vehicle.base.methods);
    methods->updateAdrenalin(asVehicle(*car), dt);
    updateResetLocation(*car, dt);
    for (int i=0; i < vehicle.classScratch.count; ++i) {
        auto& s = vehicle.classScratch.entries[i];
        pushSample(s.values, s.capacity, s.cursor, s.sum, s.sample);
        s.sample = 0;
    }
    if (!ScoreReplayServices::Required().PlaybackEnabled() && car->eventSink) {
        bool braking = false;
        for (int i=0; i < vehicle.wheels.count && i < 8; ++i)
            if (vehicle.resetRates[i] > .01f) { braking = true; break; }
        auto* sink = car->eventSink;
        sink->methods->emit(sink, 0, braking);
        sink->methods->emit(sink, 1, vehicle.replayMultiplier < 0);
    }
}

void __fastcall UpdatePhysicalCarAdrenalin(NativeScoreVehicle* vehicle, void*, float dt) {
    auto& car = *reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
    const auto pose = transform(car);
    if (!IsCarDynamicsActive()) animateDriver(car, pose, dt);
    const auto& state = GameVehiclePhysicalRuntime::Required().state;
    const float cost = state.adrenalinCost * dt;
    const float rate = state.adrenalinDrain * dt;
    const bool useEnergy = std::uint8_t(vehicle->methods->command(vehicle, 0x10000001)) != 0;
    if (car.base.boostRequested && (!useEnergy || car.energy >= cost)) {
        if (useEnergy) car.energy -= cost;
        car.base.torqueBoost = (std::min)(car.base.torqueBoost + rate, state.adrenalinMaximum);
    } else car.base.torqueBoost = (std::max)(car.base.torqueBoost - rate, 0.f);
}
} // namespace lrc::game
