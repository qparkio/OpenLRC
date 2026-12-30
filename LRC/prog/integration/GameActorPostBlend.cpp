#include "GameActorPostBlend.h"
#include "GameActorStorage.h"
#include "GameActorGraph.h"
#include "GameActorLeaves.h"
#include "GameFoundationBridge.h"
#include "anim_v20/AnimPostBlendMath.h"
#include <cstring>
#include <string>

extern "C" int __cdecl _purecall();

namespace {
using namespace lrc::game;
constexpr char objectName[] = "DObject"; //009f8ddc
constexpr char postBlendName[] = "AnimPostBlendCtrl"; //009e3ee0
constexpr char postBlendSource[] = "../..\\prog/engine/anim_v20\\anim_post_blend_ctrl.cpp"; //009e3efc
constexpr char graphSource[] = "../..\\prog/engine/anim_v20\\anim_graph.cpp"; //009e2ef8
template<class T> NativeActorReferenceObject* reference(T* object) {
    return reinterpret_cast<NativeActorReferenceObject*>(object);
}

namespace post = dagor::animation::postblend;

void alignEuler(NativeActorAlignController* node, const NativeScoreVector* degrees) {
    const auto basis = post::eulerOffset({degrees->x, degrees->y, degrees->z});
    node->offset = {};
    std::copy(basis.begin(), basis.end(), node->offset.columns);
}

void __fastcall alignApply(NativeActorPostBlendNode* base, void*, NativeActorAnimationState* state,
                           float weight, NativeActorGeometryTree* tree) {
    const auto& node = *reinterpret_cast<NativeActorAlignController*>(base);
    const auto* indices = reinterpret_cast<const int*>(state->methods->inlineWords(state, node.inlineParameter));
    if (!(weight > .001f) || !indices || !tree->nodes) return;
    const int target = indices[0], source = indices[1];
    if (target < 0 || target >= tree->count || source < 0 || source >= tree->count) return;
    CalculateActorGeometryThrough(tree, nullptr, target);
    CalculateActorGeometryThrough(tree, nullptr, source);
    InvalidateActorGeometryAfter(*tree, target);
    auto& destination = tree->nodes[target];
    post::applyAlignment(destination.world.columns, tree->nodes[source].world.columns,
                         node.offset.columns, destination.local.columns, weight);
}

void __fastcall rotateApply(NativeActorPostBlendNode* base, void*, NativeActorAnimationState* state,
                            float weight, NativeActorGeometryTree* tree) {
    const auto& node = *reinterpret_cast<NativeActorRotateController*>(base);
    const int count = node.targets.count;
    if (!(weight > .001f) || count <= 0 || !tree->nodes) return;
    const auto* indices = reinterpret_cast<const int*>(state->methods->inlineWords(state, node.inlineParameter));
    if (!indices || indices[0] < 0) return;

    const float value = state->methods->getFloat(state, node.angleParameter);
    const float angle = float((double(value) * node.multiplier + node.addition) / count);
    const double course = (double(state->methods->getFloat(state, node.courseParameter))
                           + node.courseAddition) * post::pi / 180.0;
    const auto turn = post::rotateAboutAxis(angle, course);
    for (int i = 0; i < count; ++i) {
        const int target = indices[i];
        if (target < 0 || target >= tree->count) continue;
        CalculateActorGeometryThrough(tree, nullptr, target);
        post::applyRotation(tree->nodes[target].world.columns, turn, weight);
        InvalidateActorGeometryAfter(*tree, target);
    }
}

std::int32_t __cdecl compareIndices(const void* first, const void* second) { //005bafb4
    const auto a = *static_cast<const std::int32_t*>(first);
    const auto b = *static_cast<const std::int32_t*>(second);
    if (a == -1) return b == -1 ? 0 : 1;
    if (b == -1) return -1;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
void __fastcall alignBind(NativeActorPostBlendNode* base, void*, NativeActorAnimationState* state,
                         NativeActorGeometryTree* tree) { //005c0488
    auto* node = reinterpret_cast<NativeActorAlignController*>(base);
    auto* indices = reinterpret_cast<std::int32_t*>(state->methods->inlineWords(state, node->inlineParameter));
    if (!indices) return;
    const auto* target = ActorStringText(node->target);
    auto targetIndex = std::strcmp(target, "::root") == 0 ? 0 : FindActorGeometryIndex(*tree, target);
    indices[0] = targetIndex;
    const auto* source = ActorStringText(node->source);
    const auto sourceIsRoot = std::strcmp(source, "::root") == 0;
    const auto sourceIndex = sourceIsRoot ? 0 : FindActorGeometryIndex(*tree, source);
    if (!sourceIsRoot) targetIndex = indices[0]; //reload after lookup
    indices[1] = sourceIndex;
    if (targetIndex >= tree->count) indices[0] = -1;
    if (sourceIndex >= tree->count) indices[1] = -1;
}
void __fastcall rotateBind(NativeActorPostBlendNode* base, void*, NativeActorAnimationState* state,
                          NativeActorGeometryTree* tree) { //005c0370
    auto* node = reinterpret_cast<NativeActorRotateController*>(base);
    auto* indices = reinterpret_cast<std::int32_t*>(state->methods->inlineWords(state, node->inlineParameter));
    if (!indices) return;
    for (std::int32_t at = 0; at < node->targets.count; ++at) {
        const auto* text = ActorStringText(node->targets.entries[at]);
        const auto index = std::strcmp(text, "::root") == 0 ? 0 : FindActorGeometryIndex(*tree, text);
        indices[at] = index;
        if (index >= tree->count) indices[at] = -1;
    }
    if (node->targets.count > 1) SortNativeActorRecords(indices, static_cast<std::uint32_t>(node->targets.count), 4, &compareIndices);
}

const NativeActorPostBlendNodeMethods& baseMethods();
void destroyBase(NativeActorPostBlendNode* node) { //005bad6c
    node->methods = &baseMethods();
    if (node->weightSlot != -1) {
        RemoveNativeActorPostBlend(*node->graph, node->weightSlot, node);
        node->weightSlot = -1; //store AFTER the release callback
    }
    DestroyActorReference(*reference(node));
}
void __fastcall baseDestroy(NativeActorReferenceObject* object, void*, std::uint32_t flags) { //005bac88
    destroyBase(reinterpret_cast<NativeActorPostBlendNode*>(object));
    if (flags & 1u) GameFoundationBridge::Required().ReleaseAnyMemory(object);
}
void __fastcall alignDestroy(NativeActorReferenceObject* object, void*, std::uint32_t flags) { //005baca8
    auto* node = reinterpret_cast<NativeActorAlignController*>(object);
    if (node->source.characters) node->source.allocator->methods->release(node->source.allocator, node->source.characters);
    if (node->target.characters) node->target.allocator->methods->release(node->target.allocator, node->target.characters);
    destroyBase(&node->node);
    if (flags & 1u) GameFoundationBridge::Required().ReleaseAnyMemory(object);
}
void __fastcall rotateDestroy(NativeActorReferenceObject* object, void*, std::uint32_t flags) { //005badec
    auto* node = reinterpret_cast<NativeActorRotateController*>(object);
    for (std::int32_t at = 0; at < node->targets.count; ++at) {
        auto& name = node->targets.entries[at];
        if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
    }
    if (node->targets.entries) node->targets.allocator->methods->release(node->targets.allocator, node->targets.entries);
    destroyBase(&node->node);
    if (flags & 1u) GameFoundationBridge::Required().ReleaseAnyMemory(object);
}
void __fastcall clearNode(NativeActorReferenceObject*, void*) {} //00453994
void __fastcall traceNode(NativeActorReferenceObject* node, void*) { node->flags |= 1u; } //006881e0
void __fastcall untraceNode(NativeActorReferenceObject* node, void*) { node->flags &= ~1u; } //00688280
std::uint8_t __fastcall baseClass(NativeActorReferenceObject*, void*, std::uint32_t id) { //005baed4
    auto& classes = GameActorGraphServices::Required().classes;
    return id == classes.postBlend || id == classes.postBlendBase;
}
std::uint8_t __fastcall alignClass(NativeActorReferenceObject*, void*, std::uint32_t id) { //005baf0c
    auto& classes = GameActorGraphServices::Required().classes;
    return id == classes.align || id == classes.postBlend || id == classes.postBlendBase;
}
std::uint8_t __fastcall rotateClass(NativeActorReferenceObject*, void*, std::uint32_t id) { //005baf60
    auto& classes = GameActorGraphServices::Required().classes;
    return id == classes.rotate || id == classes.postBlend || id == classes.postBlendBase;
}
const char* __fastcall className(NativeActorReferenceObject*, void*) { return objectName; } //00688220
const char* __fastcall kind(NativeActorReferenceObject*, void*) { return postBlendName; } //005baecc
std::uint32_t __fastcall queryNode(NativeActorAnimationNode*, void*, std::uint32_t) { return 0; } //0048fda8,RET4
void __fastcall initializeNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*) {} //004010c4,RET4
std::uint8_t __fastcall containsNode(NativeActorAnimationNode* self, void*, NativeActorAnimationState*,
                                   NativeActorAnimationNode* other) { return self == other; } //005a4990
float __fastcall durationNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 1.0f; } //005a49a0
void __fastcall timeNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) {} //0070310c,RET8
float __fastcall zeroNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 0.0f; } //005a49ac
float __fastcall syncNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float value) { return value; } //005a49b8
void __fastcall resumeNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::uint8_t) {} //0070310c
std::uint8_t __fastcall tagNode(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::int32_t) { return 0; } //0049627c
void __fastcall evaluateNode(NativeActorAnimationNode* base, void*, NativeActorAnimationState*,
                             float weight, NativeActorBlendContext*) {
    const auto& node = *reinterpret_cast<NativeActorPostBlendNode*>(base);
    const int slot = node.weightSlot;
    if (node.graph && slot >= 0 && slot < node.graph->postBlendWeightCount && node.graph->postBlendWeights)
        node.graph->postBlendWeights[slot] += weight;
}
template<class T> std::uintptr_t word(T function) { return reinterpret_cast<std::uintptr_t>(function); }
NativeActorPostBlendNodeMethods makeMethods(std::uint32_t type) {
    NativeActorPostBlendNodeMethods table{};
    auto& m = table.node;
    m.reference.destroy = reinterpret_cast<decltype(m.reference.destroy)>(type == 1 ? &alignDestroy : type == 2 ? &rotateDestroy : &baseDestroy);
    m.reference.unknown04[0] = type ? word(&clearNode) : word(&_purecall);
    m.reference.unknown04[1] = word(&traceNode);
    m.reference.unknown04[2] = word(&untraceNode);
    m.reference.isClass = reinterpret_cast<decltype(m.reference.isClass)>(type == 1 ? &alignClass : type == 2 ? &rotateClass : &baseClass);
    m.reference.className = reinterpret_cast<decltype(m.reference.className)>(&className);
    m.query18 = reinterpret_cast<decltype(m.query18)>(&queryNode);
    m.evaluate = type ? reinterpret_cast<decltype(m.evaluate)>(&evaluateNode) : reinterpret_cast<decltype(m.evaluate)>(&_purecall);
    m.initialize = type ? reinterpret_cast<decltype(m.initialize)>(&initializeNode) : reinterpret_cast<decltype(m.initialize)>(&_purecall);
    m.contains = reinterpret_cast<decltype(m.contains)>(&containsNode);
    m.duration = reinterpret_cast<decltype(m.duration)>(&durationNode);
    m.setNormalizedTime = reinterpret_cast<decltype(m.setNormalizedTime)>(&timeNode);
    m.normalizedTime = reinterpret_cast<decltype(m.normalizedTime)>(&zeroNode);
    m.resetTime = reinterpret_cast<decltype(m.resetTime)>(&timeNode);
    m.timeToSync = reinterpret_cast<decltype(m.timeToSync)>(&syncNode);
    m.resume = reinterpret_cast<decltype(m.resume)>(&resumeNode);
    m.hasTag = reinterpret_cast<decltype(m.hasTag)>(&tagNode);
    table.kind = reinterpret_cast<decltype(table.kind)>(&kind);
    table.bindTree = type ? reinterpret_cast<decltype(table.bindTree)>(type == 1 ? &alignBind : &rotateBind) : reinterpret_cast<decltype(table.bindTree)>(&_purecall);
    table.apply = type ? reinterpret_cast<decltype(table.apply)>(type == 1 ? &alignApply : &rotateApply) : reinterpret_cast<decltype(table.apply)>(&_purecall);
    return table;
}
const NativeActorPostBlendNodeMethods& baseMethods() { static const auto table = makeMethods(0); return table; } //009e3dc0
const NativeActorPostBlendNodeMethods& alignMethods() { static const auto table = makeMethods(1); return table; } //009e3e20
const NativeActorPostBlendNodeMethods& rotateMethods() { static const auto table = makeMethods(2); return table; } //009e3e80
void constructBase(NativeActorPostBlendNode& node, NativeActorAnimationGraph& graph) { //005bda3c
    ConstructActorReference(*reference(&node));
    node.methods = &baseMethods(); //native intermediate009e18c0 has no intervening call
    node.graph = &graph;
    node.weightSlot = -1;
    try {
        node.weightSlot = RegisterNativeActorPostBlend(graph, &node);
    } catch (...) {
        DestroyActorReference(*reference(&node));
        throw;
    }
}
template<class Node, class... Params>
Node* createController(Node* (*construct)(Node*, NativeActorAnimationGraph&, Params...),
                       NativeActorAnimationGraph& graph, Params... params) {
    auto* memory = lrc_score_host::temporaryAllocator;
    void* buffer = memory->methods->allocate(memory, sizeof(Node));
    if (!buffer) throw std::bad_alloc();
    auto* controller = new(buffer) Node{};
    controller->node.weightSlot = -1;
    try {
        return construct(controller, graph, params...);
    } catch (...) {
        if (controller->node.weightSlot >= 0)
            RemoveNativeActorPostBlend(graph, controller->node.weightSlot, &controller->node);
        else
            memory->methods->release(memory, buffer);
        throw;
    }
}
void missing(std::int32_t line, const char* text) {
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(postBlendSource, line);
    diagnostics.FatalImmediate(text);
}
} //namespace

namespace lrc::game {

std::int32_t FindActorGeometryIndex(NativeActorGeometryTree& tree, const char* name) { //00703804
    for (std::int32_t at = 0; at < tree.count; ++at)
        if (!_stricmp(tree.nodes[at].name, name)) return at;
    return -1;
}
void InvalidateActorGeometryAfter(NativeActorGeometryTree& tree, std::int32_t index) { //00703e80
    auto boundary = index < -1 ? -1 : index;
    if (tree.invalidated <= boundary) boundary = tree.invalidated;
    tree.invalidated = boundary;
}
std::int32_t RegisterNativeActorPostBlend(NativeActorAnimationGraph& graph, NativeActorPostBlendNode* node) { //005aa4f8
    auto& table = graph.postBlendNodes;
    const auto capturedCount = table.count;
    auto* captured = table.entries;
    std::int32_t at = 0;
    for (; at < capturedCount; ++at) if (!captured[at]) break;
    if (at < capturedCount) {
        if (node) AddActorReference(reference(node));
        auto* old = captured[at]; //read after the temporary Ptr callback
        captured[at] = node;
        if (node) AddActorReference(reference(node));
        if (old) ReleaseActorReference(reference(old));
        if (node) ReleaseActorReference(reference(node));
        return at; //vacant reuse preserves allocation and size
    }
    if (unsigned(capturedCount) >= INT32_MAX / sizeof(float)) throw std::bad_alloc();
    auto* memory = lrc_score_host::scoreAllocator;
    auto* weights = static_cast<float*>(memory->methods->allocate(memory, (capturedCount + 1) * sizeof(float)));
    if (!weights) throw std::bad_alloc();
    try {
        at = AppendActorRecord(table, node, 16);
    } catch (...) {
        memory->methods->release(memory, weights);
        throw;
    }
    std::fill_n(weights, table.count, 0.0f);
    if (graph.postBlendWeights) memory->methods->release(memory, graph.postBlendWeights);
    graph.postBlendWeights = weights;
    graph.postBlendWeightCount = table.count;
    if (node) AddActorReference(reference(node));
    return at;
}
void RemoveNativeActorPostBlend(NativeActorAnimationGraph& graph, std::int32_t index,
                               NativeActorPostBlendNode* expected) { //005aa708
    auto& table = graph.postBlendNodes;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    if (index < 0 || index >= table.count) {
        diagnostics.SetContext(graphSource, 0xcf);
        diagnostics.FatalImmediate("invalid id=%d, n=%p (pbCtrl.count=%d)", index, expected, table.count);
        return;
    }
    auto* captured = table.entries;
    auto* old = captured[index];
    if (old && old != expected) {
        diagnostics.SetContext(graphSource, 0xd3);
        diagnostics.FatalImmediate("invalid id=%d, n=%p (pbCtrl[%d]=%p)", index, expected, index, table.entries[index]);
        return;
    }
    old = captured[index];
    captured[index] = nullptr;
    if (old) ReleaseActorReference(reference(old));
}
NativeActorAlignController* ConstructNativeActorAlign(NativeActorAlignController* node,
    NativeActorAnimationGraph& graph, const char* variable) { //005bd810
    constructBase(node->node, graph);
    node->node.methods = &alignMethods();
    node->target = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!node->target.allocator) node->target.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
    node->source = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!node->source.allocator) node->source.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
    node->inlineParameter = AddActorGraphInline(graph, variable, 8, 5);
    node->offset = {};
    node->offset.columns[0] = node->offset.columns[4] = node->offset.columns[8] = 1.0f;
    return node;
}
NativeActorRotateController* ConstructNativeActorRotate(NativeActorRotateController* node,
    NativeActorAnimationGraph& graph, const char* angle, const char* course) { //005c0260
    constructBase(node->node, graph);
    node->node.methods = &rotateMethods();
    node->targets.initialize(lrc_score_host::scoreAllocator);
    node->inlineParameter = -1;
    node->angleParameter = AddActorGraphParameter(graph, angle, 1);
    node->courseParameter = AddActorGraphParameter(graph, course, 1);
    node->addition = node->courseAddition = 0.0f;
    node->multiplier = 1.0f;
    return node;
}
void CreateNativeActorAlign(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) { //005bccd0
    const auto* name = block.GetStr("name", nullptr);
    if (!name) { missing(0x57, "not found 'name' param"); return; }
    const auto variable = std::string("var") + name;
    auto* node = createController(ConstructNativeActorAlign, graph, variable.c_str());
    AssignActorString(node->target, block.GetStr("targetNode", ""));
    AssignActorString(node->source, block.GetStr("srcNode", ""));
    const auto rotation = block.GetPoint3("rot_euler", {0.0f,0.0f,0.0f});
    NativeScoreVector euler{rotation.x,rotation.y,rotation.z};
    alignEuler(node, &euler);
    RegisterNativeActorGraphNode(graph, reinterpret_cast<NativeActorAnimationNode*>(node), name);
}
void CreateNativeActorRotate(NativeActorAnimationGraph& graph, const foundation::DataBlock& block) { //005bfb90
    const auto* name = block.GetStr("name", nullptr);
    const auto* angle = block.GetStr("param", nullptr);
    const auto* course = block.GetStr("axis_course", nullptr);
    if (!name) { missing(0xd6, "not found 'name' param"); return; }
    if (!angle) { missing(0xda, "not found 'param' param"); return; }
    if (!course) { missing(0xde, "not found 'axis_course' param"); return; }
    const auto variable = std::string("var") + name;
    auto* node = createController(ConstructNativeActorRotate, graph, angle, course);
    node->multiplier = block.GetReal("kMul", 1.0f);
    node->addition = block.GetReal("kAdd", 0.0f);
    node->courseAddition = block.GetReal("kCourseAdd", 0.0f);
    const auto targetId = block.FindName("targetNode");
    for (std::int32_t at = 0; at < block.ParamCount(); ++at) {
        if (block.GetParamType(at) != foundation::ParamType::String || block.FindName(block.ParamName(at)) != targetId) continue;
        const int index = AppendActorSlot(node->targets, 8);
        auto& target = node->targets.entries[index];
        target = {0, 0, nullptr, lrc_score_host::stringAllocator};
        if (!target.allocator) target.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
        if (const auto* text = block.GetStr(at)) AssignActorString(target, text);
    }
    node->inlineParameter = AddActorGraphInline(graph, variable.c_str(), node->targets.count * 4, 5);
    RegisterNativeActorGraphNode(graph, reinterpret_cast<NativeActorAnimationNode*>(node), name);
}
} //namespace lrc::game
