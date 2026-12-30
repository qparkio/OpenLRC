#include "GameActorEngine.h"
#include "GameActorStorage.h"
#include "GameActorPostBlend.h"
#include "game/ScoreAffineTransform.h"
#include "game/GamePhysicalVector.h"
#include <memory>
#include "GameActorBlendContext.h"
#include "GameActorGraph.h"
#include "GameFoundationBridge.h"
#include "GameRenderCache.h"
#include "recovery/foundation_datablock_text.h"
#include "recovery/resource_paths.h"
#include "recovery/foundation_lifecycle.h"
#include "ScriptSys/NativeModuleLoader.h"
#include "recovery/managed_textures.h"
#include "include/native_dx9_driver_dispatch.h"
#include "Shaders/RenderElementCache.h"
#include <cstring>
#include <string_view>
#include <stdexcept>
#include <stdlib.h>

namespace {
using namespace lrc::game;
namespace foundation = lrc::foundation;
namespace resources = lrc::resources;
GameActorEngineServices* activeActorEngine;
using vehicle_math::Vector;
using vehicle_math::axis;

struct LocalActorString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit LocalActorString(const char* text = nullptr) {
        if (text) AssignActorString(value, text);
    }
    ~LocalActorString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    LocalActorString(const LocalActorString&) = delete;
};
struct ActorFile {
    lrc::foundation::FileSystemRegistry& files;
    lrc::foundation::FileHandle* handle;
    ~ActorFile() { if (handle) files.Close(handle); }
};
class ActorTextIncludes final : public lrc::foundation::TextIncludeReader {
public:
    explicit ActorTextIncludes(lrc::foundation::FileSystemRegistry& files) : files(files) {}
    bool Read(const char* path, std::string& destination) override {
        ActorFile file{files, files.Open(path, 0)};
        if (!file.handle) return false;
        const auto bytes = files.GetSize(*file.handle);
        if (bytes < 0) return false;
        destination.resize(static_cast<std::size_t>(bytes));
        if (bytes) lrc::foundation::ReadFile(*file.handle, destination.data(), bytes);
        return true;
    }
    lrc::foundation::FileSystemRegistry& files;
};
struct ActorByteTable {
    ScoreNativeTable<std::uint8_t> table;
    ActorByteTable() { table.initialize(lrc_score_host::defaultAllocator); }
    ~ActorByteTable() {
        if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    }
    void Append(const std::uint8_t* bytes, std::int32_t count) {
        //00682a44. The allocator can replace the live table; count is reloaded
        //after its two calls, before copying bytes and increasing the count.
        const auto needed = table.count + count;
        if (needed > table.capacity) {
            const auto requested = ((needed + 7) / 8) * 8;
            auto* allocator = table.allocator;
            auto* replacement = static_cast<std::uint8_t*>(allocator->methods->reallocate(
                allocator, table.entries, static_cast<std::uint32_t>(requested)));
            const auto capacity = allocator->methods->blockSize(allocator, replacement);
            if (!replacement) {
                lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                    &table.capacity, &table.count, table.allocator, table.count, count, 1, bytes, 8);
                return;
            }
            table.capacity = static_cast<std::int32_t>(capacity);
            table.entries = replacement;
        }
        std::memcpy(table.entries + table.count, bytes, static_cast<std::uint32_t>(count));
        table.count += count;
    }
};
NativeActorReferenceObject* reference(NativeActorAnimationNode* node) noexcept {
    return reinterpret_cast<NativeActorReferenceObject*>(node); // actual shared DObject prefix
}
void retainedAssign(NativeActorAnimationNode*& target, NativeActorAnimationNode* value) {
    // The temporary Ptr retains once, the assignment retains once more, and
    //the temporary releases after the old field. Keep callback order literal.
    if (value) AddActorReference(reference(value));
    auto* old = target;
    target = value;
    if (value) AddActorReference(reference(value));
    if (old) ReleaseActorReference(reference(old));
    if (value) ReleaseActorReference(reference(value));
}
NativeActorStateStorage& stateStorage(NativeActorAnimationState* state) noexcept {
    return *reinterpret_cast<NativeActorStateStorage*>(state); // actual005b9364 prefix
}
void __fastcall actorStateFlags(NativeActorAnimationState* state, void*, std::int32_t index,
                               std::int32_t value, std::int32_t mask) {
    auto& storage = stateStorage(state);
    storage.cells.entries[index].flags &= static_cast<std::uint16_t>(~mask);
    storage.cells.entries[index].flags |= static_cast<std::uint16_t>(value & mask);
}
std::int32_t __fastcall actorStateMaskedFlags(NativeActorAnimationState* state, void*,
                                             std::int32_t index, std::int32_t mask) {
    return static_cast<std::int16_t>(stateStorage(state).cells.entries[index].flags) & mask;
}
float __fastcall actorStateFloat(NativeActorAnimationState* state, void*, std::int32_t index) {
    return stateStorage(state).cells.entries[index].value.real;
}
void __fastcall actorStateSetFloat(NativeActorAnimationState* state, void*, std::int32_t index, float value) {
    stateStorage(state).cells.entries[index].value.real = value;
}
std::int32_t __fastcall actorStateTimeScale(NativeActorAnimationState* state, void*, std::int32_t index) {
    return stateStorage(state).cells.entries[index].timeScale;
}
void __fastcall actorStateBindTimeScale(NativeActorAnimationState* state, void*,
                                       std::int32_t index, std::int32_t binding) {
    stateStorage(state).cells.entries[index].timeScale = static_cast<std::int16_t>(binding);
}
std::uint32_t __fastcall actorStateBits(NativeActorAnimationState* state, void*, std::int32_t index) {
    return stateStorage(state).cells.entries[index].value.bits;
}
void __fastcall actorStateSetBits(NativeActorAnimationState* state, void*,
                                 std::int32_t index, std::uint32_t value) {
    stateStorage(state).cells.entries[index].value.bits = value;
}
NativeActorSequence* cloneActorSequence(const NativeActorSequence* source) {
    if (!source) return nullptr;
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* result = static_cast<NativeActorSequence*>(allocator->methods->allocate(allocator, 0x18));
    if (!result) return nullptr;
    result->items.allocator = source->items.allocator;
    result->items.capacity = result->items.count = 0;
    result->items.entries = nullptr;
    if (source->items.count) {
        allocator = result->items.allocator;
        auto* records = static_cast<NativeActorSequenceItem*>(allocator->methods->allocate(allocator,
            static_cast<std::uint32_t>(source->items.count) * 0x10u));
        const auto bytes = allocator->methods->blockSize(allocator, records);
        result->items.entries = records;
        if (records) {
            result->items.count = source->items.count;
            result->items.capacity = static_cast<std::int32_t>(bytes >> 4);
            auto count = result->items.count;
            for (std::int32_t at = 0; at < count; ++at) {
                auto* destination = result->items.entries + at;
                if (!destination) continue;
                const auto* item = source->items.entries + at;
                destination->node = item->node;
                if (destination->node) AddActorReference(reference(destination->node));
                std::memcpy(&destination->remaining, &item->remaining, 12);
                count = result->items.count;
            }
        }
    }
    result->mode = source->mode;
    std::memcpy(&result->blendStartTime, &source->blendStartTime, 4);
    return result;
}
std::uint32_t cloneActorInlineWords(std::uint32_t word) {
    if (!word) return 0;
    const auto* source = reinterpret_cast<const std::uint32_t*>(static_cast<std::uintptr_t>(word));
    auto* allocator = lrc_score_host::scoreAllocator;
    void* result = allocator->methods->allocate(allocator, *source);
    std::memcpy(result, source, *source);
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}
std::uint32_t* __fastcall actorStateInline(NativeActorAnimationState* state, void*, std::int32_t index) {
    return &stateStorage(state).cells.entries[index].value.bits;
}
NativeActorSequence* __fastcall actorStateSequence(NativeActorAnimationState* state, void*, std::int32_t index) {
    return stateStorage(state).cells.entries[index].value.sequence;
}
std::int32_t __fastcall actorStateEvent(NativeActorAnimationState* state, void*, std::int32_t event,
    NativeActorAnimationNode* node, std::int32_t first, std::int32_t second) {
    auto* handler = stateStorage(state).handler;
    return handler ? (*handler)->event(handler, event, node, first, second) : 0;
}
void __fastcall actorStateReset(NativeActorAnimationState* state, void*) { ResetActorAnimationState(stateStorage(state)); }
void __fastcall actorStateHandler(NativeActorAnimationState* state, void*, const NativeActorEngineChannelMethods** handler) {
    stateStorage(state).handler = handler;
}
void __fastcall actorStateUpdate(NativeActorAnimationState* state, void*, float dt) {
    UpdateActorAnimationState(stateStorage(state), dt);
}
NativeActorStateCell* __fastcall actorStateCapture(NativeActorAnimationState* state, void*) {
    return CaptureActorAnimationState(stateStorage(state));
}
void __fastcall actorStateRestore(NativeActorAnimationState* state, void*, const NativeActorStateCell* capture) {
    RestoreActorAnimationState(stateStorage(state), capture);
}
void __fastcall actorStateReleaseCapture(NativeActorAnimationState* state, void*, NativeActorStateCell* capture) {
    ReleaseActorAnimationCapture(stateStorage(state), capture);
}
// Every native009e3a20 slot is bound to its source body. Fastcall's dummy EDX
// leaves the thiscall stack arguments and RET counts intact on x86.
const NativeActorAnimationStateMethods actorStateMethods{
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::setFlags)>(&actorStateFlags),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::maskedFlags)>(&actorStateMaskedFlags),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::getFloat)>(&actorStateFloat),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::setFloat)>(&actorStateSetFloat),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::timeScale)>(&actorStateTimeScale),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::bindTimeScale)>(&actorStateBindTimeScale),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::getBits18)>(&actorStateBits),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::setBits1c)>(&actorStateSetBits),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::getBits20)>(&actorStateBits),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::setBits24)>(&actorStateSetBits),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::inlineWords)>(&actorStateInline),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::getBits2c)>(&actorStateBits),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::setBits30)>(&actorStateSetBits),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::sequence)>(&actorStateSequence),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::event)>(&actorStateEvent),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::initialize)>(&actorStateReset),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::setEventHandler)>(&actorStateHandler),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::update)>(&actorStateUpdate),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::capture)>(&actorStateCapture),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::restore)>(&actorStateRestore),
    reinterpret_cast<decltype(NativeActorAnimationStateMethods::releaseCapture)>(&actorStateReleaseCapture)
};
void releaseStateCells(NativeActorStateStorage& storage) {
    for (std::int32_t index = 0; index < storage.cells.count; ++index) {
        if (storage.types->entries[index] != 8) continue;
        auto* sequence = storage.cells.entries[index].value.sequence;
        if (sequence) DestroyActorSequence(sequence, 1); // cell word not cleared by native
    }
    if (storage.cells.entries) storage.cells.allocator->methods->release(storage.cells.allocator, storage.cells.entries);
    storage.cells.entries = nullptr;
    storage.cells.count = storage.cells.capacity = 0;
}
template<class T> void freeActorTable(ScoreNativeTable<T>& table) {
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
template<class T> NativeActorReferenceObject* actorReference(T* value) noexcept {
    return reinterpret_cast<NativeActorReferenceObject*>(value); // observed shared native prefix only
}
template<class T> void assignActorReference(T*& target, T* value) {
    if (value) AddActorReference(actorReference(value));
    struct TemporaryReference {
        T* pointer;
        ~TemporaryReference() { if (pointer) ReleaseActorReference(actorReference(pointer)); }
    } temporary{value}; //same input Ptr unwind004* labels as the native call
    auto* old = target;
    target = value;
    if (value) AddActorReference(actorReference(value));
    if (old) ReleaseActorReference(actorReference(old));
}
template<class T> void copyActorReference(T*& target, T* value) {
    auto* old = target;
    target = value;
    if (value) AddActorReference(actorReference(value));
    if (old) ReleaseActorReference(actorReference(old));
}
template<class T> void clearActorReference(T*& target) {
    auto* old = target;
    target = nullptr;
    if (old) ReleaseActorReference(actorReference(old));
}
char* duplicateActorName(const char* value) {
    return foundation::DuplicateString(value, {lrc_score_host::scoreAllocator,
        [](void* context, std::size_t bytes) -> void* {
            auto* allocator = static_cast<NativeScoreAllocator*>(context);
            return allocator->methods->allocate(allocator, static_cast<std::uint32_t>(bytes));
        }});
}
void initializeActorAttachment(NativeActorAttachment& value) {
    value.resource = nullptr;
    value.instance = nullptr;
    InitializeActorGeometryTree(value.tree);
    value.binding = nullptr;
    value.sceneNodes.initialize(lrc_score_host::scoreAllocator);
    value.names = nullptr;
    value.name = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!value.name.allocator) value.name.allocator = lrc_score_host::requiredStringAllocator();
    value.visible = 1;
}
void destroyActorAttachment(NativeActorAttachment& value) {
    if (value.instance) { value.instance->methods->destroy(value.instance, 1); value.instance = nullptr; }
    clearActorReference(value.resource);
    if (value.name.characters) value.name.allocator->methods->release(value.name.allocator, value.name.characters);
    clearActorReference(value.names);
    freeActorTable(value.sceneNodes);
    DestroyActorGeometryTree(value.tree);
    clearActorReference(value.resource); // original member tail reloads the possibly repopulated field
}
void resolveActorRelativePath(NativeScoreString& path, const NativeScoreString& directory) {
    if (std::strncmp(ActorStringText(path), "./", 2) != 0) return;
    LocalActorString suffix(path.characters + 2);
    LocalActorString joined(ActorStringText(directory));
    lrc_score_host::appendString(&joined.value, ActorStringText(suffix.value));
    AssignActorString(path, ActorStringText(joined.value));
}
const char* actorSceneName(const foundation::NameMap32& names, std::int32_t at) {
    if (at < 0 || at >= names.count) return nullptr; //00698ac8
    return reinterpret_cast<const char* const*>(static_cast<std::uintptr_t>(names.names))[at];
}
void selectActorSceneCenter(NativeActorEngineCharacter& character, NativeActorSceneInstance& instance) {
    //005a0640/005a0b3f. Attachments intentionally overwrite character.center,
    //and search the parent tree, preserving the original observed side effect.
    auto* names = instance.resource->names;
    std::int32_t selected = -1;
    if (names) {
        auto at = 0;
        for (; at < names->count; ++at) {
            const auto* name = actorSceneName(*names, at);
            if (name && (std::strstr(name, "Pelvis") || std::strstr(name, "pelvis") ||
                         std::strstr(name, "Center") || std::strstr(name, "center"))) {
                character.center = FindActorGeometryNode(character.tree, name);
                selected = at;
                break;
            }
        }
        if (selected == -1) character.center = nullptr;
    }
    if (selected < 0 || selected >= instance.nodeCount) selected = -1;
    instance.centerIndex = selected;
}
void appendActorSceneMappings(ScoreNativeTable<NativeActorSceneNodeMapping>& table,
                              NativeActorGeometryTree& tree, NativeActorReferenceObject* names) {
    auto* nameMap = reinterpret_cast<foundation::NameMap32*>(names); // actual native NameMap, not semantic
    for (std::int32_t at = 0; at < tree.count; ++at) {
        auto* node = tree.nodes + at;
        const auto id = FindNativeGameName(*nameMap, node->name);
        if (id != -1) AppendActorRecord(table, NativeActorSceneNodeMapping{id, node}, 0x20);
    }
}
void createActorSceneBindings(NativeActorEngineCharacter& value) {
    if (value.instance) {
        value.instance->methods->destroy(value.instance, 1);
        value.instance = nullptr;
    }
    value.sceneNodes.count = 0;
    value.instance = CreateActorSceneInstance(value.resource);
    selectActorSceneCenter(value, *value.instance);
    assignActorReference(value.sceneNames, actorReference(value.resource->names));
    appendActorSceneMappings(value.sceneNodes, value.tree, value.sceneNames);
    auto count = value.attachments.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* target = value.attachments.entries + at;
        if (target->instance) continue; //cached count on this native skip path
        target->instance = CreateActorSceneInstance(target->resource);
        selectActorSceneCenter(value, *target->instance); //native writes main center even for attachments
        assignActorReference(target->names, actorReference(target->resource->names));
        appendActorSceneMappings(target->sceneNodes, target->tree, target->names);
        count = value.attachments.count;
    }
}
void appendActorGraphMappings(NativeActorEngineCharacter& value) {
    for (std::int32_t at = 0; at < value.tree.count; ++at) {
        auto* node = value.tree.nodes + at;
        const auto* name = node->name;
        PrepareNativeActorBlend(ActorBlendOwner(*value.graph));
        const auto id = FindNativeGameName(value.graph->contextNames, name);
        if (id != -1) AppendActorRecord(value.graphNodes, NativeActorGraphNodeMapping{node, id}, 0x20);
    }
}
void initializeActorGraphNodes(NativeActorAnimationGraph& graph, NativeActorAnimationState* state) {
    for (std::int32_t at = 0; at < graph.animationNodes.count; ++at) {
        auto* node = graph.animationNodes.entries[at];
        node->methods->initialize(node, state); //005ad60c, +20, no synthesized null skip
    }
}
void bindActorGraphTree(NativeActorAnimationGraph& graph, NativeActorAnimationState* state,
                        NativeActorGeometryTree& tree) {
    for (std::int32_t at = 0; at < graph.postBlendNodes.count; ++at) {
        auto* node = graph.postBlendNodes.entries[at];
        if (node) node->methods->bindTree(node, state, &tree); //005b5bdc: context at graph+0c
    }
}
void __fastcall actorSceneDestroy(NativeActorSceneInstance* value, void*, std::uint32_t flags) {
    DestroyActorSceneInstance(value, flags);
}
// Rotate each RGB channel of the nine spherical harmonic coefficients
// into the local basis. Channel order is constant, Y, Z, X, XY, YZ, ZZ, ZX, XX.
void transformScenePresentation(const NativeActorPresentationData* input,
                                NativeActorPresentationData* output,
                                const NativeScoreTransform* matrix) {
    // Use the lighting data's normalization factors at original precision.
    constexpr float sqrt3 = 1.732053876f;
    constexpr float invSqrt3 = .577349246f;
    float source[9][3], result[9][3];
    std::memcpy(source, input, sizeof(source));
    const auto x = axis(*matrix, 0), y = axis(*matrix, 1), z = axis(*matrix, 2);
    for (int channel = 0; channel < 3; ++channel) {
        auto linear = [&](Vector v) {
            return float(source[3][channel] * v.x + source[1][channel] * v.y + source[2][channel] * v.z);
        };
        auto quadratic = [&](double xy, double yz, double zz, double zx, double xx) {
            return float(source[4][channel] * xy + source[5][channel] * yz +
                         source[6][channel] * zz + source[7][channel] * zx + source[8][channel] * xx);
        };
        auto mixed = [&](Vector a, Vector b) {
            return quadratic(a.x*b.y + a.y*b.x, a.y*b.z + a.z*b.y,
                             a.z*b.z*sqrt3, a.x*b.z + a.z*b.x, a.x*b.x - a.y*b.y);
        };
        result[0][channel] = source[0][channel];
        result[1][channel] = linear(y);
        result[2][channel] = linear(z);
        result[3][channel] = linear(x);
        result[4][channel] = mixed(y, x);
        result[5][channel] = mixed(z, y);
        result[6][channel] = quadratic(z.x*z.y*(2*invSqrt3), z.y*z.z*(2*invSqrt3),
            z.z*z.z, z.z*z.x*(2*invSqrt3), (z.x*z.x - z.y*z.y)*invSqrt3);
        result[7][channel] = mixed(z, x);
        result[8][channel] = mixed(x, x);
    }
    std::memcpy(output, result, sizeof(result));
}
std::uint32_t __fastcall actorSceneDispatch(NativeActorSceneInstance* value, void*,
    const NativeActorSceneBounds* bounds, std::uint32_t word) { //0041b3d4
    auto* owner = value->renderOwner;
    return owner ? owner->methods->dispatch00(owner, bounds, word) : 0;
}
void __fastcall actorSceneFlag04(NativeActorSceneInstance* value, void*, std::uint8_t flag) { //0041b3f0
    auto* owner = value->renderOwner;
    if (owner) owner->methods->flag04(owner, flag);
}
void __fastcall actorSceneFlag08(NativeActorSceneInstance* value, void*, std::uint8_t flag) { //0041e794
    auto* owner = value->renderOwner;
    if (owner) owner->methods->flag08(owner, flag);
}
void __fastcall actorSceneReleaseOwner(NativeActorSceneInstance* value, void*) { //005140b4
    auto* owner = value->renderOwner;
    if (owner) {
        owner->methods->release(owner);
        value->renderOwner = nullptr; //after the callback, even if it changed the field
    }
}
const NativeScoreTransform* __fastcall actorSceneLocal(NativeActorSceneInstance* value,
    void*, std::int32_t at) { //0068d09c, out-of-range returns the global object's address
    if (at >= 0 && at < value->nodeCount) return &value->nodes[at].local;
    return &GameActorEngineServices::Required().state.invalidLocalMatrix;
}
const NativeScoreTransform* __fastcall actorSceneNode(NativeActorSceneInstance* value,
    void*, std::int32_t at) { //0068d0cc
    if (at >= 0 && at < value->nodeCount) return &value->nodes[at].world;
    return &GameActorEngineServices::Required().state.invalidNodeMatrix;
}
const NativeActorPresentationData* __fastcall actorScenePresentation(NativeActorSceneInstance* value,
    void*) { //0041b408, this+10 is an observed native0x6c storage view
    return reinterpret_cast<const NativeActorPresentationData*>(value->presentationWords);
}
float __fastcall actorSceneAuxiliary(NativeActorSceneInstance* value, void*, std::int32_t at) { //0068d100
    if (at >= 0 && at < value->auxiliary.count) {
        float result;
        const auto bits = value->auxiliary.entries[at];
        std::memcpy(&result, &bits, sizeof(result));
        return result;
    }
    return 0.0f; //0090414c raw bits00000000
}
void __fastcall actorSceneSetLocal(NativeActorSceneInstance* value, void*, std::int32_t at,
    const NativeScoreTransform* matrix) { //0068d128, forward word-copy retains overlapping-input order
    if (at < 0 || at >= value->nodeCount) return;
    auto* destination = reinterpret_cast<volatile std::uint32_t*>(&value->nodes[at].local);
    const auto* source = reinterpret_cast<const volatile std::uint32_t*>(matrix);
    for (std::int32_t word = 0; word != 12; ++word) destination[word] = source[word];
    value->nodes[at].enabled = 0;
}
std::uint8_t __fastcall actorSceneLightingPosition(NativeActorSceneInstance* value, void*,
    NativeScoreVector* output) { //0068d1b8, loads all three source words before writing any output
    const auto at = value->centerIndex;
    if (at < 0 || at >= value->nodeCount) return 0;
    const auto* source = reinterpret_cast<const std::uint32_t*>(&value->nodes[at].local);
    const auto x = source[9], y = source[10], z = source[11];
    auto* destination = reinterpret_cast<std::uint32_t*>(output);
    destination[0] = x; destination[1] = y; destination[2] = z;
    return 1;
}
void __fastcall actorSceneSetPresentation(NativeActorSceneInstance* value, void*,
    const NativeActorPresentationData* input) { //0068d208, native forward-copy and final paired reads
    auto* destination = static_cast<volatile std::uint32_t*>(value->presentationWords);
    const auto* source = static_cast<const volatile std::uint32_t*>(input->words);
    for (std::int32_t word = 0; word != 25; ++word) destination[word] = source[word];
    const auto next = source[25], last = source[26];
    destination[25] = next; destination[26] = last;
    for (std::int32_t at = 0; at < value->nodeCount; ++at) value->nodes[at].enabled = 0;
}
void __fastcall actorSceneUpdatePresentation(NativeActorSceneInstance* value, void*) { //0068d2e8
    auto count = value->nodeCount;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* node = value->nodes + at;
        if (!node->enabled) {
            transformScenePresentation(reinterpret_cast<const NativeActorPresentationData*>(value->presentationWords),
                reinterpret_cast<NativeActorPresentationData*>(&node->world), &node->local);
            value->nodes[at].enabled = 1;
            count = value->nodeCount; //skipped nodes retain the preceding captured count
        }
    }
}
NativeActorSceneLevel* actorSceneAutoLevel(const NativeScoreTransform* matrix,
    const NativeScoreVector* view, NativeActorSceneLevelRecord* records, std::int32_t count) {
    const double distance = (axis(*matrix, 3) - *view).length();
    for (int i = 0; i < count; ++i)
        if (!(distance > records[i].maximumDistance)) return records[i].level;
    return nullptr;
}
void __fastcall actorSceneSelectLevel(NativeActorSceneInstance* value, void*) { //0068d35c
    const auto fixed = value->level;
    auto* resource = value->resource;
    if (fixed >= 0 && fixed < resource->levelCount) {
        auto* old = value->sceneLevel;
        auto* selected = reinterpret_cast<NativeActorReferenceObject*>(resource->sceneLevels[fixed].level);
        value->sceneLevel = selected;
        if (selected) AddActorReference(selected);
        if (old) ReleaseActorReference(old);
        return;
    }
    const auto center = value->centerIndex;
    if (center < 0 || center >= value->nodeCount) return; //old LOD unchanged
    auto* selected = reinterpret_cast<NativeActorReferenceObject*>(actorSceneAutoLevel(
        &value->nodes[center].local, &GameActorEngineServices::Required().state.viewPosition,
        resource->sceneLevels, resource->levelCount));
    if (selected) AddActorReference(selected); //temporary Ptr before reading the old member
    auto* old = value->sceneLevel;
    value->sceneLevel = selected;
    if (selected) AddActorReference(selected);
    if (old) ReleaseActorReference(old);
    if (selected) ReleaseActorReference(selected);
}
void __fastcall actorScenePrepareRender(NativeActorSceneInstance* value, void*) { //0068d4ac
    value->methods->selectLevel(value);
    value->methods->updatePresentation(value);
    auto* level = reinterpret_cast<NativeActorSceneLevel*>(value->sceneLevel);
    if (level) level->methods->prepareInstance(level, value);
}
void __fastcall actorSceneSubmitRender(NativeActorSceneInstance* value, void*, std::uint32_t word) { //0068d4cc
    auto* level = reinterpret_cast<NativeActorSceneLevel*>(value->sceneLevel);
    if (level) level->methods->submitInstance(level, value, word);
}
void __fastcall actorSceneSubmitSecondaryRender(NativeActorSceneInstance* value, void*, std::uint32_t word) { //0068d4e4
    auto* level = reinterpret_cast<NativeActorSceneLevel*>(value->sceneLevel);
    if (level) level->methods->submitSecondaryInstance(level, value, word);
}
NativeActorEngineCharacter& actorEngineStorage(NativeGamePlayerActor* value) noexcept {
    return *reinterpret_cast<NativeActorEngineCharacter*>(value); // actual character prefix
}

float actorDistanceSquared(float value) { return value * value; }

void bindActorGeometry(NativeActorGeometryController& controller, NativeActorGeometryTree& tree) {
    controller.tree = &tree;
    for (int i = 0; i < controller.firstCount; ++i) {
        auto* hook = controller.first[i];
        hook->methods->bind(hook, &controller);
    }
    for (int i = 0; i < controller.firstCount; ++i) {
        auto* hook = controller.first[i];
        hook->methods->update(hook, &controller);
    }
    for (int i = 0; i < controller.secondCount; ++i) {
        auto* hook = controller.second[i];
        hook->methods->bind(hook, &controller);
    }
}

void __fastcall actorEngineSynchronize(NativeGamePlayerActor* actor, void*) {
    auto& value = actorEngineStorage(actor);
    CalculateActorGeometryTransforms(&value.tree, nullptr);
    if (auto* observer = value.destructionObserver)
        observer->methods->update(observer, value.geometryDelta, &value.tree);
    if (auto* controller = value.geometryController) {
        controller->delta = value.geometryDelta;
        for (int i = 0; i < controller->secondCount; ++i) {
            auto* hook = controller->second[i];
            hook->methods->update(hook, controller);
        }
    }
    value.geometryDelta = 0;
}

void __fastcall actorEngineSetGeometryController(NativeGamePlayerActor* actor, void*,
                                                NativeActorGeometryController* controller) {
    auto& value = actorEngineStorage(actor);
    value.geometryController = controller;
    value.geometryDelta = 0;
    value.tree.invalidated = -1;
    CalculateActorGeometryTransforms(&value.tree, nullptr);
    if (controller) bindActorGeometry(*controller, value.tree);
    value.tree.invalidated = -1;
    actor->methods->synchronize(actor);
}
void __fastcall actorEngineSetObserver(NativeGamePlayerActor* actor, void*, NativeActorDestructionObserver* observer) {
    auto& value = actorEngineStorage(actor);
    if (observer == value.destructionObserver) return;
    if (auto* old = value.destructionObserver) old->methods->destroying(old, &value);
    CalculateActorGeometryTransforms(&value.tree, nullptr);
    value.destructionObserver = observer;
    if (observer) observer->methods->attached(observer, &value);
    actor->methods->synchronize(actor);
}
void __fastcall actorEngineSetBeforeBlend(NativeGamePlayerActor* actor, void*, NativeActorBeforeBlend* callback,
                                         void* argument) {
    auto& value = actorEngineStorage(actor);
    if (auto* old = value.callback) old->methods->detached(old, &value, value.callbackArgument);
    value.callback = callback;
    value.callbackArgument = argument;
    if (callback) callback->methods->attached(callback, &value, argument);
}
void __fastcall actorEngineResetAnimation(NativeGamePlayerActor* actor, void*) {
    auto& value = actorEngineStorage(actor);
    if (value.state && value.graph) {
        value.state->methods->initialize(value.state);
        initializeActorGraphNodes(*value.graph, value.state);
        bindActorGraphTree(*value.graph, value.state, value.tree);
        if (value.director) value.director->methods->enable(value.director, 1);
    }
    value.geometryDelta = 0;
    if (value.geometryController) bindActorGeometry(*value.geometryController, value.tree);
}
void __fastcall actorEngineOriginTargets(NativeGamePlayerActor* actor, void*, NativeScoreVector* linear,
                                        NativeScoreVector* angular) {
    auto& value = actorEngineStorage(actor);
    value.originVelocityTarget = linear;
    value.angularVelocityTarget = angular;
}
void __fastcall actorEngineDistances(NativeGamePlayerActor* actor, void*, float animation, float render) {
    auto& value = actorEngineStorage(actor);
    value.noAnimationDistanceSquared = actorDistanceSquared(animation);
    value.noRenderDistance = actorDistanceSquared(render);
}
void __fastcall actorEngineInvalidate(NativeGamePlayerActor* actor, void*) {
    actorEngineStorage(actor).poseReady = 0;
}

NativeActorGeometryNode* actorRoot(NativeActorGeometryTree& tree) {
    return tree.count > 0 ? tree.nodes : nullptr;
}
NativeActorGeometryNode* __fastcall actorEngineFindGeometryNode(NativeGamePlayerActor* actor, void*,
        const char* name, std::uint8_t attachments) {
    auto& value = actorEngineStorage(actor);
    auto* node = FindActorGeometryNode(value.tree, name);
    if (attachments) {
        for (int i = 0; !node && i < value.attachments.count; ++i)
            node = FindActorGeometryNode(value.attachments.entries[i].tree, name);
    }
    return node;
}
void __fastcall actorEngineGetPresentation(NativeGamePlayerActor* actor, void*, NativeActorPresentationData* data) {
    std::memcpy(data, actorEngineStorage(actor).presentationWords, sizeof(*data));
}
void __fastcall actorEngineGetTransform(NativeGamePlayerActor* actor, void*, NativeScoreTransform* output) {
    auto* root = actorRoot(actorEngineStorage(actor).tree);
    *output = root ? root->local : NativeScoreTransform{};
}
NativeScoreVector* __fastcall actorEngineGetPosition(NativeGamePlayerActor* actor, void*, NativeScoreVector* output) {
    auto& value = actorEngineStorage(actor);
    auto* root = actorRoot(value.tree);
    if (value.center) {
        CalculateActorGeometryTransforms(&value.tree, nullptr);
        *output = axis(value.center->world, 3).store();
    } else {
        *output = root ? axis(root->local, 3).store() : NativeScoreVector{};
    }
    return output;
}
NativeActorBoundsResult* __fastcall actorEngineGetBounds(NativeGamePlayerActor* actor, void*,
                                                         NativeActorBoundsResult* output) {
    auto& value = actorEngineStorage(actor);
    auto* root = actorRoot(value.tree);
    if (!root) {
        *output = {};
        return output;
    }
    actorEngineGetPosition(actor, nullptr, &output->center);
    double radius = axis(root->local, 1).length() * value.boundingSphereRadius;
    if (value.center) radius -= double(output->center.y) - root->local.columns[10];
    output->radius = float(radius);
    output->squaredRadius = float(radius * radius);
    return output;
}
void __fastcall actorEngineSetBasis(NativeGamePlayerActor* actor, void*, const NativeScoreVector* position,
                                    const NativeScoreVector* direction, const NativeScoreVector* up) {
    auto& tree = actorEngineStorage(actor).tree;
    auto* root = actorRoot(tree);
    if (!root) return;
    const auto right = -Vector(*up).cross(*direction).unit();
    const auto front = right.cross(*up);
    root->local = {{float(right.x), float(right.y), float(right.z), up->x, up->y, up->z,
                    float(front.x), float(front.y), float(front.z), position->x, position->y, position->z}};
    tree.invalidated = -1;
}
void __fastcall actorEngineAngles(NativeGamePlayerActor* actor, void*, float x, float y, float z) {
    auto& tree = actorEngineStorage(actor).tree;
    auto* root = actorRoot(tree);
    if (!root) return;
    // Local X, then Y, then Z. Each intermediate matrix is stored as floats.
    // The final rotation keeps the cosine in register precision for its first products.
    const float cx = float(std::cos(double(x))), sx = float(std::sin(double(x)));
    const float cy = float(std::cos(double(y))), sy = float(std::sin(double(y)));
    const double cz = std::cos(double(z));
    const float sz = float(std::sin(double(z)));
    const float columnX[] = {cy, sx*sy, cx*sy};
    const float columnY[] = {0, cx, -sx};
    auto* m = root->local.columns;
    for (int row = 0; row < 3; ++row) {
        m[row] = float(columnX[row] * (row == 2 ? double(float(cz)) : cz) - double(columnY[row]) * sz);
        m[3 + row] = float(columnY[row] * double(float(cz)) + double(columnX[row]) * sz);
    }
    m[6] = -sy;
    m[7] = sx*cy;
    m[8] = cx*cy;
    tree.invalidated = -1;
}

void __fastcall actorEngineAdvance(NativeGamePlayerActor* actor, void*, float delta) {
    auto& value = actorEngineStorage(actor);
    value.geometryDelta += delta;
    if (!value.state) return;
    value.state->methods->update(value.state, delta);
    if (value.director) value.director->methods->update(value.director);
    value.poseReady = 0;
    if (!value.graph || (!value.originVelocityTarget && !value.angularVelocityTarget)) return;

    auto& blend = ActorBlendOwner(*value.graph);
    if (value.graph->root)
        EvaluateNativeActorOriginVelocity(&blend, nullptr, value.state, value.graph->root, 1);
    if (value.originVelocityTarget) {
        auto velocity = blend.linearVelocity;
        if (value.director) {
            NativeScoreVector extra{};
            value.director->methods->originVelocity(value.director, &extra);
            velocity = (Vector(velocity) + extra).store();
        }
        auto* root = actorRoot(value.tree);
        if (value.originVelocityTarget)
            *value.originVelocityTarget = root ? vehicle_math::rotate(root->local, velocity).store() : velocity;
    }
    if (value.angularVelocityTarget) {
        *value.angularVelocityTarget = blend.angularVelocity;
        value.angularVelocityTarget->y = -value.angularVelocityTarget->y;
    }
}

void updateActorPose(NativeActorEngineCharacter& value, bool animate) {
    const bool blend = animate && value.graph && value.state && !value.poseReady;
    if (blend) {
        value.tree.invalidated = -1;
        if (value.graph->root)
            EvaluateNativeActorBlend(&ActorBlendOwner(*value.graph), nullptr, value.state, value.graph->root);
        if (value.callback) value.callback->methods->evaluate(value.callback, value.callbackArgument);
        for (int i = 0; i < value.graphNodes.count; ++i) {
            const auto& binding = value.graphNodes.entries[i];
            WriteNativeActorBlendMatrix(&ActorBlendOwner(*value.graph), nullptr, binding.graphIndex,
                                        &binding.node->local);
        }
        CalculateActorGeometryTransforms(&value.tree, nullptr);
        ApplyNativeActorPostBlends(&ActorBlendOwner(*value.graph), nullptr, value.state, &value.tree);
    }
    value.actor.methods->synchronize(&value.actor);
    if (blend) value.poseReady = 1;
    for (int i = 0; i < value.attachments.count; ++i) {
        auto& attachment = value.attachments.entries[i];
        auto* root = actorRoot(attachment.tree);
        if (!root || !attachment.binding) continue;
        root->local = attachment.binding->world;
        attachment.tree.invalidated = -1;
        CalculateActorGeometryTransforms(&attachment.tree, nullptr);
    }
}

NativeScoreVector* __fastcall actorEngineEvaluatePosition(NativeGamePlayerActor* actor, void*,
                                                         NativeScoreVector* output, std::uint8_t evaluate) {
    auto& value = actorEngineStorage(actor);
    if (evaluate) updateActorPose(value, true);
    auto* root = actorRoot(value.tree);
    *output = root ? axis(root->local, 3).store() : NativeScoreVector{};
    return output;
}

bool actorSphereVisible(Vector center, double radius, const float* matrix, const float* scale) {
    const auto project = [&](int row) {
        return matrix[row] * center.x + matrix[row+12] +
               matrix[row+4] * center.y + matrix[row+8] * center.z;
    };
    const double z = project(2), rz = radius * scale[2];
    if (!(z + rz > 0)) return false;
    const double w = project(3), rw = radius * scale[3];
    if (!(w - rw >= z - rz)) return false;
    const double limit = double(float(w)) + float(rw);
    const double x = project(0), rx = radius * scale[0];
    if (!(x + rx > -limit) || double(float(x)) - float(rx) > limit) return false;
    const double y = project(1), ry = radius * scale[1];
    return y + ry > -float(limit) && !(y - ry > float(limit));
}

bool checkActorVisibility(NativeActorEngineCharacter& value, double& distanceSquared) {
    if (!value.visible) return false;
    value.inView = 0;
    auto* root = actorRoot(value.tree);
    if (!root) return false;
    const auto& state = GameActorEngineServices::Required().state;
    const auto center = axis(root->local, 3);
    distanceSquared = (Vector(state.viewPosition) - center).squared();
    if (!(double(value.noRenderDistance) * value.noRenderDistance > distanceSquared)) return false;
    const double radius = axis(root->local, 1).length() * value.boundingSphereRadius;
    value.inView = actorSphereVisible(center, radius, state.frustumMatrix.value, state.frustumPlaneScale);
    return value.inView != 0;
}

void prepareActorInstances(NativeActorEngineCharacter& value) {
    auto prepare = [&](NativeActorSceneInstance*& instance, ScoreNativeTable<NativeActorSceneNodeMapping>& nodes) {
        if (!instance) return;
        for (int i = 0; i < nodes.count; ++i) {
            const auto& binding = nodes.entries[i];
            instance->methods->setLocalMatrix(instance, binding.sceneIndex, &binding.node->world);
        }
        instance->methods->setPresentation(instance,
            reinterpret_cast<const NativeActorPresentationData*>(value.presentationWords));
    };
    prepare(value.instance, value.sceneNodes);
    for (int i = 0; i < value.attachments.count; ++i) {
        auto& attachment = value.attachments.entries[i];
        prepare(attachment.instance, attachment.sceneNodes);
    }
}

void __fastcall actorEngineCull(NativeGamePlayerActor* actor, void*, std::uint8_t update) {
    auto& value = actorEngineStorage(actor);
    double distanceSquared;
    if (!checkActorVisibility(value, distanceSquared)) return;
    if (update) {
        value.tree.invalidated = -1;
        updateActorPose(value, false);
    }
    prepareActorInstances(value);
}
void __fastcall actorEnginePrepare(NativeGamePlayerActor* actor, void*, std::uint32_t) {
    auto& value = actorEngineStorage(actor);
    double distanceSquared;
    if (!checkActorVisibility(value, distanceSquared)) return;
    updateActorPose(value, !(distanceSquared >= value.noAnimationDistanceSquared));
    prepareActorInstances(value);
}

template<bool Secondary>
void submitActor(NativeActorEngineCharacter& value, std::uint32_t word) {
    if (!value.visible || !value.instance || !value.inView) return;
    auto submit = [&](NativeActorSceneInstance*& instance) {
        if (!instance) return;
        instance->methods->prepareRender(instance);
        if (!instance) return;
        if constexpr (Secondary) instance->methods->submitSecondaryRender(instance, word);
        else instance->methods->submitRender(instance, word);
    };
    submit(value.instance);
    for (int i = 0; i < value.attachments.count; ++i)
        submit(value.attachments.entries[i].instance);
}
void __fastcall actorEngineSubmit(NativeGamePlayerActor* actor, void*, std::uint32_t word) {
    submitActor<false>(actorEngineStorage(actor), word);
}
void __fastcall actorEngineSecondaryRender(NativeGamePlayerActor* actor, void*, std::uint32_t word) {
    submitActor<true>(actorEngineStorage(actor), word);
}

std::uint32_t __fastcall actorEngineCullingStatus(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).inView; //0059da3c RET0
}
std::uint32_t __fastcall actorEngineHasReferences(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).references != 0; //00424e30 RET0
}
std::int32_t __fastcall actorEngineSetReferences(NativeGamePlayerActor* value, void*, std::int32_t count) {
    actorEngineStorage(value).references = count;
    return count; //00772858 MOV EAX,[ESP+4];MOV [ECX+4],EAX;RET4
}
NativeActorGeometryTree* __fastcall actorEngineTree(NativeGamePlayerActor* value, void*) {
    return &actorEngineStorage(value).tree; //0059dac8
}
NativeActorSceneResource* __fastcall actorEngineSceneResource(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).resource; //00595d90
}
NativeActorGeometryController* __fastcall actorEngineGeometryController(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).geometryController; //0059c8fc
}
NativeActorDestructionObserver* __fastcall actorEngineObserver(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).destructionObserver; //0059c950
}
void __fastcall actorEngineRender(NativeGamePlayerActor* value, void*, std::uint32_t word) {
    //005a3548 retains the acquired texture, sets address mode3, binds stage2,
    //submits virtual+0c and flushes the actual shared render-element cache.
    auto& services = GameActorEngineServices::Required();
    const auto textureId = resources::RegisterManagedTextureName(services.textures, "tex_shadow_test5");
    auto* texture = reinterpret_cast<dagor_native::dx9::TextureResourceRecord*>(
        resources::AcquireManagedTexture(services.textures, textureId, 0));
    const auto* methods = reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods);
    methods->SetAddress(texture, 3);
    auto* driver = services.state.driver;
    dagor_native::dx9::Methods(*driver).BindTexture(driver, 2, texture);
    value->methods->submit(value, word);
    FlushGameRenderCache();
}
void __fastcall actorEngineAddEventHandler(NativeGamePlayerActor* actor, void*, std::int32_t index,
    const NativeActorEngineChannelMethods** handler) { //0059db30,RET8
    if (index < 0) return;
    auto& value = actorEngineStorage(actor);
    auto& table = value.extras;
    auto oldCount = table.count;
    if (oldCount <= index) {
        const auto added = index - oldCount + 1;
        const auto needed = oldCount + added;
        if (table.capacity < needed) {
            auto* allocator = table.allocator;
            const auto requested = ((needed + 7) / 8) * 8;
            auto* replacement = static_cast<NativeActorExtra**>(allocator->methods->reallocate(
                allocator, table.entries, static_cast<std::uint32_t>(requested * 4)));
            const auto bytes = allocator->methods->blockSize(allocator, replacement);
            if (!replacement) {
                oldCount = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                    &table.capacity, &table.count, table.allocator, table.count, added, 4, nullptr, 8);
            } else {
                table.capacity = static_cast<std::int32_t>(bytes >> 2);
                table.entries = replacement;
                table.count = needed;
            }
        } else table.count = needed;
        for (std::int32_t at = 0; at < added; ++at) table.entries[oldCount + at] = nullptr;
    }
    if (!table.entries[index]) {
        auto* allocator = lrc_score_host::temporaryAllocator;
        auto* extra = static_cast<NativeActorExtra*>(allocator->methods->allocate(allocator, 0x10));
        if (extra) extra->handlers.initialize(lrc_score_host::stringAllocator);
        table.entries[index] = extra;
    }
    AppendActorRecord(table.entries[index]->handlers, handler, 8); //no synthesized null skip
}
void __fastcall actorEngineRemoveEventHandler(NativeGamePlayerActor* actor, void*, std::int32_t index,
    const NativeActorEngineChannelMethods** handler) { //0059de2c,RET8
    auto& value = actorEngineStorage(actor);
    if (index < 0 || index >= value.extras.count) return;
    auto* extra = value.extras.entries[index];
    if (!extra) return;
    for (std::int32_t at = extra->handlers.count - 1; at >= 0; --at) {
        if (extra->handlers.entries[at] == handler) {
            const auto tail = extra->handlers.count - at - 1;
            if (tail > 0) std::memmove(extra->handlers.entries + at, extra->handlers.entries + at + 1,
                static_cast<std::size_t>(tail * 4));
            --extra->handlers.count;
        }
        if (at) extra = value.extras.entries[index]; //native reload after each nonfinal iteration
    }
}
std::uint32_t __fastcall actorEngineSetScene(NativeGamePlayerActor* value, void*, NativeActorSceneResource* resource, std::uint8_t create) {
    return SetGameEngineSceneResource(&actorEngineStorage(value), resource, create);
}
std::uint32_t __fastcall actorEngineBuild(NativeGamePlayerActor* value, void*, float distance,
    float renderDistance, float radius, NativeActorSceneResource* resource,
    const NativeActorGeometryTree* tree, NativeActorAnimationGraph* graph, std::uint8_t create) {
    return BuildGameEngineCharacter(&actorEngineStorage(value), distance, renderDistance,
        radius, resource, tree, graph, create);
}
NativeGamePlayerActor* __fastcall actorEngineClone(NativeGamePlayerActor* value, void*, std::uint8_t create) {
    return &CloneGameEngineCharacter(&actorEngineStorage(value), create)->actor;
}
void __fastcall actorBaseDestroy(NativeGamePlayerActor* value, void*, std::uint32_t flags) {
    value->methods = &BaseGameActorMethods(); //00424e18
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void __fastcall actorEngineRelease(NativeGamePlayerActor* value, void*) {
    if (value) value->methods->destroy(value, 1); //00424e40, no reference-count decrement
}
void __fastcall actorEngineTransform(NativeGamePlayerActor* value, void*, const NativeScoreTransform* transform) {
    auto& tree = actorEngineStorage(value).tree;
    auto* node = tree.count ? tree.nodes : nullptr;
    if (!node) return; //0059c99c alone checks the selected root pointer
    node->local = *transform;
    tree.invalidated = -1; //00703ea0
}
void __fastcall actorEnginePosition(NativeGamePlayerActor* value, void*, const NativeScoreVector* position) {
    auto& tree = actorEngineStorage(value).tree;
    auto* node = tree.count ? tree.nodes : nullptr;
    if (!node) return;
    std::memcpy(node->local.columns + 9, position, sizeof(*position));
    tree.invalidated = -1;
}
void __fastcall actorEngineVisible(NativeGamePlayerActor* value, void*, std::uint8_t visible) {
    actorEngineStorage(value).visible = visible; //0059d8d4, preserve caller byte
}
void __fastcall actorEnginePresentation(NativeGamePlayerActor* value, void*, const NativeActorPresentationData* data) {
    //0059d8e4: exact word-copy order, no null skip or host semantic lighting cast.
    const volatile std::uint32_t* source = data->words;
    volatile std::uint32_t* destination = actorEngineStorage(value).presentationWords;
    for (std::int32_t at = 0; at < 25; ++at) destination[at] = source[at];
    const auto secondLast = source[25];
    const auto last = source[26]; //both final loads precede either final store
    destination[25] = secondLast;
    destination[26] = last;
}
std::uint32_t __fastcall actorEngineAnimation(NativeGamePlayerActor*, void*, const char*) {
    return 0; //0048fda8 XOR EAX,EAX;RET4 in the actual character table
}
NativeActorAnimationGraph* __fastcall actorEngineGraph(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).graph; //0077c2fc
}
NativeActorAnimationState* __fastcall actorEngineState(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).state; //0059dad0
}
NativeActorAnimationDirector* __fastcall actorEngineDirector(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).director; //0059dad4
}
std::uint32_t __fastcall actorEngineLoad(NativeGamePlayerActor* value, void*, const char* resource,
                                      std::uint32_t extra, std::uint8_t instance) {
    return LoadGameEngineCharacter(&actorEngineStorage(value), resource, extra, instance);
}
std::uint32_t __fastcall actorEngineAnimations(NativeGamePlayerActor* value, void*, const char* resource) {
    return LoadGameEngineAnimations(&actorEngineStorage(value), resource);
}
void __fastcall actorEngineDestroy(NativeGamePlayerActor* value, void*, std::uint32_t flags) {
    DestroyGameEngineCharacter(&actorEngineStorage(value), flags);
}
std::int32_t __fastcall actorEngineChannelEvent(const NativeActorEngineChannelMethods** channel,
    void*, std::int32_t event, NativeActorAnimationNode* node, std::int32_t first, std::int32_t second) {
    //005a2ee8's ECX is the channels subobject at character+08.
    auto* value = reinterpret_cast<NativeActorEngineCharacter*>(
        reinterpret_cast<std::uint8_t*>(channel) - 8);
    if (event >= 0x100000) {
        auto* director = value->director;
        if (director) director->methods->event(director, event, node);
    } else if (event >= 0 && event < value->extras.count) {
        auto* extra = value->extras.entries[event];
        if (extra) {
            for (std::int32_t at = 0; at < extra->handlers.count; ++at) {
                auto* handler = extra->handlers.entries[at];
                (*handler)->event(handler, event, node, first, second);
                extra = value->extras.entries[event]; //native reload after callback, no null skip
            }
        }
    }
    return 0;
}
const NativeActorEngineChannelMethods actorEngineChannels{
    reinterpret_cast<decltype(NativeActorEngineChannelMethods::event)>(&actorEngineChannelEvent)
};
void __fastcall actorReferenceDestroy(NativeActorReferenceObject* value, void*, std::uint32_t flags) {
    DestroyActorReference(*value);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value); //0041aa5c
}
std::uint32_t __fastcall actorReferenceZero(NativeActorReferenceObject*, void*) { return 0; } //00453994
void __fastcall actorReferenceTrace(NativeActorReferenceObject* value, void*) { value->flags |= 1u; }
void __fastcall actorReferenceUntrace(NativeActorReferenceObject* value, void*) { value->flags &= ~1u; }
std::uint8_t __fastcall actorReferenceIsClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    return id == GameActorEngineServices::Required().state.objectClass; //006881fc, mutable009a10fc
}
const char actorReferenceClassName[] = "DObject"; //native009f8ddc
const char actorGraphMapClassName[] = "NameMap"; //native009e2e40, a distinct literal
const char* __fastcall actorReferenceName(NativeActorReferenceObject*, void*) { return actorReferenceClassName; }
const char* __fastcall actorGraphMapName(NativeActorReferenceObject*, void*) { return actorGraphMapClassName; }
void __fastcall actorNameMapDestroy(NativeActorReferenceObject* value, void*, std::uint32_t flags) {
    DestroyActorNameMap(*reinterpret_cast<foundation::NameMap32*>(value));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value); //00698968/005a9298
}
void __fastcall actorGraphDestroy(NativeActorReferenceObject* value, void*, std::uint32_t flags) {
    DestroyActorAnimationGraph(reinterpret_cast<NativeActorAnimationGraph*>(value), flags);
}
std::uint8_t __fastcall actorGraphIsClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    return id == GameActorEngineServices::Required().state.graphClass; //005a9b98, no base-ID fallback
}
const NativeActorReferenceMethods actorReferenceMethods{
    reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&actorReferenceDestroy),
    {reinterpret_cast<std::uintptr_t>(&actorReferenceZero), reinterpret_cast<std::uintptr_t>(&actorReferenceTrace),
     reinterpret_cast<std::uintptr_t>(&actorReferenceUntrace)},
    reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&actorReferenceIsClass),
    reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&actorReferenceName)
};
const NativeActorReferenceMethods actorNameMapMethods{
    reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&actorNameMapDestroy),
    {reinterpret_cast<std::uintptr_t>(&actorReferenceZero), reinterpret_cast<std::uintptr_t>(&actorReferenceTrace),
     reinterpret_cast<std::uintptr_t>(&actorReferenceUntrace)},
    reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&actorReferenceIsClass),
    reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&actorReferenceName)
};
const NativeActorReferenceMethods actorGraphNameMapMethods{
    reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&actorNameMapDestroy),
    {reinterpret_cast<std::uintptr_t>(&actorReferenceZero), reinterpret_cast<std::uintptr_t>(&actorReferenceTrace),
     reinterpret_cast<std::uintptr_t>(&actorReferenceUntrace)},
    reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&actorReferenceIsClass),
    reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&actorGraphMapName)
};
const NativeActorReferenceMethods actorGraphMethods{
    reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&actorGraphDestroy),
    {reinterpret_cast<std::uintptr_t>(&actorReferenceZero), reinterpret_cast<std::uintptr_t>(&actorReferenceTrace),
     reinterpret_cast<std::uintptr_t>(&actorReferenceUntrace)},
    reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&actorGraphIsClass),
    reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&actorReferenceName)
};
template<class T> void clearActorOwnerTable(ScoreNativeTable<T*>& table) {
    for (std::int32_t at = 0; at < table.count; ++at) clearActorReference(table.entries[at]);
}
void clearActorGraphBuffers(ScoreNativeTable<NativeActorGraphBuffer>& table) {
    for (std::int32_t at = 0; at < table.count; ++at) {
        auto& entry = table.entries[at];
        if (entry.positions) lrc_score_host::releaseAnyMemory(entry.positions);
        entry = {};
    }
}
void destroyActorGraphContext(NativeActorAnimationGraph& graph) {
    //005a9548 receives graph+0c. Preserve the complete explicit cleanup and
    //member-destructor tail; the second pass reloads fields after callbacks.
    if (graph.contextHeap40) lrc_score_host::releaseAnyMemory(graph.contextHeap40);
    if (graph.contextHeap44) lrc_score_host::releaseAnyMemory(graph.contextHeap44);
    if (graph.contextHeap48) lrc_score_host::releaseAnyMemory(graph.contextHeap48);
    graph.contextHeap40 = graph.contextHeap44 = graph.contextHeap48 = nullptr;
    ClearActorNameMap(graph.contextNames);
    clearActorOwnerTable(graph.contextOwners);
    freeActorTable(graph.contextOwners);
    graph.contextOwners.entries = nullptr;
    graph.contextOwners.count = graph.contextOwners.capacity = 0;
    clearActorGraphBuffers(graph.contextRecords);
    freeActorTable(graph.contextRecords);
    graph.contextRecords.entries = nullptr;
    graph.contextRecords.count = graph.contextRecords.capacity = 0;
    if (graph.contextAllocation) lrc_score_host::scoreAllocator->methods->release(
        lrc_score_host::scoreAllocator, graph.contextAllocation);
    graph.contextAllocation = nullptr;
    graph.contextAllocationSize = 0;
    if (graph.postBlendWeights) lrc_score_host::scoreAllocator->methods->release(
        lrc_score_host::scoreAllocator, graph.postBlendWeights);
    graph.postBlendWeights = nullptr;
    graph.postBlendWeightCount = 0;
    clearActorOwnerTable(graph.postBlendNodes);
    freeActorTable(graph.postBlendNodes);
    freeActorTable(graph.contextIndices);
    DestroyActorNameMap(graph.contextNames);
    if (graph.contextAllocation) lrc_score_host::scoreAllocator->methods->release(
        lrc_score_host::scoreAllocator, graph.contextAllocation);
    graph.contextAllocation = nullptr;
    graph.contextAllocationSize = 0;
    clearActorGraphBuffers(graph.contextRecords);
    freeActorTable(graph.contextRecords);
    clearActorOwnerTable(graph.contextOwners);
    freeActorTable(graph.contextOwners);
}
std::int32_t __stdcall actorPdlParameter(NativeActorAnimationGraph* graph, const char* name, std::int32_t type) {
    return AddActorGraphParameter(*graph, name, type);
}
std::int32_t __stdcall actorPdlInline(NativeActorAnimationGraph* graph, const char* name,
                                    std::int32_t bytes, std::int32_t type) {
    return AddActorGraphInline(*graph, name, bytes, type);
}
std::int32_t __stdcall actorPdlFindGraphNode(NativeActorAnimationGraph* graph, const char* name) {
    return FindNativeGameName(graph->nodeNames, name); //005ba4ac
}
NativeActorAnimationNode* __stdcall actorPdlFindAnimation(NativeActorAnimationGraph* graph, const char* name) {
    const auto id = FindNativeGameName(graph->animationNames, name);
    return id < 0 || id >= graph->animationNodes.count ? nullptr : graph->animationNodes.entries[id];
}
std::uint8_t __stdcall actorPdlIsFifo(NativeActorAnimationNode* node) {
    return node ? node->methods->reference.isClass(actorReference(node),
        GameActorEngineServices::Required().state.fifoClass) : 0;
}
std::uint8_t __stdcall actorPdlContains(NativeActorAnimationNode* node, NativeActorAnimationState* state,
                                     NativeActorAnimationNode* other) {
    return node->methods->contains(node, state, other);
}
float __stdcall actorPdlDuration(NativeActorAnimationNode* node, NativeActorAnimationState* state) {
    return node->methods->duration(node, state);
}
void __stdcall actorPdlResume(NativeActorAnimationNode* node, NativeActorAnimationState* state, std::uint8_t rewind) {
    node->methods->resume(node, state, rewind);
}
void __stdcall actorPdlEnqueue(NativeActorAnimationNode* controller, NativeActorAnimationState* state,
    NativeActorAnimationNode* node, float duration, float unusedTime) {
    EnqueueActorFifo(controller, state, node, duration, unusedTime);
}
void __stdcall actorPdlClear(NativeActorAnimationNode* controller, NativeActorAnimationState* state, std::uint8_t preserve) {
    ClearActorFifo(controller, state, preserve);
}
const NativeActorPdlTranslatorMethods actorPdlMethods{
    actorPdlParameter, actorPdlInline, actorPdlFindGraphNode, actorPdlFindAnimation,
    actorPdlEnqueue, actorPdlIsFifo, actorPdlContains, actorPdlClear, actorPdlDuration, actorPdlResume
};

}

namespace lrc::game {

NativeActorStateCell* CaptureActorAnimationState(NativeActorStateStorage& storage) { //005b9a5c
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* capture = static_cast<NativeActorStateCell*>(allocator->methods->allocate(allocator,
        static_cast<std::uint32_t>(storage.cells.count) * 8u));
    std::memcpy(capture, storage.cells.entries, static_cast<std::uint32_t>(storage.cells.count) * 8u);
    auto count = storage.cells.count;
    for (std::int32_t at = 0; at < count; ++at) {
        const auto type = storage.types->entries[at];
        if (type == 8) capture[at].value.sequence = cloneActorSequence(capture[at].value.sequence);
        else if (type == 7) capture[at].value.bits = cloneActorInlineWords(capture[at].value.bits);
        count = storage.cells.count;
    }
    return capture;
}
void RestoreActorAnimationState(NativeActorStateStorage& storage, const NativeActorStateCell* capture) { //005b9c8c
    if (!capture) return;
    for (std::int32_t at = 0; at < storage.cells.count; ++at) {
        const auto type = storage.types->entries[at];
        if (type == 8) {
            if (storage.cells.entries[at].value.sequence)
                DestroyActorSequence(storage.cells.entries[at].value.sequence, 1);
            storage.cells.entries[at].value.sequence = cloneActorSequence(capture[at].value.sequence);
        } else if (type == 7) {
            //Original copies the inline allocation without freeing the old word.
            storage.cells.entries[at].value.bits = cloneActorInlineWords(capture[at].value.bits);
        } else {
            const auto bits = capture[at].value.bits;
            const auto first = *reinterpret_cast<const std::uint32_t*>(capture + at);
            *reinterpret_cast<std::uint32_t*>(storage.cells.entries + at) = first;
            storage.cells.entries[at].value.bits = bits;
        }
    }
}
void ReleaseActorAnimationCapture(NativeActorStateStorage& storage, NativeActorStateCell* capture) { //005b9ec8
    if (!capture) return;
    auto count = storage.cells.count;
    for (std::int32_t at = 0; at < count; ++at) {
        const auto type = storage.types->entries[at];
        if (type == 8 && capture[at].value.sequence) {
            DestroyActorSequence(capture[at].value.sequence, 1);
            count = storage.cells.count;
        } else if (type == 7 && capture[at].value.bits) {
            lrc_score_host::releaseAnyMemory(reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(capture[at].value.bits)));
            count = storage.cells.count;
        }
    }
    lrc_score_host::releaseAnyMemory(capture);
}

const NativeActorSceneInstanceMethods& ActorSceneInstanceMethods() { //009f9680, sole canonical source table
    static const NativeActorSceneInstanceMethods methods{
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::dispatch00)>(&actorSceneDispatch),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::flag04)>(&actorSceneFlag04),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::flag08)>(&actorSceneFlag08),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::releaseRenderOwner)>(&actorSceneReleaseOwner),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::localMatrix)>(&actorSceneLocal),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::nodeMatrix)>(&actorSceneNode),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::presentation)>(&actorScenePresentation),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::auxiliaryValue)>(&actorSceneAuxiliary),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::destroy)>(&actorSceneDestroy),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::setLocalMatrix)>(&actorSceneSetLocal),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::lightingPosition)>(&actorSceneLightingPosition),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::setPresentation)>(&actorSceneSetPresentation),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::updatePresentation)>(&actorSceneUpdatePresentation),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::selectLevel)>(&actorSceneSelectLevel),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::prepareRender)>(&actorScenePrepareRender),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::submitRender)>(&actorSceneSubmitRender),
        reinterpret_cast<decltype(NativeActorSceneInstanceMethods::submitSecondaryRender)>(&actorSceneSubmitSecondaryRender)
    };
    return methods;
}
std::int32_t FindActorSceneNode(NativeActorSceneInstance* value, const char* name) { //0068d078
    auto* resource = value->resource;
    if (!resource || !resource->names) return -1;
    return FindNativeGameName(*resource->names, name);
}
// invalidated holds the last evaluated index, or count when the
// complete tree is current. The local matrix of the root is already world space.
void __fastcall CalculateActorGeometryThrough(NativeActorGeometryTree* tree, void*, int last) {
    if (!tree->nodes || tree->count <= 0 || tree->invalidated >= tree->count) return;
    if (tree->invalidated < 0) {
        tree->nodes[0].world = tree->nodes[0].local;
        tree->invalidated = 0;
    }
    if (last >= tree->count) last = tree->count - 1;
    for (int i = tree->invalidated + 1; i <= last; ++i) {
        auto& node = tree->nodes[i];
        node.world = node.parent ? ComposeLocalTransform(node.parent->world, node.local) : node.local;
        tree->invalidated = i;
    }
}
void __fastcall CalculateActorGeometryTransforms(NativeActorGeometryTree* tree, void*) {
    if (tree->count > 0 && tree->nodes && tree->invalidated < tree->count) {
        CalculateActorGeometryThrough(tree, nullptr, tree->count - 1);
        tree->invalidated = tree->count;
    }
}

GameActorEngineServices::GameActorEngineServices(NativeActorEngineState state,
    dagor::script::NativeModuleLoader& loader,
    dagor::script::NativeModuleRegistry& modules, foundation::EngineClock& clock,
    resources::ManagedTextureManager& textures, dagor_native::shaders::RenderElementCache& renderCache)
    : state(state), moduleLoader(loader), modules(modules), clock(clock),
      textures(textures), renderCache(renderCache), characterMethods{} {
    BindGameEngineCharacterMethods(characterMethods);
}
GameActorEngineServices::~GameActorEngineServices() { Deactivate(); }
void GameActorEngineServices::Activate() {
    if (activeActorEngine && activeActorEngine != this) throw std::logic_error("GameActorEngine already active");
    activeActorEngine = this;
}
void GameActorEngineServices::Deactivate() noexcept { if (activeActorEngine == this) activeActorEngine = nullptr; }
GameActorEngineServices& GameActorEngineServices::Required() {
    if (!activeActorEngine) throw std::logic_error("GameActorEngine owner is not active");
    return *activeActorEngine;
}
void UpdateActorFrustum() { //005a35a0
    auto& owner = GameActorEngineServices::Required();
    auto* driver = owner.state.driver;
    dagor_native::dx9::Methods(*driver).SetMatrixTransform(driver, 0x100, &owner.state.frustumWorld);
    driver = owner.state.driver; //native reload009b560c after first callback
    dagor_native::dx9::Methods(*driver).GetWorldViewProjection(driver,
        &owner.state.frustumMatrix, owner.state.frustumPlaneScale);
}
const NativeActorReferenceMethods& ActorReferenceMethods() { return actorReferenceMethods; }
void ConstructActorReference(NativeActorReferenceObject& value) {
    //00687ed4, one canonical native table. The getter is manager2 (007a7e38),
    //not the semantic DObjectRegistry's host temporary-allocator convention.
    value.methods = &actorReferenceMethods;
    value.references = 0;
    value.flags = 0;
    auto& table = GameActorEngineServices::Required().state.objects;
    auto* allocator = GameFoundationBridge::Required().RequiredManager2Allocator();
    RegisterActorReference(table, value, allocator);
}

// Race callbacks use a separate table in raceScene. Keep its allocator and
// vacant slots local while sharing the native allocation and lifetime rules.
void RegisterActorReference(ScoreNativeTable<NativeActorReferenceObject*>& table,
        NativeActorReferenceObject& value, NativeScoreAllocator* allocator) {
    if (allocator != table.allocator) {
        if (!table.entries) table.allocator = allocator;
        else {
            auto* replacement = static_cast<NativeActorReferenceObject**>(allocator->methods->allocate(
                allocator, static_cast<std::uint32_t>(table.count) * 4u));
            const auto bytes = allocator->methods->blockSize(allocator, replacement);
            if (replacement) {
                std::memcpy(replacement, table.entries, static_cast<std::uint32_t>(table.count) * 4u);
                if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
                table.allocator = allocator;
                table.entries = replacement;
                table.capacity = static_cast<std::int32_t>(bytes >> 2);
            } //native failed migration keeps the existing allocator/storage
        }
    }
    auto at = 0;
    const auto capturedCount = table.count;
    for (; at < capturedCount; ++at) if (!table.entries[at]) break;
    if (at < capturedCount) table.entries[at] = &value;
    else AppendActorRecord(table, &value, 0x3e8);
}
void DestroyActorReference(NativeActorReferenceObject& value) {
    //00688090 sets the base table before unregistering and any fatal callback.
    value.methods = &actorReferenceMethods;
    auto& table = GameActorEngineServices::Required().state.objects;
    UnregisterActorReference(table, value);
}
void UnregisterActorReference(ScoreNativeTable<NativeActorReferenceObject*>& table,
        NativeActorReferenceObject& value) {
    const auto capturedCount = table.count;
    auto* capturedEntries = table.entries;
    for (std::int32_t at = 0; at < capturedCount; ++at) {
        if (capturedEntries[at] != &value) continue;
        capturedEntries[at] = nullptr;
        break;
    }
    if (value.references != 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/core\\dobject.cpp", 0x56);
        diagnostics.FatalWithShutdown("Attempt to destroy DObject(%X) with ref_count=%d", &value, value.references);
    }
}
void InitializeActorNameMap(foundation::NameMap32& map, NativeScoreAllocator* allocator, std::uint8_t graphMap) {
    ConstructActorReference(*reinterpret_cast<NativeActorReferenceObject*>(&map));
    map.vtable = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        graphMap ? &actorGraphNameMapMethods : &actorNameMapMethods));
    map.capacity = map.count = 0;
    map.names = 0;
    map.allocator = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(allocator));
}
std::int32_t AddNativeGameName(foundation::NameMap32& map, const char* name) {
    if (!name) return -1; //00698cf0
    const auto old = FindNativeGameName(map, name);
    if (old != -1) return old;
    auto* strings = lrc_score_host::stringAllocator; //captured009b6a34, no fabricated fallback
    auto* copy = foundation::DuplicateString(name, {strings,
        [](void* context, std::size_t bytes) -> void* {
            auto* allocator = static_cast<NativeScoreAllocator*>(context);
            return allocator->methods->allocate(allocator, static_cast<std::uint32_t>(bytes));
        }});
    //Publish every mutated field immediately, including allocator callback
    //reloads, rather than staging this NameMap through an owning semantic copy.
    auto index = map.count;
    if (index + 1 > map.capacity) {
        const auto wanted = ((index + 1 + 0x63) / 0x64) * 0x64;
        auto* allocator = reinterpret_cast<NativeScoreAllocator*>(static_cast<std::uintptr_t>(map.allocator));
        auto* entries = reinterpret_cast<char**>(static_cast<std::uintptr_t>(map.names));
        auto* replacement = static_cast<char**>(allocator->methods->reallocate(allocator, entries, wanted * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) return lrc_score_host::insertArray(reinterpret_cast<void**>(&map.names),
            &map.capacity, &map.count, reinterpret_cast<NativeScoreAllocator*>(static_cast<std::uintptr_t>(map.allocator)),
            map.count, 1, 4, &copy, 0x64); //native allocation failure may leak copy
        map.capacity = static_cast<std::int32_t>(bytes >> 2);
        map.names = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(replacement));
        index = map.count;
    }
    reinterpret_cast<char**>(static_cast<std::uintptr_t>(map.names))[index] = copy;
    ++map.count;
    return index;
}
void ClearActorNameMap(foundation::NameMap32& map) {
    //00698a7c reloads the process string allocator for each name release.
    for (std::int32_t at = 0; at < map.count; ++at) {
        auto* name = reinterpret_cast<char**>(static_cast<std::uintptr_t>(map.names))[at];
        auto* allocator = lrc_score_host::stringAllocator;
        allocator->methods->release(allocator, name);
    }
    if (map.names) {
        auto* allocator = reinterpret_cast<NativeScoreAllocator*>(static_cast<std::uintptr_t>(map.allocator));
        allocator->methods->release(allocator, reinterpret_cast<void*>(static_cast<std::uintptr_t>(map.names)));
    }
    map.names = 0;
    map.count = map.capacity = 0;
}
void DestroyActorNameMap(foundation::NameMap32& map) {
    map.vtable = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&actorNameMapMethods));
    ClearActorNameMap(map);
    if (map.names) {
        auto* allocator = reinterpret_cast<NativeScoreAllocator*>(static_cast<std::uintptr_t>(map.allocator));
        allocator->methods->release(allocator, reinterpret_cast<void*>(static_cast<std::uintptr_t>(map.names)));
    }
    DestroyActorReference(*reinterpret_cast<NativeActorReferenceObject*>(&map));
}
NativeActorAnimationGraph* ConstructActorAnimationGraph(NativeActorAnimationGraph* graph) {
    ConstructActorReference(*actorReference(graph));
    graph->methods = &actorGraphMethods;
    graph->linearVelocity = graph->angularVelocity = {};
    graph->contextOwners.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    graph->contextRecords.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    graph->contextAllocation = nullptr;
    graph->contextAllocationSize = 0;
    graph->contextHeap40 = graph->contextHeap44 = graph->contextHeap48 = nullptr;
    InitializeActorNameMap(graph->contextNames, GameFoundationBridge::Required().RequiredDefaultAllocator(), 1);
    graph->contextIndices.initialize(lrc_score_host::scoreAllocator);
    graph->postBlendNodes.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    graph->postBlendWeights = nullptr;
    graph->postBlendWeightCount = 0;
    graph->contextFlag = 0;
    graph->root = nullptr;
    InitializeActorNameMap(graph->parameters, GameFoundationBridge::Required().RequiredDefaultAllocator(), 1);
    graph->parameterTypes.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    InitializeActorNameMap(graph->animationNames, GameFoundationBridge::Required().RequiredDefaultAllocator(), 1);
    graph->animationNodes.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    InitializeActorNameMap(graph->nodeNames, GameFoundationBridge::Required().RequiredDefaultAllocator(), 1);
    graph->globalTimeParameter = -1;
    return graph;
}
void DestroyActorAnimationGraph(NativeActorAnimationGraph* graph, std::uint32_t flags) {
    graph->methods = &actorGraphMethods;
    DestroyActorNameMap(graph->nodeNames);
    clearActorOwnerTable(graph->animationNodes);
    freeActorTable(graph->animationNodes);
    DestroyActorNameMap(graph->animationNames);
    freeActorTable(graph->parameterTypes);
    DestroyActorNameMap(graph->parameters);
    clearActorReference(graph->root);
    destroyActorGraphContext(*graph);
    DestroyActorReference(*actorReference(graph));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(graph);
}
std::int32_t AddActorGraphParameter(NativeActorAnimationGraph& graph, const char* name, std::int32_t type) {
    const auto id = AddNativeGameName(graph.parameters, name);
    if (id == graph.parameterTypes.count) {
        AppendActorRecord(graph.parameterTypes, type, 0x10);
        return id;
    }
    if (graph.parameterTypes.entries[id] == type) return id;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_graph.cpp", 0x1e);
    diagnostics.FatalImmediate("adding param <%s> type=%d while such param with type %d already exists!",
        name, type, graph.parameterTypes.entries[id]);
    return -1;
}
std::int32_t AddActorGraphInline(NativeActorAnimationGraph& graph, const char* name,
                                std::int32_t bytes, std::int32_t type) {
    const auto id = AddNativeGameName(graph.parameters, name);
    if (id == graph.parameterTypes.count) {
        AppendActorRecord(graph.parameterTypes, type, 0x10);
        if (static_cast<std::int32_t>(static_cast<std::uint32_t>(bytes) - 4u) > 0) {
            const auto adjusted = static_cast<std::int32_t>(static_cast<std::uint32_t>(bytes) + 3u);
            const auto correction = static_cast<std::uint32_t>(adjusted >> 2) >> 0x1d;
            const auto continuationCount = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(adjusted) + correction) >> 3;
            for (std::int32_t at = 0; at < continuationCount; ++at) {
                std::int32_t created;
                {
                    LocalActorString temporary;
                    AssignActorString(temporary.value, ""); //native ensures the single terminator before printf
                    const std::int32_t args[2]{static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name)), at};
                    if (temporary.value.characters) lrc_score_host::formatString(&temporary.value, 0x80, "%s?+%d", args);
                    created = AddNativeGameName(graph.parameters, ActorStringText(temporary.value));
                } //captured formatter String allocator is freed before the ID test
                if (created != id + 1 + at) {
                    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
                    diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_graph.cpp", 0x2e);
                    diagnostics.FatalImmediate("cannot create sequence for inlineptr: i=%d; size_bytes=%d, name=%s",
                        at, continuationCount, name); //native second argument is computed cell count
                    return -1;
                }
                AppendActorRecord(graph.parameterTypes, 0, 0x10);
            }
        }
        return id;
    }
    std::int32_t capacity = 0;
    auto* capturedTypes = graph.parameterTypes.entries;
    const auto capturedCount = graph.parameterTypes.count;
    if (capturedTypes[id] == type) {
        capacity = 4;
        for (auto at = id + 1; at < capturedCount && capturedTypes[at] == 0; ++at) capacity += 8;
        if (bytes <= capacity) return id;
    }
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_graph.cpp", 0x42);
    diagnostics.FatalWithShutdown("adding param <%s> type=%d while such param with type %d already exists (max_size=%d need_size=%d)!",
        name, type, graph.parameterTypes.entries[id], capacity, bytes);
    return -1;
}
NativeActorReferenceObject* GameActorEngineServices::ReadResourceStream(foundation::FileInput& input,
    const char* path, std::uint32_t expectedClass, std::uint32_t unusedWord, std::uint8_t fatal) {
    std::uint32_t resourceId;
    input.Read(&resourceId, 4);
    NativeActorResourceFactory* factory = nullptr;
    auto& table = state.resourceFactories;
    for (std::int32_t at = 0; at < table.count; ++at) {
        std::uint32_t candidate;
        auto* current = table.entries[at];
        current->methods->resourceId(current, &candidate);
        if (candidate != resourceId) continue;
        factory = table.entries[at]; //006f9500 reload after resourceId callback
        break;
    }
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    if (!factory) {
        if (fatal) {
            diagnostics.SetContext("../..\\prog/engine/core\\resbuilder.cpp", 0x141);
            diagnostics.FatalWithShutdown("unknown resource id %X in file '%s'", resourceId, path);
        }
        return nullptr;
    }
    auto* object = factory->methods->load(factory, &input, unusedWord);
    if (!object) {
        if (fatal) {
            diagnostics.SetContext("../..\\prog/engine/core\\resbuilder.cpp", 0x14f);
            diagnostics.FatalWithShutdown("error loading resource from resource file '%s'", path);
        }
        return nullptr;
    }
    if (object->methods->isClass(object, expectedClass)) return object;
    if (fatal) {
        diagnostics.SetContext("../..\\prog/engine/core\\resbuilder.cpp", 0x156);
        diagnostics.FatalWithShutdown("resource from resource file '%s' is incompatible with %X", path, expectedClass);
    }
    AddActorReference(object);
    ReleaseActorReference(object);
    return nullptr;
}
NativeActorReferenceObject* GameActorEngineServices::ReadResource(const char* path,
    std::uint32_t expectedClass, std::uint8_t fatal) {
    state.loadingFilename = path; //00664f8c, retains path even after unsuccessful open
    foundation::ReadEngineMilliseconds(clock); //00793d3c, discarded callback remains observable
    auto& files = GameFoundationBridge::Required().Files();
    auto* file = files.Open(path, 1);
    if (!file) {
        if (fatal) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\prog/engine/core\\resbuilder.cpp", 0x11c);
            diagnostics.FatalWithShutdown("can't open resource file '%s'", path);
        }
        return nullptr; //no filename reset, closing, or trailing clock call on this branch
    }
    foundation::FileInput input(file); //007a2758, explicit recovered FileInput adapter
    LocalActorString directory(path);
    ActorPathDirectory(directory.value);
    AssignActorString(state.resourceDirectory, ActorStringText(directory.value)); //006f9694
    auto* object = ReadResourceStream(input, path, expectedClass, 0, fatal);
    AssignActorString(state.resourceDirectory, "");
    files.Close(file); //0079cf40 occurs before clearing loadingFilename
    state.loadingFilename = nullptr;
    foundation::ReadEngineMilliseconds(clock);
    return object; //directory destructor then FileInput block-stack destructor; no closing RAII on throw
}
NativeActorSceneWithTree* GameActorEngineServices::Scene(const char* path) {
    auto& table = state.scenes;
    NativeActorReferenceObject* object = nullptr;
    bool found = false;
    for (std::int32_t at = table.count - 1; at >= 0; --at) {
        if (_stricmp(path, table.entries[at].name) == 0) { object = table.entries[at].object; found = true; break; }
    }
    if (!found) {
        const int appended = AppendActorSlot(table, 0x200);
        table.entries[appended] = {};
        try {
            auto* name = duplicateActorName(path);
            if (!name) throw std::bad_alloc();
            table.entries[appended].name = name;
            auto* resource = ReadResource(path, state.sceneResourceClass, 1);
            assignActorReference(table.entries[appended].object, resource);
        } catch (...) {
            auto& entry = table.entries[appended];
            if (entry.name) lrc_score_host::releaseAnyMemory(entry.name);
            clearActorReference(entry.object);
            table.erase(appended);
            throw;
        }
        object = table.entries[appended].object;
        if (!object) {
            lrc_score_host::releaseAnyMemory(table.entries[appended].name);
            table.erase(appended);
            return nullptr;
        }
    }
    //005a13ec performs the mutable class ID check even for cached objects.
    return object && object->methods->isClass(object, state.sceneClass)
        ? reinterpret_cast<NativeActorSceneWithTree*>(object) : nullptr;
}
NativeActorAnimationGraph* GameActorEngineServices::Graph(const char* path, const char* blockName) {
    auto& table = state.graphs;
    for (std::int32_t at = table.count - 1; at >= 0; --at)
        if (_stricmp(path, table.entries[at].name) == 0 && std::strcmp(blockName, table.entries[at].blockName) == 0)
            return table.entries[at].graph;
    foundation::DataBlock document;
    if (!LoadActorDataBlock(document, path)) return nullptr; // native parse-success flag+28
    const auto* definition = document.FindNextBlock(document.FindName(blockName), -1);
    if (!definition) return nullptr;

    auto* allocator = lrc_score_host::scoreAllocator;
    auto* allocation = static_cast<NativeActorAnimationGraph*>(
        allocator->methods->allocate(allocator, sizeof(NativeActorAnimationGraph)));
    if (!allocation) return nullptr;
    auto destroy = [](NativeActorAnimationGraph* graph) { DestroyActorAnimationGraph(graph, 1); };
    std::unique_ptr<NativeActorAnimationGraph, decltype(destroy)> graph(
        ConstructActorAnimationGraph(allocation), destroy);
    LocalActorString directory(path);
    ActorPathDirectory(directory.value);
    if (!LoadNativeActorGraph(graph.get(), definition, ActorStringText(directory.value), nullptr))
        return nullptr;

    auto release = [](char* text) { lrc_score_host::releaseAnyMemory(text); };
    std::unique_ptr<char, decltype(release)> name(duplicateActorName(path), release);
    std::unique_ptr<char, decltype(release)> block(duplicateActorName(blockName), release);
    if (!name || !block) return nullptr;
    const int at = AppendActorSlot(table, 0x200);
    auto& entry = table.entries[at];
    entry.name = name.release();
    entry.blockName = block.release();
    entry.graph = graph.release();
    AddActorReference(actorReference(entry.graph));
    return table.entries[at].graph;
}
std::int32_t GameActorEngineServices::LoadDirector(const char* path) {
    auto& table = state.directors;
    for (std::int32_t at = 0; at < table.count; ++at) {
        if (_stricmp(path, ActorStringText(table.entries[at].name)) != 0) continue;
        ++table.entries[at].references;
        return at;
    }
    const auto module = moduleLoader.load(path); // actual00584964 .pdl loader and real mapped code
    if (module == -1) return -1;
    const auto createAddress = modules.findExport(module, "make_graph");
    const auto translateAddress = modules.findExport(module, "set_translator");
    if (!createAddress || !translateAddress) { modules.unloadIfPresent(module); return -1; }
    auto at = 0;
    while (at < table.count && table.entries[at].references != -1) ++at;
    if (at >= table.count) {
        try {
            at = AppendActorSlot(table, 8);
        } catch (...) {
            modules.unloadIfPresent(module);
            throw;
        }
        table.entries[at] = {};
        table.entries[at].references = -1;
        table.entries[at].name.allocator = lrc_score_host::stringAllocator;
    }
    try {
        auto& name = table.entries[at].name;
        if (!name.allocator) name.allocator = lrc_score_host::requiredStringAllocator();
        AssignActorString(name, path);
    } catch (...) {
        modules.unloadIfPresent(module);
        throw;
    }
    table.entries[at].module = module;
    table.entries[at].references = 1;
    table.entries[at].create = reinterpret_cast<decltype(NativeActorDirectorCacheRecord::create)>(
        static_cast<std::uintptr_t>(createAddress));
    if (!state.translator) {
        auto* allocator = lrc_score_host::manager2Allocator;
        auto* translator = static_cast<NativeActorPdlTranslator*>(allocator->methods->allocate(allocator, 4));
        if (translator) translator->methods = &actorPdlMethods;
        state.translator = translator;
    }
    auto translate = reinterpret_cast<void (__cdecl*)(NativeActorPdlTranslator*)>(static_cast<std::uintptr_t>(translateAddress));
    translate(state.translator); // actual DLL call, no assumed-success adapter
    return at;
}
NativeActorAnimationDirector* GameActorEngineServices::CreateDirector(std::int32_t at) {
    auto& table = state.directors;
    if (at < 0 || at >= table.count || !table.entries[at].create) return nullptr;
    ++table.entries[at].references;
    return table.entries[at].create();
}
NativeActorAnimationDirector* GameActorEngineServices::CloneDirector(std::int32_t at,
    NativeActorAnimationDirector* source, NativeActorAnimationState* animationState) {
    auto& table = state.directors;
    if (!source || at < 0 || at >= table.count || !table.entries[at].create) return nullptr;
    ++table.entries[at].references;
    return source->methods->clone(source, animationState); //005baa3c
}
void GameActorEngineServices::ReleaseDirectorId(std::int32_t at) {
    auto& table = state.directors;
    if (at >= 0 && at < table.count && table.entries[at].references != 0) --table.entries[at].references;
}
void GameActorEngineServices::ReleaseDirector(std::int32_t at, NativeActorAnimationDirector* director) {
    if (director) director->methods->destroy(director);
    else if (at == -1) return;
    ReleaseDirectorId(at);
}

NativeActorSceneInstance* CreateActorSceneInstance(NativeActorSceneResource* resource) {
    //005a060a/005a0aee allocate through009b6a30;0068cc84 owns the full ctor.
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* value = static_cast<NativeActorSceneInstance*>(allocator->methods->allocate(allocator, 0xa4));
    if (!value) return nullptr;
    return ConstructActorSceneInstance(value, resource);
}
NativeActorSceneInstance* ConstructActorSceneInstance(NativeActorSceneInstance* value, NativeActorSceneResource* resource) {
    //0068cc84 is also the base placement constructor of the garage0xd4 instance.
    value->methods = &ActorSceneInstanceMethods();
    value->renderOwner = nullptr;
    value->sceneLevel = nullptr;
    value->resource = resource;
    if (resource) AddActorReference(actorReference(resource));
    value->centerIndex = -1;
    value->nodeCapacity = 0;
    value->nodeCount = 0;
    value->nodes = nullptr;
    value->nodeAllocator = lrc_score_host::scoreAllocator;
    value->auxiliary.initialize(lrc_score_host::scoreAllocator);
    value->level = -1;
    for (auto& word : value->presentationWords) word = 0;
    //Single Ptr assignment here, not the temporary-Ptr pattern in cache loads.
    auto* oldLevel = value->sceneLevel;
    value->sceneLevel = reinterpret_cast<NativeActorReferenceObject*>(value->resource->sceneLevels[0].level);
    if (value->sceneLevel) AddActorReference(value->sceneLevel);
    if (oldLevel) ReleaseActorReference(oldLevel);
    const auto wanted = value->resource->names->count;
    if (wanted > static_cast<std::int32_t>(value->nodeCapacity)) {
        auto* nodeAllocator = value->nodeAllocator;
        auto* replacement = static_cast<NativeActorSceneInstanceNode*>(nodeAllocator->methods->reallocate(
            nodeAllocator, value->nodes, static_cast<std::uint32_t>(wanted) * 0xa0u));
        const auto bytes = nodeAllocator->methods->blockSize(nodeAllocator, replacement);
        if (!replacement) return value; //0068cf28 failure retains nodeCount/buffer/capacity
        value->nodeCapacity = static_cast<std::uint32_t>(bytes / 0xa0u);
        value->nodes = replacement;
    }
    for (auto at = value->nodeCount; at < wanted; ++at) {
        auto* node = value->nodes + at;
        if (!node) continue; //native placement-construction pointer test
        node->enabled = 1;
        std::memset(&node->local, 0, 0x30);
        reinterpret_cast<std::uint32_t*>(&node->local)[0] = 0x3f800000u;
        reinterpret_cast<std::uint32_t*>(&node->local)[4] = 0x3f800000u;
        reinterpret_cast<std::uint32_t*>(&node->local)[8] = 0x3f800000u;
        std::memset(&node->world, 0, 0x6c); //world+presentation, bytes9d..9f untouched
    }
    //The original shrinking loop has no element side effects.
    value->nodeCount = wanted;
    return value;
}
void DestroyActorSceneInstance(NativeActorSceneInstance* value, std::uint32_t flags) {
    //006887ec body and006887cc deleting wrapper; callback-sensitive member tail.
    value->methods = &ActorSceneInstanceMethods();
    clearActorReference(value->sceneLevel);
    clearActorReference(value->resource);
    freeActorTable(value->auxiliary);
    //Node destructors are empty in the EXE. Its captured-count loop only increments.
    if (value->nodes) value->nodeAllocator->methods->release(value->nodeAllocator, value->nodes);
    clearActorReference(value->resource);
    clearActorReference(value->sceneLevel);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void BindGameEngineCharacterMethods(NativeGamePlayerActorMethods& methods) {
    methods.bounds = reinterpret_cast<decltype(methods.bounds)>(&actorEngineGetBounds);
    methods.cullingStatus = reinterpret_cast<decltype(methods.cullingStatus)>(&actorEngineCullingStatus);
    methods.getPresentation = reinterpret_cast<decltype(methods.getPresentation)>(&actorEngineGetPresentation);
    methods.submit = reinterpret_cast<decltype(methods.submit)>(&actorEngineSubmit);
    methods.hasReferences = reinterpret_cast<decltype(methods.hasReferences)>(&actorEngineHasReferences);
    methods.setReferences = reinterpret_cast<decltype(methods.setReferences)>(&actorEngineSetReferences);
    methods.release = reinterpret_cast<decltype(methods.release)>(&actorEngineRelease);
    methods.setBasis = reinterpret_cast<decltype(methods.setBasis)>(&actorEngineSetBasis);
    methods.setTransform = reinterpret_cast<decltype(methods.setTransform)>(&actorEngineTransform);
    methods.setPosition = reinterpret_cast<decltype(methods.setPosition)>(&actorEnginePosition);
    methods.setAngles = reinterpret_cast<decltype(methods.setAngles)>(&actorEngineAngles);
    methods.getTransform = reinterpret_cast<decltype(methods.getTransform)>(&actorEngineGetTransform);
    methods.evaluatePosition = reinterpret_cast<decltype(methods.evaluatePosition)>(&actorEngineEvaluatePosition);
    methods.getPosition = reinterpret_cast<decltype(methods.getPosition)>(&actorEngineGetPosition);
    methods.setVisible = reinterpret_cast<decltype(methods.setVisible)>(&actorEngineVisible);
    methods.setPresentation = reinterpret_cast<decltype(methods.setPresentation)>(&actorEnginePresentation);
    methods.setAnimation = reinterpret_cast<decltype(methods.setAnimation)>(&actorEngineAnimation);
    methods.findGeometryNode = reinterpret_cast<decltype(methods.findGeometryNode)>(&actorEngineFindGeometryNode);
    methods.geometryTree = reinterpret_cast<decltype(methods.geometryTree)>(&actorEngineTree);
    methods.animationGraph = reinterpret_cast<decltype(methods.animationGraph)>(&actorEngineGraph);
    methods.animationState = reinterpret_cast<decltype(methods.animationState)>(&actorEngineState);
    methods.animationDirector = reinterpret_cast<decltype(methods.animationDirector)>(&actorEngineDirector);
    methods.advance = reinterpret_cast<decltype(methods.advance)>(&actorEngineAdvance);
    methods.invalidate = reinterpret_cast<decltype(methods.invalidate)>(&actorEngineInvalidate);
    methods.synchronize = reinterpret_cast<decltype(methods.synchronize)>(&actorEngineSynchronize);
    methods.cull = reinterpret_cast<decltype(methods.cull)>(&actorEngineCull);
    methods.prepare = reinterpret_cast<decltype(methods.prepare)>(&actorEnginePrepare);
    methods.render = reinterpret_cast<decltype(methods.render)>(&actorEngineRender);
    methods.secondaryRender = reinterpret_cast<decltype(methods.secondaryRender)>(&actorEngineSecondaryRender);
    methods.buildCharacter = reinterpret_cast<decltype(methods.buildCharacter)>(&actorEngineBuild);
    methods.addEventHandler = reinterpret_cast<decltype(methods.addEventHandler)>(&actorEngineAddEventHandler);
    methods.removeEventHandler = reinterpret_cast<decltype(methods.removeEventHandler)>(&actorEngineRemoveEventHandler);
    methods.clone = reinterpret_cast<decltype(methods.clone)>(&actorEngineClone);
    methods.originTargets = reinterpret_cast<decltype(methods.originTargets)>(&actorEngineOriginTargets);
    methods.setBeforeBlend = reinterpret_cast<decltype(methods.setBeforeBlend)>(&actorEngineSetBeforeBlend);
    methods.resetAnimation = reinterpret_cast<decltype(methods.resetAnimation)>(&actorEngineResetAnimation);
    methods.distances = reinterpret_cast<decltype(methods.distances)>(&actorEngineDistances);
    methods.sceneResource = reinterpret_cast<decltype(methods.sceneResource)>(&actorEngineSceneResource);
    methods.setSceneResource = reinterpret_cast<decltype(methods.setSceneResource)>(&actorEngineSetScene);
    methods.geometryController = reinterpret_cast<decltype(methods.geometryController)>(&actorEngineGeometryController);
    methods.setGeometryController = reinterpret_cast<decltype(methods.setGeometryController)>(&actorEngineSetGeometryController);
    methods.observer = reinterpret_cast<decltype(methods.observer)>(&actorEngineObserver);
    methods.setObserver = reinterpret_cast<decltype(methods.setObserver)>(&actorEngineSetObserver);
    methods.load = reinterpret_cast<decltype(methods.load)>(&actorEngineLoad);
    methods.loadAnimations = reinterpret_cast<decltype(methods.loadAnimations)>(&actorEngineAnimations);
    methods.destroy = reinterpret_cast<decltype(methods.destroy)>(&actorEngineDestroy);
}
const NativeGamePlayerActorMethods& BaseGameActorMethods() {
    static const auto methods = [] {
        NativeGamePlayerActorMethods value;
        auto* entries = reinterpret_cast<std::uintptr_t*>(&value);
        for (std::size_t at = 0; at < sizeof(value) / sizeof(std::uintptr_t); ++at)
            entries[at] = reinterpret_cast<std::uintptr_t>(&_purecall); //007be2be actual CRT fatal handler
        value.hasReferences = reinterpret_cast<decltype(value.hasReferences)>(&actorEngineHasReferences);
        value.setReferences = reinterpret_cast<decltype(value.setReferences)>(&actorEngineSetReferences);
        value.destroy = reinterpret_cast<decltype(value.destroy)>(&actorBaseDestroy);
        return value;
    }();
    return methods;
}

NativeActorEngineCharacter* __cdecl CreateGameEngineCharacter() {
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* value = static_cast<NativeActorEngineCharacter*>(allocator->methods->allocate(allocator, 0x118));
    if (!value) return nullptr;
    return ConstructGameEngineCharacter(value);
}
NativeActorEngineCharacter* ConstructGameEngineCharacter(NativeActorEngineCharacter* value) {
    auto& services = GameActorEngineServices::Required();
    value->references = 0;
    value->actor.methods = &services.characterMethods;
    value->channels = &actorEngineChannels;
    value->resource = nullptr;
    value->instance = nullptr;
    value->sceneNodes.initialize(lrc_score_host::scoreAllocator);
    value->sceneNames = nullptr;
    InitializeActorGeometryTree(value->tree);
    value->center = nullptr;
    value->attachments.initialize(lrc_score_host::scoreAllocator);
    value->graph = nullptr;
    value->state = nullptr;
    value->director = nullptr;
    value->directorResource = -1;
    value->callback = nullptr;
    value->callbackArgument = nullptr;
    value->graphNodes.initialize(lrc_score_host::scoreAllocator);
    value->originVelocityTarget = value->angularVelocityTarget = nullptr;
    value->noAnimationDistanceSquared = value->noRenderDistance = value->boundingSphereRadius = 0;
    value->poseReady = 0;
    value->visible = value->inView = 1;
    value->extras.initialize(lrc_score_host::scoreAllocator);
    value->geometryController = nullptr;
    value->geometryDelta = 0;
    value->destructionObserver = nullptr;
    for (auto& word : value->presentationWords) word = 0;
    value->presentationWords[0] = value->presentationWords[1] = value->presentationWords[2] = 0x3f800000u;
    value->presentationWords[3] = value->presentationWords[4] = value->presentationWords[5] = 0x3f000000u;
    return value; // native byte+fb is deliberately not written
}
void DestroyGameEngineCharacter(NativeActorEngineCharacter* value, std::uint32_t flags) {
    auto& services = GameActorEngineServices::Required();
    value->actor.methods = &services.characterMethods;
    value->channels = &actorEngineChannels;
    if (value->destructionObserver) value->destructionObserver->methods->destroying(value->destructionObserver, value);
    for (auto at = value->extras.count - 1; at >= 0; --at) {
        auto* extra = value->extras.entries[at];
        if (extra) { freeActorTable(extra->handlers); lrc_score_host::releaseAnyMemory(extra); }
    }
    freeActorTable(value->extras);
    value->extras.entries = nullptr;
    value->extras.count = value->extras.capacity = 0;
    for (std::int32_t at = 0; at < value->attachments.count; ++at) destroyActorAttachment(value->attachments.entries[at]);
    freeActorTable(value->attachments);
    value->attachments.entries = nullptr;
    value->attachments.count = value->attachments.capacity = 0;
    services.ReleaseDirector(value->directorResource, value->director);
    value->director = nullptr;
    value->directorResource = -1;
    clearActorReference(value->graph);
    if (value->instance) { value->instance->methods->destroy(value->instance, 1); value->instance = nullptr; }
    clearActorReference(value->resource);
    if (value->state) { DestroyActorAnimationState(value->state, 1); value->state = nullptr; }
    value->center = nullptr;
    // Complete member destructor tail, including reloads after callbacks.
    freeActorTable(value->extras);
    freeActorTable(value->graphNodes);
    clearActorReference(value->graph);
    for (std::int32_t at = 0; at < value->attachments.count; ++at) destroyActorAttachment(value->attachments.entries[at]);
    freeActorTable(value->attachments);
    DestroyActorGeometryTree(value->tree);
    clearActorReference(value->sceneNames);
    freeActorTable(value->sceneNodes);
    clearActorReference(value->resource);
    value->actor.methods = &BaseGameActorMethods();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
std::uint32_t LoadGameEngineCharacter(NativeActorEngineCharacter* value, const char* resource,
                                    std::uint32_t extraPath, std::uint8_t createInstance) {
    foundation::DataBlock document;
    LoadActorDataBlock(document, resource);
    foundation::DataBlock external;
    LocalActorString directory(resource);
    ActorPathDirectory(directory.value);
    const foundation::DataBlock* scene;
    if (extraPath) {
        LoadActorDataBlock(external, reinterpret_cast<const char*>(static_cast<std::uintptr_t>(extraPath)));
        scene = external.FindNextBlock(external.FindName("scene"), -1);
    } else scene = document.FindNextBlock(document.FindName("scene"), -1);
    if (!scene) return 0;
    LocalActorString scenePath(scene->GetStr("dat", ""));
    resolveActorRelativePath(scenePath.value, directory.value);
    if (scenePath.value.count <= 1) return 0;
    auto& services = GameActorEngineServices::Required();
    auto* wrapper = services.Scene(ActorStringText(scenePath.value));
    NativeActorSceneResource* resolved = nullptr;
    if (wrapper) { CopyActorGeometryTree(value->tree, wrapper->tree); resolved = wrapper->scene; }
    assignActorReference(value->resource, resolved);
    if (!value->resource) return 0;
    const auto* attachments = scene->FindNextBlock(scene->FindName("attachments"), -1);
    if (attachments) {
        for (std::int32_t at = 0; at < attachments->BlockCount(); ++at) {
            const auto* block = attachments->GetBlock(at);
            if (!block) continue;
            const auto* name = block->BlockName();
            LocalActorString path(block->GetStr("dat", ""));
            const auto* bindingName = block->GetStr("bind", nullptr);
            auto* binding = bindingName ? FindActorGeometryNode(value->tree, bindingName) : nullptr;
            resolveActorRelativePath(path.value, directory.value);
            if (!name || !ActorStringText(path.value) || !binding) continue;
            const int appended = AppendActorSlot(value->attachments, 4);
            auto* target = value->attachments.entries + appended;
            initializeActorAttachment(*target);
            target->instance = nullptr;
            target->binding = binding;
            AssignActorString(target->name, name);
            target->visible = block->GetBool("visible", 1);
            wrapper = services.Scene(ActorStringText(path.value));
            resolved = nullptr;
            if (wrapper) { CopyActorGeometryTree(target->tree, wrapper->tree); resolved = wrapper->scene; }
            assignActorReference(target->resource, resolved);
        }
    }
    if (createInstance) {
        if (value->instance) { value->instance->methods->destroy(value->instance, 1); value->instance = nullptr; }
        value->sceneNodes.count = 0;
        value->instance = CreateActorSceneInstance(value->resource);
        selectActorSceneCenter(*value, *value->instance);
        assignActorReference(value->sceneNames, actorReference(value->resource->names));
        appendActorSceneMappings(value->sceneNodes, value->tree, value->sceneNames);
        for (std::int32_t at = 0; at < value->attachments.count; ++at) {
            auto* target = value->attachments.entries + at;
            if (target->instance) continue;
            target->instance = CreateActorSceneInstance(target->resource);
            selectActorSceneCenter(*value, *target->instance);
            assignActorReference(target->names, actorReference(target->resource->names));
            appendActorSceneMappings(target->sceneNodes, target->tree, target->names);
        }
    }
    value->noAnimationDistanceSquared = actorDistanceSquared(scene->GetReal("no_anim_dist", 300.0f));
    value->noRenderDistance = scene->GetReal("no_render_dist", 400.0f);
    value->boundingSphereRadius = scene->GetReal("bsphere_rad", 100.0f);
    if (!(value->actor.methods->loadAnimations(&value->actor, resource) & 0xffu)) return 0;
    return 1;
}
std::uint32_t SetGameEngineSceneResource(NativeActorEngineCharacter* value,
    NativeActorSceneResource* resource, std::uint8_t create) { //0059ed38,RET8
    assignActorReference(value->resource, resource);
    if (create) createActorSceneBindings(*value);
    return 1;
}
std::uint32_t BuildGameEngineCharacter(NativeActorEngineCharacter* value, float animationDistance,
    float renderDistance, float radius, NativeActorSceneResource* resource,
    const NativeActorGeometryTree* tree, NativeActorAnimationGraph* graph, std::uint8_t create) {
    //005a171c,RET1c. The distance setter here stores the second argument's raw
    //float; virtual+98 separately squares BOTH distances in its own body.
    assignActorReference(value->resource, resource);
    if (tree) CopyActorGeometryTree(value->tree, *tree);
    value->noAnimationDistanceSquared = actorDistanceSquared(animationDistance);
    std::memcpy(&value->noRenderDistance, &renderDistance, 4);
    std::memcpy(&value->boundingSphereRadius, &radius, 4);
    if (!value->resource) return 0;
    if (create) createActorSceneBindings(*value);
    assignActorReference(value->graph, graph);
    if (value->graph) {
        appendActorGraphMappings(*value);
        value->state = CreateActorAnimationState(value->graph);
        if (value->state) {
            value->state->methods->setEventHandler(value->state, &value->channels);
            value->state->methods->initialize(value->state);
            initializeActorGraphNodes(*value->graph, value->state);
            bindActorGraphTree(*value->graph, value->state, value->tree);
            if (value->director) value->director->methods->enable(value->director, 1);
        }
    }
    return 1;
}
NativeActorEngineCharacter* CloneGameEngineCharacter(NativeActorEngineCharacter* source, std::uint8_t create) {
    //005a2134: distinct allocation heap009b6a30. No attachment/extra tables,
    //callback pointers or captured state are copied by the original function.
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* value = static_cast<NativeActorEngineCharacter*>(allocator->methods->allocate(allocator, 0x118));
    if (value) ConstructGameEngineCharacter(value);
    copyActorReference(value->resource, source->resource);
    copyActorReference(value->graph, source->graph);
    CopyActorGeometryTree(value->tree, source->tree);
    value->directorResource = source->directorResource;
    if (create) createActorSceneBindings(*value);
    if (source->graph) {
        if (value->graph) {
            appendActorGraphMappings(*value);
            value->state = CreateActorAnimationState(value->graph);
            value->state->methods->setEventHandler(value->state, &value->channels);
        }
        value->director = GameActorEngineServices::Required().CloneDirector(
            source->directorResource, source->director, value->state);
        value->state->methods->initialize(value->state);
        initializeActorGraphNodes(*value->graph, value->state);
        if (value->director) value->director->methods->setEventHandler(value->director, &value->channels);
        if (value->state) {
            value->state->methods->initialize(value->state); //the second initialize is native
            initializeActorGraphNodes(*value->graph, value->state);
            bindActorGraphTree(*value->graph, value->state, value->tree);
            if (value->director) value->director->methods->enable(value->director, 1);
        }
    }
    std::memcpy(&value->noAnimationDistanceSquared, &source->noAnimationDistanceSquared, 4);
    std::memcpy(&value->noRenderDistance, &source->noRenderDistance, 4);
    std::memcpy(&value->boundingSphereRadius, &source->boundingSphereRadius, 4);
    return value;
}
std::uint32_t LoadGameEngineAnimations(NativeActorEngineCharacter* value, const char* resource) {
    foundation::DataBlock document;
    LoadActorDataBlock(document, resource);
    LocalActorString directory(resource);
    ActorPathDirectory(directory.value);
    auto& services = GameActorEngineServices::Required();
    auto* graph = services.Graph(resource, "animGraph");
    assignActorReference(value->graph, graph);
    if (!value->graph || !value->graph->root) {
        value->state = nullptr;
        value->director = nullptr; // native overwrites without destroying the previous owned objects
        return value->graph != nullptr;
    }
    for (std::int32_t at = 0; at < value->tree.count; ++at) {
        auto* node = value->tree.nodes + at;
        const auto* name = node->name; //capture before the lazy owner/allocator callbacks
        PrepareNativeActorBlend(ActorBlendOwner(*value->graph)); //0059f67a
        const auto id = FindNativeGameName(value->graph->contextNames, name);
        if (id != -1) AppendActorRecord(value->graphNodes, NativeActorGraphNodeMapping{node, id}, 0x20);
    }
    value->state = CreateActorAnimationState(value->graph);
    value->state->methods->setEventHandler(value->state, &value->channels);
    const auto* pdl = document.FindNextBlock(document.FindName("pdlGraph"), -1);
    if (pdl) {
        LocalActorString path(pdl->GetStr("pdl", "n/a"));
        resolveActorRelativePath(path.value, directory.value);
        value->directorResource = services.LoadDirector(ActorStringText(path.value));
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        if (value->directorResource == -1) {
            diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_character2.cpp", 0x27a);
            diagnostics.FatalWithShutdown("can't load PDL for animChar2");
            return 0;
        }
        value->director = services.CreateDirector(value->directorResource);
        if (!value->director) {
            diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_character2.cpp", 0x280);
            diagnostics.FatalWithShutdown("can't create state director for animChar2");
            return 0;
        }
        services.ReleaseDirectorId(value->directorResource);
        if (!(value->director->methods->initialize(value->director, value->graph, value->state) & 0xffu)) {
            services.ReleaseDirector(value->directorResource, value->director);
            value->director = nullptr;
            value->directorResource = -1;
            diagnostics.SetContext("../..\\prog/engine/anim_v20\\anim_character2.cpp", 0x289);
            diagnostics.FatalWithShutdown("can't init state director for animChar2");
            return 0;
        }
        if (value->state) {
            value->state->methods->initialize(value->state);
            initializeActorGraphNodes(*value->graph, value->state);
            value->director->methods->setEventHandler(value->director, &value->channels);
        }
    }
    if (value->state) {
        value->state->methods->initialize(value->state);
        initializeActorGraphNodes(*value->graph, value->state);
        bindActorGraphTree(*value->graph, value->state, value->tree);
        if (value->director) value->director->methods->enable(value->director, 1);
    }
    return 1;
}

NativeActorAnimationState* CreateActorAnimationState(NativeActorAnimationGraph* graph) {
    //005b9364: actual allocation0x58 comes from the caller's temporary heap.
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* storage = static_cast<NativeActorStateStorage*>(allocator->methods->allocate(allocator, 0x58));
    if (!storage) return nullptr;
    storage->state.methods = &actorStateMethods;
    storage->graph = graph;
    storage->names = &graph->parameters;
    storage->types = &graph->parameterTypes;
    storage->handler = nullptr;
    storage->cells.initialize(lrc_score_host::scoreAllocator);
    storage->timers.initialize(lrc_score_host::scoreAllocator);
    storage->sequences.initialize(lrc_score_host::scoreAllocator);
    storage->fifos.initialize(lrc_score_host::scoreAllocator);
    InitializeActorAnimationState(*storage);
    return &storage->state;
}
void InitializeActorAnimationState(NativeActorStateStorage& storage) {
    //005ba00c: failed realloc retains the previous count before MEMSET.
    auto count = storage.names->count;
    if (count > storage.cells.capacity) {
        auto* allocator = storage.cells.allocator;
        auto* cells = static_cast<NativeActorStateCell*>(allocator->methods->reallocate(
            allocator, storage.cells.entries, static_cast<std::uint32_t>(count * 8)));
        const auto bytes = allocator->methods->blockSize(allocator, cells);
        if (cells) {
            storage.cells.count = count;
            storage.cells.capacity = static_cast<std::int32_t>(bytes >> 3);
            storage.cells.entries = cells;
        } else count = storage.cells.count;
    } else storage.cells.count = count;
    std::memset(storage.cells.entries, 0, static_cast<std::uint32_t>(count * 8));
    for (std::int32_t at = 0; at < storage.cells.count; ++at) {
        if (storage.types->entries[at] != 8) continue;
        auto* allocator = lrc_score_host::scoreAllocator;
        auto* sequence = static_cast<NativeActorSequence*>(allocator->methods->allocate(allocator, 0x18));
        if (sequence) {
            sequence->items.initialize(lrc_score_host::scoreAllocator);
            sequence->mode = 0;
            sequence->blendStartTime = 0;
            if (sequence->items.capacity < sequence->items.count + 4) {
                auto* captured = sequence->items.allocator;
                auto* entries = static_cast<NativeActorSequenceItem*>(captured->methods->reallocate(
                    captured, sequence->items.entries, (sequence->items.count + 4) * 0x10));
                const auto bytes = captured->methods->blockSize(captured, entries);
                if (entries) { sequence->items.capacity = static_cast<std::int32_t>(bytes >> 4); sequence->items.entries = entries; }
            }
        }
        storage.cells.entries[at].value.sequence = sequence;
    }
    storage.globalTimeParameter = storage.graph->globalTimeParameter;
    storage.timers.count = storage.sequences.count = storage.fifos.count = 0;
    for (std::int32_t at = 0; at < storage.cells.count; ++at) {
        if (storage.types->entries[at] == 3) AppendActorRecord(storage.timers, at, 8);
        if (storage.types->entries[at] == 8) AppendActorRecord(storage.sequences, at, 1);
        if (storage.types->entries[at] == 6) AppendActorRecord(storage.fifos, at, 1);
    }
}
void ResetActorAnimationState(NativeActorStateStorage& storage) {
    releaseStateCells(storage);
    InitializeActorAnimationState(storage); // handler survives; index arrays reuse their allocations
}
void DestroyActorSequence(NativeActorSequence* sequence, std::uint32_t flags) {
    for (std::int32_t at = 0; at < sequence->items.count; ++at) {
        auto* old = sequence->items.entries[at].node;
        sequence->items.entries[at].node = nullptr;
        if (old) ReleaseActorReference(reference(old));
    }
    freeActorTable(sequence->items);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(sequence);
}
void DestroyActorAnimationState(NativeActorAnimationState* state, std::uint32_t flags) {
    auto& storage = stateStorage(state);
    storage.state.methods = &actorStateMethods;
    releaseStateCells(storage);
    freeActorTable(storage.fifos);
    freeActorTable(storage.sequences);
    freeActorTable(storage.timers);
    freeActorTable(storage.cells); // callbacks can repopulate cells before the member tail
    if (flags & 1u) lrc_score_host::releaseAnyMemory(state);
}
void UpdateActorAnimationState(NativeActorStateStorage& storage, float delta) {
    //005b9728, native timers -> heap sequences -> inline FIFO order.
    for (std::int32_t at = 0; at < storage.timers.count; ++at) {
        const auto id = storage.timers.entries[at];
        auto* cells = storage.cells.entries;
        if (cells[id].flags & 1u) continue;
        const auto scale = cells[id].timeScale;
        const double step = scale ? double(cells[scale].value.real) * delta : delta;
        cells[id].value.real = float(cells[id].value.real + step);
    }
    for (std::int32_t at = 0; at < storage.sequences.count; ++at) {
        const auto id = storage.sequences.entries[at];
        auto* cells = storage.cells.entries; // native captures before getFloat callback
        if (cells[id].flags & 1u) continue;
        const float now = storage.state.methods->getFloat(&storage.state, storage.globalTimeParameter);
        auto* sequence = cells[id].value.sequence;
        const auto mode = sequence->mode;
        if (sequence->items.count < (mode > 1 ? 2 : 1)) continue;
        auto* first = sequence->items.entries;
        if (first->remaining >= delta) {
            first->remaining -= delta;
            continue;
        }
        if (mode <= 1) continue;
        if (mode == 2 && first[1].overlap > 0) {
            sequence->mode = 3;
            if (first[1].flags & 1u) {
                auto* next = first[1].node;
                next->methods->resetTime(next, &storage.state, first->remaining);
                first = sequence->items.entries;
            }
            first->remaining += first[1].overlap;
            sequence->blendStartTime = now;
            continue;
        }
        auto* old = first->node;
        first->node = nullptr;
        if (old) ReleaseActorReference(reference(old));
        const auto remainingCount = sequence->items.count - 1;
        if (remainingCount > 0) std::memmove(sequence->items.entries, sequence->items.entries + 1, remainingCount * 0x10);
        sequence->items.count = remainingCount;
        if (remainingCount == 1) sequence->mode = 1;
        else {
            sequence->mode = 2;
            first = sequence->items.entries;
            if (first[1].flags & 1u) {
                auto* node = first->node;
                const float synchronized = node->methods->timeToSync(node, &storage.state, first->remaining);
                sequence->items.entries[0].remaining = synchronized;
            }
        }
    }
    for (std::int32_t at = 0; at < storage.fifos.count; ++at) {
        const auto id = storage.fifos.entries[at];
        auto* cells = storage.cells.entries;
        if (cells[id].flags & 1u) continue;
        const float now = storage.state.methods->getFloat(&storage.state, storage.globalTimeParameter);
        auto* fifo = reinterpret_cast<NativeActorGraphInlineFifo*>(&cells[id].value);
        if (fifo->mode <= 1 || !(double(now) - fifo->blendStart >= fifo->duration)) continue;
        fifo->current = fifo->next;
        auto* queued = fifo->queued;
        if (queued) {
            fifo->next = queued;
            fifo->duration = fifo->queuedDuration;
            fifo->queued = nullptr;
            fifo->blendStart = now;
            fifo->mode = 2;
            queued->methods->resume(queued, &storage.state, 1);
        } else {
            fifo->next = nullptr;
            fifo->mode = 1;
        }
    }
}

void AssignActorString(NativeScoreString& value, const char* text) {
    const auto needed = text ? static_cast<std::int32_t>(std::strlen(text)) + 1 : 1;
    char* destination;
    if (needed <= value.capacity) {
        value.count = needed;
        destination = value.characters;
    } else {
        auto* allocator = value.allocator;
        destination = static_cast<char*>(allocator->methods->reallocate(allocator, value.characters, needed));
        const auto capacity = allocator->methods->blockSize(allocator, destination);
        if (!destination) return;
        value.count = needed;
        value.capacity = static_cast<std::int32_t>(capacity);
        value.characters = destination;
    }
    if (text) std::memcpy(destination, text, needed);
    else *destination = 0;
}
const char* ActorStringText(const NativeScoreString& value) noexcept {
    return value.characters && value.count > 0 ? value.characters : "";
}
void ActorPathDirectory(NativeScoreString& value) {
    //00692d20 ->007a0528. Normalization only shrinks the current text; retain
    //its actual captured allocator and native byte-count including the NUL.
    const auto normalized = foundation::paths::Normalize(ActorStringText(value));
    AssignActorString(value, normalized.c_str());
    auto* start = value.characters;
    const auto* slash = std::strrchr(ActorStringText(value), '/');
    if (!slash) {
        AssignActorString(value, "");
        return;
    }
    const auto at = static_cast<std::int32_t>(slash - start);
    start[at + 1] = 0;
    value.count = at + 2;
}
bool LoadActorDataBlock(foundation::DataBlock& block, const char* path) {
    //00682000/00682160. Semantic DataBlock owns its genuine Engine parser;
    //it is never overlaid as the original allocation0x30/name-map prefix.
    block.Reset();
    if (!path || !*path) return false;
    auto& files = GameFoundationBridge::Required().Files();
    LocalActorString selected(path);
    if (!files.Exists(ActorStringText(selected.value), 0)) {
        lrc_score_host::appendString(&selected.value, ".blk"); //009f8a98
        if (!files.Exists(ActorStringText(selected.value), 0)) {
            const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(path));
            {
                LocalActorString formatted;
                AssignActorString(formatted.value, "");
                lrc_score_host::formatString(&formatted.value, 0x200, "%s.bin", &argument);
                AssignActorString(selected.value, ActorStringText(formatted.value));
            }
            if (!files.Exists(ActorStringText(selected.value), 0)) {
                {
                    LocalActorString formatted;
                    AssignActorString(formatted.value, "");
                    lrc_score_host::formatString(&formatted.value, 0x200, "%s.blk.bin", &argument);
                    AssignActorString(selected.value, ActorStringText(formatted.value));
                }
                if (!files.Exists(ActorStringText(selected.value), 0)) return false;
            }
        }
    }
    ActorFile file{files, files.Open(ActorStringText(selected.value), 0)};
    if (!file.handle || files.GetSize(*file.handle) < 0) return false;
    foundation::FileInput input(file.handle);
    return LoadActorDataBlockStream(block, input, ActorStringText(selected.value));
}
bool LoadActorDataBlockStream(foundation::DataBlock& block, foundation::FileInput& input, const char* path) {
    //00682960: three exact 4-byte reads precede format selection; plain text
    //seeks back to byte0 and copies chunks of64KiB before the real text parser.
    block.Reset();
    std::uint32_t signature, second, third;
    try {
        input.Read(&signature, 4);
        input.Read(&second, 4);
        input.Read(&third, 4);
    } catch (const foundation::StreamError&) {
        return false; // native IGenLoad read-exception boundary, not a syntax fallback
    }
    if (signature == 0x206b6c62u && second == 0x312e3100u) {
        block.LoadBinaryBody(input);
        return true;
    }
    ActorTextIncludes includes(GameFoundationBridge::Required().Files());
    if (signature == 0x42530000u && third == 0x6b6c6200u) {
        auto* allocator = lrc_score_host::defaultAllocator;
        auto* text = static_cast<char*>(allocator->methods->allocate(allocator, second));
        const auto got = input.TryRead(text, static_cast<std::int32_t>(second));
        bool loaded = false;
        try {
            if (got == static_cast<std::int32_t>(second))
                loaded = foundation::LoadDataBlockText(block,
                    std::string_view(text, static_cast<std::size_t>(second)), path, &includes);
        } catch (...) {
            lrc_score_host::releaseAnyMemory(text);
            throw;
        }
        lrc_score_host::releaseAnyMemory(text);
        return loaded;
    }
    input.SeekTo(0);
    ActorByteTable data;
    std::uint8_t chunk[0x10000];
    for (;;) {
        const auto count = input.TryRead(chunk, 0x10000);
        if (count <= 0) break;
        data.Append(chunk, count);
        if (count < 0x10000) break;
    }
    return foundation::LoadDataBlockText(block,
        std::string_view(reinterpret_cast<const char*>(data.table.entries), data.table.count), path, &includes);
}

void AddActorReference(NativeActorReferenceObject* value) {
    //006880ec. Reference tracing calls ClassName for its side effects; this
    //EXE contains no surviving printf/log call in the tracing path.
    if (value->flags & 1u) value->methods->className(value);
    ++value->references;
}
void ReleaseActorReference(NativeActorReferenceObject* value) {
    //00688104. Zero is diagnosed before decrement. A diagnostic callback that
    //returns still reaches the original decrement and deleting destructor.
    if (value->references == 0) {
        const auto* name = value->methods->className(value);
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/core\\dobject.cpp", 0x6b);
        diagnostics.FatalWithShutdown("ref_count already 0 %s %X", name, value);
    }
    if (value->flags & 1u) value->methods->className(value);
    const auto remaining = --value->references;
    if (remaining <= 0) {
        if (value->flags & 1u) value->methods->className(value);
        if (value) value->methods->destroy(value, 1);
    }
}
void EnqueueActorAnimation(NativeActorAnimationNode* controller, NativeActorAnimationState* state,
    NativeActorAnimationNode* node, float overlap, float remaining, std::uint8_t synchronize) {
    //005a5c04. The existing semantic SequenceController is a different owning
    //interface. This body retains the actual native state/Tab/DObject storage.
    auto* typed = reinterpret_cast<NativeActorSequenceController*>(controller);
    auto* sequence = state->methods->sequence(state, typed->sequenceParameter);
    const float now = state->methods->getFloat(state, typed->globalTimeParameter);
    auto count = sequence->items.count;
    if (count > 0 && node == sequence->items.entries[count - 1].node) return;
    if (count == 2 && sequence->mode == 3) {
        auto* first = sequence->items.entries;
        auto* old = first->node;
        if (old == node) {
            const float phase = float((double(now) - sequence->blendStartTime) / first[1].overlap);
            first->node = first[1].node;
            if (first[1].node) AddActorReference(reference(first[1].node));
            if (old) ReleaseActorReference(reference(old));
            first->remaining = first[1].remaining;
            first->overlap = first[1].overlap;
            first->flags = first[1].flags;
            auto* second = sequence->items.entries + 1;
            retainedAssign(second->node, node);
            sequence->items.entries[1].remaining = remaining;
            sequence->items.entries[1].overlap = overlap;
            sequence->items.entries[1].flags = 0;
            sequence->blendStartTime = float(now - (1.0 - phase) * overlap);
            sequence->items.entries[0].remaining = phase * overlap;
            return;
        }
    }
    const int at = AppendActorSlot(sequence->items, 16);
    auto* item = sequence->items.entries + at;
    item->node = nullptr;
    retainedAssign(item->node, node);
    item->remaining = remaining;
    item->overlap = overlap;
    item->flags = synchronize ? 1u : 0u;
    if (sequence->items.count == 1) {
        sequence->mode = 1;
        if (synchronize) {
            auto* first = sequence->items.entries[0].node;
            first->methods->resetTime(first, state, 0.0f);
        }
    } else if (sequence->items.count == 2) {
        sequence->mode = 2;
        if (synchronize) {
            auto* first = sequence->items.entries;
            const float synchronized = first->node->methods->timeToSync(first->node, state, first->remaining);
            sequence->items.entries[0].remaining = synchronized;
        }
    }
    node->methods->resume(node, state, 0);
}
void EnqueueActorFifo(NativeActorAnimationNode* controller, NativeActorAnimationState* state,
    NativeActorAnimationNode* node, float duration, float unusedTime) {
    auto& typed = *reinterpret_cast<NativeActorSequenceController*>(controller);
    auto& fifo = *reinterpret_cast<NativeActorGraphInlineFifo*>(
        state->methods->inlineWords(state, typed.sequenceParameter));
    const double now = state->methods->getFloat(state, typed.globalTimeParameter);
    if (!(duration >= 0)) duration = 0;
    switch (fifo.mode) {
    case 0:
        fifo.current = node;
        fifo.mode = 1;
        break;
    case 1:
        if (node == fifo.current) return;
        if (duration > 0) {
            fifo.next = node;
            fifo.duration = duration;
            fifo.blendStart = float(now);
            fifo.mode = 2;
        } else {
            fifo.current = node;
        }
        if (node) node->methods->resume(node, state, 1);
        break;
    case 2:
        if (node == fifo.next) return;
        if (node != fifo.current) {
            fifo.queued = node;
            fifo.queuedDuration = duration;
        } else {
            if (duration > 0 && fifo.duration > 0) {
                const double phase = (now - fifo.blendStart) / fifo.duration;
                fifo.current = fifo.next;
                fifo.next = node;
                fifo.duration = duration;
                fifo.blendStart = float(now - (1 - phase) * duration);
            } else {
                fifo.current = node;
                fifo.next = nullptr;
                fifo.mode = 1;
            }
            fifo.queued = nullptr;
        }
        break;
    }
}
void ClearActorFifo(NativeActorAnimationNode* controller, NativeActorAnimationState* state, std::uint8_t preserve) {
    auto* typed = reinterpret_cast<NativeActorSequenceController*>(controller);
    auto* fifo = reinterpret_cast<NativeActorGraphInlineFifo*>(state->methods->inlineWords(state, typed->sequenceParameter));
    if (preserve && fifo->current) {
        fifo->queued = nullptr;
        if (fifo->mode != 2) { fifo->next = nullptr; fifo->mode = 1; }
        return;
    }
    fifo->current = fifo->next = fifo->queued = nullptr;
    fifo->mode = 0;
    fifo->blendStart = 0.0f; //005a60ec leaves duration/queuedDuration untouched
}

void InitializeActorGeometryTree(NativeActorGeometryTree& tree) noexcept {
    tree.allocation = nullptr;
    tree.byteSize = 0;
    tree.nodes = nullptr;
    tree.count = 0;
    tree.invalidated = -1;
}
void CopyActorGeometryTree(NativeActorGeometryTree& destination, const NativeActorGeometryTree& source) {
    //00703678. Rebase only the observed nonnull pointer words; the +04
    //condition rebases the packed child-data word+00 in the original.
    if (destination.byteSize != source.byteSize) {
        if (destination.allocation) lrc_score_host::scoreAllocator->methods->release(
            lrc_score_host::scoreAllocator, destination.allocation);
        destination.allocation = nullptr;
        destination.byteSize = source.byteSize;
        if (source.byteSize > 0) destination.allocation = lrc_score_host::scoreAllocator->methods->allocate(
            lrc_score_host::scoreAllocator, static_cast<std::uint32_t>(source.byteSize));
    }
    std::memcpy(destination.allocation, source.allocation, destination.byteSize);
    destination.invalidated = source.invalidated;
    destination.nodes = static_cast<NativeActorGeometryNode*>(destination.allocation);
    destination.count = source.count;
    const auto sourceBase = reinterpret_cast<std::uintptr_t>(source.nodes);
    const auto destinationBase = reinterpret_cast<std::uintptr_t>(destination.nodes);
    const auto allocationDelta = reinterpret_cast<std::uintptr_t>(destination.allocation)
        - reinterpret_cast<std::uintptr_t>(source.allocation);
    for (std::int32_t at = 0; at < destination.count; ++at) {
        auto& node = destination.nodes[at];
        if (node.parent) {
            const auto relative = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(node.parent) - sourceBase);
            node.parent = reinterpret_cast<NativeActorGeometryNode*>(destinationBase + (relative / 0x70) * 0x70);
        }
        if (node.childCount) {
            const auto relative = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(node.childData) - sourceBase);
            node.childData = reinterpret_cast<void*>(destinationBase + (relative / 0x70) * 0x70);
        }
        if (node.name) node.name = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(node.name) + allocationDelta);
    }
}
NativeActorGeometryNode* FindActorGeometryNode(NativeActorGeometryTree& tree, const char* name) {
    for (std::int32_t at = 0; at < tree.count; ++at)
        if (_stricmp(tree.nodes[at].name, name) == 0) return tree.nodes + at;
    return nullptr;
}
void DestroyActorGeometryTree(NativeActorGeometryTree& tree) {
    if (tree.allocation) lrc_score_host::scoreAllocator->methods->release(
        lrc_score_host::scoreAllocator, tree.allocation);
    tree.allocation = nullptr;
    tree.byteSize = 0; // nodes/count/invalidation deliberately retain their words
}

}
