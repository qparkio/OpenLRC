#include "GameVehiclePhysicalDamage.h"
#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicalReset.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameGarageVisualServices.h"
#include "GameCubemap.h"
#include "GamePlayerParameters.h"
#include "GameParticles.h"
#include "TrackInfo.h"
#include "SparkTrails.h"
#include "integration/GameNativeInverseMath.h"
#include "GamePhysicalMath.h"
#include "ScoreAffineTransform.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameAISourceBindings.h"
#include "GameRendererRoutines.h"
#include "integration/GameApplicationScene.h"
#include "GamePhysicalVector.h"
#include <algorithm>
#include <cmath>

namespace lrc::game {
namespace {
vehicle_math::Vector tireUp(const NativePhysicalVehicleStorage& car,
                            const NativeReplaySegment& chassis, const NativeReplaySegment& tire) {
    // Transform the car's up axis into this segment's local space.
    const auto up = vehicle_math::axis(chassis.referenceTransform, 1);
    const auto inverse = inverseAxes(tire.referenceTransform);
    auto project = [&](int row) {
        const double middle = row == 1 ? inverse[4] : float(inverse[row+3]);
        return float(float(inverse[row+6]) * up.z + middle * up.y + float(inverse[row]) * up.x);
    };
    const float x = project(0), y = project(1), z = project(2);
    if (!car.axleRotation) return {x, y, z};
    const double s = float(std::sin(double(car.axleRotation)));
    const double c = float(std::cos(double(car.axleRotation)));
    return {x, float(c*y + s*z), float(c*z - s*y)};
}

void flattenTire(NativeReplaySegment& tire, vehicle_math::Vector up, float height) {
    using vehicle_math::Vector;
    double bottom = 1000;
    for (int i = 0; i < tire.elementCount; ++i) {
        auto& e = tire.elements[i];
        for (auto point : {e.first, e.second}) {
            const double level = up.dot(point);
            if (bottom + e.radius > level) bottom = level - e.radius;
        }
    }
    const double plane = float(float(bottom) + height);
    for (int i = 0; i < tire.elementCount; ++i) {
        auto& e = tire.elements[i];
        const double limit = plane + e.radius;
        auto lift = [&](NativeScoreVector& point) {
            const double level = up.dot(point);
            if (level < limit) point = (Vector(point) + up * (limit - level)).store();
        };
        lift(e.first);
        lift(e.second);
    }
}
} // namespace

int __fastcall DamagePhysicalCarSegment(NativePhysicalVehicleStorage* car, void*, float amount, int index) {
    auto& object = car->base;
    if (!(object.flags & 0x1000)) return 0;
    const bool main = unsigned(index) == object.replayParameter;
    if (!main && index >= 0 && index < object.segments.count) {
        auto& segment = object.segments.entries[index];
        if (segment.remainingLife <= 0) return 0;
        segment.remainingLife -= amount;
        if (segment.remainingLife <= 0 && segment.elementCount) {
            const auto* chassis = VehicleSelectedSegment(reinterpret_cast<NativeScoreVehicle*>(car));
            if (chassis) flattenTire(segment, tireUp(*car, *chassis, segment), car->tireHeight);
        }
    }
    using Damage = int (__thiscall*)(NativePhysicalObjectStorage*, float);
    const auto damage = reinterpret_cast<Damage>(object.methods->unknown58[4]);
    return damage(&object, main ? amount : amount * .5f);
}

void __fastcall SetPhysicalWindow(NativePhysicalCarPropertyStorage* property, void*,
                                 int index, int state) {
    if (!property || unsigned(index) >= 4 || state == -1) return;
    auto& window = property->windows[index];
    if (window.state == -1) return;
    window.state = state;
    auto* body = reinterpret_cast<NativePhysicalObjectStorage*>(property->vehicle);
    for (int i = 0; i < 3; ++i) {
        if (window.visualNames[i] < 0) continue;
        auto* setup = static_cast<NativeGarageVisualSetup*>(body->setup);
        SetPhysicalVisualNodeExcluded(setup->resource, nullptr, window.visualNames[i], i != state);
    }
}

void __fastcall RepairPhysicalVehicle(VehicleScoreDamage* damage, void*, std::uint8_t keepDamage) {
    if (!keepDamage) {
        if (damage->nodeDamageCount > 0) std::fill_n(damage->nodeDamage, damage->nodeDamageCount, 0.0f);
        damage->totalDamage = 0;
    }
    if (damage->deformEnabled && damage->mesh) {
        auto* mesh = damage->mesh;
        for (int i = 0; i < mesh->methods->beginUpdate(mesh); ++i) {
            mesh->methods->setNodeDamage(mesh, i, 0);
            mesh = damage->mesh;
        }
    }
    auto* car = reinterpret_cast<NativePhysicalCarStorage*>(damage->owner->vehicle);
    // The left window is controlled separately by the driver's state.
    for (int i : {0, 2, 3}) SetPhysicalWindow(car->property, nullptr, i, 0);
    auto& replay = ScoreReplayServices::Required();
    if (replay.RecordingEnabled()) {
        const auto index = replay.VehicleIndex(damage->owner->vehicle);
        replay.Emit(0x676d6430, &index, sizeof(index));
    }
}

void __fastcall EmitPhysicalFlares(NativeVehicleImpactEffects* effects, int vehicleIndex) {
    const auto& flags = effects->flareFlags;
    struct Record { int vehicle; std::uint8_t flags[4]; };
    const Record record{vehicleIndex, {flags[0], flags[3], flags[2], flags[1]}};
    ScoreReplayServices::Required().Emit(0x72616c66, &record, sizeof(record));
}

void __fastcall ExplodePhysicalCar(NativeVehicleImpactEffects* effects, void*,
        const NativeScoreVector* point, const NativeScoreVector* normal) {
    auto* body = reinterpret_cast<NativePhysicalObjectStorage*>(effects->vehicle);
    car::VehicleScoreDamageServices::Required().EmitTrash(&effects->data->kill, effects->source, 1, point, normal,
        &body->velocity, &body->lightColor);
    SpawnGameCarExplosionSparks(*point, effects->vehicle->velocity);
    SpawnGameCarExplosionBurst(point, &effects->vehicle->velocity);
}

void __fastcall FilterPhysicalVelocity(NativePhysicalVehicleStorage* vehicle) {
    const double k = vehicle->velocityFilterCoefficient;
    if (k == 0) return;
    auto blend = [k](NativeScoreVector& current, NativeScoreVector& previous) {
        current = previous = (vehicle_math::Vector(previous) * k + vehicle_math::Vector(current) * (1 - k)).store();
    };
    blend(vehicle->base.velocity, vehicle->filteredVelocity);
    blend(vehicle->base.angularVelocity, vehicle->filteredAngularVelocity);
}

void __fastcall CheckPhysicalGroundBelow(NativePhysicalCarStorage* car, void*, float dt) {
    if (car->base.airborne && !(car->base.base.flags & 1)) {
        const double left = double(car->groundCheckTime) - dt;
        car->groundCheckTime = float(left);
        if (left >= 0) return;
        const NativeScoreVector down{0, -1, 0};
        if (!TracePhysicalGroundDistance(&car->base.base.position, &down, 500))
            car->base.offRoad = 1;
    }
    car->groundCheckTime = car->groundCheckInterval;
}

namespace {
bool awayFromCamera(const NativeScoreVehicle* car) {
    const auto& camera = GameVehiclePhysicalRuntime::Required().cubemap.state.camera;
    return float((vehicle_math::Vector(car->position) - camera.position).squared()) >
        GetGamePlayerParameters()->minimumAiDistanceSquared;
}

bool controlledByAi(const NativeScoreVehicle* vehicle) {
    auto* owner = vehicle->gameOwner;
    return std::uint8_t(owner->methods->query(owner, 0x24f815d4u)) != 0;
}

void requestReset(NativePhysicalCarAuxiliary& aux) {
    aux.countdown = -1;
    aux.pending = false;
    ResetPhysicalCar(aux.vehicle);
}
} // namespace

void __fastcall UpdatePhysicalAutoReset(NativePhysicalCarAuxiliary* aux, void*, float dt) {
    auto* car = aux->vehicle;
    if (!car) return;
    const auto& config = *GetGamePlayerParameters();
    if (config.resetTime < 0 || !car->gameOwner || car->gameOwner->resetRequested) return;
    if (controlledByAi(car)) {
        const auto* race = NativeTrackCatalog().getCurrentRace();
        if (race && race->mode != 1) aux->stationaryTime += dt;
    }
    NativeScoreVector velocity;
    car->methods->writeVelocity(car, &velocity);
    const float speed = float(vehicle_math::Vector(velocity).length());
    bool overturned = false;
    if (speed <= config.maxResetSpeed) {
        NativeScoreTransform pose;
        car->methods->writeTransform(car, &pose);
        const auto up = vehicle_math::axis(pose, 1);
        const double length = up.length();
        // Preserve the integer truncation used by the gameplay test.
        const double cosine = length == 0 ? 0 : up.y / length;
        const int angle = std::isfinite(cosine)
            ? int(NativeGameAcosDouble(std::clamp(cosine, -1.0, 1.0))) : -1;
        if (angle >= 0 && angle >= config.minimumResetAngle && !car->airborne) {
            overturned = true;
            dt = float((1 - double(speed) / config.maxResetSpeed) * dt);
        }
        if (controlledByAi(car) && aux->stationaryTime > config.resetTime) {
            const auto position = vehicle_math::axis(pose, 3);
            if ((vehicle_math::Vector(aux->lastPosition) - position).squared() <= config.autoResetRadiusSquared &&
                awayFromCamera(car)) requestReset(*aux);
            aux->lastPosition = position.store();
            aux->stationaryTime = 0;
        }
    }
    if (!overturned) {
        aux->countdown = -1;
        return;
    }
    const double left = double(aux->countdown >= 0 ? aux->countdown : config.resetTime) - dt;
    aux->countdown = float(left);
    if (left <= 0) aux->pending = true;
    if (aux->pending && (!controlledByAi(car) || awayFromCamera(car))) requestReset(*aux);
}

namespace {
void applyExplosion(const NativeScoreVector& center, float impulse, float falloff,
                    float damage, float damageFalloff, float radius) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    const float step = impulse * runtime.controls.state.timestep;
    const auto& vehicles = runtime.world.state.vehicles93130c;
    for (int i = 0; i < vehicles.count; ++i) {
        auto* v = vehicles.entries[i];
        if (!v) continue;
        NativeScoreVector position = v->position;
        if (ScoreReplayServices::Required().PlaybackEnabled())
            ReplayVehicleRoadPosition(&position, v, v->replayParameter);
        const double distance = (vehicle_math::Vector(position) - center).length();
        if (distance > radius) continue;
        using Damage = int (__thiscall*)(NativeScoreVehicle*, float);
        const float amount = nativeExp(float(-distance * damageFalloff)) * damage;
        reinterpret_cast<Damage>(v->methods->unknown58[4])(v, amount);
        if (!vehicles.entries[i] || (vehicles.entries[i]->flags250 & 1)) continue;

        // Verlet integration derives velocity from the previous point.
        // Shift that point back to impart the outward impulse.
        for (int k = 0; k < v->bodyCount; ++k) {
            auto& body = v->bodies[k];
            const auto delta = vehicle_math::Vector(body.position) - center;
            const double length = delta.length();
            if (!(length > 0.001)) continue;
            const float d = float(length);
            const double scale = double(nativeExp(-d * falloff)) * step * body.inverseWeight / d *
                runtime.applicationScene.state.renderModules.timeScale;
            body.previous = (vehicle_math::Vector(body.previous) - vehicle_math::Vector(delta.store()) * scale).store();
        }
    }
}

void recordExplosion(NativeScoreVehicle* vehicle, int stage) {
    auto& replay = ScoreReplayServices::Required();
    if (!replay.RecordingEnabled()) return;
    struct Record { int stage, index; };
    const Record record{stage, replay.VehicleIndex(vehicle)};
    replay.Emit(0x6c707865, &record, sizeof(record));
}
} // namespace

void __fastcall AdvancePhysicalExplosion(NativePhysicalCarStorage* car, void*, float dt) {
    if (!car->resetting) return;
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(car);
    auto& state = GameVehiclePhysicalRuntime::Required().state;
    if (car->base.base.field1b8 == 1) lrc::car::ReweightVehicle(vehicle, state.field00931740);
    if (car->resetTimer >= 0) {
        const double delay = double(car->resetTimer) - dt;
        car->resetTimer = float(delay);
        if (delay > 0) return;
        NativeScoreVector point;
        aiVehiclePosition(vehicle, nullptr, &point);
        const NativeScoreVector up{0, 1, 0};
        ExplodePhysicalCar(vehicle->methods->impactEffects(vehicle), nullptr, &point, &up);
        NativeScoreTransform pose;
        vehicle->methods->writeTransform(vehicle, &pose);
        const auto center = TransformLocalPoint(pose, state.effectOffset);
        applyExplosion(center, state.effectValues[0], state.effectValues[1], 0, 0, state.effectValues[2]);
        recordExplosion(vehicle, 1);
        car->resetTimer = -1;
    }
    const double remaining = double(car->resetTimerLimit) - dt;
    car->resetTimerLimit = float(remaining);
    if (remaining > 0) return;
    if (car->gameOwner) car->gameOwner->resetRequested = 0;
    RepairPhysicalVehicle(car->damage, nullptr, 0);
    car->gameOwner->durability = 100;
    if (car->base.base.field1b8 != 1) lrc::car::ReweightVehicle(vehicle, 1 / state.field00931740);
    car->resetting = 0;
    ResetPhysicalCar(vehicle);
    auto* attacker = car->resetAttacker;
    if (attacker && attacker != vehicle && attacker->gameOwner)
        ++attacker->gameOwner->knockoutCount;
    car->resetAttacker = nullptr;
    recordExplosion(vehicle, 2);
}
} // namespace lrc::game
