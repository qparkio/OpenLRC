#include "../include/anim_v20/AnimDirectSync.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace dagor::animation {
namespace {
template<class T> T read(const std::vector<std::uint8_t>& bytes,std::size_t offset) {
    T value;std::memcpy(&value,bytes.data()+offset,sizeof(value));return value;
}
template<class T> void write(std::vector<std::uint8_t>& bytes,std::size_t offset,T value) {
    std::memcpy(bytes.data()+offset,&value,sizeof(value));
}
}
void DirectSyncSource::setNamedNode(const char* name,StateNode* node) {
    const int id=names.Add(name);
    if (namedNodes.size()<=static_cast<std::size_t>(id)) namedNodes.resize(static_cast<std::size_t>(id)+1);
    namedNodes[id]=node;
}
StateNode* DirectSyncSource::findNamedNode(const char* name) const {
    const int id=names.Find(name);return id>=0 ? namedNodes.at(static_cast<std::size_t>(id)) : nullptr;
}
std::uint32_t DirectSyncSources::handle(DirectSyncSource* source) {
    if (!source) return 0;
    const auto found=std::find(sources_.begin(),sources_.end(),source);
    if (found!=sources_.end()) return static_cast<std::uint32_t>(found-sources_.begin())+1;
    if (sources_.size()>=std::numeric_limits<std::uint32_t>::max()) throw std::length_error("source handle registry exhausted");
    sources_.push_back(source);return static_cast<std::uint32_t>(sources_.size());
}
DirectSyncSource* DirectSyncSources::resolve(std::uint32_t handle) const {
    return handle ? sources_.at(static_cast<std::size_t>(handle)-1) : nullptr;
}
DirectSyncController::DirectSyncController(GraphParameterLayout& graph,const char* name,DirectSyncSources& sources)
    : parameter_(graph.add(name,7)),sources_(sources) {}
void DirectSyncController::addChild(std::shared_ptr<StateNode> node,const char* name,
                                    float bias,float scale,float minimum,float maximum) {
    children_.push_back({RetainStateNode(std::move(node)),name ? name : "",bias,scale,minimum,maximum});
}
std::vector<std::uint8_t> DirectSyncController::allocateBinding(std::size_t count) {
    if (count>(std::numeric_limits<std::uint32_t>::max()-8)/8) throw std::length_error("direct sync binding exceeds native size word");
    const auto size=static_cast<std::uint32_t>(count*8+8);
    std::vector<std::uint8_t> bytes(size,0);write(bytes,0,size);return bytes;
}
std::vector<std::uint8_t>* DirectSyncController::binding(AnimationState& state) const {
    auto& bytes=state.mutableHeapBlock(parameter_);
    if (!bytes) return nullptr;
    if (bytes->size()<8+children_.size()*8) throw std::logic_error("direct sync binding predates its children");
    return &*bytes;
}
void DirectSyncController::bind(DirectSyncProvider* provider,AnimationState& state) const {
    auto* bytes=binding(state);
    if (!bytes) { state.setHeapBlock(parameter_,allocateBinding(children_.size()));bytes=binding(state); }
    if (!provider || !provider->source()) { write(*bytes,4,std::uint32_t{0});return; }
    // The original deliberately calls +4C twice, first to test then to obtain.
    auto* source=provider->source();write(*bytes,4,sources_.handle(source));
    if (!source) throw std::logic_error("source provider changed to null during bind");
    for (std::size_t i=0;i<children_.size();++i) {
        write(*bytes,8+i*8,std::int32_t{-1});
        auto* node=source->findNamedNode(children_[i].sourceName.c_str());
        for (std::size_t index=source->slots.size();index>0;--index)
            if (source->slots[index-1].node==node) { write(*bytes,8+i*8,static_cast<std::int32_t>(index-1));break; }
    }
}
void DirectSyncController::clearMapping(DirectSyncProvider*,AnimationState& state) const {
    if (children_.empty()) return;
    auto* bytes=binding(state);
    if (!bytes || !read<std::uint32_t>(*bytes,4)) return;
    for (std::size_t i=0;i<children_.size();++i) {
        write(*bytes,8+i*8,std::int32_t{-1});write(*bytes,12+i*8,0.f);
    }
}
void DirectSyncController::synchronize(AnimationState& state,DirectSyncNodeAccess& access) const {
    if (children_.empty()) return;
    auto* bytes=binding(state);if (!bytes) return;
    auto* source=sources_.resolve(read<std::uint32_t>(*bytes,4));if (!source) return;
    for (std::size_t i=0;i<children_.size();++i) {
        const auto index=read<std::int32_t>(*bytes,8+i*8);
        if (index==-1) continue;
        const auto& slot=source->slots.at(static_cast<std::size_t>(index));
        write(*bytes,12+i*8,slot.weight);
        const float sourcePhase=access.currentPhase(*slot.node);
        const auto& child=children_[i];
        double phase=static_cast<double>(sourcePhase)*child.scale+child.bias;
        if (!(phase>=child.minimum)) phase=child.minimum;
        else if (phase>child.maximum) phase=child.maximum;
        access.setNormalizedTime(*child.node,state,static_cast<float>(phase));
    }
}
void DirectSyncController::evaluate(AnimationState& state,float weight,void* context,BlendDispatcher& dispatcher) const {
    if (children_.empty()) return;
    auto* bytes=binding(state);
    if (!bytes || !read<std::uint32_t>(*bytes,4)) return;
    for (std::size_t i=0;i<children_.size();++i) {
        const float contribution=read<float>(*bytes,12+i*8);
        if (contribution>0) dispatcher.evaluate(*children_[i].node,state,contribution*weight,context);
    }
}
} // namespace dagor::animation
