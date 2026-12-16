#pragma once
#include "AnimQueue.h"
#include <array>

namespace dagor::animation {
// Proven child-query slots +24/+28/+40. The graph/skin implementation is an
// explicit boundary, just as BlendDispatcher is for the +1C evaluation slot.
struct BlendNodeQueries {
    virtual ~BlendNodeQueries() = default;
    virtual bool contains(StateNode&, AnimationState&, const void* target) = 0;
    virtual float duration(StateNode&, AnimationState&) = 0;
    virtual bool hasTag(StateNode&, AnimationState&, int tag) = 0;
};
struct HubWeight {
    float value = 0;
    std::uint8_t enabled = 0;
    std::array<std::uint8_t,3> padding{};
};
static_assert(sizeof(HubWeight)==8);
class HubController {
public:
    HubController(GraphParameterLayout&, const char* parameterName); // 005A69BC
    // Native ABI copies the full incoming byte; nonzero values enable it.
    void addChild(std::shared_ptr<StateNode>, std::uint8_t enabled, float weight); // 005A6D84
    void initialize(AnimationState&) const; // 005A6B18
    void evaluate(AnimationState&, float weight, void* context, BlendDispatcher&) const; // 005A6A80
    bool contains(AnimationState&, const void* target, BlendNodeQueries&) const; // 005A6BC4
    void resetTime(AnimationState&, float offset) const; // 005A6C38
    void resume(AnimationState&, bool rewind) const; // 005A6CA4
    bool hasTag(AnimationState&, int tag, BlendNodeQueries&) const; // 005A6D14
    static std::vector<std::uint8_t> allocateWeights(std::size_t count); // 005A6B90
    int parameter() const noexcept { return parameter_; }
    const std::vector<std::shared_ptr<StateNode>>& children() const noexcept { return children_; }
    const std::vector<HubWeight>& defaults() const noexcept { return defaults_; }
private:
    const std::uint8_t* weights(AnimationState&) const;
    int parameter_;
    std::vector<std::shared_ptr<StateNode>> children_;
    std::vector<HubWeight> defaults_;
};

// Original AnimBISCtrl. A bit-pattern selector queues its selected child in a
// separately owned FIFO3 controller. It does not blend the child itself.
class BitSwitchController {
public:
    BitSwitchController(GraphParameterLayout&, const char* parameterName,
                        std::uint32_t mask, std::uint32_t expected); // 005A7B44
    void setChildren(std::shared_ptr<StateNode> matching, float matchDuration,
                     std::shared_ptr<StateNode> other, float otherDuration); // 005A7E70
    void setFifo(std::shared_ptr<Fifo3Controller> fifo); // 005A7F68
    void evaluate(AnimationState&, float weight, void* context) const; // 005A7C10
    void initialize(AnimationState&) const; // 005A7DF4
    int parameter() const noexcept { return parameter_; }
private:
    void enqueueSelected(AnimationState&) const;
    int parameter_;
    std::uint32_t mask_, expected_;
    std::array<std::shared_ptr<StateNode>,2> children_;
    // The native constructor leaves these words uninitialized. setChildren is
    // required before evaluation; a separate flag avoids undefined C++ reads.
    std::array<float,2> durations_{};
    bool configured_ = false;
    std::shared_ptr<Fifo3Controller> fifo_;
};

struct KeyedChild { std::shared_ptr<StateNode> node; float key; };
class KeyedBlendController {
public:
    KeyedBlendController(GraphParameterLayout&, const char* parameterName); // 005A7FF8
    void addChild(std::shared_ptr<StateNode>, float key); // 005A82C8
    void initialize(AnimationState&); // 005A8208
    void evaluate(AnimationState&, float weight, void* context, BlendDispatcher&) const; // 005A8090
    bool contains(AnimationState&, const void* target) const; // 005A8220
    void resume(AnimationState&, bool rewind) const; // 005A8260
    float duration(AnimationState&, BlendNodeQueries&) const; // 005A82A8
    static int compareKeys(float left, float right); // 005A848C
    int parameter() const noexcept { return parameter_; }
    const std::vector<KeyedChild>& children() const noexcept { return children_; }
private:
    int parameter_;
    std::vector<KeyedChild> children_;
};
} // namespace dagor::animation
