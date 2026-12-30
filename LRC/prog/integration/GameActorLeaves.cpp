#include "GameActorLeaves.h"
#include "GameActorBlendContext.h"
#include "include/NumericConversion.h"
#include <cmath>
#include "GameActorGraph.h"
#include "GameFoundationBridge.h"
#include <cstring>

extern "C" int __cdecl _purecall();

namespace {
using namespace lrc::game;
namespace foundation = lrc::foundation;
constexpr char graphSource[] = "../..\\prog/engine/anim_v20\\anim_graph.cpp"; //009e2ef8
constexpr char blendSource[] = "../..\\prog/engine/anim_v20\\anim_blend_ctrl.cpp"; //009e1f30
constexpr char objectName[] = "DObject"; //009f8ddc
constexpr char leafName[] = "AnimBlendNodeLeaf"; //009e1ed0
constexpr double leafEndCorrection = -1.5; //009015b0 and009015b8
constexpr double minimumAnimationSeconds = 0.0001; //009015a0
constexpr double minimumSynchronizationRate = 0.00001; //009015a8
constexpr float degreesPi = 3.1415927410125732421875f; //00901728/38
constexpr float degreesHalfTurn = 180.0f; //0090172c/3c

template<class T> NativeActorReferenceObject* reference(T* value) noexcept {
    return reinterpret_cast<NativeActorReferenceObject*>(value);
}
std::int32_t addWord(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t subtractWord(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
struct LocalString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit LocalString(bool ensureAllocator = false) {
        if (ensureAllocator && !value.allocator)
            value.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
    }
    ~LocalString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    LocalString(const LocalString&) = delete;
};
void concatenateStrings(NativeScoreString& result, const NativeScoreString& first,
                        const NativeScoreString& second) {
    //00795cc4, captured allocator and copy before insertion at the terminator.
    result.capacity = result.count = 0;
    result.characters = nullptr;
    result.allocator = first.allocator;
    if (first.count) {
        auto* storage = static_cast<char*>(result.allocator->methods->allocate(
            result.allocator, static_cast<std::uint32_t>(first.count)));
        const auto bytes = result.allocator->methods->blockSize(result.allocator, storage);
        result.characters = storage;
        if (storage) {
            result.count = first.count;
            result.capacity = static_cast<std::int32_t>(bytes);
            std::memcpy(storage, first.characters, static_cast<std::uint32_t>(first.count));
        }
    }
    if (!result.count) {
        AssignActorString(result, nullptr);
        if (!result.count) return;
    }
    lrc_score_host::insertArray(reinterpret_cast<void**>(&result.characters), &result.capacity,
        &result.count, result.allocator, result.count - 1,
        second.count > 0 ? second.count - 1 : 0, 1, second.characters, 8);
}
void formatLabelString(NativeScoreString& result, const char* format, const char* key) {
    auto* allocator = result.allocator;
    auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
    const auto bytes = allocator->methods->blockSize(allocator, storage); //also NULL
    if (!storage) return;
    result.capacity = static_cast<std::int32_t>(bytes);
    result.count = 1;
    result.characters = storage;
    *storage = 0;
    const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(key));
    lrc_score_host::formatString(&result, 0x80, format, &argument);
}
void readRangeLabels(LocalString& first, LocalString& last,
                     const foundation::DataBlock& block, const char* key) {
    if (key) {
        LocalString defaultFirst;
        formatLabelString(defaultFirst.value, "%s_start", key);
        LocalString defaultLast; //capture009b6a34 after formatting the first string
        formatLabelString(defaultLast.value, "%s_end", key);
        AssignActorString(first.value, block.GetStr("key_start", ActorStringText(defaultFirst.value)));
        AssignActorString(last.value, block.GetStr("key_end", ActorStringText(defaultLast.value)));
    } else {
        AssignActorString(first.value, block.GetStr("key_start", "_undefined_"));
        AssignActorString(last.value, block.GetStr("key_end", "_undefined_"));
    }
}
void readTimer(LocalString& timer, const foundation::DataBlock& block, const char* name,
               bool ownByDefault) {
    if (!block.GetBool("own_timer", ownByDefault)) {
        AssignActorString(timer.value, block.GetStr("timer", "::GlobalTime"));
        return;
    }
    LocalString first;
    if (name) AssignActorString(first.value, name); //NULL leaves the native count0 string
    LocalString suffix;
    AssignActorString(suffix.value, "::timer"); //009e33ec
    LocalString result;
    concatenateStrings(result.value, first.value, suffix.value);
    AssignActorString(timer.value, ActorStringText(result.value));
}

void __fastcall destroyLeaf(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    DestroyNativeActorBlendLeaf(reinterpret_cast<NativeActorBlendLeaf*>(object), flags);
}
void __fastcall destroyAbstractLeaf(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    DestroyNativeActorLinearController(object, flags); //actual shared005a3b68
}
void __fastcall clearLeaf(NativeActorReferenceObject* object, void*) {
    ClearNativeActorLeafResource(*reinterpret_cast<NativeActorBlendLeaf*>(object));
}
void __fastcall nodeTrace(NativeActorReferenceObject* node, void*) { node->flags |= 1u; }
void __fastcall nodeUntrace(NativeActorReferenceObject* node, void*) { node->flags &= ~1u; }
const char* __fastcall nodeName(NativeActorReferenceObject*, void*) { return objectName; }
const char* __fastcall leafKind(NativeActorReferenceObject*, void*) { return leafName; }
std::uint8_t __fastcall leafClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.leaf || id == c.blendNode; //005a49fc
}
std::uint8_t __fastcall continuousClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.continuous || id == c.leaf || id == c.blendNode; //005a4c4c
}
std::uint8_t __fastcall singleClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.single || id == c.leaf || id == c.blendNode; //005a4ca0
}
std::uint8_t __fastcall stillClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.still || id == c.leaf || id == c.blendNode; //005a4d00
}
std::uint8_t __fastcall parametricClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.parametric || id == c.leaf || id == c.blendNode; //005a4d60
}
std::uint32_t __fastcall nodeQuery(NativeActorAnimationNode*, void*, std::uint32_t) { return 0; }
void __fastcall nodeInitialize(NativeActorAnimationNode*, void*, NativeActorAnimationState*) {}
std::uint8_t __fastcall nodeContains(NativeActorAnimationNode* a, void*, NativeActorAnimationState*,
                                   NativeActorAnimationNode* b) { return a == b; }
float __fastcall nodeDuration(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 1.0f; }
float __fastcall timedDuration(NativeActorAnimationNode* node, void*, NativeActorAnimationState*) {
    return reinterpret_cast<NativeActorTimedLeaf*>(node)->seconds; //005a4c44
}
float __fastcall nodeZero(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 0.0f; }
double __fastcall phaseZero(NativeActorReferenceObject*, void*) { return 0.0f; }
void __fastcall nodeTime(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) {}
float __fastcall nodeSync(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float time) { return time; }
void __fastcall nodeResume(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::uint8_t) {}
std::uint8_t __fastcall nodeTag(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::int32_t) { return 0; }

using Node = NativeActorAnimationNode;
using State = NativeActorAnimationState;
using Timed = NativeActorTimedLeaf;
using Parametric = NativeActorParametricLeaf;
constexpr int stopped = 1;

void __fastcall timedReset(Node* node, void*, State* state, float offset) {
    auto& clip = *reinterpret_cast<Timed*>(node);
    state->methods->setFloat(state, clip.parameter, clip.synchronizationTime + offset);
}
void __fastcall singleReset(Node* node, void*, State* state, float offset) {
    timedReset(node, nullptr, state, offset);
    state->methods->setFlags(state, reinterpret_cast<Timed*>(node)->parameter, 0, stopped);
}
void resume(Timed& clip, State* state, bool rewind, bool single) {
    state->methods->setFlags(state, clip.parameter, 0, stopped);
    if (rewind && (single || clip.rewindOnResume))
        state->methods->setFloat(state, clip.parameter, clip.synchronizationTime);
}
void __fastcall singleResume(Node* node, void*, State* state, std::uint8_t rewind) {
    resume(*reinterpret_cast<Timed*>(node), state, rewind != 0, true);
}
void __fastcall timedResume(Node* node, void*, State* state, std::uint8_t rewind) {
    resume(*reinterpret_cast<Timed*>(node), state, rewind != 0, false);
}
void __fastcall timedInitialize(Node* node, void*, State* state) {
    auto& clip = *reinterpret_cast<Timed*>(node);
    const int scale = clip.leaf.timeScaleParameter;
    state->methods->bindTimeScale(state, clip.parameter, scale > 0 ? scale : 0);
    if (scale > 0) state->methods->setFloat(state, clip.leaf.timeScaleParameter, 1.f);
}

// Signed remainders preserve backwards playback. Avoid both invalid integer
// divisions for a malformed span or an out-of-range time.
int cycleTick(const Timed& clip, double time) {
    if (clip.tickSpan >= -1 && clip.tickSpan <= 1) return 0;
    return lrc::TruncateToInt(time * clip.rate) % clip.tickSpan;
}
float __fastcall timedTimeToSync(Node* node, void*, State* state, float offset) {
    const auto& clip = *reinterpret_cast<const Timed*>(node);
    if (!clip.tickSpan || !clip.rate || std::isnan(clip.rate)) return 0;
    const auto when = double(state->methods->getFloat(state, clip.parameter)) + offset;
    const auto current = addWord(clip.firstTick, cycleTick(clip, when));
    const auto target = addWord(clip.firstTick, cycleTick(clip, clip.synchronizationTime));
    auto ticks = subtractWord(target, current);
    if (current > target) ticks = addWord(ticks, clip.tickSpan);
    return float(double(ticks) / clip.rate + offset);
}
void __fastcall timedSetNormalized(Node* node, void*, State* state, float phase) {
    const auto& clip = *reinterpret_cast<const Timed*>(node);
    if (clip.parameter == -1 || clip.leaf.weightSlot == -1 || !clip.rate) return;
    state->methods->setFloat(state, clip.parameter, float(double(clip.tickSpan) * phase / clip.rate));
}
float __fastcall timedNormalized(Node* node, void*, State* state) {
    const auto& clip = *reinterpret_cast<const Timed*>(node);
    if (clip.parameter == -1 || clip.leaf.weightSlot == -1 || !clip.tickSpan) return 0;
    const auto offset = cycleTick(clip, state->methods->getFloat(state, clip.parameter));
    return float(double(offset) / clip.tickSpan);
}
double __fastcall timedPhase(NativeActorReferenceObject* object, void*) {
    const auto& clip = *reinterpret_cast<const Timed*>(object);
    return clip.tickSpan ? double(subtractWord(clip.leaf.currentTick, clip.firstTick)) / clip.tickSpan : 0;
}

// Entries for one tag are adjacent. Some states implement getFloat via a
// callback, so sample the time only after finding a matching tag.
template<class Clip, class Sample>
bool hasTag(const Clip& clip, int tag, Sample sample) {
    if (clip.parameter == -1 || clip.leaf.weightSlot == -1 || tag < 0) return false;
    const auto& tags = clip.leaf.tags;
    int i = 0;
    while (i < tags.count && tags.entries[i].tag != tag) ++i;
    if (i == tags.count) return false;
    const int tick = sample();
    for (; i < tags.count && tags.entries[i].tag == tag; ++i) {
        const auto& span = tags.entries[i];
        if (tick >= span.first && tick <= span.last) return true;
    }
    return false;
}
std::uint8_t __fastcall timedHasTag(Node* node, void*, State* state, int tag) {
    const auto& clip = *reinterpret_cast<const Timed*>(node);
    return hasTag(clip, tag, [&] {
        const auto t = state->methods->getFloat(state, clip.parameter);
        return addWord(clip.firstTick, cycleTick(clip, t));
    });
}
int parameterTick(const Parametric& clip, double phase) {
    return lrc::TruncateToInt(clip.firstTick + phase * clip.tickSpan);
}
std::uint8_t __fastcall parametricHasTag(Node* node, void*, State* state, int tag) {
    const auto& clip = *reinterpret_cast<const Parametric*>(node);
    return hasTag(clip, tag, [&] {
        // Tags use the raw parameter and do not loop or apply the playback transform.
        const auto t = state->methods->getFloat(state, clip.parameter);
        double value = double(t) - clip.parameterStart;
        if (value < 0) value = 0;
        else if (!(clip.parameterSpan >= value)) value = clip.parameterSpan;
        return clip.parameterSpan ? parameterTick(clip, value / clip.parameterSpan) : clip.firstTick;
    });
}

double endTime(const Timed& clip) {
    return clip.rate ? leafEndCorrection / std::abs(double(clip.rate)) + clip.seconds : clip.seconds;
}
void __fastcall continuousEvaluate(Node* node, void*, State* state, float weight, NativeActorBlendContext* context) {
    auto& clip = *reinterpret_cast<Timed*>(node);
    if (clip.parameter == -1 || clip.leaf.weightSlot == -1) return;
    float t = state->methods->getFloat(state, clip.parameter);
    if (clip.endNotification && !state->methods->maskedFlags(state, clip.parameter, stopped) &&
        t > endTime(clip)) {
        state->methods->event(state, 0x100001, node, 0, 0);
        t -= clip.seconds;
        state->methods->setFloat(state, clip.parameter, t);
    }
    clip.leaf.currentTick = addWord(clip.firstTick, cycleTick(clip, t));
    if (!clip.leaf.additive) context[clip.leaf.weightSlot].weight += weight;
}
void __fastcall singleEvaluate(Node* node, void*, State* state, float weight, NativeActorBlendContext* context) {
    auto& clip = *reinterpret_cast<Timed*>(node);
    if (clip.parameter == -1) return;
    const float t = state->methods->getFloat(state, clip.parameter);
    if (t > endTime(clip) && !state->methods->maskedFlags(state, clip.parameter, stopped)) {
        const auto setStopped = [&](int value) {
            state->methods->setFlags(state, clip.parameter, value, stopped);
        };
        setStopped(stopped);
        state->methods->setFloat(state, clip.parameter, float(endTime(clip)));
        switch (state->methods->event(state, 0x100000, node, 0, 0)) {
        case 1:
            state->methods->setFloat(state, clip.parameter, t - clip.seconds);
            setStopped(0);
            break;
        case 2:
            state->methods->setFloat(state, clip.parameter, float(endTime(clip)));
            setStopped(stopped);
            break;
        case 3:
            setStopped(0);
            break;
        }
    }
    continuousEvaluate(node, nullptr, state, weight, context);
}
void __fastcall stillEvaluate(Node* node, void*, State*, float weight, NativeActorBlendContext* context) {
    const int slot = reinterpret_cast<NativeActorBlendLeaf*>(node)->weightSlot;
    if (slot != -1) context[slot].weight += weight;
}
void __fastcall parametricEvaluate(Node* node, void*, State* state, float weight, NativeActorBlendContext* context) {
    auto& clip = *reinterpret_cast<Parametric*>(node);
    if (clip.parameter == -1 || clip.leaf.weightSlot == -1) return;
    const double input = state->methods->getFloat(state, clip.parameter);
    const auto value = input * clip.multiplier + clip.offset - clip.parameterStart;
    double phase = clip.parameterSpan ? value / clip.parameterSpan : 0;
    if (clip.looping) phase -= std::floor(phase);
    else if (phase < 0) phase = 0;
    else if (!(phase <= 1)) phase = 1;
    clip.leaf.currentTick = parameterTick(clip, phase);
    context[clip.leaf.weightSlot].weight += weight;
}

NativeActorAnimationLeafMethods baseLeafMethods() {
    NativeActorAnimationLeafMethods m{};
    m.node.reference = {
        reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&destroyAbstractLeaf),
        {reinterpret_cast<std::uintptr_t>(&clearLeaf), reinterpret_cast<std::uintptr_t>(&nodeTrace),
         reinterpret_cast<std::uintptr_t>(&nodeUntrace)},
        reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&leafClass),
        reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&nodeName)
    };
    m.node.query18 = reinterpret_cast<decltype(m.node.query18)>(&nodeQuery);
    m.node.evaluate = reinterpret_cast<decltype(m.node.evaluate)>(&_purecall);
    m.node.initialize = reinterpret_cast<decltype(m.node.initialize)>(&_purecall);
    m.node.contains = reinterpret_cast<decltype(m.node.contains)>(&nodeContains);
    m.node.duration = reinterpret_cast<decltype(m.node.duration)>(&nodeDuration);
    m.node.setNormalizedTime = reinterpret_cast<decltype(m.node.setNormalizedTime)>(&nodeTime);
    m.node.normalizedTime = reinterpret_cast<decltype(m.node.normalizedTime)>(&nodeZero);
    m.node.resetTime = reinterpret_cast<decltype(m.node.resetTime)>(&nodeTime);
    m.node.timeToSync = reinterpret_cast<decltype(m.node.timeToSync)>(&nodeSync);
    m.node.resume = reinterpret_cast<decltype(m.node.resume)>(&nodeResume);
    m.node.hasTag = reinterpret_cast<decltype(m.node.hasTag)>(&nodeTag);
    m.leafKind = reinterpret_cast<decltype(m.leafKind)>(&leafKind);
    m.currentPhase = reinterpret_cast<decltype(m.currentPhase)>(&phaseZero);
    return m;
}
NativeActorAnimationLeafMethods timedLeafMethods(bool single) {
    auto m = baseLeafMethods();
    m.node.reference.destroy = reinterpret_cast<decltype(m.node.reference.destroy)>(&destroyLeaf);
    m.node.reference.isClass = reinterpret_cast<decltype(m.node.reference.isClass)>(single ? &singleClass : &continuousClass);
    m.node.evaluate = reinterpret_cast<decltype(m.node.evaluate)>(single ? &singleEvaluate : &continuousEvaluate);
    m.node.initialize = reinterpret_cast<decltype(m.node.initialize)>(&timedInitialize);
    m.node.duration = reinterpret_cast<decltype(m.node.duration)>(&timedDuration);
    m.node.setNormalizedTime = reinterpret_cast<decltype(m.node.setNormalizedTime)>(&timedSetNormalized);
    m.node.normalizedTime = reinterpret_cast<decltype(m.node.normalizedTime)>(&timedNormalized);
    m.node.resetTime = reinterpret_cast<decltype(m.node.resetTime)>(single ? &singleReset : &timedReset);
    m.node.timeToSync = reinterpret_cast<decltype(m.node.timeToSync)>(&timedTimeToSync);
    m.node.resume = reinterpret_cast<decltype(m.node.resume)>(single ? &singleResume : &timedResume);
    m.node.hasTag = reinterpret_cast<decltype(m.node.hasTag)>(&timedHasTag);
    m.currentPhase = reinterpret_cast<decltype(m.currentPhase)>(&timedPhase);
    return m;
}
NativeActorAnimationLeafMethods untimedLeafMethods(bool parametric) {
    auto m = baseLeafMethods();
    m.node.reference.destroy = reinterpret_cast<decltype(m.node.reference.destroy)>(&destroyLeaf);
    m.node.reference.isClass = reinterpret_cast<decltype(m.node.reference.isClass)>(parametric ? &parametricClass : &stillClass);
    m.node.evaluate = reinterpret_cast<decltype(m.node.evaluate)>(parametric ? &parametricEvaluate : &stillEvaluate);
    m.node.initialize = reinterpret_cast<decltype(m.node.initialize)>(&nodeInitialize);
    m.node.duration = reinterpret_cast<decltype(m.node.duration)>(&nodeZero);
    if (parametric) m.node.hasTag = reinterpret_cast<decltype(m.node.hasTag)>(&parametricHasTag);
    return m;
}
const NativeActorAnimationLeafMethods abstractLeafMethods = baseLeafMethods(); //009e1920
const NativeActorAnimationLeafMethods continuousMethods = timedLeafMethods(false); //009e1d40
const NativeActorAnimationLeafMethods singleMethods = timedLeafMethods(true); //009e1da0
const NativeActorAnimationLeafMethods stillMethods = untimedLeafMethods(false); //009e1e00
const NativeActorAnimationLeafMethods parametricMethods = untimedLeafMethods(true); //009e1e60

void constructLeaf(NativeActorBlendLeaf& leaf, NativeActorAnimationGraph& graph,
                   NativeActorAnimationResource* resource, std::int32_t initialTick) {
    ConstructActorReference(*reference(&leaf)); //00687ed4 registers the native object
    //The intermediate baseBlend table009e18c0 is replaced by009e1920 before
    //any resource AddRef callback; both contain the same DObject prefix.
    leaf.node.methods = &abstractLeafMethods.node;
    leaf.resource = resource;
    if (resource) AddActorReference(reference(resource));
    leaf.graph = &graph; //assigned only after the preceding AddRef
    leaf.playbackRate = 0.0f;
    leaf.currentTick = initialTick;
    leaf.timeScaleParameter = -1;
    leaf.disableOriginVelocity = leaf.additive = 0;
    leaf.addedMovement.x = leaf.addedMovement.y = leaf.addedMovement.z = 0.0f;
    leaf.tags.initialize(lrc_score_host::scoreAllocator);
    leaf.weightSlot = RegisterNativeActorLeafContext(*leaf.graph, &leaf);
}
void setTimeScale(NativeActorBlendLeaf& leaf, const char* name) {
    leaf.timeScaleParameter = name ? AddActorGraphParameter(*leaf.graph, name, 1) : -1; //005a4db4
}
float angleRadians(float angle) {
    return float(double(angle) * degreesPi / degreesHalfTurn);
}
NativeScoreVector movementVector(double distance, double horizontal, double vertical) {
    const double elevation = std::cos(vertical);
    return {float((std::cos(horizontal) * elevation) * distance),
            float(std::sin(vertical) * distance),
            float((std::sin(horizontal) * elevation) * distance)};
}
std::int32_t relativeTick(std::int32_t first, std::int32_t last, float alpha) {
    return lrc::TruncateToInt(last * double(alpha) + first * (1.0 - alpha));
}
struct ActorSortSpan {
    std::uint8_t* bytes;
    std::uint32_t stride;
    NativeActorSortCompare compare;
    std::uint8_t* At(std::int32_t index) const { return bytes + static_cast<std::uint32_t>(index) * stride; }
};
void swapActorSortBytes(ActorSortSpan* records, std::int32_t a, std::int32_t b) {
    if (a == b) return;
    auto* first = records->At(a);
    auto* last = records->At(b);
    for (std::uint32_t i = 0; i < records->stride; ++i) {
        const auto value = first[i]; first[i] = last[i]; last[i] = value;
    }
}

void shortSortActorRecords(ActorSortSpan* records, std::int32_t lo, std::int32_t hi) {
    //007c01a0: the maximum record is exchanged with hi, including equal keys.
    while (hi > lo) {
        auto maximum = lo;
        for (auto at = lo + 1; at <= hi; ++at)
            if (records->compare(records->At(at), records->At(maximum)) > 0) maximum = at;
        swapActorSortBytes(records, maximum, hi);
        --hi;
    }
}
void sortActorRecords(ActorSortSpan* records, std::uint32_t count) {
    //007c0210's old CRT qsort. EngineSortRecords00795360 and current CRT
    //qsort use other partitions and must not replace this equal-key order.
    if (count < 2) return;
    std::int32_t lows[30], highs[30], depth = 0;
    std::int32_t lo = 0, hi = static_cast<std::int32_t>(count - 1);
restart:
    while (static_cast<std::uint32_t>(hi - lo + 1) > 8u) {
        auto pivot = lo + ((hi - lo + 1) >> 1);
        if (records->compare(records->At(lo), records->At(pivot)) > 0) swapActorSortBytes(records, lo, pivot);
        if (records->compare(records->At(lo), records->At(hi)) > 0) swapActorSortBytes(records, lo, hi);
        if (records->compare(records->At(pivot), records->At(hi)) > 0) swapActorSortBytes(records, pivot, hi);
        auto left = lo, right = hi;
partition:
        if (left < pivot) {
            do {
                ++left;
                if (left >= pivot) goto scanAfterPivot;
            } while (records->compare(records->At(left), records->At(pivot)) <= 0);
            if (left >= pivot) goto scanAfterPivot;
        } else {
scanAfterPivot:
            do {
                ++left;
                if (left > hi) break;
            } while (records->compare(records->At(left), records->At(pivot)) <= 0);
        }
        do {
            --right;
            if (right <= pivot) break;
        } while (records->compare(records->At(right), records->At(pivot)) > 0);
        if (left <= right) {
            swapActorSortBytes(records, left, right);
            if (pivot == right) pivot = left;
            goto partition;
        }
        ++right;
        if (pivot < right) {
            do {
                --right;
                if (right <= pivot) goto scanBeforePivot;
            } while (records->compare(records->At(right), records->At(pivot)) == 0);
            if (right <= pivot) goto scanBeforePivot;
        } else {
scanBeforePivot:
            do {
                --right;
                if (right <= lo) break;
            } while (records->compare(records->At(right), records->At(pivot)) == 0);
        }
        if (right - lo >= hi - left) {
            if (lo < right) { lows[depth] = lo; highs[depth++] = right; }
            lo = left;
            if (hi <= left) goto pop;
        } else {
            if (left < hi) { lows[depth] = left; highs[depth++] = hi; }
            hi = right;
            if (right <= lo) goto pop;
        }
    }
    shortSortActorRecords(records, lo, hi);
pop:
    if (--depth < 0) return;
    lo = lows[depth]; hi = highs[depth];
    goto restart;
}
std::int32_t __cdecl compareTags(const void* a, const void* b) {
    return subtractWord(static_cast<const NativeActorLeafTag*>(a)->tag,
                        static_cast<const NativeActorLeafTag*>(b)->tag); //005a507c, wrapping SUB
}
void sortTags(NativeActorLeafTag* records, std::uint32_t count) {
    SortNativeActorRecords(records, count, sizeof(NativeActorLeafTag), &compareTags);
}

} //namespace

namespace lrc::game {
void SortNativeActorRecords(void* entries, std::uint32_t count, std::uint32_t stride,
                            NativeActorSortCompare compare) {
    ActorSortSpan span{static_cast<std::uint8_t*>(entries), stride, compare};
    sortActorRecords(&span, count);
}

std::int32_t RegisterNativeActorLeafContext(NativeActorAnimationGraph& graph, NativeActorBlendLeaf* leaf) {
    auto& table = graph.contextOwners;
    graph.contextFlag = 0;
    const auto capturedCount = table.count;
    auto* capturedEntries = table.entries;
    auto at = 0;
    for (; at < capturedCount; ++at) if (!capturedEntries[at]) break;
    auto* value = reference(leaf);
    if (at < capturedCount) {
        if (value) AddActorReference(value); //temporary Ptr
        auto* old = capturedEntries[at]; //captured table, read AFTER temporary AddRef
        capturedEntries[at] = value;
        if (value) AddActorReference(value); //stored Ptr
        if (old) ReleaseActorReference(old);
        if (value) ReleaseActorReference(value);
        return at;
    }
    const auto needed = addWord(capturedCount, 1);
    if (needed > table.capacity) {
        const auto requested = (addWord(needed, 15) / 16) * 16;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeActorReferenceObject**>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(requested) * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement); //also NULL
        if (!replacement) {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 4, &value, 16);
            if (at >= 0 && table.entries[at]) AddActorReference(table.entries[at]);
            return at;
        }
        table.capacity = static_cast<std::int32_t>(bytes >> 2);
        table.entries = replacement;
        at = table.count; //live count after allocator callbacks
    } else at = capturedCount;
    table.entries[at] = value;
    ++table.count;
    if (at >= 0 && table.entries[at]) AddActorReference(table.entries[at]);
    return at;
}
void RemoveNativeActorLeafContext(NativeActorAnimationGraph& graph, std::int32_t id,
                                  NativeActorBlendLeaf* leaf) {
    auto& table = graph.contextOwners;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    if (id < 0 || id >= table.count) {
        diagnostics.SetContext(graphSource, 0xba);
        diagnostics.FatalImmediate("invalid id=%d, n=%p (bnl.count=%d)", id, leaf, table.count);
        return; //native return if the diagnostic callback returns
    }
    auto* entries = table.entries;
    auto* old = entries[id];
    if (old && old != reference(leaf)) {
        diagnostics.SetContext(graphSource, 0xbe);
        diagnostics.FatalImmediate("invalid id=%d, n=%p (bnl[%d]=%p)", id, leaf, id, table.entries[id]);
        return;
    }
    entries[id] = nullptr; //clear BEFORE Release; contextFlag is not changed here
    if (old) ReleaseActorReference(old);
}
void ClearNativeActorLeafResource(NativeActorBlendLeaf& leaf) {
    if (!leaf.resource) return; //005a478c
    auto* old = leaf.resource;
    leaf.resource = nullptr;
    ReleaseActorReference(reference(old));
}
void DestroyNativeActorBlendLeaf(NativeActorBlendLeaf* leaf, std::uint32_t flags) {
    leaf->node.methods = &abstractLeafMethods.node; //005a46e2 before callbacks
    ClearNativeActorLeafResource(*leaf);
    if (leaf->weightSlot != -1) {
        RemoveNativeActorLeafContext(*leaf->graph, leaf->weightSlot, leaf);
        leaf->weightSlot = -1; //after RemoveContext
    }
    if (leaf->tags.entries) leaf->tags.allocator->methods->release(leaf->tags.allocator, leaf->tags.entries);
    auto* old = leaf->resource; //a tags free callback can have repopulated this field
    leaf->resource = nullptr;
    if (old) ReleaseActorReference(reference(old));
    DestroyActorReference(*reference(leaf));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(leaf);
}
NativeActorTimedLeaf* ConstructNativeActorContinuousLeaf(NativeActorTimedLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, const char* timer) {
    constructLeaf(value->leaf, graph, resource, 0); //005a88f8
    value->leaf.node.methods = &continuousMethods.node;
    value->parameter = AddActorGraphParameter(graph, timer, 3);
    value->firstTick = 0; value->tickSpan = 1;
    value->rate = value->synchronizationTime = value->seconds = 0.0f;
    value->endNotification = value->rewindOnResume = 0;
    return value;
}
NativeActorTimedLeaf* ConstructNativeActorSingleLeaf(NativeActorTimedLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, const char* timer) {
    ConstructNativeActorContinuousLeaf(value, graph, resource, timer);
    value->leaf.node.methods = &singleMethods.node; //005a88d0, only after full continuous ctor
    return value;
}
NativeActorBlendLeaf* ConstructNativeActorStillLeaf(NativeActorBlendLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, std::int32_t tick) {
    constructLeaf(*value, graph, resource, tick); //005a8cf8 registers with abstract table
    value->node.methods = &stillMethods.node; //005a8cd4 wrapper installs derived table last
    return value;
}
NativeActorParametricLeaf* ConstructNativeActorParametricLeaf(NativeActorParametricLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, const char* parameter) {
    constructLeaf(value->leaf, graph, resource, 0); //005a8e00
    value->leaf.node.methods = &parametricMethods.node;
    value->looping = 0; //before parameter registration
    value->parameter = AddActorGraphParameter(graph, parameter, 1);
    value->multiplier = 1.0f; value->offset = 0.0f;
    value->parameterStart = 0.0f; value->parameterSpan = 1.0f;
    value->firstTick = 0; value->tickSpan = 1;
    return value;
}

void SetNativeActorTimedLeafRange(NativeActorTimedLeaf& leaf, std::int32_t first,
                                 std::int32_t last, float seconds) {
    //005a87e4: JC includes NaN, and the native diagnostic uses shutdown1.
    if (!(seconds >= minimumAnimationSeconds)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(blendSource, 0xc4);
        diagnostics.FatalWithShutdown("incorrect anim time=%.5f", static_cast<double>(seconds));
    }
    leaf.seconds = seconds;
    leaf.firstTick = first;
    const auto difference = subtractWord(last, first);
    leaf.tickSpan = addWord(difference, difference > 0 ? 1 : -1);
    leaf.rate = float(double(leaf.tickSpan) / seconds);
    leaf.leaf.currentTick = first;
    leaf.leaf.playbackRate = leaf.rate;
}
void SetNativeActorTimedLeafRange(NativeActorTimedLeaf& leaf, const char* first,
                                 const char* last, float seconds) {
    if (!leaf.leaf.resource) return; //005a87a4
    const auto start = FindNativeActorAnimationLabel(*leaf.leaf.resource, first, 1);
    const auto end = FindNativeActorAnimationLabel(*leaf.leaf.resource, last, 1); //live resource after callback
    SetNativeActorTimedLeafRange(leaf, start, end, seconds);
}
void SetNativeActorTimedLeafSync(NativeActorTimedLeaf& leaf, const char* name) {
    if (!leaf.leaf.resource) return; //005a8860
    const auto tick = FindNativeActorAnimationLabel(*leaf.leaf.resource, name, 1);
    leaf.synchronizationTime = std::abs(leaf.rate) >= minimumSynchronizationRate
        ? float(double(subtractWord(tick, leaf.firstTick)) / leaf.rate) : 0.f;
}
void SetNativeActorParametricLeafRange(NativeActorParametricLeaf& leaf, std::int32_t first,
    std::int32_t last, float parameterStart, float parameterEnd) {
    leaf.firstTick = first; //005a9178
    const auto difference = subtractWord(last, first);
    leaf.tickSpan = addWord(difference, difference > 0 ? 1 : -1);
    leaf.parameterStart = parameterStart;
    leaf.parameterSpan = parameterEnd - parameterStart;
}
void SetNativeActorParametricLeafRange(NativeActorParametricLeaf& leaf, const char* first,
    const char* last, float parameterStart, float parameterEnd) {
    if (!leaf.leaf.resource) return; //005a9134
    const auto start = FindNativeActorAnimationLabel(*leaf.leaf.resource, first, 1);
    const auto end = FindNativeActorAnimationLabel(*leaf.leaf.resource, last, 1);
    SetNativeActorParametricLeafRange(leaf, start, end, parameterStart, parameterEnd);
}
void SetNativeActorLeafTags(NativeActorBlendLeaf& leaf, const foundation::DataBlock* block) {
    //005a4ddc, free then reset (the release callback sees the old table).
    if (leaf.tags.entries) leaf.tags.allocator->methods->release(leaf.tags.allocator, leaf.tags.entries);
    leaf.tags.entries = nullptr;
    leaf.tags.count = leaf.tags.capacity = 0;
    if (!block) return;
    std::int32_t namedCount = 0;
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* child = block->GetBlock(at);
        if (!child) continue;
        const auto* name = child->BlockName();
        if (!name) continue;
        AddNativeGameName(leaf.graph->nodeNames, name);
        ++namedCount; //even when AddName returns-1
    }
    if (leaf.tags.capacity < namedCount) {
        auto* allocator = leaf.tags.allocator;
        auto* entries = static_cast<NativeActorLeafTag*>(allocator->methods->reallocate(
            allocator, leaf.tags.entries, static_cast<std::uint32_t>(namedCount) * 12u));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (entries) {
            leaf.tags.count = namedCount;
            leaf.tags.capacity = static_cast<std::int32_t>(bytes / 12u);
            leaf.tags.entries = entries;
        }
    } else leaf.tags.count = namedCount;
    std::int32_t filled = 0;
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* child = block->GetBlock(at); //second pass has no null-child guard in native
        const auto* name = child->BlockName();
        const auto* firstName = child->GetStr("start", nullptr);
        const auto* lastName = child->GetStr("end", nullptr);
        if (!name || !firstName || !lastName) continue;
        const auto tag = FindNativeGameName(leaf.graph->nodeNames, name);
        if (tag == -1) continue;
        leaf.tags.entries[filled].tag = tag; //before either required label lookup
        const auto first = FindNativeActorAnimationLabel(*leaf.resource, firstName, 1);
        const auto last = FindNativeActorAnimationLabel(*leaf.resource, lastName, 1);
        const auto relativeFirst = child->GetReal("relative_start", 0.0f);
        auto* targetFirst = leaf.tags.entries + filled; //reload after the getter
        targetFirst->first = relativeTick(first, last, relativeFirst);
        const auto relativeLast = child->GetReal("relative_end", 1.0f);
        auto* targetLast = leaf.tags.entries + filled;
        targetLast->last = relativeTick(first, last, relativeLast);
        ++filled;
    }
    //The original count is namedCount rather than filled. Skipped child rows
    //remain uninitialized, and old CRT qsort includes them. Do not zero them.
    sortTags(leaf.tags.entries, static_cast<std::uint32_t>(leaf.tags.count));
}
void ConfigureNativeActorLeafMovement(NativeActorBlendLeaf& leaf,
                                      const foundation::DataBlock& block) {
    leaf.disableOriginVelocity = block.GetBool("disable_origin_vel", 0); //005b3c40
    const auto horizontal = angleRadians(block.GetReal("addMoveDirH", 0.0f));
    const auto vertical = angleRadians(block.GetReal("addMoveDirV", 0.0f));
    const auto distance = block.GetReal("addMoveDist", 0.0f);
    if (distance != 0 && !std::isnan(distance))
        leaf.addedMovement = movementVector(distance, horizontal, vertical);
}
void ConfigureNativeActorTimedLeaf(NativeActorTimedLeaf& leaf,
                                   const foundation::DataBlock& block) {
    leaf.leaf.disableOriginVelocity = block.GetBool("disable_origin_vel", 0); //005b4378
    const auto* name = block.GetStr("name", nullptr);
    const auto* key = block.GetStr("key", name);
    LocalString first(true);
    LocalString last(true);
    readRangeLabels(first, last, block, key);
    const auto start = block.GetInt("start", -1);
    const auto end = block.GetInt("end", -1);
    const auto seconds = block.GetReal("time", 1.0f); //captured float32 before callbacks
    if (start < 0 || end < 0) {
        SetNativeActorTimedLeafRange(leaf, ActorStringText(first.value), ActorStringText(last.value), seconds);
        SetNativeActorTimedLeafSync(leaf, block.GetStr("sync_time", ActorStringText(first.value)));
    } else SetNativeActorTimedLeafRange(leaf, start, end, seconds);
    const auto labelsId = block.FindName("labels");
    SetNativeActorLeafTags(leaf.leaf, block.FindNextBlock(labelsId, -1)); //-1 also matches unnamed children
    leaf.leaf.additive = block.GetBool("additive", 0);
    if (seconds > 0.0f) { //005b4881 JBE, NaN skips this branch
        const auto horizontal = angleRadians(block.GetReal("addMoveDirH", 0.0f));
        const auto vertical = angleRadians(block.GetReal("addMoveDirV", 0.0f));
        const auto distance = block.GetReal("addMoveDist", 0.0f);
        leaf.leaf.addedMovement = movementVector(double(distance) / seconds, horizontal, vertical);
    }
}
void CreateNativeActorStillLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                               NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b3d24
    const auto* key = block.GetStr("key", name);
    auto tick = block.GetInt("start", -1);
    if (tick < 0) tick = FindNativeActorAnimationLabel(*resource, key, 1); //native resource has no null guard
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorBlendLeaf*>(memory->methods->allocate(memory, 0x44));
    if (leaf) ConstructNativeActorStillLeaf(leaf, graph, resource, tick);
    ConfigureNativeActorLeafMovement(*leaf, block); //native OOM path also dereferences NULL
    if (name) RegisterNativeActorGraphNode(graph, &leaf->node, name);
}
void CreateNativeActorSingleLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                                NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b3e3c
    LocalString timer(true);
    readTimer(timer, block, name, true);
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorTimedLeaf*>(memory->methods->allocate(memory, 0x60));
    if (leaf) ConstructNativeActorSingleLeaf(leaf, graph, resource, ActorStringText(timer.value));
    ConfigureNativeActorTimedLeaf(*leaf, block);
    if (name) RegisterNativeActorGraphNode(graph, &leaf->leaf.node, name);
}
void CreateNativeActorContinuousLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                                    NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b4dc4
    LocalString timer(true);
    readTimer(timer, block, name, false);
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorTimedLeaf*>(memory->methods->allocate(memory, 0x60));
    if (leaf) ConstructNativeActorContinuousLeaf(leaf, graph, resource, ActorStringText(timer.value));
    ConfigureNativeActorTimedLeaf(*leaf, block);
    leaf->endNotification = block.GetBool("eoa_irq", 0); //005a88b8
    leaf->rewindOnResume = block.GetBool("rewind", 1); //005a88c4
    setTimeScale(leaf->leaf, block.GetStr("timeScaleParam", nullptr));
    if (name) RegisterNativeActorGraphNode(graph, &leaf->leaf.node, name);
}
void CreateNativeActorParametricLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                                    NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b3240
    const auto* key = block.GetStr("key", name);
    const auto* parameter = block.GetStr("varname", nullptr);
    if (!parameter) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(graphSource, 0x364);
        diagnostics.FatalImmediate("not found 'varname' param");
        return;
    }
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorParametricLeaf*>(memory->methods->allocate(memory, 0x64));
    if (leaf) ConstructNativeActorParametricLeaf(leaf, graph, resource, parameter);
    LocalString first(true);
    LocalString last(true);
    readRangeLabels(first, last, block, key);
    const auto parameterStart = block.GetReal("p_start", 0.0f);
    const auto parameterEnd = block.GetReal("p_end", 1.0f);
    SetNativeActorParametricLeafRange(*leaf, ActorStringText(first.value), ActorStringText(last.value),
                                    parameterStart, parameterEnd);
    leaf->looping = block.GetBool("looping", 0); //005a91c0
    ConfigureNativeActorLeafMovement(leaf->leaf, block);
    const auto multiplier = block.GetReal("mulk", 1.0f);
    const auto offset = block.GetReal("addk", 0.0f);
    leaf->multiplier = multiplier; leaf->offset = offset; //005a91ac stores raw float32 words
    if (name) RegisterNativeActorGraphNode(graph, &leaf->leaf.node, name);
}
} //namespace lrc::game
