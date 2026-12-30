#include "GameVehiclePhysicalAudio.h"
#include "GameVehiclePhysicalCallbacks.h"
#include "GameVehiclePhysicsControls.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehicleObjectSounds.h"
#include "GameVehicleEngineSounds.h"
#include "GameAISourceBindings.h"
#include "GamePhysicalMath.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include "car/VehicleDriver.h"
#include <algorithm>

namespace lrc::game {
namespace {
using Vehicle = NativePhysicalVehicleStorage;
using vehicle_math::Vector;

float normalizeSound(double value, double threshold, double peak) {
    return float((value - threshold) / (peak - threshold));
}

void playHistory(NativeVehicleObjectSound* sound, const NativePhysicalScratch& history,
                 const NativeScoreVector& velocity) {
    if (!sound || history.capacity <= 0) return;
    PlayVehicleObjectSound3D(sound, nullptr, float(double(history.sum) / history.capacity),
                             &history.position, &velocity);
}

double attenuation(float& previous, float input, float scale, float decay, double dt) {
    // Smooth only the release. The intervening float stores are part of the
    // level calculation, especially for values just below the audible cutoff.
    const float ratio = float(double(input) / scale);
    double level = 1.0 + (std::min)(0.f, float(double((std::max)(0.f, ratio)) - 1));
    if (level > 0) previous = float(level);
    else if (previous > 0) {
        level = (std::max)(0., previous - dt * decay);
        previous = float(level);
    }
    return double(nativeSin(float(level * 1.5707964f))) * 10000 - 10000;
}

float soundGain(double attenuation) {
    const int level = int(attenuation);
    if (level <= -10000) return 0;
    if (level >= 0) return 1;
    return (std::clamp)(nativeExp(float(double(level) * .001155f)), 0.f, 1.f);
}

NativeScoreVector wheelPosition(const Vehicle& car, int i) {
    auto* wheels = reinterpret_cast<const NativePhysicalFactoryWheel*>(car.wheels.entries);
    const auto& segment = car.base.segments.entries[wheels[i].segmentIndex];
    return vehicle_math::axis(segment.referenceTransform, 3).store();
}

NativeScoreVector wheelCenter(const Vehicle& car) {
    Vector center;
    const int count = car.wheels.count;
    if (!count) return car.base.position;
    for (int i = 0; i < count; ++i) center = center + wheelPosition(car, i);
    return (center / count).store();
}

void updateSurfaceSounds(Vehicle& car, bool local) {
    auto& control = car.materialControl;
    auto& obj = car.base;
    const auto* wheels = reinterpret_cast<const NativePhysicalFactoryWheel*>(car.wheels.entries);
    const double dt = GameVehiclePhysicsControls::Required().state.timestep;
    float loudest = -9000;
    int selected = -1;
    for (int i = 0; i < control.storage.count; ++i) {
        const int wheel = control.storage.entries[i];
        const double volume = attenuation(control.slipLevel, wheels[wheel].stepValue,
                                          car.slipScale, car.slipDecay, dt);
        if (volume > loudest) {
            loudest = float(volume);
            selected = wheel;
        }
    }
    if (selected < 0) StopPhysicalMaterialSounds(&control.selectors[0]);
    else {
        const auto position = wheelPosition(car, selected);
        SelectPhysicalMaterialSound(&control.selectors[0], nullptr, control.materialClass,
                                   soundGain(loudest), &position, &obj.velocity, 1);
    }
    if (!local) return;
    if (control.rollingWheel < 0) StopPhysicalMaterialSounds(&control.selectors[1]);
    else {
        const double level = attenuation(control.rollLevel, float(Vector(obj.velocity).length()),
                                         car.rollScale, car.rollDecay, dt);
        const auto position = wheelCenter(car);
        SelectPhysicalMaterialSound(&control.selectors[1], nullptr, control.materialClass,
                                   soundGain(level), &position, &obj.velocity, 1);
    }
    if (control.contactValue > obj.impactThreshold) {
        const auto position = wheelCenter(car);
        SelectPhysicalMaterialSound(&control.selectors[2], nullptr, control.materialClass,
            normalizeSound(control.contactValue, obj.impactThreshold, obj.impactPeak), &position, &obj.velocity, 0);
    }
}

void updateEngine(NativeScoreVehicle* vehicle, NativeDriverTransformOwner* helper,
                  NativeVehicleEngineSound* sound, bool replay) {
    if (!helper) return;
    NativeScoreVector position, velocity{};
    float speed;
    if (replay) {
        NativeScoreTransform pose;
        vehicle->methods->writeTransform(vehicle, &pose);
        position = TransformLocalPoint(pose, vehicle_math::axis(helper->localTransform, 3).store());
        speed = ReplayPhysicalVehicleSpeed(vehicle);
    } else {
        position = vehicle_math::axis(helper->driverTransform, 3).store();
        velocity = vehicle->velocity;
        speed = float(VehicleTransferValue(vehicle, nullptr, vehicle->transferNode) * vehicle->replayMultiplier);
    }
    if (sound) sound->play(speed, &position, &velocity);
}

void trackVehicleSound(NativeScoreVehicle* vehicle, NativeVehicleObjectSound* sound) {
    if (!sound || !IsVehicleObjectSoundPlaying(sound)) return;
    NativeScoreVector position;
    aiVehiclePosition(vehicle, nullptr, &position);
    SetVehicleObjectSoundPosition(sound, nullptr, &position);
    SetVehicleObjectSoundVelocity(sound, nullptr, &vehicle->velocity);
    // The original recorder's horn/alarm notification wrote no data.
}
} // namespace

void __fastcall UpdatePhysicalObjectSounds(NativePhysicalObjectStorage* obj) {
    playHistory(obj->objectSounds[2], obj->scratchB4, obj->velocity);
    playHistory(obj->objectSounds[3], obj->scratchD4, obj->velocity);
}

void __fastcall UpdatePhysicalVehicleSounds(NativeScoreVehicle* vehicle) {
    if (!PhysicalReplayProgressEnabled()) return;
    auto& car = *reinterpret_cast<Vehicle*>(vehicle);
    const bool playback = ScoreReplayServices::Required().PlaybackEnabled();
    updateEngine(vehicle, car.engineHelper, car.sounds.engine, playback);
    updateEngine(vehicle, car.exhaustHelper, car.sounds.exhaust, playback);
    if (playback) return;
    trackVehicleSound(vehicle, car.sounds.horn);
    trackVehicleSound(vehicle, car.sounds.alarm);
    updateSurfaceSounds(car, aiPlayerVehicle(aiLocalPlayer(), nullptr) == vehicle);
    bool active = false;
    for (int i = 0; i < car.classScratch.count; ++i) {
        const auto& sample = car.classScratch.entries[i];
        if (sample.capacity <= 0) continue;
        const double volume = double(sample.sum) / sample.capacity;
        if (volume <= .02f) continue;
        active = true;
        SelectPhysicalMaterialSound(&car.selector394, nullptr, i, float(volume),
                                   &sample.position, &car.base.velocity, 0);
    }
    if (!active) StopPhysicalMaterialSounds(&car.selector394);
    UpdatePhysicalObjectSounds(&car.base);
}

void __fastcall PlayPhysicalImpact(NativePhysicalObjectStorage* obj, void*, float normal,
        float slide, const NativeScoreVector*, const NativeScoreVector* point) {
    auto* sound = obj->objectSounds[1];
    if (sound && -normal > obj->impactThreshold) {
        SetVehicleObjectSoundPosition(sound, nullptr, point);
        SetVehicleObjectSoundVolume(sound, nullptr, normalizeSound(normal, obj->impactThreshold, obj->impactPeak));
        if (!IsVehicleObjectSoundPlaying(sound)) PlayVehicleObjectSound(sound, nullptr, 0);
    }
    if (slide > obj->scrapeThreshold) {
        auto& history = obj->scratchD4;
        history.position = *point;
        history.sample = (std::max)(history.sample, normalizeSound(slide, obj->scrapeThreshold, obj->scrapePeak));
    }
}
} // namespace lrc::game
