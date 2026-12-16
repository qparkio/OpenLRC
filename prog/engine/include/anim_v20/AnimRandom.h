#pragma once
#include "AnimControllers.h"

namespace dagor::animation {
struct RandomChild {
    std::shared_ptr<StateNode> node;
    float weight;
    std::int32_t maximumRepeats;
};
class RandomSelectorController {
public:
    RandomSelectorController(GraphParameterLayout&, const char* parameterName); // 005A613C
    void addChild(std::shared_ptr<StateNode>, float weight, std::int32_t maximumRepeats); // 005A66B4
    void transformWeights(bool cumulativeToWeights); // 005A6884
    void initialize(AnimationState&) const; // 005A6320
    void evaluate(AnimationState&, float weight, void* context, BlendDispatcher&) const; // 005A62CC
    bool contains(AnimationState&, const void* target) const; // 005A6334
    float duration(AnimationState&, BlendNodeQueries&) const; // 005A63A0
    void resetTime(AnimationState&, float offset) const; // 005A63F8
    float timeToSync(AnimationState&, float offset) const; // 005A6448
    // globalSeed is the semantic adapter for the shared native word 0092D8F4.
    void resume(AnimationState&, bool rewind, std::uint32_t& globalSeed) const; // 005A64A0
    bool hasTag(AnimationState&, int tag, BlendNodeQueries&) const; // 005A665C
    int parameter() const noexcept { return parameter_; }
    int repeatParameter() const noexcept { return repeatParameter_; }
    const std::vector<RandomChild>& children() const noexcept { return children_; }
private:
    StateNode* selected(AnimationState&) const;
    int parameter_,repeatParameter_;
    std::vector<RandomChild> children_;
};
} // namespace dagor::animation
