#include "GameVehiclePhysicalParticles.h"
#include "GameVehicleFactoryLoaders.h"
#include "GameVehicleEffectServices.h"
#include "GameVehiclePhysicalStorage.h"
#include "GameParticles.h"
#include "GameRendererRoutines.h"
#include "GameAISourceBindings.h"
#include "GamePhysicalMath.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include "SparkTrails.h"
#include "car/VehicleDriver.h"
#include "integration/GameProcessVehicleEffectPBlocks.h"
#include <cmath>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Point = NativeScoreVector;
using Effects = NativeVehicleImpactEffects;
using Contact = NativePhysicalContactScratch;
using Params = NativePhysicalSimpleParams;
using Block = NativeVehicleEffectPropertyBlockData;

constexpr unsigned powerKey = 0x20776f70, slidePowerKey = 0x776f7073;
constexpr unsigned channelKey = 0x64696863, distanceKey = 0x74736464;
constexpr unsigned positionKey = 0x20736f70, normalKey = 0x206d726e;
constexpr unsigned velocityKey = 0x206c6576, colorKey = 0x206c6f63;

template<int slot, class T>
void set(Block* block, unsigned id, T value) {
    using Setter = int (__thiscall*)(Block*, unsigned, T);
    reinterpret_cast<Setter>(block->methods->slots[slot])(block, id, value);
}

float power(const Params& params, double squared) {
    float base = ReadPhysicalSimpleParamReal(&params, nullptr, powerKey, 0);
    if (squared >= GameVehiclePhysicalRuntime::Required().state.skidThreshold)
        base += ReadPhysicalSimpleParamReal(&params, nullptr, slidePowerKey, 0);
    return base;
}

void emitSurfaceParticles(Effects& fx, const Contact& hit, const Params& params, bool splash) {
    auto* entity = reinterpret_cast<NativeVehicleEffectEntity*>(splash ? fx.splash : fx.dust);
    auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(fx.vehicle);
    if (!entity || !car.base.setup) return;
    auto* block = entity->methods->parameterBlock(entity, 0);
    if (!block) return;
    const auto squared = Vector(hit.impulse).squared();
    float intensity = power(params, splash ? squared : float(squared));
    if (splash && hit.wheel < 0) intensity *= 10;
    if (intensity == 0 || (!splash && squared == 0)) return;

    int channel = 0;
    float* distance = splash ? &car.accumulatedDistance : &car.travelDistance;
    if (hit.wheel >= 0) {
        auto& wheel = reinterpret_cast<NativePhysicalFactoryWheel*>(car.wheels.entries)[hit.wheel];
        channel = wheel.effectIndex;
        distance = splash ? &wheel.accumulatedDistance : &wheel.travelDistance;
    }
    const float traveled = *distance;
    *distance = 0;

    Point normal, velocity;
    if (splash) {
        const auto relative = Vector(hit.relative).unit();
        normal = Point{float(-relative.z), 0, float(relative.x)};
        NativeScoreTransform pose;
        fx.vehicle->methods->writeTransform(fx.vehicle, &pose);
        const auto offset = Vector(hit.position) - car.base.position;
        if (offset.unit().dot(vehicle_math::axis(pose, 0)) > 0) normal = (-Vector(normal)).store();
        const Vector v = car.base.velocity;
        const double speed = std::sqrt(v.z*v.z + (v.y*v.y + v.x*v.x));
        velocity = (Vector(relative.store()) * -speed).store();
        const double slip = std::abs(double(hit.normalSpeed));
        if (slip >= .1f) {
            intensity = float(intensity * (10.0 * nativeLog(float(10 * slip))));
            velocity = (Vector(Vector(velocity).unit().store()) * (speed / 10)).store();
        }
    } else {
        normal = (Vector(hit.impulse) / std::sqrt(double(float(squared)))).store();
    }
    set<17>(block, channelKey, channel);
    set<18>(block, distanceKey, traveled);
    set<20>(block, positionKey, &hit.position);
    set<20>(block, normalKey, &normal);
    if (splash) set<20>(block, velocityKey, &velocity);
    foundation::Color32 color;
    ReadPhysicalSimpleParamColor(&params, nullptr, &color, colorKey, {255,255,255,255});
    std::uint32_t bgra;
    std::memcpy(&bgra, &color, sizeof(bgra));
    set<24>(block, colorKey, bgra);
    set<18>(block, powerKey, intensity);
    entity->methods->parametersChanged(entity, block);
}
} // namespace

void __fastcall EmitPhysicalContactEffects(NativeVehicleImpactEffects* effects, void*,
        const NativePhysicalContactScratch* hit, int filter) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    const auto& list = runtime.materialViews.Interaction(hit->pairId)->effects;
    auto* vehicle = effects->vehicle;
    const bool suppressed = std::uint8_t(vehicle->methods->command(vehicle, 0x10000001)) &&
                            vehicle->contactScaleGate > 0;
    for (int i = 0; i < list.count; ++i) {
        const auto& effect = *list.entries[i];
        if (filter != -1 && filter != effect.type) continue;
        const auto& params = effect.parameters;
        switch (effect.type) {
        case 1:
        case 3:
            emitSurfaceParticles(*effects, *hit, params, effect.type == 3);
            break;
        case 2:
            if (!suppressed) {
                const float speed = float(Vector(hit->impulse).length());
                const float factor = ReadPhysicalSimpleParamReal(&params, nullptr, powerKey, 0);
                SpawnGameCarSlideSparks(hit->position, hit->normal, factor * speed,
                                      &vehicle->velocity, &effects->slideRemainder);
            }
            break;
        case 4:
            if (hit->wheel < 0 && effects->data && !suppressed) {
                auto& trash = effects->data->sliding;
                trash.firstFrame = ReadPhysicalSimpleParamInt(&params, nullptr, 0x6d726673, 0);
                trash.lastFrame = ReadPhysicalSimpleParamInt(&params, nullptr, 0x6d726665, 0);
                const auto& obj = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
                car::VehicleScoreDamageServices::Required().EmitTrash(&trash, effects->source,
                    float(Vector(hit->impulse).length()), &hit->position, &hit->normal,
                    &obj.velocity, &obj.lightColor);
            }
            break;
        }
    }
}
namespace {
Point wheelCenter(NativeScoreVehicle* vehicle, const NativePhysicalFactoryWheel& wheel) {
    if (ScoreReplayServices::Required().PlaybackEnabled()) {
        Point center;
        ReplayVehicleRoadPosition(&center, vehicle, wheel.segmentIndex);
        return center;
    }
    const auto* bodies = vehicle->bodies;
    const auto& a = bodies[wheel.bodyIndices[0]];
    const auto& b = bodies[wheel.bodyIndices[1]];
    return ((Vector(a.position) + b.position) * .5).store();
}
}

void __fastcall AdvancePhysicalParticles(NativeVehicleImpactEffects* effects, void*, float dt) {
    auto* v = effects->vehicle;
    auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(v);
    NativeScoreTransform pose;
    v->methods->writeTransform(v, &pose);
    if (v->resetting) {
        Point position;
        aiVehiclePosition(v, nullptr, &position);
        SpawnGameCarContinuousFlame(&position, &v->velocity, dt, &effects->fireRemainder);
    }
    if (v->regenFlags & 1) {
        Point position;
        if (car.engineHelper)
            position = vehicle_math::axis(car.engineHelper->driverTransform, 3).store();
        else aiVehiclePosition(v, nullptr, &position);
        SpawnGameCarRegenSparks(position, v->velocity, dt, &effects->regenRemainder);
    }
    auto& counters = effects->wheelFlameCounters;
    const auto* wheels = reinterpret_cast<const NativePhysicalFactoryWheel*>(v->wheels);
    if (v->jumpFlags & 1) {
        const auto down = (-vehicle_math::axis(pose, 1)).store();
        for (int i = 0; i < v->wheelCount && i < counters.count; ++i) {
            if (i != car.field4cc && i != car.field4d0) continue;
            const auto center = wheelCenter(v, wheels[i]);
            SpawnGameCarJumpFlame(&center, &down, dt, &v->velocity, &counters.entries[i]);
        }
    }
    if ((v->flags5f4 | v->flags5f5) & 1) {
        const auto right = vehicle_math::axis(pose, 0);
        for (int i = 0; i < v->wheelCount && i < counters.count; ++i) {
            const auto center = wheelCenter(v, wheels[i]);
            const auto direction = (wheels[i].position.x < 0 ? -right : right).store();
            SpawnGameCarAttackFlame(&center, &direction, dt, &v->velocity, &counters.entries[i]);
        }
    }
    if (v->turboFlags & 1) {
        const auto& exhaust = effects->exhaustTransforms;
        for (int i = 0; i < exhaust.count; ++i) {
            const auto& local = exhaust.entries[i];
            const auto position = TransformLocalPoint(pose, vehicle_math::axis(local, 3).store());
            const auto direction = vehicle_math::rotate(pose, vehicle_math::axis(local, 2)).store();
            SpawnGameCarTurboFlame(&position, &direction, dt, &v->velocity, &effects->turboRemainder);
        }
    }
    const double time = double(effects->elapsed) + dt;
    effects->elapsed = time > 1000000 ? 0 : float(time);
    for (int i = 0; i < effects->effects.count; ++i) {
        auto& flare = *effects->effects.entries[i];
        if (flare.intensity > 0) flare.intensity = float(flare.intensity - double(dt) * flare.decay);
    }
}

namespace {
void recordSmoke(Effects& fx, int count, Point position, Point velocity, unsigned color) {
    auto& replay = ScoreReplayServices::Required();
    if (!replay.RecordingEnabled()) return;
    // The psys event is a packed sequence of four indexed properties.
    // Write only the payload, with no structure padding between properties.
    std::uint8_t payload[48];
    auto* out = payload;
    auto put = [&](const auto& value) {
        std::memcpy(out, &value, sizeof(value));
        out += sizeof(value);
    };
    put(replay.VehicleIndex(fx.vehicle));
    put(2); // burn smoke
    put(4);
    put(std::uint8_t(0)); put(count);
    put(std::uint8_t(1)); put(position);
    put(std::uint8_t(2)); put(velocity);
    put(std::uint8_t(3)); put(color);
    replay.Emit(0x73797370, payload, sizeof(payload));
    GameVehiclePhysicalRuntime::Required().state.effectCounter += sizeof(payload);
}
} // namespace

void __fastcall EmitPhysicalBurnSmoke(NativeVehicleImpactEffects* effects, void*, float damage, float dt) {
    auto& fx = *effects;
    auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(fx.vehicle);
    auto* entity = reinterpret_cast<NativeVehicleEffectEntity*>(fx.burnSmoke);
    if (!entity || !car.base.setup || !car.base.reflectionRenderState || !car.engineHelper ||
        damage < fx.smokeMinimumDamage) return;
    const auto pending = double(fx.smokeParticlesPerSecond) * dt + fx.smokeRemainder;
    if (pending < 1) {
        fx.smokeRemainder = float(pending);
        return;
    }
    const int count = int(pending);
    fx.smokeRemainder = float(pending - count);
    auto position = vehicle_math::axis(car.engineHelper->driverTransform, 3);
    if (car.base.field90) position = position + vehicle_math::axis(car.base.currentTransform, 2) * .5;
    auto point = position.store();
    auto velocity = car.base.velocity;
    auto* block = entity->methods->parameterBlock(entity, 0);
    if (!block) return;
    set<17>(block, 0x6e777073, count);
    set<20>(block, positionKey, &point);
    set<20>(block, normalKey, &velocity);
    const double low = fx.smokeMinimumDamage;
    const double scale = (damage - low) / (1.0 - low);
    auto channel = [&](int i, double lighting) {
        const double base = fx.smokeMinimumColor[i];
        return PhysicalColorByte((base + (fx.smokeMaximumColor[i] - base) * scale) * lighting);
    };
    const auto& light = car.base.lightColor;
    const unsigned color = (channel(3, 1) << 24) | (channel(0, light.x) << 16) |
                           (channel(1, light.y) << 8) | channel(2, light.z);
    set<24>(block, colorKey, color);
    entity->methods->parametersChanged(entity, block);
    recordSmoke(fx, count, point, velocity, color);
}
} // namespace lrc::game
