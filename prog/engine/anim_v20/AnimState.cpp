#include "../include/anim_v20/AnimState.h"
#include "../include/anim_v20/AnimStateLifecycle.h"
#include <cstring>
#include <stdexcept>
#include <string>

namespace dagor::animation {

namespace {
class CanonicalSequenceLifecycleStorage final : public lifecycle::SequenceStorage {
public:
    explicit CanonicalSequenceLifecycleStorage(AnimationSequence& sequence)
        : sequence_(sequence) {}

    std::int32_t count() const override {
        return static_cast<std::int32_t>(sequence_.items.size());
    }

    void clearAndReleaseNode(std::int32_t index) override {
        auto owner = std::move(sequence_.items[static_cast<std::size_t>(index)].node);
        owner.reset();
    }

    void releaseItemArray() override {
        std::vector<SequenceItem>().swap(sequence_.items);
    }

    void releaseSequenceObject() override {
        // C++ owns the containing optional/object; the host adapter is used
        // only with deletingFlags == 0. Native storage supplies heap deletion.
    }

private:
    AnimationSequence& sequence_;
};
}

class CanonicalStateLifecycleStorage final : public lifecycle::StateStorage {
public:
    explicit CanonicalStateLifecycleStorage(AnimationState& state) : state_(state) {}

    std::int32_t cellCount() const override {
        return static_cast<std::int32_t>(state_.cells_.size());
    }

    bool isSequence(std::int32_t index) const override {
        return state_.layout_.type(index) == static_cast<int>(ParameterStorage::Sequence);
    }

    bool hasSequence(std::int32_t index) const override {
        return state_.sequences_[static_cast<std::size_t>(index)].has_value();
    }

    void deleteSequence(std::int32_t index) override {
        state_.sequences_[static_cast<std::size_t>(index)].reset();
    }

    void releaseAndClearCellArray() override {
        std::vector<StateCell>().swap(state_.cells_);
    }

    void releaseArray(std::uint32_t) override {
        // Host vectors have their own allocator/lifetime, rather than native
        // Tab descriptors at these offsets. Member destruction handles them.
        // In particular this does not free native type-7 borrowed pointers.
    }

private:
    AnimationState& state_;
};

AnimationSequence::~AnimationSequence() {
    CanonicalSequenceLifecycleStorage storage(*this);
    lifecycle::destroySequence(storage, 0);
}

AnimationState::~AnimationState() {
    CanonicalStateLifecycleStorage storage(*this);
    lifecycle::destroyState(storage);
}

namespace {
int code(ParameterStorage type) { return static_cast<int>(type); }
[[noreturn]] void parameterError() {
    // Original emits a fatal diagnostic at 00794288; exception is the host
    // boundary used throughout the standalone recovery library.
    throw std::invalid_argument("animation parameter type or inline size mismatch");
}
float asFloat(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}
std::uint32_t asBits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}
}

int GraphParameterLayout::add(const char* name, int type) {
    const int id = names_.Add(name);
    if (id == static_cast<int>(types_.size())) types_.push_back(type);
    else if (id < 0 || types_.at(static_cast<std::size_t>(id)) != type) parameterError();
    return id;
}
int GraphParameterLayout::inlineCapacity(int id) const {
    (void)types_.at(static_cast<std::size_t>(id));
    int bytes = 4;
    for (int next = id + 1; next < static_cast<int>(types_.size()) && types_[next] == 0; ++next)
        bytes += 8;
    return bytes;
}
int GraphParameterLayout::addInline(const char* name, int bytes, int type) {
    const int id = names_.Add(name);
    if (id != static_cast<int>(types_.size())) {
        if (id < 0 || types_.at(static_cast<std::size_t>(id)) != type || inlineCapacity(id) < bytes)
            parameterError();
        return id;
    }
    types_.push_back(type);
    if (bytes > 4) {
        const int extra = static_cast<int>((static_cast<std::int64_t>(bytes) + 3) / 8);
        for (int i = 0; i < extra; ++i) {
            const std::string continuation = std::string(name) + "?+" + std::to_string(i);
            if (names_.Add(continuation.c_str()) != id + i + 1) parameterError();
            types_.push_back(0);
        }
    }
    return id;
}
int GraphParameterLayout::find(const char* name) const { return names_.Find(name); }

AnimationState::AnimationState(const GraphParameterLayout& layout) : layout_(layout) { reset(); }
void AnimationState::reset() {
    const std::size_t count = static_cast<std::size_t>(layout_.count());
    sequences_.clear(); sequences_.resize(count);
    blocks_.clear(); blocks_.resize(count);
    cells_.assign(count, {});
    fifos_.assign(count, {});
    timers_.clear(); sequenceIds_.clear(); fifoIds_.clear();
    for (int i = 0; i < layout_.count(); ++i) {
        switch (layout_.type(i)) {
        case 3: timers_.push_back(i); break;
        case 8:
            sequences_[i].emplace();
            sequences_[i]->items.reserve(4);
            sequenceIds_.push_back(i);
            break;
        case 6: fifoIds_.push_back(i); break;
        }
    }
    globalTimeParameter_ = layout_.globalTimeParameter;
}
const StateCell& AnimationState::cell(int parameter) const {
    return cells_.at(static_cast<std::size_t>(parameter));
}
std::uint32_t AnimationState::readInlineWord(int parameter,int wordIndex) const {
    requireType(parameter,ParameterStorage::InlineWords);
    if(wordIndex<0 || wordIndex>=layout_.inlineCapacity(parameter)/4)
        throw std::out_of_range("animation inline word index");
    std::uint32_t result;
    const auto* bytes=reinterpret_cast<const std::uint8_t*>(cells_.data()+parameter)+4;
    std::memcpy(&result,bytes+static_cast<std::size_t>(wordIndex)*4,4);
    return result;
}
void AnimationState::writeInlineWord(int parameter,int wordIndex,std::uint32_t value) {
    requireType(parameter,ParameterStorage::InlineWords);
    if(wordIndex<0 || wordIndex>=layout_.inlineCapacity(parameter)/4)
        throw std::out_of_range("animation inline word index");
    auto* bytes=reinterpret_cast<std::uint8_t*>(cells_.data()+parameter)+4;
    std::memcpy(bytes+static_cast<std::size_t>(wordIndex)*4,&value,4);
}
void AnimationState::setFlags(int parameter, int value, int mask) {
    auto& slot = cells_.at(static_cast<std::size_t>(parameter));
    slot.flags = static_cast<std::uint16_t>((slot.flags & ~mask) | (value & mask));
}
int AnimationState::maskedFlags(int parameter, int mask) const {
    const int signedFlags = static_cast<std::int16_t>(cell(parameter).flags);
    return signedFlags & mask;
}
bool AnimationState::hasFlags(int parameter, int mask) { return maskedFlags(parameter, mask) != 0; }
float AnimationState::getFloat(int parameter) { return asFloat(getBits(parameter)); }
void AnimationState::setFloat(int parameter, float value) { setBits(parameter, asBits(value)); }
std::uint32_t AnimationState::getBits(int parameter) const { return cell(parameter).valueBits; }
void AnimationState::setBits(int parameter, std::uint32_t value) {
    cells_.at(static_cast<std::size_t>(parameter)).valueBits = value;
}
int AnimationState::timeScaleBinding(int parameter) const { return cell(parameter).timeScaleParameter; }
void AnimationState::bindTimeScale(int parameter, int scaleParameter) {
    cells_.at(static_cast<std::size_t>(parameter)).timeScaleParameter = static_cast<std::int16_t>(scaleParameter);
}
void AnimationState::setEventHandler(StateEventHandler* handler) noexcept { handler_ = handler; }
int AnimationState::dispatchEvent(int event, void* node, int argument1, int argument2) {
    return handler_ ? handler_->animationEvent(event, node, argument1, argument2) : 0;
}
int AnimationState::animationEvent(int event, TimedLeaf& leaf) { return dispatchEvent(event, &leaf, 0, 0); }

void AnimationState::update(float dt) {
    // Each timer reads the current array. Binding a timer to an earlier timer
    // therefore observes the earlier timer's value after this same update.
    for (int id : timers_) {
        if (hasFlags(id, 1)) continue;
        const int binding = timeScaleBinding(id);
        const double increment = binding ? static_cast<double>(getFloat(binding)) * dt : dt;
        setFloat(id, static_cast<float>(static_cast<double>(getFloat(id)) + increment));
    }
    for (int id : sequenceIds_) {
        if (hasFlags(id, 1)) continue;
        const float globalTime = getFloat(globalTimeParameter_);
        auto& sequence = sequences_[id].value();
        auto& items = sequence.items;
        if (sequence.mode <= 1) {
            if (!items.empty() && items.front().remaining >= dt)
                items.front().remaining -= dt;
            continue;
        }
        // Valid native sequence states with mode >1 contain at least 2 items.
        if (items.size() < 2) throw std::logic_error("invalid native animation sequence state");
        if (items.front().remaining >= dt) { items.front().remaining -= dt; continue; }
        if (sequence.mode == 2 && items[1].overlap > 0.0f) {
            sequence.mode = 3;
            if (items[1].flags & 1) items[1].node->resetTime(*this, items.front().remaining);
            items.front().remaining += items[1].overlap;
            sequence.blendStartTime = globalTime;
            continue;
        }
        items.erase(items.begin());
        if (items.size() == 1) sequence.mode = 1;
        else {
            sequence.mode = 2;
            // Native deliberately tests the SECOND item's flag, then asks the
            // newly first node for its time to sync (005B98CD / 005B99DF).
            if (items[1].flags & 1)
                items.front().remaining = items.front().node->timeToSync(*this, items.front().remaining);
        }
    }
    for (int id : fifoIds_) {
        if (hasFlags(id, 1)) continue;
        const float globalTime = getFloat(globalTimeParameter_);
        auto& fifo = fifos_[id];
        if (fifo.mode <= 1 || !(static_cast<double>(globalTime) - fifo.blendStartTime >= fifo.duration))
            continue;
        fifo.current = fifo.next;
        if (fifo.queued) {
            fifo.next = fifo.queued;
            fifo.duration = fifo.queuedDuration;
            fifo.queued = nullptr;
            fifo.blendStartTime = globalTime;
            fifo.mode = 2;
            fifo.next->resume(*this, true);
        } else {
            fifo.next = nullptr;
            fifo.mode = 1;
        }
    }
}
std::unique_ptr<StateSnapshot> AnimationState::save() const {
    auto snapshot = std::make_unique<StateSnapshot>();
    snapshot->cells = cells_;
    snapshot->sequences = sequences_; // deep item array, increment node ownership
    snapshot->blocks = blocks_;       // deep byte block
    snapshot->fifos = fifos_;         // borrowed nodes, no reference increment
    return snapshot;
}
void AnimationState::restore(const StateSnapshot* snapshot) {
    if (!snapshot) return;
    if (snapshot->cells.size() != cells_.size()) throw std::invalid_argument("snapshot layout mismatch");
    for (int i = 0; i < layout_.count(); ++i) {
        switch (layout_.type(i)) {
        case 7: blocks_[i] = snapshot->blocks[i]; break;
        case 8: sequences_[i] = snapshot->sequences[i]; break;
        default: cells_[i] = snapshot->cells[i]; break;
        }
    }
    fifos_ = snapshot->fifos;
}
void AnimationState::freeSnapshot(std::unique_ptr<StateSnapshot>& snapshot) { snapshot.reset(); }

void AnimationState::requireType(int parameter, ParameterStorage type) const {
    if (layout_.type(parameter) != code(type)) parameterError();
}
AnimationSequence* AnimationState::sequence(int parameter) {
    requireType(parameter, ParameterStorage::Sequence);
    auto& value = sequences_.at(static_cast<std::size_t>(parameter));
    return value ? &*value : nullptr;
}
const AnimationSequence* AnimationState::sequence(int parameter) const {
    requireType(parameter, ParameterStorage::Sequence);
    const auto& value = sequences_.at(static_cast<std::size_t>(parameter));
    return value ? &*value : nullptr;
}
void AnimationState::setSequence(int parameter, std::optional<AnimationSequence> value) {
    requireType(parameter, ParameterStorage::Sequence);
    sequences_.at(static_cast<std::size_t>(parameter)) = std::move(value);
}
InlineFifo3& AnimationState::fifo(int parameter) {
    requireType(parameter, ParameterStorage::InlineFifo3);
    return fifos_.at(static_cast<std::size_t>(parameter));
}
const InlineFifo3& AnimationState::fifo(int parameter) const {
    requireType(parameter, ParameterStorage::InlineFifo3);
    return fifos_.at(static_cast<std::size_t>(parameter));
}
void AnimationState::setHeapBlock(int parameter, std::optional<std::vector<std::uint8_t>> bytes) {
    requireType(parameter, ParameterStorage::HeapBlock);
    if (bytes) {
        if (bytes->size() < 4) throw std::invalid_argument("heap block lacks native size header");
        std::uint32_t size;
        std::memcpy(&size, bytes->data(), 4);
        if (size != bytes->size()) throw std::invalid_argument("heap block size header mismatch");
    }
    blocks_.at(static_cast<std::size_t>(parameter)) = std::move(bytes);
}
const std::optional<std::vector<std::uint8_t>>& AnimationState::heapBlock(int parameter) const {
    requireType(parameter, ParameterStorage::HeapBlock);
    return blocks_.at(static_cast<std::size_t>(parameter));
}
std::optional<std::vector<std::uint8_t>>& AnimationState::mutableHeapBlock(int parameter) {
    requireType(parameter, ParameterStorage::HeapBlock);
    return blocks_.at(static_cast<std::size_t>(parameter));
}
} // namespace dagor::animation
