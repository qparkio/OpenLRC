#include "../include/anim_v20/AnimLeaf.h"
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace dagor::animation {
namespace {
std::int32_t signedBits(std::uint32_t bits) {std::int32_t value;std::memcpy(&value,&bits,4);return value;}
std::int32_t add(std::int32_t a,std::int32_t b) {return signedBits(std::uint32_t(a)+std::uint32_t(b));}
std::int32_t subtract(std::int32_t a,std::int32_t b) {return signedBits(std::uint32_t(a)-std::uint32_t(b));}
std::int32_t truncatedInteger(double value) {
    // Original temporarily sets x87 truncation mode for FISTP. Masked invalid
    // conversions produce the integer-indefinite value 0x80000000.
    if(!std::isfinite(value) || value>=2147483648.0 || value<=-2147483649.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(std::trunc(value));
}
std::int32_t remainder(std::int32_t value,std::int32_t divisor) {
    if(!divisor) throw std::domain_error("animation tick span is zero");
    if(value==std::numeric_limits<std::int32_t>::min() && divisor==-1)
        throw std::overflow_error("animation native IDIV overflow");
    return value%divisor; // native signed remainder, including negative times
}
double endThreshold(const TimedLeafRange& range) {
    // Both original constants at 009015B0/B8 are exactly -1.5, not +epsilon.
    return static_cast<double>(range.duration)-1.5/std::abs(static_cast<double>(range.ticksPerSecond));
}
}

void TimedLeaf::evaluateLoop(LeafState& state,float weight,std::vector<float>& weights) {
    if(!hasParameters()) return;
    float time=state.getFloat(timeParameter);
    if(notifyOnLoop && !state.hasFlags(timeParameter,1) && static_cast<double>(time)>endThreshold(range)) {
        state.animationEvent(0x100001,*this);
        // Exactly one duration is removed per evaluation, including large dt.
        time-=range.duration;state.setFloat(timeParameter,time);
    }
    range.currentTick=add(remainder(truncatedInteger(static_cast<double>(time)*range.ticksPerSecond),range.span),range.startTick);
    if(!suppressWeight) {
        if(weightSlot<0 || std::size_t(weightSlot)>=weights.size()) throw std::out_of_range("animation leaf weight slot");
        weights[weightSlot]+=weight;
    }
}

void TimedLeaf::evaluateSingle(LeafState& state,float weight,std::vector<float>& weights) {
    const float originalTime=state.getFloat(timeParameter);
    const double threshold=endThreshold(range);
    if(static_cast<double>(originalTime)>threshold && !state.hasFlags(timeParameter,1)) {
        state.setFlags(timeParameter,1,1);
        state.setFloat(timeParameter,static_cast<float>(threshold));
        const int action=state.animationEvent(0x100000,*this);
        switch(action) {
        case 1:
            state.setFloat(timeParameter,originalTime-range.duration);
            state.setFlags(timeParameter,0,1);break;
        case 2:
            state.setFloat(timeParameter,static_cast<float>(endThreshold(range)));
            state.setFlags(timeParameter,1,1);break;
        case 3:state.setFlags(timeParameter,0,1);break;
        default:break;
        }
    }
    evaluateLoop(state,weight,weights);
}

void TimedLeaf::initializeTimeScale(LeafState& state) {
    // The native branch is strictly >0: parameter index zero takes fallback.
    if(speedParameter>0) {state.bindTimeScale(timeParameter,speedParameter);state.setFloat(speedParameter,1);}
    else state.bindTimeScale(timeParameter,0);
}
void TimedLeaf::setNormalizedTime(LeafState& state,float phase) {
    if(hasParameters()) state.setFloat(timeParameter,static_cast<float>(static_cast<double>(range.span)*phase/range.ticksPerSecond));
}
float TimedLeaf::normalizedTime(LeafState& state) const {
    if(!hasParameters()) return 0;
    const auto tick=remainder(truncatedInteger(static_cast<double>(state.getFloat(timeParameter))*range.ticksPerSecond),range.span);
    return static_cast<float>(static_cast<double>(tick)/range.span);
}
float TimedLeaf::normalizedCurrentTick() const {
    return static_cast<float>(static_cast<double>(subtract(range.currentTick,range.startTick))/range.span);
}
float TimedLeaf::timeToSync(LeafState& state,float offset) const {
    if(range.ticksPerSecond==0) return 0;
    const auto current=add(remainder(truncatedInteger((static_cast<double>(state.getFloat(timeParameter))+offset)*range.ticksPerSecond),range.span),range.startTick);
    const auto sync=add(remainder(truncatedInteger(static_cast<double>(range.syncTime)*range.ticksPerSecond),range.span),range.startTick);
    const auto distance=current<=sync ? subtract(sync,current) : add(sync,subtract(range.span,current));
    return static_cast<float>(static_cast<double>(distance)/range.ticksPerSecond+offset);
}
bool TimedLeaf::hasTag(LeafState& state,int tag) const {
    if(!hasParameters() || tag<0) return false;
    std::size_t first=0;while(first<taggedRanges.size() && taggedRanges[first].tag!=tag) ++first;
    if(first==taggedRanges.size()) return false;
    const auto tick=add(remainder(truncatedInteger(static_cast<double>(state.getFloat(timeParameter))*range.ticksPerSecond),range.span),range.startTick);
    // The original searches only the contiguous run of the first matching tag.
    for(std::size_t i=first;i<taggedRanges.size() && taggedRanges[i].tag==tag;++i)
        if(tick>=taggedRanges[i].first && tick<=taggedRanges[i].last) return true;
    return false;
}
void TimedLeaf::resumeLoop(LeafState& state,bool rewind) {
    state.setFlags(timeParameter,0,1);
    if(rewind && rewindOnResume) state.setFloat(timeParameter,range.syncTime+0.0f);
}
void TimedLeaf::resumeSingle(LeafState& state,bool rewind) {
    state.setFlags(timeParameter,0,1);if(rewind) state.setFloat(timeParameter,range.syncTime+0.0f);
}
void TimedLeaf::resetTime(LeafState& state,float offset) {state.setFloat(timeParameter,range.syncTime+offset);}
void TimedLeaf::resetSingleTime(LeafState& state,float offset) {resetTime(state,offset);state.setFlags(timeParameter,0,1);}

void ParametricLeaf::evaluate(LeafState& state,float weight,std::vector<float>& weights) {
    if(parameter==-1 || weightSlot==-1) return;
    double phase=(static_cast<double>(state.getFloat(parameter))*multiplier+offset-range.parameterStart)/range.parameterSpan;
    if(loop) phase-=std::floor(phase);
    else phase=phase<0 ? 0 : phase<=1 ? phase : 1; // native unordered clamp selects upper bound
    currentTick=truncatedInteger(range.startTick+static_cast<double>(range.span)*phase);
    if(weightSlot<0 || std::size_t(weightSlot)>=weights.size()) throw std::out_of_range("animation parametric weight slot");
    weights[weightSlot]+=weight;
}
bool ParametricLeaf::hasTag(LeafState& state,int tag) const {
    if(parameter==-1 || weightSlot==-1 || tag<0) return false;
    std::size_t first=0;while(first<taggedRanges.size() && taggedRanges[first].tag!=tag) ++first;
    if(first==taggedRanges.size()) return false;
    // Original 005A9004 intentionally differs from evaluate: it ignores
    // multiplier, offset and loop and clamps the untransformed parameter.
    const double raw=static_cast<double>(state.getFloat(parameter))-range.parameterStart;
    const double clamped=raw<0 ? 0 : raw<=range.parameterSpan ? raw : range.parameterSpan;
    const auto tick=truncatedInteger(range.startTick+static_cast<double>(range.span)*(clamped/range.parameterSpan));
    for(std::size_t i=first;i<taggedRanges.size() && taggedRanges[i].tag==tag;++i)
        if(tick>=taggedRanges[i].first && tick<=taggedRanges[i].last) return true;
    return false;
}
void ParametricLeaf::setTransform(float scale,float bias) {multiplier=scale;offset=bias;}
void ParametricLeaf::setLoop(bool enabled) {loop=enabled;}
void StaticLeaf::evaluate(float weight,std::vector<float>& weights) const {
    if(weightSlot==-1) return;
    if(weightSlot<0 || std::size_t(weightSlot)>=weights.size()) throw std::out_of_range("animation static weight slot");
    weights[weightSlot]+=weight;
}

} // namespace dagor::animation
