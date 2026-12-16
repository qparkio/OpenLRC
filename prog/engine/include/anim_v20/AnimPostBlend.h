#pragma once
#include "AnimGraphNode.h"
#include "AnimNodeTree.h"
#include "AnimPostBlendMemory.h"
#include <optional>

namespace dagor::animation {
class GraphPostBlendNode;

// Native AnimBlendContext+78/+88 owns the node slots and a separate weight
// allocation. An append discards ALL previous weights; a vacant-slot reuse
// preserves them. nullopt exposes the original uninitialized allocation,
// instead of manufacturing zeroes or copying values from a freed buffer.
class PostBlendRegistry final {
public:
    explicit PostBlendRegistry(std::shared_ptr<PostBlendMemory> memory={});
    ~PostBlendRegistry();
    int registerNode(GraphPostBlendNode*); // 005AA4F8
    bool unregisterNode(int,const GraphPostBlendNode*); // 005AA708
    int count() const noexcept {return nodes_.count;}
    GraphPostBlendNode* node(int i) const;
    const std::shared_ptr<PostBlendMemory>& memory() const noexcept {return memory_;}
    int capacity() const noexcept {return nodes_.capacity;}
    bool hasWeightStorage() const noexcept {return nativeWeights_!=nullptr;}
    const std::vector<std::optional<float>>& weights() const noexcept {return weights_;}
    const std::vector<std::string>& diagnostics() const noexcept {return diagnostics_;}
    std::weak_ptr<int> lifetime() const noexcept {return lifetime_;}
    void accumulate(int,float); // 005BDAB4
    // Caller adapter for the unrecovered complete pose-preparation pass.
    void prepareWeights();
    void setWeight(int,float);
private:
    std::shared_ptr<PostBlendMemory> memory_;
    std::shared_ptr<int> lifetime_=std::make_shared<int>(0);
    lrc::foundation::RawStorage nodes_;
    lrc::foundation::ContainerAllocator* nodeAllocator_;
    float* nativeWeights_=nullptr;
    std::vector<std::optional<float>> weights_;
    std::vector<std::string> diagnostics_;
};

// Human semantic composition of native post-blend nodes, not an x86 vtable
// overlay. Context slots own references; the graph/context pointer is borrowed.
class GraphPostBlendNode final:public GraphBlendNode,public lrc::foundation::DObject {
public:
    static GraphPostBlendNode* create(GraphControllerKind,PostBlendRegistry&,GraphParameterLayout&,const char* firstParameter,const char* secondParameter=nullptr);
    ~GraphPostBlendNode() override;
    // Native scalar deleting destructor: bit zero controls object storage
    // release. The nondeleting form requires a zero-reference object.
    void destroyObject(unsigned flags);
    std::shared_ptr<StateNode> retainNativeOwner() override;
    GraphControllerKind kind() const noexcept override {return kind_;}
    int weightSlot() const noexcept {return slot_;} // semantic access to native +10
    int inlineParameter() const noexcept {return inlineParameter_;}
    int angleParameter() const noexcept {return angleParameter_;}
    int courseParameter() const noexcept {return courseParameter_;}
    std::vector<std::string> targets() const;
    const char* source() const noexcept {return source_.text();}
    const PostBlendString& targetStorage(int index) const {return target(index);}
    const PostBlendString& sourceStorage() const noexcept {return source_;}
    const lrc::foundation::RawStorage& targetArrayStorage() const noexcept {return targets_;}
    const NodeTransform& offset() const noexcept {return offset_;}
    float multiplier() const noexcept {return multiplier_;}
    float angleAddition() const noexcept {return angleAddition_;}
    float courseAddition() const noexcept {return courseAddition_;}
    // Factories configure fields in the same order as the original producers.
    void configureAlign(const char*,const char*,const std::array<float,3>&);
    void configureRotate(GraphParameterLayout&,const char*,std::vector<const char*>,float,float,float);
    void bindNodes(AnimationState&,const GeometryNodeTree&); // 005C0488 / 005C0370
    void apply(AnimationState&,float,GeometryNodeTree&); // 005BAFE4 / 005BDAD0

    void evaluate(AnimationState&,float,void*,BlendDispatcher&) override;
    void initialize(AnimationState&) override {}
    bool contains(AnimationState&,const void* node,BlendNodeQueries&) override {return node==this;}
    float duration(AnimationState&,BlendNodeQueries&) override {return 1;}
    void setNormalizedTime(AnimationState&,float) override {}
    float normalizedTime(AnimationState&) override {return 0;}
    void resetTime(AnimationState&,float) override {}
    float timeToSync(AnimationState&,float offset) override {return offset;}
    void resume(AnimationState&,bool) override {}
    bool hasTag(AnimationState&,int,BlendNodeQueries&) override {return false;}
    const void* controllerIdentity() const noexcept override {return this;}
private:
    GraphPostBlendNode(GraphControllerKind,PostBlendRegistry&,GraphParameterLayout&,const char*,const char*);
    void DeleteThis() override;
    void appendTarget(const char*);
    void releaseFields() noexcept;
    int targetCount() const noexcept {return kind_==GraphControllerKind::AlignNode ? 1 : targets_.count;}
    const PostBlendString& target(int) const;
    std::shared_ptr<PostBlendMemory> memory_;
    void applyAlign(AnimationState&,float,GeometryNodeTree&);
    void applyRotate(AnimationState&,float,GeometryNodeTree&);
    GraphControllerKind kind_;
    PostBlendRegistry& context_;
    std::weak_ptr<int> contextLifetime_;
    int slot_=-1,inlineParameter_=-1,angleParameter_=-1,courseParameter_=-1;
    PostBlendString alignmentTarget_,source_;
    lrc::foundation::RawStorage targets_;
    lrc::foundation::ContainerAllocator* targetAllocator_=nullptr;
    NodeTransform offset_{{1,0,0,0,1,0,0,0,1,0,0,0}};
    float multiplier_=1,angleAddition_=0,courseAddition_=0;
};
} // namespace dagor::animation
