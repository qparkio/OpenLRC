#include "../include/anim_v20/AnimPoseBlend.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "AnimKeyMath.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace dagor::animation {
namespace {
AnimationVector sampleVector(const ResourceTrack& track, int tick) {
    if (!track.coefficients) throw std::invalid_argument("Animation track has no keys");
    const auto [index, t] = keys::findKey(track.ticks, track.keyCount, tick);
    const auto v = keys::cubicVector(track.coefficients + index * 12, t);
    return {float(v[0]), float(v[1]), float(v[2])};
}

AnimationQuaternion sampleQuaternion(const ResourceTrack& track, int tick) {
    if (!track.coefficients) throw std::invalid_argument("Animation track has no keys");
    const auto [index, t] = keys::findKey(track.ticks, track.keyCount, tick);
    const auto* key = track.coefficients + index * 16;
    return keys::rotation(key, t ? key + 16 : nullptr, t);
}

template<class Accumulator,class Sample>
void accumulate(Accumulator& target,float weight,Sample&& sample) {
    // The original logs the eighth contribution, then writes beyond the
    // seven-slot array. That invalid-storage case is rejected explicitly.
    if(target.count<0 || target.count>=7)
        throw std::overflow_error("native pose channel exceeds seven contributors");
    target.weights[target.count]=weight;
    target.values[target.count]=sample();
    target.totalWeight=static_cast<float>(double(weight)+target.totalWeight);
    ++target.count;
}
}

void BlendAnimationPose(GraphControllerRegistry& graph,AnimationState& state,
                        GraphBlendNode& root,AnimationPoseBuffers& pose) {
    auto& context=graph.leafContext();
    if(!pose.initialized || !context.prepared())
        throw std::logic_error("pose mappings must be prepared before blending");
    const int nodeCount=pose.names.Count(),leafCount=context.count();
    std::fill(context.weights().begin(),context.weights().end(),0.0f);
    graph.postBlendContext().prepareWeights();
    graph.evaluate(root,state,1.0f,context.weights().data());
    for(int node=0;node<nodeCount;++node) {
        pose.positions[node].count=0;pose.positions[node].totalWeight=0;
        pose.scales[node].count=0;pose.scales[node].totalWeight=0;
        pose.rotations[node].count=0;pose.rotations[node].totalWeight=0;
    }
    for(int i=0;i<leafCount;++i) {
        const auto* leaf=dynamic_cast<const GraphLeafNode*>(context.leaf(i).get());
        if(!leaf || !leaf->resource())continue;
        const float leafWeight=context.weights().at(i);
        if(!(static_cast<double>(leafWeight)>=.001))continue;
        const auto& common=leaf->resource()->commonChannels();
        const auto& map=pose.leaves.at(i);
        const auto tick=leaf->currentTick();
        auto channels=[&](const std::optional<ResourceChannel>& channel,
                          const std::vector<int>& ids,auto& accumulators,auto&& sample) {
            if(!channel)return;
            for(std::size_t track=0;track<channel->tracks.size();++track) {
                const int index=ids.at(track);
                if(index<0)continue;
                // 005AA9B1, 005AAC33 and 005AAEB7 all load +38: the position
                // weights. Scale/rotation use their own keys but this table.
                if(!common.position || track>=common.position->tracks.size())
                    throw std::invalid_argument("native pose position-weight table is too short");
                const double weight=double(common.position->tracks[track].weight)*leafWeight;
                const float stored=static_cast<float>(weight);
                if(!(weight>=double(.001)))continue; // compare before the float reload
                accumulate(accumulators.at(index),stored,[&]{return sample(channel->tracks[track],tick);});
            }
        };
        channels(common.position,map.position,pose.positions,sampleVector);
        channels(common.scale,map.scale,pose.scales,sampleVector);
        channels(common.rotation,map.rotation,pose.rotations,sampleQuaternion);
    }
    for (int i = 0; i < nodeCount; ++i) {
        if (pose.positions[i].count || pose.scales[i].count || pose.rotations[i].count)
            pose.active[i] = 1;
        keys::combineVectors(pose.positions[i]);
        keys::combineVectors(pose.scales[i]);
        keys::combineRotations(pose.rotations[i]);
    }
}
}
