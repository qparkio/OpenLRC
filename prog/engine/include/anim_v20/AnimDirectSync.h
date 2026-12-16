#pragma once
#include "AnimControllers.h"
#include <string>

namespace dagor::animation {
// Semantic view of the source graph fields actually read by DirectSync:
// registered leaf identity list (+10/+14), weights (+2C), named nodes (+D4/+F8).
// The surrounding graph loader/evaluator is recovered separately.
struct DirectSyncSource {
    struct Slot { StateNode* node;float weight; };
    lrc::foundation::NameMap names;
    std::vector<StateNode*> namedNodes;
    std::vector<Slot> slots;
    void setNamedNode(const char* name,StateNode* node);
    StateNode* findNamedNode(const char* name) const;
};
struct DirectSyncProvider {
    virtual ~DirectSyncProvider() = default;
    virtual DirectSyncSource* source() = 0; // original graph interface +4C
};
struct DirectSyncNodeAccess {
    virtual ~DirectSyncNodeAccess() = default;
    virtual float currentPhase(StateNode&) = 0; // original leaf +48
    virtual void setNormalizedTime(StateNode&,AnimationState&,float) = 0; // +2C
};
// A source pointer in a native type-7 snapshot is borrowed. Stable semantic
// handles retain that behavior on both x86 and x64 without truncating pointers.
// Sources must outlive states/snapshots referring to them, as in the original.
class DirectSyncSources {
public:
    std::uint32_t handle(DirectSyncSource*);
    DirectSyncSource* resolve(std::uint32_t) const;
private:
    std::vector<DirectSyncSource*> sources_;
};
struct DirectSyncChild {
    std::shared_ptr<StateNode> node;
    std::string sourceName;
    float bias,scale,minimum,maximum;
};
class DirectSyncController {
public:
    DirectSyncController(GraphParameterLayout&,const char* parameterName,DirectSyncSources&); // 005A6F6C
    void addChild(std::shared_ptr<StateNode>,const char* sourceName,float bias,
                  float scale,float minimum,float maximum); // 005A70E0
    void evaluate(AnimationState&,float weight,void* context,BlendDispatcher&) const; // 005A7044
    void bind(DirectSyncProvider*,AnimationState&) const; // 005A7510, secondary interface this+0C
    void clearMapping(DirectSyncProvider* unused,AnimationState&) const; // 005A766C
    void synchronize(AnimationState&,DirectSyncNodeAccess&) const; // 005A76B4
    static std::vector<std::uint8_t> allocateBinding(std::size_t count); // 005A7634
    int parameter() const noexcept { return parameter_; }
    const std::vector<DirectSyncChild>& children() const noexcept { return children_; }
private:
    std::vector<std::uint8_t>* binding(AnimationState&) const;
    int parameter_;
    DirectSyncSources& sources_;
    std::vector<DirectSyncChild> children_;
};
} // namespace dagor::animation
