#include "GameVehiclePhysicalDamage.h"
#include "GameVehiclePhysicalMethods.h"
#include "GamePhysicalVector.h"
#include "GameReplayPose.h"
#include "GameVehicleFactoryLoaders.h"
#include "ScoreAffineTransform.h"
#include "GameVehiclePhysicalCallbacks.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalNativeEntries.h"
#include "GameVehicleObjectSounds.h"
#include "GameVehicleSceneServices.h"
#include "GameAISourceBindings.h"
#include "GamePlayer.h"
#include "ScoreContactEvents.h"
#include "ScoreGameplayContext.h"
#include "ScoreReplayServices.h"
#include "integration/GameActorEngine.h"
#include "integration/GameApplicationScene.h"
#include "integration/GameApplicationSceneLoading.h"
#include "integration/GameCameraSelection.h"
#include "integration/GameReplayLua.h"
#include "projector.h"

namespace lrc::game {
namespace {
NativeScoreVehicle* asVehicle(NativePhysicalCarStorage* car) {
    return reinterpret_cast<NativeScoreVehicle*>(car);
}
NativeReplayCameraController* cameraController(NativePhysicalCarStorage* car) {
    return reinterpret_cast<NativeReplayCameraController*>(&car->controller);
}
void scaleEngineSpeed(NativePhysicalVehicleStorage& vehicle, float scale) {
    vehicle.engineMinimumRpm *= scale;
    vehicle.engineMaximumRpm *= scale;
    vehicle.engineRpmLimit *= scale;
    vehicle.engineBestRpm *= scale;
}
}

void __fastcall EngineSpeedToRpm(NativePhysicalVehicleStorage* vehicle) {
    scaleEngineSpeed(*vehicle, 9.54929638f); // 60 / (2 pi)
}
void __fastcall EngineSpeedToRadians(NativePhysicalVehicleStorage* vehicle) {
    scaleEngineSpeed(*vehicle, 0.104719758f);
    auto& wheels = vehicle->wheels;
    for (int i = 1; i < wheels.count; ++i) wheels.entries[i].mobility = wheels.entries[0].mobility;
    aiTorqueCoefficients(reinterpret_cast<NativeScoreVehicle*>(vehicle), nullptr);
}

std::uint32_t __fastcall ObjectSegmentMaterial(NativePhysicalObjectStorage* object, void*, int index) {
    return index == object->replayParameter ? object->bodyMaterial : 0;
}
int __fastcall ApplyPhysicalDamage(NativePhysicalObjectStorage* object, void*, float amount) {
    if (object->flags & 0x1000u) {
        if (amount > 0.001) object->methods->activate(reinterpret_cast<NativeScoreVehicle*>(object));
        if (object->remainingLife > 0) object->remainingLife -= amount;
    }
    return 0;
}
int __fastcall ApplySegmentDamage(NativePhysicalObjectStorage* object, void*, float amount, int index) {
    if (!(object->flags & 0x1000u)) return 0;
    if (index == object->replayParameter) {
        using Damage = int (__thiscall*)(NativePhysicalObjectStorage*, float);
        return reinterpret_cast<Damage>(object->methods->unknown58[4])(object, amount);
    }
    if (index >= 0 && index < object->segments.count) {
        float& life = object->segments.entries[index].remainingLife;
        if (life > 0) life -= amount;
    }
    return 0;
}

void __fastcall SetPhysicalOwner(NativePhysicalCarStorage* car, void*, NativeScoreModifierOwner* owner) {
    car->base.base.collisionOwner = owner;
    car->gameOwner = nullptr;
    if (owner && static_cast<std::uint8_t>(owner->methods->query(owner, 0x5a845c54u)))
        car->gameOwner = owner;
}
int __fastcall PhysicalResetRequested(NativePhysicalCarStorage* car) {
    return car->gameOwner && car->gameOwner->resetRequested;
}

int __fastcall DetachPhysicalCamera(NativeReplayCameraController* controller) {
    auto& gate = GameVehiclePhysicalRuntime::Required().state.replayGate;
    auto* group = FindCameraGroup(&gate, nullptr, controller);
    if (!group) return 0;
    ClearCameraGroup(group);
    RemoveEmptyCameraGroups(&gate, nullptr, 1);
    return 1;
}
int __fastcall DetachPhysicalCar(NativePhysicalCarStorage* car) {
    if (car->contacts) {
        car->contacts->destroy();
        lrc_score_host::releaseAnyMemory(car->contacts);
        car->contacts = nullptr;
    }
    if (auto* damage = car->damage) {
        damage->methods->destroy(damage, 1);
        car->damage = nullptr;
    }
    return DetachPhysicalCamera(cameraController(car));
}

void __fastcall UpdatePhysicalProjector(NativePhysicalCarStorage* car, void*, std::uint8_t enabled) {
    if (!enabled || !car->effects->projectorNode) return;
    if (!IsSelectedGameVehicleProjector(asVehicle(car))) {
        SelectGameVehicleProjector(asVehicle(car));
        UpdateVehicleAttachedProjector(car->effects);
    }
    SetGameVehicleProjectorEnabled(car->effects->enabled08);
}

int __fastcall PhysicalCarVisible(NativePhysicalCarStorage* car) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto& gate = runtime.state.replayGate;
    void* context = ScoreReplayServices::Required().PlaybackEnabled()
        ? CurrentGameCameraStage(&gate) : runtime.applicationScene.state.activeSceneContext;
    auto* network = CurrentGameCarNetwork();
    if (network && runtime.state.selectedVehicle == asVehicle(car) && network->countdown > 1.5f) {
        auto* group = FindCameraGroup(&gate, nullptr, cameraController(car));
        if (group && FindNamedCameraStage(group, nullptr, "start")) return 1;
    }
    if (!physical_native::lrcPhysicalHasSetup(&car->base.base)) return 0;
    if (car->resetting || !context) return 1;
    using Visible = std::uint8_t (__thiscall*)(void*, NativeScoreVehicleController*);
    auto** methods = *static_cast<void***>(context);
    return reinterpret_cast<Visible>(methods[0x2c / sizeof(void*)])(context, &car->controller) != 0;
}

void __fastcall SubmitPhysicalObject(NativeScoreVehicle* vehicle, void*, std::uint32_t pass) {
    if (!vehicle->methods->visible(vehicle)) return;
    auto* object = reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
    auto* scene = static_cast<NativeActorSceneInstance*>(object->setup);
    scene->methods->prepareRender(scene);
    scene = static_cast<NativeActorSceneInstance*>(object->setup);
    scene->methods->submitRender(scene, pass);
}

namespace {
void updateFlares(NativeVehicleImpactEffects& fx, NativePhysicalVehicleStorage& car) {
    auto& replay = ScoreReplayServices::Required();
    auto& lights = fx.flareFlags;
    std::uint8_t old[4];
    std::memcpy(old, lights, sizeof(old));
    if (!replay.PlaybackEnabled()) {
        lights[0] = 0;
        for (int i = 0; i < car.wheels.count && i < 8; ++i) {
            if (car.resetRates[i] > .01f) { lights[0] = 1; break; }
        }
        lights[3] = car.replayMultiplier < 0;
        lights[2] = fx.enabled08 && fx.enabled09;
        lights[1] = fx.enabled09;
        if (car.base.remainingLife <= 0) std::memset(lights, 0, sizeof(lights));
    }
    for (int i = 0; i < fx.effects.count; ++i) {
        auto& flare = *fx.effects.entries[i];
        switch (flare.type) {
        case 0: flare.intensity = lights[0] ? 1.f : 0.f; break;
        case 1: flare.intensity = lights[3] ? 1.f : 0.f; break;
        case 2: if (lights[2]) flare.intensity = 1; break;
        case 3: if (lights[1]) flare.intensity = 1; break;
        case 4: {
            NativeScoreTransform pose;
            fx.vehicle->methods->writeTransform(fx.vehicle, &pose);
            flare.worldPosition = TransformLocalPoint(pose, flare.offset);
            flare.worldDirection = vehicle_math::rotate(pose, flare.direction).store();
            break;
        }
        }
    }
    if (replay.RecordingEnabled() && std::memcmp(old, lights, sizeof(old)))
        EmitPhysicalFlares(&fx, replay.VehicleIndex(fx.vehicle));
}

template<class T>
void submitScene(T*& scene, std::uint32_t pass) {
    if (!scene) return;
    auto* instance = reinterpret_cast<NativeActorSceneInstance*>(scene);
    instance->methods->prepareRender(instance);
    instance = reinterpret_cast<NativeActorSceneInstance*>(scene);
    instance->methods->submitRender(instance, pass);
}
} // namespace

void __fastcall SubmitPhysicalVehicle(NativeScoreVehicle* vehicle, void*, std::uint32_t pass) {
    auto& car = *reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
    updateFlares(*car.effects, car.base);
    auto visible = [&] {
        return vehicle->methods->visible(vehicle) != 0;
    };
    if (std::uint8_t(car.resetting) && car.alternateScene && car.resetTimer <= 0) {
        if (visible()) submitScene(car.alternateScene, pass);
    } else SubmitPhysicalObject(vehicle, nullptr, pass);
    if (!visible() || car.field664) return;
    for (int i = 0; i < car.base.wheels.count; ++i) {
        auto& wheel = reinterpret_cast<NativePhysicalFactoryWheel*>(car.base.wheels.entries)[i];
        submitScene(wheel.scene, pass);
    }
    submitScene(car.scene, pass);
}

void __fastcall PhysicalMaterialContact(NativePhysicalCarStorage* car, void*,
    const NativeScoreVector* impulse, int materialId, NativeReplaySegment* segment) {
    auto& materials = GameVehiclePhysicalRuntime::Required().materialViews;
    if (materialId >= 0) materials.MaterialCount();
    if (car->contacts && segment->wheelIndex < 0)
        car->contacts->accumulateAmbient(impulse, materials.Material(materialId)->invisibleClipping);
    if (materials.Material(materialId)->autoReset >= 0) {
        car->touchingResetSurface = 1;
        car->controlsDisabled = materials.Material(materialId)->disableControl;
    }
}
void __fastcall PhysicalCarContact(NativeScoreVehicle* car, void*, NativeScoreVehicle* other,
    const NativeScoreVector* first, const NativeScoreVector* second) {
    AccumulateVehicleScoreContact(car, other, first, second);
}

int __fastcall PhysicalWrongDirection(NativePhysicalCarStorage* car) {
    if (!car->fielda1d || car->base.airborne || !car->gameOwner) return 0;
    auto& context = ScoreGameplayContext::Required();
    return !PlayerWentBack(*car->gameOwner, context.races, context.parameters);
}
void __fastcall PlayPhysicalShiftSound(NativePhysicalVehicleStorage* vehicle, void*, std::uint8_t up) {
    auto* sound = up ? vehicle->sounds.upshift : vehicle->sounds.downshift;
    if (sound) PlayVehicleObjectSound3D(sound, nullptr, 1, &vehicle->base.position, &vehicle->base.velocity);
}

void __fastcall SetPhysicalDriverVisible(NativeScoreVehicle* vehicle) {
    auto* car = reinterpret_cast<NativePhysicalCarStorage*>(vehicle);
    if (auto* driver = car->driver)
        driver->methods->setVisible(driver, vehicle->reflectionRenderState == 2);
}

int __cdecl PhysicalReplayProgressEnabled() {
    return !ScoreReplayServices::Required().NativeState().playback ||
        !GameReplayLuaServices::Required().state.progressSuppressed;
}
float __fastcall ReplayPhysicalVehicleSpeed(NativeScoreVehicle* vehicle) {
    auto& replay = ScoreReplayServices::Required();
    auto& state = replay.NativeState();
    const auto* object = reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
    const float current = replay.SampleFromStorage(state.storage, state.currentFrame,
        vehicle, object->replayParameter)->replayValue;
    const auto transition = replay.ResetTransition(vehicle);
    if (state.currentFrame >= state.storage->frameCount - 1 || transition == -1) return current;
    const float next = replay.SampleFromStorage(state.storage, state.currentFrame + 1,
        vehicle, object->replayParameter)->replayValue;
    if (transition == 1) return next;
    const double t = state.interpolation;
    return float((1 - t) * current + t * next);
}
namespace {
float blendWheelAngle(float from, float to, double t) {
    constexpr float pi = 3.1415927f;
    constexpr double turn = 2 * pi;
    if (from > to && turn - from + to < pi) to = float(turn + to);
    else if (from < to && turn + from - to < pi) from = float(turn + from);
    return float(double(from) * float(1 - t) + to * t);
}

NativeScoreTransform replayWheelTransform(const ReplayPose& pose, float spin) {
    auto result = pose.matrix();
    // Wheel samples have a reflected third axis and rotate about that axis.
    const float sine = float(std::sin(double(spin)));
    const double cosine = std::cos(double(spin));
    auto* m = result.columns;
    for (int row = 0; row != 3; ++row) {
        const double x = m[row], y = m[row + 3];
        m[row] = float(x * (row == 2 ? float(cosine) : cosine) - y * sine);
        m[row + 3] = float(x * sine + y * (row == 0 ? cosine : float(cosine)));
        m[row + 6] = -m[row + 6];
    }
    return result;
}
}

void __fastcall ApplyReplayPhysicalSegment(NativeScoreVehicle* vehicle, std::int32_t segmentIndex,
                                           NativeScoreTransform* result) {
    vehicle->methods->command(vehicle, 0x10000001);
    auto& replay = ScoreReplayServices::Required();
    const auto& state = replay.NativeState();
    const auto sample = [&](int frame) -> const NativeReplaySample& {
        return *replay.SampleFromStorage(state.storage, frame, vehicle, segmentIndex);
    };
    const auto& first = sample(state.currentFrame);
    ReplayPose pose(first);
    float spin = first.replayValue;
    const auto& wheel = reinterpret_cast<const NativePhysicalFactoryWheel*>(
        vehicle->wheels)[vehicle->segments[segmentIndex].wheelIndex];
    const auto transition = replay.ResetTransition(vehicle);
    if (state.currentFrame < state.storage->frameCount - 1 && transition != -1) {
        const auto& next = sample(state.currentFrame + 1);
        if (transition == 1) {
            pose = ReplayPose(next);
            spin = next.replayValue;
        } else {
            pose.blend(next, state.interpolation, ReplayPose::Basis::Wheel);
            spin = blendWheelAngle(spin, next.replayValue, state.interpolation);
        }
    }
    *result = ComposeLocalTransform(replayWheelTransform(pose, spin), wheel.local);
}
namespace {
NativeScoreTransform spinWheel(NativeScoreTransform pose, double angle, bool steered) {
    // The steering and direct paths round the trigonometric components at
    // different points before multiplying by the wheel basis.
    const double s = std::sin(double(angle)), c = std::cos(double(angle));
    auto* m = pose.columns;
    for (int row = 0; row != 3; ++row) {
        const double x = m[row], y = m[row + 3];
        const double cosine = row == 0 && !steered ? c : float(c);
        const double sine = row == 0 || (row == 1 && !steered) ? s : float(s);
        m[row] = float(x * cosine - y * float(s));
        m[row + 3] = float(x * sine + y * cosine);
    }
    return pose;
}

NativeScoreTransform steerWheel(NativeScoreTransform pose, double angle) {
    const double s = std::sin(angle), c = std::cos(angle);
    auto* m = pose.columns;
    for (int row = 0; row != 3; ++row) {
        const double x = m[row], z = m[row + 6];
        const double cosine = row == 0 ? c : float(c);
        const double sine = row == 0 ? s : float(s);
        m[row] = float(x * cosine + z * sine);
        m[row + 6] = float(z * c - x * sine);
    }
    return pose;
}
} // namespace

void __fastcall UpdatePhysicalWheelPose(NativeScoreVehicle* vehicle, void*, const NativeReplaySegment* segment) {
    auto* owner = vehicle->collisionOwner;
    const bool remote = owner && !std::uint8_t(owner->methods->query(owner, 0x434364ebu));
    if (segment->wheelIndex < 0) return;
    auto& wheel = reinterpret_cast<NativePhysicalFactoryWheel*>(vehicle->wheels)[segment->wheelIndex];
    const auto& basis = segment->referenceTransform;
    wheel.configured = ComposeLocalTransform(spinWheel(basis, wheel.replayValueCC, false), wheel.local);
    if (ScoreReplayServices::Required().PlaybackEnabled()) {
        ApplyReplayPhysicalSegment(vehicle, wheel.segmentIndex, &wheel.configured);
        return;
    }
    const auto& car = *reinterpret_cast<const NativePhysicalVehicleStorage*>(vehicle);
    if (remote && wheel.steerable && car.wheelAngleSampleCount > 0) {
        const double mean = double(car.wheelAngleSampleValue) / car.wheelAngleSampleCount;
        const double delta = mean - car.turning.steeringAngle;
        const auto steered = steerWheel(basis, wheel.positiveOrientation ? delta : -delta);
        wheel.configured = ComposeLocalTransform(spinWheel(steered, wheel.replayValueCC, true), wheel.local);
    }
}

void __fastcall PositionPhysicalSteeringWheel(NativePhysicalVehicleStorage* vehicle) {
    auto* node = vehicle->steeringNode;
    if (!node) return;
    const double angle = double(vehicle->turning.steeringAngle) * vehicle->steeringWheelCoefficient;
    node->local = spinWheel(vehicle->steeringRest, angle, false);
    node->flags |= 1;
}
} // namespace lrc::game
