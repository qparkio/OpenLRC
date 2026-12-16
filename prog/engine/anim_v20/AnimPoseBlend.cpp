#include "../include/anim_v20/AnimPoseBlend.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "PostBlendReal.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace dagor::animation {
namespace {
using Real=detail::PostBlendReal;
using Quaternion=std::array<Real,4>;

std::int32_t tickDifference(std::int32_t left,std::int32_t right) {
    const auto bits=static_cast<std::uint32_t>(left)-static_cast<std::uint32_t>(right);
    std::int32_t result;std::memcpy(&result,&bits,4);return result;
}

struct KeyInterval {
    std::size_t lower,upper;
    Real fraction;
};
KeyInterval findInterval(const ResourceTrack& track,std::int32_t tick) {
    if(!track.keyCount || !track.coefficients)
        throw std::invalid_argument("native pose track has no keys");
    if(track.keyCount==1)return {0,0,0};
    if(!track.ticks)throw std::invalid_argument("native pose track has no ticks");
    if(tick<=track.ticks[0])return {0,0,0};
    const auto last=track.keyCount-1;
    if(tick>=track.ticks[last])return {last,last,0};
    std::size_t lower=0,upper=last;
    while(upper-lower>1) {
        const auto middle=(lower+upper)/2;
        if(track.ticks[middle]==tick)return {middle,middle,0};
        if(track.ticks[middle]<tick)lower=middle;else upper=middle;
    }
    return {lower,upper,Real(tickDifference(tick,track.ticks[lower]))/
                        Real(tickDifference(track.ticks[upper],track.ticks[lower]))};
}

AnimationVector sampleVector(const ResourceTrack& track,std::int32_t tick) {
    const auto interval=findInterval(track,tick);
    const float* key=track.coefficients+interval.lower*12;
    if(interval.lower==interval.upper)return {{key[0],key[1],key[2]}};
    AnimationVector result;
    for(int axis=0;axis<3;++axis)
        result[axis]=static_cast<float>(((Real(key[axis+9])*interval.fraction+key[axis+6])*
            interval.fraction+key[axis+3])*interval.fraction+key[axis]);
    return result;
}

// The original approximates spherical interpolation with a polynomial time
// warp and an iterative reciprocal-length estimate. These are the literal
// binary32 constants, not replacements with sin/acos/sqrt.
constexpr float warpSlope=-0.82279688119888305664f;
constexpr float warpScale=0.58549219369888305664f;
constexpr float normalizationBase=1.02143514156341552734f;
constexpr float normalizationOffset=-0.95906597375869750977f;
constexpr float normalizationSlope=-0.53251558542251586914f;

Real quaternionDot(const Quaternion& left,const Quaternion& right) {
    return ((left[0]*right[0]+left[1]*right[1])+left[2]*right[2])+left[3]*right[3];
}

enum class InterpolationStage { Endpoints,Tangents,Final,Reduction };
Real roundFloat(Real value) {return Real(static_cast<float>(value));}
Real roundDouble(Real value) {return Real(static_cast<double>(value));}

Real warpedTime(Real dot,Real fraction,InterpolationStage stage) {
    if(stage!=InterpolationStage::Reduction)dot=roundFloat(dot);
    Real scaledDot=dot*warpSlope;
    if(stage==InterpolationStage::Tangents || stage==InterpolationStage::Final)scaledDot=roundFloat(scaledDot);
    const Real edge=scaledDot+1;
    const Real correction=edge*edge*warpScale;
    const bool secondHalf=fraction>Real(.5f);
    const Real t=secondHalf ? Real(1)-fraction : fraction;
    const Real warped=(((t-3+t)*(t*correction)+1)+correction)*t;
    const Real result=secondHalf ? Real(1)-warped : warped;
    return stage==InterpolationStage::Endpoints || stage==InterpolationStage::Tangents ? roundFloat(result) : result;
}

Quaternion interpolateQuaternion(const Quaternion& left,const Quaternion& right,Real fraction,
                                 InterpolationStage stage=InterpolationStage::Reduction) {
    Real dot=quaternionDot(left,right);
    const bool reverse=dot<Real(0);
    if(reverse)dot=-dot;
    const Real t=warpedTime(dot,fraction,stage);
    Quaternion result;
    for(int axis=0;axis<4;++axis)
        result[axis]=((reverse ? -right[axis] : right[axis])-left[axis])*t+left[axis];
    const Real squared=quaternionDot(result,result);
    Real inverse=(squared+normalizationOffset)*normalizationSlope+normalizationBase;
    // The two inner key interpolations spill the length estimate and every
    // correction to float. The outer interpolation and cross-leaf reduction
    // retain extended values. A single generic slerp loses these distinctions.
    const bool storedNormalization=stage==InterpolationStage::Endpoints || stage==InterpolationStage::Tangents;
    if(storedNormalization)inverse=roundFloat(inverse);
    const Real squaredReload=storedNormalization ? roundFloat(squared) : squared;
    if(squared<=Real(.91521198)) {
        inverse=((inverse*inverse*squaredReload+normalizationOffset)*normalizationSlope+normalizationBase)*inverse;
        if(storedNormalization)inverse=roundFloat(inverse);
        if(squaredReload<=Real(.6521197)) {
            inverse=((inverse*inverse*squaredReload+normalizationOffset)*normalizationSlope+normalizationBase)*inverse;
            if(storedNormalization)inverse=roundFloat(inverse);
        }
    }
    if(stage==InterpolationStage::Endpoints) {
        // Registers holding Z/W are spilled as doubles while the reciprocal
        // length is refined. X/Y retain their live extended values.
        result[2]=roundDouble(result[2]);result[3]=roundDouble(result[3]);
    } else if(stage==InterpolationStage::Tangents) {
        // Tangent X/Y/Z are reloaded through the float scratch records; W
        // remains live. The outer interpolation observes the same split.
        for(int axis=0;axis<3;++axis)result[axis]=roundFloat(result[axis]);
    }
    for(auto& value:result)value*=inverse;
    if(stage==InterpolationStage::Tangents)
        for(int axis=0;axis<3;++axis)result[axis]=roundFloat(result[axis]);
    return result;
}

Quaternion loadQuaternion(const float* source) {
    return {{source[0],source[1],source[2],source[3]}};
}

AnimationQuaternion sampleQuaternion(const ResourceTrack& track,std::int32_t tick) {
    const auto interval=findInterval(track,tick);
    const float* first=track.coefficients+interval.lower*16;
    if(interval.lower==interval.upper)return {{first[4],first[5],first[6],first[7]}};
    const float* next=track.coefficients+interval.upper*16;
    const Real t=static_cast<float>(interval.fraction);
    const auto endpoints=interpolateQuaternion(loadQuaternion(first+4),loadQuaternion(next+4),t,InterpolationStage::Endpoints);
    const auto tangents=interpolateQuaternion(loadQuaternion(first+8),loadQuaternion(first+12),t,InterpolationStage::Tangents);
    const auto result=interpolateQuaternion(endpoints,tangents,(Real(1)-t)*2*t,InterpolationStage::Final);
    AnimationQuaternion output;
    for(int axis=0;axis<4;++axis)output[axis]=static_cast<float>(result[axis]);
    return output;
}

void reduceVector(AnimationVectorAccumulator& accumulator,std::uint8_t& active) {
    if(accumulator.count>0)active=1;
    if(accumulator.count<=1)return;
    for(int axis=0;axis<3;++axis) {
        Real sum=Real(accumulator.values[0][axis])*accumulator.weights[0]/accumulator.totalWeight;
        for(int i=1;i<accumulator.count;++i)
            sum=sum+Real(accumulator.values[i][axis])*accumulator.weights[i]/accumulator.totalWeight;
        accumulator.values[0][axis]=static_cast<float>(sum);
    }
}

void reduceQuaternion(AnimationQuaternionAccumulator& accumulator,std::uint8_t& active) {
    if(accumulator.count>0)active=1;
    if(accumulator.count<=1)return;
    Quaternion result=loadQuaternion(accumulator.values[0].data());
    float total=accumulator.weights[0];
    for(int i=1;i<accumulator.count;++i) {
        const Real sum=Real(total)+accumulator.weights[i];
        // The first pair keeps its ratio extended (005AC22B). Later pairs
        // reload the explicit float store at 005AC5F1.
        Real fraction=Real(accumulator.weights[i])/sum;
        if(i>1)fraction=roundFloat(fraction);
        total=static_cast<float>(sum);
        result=interpolateQuaternion(result,loadQuaternion(accumulator.values[i].data()),fraction);
    }
    for(int axis=0;axis<4;++axis)accumulator.values[0][axis]=static_cast<float>(result[axis]);
}

template<class Accumulator,class Sample>
void accumulate(Accumulator& target,float weight,Sample&& sample) {
    // The original logs the eighth contribution, then writes beyond the
    // seven-slot array. That invalid-storage case is rejected explicitly.
    if(target.count<0 || target.count>=7)
        throw std::overflow_error("native pose channel exceeds seven contributors");
    target.weights[target.count]=weight;
    target.values[target.count]=sample();
    target.totalWeight=static_cast<float>(Real(weight)+target.totalWeight);
    ++target.count;
}
}

void BlendAnimationPose(GraphControllerRegistry& graph,AnimationState& state,
                        GraphBlendNode& root,AnimationPoseBuffers& pose) {
    detail::PostBlendPrecisionScope precision;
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
                const Real weight=Real(common.position->tracks[track].weight)*leafWeight;
                const float stored=static_cast<float>(weight);
                if(!(weight>=Real(.001)))continue; // compare before the float reload
                accumulate(accumulators.at(index),stored,[&]{return sample(channel->tracks[track],tick);});
            }
        };
        channels(common.position,map.position,pose.positions,sampleVector);
        channels(common.scale,map.scale,pose.scales,sampleVector);
        channels(common.rotation,map.rotation,pose.rotations,sampleQuaternion);
    }
    for(int i=0;i<nodeCount;++i)reduceVector(pose.positions[i],pose.active[i]);
    for(int i=0;i<nodeCount;++i)reduceVector(pose.scales[i],pose.active[i]);
    for(int i=0;i<nodeCount;++i)reduceQuaternion(pose.rotations[i],pose.active[i]);
}
}
