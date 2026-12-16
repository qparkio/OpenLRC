#include "../include/anim_v20/AnimRandom.h"
#include <cmath>
#include <cstring>
#include <string>

namespace dagor::animation {
namespace {
std::int32_t signedWord(std::uint32_t value) {
    std::int32_t result;std::memcpy(&result,&value,4);return result;
}
}
RandomSelectorController::RandomSelectorController(GraphParameterLayout& graph,const char* name)
    : parameter_(graph.add(name,2)),repeatParameter_(graph.add((std::string("repcnt_")+name).c_str(),2)) {}
void RandomSelectorController::addChild(std::shared_ptr<StateNode> node,float weight,std::int32_t maximumRepeats) {
    children_.push_back({RetainStateNode(std::move(node)),weight,maximumRepeats});
}
void RandomSelectorController::transformWeights(bool cumulativeToWeights) {
    if (cumulativeToWeights) {
        float previous=0;
        for (auto& child:children_) {
            const float current=child.weight;
            child.weight=static_cast<float>(static_cast<double>(current)-previous);
            previous=current;
        }
        return;
    }
    if (children_.empty()) return;
    double sum=0;
    for (const auto& child:children_) sum+=child.weight;
    if (!(sum>0)) return;
    for (auto& child:children_) child.weight=static_cast<float>(child.weight/sum);
    double cumulative=0;
    for (auto& child:children_) {
        cumulative+=child.weight;
        child.weight=static_cast<float>(cumulative);
    }
    children_.back().weight=1.f;
}
void RandomSelectorController::initialize(AnimationState& state) const {
    state.setBits(parameter_,0xffffffffu);
}
StateNode* RandomSelectorController::selected(AnimationState& state) const {
    const auto index=signedWord(state.getBits(parameter_));
    if (index>=0 && static_cast<std::size_t>(index)<children_.size()) return children_[index].node.get();
    state.setBits(parameter_,0xffffffffu);return nullptr;
}
void RandomSelectorController::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    if (auto* node=selected(state)) dispatcher.evaluate(*node,state,weight,context);
}
bool RandomSelectorController::contains(AnimationState& state,const void* target) const {
    if (target==this) return true;
    const auto* node=selected(state);
    return node && node==target;
}
float RandomSelectorController::duration(AnimationState& state,BlendNodeQueries& queries) const {
    auto* node=selected(state);return node ? queries.duration(*node,state) : 1.f;
}
void RandomSelectorController::resetTime(AnimationState& state,float offset) const {
    if (auto* node=selected(state)) node->resetTime(state,offset);
}
float RandomSelectorController::timeToSync(AnimationState& state,float offset) const {
    auto* node=selected(state);return node ? node->timeToSync(state,offset) : offset;
}
void RandomSelectorController::resume(AnimationState& state,bool rewind,std::uint32_t& globalSeed) const {
    if (rewind) {
        if (children_.empty()) state.setBits(parameter_,0xffffffffu);
        else if (children_.size()==1) state.setBits(parameter_,0);
        else {
            const auto current=signedWord(state.getBits(parameter_));
            const auto repeats=state.getBits(repeatParameter_);
            std::uint32_t seed=globalSeed;
            for (;;) {
                seed=seed*0x41c64e6du+0x3039u;
                const double random=static_cast<double>((seed>>16)&0x7fffu)*(1.0/32768.0);
                std::size_t chosen=children_.size()-1;
                for (std::size_t i=0;i<children_.size();++i) {
                    // Native 'jb' accepts an unordered threshold as well.
                    if (random<children_[i].weight || std::isnan(children_[i].weight)) { chosen=i;break; }
                }
                if (signedWord(repeats)>=children_[chosen].maximumRepeats && current==static_cast<std::int32_t>(chosen))
                    continue;
                globalSeed=seed;
                state.setBits(parameter_,static_cast<std::uint32_t>(chosen));
                state.setBits(repeatParameter_,current==static_cast<std::int32_t>(chosen) ? repeats+1u : 0u);
                break;
            }
        }
    }
    if (auto* node=selected(state)) node->resume(state,rewind);
}
bool RandomSelectorController::hasTag(AnimationState& state,int tag,BlendNodeQueries& queries) const {
    auto* node=selected(state);return node && queries.hasTag(*node,state,tag);
}
} // namespace dagor::animation
