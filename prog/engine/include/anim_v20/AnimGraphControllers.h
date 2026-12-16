#pragma once
#include "AnimLinear.h"
#include "AnimRandom.h"
#include "AnimDirectSync.h"
#include "AnimTransition.h"
#include "AnimGraphNode.h"
#include "AnimGraphLeaves.h"
#include "AnimPostBlend.h"
#include "../../recovery/foundation_datablock.h"
#include <variant>

namespace dagor::animation {
class AnimResourceCache;
struct GraphControllerServices {
    std::uint32_t randomSeed=0x12d687; // original initial 0092D8F4
    DirectSyncSources directSyncSources;
};

// Semantic node composition. The native vtable is evidence for these routes;
// std::variant/shared_ptr are explicitly not an overlay of a 32-bit DObject.
class GraphControllerNode final : public GraphBlendNode {
public:
    using Body=std::variant<std::monostate,SequenceController,Fifo3Controller,
        LinearRangeController,KeyedBlendController,RandomSelectorController,
        HubController,DirectSyncController,TimedTransitionController,BitSwitchController>;
    template<class Controller,class... Args>
    GraphControllerNode(GraphControllerKind kind,std::shared_ptr<GraphControllerServices> services,
                        std::in_place_type_t<Controller>,Args&&... args)
        :kind_(kind),services_(std::move(services)),body_(std::in_place_type<Controller>,std::forward<Args>(args)...) {}
    explicit GraphControllerNode(std::shared_ptr<GraphControllerServices> services)
        :kind_(GraphControllerKind::Null),services_(std::move(services)) {}
    GraphControllerKind kind() const noexcept {return kind_;}
    const Body& body() const noexcept {return body_;}
    template<class T> T& controller() {return std::get<T>(body_);}
    template<class T> const T& controller() const {return std::get<T>(body_);}

    void evaluate(AnimationState&,float,void*,BlendDispatcher&);
    void initialize(AnimationState&);
    bool contains(AnimationState&,const void*,BlendNodeQueries&);
    float duration(AnimationState&,BlendNodeQueries&);
    void setNormalizedTime(AnimationState&,float);
    float normalizedTime(AnimationState&);
    void resetTime(AnimationState&,float) override;
    float timeToSync(AnimationState&,float) override;
    void resume(AnimationState&,bool) override;
    bool hasTag(AnimationState&,int,BlendNodeQueries&);
    // Controller event identities refer to their typed body, not to a guessed
    // native offset. This resolves that identity to its owning semantic node.
    const void* controllerIdentity() const noexcept;
private:
    GraphControllerKind kind_;
    std::shared_ptr<GraphControllerServices> services_;
    Body body_;
};

class GraphControllerRegistry final : public BlendDispatcher,public BlendNodeQueries {
public:
    explicit GraphControllerRegistry(std::shared_ptr<GraphControllerServices> services={},std::shared_ptr<PostBlendMemory> postMemory={});
    ~GraphControllerRegistry();
    GraphParameterLayout& parameters() noexcept {return parameters_;}
    const GraphParameterLayout& parameters() const noexcept {return parameters_;}
    int registerNode(std::shared_ptr<GraphBlendNode>,const char* name); // 005AFB9C
    void setRoot(std::shared_ptr<GraphBlendNode>); // 005B5348
    const std::shared_ptr<GraphBlendNode>& root() const noexcept {return root_;}
    std::shared_ptr<GraphBlendNode> find(const char* name) const;
    const char* nameOf(const GraphBlendNode*) const;
    GraphBlendNode* nodeForController(const void*) const noexcept;
    int count() const noexcept {return static_cast<int>(nodes_.size());}
    const char* name(int index) const noexcept {return names_.Name(index);}
    const std::shared_ptr<GraphBlendNode>& node(int index) const {return nodes_.at(index);}
    void initialize(AnimationState&); // 005AD60C

    // Original dispatcher/factories. False means no registered node was made;
    // the native loader does not propagate this as a graph failure by itself.
    bool createController(const lrc::foundation::DataBlock&); // 005AF68C + factory bodies
    bool createLeaf(const lrc::foundation::DataBlock&,std::shared_ptr<AnimResource>);
    bool createPostBlendController(const lrc::foundation::DataBlock&);
    BlendLeafRegistry& leafContext() noexcept {return leafContext_;}
    const BlendLeafRegistry& leafContext() const noexcept {return leafContext_;}
    PostBlendRegistry& postBlendContext() noexcept {return postBlendContext_;}
    const PostBlendRegistry& postBlendContext() const noexcept {return postBlendContext_;}
    const lrc::foundation::NameMap& tagNames() const noexcept {return tagNames_;}
    void loadLeafTags(GraphLeafNode& node,const lrc::foundation::DataBlock* block) {node.loadTags(block,tagNames_,diagnostics_);}
    // Convenience entry for documents without A2D filenames. The full loader
    // below also accepts external resources and the recovered VFS cache.
    bool loadControllerGraph(const lrc::foundation::DataBlock&);
    // Native 005ADE98: a nonnull table selects a2d_id exclusively, including
    // an empty table. Without it, filenames use the supplied real VFS cache.
    bool loadGraph(const lrc::foundation::DataBlock&,const char* directory,
        const std::vector<std::shared_ptr<AnimResource>>* table,AnimResourceCache* cache);
    const std::vector<std::string>& diagnostics() const noexcept {return diagnostics_;}
    std::size_t retainedUnregisteredCount() const noexcept {return unregistered_.size();}

    void evaluate(StateNode&,AnimationState&,float,void*) override;
    bool contains(StateNode&,AnimationState&,const void*) override;
    float duration(StateNode&,AnimationState&) override;
    bool hasTag(StateNode&,AnimationState&,int) override;
private:
    bool reject(const char* message,std::shared_ptr<GraphControllerNode> abandoned={});
    GraphParameterLayout parameters_;
    BlendLeafRegistry leafContext_;
    PostBlendRegistry postBlendContext_;
    lrc::foundation::NameMap tagNames_;
    lrc::foundation::NameMap names_;
    std::vector<std::shared_ptr<GraphBlendNode>> nodes_;
    std::shared_ptr<GraphBlendNode> root_;
    std::shared_ptr<GraphControllerServices> services_;
    // Original failed/unnamed factories can leave objects at refcount zero,
    // still holding child references. Retain these effects for this graph's
    // lifetime, then reclaim host memory instead of intentionally leaking it.
    std::vector<std::shared_ptr<GraphControllerNode>> unregistered_;
    // Early missing-a2d returns leak the native temporary mask owners. Preserve
    // their observable resource references until graph teardown in the host.
    std::vector<std::shared_ptr<AnimResource>> abandonedMaskResources_;
    std::vector<std::string> diagnostics_;
};
} // namespace dagor::animation
