#include "GameVehicleWheelEffects.h"
#include "GameParticleMath.h"
#include "GamePhysicalVector.h"
#include "GameVehicleFactoryLoaders.h"
#include "ScoreReplayServices.h"
#include "include/NumericConversion.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using Track = NativeWheelEffectStorage;
using Effect = NativeWheelEffect;
using State = NativeWheelEffectState;
GameVehicleWheelEffects* activeWheelEffects;

template<class T>
T* allocateRecord(ScoreNativeTable<T*>& list) {
    auto* heap = lrc_score_host::scoreAllocator;
    void* memory = heap->methods->allocate(heap, sizeof(T));
    if (!memory) throw std::bad_alloc();
    auto* record = new (memory) T{};
    try {
        list.append(record);
    } catch (...) {
        heap->methods->release(heap, record);
        throw;
    }
    return record;
}

void clearTrack(Track& track) {
    constexpr float limit = (std::numeric_limits<float>::max)();
    track.updating = track.visible = track.active = 0;
    track.minimum = {limit, limit, limit};
    track.maximum = {-limit, -limit, -limit};
    track.center = {};
    track.radius = 0;
    // The index pattern is independent of the strip. Keep the high-water
    // mark in indices.count and reset only the number used for drawing.
    track.vertices.count = track.indexCount = 0;
}

void returnTrack(State& state, Track& track) {
    state.freeStorage.append(&track);
    state.vertexCount -= track.vertices.count;
    clearTrack(track);
}

bool recycleTrack(State& state, bool oneOnly) {
    const auto& tracks = state.allStorage;
    bool reclaimed = false;
    for (int i = tracks.count - 1; i >= 0; --i) {
        auto& track = *tracks.entries[i];
        if (!track.active || track.updating || track.visible) continue;
        returnTrack(state, track);
        if (oneOnly) return true;
        reclaimed = true;
    }
    return reclaimed;
}

bool roomForPair(State& state) {
    if (state.vertexCount <= state.vertexLimit - 2) return true;
    // At the vertex limit the game skips this sample and frees all finished,
    // off-screen strips for the following sample.
    recycleTrack(state, false);
    return false;
}

Track* acquireTrack(State& state) {
    auto& pool = state.freeStorage;
    if (!pool.count && state.allStorage.count >= state.storageLimit && !recycleTrack(state, true))
        return nullptr;
    Track* track;
    if (pool.count) {
        track = pool.entries[--pool.count];
    } else {
        track = allocateRecord(state.allStorage);
        track->vertices.initialize(lrc_score_host::scoreAllocator);
        track->indices.initialize(lrc_score_host::scoreAllocator);
        clearTrack(*track);
    }
    track->updating = track->visible = track->active = 1;
    return track;
}

void expandBox(Track& track, const NativeScoreVector& p) {
    auto& low = track.minimum;
    auto& high = track.maximum;
    low = {(std::min)(low.x, p.x), (std::min)(low.y, p.y), (std::min)(low.z, p.z)};
    high = {(std::max)(high.x, p.x), (std::max)(high.y, p.y), (std::max)(high.z, p.z)};
}

void appendPair(State& state, Track& track) {
    auto& vertices = track.vertices;
    const auto at = vertices.appendUninitialized(2);
    state.vertexCount += 2;
    if (!at) return;
    if (track.indexCount == track.indices.count) {
        constexpr int pattern[] = {1, 3, 0, 0, 3, 2};
        const int start = track.indices.appendUninitialized(6);
        for (int i = 0; i < 6; ++i)
            track.indices.entries[start + i] = at - 2 + pattern[i];
    }
    track.indexCount += 6;
}

void writePair(State& state, Effect& effect, Vector point, Vector direction,
               float distance, unsigned alpha, bool append, bool finishing) {
    auto& track = *effect.storage;
    const Vector normal = effect.normal;
    const auto side = normal.cross(-direction);
    const auto length = side.length();
    Vector transverse;
    if (length != 0) {
        // End caps and live samples round different components to floats.
        if (finishing)
            transverse = {float(side.x) / length, side.y / length, float(float(side.z) / length)};
        else
            transverse = (Vector(side.store()) / float(length)).store();
    }
    const auto half = transverse * (double(state.width) * .5);
    const auto offset = normal * state.verticalOffset;
    const auto a = (point - half + (finishing ? offset : Vector{offset.x, offset.y, float(offset.z)})).store();
    const auto b = (point + (finishing ? Vector{half.x, float(half.y), half.z} : half)
                    + (finishing ? offset : Vector{offset.x, float(offset.y), float(offset.z)})).store();
    const auto& c = effect.color;
    const std::uint32_t color = (alpha << 24) | (PhysicalColorByte(c.x) << 16) |
                                (PhysicalColorByte(c.y) << 8) | PhysicalColorByte(c.z);
    const double frames = (std::max)(1, state.frames);
    const float left = float(effect.frame / frames + state.spacing);
    const float right = float((double(effect.frame) + 1) / frames - state.spacing);
    if (append) appendPair(state, track);
    auto* tail = track.vertices.entries + track.vertices.count - 2;
    tail[0] = {a, color, left, distance};
    tail[1] = {b, color, right, distance};
    expandBox(track, a);
    expandBox(track, b);
    const auto center = (Vector(track.minimum) + track.maximum) * .5;
    track.center = center.store();
    track.radius = float((Vector(track.minimum) - center).length());
    effect.tip = point.store();
}

void __fastcall flushWheelEffect(Effect* effect, void*) {
    auto* track = effect->storage;
    if (!track) return;
    auto& state = GameVehicleWheelEffects::Required().state;
    if (track->vertices.count <= 4) {
        returnTrack(state, *track);
    } else {
        if (roomForPair(state)) {
            const Vector delta = Vector(effect->tip) - effect->anchor;
            const auto length = float(delta.length());
            const Vector direction = length ? Vector((Vector(delta.store()) / length).store()) : Vector{};
            const auto end = (Vector(effect->tip) + direction * state.minimumLength).store();
            const auto distance = float(double(length) + state.minimumLength + effect->distance);
            writePair(state, *effect, end, direction, distance, 0, true, true);
        }
        track->updating = 0;
    }
    effect->storage = nullptr;
    effect->elapsed = 0;
}

unsigned opacity(State& state, float pressure) {
    if (!(state.colorInitialized & 1)) {
        state.colorInitialized |= 1;
        state.colorMinimum = 50;
        state.colorMaximum = 255;
    }
    const auto low = (std::min)(state.pressureMinimum, state.pressureMaximum);
    const auto high = (std::max)(state.pressureMinimum, state.pressureMaximum);
    if (low == high || state.colorMinimum == state.colorMaximum) return 0;
    const auto value = (std::clamp)(pressure, low, high);
    // The original quantizes the ratio before scaling the alpha channel.
    const int level = TruncateToInt((double(value) - state.pressureMinimum) / (double(high) - low));
    return unsigned(state.colorMinimum + level * std::abs(state.colorMaximum - state.colorMinimum));
}

void __fastcall emitWheelEffect(Effect* effect, void*, const NativeScoreVector* surfaceNormal,
    const NativeScoreVector* contact, const NativeScoreVector* forward, const NativeScoreVector*,
    const NativeScoreVector* color, float pressure, std::int32_t frame) {
    auto& state = GameVehicleWheelEffects::Required().state;
    const auto normal = Vector(*surfaceNormal).unit();
    effect->normal = (normal.y < 0 ? -normal : normal).store();
    effect->color = *color;
    if (!(pressure >= state.pressureMinimum)) {
        effect->methods->flush(effect);
        return;
    }
    unsigned alpha = opacity(state, pressure);
    if (effect->frame != frame) effect->methods->flush(effect);
    effect->frame = frame;
    bool append = !effect->storage;
    if (append) {
        if (!roomForPair(state)) return;
        effect->storage = acquireTrack(state);
        if (!effect->storage) return;
        effect->tip = effect->anchor = *contact;
        effect->distance = 0;
        alpha = 0;
    }
    // Move the last pair while the contact is near the previous anchor.
    // Once it passes the segment limit, freeze that pair and extend the strip.
    double distance = effect->distance;
    Vector delta = Vector(*contact) - effect->anchor;
    float length = float(delta.length());
    if (!append && length > state.maximumLength) {
        distance += state.maximumLength;
        effect->distance = float(distance);
        effect->anchor = *contact;
        delta = Vector(*contact) - effect->tip;
        length = float(delta.length());
        append = true;
    }
    if (!length) delta = Vector(*forward).unit();
    append = append || effect->storage->vertices.count < 4;
    if (append && !roomForPair(state)) {
        effect->methods->flush(effect);
        return;
    }
    writePair(state, *effect, *contact, delta.store(), float(distance + length), alpha, append, false);
    effect->elapsed = 0;
}

void __fastcall destroyWheelEffect(Effect* effect, void*, std::uint32_t flags) {
    flushWheelEffect(effect, nullptr);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(effect);
}
const NativeWheelEffectMethods wheelEffectMethods{
    reinterpret_cast<decltype(NativeWheelEffectMethods::emit)>(&emitWheelEffect),
    reinterpret_cast<decltype(NativeWheelEffectMethods::flush)>(&flushWheelEffect),
    reinterpret_cast<decltype(NativeWheelEffectMethods::destroy)>(&destroyWheelEffect),
};
} // namespace

GameVehicleWheelEffects::GameVehicleWheelEffects(NativeWheelEffectState native) noexcept
    : state(native) {}
GameVehicleWheelEffects::~GameVehicleWheelEffects() { Deactivate(); }
void GameVehicleWheelEffects::Activate() {
    if (activeWheelEffects && activeWheelEffects != this)
        throw std::logic_error("The native wheel-effect owner is already active");
    activeWheelEffects = this;
}
void GameVehicleWheelEffects::Deactivate() noexcept {
    if (activeWheelEffects == this) activeWheelEffects = nullptr;
}
GameVehicleWheelEffects& GameVehicleWheelEffects::Required() {
    if (!activeWheelEffects) throw std::logic_error("The native wheel-effect owner is not bound");
    return *activeWheelEffects;
}
NativeWheelEffect* CreatePhysicalWheelEffect() {
    auto& state = GameVehicleWheelEffects::Required().state;
    auto* effect = allocateRecord(state.effects);
    effect->methods = &wheelEffectMethods;
    effect->color = {255, 255, 255};
    return effect;
}

void __fastcall ReleasePhysicalWheelEffect(NativeWheelEffect* effect) {
    auto& effects = GameVehicleWheelEffects::Required().state.effects;
    for (int i = 0; i < effects.count; ++i) {
        if (effects.entries[i] != effect) continue;
        if (effect) effect->methods->destroy(effect, 1);
        effects.erase(i);
        break;
    }
}

void __fastcall InitializePhysicalWheel(NativeScoreWheel* storage, void*, NativeScoreVehicle* vehicle) {
    static_assert(sizeof(NativePhysicalFactoryWheel) == sizeof(NativeScoreWheel));
    auto& wheel = *reinterpret_cast<NativePhysicalFactoryWheel*>(storage);
    wheel.effectIndex = 0;
    wheel.travelDistance = wheel.accumulatedDistance = 0;
    const auto* indices = wheel.bodyIndices;
    const auto& a = vehicle->bodies[indices[0]];
    const auto& b = vehicle->bodies[indices[1]];
    const auto& c = vehicle->bodies[indices[2]];
    const auto& d = vehicle->bodies[indices[3]];
    const auto& e = vehicle->bodies[indices[4]];
    const auto axle = Vector(b.position) - a.position;
    const auto offset = Vector(e.position) - a.position;
    const auto lengthSquared = axle.squared();
    const auto fraction = lengthSquared ? axle.dot(offset) / lengthSquared : 0.;
    wheel.sliderLength = float((Vector(d.position) - c.position).length());
    wheel.chassisLength = float(std::sqrt(lengthSquared));
    wheel.axleFraction = float(fraction);
    wheel.sideOffset = float(std::sqrt((std::max)(0., offset.squared() - lengthSquared * (fraction * fraction))));
    const double chassis = 1. / (double(a.weight) + b.weight);
    const double slider = 1. / (double(c.weight) + d.weight);
    wheel.chassisInverseMass = float(chassis);
    wheel.sliderInverseMass = float(slider);
    if (!wheel.mobility) wheel.mobility = float(chassis / (slider + chassis));
    wheel.stepValue = 0;
    wheel.contact = -10;
    if (wheel.effect) ReleasePhysicalWheelEffect(wheel.effect);
    wheel.effect = CreatePhysicalWheelEffect();
}

void DestroyPhysicalWheelEffectStorage(NativeWheelEffectStorage* storage, std::uint32_t flags) {
    storage->indices.release();
    storage->vertices.release();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(storage);
}

void ResetPhysicalWheelEffects() {
    auto& state = GameVehicleWheelEffects::Required().state;
    for (int i = 0; i < state.effects.count; ++i) {
        auto* effect = state.effects.entries[i];
        effect->methods->flush(effect);
    }
    for (int i = 0; i < state.allStorage.count; ++i) {
        auto* track = state.allStorage.entries[i];
        if (track->active) returnTrack(state, *track);
    }
}

void UpdatePhysicalWheelEffects(float deltaTime) {
    auto& state = GameVehicleWheelEffects::Required().state;
    if (!state.allStorage.count) return;
    for (int i = 0; i < state.effects.count; ++i) {
        auto* effect = state.effects.entries[i];
        if (!effect->storage) continue;
        const double elapsed = double(effect->elapsed) + deltaTime;
        effect->elapsed = float(elapsed);
        if (elapsed >= state.finalizeTime) effect->methods->flush(effect);
    }
}
} // namespace lrc::game
