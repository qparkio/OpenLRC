#include "../include/anim_v20/AnimQueue.h"
#include <stdexcept>
#include <vector>

namespace dagor::animation {
namespace {
AnimationSequence& contents(AnimationState& state,int parameter) {
    auto* sequence=state.sequence(parameter);
    if (!sequence) throw std::logic_error("animation sequence storage is null");
    return *sequence;
}
}
SequenceController::SequenceController(GraphParameterLayout& graph,const char* name)
    : parameter_(graph.add(name,8)), globalTime_(graph.globalTimeParameter) {}
int SequenceController::count(AnimationState& state) const {
    return static_cast<int>(contents(state,parameter_).items.size());
}
void SequenceController::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    auto& sequence=contents(state,parameter_);
    const float globalTime=state.getFloat(globalTime_);
    // The native method materializes its complete dispatch list before invoking
    // any child. A callback may change sequence state without changing this list.
    struct Contribution { StateNode* node;float weight; };
    std::vector<Contribution> contributions;
    if (sequence.mode<=2) {
        if (!sequence.items.empty() && sequence.items.front().node)
            contributions.push_back({sequence.items.front().node.get(),weight});
    } else if (sequence.mode==3) {
        if (sequence.items.size()<2) throw std::logic_error("invalid sequence blend state");
        const double phase=(static_cast<double>(globalTime)-sequence.blendStartTime)/sequence.items[1].overlap;
        const float storedPhase=static_cast<float>(phase);
        contributions.push_back({sequence.items[0].node.get(),static_cast<float>((1.0-phase)*weight)});
        contributions.push_back({sequence.items[1].node.get(),storedPhase*weight});
    }
    for (const auto& contribution:contributions)
        dispatcher.evaluate(*contribution.node,state,contribution.weight,context);
}
void SequenceController::enqueue(AnimationState& state,std::shared_ptr<StateNode> node,float overlap,
                                 float remaining,bool synchronize) const {
    if (!node) throw std::invalid_argument("native sequence requires a node");
    auto& sequence=contents(state,parameter_);
    const float globalTime=state.getFloat(globalTime_);
    auto& items=sequence.items;
    if (!items.empty() && items.back().node==node) return;
    if (items.size()==2 && sequence.mode==3 && items.front().node==node) {
        const float phase=static_cast<float>((static_cast<double>(globalTime)-sequence.blendStartTime)/items[1].overlap);
        items[0]=items[1];
        items[1]={std::move(node),remaining,overlap,0};
        sequence.blendStartTime=static_cast<float>(globalTime-static_cast<double>(overlap)*(1.0-phase));
        items[0].remaining=phase*overlap;
        return;
    }
    items.push_back({node,remaining,overlap,synchronize ? 1u : 0u});
    if (items.size()==1) {
        sequence.mode=1;
        if (synchronize) items.front().node->resetTime(state,0);
    } else if (items.size()==2) {
        sequence.mode=2;
        if (synchronize) items.front().remaining=items.front().node->timeToSync(state,items.front().remaining);
    }
    node->resume(state,false);
}
Fifo3Controller::Fifo3Controller(GraphParameterLayout& graph,const char* name)
    : parameter_(graph.addInline(name,28,6)), globalTime_(graph.globalTimeParameter) {}
void Fifo3Controller::enqueue(AnimationState& state,StateNode* node,float duration,float /*unusedTime*/) const {
    auto& fifo=state.fifo(parameter_);
    const float globalTime=state.getFloat(globalTime_);
    // Unordered and negative duration comparisons leave the native zero bound.
    const float blendDuration=duration>=0 ? duration : 0;
    if (fifo.mode==0) { fifo.current=node;fifo.mode=1;return; }
    if (fifo.mode==1) {
        if (fifo.current==node) return;
        if (blendDuration>0) {
            fifo.next=node;fifo.duration=blendDuration;
            fifo.blendStartTime=globalTime;fifo.mode=2;
        } else { fifo.current=node;fifo.mode=1; }
        node->resume(state,true);
    } else if (fifo.mode==2) {
        if (fifo.next==node) return;
        if (fifo.current!=node) { fifo.queued=node;fifo.queuedDuration=blendDuration;return; }
        if (blendDuration>0) {
            const double phase=(static_cast<double>(globalTime)-fifo.blendStartTime)/fifo.duration;
            fifo.current=fifo.next;fifo.next=node;fifo.duration=blendDuration;
            fifo.blendStartTime=static_cast<float>(globalTime-static_cast<double>(blendDuration)*(1.0-phase));
        } else { fifo.current=node;fifo.next=nullptr;fifo.mode=1; }
        fifo.queued=nullptr;
    }
}
void Fifo3Controller::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    auto& fifo=state.fifo(parameter_);
    const float globalTime=state.getFloat(globalTime_);
    if (fifo.mode==0) return;
    if (fifo.mode==1) { dispatcher.evaluate(*fifo.current,state,weight,context);return; }
    const double phase=(static_cast<double>(globalTime)-fifo.blendStartTime)/fifo.duration;
    const float storedPhase=static_cast<float>(phase);
    dispatcher.evaluate(*fifo.current,state,static_cast<float>((1.0-phase)*weight),context);
    // In contrast to the sequence, the native FIFO rereads its live state here.
    if (fifo.mode>1 && fifo.next) dispatcher.evaluate(*fifo.next,state,storedPhase*weight,context);
}
void Fifo3Controller::initialize(AnimationState& state) const {
    auto& fifo=state.fifo(parameter_);
    fifo.current=fifo.next=fifo.queued=nullptr;
    fifo.mode=0;fifo.blendStartTime=0;
    // Duration fields deliberately retain their previous values.
}
void Fifo3Controller::clear(AnimationState& state,bool preserveCurrent) const {
    auto& fifo=state.fifo(parameter_);
    if (preserveCurrent && fifo.current) {
        fifo.queued=nullptr;
        if (fifo.mode!=2) { fifo.next=nullptr;fifo.mode=1; }
    } else initialize(state);
}
} // namespace dagor::animation
