#include "GameVehiclePhysicalParticles.h"
#include "GameCarDynamics.h"
#include "GameVehicleCarStorage.h"
#include "GameVehicleWheelEffects.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehiclePhysicalImpact.h"
#include "GameVehiclePhysicalAudio.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleObjectSounds.h"
#include "GamePhysicalVector.h"

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Object = NativePhysicalObjectStorage;
using Point = NativeScoreVector;

struct Motion {
    double normalSpeed;
    Vector normalPart;
    Vector sliding;

    Motion(Vector relative, Vector normal) : normalSpeed(relative.dot(normal)),
        normalPart(normal * float(normalSpeed)), sliding(relative - normalPart) {}
};

Vector rotateImpulse(const float* matrix, Vector v) {
    auto row = [&](int i) {
        return v.x * matrix[i] + v.y * matrix[i+3] + v.z * matrix[i+6];
    };
    return {row(0), row(1), row(2)};
}

double bounceThreshold(const Object& obj, double dt) {
    const auto& classes = GameVehiclePhysicsWorld::Required().classes;
    return classes.entries[obj.field264].fallEpsilon * dt;
}

Vector rebound(const Motion& motion, Vector normal, const float* matrix,
                const NativePhysicalMaterialInteraction& pair, bool ground) {
    // The ground solver applies the half factor before the matrix multiply.
    // On the first row the original keeps the projected impulse unrounded.
    const double factor = (1.0 + pair.bounce) * (ground ? .5 : 1);
    const auto input = Vector(motion.normalPart.store()) * factor;
    auto impulse = rotateImpulse(matrix, input.store());
    impulse.x = rotateImpulse(matrix, input).x;
    if (!ground) impulse = impulse * .5;
    const double normalImpulse = impulse.dot(normal);
    if (ground) impulse = impulse.store();

    auto direction = Vector(motion.sliding.store());
    const double length = ground ? direction.length() : motion.sliding.length();
    if (length != 0) {
        direction = direction / float(length);
        direction.y = float(direction.y);
        direction.z = float(direction.z);
    } else direction = {};
    return impulse - direction * (normalImpulse * pair.friction);
}

// Below the rebound threshold, constrain the tangential impulse to the
// friction cone. Contact with the road also reports the sliding speed.
Vector slidingContact(Vector relative, Vector normal, const float* matrix, double friction,
                      bool ground, bool& squareComponents) {
    const auto full = rotateImpulse(matrix, relative);
    Vector impulse = full.store();
    if (!ground) impulse.x = full.x;
    const double dot = (ground ? full : impulse).dot(normal);
    if (dot == 0) return impulse;
    const double projection = float(dot);
    const double squared = projection * projection;
    double ratio = (impulse.squared() - squared) / squared;
    if (ratio == 0) return impulse;
    squareComponents = true;
    if (!ground) ratio = float(ratio);
    if (ratio > friction * friction) {
        const double slope = std::sqrt(ratio);
        impulse = impulse - (impulse - normal * projection) * ((slope - friction) / slope);
    }
    return impulse;
}

void groundAudio(Object& object, const Point& point, float normal, float speed) {
    auto* sound = object.objectSounds[0];
    if (sound && -normal > object.impactThreshold) {
        SetVehicleObjectSoundPosition(sound, nullptr, &point);
        const double low = object.impactThreshold;
        SetVehicleObjectSoundVolume(sound, nullptr, float(-(normal + low) / (object.impactPeak - low)));
        PlayVehicleObjectSound(sound, nullptr, 0);
    }
    if (speed > object.scrapeThreshold) {
        auto& history = object.scratchB4;
        const double low = object.scrapeThreshold;
        const double amount = (speed - low) / (object.scrapePeak - low);
        history.position = point;
        if (amount > history.sample) history.sample = float(amount);
    }
}
} // namespace

NativeScoreVector* __fastcall RespondToObject(NativePhysicalObjectStorage* obj, void*,
        NativeScoreVector* result, int, NativePhysicalObjectStorage* other, int, float dt,
        const NativeScoreVector* first, const NativeScoreVector* second,
        const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, const NativeScoreVector* relative, int, int) {
    const Motion motion(*relative, *normal);
    if (motion.normalSpeed >= 0) {
        *result = {};
        return result;
    }
    const auto point = ((Vector(*first) + *second) * .5).store();
    PlayPhysicalImpact(obj, nullptr, float(motion.normalSpeed), float(motion.sliding.length()), relative, &point);
    auto& materials = GameVehiclePhysicalRuntime::Required().materialViews;
    const auto& pair = *materials.Interaction(other->bodyMaterial, obj->bodyMaterial);
    bool unused = false;
    *result = bounceThreshold(*obj, dt) < std::abs(float(motion.normalSpeed))
        ? rebound(motion, *normal, matrix, pair, false).store()
        : slidingContact(*relative, *normal, matrix, pair.friction, false, unused).store();
    return result;
}

NativeScoreVector* __fastcall RespondToGround(NativePhysicalObjectStorage* obj, void*,
        NativeScoreVector* result, int, float dt, const NativeScoreVector* first,
        const NativeScoreVector* second, const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, const NativeScoreVector* relative, int material, int objectMaterial) {
    auto& materials = GameVehiclePhysicalRuntime::Required().materialViews;
    if (materials.Material(material)->autoReset == 0) {
        const Point parked{1000, 100000, 1000};
        PlacePhysicalVehicle(reinterpret_cast<NativeScoreVehicle*>(obj), nullptr, &parked);
        *result = {};
        return result;
    }
    const Motion motion(*relative, *normal);
    if (motion.normalSpeed >= 0) {
        *result = {};
        return result;
    }
    if (objectMaterial < 0) objectMaterial = obj->bodyMaterial;
    const auto& pair = *materials.Interaction(material, objectMaterial);
    bool squareComponents = false;
    *result = bounceThreshold(*obj, dt) < std::abs(float(motion.normalSpeed))
        ? rebound(motion, *normal, matrix, pair, true).store()
        : slidingContact(*relative, *normal, matrix, pair.friction, true, squareComponents).store();
    const auto point = ((Vector(*first) + *second) * .5).store();
    const Vector tangent = motion.sliding.store();
    const double speed = squareComponents
        ? std::sqrt(double(float(tangent.x*tangent.x)) + float(tangent.y*tangent.y) + float(tangent.z*tangent.z))
        : tangent.length();
    groundAudio(*obj, point, float(motion.normalSpeed), float(speed));
    return result;
}

namespace {
using Vehicle = NativePhysicalVehicleStorage;
using Wheel = NativePhysicalFactoryWheel;
using Pair = NativePhysicalMaterialInteraction;

struct TireContact {
    Wheel* wheel = nullptr;
    Vector lever;

    TireContact(Vehicle& car, const NativeReplaySegment& segment, Point point, bool onGround) {
        const int index = segment.wheelIndex;
        if (index < 0 || index >= car.wheels.count) return;
        wheel = &reinterpret_cast<Wheel*>(car.wheels.entries)[index];
        auto axis = vehicle_math::axis(segment.referenceTransform, 2).unit();
        if (!onGround) {
            axis.x = float(axis.x);
            axis.z = float(axis.z);
        }
        const auto radius = Vector(point) - vehicle_math::axis(segment.referenceTransform, 3);
        lever = axis.cross(radius);
    }

    Vector includeRotation(Vector relative, double dt) const {
        return wheel ? relative - lever * (wheel->replayValueD4 * dt) : relative;
    }

    void transfer(Vector impulse, double dt) const {
        if (wheel && dt != 0)
            wheel->driveImpulse = float(wheel->driveImpulse + impulse.dot(lever.store()) / dt);
    }
};

struct CarMotion {
    Vector normal;
    float speed;
    Point along, sliding, surfaceSlip;

    CarMotion(Vector original, Vector relative, Vector direction, double dot, bool onGround)
        : normal(direction), speed(float(dot)) {
        const Vector projected = normal * (onGround ? dot : speed);
        along = projected.store();
        sliding = (relative - projected).store();
        surfaceSlip = (original - normal * original.dot(normal)).store();
    }

    Vector response(const float* matrix, double bounce, float friction) const {
        const auto input = Vector(along) * (1 + bounce);
        auto impulse = rotateImpulse(matrix, input.store()) * .5;
        impulse.x = rotateImpulse(matrix, input).x * .5;
        const float pressure = float(impulse.dot(normal));
        impulse.z = float(impulse.z);
        const Vector slip(sliding);
        if (slip.squared() <= GameVehiclePhysicalRuntime::Required().state.staticSlipSquared)
            return impulse + rotateImpulse(matrix, slip);
        return impulse - slip.unit() * (double(friction) * pressure);
    }
};

void bodyContactAudio(Vehicle& car, int surface, const CarMotion& motion, const Point& point) {
    auto& object = car.base;
    if (surface < 0) return;
    if (-motion.speed > object.impactThreshold && surface < car.peakImpacts.count) {
        const double low = object.impactThreshold;
        const double volume = -(motion.speed + low) / (object.impactPeak - low);
        auto& loudest = car.peakImpacts.entries[surface];
        if (volume > loudest) {
            SelectPhysicalMaterialSound(&car.selector3ac, nullptr, surface, float(volume),
                                        &point, &object.velocity, 0);
            loudest = float(volume);
        }
    }
    const double speed = Vector(motion.sliding).length();
    if (speed > object.scrapeThreshold && surface < car.classScratch.count) {
        const double low = object.scrapeThreshold;
        const double volume = (speed - low) / (object.scrapePeak - low);
        auto& scrape = car.classScratch.entries[surface];
        if (volume > scrape.sample) scrape.sample = float(volume);
        scrape.position = point;
    }
}

float tireFriction(const Vehicle& car, const Wheel& wheel, const NativeReplaySegment& segment, float base) {
    const auto side = vehicle_math::axis(segment.referenceTransform, 0);
    Vector forward{-side.z, 0, side.x};
    const double size = forward.length();
    forward = size > .01f ? forward / size : Vector{0,1,0};
    Vector direction(car.base.velocity);
    const float speed = float(direction.length());
    if (speed != 0) direction = direction / speed;
    direction.x = float(direction.x);
    const double alignment = std::abs(direction.dot(forward));
    const double grip = (1 - alignment + car.axialFriction * alignment) * float(double(base) * wheel.contact);
    const double friction = grip * car.wheelFrictionScale + car.wheelFrictionOffset;
    return friction > 1 ? 1 : float(friction);
}

void recordTireSurface(Vehicle& car, const NativePhysicalMaterial& material, int index, float speed) {
    auto& control = car.materialControl;
    for (int i = 0; i < control.storage.count; ++i) {
        if (control.storage.entries[i] != index) continue;
        control.materialClass = material.classId;
        control.rollingWheel = index;
        if (speed > control.contactValue) control.contactValue = speed;
        break;
    }
}

void contactEffects(NativeScoreVehicle* v, const CarMotion& motion, const Pair& pair, Point point,
                    int own, int other, float dt, int index) {
    auto* effects = v->methods->impactEffects(v);
    if (!effects) return;
    const NativePhysicalContactScratch hit{point, motion.normal.store(), motion.sliding,
        motion.speed, motion.surfaceSlip, own, other, pair.id, dt, index, 1, {}};
    EmitPhysicalContactEffects(effects, nullptr, &hit, -1);
}

void tireMarks(NativeScoreVehicle* vehicle, const TireContact& tire, const Pair& pair,
               const Point& contact, Vector normal, float slipSquared) {
    for (int i = 0; i < pair.effects.count; ++i) {
        const auto& effect = *pair.effects.entries[i];
        if (effect.type != 0) continue;
        NativeScoreTransform pose;
        vehicle->methods->writeTransform(vehicle, &pose);
        auto* mark = tire.wheel->effect;
        if (!mark) continue;
        const auto id = ReadPhysicalSimpleParamInt(&effect.parameters, nullptr, 0x20646974, 0);
        const auto direction = (-normal).store();
        const auto axis = vehicle_math::axis(pose, 2).store();
        const auto arm = tire.lever.store();
        const auto& obj = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
        mark->methods->emit(mark, &direction, &contact, &axis, &arm, &obj.lightColor, slipSquared, id);
    }
}
} // namespace

NativeScoreVector* __fastcall CarAgainstGround(NativePhysicalVehicleStorage* car, void*,
        NativeScoreVector* result, int index, float dt, const NativeScoreVector* first,
        const NativeScoreVector* second, const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, NativeScoreVector* relative, int material, int objectMaterial) {
    auto& materials = GameVehiclePhysicalRuntime::Required().materialViews;
    auto* v = reinterpret_cast<NativeScoreVehicle*>(car);
    const auto& segment = car->base.segments.entries[index];
    const TireContact tire(*car, segment, *first, true);
    car->airborne = 0;
    if (tire.wheel) car->cleanLandingAirborne = 0;
    const auto original = *relative;
    const auto velocity = tire.includeRotation(original, dt);
    if (tire.wheel) *relative = velocity.store();
    const double approach = velocity.dot(*normal);
    float slipSquared = 0;
    if (float(approach) < 0) {
        const CarMotion motion(original, velocity, *normal, approach, true);
        const auto& pair = *materials.Interaction(material, objectMaterial);
        const auto& surface = *materials.Material(material);
        const bool active = IsCarDynamicsActive() != 0;
        if (!active) {
            if (tire.wheel) recordTireSurface(*car, surface, segment.wheelIndex, -motion.speed);
            else bodyContactAudio(*car, surface.classId, motion, ((Vector(*first) + *second) * .5).store());
        }
        const float friction = tire.wheel
            ? tireFriction(*car, *tire.wheel, segment, pair.friction) : pair.friction;
        const auto impulse = motion.response(matrix, pair.bounce, friction);
        *result = impulse.store();
        if (tire.wheel) {
            tire.transfer(impulse, dt);
            const auto slip = Vector(motion.sliding).squared();
            slipSquared = float(slip);
            if (std::abs(car->skidValue) < slip) car->skidValue = slipSquared;
            car->shakeFactor += surface.shakeFactor;
            ++car->shakeSamples;
            tire.wheel->stepValue = float(std::sqrt(slip));
        }
        if (!active) {
            if (surface.autoReset >= 0 && std::uint8_t(v->methods->command(v, 0x10000001))) {
                auto& elapsed = reinterpret_cast<NativePhysicalCarStorage*>(car)->offRoadTime;
                if (elapsed > surface.autoReset || surface.autoReset == 0) {
                    car->offRoad = 1;
                    elapsed = 0;
                }
            }
            contactEffects(v, motion, pair, *first, objectMaterial, material, dt, segment.wheelIndex);
        }
    } else *result = {};
    if (tire.wheel && !IsCarDynamicsActive())
        tireMarks(v, tire, *materials.Interaction(material, objectMaterial), *second, *normal, slipSquared);
    return result;
}

NativeScoreVector* __fastcall CarAgainstObject(NativePhysicalVehicleStorage* car, void*,
        NativeScoreVector* result, int index, NativePhysicalObjectStorage* other, int otherIndex, float dt,
        const NativeScoreVector* first, const NativeScoreVector* second,
        const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, NativeScoreVector* relative, int material, int objectMaterial) {
    auto& materials = GameVehiclePhysicalRuntime::Required().materialViews;
    const auto& segment = car->base.segments.entries[index];
    const TireContact own(*car, segment, *first, false);
    // The second lever uses the opposing segment's frame but the responding
    // vehicle's wheel array. The original applies both spin impulses here.
    const TireContact opposing(*car, other->segments.entries[otherIndex], *second, false);
    const auto original = *relative;
    auto velocity = own.includeRotation(original, dt);
    if (opposing.wheel) {
        velocity.y = float(velocity.y);
        velocity.z = float(velocity.z);
        velocity = opposing.includeRotation(velocity, -dt);
    }
    if (own.wheel || opposing.wheel) *relative = velocity.store();
    const auto approach = velocity.dot(*normal);
    if (approach >= 0) {
        *result = {};
        return result;
    }
    const CarMotion motion(original, velocity, *normal, approach, false);
    const auto point = ((Vector(*first) + *second) * .5).store();
    if (other->methods->isPhysicalObject(reinterpret_cast<NativeScoreVehicle*>(other)))
        PlayPhysicalImpact(other, nullptr, motion.speed, float(Vector(motion.sliding).length()), relative, &point);
    else bodyContactAudio(*car, materials.Material(material)->classId, motion, point);

    const int ownMaterial = own.wheel ? car->wheelMaterial : car->base.bodyMaterial;
    const auto& pair = *materials.Interaction(other->bodyMaterial, ownMaterial);
    const auto impulse = motion.response(matrix, pair.bounce, pair.friction);
    *result = impulse.store();
    own.transfer(impulse, dt);
    opposing.transfer(*result, -dt);
    contactEffects(reinterpret_cast<NativeScoreVehicle*>(car), motion, pair, *first,
                   objectMaterial, material, dt, segment.wheelIndex);
    return result;
}
} // namespace lrc::game
