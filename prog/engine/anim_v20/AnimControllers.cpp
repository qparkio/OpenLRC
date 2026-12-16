#include "../include/anim_v20/AnimControllers.h"
#include "../recovery/foundation_sort.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace dagor::animation {
namespace {
HubWeight readWeight(const std::uint8_t* entries,std::size_t index) {
    HubWeight result;
    std::memcpy(&result,entries+index*sizeof(HubWeight),sizeof(result));
    return result;
}
}
HubController::HubController(GraphParameterLayout& graph,const char* name)
    : parameter_(name ? graph.add(name,7) : -1) {}
void HubController::addChild(std::shared_ptr<StateNode> node,std::uint8_t enabled,float weight) {
    if (std::find(children_.begin(),children_.end(),node)!=children_.end()) return;
    children_.push_back(RetainStateNode(std::move(node)));
    defaults_.push_back({weight,enabled,{}});
}
std::vector<std::uint8_t> HubController::allocateWeights(std::size_t count) {
    if (count>(std::numeric_limits<std::uint32_t>::max()-4)/8)
        throw std::length_error("hub weight storage exceeds native size word");
    const auto size=static_cast<std::uint32_t>(count*8+4);
    std::vector<std::uint8_t> bytes(size,0);
    std::memcpy(bytes.data(),&size,4);
    return bytes;
}
void HubController::initialize(AnimationState& state) const {
    if (parameter_==-1) return;
    if (children_.empty()) { state.setHeapBlock(parameter_,std::nullopt);return; }
    auto bytes=allocateWeights(children_.size());
    std::memcpy(bytes.data()+4,defaults_.data(),defaults_.size()*sizeof(HubWeight));
    state.setHeapBlock(parameter_,std::move(bytes));
}
const std::uint8_t* HubController::weights(AnimationState& state) const {
    if (parameter_==-1) return reinterpret_cast<const std::uint8_t*>(defaults_.data());
    const auto& block=state.heapBlock(parameter_);
    if (!block && children_.empty()) return nullptr;
    if (!block || block->size()<4+children_.size()*sizeof(HubWeight))
        throw std::logic_error("hub storage must be initialized after adding children");
    return block->data()+4;
}
void HubController::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    if (children_.empty()) return;
    const auto* entries=weights(state);
    for (std::size_t i=0;i<children_.size();++i) {
        const auto entry=readWeight(entries,i);
        if (entry.enabled) dispatcher.evaluate(*children_[i],state,entry.value*weight,context);
    }
}
bool HubController::contains(AnimationState& state,const void* target,BlendNodeQueries& queries) const {
    if (target==this) return true;
    for (std::size_t i=0;i<children_.size();++i)
        if (children_[i].get()==target || queries.contains(*children_[i],state,target)) return true;
    return false;
}
void HubController::resetTime(AnimationState& state,float offset) const {
    const auto* entries=weights(state);
    for (std::size_t i=0;i<children_.size();++i)
        if (readWeight(entries,i).enabled) children_[i]->resetTime(state,offset);
}
void HubController::resume(AnimationState& state,bool rewind) const {
    const auto* entries=weights(state);
    for (std::size_t i=0;i<children_.size();++i)
        if (readWeight(entries,i).enabled) children_[i]->resume(state,rewind);
}
bool HubController::hasTag(AnimationState& state,int tag,BlendNodeQueries& queries) const {
    const auto* entries=weights(state);
    for (std::size_t i=0;i<children_.size();++i)
        if (readWeight(entries,i).enabled && queries.hasTag(*children_[i],state,tag)) return true;
    return false;
}
BitSwitchController::BitSwitchController(GraphParameterLayout& graph,const char* name,
                                       std::uint32_t mask,std::uint32_t expected)
    : parameter_(graph.add(name,2)),mask_(mask),expected_(expected) {}
void BitSwitchController::setChildren(std::shared_ptr<StateNode> matching,float matchDuration,
                                     std::shared_ptr<StateNode> other,float otherDuration) {
    children_[0]=RetainStateNode(std::move(matching));children_[1]=RetainStateNode(std::move(other));
    durations_={matchDuration,otherDuration};configured_=true;
}
void BitSwitchController::setFifo(std::shared_ptr<Fifo3Controller> fifo) { fifo_=std::move(fifo); }
void BitSwitchController::enqueueSelected(AnimationState& state) const {
    if (!configured_ || !fifo_) throw std::logic_error("bit switch requires children and a FIFO");
    const auto selected=(state.getBits(parameter_)&mask_)==expected_ ? 0u : 1u;
    const float duration=durations_[selected];
    fifo_->enqueue(state,children_[selected].get(),duration,duration*2.f);
}
void BitSwitchController::evaluate(AnimationState& state,float /*weight*/,void* /*context*/) const {
    enqueueSelected(state);
}
void BitSwitchController::initialize(AnimationState& state) const { enqueueSelected(state); }

KeyedBlendController::KeyedBlendController(GraphParameterLayout& graph,const char* name)
    : parameter_(graph.add(name,1)) {}
void KeyedBlendController::addChild(std::shared_ptr<StateNode> node,float key) {
    children_.push_back({RetainStateNode(std::move(node)),key});
}
int KeyedBlendController::compareKeys(float left,float right) {
    // x87 unordered sets CF as well as ZF: the first native 'jb' returns +1.
    if (!(right>=left)) return 1;
    return right>left ? -1 : 0;
}
void KeyedBlendController::initialize(AnimationState&) {
    // Sort trivial index records with the recovered 00795360, then move the
    // shared owners into that exact order. Byte-swapping shared_ptr is invalid.
    struct SortEntry { std::size_t index;float key; };
    std::vector<SortEntry> order;
    order.reserve(children_.size());
    for (std::size_t i=0;i<children_.size();++i) order.push_back({i,children_[i].key});
    lrc::foundation::SortRecords(order.data(),static_cast<std::int32_t>(order.size()),sizeof(SortEntry),
        [](void*,const void* left,const void* right) {
            return compareKeys(static_cast<const SortEntry*>(left)->key,static_cast<const SortEntry*>(right)->key);
        });
    std::vector<KeyedChild> sorted;
    sorted.reserve(children_.size());
    for (const auto& item:order) sorted.push_back(std::move(children_[item.index]));
    children_=std::move(sorted);
}
void KeyedBlendController::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    if (parameter_==-1 || children_.empty()) return;
    const float value=state.getFloat(parameter_);
    if (!(value>children_.front().key)) {
        dispatcher.evaluate(*children_.front().node,state,weight,context);return;
    }
    if (value>=children_.back().key) {
        dispatcher.evaluate(*children_.back().node,state,weight,context);return;
    }
    for (std::size_t lower=0;lower+1<children_.size();++lower) {
        const std::size_t upper=lower+1;
        if (children_[lower].key>value || !(children_[upper].key>=value)) continue;
        const double width=static_cast<double>(children_[upper].key)-children_[lower].key;
        if (!(width>1e-7)) {
            dispatcher.evaluate(*children_[lower].node,state,weight,context);return;
        }
        const double phase=(static_cast<double>(value)-children_[lower].key)/width;
        const float storedPhase=static_cast<float>(phase);
        dispatcher.evaluate(*children_[lower].node,state,static_cast<float>((1.0-phase)*weight),context);
        // The original fetches the live array again after the first callback.
        dispatcher.evaluate(*children_[upper].node,state,storedPhase*weight,context);
        return;
    }
}
bool KeyedBlendController::contains(AnimationState&,const void* target) const {
    if (target==this) return true;
    for (const auto& child:children_) if (child.node.get()==target) return true;
    return false;
}
void KeyedBlendController::resume(AnimationState& state,bool rewind) const {
    for (std::size_t i=0;i<children_.size();++i) children_[i].node->resume(state,rewind);
}
float KeyedBlendController::duration(AnimationState& state,BlendNodeQueries& queries) const {
    return children_.empty() ? 1.f : queries.duration(*children_.front().node,state);
}
} // namespace dagor::animation
