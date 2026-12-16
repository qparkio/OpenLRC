#include "../include/anim_v20/AnimTransition.h"
#include <stdexcept>

namespace dagor::animation {
TimedTransitionController::TimedTransitionController(GraphParameterLayout& graph,const char* name)
    : parameter_(graph.add(name,3)) {}
void TimedTransitionController::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    const float time=state.getFloat(parameter_);
    if (time>duration_) {
        if (static_cast<double>(time)<static_cast<double>(duration_)+8.0)
            state.dispatchEvent(0x100000,const_cast<TimedTransitionController*>(this),0,0);
        // The event can change duration. Original code reads that live value,
        // then parks the timer twelve seconds beyond it, suppressing repeats.
        state.setFloat(parameter_,static_cast<float>(static_cast<double>(duration_)+12.0));
    }
    if (time>duration_ || !(time>=0)) return;
    // Native FCOMP/JAE enters this branch for unordered comparisons as well.
    if (!(time>=blendDuration_)) {
        const float phase=static_cast<float>(static_cast<double>(time)/blendDuration_);
        if (children_[0]) dispatcher.evaluate(*children_[0],state,static_cast<float>((1.0-phase)*weight),context);
        // Read the live second owner after the first callback.
        if (children_[1]) dispatcher.evaluate(*children_[1],state,phase*weight,context);
    } else if (children_[1]) dispatcher.evaluate(*children_[1],state,weight,context);
}
bool TimedTransitionController::contains(const void* target) const {
    return target && (target==this || target==children_[0].get() || target==children_[1].get());
}
float TimedTransitionController::duration() const noexcept {return duration_;}
void TimedTransitionController::setNormalizedTime(AnimationState& state,float phase) const {
    state.setFloat(parameter_,phase*duration_);
}
float TimedTransitionController::normalizedTime(AnimationState& state) const {
    const float time=state.getFloat(parameter_);
    if (!(duration_>=time)) return 1;
    if (time<0) return 0;
    return time/duration_;
}
void TimedTransitionController::resetTime(AnimationState& state,float) const {state.setFloat(parameter_,0);}
float TimedTransitionController::timeToSync(AnimationState&,float) const {return 0;}
void TimedTransitionController::resume(AnimationState& state,bool rewind) const {
    if (rewind) resetTime(state,0);
    if (children_[0]) children_[0]->resume(state,rewind);
    // Original 005A7A16 tests child[1] but 005A7A1C reloads child[0]. Preserve
    // the resulting duplicate callback instead of silently repairing the game.
    if (children_[1]) {
        if (!children_[0]) throw std::logic_error("native transition resume dereferences missing first child");
        children_[0]->resume(state,rewind);
    }
}
bool TimedTransitionController::hasTag(AnimationState& state,int tag,BlendNodeQueries& queries) const {
    if (children_[0] && queries.hasTag(*children_[0],state,tag)) return true;
    return children_[1] && queries.hasTag(*children_[1],state,tag);
}
void TimedTransitionController::setChild(int index,std::shared_ptr<StateNode> node) {
    if (index>=0 && index<2) children_[index]=RetainStateNode(std::move(node));
}
void TimedTransitionController::setDuration(float seconds) noexcept {duration_=seconds;}
void TimedTransitionController::setBlendDuration(float seconds) noexcept {blendDuration_=seconds;}
} // namespace dagor::animation
