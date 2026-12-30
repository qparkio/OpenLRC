#include "VehicleScoreDamage.h"
#include "game/ScoreContactEvents.h"
#include "game/ScoreGameplayContext.h"
#include "game/ScoreReplayServices.h"
#include "game/scoremods.h"
#include "recovery/physical_materials.h"
#include "game/GamePhysicalVector.h"
#include "game/GameParticleMath.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace {

lrc::car::VehicleScoreDamageServices* activeDamageServices = nullptr;

NativeVehicleDamageProperties* properties(NativeScoreVehicle* vehicle) noexcept {
    return reinterpret_cast<NativeVehicleDamageProperties*>(vehicle);
}
using lrc::game::vehicle_math::Vector;

void emitFragments(NativeTrashParameters& params, std::uint32_t& seed,
                   NativeTrashSource* source, float amount, const NativeScoreVector* point,
                   const NativeScoreVector* normal, const NativeScoreVector* velocity,
                   const NativeScoreVector* lightColor) {
    using namespace lrc::game;
    if (!source) return;
    const double requested = double(params.countScale) * amount + params.remainder;
    if (!(requested >= 1)) {
        params.remainder = float(requested);
        return;
    }
    if (requested >= 2147483648.0) return;
    const int count = int(requested);
    params.remainder = float(requested - count);
    auto* particle = source->methods->create(source, 0);
    if (!particle) return;

    const auto& scale = params.colorScale;
    const auto color = 0xff000000u |
        (PhysicalColorByte(double(lightColor->x) * scale.x) << 16) |
        (PhysicalColorByte(double(lightColor->y) * scale.y) << 8) |
         PhysicalColorByte(double(lightColor->z) * scale.z);
    const auto randomVector = [&] {
        return Vector{2*ParticleRandom(seed)-1, 2*ParticleRandom(seed)-1, 2*ParticleRandom(seed)-1};
    };
    const auto sample = [&](int pair) {
        const auto* value = params.valueVariation + pair * 2;
        return value[0] + (1 - 2*ParticleRandom(seed)) * value[1];
    };
    for (int i = 0; i < count; ++i) {
        const auto axis = randomVector().unit();
        const double halfAngle = ParticleRandom(seed) * 6.2831855f * .5;
        const auto spin = (axis * std::sin(halfAngle)).store();
        const NativeTrashQuaternion orientation{spin.x, spin.y, spin.z, float(std::cos(halfAngle))};

        const Vector random = randomVector();
        const Vector tangent = random - Vector(*normal) * random.dot(*normal);
        const double length = tangent.length();
        // The Y and Z components pass through the particle buffer before division.
        NativeScoreVector lateral{};
        if (length > 0) lateral = {float(tangent.x / length), float(float(tangent.y) / length),
                                   float(float(tangent.z) / length)};

        const auto* methods = particle->methods;
        methods->setInteger(particle, 0x6e777073u, 1); // spwn
        particle->methods->setVector(particle, 0x20736f70u, point);
        particle->methods->setQuaternion(particle, 0x20746f72u, &orientation);

        // Each sample advances the same engine generator. Draw in this order
        // even for zero variation or a one-frame animation.
        const auto normalSpeed = sample(2);
        const auto tangentSpeed = sample(1);
        const auto direction = randomVector().unit();
        const auto scatter = sample(0);
        const auto linear = (Vector(*normal) * normalSpeed + Vector(lateral) * tangentSpeed +
                             direction * scatter + Vector(*velocity) * params.vehicleVelocityScale).store();
        particle->methods->setVector(particle, 0x206c6576u, &linear);
        const auto rotationAxis = randomVector().unit();
        const auto angular = (rotationAxis * sample(3)).store();
        particle->methods->setVector(particle, 0x6c657677u, &angular);
        constexpr std::uint32_t properties[] = {
            0x6566696cu, 0x657a6973u, 0x76617267u, 0x63736976u, 0x73697677u
        }; // life, size, grav, visc, wvis
        for (int field = 0; field < 5; ++field)
            particle->methods->setReal(particle, properties[field], float(sample(field + 4)));
        particle->methods->setColor(particle, 0x206c6f63u, color);
        const auto draw = NextGameRandom(seed);
        const auto span = std::int64_t(params.lastFrame) - params.firstFrame;
        const int frame = span ? int(params.firstFrame + draw % span) : params.firstFrame;
        particle->methods->setInteger(particle, 0x206d7266u, frame);
        source->methods->commit(source, particle);
    }
}

struct NativeDamageString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    bool initialized = false;
    NativeDamageString() {
        auto* allocator = value.allocator;
        auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
        const auto size = allocator->methods->blockSize(allocator, storage); // also when null
        if (storage) {
            value.count = 1;
            value.capacity = static_cast<std::int32_t>(size);
            value.characters = storage;
            *storage = 0;
            initialized = true;
        }
    }
    ~NativeDamageString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const { return value.characters && value.count > 0 ? value.characters : ""; }
};

void debugDamage(VehicleScoreDamage* producer, NativeScoreVehicle* other, float mass,
                 float scaledImpulse, float projection, float raw, std::uint32_t staticWorld) {
    auto& services = lrc::car::VehicleScoreDamageServices::Required();
    auto* local = lrc_score_players::getLocalPlayer();
    auto* localCar = local->liveCar;
    auto* localVehicle = localCar ? localCar->vehicle : nullptr; // 004f5584
    if (other == localVehicle) {
        // Native varargs order is mass=clamped opponent, oppm=own vehicle here.
        const double arguments[5]{
            double(services.state.impulseCoefficient) * scaledImpulse,
            double(services.state.collisionCoefficient) * projection,
            double(raw), double(mass), double(producer->owner->vehicle->mass)};
        NativeDamageString text;
        if (text.initialized)
            lrc_score_host::formatString(&text.value, 0x80,
                "applied damage: c=%.03f, i=%.03f, T=%.03f, m=%.f, opp m=%.f",
                reinterpret_cast<const std::int32_t*>(arguments));
        auto& context = lrc::game::ScoreGameplayContext::Required();
        context.AddDebugText(text.text(), nullptr, nullptr, 0xffff0000u);
        services.LogText(text.text());
    }
    local = lrc_score_players::getLocalPlayer(); // reloaded after applied callbacks
    if (producer->owner == local->liveCar) {
        struct Received {
            double impulse, collision, raw, ownMass, opponentMass;
            std::uint32_t staticWorld;
        };
        const Received arguments{double(services.state.impulseCoefficient) * scaledImpulse,
            double(services.state.collisionCoefficient) * projection, double(raw),
            double(producer->owner->vehicle->mass), double(mass), staticWorld & 0xffu};
        NativeDamageString text;
        if (text.initialized)
            lrc_score_host::formatString(&text.value, 0x80,
                "received damage: c=%.03f, i=%.03f, T=%.03f, m=%.f, opp m=%.f, staticWorld = %d",
                reinterpret_cast<const std::int32_t*>(&arguments));
        auto& context = lrc::game::ScoreGameplayContext::Required();
        context.AddDebugText(text.text(), nullptr, nullptr, 0xff0000ffu);
        services.LogText(text.text());
    }
}

} // namespace

namespace lrc::car {

VehicleScoreDamageServices::VehicleScoreDamageServices(VehicleScoreDamageState state,
    physics::PhysicalMaterials& materials, game::ScoreReplayServices& replay) noexcept
    : state(state), materials(materials), replay(replay) {}
VehicleScoreDamageServices::~VehicleScoreDamageServices() { Deactivate(); }
void VehicleScoreDamageServices::Activate() {
    if (activeDamageServices && activeDamageServices != this)
        throw std::logic_error("LRC vehicle damage services already active");
    activeDamageServices = this;
}
void VehicleScoreDamageServices::Deactivate() noexcept {
    if (activeDamageServices == this) {
        activeDamageServices = nullptr;
    }
}
VehicleScoreDamageServices& VehicleScoreDamageServices::Required() {
    if (!activeDamageServices)
        throw std::logic_error("LRC native vehicle damage owners have not been connected");
    return *activeDamageServices;
}
void VehicleScoreDamageServices::EmitTrash(NativeTrashParameters* parameters, NativeTrashSource* source,
    float amount, const NativeScoreVector* point, const NativeScoreVector* normal,
    const NativeScoreVector* velocity, const NativeScoreVector* lightColor) {
    emitFragments(*parameters, state.random, source, amount, point, normal, velocity, lightColor);
}
void VehicleScoreDamageServices::ApplyNodeImpact(NativeVehicleImpactEffects* effects, float amount,
    std::int32_t node, const NativeScoreVector* point, const NativeScoreVector* normal,
    std::int32_t firstMaterial, std::int32_t secondMaterial) {
    (void)node; // native RET18 accepts but never reads this stack word
    const auto& interaction = materials.Interaction(firstMaterial, secondMaterial); // 006b7cd8
    for (std::size_t index = 0; index < interaction.effects.size(); ++index) {
        const auto& effect = materials.Effects()[interaction.effects[index]];
        if (effect.type != physics::CollisionEffectType::Trash) continue;
        effects->data->trash.firstFrame = effect.parameters.GetInt(0x6d726673u, 0); // 'sfrm'
        effects->data->trash.lastFrame = effect.parameters.GetInt(0x6d726665u, 0); // 'efrm'
        auto* physical = properties(effects->vehicle);
        EmitTrash(&effects->data->trash, effects->source, amount, point, normal,
                  &physical->velocity, &physical->lightColor);
    }
}
void VehicleScoreDamageServices::LogText(const char* text) {
    // 0067c9cc sets the final byte before _vsnprintf(...,4095,"\n%s",text).
    state.debugBuffer[4095] = 0;
    _snprintf(state.debugBuffer, 4095, "\n%s", text);
    if (state.debugSink) state.debugSink->methods->text(state.debugSink, state.debugBuffer);
}

void VehicleScoreDamageServices::DispatchWorldContact(NativeScoreVehicle* first,
    NativeScoreVehicle* second, const NativeScoreVector* impulse) {
    auto* registry = state.collisionRegistry;
    if (!registry || registry->observers.count == 0) return;
    NativePhysicalCollisionActor* firstActor = nullptr;
    NativePhysicalCollisionActor* secondActor = nullptr;
    // Each native search captures that table's count/storage; callbacks begin
    // only after all searches and can mutate the live observer table/count.
    auto searchA = [&](ScoreNativeTable<NativePhysicalCollisionActorA*>& table) {
        const auto count = table.count;
        auto** entries = table.entries;
        for (std::int32_t at = 0; at < count; ++at) {
            auto* entry = entries[at];
            if (entry->physical == first) firstActor = &entry->actor;
            entry = entries[at];
            if (entry->physical == second) secondActor = &entry->actor;
            if (firstActor && secondActor) break;
        }
    };
    searchA(registry->first);
    if (!firstActor || !secondActor) {
        const auto count = registry->second.count;
        auto** entries = registry->second.entries;
        for (std::int32_t at = 0; at < count; ++at) {
            auto* entry = entries[at];
            if (entry->physical == first) firstActor = &entry->actor;
            entry = entries[at];
            if (entry->physical == second) secondActor = &entry->actor;
            if (firstActor && secondActor) break;
        }
    }
    if (!firstActor || !secondActor) {
        searchA(registry->third);
        if (!firstActor && !secondActor) return;
    }
    for (std::int32_t at = 0; at < registry->observers.count; ++at) {
        auto* record = registry->observers.entries + at;
        if (Vector(*impulse).length() > record->threshold)
            record->observer->methods->onContact(record->observer, firstActor, secondActor, impulse);
    }
}

} // namespace lrc::car

namespace {

bool impulseGate(VehicleScoreDamage* producer, float opponentMass, float square,
                 float* selectedMass, float* impulse) {
    const float mass = producer->maximumOpponentMass >= opponentMass
        ? opponentMass : producer->maximumOpponentMass;
    *selectedMass = mass;
    const double strength = double(mass) * square;
    *impulse = float(strength);
    return strength >= producer->minimumImpulse;
}

float otherProjection32(NativeScoreVehicle* other, const NativeScoreVector* oriented,
                        const NativeScoreVector* impulse) {
    if (!other || !(Vector(*oriented).length() > .01)) return 0;
    const Vector velocity = other->velocity;
    const double length = velocity.length();
    Vector direction;
    if (length > 0) {
        direction = velocity / length;
        direction.x = float(direction.x);
    }
    const double projected = direction.dot(*impulse);
    return projected < 0 ? 0.f : float(projected);
}

float nodeContribution32(NativeVehicleDamageMesh* mesh, NativeVehicleDamageNode* node,
                         VehicleScoreDamage* producer, std::uint8_t* readOnly, float raw) {
    const double scale = mesh->methods->nodeScale(mesh, node->node);
    *readOnly = producer->readOnlyDamage;
    return float(scale * (double(node->weight) * raw));
}

bool storeRemainingEnergy(VehicleScoreDamage* producer, float damage, NativeScoreModifierOwner* owner) {
    const double remaining = owner->durability - double(producer->energyScale) * damage;
    if (!(remaining > 0)) return false;
    owner->durability = float(remaining);
    return true;
}

} // namespace

float VehicleScoreDamage::process(NativeScoreVehicle* other, std::int32_t contactNode,
    float opponentMass, float projectedVelocitySquared, std::int32_t firstMaterial,
    std::int32_t secondMaterial, const NativeScoreVector* orientedOtherProjection,
    const NativeScoreVector* contactImpulse, std::uint32_t staticWorldWord,
    std::uint8_t* destroyed, const NativeScoreVector* point, const NativeScoreVector* normal) {
    if (!owner || !owner->vehicle) return 0.0f;
    auto* vehicle = owner->vehicle;
    if (!(vehicle->methods->command(vehicle, 0x10000001u) & 0xffu)) return 0.0f;
    vehicle = owner ? owner->vehicle : nullptr;
    if (!vehicle || owner->damageDisabled) return 0.0f;
    *destroyed = 0; // native only writes this byte after the owner gate
    auto& services = lrc::car::VehicleScoreDamageServices::Required();
    services.replay.PlaybackEnabled(); // 0050c980 return is intentionally unused
    if (vehicle->resetting || !contacts || contactNode < 0 || contactNode >= contactCount) return 0.0f;
    if (!services.materials.Material(secondMaterial).makesDamage) return 0.0f;
    float selectedMass, impulse;
    if (!impulseGate(this, opponentMass, projectedVelocitySquared, &selectedMass, &impulse)) return 0.0f;
    const auto& material = services.materials.Material(secondMaterial); // separate native lookup
    impulse = float(double(impulse) * impulseScale * material.damageScale);
    const float projection = otherProjection32(other, orientedOtherProjection, contactImpulse);
    const bool debug = services.state.debug != 0;
    const float raw = float(double(services.state.impulseCoefficient) * impulse +
                            double(projection) * services.state.collisionCoefficient);
    if (debug) debugDamage(this, other, selectedMass, impulse, projection, raw, staticWorldWord);

    float result = 0.0f;
    auto* list = contacts;
    auto count = list[contactNode].count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* records = list[contactNode].entries;
        auto* entry = records + at;
        if (entry->node < 0 || entry->node >= nodeDamageCount) continue;
        std::uint8_t capturedReadOnly;
        const float contribution = nodeContribution32(mesh, entry, this, &capturedReadOnly, raw);
        if (!capturedReadOnly) {
            nodeDamage[entry->node] += contribution;
            totalDamage += contribution;
        }
        result += contribution;
        auto* effects = vehicle->methods->impactEffects(vehicle); // +74, no substitute effects object
        services.ApplyNodeImpact(effects, contribution, entry->node, point, normal,
                                 firstMaterial, secondMaterial);
        if (deformEnabled && !readOnlyDamage) {
            mesh->methods->beginUpdate(mesh);
            const auto node = entry->node; // re-read after the Engine callback
            const float current = nodeDamage[node];
            mesh->methods->setNodeDamage(mesh, node, current);
            struct Event { std::int32_t vehicle, node; float damage; };
            Event event;
            event.vehicle = services.replay.VehicleIndex(vehicle);
            event.node = entry->node;
            event.damage = current;
            services.replay.Emit(0x20676d64u, &event, 12); // 'dmg ', 0050c9f4
            updateField68 = 0;
        }
        list = contacts;
        count = list[contactNode].count;
    }
    processEnergy(other, result, destroyed);
    if (double(result) * energyScale > 1) lrc_score_players::getLocalPlayer();
    if (owner) {
        DispatchScoreDamage(*owner->modifiers, result,
                           static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(other)));
        lrc::car::ApplyVehicleDamageProperties(owner->vehicle);
    }
    return result;
}

void VehicleScoreDamage::processEnergy(NativeScoreVehicle* other, float damage, std::uint8_t* destroyed) {
    if (!owner || readOnlyDamage) return;
    auto* vehicle = owner->vehicle;
    if (storeRemainingEnergy(this, damage, owner)) return;
    if (!resetOnDestroyed) {
        owner->durability = 0.0f;
        owner->scorePaused = 1;
        owner->resetRequested = 1;
        owner->player->raceStatus = 5; // carDestroyed in the seven native status names
        return;
    }
    auto& collisions = lrc::game::ScoreGameplayContext::Required().collisions;
    if (collisions.NetworkActive()) {
        auto attacker = -1;
        if (other && other->gameOwner) attacker = other->gameOwner->player->networkId;
        auto* player = owner->player;
        if (player != lrc_score_players::getLocalPlayer()) return;
        collisions.NetworkReset(owner->player->networkId, attacker);
        return;
    }
    collisions.ResetVehicle(vehicle, other);
    if (nodeDamageCount > 0) std::fill_n(nodeDamage, nodeDamageCount, 0.f);
    *destroyed = 1;
}

namespace {

void calculateProjection(NativeScoreVehicle* first, NativeScoreVehicle* second,
    const NativeScoreVector* axis, NativeScoreVector* raw,
    NativeScoreVector* firstFiltered, NativeScoreVector* secondFiltered) {
    const Vector direction = *axis;
    const auto relative = Vector(first->velocity) - second->velocity;
    const auto projection = direction * relative.dot(direction);
    *raw = projection.store();
    // The test for the second vehicle uses the already rounded opposite.
    *firstFiltered = projection.dot(first->velocity) < 0 ? NativeScoreVector{} : *raw;
    const auto opposite = -Vector(*raw);
    *secondFiltered = opposite.dot(second->velocity) >= 0 ? opposite.store() : NativeScoreVector{};
}

bool applyOverride(NativeVehicleDamageParameter* parameter, const NativeVehicleDamageOverride* value) {
    if (parameter->assigned) return false;
    const double multiplier = value->multiplier;
    if (multiplier < 0 || multiplier > 0) {
        const double original = parameter->original;
        const double base = double(value->value) + *parameter->destination;
        *parameter->destination = float(multiplier * original + base - original);
    } else {
        parameter->assigned = 1;
        *parameter->destination = value->value;
    }
    return true;
}
} // namespace

void __fastcall ProcessVehicleScoreCollision(NativeScoreVehicle* first,
    const NativeVehicleCollisionPart* firstPart, const NativeScoreVector* firstImpulse,
    NativeScoreVehicle* second, const NativeVehicleCollisionPart* secondPart,
    const NativeScoreVector* secondImpulse, const NativeScoreVector* projectionAxis,
    NativeScoreVector* firstOutput, NativeScoreVector* secondOutput,
    const NativeScoreVector* point, const NativeScoreVector* normal) {
    auto& services = lrc::car::VehicleScoreDamageServices::Required();
    services.DispatchWorldContact(first, second, firstImpulse);
    NativeScoreVector raw, firstProjection, secondProjection;
    calculateProjection(first, second, projectionAxis, &raw, &firstProjection, &secondProjection);
    float firstDamage = 0.0f, secondDamage = 0.0f;
    auto* scoredFirst = first->methods->command(first, 0x10000001u) & 0xffu ? first : nullptr;
    auto* scoredSecond = second->methods->command(second, 0x10000001u) & 0xffu ? second : nullptr;
    firstOutput->x = 0.0f;
    firstOutput->y = 0.0f;
    firstOutput->z = 0.0f;
    secondOutput->x = 0.0f;
    secondOutput->y = 0.0f;
    secondOutput->z = 0.0f;
    // Native caller stack bytes may stay unassigned on early exits. Both
    // Damage modifier third words are unused; initialized source scratch avoids
    // reading indeterminate C++ storage without inventing a destruction result.
    std::uint8_t firstDestroyed = 0, secondDestroyed = 0;
    if (scoredFirst && scoredFirst->scoreDamage) {
        const auto node = firstPart->contactNode;
        const float mass = second->mass;
        const float square = float(Vector(raw).squared());
        firstDamage = scoredFirst->scoreDamage->process(scoredSecond, node, mass, square,
            firstPart->material, secondPart->material, &secondProjection, firstImpulse, 0,
            &firstDestroyed, point, normal);
    }
    if (scoredSecond && scoredSecond->scoreDamage) {
        const float square = float(Vector(raw).squared());
        const auto oppositeNormal = (-Vector(*normal)).store();
        secondDamage = scoredSecond->scoreDamage->process(scoredFirst, secondPart->contactNode,
            first->mass, square, secondPart->material, firstPart->material, &firstProjection,
            secondImpulse, 0, &secondDestroyed, point, &oppositeNormal);
    }
    // The original first modifier receives damage taken by the second vehicle,
    // and vice versa. The helper preserves both damage hooks and both impact
    // hooks (Blocking then Overtake), with freshly read manager entries.
    DispatchVehicleScoreCollision(scoredFirst, scoredSecond, firstDamage, secondDamage,
                                  secondDestroyed, firstDestroyed, firstImpulse, secondImpulse);
}

namespace lrc::car {

std::uint32_t ApplyVehicleDamageProperties(NativeScoreVehicle* vehicle) {
    auto* view = properties(vehicle);
    const float oldMass = view->mass;
    view->methods->prepare(vehicle);
    for (int i = 0; i < view->parameters.count; ++i) {
        auto& parameter = view->parameters.entries[i];
        *parameter.destination = parameter.original;
        parameter.assigned = 0;
    }
    std::uint32_t accepted = 1;
    auto* source = view->setup->resource->source;
    if (source && !(source->methods->apply(source, &view->parameters) & 0xffu)) accepted = 0;
    source = view->additionalResource->source;
    if (source && !(source->methods->apply(source, &view->parameters) & 0xffu)) accepted = 0;
    source = view->parameterSource;
    if (source && !(source->methods->apply(source, &view->parameters) & 0xffu)) accepted = 0;
    for (std::int32_t at = 0; at < view->overrideNames.count; ++at) {
        auto count = view->parameters.count;
        for (std::int32_t parameter = 0; parameter < count; ++parameter) {
            auto& name = view->overrideNames.entries[at];
            auto* record = view->parameters.entries + parameter;
            const char* text = name.characters && name.count > 0 ? name.characters : "";
            if (std::strcmp(text, record->name) != 0) continue;
            if (applyOverride(record, view->overrideValues.entries + at)) break;
            accepted = 0;
            count = view->parameters.count;
        }
    }
    view->methods->commit(vehicle);
    view->field500 = 0;
    view->field4f8 = 0;
    view->replayMultiplier = view->defaultReplayMultiplier;
    if (view->mass < oldMass || view->mass > oldMass) {
        // The saved mass is captured once, before the parameter loop. The
        // original oldMass / oldMass reweight is always rejected (one or NaN).
        view->mass = oldMass;
        view->massScale = 1;
    }
    auto count = view->sourceValues.count;
    if (count == 0) return accepted;
    NativeScoreVector* destination;
    if (count <= view->working.capacity) {
        view->working.count = count;
        destination = view->working.entries;
    } else {
        auto* allocator = view->working.allocator;
        auto* old = view->working.entries;
        const bool inPlace = allocator->methods->hasCapacity(allocator, old,
            static_cast<std::uint32_t>(count) * 12u);
        auto bytes = allocator->methods->blockSize(allocator, old); // called even on false
        if (inPlace) {
            destination = view->working.entries;
        } else {
            allocator = view->working.allocator;
            destination = static_cast<NativeScoreVector*>(allocator->methods->allocate(allocator,
                static_cast<std::uint32_t>(view->sourceValues.count) * 12u));
            bytes = allocator->methods->blockSize(allocator, destination);
            if (!destination) return accepted;
            auto* releaseAllocator = view->working.allocator;
            releaseAllocator->methods->release(releaseAllocator, view->working.entries);
            view->working.entries = destination;
        }
        view->working.capacity = static_cast<std::int32_t>(bytes / 12u);
        count = view->sourceValues.count;
        view->working.count = count;
    }
    std::memcpy(destination, view->sourceValues.entries, static_cast<std::uint32_t>(count) * 12u);
    return accepted;
}

std::uint32_t ReweightVehicle(NativeScoreVehicle* vehicle, float factor) {
    if (!(factor >= .0001) || factor == 1) return 0;
    properties(vehicle)->massScale *= factor;
    vehicle->mass *= factor;
    vehicle->inverseTotalWeight /= factor;
    for (int i = 0; i < vehicle->bodyCount; ++i) {
        vehicle->bodies[i].weight *= factor;
        vehicle->bodies[i].inverseWeight /= factor;
    }
    for (int i = 0; i < vehicle->segmentCount; ++i) {
        vehicle->segments[i].weight *= factor;
        vehicle->segments[i].inverseWeight /= factor;
    }
    return 1;
}

} // namespace lrc::car
