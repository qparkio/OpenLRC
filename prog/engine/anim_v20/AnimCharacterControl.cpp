#include "../include/anim_v20/AnimCharacterPose.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include <stdexcept>

namespace dagor::animation {
AnimationTreeActions* AnimationCharacterPose::getTreeActions() const noexcept {
    return treeActions;
}
CharacterTreeCallback* AnimationCharacterPose::getTreeCallback() const noexcept {
    return treeCallback;
}
void AnimationCharacterPose::setTreeCallback(CharacterTreeCallback* callback) {
    if(treeCallback==callback)return;
    if(treeCallback)treeCallback->detached(*this);
    tree.calculateAll();
    treeCallback=callback;
    if(callback)callback->attached(*this);
    finalizePose();
}
AnimationVector AnimationCharacterPose::centerPosition() {
    if(centerNode) {
        tree.calculateAll();
        const auto& matrix=centerNode->world;
        return {{matrix[9],matrix[10],matrix[11]}};
    }
    const auto& matrix=tree.node(0).local;
    return {{matrix[9],matrix[10],matrix[11]}};
}
void AnimationCharacterPose::setVelocityOutputs(AnimationVector* linear,AnimationVector* angular) noexcept {
    linearVelocity=linear;
    angularVelocity=angular;
}
void BindAnimationPostBlendNodes(GraphControllerRegistry& graph,AnimationState& state,GeometryNodeTree& tree) {
    auto& context=graph.postBlendContext();int count=context.count();
    for(int i=0;i<count;++i)if(auto* node=context.node(i)) {
        node->bindNodes(state,tree);
        count=context.count(); // Native refreshes only after the virtual call.
    }
}
void AnimationCharacterPose::resetAnimation() {
    if(state) {
        state->reset();
        if(!animation)throw std::runtime_error("character reset requires its graph");
        animation->graph.initialize(*state);
        BindAnimationPostBlendNodes(animation->graph,*state,tree);
        if(director)director->reset(true);
    }
    accumulatedTime=0;
    if(treeActions)treeActions->bindTree(tree);
    // 0059DEE8 deliberately does not clear poseReady, invalidate the tree,
    // invoke finalization or calculate a new pose here.
}
} // namespace dagor::animation
