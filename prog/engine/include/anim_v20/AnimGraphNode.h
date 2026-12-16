#pragma once
#include "AnimControllers.h"

namespace dagor::animation {
enum class GraphControllerKind {
    Null,Sequence,Fifo3,Linear,Keyed,Random,Hub,DirectSync,Transition,BitSwitch,
    Continuous,Single,Still,Parametric,AlignNode,RotateNode
};
// Typed counterpart of the shared native IAnimBlendNode virtual contract.
// Controllers and A2D leaves participate in the same graph registry. These
// host pointers/vtables are deliberately not an x86 overlay.
class GraphBlendNode:public StateNode {
public:
    virtual GraphControllerKind kind() const noexcept=0;
    virtual void evaluate(AnimationState&,float,void*,BlendDispatcher&)=0;
    virtual void initialize(AnimationState&)=0;
    virtual bool contains(AnimationState&,const void*,BlendNodeQueries&)=0;
    virtual float duration(AnimationState&,BlendNodeQueries&)=0;
    virtual void setNormalizedTime(AnimationState&,float)=0;
    virtual float normalizedTime(AnimationState&)=0;
    virtual bool hasTag(AnimationState&,int,BlendNodeQueries&)=0;
    virtual const void* controllerIdentity() const noexcept=0;
};
} // namespace dagor::animation
