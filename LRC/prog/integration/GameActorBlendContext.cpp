#include "GameActorBlendContext.h"
#include "GameActorLeaves.h"
#include "GameActorResources.h"
#include "game/GamePhysicalVector.h"
#include "anim_v20/AnimKeyMath.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
namespace keys = dagor::animation::keys;
constexpr double minimumWeight = .001;

template<class T>
void resizeBlendBuffer(T*& data, int count, NativeScoreAllocator* heap) {
    if (unsigned(count) > INT32_MAX / sizeof(T)) throw std::bad_alloc();
    if (count == 0) {
        if (data) heap->methods->release(heap, data);
        data = nullptr;
        return;
    }
    auto* memory = heap->methods->reallocate(heap, data, count * sizeof(T));
    if (!memory) throw std::bad_alloc();
    data = static_cast<T*>(memory);
    std::fill_n(data, count, T{});
}

void mapChannel(const NativeActorAnimationChannel& channel, int* ids,
                foundation::NameMap32& names) {
    for (int i = channel.count - 1; i >= 0; --i)
        ids[i] = AddNativeGameName(names, channel.names[i]);
}

Vector sampleVector(const NativeActorAnimationTrack& track, int tick) {
    const auto [index, t] = keys::findKey(track.ticks, track.count, tick);
    const auto v = keys::cubicVector(track.keys.vectors[index].coefficients, t);
    return {v[0], v[1], v[2]};
}

dagor::animation::AnimationQuaternion sampleRotation(const NativeActorAnimationTrack& track, int tick) {
    const auto [index, t] = keys::findKey(track.ticks, track.count, tick);
    const auto* key = track.keys.quaternions + index;
    return keys::rotation(key->coefficients, t ? key[1].coefficients : nullptr, t);
}

template<class Record, class Sampler>
void sampleChannel(const NativeActorAnimationChannel& channel, const NativeActorAnimationChannel& position,
                   Record* records, int nodeCount, const int* ids, float weight, int tick, Sampler sample) {
    for (int i = 0; i < channel.count; ++i) {
        const int node = ids[i];
        if (node < 0 || node >= nodeCount) continue;
        // A2D binds all three channels to the position weights. An independent
        // scale or rotation track may have no corresponding position track.
        const auto* weights = position.weights && i < position.count ? position.weights : channel.weights;
        const double contribution = weights ? double(weights[i]) * weight : weight;
        if (!(contribution >= minimumWeight)) continue;
        const auto& track = channel.tracks[i];
        if (track.count <= 0 || !track.keys.raw) continue;
        auto& target = records[node];
        if (unsigned(target.count) >= target.values.size())
            throw std::runtime_error("Too many animation layers for a skeleton node");
        target.values[target.count] = sample(track, tick);
        target.weights[target.count] = float(contribution);
        target.totalWeight += target.weights[target.count];
        ++target.count;
    }
}

void evaluateWeights(NativeActorBlendOwner& owner, NativeActorAnimationState* state,
                     NativeActorAnimationNode* root) {
    if (owner.weightCount) std::fill_n(owner.weights, owner.weightCount, NativeActorBlendContext{});
    if (owner.postBlendWeightCount) std::fill_n(owner.postBlendWeights, owner.postBlendWeightCount, 0.0f);
    if (root) root->methods->evaluate(root, state, 1, owner.weights);
}

} // namespace

NativeActorBlendOwner& ActorBlendOwner(NativeActorAnimationGraph& graph) {
    return *reinterpret_cast<NativeActorBlendOwner*>(&graph.contextOwners);
}

void PrepareNativeActorBlend(NativeActorBlendOwner& owner) {
    if (owner.ready) return;
    auto* heap = lrc_score_host::scoreAllocator;
    ClearActorNameMap(owner.names);
    for (int i = 0; i < owner.records.count; ++i) {
        auto& record = owner.records.entries[i];
        if (record.positions) lrc_score_host::releaseAnyMemory(record.positions);
        record = {};
    }
    auto& records = owner.records;
    records.count = 0;
    const int count = owner.leaves.count;
    if (count > records.capacity) {
        resizeBlendBuffer(records.entries, count, records.allocator);
        records.capacity = count;
    }
    records.count = count;
    for (int i = count - 1; i >= 0; --i) {
        auto& record = records.entries[i];
        record = {};
        auto* leaf = reinterpret_cast<NativeActorBlendLeaf*>(owner.leaves.entries[i]);
        if (!leaf || !leaf->resource) continue;
        auto& data = *leaf->resource;
        const auto channels = std::int64_t(data.position.count) + data.scale.count + data.rotation.count;
        if (!channels) continue;
        if (data.position.count < 0 || data.scale.count < 0 || data.rotation.count < 0 ||
            channels > INT32_MAX / 4) throw std::bad_alloc();
        resizeBlendBuffer(record.positions, int(channels), heap);
        record.scales = record.positions + data.position.count;
        record.rotations = record.scales + data.scale.count;
        mapChannel(data.position, record.positions, owner.names);
        mapChannel(data.scale, record.scales, owner.names);
        mapChannel(data.rotation, record.rotations, owner.names);
    }
    resizeBlendBuffer(owner.weights, count, heap);
    owner.weightCount = count;
    const int nodes = owner.names.count;
    resizeBlendBuffer(owner.positions, nodes, heap);
    resizeBlendBuffer(owner.scales, nodes, heap);
    resizeBlendBuffer(owner.rotations, nodes, heap);
    for (int i = 0; i < nodes; ++i) owner.scales[i].values[0] = {1, 1, 1};
    auto& flags = owner.nodeFlags;
    resizeBlendBuffer(flags.entries, nodes, flags.allocator);
    flags.count = flags.capacity = nodes;
    owner.ready = true;
}

void __fastcall EvaluateNativeActorBlend(NativeActorBlendOwner* owner, void*, NativeActorAnimationState* state,
                                         NativeActorAnimationNode* root) {
    if (!owner->ready) PrepareNativeActorBlend(*owner);
    const int nodes = owner->names.count;
    const int leaves = owner->leaves.count;
    evaluateWeights(*owner, state, root);
    for (int i = 0; i < nodes; ++i) {
        owner->positions[i].count = owner->scales[i].count = owner->rotations[i].count = 0;
        owner->positions[i].totalWeight = owner->scales[i].totalWeight = owner->rotations[i].totalWeight = 0;
    }
    for (int i = 0; i < leaves; ++i) {
        const auto* leaf = reinterpret_cast<const NativeActorBlendLeaf*>(owner->leaves.entries[i]);
        if (!leaf || !leaf->resource) continue;
        const float weight = owner->weights[i].weight;
        if (!(weight >= minimumWeight)) continue;
        const auto& record = owner->records.entries[i];
        const auto& data = *leaf->resource;
        const int tick = leaf->currentTick;
        auto vectorAt = [](const auto& track, int t) {
            const auto v = sampleVector(track, t).store();
            return dagor::animation::AnimationVector{v.x, v.y, v.z};
        };
        sampleChannel(data.position, data.position, owner->positions, nodes, record.positions, weight, tick, vectorAt);
        sampleChannel(data.scale, data.position, owner->scales, nodes, record.scales, weight, tick, vectorAt);
        sampleChannel(data.rotation, data.position, owner->rotations, nodes, record.rotations, weight, tick, sampleRotation);
    }
    // Nodes without an active channel retain their last computed pose.
    for (int i = 0; i < nodes; ++i) {
        auto& position = owner->positions[i];
        auto& scale = owner->scales[i];
        auto& rotation = owner->rotations[i];
        if (position.count || scale.count || rotation.count) owner->nodeFlags.entries[i] = 1;
        keys::combineVectors(position);
        keys::combineVectors(scale);
        keys::combineRotations(rotation);
    }
}

std::uint32_t __fastcall WriteNativeActorBlendMatrix(NativeActorBlendOwner* owner, void*, int index,
                                                    NativeScoreTransform* result) {
    if (index < 0 || index >= owner->names.count || !owner->nodeFlags.entries[index]) return 0;
    const auto& p = owner->positions[index].values[0];
    const auto& scale = owner->scales[index].values[0];
    const auto& q = owner->rotations[index].values[0];
    const auto matrix = keys::transform(p, scale, q);
    std::copy(matrix.begin(), matrix.end(), result->columns);
    return 1;
}

void __fastcall ApplyNativeActorPostBlends(NativeActorBlendOwner* owner, void*, NativeActorAnimationState* state,
                                          NativeActorGeometryTree* tree) {
    for (int i = 0; i < owner->postBlends.count && i < owner->postBlendWeightCount; ++i) {
        const float weight = owner->postBlendWeights[i];
        auto* node = owner->postBlends.entries[i];
        if (weight > 0 && node) node->methods->apply(node, state, weight, tree);
    }
}

void __fastcall EvaluateNativeActorOriginVelocity(NativeActorBlendOwner* owner, void*, NativeActorAnimationState* state,
                                                  NativeActorAnimationNode* root, std::uint8_t evaluate) {
    if (!owner->ready) PrepareNativeActorBlend(*owner);
    const int count = owner->leaves.count;
    if (evaluate) evaluateWeights(*owner, state, root);
    NativeScoreVector linear{}, angular{};
    float linearWeight = 0, angularWeight = 0;
    for (int i = 0; i < count; ++i) {
        const float weight = owner->weights[i].weight;
        if (!(weight >= minimumWeight)) continue;
        auto* leaf = reinterpret_cast<NativeActorBlendLeaf*>(owner->leaves.entries[i]);
        if (!leaf || !leaf->resource || leaf->disableOriginVelocity) continue;
        const int tick = leaf->currentTick;
        const float rate = leaf->playbackRate;
        const float scale = leaf->timeScaleParameter < 0 ? 1 :
            state->methods->getFloat(state, leaf->timeScaleParameter);
        const float speed = rate * scale;
        const auto& data = *leaf->resource;
        if (data.linearVelocity.count > 0)
            linear = (Vector(linear) + sampleVector(data.linearVelocity, tick) * speed * weight).store();
        linear = (Vector(linear) + Vector(leaf->addedMovement) * scale * weight).store();
        linearWeight += weight;
        if (data.angularVelocity.count > 0)
            angular = (Vector(angular) + sampleVector(data.angularVelocity, tick) * speed * weight).store();
        angularWeight += weight;
    }
    owner->linearVelocity = linearWeight > 0 ? (Vector(linear) / linearWeight).store() : NativeScoreVector{};
    owner->angularVelocity = angularWeight > 0 ? (Vector(angular) / angularWeight).store() : NativeScoreVector{};
}
} // namespace lrc::game
