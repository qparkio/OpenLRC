#include "../include/anim_v20/AnimOriginVelocity.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "AnimKeyMath.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace dagor::animation {
namespace {
std::array<double, 3> sampleVelocity(const ResourceTrack& track, int tick) {
    if (!track.coefficients) throw std::invalid_argument("Velocity track has no keys");
    const auto [index, t] = keys::findKey(track.ticks, track.keyCount, tick);
    return keys::cubicVector(track.coefficients + index * 12, t);
}
}

AnimationOriginVelocity CalculateAnimationOriginVelocity(GraphControllerRegistry& graph,
    AnimationState& state,GraphBlendNode* root,std::uint8_t evaluateWeights) {
    auto& context=graph.leafContext();
    const int count=context.count(); // captured before the root callback
    if(evaluateWeights) {
        std::fill(context.weights().begin(),context.weights().end(),0.0f);
        graph.postBlendContext().prepareWeights();
        if(!root)throw std::invalid_argument("native root velocity evaluation requires a root");
        graph.evaluate(*root,state,1.0f,context.weights().data());
    }
    AnimationOriginVelocity result;
    float linearWeight=0,angularWeight=0;
    for(int i=0;i<count;++i) {
        const float weight=context.weights().at(i);
        // 005ACD66 compares against a binary64 .001, with JB also skipping
        // unordered values. .001f itself is slightly above that threshold.
        if(!(static_cast<double>(weight)>=0.001))continue;
        const auto* node=dynamic_cast<const GraphLeafNode*>(context.leaf(i).get());
        if(!node) {
            if(context.leaf(i))throw std::invalid_argument("native leaf context contains a non-leaf");
            continue;
        }
        if(!node->resource() || node->disableOriginVelocity())continue;
        const auto tick=node->currentTick();
        const float rate=node->currentRate();
        const double speed=node->timeScaleParameter()<0 ? double(1) : double(state.getFloat(node->timeScaleParameter()));
        const float scaledRate=static_cast<float>(double(rate)*speed); // 005ACDD4
        const auto& channels=node->resource()->commonChannels();
        if(channels.linearVelocity && channels.linearVelocity->keyCount) {
            const auto sample=sampleVelocity(*channels.linearVelocity,tick);
            for(int axis=0;axis<3;++axis)
                result.linear[axis]=static_cast<float>(sample[axis]*scaledRate*weight+result.linear[axis]);
        }
        for(int axis=0;axis<3;++axis)
            result.linear[axis]=static_cast<float>(double(node->extraMotion()[axis])*speed*weight+result.linear[axis]);
        linearWeight=static_cast<float>(double(linearWeight)+weight);
        if(channels.angularVelocity && channels.angularVelocity->keyCount) {
            const auto sample=sampleVelocity(*channels.angularVelocity,tick);
            for(int axis=0;axis<3;++axis)
                result.angular[axis]=static_cast<float>(sample[axis]*scaledRate*weight+result.angular[axis]);
        }
        // A missing channel still contributes to the denominator. Both
        // accumulators have explicit float stores after every eligible leaf.
        angularWeight=static_cast<float>(double(angularWeight)+weight);
    }
    for(int axis=0;axis<3;++axis) {
        result.linear[axis]=linearWeight>0 ? static_cast<float>(double(result.linear[axis])/linearWeight) : 0.0f;
        result.angular[axis]=angularWeight>0 ? static_cast<float>(double(result.angular[axis])/angularWeight) : 0.0f;
    }
    return result;
}
}
