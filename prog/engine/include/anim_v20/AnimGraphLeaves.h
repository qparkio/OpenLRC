#pragma once
#include "AnimGraphNode.h"
#include "AnimResource.h"
#include "../../recovery/foundation_datablock.h"
#include <array>
#include <variant>

namespace dagor::animation {
class GraphLeafNode;

// The owning leaf slots at native AnimBlendContext+00. Pose calculation and
// the other native context tables are separate, still-unconnected operations.
class BlendLeafRegistry final {
public:
    ~BlendLeafRegistry();
    int registerLeaf(std::shared_ptr<GraphBlendNode>); // 005AA230
    bool unregisterLeaf(int,const GraphBlendNode*); // 005AA3D4
    int count() const noexcept {return static_cast<int>(leaves_.size());}
    const std::shared_ptr<GraphBlendNode>& leaf(int i) const {return leaves_.at(i);}
    bool prepared() const noexcept {return prepared_;} // native context+90 byte
    const std::vector<std::string>& diagnostics() const noexcept {return diagnostics_;}
    std::weak_ptr<int> lifetime() const noexcept {return lifetime_;}

    // Explicit caller boundary for leaf/controller-only evaluation. This is
    // not a reconstruction claim for native context preparation or blending.
    void prepareWeights();
    std::vector<float>& weights() noexcept {return weights_;}
    const std::vector<float>& weights() const noexcept {return weights_;}
private:
    bool prepared_=false;
    std::shared_ptr<int> lifetime_=std::make_shared<int>(0);
    std::vector<std::shared_ptr<GraphBlendNode>> leaves_;
    std::vector<float> weights_;
    std::vector<std::string> diagnostics_;
};

// Typed owners replace DObject/x86 layout. The graph/context is borrowed;
// resource and the context's leaf slots carry the native owning references.
class GraphLeafNode final:public GraphBlendNode {
public:
    using Body=std::variant<TimedLeaf,StaticLeaf,ParametricLeaf>;
    GraphLeafNode(GraphControllerKind,GraphParameterLayout&,BlendLeafRegistry&,
                  std::shared_ptr<AnimResource>,const char* parameter=nullptr,int stillTick=0);
    ~GraphLeafNode() override;
    void attach(const std::shared_ptr<GraphLeafNode>&);
    GraphControllerKind kind() const noexcept override {return kind_;}
    const Body& body() const noexcept {return body_;}
    template<class T>T& leaf() {return std::get<T>(body_);}
    template<class T>const T& leaf() const {return std::get<T>(body_);}
    int weightSlot() const noexcept {return slot_;}
    int currentTick() const noexcept;
    float currentRate() const noexcept;
    int timeScaleParameter() const noexcept {return timeScaleParameter_;}
    const std::shared_ptr<AnimResource>& resource() const noexcept {return resource_;}
    void releaseResource() noexcept; // 005A478C
    void setTimeScaleParameter(const char*); // 005A4DB4
    void enableOriginVelocity(std::uint8_t); // 005A5040
    void setAdditive(std::uint8_t); // 005A5058
    void setExtraMotion(float,float,float); // 005A5064
    void setNotifyOnLoop(std::uint8_t); // 005A88B8
    void setRewindOnResume(std::uint8_t); // 005A88C4
    void setLoop(std::uint8_t); // 005A91C0
    std::uint8_t disableOriginVelocity() const noexcept {return disableOriginVelocity_;}
    std::uint8_t additive() const noexcept {return additive_;}
    std::uint8_t notifyOnLoop() const noexcept {return notify_;}
    std::uint8_t rewindOnResume() const noexcept {return rewind_;}
    std::uint8_t looping() const noexcept {return looping_;}
    const std::array<float,3>& extraMotion() const noexcept {return extraMotion_;}
    void loadTags(const lrc::foundation::DataBlock*,lrc::foundation::NameMap&,
                  std::vector<std::string>&); // 005A4DDC, valid records
    const std::vector<TaggedTickRange>& tags() const noexcept;

    void evaluate(AnimationState&,float,void*,BlendDispatcher&) override;
    void initialize(AnimationState&) override;
    bool contains(AnimationState&,const void*,BlendNodeQueries&) override;
    float duration(AnimationState&,BlendNodeQueries&) override;
    void setNormalizedTime(AnimationState&,float) override;
    float normalizedTime(AnimationState&) override;
    void resetTime(AnimationState&,float) override;
    float timeToSync(AnimationState&,float) override;
    void resume(AnimationState&,bool) override;
    bool hasTag(AnimationState&,int,BlendNodeQueries&) override;
    const void* controllerIdentity() const noexcept override;
private:
    GraphControllerKind kind_;
    GraphParameterLayout& parameters_;
    BlendLeafRegistry& context_;
    std::weak_ptr<int> contextLifetime_;
    std::shared_ptr<AnimResource> resource_;
    Body body_;
    int slot_=-1,stillTick_=0,timeScaleParameter_=-1;
    std::uint8_t disableOriginVelocity_=0,additive_=0,notify_=0,rewind_=0,looping_=0;
    std::array<float,3> extraMotion_{};
    std::vector<TaggedTickRange> stillTags_;
};
} // namespace dagor::animation
