#pragma once
#include "AnimQueue.h"

namespace dagor::animation {
struct LinearRangeChild {
    std::shared_ptr<StateNode> node;
    float minimum,maximum;
};

// Original `linear` controller. This selects inclusive child ranges and
// blends their intersections in insertion order. `linearPoly` is the separate
// KeyedBlendController; neither factory name means a generic interpolation.
class LinearRangeController {
public:
    LinearRangeController(GraphParameterLayout&,const char* parameterName); // 005A508C
    void addChild(std::shared_ptr<StateNode>,float minimum,float maximum); // 005A5650
    void evaluate(AnimationState&,float weight,void* context,BlendDispatcher&) const; // 005A5124
    int parameter() const noexcept { return parameter_; }
    const std::vector<LinearRangeChild>& children() const noexcept { return children_; }
private:
    int parameter_;
    std::vector<LinearRangeChild> children_;
};
} // namespace dagor::animation
