#pragma once
#include "AnimState.h"

namespace dagor::animation {
// The native node's evaluate slot (+1C) receives state, weight, and a blend
// context. The wider blend context/skin evaluator has a separate recovery.
struct BlendDispatcher {
    virtual ~BlendDispatcher() = default;
    virtual void evaluate(StateNode&, AnimationState&, float weight, void* context) = 0;
};
class SequenceController {
public:
    SequenceController(GraphParameterLayout&, const char* parameterName); // 005A5834
    void evaluate(AnimationState&, float weight, void* context, BlendDispatcher&) const; // 005A58C0
    void enqueue(AnimationState&, std::shared_ptr<StateNode> node, float overlap,
                 float remaining, bool synchronize) const; // 005A5C04
    int count(AnimationState&) const; // 005A5F78
    int parameter() const noexcept { return parameter_; }
private:
    int parameter_, globalTime_;
};
class Fifo3Controller {
public:
    Fifo3Controller(GraphParameterLayout&, const char* parameterName); // 005A5F8C
    void enqueue(AnimationState&, StateNode* node, float duration, float unusedTime = 0) const; // 005A7C8C
    void evaluate(AnimationState&, float weight, void* context, BlendDispatcher&) const; // 005A6018
    void initialize(AnimationState&) const; // 005A60C8
    void clear(AnimationState&, bool preserveCurrent) const; // 005A60EC
    int parameter() const noexcept { return parameter_; }
private:
    int parameter_, globalTime_;
};
} // namespace dagor::animation
