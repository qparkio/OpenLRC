#pragma once
#include "AnimLeaf.h"
#include "../../recovery/foundation.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

namespace dagor::animation {

class CanonicalStateLifecycleStorage;

// Only codes established by the original executable are named here. This is
// a semantic API; host pointers do not masquerade as the original x86 words.
enum class ParameterStorage : int {
    Continuation = 0, Timer = 3, InlineWords = 5, InlineFifo3 = 6, HeapBlock = 7, Sequence = 8
};

class GraphParameterLayout {
public:
    int add(const char* name, int type); // 005AD650
    int addInline(const char* name, int bytes, int type); // 005AD7A4
    int find(const char* name) const; // 005ADC40
    int count() const noexcept { return names_.Count(); }
    const char* name(int id) const noexcept { return names_.Name(id); }
    int type(int id) const { return types_.at(static_cast<std::size_t>(id)); }
    int inlineCapacity(int id) const;
    // Graph loader 005AE091 selects the type-3 parameter "::GlobalTime".
    int globalTimeParameter = -1;
private:
    lrc::foundation::NameMap names_;
    std::vector<int> types_;
};

class AnimationState;
// These three methods are the proven node vtable +34/+38/+3C boundary.
// Other blend evaluation/graph-loading methods are recovered separately.
struct StateNode {
    virtual ~StateNode() noexcept(false) = default;
    virtual void resetTime(AnimationState&, float offset) = 0;
    virtual float timeToSync(AnimationState&, float offset) = 0;
    virtual void resume(AnimationState&, bool rewind) = 0;
    // Native DObject owners need one explicit reference at each owning slot.
    // A shared_ptr copy used as a borrowed host view is not such a slot.
    // Other recovered node adapters keep their existing shared ownership.
    virtual std::shared_ptr<StateNode> retainNativeOwner() { return {}; }
};
inline std::shared_ptr<StateNode> RetainStateNode(std::shared_ptr<StateNode> node) {
    if(!node)return node;
    auto native=node->retainNativeOwner();return native ? std::move(native) : std::move(node);
}
struct SequenceItem {
    std::shared_ptr<StateNode> node; // native DObject reference, +00
    float remaining = 0;           // +04
    float overlap = 0;             // +08
    std::uint32_t flags = 0;       // +0C
    SequenceItem() = default;
    SequenceItem(std::shared_ptr<StateNode> value,float remainingValue,float overlapValue,std::uint32_t flagValue)
        :node(RetainStateNode(std::move(value))),remaining(remainingValue),overlap(overlapValue),flags(flagValue) {}
    SequenceItem(const SequenceItem& value)
        :node(RetainStateNode(value.node)),remaining(value.remaining),overlap(value.overlap),flags(value.flags) {}
    SequenceItem& operator=(const SequenceItem& value) {
        if(this!=&value) {node=RetainStateNode(value.node);remaining=value.remaining;overlap=value.overlap;flags=value.flags;}
        return *this;
    }
    SequenceItem(SequenceItem&&) noexcept = default;
    SequenceItem& operator=(SequenceItem&&) noexcept = default;
};
struct AnimationSequence {
    AnimationSequence() = default;
    AnimationSequence(const AnimationSequence&) = default;
    AnimationSequence& operator=(const AnimationSequence&) = default;
    AnimationSequence(AnimationSequence&&) noexcept = default;
    AnimationSequence& operator=(AnimationSequence&&) noexcept = default;
    ~AnimationSequence(); // 005B91F0: forward, clear before releasing owner
    std::vector<SequenceItem> items;
    int mode = 0;
    float blendStartTime = 0;
};
struct InlineFifo3 {
    StateNode* current = nullptr; // native inline pointers are borrowed
    StateNode* next = nullptr;
    StateNode* queued = nullptr;
    float duration = 0;
    float queuedDuration = 0;
    int mode = 0;
    float blendStartTime = 0;
};
struct StateCell {
    std::uint16_t flags = 0;
    std::int16_t timeScaleParameter = 0;
    std::uint32_t valueBits = 0;
};
static_assert(sizeof(StateCell) == 8);

struct StateEventHandler {
    virtual ~StateEventHandler() = default;
    // Native +38 forwards four arguments without interpretation.
    virtual int animationEvent(int event, void* node, int argument1, int argument2) = 0;
};

class StateSnapshot {
    friend class AnimationState;
    std::vector<StateCell> cells;
    std::vector<std::optional<AnimationSequence>> sequences;
    std::vector<std::optional<std::vector<std::uint8_t>>> blocks;
    std::vector<InlineFifo3> fifos;
};

class AnimationState final : public LeafState {
public:
    explicit AnimationState(const GraphParameterLayout& layout); // 005B9364/005BA00C
    ~AnimationState() override; // 005B945C
    void reset(); // 005B95B4: event handler survives reset
    void setFlags(int parameter, int value, int mask) override; // 005B962C
    int maskedFlags(int parameter, int mask) const; // 005B9678, signed 16-bit read
    bool hasFlags(int parameter, int mask) override;
    float getFloat(int parameter) override; // 005B968C
    void setFloat(int parameter, float value) override; // 005B96F0
    std::uint32_t getBits(int parameter) const; // 005B96E0, scalar word
    void setBits(int parameter, std::uint32_t value); // 005B96F0
    int timeScaleBinding(int parameter) const; // 005B969C
    void bindTimeScale(int parameter, int scaleParameter) override; // 005B96AC
    void setEventHandler(StateEventHandler* handler) noexcept; // 005B9620
    int dispatchEvent(int event, void* node, int argument1, int argument2); // 005B9704
    int animationEvent(int event, TimedLeaf& leaf) override;
    void update(float dt); // 005B9728
    std::unique_ptr<StateSnapshot> save() const; // 005B9A5C
    void restore(const StateSnapshot* snapshot); // 005B9C8C, null is ignored
    static void freeSnapshot(std::unique_ptr<StateSnapshot>& snapshot); // 005B9EC8

    // Typed access to the original pointer/inline storage. These adapters are
    // deliberately not claimed as a binary-compatible native vtable.
    AnimationSequence* sequence(int parameter);
    const AnimationSequence* sequence(int parameter) const;
    void setSequence(int parameter, std::optional<AnimationSequence> sequence);
    InlineFifo3& fifo(int parameter);
    const InlineFifo3& fifo(int parameter) const;
    void setHeapBlock(int parameter, std::optional<std::vector<std::uint8_t>> bytes);
    const std::optional<std::vector<std::uint8_t>>& heapBlock(int parameter) const;
    std::optional<std::vector<std::uint8_t>>& mutableHeapBlock(int parameter);
    const StateCell& cell(int parameter) const;
    // Native +28 returns cells[id]+4. Type-5 words may therefore occupy the
    // flags/binding half of continuation cells as well as their value half.
    // These checked semantic adapters never encode a host pointer in a word.
    std::uint32_t readInlineWord(int parameter,int wordIndex) const;
    void writeInlineWord(int parameter,int wordIndex,std::uint32_t value);
    const std::vector<int>& timerParameters() const noexcept { return timers_; }
    const std::vector<int>& sequenceParameters() const noexcept { return sequenceIds_; }
    const std::vector<int>& fifoParameters() const noexcept { return fifoIds_; }
private:
    friend class CanonicalStateLifecycleStorage;
    void requireType(int parameter, ParameterStorage type) const;
    const GraphParameterLayout& layout_;
    std::vector<StateCell> cells_;
    std::vector<std::optional<AnimationSequence>> sequences_;
    std::vector<std::optional<std::vector<std::uint8_t>>> blocks_;
    std::vector<InlineFifo3> fifos_;
    std::vector<int> timers_, sequenceIds_, fifoIds_;
    StateEventHandler* handler_ = nullptr;
    int globalTimeParameter_ = -1;
};
} // namespace dagor::animation
