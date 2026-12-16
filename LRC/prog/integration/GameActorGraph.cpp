#include "GameActorGraph.h"
#include "GameActorPostBlend.h"
#include "GameFoundationBridge.h"
#include "recovery/foundation_sort.h"
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc::game;
GameActorGraphServices* activeActorGraph;
constexpr char graphSource[] = "../..\\prog/engine/anim_v20\\anim_graph.cpp"; //009e2ef8
constexpr char objectName[] = "DObject"; //009f8ddc

template<class T> NativeActorReferenceObject* reference(T* value) noexcept {
    return reinterpret_cast<NativeActorReferenceObject*>(value);
}
void retainedAssign(NativeActorAnimationNode*& destination, NativeActorAnimationNode* value) {
    //005afb9c/005b5348: temporary Ptr, stored Ptr, old Ptr, temporary Ptr.
    if (value) AddActorReference(reference(value));
    auto* old = destination;
    destination = value;
    if (value) AddActorReference(reference(value));
    if (old) ReleaseActorReference(reference(old));
    if (value) ReleaseActorReference(reference(value));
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
template<class T> struct LocalTable {
    ScoreNativeTable<T> value;
    explicit LocalTable(NativeScoreAllocator* allocator) { value.initialize(allocator); }
    ~LocalTable() { ClearBuffer(); }
    void ClearBuffer() {
        if (value.entries) value.allocator->methods->release(value.allocator, value.entries);
        value.entries = nullptr;
        value.count = value.capacity = 0;
    }
    LocalTable(const LocalTable&) = delete;
};
template<class T> std::int32_t appendRecord(ScoreNativeTable<T>& table, const T& value, std::int32_t growth) {
    const auto needed = table.count + 1;
    if (needed > table.capacity) {
        const auto requested = ((table.count + growth) / growth) * growth;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<T*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(requested * sizeof(T))));
        const auto bytes = allocator->methods->blockSize(allocator, replacement); //also NULL
        if (!replacement) {
            return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, sizeof(T), &value, growth);
        }
        table.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
        table.entries = replacement;
    }
    const auto at = table.count; //reload count after the allocator calls
    std::memcpy(table.entries + at, &value, sizeof(T)); //native trivial records/padding
    ++table.count;
    return at;
}
void pushFormattedContext(const char* format, std::int32_t argument) {
    //The String's captured009b6a34 allocator remains its destructor allocator.
    //It is destroyed BEFORE entering the factory, after PushContext copies it.
    LocalString text;
    auto* allocator = text.value.allocator;
    auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
    const auto bytes = allocator->methods->blockSize(allocator, storage);
    if (storage) {
        text.value.capacity = static_cast<std::int32_t>(bytes);
        text.value.count = 1;
        text.value.characters = storage;
        *storage = 0;
        lrc_score_host::formatString(&text.value, 0x100, format, &argument);
    }
    GameFoundationBridge::Required().Diagnostics().PushContext(ActorStringText(text.value));
}
void pushNamedContext(const char* format, const char* name) {
    pushFormattedContext(format, static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name)));
}
void concatenateStrings(NativeScoreString& result, const NativeScoreString& first,
                        const NativeScoreString& second) {
    //00795cc4: copy construction captures first.allocator, allocate(count),
    //then insert(second.count-1 bytes) BEFORE the first terminator, growth8.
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
    const auto inserted = second.count > 0 ? second.count - 1 : 0;
    lrc_score_host::insertArray(reinterpret_cast<void**>(&result.characters), &result.capacity,
        &result.count, result.allocator, result.count - 1, inserted, 1, second.characters, 8);
}
void resolveRelativeFilename(NativeScoreString& filename, const char* directory) {
    if (std::strncmp(ActorStringText(filename), "./", 2) != 0) return;
    LocalString first, second, result;
    if (directory) AssignActorString(first.value, directory); //NULL retains count0
    AssignActorString(second.value, filename.characters + 2);
    concatenateStrings(result.value, first.value, second.value);
    AssignActorString(filename, ActorStringText(result.value)); //no inserted separator
}
void graphFatal(std::int32_t line, const char* message) {
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(graphSource, line);
    diagnostics.FatalImmediate(message);
}

//Common entries are the actual constant/no-op functions present in the PE.
//They are not substitutes for unknown node-owner methods.
void __fastcall destroySimpleNode(NativeActorReferenceObject* node, void*, std::uint32_t flags) {
    DestroyActorReference(*node); //005a3d6c/005a3dd8/005a9b1c
    if (flags & 1u) lrc_score_host::releaseAnyMemory(node);
}
std::uint32_t __fastcall nodeZero(NativeActorReferenceObject*, void*) { return 0; } //00453994
void __fastcall nodeTrace(NativeActorReferenceObject* node, void*) { node->flags |= 1u; } //006881e0
void __fastcall nodeUntrace(NativeActorReferenceObject* node, void*) { node->flags &= ~1u; } //00688280
const char* __fastcall nodeName(NativeActorReferenceObject*, void*) { return objectName; } //00688220
std::uint8_t __fastcall sequenceClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& classes = GameActorGraphServices::Required().classes;
    return id == classes.sequence || id == classes.blendNode; //005a4a6c
}
std::uint8_t __fastcall fifoClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& classes = GameActorGraphServices::Required().classes;
    return id == classes.fifo || id == classes.blendNode; //005a4aa4
}
std::uint8_t __fastcall nullClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& classes = GameActorGraphServices::Required().classes;
    return id == classes.nullNode || id == classes.nullBase; //005a9bbc
}
std::uint32_t __fastcall nodeQuery(NativeActorAnimationNode*, void*, std::uint32_t) { return 0; } //0048fda8 RET4
void __fastcall nullEvaluate(NativeActorAnimationNode*, void*, NativeActorAnimationState*,
                            float, NativeActorBlendContext*) {} //004010c0 RET0c
void __fastcall nodeInitialize(NativeActorAnimationNode*, void*, NativeActorAnimationState*) {} //004010c4 RET4
std::uint8_t __fastcall nodeContains(NativeActorAnimationNode* node, void*, NativeActorAnimationState*,
                                   NativeActorAnimationNode* other) { return node == other; } //005a4990
float __fastcall nodeDuration(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 1.0f; } //005a49a0
void __fastcall nodeTime(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) {} //0070310c RET8
float __fastcall nodeNormalizedTime(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 0.0f; } //005a49ac
float __fastcall nodeSyncTime(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float time) { return time; } //005a49b8
void __fastcall nodeResume(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::uint8_t) {} //0070310c RET8
std::uint8_t __fastcall nodeTag(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::int32_t) { return 0; } //0049627c

void blendWeights(float now, float start, float duration, float weight, float* phase, float* first) {
    //FST phase preserves the extended result for (1-phase)*weight. The
    //second weight later uses the rounded float32 phase, after child callbacks.
    const float one = 1.0f;
    __asm {
        fld now
        fsub start
        fdiv duration
        mov eax, phase
        fst dword ptr [eax]
        fld one
        fsubrp st(1), st(0)
        fmul weight
        mov eax, first
        fstp dword ptr [eax]
    }
}
float secondWeight(float phase, float weight) {
    float result;
    __asm {
        fld phase
        fmul weight
        fstp result
    }
    return result;
}
void __fastcall sequenceEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                 float weight, NativeActorBlendContext* context) {
    //005a58c0: actual heap Sequence at State+34, not an STL/semantic snapshot.
    auto* controller = reinterpret_cast<NativeActorSequenceController*>(node);
    auto* sequence = state->methods->sequence(state, controller->sequenceParameter);
    const float now = state->methods->getFloat(state, controller->globalTimeParameter);
    LocalTable<NativeActorGraphWeightedNode> temporary(lrc_score_host::defaultAllocator);
    if (sequence->mode <= 2) {
        if (sequence->items.count > 0 && sequence->items.entries[0].node)
            appendRecord(temporary.value, NativeActorGraphWeightedNode{sequence->items.entries[0].node, weight}, 1);
    } else if (sequence->mode == 3) {
        float phase, firstWeight;
        blendWeights(now, sequence->blendStartTime, sequence->items.entries[1].overlap, weight,
                     &phase, &firstWeight);
        appendRecord(temporary.value, NativeActorGraphWeightedNode{sequence->items.entries[0].node, firstWeight}, 1);
        //The first realloc/blockSize calls may mutate the live Sequence.
        auto* next = sequence->items.entries[1].node;
        appendRecord(temporary.value, NativeActorGraphWeightedNode{next, secondWeight(phase, weight)}, 1);
    }
    for (std::int32_t at = 0; at < temporary.value.count; ++at) {
        auto entry = temporary.value.entries[at];
        entry.node->methods->evaluate(entry.node, state, entry.weight, context);
    }
}
void __fastcall fifoEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                             float weight, NativeActorBlendContext* context) {
    //005a6018: global-time read occurs even for mode0.
    auto* controller = reinterpret_cast<NativeActorSequenceController*>(node);
    auto* fifo = reinterpret_cast<NativeActorGraphInlineFifo*>(
        state->methods->inlineWords(state, controller->sequenceParameter));
    const float now = state->methods->getFloat(state, controller->globalTimeParameter);
    if (!fifo->mode) return;
    if (fifo->mode == 1) {
        auto* current = fifo->current;
        current->methods->evaluate(current, state, weight, context);
        return;
    }
    float phase, firstWeight;
    blendWeights(now, fifo->blendStart, fifo->duration, weight, &phase, &firstWeight);
    auto* current = fifo->current;
    current->methods->evaluate(current, state, firstWeight, context);
    if (fifo->mode > 1 && fifo->next) {
        auto* next = fifo->next; //reload after first child's evaluation
        next->methods->evaluate(next, state, secondWeight(phase, weight), context);
    }
}
void __fastcall fifoInitialize(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    auto* controller = reinterpret_cast<NativeActorSequenceController*>(node);
    auto* fifo = reinterpret_cast<NativeActorGraphInlineFifo*>(
        state->methods->inlineWords(state, controller->sequenceParameter));
    //005a60c8 does not release these pointers and does not write either duration.
    fifo->current = fifo->next = fifo->queued = nullptr;
    fifo->mode = 0;
    fifo->blendStart = 0.0f;
}
NativeActorAnimationNodeMethods simpleNodeMethods(
    std::uint8_t (__fastcall* isClass)(NativeActorReferenceObject*, void*, std::uint32_t),
    void (__fastcall* evaluate)(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float, NativeActorBlendContext*),
    void (__fastcall* initialize)(NativeActorAnimationNode*, void*, NativeActorAnimationState*)) {
    NativeActorAnimationNodeMethods methods{};
    methods.reference = {
        reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&destroySimpleNode),
        {reinterpret_cast<std::uintptr_t>(&nodeZero), reinterpret_cast<std::uintptr_t>(&nodeTrace),
         reinterpret_cast<std::uintptr_t>(&nodeUntrace)},
        reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(isClass),
        reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&nodeName)
    };
    methods.query18 = reinterpret_cast<decltype(methods.query18)>(&nodeQuery);
    methods.evaluate = reinterpret_cast<decltype(methods.evaluate)>(evaluate);
    methods.initialize = reinterpret_cast<decltype(methods.initialize)>(initialize);
    methods.contains = reinterpret_cast<decltype(methods.contains)>(&nodeContains);
    methods.duration = reinterpret_cast<decltype(methods.duration)>(&nodeDuration);
    methods.setNormalizedTime = reinterpret_cast<decltype(methods.setNormalizedTime)>(&nodeTime);
    methods.normalizedTime = reinterpret_cast<decltype(methods.normalizedTime)>(&nodeNormalizedTime);
    methods.resetTime = reinterpret_cast<decltype(methods.resetTime)>(&nodeTime);
    methods.timeToSync = reinterpret_cast<decltype(methods.timeToSync)>(&nodeSyncTime);
    methods.resume = reinterpret_cast<decltype(methods.resume)>(&nodeResume);
    methods.hasTag = reinterpret_cast<decltype(methods.hasTag)>(&nodeTag);
    return methods;
}
const NativeActorAnimationNodeMethods sequenceMethods = simpleNodeMethods(sequenceClass, sequenceEvaluate, nodeInitialize); //009e19e0
const NativeActorAnimationNodeMethods fifoMethods = simpleNodeMethods(fifoClass, fifoEvaluate, fifoInitialize); //009e1a40
const NativeActorAnimationNodeMethods nullMethods = simpleNodeMethods(nullClass, nullEvaluate, nodeInitialize); //009e2de0

std::uint8_t __fastcall hubClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.hub || id == c.blendNode; //005a4b1c
}
std::uint8_t __fastcall transitionClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.transition || id == c.blendNode; //005a4b94
}
std::uint8_t __fastcall bitSwitchClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.bitSwitch || id == c.blendNode; //005a4bd4
}
std::uint8_t __fastcall keyedClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.keyed || id == c.blendNode; //005a4c0c
}
NativeActorHubWeight* hubWeights(NativeActorHubController& controller, NativeActorAnimationState* state) {
    if (controller.parameter == -1) return controller.defaults.entries;
    const auto block = state->methods->getBits2c(state, controller.parameter);
    return reinterpret_cast<NativeActorHubWeight*>(static_cast<std::uintptr_t>(block) + 4u);
}
void __fastcall destroyHub(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    //005a3fd8: defaults buffer first; children see their slot cleared before release.
    auto& c = *reinterpret_cast<NativeActorHubController*>(object);
    if (c.defaults.entries) c.defaults.allocator->methods->release(c.defaults.allocator, c.defaults.entries);
    for (std::int32_t at = 0; at < c.children.count; ++at) retainedAssign(c.children.entries[at], nullptr);
    if (c.children.entries) c.children.allocator->methods->release(c.children.allocator, c.children.entries);
    DestroyActorReference(*object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}
void __fastcall hubEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                           float weight, NativeActorBlendContext* context) {
    auto& c = *reinterpret_cast<NativeActorHubController*>(node); //005a6a80
    if (c.children.count <= 0) return;
    auto* weights = hubWeights(c, state); //captured once; children/count remain live
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        if (!weights[at].enabled) continue;
        auto* child = c.children.entries[at];
        child->methods->evaluate(child, state, secondWeight(weights[at].value, weight), context);
    }
}
void __fastcall hubInitialize(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    auto& c = *reinterpret_cast<NativeActorHubController*>(node); //005a6b18
    if (c.parameter == -1) return;
    const auto old = state->methods->getBits2c(state, c.parameter);
    if (old) lrc_score_host::releaseAnyMemory(reinterpret_cast<void*>(old));
    if (c.children.count <= 0) {
        state->methods->setBits30(state, c.parameter, 0);
        return;
    }
    const auto payloadBytes = static_cast<std::uint32_t>(c.children.count) * 8u;
    const auto totalBytes = payloadBytes + 4u; //005a6b90 header stores byte size
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<std::uint32_t*>(allocator->methods->allocate(allocator, totalBytes));
    if (!storage) throw std::runtime_error("Native hub initialization dereferences a failed weight allocation");
    *storage = totalBytes;
    std::memset(storage + 1, 0, payloadBytes);
    state->methods->setBits30(state, c.parameter,
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(storage)));
    auto* weights = reinterpret_cast<NativeActorHubWeight*>(storage + 1);
    for (std::int32_t at = 0; at < c.children.count; ++at)
        std::memcpy(weights + at, c.defaults.entries + at, 8); //both words, including padding
}
std::uint8_t __fastcall hubContains(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                   NativeActorAnimationNode* other) {
    if (node == other) return 1; //005a6bc4 does not consult enabled flags
    auto& c = *reinterpret_cast<NativeActorHubController*>(node);
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        auto* child = c.children.entries[at];
        if (child == other || child->methods->contains(child, state, other)) return 1;
    }
    return 0;
}
void __fastcall hubReset(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, float offset) {
    auto& c = *reinterpret_cast<NativeActorHubController*>(node); //005a6c38
    auto* weights = hubWeights(c, state); //getBits is performed even with no children
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        if (!weights[at].enabled) continue;
        auto* child = c.children.entries[at];
        child->methods->resetTime(child, state, offset);
    }
}
void __fastcall hubResume(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, std::uint8_t rewind) {
    auto& c = *reinterpret_cast<NativeActorHubController*>(node); //005a6ca4
    auto* weights = hubWeights(c, state);
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        if (!weights[at].enabled) continue;
        auto* child = c.children.entries[at];
        child->methods->resume(child, state, rewind);
    }
}
std::uint8_t __fastcall hubTag(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, std::int32_t tag) {
    auto& c = *reinterpret_cast<NativeActorHubController*>(node); //005a6d14
    auto* weights = hubWeights(c, state);
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        if (!weights[at].enabled) continue;
        auto* child = c.children.entries[at];
        if (child->methods->hasTag(child, state, tag)) return 1;
    }
    return 0;
}
void addHubChild(NativeActorHubController& c, NativeActorAnimationNode* child, std::uint8_t enabled, float weight) {
    for (std::int32_t at = 0; at < c.children.count; ++at)
        if (c.children.entries[at] == child) return; //005a6d84 ignores duplicate identity
    const auto at = appendRecord(c.children, child, 8);
    if (at >= 0 && c.children.entries[at]) AddActorReference(reference(c.children.entries[at]));
    NativeActorHubWeight initial; //native writes only value and one byte before copying two words
    initial.value = weight;
    initial.enabled = enabled;
    appendRecord(c.defaults, initial, 8);
}
const NativeActorAnimationNodeMethods hubMethods = [] {
    auto m = simpleNodeMethods(hubClass, hubEvaluate, hubInitialize); //009e1b00
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyHub);
    m.contains = reinterpret_cast<decltype(m.contains)>(&hubContains);
    m.resetTime = reinterpret_cast<decltype(m.resetTime)>(&hubReset);
    m.resume = reinterpret_cast<decltype(m.resume)>(&hubResume);
    m.hasTag = reinterpret_cast<decltype(m.hasTag)>(&hubTag);
    return m;
}();

void releaseStoredNode(NativeActorAnimationNode*& slot) {
    auto* old = slot;
    slot = nullptr;
    if (old) ReleaseActorReference(reference(old));
}
void __fastcall destroyTransition(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(object); //005a437c array dtor is reverse
    releaseStoredNode(c.children[1]);
    releaseStoredNode(c.children[0]);
    DestroyActorReference(*object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}
float graphAddFloat(float first, float second) {
    float result;
    __asm {
        fld first
        fadd second
        fstp result
    }
    return result;
}
std::uint8_t lessThanExtendedSum(float value, float base, float added) {
    std::uint8_t result;
    __asm {
        fld base
        fadd added
        fld value
        fcompp
        fnstsw ax
        sahf
        setb result
    }
    return result; //native JC includes unordered
}
float firstRoundedWeight(float phase, float weight) {
    float result;
    const float one = 1.0f;
    __asm {
        fld one
        fsub phase
        fmul weight
        fstp result
    }
    return result;
}
void __fastcall transitionEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                  float weight, NativeActorBlendContext* context) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(node); //005a7828
    const float time = state->methods->getFloat(state, c.parameter); //native FSTP32
    float duration = c.duration;
    if (time > duration) {
        if (lessThanExtendedSum(time, duration, 8.0f)) {
            state->methods->event(state, 0x100000, node, 0, 0);
            duration = c.duration; //reload after the handler
        }
        state->methods->setFloat(state, c.parameter, graphAddFloat(duration, 12.0f));
        duration = c.duration; //reload after setter, but retain the original time
    }
    if (time > duration || !(time >= 0.0f)) return;
    if (!(time >= c.morph)) {
        const float phase = time / c.morph; //native FSTP before either child
        auto* first = c.children[0];
        if (first) first->methods->evaluate(first, state, firstRoundedWeight(phase, weight), context);
        auto* second = c.children[1];
        if (second) second->methods->evaluate(second, state, secondWeight(phase, weight), context);
    } else {
        auto* second = c.children[1];
        if (second) second->methods->evaluate(second, state, weight, context);
    }
}
std::uint8_t __fastcall transitionContains(NativeActorAnimationNode* node, void*, NativeActorAnimationState*,
                                          NativeActorAnimationNode* other) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(node); //005a7934
    return other && (other == node || other == c.children[0] || other == c.children[1]);
}
float __fastcall transitionDuration(NativeActorAnimationNode* node, void*, NativeActorAnimationState*) {
    return reinterpret_cast<NativeActorTransitionController*>(node)->duration; //005a7958
}
void __fastcall transitionSetNormalized(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                       float phase) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(node); //005a7960
    state->methods->setFloat(state, c.parameter, secondWeight(phase, c.duration));
}
float __fastcall transitionNormalized(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(node); //005a7988
    const float time = state->methods->getFloat(state, c.parameter);
    if (!(c.duration >= time)) return 1.0f;
    if (time < 0.0f) return 0.0f;
    return time / c.duration;
}
void __fastcall transitionReset(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, float) {
    state->methods->setFloat(state, reinterpret_cast<NativeActorTransitionController*>(node)->parameter, 0.0f); //005a79cc
}
float __fastcall transitionSync(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) { return 0.0f; } //005a79e0
void __fastcall transitionResume(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, std::uint8_t rewind) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(node); //005a79ec
    if (rewind) node->methods->resetTime(node, state, 0.0f);
    auto* first = c.children[0];
    if (first) first->methods->resume(first, state, rewind);
    if (c.children[1]) {
        //005a7a16 tests+10, then005a7a1c reloads+0c. Preserve the native duplicate call.
        first = c.children[0];
        first->methods->resume(first, state, rewind);
    }
}
std::uint8_t __fastcall transitionTag(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                    std::int32_t tag) {
    auto& c = *reinterpret_cast<NativeActorTransitionController*>(node); //005a7a2c
    auto* child = c.children[0];
    if (child && child->methods->hasTag(child, state, tag)) return 1;
    child = c.children[1];
    return child ? child->methods->hasTag(child, state, tag) : 0;
}
const NativeActorAnimationNodeMethods transitionMethods = [] {
    auto m = simpleNodeMethods(transitionClass, transitionEvaluate, nodeInitialize); //009e1c20
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyTransition);
    m.contains = reinterpret_cast<decltype(m.contains)>(&transitionContains);
    m.duration = reinterpret_cast<decltype(m.duration)>(&transitionDuration);
    m.setNormalizedTime = reinterpret_cast<decltype(m.setNormalizedTime)>(&transitionSetNormalized);
    m.normalizedTime = reinterpret_cast<decltype(m.normalizedTime)>(&transitionNormalized);
    m.resetTime = reinterpret_cast<decltype(m.resetTime)>(&transitionReset);
    m.timeToSync = reinterpret_cast<decltype(m.timeToSync)>(&transitionSync);
    m.resume = reinterpret_cast<decltype(m.resume)>(&transitionResume);
    m.hasTag = reinterpret_cast<decltype(m.hasTag)>(&transitionTag);
    return m;
}();

void __fastcall destroyBitSwitch(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    auto& c = *reinterpret_cast<NativeActorBitSwitchController*>(object); //005a4410
    releaseStoredNode(c.fifo);
    releaseStoredNode(c.children[1]);
    releaseStoredNode(c.children[0]);
    DestroyActorReference(*object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}
void selectBitSwitch(NativeActorAnimationNode* node, NativeActorAnimationState* state) {
    auto& c = *reinterpret_cast<NativeActorBitSwitchController*>(node); //005a7c10/005a7df4
    const auto bits = state->methods->getBits18(state, c.parameter);
    const auto selected = (bits & c.mask) == c.expected ? 0 : 1;
    const float duration = c.durations[selected];
    EnqueueActorFifo(c.fifo, state, c.children[selected], duration, secondWeight(duration, 2.0f));
}
void __fastcall bitSwitchEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                 float, NativeActorBlendContext*) { selectBitSwitch(node, state); }
void __fastcall bitSwitchInitialize(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    selectBitSwitch(node, state);
}
const NativeActorAnimationNodeMethods bitSwitchMethods = [] {
    auto m = simpleNodeMethods(bitSwitchClass, bitSwitchEvaluate, bitSwitchInitialize); //009e1c80
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyBitSwitch);
    return m;
}();

void __fastcall destroyKeyed(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    auto& c = *reinterpret_cast<NativeActorKeyedController*>(object); //005a44c8
    for (std::int32_t at = 0; at < c.children.count; ++at) releaseStoredNode(c.children.entries[at].node);
    if (c.children.entries) c.children.allocator->methods->release(c.children.allocator, c.children.entries);
    DestroyActorReference(*object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}
std::uint8_t keyedBlendWeights(float value, float lowValue, float highValue, float weight,
                              float* phase, float* first) {
    std::uint8_t blend;
    const double epsilon = 1.0e-7; //00901590, native comparison is double vs extended width
    const float one = 1.0f;
    __asm {
        fld highValue
        fsub lowValue
        fcom epsilon
        fnstsw ax
        sahf
        jbe tooSmall
        fld value
        fsub lowValue
        fdivrp st(1), st(0)
        mov eax, phase
        fst dword ptr [eax]
        fld one
        fsubrp st(1), st(0)
        fmul weight
        mov eax, first
        fstp dword ptr [eax]
        mov blend, 1
        jmp finished
    tooSmall:
        fstp st(0)
        mov blend, 0
    finished:
    }
    return blend;
}
void __fastcall keyedEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                             float weight, NativeActorBlendContext* context) {
    auto& c = *reinterpret_cast<NativeActorKeyedController*>(node); //005a8090
    if (c.parameter == -1 || c.children.count == 0) return;
    const float value = state->methods->getFloat(state, c.parameter);
    auto* entries = c.children.entries;
    if (!(value > entries[0].key)) {
        auto* child = entries[0].node;
        child->methods->evaluate(child, state, weight, context);
        return;
    }
    const auto last = c.children.count - 1;
    if (value >= entries[last].key) {
        auto* child = entries[last].node;
        child->methods->evaluate(child, state, weight, context);
        return;
    }
    for (std::int32_t low = 0; low < last; ++low) {
        if (entries[low].key > value || !(entries[low + 1].key >= value)) continue;
        float phase, firstWeight;
        auto* child = entries[low].node;
        if (!keyedBlendWeights(value, entries[low].key, entries[low + 1].key, weight, &phase, &firstWeight)) {
            child->methods->evaluate(child, state, weight, context);
        } else {
            child->methods->evaluate(child, state, firstWeight, context);
            child = c.children.entries[low + 1].node; //native reload after the first callback
            child->methods->evaluate(child, state, secondWeight(phase, weight), context);
        }
        return;
    }
}
int compareKeyed(void*, const void* first, const void* second) {
    const float left = static_cast<const NativeActorKeyedChild*>(first)->key;
    const float right = static_cast<const NativeActorKeyedChild*>(second)->key;
    if (!(right >= left)) return 1; //005a848c: unordered follows JB
    return right > left ? -1 : 0;
}
void __fastcall keyedInitialize(NativeActorAnimationNode* node, void*, NativeActorAnimationState*) {
    auto& c = *reinterpret_cast<NativeActorKeyedController*>(node); //005a8208
    lrc::foundation::SortRecords(c.children.entries, c.children.count, 8, compareKeyed);
}
std::uint8_t __fastcall keyedContains(NativeActorAnimationNode* node, void*, NativeActorAnimationState*,
                                    NativeActorAnimationNode* other) {
    if (node == other) return 1; //005a8220: direct identity only
    auto& c = *reinterpret_cast<NativeActorKeyedController*>(node);
    for (std::int32_t at = 0; at < c.children.count; ++at)
        if (c.children.entries[at].node == other) return 1;
    return 0;
}
float __fastcall keyedDuration(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    auto& c = *reinterpret_cast<NativeActorKeyedController*>(node); //005a82a8
    if (c.children.count <= 0) return 1.0f;
    auto* child = c.children.entries[0].node;
    return child->methods->duration(child, state);
}
void __fastcall keyedResume(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, std::uint8_t rewind) {
    auto& c = *reinterpret_cast<NativeActorKeyedController*>(node); //005a8260
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        auto* child = c.children.entries[at].node;
        child->methods->resume(child, state, rewind);
    }
}
void addKeyedChild(NativeActorKeyedController& c, NativeActorAnimationNode* child, float key) {
    //005a82c8: allocator+1c is a bool, not realloc. Its true branch really
    //publishes that low-byte bool as the entries pointer (005a8359).
    auto& table = c.children;
    auto at = table.count;
    const auto needed = table.count + 1;
    if (needed <= table.capacity) table.count = needed;
    else {
        const auto requested = needed > table.capacity + 4 ? needed : table.capacity + 4;
        auto* allocator = table.allocator;
        auto* old = table.entries;
        const auto available = allocator->methods->hasCapacity(allocator, old,
            static_cast<std::uint32_t>(requested) * 8u);
        const auto bytes = allocator->methods->blockSize(allocator, old);
        if (available) {
            at = table.count;
            table.capacity = static_cast<std::int32_t>(bytes >> 3);
            table.entries = reinterpret_cast<NativeActorKeyedChild*>(static_cast<std::uintptr_t>(available));
            table.count = at + 1;
            throw std::runtime_error("Native keyed child growth publishes pointer1 before an invalid write");
        }
        at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
            &table.count, table.allocator, table.count, 1, 8, nullptr, 4);
    }
    if (at < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_blend_ctrl.cpp", 0x227);
        diagnostics.FatalWithShutdown("no mem");
        throw std::runtime_error("Native keyed child insertion continues with a negative index");
    }
    auto* slot = table.entries + at; //captured before the temporary reference callback
    slot->node = nullptr;
    retainedAssign(slot->node, child);
    table.entries[at].key = key; //reload after AddRef/Release callbacks
}
const NativeActorAnimationNodeMethods keyedMethods = [] {
    auto m = simpleNodeMethods(keyedClass, keyedEvaluate, keyedInitialize); //009e1ce0
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyKeyed);
    m.contains = reinterpret_cast<decltype(m.contains)>(&keyedContains);
    m.duration = reinterpret_cast<decltype(m.duration)>(&keyedDuration);
    m.resume = reinterpret_cast<decltype(m.resume)>(&keyedResume);
    return m;
}();

std::uint8_t __fastcall linearClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.linear || id == c.blendNode; //005a4a34
}
std::uint8_t __fastcall randomClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.random || id == c.blendNode; //005a4adc
}
std::uint8_t __fastcall directSyncClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.directSync || id == c.blendNode; //005a4b54
}
template<class T> void destroyChildRecords(NativeActorReferenceObject* object, std::uint32_t flags) {
    auto& c = *reinterpret_cast<T*>(object);
    for (std::int32_t at = 0; at < c.children.count; ++at)
        releaseStoredNode(c.children.entries[at].node);
    if (c.children.entries) c.children.allocator->methods->release(c.children.allocator, c.children.entries);
    DestroyActorReference(*object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}
void __fastcall destroyLinear(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    destroyChildRecords<NativeActorLinearController>(object, flags); //005a3b88
}
void __fastcall destroyRandom(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    destroyChildRecords<NativeActorRandomController>(object, flags); //005a3e44
}

// The PE retains an x87 value across a whole scaling loop. A 10-byte spill
// preserves that precision; no double/float conversion is inserted here.
struct ExtendedGraphValue { std::uint8_t bytes[10]; };
std::uint8_t linearBlendFactor(float value, float minimum, float maximum,
    float left, float right, ExtendedGraphValue* factor) {
    std::uint8_t blend;
    const double narrow = 1.0e-5, lower = 0.001, upper = 0.999; //00901568/70/78
    const float half = 0.5f;
    __asm {
        fld maximum
        fsub minimum
        fcom narrow
        fnstsw ax
        sahf
        jnc normalWidth
        fstp st(0)
        fld half
        jmp cutoff
    normalWidth:
        fld value
        fsub minimum
        fdivrp st(1), st(0)
        fld right
        fld left
        fsub st(1), st(0)
        fxch st(2)
        fmulp st(1), st(0)
        faddp st(1), st(0)
    cutoff:
        fcom lower
        fnstsw ax
        sahf
        jc skip
        fcom upper
        fnstsw ax
        sahf
        jnc skip
        mov eax, factor
        fstp tbyte ptr [eax]
        mov blend, 1
        jmp done
    skip:
        fstp st(0)
        mov blend, 0
    done:
    }
    return blend;
}
float extendedScaledWeight(const ExtendedGraphValue* factor, float weight, std::uint8_t complement) {
    float result;
    const float one = 1.0f;
    __asm {
        mov eax, factor
        fld tbyte ptr [eax]
        cmp complement, 0
        je multiply
        fsubr one
    multiply:
        fmul weight
        fstp result
    }
    return result;
}
void __fastcall linearEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                              float weight, NativeActorBlendContext* context) {
    auto& c = *reinterpret_cast<NativeActorLinearController*>(node); //005a5124
    if (c.parameter == -1) return;
    LocalTable<NativeActorGraphWeightedNode> temporary(lrc_score_host::defaultAllocator);
    const float value = state->methods->getFloat(state, c.parameter); //FSTP32 before reserve
    auto childCount = c.children.count;
    if (childCount > 0 && temporary.value.count + childCount > temporary.value.capacity) {
        auto* allocator = temporary.value.allocator;
        auto* buffer = static_cast<NativeActorGraphWeightedNode*>(allocator->methods->reallocate(
            allocator, temporary.value.entries,
            static_cast<std::uint32_t>(temporary.value.count + childCount) * 8u));
        const auto bytes = allocator->methods->blockSize(allocator, buffer); //also NULL
        if (buffer) {
            temporary.value.capacity = static_cast<std::int32_t>(bytes >> 3);
            temporary.value.entries = buffer;
        }
        childCount = c.children.count; //reserve does not publish a changed count
    }
    float coveredMinimum = 0.0f, coveredMaximum = 0.0f, left = 0.0f, right = 0.0f;
    for (std::int32_t at = 0; at < childCount; ++at) {
        auto* entries = c.children.entries;
        float minimum = entries[at].minimum, maximum = entries[at].maximum;
        //Both native JBE range gates accept unordered comparisons.
        if (minimum > value || value > maximum) continue;
        if (!temporary.value.count) {
            appendRecord(temporary.value, NativeActorGraphWeightedNode{entries[at].node, weight}, 1);
            childCount = c.children.count;
            coveredMinimum = c.children.entries[at].minimum;
            coveredMaximum = c.children.entries[at].maximum; //reload after allocation callbacks
            continue;
        }
        if (!(minimum >= coveredMinimum)) {
            const float oldMinimum = coveredMinimum;
            coveredMinimum = minimum;
            minimum = oldMinimum;
            left = 0.0f;
            right = 1.0f;
        }
        if (maximum > coveredMaximum) {
            const float oldMaximum = coveredMaximum;
            coveredMaximum = maximum;
            maximum = oldMaximum;
            left = 1.0f;
            right = 0.0f;
        }
        ExtendedGraphValue factor;
        if (!linearBlendFactor(value, minimum, maximum, left, right, &factor)) continue;
        for (std::int32_t selected = 0; selected < temporary.value.count; ++selected)
            temporary.value.entries[selected].weight = extendedScaledWeight(
                &factor, temporary.value.entries[selected].weight, 0);
        auto* child = c.children.entries[at].node;
        const float incoming = extendedScaledWeight(&factor, weight, 1);
        appendRecord(temporary.value, NativeActorGraphWeightedNode{child, incoming}, 1);
        childCount = c.children.count;
    }
    for (std::int32_t at = 0; at < temporary.value.count; ++at) {
        const auto entry = temporary.value.entries[at];
        entry.node->methods->evaluate(entry.node, state, entry.weight, context); //borrowed, no AddRef
    }
}

template<class T> std::int32_t appendConstructedSlot(ScoreNativeTable<T>& table, std::int32_t growth,
                                                   const T* items = nullptr) {
    //005a5650/005a66b4/005a70e0: unlike a trivial Tab append, this
    //instantiation calls allocator+1c (bool). Preserve its published fields.
    auto at = table.count;
    const auto needed = table.count + 1;
    if (needed <= table.capacity) { table.count = needed; return at; }
    const auto requested = needed > table.capacity + growth ? needed : table.capacity + growth;
    auto* allocator = table.allocator;
    auto* old = table.entries;
    const auto available = allocator->methods->hasCapacity(allocator, old,
        static_cast<std::uint32_t>(requested) * static_cast<std::uint32_t>(sizeof(T)));
    const auto bytes = allocator->methods->blockSize(allocator, old);
    if (available) {
        at = table.count;
        table.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
        table.entries = reinterpret_cast<T*>(static_cast<std::uintptr_t>(available));
        table.count = at + 1;
        throw std::runtime_error("Native animation child growth publishes pointer1 before an invalid write");
    }
    return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
        &table.count, table.allocator, table.count, 1, sizeof(T), items, growth);
}
void addLinearChild(NativeActorLinearController& c, NativeActorAnimationNode* child,
                    float minimum, float maximum) {
    const auto at = appendConstructedSlot(c.children, 4); //005a5650
    if (at < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_blend_ctrl.cpp", 0x1e4);
        diagnostics.FatalWithShutdown("no mem");
        throw std::runtime_error("Native linear insertion continues with a negative index");
    }
    auto* slot = c.children.entries + at;
    slot->node = nullptr;
    retainedAssign(slot->node, child);
    c.children.entries[at].minimum = minimum;
    c.children.entries[at].maximum = maximum;
}
const NativeActorAnimationNodeMethods linearMethods = [] {
    auto m = simpleNodeMethods(linearClass, linearEvaluate, nodeInitialize); //009e1980
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyLinear);
    return m;
}();

NativeActorAnimationNode* randomCurrent(NativeActorRandomController& c, NativeActorAnimationState* state) {
    const auto at = static_cast<std::int32_t>(state->methods->getBits18(state, c.selectedParameter));
    if (at >= 0 && at < c.children.count) return c.children.entries[at].node;
    state->methods->setBits1c(state, c.selectedParameter, 0xffffffffu);
    return nullptr;
}
void __fastcall randomEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                              float weight, NativeActorBlendContext* context) {
    auto* child = randomCurrent(*reinterpret_cast<NativeActorRandomController*>(node), state); //005a62cc
    if (child) child->methods->evaluate(child, state, weight, context);
}
void __fastcall randomInitialize(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    auto& c = *reinterpret_cast<NativeActorRandomController*>(node); //005a6320
    state->methods->setBits1c(state, c.selectedParameter, 0xffffffffu); //does not initialize repeats
}
std::uint8_t __fastcall randomContains(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                     NativeActorAnimationNode* other) {
    if (node == other) return 1; //005a6334 skips state access for self
    auto* child = randomCurrent(*reinterpret_cast<NativeActorRandomController*>(node), state);
    return child && child == other;
}
float __fastcall randomDuration(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state) {
    auto* child = randomCurrent(*reinterpret_cast<NativeActorRandomController*>(node), state); //005a63a0
    return child ? child->methods->duration(child, state) : 1.0f;
}
void __fastcall randomReset(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, float time) {
    auto* child = randomCurrent(*reinterpret_cast<NativeActorRandomController*>(node), state); //005a63f8
    if (child) child->methods->resetTime(child, state, time);
}
float __fastcall randomSync(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state, float time) {
    auto* child = randomCurrent(*reinterpret_cast<NativeActorRandomController*>(node), state); //005a6448
    return child ? child->methods->timeToSync(child, state, time) : time;
}
void __fastcall randomResume(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                            std::uint8_t rewind) {
    auto& c = *reinterpret_cast<NativeActorRandomController*>(node); //005a64a0
    if (rewind) {
        if (c.children.count <= 0) state->methods->setBits1c(state, c.selectedParameter, 0xffffffffu);
        else if (c.children.count == 1) state->methods->setBits1c(state, c.selectedParameter, 0);
        else {
            const auto old = static_cast<std::int32_t>(state->methods->getBits18(state, c.selectedParameter));
            auto repeats = static_cast<std::int32_t>(state->methods->getBits18(state, c.repeatsParameter));
            auto* entries = c.children.entries;
            const auto count = c.children.count;
            auto& sharedSeed = GameActorGraphServices::Required().animationRandom;
            auto seed = sharedSeed;
            std::int32_t selected;
            for (;;) {
                seed = seed * 0x41c64e6du + 0x3039u;
                const float draw = static_cast<float>((seed >> 16) & 0x7fffu) * 0x1p-15f; //00901608
                selected = count - 1;
                for (std::int32_t at = 0; at < count; ++at) {
                    if (!(draw >= entries[at].cumulativeProbability)) { selected = at; break; } //JC includes NaN
                }
                if (repeats < entries[selected].maximumRepeats || selected != old) break;
                //The original can keep drawing indefinitely for an impossible configuration.
            }
            sharedSeed = seed; //publish before either state callback
            repeats = selected == old && repeats < entries[selected].maximumRepeats
                ? static_cast<std::int32_t>(static_cast<std::uint32_t>(repeats) + 1u) : 0;
            state->methods->setBits1c(state, c.selectedParameter, static_cast<std::uint32_t>(selected));
            state->methods->setBits1c(state, c.repeatsParameter, static_cast<std::uint32_t>(repeats));
        }
    }
    auto* child = randomCurrent(c, state); //fresh state/children after setter callbacks
    if (child) child->methods->resume(child, state, rewind);
}
std::uint8_t __fastcall randomTag(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                                std::int32_t tag) {
    auto* child = randomCurrent(*reinterpret_cast<NativeActorRandomController*>(node), state); //005a665c
    return child ? child->methods->hasTag(child, state, tag) : 0;
}
void addRandomChild(NativeActorRandomController& c, NativeActorAnimationNode* child,
                    float probability, std::int32_t maximumRepeats) {
    const auto at = appendConstructedSlot(c.children, 4); //005a66b4, no no-memory diagnostic
    if (at < 0) throw std::runtime_error("Native random insertion dereferences a negative child index");
    auto* slot = c.children.entries + at;
    slot->node = nullptr;
    retainedAssign(slot->node, child);
    c.children.entries[at].cumulativeProbability = probability;
    c.children.entries[at].maximumRepeats = maximumRepeats;
}
void normalizeRandom(NativeActorRandomController* controller, std::uint8_t cumulative) {
    //005a6884: sum and cumulative prefix remain x87 extended. The inverse
    //operation keeps the old, rounded probability as its next previous value.
    __asm {
        mov ebx, controller
        movzx edx, cumulative
        xor eax, eax
        fldz
        fldz
        test edx, edx
        jnz inverse
        mov ecx, [ebx+10h]
        test ecx, ecx
        jle popBoth
        mov edx, [ebx+14h]
        xor esi, esi
    sumLoop:
        fadd dword ptr [edx+esi+4]
        add esi, 0ch
        inc eax
        cmp eax, ecx
        jl sumLoop
        fcom st(1)
        fnstsw ax
        sahf
        jbe popBoth
        xor esi, esi
        xor eax, eax
    divideLoop:
        fld dword ptr [edx+eax+4]
        fdiv st(0), st(1)
        inc esi
        fstp dword ptr [edx+eax+4]
        mov ecx, [ebx+10h]
        add eax, 0ch
        cmp esi, ecx
        jge prefixStart
        mov edx, [ebx+14h]
        jmp divideLoop
    prefixStart:
        fstp st(0)
        mov edx, [ebx+14h]
        xor esi, esi
        xor eax, eax
        test ecx, ecx
        jle forceLast
    prefixLoop:
        fadd dword ptr [edx+eax+4]
        inc esi
        fst dword ptr [edx+eax+4]
        mov ecx, [ebx+10h]
        add eax, 0ch
        cmp esi, ecx
        jge forceLast
        mov edx, [ebx+14h]
        jmp prefixLoop
    forceLast:
        fstp st(0)
        mov edx, [ebx+14h]
        imul ecx, 0ch
        mov dword ptr [edx+ecx-8], 3f800000h
        jmp done
    inverse:
        fstp st(1)
        cmp dword ptr [ebx+10h], 0
        jle popOne
        xor edx, edx
    inverseLoop:
        mov ecx, [ebx+14h]
        inc eax
        fld dword ptr [edx+ecx+4]
        fsubr st(1), st(0)
        fxch st(1)
        fstp dword ptr [edx+ecx+4]
        add edx, 0ch
        cmp eax, [ebx+10h]
        jl inverseLoop
    popOne:
        fstp st(0)
        jmp done
    popBoth:
        fstp st(0)
        fstp st(0)
    done:
    }
}
const NativeActorAnimationNodeMethods randomMethods = [] {
    auto m = simpleNodeMethods(randomClass, randomEvaluate, randomInitialize); //009e1aa0
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyRandom);
    m.contains = reinterpret_cast<decltype(m.contains)>(&randomContains);
    m.duration = reinterpret_cast<decltype(m.duration)>(&randomDuration);
    m.resetTime = reinterpret_cast<decltype(m.resetTime)>(&randomReset);
    m.timeToSync = reinterpret_cast<decltype(m.timeToSync)>(&randomSync);
    m.resume = reinterpret_cast<decltype(m.resume)>(&randomResume);
    m.hasTag = reinterpret_cast<decltype(m.hasTag)>(&randomTag);
    return m;
}();

NativeActorDirectSyncController& directController(NativeActorDirectSyncInterface* interface) noexcept {
    return *reinterpret_cast<NativeActorDirectSyncController*>(reinterpret_cast<std::uint8_t*>(interface) - 0x0c);
}
NativeActorDirectSyncEntry* directEntries(NativeActorDirectSyncState* state) noexcept {
    return reinterpret_cast<NativeActorDirectSyncEntry*>(state + 1);
}
NativeActorDirectSyncState* directState(NativeActorDirectSyncController& c, NativeActorAnimationState* state) {
    return reinterpret_cast<NativeActorDirectSyncState*>(state->methods->getBits2c(state, c.parameter));
}
void __fastcall destroyDirectSync(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    auto& c = *reinterpret_cast<NativeActorDirectSyncController*>(object); //005a41d8
    if (c.configuration.entries)
        c.configuration.allocator->methods->release(c.configuration.allocator, c.configuration.entries);
    for (std::int32_t at = 0; at < c.linkedNames.count; ++at) {
        auto& text = c.linkedNames.entries[at];
        if (text.characters) text.allocator->methods->release(text.allocator, text.characters);
    }
    if (c.linkedNames.entries) c.linkedNames.allocator->methods->release(c.linkedNames.allocator, c.linkedNames.entries);
    for (std::int32_t at = 0; at < c.children.count; ++at) releaseStoredNode(c.children.entries[at]);
    if (c.children.entries) c.children.allocator->methods->release(c.children.allocator, c.children.entries);
    DestroyActorReference(*object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}
void __fastcall directEvaluate(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
                              float weight, NativeActorBlendContext* context) {
    auto& c = *reinterpret_cast<NativeActorDirectSyncController*>(node); //005a7044
    if (c.children.count <= 0) return;
    auto* block = directState(c, state);
    if (!block || !block->graph) return;
    auto count = c.children.count;
    for (std::int32_t at = 0; at < count; ++at) {
        const float childWeight = directEntries(block)[at].weight;
        if (!(childWeight > 0.0f)) continue;
        auto* child = c.children.entries[at];
        child->methods->evaluate(child, state, secondWeight(childWeight, weight), context);
        count = c.children.count;
    }
}
void copyNativeString(NativeScoreString* destination, const NativeScoreString& source) {
    //005a72f5..7363, capture destination descriptor address before callbacks.
    destination->allocator = source.allocator;
    destination->count = destination->capacity = 0;
    if (!source.count) {
        destination->characters = nullptr;
        return;
    }
    auto* allocator = source.allocator;
    auto* buffer = static_cast<char*>(allocator->methods->allocate(allocator, static_cast<std::uint32_t>(source.count)));
    const auto bytes = allocator->methods->blockSize(allocator, buffer); //also NULL
    destination->characters = buffer;
    if (!buffer) return;
    destination->count = source.count;
    destination->capacity = static_cast<std::int32_t>(bytes);
    std::memcpy(buffer, source.characters, static_cast<std::uint32_t>(source.count));
}
void addDirectChild(NativeActorDirectSyncController& c, NativeActorAnimationNode* child,
                    const char* linkedName, const NativeActorDirectSyncConfiguration& configuration) {
    const auto at = appendRecord(c.children, child, 8); //005a70e0 stores pointer, one stored AddRef
    if (at >= 0 && c.children.entries[at]) AddActorReference(reference(c.children.entries[at]));
    {
        LocalString linked;
        if (linkedName) AssignActorString(linked.value, linkedName); //NULL leaves count0
        const auto linkedAt = appendConstructedSlot(c.linkedNames, 8, &linked.value);
        if (linkedAt >= 0) copyNativeString(c.linkedNames.entries + linkedAt, linked.value);
    } //temporary string is released BEFORE the configuration Tab append
    appendRecord(c.configuration, configuration, 8);
}
void __fastcall directBind(NativeActorDirectSyncInterface* interface, void*, NativeGamePlayerActor* provider,
                           NativeActorAnimationState* state) {
    auto& c = directController(interface); //005a7510, ECX is owner+0c
    auto* block = directState(c, state);
    if (!block) {
        const auto payloadBytes = static_cast<std::uint32_t>(c.children.count) * 8u;
        auto* allocator = lrc_score_host::scoreAllocator;
        block = static_cast<NativeActorDirectSyncState*>(allocator->methods->allocate(allocator, payloadBytes + 8u));
        if (!block) throw std::runtime_error("Native DirectSync binding dereferences a failed allocation");
        block->totalBytes = payloadBytes + 8u;
        block->graph = nullptr;
        std::memset(directEntries(block), 0, payloadBytes);
        state->methods->setBits30(state, c.parameter,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(block)));
    }
    if (!provider || !provider->methods->animationGraph(provider)) { block->graph = nullptr; return; }
    auto* graph = provider->methods->animationGraph(provider); //native calls slot4c twice
    block->graph = graph;
    for (std::int32_t at = 0; at < c.children.count; ++at) {
        directEntries(block)[at].sourceIndex = -1;
        auto* found = FindNativeActorGraphNode(*block->graph, ActorStringText(c.linkedNames.entries[at]));
        //Graph captured from the second provider call; the name lookup above
        //reads the live block->graph, as the original did.
        for (auto source = graph->contextOwners.count - 1; source >= 0; --source) {
            if (graph->contextOwners.entries[source] == reference(found)) {
                directEntries(block)[at].sourceIndex = source;
                break;
            }
        }
        //Existing weight is deliberately preserved during binding.
    }
}
void __fastcall directClear(NativeActorDirectSyncInterface* interface, void*, NativeGamePlayerActor*,
                            NativeActorAnimationState* state) {
    auto& c = directController(interface); //005a766c
    if (c.children.count <= 0) return;
    auto* block = directState(c, state);
    if (!block || !block->graph) return;
    for (std::int32_t at = 0; at < c.children.count; ++at) directEntries(block)[at] = {-1, 0.0f};
}
void readLeafPhase(NativeActorReferenceObject* leaf, ExtendedGraphValue* result) {
    //005a771f consumes the actual leaf table's+48 x87 result. Spilling as
    //tbyte avoids a synthetic float32 return-value assignment before scaling.
    __asm {
        mov ecx, leaf
        mov eax, [ecx]
        call dword ptr [eax+48h]
        mov edx, result
        fstp tbyte ptr [edx]
    }
}
float directClampedPhase(const ExtendedGraphValue* phase, const NativeActorDirectSyncConfiguration* configuration) {
    float result;
    __asm {
        mov ecx, configuration
        mov eax, phase
        fld tbyte ptr [eax]
        fld dword ptr [ecx+4]
        fmulp st(1), st(0)
        fadd dword ptr [ecx]
        fcom dword ptr [ecx+8]
        fnstsw ax
        sahf
        jnc upperClamp
        fstp st(0)
        fld dword ptr [ecx+8]
        jmp finish
    upperClamp:
        fcom dword ptr [ecx+0ch]
        fnstsw ax
        sahf
        jbe finish
        fstp st(0)
        fld dword ptr [ecx+0ch]
    finish:
        fstp result
    }
    return result;
}
void __fastcall directSynchronize(NativeActorDirectSyncInterface* interface, void*, NativeActorAnimationState* state) {
    auto& c = directController(interface); //005a76b4
    if (c.children.count <= 0) return;
    auto* block = directState(c, state);
    if (!block || !block->graph) return;
    auto* graph = block->graph;
    auto count = c.children.count;
    for (std::int32_t at = 0; at < count; ++at) {
        const auto source = directEntries(block)[at].sourceIndex;
        if (source == -1) continue;
        const auto* weights = static_cast<const std::uint32_t*>(graph->contextAllocation);
        std::memcpy(&directEntries(block)[at].weight, weights + source, 4); //raw bits before leaf callback
        auto* leaf = graph->contextOwners.entries[source];
        ExtendedGraphValue phase;
        readLeafPhase(leaf, &phase);
        const float normalized = directClampedPhase(&phase, c.configuration.entries + at); //reload after leaf
        auto* child = c.children.entries[at];
        child->methods->setNormalizedTime(child, state, normalized);
        count = c.children.count;
    }
}
const NativeActorDirectSyncMethods directSynchronizationMethods{
    reinterpret_cast<decltype(NativeActorDirectSyncMethods::bind)>(&directBind),
    reinterpret_cast<decltype(NativeActorDirectSyncMethods::clear)>(&directClear),
    reinterpret_cast<decltype(NativeActorDirectSyncMethods::synchronize)>(&directSynchronize)
}; //009e1bc0
const NativeActorAnimationNodeMethods directMethods = [] {
    auto m = simpleNodeMethods(directSyncClass, directEvaluate, nodeInitialize); //009e1b60
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(&destroyDirectSync);
    return m;
}();

void buildControllerParameter(NativeScoreString& parameter, const char* name, const char* supplied) {
    if (supplied) { AssignActorString(parameter, supplied); return; }
    LocalString suffix;
    AssignActorString(suffix.value, "var"); //009e3268, no separator
    LocalString first; //capture the current allocator after suffix allocation callbacks
    AssignActorString(first.value, name);
    LocalString result;
    concatenateStrings(result.value, first.value, suffix.value);
    AssignActorString(parameter, ActorStringText(result.value));
    //result, first, suffix are destroyed before the native controller ctor.
}
void missingChild(std::int32_t line, const char* name, const char* format = "blend node <%s> not found!") {
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(graphSource, line);
    diagnostics.FatalImmediate(format, name);
}

void clearMaskCache(ScoreNativeTable<NativeActorGraphNodeMask*>& masks, std::int32_t at) {
    auto* mask = masks.entries[at];
    if (mask->cached) ReleaseActorReference(reference(mask->cached));
    masks.entries[at]->cached = nullptr; //reload after release callback, native005ae...
}
void destroyMask(NativeActorGraphNodeMask* mask) {
    //005a9bf4: String then NameMap and allocation. Cache release belongs to
    //the graph loader; the mask's actual destructor does not own this release.
    if (mask->name.characters)
        mask->name.allocator->methods->release(mask->name.allocator, mask->name.characters);
    DestroyActorNameMap(mask->nodes);
    lrc_score_host::releaseAnyMemory(mask);
}
}

namespace lrc::game {

void DestroyNativeActorLinearController(NativeActorReferenceObject* object, std::uint32_t flags) {
    destroyLinear(object, nullptr, flags); //005a3b68/005a3b88, canonical body
}
GameActorGraphServices::GameActorGraphServices(NativeActorGraphClassIds classes,
    std::uint32_t& animationRandom)
    : classes(classes), animationRandom(animationRandom) {}
GameActorGraphServices::~GameActorGraphServices() { Deactivate(); }
void GameActorGraphServices::Activate() {
    if (activeActorGraph && activeActorGraph != this) throw std::logic_error("Native actor graph already active");
    activeActorGraph = this;
}
void GameActorGraphServices::Deactivate() noexcept {
    if (activeActorGraph == this) activeActorGraph = nullptr;
}
GameActorGraphServices& GameActorGraphServices::Required() {
    if (!activeActorGraph) throw std::logic_error("Native actor graph owner is not active");
    return *activeActorGraph;
}

std::int32_t RegisterNativeActorGraphNode(NativeActorAnimationGraph& graph,
    NativeActorAnimationNode* node, const char* name) {
    const auto index = AddNativeGameName(graph.animationNames, name); //005afb9c +d4
    auto& nodes = graph.animationNodes;
    const auto capturedCount = nodes.count;
    if (index < 0)
        throw std::runtime_error("Native graph registration produced a negative array index");
    auto* entries = nodes.entries;
    if (index >= capturedCount) {
        const auto wanted = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
        if (wanted < capturedCount) {
            //Native signed-overflow/member-shrink tail: callbacks see slots
            //cleared before count is replaced; reload the count after release.
            for (auto at = wanted; at < nodes.count; ++at) retainedAssign(nodes.entries[at], nullptr);
        }
        if (wanted <= nodes.capacity) {
            nodes.count = wanted;
            entries = nodes.entries;
        } else {
            auto* allocator = nodes.allocator;
            auto* replacement = static_cast<NativeActorAnimationNode**>(allocator->methods->reallocate(
                allocator, nodes.entries, static_cast<std::uint32_t>(wanted) * 4u));
            const auto bytes = allocator->methods->blockSize(allocator, replacement);
            if (replacement) {
                nodes.count = wanted;
                nodes.capacity = static_cast<std::int32_t>(bytes >> 2);
                nodes.entries = entries = replacement;
            } else {
                //The PE continues with its old buffer and requested index.
                //Do not report a successful registration for that unsafe OOM.
                entries = nodes.entries;
                if (index >= nodes.capacity)
                    throw std::runtime_error("Native graph registration failed growth before an out-of-bounds write");
            }
        }
        if (wanted > capturedCount) {
            std::memset(entries + capturedCount, 0,
                static_cast<std::uint32_t>(wanted - capturedCount) * 4u);
            entries = nodes.entries;
        }
    }
    retainedAssign(entries[index], node);
    return index;
}
void SetNativeActorGraphRoot(NativeActorAnimationGraph& graph, NativeActorAnimationNode* node) {
    retainedAssign(graph.root, node); //005b5348
}
NativeActorAnimationNode* FindNativeActorGraphNode(NativeActorAnimationGraph& graph, const char* name) {
    const auto id = FindNativeGameName(graph.animationNames, name);
    return id == -1 ? nullptr : graph.animationNodes.entries[id];
}
void CreateNativeActorNullController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr);
    if (!name) { graphFatal(0x384, "not found 'name' param"); return; }
    if (std::strcmp(block.BlockName(), "stub") == 0 &&
        FindNativeGameName(graph.animationNames, name) != -1) return; //case-sensitive native inner branch
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* node = static_cast<NativeActorAnimationNode*>(allocator->methods->allocate(allocator, 0x0c));
    if (node) {
        ConstructActorReference(*reference(node));
        node->methods = &nullMethods;
    }
    RegisterNativeActorGraphNode(graph, node, name); //NULL allocation is also registered
}
void CreateNativeActorSequenceController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr);
    const auto* parameter = block.GetStr("varname", nullptr);
    if (!parameter) { graphFatal(0x3de, "not found 'varname' param"); return; }
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* node = static_cast<NativeActorSequenceController*>(allocator->methods->allocate(allocator, 0x14));
    if (node) {
        ConstructActorReference(*reference(node));
        node->node.methods = &sequenceMethods; //005a5834: final table precedes AddParameter callbacks
        node->sequenceParameter = AddActorGraphParameter(graph, parameter, 8);
        node->globalTimeParameter = graph.globalTimeParameter;
    }
    if (name) RegisterNativeActorGraphNode(graph, node ? &node->node : nullptr, name);
    //An omitted name leaves the constructed object unregistered, as in the PE.
}
void CreateNativeActorFifoController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr);
    const auto* parameter = block.GetStr("varname", nullptr);
    if (!parameter) { graphFatal(0x3ec, "not found 'varname' param"); return; }
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* node = static_cast<NativeActorSequenceController*>(allocator->methods->allocate(allocator, 0x14));
    if (node) {
        ConstructActorReference(*reference(node));
        node->node.methods = &fifoMethods; //005a5f8c
        node->sequenceParameter = AddActorGraphInline(graph, parameter, 0x1c, 6);
        node->globalTimeParameter = graph.globalTimeParameter;
    }
    if (name) RegisterNativeActorGraphNode(graph, node ? &node->node : nullptr, name);
}
void CreateNativeActorHubController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005b16ec, no varname read
    if (!name) { graphFatal(0x429, "not found 'name' param"); return; }
    LocalString parameter;
    {
        LocalString suffix;
        AssignActorString(suffix.value, "var");
        LocalString first;
        AssignActorString(first.value, name);
        concatenateStrings(parameter.value, first.value, suffix.value);
    }
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorHubController*>(allocator->methods->allocate(allocator, 0x30));
    if (controller) {
        const auto* variable = block.GetBool("const", 0) ? nullptr : ActorStringText(parameter.value);
        ConstructActorReference(*reference(controller)); //005a69bc
        controller->node.methods = &hubMethods;
        controller->children.initialize(lrc_score_host::scoreAllocator);
        controller->defaults.initialize(lrc_score_host::scoreAllocator);
        controller->parameter = variable ? AddActorGraphParameter(graph, variable, 7) : -1;
    }
    const auto childId = block.FindName("child");
    if (childId != -1) {
        for (std::int32_t at = 0; at < block.BlockCount(); ++at) {
            const auto* childBlock = block.GetBlock(at);
            if (block.FindName(childBlock->BlockName()) != childId) continue;
            childBlock = block.GetBlock(at);
            const auto* childName = childBlock->GetStr("name", nullptr);
            if (!childName) { graphFatal(0x437, "<name> is not defined in hub child"); return; }
            auto* child = FindNativeActorGraphNode(graph, childName);
            if (!child) { missingChild(0x43d, childName); return; }
            const auto enabled = childBlock->GetBool("enabled", 1);
            const float weight = childBlock->GetReal("weight", 1.0f);
            addHubChild(*controller, child, enabled, weight); //native allocation failure reaches this dereference
        }
    }
    RegisterNativeActorGraphNode(graph, controller ? &controller->node : nullptr, name);
}
void CreateNativeActorTransitionController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005b0820
    const auto* supplied = block.GetStr("varname", nullptr);
    LocalString parameter(true);
    if (!name) { graphFatal(0x477, "not found 'name' param"); return; }
    buildControllerParameter(parameter.value, name, supplied);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorTransitionController*>(allocator->methods->allocate(allocator, 0x20));
    if (controller) {
        ConstructActorReference(*reference(controller)); //005a7784
        controller->node.methods = &transitionMethods;
        controller->children[0] = controller->children[1] = nullptr;
        controller->parameter = AddActorGraphParameter(graph, ActorStringText(parameter.value), 3);
        controller->duration = controller->morph = 1.0f; //written after AddParameter callbacks
    }
    const auto* first = block.GetStr("node1", nullptr);
    if (first) {
        auto* child = FindNativeActorGraphNode(graph, first);
        if (!child) { missingChild(0x485, first); return; }
        retainedAssign(controller->children[0], child); //005a7a78
    }
    const auto* second = block.GetStr("node2", nullptr);
    if (second) {
        auto* child = FindNativeActorGraphNode(graph, second);
        if (!child) { missingChild(0x48e, second); return; }
        retainedAssign(controller->children[1], child);
    }
    controller->duration = block.GetReal("duration", 1.0f); //005a7b2c
    controller->morph = block.GetReal("morph", 1.0f); //005a7b38
    RegisterNativeActorGraphNode(graph, &controller->node, name);
}
void CreateNativeActorBitSwitchController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005afe9c
    const auto* supplied = block.GetStr("varname", nullptr);
    LocalString parameter(true);
    if (!name) { graphFatal(0x4a1, "not found 'name' param"); return; }
    buildControllerParameter(parameter.value, name, supplied);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorBitSwitchController*>(allocator->methods->allocate(allocator, 0x2c));
    if (controller) {
        const auto mask = static_cast<std::uint32_t>(block.GetInt("maskAnd", 0));
        const auto expected = static_cast<std::uint32_t>(block.GetInt("maskEq", 0));
        ConstructActorReference(*reference(controller)); //005a7b44
        controller->node.methods = &bitSwitchMethods;
        controller->children[0] = controller->children[1] = nullptr;
        controller->fifo = nullptr;
        controller->mask = mask;
        controller->expected = expected;
        controller->parameter = AddActorGraphParameter(graph, ActorStringText(parameter.value), 2);
        //constructor does not initialize durations+18/+1c
    }
    const auto* firstName = block.GetStr("node1", nullptr);
    if (!firstName) { graphFatal(0x4ae, "node1 not defined!"); return; }
    auto* first = FindNativeActorGraphNode(graph, firstName);
    if (!first) { missingChild(0x4b4, firstName); return; }
    const auto* secondName = block.GetStr("node2", nullptr);
    if (!secondName) { graphFatal(0x4ba, "node1 not defined!"); return; } //original shared literal
    auto* second = FindNativeActorGraphNode(graph, secondName);
    if (!second) { missingChild(0x4bf, secondName); return; }
    const auto* fifoName = block.GetStr("fifo", nullptr);
    if (!fifoName) { graphFatal(0x4c5, "node1 not defined!"); return; }
    auto* fifo = FindNativeActorGraphNode(graph, fifoName);
    if (!fifo) { missingChild(0x4ca, fifoName, "blend node <%s> (fifo) not found!"); return; }
    const auto alias = GameActorGraphServices::Required().classes.fifoFactoryAlias;
    if (!fifo->methods->reference.isClass(reference(fifo), alias)) {
        missingChild(0x4ce, fifoName, "blend node <%s> is not fifo3!");
        return;
    }
    const float firstDuration = block.GetReal("morph1", 0.0f);
    const float secondDuration = block.GetReal("morph2", 0.0f);
    retainedAssign(controller->children[0], first); //005a7e70, both references before duration stores
    retainedAssign(controller->children[1], second);
    controller->durations[0] = firstDuration;
    controller->durations[1] = secondDuration;
    retainedAssign(controller->fifo, fifo); //005a7f68
    RegisterNativeActorGraphNode(graph, &controller->node, name);
}
void CreateNativeActorKeyedController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005b222c
    const auto* supplied = block.GetStr("varname", nullptr);
    LocalString parameter(true);
    if (!name) { graphFatal(0x3ba, "not found 'name' param"); return; }
    buildControllerParameter(parameter.value, name, supplied);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorKeyedController*>(allocator->methods->allocate(allocator, 0x20));
    if (controller) {
        ConstructActorReference(*reference(controller)); //005a7ff8
        controller->node.methods = &keyedMethods;
        controller->children.initialize(lrc_score_host::scoreAllocator);
        controller->parameter = AddActorGraphParameter(graph, ActorStringText(parameter.value), 1);
    }
    const auto childId = block.FindName("child");
    if (childId != -1) {
        for (std::int32_t at = 0; at < block.BlockCount(); ++at) {
            const auto* childBlock = block.GetBlock(at);
            if (block.FindName(childBlock->BlockName()) != childId) continue;
            childBlock = block.GetBlock(at);
            const auto* childName = childBlock->GetStr("name", nullptr);
            if (!childName) { graphFatal(0x3cb, "<name> is not defined in hub child"); return; }
            auto* child = FindNativeActorGraphNode(graph, childName);
            if (!child) { missingChild(0x3d1, childName); return; }
            const float key = childBlock->GetReal("val", 0.0f);
            addKeyedChild(*controller, child, key);
        }
    }
    RegisterNativeActorGraphNode(graph, controller ? &controller->node : nullptr, name);
}
void CreateNativeActorLinearController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005b2920
    const auto* supplied = block.GetStr("varname", nullptr);
    LocalString parameter(true);
    if (!name) { graphFatal(0x395, "not found 'name' param"); return; }
    buildControllerParameter(parameter.value, name, supplied);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorLinearController*>(allocator->methods->allocate(allocator, 0x20));
    if (controller) {
        ConstructActorReference(*reference(controller)); //005a508c
        controller->node.methods = &linearMethods;
        controller->children.initialize(lrc_score_host::scoreAllocator);
        controller->parameter = AddActorGraphParameter(graph, ActorStringText(parameter.value), 1);
    }
    const auto childId = block.FindName("child");
    if (childId != -1) {
        for (std::int32_t at = 0; at < block.BlockCount(); ++at) {
            const auto* childBlock = block.GetBlock(at);
            if (block.FindName(childBlock->BlockName()) != childId) continue;
            childBlock = block.GetBlock(at);
            const auto* childName = childBlock->GetStr("name", nullptr);
            if (!childName) { graphFatal(0x3a6, "<name> is not defined in hub child"); return; }
            auto* child = FindNativeActorGraphNode(graph, childName);
            if (!child) { missingChild(0x3ac, childName); return; }
            const float minimum = childBlock->GetReal("start", 0.0f); //009c446c
            const float maximum = childBlock->GetReal("end", 1.0f); //009c6224
            addLinearChild(*controller, child, minimum, maximum);
        }
    }
    RegisterNativeActorGraphNode(graph, controller ? &controller->node : nullptr, name);
}
void CreateNativeActorRandomController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005b1b74
    const auto* supplied = block.GetStr("varname", nullptr);
    LocalString parameter(true);
    if (!name) { graphFatal(0x3fb, "not found 'name' param"); return; }
    buildControllerParameter(parameter.value, name, supplied);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorRandomController*>(allocator->methods->allocate(allocator, 0x24));
    if (controller) {
        ConstructActorReference(*reference(controller)); //005a613c
        controller->node.methods = &randomMethods;
        controller->children.initialize(lrc_score_host::scoreAllocator);
        const auto* variable = ActorStringText(parameter.value);
        controller->selectedParameter = AddActorGraphParameter(graph, variable, 2);
        LocalString repeats;
        auto* stringAllocator = repeats.value.allocator; //capture after first AddParameter
        auto* buffer = static_cast<char*>(stringAllocator->methods->reallocate(stringAllocator, nullptr, 1));
        const auto bytes = stringAllocator->methods->blockSize(stringAllocator, buffer); //also NULL
        if (buffer) {
            repeats.value.characters = buffer;
            repeats.value.capacity = static_cast<std::int32_t>(bytes);
            repeats.value.count = 1;
            *buffer = 0;
            const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(variable));
            lrc_score_host::formatString(&repeats.value, 0x80, "repcnt_%s", &argument);
        }
        controller->repeatsParameter = AddActorGraphParameter(graph, ActorStringText(repeats.value), 2);
    }
    const auto* weights = block.FindNextBlock(block.FindName("weight"), -1);
    if (weights) {
        for (std::int32_t at = 0; at < weights->ParamCount(); ++at) {
            if (weights->GetParamType(at) != foundation::ParamType::Real) continue;
            auto* child = FindNativeActorGraphNode(graph, weights->ParamName(at));
            if (!child) continue; //the original silently skips unresolved weight parameters
            const float probability = weights->GetReal(at);
            addRandomChild(*controller, child, probability, 1);
        }
        const auto* maximum = block.FindNextBlock(block.FindName("maxrepeat"), -1);
        if (maximum) {
            for (auto at = controller->children.count - 1; at >= 0; --at) {
                const char* childName = nullptr;
                auto* child = controller->children.entries[at].node;
                for (auto graphAt = graph.animationNodes.count - 1; graphAt >= 0; --graphAt) {
                    if (graph.animationNodes.entries[graphAt] != child) continue;
                    if (graphAt >= 0 && graphAt < graph.animationNames.count) //00698ac8
                        childName = reinterpret_cast<const char* const*>(
                            static_cast<std::uintptr_t>(graph.animationNames.names))[graphAt];
                    break;
                }
                const auto repeats = maximum->GetInt(childName, controller->children.entries[at].maximumRepeats);
                controller->children.entries[at].maximumRepeats = repeats;
            }
        }
    } //maxrepeat is only read when the weight block exists
    normalizeRandom(controller, 0);
    RegisterNativeActorGraphNode(graph, controller ? &controller->node : nullptr, name);
}
void CreateNativeActorDirectSyncController(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    const auto* name = block.GetStr("name", nullptr); //005b0f18
    const auto* supplied = block.GetStr("varname", nullptr);
    LocalString parameter(true);
    if (!name) { graphFatal(0x44a, "not found 'name' param"); return; }
    buildControllerParameter(parameter.value, name, supplied);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* controller = static_cast<NativeActorDirectSyncController*>(allocator->methods->allocate(allocator, 0x44));
    if (controller) {
        ConstructActorReference(*reference(controller)); //005a6f6c
        controller->node.methods = &directMethods;
        controller->synchronization.methods = &directSynchronizationMethods;
        controller->children.initialize(lrc_score_host::scoreAllocator);
        controller->linkedNames.initialize(lrc_score_host::scoreAllocator);
        controller->configuration.initialize(lrc_score_host::scoreAllocator);
        controller->parameter = AddActorGraphParameter(graph, ActorStringText(parameter.value), 7);
    }
    const auto childId = block.FindName("child");
    if (childId != -1) {
        for (std::int32_t at = 0; at < block.BlockCount(); ++at) {
            const auto* childBlock = block.GetBlock(at);
            if (block.FindName(childBlock->BlockName()) != childId) continue;
            childBlock = block.GetBlock(at);
            const auto* childName = childBlock->GetStr("name", nullptr);
            const auto* linkedName = childBlock->GetStr("linked_to", nullptr); //both reads precede diagnostics
            if (!childName) { graphFatal(0x45c, "<name> is not defined in DirectSync child"); return; }
            if (!linkedName) { graphFatal(0x460, "<linked_to> is not defined in DirectSync child"); return; }
            auto* child = FindNativeActorGraphNode(graph, childName);
            if (!child) { missingChild(0x466, childName); return; }
            NativeActorDirectSyncConfiguration configuration;
            configuration.offset = childBlock->GetReal("offset", 0.0f);
            configuration.scale = childBlock->GetReal("scale", 1.0f);
            configuration.minimum = childBlock->GetReal("clamp0", 0.0f);
            configuration.maximum = childBlock->GetReal("clamp1", 0.999f); //native bits3f7fbe77
            addDirectChild(*controller, child, linkedName, configuration);
        }
    }
    RegisterNativeActorGraphNode(graph, controller ? &controller->node : nullptr, name);
}
void __fastcall CreateNativeActorGraphController(NativeActorAnimationGraph* graph,
    const foundation::DataBlock* block) {
    pushNamedContext("ctrl: %s", block->GetStr("name", "n/a"));
    //005af68c rereads BlockName at each comparison, including the unknown tail.
    if (!_stricmp(block->BlockName(), "fifo")) CreateNativeActorSequenceController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "fifo3")) CreateNativeActorFifoController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "linear")) CreateNativeActorLinearController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "linearPoly")) CreateNativeActorKeyedController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "randomSwitch")) CreateNativeActorRandomController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "hub")) CreateNativeActorHubController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "directSync")) CreateNativeActorDirectSyncController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "planar")) {} //native deliberately has no factory here
    else if (!_stricmp(block->BlockName(), "null")) CreateNativeActorNullController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "stub")) CreateNativeActorNullController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "blender")) CreateNativeActorTransitionController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "BIS")) CreateNativeActorBitSwitchController(*graph, *block);
    else if (!_stricmp(block->BlockName(), "alignNode")) CreateNativeActorAlign(*graph, *block);
    else if (!_stricmp(block->BlockName(), "rotateNode")) CreateNativeActorRotate(*graph, *block);
    else static_cast<void>(block->BlockName());
    GameFoundationBridge::Required().Diagnostics().PopContext();
}
void CreateNativeActorGraphLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                               NativeActorAnimationResource* resource) {
    pushNamedContext("bnl: %s", block.GetStr("name", "n/a"));
    if (!_stricmp(block.BlockName(), "continuous")) CreateNativeActorContinuousLeaf(graph, block, resource);
    else if (!_stricmp(block.BlockName(), "single")) CreateNativeActorSingleLeaf(graph, block, resource);
    else if (!_stricmp(block.BlockName(), "still")) CreateNativeActorStillLeaf(graph, block, resource);
    else if (!_stricmp(block.BlockName(), "parametric")) CreateNativeActorParametricLeaf(graph, block, resource);
    else static_cast<void>(block.BlockName());
    GameFoundationBridge::Required().Diagnostics().PopContext();
}

std::uint8_t __fastcall LoadNativeActorGraph(NativeActorAnimationGraph* graph,
    const foundation::DataBlock* block, const char* directory,
    const ScoreNativeTable<NativeActorAnimationResource*>* external) {
    //005ade98. Local Tab's destructor frees its buffer, not the mask objects;
    //the early missing-a2d return therefore preserves the original mask leak.
    LocalTable<NativeActorGraphNodeMask*> masks(lrc_score_host::defaultAllocator);
    if (block->GetBool("dont_use_anim", 0)) {
        SetNativeActorGraphRoot(*graph, nullptr);
        return 1;
    }
    graph->globalTimeParameter = AddActorGraphParameter(*graph, "::GlobalTime", 3);
    const auto maskNameId = block->FindName("nodeMask");
    const auto nodeNameId = block->FindName("node");
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* child = block->GetBlock(at);
        if (block->FindName(child->BlockName()) != maskNameId) continue;
        child = block->GetBlock(at);
        auto* allocator = lrc_score_host::defaultAllocator;
        auto* mask = static_cast<NativeActorGraphNodeMask*>(allocator->methods->allocate(allocator, 0x30));
        if (!mask) throw std::runtime_error("Native actor graph dereferences a failed mask allocation");
        InitializeActorNameMap(mask->nodes, GameFoundationBridge::Required().RequiredDefaultAllocator(), 1);
        mask->name = {0, 0, nullptr, lrc_score_host::stringAllocator};
        if (!mask->name.allocator) mask->name.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
        mask->cached = nullptr;
        AssignActorString(mask->name, child->GetStr("name", ""));
        for (std::int32_t parameter = 0; parameter < child->ParamCount(); ++parameter) {
            if (child->GetParamType(parameter) == foundation::ParamType::String &&
                child->FindName(child->ParamName(parameter)) == nodeNameId)
                AddNativeGameName(mask->nodes, child->GetStr(parameter));
        }
        appendRecord(masks.value, mask, 8);
    }
    const auto leafGroupId = block->FindName("AnimBlendNodeLeaf");
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* group = block->GetBlock(at);
        if (block->FindName(group->BlockName()) != leafGroupId) continue;
        group = block->GetBlock(at);
        LocalString filename(true);
        NativeActorAnimationResource* resource;
        if (external) {
            const auto id = group->GetInt("a2d_id", -1);
            if (id < 0 || id >= external->count) continue;
            resource = external->entries[id];
            AddActorReference(reference(resource)); //native has no NULL guard
            pushFormattedContext("a2d id: %d", id);
        } else {
            AssignActorString(filename.value, group->GetStr("a2d", ""));
            if (filename.value.count <= 1) {
                auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
                diagnostics.SetContext(graphSource, 0x257); //005af37e, not guessed source line
                diagnostics.FatalImmediate("a2d not defined for block #%d", at);
                return 0;
            }
            resolveRelativeFilename(filename.value, directory);
            resource = LoadNativeActorAnimation(ActorStringText(filename.value));
            if (!resource) continue;
            pushNamedContext("a2d: %s", ActorStringText(filename.value));
        }
        for (std::int32_t mask = 0; mask < masks.value.count; ++mask) clearMaskCache(masks.value, mask);
        for (std::int32_t leaf = 0; leaf < group->BlockCount(); ++leaf) {
            const auto* child = group->GetBlock(leaf);
            const auto* requested = child->GetStr("apply_node_mask", nullptr);
            if (!requested) {
                CreateNativeActorGraphLeaf(*graph, *child, resource);
                continue;
            }
            NativeActorGraphNodeMask* mask = nullptr;
            for (std::int32_t index = 0; index < masks.value.count; ++index) {
                auto* candidate = masks.value.entries[index];
                if (!std::strcmp(ActorStringText(candidate->name), requested)) { mask = candidate; break; }
            }
            if (!mask) continue;
            auto* selected = mask->cached;
            if (!selected) {
                if (external) {
                    selected = CreateMaskedNativeActorAnimation(resource, &mask->nodes);
                    mask->cached = selected;
                    AddActorReference(reference(selected)); //native no NULL guard
                    selected = mask->cached;
                } else {
                    selected = LoadMaskedNativeActorAnimation(ActorStringText(filename.value), &mask->nodes);
                    mask->cached = selected;
                }
            }
            CreateNativeActorGraphLeaf(*graph, *child, selected);
        }
        GameFoundationBridge::Required().Diagnostics().PopContext();
        if (resource) ReleaseActorReference(reference(resource));
    }
    for (std::int32_t at = 0; at < masks.value.count; ++at) {
        clearMaskCache(masks.value, at);
        if (masks.value.entries[at]) destroyMask(masks.value.entries[at]);
    }
    masks.ClearBuffer(); //free and clear before constructing controllers
    const auto controllerGroupId = block->FindName("AnimBlendCtrl");
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* group = block->GetBlock(at);
        if (block->FindName(group->BlockName()) != controllerGroupId) continue;
        group = block->GetBlock(at);
        if (!group->GetBool("use", 1)) continue;
        for (std::int32_t node = 0; node < group->BlockCount(); ++node)
            CreateNativeActorGraphController(graph, group->GetBlock(node));
    }
    const auto* name = block->GetStr("root", nullptr);
    if (!name) { graphFatal(0x2ad, "'root' not defined!"); return 0; }
    auto* root = FindNativeActorGraphNode(*graph, name);
    if (!root) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(graphSource, 0x2b3);
        diagnostics.FatalImmediate("root node '%s' not found!", name);
        return 0;
    }
    SetNativeActorGraphRoot(*graph, root);
    return 1;
}

}
