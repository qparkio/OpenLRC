#pragma once
#include "AnimPoseBlend.h"
#include "AnimOriginVelocity.h"
#include <vector>

namespace dagor::animation {

class AnimationCharacterPose;
class AnimationTreeActions;
// Proven action vtable +04/+08. Objects and their actual concrete action
// implementations are borrowed here; these methods are not a native overlay.
struct AnimationTreeAction {
    virtual ~AnimationTreeAction()=default;
    virtual void bind(AnimationTreeActions&)=0;
    virtual void apply(AnimationTreeActions&)=0;
};
class AnimationTreeActions {
public:
    GeometryNodeTree* tree=nullptr;       // native +08
    float dt=0;                          // native +0C
    std::vector<AnimationTreeAction*> setupActions; // +10/+14
    std::vector<AnimationTreeAction*> frameActions; // +18/+1C
    void bindTree(GeometryNodeTree&);     // 00703EEC
    void update(float);                  // 00703EA8
};

struct CharacterStateDirector {
    virtual ~CharacterStateDirector()=default;
    virtual void update()=0;                      // native +68
    virtual AnimationVector extraLinearVelocity()=0; // native +54(out float3)
    virtual void reset(bool startDefaultState)=0; // native +24
};
struct CharacterPoseCallback {
    virtual ~CharacterPoseCallback()=default;
    virtual void beforeTransfer(void* argument)=0; // native +08
};
struct CharacterTreeCallback {
    virtual ~CharacterTreeCallback()=default;
    virtual void attached(AnimationCharacterPose&)=0; // native +00
    virtual void detached(AnimationCharacterPose&)=0; // native +04
    virtual void update(float dt,GeometryNodeTree&)=0; // native +08
};

// Native graph stores its current root velocities inside its blend context.
// Keep that state with the graph binding, not with a particular character.
struct CharacterAnimationBinding {
    GraphControllerRegistry& graph;
    AnimationPoseBuffers& pose;
    AnimationOriginVelocity originVelocity{};
};
struct CharacterPoseMapping {
    GeometryNode* target=nullptr;
    int poseName=-1;
};
struct CharacterTreeAttachment {
    GeometryNodeTree tree;
    GeometryNode* source=nullptr;
};

// The observed pose/update portion of the native 0x118-byte character, whose
// vtable is 009E0CC0. Resource loading, render/LOD, PDL/director creation and
// native destruction are separate unfinished character functions. This host
// composition owns its tree/arrays; all graph, callback and output pointers
// below are borrowed semantic bindings rather than guessed native addresses.
class AnimationCharacterPose {
public:
    virtual ~AnimationCharacterPose()=default;
    GeometryNodeTree tree;                       // +28
    GeometryNode* centerNode=nullptr;             // +3C, chosen by visual binding
    std::vector<CharacterTreeAttachment> attachments; // +40
    CharacterAnimationBinding* animation=nullptr; // +50
    AnimationState* state=nullptr;                // +54
    CharacterStateDirector* director=nullptr;     // +58
    CharacterPoseCallback* poseCallback=nullptr;  // +60
    void* poseCallbackArgument=nullptr;           // +64
    std::vector<CharacterPoseMapping> mappings;   // +68
    AnimationVector* linearVelocity=nullptr;      // +E4
    AnimationVector* angularVelocity=nullptr;     // +E8
    std::uint8_t poseReady=0;                     // +F8
    AnimationTreeActions* treeActions=nullptr;    // +10C
    float accumulatedTime=0;                     // +110
    CharacterTreeCallback* treeCallback=nullptr;  // +114

    void setRootTransform(const NodeTransform&);  // 0059C99C, empty tree ignored
    void setRootPosition(const AnimationVector&); // 0059CBCC
    void getRootTransform(NodeTransform&) const;  // 0059D4D8, no pose evaluation
    AnimationVector rootPosition(std::uint8_t evaluatePose); // 0059D534
    void setTreeActions(AnimationTreeActions*);   // 0059C904
    virtual void finalizePose();                 // 0059EA6C, character vtable +60
    void advance(float dt);                      // 0059EBCC
    AnimationTreeActions* getTreeActions() const noexcept; // 0059C8FC
    CharacterTreeCallback* getTreeCallback() const noexcept; // 0059C950
    void setTreeCallback(CharacterTreeCallback*); // 0059C958
    AnimationVector centerPosition();           // 0059D7D0
    void setVelocityOutputs(AnimationVector*,AnimationVector*) noexcept; // 0059DB18
    void resetAnimation();                      // 0059DEE8
private:
    void updateAttachments();
};
void BindAnimationPostBlendNodes(GraphControllerRegistry&,AnimationState&,GeometryNodeTree&); // 005B5BDC
} // namespace dagor::animation
