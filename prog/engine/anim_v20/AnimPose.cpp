#include "../include/anim_v20/AnimPose.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "AnimKeyMath.h"
#include <stdexcept>

namespace dagor::animation {
void PrepareAnimationPose(GraphControllerRegistry& graph,AnimationPoseBuffers& pose) {
    auto& context=graph.leafContext();
    if(pose.initialized && context.prepared())return;
    pose.names.Clear();pose.leaves.clear();pose.leaves.resize(context.count());
    // Native builds all mappings in reverse leaf order, and adds names in
    // reverse track order within position, then scale, then rotation.
    for(int i=context.count()-1;i>=0;--i) {
        const auto* leaf=dynamic_cast<const GraphLeafNode*>(context.leaf(i).get());
        if(!leaf) {
            if(context.leaf(i))throw std::invalid_argument("native pose context contains a non-leaf");
            continue;
        }
        if(!leaf->resource())continue;
        const auto& common=leaf->resource()->commonChannels();auto& map=pose.leaves[i];
        auto channel=[&](const std::optional<ResourceChannel>& source,std::vector<int>& destination) {
            if(!source)return;
            destination.resize(source->tracks.size());
            for(std::size_t j=source->tracks.size();j>0;--j)
                destination[j-1]=pose.names.Add(source->tracks[j-1].name);
        };
        channel(common.position,map.position);channel(common.scale,map.scale);channel(common.rotation,map.rotation);
    }
    const auto count=static_cast<std::size_t>(pose.names.Count());
    pose.positions.assign(count,{});pose.scales.assign(count,{});pose.rotations.assign(count,{});
    for(auto& scale:pose.scales)scale.values[0]={{1,1,1}};
    pose.active.assign(count,0);
    // Native newly allocated weight words are indeterminate until evaluation
    // clears them. The established typed weight-buffer adapter initializes
    // them; no claim is made for observing native uninitialized words.
    context.prepareWeights();pose.initialized=true;
}

bool ReadAnimationPoseTransform(const AnimationPoseBuffers& pose,int index,NodeTransform& output) {
    if(index<0 || index>=pose.names.Count() || !pose.active.at(index))return false;
    output = keys::transform(pose.positions.at(index).values[0], pose.scales.at(index).values[0],
                             pose.rotations.at(index).values[0]);
    return true;
}

void ApplyAnimationPostBlend(GraphControllerRegistry& graph,AnimationState& state,GeometryNodeTree& tree) {
    auto& context=graph.postBlendContext();int count=context.count();
    for(int i=0;i<count;++i) {
        const auto& stored=context.weights().at(i);
        if(!stored)throw std::logic_error("native post weights were not initialized");
        const float weight=*stored;
        if(weight>0)if(auto* node=context.node(i)) {
            node->apply(state,weight,tree);
            count=context.count(); // 005AD3DD: refresh only after dispatch
        }
    }
}
}
