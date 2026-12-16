#pragma once
#include "AnimControllers.h"

namespace dagor::animation {
class TimedTransitionController {
public:
    TimedTransitionController(GraphParameterLayout&,const char* timerName); // 005A7784
    void evaluate(AnimationState&,float weight,void* context,BlendDispatcher&) const; // 005A7828
    bool contains(const void* target) const; // 005A7934
    float duration() const noexcept; // 005A7958
    void setNormalizedTime(AnimationState&,float phase) const; // 005A7960
    float normalizedTime(AnimationState&) const; // 005A7988
    void resetTime(AnimationState&,float ignoredOffset) const; // 005A79CC
    float timeToSync(AnimationState&,float ignoredOffset) const; // 005A79E0
    void resume(AnimationState&,bool rewind) const; // 005A79EC
    bool hasTag(AnimationState&,int tag,BlendNodeQueries&) const; // 005A7A2C
    void setChild(int index,std::shared_ptr<StateNode>); // 005A7A78
    void setDuration(float seconds) noexcept; // 005A7B2C
    void setBlendDuration(float seconds) noexcept; // 005A7B38
    int parameter() const noexcept { return parameter_; }
    const std::array<std::shared_ptr<StateNode>,2>& children() const noexcept {return children_;}
    float blendDuration() const noexcept {return blendDuration_;}
private:
    int parameter_;
    std::array<std::shared_ptr<StateNode>,2> children_;
    float duration_=1,blendDuration_=1;
};
} // namespace dagor::animation
