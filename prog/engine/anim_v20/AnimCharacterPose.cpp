#include "../include/anim_v20/AnimCharacterPose.h"
#include "../include/anim_v20/AnimGraphControllers.h"
#include "ExtendedFloat.h"
#include <cstring>
#include <stdexcept>

namespace dagor::animation {
namespace {
using Real=detail::ExtendedFloat;
template<class T> T& require(T* pointer,const char* message) {
    if(!pointer)throw std::runtime_error(message);
    return *pointer;
}
float sum(float loaded,float memory) {
    return Real::fromFloat(loaded).addMemory(memory).toFloat();
}
}

void AnimationTreeActions::bindTree(GeometryNodeTree& value) {
    tree=&value;
    for(std::size_t i=0;i<setupActions.size();++i)
        require(setupActions[i],"null setup action").bind(*this);
    for(std::size_t i=0;i<setupActions.size();++i)
        require(setupActions[i],"null setup action").apply(*this);
    for(std::size_t i=0;i<frameActions.size();++i)
        require(frameActions[i],"null frame action").bind(*this);
}

void AnimationTreeActions::update(float value) {
    dt=value;
    for(std::size_t i=0;i<frameActions.size();++i)
        require(frameActions[i],"null frame action").apply(*this);
}

void AnimationCharacterPose::setRootTransform(const NodeTransform& value) {
    if(!tree.count())return;
    tree.node(0).local=value;
    tree.invalidateAll();
}

void AnimationCharacterPose::setRootPosition(const AnimationVector& value) {
    auto& local=tree.node(0).local;
    for(int i=0;i<3;++i)local[9+i]=value[i];
    tree.invalidateAll();
}

void AnimationCharacterPose::getRootTransform(NodeTransform& value) const {
    value=tree.node(0).local;
}

AnimationVector AnimationCharacterPose::rootPosition(std::uint8_t evaluatePose) {
    if(evaluatePose) {
        if(animation && !poseReady) {
            tree.invalidateAll();
            if(auto* root=animation->graph.root().get())
                BlendAnimationPose(animation->graph,require(state,"character has no animation state"),*root,animation->pose);
            if(poseCallback)poseCallback->beforeTransfer(poseCallbackArgument);
            // Reload the character's graph/mapping bindings after callbacks,
            // matching the native loop rather than capturing their old values.
            for(std::size_t i=0;i<mappings.size();++i)
                ReadAnimationPoseTransform(require(animation,"character lost its graph").pose,
                    mappings[i].poseName,require(mappings[i].target,"null mapped geometry node").local);
            tree.calculateAll();
            ApplyAnimationPostBlend(require(animation,"character lost its graph").graph,
                require(state,"character has no animation state"),tree);
            finalizePose();
            poseReady=1;
        } else finalizePose();
        updateAttachments();
    }
    const auto& root=tree.node(0).local;
    return {{root[9],root[10],root[11]}};
}

void AnimationCharacterPose::updateAttachments() {
    std::size_t count=attachments.size();
    for(std::size_t i=0;i<count;++i) {
        auto& attachment=attachments.at(i);
        if(!attachment.source)continue;
        auto& root=attachment.tree.node(0);
        attachment.tree.invalidateAll();
        root.local=attachment.source->world;
        attachment.tree.calculateAll();
        // Both native branches reload the count after a live attachment.
        count=attachments.size();
    }
}

void AnimationCharacterPose::setTreeActions(AnimationTreeActions* actions) {
    accumulatedTime=0;
    treeActions=actions;
    tree.invalidateAll();
    tree.calculateAll();
    if(treeActions)treeActions->bindTree(tree);
    tree.invalidateAll();
    finalizePose();
}

void AnimationCharacterPose::finalizePose() {
    tree.calculateAll();
    if(treeCallback)treeCallback->update(accumulatedTime,tree);
    // A callback can change accumulatedTime or replace the action runtime.
    if(treeActions)treeActions->update(accumulatedTime);
    accumulatedTime=0;
}

void AnimationCharacterPose::advance(float dt) {
    accumulatedTime=sum(dt,accumulatedTime);
    if(!state)return;
    state->update(dt);
    if(director)director->update();
    poseReady=0;
    if(!linearVelocity && !angularVelocity)return;
    auto& binding=require(animation,"character velocity requires an animation graph");
    if(auto* root=binding.graph.root().get())
        binding.originVelocity=CalculateAnimationOriginVelocity(binding.graph,*state,root,1);
    if(linearVelocity) {
        // The native saves the root-matrix pointer before the director call,
        // but reads its components afterwards. It stores each extra sum to
        // binary32, then retains the matrix products/sums in x87 precision.
        const auto& transform=tree.node(0).local;
        auto local=require(animation,"character lost its graph").originVelocity.linear;
        if(director) {
            const auto extra=director->extraLinearVelocity();
            for(int i=0;i<3;++i)local[i]=sum(local[i],extra[i]);
        }
        AnimationVector result;
        for(int row=0;row<3;++row)
            result[row]=Real::product(transform[row],local[0])
                .add(Real::product(transform[3+row],local[1]))
                .add(Real::product(transform[6+row],local[2])).toFloat();
        require(linearVelocity,"director removed a pending velocity output")=result;
    }
    if(angularVelocity) {
        *angularVelocity=require(animation,"character lost its graph").originVelocity.angular;
        // FLD/FCHS/FSTP quiets a signalling NaN as well as changing its sign.
        const float quiet=Real::fromFloat((*angularVelocity)[1]).toFloat();
        std::uint32_t bits;std::memcpy(&bits,&quiet,4);bits^=0x80000000u;
        std::memcpy(&(*angularVelocity)[1],&bits,4);
    }
}
} // namespace dagor::animation
