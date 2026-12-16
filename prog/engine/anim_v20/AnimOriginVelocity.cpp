#include "../include/anim_v20/AnimOriginVelocity.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "PostBlendReal.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace dagor::animation {
namespace {
using Real=detail::PostBlendReal;
using Sample=std::array<Real,3>;

std::int32_t tickDifference(std::int32_t a,std::int32_t b) {
    const auto word=static_cast<std::uint32_t>(a)-static_cast<std::uint32_t>(b);
    std::int32_t result;std::memcpy(&result,&word,4);return result;
}

// The root-motion body expands this search/polynomial twice. The three FST
// stores at 005ACF2E/34/3A do not pop their values: the following products use
// the live extended samples, not values rounded through a float return type.
Sample sampleVelocity(const ResourceTrack& track,std::int32_t tick) {
    if(!track.keyCount || !track.coefficients)
        throw std::invalid_argument("native velocity track has no keys");
    auto value=[&](std::size_t index) {
        const auto* key=track.coefficients+index*12;
        return Sample{{key[0],key[1],key[2]}};
    };
    if(track.keyCount==1)return value(0);
    if(!track.ticks)throw std::invalid_argument("native velocity track has no ticks");
    if(tick<=track.ticks[0])return value(0);
    const std::size_t last=track.keyCount-1;
    if(tick>=track.ticks[last])return value(last);
    std::size_t lower=0,upper=last;
    while(upper-lower>1) {
        const auto middle=(upper+lower)/2;
        if(track.ticks[middle]==tick)return value(middle);
        if(track.ticks[middle]<tick)lower=middle;else upper=middle;
    }
    // FILD loads exact signed int32 differences; there is no preliminary
    // binary32 conversion of ticks or the interpolation fraction.
    const Real fraction=Real(tickDifference(tick,track.ticks[lower]))/
                        Real(tickDifference(track.ticks[upper],track.ticks[lower]));
    const auto* key=track.coefficients+lower*12;Sample result;
    for(int axis=0;axis<3;++axis)
        result[axis]=((Real(key[axis+9])*fraction+key[axis+6])*fraction+key[axis+3])*fraction+key[axis];
    return result;
}
}

AnimationOriginVelocity CalculateAnimationOriginVelocity(GraphControllerRegistry& graph,
    AnimationState& state,GraphBlendNode* root,std::uint8_t evaluateWeights) {
    detail::PostBlendPrecisionScope precision;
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
        const Real speed=node->timeScaleParameter()<0 ? Real(1) : Real(state.getFloat(node->timeScaleParameter()));
        const float scaledRate=static_cast<float>(Real(rate)*speed); // 005ACDD4
        const auto& channels=node->resource()->commonChannels();
        if(channels.linearVelocity && channels.linearVelocity->keyCount) {
            const auto sample=sampleVelocity(*channels.linearVelocity,tick);
            for(int axis=0;axis<3;++axis)
                result.linear[axis]=static_cast<float>(sample[axis]*scaledRate*weight+result.linear[axis]);
        }
        for(int axis=0;axis<3;++axis)
            result.linear[axis]=static_cast<float>(Real(node->extraMotion()[axis])*speed*weight+result.linear[axis]);
        linearWeight=static_cast<float>(Real(linearWeight)+weight);
        if(channels.angularVelocity && channels.angularVelocity->keyCount) {
            const auto sample=sampleVelocity(*channels.angularVelocity,tick);
            for(int axis=0;axis<3;++axis)
                result.angular[axis]=static_cast<float>(sample[axis]*scaledRate*weight+result.angular[axis]);
        }
        // A missing channel still contributes to the denominator. Both
        // accumulators have explicit float stores after every eligible leaf.
        angularWeight=static_cast<float>(Real(angularWeight)+weight);
    }
    for(int axis=0;axis<3;++axis) {
        result.linear[axis]=linearWeight>0 ? static_cast<float>(Real(result.linear[axis])/linearWeight) : 0.0f;
        result.angular[axis]=angularWeight>0 ? static_cast<float>(Real(result.angular[axis])/angularWeight) : 0.0f;
    }
    return result;
}
}
