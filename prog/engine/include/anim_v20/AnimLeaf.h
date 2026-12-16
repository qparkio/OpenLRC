#pragma once
#include "AnimData.h"
#include <cstdint>
#include <vector>

namespace dagor::animation {
class TimedLeaf;
// Typed boundary for the original animation state interface. This is not its
// binary vtable: recovered methods name the used operations explicitly.
struct LeafState {
    virtual ~LeafState()=default;
    virtual void setFlags(int parameter,int value,int mask)=0;
    virtual bool hasFlags(int parameter,int mask)=0;
    virtual float getFloat(int parameter)=0;
    virtual void setFloat(int parameter,float value)=0;
    virtual void bindTimeScale(int timeParameter,int scaleParameter)=0;
    virtual int animationEvent(int event,TimedLeaf& leaf)=0;
};
struct TaggedTickRange { std::int32_t first,last;int tag; };

class TimedLeaf {
public:
    TimedLeafRange range;
    int timeParameter=-1,weightSlot=-1,speedParameter=-1;
    bool suppressWeight=false,notifyOnLoop=false,rewindOnResume=false;
    std::vector<TaggedTickRange> taggedRanges;

    void evaluateLoop(LeafState& state,float weight,std::vector<float>& weights); // 005A8B44
    void evaluateSingle(LeafState& state,float weight,std::vector<float>& weights); // 005A8A20
    void initializeTimeScale(LeafState& state); // 005A85AC
    void setNormalizedTime(LeafState& state,float phase); // 005A85EC
    float normalizedTime(LeafState& state) const; // 005A8620
    float normalizedCurrentTick() const; // 005A8690
    float timeToSync(LeafState& state,float offset) const; // 005A84FC
    bool hasTag(LeafState& state,int tag) const; // 005A86A8
    void resumeLoop(LeafState& state,bool rewind); // 005A84B4
    void resumeSingle(LeafState& state,bool rewind); // 005A8C94
    void resetTime(LeafState& state,float offset); // 005A8C6C
    void resetSingleTime(LeafState& state,float offset); // 005A8C44
private:
    bool hasParameters() const { return timeParameter!=-1 && weightSlot!=-1; }
};

class ParametricLeaf {
public:
    ParametricLeafRange range;
    int parameter=-1,weightSlot=-1;
    std::int32_t currentTick=0;
    float multiplier=1,offset=0;
    bool loop=false;
    std::vector<TaggedTickRange> taggedRanges;
    void evaluate(LeafState& state,float weight,std::vector<float>& weights); // 005A8F34
    bool hasTag(LeafState& state,int tag) const; // 005A9004
    void setTransform(float scale,float bias); // 005A91AC
    void setLoop(bool enabled); // 005A91C0
};

struct StaticLeaf {
    int weightSlot=-1;
    void evaluate(float weight,std::vector<float>& weights) const; // 005A8DE4
};
} // namespace dagor::animation
