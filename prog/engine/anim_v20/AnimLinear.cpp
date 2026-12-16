#include "../include/anim_v20/AnimLinear.h"

namespace dagor::animation {
LinearRangeController::LinearRangeController(GraphParameterLayout& graph,const char* name)
    : parameter_(graph.add(name,1)) {}

void LinearRangeController::addChild(std::shared_ptr<StateNode> node,float minimum,float maximum) {
    children_.push_back({RetainStateNode(std::move(node)),minimum,maximum});
}

void LinearRangeController::evaluate(AnimationState& state,float weight,void* context,
                                     BlendDispatcher& dispatcher) const {
    if (parameter_==-1) return;
    const float value=state.getFloat(parameter_);
    // Native scratch entries are borrowed pointers and float weights. No
    // AddRef occurs during selection. All selection precedes the callbacks.
    struct Selection { StateNode* node;float weight; };
    std::vector<Selection> selected;
    selected.reserve(children_.size());
    float coveredMinimum=0,coveredMaximum=0,leftWeight=0,rightWeight=0;
    for (const auto& child:children_) {
        // Both native x87 `jbe` accept unordered input at this first gate.
        if (child.minimum>value || value>child.maximum) continue;
        if (selected.empty()) {
            selected.push_back({child.node.get(),weight});
            coveredMinimum=child.minimum;coveredMaximum=child.maximum;
            continue;
        }
        float overlapMinimum=child.minimum,overlapMaximum=child.maximum;
        if (!(child.minimum>=coveredMinimum)) {
            overlapMinimum=coveredMinimum;coveredMinimum=child.minimum;
            leftWeight=0;rightWeight=1;
        }
        if (child.maximum>coveredMaximum) {
            overlapMaximum=coveredMaximum;coveredMaximum=child.maximum;
            leftWeight=1;rightWeight=0;
        }
        const double width=static_cast<double>(overlapMaximum)-overlapMinimum;
        const double factor=!(width>=1e-5) ? .5 :
            (static_cast<double>(value)-overlapMinimum)/width*
                (static_cast<double>(rightWeight)-leftWeight)+leftWeight;
        // These are strict native cutoffs, not clamping. A new child at
        // either edge is skipped and existing weights remain unchanged.
        if (!(factor>=.001) || !(factor<.999)) continue;
        for (auto& entry:selected)
            entry.weight=static_cast<float>(factor*entry.weight);
        selected.push_back({child.node.get(),static_cast<float>((1.0-factor)*weight)});
    }
    for (const auto& entry:selected)
        dispatcher.evaluate(*entry.node,state,entry.weight,context);
}
} // namespace dagor::animation
