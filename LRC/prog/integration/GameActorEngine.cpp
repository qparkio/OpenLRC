#include "GameActorEngine.h"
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
// Relocated addresses of the single renderer state. These pointers borrow the
// composition-owned words; they are not a second copy of their values.
float* actorCharacterCameraWords;
float* actorCharacterFrustumWords;
float* actorCharacterFrustumPlaneWords;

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
float sequencePhase(float now, float start, float overlap) {
    float result;
    __asm {
        fld now
        fsub start
        fdiv overlap
        fstp result
    }
    return result;
}
void sequenceReverseTimes(float now, float phase, float overlap, float* start, float* remaining) {
    const float one = 1.0f; // native009015ec
    __asm {
        fld one
        fld phase
        fsub st(1), st(0)
        fld overlap
        fchs
        fmulp st(2), st(0)
        fld now
        faddp st(2), st(0)
        fxch
        mov eax, start
        fstp dword ptr [eax]
        fmul overlap
        mov eax, remaining
        fstp dword ptr [eax]
    }
}

template<class T> void appendStateRecord(ScoreNativeTable<T>& table, const T& value, std::int32_t growth) {
    const auto needed = table.count + 1;
    if (needed > table.capacity) {
        const auto requested = ((table.count + growth) / growth) * growth;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<T*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(requested * sizeof(T))));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, sizeof(T), &value, growth);
            return;
        }
        table.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
        table.entries = replacement;
    }
    table.entries[table.count] = value;
    ++table.count;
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
float actorTimerAdvance(float value, float scale, float delta, bool scaled) {
    float result;
    if (scaled) {
        __asm {
            fld scale
            fmul delta
            fadd value
            fstp result
        }
    } else {
        __asm {
            fld value
            fadd delta
            fstp result
        }
    }
    return result;
}
bool actorRemainingAtLeast(float value, float delta) {
    std::uint8_t result;
    __asm {
        fld value
        fcomp delta
        fnstsw ax
        sahf
        setnc result
    }
    return result != 0; // native JNC: unordered is false
}
float actorRemainingSubtract(float value, float delta) {
    float result;
    __asm {
        fld value
        fsub delta
        fstp result
    }
    return result;
}
float actorRemainingAdd(float value, float extra) {
    float result;
    __asm {
        fld extra
        fadd value
        fstp result
    }
    return result;
}
bool actorPositiveOverlap(float value) {
    const float zero = 0.0f; //00901778
    std::uint8_t result;
    __asm {
        fld value
        fcomp zero
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}
bool actorFifoComplete(float now, float start, float duration) {
    std::uint8_t result;
    __asm {
        fld start
        fsubr now
        fcomp duration
        fnstsw ax
        sahf
        setnc result
    }
    return result != 0;
}
struct NativeActorInlineFifo {
    NativeActorAnimationNode* current;
    NativeActorAnimationNode* next;
    NativeActorAnimationNode* queued;
    float duration, queuedDuration;
    std::int32_t mode;
    float start;
};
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
template<class T> struct UninitializedActorRecord { std::int32_t index; bool construct; };
template<class T> UninitializedActorRecord<T> appendUninitializedActor(ScoreNativeTable<T>& table,
                                                                     std::int32_t growth) {
    auto index = table.count;
    const auto needed = index + 1;
    if (needed <= table.capacity) { table.count = needed; return {index, true}; }
    const auto requested = needed > table.capacity + growth ? needed : table.capacity + growth;
    auto* allocator = table.allocator;
    auto* old = table.entries;
    const auto success = allocator->methods->hasCapacity(allocator, old, requested * sizeof(T));
    const auto bytes = allocator->methods->blockSize(allocator, old);
    if (success) {
        // Same native +1c Boolean-to-pointer stores as the character/cache
        // producers. The ordinary real heap takes the InsertArray path.
        index = table.count;
        table.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
        table.entries = reinterpret_cast<T*>(static_cast<std::uintptr_t>(static_cast<std::uint8_t>(success)));
        ++table.count;
        return {index, true};
    }
    index = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
        &table.count, table.allocator, table.count, 1, sizeof(T), nullptr, growth);
    return {index, index >= 0}; // native negative result continues into the caller's indexing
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
        if (id != -1) appendStateRecord(table, NativeActorSceneNodeMapping{id, node}, 0x20);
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
        if (id != -1) appendStateRecord(value.graphNodes, NativeActorGraphNodeMapping{node, id}, 0x20);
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
float actorSquareDistance(float value) {
    float result;
    __asm {
        fld value
        fmul st(0), st(0)
        fstp result
    }
    return result;
}
void __fastcall actorSceneDestroy(NativeActorSceneInstance* value, void*, std::uint32_t flags) {
    DestroyActorSceneInstance(value, flags);
}
const std::uint32_t actorSceneLiteral_00904f68 = 0x3fddb3f1u;
const std::uint32_t actorSceneLiteral_00904f6c = 0x3f93cd29u;
const std::uint32_t actorSceneLiteral_00904f70 = 0x3f13cd29u;
__declspec(naked) void __fastcall transformScenePresentation(const NativeActorPresentationData*,
    NativeActorPresentationData*, const NativeScoreTransform*) { //00719a44, RET4
    __asm {
        SUB esp, 0x24
        MOV eax, dword ptr [esp + 0x28]
        FLD dword ptr [eax]
        FSTP dword ptr [esp]
        FLD dword ptr [eax + 4]
        FSTP dword ptr [esp + 4]
        FLD dword ptr [eax + 8]
        FSTP dword ptr [esp + 8]
        FLD dword ptr [eax + 0xc]
        FST dword ptr [esp + 0xc]
        FLD dword ptr [eax + 0x10]
        FST dword ptr [esp + 0x10]
        FLD dword ptr [eax + 0x14]
        FST dword ptr [esp + 0x14]
        FLD dword ptr [eax + 0x18]
        FSTP dword ptr [esp + 0x18]
        FLD dword ptr [eax + 0x1c]
        FSTP dword ptr [esp + 0x1c]
        FLD dword ptr [eax + 0x20]
        MOV eax, dword ptr [ecx]
        FSTP dword ptr [esp + 0x20]
        MOV dword ptr [edx], eax
        MOV eax, dword ptr [ecx + 4]
        MOV dword ptr [edx + 4], eax
        MOV eax, dword ptr [ecx + 8]
        MOV dword ptr [edx + 8], eax
        FLD dword ptr [ecx + 0x24]
        FMUL st(0), st(3)
        FLD dword ptr [ecx + 0x28]
        FMUL st(0), st(4)
        FLD dword ptr [ecx + 0x2c]
        FMULP st(5), st(0)
        FLD dword ptr [ecx + 0xc]
        FMUL st(0), st(4)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x10]
        FMUL st(0), st(4)
        FADDP st(1), st(0)
        FLD dword ptr [ecx + 0x14]
        FMULP st(4), st(0)
        FXCH st(3)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x18]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FLD dword ptr [ecx + 0x1c]
        FMUL st(0), st(2)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x20]
        FMULP st(2), st(0)
        FXCH st(1)
        FADDP st(3), st(0)
        FSTP dword ptr [edx + 0xc]
        FSTP dword ptr [edx + 0x10]
        FSTP dword ptr [edx + 0x14]
        FLD dword ptr [ecx + 0x24]
        FLD dword ptr [esp + 0x18]
        FMUL st(1), st(0)
        FLD dword ptr [ecx + 0x28]
        FMUL st(0), st(1)
        FLD dword ptr [ecx + 0x2c]
        FMULP st(2), st(0)
        FLD dword ptr [ecx + 0xc]
        FLD dword ptr [esp + 0x1c]
        FMUL st(1), st(0)
        FXCH st(1)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x10]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x14]
        FMULP st(1), st(0)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x18]
        FLD dword ptr [esp + 0x20]
        FMUL st(1), st(0)
        FXCH st(1)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x1c]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x20]
        FMULP st(1), st(0)
        FADDP st(2), st(0)
        FXCH st(2)
        FSTP dword ptr [edx + 0x18]
        FXCH st(1)
        FSTP dword ptr [edx + 0x1c]
        FSTP dword ptr [edx + 0x20]
        FLD dword ptr [ecx + 0x24]
        FLD dword ptr [esp]
        FMUL st(1), st(0)
        FLD dword ptr [ecx + 0x28]
        FMUL st(0), st(1)
        FLD dword ptr [ecx + 0x2c]
        FMULP st(2), st(0)
        FLD dword ptr [ecx + 0xc]
        FLD dword ptr [esp + 4]
        FMUL st(1), st(0)
        FXCH st(1)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x10]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x14]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x18]
        FLD dword ptr [esp + 8]
        FMUL st(1), st(0)
        FXCH st(1)
        FADDP st(5), st(0)
        FLD dword ptr [ecx + 0x1c]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x20]
        FMUL st(0), st(1)
        FADDP st(4), st(0)
        FXCH st(4)
        FSTP dword ptr [edx + 0x24]
        FXCH st(1)
        FSTP dword ptr [edx + 0x28]
        FXCH st(1)
        FSTP dword ptr [edx + 0x2c]
        FLD dword ptr [esp + 0xc]
        FMUL st(0), st(1)
        FLD dword ptr [esp + 0x10]
        FLD st(0)
        FXCH st(4)
        FMULP st(1), st(0)
        FXCH st(3)
        FMUL dword ptr [esp]
        FADDP st(1), st(0)
        FLD dword ptr [ecx + 0x30]
        FMUL st(0), st(1)
        FLD dword ptr [ecx + 0x34]
        FMUL st(0), st(2)
        FLD dword ptr [ecx + 0x38]
        FMULP st(3), st(0)
        FLD dword ptr [esp + 0x14]
        FLD st(0)
        FMULP st(5), st(0)
        FXCH st(4)
        FADDP st(5), st(0)
        FLD dword ptr [ecx + 0x3c]
        FMUL st(0), st(5)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x40]
        FMUL st(0), st(5)
        FADDP st(1), st(0)
        FLD dword ptr [ecx + 0x44]
        FMULP st(5), st(0)
        FXCH st(4)
        FADDP st(2), st(0)
        FLD dword ptr [esp + 8]
        FMUL st(3), st(0)
        FXCH st(3)
        FMUL dword ptr [actorSceneLiteral_00904f68]
        FLD dword ptr [ecx + 0x48]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x4c]
        FMUL st(0), st(1)
        FADDP st(5), st(0)
        FLD dword ptr [ecx + 0x50]
        FMULP st(1), st(0)
        FADDP st(2), st(0)
        FLD dword ptr [esp + 0xc]
        FLD st(0)
        FMULP st(4), st(0)
        FLD dword ptr [esp + 0x14]
        FMUL dword ptr [esp]
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x54]
        FMUL st(0), st(4)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x58]
        FMUL st(0), st(4)
        FADDP st(5), st(0)
        FLD dword ptr [ecx + 0x5c]
        FMULP st(4), st(0)
        FXCH st(3)
        FADDP st(2), st(0)
        FXCH st(2)
        FMUL dword ptr [esp]
        FLD dword ptr [esp + 0x10]
        FLD st(0)
        FMUL dword ptr [esp + 4]
        FSUBP st(2), st(0)
        FLD dword ptr [ecx + 0x60]
        FMUL st(0), st(2)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x64]
        FMUL st(0), st(2)
        FADDP st(5), st(0)
        FLD dword ptr [ecx + 0x68]
        FMULP st(2), st(0)
        FXCH st(1)
        FADDP st(2), st(0)
        FXCH st(2)
        FSTP dword ptr [edx + 0x30]
        FXCH st(2)
        FSTP dword ptr [edx + 0x34]
        FXCH st(1)
        FSTP dword ptr [edx + 0x38]
        FLD dword ptr [esp + 0x18]
        FMUL st(0), st(1)
        FLD dword ptr [esp + 0x1c]
        FLD st(0)
        FMUL dword ptr [esp + 0xc]
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x30]
        FMUL st(0), st(2)
        FLD dword ptr [ecx + 0x34]
        FMUL st(0), st(3)
        FLD dword ptr [ecx + 0x38]
        FMULP st(4), st(0)
        FXCH st(2)
        FMUL dword ptr [esp + 0x14]
        FLD dword ptr [esp + 0x20]
        FLD st(0)
        FMULP st(6), st(0)
        FXCH st(5)
        FADDP st(1), st(0)
        FLD dword ptr [ecx + 0x3c]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x40]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x44]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FLD dword ptr [esp + 0x14]
        FMUL st(4), st(0)
        FXCH st(4)
        FMUL dword ptr [actorSceneLiteral_00904f68]
        FLD dword ptr [ecx + 0x48]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x4c]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x50]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FLD dword ptr [esp + 0x18]
        FMUL st(4), st(0)
        FLD dword ptr [esp + 0x20]
        FMUL dword ptr [esp + 0xc]
        FADDP st(5), st(0)
        FLD dword ptr [ecx + 0x54]
        FMUL st(0), st(5)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x58]
        FMUL st(0), st(5)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x5c]
        FMULP st(5), st(0)
        FXCH st(4)
        FADDP st(3), st(0)
        FLD dword ptr [esp + 0xc]
        FMUL st(0), st(4)
        FLD dword ptr [esp + 0x10]
        FMUL dword ptr [esp + 0x1c]
        FSUBP st(1), st(0)
        FLD dword ptr [ecx + 0x60]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x64]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x68]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FSTP dword ptr [edx + 0x3c]
        FSTP dword ptr [edx + 0x40]
        FSTP dword ptr [edx + 0x44]
        FLD dword ptr [esp + 0x1c]
        FMUL st(1), st(0)
        FXCH st(1)
        FMUL dword ptr [actorSceneLiteral_00904f6c]
        FLD dword ptr [ecx + 0x30]
        FMUL st(0), st(1)
        FLD dword ptr [ecx + 0x34]
        FMUL st(0), st(2)
        FLD dword ptr [ecx + 0x38]
        FMULP st(3), st(0)
        FLD dword ptr [esp + 0x20]
        FMUL st(4), st(0)
        FXCH st(4)
        FMUL dword ptr [actorSceneLiteral_00904f6c]
        FLD dword ptr [ecx + 0x3c]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x40]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x44]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FLD st(3)
        FMUL st(0), st(0)
        FLD dword ptr [ecx + 0x48]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x4c]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x50]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FLD dword ptr [esp + 0x18]
        FLD st(0)
        FMULP st(5), st(0)
        FXCH st(4)
        FMUL dword ptr [actorSceneLiteral_00904f6c]
        FLD dword ptr [ecx + 0x54]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x58]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x5c]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FLD st(3)
        FMUL st(0), st(0)
        FLD dword ptr [esp + 0x1c]
        FMUL st(0), st(0)
        FSUBP st(1), st(0)
        FMUL dword ptr [actorSceneLiteral_00904f70]
        FLD dword ptr [ecx + 0x60]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x64]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x68]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FXCH st(1)
        FSTP dword ptr [edx + 0x48]
        FSTP dword ptr [edx + 0x4c]
        FSTP dword ptr [edx + 0x50]
        FLD dword ptr [esp + 4]
        FMUL st(1), st(0)
        FLD dword ptr [esp + 0x1c]
        FLD st(0)
        FMUL dword ptr [esp]
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x30]
        FMUL st(0), st(3)
        FLD dword ptr [ecx + 0x34]
        FMUL st(0), st(4)
        FLD dword ptr [ecx + 0x38]
        FMULP st(5), st(0)
        FXCH st(2)
        FMUL dword ptr [esp + 8]
        FLD dword ptr [esp + 0x20]
        FLD st(0)
        FMULP st(5), st(0)
        FXCH st(4)
        FADDP st(1), st(0)
        FLD dword ptr [ecx + 0x3c]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x40]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x44]
        FMULP st(1), st(0)
        FADDP st(4), st(0)
        FLD dword ptr [esp + 8]
        FMUL st(3), st(0)
        FXCH st(3)
        FMUL dword ptr [actorSceneLiteral_00904f68]
        FLD dword ptr [ecx + 0x48]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x4c]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x50]
        FMULP st(1), st(0)
        FADDP st(4), st(0)
        FLD dword ptr [esp + 0x18]
        FLD st(0)
        FMULP st(4), st(0)
        FLD dword ptr [esp + 0x20]
        FMUL dword ptr [esp]
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x54]
        FMUL st(0), st(4)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x58]
        FMUL st(0), st(4)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x5c]
        FMULP st(4), st(0)
        FXCH st(3)
        FADDP st(4), st(0)
        FLD dword ptr [esp]
        FMUL st(3), st(0)
        FLD dword ptr [esp + 0x1c]
        FXCH st(1)
        FADD st(0), st(0)
        FXCH st(1)
        FMUL dword ptr [esp + 4]
        FSUBP st(4), st(0)
        FLD dword ptr [ecx + 0x60]
        FMUL st(0), st(4)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x64]
        FMUL st(0), st(4)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x68]
        FMULP st(4), st(0)
        FXCH st(3)
        FADDP st(4), st(0)
        FSTP dword ptr [edx + 0x54]
        FSTP dword ptr [edx + 0x58]
        FXCH st(1)
        FSTP dword ptr [edx + 0x5c]
        FST dword ptr [esp + 0x20]
        FLD dword ptr [esp + 4]
        FLD st(0)
        FMULP st(2), st(0)
        FLD dword ptr [ecx + 0x30]
        FMUL st(0), st(2)
        FLD dword ptr [ecx + 0x34]
        FMUL st(0), st(3)
        FXCH st(2)
        FADD st(0), st(0)
        FLD dword ptr [ecx + 0x38]
        FMULP st(4), st(0)
        FLD dword ptr [esp + 8]
        FMUL st(1), st(0)
        FLD dword ptr [ecx + 0x3c]
        FMUL st(0), st(2)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x40]
        FMUL st(0), st(2)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x44]
        FMULP st(2), st(0)
        FXCH st(1)
        FADDP st(4), st(0)
        FLD st(0)
        FMUL st(0), st(0)
        FMUL dword ptr [actorSceneLiteral_00904f68]
        FLD dword ptr [ecx + 0x48]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x4c]
        FMUL st(0), st(1)
        FADDP st(4), st(0)
        FLD dword ptr [ecx + 0x50]
        FMULP st(1), st(0)
        FADDP st(4), st(0)
        FLD dword ptr [esp + 0x20]
        FMULP st(1), st(0)
        FLD dword ptr [ecx + 0x54]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x58]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x5c]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FLD dword ptr [esp]
        FMUL st(0), st(0)
        FLD dword ptr [esp + 4]
        FMUL st(0), st(0)
        FSUBP st(1), st(0)
        FLD dword ptr [ecx + 0x60]
        FMUL st(0), st(1)
        FADDP st(2), st(0)
        FLD dword ptr [ecx + 0x64]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [ecx + 0x68]
        FMULP st(1), st(0)
        FADDP st(3), st(0)
        FSTP dword ptr [edx + 0x60]
        FSTP dword ptr [edx + 0x64]
        FSTP dword ptr [edx + 0x68]
        ADD esp, 0x24
        RET 4
    }
}

// END SCENE PRESENTATION KERNEL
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
    //0068d3e3..0068d437. Distance never rounds through a float temporary;
    //FCOM/JBE accepts an unordered comparison exactly as the native selector.
    NativeActorSceneLevel* result;
    __asm {
        mov edx, matrix
        mov ecx, count
        test ecx, ecx
        fld dword ptr [edx+24h]
        fld dword ptr [edx+28h]
        fld dword ptr [edx+2ch]
        mov edi, view
        fxch st(2)
        fsub dword ptr [edi]
        fmul st(0), st(0)
        xor edx, edx
        fxch st(1)
        fsub dword ptr [edi+4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fxch st(1)
        fsub dword ptr [edi+8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        test ecx, ecx
        jle actor_scene_no_level
        mov ebx, records
actor_scene_level_loop:
        fcom dword ptr [ebx+edx*8+4]
        fnstsw ax
        sahf
        jbe actor_scene_level_found
        inc edx
        cmp edx, ecx
        jl actor_scene_level_loop
actor_scene_no_level:
        fstp st(0)
        mov result, 0
        jmp actor_scene_level_done
actor_scene_level_found:
        fstp st(0)
        mov eax, dword ptr [ebx+edx*8]
        mov result, eax
actor_scene_level_done:
    }
    return result;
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
// BEGIN CHARACTER SOURCE KERNELS
const std::uint32_t actorCharacterLiteral_00901524 = 0x00000000u;
const std::uint32_t actorCharacterLiteral_00901538 = 0x00000000u;
const std::uint32_t actorCharacterLiteral_00901534 = 0x00000000u;
void __fastcall actorGeometryInvalidateBody(NativeActorGeometryTree* tree, void*) { //00703ea0
    tree->invalidated = -1;
}
NativeActorGeometryNode* __fastcall actorGeometryFindBody(NativeActorGeometryTree* tree, void*, const char* name) { //007037a8
    return FindActorGeometryNode(*tree, name);
}
__declspec(naked) void __fastcall actorGeometryBody(NativeActorGeometryTree*, void*) { //0070385c
    __asm {
    actorGeometryBody_0070385c:
        SUB esp, 0x38
    actorGeometryBody_0070385f:
        MOV eax, dword ptr [ecx + 0xc]
    actorGeometryBody_00703862:
        MOV edx, dword ptr [ecx + 0x10]
    actorGeometryBody_00703865:
        CMP edx, eax
    actorGeometryBody_00703867:
        JGE actorGeometryBody_00703a9c
    actorGeometryBody_0070386d:
        TEST eax, eax
    actorGeometryBody_0070386f:
        JE actorGeometryBody_00703a9c
    actorGeometryBody_00703875:
        TEST edx, edx
    actorGeometryBody_00703877:
        JL actorGeometryBody_00703aa0
    actorGeometryBody_0070387d:
        INC edx
    actorGeometryBody_0070387e:
        CMP edx, eax
    actorGeometryBody_00703880:
        JGE actorGeometryBody_00703a95
    actorGeometryBody_00703886:
        LEA eax, [edx + edx]
    actorGeometryBody_00703889:
        ADD eax, eax
    actorGeometryBody_0070388b:
        ADD eax, eax
    actorGeometryBody_0070388d:
        SUB eax, edx
    actorGeometryBody_0070388f:
        ADD eax, eax
    actorGeometryBody_00703891:
        ADD eax, eax
    actorGeometryBody_00703893:
        ADD eax, eax
    actorGeometryBody_00703895:
        ADD eax, eax
    actorGeometryBody_00703897:
        MOV dword ptr [esp + 0x34], ebx
    actorGeometryBody_0070389b:
        MOV ebx, edx
    actorGeometryBody_0070389d:
        MOV edx, eax
    actorGeometryBody_0070389f:
        MOV dword ptr [esp + 0x30], esi
    actorGeometryBody_007038a3:
        MOV eax, dword ptr [ecx + 8]
    actorGeometryBody_007038a6:
        MOV esi, dword ptr [edx + eax + 8]
    actorGeometryBody_007038aa:
        INC ebx
    actorGeometryBody_007038ab:
        FLD dword ptr [esi + 0x3c]
    actorGeometryBody_007038ae:
        FLD st(0)
    actorGeometryBody_007038b0:
        FLD dword ptr [edx + eax + 0xc]
    actorGeometryBody_007038b4:
        FMUL st(1), st(0)
    actorGeometryBody_007038b6:
        FLD dword ptr [esi + 0x48]
    actorGeometryBody_007038b9:
        FLD st(0)
    actorGeometryBody_007038bb:
        FLD dword ptr [edx + eax + 0x10]
    actorGeometryBody_007038bf:
        FMUL st(1), st(0)
    actorGeometryBody_007038c1:
        FXCH st(1)
    actorGeometryBody_007038c3:
        FADDP st(4), st(0)
    actorGeometryBody_007038c5:
        FLD dword ptr [esi + 0x54]
    actorGeometryBody_007038c8:
        FLD st(0)
    actorGeometryBody_007038ca:
        FLD st(1)
    actorGeometryBody_007038cc:
        FXCH st(1)
    actorGeometryBody_007038ce:
        FMUL dword ptr [edx + eax + 0x14]
    actorGeometryBody_007038d2:
        FADDP st(6), st(0)
    actorGeometryBody_007038d4:
        FLD st(3)
    actorGeometryBody_007038d6:
        FXCH st(6)
    actorGeometryBody_007038d8:
        FSTP dword ptr [esp]
    actorGeometryBody_007038db:
        FLD st(6)
    actorGeometryBody_007038dd:
        FMUL dword ptr [edx + eax + 0x18]
    actorGeometryBody_007038e1:
        FXCH st(6)
    actorGeometryBody_007038e3:
        FMUL dword ptr [edx + eax + 0x1c]
    actorGeometryBody_007038e7:
        FADDP st(6), st(0)
    actorGeometryBody_007038e9:
        FLD st(1)
    actorGeometryBody_007038eb:
        FMUL dword ptr [edx + eax + 0x20]
    actorGeometryBody_007038ef:
        FADDP st(6), st(0)
    actorGeometryBody_007038f1:
        FLD st(6)
    actorGeometryBody_007038f3:
        FXCH st(6)
    actorGeometryBody_007038f5:
        FSTP dword ptr [esp + 0xc]
    actorGeometryBody_007038f9:
        FLD st(3)
    actorGeometryBody_007038fb:
        FXCH st(6)
    actorGeometryBody_007038fd:
        FMUL dword ptr [edx + eax + 0x24]
    actorGeometryBody_00703901:
        FXCH st(6)
    actorGeometryBody_00703903:
        FMUL dword ptr [edx + eax + 0x28]
    actorGeometryBody_00703907:
        FADDP st(6), st(0)
    actorGeometryBody_00703909:
        FLD dword ptr [edx + eax + 0x2c]
    actorGeometryBody_0070390d:
        FMUL st(1), st(0)
    actorGeometryBody_0070390f:
        FXCH st(1)
    actorGeometryBody_00703911:
        FADDP st(6), st(0)
    actorGeometryBody_00703913:
        FXCH st(5)
    actorGeometryBody_00703915:
        FSTP dword ptr [esp + 0x18]
    actorGeometryBody_00703919:
        FLD dword ptr [edx + eax + 0x30]
    actorGeometryBody_0070391d:
        FMUL st(6), st(0)
    actorGeometryBody_0070391f:
        FXCH st(6)
    actorGeometryBody_00703921:
        FADD dword ptr [esi + 0x60]
    actorGeometryBody_00703924:
        FXCH st(3)
    actorGeometryBody_00703926:
        FMUL dword ptr [edx + eax + 0x34]
    actorGeometryBody_0070392a:
        FADDP st(3), st(0)
    actorGeometryBody_0070392c:
        FMUL dword ptr [edx + eax + 0x38]
    actorGeometryBody_00703930:
        FADDP st(2), st(0)
    actorGeometryBody_00703932:
        FXCH st(1)
    actorGeometryBody_00703934:
        FSTP dword ptr [esp + 0x24]
    actorGeometryBody_00703938:
        FLD dword ptr [esi + 0x40]
    actorGeometryBody_0070393b:
        FLD st(0)
    actorGeometryBody_0070393d:
        FMULP st(3), st(0)
    actorGeometryBody_0070393f:
        FLD dword ptr [esi + 0x4c]
    actorGeometryBody_00703942:
        FLD st(0)
    actorGeometryBody_00703944:
        FMULP st(3), st(0)
    actorGeometryBody_00703946:
        FXCH st(2)
    actorGeometryBody_00703948:
        FADDP st(3), st(0)
    actorGeometryBody_0070394a:
        FLD st(1)
    actorGeometryBody_0070394c:
        FLD dword ptr [esi + 0x58]
    actorGeometryBody_0070394f:
        FLD st(0)
    actorGeometryBody_00703951:
        FMUL dword ptr [edx + eax + 0x14]
    actorGeometryBody_00703955:
        FADDP st(5), st(0)
    actorGeometryBody_00703957:
        FLD st(3)
    actorGeometryBody_00703959:
        FXCH st(5)
    actorGeometryBody_0070395b:
        FSTP dword ptr [esp + 4]
    actorGeometryBody_0070395f:
        FLD st(2)
    actorGeometryBody_00703961:
        FMUL dword ptr [edx + eax + 0x18]
    actorGeometryBody_00703965:
        FXCH st(5)
    actorGeometryBody_00703967:
        FMUL dword ptr [edx + eax + 0x1c]
    actorGeometryBody_0070396b:
        FADDP st(5), st(0)
    actorGeometryBody_0070396d:
        FLD st(0)
    actorGeometryBody_0070396f:
        FMUL dword ptr [edx + eax + 0x20]
    actorGeometryBody_00703973:
        FADDP st(5), st(0)
    actorGeometryBody_00703975:
        FLD st(2)
    actorGeometryBody_00703977:
        FXCH st(5)
    actorGeometryBody_00703979:
        FSTP dword ptr [esp + 0x10]
    actorGeometryBody_0070397d:
        FXCH st(2)
    actorGeometryBody_0070397f:
        FMUL st(0), st(6)
    actorGeometryBody_00703981:
        FXCH st(4)
    actorGeometryBody_00703983:
        FMUL dword ptr [edx + eax + 0x24]
    actorGeometryBody_00703987:
        FLD dword ptr [edx + eax + 0x28]
    actorGeometryBody_0070398b:
        FMUL st(2), st(0)
    actorGeometryBody_0070398d:
        FXCH st(2)
    actorGeometryBody_0070398f:
        FADDP st(1), st(0)
    actorGeometryBody_00703991:
        FLD st(2)
    actorGeometryBody_00703993:
        FMUL st(0), st(6)
    actorGeometryBody_00703995:
        FADDP st(1), st(0)
    actorGeometryBody_00703997:
        FSTP dword ptr [esp + 0x1c]
    actorGeometryBody_0070399b:
        FXCH st(3)
    actorGeometryBody_0070399d:
        FADD dword ptr [esi + 0x64]
    actorGeometryBody_007039a0:
        FXCH st(2)
    actorGeometryBody_007039a2:
        FMUL dword ptr [edx + eax + 0x34]
    actorGeometryBody_007039a6:
        FADDP st(2), st(0)
    actorGeometryBody_007039a8:
        FMUL dword ptr [edx + eax + 0x38]
    actorGeometryBody_007039ac:
        FADDP st(1), st(0)
    actorGeometryBody_007039ae:
        FSTP dword ptr [esp + 0x28]
    actorGeometryBody_007039b2:
        FLD dword ptr [esi + 0x44]
    actorGeometryBody_007039b5:
        FLD dword ptr [esi + 0x50]
    actorGeometryBody_007039b8:
        FMUL st(2), st(0)
    actorGeometryBody_007039ba:
        FLD dword ptr [edx + eax + 0xc]
    actorGeometryBody_007039be:
        FMUL st(0), st(2)
    actorGeometryBody_007039c0:
        FLD dword ptr [edx + eax + 0x10]
    actorGeometryBody_007039c4:
        FMUL st(0), st(2)
    actorGeometryBody_007039c6:
        FADDP st(1), st(0)
    actorGeometryBody_007039c8:
        FLD dword ptr [esi + 0x5c]
    actorGeometryBody_007039cb:
        FMUL st(5), st(0)
    actorGeometryBody_007039cd:
        FLD dword ptr [edx + eax + 0x14]
    actorGeometryBody_007039d1:
        FMUL st(0), st(1)
    actorGeometryBody_007039d3:
        FADDP st(2), st(0)
    actorGeometryBody_007039d5:
        FXCH st(1)
    actorGeometryBody_007039d7:
        FSTP dword ptr [esp + 8]
    actorGeometryBody_007039db:
        FLD dword ptr [edx + eax + 0x18]
    actorGeometryBody_007039df:
        FMUL st(0), st(3)
    actorGeometryBody_007039e1:
        FLD dword ptr [edx + eax + 0x1c]
    actorGeometryBody_007039e5:
        FMUL st(0), st(3)
    actorGeometryBody_007039e7:
        FADDP st(1), st(0)
    actorGeometryBody_007039e9:
        FLD dword ptr [edx + eax + 0x20]
    actorGeometryBody_007039ed:
        FMUL st(0), st(2)
    actorGeometryBody_007039ef:
        FADDP st(1), st(0)
    actorGeometryBody_007039f1:
        FSTP dword ptr [esp + 0x14]
    actorGeometryBody_007039f5:
        FLD dword ptr [edx + eax + 0x24]
    actorGeometryBody_007039f9:
        FMUL st(0), st(3)
    actorGeometryBody_007039fb:
        FADDP st(4), st(0)
    actorGeometryBody_007039fd:
        FXCH st(4)
    actorGeometryBody_007039ff:
        FADDP st(3), st(0)
    actorGeometryBody_00703a01:
        FXCH st(2)
    actorGeometryBody_00703a03:
        FSTP dword ptr [esp + 0x20]
    actorGeometryBody_00703a07:
        FMULP st(3), st(0)
    actorGeometryBody_00703a09:
        FXCH st(2)
    actorGeometryBody_00703a0b:
        FADD dword ptr [esi + 0x68]
    actorGeometryBody_00703a0e:
        MOV esi, dword ptr [esp]
    actorGeometryBody_00703a11:
        FXCH st(2)
    actorGeometryBody_00703a13:
        FMUL dword ptr [edx + eax + 0x34]
    actorGeometryBody_00703a17:
        FADDP st(2), st(0)
    actorGeometryBody_00703a19:
        FMUL dword ptr [edx + eax + 0x38]
    actorGeometryBody_00703a1d:
        FADDP st(1), st(0)
    actorGeometryBody_00703a1f:
        FSTP dword ptr [esp + 0x2c]
    actorGeometryBody_00703a23:
        MOV dword ptr [edx + eax + 0x3c], esi
    actorGeometryBody_00703a27:
        MOV esi, dword ptr [esp + 4]
    actorGeometryBody_00703a2b:
        MOV dword ptr [edx + eax + 0x40], esi
    actorGeometryBody_00703a2f:
        MOV esi, dword ptr [esp + 8]
    actorGeometryBody_00703a33:
        MOV dword ptr [edx + eax + 0x44], esi
    actorGeometryBody_00703a37:
        MOV esi, dword ptr [esp + 0xc]
    actorGeometryBody_00703a3b:
        MOV dword ptr [edx + eax + 0x48], esi
    actorGeometryBody_00703a3f:
        MOV esi, dword ptr [esp + 0x10]
    actorGeometryBody_00703a43:
        MOV dword ptr [edx + eax + 0x4c], esi
    actorGeometryBody_00703a47:
        MOV esi, dword ptr [esp + 0x14]
    actorGeometryBody_00703a4b:
        MOV dword ptr [edx + eax + 0x50], esi
    actorGeometryBody_00703a4f:
        MOV esi, dword ptr [esp + 0x18]
    actorGeometryBody_00703a53:
        MOV dword ptr [edx + eax + 0x54], esi
    actorGeometryBody_00703a57:
        MOV esi, dword ptr [esp + 0x1c]
    actorGeometryBody_00703a5b:
        MOV dword ptr [edx + eax + 0x58], esi
    actorGeometryBody_00703a5f:
        MOV esi, dword ptr [esp + 0x20]
    actorGeometryBody_00703a63:
        MOV dword ptr [edx + eax + 0x5c], esi
    actorGeometryBody_00703a67:
        MOV esi, dword ptr [esp + 0x24]
    actorGeometryBody_00703a6b:
        MOV dword ptr [edx + eax + 0x60], esi
    actorGeometryBody_00703a6f:
        MOV esi, dword ptr [esp + 0x28]
    actorGeometryBody_00703a73:
        MOV dword ptr [edx + eax + 0x64], esi
    actorGeometryBody_00703a77:
        MOV esi, dword ptr [esp + 0x2c]
    actorGeometryBody_00703a7b:
        MOV dword ptr [edx + eax + 0x68], esi
    actorGeometryBody_00703a7f:
        MOV eax, dword ptr [ecx + 0xc]
    actorGeometryBody_00703a82:
        ADD edx, 0x70
    actorGeometryBody_00703a85:
        CMP ebx, eax
    actorGeometryBody_00703a87:
        JL actorGeometryBody_007038a3
    actorGeometryBody_00703a8d:
        MOV ebx, dword ptr [esp + 0x34]
    actorGeometryBody_00703a91:
        MOV esi, dword ptr [esp + 0x30]
    actorGeometryBody_00703a95:
        MOV dword ptr [ecx + 0x10], eax
    actorGeometryBody_00703a98:
        ADD esp, 0x38
    actorGeometryBody_00703a9b:
        RET
    actorGeometryBody_00703a9c:
        ADD esp, 0x38
    actorGeometryBody_00703a9f:
        RET
    actorGeometryBody_00703aa0:
        MOV eax, dword ptr [ecx + 8]
    actorGeometryBody_00703aa3:
        MOV edx, dword ptr [eax + 0xc]
    actorGeometryBody_00703aa6:
        MOV dword ptr [eax + 0x3c], edx
    actorGeometryBody_00703aa9:
        MOV edx, dword ptr [eax + 0x10]
    actorGeometryBody_00703aac:
        MOV dword ptr [eax + 0x40], edx
    actorGeometryBody_00703aaf:
        MOV edx, dword ptr [eax + 0x14]
    actorGeometryBody_00703ab2:
        MOV dword ptr [eax + 0x44], edx
    actorGeometryBody_00703ab5:
        MOV edx, dword ptr [eax + 0x18]
    actorGeometryBody_00703ab8:
        MOV dword ptr [eax + 0x48], edx
    actorGeometryBody_00703abb:
        MOV edx, dword ptr [eax + 0x1c]
    actorGeometryBody_00703abe:
        MOV dword ptr [eax + 0x4c], edx
    actorGeometryBody_00703ac1:
        MOV edx, dword ptr [eax + 0x20]
    actorGeometryBody_00703ac4:
        MOV dword ptr [eax + 0x50], edx
    actorGeometryBody_00703ac7:
        MOV edx, dword ptr [eax + 0x24]
    actorGeometryBody_00703aca:
        MOV dword ptr [eax + 0x54], edx
    actorGeometryBody_00703acd:
        MOV edx, dword ptr [eax + 0x28]
    actorGeometryBody_00703ad0:
        MOV dword ptr [eax + 0x58], edx
    actorGeometryBody_00703ad3:
        MOV edx, dword ptr [eax + 0x2c]
    actorGeometryBody_00703ad6:
        MOV dword ptr [eax + 0x5c], edx
    actorGeometryBody_00703ad9:
        MOV edx, dword ptr [eax + 0x30]
    actorGeometryBody_00703adc:
        MOV dword ptr [eax + 0x60], edx
    actorGeometryBody_00703adf:
        MOV edx, dword ptr [eax + 0x34]
    actorGeometryBody_00703ae2:
        MOV dword ptr [eax + 0x64], edx
    actorGeometryBody_00703ae5:
        MOV edx, dword ptr [eax + 0x38]
    actorGeometryBody_00703ae8:
        MOV dword ptr [eax + 0x68], edx
    actorGeometryBody_00703aeb:
        XOR edx, edx
    actorGeometryBody_00703aed:
        MOV eax, dword ptr [ecx + 0xc]
    actorGeometryBody_00703af0:
        MOV dword ptr [ecx + 0x10], 0
    actorGeometryBody_00703af7:
        JMP actorGeometryBody_0070387d
    }
}
__declspec(naked) void __fastcall actorGeometryBindBody(NativeActorGeometryController*, void*, NativeActorGeometryTree*) { //00703eec
    __asm {
    actorGeometryBindBody_00703eec:
        PUSH esi
    actorGeometryBindBody_00703eed:
        PUSH ebx
    actorGeometryBindBody_00703eee:
        MOV edx, ecx
    actorGeometryBindBody_00703ef0:
        MOV eax, dword ptr [esp + 0xc]
    actorGeometryBindBody_00703ef4:
        XOR ecx, ecx
    actorGeometryBindBody_00703ef6:
        MOV dword ptr [edx + 8], eax
    actorGeometryBindBody_00703ef9:
        MOV eax, dword ptr [edx + 0x14]
    actorGeometryBindBody_00703efc:
        TEST eax, eax
    actorGeometryBindBody_00703efe:
        JLE actorGeometryBindBody_00703f1a
    actorGeometryBindBody_00703f00:
        MOV esi, edx
    actorGeometryBindBody_00703f02:
        MOV ebx, ecx
    actorGeometryBindBody_00703f04:
        MOV eax, dword ptr [esi + 0x10]
    actorGeometryBindBody_00703f07:
        MOV ecx, dword ptr [eax + ebx*4]
    actorGeometryBindBody_00703f0a:
        MOV eax, dword ptr [ecx]
    actorGeometryBindBody_00703f0c:
        PUSH esi
    actorGeometryBindBody_00703f0d:
        CALL dword ptr [eax + 4]
    actorGeometryBindBody_00703f10:
        INC ebx
    actorGeometryBindBody_00703f11:
        MOV eax, dword ptr [esi + 0x14]
    actorGeometryBindBody_00703f14:
        CMP ebx, eax
    actorGeometryBindBody_00703f16:
        JL actorGeometryBindBody_00703f04
    actorGeometryBindBody_00703f18:
        MOV edx, esi
    actorGeometryBindBody_00703f1a:
        XOR ecx, ecx
    actorGeometryBindBody_00703f1c:
        TEST eax, eax
    actorGeometryBindBody_00703f1e:
        JLE actorGeometryBindBody_00703f38
    actorGeometryBindBody_00703f20:
        MOV esi, edx
    actorGeometryBindBody_00703f22:
        MOV ebx, ecx
    actorGeometryBindBody_00703f24:
        MOV eax, dword ptr [esi + 0x10]
    actorGeometryBindBody_00703f27:
        MOV ecx, dword ptr [eax + ebx*4]
    actorGeometryBindBody_00703f2a:
        MOV eax, dword ptr [ecx]
    actorGeometryBindBody_00703f2c:
        PUSH esi
    actorGeometryBindBody_00703f2d:
        CALL dword ptr [eax + 8]
    actorGeometryBindBody_00703f30:
        INC ebx
    actorGeometryBindBody_00703f31:
        CMP ebx, dword ptr [esi + 0x14]
    actorGeometryBindBody_00703f34:
        JL actorGeometryBindBody_00703f24
    actorGeometryBindBody_00703f36:
        MOV edx, esi
    actorGeometryBindBody_00703f38:
        XOR eax, eax
    actorGeometryBindBody_00703f3a:
        CMP dword ptr [edx + 0x1c], 0
    actorGeometryBindBody_00703f3e:
        JLE actorGeometryBindBody_00703f56
    actorGeometryBindBody_00703f40:
        MOV ebx, eax
    actorGeometryBindBody_00703f42:
        MOV esi, edx
    actorGeometryBindBody_00703f44:
        MOV ecx, dword ptr [esi + 0x18]
    actorGeometryBindBody_00703f47:
        MOV ecx, dword ptr [ecx + ebx*4]
    actorGeometryBindBody_00703f4a:
        MOV eax, dword ptr [ecx]
    actorGeometryBindBody_00703f4c:
        PUSH esi
    actorGeometryBindBody_00703f4d:
        CALL dword ptr [eax + 4]
    actorGeometryBindBody_00703f50:
        INC ebx
    actorGeometryBindBody_00703f51:
        CMP ebx, dword ptr [esi + 0x1c]
    actorGeometryBindBody_00703f54:
        JL actorGeometryBindBody_00703f44
    actorGeometryBindBody_00703f56:
        POP ebx
    actorGeometryBindBody_00703f57:
        POP esi
    actorGeometryBindBody_00703f58:
        RET 4
    }
}
__declspec(naked) void __fastcall actorGeometryUpdateBody(NativeActorGeometryController*, void*, float) { //00703ea8
    __asm {
    actorGeometryUpdateBody_00703ea8:
        SUB esp, 8
    actorGeometryUpdateBody_00703eab:
        MOV edx, ecx
    actorGeometryUpdateBody_00703ead:
        MOV eax, dword ptr [esp + 0xc]
    actorGeometryUpdateBody_00703eb1:
        CMP dword ptr [edx + 0x1c], 0
    actorGeometryUpdateBody_00703eb5:
        MOV dword ptr [edx + 0xc], eax
    actorGeometryUpdateBody_00703eb8:
        MOV eax, 0
    actorGeometryUpdateBody_00703ebd:
        JLE actorGeometryUpdateBody_00703ee3
    actorGeometryUpdateBody_00703ebf:
        MOV dword ptr [esp + 4], ebx
    actorGeometryUpdateBody_00703ec3:
        MOV ebx, eax
    actorGeometryUpdateBody_00703ec5:
        MOV dword ptr [esp], esi
    actorGeometryUpdateBody_00703ec8:
        MOV esi, edx
    actorGeometryUpdateBody_00703eca:
        MOV ecx, dword ptr [esi + 0x18]
    actorGeometryUpdateBody_00703ecd:
        MOV ecx, dword ptr [ecx + ebx*4]
    actorGeometryUpdateBody_00703ed0:
        MOV eax, dword ptr [ecx]
    actorGeometryUpdateBody_00703ed2:
        PUSH esi
    actorGeometryUpdateBody_00703ed3:
        CALL dword ptr [eax + 8]
    actorGeometryUpdateBody_00703ed6:
        INC ebx
    actorGeometryUpdateBody_00703ed7:
        CMP ebx, dword ptr [esi + 0x1c]
    actorGeometryUpdateBody_00703eda:
        JL actorGeometryUpdateBody_00703eca
    actorGeometryUpdateBody_00703edc:
        MOV ebx, dword ptr [esp + 4]
    actorGeometryUpdateBody_00703ee0:
        MOV esi, dword ptr [esp]
    actorGeometryUpdateBody_00703ee3:
        ADD esp, 8
    actorGeometryUpdateBody_00703ee6:
        RET 4
    }
}
__declspec(naked) void __fastcall actorInitializeNodesBody(NativeActorAnimationGraph*, void*, NativeActorAnimationState*) { //005ad60c
    __asm {
    actorInitializeNodesBody_005ad60c:
        SUB esp, 8
    actorInitializeNodesBody_005ad60f:
        MOV edx, ecx
    actorInitializeNodesBody_005ad611:
        XOR eax, eax
    actorInitializeNodesBody_005ad613:
        CMP dword ptr [edx + 0xf4], 0
    actorInitializeNodesBody_005ad61a:
        JLE actorInitializeNodesBody_005ad649
    actorInitializeNodesBody_005ad61c:
        MOV dword ptr [esp + 4], ebx
    actorInitializeNodesBody_005ad620:
        MOV ebx, eax
    actorInitializeNodesBody_005ad622:
        MOV dword ptr [esp], esi
    actorInitializeNodesBody_005ad625:
        MOV esi, edx
    actorInitializeNodesBody_005ad627:
        MOV ecx, dword ptr [esi + 0xf8]
    actorInitializeNodesBody_005ad62d:
        MOV ecx, dword ptr [ecx + ebx*4]
    actorInitializeNodesBody_005ad630:
        MOV eax, dword ptr [ecx]
    actorInitializeNodesBody_005ad632:
        PUSH dword ptr [esp + 0xc]
    actorInitializeNodesBody_005ad636:
        CALL dword ptr [eax + 0x20]
    actorInitializeNodesBody_005ad639:
        INC ebx
    actorInitializeNodesBody_005ad63a:
        CMP ebx, dword ptr [esi + 0xf4]
    actorInitializeNodesBody_005ad640:
        JL actorInitializeNodesBody_005ad627
    actorInitializeNodesBody_005ad642:
        MOV ebx, dword ptr [esp + 4]
    actorInitializeNodesBody_005ad646:
        MOV esi, dword ptr [esp]
    actorInitializeNodesBody_005ad649:
        ADD esp, 8
    actorInitializeNodesBody_005ad64c:
        RET 4
    }
}
__declspec(naked) void __fastcall actorBindPostBlendBody(NativeActorBlendOwner*, void*, NativeActorAnimationState*, NativeActorGeometryTree*) { //005b5bdc
    __asm {
    actorBindPostBlendBody_005b5bdc:
        SUB esp, 8
    actorBindPostBlendBody_005b5bdf:
        XOR edx, edx
    actorBindPostBlendBody_005b5be1:
        MOV eax, dword ptr [ecx + 0x7c]
    actorBindPostBlendBody_005b5be4:
        TEST eax, eax
    actorBindPostBlendBody_005b5be6:
        JLE actorBindPostBlendBody_005b5c1c
    actorBindPostBlendBody_005b5be8:
        MOV dword ptr [esp + 4], ebx
    actorBindPostBlendBody_005b5bec:
        MOV ebx, edx
    actorBindPostBlendBody_005b5bee:
        MOV dword ptr [esp], esi
    actorBindPostBlendBody_005b5bf1:
        MOV esi, ecx
    actorBindPostBlendBody_005b5bf3:
        MOV edx, dword ptr [esi + 0x80]
    actorBindPostBlendBody_005b5bf9:
        MOV ecx, dword ptr [edx + ebx*4]
    actorBindPostBlendBody_005b5bfc:
        TEST ecx, ecx
    actorBindPostBlendBody_005b5bfe:
        JE actorBindPostBlendBody_005b5c10
    actorBindPostBlendBody_005b5c00:
        MOV eax, dword ptr [ecx]
    actorBindPostBlendBody_005b5c02:
        PUSH dword ptr [esp + 0x10]
    actorBindPostBlendBody_005b5c06:
        PUSH dword ptr [esp + 0x10]
    actorBindPostBlendBody_005b5c0a:
        CALL dword ptr [eax + 0x48]
    actorBindPostBlendBody_005b5c0d:
        MOV eax, dword ptr [esi + 0x7c]
    actorBindPostBlendBody_005b5c10:
        INC ebx
    actorBindPostBlendBody_005b5c11:
        CMP ebx, eax
    actorBindPostBlendBody_005b5c13:
        JL actorBindPostBlendBody_005b5bf3
    actorBindPostBlendBody_005b5c15:
        MOV ebx, dword ptr [esp + 4]
    actorBindPostBlendBody_005b5c19:
        MOV esi, dword ptr [esp]
    actorBindPostBlendBody_005b5c1c:
        ADD esp, 8
    actorBindPostBlendBody_005b5c1f:
        RET 8
    }
}
__declspec(naked) NativeScoreVector* __fastcall actorEngineGetPosition(NativeGamePlayerActor*, void*, NativeScoreVector*) { //0059d7d0
    __asm {
    actorEngineGetPosition_0059d7d0:
        PUSH edi
    actorEngineGetPosition_0059d7d1:
        PUSH ebx
    actorEngineGetPosition_0059d7d2:
        MOV edi, ecx
    actorEngineGetPosition_0059d7d4:
        MOV ebx, dword ptr [esp + 0xc]
    actorEngineGetPosition_0059d7d8:
        LEA ecx, [edi + 0x28]
    actorEngineGetPosition_0059d7db:
        CMP dword ptr [edi + 0x34], 0
    actorEngineGetPosition_0059d7df:
        JNE actorEngineGetPosition_0059d7e5
    actorEngineGetPosition_0059d7e1:
        XOR eax, eax
    actorEngineGetPosition_0059d7e3:
        JMP actorEngineGetPosition_0059d7e8
    actorEngineGetPosition_0059d7e5:
        MOV eax, dword ptr [edi + 0x30]
    actorEngineGetPosition_0059d7e8:
        CMP dword ptr [edi + 0x3c], 0
    actorEngineGetPosition_0059d7ec:
        JE actorEngineGetPosition_0059d80e
    actorEngineGetPosition_0059d7ee:
        CALL actorGeometryBody
    actorEngineGetPosition_0059d7f3:
        MOV eax, dword ptr [edi + 0x3c]
    actorEngineGetPosition_0059d7f6:
        MOV edx, dword ptr [eax + 0x60]
    actorEngineGetPosition_0059d7f9:
        MOV dword ptr [ebx], edx
    actorEngineGetPosition_0059d7fb:
        MOV ecx, dword ptr [eax + 0x64]
    actorEngineGetPosition_0059d7fe:
        MOV dword ptr [ebx + 4], ecx
    actorEngineGetPosition_0059d801:
        MOV edi, dword ptr [eax + 0x68]
    actorEngineGetPosition_0059d804:
        MOV eax, ebx
    actorEngineGetPosition_0059d806:
        MOV dword ptr [ebx + 8], edi
    actorEngineGetPosition_0059d809:
        POP ebx
    actorEngineGetPosition_0059d80a:
        POP edi
    actorEngineGetPosition_0059d80b:
        RET 4
    actorEngineGetPosition_0059d80e:
        MOV edx, dword ptr [eax + 0x30]
    actorEngineGetPosition_0059d811:
        MOV dword ptr [ebx], edx
    actorEngineGetPosition_0059d813:
        MOV ecx, dword ptr [eax + 0x34]
    actorEngineGetPosition_0059d816:
        MOV dword ptr [ebx + 4], ecx
    actorEngineGetPosition_0059d819:
        MOV edi, dword ptr [eax + 0x38]
    actorEngineGetPosition_0059d81c:
        MOV eax, ebx
    actorEngineGetPosition_0059d81e:
        MOV dword ptr [ebx + 8], edi
    actorEngineGetPosition_0059d821:
        POP ebx
    actorEngineGetPosition_0059d822:
        POP edi
    actorEngineGetPosition_0059d823:
        RET 4
    }
}
__declspec(naked) void __fastcall actorEngineGetTransform(NativeGamePlayerActor*, void*, NativeScoreTransform*) { //0059d4d8
    __asm {
    actorEngineGetTransform_0059d4d8:
        MOV edx, dword ptr [esp + 4]
    actorEngineGetTransform_0059d4dc:
        CMP dword ptr [ecx + 0x34], 0
    actorEngineGetTransform_0059d4e0:
        JNE actorEngineGetTransform_0059d4e6
    actorEngineGetTransform_0059d4e2:
        XOR eax, eax
    actorEngineGetTransform_0059d4e4:
        JMP actorEngineGetTransform_0059d4e9
    actorEngineGetTransform_0059d4e6:
        MOV eax, dword ptr [ecx + 0x30]
    actorEngineGetTransform_0059d4e9:
        MOV ecx, dword ptr [eax + 0xc]
    actorEngineGetTransform_0059d4ec:
        MOV dword ptr [edx], ecx
    actorEngineGetTransform_0059d4ee:
        MOV ecx, dword ptr [eax + 0x10]
    actorEngineGetTransform_0059d4f1:
        MOV dword ptr [edx + 4], ecx
    actorEngineGetTransform_0059d4f4:
        MOV ecx, dword ptr [eax + 0x14]
    actorEngineGetTransform_0059d4f7:
        MOV dword ptr [edx + 8], ecx
    actorEngineGetTransform_0059d4fa:
        MOV ecx, dword ptr [eax + 0x18]
    actorEngineGetTransform_0059d4fd:
        MOV dword ptr [edx + 0xc], ecx
    actorEngineGetTransform_0059d500:
        MOV ecx, dword ptr [eax + 0x1c]
    actorEngineGetTransform_0059d503:
        MOV dword ptr [edx + 0x10], ecx
    actorEngineGetTransform_0059d506:
        MOV ecx, dword ptr [eax + 0x20]
    actorEngineGetTransform_0059d509:
        MOV dword ptr [edx + 0x14], ecx
    actorEngineGetTransform_0059d50c:
        MOV ecx, dword ptr [eax + 0x24]
    actorEngineGetTransform_0059d50f:
        MOV dword ptr [edx + 0x18], ecx
    actorEngineGetTransform_0059d512:
        MOV ecx, dword ptr [eax + 0x28]
    actorEngineGetTransform_0059d515:
        MOV dword ptr [edx + 0x1c], ecx
    actorEngineGetTransform_0059d518:
        MOV ecx, dword ptr [eax + 0x2c]
    actorEngineGetTransform_0059d51b:
        MOV dword ptr [edx + 0x20], ecx
    actorEngineGetTransform_0059d51e:
        MOV ecx, dword ptr [eax + 0x30]
    actorEngineGetTransform_0059d521:
        MOV dword ptr [edx + 0x24], ecx
    actorEngineGetTransform_0059d524:
        MOV ecx, dword ptr [eax + 0x34]
    actorEngineGetTransform_0059d527:
        MOV dword ptr [edx + 0x28], ecx
    actorEngineGetTransform_0059d52a:
        MOV eax, dword ptr [eax + 0x38]
    actorEngineGetTransform_0059d52d:
        MOV dword ptr [edx + 0x2c], eax
    actorEngineGetTransform_0059d530:
        RET 4
    }
}
__declspec(naked) NativeActorBoundsResult* __fastcall actorEngineGetBounds(NativeGamePlayerActor*, void*, NativeActorBoundsResult*) { //0059d828
    __asm {
    actorEngineGetBounds_0059d828:
        PUSH ebp
    actorEngineGetBounds_0059d829:
        PUSH ebx
    actorEngineGetBounds_0059d82a:
        MOV ebx, ecx
    actorEngineGetBounds_0059d82c:
        LEA ecx, [ebx + 0x28]
    actorEngineGetBounds_0059d82f:
        CMP dword ptr [ebx + 0x34], 0
    actorEngineGetBounds_0059d833:
        JNE actorEngineGetBounds_0059d839
    actorEngineGetBounds_0059d835:
        XOR ebp, ebp
    actorEngineGetBounds_0059d837:
        JMP actorEngineGetBounds_0059d83c
    actorEngineGetBounds_0059d839:
        MOV ebp, dword ptr [ebx + 0x30]
    actorEngineGetBounds_0059d83c:
        CMP dword ptr [ebx + 0x3c], 0
    actorEngineGetBounds_0059d840:
        JE actorEngineGetBounds_0059d893
    actorEngineGetBounds_0059d842:
        CALL actorGeometryBody
    actorEngineGetBounds_0059d847:
        MOV edx, dword ptr [ebx + 0x3c]
    actorEngineGetBounds_0059d84a:
        MOV ecx, dword ptr [edx + 0x60]
    actorEngineGetBounds_0059d84d:
        MOV eax, dword ptr [edx + 0x64]
    actorEngineGetBounds_0059d850:
        FLD dword ptr [edx + 0x64]
    actorEngineGetBounds_0059d853:
        MOV edx, dword ptr [edx + 0x68]
    actorEngineGetBounds_0059d856:
        FLD dword ptr [ebp + 0x18]
    actorEngineGetBounds_0059d859:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d85b:
        FLD dword ptr [ebp + 0x1c]
    actorEngineGetBounds_0059d85e:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d860:
        FADDP st(1), st(0)
    actorEngineGetBounds_0059d862:
        FLD dword ptr [ebp + 0x20]
    actorEngineGetBounds_0059d865:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d867:
        FADDP st(1), st(0)
    actorEngineGetBounds_0059d869:
        FSQRT
    actorEngineGetBounds_0059d86b:
        FMUL dword ptr [ebx + 0xf4]
    actorEngineGetBounds_0059d871:
        FXCH st(1)
    actorEngineGetBounds_0059d873:
        FSUB dword ptr [ebp + 0x34]
    actorEngineGetBounds_0059d876:
        FSUBP st(1), st(0)
    actorEngineGetBounds_0059d878:
        MOV ebx, dword ptr [esp + 0xc]
    actorEngineGetBounds_0059d87c:
        MOV dword ptr [ebx], ecx
    actorEngineGetBounds_0059d87e:
        MOV dword ptr [ebx + 4], eax
    actorEngineGetBounds_0059d881:
        MOV dword ptr [ebx + 8], edx
    actorEngineGetBounds_0059d884:
        MOV eax, ebx
    actorEngineGetBounds_0059d886:
        FST dword ptr [ebx + 0xc]
    actorEngineGetBounds_0059d889:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d88b:
        FSTP dword ptr [ebx + 0x10]
    actorEngineGetBounds_0059d88e:
        POP ebx
    actorEngineGetBounds_0059d88f:
        POP ebp
    actorEngineGetBounds_0059d890:
        RET 4
    actorEngineGetBounds_0059d893:
        MOV edx, dword ptr [ebp + 0x30]
    actorEngineGetBounds_0059d896:
        MOV ecx, dword ptr [ebp + 0x34]
    actorEngineGetBounds_0059d899:
        MOV eax, dword ptr [ebp + 0x38]
    actorEngineGetBounds_0059d89c:
        FLD dword ptr [ebp + 0x18]
    actorEngineGetBounds_0059d89f:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d8a1:
        FLD dword ptr [ebp + 0x1c]
    actorEngineGetBounds_0059d8a4:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d8a6:
        FADDP st(1), st(0)
    actorEngineGetBounds_0059d8a8:
        FLD dword ptr [ebp + 0x20]
    actorEngineGetBounds_0059d8ab:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d8ad:
        FADDP st(1), st(0)
    actorEngineGetBounds_0059d8af:
        FSQRT
    actorEngineGetBounds_0059d8b1:
        FMUL dword ptr [ebx + 0xf4]
    actorEngineGetBounds_0059d8b7:
        MOV ebx, dword ptr [esp + 0xc]
    actorEngineGetBounds_0059d8bb:
        MOV dword ptr [ebx], edx
    actorEngineGetBounds_0059d8bd:
        MOV dword ptr [ebx + 4], ecx
    actorEngineGetBounds_0059d8c0:
        MOV dword ptr [ebx + 8], eax
    actorEngineGetBounds_0059d8c3:
        FST dword ptr [ebx + 0xc]
    actorEngineGetBounds_0059d8c6:
        FMUL st(0), st(0)
    actorEngineGetBounds_0059d8c8:
        MOV eax, ebx
    actorEngineGetBounds_0059d8ca:
        FSTP dword ptr [ebx + 0x10]
    actorEngineGetBounds_0059d8cd:
        POP ebx
    actorEngineGetBounds_0059d8ce:
        POP ebp
    actorEngineGetBounds_0059d8cf:
        RET 4
    }
}
__declspec(naked) void __fastcall actorEngineSetBasis(NativeGamePlayerActor*, void*, const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*) { //0059ca08
    __asm {
    actorEngineSetBasis_0059ca08:
        PUSH edi
    actorEngineSetBasis_0059ca09:
        PUSH esi
    actorEngineSetBasis_0059ca0a:
        PUSH ebp
    actorEngineSetBasis_0059ca0b:
        PUSH ebx
    actorEngineSetBasis_0059ca0c:
        SUB esp, 0x64
    actorEngineSetBasis_0059ca0f:
        MOV edx, dword ptr [esp + 0x7c]
    actorEngineSetBasis_0059ca13:
        MOV esi, dword ptr [esp + 0x80]
    actorEngineSetBasis_0059ca1a:
        LEA eax, [ecx + 0x28]
    actorEngineSetBasis_0059ca1d:
        MOV dword ptr [esp], eax
    actorEngineSetBasis_0059ca20:
        CMP dword ptr [ecx + 0x34], 0
    actorEngineSetBasis_0059ca24:
        JNE actorEngineSetBasis_0059ca2a
    actorEngineSetBasis_0059ca26:
        XOR ecx, ecx
    actorEngineSetBasis_0059ca28:
        JMP actorEngineSetBasis_0059ca2d
    actorEngineSetBasis_0059ca2a:
        MOV ecx, dword ptr [ecx + 0x30]
    actorEngineSetBasis_0059ca2d:
        TEST ecx, ecx
    actorEngineSetBasis_0059ca2f:
        JE actorEngineSetBasis_0059cba4
    actorEngineSetBasis_0059ca35:
        FLD dword ptr [esi + 4]
    actorEngineSetBasis_0059ca38:
        FLD st(0)
    actorEngineSetBasis_0059ca3a:
        FLD dword ptr [edx + 8]
    actorEngineSetBasis_0059ca3d:
        FMUL st(1), st(0)
    actorEngineSetBasis_0059ca3f:
        FLD dword ptr [esi + 8]
    actorEngineSetBasis_0059ca42:
        FLD st(0)
    actorEngineSetBasis_0059ca44:
        FLD st(1)
    actorEngineSetBasis_0059ca46:
        FLD dword ptr [edx + 4]
    actorEngineSetBasis_0059ca49:
        FMUL st(2), st(0)
    actorEngineSetBasis_0059ca4b:
        FXCH st(2)
    actorEngineSetBasis_0059ca4d:
        FSUBP st(5), st(0)
    actorEngineSetBasis_0059ca4f:
        FLD dword ptr [edx]
    actorEngineSetBasis_0059ca51:
        FMUL st(1), st(0)
    actorEngineSetBasis_0059ca53:
        FMUL st(0), st(6)
    actorEngineSetBasis_0059ca55:
        FLD dword ptr [esi]
    actorEngineSetBasis_0059ca57:
        FMUL st(5), st(0)
    actorEngineSetBasis_0059ca59:
        FXCH st(5)
    actorEngineSetBasis_0059ca5b:
        FSUBP st(2), st(0)
    actorEngineSetBasis_0059ca5d:
        FXCH st(2)
    actorEngineSetBasis_0059ca5f:
        FMUL st(0), st(4)
    actorEngineSetBasis_0059ca61:
        FSUBRP st(2), st(0)
    actorEngineSetBasis_0059ca63:
        FLD st(4)
    actorEngineSetBasis_0059ca65:
        FMUL st(0), st(0)
    actorEngineSetBasis_0059ca67:
        FLD st(1)
    actorEngineSetBasis_0059ca69:
        FMUL st(0), st(0)
    actorEngineSetBasis_0059ca6b:
        FADDP st(1), st(0)
    actorEngineSetBasis_0059ca6d:
        FLD st(2)
    actorEngineSetBasis_0059ca6f:
        FMUL st(0), st(0)
    actorEngineSetBasis_0059ca71:
        FADDP st(1), st(0)
    actorEngineSetBasis_0059ca73:
        FSQRT
    actorEngineSetBasis_0059ca75:
        FLD dword ptr [actorCharacterLiteral_00901524]
    actorEngineSetBasis_0059ca7b:
        FCOM st(1)
    actorEngineSetBasis_0059ca7d:
        FNSTSW ax
    actorEngineSetBasis_0059ca7f:
        SAHF
    actorEngineSetBasis_0059ca80:
        JE actorEngineSetBasis_0059cbae
    actorEngineSetBasis_0059ca86:
        FSTP st(0)
    actorEngineSetBasis_0059ca88:
        FDIV st(5), st(0)
    actorEngineSetBasis_0059ca8a:
        FDIV st(1), st(0)
    actorEngineSetBasis_0059ca8c:
        FDIVP st(2), st(0)
    actorEngineSetBasis_0059ca8e:
        FLD st(0)
    actorEngineSetBasis_0059ca90:
        FMUL st(0), st(3)
    actorEngineSetBasis_0059ca92:
        FLD st(6)
    actorEngineSetBasis_0059ca94:
        FCHS
    actorEngineSetBasis_0059ca96:
        FMUL st(0), st(3)
    actorEngineSetBasis_0059ca98:
        FADDP st(1), st(0)
    actorEngineSetBasis_0059ca9a:
        FXCH st(3)
    actorEngineSetBasis_0059ca9c:
        FCHS
    actorEngineSetBasis_0059ca9e:
        FMUL st(0), st(5)
    actorEngineSetBasis_0059caa0:
        FLD st(2)
    actorEngineSetBasis_0059caa2:
        FMUL st(0), st(5)
    actorEngineSetBasis_0059caa4:
        FADDP st(1), st(0)
    actorEngineSetBasis_0059caa6:
        FXCH st(5)
    actorEngineSetBasis_0059caa8:
        FMUL st(6), st(0)
    actorEngineSetBasis_0059caaa:
        FXCH st(4)
    actorEngineSetBasis_0059caac:
        FCHS
    actorEngineSetBasis_0059caae:
        FMUL st(0), st(1)
    actorEngineSetBasis_0059cab0:
        FADDP st(6), st(0)
    actorEngineSetBasis_0059cab2:
        FXCH st(3)
    actorEngineSetBasis_0059cab4:
        FCHS
    actorEngineSetBasis_0059cab6:
        FXCH st(3)
    actorEngineSetBasis_0059cab8:
        FCHS
    actorEngineSetBasis_0059caba:
        FXCH st(1)
    actorEngineSetBasis_0059cabc:
        FCHS
    actorEngineSetBasis_0059cabe:
        FXCH st(3)
    actorEngineSetBasis_0059cac0:
        FSTP dword ptr [esp + 0x58]
    actorEngineSetBasis_0059cac4:
        FXCH st(1)
    actorEngineSetBasis_0059cac6:
        FCHS
    actorEngineSetBasis_0059cac8:
        FXCH st(3)
    actorEngineSetBasis_0059caca:
        FCHS
    actorEngineSetBasis_0059cacc:
        FXCH st(1)
    actorEngineSetBasis_0059cace:
        FSTP dword ptr [esp + 0x5c]
    actorEngineSetBasis_0059cad2:
        FXCH st(3)
    actorEngineSetBasis_0059cad4:
        FCHS
    actorEngineSetBasis_0059cad6:
        FXCH st(1)
    actorEngineSetBasis_0059cad8:
        FSTP dword ptr [esp + 0x60]
    actorEngineSetBasis_0059cadc:
        MOV ebp, dword ptr [esp + 0x58]
    actorEngineSetBasis_0059cae0:
        MOV eax, dword ptr [esp + 0x5c]
    actorEngineSetBasis_0059cae4:
        MOV dword ptr [esp + 0x1c], ebp
    actorEngineSetBasis_0059cae8:
        MOV edx, dword ptr [esp + 0x60]
    actorEngineSetBasis_0059caec:
        MOV ebx, dword ptr [esi]
    actorEngineSetBasis_0059caee:
        MOV dword ptr [esp + 0x20], eax
    actorEngineSetBasis_0059caf2:
        MOV edi, dword ptr [esi + 4]
    actorEngineSetBasis_0059caf5:
        MOV esi, dword ptr [esi + 8]
    actorEngineSetBasis_0059caf8:
        MOV dword ptr [esp + 0x24], edx
    actorEngineSetBasis_0059cafc:
        MOV dword ptr [esp + 0x28], ebx
    actorEngineSetBasis_0059cb00:
        MOV dword ptr [esp + 4], edi
    actorEngineSetBasis_0059cb04:
        MOV dword ptr [esp + 0x2c], edi
    actorEngineSetBasis_0059cb08:
        MOV dword ptr [esp + 8], esi
    actorEngineSetBasis_0059cb0c:
        MOV edi, dword ptr [esp + 0x78]
    actorEngineSetBasis_0059cb10:
        MOV dword ptr [esp + 0x30], esi
    actorEngineSetBasis_0059cb14:
        FXCH st(1)
    actorEngineSetBasis_0059cb16:
        FSTP dword ptr [esp + 0x4c]
    actorEngineSetBasis_0059cb1a:
        FXCH st(1)
    actorEngineSetBasis_0059cb1c:
        FSTP dword ptr [esp + 0x50]
    actorEngineSetBasis_0059cb20:
        FSTP dword ptr [esp + 0x54]
    actorEngineSetBasis_0059cb24:
        MOV esi, dword ptr [esp + 0x4c]
    actorEngineSetBasis_0059cb28:
        MOV dword ptr [esp + 0xc], esi
    actorEngineSetBasis_0059cb2c:
        MOV dword ptr [esp + 0x34], esi
    actorEngineSetBasis_0059cb30:
        MOV esi, dword ptr [esp + 0x50]
    actorEngineSetBasis_0059cb34:
        MOV dword ptr [esp + 0x10], esi
    actorEngineSetBasis_0059cb38:
        MOV dword ptr [esp + 0x38], esi
    actorEngineSetBasis_0059cb3c:
        MOV esi, dword ptr [esp + 0x54]
    actorEngineSetBasis_0059cb40:
        MOV dword ptr [esp + 0x14], esi
    actorEngineSetBasis_0059cb44:
        MOV dword ptr [esp + 0x3c], esi
    actorEngineSetBasis_0059cb48:
        MOV esi, dword ptr [edi]
    actorEngineSetBasis_0059cb4a:
        MOV dword ptr [esp + 0x18], esi
    actorEngineSetBasis_0059cb4e:
        MOV dword ptr [esp + 0x40], esi
    actorEngineSetBasis_0059cb52:
        MOV esi, dword ptr [edi + 4]
    actorEngineSetBasis_0059cb55:
        MOV edi, dword ptr [edi + 8]
    actorEngineSetBasis_0059cb58:
        MOV dword ptr [esp + 0x44], esi
    actorEngineSetBasis_0059cb5c:
        MOV dword ptr [esp + 0x48], edi
    actorEngineSetBasis_0059cb60:
        MOV dword ptr [ecx + 0xc], ebp
    actorEngineSetBasis_0059cb63:
        MOV dword ptr [ecx + 0x10], eax
    actorEngineSetBasis_0059cb66:
        MOV dword ptr [ecx + 0x14], edx
    actorEngineSetBasis_0059cb69:
        MOV eax, dword ptr [esp + 4]
    actorEngineSetBasis_0059cb6d:
        MOV dword ptr [ecx + 0x18], ebx
    actorEngineSetBasis_0059cb70:
        MOV dword ptr [ecx + 0x1c], eax
    actorEngineSetBasis_0059cb73:
        MOV eax, dword ptr [esp + 8]
    actorEngineSetBasis_0059cb77:
        MOV dword ptr [ecx + 0x20], eax
    actorEngineSetBasis_0059cb7a:
        MOV eax, dword ptr [esp + 0xc]
    actorEngineSetBasis_0059cb7e:
        MOV dword ptr [ecx + 0x24], eax
    actorEngineSetBasis_0059cb81:
        MOV eax, dword ptr [esp + 0x10]
    actorEngineSetBasis_0059cb85:
        MOV dword ptr [ecx + 0x28], eax
    actorEngineSetBasis_0059cb88:
        MOV eax, dword ptr [esp + 0x14]
    actorEngineSetBasis_0059cb8c:
        MOV dword ptr [ecx + 0x2c], eax
    actorEngineSetBasis_0059cb8f:
        MOV eax, dword ptr [esp + 0x18]
    actorEngineSetBasis_0059cb93:
        MOV dword ptr [ecx + 0x30], eax
    actorEngineSetBasis_0059cb96:
        MOV dword ptr [ecx + 0x34], esi
    actorEngineSetBasis_0059cb99:
        MOV dword ptr [ecx + 0x38], edi
    actorEngineSetBasis_0059cb9c:
        MOV ecx, dword ptr [esp]
    actorEngineSetBasis_0059cb9f:
        CALL actorGeometryInvalidateBody
    actorEngineSetBasis_0059cba4:
        ADD esp, 0x64
    actorEngineSetBasis_0059cba7:
        POP ebx
    actorEngineSetBasis_0059cba8:
        POP ebp
    actorEngineSetBasis_0059cba9:
        POP esi
    actorEngineSetBasis_0059cbaa:
        POP edi
    actorEngineSetBasis_0059cbab:
        RET 0xc
    actorEngineSetBasis_0059cbae:
        FSTP st(6)
    actorEngineSetBasis_0059cbb0:
        FSTP st(2)
    actorEngineSetBasis_0059cbb2:
        FSTP st(0)
    actorEngineSetBasis_0059cbb4:
        FSTP st(0)
    actorEngineSetBasis_0059cbb6:
        FLD dword ptr [actorCharacterLiteral_00901524]
    actorEngineSetBasis_0059cbbc:
        FLD dword ptr [actorCharacterLiteral_00901524]
    actorEngineSetBasis_0059cbc2:
        FXCH st(1)
    actorEngineSetBasis_0059cbc4:
        JMP actorEngineSetBasis_0059ca8e
    }
}
__declspec(naked) NativeScoreVector* __fastcall actorEngineEvaluatePosition(NativeGamePlayerActor*, void*, NativeScoreVector*, std::uint8_t) { //0059d534
    __asm {
    actorEngineEvaluatePosition_0059d534:
        PUSH edi
    actorEngineEvaluatePosition_0059d535:
        PUSH esi
    actorEngineEvaluatePosition_0059d536:
        PUSH ebp
    actorEngineEvaluatePosition_0059d537:
        SUB esp, 0x10
    actorEngineEvaluatePosition_0059d53a:
        MOV edi, ecx
    actorEngineEvaluatePosition_0059d53c:
        MOV esi, dword ptr [esp + 0x20]
    actorEngineEvaluatePosition_0059d540:
        MOVZX eax, byte ptr [esp + 0x24]
    actorEngineEvaluatePosition_0059d545:
        TEST eax, eax
    actorEngineEvaluatePosition_0059d547:
        JNE actorEngineEvaluatePosition_0059d551
    actorEngineEvaluatePosition_0059d549:
        LEA ebp, [edi + 0x28]
    actorEngineEvaluatePosition_0059d54c:
        JMP actorEngineEvaluatePosition_0059d79f
    actorEngineEvaluatePosition_0059d551:
        CMP dword ptr [edi + 0x50], 0
    actorEngineEvaluatePosition_0059d555:
        JE actorEngineEvaluatePosition_0059d6c9
    actorEngineEvaluatePosition_0059d55b:
        MOVZX eax, byte ptr [edi + 0xf8]
    actorEngineEvaluatePosition_0059d562:
        TEST eax, eax
    actorEngineEvaluatePosition_0059d564:
        JNE actorEngineEvaluatePosition_0059d6c9
    actorEngineEvaluatePosition_0059d56a:
        LEA ebp, [edi + 0x28]
    actorEngineEvaluatePosition_0059d56d:
        MOV ecx, ebp
    actorEngineEvaluatePosition_0059d56f:
        CALL actorGeometryInvalidateBody
    actorEngineEvaluatePosition_0059d574:
        MOV ecx, dword ptr [edi + 0x50]
    actorEngineEvaluatePosition_0059d577:
        MOV edx, dword ptr [edi + 0x54]
    actorEngineEvaluatePosition_0059d57a:
        MOV eax, dword ptr [ecx + 0xa0]
    actorEngineEvaluatePosition_0059d580:
        TEST eax, eax
    actorEngineEvaluatePosition_0059d582:
        JE actorEngineEvaluatePosition_0059d58e
    actorEngineEvaluatePosition_0059d584:
        ADD ecx, 0xc
    actorEngineEvaluatePosition_0059d587:
        PUSH eax
    actorEngineEvaluatePosition_0059d588:
        PUSH edx
    actorEngineEvaluatePosition_0059d589:
        CALL EvaluateNativeActorBlend
    actorEngineEvaluatePosition_0059d58e:
        MOV ecx, dword ptr [edi + 0x60]
    actorEngineEvaluatePosition_0059d591:
        TEST ecx, ecx
    actorEngineEvaluatePosition_0059d593:
        JE actorEngineEvaluatePosition_0059d59d
    actorEngineEvaluatePosition_0059d595:
        MOV eax, dword ptr [ecx]
    actorEngineEvaluatePosition_0059d597:
        PUSH dword ptr [edi + 0x64]
    actorEngineEvaluatePosition_0059d59a:
        CALL dword ptr [eax + 8]
    actorEngineEvaluatePosition_0059d59d:
        XOR eax, eax
    actorEngineEvaluatePosition_0059d59f:
        CMP dword ptr [edi + 0x6c], 0
    actorEngineEvaluatePosition_0059d5a3:
        JLE actorEngineEvaluatePosition_0059d5ce
    actorEngineEvaluatePosition_0059d5a5:
        MOV dword ptr [esp + 4], ebx
    actorEngineEvaluatePosition_0059d5a9:
        MOV ebx, eax
    actorEngineEvaluatePosition_0059d5ab:
        MOV ecx, dword ptr [edi + 0x50]
    actorEngineEvaluatePosition_0059d5ae:
        MOV eax, dword ptr [edi + 0x70]
    actorEngineEvaluatePosition_0059d5b1:
        ADD ecx, 0xc
    actorEngineEvaluatePosition_0059d5b4:
        MOV edx, dword ptr [eax + ebx*8]
    actorEngineEvaluatePosition_0059d5b7:
        ADD edx, 0xc
    actorEngineEvaluatePosition_0059d5ba:
        PUSH edx
    actorEngineEvaluatePosition_0059d5bb:
        PUSH dword ptr [eax + ebx*8 + 4]
    actorEngineEvaluatePosition_0059d5bf:
        CALL WriteNativeActorBlendMatrix
    actorEngineEvaluatePosition_0059d5c4:
        INC ebx
    actorEngineEvaluatePosition_0059d5c5:
        CMP ebx, dword ptr [edi + 0x6c]
    actorEngineEvaluatePosition_0059d5c8:
        JL actorEngineEvaluatePosition_0059d5ab
    actorEngineEvaluatePosition_0059d5ca:
        MOV ebx, dword ptr [esp + 4]
    actorEngineEvaluatePosition_0059d5ce:
        MOV ecx, ebp
    actorEngineEvaluatePosition_0059d5d0:
        CALL actorGeometryBody
    actorEngineEvaluatePosition_0059d5d5:
        MOV ecx, dword ptr [edi + 0x50]
    actorEngineEvaluatePosition_0059d5d8:
        ADD ecx, 0xc
    actorEngineEvaluatePosition_0059d5db:
        PUSH ebp
    actorEngineEvaluatePosition_0059d5dc:
        PUSH dword ptr [edi + 0x54]
    actorEngineEvaluatePosition_0059d5df:
        CALL ApplyNativeActorPostBlends
    actorEngineEvaluatePosition_0059d5e4:
        MOV eax, dword ptr [edi]
    actorEngineEvaluatePosition_0059d5e6:
        MOV ecx, edi
    actorEngineEvaluatePosition_0059d5e8:
        CALL dword ptr [eax + 0x60]
    actorEngineEvaluatePosition_0059d5eb:
        MOV byte ptr [edi + 0xf8], 1
    actorEngineEvaluatePosition_0059d5f2:
        XOR edx, edx
    actorEngineEvaluatePosition_0059d5f4:
        MOV ecx, dword ptr [edi + 0x44]
    actorEngineEvaluatePosition_0059d5f7:
        TEST ecx, ecx
    actorEngineEvaluatePosition_0059d5f9:
        JLE actorEngineEvaluatePosition_0059d79f
    actorEngineEvaluatePosition_0059d5ff:
        LEA eax, [edx + edx*8]
    actorEngineEvaluatePosition_0059d602:
        ADD eax, eax
    actorEngineEvaluatePosition_0059d604:
        ADD eax, eax
    actorEngineEvaluatePosition_0059d606:
        ADD eax, eax
    actorEngineEvaluatePosition_0059d608:
        MOV dword ptr [esp], ebp
    actorEngineEvaluatePosition_0059d60b:
        MOV dword ptr [esp + 8], edi
    actorEngineEvaluatePosition_0059d60f:
        MOV ebp, eax
    actorEngineEvaluatePosition_0059d611:
        MOV eax, ecx
    actorEngineEvaluatePosition_0059d613:
        MOV dword ptr [esp + 4], ebx
    actorEngineEvaluatePosition_0059d617:
        MOV ebx, edx
    actorEngineEvaluatePosition_0059d619:
        MOV esi, dword ptr [esp + 8]
    actorEngineEvaluatePosition_0059d61d:
        MOV edi, dword ptr [esi + 0x48]
    actorEngineEvaluatePosition_0059d620:
        LEA esi, [ebp + edi]
    actorEngineEvaluatePosition_0059d624:
        CMP dword ptr [esi + 0x1c], 0
    actorEngineEvaluatePosition_0059d628:
        JE actorEngineEvaluatePosition_0059d6ad
    actorEngineEvaluatePosition_0059d62e:
        ADD esi, 8
    actorEngineEvaluatePosition_0059d631:
        CMP dword ptr [ebp + edi + 0x14], 0
    actorEngineEvaluatePosition_0059d636:
        JNE actorEngineEvaluatePosition_0059d640
    actorEngineEvaluatePosition_0059d638:
        XOR eax, eax
    actorEngineEvaluatePosition_0059d63a:
        MOV dword ptr [esp + 0xc], eax
    actorEngineEvaluatePosition_0059d63e:
        JMP actorEngineEvaluatePosition_0059d648
    actorEngineEvaluatePosition_0059d640:
        MOV eax, dword ptr [ebp + edi + 0x10]
    actorEngineEvaluatePosition_0059d644:
        MOV dword ptr [esp + 0xc], eax
    actorEngineEvaluatePosition_0059d648:
        MOV ecx, esi
    actorEngineEvaluatePosition_0059d64a:
        CALL actorGeometryInvalidateBody
    actorEngineEvaluatePosition_0059d64f:
        MOV eax, dword ptr [ebp + edi + 0x1c]
    actorEngineEvaluatePosition_0059d653:
        MOV edi, dword ptr [eax + 0x3c]
    actorEngineEvaluatePosition_0059d656:
        MOV edx, dword ptr [esp + 0xc]
    actorEngineEvaluatePosition_0059d65a:
        MOV dword ptr [edx + 0xc], edi
    actorEngineEvaluatePosition_0059d65d:
        MOV edi, dword ptr [eax + 0x40]
    actorEngineEvaluatePosition_0059d660:
        MOV ecx, esi
    actorEngineEvaluatePosition_0059d662:
        MOV dword ptr [edx + 0x10], edi
    actorEngineEvaluatePosition_0059d665:
        MOV edi, dword ptr [eax + 0x44]
    actorEngineEvaluatePosition_0059d668:
        MOV dword ptr [edx + 0x14], edi
    actorEngineEvaluatePosition_0059d66b:
        MOV edi, dword ptr [eax + 0x48]
    actorEngineEvaluatePosition_0059d66e:
        MOV dword ptr [edx + 0x18], edi
    actorEngineEvaluatePosition_0059d671:
        MOV edi, dword ptr [eax + 0x4c]
    actorEngineEvaluatePosition_0059d674:
        MOV dword ptr [edx + 0x1c], edi
    actorEngineEvaluatePosition_0059d677:
        MOV edi, dword ptr [eax + 0x50]
    actorEngineEvaluatePosition_0059d67a:
        MOV dword ptr [edx + 0x20], edi
    actorEngineEvaluatePosition_0059d67d:
        MOV edi, dword ptr [eax + 0x54]
    actorEngineEvaluatePosition_0059d680:
        MOV dword ptr [edx + 0x24], edi
    actorEngineEvaluatePosition_0059d683:
        MOV edi, dword ptr [eax + 0x58]
    actorEngineEvaluatePosition_0059d686:
        MOV dword ptr [edx + 0x28], edi
    actorEngineEvaluatePosition_0059d689:
        MOV edi, dword ptr [eax + 0x5c]
    actorEngineEvaluatePosition_0059d68c:
        MOV dword ptr [edx + 0x2c], edi
    actorEngineEvaluatePosition_0059d68f:
        MOV edi, dword ptr [eax + 0x60]
    actorEngineEvaluatePosition_0059d692:
        MOV dword ptr [edx + 0x30], edi
    actorEngineEvaluatePosition_0059d695:
        MOV edi, dword ptr [eax + 0x64]
    actorEngineEvaluatePosition_0059d698:
        MOV dword ptr [edx + 0x34], edi
    actorEngineEvaluatePosition_0059d69b:
        MOV edi, dword ptr [eax + 0x68]
    actorEngineEvaluatePosition_0059d69e:
        MOV dword ptr [edx + 0x38], edi
    actorEngineEvaluatePosition_0059d6a1:
        CALL actorGeometryBody
    actorEngineEvaluatePosition_0059d6a6:
        MOV ecx, dword ptr [esp + 8]
    actorEngineEvaluatePosition_0059d6aa:
        MOV eax, dword ptr [ecx + 0x44]
    actorEngineEvaluatePosition_0059d6ad:
        ADD ebp, 0x48
    actorEngineEvaluatePosition_0059d6b0:
        INC ebx
    actorEngineEvaluatePosition_0059d6b1:
        CMP ebx, eax
    actorEngineEvaluatePosition_0059d6b3:
        JL actorEngineEvaluatePosition_0059d619
    actorEngineEvaluatePosition_0059d6b9:
        MOV ebp, dword ptr [esp]
    actorEngineEvaluatePosition_0059d6bc:
        MOV esi, dword ptr [esp + 0x20]
    actorEngineEvaluatePosition_0059d6c0:
        MOV ebx, dword ptr [esp + 4]
    actorEngineEvaluatePosition_0059d6c4:
        JMP actorEngineEvaluatePosition_0059d79f
    actorEngineEvaluatePosition_0059d6c9:
        MOV eax, dword ptr [edi]
    actorEngineEvaluatePosition_0059d6cb:
        MOV ecx, edi
    actorEngineEvaluatePosition_0059d6cd:
        CALL dword ptr [eax + 0x60]
    actorEngineEvaluatePosition_0059d6d0:
        XOR eax, eax
    actorEngineEvaluatePosition_0059d6d2:
        MOV edx, dword ptr [edi + 0x44]
    actorEngineEvaluatePosition_0059d6d5:
        TEST edx, edx
    actorEngineEvaluatePosition_0059d6d7:
        JLE actorEngineEvaluatePosition_0059d7ca
    actorEngineEvaluatePosition_0059d6dd:
        LEA ebp, [eax + eax*8]
    actorEngineEvaluatePosition_0059d6e0:
        ADD ebp, ebp
    actorEngineEvaluatePosition_0059d6e2:
        ADD ebp, ebp
    actorEngineEvaluatePosition_0059d6e4:
        ADD ebp, ebp
    actorEngineEvaluatePosition_0059d6e6:
        MOV dword ptr [esp + 8], edi
    actorEngineEvaluatePosition_0059d6ea:
        MOV dword ptr [esp + 4], ebx
    actorEngineEvaluatePosition_0059d6ee:
        MOV ebx, eax
    actorEngineEvaluatePosition_0059d6f0:
        MOV ecx, dword ptr [esp + 8]
    actorEngineEvaluatePosition_0059d6f4:
        MOV edi, dword ptr [ecx + 0x48]
    actorEngineEvaluatePosition_0059d6f7:
        LEA esi, [ebp + edi]
    actorEngineEvaluatePosition_0059d6fb:
        CMP dword ptr [esi + 0x1c], 0
    actorEngineEvaluatePosition_0059d6ff:
        JE actorEngineEvaluatePosition_0059d784
    actorEngineEvaluatePosition_0059d705:
        ADD esi, 8
    actorEngineEvaluatePosition_0059d708:
        CMP dword ptr [ebp + edi + 0x14], 0
    actorEngineEvaluatePosition_0059d70d:
        JNE actorEngineEvaluatePosition_0059d717
    actorEngineEvaluatePosition_0059d70f:
        XOR edx, edx
    actorEngineEvaluatePosition_0059d711:
        MOV dword ptr [esp + 0xc], edx
    actorEngineEvaluatePosition_0059d715:
        JMP actorEngineEvaluatePosition_0059d71f
    actorEngineEvaluatePosition_0059d717:
        MOV edx, dword ptr [ebp + edi + 0x10]
    actorEngineEvaluatePosition_0059d71b:
        MOV dword ptr [esp + 0xc], edx
    actorEngineEvaluatePosition_0059d71f:
        MOV ecx, esi
    actorEngineEvaluatePosition_0059d721:
        CALL actorGeometryInvalidateBody
    actorEngineEvaluatePosition_0059d726:
        MOV eax, dword ptr [ebp + edi + 0x1c]
    actorEngineEvaluatePosition_0059d72a:
        MOV edi, dword ptr [eax + 0x3c]
    actorEngineEvaluatePosition_0059d72d:
        MOV edx, dword ptr [esp + 0xc]
    actorEngineEvaluatePosition_0059d731:
        MOV dword ptr [edx + 0xc], edi
    actorEngineEvaluatePosition_0059d734:
        MOV edi, dword ptr [eax + 0x40]
    actorEngineEvaluatePosition_0059d737:
        MOV ecx, esi
    actorEngineEvaluatePosition_0059d739:
        MOV dword ptr [edx + 0x10], edi
    actorEngineEvaluatePosition_0059d73c:
        MOV edi, dword ptr [eax + 0x44]
    actorEngineEvaluatePosition_0059d73f:
        MOV dword ptr [edx + 0x14], edi
    actorEngineEvaluatePosition_0059d742:
        MOV edi, dword ptr [eax + 0x48]
    actorEngineEvaluatePosition_0059d745:
        MOV dword ptr [edx + 0x18], edi
    actorEngineEvaluatePosition_0059d748:
        MOV edi, dword ptr [eax + 0x4c]
    actorEngineEvaluatePosition_0059d74b:
        MOV dword ptr [edx + 0x1c], edi
    actorEngineEvaluatePosition_0059d74e:
        MOV edi, dword ptr [eax + 0x50]
    actorEngineEvaluatePosition_0059d751:
        MOV dword ptr [edx + 0x20], edi
    actorEngineEvaluatePosition_0059d754:
        MOV edi, dword ptr [eax + 0x54]
    actorEngineEvaluatePosition_0059d757:
        MOV dword ptr [edx + 0x24], edi
    actorEngineEvaluatePosition_0059d75a:
        MOV edi, dword ptr [eax + 0x58]
    actorEngineEvaluatePosition_0059d75d:
        MOV dword ptr [edx + 0x28], edi
    actorEngineEvaluatePosition_0059d760:
        MOV edi, dword ptr [eax + 0x5c]
    actorEngineEvaluatePosition_0059d763:
        MOV dword ptr [edx + 0x2c], edi
    actorEngineEvaluatePosition_0059d766:
        MOV edi, dword ptr [eax + 0x60]
    actorEngineEvaluatePosition_0059d769:
        MOV dword ptr [edx + 0x30], edi
    actorEngineEvaluatePosition_0059d76c:
        MOV edi, dword ptr [eax + 0x64]
    actorEngineEvaluatePosition_0059d76f:
        MOV dword ptr [edx + 0x34], edi
    actorEngineEvaluatePosition_0059d772:
        MOV edi, dword ptr [eax + 0x68]
    actorEngineEvaluatePosition_0059d775:
        MOV dword ptr [edx + 0x38], edi
    actorEngineEvaluatePosition_0059d778:
        CALL actorGeometryBody
    actorEngineEvaluatePosition_0059d77d:
        MOV edx, dword ptr [esp + 8]
    actorEngineEvaluatePosition_0059d781:
        MOV edx, dword ptr [edx + 0x44]
    actorEngineEvaluatePosition_0059d784:
        ADD ebp, 0x48
    actorEngineEvaluatePosition_0059d787:
        INC ebx
    actorEngineEvaluatePosition_0059d788:
        CMP ebx, edx
    actorEngineEvaluatePosition_0059d78a:
        JL actorEngineEvaluatePosition_0059d6f0
    actorEngineEvaluatePosition_0059d790:
        MOV esi, dword ptr [esp + 0x20]
    actorEngineEvaluatePosition_0059d794:
        MOV edi, dword ptr [esp + 8]
    actorEngineEvaluatePosition_0059d798:
        MOV ebx, dword ptr [esp + 4]
    actorEngineEvaluatePosition_0059d79c:
        LEA ebp, [edi + 0x28]
    actorEngineEvaluatePosition_0059d79f:
        LEA eax, [ebp + 8]
    actorEngineEvaluatePosition_0059d7a2:
        CMP dword ptr [ebp + 0xc], 0
    actorEngineEvaluatePosition_0059d7a6:
        JNE actorEngineEvaluatePosition_0059d7ac
    actorEngineEvaluatePosition_0059d7a8:
        XOR eax, eax
    actorEngineEvaluatePosition_0059d7aa:
        JMP actorEngineEvaluatePosition_0059d7ae
    actorEngineEvaluatePosition_0059d7ac:
        MOV eax, dword ptr [eax]
    actorEngineEvaluatePosition_0059d7ae:
        MOV edx, dword ptr [eax + 0x30]
    actorEngineEvaluatePosition_0059d7b1:
        MOV dword ptr [esi], edx
    actorEngineEvaluatePosition_0059d7b3:
        MOV ecx, dword ptr [eax + 0x34]
    actorEngineEvaluatePosition_0059d7b6:
        MOV dword ptr [esi + 4], ecx
    actorEngineEvaluatePosition_0059d7b9:
        MOV eax, dword ptr [eax + 0x38]
    actorEngineEvaluatePosition_0059d7bc:
        MOV dword ptr [esi + 8], eax
    actorEngineEvaluatePosition_0059d7bf:
        MOV eax, esi
    actorEngineEvaluatePosition_0059d7c1:
        ADD esp, 0x10
    actorEngineEvaluatePosition_0059d7c4:
        POP ebp
    actorEngineEvaluatePosition_0059d7c5:
        POP esi
    actorEngineEvaluatePosition_0059d7c6:
        POP edi
    actorEngineEvaluatePosition_0059d7c7:
        RET 8
    actorEngineEvaluatePosition_0059d7ca:
        LEA ebp, [edi + 0x28]
    actorEngineEvaluatePosition_0059d7cd:
        JMP actorEngineEvaluatePosition_0059d79f
    }
}
__declspec(naked) void __fastcall actorEngineAdvance(NativeGamePlayerActor*, void*, float) { //0059ebcc
    __asm {
    actorEngineAdvance_0059ebcc:
        PUSH edi
    actorEngineAdvance_0059ebcd:
        PUSH ebx
    actorEngineAdvance_0059ebce:
        SUB esp, 0x18
    actorEngineAdvance_0059ebd1:
        MOV edi, ecx
    actorEngineAdvance_0059ebd3:
        FLD dword ptr [esp + 0x24]
    actorEngineAdvance_0059ebd7:
        MOV ecx, dword ptr [edi + 0x54]
    actorEngineAdvance_0059ebda:
        TEST ecx, ecx
    actorEngineAdvance_0059ebdc:
        FADD dword ptr [edi + 0x110]
    actorEngineAdvance_0059ebe2:
        FSTP dword ptr [edi + 0x110]
    actorEngineAdvance_0059ebe8:
        JE actorEngineAdvance_0059ed21
    actorEngineAdvance_0059ebee:
        MOV eax, dword ptr [ecx]
    actorEngineAdvance_0059ebf0:
        PUSH dword ptr [esp + 0x24]
    actorEngineAdvance_0059ebf4:
        CALL dword ptr [eax + 0x44]
    actorEngineAdvance_0059ebf7:
        MOV ecx, dword ptr [edi + 0x58]
    actorEngineAdvance_0059ebfa:
        TEST ecx, ecx
    actorEngineAdvance_0059ebfc:
        JE actorEngineAdvance_0059ec03
    actorEngineAdvance_0059ebfe:
        MOV eax, dword ptr [ecx]
    actorEngineAdvance_0059ec00:
        CALL dword ptr [eax + 0x68]
    actorEngineAdvance_0059ec03:
        MOV byte ptr [edi + 0xf8], 0
    actorEngineAdvance_0059ec0a:
        MOV edx, dword ptr [edi + 0xe4]
    actorEngineAdvance_0059ec10:
        TEST edx, edx
    actorEngineAdvance_0059ec12:
        JE actorEngineAdvance_0059ed29
    actorEngineAdvance_0059ec18:
        MOV ecx, dword ptr [edi + 0x50]
    actorEngineAdvance_0059ec1b:
        MOV ebx, dword ptr [edi + 0x54]
    actorEngineAdvance_0059ec1e:
        MOV eax, dword ptr [ecx + 0xa0]
    actorEngineAdvance_0059ec24:
        TEST eax, eax
    actorEngineAdvance_0059ec26:
        JE actorEngineAdvance_0059ec3a
    actorEngineAdvance_0059ec28:
        ADD ecx, 0xc
    actorEngineAdvance_0059ec2b:
        PUSH 1
    actorEngineAdvance_0059ec2d:
        PUSH eax
    actorEngineAdvance_0059ec2e:
        PUSH ebx
    actorEngineAdvance_0059ec2f:
        CALL EvaluateNativeActorOriginVelocity
    actorEngineAdvance_0059ec34:
        MOV edx, dword ptr [edi + 0xe4]
    actorEngineAdvance_0059ec3a:
        TEST edx, edx
    actorEngineAdvance_0059ec3c:
        JE actorEngineAdvance_0059ecf5
    actorEngineAdvance_0059ec42:
        CMP dword ptr [edi + 0x34], 0
    actorEngineAdvance_0059ec46:
        JNE actorEngineAdvance_0059ec4c
    actorEngineAdvance_0059ec48:
        XOR ebx, ebx
    actorEngineAdvance_0059ec4a:
        JMP actorEngineAdvance_0059ec4f
    actorEngineAdvance_0059ec4c:
        MOV ebx, dword ptr [edi + 0x30]
    actorEngineAdvance_0059ec4f:
        ADD ebx, 0xc
    actorEngineAdvance_0059ec52:
        MOV eax, dword ptr [edi + 0x50]
    actorEngineAdvance_0059ec55:
        MOV ecx, dword ptr [eax + 0x34]
    actorEngineAdvance_0059ec58:
        MOV dword ptr [esp + 0xc], ecx
    actorEngineAdvance_0059ec5c:
        MOV ecx, dword ptr [eax + 0x38]
    actorEngineAdvance_0059ec5f:
        MOV dword ptr [esp + 0x10], ecx
    actorEngineAdvance_0059ec63:
        MOV eax, dword ptr [eax + 0x3c]
    actorEngineAdvance_0059ec66:
        MOV ecx, dword ptr [edi + 0x58]
    actorEngineAdvance_0059ec69:
        MOV dword ptr [esp + 0x14], eax
    actorEngineAdvance_0059ec6d:
        TEST ecx, ecx
    actorEngineAdvance_0059ec6f:
        JE actorEngineAdvance_0059eca3
    actorEngineAdvance_0059ec71:
        MOV eax, dword ptr [ecx]
    actorEngineAdvance_0059ec73:
        LEA edx, [esp]
    actorEngineAdvance_0059ec76:
        PUSH edx
    actorEngineAdvance_0059ec77:
        CALL dword ptr [eax + 0x54]
    actorEngineAdvance_0059ec7a:
        FLD dword ptr [esp + 0xc]
    actorEngineAdvance_0059ec7e:
        MOV edx, dword ptr [edi + 0xe4]
    actorEngineAdvance_0059ec84:
        FADD dword ptr [esp]
    actorEngineAdvance_0059ec87:
        FSTP dword ptr [esp + 0xc]
    actorEngineAdvance_0059ec8b:
        FLD dword ptr [esp + 0x10]
    actorEngineAdvance_0059ec8f:
        FADD dword ptr [esp + 4]
    actorEngineAdvance_0059ec93:
        FSTP dword ptr [esp + 0x10]
    actorEngineAdvance_0059ec97:
        FLD dword ptr [esp + 0x14]
    actorEngineAdvance_0059ec9b:
        FADD dword ptr [esp + 8]
    actorEngineAdvance_0059ec9f:
        FSTP dword ptr [esp + 0x14]
    actorEngineAdvance_0059eca3:
        FLD dword ptr [ebx]
    actorEngineAdvance_0059eca5:
        FLD dword ptr [ebx + 4]
    actorEngineAdvance_0059eca8:
        FLD dword ptr [ebx + 8]
    actorEngineAdvance_0059ecab:
        FLD dword ptr [esp + 0xc]
    actorEngineAdvance_0059ecaf:
        FMUL st(3), st(0)
    actorEngineAdvance_0059ecb1:
        FMUL st(2), st(0)
    actorEngineAdvance_0059ecb3:
        FMULP st(1), st(0)
    actorEngineAdvance_0059ecb5:
        FLD dword ptr [ebx + 0xc]
    actorEngineAdvance_0059ecb8:
        FLD dword ptr [ebx + 0x10]
    actorEngineAdvance_0059ecbb:
        FLD dword ptr [ebx + 0x14]
    actorEngineAdvance_0059ecbe:
        FLD dword ptr [esp + 0x10]
    actorEngineAdvance_0059ecc2:
        FMUL st(3), st(0)
    actorEngineAdvance_0059ecc4:
        FMUL st(2), st(0)
    actorEngineAdvance_0059ecc6:
        FMULP st(1), st(0)
    actorEngineAdvance_0059ecc8:
        FXCH st(2)
    actorEngineAdvance_0059ecca:
        FADDP st(5), st(0)
    actorEngineAdvance_0059eccc:
        FADDP st(3), st(0)
    actorEngineAdvance_0059ecce:
        FADDP st(1), st(0)
    actorEngineAdvance_0059ecd0:
        FLD dword ptr [ebx + 0x18]
    actorEngineAdvance_0059ecd3:
        FLD dword ptr [ebx + 0x1c]
    actorEngineAdvance_0059ecd6:
        FLD dword ptr [ebx + 0x20]
    actorEngineAdvance_0059ecd9:
        FLD dword ptr [esp + 0x14]
    actorEngineAdvance_0059ecdd:
        FMUL st(3), st(0)
    actorEngineAdvance_0059ecdf:
        FMUL st(2), st(0)
    actorEngineAdvance_0059ece1:
        FMULP st(1), st(0)
    actorEngineAdvance_0059ece3:
        FXCH st(2)
    actorEngineAdvance_0059ece5:
        FADDP st(5), st(0)
    actorEngineAdvance_0059ece7:
        FADDP st(3), st(0)
    actorEngineAdvance_0059ece9:
        FADDP st(1), st(0)
    actorEngineAdvance_0059eceb:
        FXCH st(2)
    actorEngineAdvance_0059eced:
        FSTP dword ptr [edx]
    actorEngineAdvance_0059ecef:
        FSTP dword ptr [edx + 4]
    actorEngineAdvance_0059ecf2:
        FSTP dword ptr [edx + 8]
    actorEngineAdvance_0059ecf5:
        MOV ecx, dword ptr [edi + 0xe8]
    actorEngineAdvance_0059ecfb:
        TEST ecx, ecx
    actorEngineAdvance_0059ecfd:
        JE actorEngineAdvance_0059ed21
    actorEngineAdvance_0059ecff:
        MOV ebx, dword ptr [edi + 0x50]
    actorEngineAdvance_0059ed02:
        MOV eax, dword ptr [ebx + 0x40]
    actorEngineAdvance_0059ed05:
        MOV edx, dword ptr [ebx + 0x44]
    actorEngineAdvance_0059ed08:
        MOV ebx, dword ptr [ebx + 0x48]
    actorEngineAdvance_0059ed0b:
        MOV dword ptr [ecx], eax
    actorEngineAdvance_0059ed0d:
        MOV dword ptr [ecx + 4], edx
    actorEngineAdvance_0059ed10:
        MOV dword ptr [ecx + 8], ebx
    actorEngineAdvance_0059ed13:
        MOV ecx, dword ptr [edi + 0xe8]
    actorEngineAdvance_0059ed19:
        FLD dword ptr [ecx + 4]
    actorEngineAdvance_0059ed1c:
        FCHS
    actorEngineAdvance_0059ed1e:
        FSTP dword ptr [ecx + 4]
    actorEngineAdvance_0059ed21:
        ADD esp, 0x18
    actorEngineAdvance_0059ed24:
        POP ebx
    actorEngineAdvance_0059ed25:
        POP edi
    actorEngineAdvance_0059ed26:
        RET 4
    actorEngineAdvance_0059ed29:
        CMP dword ptr [edi + 0xe8], 0
    actorEngineAdvance_0059ed30:
        JE actorEngineAdvance_0059ed21
    actorEngineAdvance_0059ed32:
        JMP actorEngineAdvance_0059ec18
    }
}
__declspec(naked) void __fastcall actorEngineSynchronize(NativeGamePlayerActor*, void*) { //0059ea6c
    __asm {
    actorEngineSynchronize_0059ea6c:
        PUSH edi
    actorEngineSynchronize_0059ea6d:
        PUSH ebp
    actorEngineSynchronize_0059ea6e:
        MOV edi, ecx
    actorEngineSynchronize_0059ea70:
        LEA ebp, [edi + 0x28]
    actorEngineSynchronize_0059ea73:
        MOV ecx, ebp
    actorEngineSynchronize_0059ea75:
        CALL actorGeometryBody
    actorEngineSynchronize_0059ea7a:
        MOV ecx, dword ptr [edi + 0x114]
    actorEngineSynchronize_0059ea80:
        TEST ecx, ecx
    actorEngineSynchronize_0059ea82:
        JE actorEngineSynchronize_0059ea90
    actorEngineSynchronize_0059ea84:
        MOV eax, dword ptr [ecx]
    actorEngineSynchronize_0059ea86:
        PUSH ebp
    actorEngineSynchronize_0059ea87:
        PUSH dword ptr [edi + 0x110]
    actorEngineSynchronize_0059ea8d:
        CALL dword ptr [eax + 8]
    actorEngineSynchronize_0059ea90:
        MOV ecx, dword ptr [edi + 0x10c]
    actorEngineSynchronize_0059ea96:
        TEST ecx, ecx
    actorEngineSynchronize_0059ea98:
        JE actorEngineSynchronize_0059eaa5
    actorEngineSynchronize_0059ea9a:
        PUSH dword ptr [edi + 0x110]
    actorEngineSynchronize_0059eaa0:
        CALL actorGeometryUpdateBody
    actorEngineSynchronize_0059eaa5:
        MOV dword ptr [edi + 0x110], 0
    actorEngineSynchronize_0059eaaf:
        POP ebp
    actorEngineSynchronize_0059eab0:
        POP edi
    actorEngineSynchronize_0059eab1:
        RET
    }
}
__declspec(naked) void __fastcall actorEngineInvalidate(NativeGamePlayerActor*, void*) { //005a3b00
    __asm {
    actorEngineInvalidate_005a3b00:
        MOV byte ptr [ecx + 0xf8], 0
    actorEngineInvalidate_005a3b07:
        RET
    }
}
__declspec(naked) void __fastcall actorEngineSubmit(NativeGamePlayerActor*, void*, std::uint32_t) { //0059eab4
    __asm {
    actorEngineSubmit_0059eab4:
        PUSH ebx
    actorEngineSubmit_0059eab5:
        SUB esp, 0xc
    actorEngineSubmit_0059eab8:
        MOV ebx, ecx
    actorEngineSubmit_0059eaba:
        MOVZX eax, byte ptr [ebx + 0xf9]
    actorEngineSubmit_0059eac1:
        TEST eax, eax
    actorEngineSubmit_0059eac3:
        JE actorEngineSubmit_0059eb39
    actorEngineSubmit_0059eac5:
        MOV ecx, dword ptr [ebx + 0x10]
    actorEngineSubmit_0059eac8:
        TEST ecx, ecx
    actorEngineSubmit_0059eaca:
        JE actorEngineSubmit_0059eb39
    actorEngineSubmit_0059eacc:
        MOVZX eax, byte ptr [ebx + 0xfa]
    actorEngineSubmit_0059ead3:
        TEST eax, eax
    actorEngineSubmit_0059ead5:
        JE actorEngineSubmit_0059eb39
    actorEngineSubmit_0059ead7:
        MOV eax, dword ptr [ecx]
    actorEngineSubmit_0059ead9:
        CALL dword ptr [eax + 0x38]
    actorEngineSubmit_0059eadc:
        MOV ecx, dword ptr [ebx + 0x10]
    actorEngineSubmit_0059eadf:
        MOV eax, dword ptr [ecx]
    actorEngineSubmit_0059eae1:
        MOV edx, dword ptr [esp + 0x14]
    actorEngineSubmit_0059eae5:
        PUSH edx
    actorEngineSubmit_0059eae6:
        CALL dword ptr [eax + 0x3c]
    actorEngineSubmit_0059eae9:
        XOR edx, edx
    actorEngineSubmit_0059eaeb:
        CMP dword ptr [ebx + 0x44], 0
    actorEngineSubmit_0059eaef:
        JLE actorEngineSubmit_0059eb39
    actorEngineSubmit_0059eaf1:
        LEA eax, [edx + edx*8]
    actorEngineSubmit_0059eaf4:
        ADD eax, eax
    actorEngineSubmit_0059eaf6:
        ADD eax, eax
    actorEngineSubmit_0059eaf8:
        ADD eax, eax
    actorEngineSubmit_0059eafa:
        MOV dword ptr [esp + 8], esi
    actorEngineSubmit_0059eafe:
        MOV dword ptr [esp + 4], edi
    actorEngineSubmit_0059eb02:
        MOV esi, ebx
    actorEngineSubmit_0059eb04:
        MOV ebx, eax
    actorEngineSubmit_0059eb06:
        MOV dword ptr [esp], ebp
    actorEngineSubmit_0059eb09:
        MOV ebp, edx
    actorEngineSubmit_0059eb0b:
        MOV edi, dword ptr [esi + 0x48]
    actorEngineSubmit_0059eb0e:
        MOV ecx, dword ptr [ebx + edi + 4]
    actorEngineSubmit_0059eb12:
        MOV eax, dword ptr [ecx]
    actorEngineSubmit_0059eb14:
        CALL dword ptr [eax + 0x38]
    actorEngineSubmit_0059eb17:
        MOV ecx, dword ptr [ebx + edi + 4]
    actorEngineSubmit_0059eb1b:
        MOV eax, dword ptr [ecx]
    actorEngineSubmit_0059eb1d:
        MOV edi, dword ptr [esp + 0x14]
    actorEngineSubmit_0059eb21:
        PUSH edi
    actorEngineSubmit_0059eb22:
        CALL dword ptr [eax + 0x3c]
    actorEngineSubmit_0059eb25:
        ADD ebx, 0x48
    actorEngineSubmit_0059eb28:
        INC ebp
    actorEngineSubmit_0059eb29:
        CMP ebp, dword ptr [esi + 0x44]
    actorEngineSubmit_0059eb2c:
        JL actorEngineSubmit_0059eb0b
    actorEngineSubmit_0059eb2e:
        MOV esi, dword ptr [esp + 8]
    actorEngineSubmit_0059eb32:
        MOV edi, dword ptr [esp + 4]
    actorEngineSubmit_0059eb36:
        MOV ebp, dword ptr [esp]
    actorEngineSubmit_0059eb39:
        ADD esp, 0xc
    actorEngineSubmit_0059eb3c:
        POP ebx
    actorEngineSubmit_0059eb3d:
        RET 4
    }
}
__declspec(naked) void __fastcall actorEngineSecondaryRender(NativeGamePlayerActor*, void*, std::uint32_t) { //0059eb40
    __asm {
    actorEngineSecondaryRender_0059eb40:
        PUSH ebx
    actorEngineSecondaryRender_0059eb41:
        SUB esp, 0xc
    actorEngineSecondaryRender_0059eb44:
        MOV ebx, ecx
    actorEngineSecondaryRender_0059eb46:
        MOVZX eax, byte ptr [ebx + 0xf9]
    actorEngineSecondaryRender_0059eb4d:
        TEST eax, eax
    actorEngineSecondaryRender_0059eb4f:
        JE actorEngineSecondaryRender_0059ebc5
    actorEngineSecondaryRender_0059eb51:
        MOV ecx, dword ptr [ebx + 0x10]
    actorEngineSecondaryRender_0059eb54:
        TEST ecx, ecx
    actorEngineSecondaryRender_0059eb56:
        JE actorEngineSecondaryRender_0059ebc5
    actorEngineSecondaryRender_0059eb58:
        MOVZX eax, byte ptr [ebx + 0xfa]
    actorEngineSecondaryRender_0059eb5f:
        TEST eax, eax
    actorEngineSecondaryRender_0059eb61:
        JE actorEngineSecondaryRender_0059ebc5
    actorEngineSecondaryRender_0059eb63:
        MOV eax, dword ptr [ecx]
    actorEngineSecondaryRender_0059eb65:
        CALL dword ptr [eax + 0x38]
    actorEngineSecondaryRender_0059eb68:
        MOV ecx, dword ptr [ebx + 0x10]
    actorEngineSecondaryRender_0059eb6b:
        MOV eax, dword ptr [ecx]
    actorEngineSecondaryRender_0059eb6d:
        MOV edx, dword ptr [esp + 0x14]
    actorEngineSecondaryRender_0059eb71:
        PUSH edx
    actorEngineSecondaryRender_0059eb72:
        CALL dword ptr [eax + 0x40]
    actorEngineSecondaryRender_0059eb75:
        XOR edx, edx
    actorEngineSecondaryRender_0059eb77:
        CMP dword ptr [ebx + 0x44], 0
    actorEngineSecondaryRender_0059eb7b:
        JLE actorEngineSecondaryRender_0059ebc5
    actorEngineSecondaryRender_0059eb7d:
        LEA eax, [edx + edx*8]
    actorEngineSecondaryRender_0059eb80:
        ADD eax, eax
    actorEngineSecondaryRender_0059eb82:
        ADD eax, eax
    actorEngineSecondaryRender_0059eb84:
        ADD eax, eax
    actorEngineSecondaryRender_0059eb86:
        MOV dword ptr [esp + 8], esi
    actorEngineSecondaryRender_0059eb8a:
        MOV dword ptr [esp + 4], edi
    actorEngineSecondaryRender_0059eb8e:
        MOV esi, ebx
    actorEngineSecondaryRender_0059eb90:
        MOV ebx, eax
    actorEngineSecondaryRender_0059eb92:
        MOV dword ptr [esp], ebp
    actorEngineSecondaryRender_0059eb95:
        MOV ebp, edx
    actorEngineSecondaryRender_0059eb97:
        MOV edi, dword ptr [esi + 0x48]
    actorEngineSecondaryRender_0059eb9a:
        MOV ecx, dword ptr [ebx + edi + 4]
    actorEngineSecondaryRender_0059eb9e:
        MOV eax, dword ptr [ecx]
    actorEngineSecondaryRender_0059eba0:
        CALL dword ptr [eax + 0x38]
    actorEngineSecondaryRender_0059eba3:
        MOV ecx, dword ptr [ebx + edi + 4]
    actorEngineSecondaryRender_0059eba7:
        MOV eax, dword ptr [ecx]
    actorEngineSecondaryRender_0059eba9:
        MOV edi, dword ptr [esp + 0x14]
    actorEngineSecondaryRender_0059ebad:
        PUSH edi
    actorEngineSecondaryRender_0059ebae:
        CALL dword ptr [eax + 0x40]
    actorEngineSecondaryRender_0059ebb1:
        ADD ebx, 0x48
    actorEngineSecondaryRender_0059ebb4:
        INC ebp
    actorEngineSecondaryRender_0059ebb5:
        CMP ebp, dword ptr [esi + 0x44]
    actorEngineSecondaryRender_0059ebb8:
        JL actorEngineSecondaryRender_0059eb97
    actorEngineSecondaryRender_0059ebba:
        MOV esi, dword ptr [esp + 8]
    actorEngineSecondaryRender_0059ebbe:
        MOV edi, dword ptr [esp + 4]
    actorEngineSecondaryRender_0059ebc2:
        MOV ebp, dword ptr [esp]
    actorEngineSecondaryRender_0059ebc5:
        ADD esp, 0xc
    actorEngineSecondaryRender_0059ebc8:
        POP ebx
    actorEngineSecondaryRender_0059ebc9:
        RET 4
    }
}
__declspec(naked) void __fastcall actorEngineOriginTargets(NativeGamePlayerActor*, void*, NativeScoreVector*, NativeScoreVector*) { //0059db18
    __asm {
    actorEngineOriginTargets_0059db18:
        MOV eax, dword ptr [esp + 4]
    actorEngineOriginTargets_0059db1c:
        MOV edx, dword ptr [esp + 8]
    actorEngineOriginTargets_0059db20:
        MOV dword ptr [ecx + 0xe4], eax
    actorEngineOriginTargets_0059db26:
        MOV dword ptr [ecx + 0xe8], edx
    actorEngineOriginTargets_0059db2c:
        RET 8
    }
}
__declspec(naked) void __fastcall actorEngineDistances(NativeGamePlayerActor*, void*, float, float) { //0059df44
    __asm {
    actorEngineDistances_0059df44:
        FLD dword ptr [esp + 4]
    actorEngineDistances_0059df48:
        FMUL st(0), st(0)
    actorEngineDistances_0059df4a:
        FSTP dword ptr [ecx + 0xec]
    actorEngineDistances_0059df50:
        FLD dword ptr [esp + 8]
    actorEngineDistances_0059df54:
        FMUL st(0), st(0)
    actorEngineDistances_0059df56:
        FSTP dword ptr [ecx + 0xf0]
    actorEngineDistances_0059df5c:
        RET 8
    }
}
__declspec(naked) void __fastcall actorEngineSetGeometryController(NativeGamePlayerActor*, void*, NativeActorGeometryController*) { //0059c904
    __asm {
    actorEngineSetGeometryController_0059c904:
        PUSH edi
    actorEngineSetGeometryController_0059c905:
        PUSH esi
    actorEngineSetGeometryController_0059c906:
        MOV edi, ecx
    actorEngineSetGeometryController_0059c908:
        MOV eax, dword ptr [esp + 0xc]
    actorEngineSetGeometryController_0059c90c:
        LEA esi, [edi + 0x28]
    actorEngineSetGeometryController_0059c90f:
        MOV ecx, esi
    actorEngineSetGeometryController_0059c911:
        MOV dword ptr [edi + 0x110], 0
    actorEngineSetGeometryController_0059c91b:
        MOV dword ptr [edi + 0x10c], eax
    actorEngineSetGeometryController_0059c921:
        CALL actorGeometryInvalidateBody
    actorEngineSetGeometryController_0059c926:
        MOV ecx, esi
    actorEngineSetGeometryController_0059c928:
        CALL actorGeometryBody
    actorEngineSetGeometryController_0059c92d:
        MOV ecx, dword ptr [edi + 0x10c]
    actorEngineSetGeometryController_0059c933:
        TEST ecx, ecx
    actorEngineSetGeometryController_0059c935:
        JE actorEngineSetGeometryController_0059c93d
    actorEngineSetGeometryController_0059c937:
        PUSH esi
    actorEngineSetGeometryController_0059c938:
        CALL actorGeometryBindBody
    actorEngineSetGeometryController_0059c93d:
        MOV ecx, esi
    actorEngineSetGeometryController_0059c93f:
        CALL actorGeometryInvalidateBody
    actorEngineSetGeometryController_0059c944:
        MOV eax, dword ptr [edi]
    actorEngineSetGeometryController_0059c946:
        MOV ecx, edi
    actorEngineSetGeometryController_0059c948:
        CALL dword ptr [eax + 0x60]
    actorEngineSetGeometryController_0059c94b:
        POP esi
    actorEngineSetGeometryController_0059c94c:
        POP edi
    actorEngineSetGeometryController_0059c94d:
        RET 4
    }
}
__declspec(naked) void __fastcall actorEngineSetObserver(NativeGamePlayerActor*, void*, NativeActorDestructionObserver*) { //0059c958
    __asm {
    actorEngineSetObserver_0059c958:
        PUSH edi
    actorEngineSetObserver_0059c959:
        PUSH ebx
    actorEngineSetObserver_0059c95a:
        MOV edi, ecx
    actorEngineSetObserver_0059c95c:
        MOV ebx, dword ptr [esp + 0xc]
    actorEngineSetObserver_0059c960:
        MOV ecx, dword ptr [edi + 0x114]
    actorEngineSetObserver_0059c966:
        CMP ecx, ebx
    actorEngineSetObserver_0059c968:
        JE actorEngineSetObserver_0059c994
    actorEngineSetObserver_0059c96a:
        TEST ecx, ecx
    actorEngineSetObserver_0059c96c:
        JE actorEngineSetObserver_0059c974
    actorEngineSetObserver_0059c96e:
        MOV eax, dword ptr [ecx]
    actorEngineSetObserver_0059c970:
        PUSH edi
    actorEngineSetObserver_0059c971:
        CALL dword ptr [eax + 4]
    actorEngineSetObserver_0059c974:
        LEA ecx, [edi + 0x28]
    actorEngineSetObserver_0059c977:
        CALL actorGeometryBody
    actorEngineSetObserver_0059c97c:
        MOV dword ptr [edi + 0x114], ebx
    actorEngineSetObserver_0059c982:
        TEST ebx, ebx
    actorEngineSetObserver_0059c984:
        JE actorEngineSetObserver_0059c98d
    actorEngineSetObserver_0059c986:
        MOV eax, dword ptr [ebx]
    actorEngineSetObserver_0059c988:
        MOV ecx, ebx
    actorEngineSetObserver_0059c98a:
        PUSH edi
    actorEngineSetObserver_0059c98b:
        CALL dword ptr [eax]
    actorEngineSetObserver_0059c98d:
        MOV eax, dword ptr [edi]
    actorEngineSetObserver_0059c98f:
        MOV ecx, edi
    actorEngineSetObserver_0059c991:
        CALL dword ptr [eax + 0x60]
    actorEngineSetObserver_0059c994:
        POP ebx
    actorEngineSetObserver_0059c995:
        POP edi
    actorEngineSetObserver_0059c996:
        RET 4
    }
}
__declspec(naked) void __fastcall actorEngineSetBeforeBlend(NativeGamePlayerActor*, void*, NativeActorBeforeBlend*, void*) { //0059dae0
    __asm {
    actorEngineSetBeforeBlend_0059dae0:
        PUSH esi
    actorEngineSetBeforeBlend_0059dae1:
        PUSH ebp
    actorEngineSetBeforeBlend_0059dae2:
        PUSH ebx
    actorEngineSetBeforeBlend_0059dae3:
        MOV esi, ecx
    actorEngineSetBeforeBlend_0059dae5:
        MOV ebp, dword ptr [esp + 0x10]
    actorEngineSetBeforeBlend_0059dae9:
        MOV ebx, dword ptr [esp + 0x14]
    actorEngineSetBeforeBlend_0059daed:
        MOV ecx, dword ptr [esi + 0x60]
    actorEngineSetBeforeBlend_0059daf0:
        TEST ecx, ecx
    actorEngineSetBeforeBlend_0059daf2:
        JE actorEngineSetBeforeBlend_0059dafd
    actorEngineSetBeforeBlend_0059daf4:
        MOV eax, dword ptr [ecx]
    actorEngineSetBeforeBlend_0059daf6:
        PUSH dword ptr [esi + 0x64]
    actorEngineSetBeforeBlend_0059daf9:
        PUSH esi
    actorEngineSetBeforeBlend_0059dafa:
        CALL dword ptr [eax + 4]
    actorEngineSetBeforeBlend_0059dafd:
        MOV dword ptr [esi + 0x60], ebp
    actorEngineSetBeforeBlend_0059db00:
        TEST ebp, ebp
    actorEngineSetBeforeBlend_0059db02:
        MOV dword ptr [esi + 0x64], ebx
    actorEngineSetBeforeBlend_0059db05:
        JE actorEngineSetBeforeBlend_0059db10
    actorEngineSetBeforeBlend_0059db07:
        MOV eax, dword ptr [ebp]
    actorEngineSetBeforeBlend_0059db0a:
        MOV ecx, ebp
    actorEngineSetBeforeBlend_0059db0c:
        PUSH ebx
    actorEngineSetBeforeBlend_0059db0d:
        PUSH esi
    actorEngineSetBeforeBlend_0059db0e:
        CALL dword ptr [eax]
    actorEngineSetBeforeBlend_0059db10:
        POP ebx
    actorEngineSetBeforeBlend_0059db11:
        POP ebp
    actorEngineSetBeforeBlend_0059db12:
        POP esi
    actorEngineSetBeforeBlend_0059db13:
        RET 8
    }
}
__declspec(naked) void __fastcall actorEngineResetAnimation(NativeGamePlayerActor*, void*) { //0059dee8
    __asm {
    actorEngineResetAnimation_0059dee8:
        PUSH ebp
    actorEngineResetAnimation_0059dee9:
        MOV ebp, ecx
    actorEngineResetAnimation_0059deeb:
        MOV ecx, dword ptr [ebp + 0x54]
    actorEngineResetAnimation_0059deee:
        TEST ecx, ecx
    actorEngineResetAnimation_0059def0:
        JE actorEngineResetAnimation_0059df22
    actorEngineResetAnimation_0059def2:
        MOV eax, dword ptr [ecx]
    actorEngineResetAnimation_0059def4:
        CALL dword ptr [eax + 0x3c]
    actorEngineResetAnimation_0059def7:
        PUSH dword ptr [ebp + 0x54]
    actorEngineResetAnimation_0059defa:
        MOV ecx, dword ptr [ebp + 0x50]
    actorEngineResetAnimation_0059defd:
        CALL actorInitializeNodesBody
    actorEngineResetAnimation_0059df02:
        MOV ecx, dword ptr [ebp + 0x50]
    actorEngineResetAnimation_0059df05:
        ADD ecx, 0xc
    actorEngineResetAnimation_0059df08:
        LEA eax, [ebp + 0x28]
    actorEngineResetAnimation_0059df0b:
        PUSH eax
    actorEngineResetAnimation_0059df0c:
        PUSH dword ptr [ebp + 0x54]
    actorEngineResetAnimation_0059df0f:
        CALL actorBindPostBlendBody
    actorEngineResetAnimation_0059df14:
        MOV ecx, dword ptr [ebp + 0x58]
    actorEngineResetAnimation_0059df17:
        TEST ecx, ecx
    actorEngineResetAnimation_0059df19:
        JE actorEngineResetAnimation_0059df22
    actorEngineResetAnimation_0059df1b:
        MOV eax, dword ptr [ecx]
    actorEngineResetAnimation_0059df1d:
        PUSH 1
    actorEngineResetAnimation_0059df1f:
        CALL dword ptr [eax + 0x24]
    actorEngineResetAnimation_0059df22:
        MOV dword ptr [ebp + 0x110], 0
    actorEngineResetAnimation_0059df2c:
        MOV eax, dword ptr [ebp + 0x10c]
    actorEngineResetAnimation_0059df32:
        TEST eax, eax
    actorEngineResetAnimation_0059df34:
        JE actorEngineResetAnimation_0059df41
    actorEngineResetAnimation_0059df36:
        ADD ebp, 0x28
    actorEngineResetAnimation_0059df39:
        MOV ecx, eax
    actorEngineResetAnimation_0059df3b:
        PUSH ebp
    actorEngineResetAnimation_0059df3c:
        CALL actorGeometryBindBody
    actorEngineResetAnimation_0059df41:
        POP ebp
    actorEngineResetAnimation_0059df42:
        RET
    }
}
__declspec(naked) void __fastcall actorEngineGetPresentation(NativeGamePlayerActor*, void*, NativeActorPresentationData*) { //0059d990
    __asm {
    actorEngineGetPresentation_0059d990:
        MOV eax, dword ptr [esp + 4]
    actorEngineGetPresentation_0059d994:
        ADD ecx, 0x78
    actorEngineGetPresentation_0059d997:
        MOV edx, dword ptr [ecx]
    actorEngineGetPresentation_0059d999:
        MOV dword ptr [eax], edx
    actorEngineGetPresentation_0059d99b:
        MOV edx, dword ptr [ecx + 4]
    actorEngineGetPresentation_0059d99e:
        MOV dword ptr [eax + 4], edx
    actorEngineGetPresentation_0059d9a1:
        MOV edx, dword ptr [ecx + 8]
    actorEngineGetPresentation_0059d9a4:
        MOV dword ptr [eax + 8], edx
    actorEngineGetPresentation_0059d9a7:
        MOV edx, dword ptr [ecx + 0xc]
    actorEngineGetPresentation_0059d9aa:
        MOV dword ptr [eax + 0xc], edx
    actorEngineGetPresentation_0059d9ad:
        MOV edx, dword ptr [ecx + 0x10]
    actorEngineGetPresentation_0059d9b0:
        MOV dword ptr [eax + 0x10], edx
    actorEngineGetPresentation_0059d9b3:
        MOV edx, dword ptr [ecx + 0x14]
    actorEngineGetPresentation_0059d9b6:
        MOV dword ptr [eax + 0x14], edx
    actorEngineGetPresentation_0059d9b9:
        MOV edx, dword ptr [ecx + 0x18]
    actorEngineGetPresentation_0059d9bc:
        MOV dword ptr [eax + 0x18], edx
    actorEngineGetPresentation_0059d9bf:
        MOV edx, dword ptr [ecx + 0x1c]
    actorEngineGetPresentation_0059d9c2:
        MOV dword ptr [eax + 0x1c], edx
    actorEngineGetPresentation_0059d9c5:
        MOV edx, dword ptr [ecx + 0x20]
    actorEngineGetPresentation_0059d9c8:
        MOV dword ptr [eax + 0x20], edx
    actorEngineGetPresentation_0059d9cb:
        MOV edx, dword ptr [ecx + 0x24]
    actorEngineGetPresentation_0059d9ce:
        MOV dword ptr [eax + 0x24], edx
    actorEngineGetPresentation_0059d9d1:
        MOV edx, dword ptr [ecx + 0x28]
    actorEngineGetPresentation_0059d9d4:
        MOV dword ptr [eax + 0x28], edx
    actorEngineGetPresentation_0059d9d7:
        MOV edx, dword ptr [ecx + 0x2c]
    actorEngineGetPresentation_0059d9da:
        MOV dword ptr [eax + 0x2c], edx
    actorEngineGetPresentation_0059d9dd:
        MOV edx, dword ptr [ecx + 0x30]
    actorEngineGetPresentation_0059d9e0:
        MOV dword ptr [eax + 0x30], edx
    actorEngineGetPresentation_0059d9e3:
        MOV edx, dword ptr [ecx + 0x34]
    actorEngineGetPresentation_0059d9e6:
        MOV dword ptr [eax + 0x34], edx
    actorEngineGetPresentation_0059d9e9:
        MOV edx, dword ptr [ecx + 0x38]
    actorEngineGetPresentation_0059d9ec:
        MOV dword ptr [eax + 0x38], edx
    actorEngineGetPresentation_0059d9ef:
        MOV edx, dword ptr [ecx + 0x3c]
    actorEngineGetPresentation_0059d9f2:
        MOV dword ptr [eax + 0x3c], edx
    actorEngineGetPresentation_0059d9f5:
        MOV edx, dword ptr [ecx + 0x40]
    actorEngineGetPresentation_0059d9f8:
        MOV dword ptr [eax + 0x40], edx
    actorEngineGetPresentation_0059d9fb:
        MOV edx, dword ptr [ecx + 0x44]
    actorEngineGetPresentation_0059d9fe:
        MOV dword ptr [eax + 0x44], edx
    actorEngineGetPresentation_0059da01:
        MOV edx, dword ptr [ecx + 0x48]
    actorEngineGetPresentation_0059da04:
        MOV dword ptr [eax + 0x48], edx
    actorEngineGetPresentation_0059da07:
        MOV edx, dword ptr [ecx + 0x4c]
    actorEngineGetPresentation_0059da0a:
        MOV dword ptr [eax + 0x4c], edx
    actorEngineGetPresentation_0059da0d:
        MOV edx, dword ptr [ecx + 0x50]
    actorEngineGetPresentation_0059da10:
        MOV dword ptr [eax + 0x50], edx
    actorEngineGetPresentation_0059da13:
        MOV edx, dword ptr [ecx + 0x54]
    actorEngineGetPresentation_0059da16:
        MOV dword ptr [eax + 0x54], edx
    actorEngineGetPresentation_0059da19:
        MOV edx, dword ptr [ecx + 0x58]
    actorEngineGetPresentation_0059da1c:
        MOV dword ptr [eax + 0x58], edx
    actorEngineGetPresentation_0059da1f:
        MOV edx, dword ptr [ecx + 0x5c]
    actorEngineGetPresentation_0059da22:
        MOV dword ptr [eax + 0x5c], edx
    actorEngineGetPresentation_0059da25:
        MOV edx, dword ptr [ecx + 0x60]
    actorEngineGetPresentation_0059da28:
        MOV dword ptr [eax + 0x60], edx
    actorEngineGetPresentation_0059da2b:
        MOV edx, dword ptr [ecx + 0x64]
    actorEngineGetPresentation_0059da2e:
        MOV dword ptr [eax + 0x64], edx
    actorEngineGetPresentation_0059da31:
        MOV edx, dword ptr [ecx + 0x68]
    actorEngineGetPresentation_0059da34:
        MOV dword ptr [eax + 0x68], edx
    actorEngineGetPresentation_0059da37:
        RET 4
    }
}
__declspec(naked) NativeActorGeometryNode* __fastcall actorEngineFindGeometryNode(NativeGamePlayerActor*, void*, const char*, std::uint8_t) { //0059da44
    __asm {
    actorEngineFindGeometryNode_0059da44:
        PUSH esi
    actorEngineFindGeometryNode_0059da45:
        PUSH ebx
    actorEngineFindGeometryNode_0059da46:
        SUB esp, 8
    actorEngineFindGeometryNode_0059da49:
        MOV esi, ecx
    actorEngineFindGeometryNode_0059da4b:
        MOV ebx, dword ptr [esp + 0x14]
    actorEngineFindGeometryNode_0059da4f:
        LEA ecx, [esi + 0x28]
    actorEngineFindGeometryNode_0059da52:
        PUSH ebx
    actorEngineFindGeometryNode_0059da53:
        CALL actorGeometryFindBody
    actorEngineFindGeometryNode_0059da58:
        TEST eax, eax
    actorEngineFindGeometryNode_0059da5a:
        JE actorEngineFindGeometryNode_0059da64
    actorEngineFindGeometryNode_0059da5c:
        ADD esp, 8
    actorEngineFindGeometryNode_0059da5f:
        POP ebx
    actorEngineFindGeometryNode_0059da60:
        POP esi
    actorEngineFindGeometryNode_0059da61:
        RET 8
    actorEngineFindGeometryNode_0059da64:
        MOVZX eax, byte ptr [esp + 0x18]
    actorEngineFindGeometryNode_0059da69:
        TEST eax, eax
    actorEngineFindGeometryNode_0059da6b:
        JE actorEngineFindGeometryNode_0059dabd
    actorEngineFindGeometryNode_0059da6d:
        XOR edx, edx
    actorEngineFindGeometryNode_0059da6f:
        CMP dword ptr [esi + 0x44], 0
    actorEngineFindGeometryNode_0059da73:
        JLE actorEngineFindGeometryNode_0059dabd
    actorEngineFindGeometryNode_0059da75:
        LEA eax, [edx + edx*8]
    actorEngineFindGeometryNode_0059da78:
        ADD eax, eax
    actorEngineFindGeometryNode_0059da7a:
        ADD eax, eax
    actorEngineFindGeometryNode_0059da7c:
        ADD eax, eax
    actorEngineFindGeometryNode_0059da7e:
        MOV dword ptr [esp + 4], edi
    actorEngineFindGeometryNode_0059da82:
        MOV dword ptr [esp], ebp
    actorEngineFindGeometryNode_0059da85:
        MOV edi, esi
    actorEngineFindGeometryNode_0059da87:
        MOV esi, ebx
    actorEngineFindGeometryNode_0059da89:
        MOV ebx, eax
    actorEngineFindGeometryNode_0059da8b:
        MOV ebp, edx
    actorEngineFindGeometryNode_0059da8d:
        MOV eax, dword ptr [edi + 0x48]
    actorEngineFindGeometryNode_0059da90:
        LEA ecx, [eax + ebx + 8]
    actorEngineFindGeometryNode_0059da94:
        PUSH esi
    actorEngineFindGeometryNode_0059da95:
        CALL actorGeometryFindBody
    actorEngineFindGeometryNode_0059da9a:
        TEST eax, eax
    actorEngineFindGeometryNode_0059da9c:
        JE actorEngineFindGeometryNode_0059daad
    actorEngineFindGeometryNode_0059da9e:
        MOV edi, dword ptr [esp + 4]
    actorEngineFindGeometryNode_0059daa2:
        MOV ebp, dword ptr [esp]
    actorEngineFindGeometryNode_0059daa5:
        ADD esp, 8
    actorEngineFindGeometryNode_0059daa8:
        POP ebx
    actorEngineFindGeometryNode_0059daa9:
        POP esi
    actorEngineFindGeometryNode_0059daaa:
        RET 8
    actorEngineFindGeometryNode_0059daad:
        ADD ebx, 0x48
    actorEngineFindGeometryNode_0059dab0:
        INC ebp
    actorEngineFindGeometryNode_0059dab1:
        CMP ebp, dword ptr [edi + 0x44]
    actorEngineFindGeometryNode_0059dab4:
        JL actorEngineFindGeometryNode_0059da8d
    actorEngineFindGeometryNode_0059dab6:
        MOV edi, dword ptr [esp + 4]
    actorEngineFindGeometryNode_0059daba:
        MOV ebp, dword ptr [esp]
    actorEngineFindGeometryNode_0059dabd:
        XOR eax, eax
    actorEngineFindGeometryNode_0059dabf:
        ADD esp, 8
    actorEngineFindGeometryNode_0059dac2:
        POP ebx
    actorEngineFindGeometryNode_0059dac3:
        POP esi
    actorEngineFindGeometryNode_0059dac4:
        RET 8
    }
}
__declspec(naked) void __fastcall actorEngineCull(NativeGamePlayerActor*, void*, std::uint8_t) { //0059e590
    __asm {
    actorEngineCull_0059e590:
        PUSH edi
    actorEngineCull_0059e591:
        PUSH ebp
    actorEngineCull_0059e592:
        SUB esp, 0x34
    actorEngineCull_0059e595:
        MOV ebp, ecx
    actorEngineCull_0059e597:
        MOVZX eax, byte ptr [ebp + 0xf9]
    actorEngineCull_0059e59e:
        TEST eax, eax
    actorEngineCull_0059e5a0:
        JNE actorEngineCull_0059e5aa
    actorEngineCull_0059e5a2:
        ADD esp, 0x34
    actorEngineCull_0059e5a5:
        POP ebp
    actorEngineCull_0059e5a6:
        POP edi
    actorEngineCull_0059e5a7:
        RET 4
    actorEngineCull_0059e5aa:
        LEA ecx, [ebp + 0x28]
    actorEngineCull_0059e5ad:
        CMP dword ptr [ebp + 0x34], 0
    actorEngineCull_0059e5b1:
        JNE actorEngineCull_0059e5b7
    actorEngineCull_0059e5b3:
        XOR eax, eax
    actorEngineCull_0059e5b5:
        JMP actorEngineCull_0059e5ba
    actorEngineCull_0059e5b7:
        MOV eax, dword ptr [ebp + 0x30]
    actorEngineCull_0059e5ba:
        LEA edi, [eax + 0xc]
    actorEngineCull_0059e5bd:
        XOR edx, edx
    actorEngineCull_0059e5bf:
        PUSH eax
        MOV eax, dword ptr [actorCharacterCameraWords]
        FLD dword ptr [eax + 0]
        POP eax
    actorEngineCull_0059e5c5:
        FSUB dword ptr [eax + 0x30]
    actorEngineCull_0059e5c8:
        PUSH eax
        MOV eax, dword ptr [actorCharacterCameraWords]
        FLD dword ptr [eax + 4]
        POP eax
    actorEngineCull_0059e5ce:
        FXCH st(1)
    actorEngineCull_0059e5d0:
        FMUL st(0), st(0)
    actorEngineCull_0059e5d2:
        FXCH st(1)
    actorEngineCull_0059e5d4:
        FSUB dword ptr [eax + 0x34]
    actorEngineCull_0059e5d7:
        FMUL st(0), st(0)
    actorEngineCull_0059e5d9:
        FADDP st(1), st(0)
    actorEngineCull_0059e5db:
        PUSH eax
        MOV eax, dword ptr [actorCharacterCameraWords]
        FLD dword ptr [eax + 8]
        POP eax
    actorEngineCull_0059e5e1:
        FSUB dword ptr [eax + 0x38]
    actorEngineCull_0059e5e4:
        FMUL st(0), st(0)
    actorEngineCull_0059e5e6:
        FADDP st(1), st(0)
    actorEngineCull_0059e5e8:
        FLD dword ptr [ebp + 0xf0]
    actorEngineCull_0059e5ee:
        FMUL st(0), st(0)
    actorEngineCull_0059e5f0:
        FCOMPP
    actorEngineCull_0059e5f2:
        FNSTSW ax
    actorEngineCull_0059e5f4:
        SAHF
    actorEngineCull_0059e5f5:
        MOV eax, 1
    actorEngineCull_0059e5fa:
        JA actorEngineCull_0059e5fe
    actorEngineCull_0059e5fc:
        MOV eax, edx
    actorEngineCull_0059e5fe:
        MOVZX edx, al
    actorEngineCull_0059e601:
        TEST edx, edx
    actorEngineCull_0059e603:
        MOV byte ptr [ebp + 0xfa], dl
    actorEngineCull_0059e609:
        JE actorEngineCull_0059e870
    actorEngineCull_0059e60f:
        FLD dword ptr [edi + 0x24]
    actorEngineCull_0059e612:
        FLD dword ptr [edi + 0x28]
    actorEngineCull_0059e615:
        FLD dword ptr [edi + 0x2c]
    actorEngineCull_0059e618:
        FLD dword ptr [edi + 0xc]
    actorEngineCull_0059e61b:
        FLD dword ptr [edi + 0x10]
    actorEngineCull_0059e61e:
        FXCH st(1)
    actorEngineCull_0059e620:
        FMUL st(0), st(0)
    actorEngineCull_0059e622:
        FXCH st(1)
    actorEngineCull_0059e624:
        FMUL st(0), st(0)
    actorEngineCull_0059e626:
        FLD dword ptr [edi + 0x14]
    actorEngineCull_0059e629:
        FXCH st(1)
    actorEngineCull_0059e62b:
        FADDP st(2), st(0)
    actorEngineCull_0059e62d:
        FMUL st(0), st(0)
    actorEngineCull_0059e62f:
        FADDP st(1), st(0)
    actorEngineCull_0059e631:
        FSQRT
    actorEngineCull_0059e633:
        FMUL dword ptr [ebp + 0xf4]
    actorEngineCull_0059e639:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 8]
        POP eax
    actorEngineCull_0059e63f:
        FMUL st(0), st(4)
    actorEngineCull_0059e641:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 56]
        POP eax
    actorEngineCull_0059e647:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 24]
        POP eax
    actorEngineCull_0059e64d:
        FMUL st(0), st(4)
    actorEngineCull_0059e64f:
        FADDP st(1), st(0)
    actorEngineCull_0059e651:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 40]
        POP eax
    actorEngineCull_0059e657:
        FMUL st(0), st(3)
    actorEngineCull_0059e659:
        FADDP st(1), st(0)
    actorEngineCull_0059e65b:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 8]
        POP eax
    actorEngineCull_0059e661:
        FMUL st(0), st(2)
    actorEngineCull_0059e663:
        FLD st(1)
    actorEngineCull_0059e665:
        FADD st(0), st(1)
    actorEngineCull_0059e667:
        FCOM dword ptr [actorCharacterLiteral_00901538]
    actorEngineCull_0059e66d:
        FNSTSW ax
    actorEngineCull_0059e66f:
        SAHF
    actorEngineCull_0059e670:
        JA actorEngineCull_0059e68a
    actorEngineCull_0059e672:
        FSTP st(6)
    actorEngineCull_0059e674:
        FSTP st(1)
    actorEngineCull_0059e676:
        FSTP st(4)
    actorEngineCull_0059e678:
        FSTP st(0)
    actorEngineCull_0059e67a:
        FSTP st(0)
    actorEngineCull_0059e67c:
        FSTP st(0)
    actorEngineCull_0059e67e:
        FSTP st(0)
    actorEngineCull_0059e680:
        MOV edi, 0x20fff
    actorEngineCull_0059e685:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e68a:
        FXCH st(6)
    actorEngineCull_0059e68c:
        FST dword ptr [esp + 0x30]
    actorEngineCull_0059e690:
        FXCH st(1)
    actorEngineCull_0059e692:
        FSUBP st(2), st(0)
    actorEngineCull_0059e694:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 12]
        POP eax
    actorEngineCull_0059e69a:
        FMULP st(1), st(0)
    actorEngineCull_0059e69c:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 60]
        POP eax
    actorEngineCull_0059e6a2:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 28]
        POP eax
    actorEngineCull_0059e6a8:
        FMUL st(0), st(5)
    actorEngineCull_0059e6aa:
        FADDP st(1), st(0)
    actorEngineCull_0059e6ac:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 44]
        POP eax
    actorEngineCull_0059e6b2:
        FMUL st(0), st(4)
    actorEngineCull_0059e6b4:
        FADDP st(1), st(0)
    actorEngineCull_0059e6b6:
        FST dword ptr [esp + 0x28]
    actorEngineCull_0059e6ba:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 12]
        POP eax
    actorEngineCull_0059e6c0:
        FMUL st(0), st(3)
    actorEngineCull_0059e6c2:
        FSUB st(1), st(0)
    actorEngineCull_0059e6c4:
        FSTP dword ptr [esp + 0x2c]
    actorEngineCull_0059e6c8:
        FCOM st(1)
    actorEngineCull_0059e6ca:
        FNSTSW ax
    actorEngineCull_0059e6cc:
        SAHF
    actorEngineCull_0059e6cd:
        FSTP dword ptr [esp + 0x24]
    actorEngineCull_0059e6d1:
        FLD dword ptr [esp + 0x30]
    actorEngineCull_0059e6d5:
        JAE actorEngineCull_0059e6ed
    actorEngineCull_0059e6d7:
        FSTP st(0)
    actorEngineCull_0059e6d9:
        FSTP st(0)
    actorEngineCull_0059e6db:
        FSTP st(3)
    actorEngineCull_0059e6dd:
        FSTP st(2)
    actorEngineCull_0059e6df:
        FSTP st(1)
    actorEngineCull_0059e6e1:
        FSTP st(0)
    actorEngineCull_0059e6e3:
        MOV edi, 0x10fff
    actorEngineCull_0059e6e8:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e6ed:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 0]
        POP eax
    actorEngineCull_0059e6f3:
        FMUL st(0), st(1)
    actorEngineCull_0059e6f5:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 48]
        POP eax
    actorEngineCull_0059e6fb:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 16]
        POP eax
    actorEngineCull_0059e701:
        FMUL st(0), st(6)
    actorEngineCull_0059e703:
        FADDP st(1), st(0)
    actorEngineCull_0059e705:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 32]
        POP eax
    actorEngineCull_0059e70b:
        FMUL st(0), st(5)
    actorEngineCull_0059e70d:
        FADDP st(1), st(0)
    actorEngineCull_0059e70f:
        FST dword ptr [esp + 0x20]
    actorEngineCull_0059e713:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 0]
        POP eax
    actorEngineCull_0059e719:
        FMUL st(0), st(4)
    actorEngineCull_0059e71b:
        FADD st(1), st(0)
    actorEngineCull_0059e71d:
        FSTP dword ptr [esp + 0x14]
    actorEngineCull_0059e721:
        FST dword ptr [esp + 0x18]
    actorEngineCull_0059e725:
        FLD dword ptr [esp + 0x28]
    actorEngineCull_0059e729:
        FADD dword ptr [esp + 0x2c]
    actorEngineCull_0059e72d:
        FCHS
    actorEngineCull_0059e72f:
        FXCH st(1)
    actorEngineCull_0059e731:
        FCOMP st(1)
    actorEngineCull_0059e733:
        FNSTSW ax
    actorEngineCull_0059e735:
        SAHF
    actorEngineCull_0059e736:
        FSTP dword ptr [esp + 0x1c]
    actorEngineCull_0059e73a:
        JBE actorEngineCull_0059e84e
    actorEngineCull_0059e740:
        FLD dword ptr [esp + 0x20]
    actorEngineCull_0059e744:
        FSUB dword ptr [esp + 0x14]
    actorEngineCull_0059e748:
        FST dword ptr [esp + 0x20]
    actorEngineCull_0059e74c:
        FLD dword ptr [esp + 0x28]
    actorEngineCull_0059e750:
        FADD dword ptr [esp + 0x2c]
    actorEngineCull_0059e754:
        FXCH st(1)
    actorEngineCull_0059e756:
        FCOMP st(1)
    actorEngineCull_0059e758:
        FNSTSW ax
    actorEngineCull_0059e75a:
        SAHF
    actorEngineCull_0059e75b:
        FSTP dword ptr [esp + 0x14]
    actorEngineCull_0059e75f:
        JBE actorEngineCull_0059e777
    actorEngineCull_0059e761:
        FSTP st(0)
    actorEngineCull_0059e763:
        FSTP st(0)
    actorEngineCull_0059e765:
        FSTP st(3)
    actorEngineCull_0059e767:
        FSTP st(2)
    actorEngineCull_0059e769:
        FSTP st(1)
    actorEngineCull_0059e76b:
        FSTP st(0)
    actorEngineCull_0059e76d:
        MOV edi, 0x2fff
    actorEngineCull_0059e772:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e777:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FMUL dword ptr [eax + 4]
        POP eax
    actorEngineCull_0059e77d:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 52]
        POP eax
    actorEngineCull_0059e783:
        FXCH st(4)
    actorEngineCull_0059e785:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FMUL dword ptr [eax + 20]
        POP eax
    actorEngineCull_0059e78b:
        FADDP st(4), st(0)
    actorEngineCull_0059e78d:
        FXCH st(2)
    actorEngineCull_0059e78f:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FMUL dword ptr [eax + 36]
        POP eax
    actorEngineCull_0059e795:
        FADDP st(3), st(0)
    actorEngineCull_0059e797:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 4]
        POP eax
    actorEngineCull_0059e79d:
        FMULP st(1), st(0)
    actorEngineCull_0059e79f:
        FLD st(2)
    actorEngineCull_0059e7a1:
        FADD st(0), st(1)
    actorEngineCull_0059e7a3:
        FCOM dword ptr [esp + 0x1c]
    actorEngineCull_0059e7a7:
        FNSTSW ax
    actorEngineCull_0059e7a9:
        SAHF
    actorEngineCull_0059e7aa:
        JBE actorEngineCull_0059e83d
    actorEngineCull_0059e7b0:
        FXCH st(1)
    actorEngineCull_0059e7b2:
        FSUBP st(3), st(0)
    actorEngineCull_0059e7b4:
        FXCH st(2)
    actorEngineCull_0059e7b6:
        FCOM dword ptr [esp + 0x14]
    actorEngineCull_0059e7ba:
        FNSTSW ax
    actorEngineCull_0059e7bc:
        SAHF
    actorEngineCull_0059e7bd:
        JA actorEngineCull_0059e82e
    actorEngineCull_0059e7bf:
        FXCH st(1)
    actorEngineCull_0059e7c1:
        FCOMP dword ptr [actorCharacterLiteral_00901538]
    actorEngineCull_0059e7c7:
        FNSTSW ax
    actorEngineCull_0059e7c9:
        SAHF
    actorEngineCull_0059e7ca:
        JBE actorEngineCull_0059e821
    actorEngineCull_0059e7cc:
        FXCH st(2)
    actorEngineCull_0059e7ce:
        FCOMP dword ptr [esp + 0x14]
    actorEngineCull_0059e7d2:
        FNSTSW ax
    actorEngineCull_0059e7d4:
        SAHF
    actorEngineCull_0059e7d5:
        JA actorEngineCull_0059ea54
    actorEngineCull_0059e7db:
        FLD dword ptr [esp + 0x2c]
    actorEngineCull_0059e7df:
        FSUB dword ptr [esp + 0x28]
    actorEngineCull_0059e7e3:
        FST dword ptr [esp + 0x2c]
    actorEngineCull_0059e7e7:
        FLD dword ptr [esp + 0x20]
    actorEngineCull_0059e7eb:
        FCOMPP
    actorEngineCull_0059e7ed:
        FNSTSW ax
    actorEngineCull_0059e7ef:
        SAHF
    actorEngineCull_0059e7f0:
        JBE actorEngineCull_0059ea5b
    actorEngineCull_0059e7f6:
        FLD dword ptr [esp + 0x18]
    actorEngineCull_0059e7fa:
        FCOMP dword ptr [esp + 0x24]
    actorEngineCull_0059e7fe:
        FNSTSW ax
    actorEngineCull_0059e800:
        SAHF
    actorEngineCull_0059e801:
        JA actorEngineCull_0059ea62
    actorEngineCull_0059e807:
        FXCH st(1)
    actorEngineCull_0059e809:
        FCOMP dword ptr [esp + 0x2c]
    actorEngineCull_0059e80d:
        FNSTSW ax
    actorEngineCull_0059e80f:
        SAHF
    actorEngineCull_0059e810:
        JBE actorEngineCull_0059e825
    actorEngineCull_0059e812:
        FCOM dword ptr [esp + 0x24]
    actorEngineCull_0059e816:
        FNSTSW ax
    actorEngineCull_0059e818:
        SAHF
    actorEngineCull_0059e819:
        JA actorEngineCull_0059e825
    actorEngineCull_0059e81b:
        FSTP st(0)
    actorEngineCull_0059e81d:
        XOR edi, edi
    actorEngineCull_0059e81f:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e821:
        FSTP st(0)
    actorEngineCull_0059e823:
        FSTP st(1)
    actorEngineCull_0059e825:
        FSTP st(0)
    actorEngineCull_0059e827:
        MOV edi, 0xfff
    actorEngineCull_0059e82c:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e82e:
        FSTP st(0)
    actorEngineCull_0059e830:
        FSTP st(0)
    actorEngineCull_0059e832:
        FSTP st(1)
    actorEngineCull_0059e834:
        FSTP st(0)
    actorEngineCull_0059e836:
        MOV edi, 0x4fff
    actorEngineCull_0059e83b:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e83d:
        FSTP st(3)
    actorEngineCull_0059e83f:
        FSTP st(1)
    actorEngineCull_0059e841:
        FSTP st(2)
    actorEngineCull_0059e843:
        FSTP st(0)
    actorEngineCull_0059e845:
        FSTP st(0)
    actorEngineCull_0059e847:
        MOV edi, 0x8fff
    actorEngineCull_0059e84c:
        JMP actorEngineCull_0059e85f
    actorEngineCull_0059e84e:
        FSTP st(0)
    actorEngineCull_0059e850:
        FSTP st(0)
    actorEngineCull_0059e852:
        FSTP st(3)
    actorEngineCull_0059e854:
        FSTP st(2)
    actorEngineCull_0059e856:
        FSTP st(1)
    actorEngineCull_0059e858:
        FSTP st(0)
    actorEngineCull_0059e85a:
        MOV edi, 0x1fff
    actorEngineCull_0059e85f:
        TEST edi, 0x1fff000
    actorEngineCull_0059e865:
        JE actorEngineCull_0059e870
    actorEngineCull_0059e867:
        MOV byte ptr [ebp + 0xfa], 0
    actorEngineCull_0059e86e:
        XOR edx, edx
    actorEngineCull_0059e870:
        TEST edx, edx
    actorEngineCull_0059e872:
        JE actorEngineCull_0059e5a2
    actorEngineCull_0059e878:
        MOVZX eax, byte ptr [esp + 0x40]
    actorEngineCull_0059e87d:
        TEST eax, eax
    actorEngineCull_0059e87f:
        JNE actorEngineCull_0059e966
    actorEngineCull_0059e885:
        LEA edi, [ebp + 0x40]
    actorEngineCull_0059e888:
        MOV ecx, dword ptr [ebp + 0x10]
    actorEngineCull_0059e88b:
        TEST ecx, ecx
    actorEngineCull_0059e88d:
        JE actorEngineCull_0059e8d3
    actorEngineCull_0059e88f:
        XOR eax, eax
    actorEngineCull_0059e891:
        CMP dword ptr [ebp + 0x18], 0
    actorEngineCull_0059e895:
        JLE actorEngineCull_0059e8ca
    actorEngineCull_0059e897:
        MOV dword ptr [esp + 4], ebx
    actorEngineCull_0059e89b:
        MOV ebx, eax
    actorEngineCull_0059e89d:
        MOV dword ptr [esp + 8], esi
    actorEngineCull_0059e8a1:
        JMP actorEngineCull_0059e8a6
    actorEngineCull_0059e8a3:
        MOV ecx, dword ptr [ebp + 0x10]
    actorEngineCull_0059e8a6:
        MOV esi, dword ptr [ebp + 0x1c]
    actorEngineCull_0059e8a9:
        MOV eax, dword ptr [ecx]
    actorEngineCull_0059e8ab:
        MOV edx, dword ptr [esi + ebx*8 + 4]
    actorEngineCull_0059e8af:
        ADD edx, 0x3c
    actorEngineCull_0059e8b2:
        PUSH edx
    actorEngineCull_0059e8b3:
        PUSH dword ptr [esi + ebx*8]
    actorEngineCull_0059e8b6:
        CALL dword ptr [eax + 0x24]
    actorEngineCull_0059e8b9:
        INC ebx
    actorEngineCull_0059e8ba:
        CMP ebx, dword ptr [ebp + 0x18]
    actorEngineCull_0059e8bd:
        JL actorEngineCull_0059e8a3
    actorEngineCull_0059e8bf:
        MOV ebx, dword ptr [esp + 4]
    actorEngineCull_0059e8c3:
        MOV esi, dword ptr [esp + 8]
    actorEngineCull_0059e8c7:
        MOV ecx, dword ptr [ebp + 0x10]
    actorEngineCull_0059e8ca:
        MOV eax, dword ptr [ecx]
    actorEngineCull_0059e8cc:
        LEA edx, [ebp + 0x78]
    actorEngineCull_0059e8cf:
        PUSH edx
    actorEngineCull_0059e8d0:
        CALL dword ptr [eax + 0x2c]
    actorEngineCull_0059e8d3:
        XOR eax, eax
    actorEngineCull_0059e8d5:
        MOV edx, dword ptr [edi + 4]
    actorEngineCull_0059e8d8:
        TEST edx, edx
    actorEngineCull_0059e8da:
        JLE actorEngineCull_0059e5a2
    actorEngineCull_0059e8e0:
        ADD ebp, 0x78
    actorEngineCull_0059e8e3:
        MOV dword ptr [esp + 4], ebx
    actorEngineCull_0059e8e7:
        MOV dword ptr [esp + 8], esi
    actorEngineCull_0059e8eb:
        MOV ebx, edi
    actorEngineCull_0059e8ed:
        MOV edi, eax
    actorEngineCull_0059e8ef:
        MOV esi, edx
    actorEngineCull_0059e8f1:
        LEA edx, [edi + edi*8]
    actorEngineCull_0059e8f4:
        MOV eax, dword ptr [ebx + 8]
    actorEngineCull_0059e8f7:
        MOV ecx, dword ptr [eax + edx*8 + 4]
    actorEngineCull_0059e8fb:
        TEST ecx, ecx
    actorEngineCull_0059e8fd:
        JE actorEngineCull_0059e954
    actorEngineCull_0059e8ff:
        XOR esi, esi
    actorEngineCull_0059e901:
        CMP dword ptr [eax + edx*8 + 0x24], 0
    actorEngineCull_0059e906:
        JLE actorEngineCull_0059e94b
    actorEngineCull_0059e908:
        MOV dword ptr [esp], ebp
    actorEngineCull_0059e90b:
        MOV ebp, edx
    actorEngineCull_0059e90d:
        MOV dword ptr [esp + 0x10], edi
    actorEngineCull_0059e911:
        MOV dword ptr [esp + 0xc], ebx
    actorEngineCull_0059e915:
        MOV ebx, eax
    actorEngineCull_0059e917:
        JMP actorEngineCull_0059e91d
    actorEngineCull_0059e919:
        MOV ecx, dword ptr [ebx + ebp*8 + 4]
    actorEngineCull_0059e91d:
        MOV edx, dword ptr [ebx + ebp*8 + 0x28]
    actorEngineCull_0059e921:
        MOV eax, dword ptr [ecx]
    actorEngineCull_0059e923:
        MOV edi, dword ptr [edx + esi*8 + 4]
    actorEngineCull_0059e927:
        ADD edi, 0x3c
    actorEngineCull_0059e92a:
        PUSH edi
    actorEngineCull_0059e92b:
        PUSH dword ptr [edx + esi*8]
    actorEngineCull_0059e92e:
        CALL dword ptr [eax + 0x24]
    actorEngineCull_0059e931:
        INC esi
    actorEngineCull_0059e932:
        CMP esi, dword ptr [ebx + ebp*8 + 0x24]
    actorEngineCull_0059e936:
        JL actorEngineCull_0059e919
    actorEngineCull_0059e938:
        MOV eax, ebx
    actorEngineCull_0059e93a:
        MOV edx, ebp
    actorEngineCull_0059e93c:
        MOV ebp, dword ptr [esp]
    actorEngineCull_0059e93f:
        MOV edi, dword ptr [esp + 0x10]
    actorEngineCull_0059e943:
        MOV ebx, dword ptr [esp + 0xc]
    actorEngineCull_0059e947:
        MOV ecx, dword ptr [eax + edx*8 + 4]
    actorEngineCull_0059e94b:
        MOV edx, dword ptr [ecx]
    actorEngineCull_0059e94d:
        PUSH ebp
    actorEngineCull_0059e94e:
        CALL dword ptr [edx + 0x2c]
    actorEngineCull_0059e951:
        MOV esi, dword ptr [ebx + 4]
    actorEngineCull_0059e954:
        INC edi
    actorEngineCull_0059e955:
        CMP edi, esi
    actorEngineCull_0059e957:
        JL actorEngineCull_0059e8f1
    actorEngineCull_0059e959:
        MOV ebx, dword ptr [esp + 4]
    actorEngineCull_0059e95d:
        MOV esi, dword ptr [esp + 8]
    actorEngineCull_0059e961:
        JMP actorEngineCull_0059e5a2
    actorEngineCull_0059e966:
        CALL actorGeometryInvalidateBody
    actorEngineCull_0059e96b:
        MOV eax, dword ptr [ebp]
    actorEngineCull_0059e96e:
        MOV ecx, ebp
    actorEngineCull_0059e970:
        CALL dword ptr [eax + 0x60]
    actorEngineCull_0059e973:
        XOR edx, edx
    actorEngineCull_0059e975:
        LEA edi, [ebp + 0x40]
    actorEngineCull_0059e978:
        MOV ecx, dword ptr [edi + 4]
    actorEngineCull_0059e97b:
        TEST ecx, ecx
    actorEngineCull_0059e97d:
        JLE actorEngineCull_0059e888
    actorEngineCull_0059e983:
        LEA eax, [edx + edx*8]
    actorEngineCull_0059e986:
        ADD eax, eax
    actorEngineCull_0059e988:
        ADD eax, eax
    actorEngineCull_0059e98a:
        ADD eax, eax
    actorEngineCull_0059e98c:
        MOV dword ptr [esp], ebp
    actorEngineCull_0059e98f:
        MOV dword ptr [esp + 0xc], edi
    actorEngineCull_0059e993:
        MOV ebp, edx
    actorEngineCull_0059e995:
        MOV dword ptr [esp + 4], ebx
    actorEngineCull_0059e999:
        MOV ebx, eax
    actorEngineCull_0059e99b:
        MOV eax, ecx
    actorEngineCull_0059e99d:
        MOV dword ptr [esp + 8], esi
    actorEngineCull_0059e9a1:
        MOV esi, dword ptr [esp + 0xc]
    actorEngineCull_0059e9a5:
        MOV edi, dword ptr [esi + 8]
    actorEngineCull_0059e9a8:
        LEA esi, [ebx + edi]
    actorEngineCull_0059e9ab:
        CMP dword ptr [esi + 0x1c], 0
    actorEngineCull_0059e9af:
        JE actorEngineCull_0059ea34
    actorEngineCull_0059e9b5:
        ADD esi, 8
    actorEngineCull_0059e9b8:
        CMP dword ptr [ebx + edi + 0x14], 0
    actorEngineCull_0059e9bd:
        JNE actorEngineCull_0059e9c7
    actorEngineCull_0059e9bf:
        XOR eax, eax
    actorEngineCull_0059e9c1:
        MOV dword ptr [esp + 0x10], eax
    actorEngineCull_0059e9c5:
        JMP actorEngineCull_0059e9cf
    actorEngineCull_0059e9c7:
        MOV eax, dword ptr [ebx + edi + 0x10]
    actorEngineCull_0059e9cb:
        MOV dword ptr [esp + 0x10], eax
    actorEngineCull_0059e9cf:
        MOV ecx, esi
    actorEngineCull_0059e9d1:
        CALL actorGeometryInvalidateBody
    actorEngineCull_0059e9d6:
        MOV eax, dword ptr [ebx + edi + 0x1c]
    actorEngineCull_0059e9da:
        MOV edi, dword ptr [eax + 0x3c]
    actorEngineCull_0059e9dd:
        MOV edx, dword ptr [esp + 0x10]
    actorEngineCull_0059e9e1:
        MOV dword ptr [edx + 0xc], edi
    actorEngineCull_0059e9e4:
        MOV edi, dword ptr [eax + 0x40]
    actorEngineCull_0059e9e7:
        MOV ecx, esi
    actorEngineCull_0059e9e9:
        MOV dword ptr [edx + 0x10], edi
    actorEngineCull_0059e9ec:
        MOV edi, dword ptr [eax + 0x44]
    actorEngineCull_0059e9ef:
        MOV dword ptr [edx + 0x14], edi
    actorEngineCull_0059e9f2:
        MOV edi, dword ptr [eax + 0x48]
    actorEngineCull_0059e9f5:
        MOV dword ptr [edx + 0x18], edi
    actorEngineCull_0059e9f8:
        MOV edi, dword ptr [eax + 0x4c]
    actorEngineCull_0059e9fb:
        MOV dword ptr [edx + 0x1c], edi
    actorEngineCull_0059e9fe:
        MOV edi, dword ptr [eax + 0x50]
    actorEngineCull_0059ea01:
        MOV dword ptr [edx + 0x20], edi
    actorEngineCull_0059ea04:
        MOV edi, dword ptr [eax + 0x54]
    actorEngineCull_0059ea07:
        MOV dword ptr [edx + 0x24], edi
    actorEngineCull_0059ea0a:
        MOV edi, dword ptr [eax + 0x58]
    actorEngineCull_0059ea0d:
        MOV dword ptr [edx + 0x28], edi
    actorEngineCull_0059ea10:
        MOV edi, dword ptr [eax + 0x5c]
    actorEngineCull_0059ea13:
        MOV dword ptr [edx + 0x2c], edi
    actorEngineCull_0059ea16:
        MOV edi, dword ptr [eax + 0x60]
    actorEngineCull_0059ea19:
        MOV dword ptr [edx + 0x30], edi
    actorEngineCull_0059ea1c:
        MOV edi, dword ptr [eax + 0x64]
    actorEngineCull_0059ea1f:
        MOV dword ptr [edx + 0x34], edi
    actorEngineCull_0059ea22:
        MOV edi, dword ptr [eax + 0x68]
    actorEngineCull_0059ea25:
        MOV dword ptr [edx + 0x38], edi
    actorEngineCull_0059ea28:
        CALL actorGeometryBody
    actorEngineCull_0059ea2d:
        MOV ecx, dword ptr [esp + 0xc]
    actorEngineCull_0059ea31:
        MOV eax, dword ptr [ecx + 4]
    actorEngineCull_0059ea34:
        ADD ebx, 0x48
    actorEngineCull_0059ea37:
        INC ebp
    actorEngineCull_0059ea38:
        CMP ebp, eax
    actorEngineCull_0059ea3a:
        JL actorEngineCull_0059e9a1
    actorEngineCull_0059ea40:
        MOV ebp, dword ptr [esp]
    actorEngineCull_0059ea43:
        MOV edi, dword ptr [esp + 0xc]
    actorEngineCull_0059ea47:
        MOV ebx, dword ptr [esp + 4]
    actorEngineCull_0059ea4b:
        MOV esi, dword ptr [esp + 8]
    actorEngineCull_0059ea4f:
        JMP actorEngineCull_0059e888
    actorEngineCull_0059ea54:
        FSTP st(1)
    actorEngineCull_0059ea56:
        JMP actorEngineCull_0059e825
    actorEngineCull_0059ea5b:
        FSTP st(1)
    actorEngineCull_0059ea5d:
        JMP actorEngineCull_0059e825
    actorEngineCull_0059ea62:
        FSTP st(1)
    actorEngineCull_0059ea64:
        JMP actorEngineCull_0059e825
    }
}
__declspec(naked) void __fastcall actorEnginePrepare(NativeGamePlayerActor*, void*, std::uint32_t) { //0059df60
    __asm {
    actorEnginePrepare_0059df60:
        PUSH edi
    actorEnginePrepare_0059df61:
        PUSH esi
    actorEnginePrepare_0059df62:
        PUSH ebp
    actorEnginePrepare_0059df63:
        SUB esp, 0x34
    actorEnginePrepare_0059df66:
        MOV ebp, ecx
    actorEnginePrepare_0059df68:
        MOVZX eax, byte ptr [ebp + 0xf9]
    actorEnginePrepare_0059df6f:
        TEST eax, eax
    actorEnginePrepare_0059df71:
        JNE actorEnginePrepare_0059df7c
    actorEnginePrepare_0059df73:
        ADD esp, 0x34
    actorEnginePrepare_0059df76:
        POP ebp
    actorEnginePrepare_0059df77:
        POP esi
    actorEnginePrepare_0059df78:
        POP edi
    actorEnginePrepare_0059df79:
        RET 4
    actorEnginePrepare_0059df7c:
        LEA esi, [ebp + 0x28]
    actorEnginePrepare_0059df7f:
        CMP dword ptr [ebp + 0x34], 0
    actorEnginePrepare_0059df83:
        JNE actorEnginePrepare_0059df89
    actorEnginePrepare_0059df85:
        XOR eax, eax
    actorEnginePrepare_0059df87:
        JMP actorEnginePrepare_0059df8c
    actorEnginePrepare_0059df89:
        MOV eax, dword ptr [ebp + 0x30]
    actorEnginePrepare_0059df8c:
        LEA edi, [eax + 0xc]
    actorEnginePrepare_0059df8f:
        XOR edx, edx
    actorEnginePrepare_0059df91:
        PUSH eax
        MOV eax, dword ptr [actorCharacterCameraWords]
        FLD dword ptr [eax + 0]
        POP eax
    actorEnginePrepare_0059df97:
        FSUB dword ptr [eax + 0x30]
    actorEnginePrepare_0059df9a:
        PUSH eax
        MOV eax, dword ptr [actorCharacterCameraWords]
        FLD dword ptr [eax + 4]
        POP eax
    actorEnginePrepare_0059dfa0:
        FXCH st(1)
    actorEnginePrepare_0059dfa2:
        FMUL st(0), st(0)
    actorEnginePrepare_0059dfa4:
        FXCH st(1)
    actorEnginePrepare_0059dfa6:
        FSUB dword ptr [eax + 0x34]
    actorEnginePrepare_0059dfa9:
        FMUL st(0), st(0)
    actorEnginePrepare_0059dfab:
        FADDP st(1), st(0)
    actorEnginePrepare_0059dfad:
        PUSH eax
        MOV eax, dword ptr [actorCharacterCameraWords]
        FLD dword ptr [eax + 8]
        POP eax
    actorEnginePrepare_0059dfb3:
        FSUB dword ptr [eax + 0x38]
    actorEnginePrepare_0059dfb6:
        FMUL st(0), st(0)
    actorEnginePrepare_0059dfb8:
        FADDP st(1), st(0)
    actorEnginePrepare_0059dfba:
        FLD dword ptr [ebp + 0xf0]
    actorEnginePrepare_0059dfc0:
        FMUL st(0), st(0)
    actorEnginePrepare_0059dfc2:
        FCOMP st(1)
    actorEnginePrepare_0059dfc4:
        FNSTSW ax
    actorEnginePrepare_0059dfc6:
        SAHF
    actorEnginePrepare_0059dfc7:
        MOV eax, 1
    actorEnginePrepare_0059dfcc:
        JA actorEnginePrepare_0059dfd0
    actorEnginePrepare_0059dfce:
        MOV eax, edx
    actorEnginePrepare_0059dfd0:
        MOVZX edx, al
    actorEnginePrepare_0059dfd3:
        TEST edx, edx
    actorEnginePrepare_0059dfd5:
        MOV byte ptr [ebp + 0xfa], dl
    actorEnginePrepare_0059dfdb:
        JE actorEnginePrepare_0059e23c
    actorEnginePrepare_0059dfe1:
        FLD dword ptr [edi + 0x24]
    actorEnginePrepare_0059dfe4:
        FLD dword ptr [edi + 0x28]
    actorEnginePrepare_0059dfe7:
        FLD dword ptr [edi + 0x2c]
    actorEnginePrepare_0059dfea:
        FLD dword ptr [edi + 0xc]
    actorEnginePrepare_0059dfed:
        FLD dword ptr [edi + 0x10]
    actorEnginePrepare_0059dff0:
        FXCH st(1)
    actorEnginePrepare_0059dff2:
        FMUL st(0), st(0)
    actorEnginePrepare_0059dff4:
        FXCH st(1)
    actorEnginePrepare_0059dff6:
        FMUL st(0), st(0)
    actorEnginePrepare_0059dff8:
        FLD dword ptr [edi + 0x14]
    actorEnginePrepare_0059dffb:
        FXCH st(1)
    actorEnginePrepare_0059dffd:
        FADDP st(2), st(0)
    actorEnginePrepare_0059dfff:
        FMUL st(0), st(0)
    actorEnginePrepare_0059e001:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e003:
        FSQRT
    actorEnginePrepare_0059e005:
        FMUL dword ptr [ebp + 0xf4]
    actorEnginePrepare_0059e00b:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 8]
        POP eax
    actorEnginePrepare_0059e011:
        FMUL st(0), st(4)
    actorEnginePrepare_0059e013:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 56]
        POP eax
    actorEnginePrepare_0059e019:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 24]
        POP eax
    actorEnginePrepare_0059e01f:
        FMUL st(0), st(4)
    actorEnginePrepare_0059e021:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e023:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 40]
        POP eax
    actorEnginePrepare_0059e029:
        FMUL st(0), st(3)
    actorEnginePrepare_0059e02b:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e02d:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 8]
        POP eax
    actorEnginePrepare_0059e033:
        FMUL st(0), st(2)
    actorEnginePrepare_0059e035:
        FLD st(1)
    actorEnginePrepare_0059e037:
        FADD st(0), st(1)
    actorEnginePrepare_0059e039:
        FST dword ptr [esp + 0x2c]
    actorEnginePrepare_0059e03d:
        FCOMP dword ptr [actorCharacterLiteral_00901534]
    actorEnginePrepare_0059e043:
        FNSTSW ax
    actorEnginePrepare_0059e045:
        SAHF
    actorEnginePrepare_0059e046:
        JA actorEnginePrepare_0059e05e
    actorEnginePrepare_0059e048:
        FSTP st(5)
    actorEnginePrepare_0059e04a:
        FSTP st(0)
    actorEnginePrepare_0059e04c:
        FSTP st(0)
    actorEnginePrepare_0059e04e:
        FSTP st(0)
    actorEnginePrepare_0059e050:
        FSTP st(0)
    actorEnginePrepare_0059e052:
        FSTP st(0)
    actorEnginePrepare_0059e054:
        MOV edi, 0x20fff
    actorEnginePrepare_0059e059:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e05e:
        FXCH st(5)
    actorEnginePrepare_0059e060:
        FST dword ptr [esp + 0x30]
    actorEnginePrepare_0059e064:
        FXCH st(5)
    actorEnginePrepare_0059e066:
        FSUBP st(1), st(0)
    actorEnginePrepare_0059e068:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 12]
        POP eax
    actorEnginePrepare_0059e06e:
        FMULP st(5), st(0)
    actorEnginePrepare_0059e070:
        FXCH st(4)
    actorEnginePrepare_0059e072:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 60]
        POP eax
    actorEnginePrepare_0059e078:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 28]
        POP eax
    actorEnginePrepare_0059e07e:
        FMUL st(0), st(4)
    actorEnginePrepare_0059e080:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e082:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 44]
        POP eax
    actorEnginePrepare_0059e088:
        FMUL st(0), st(3)
    actorEnginePrepare_0059e08a:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e08c:
        FST dword ptr [esp + 0x24]
    actorEnginePrepare_0059e090:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 12]
        POP eax
    actorEnginePrepare_0059e096:
        FMUL st(0), st(2)
    actorEnginePrepare_0059e098:
        FSUB st(1), st(0)
    actorEnginePrepare_0059e09a:
        FSTP dword ptr [esp + 0x28]
    actorEnginePrepare_0059e09e:
        FCOM st(4)
    actorEnginePrepare_0059e0a0:
        FNSTSW ax
    actorEnginePrepare_0059e0a2:
        SAHF
    actorEnginePrepare_0059e0a3:
        FSTP dword ptr [esp + 0x20]
    actorEnginePrepare_0059e0a7:
        FLD dword ptr [esp + 0x30]
    actorEnginePrepare_0059e0ab:
        JAE actorEnginePrepare_0059e0c1
    actorEnginePrepare_0059e0ad:
        FSTP st(0)
    actorEnginePrepare_0059e0af:
        FSTP st(3)
    actorEnginePrepare_0059e0b1:
        FSTP st(2)
    actorEnginePrepare_0059e0b3:
        FSTP st(1)
    actorEnginePrepare_0059e0b5:
        FSTP st(0)
    actorEnginePrepare_0059e0b7:
        MOV edi, 0x10fff
    actorEnginePrepare_0059e0bc:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e0c1:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 0]
        POP eax
    actorEnginePrepare_0059e0c7:
        FMUL st(0), st(1)
    actorEnginePrepare_0059e0c9:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 48]
        POP eax
    actorEnginePrepare_0059e0cf:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 16]
        POP eax
    actorEnginePrepare_0059e0d5:
        FMUL st(0), st(5)
    actorEnginePrepare_0059e0d7:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e0d9:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FLD dword ptr [eax + 32]
        POP eax
    actorEnginePrepare_0059e0df:
        FMUL st(0), st(4)
    actorEnginePrepare_0059e0e1:
        FADDP st(1), st(0)
    actorEnginePrepare_0059e0e3:
        FST dword ptr [esp + 0x1c]
    actorEnginePrepare_0059e0e7:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 0]
        POP eax
    actorEnginePrepare_0059e0ed:
        FMUL st(0), st(3)
    actorEnginePrepare_0059e0ef:
        FADD st(1), st(0)
    actorEnginePrepare_0059e0f1:
        FSTP dword ptr [esp + 0x10]
    actorEnginePrepare_0059e0f5:
        FST dword ptr [esp + 0x14]
    actorEnginePrepare_0059e0f9:
        FLD dword ptr [esp + 0x24]
    actorEnginePrepare_0059e0fd:
        FADD dword ptr [esp + 0x28]
    actorEnginePrepare_0059e101:
        FCHS
    actorEnginePrepare_0059e103:
        FXCH st(1)
    actorEnginePrepare_0059e105:
        FCOMP st(1)
    actorEnginePrepare_0059e107:
        FNSTSW ax
    actorEnginePrepare_0059e109:
        SAHF
    actorEnginePrepare_0059e10a:
        FSTP dword ptr [esp + 0x18]
    actorEnginePrepare_0059e10e:
        JBE actorEnginePrepare_0059e21c
    actorEnginePrepare_0059e114:
        FLD dword ptr [esp + 0x1c]
    actorEnginePrepare_0059e118:
        FSUB dword ptr [esp + 0x10]
    actorEnginePrepare_0059e11c:
        FST dword ptr [esp + 0x1c]
    actorEnginePrepare_0059e120:
        FLD dword ptr [esp + 0x24]
    actorEnginePrepare_0059e124:
        FADD dword ptr [esp + 0x28]
    actorEnginePrepare_0059e128:
        FXCH st(1)
    actorEnginePrepare_0059e12a:
        FCOMP st(1)
    actorEnginePrepare_0059e12c:
        FNSTSW ax
    actorEnginePrepare_0059e12e:
        SAHF
    actorEnginePrepare_0059e12f:
        FSTP dword ptr [esp + 0x10]
    actorEnginePrepare_0059e133:
        JBE actorEnginePrepare_0059e149
    actorEnginePrepare_0059e135:
        FSTP st(0)
    actorEnginePrepare_0059e137:
        FSTP st(3)
    actorEnginePrepare_0059e139:
        FSTP st(2)
    actorEnginePrepare_0059e13b:
        FSTP st(1)
    actorEnginePrepare_0059e13d:
        FSTP st(0)
    actorEnginePrepare_0059e13f:
        MOV edi, 0x2fff
    actorEnginePrepare_0059e144:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e149:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FMUL dword ptr [eax + 4]
        POP eax
    actorEnginePrepare_0059e14f:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FADD dword ptr [eax + 52]
        POP eax
    actorEnginePrepare_0059e155:
        FXCH st(3)
    actorEnginePrepare_0059e157:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FMUL dword ptr [eax + 20]
        POP eax
    actorEnginePrepare_0059e15d:
        FADDP st(3), st(0)
    actorEnginePrepare_0059e15f:
        FXCH st(1)
    actorEnginePrepare_0059e161:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumWords]
        FMUL dword ptr [eax + 36]
        POP eax
    actorEnginePrepare_0059e167:
        FADDP st(2), st(0)
    actorEnginePrepare_0059e169:
        PUSH eax
        MOV eax, dword ptr [actorCharacterFrustumPlaneWords]
        FLD dword ptr [eax + 4]
        POP eax
    actorEnginePrepare_0059e16f:
        FMULP st(1), st(0)
    actorEnginePrepare_0059e171:
        FLD st(1)
    actorEnginePrepare_0059e173:
        FADD st(0), st(1)
    actorEnginePrepare_0059e175:
        FCOM dword ptr [esp + 0x18]
    actorEnginePrepare_0059e179:
        FNSTSW ax
    actorEnginePrepare_0059e17b:
        SAHF
    actorEnginePrepare_0059e17c:
        JBE actorEnginePrepare_0059e20d
    actorEnginePrepare_0059e182:
        FXCH st(1)
    actorEnginePrepare_0059e184:
        FSUBP st(2), st(0)
    actorEnginePrepare_0059e186:
        FXCH st(1)
    actorEnginePrepare_0059e188:
        FCOM dword ptr [esp + 0x10]
    actorEnginePrepare_0059e18c:
        FNSTSW ax
    actorEnginePrepare_0059e18e:
        SAHF
    actorEnginePrepare_0059e18f:
        JA actorEnginePrepare_0059e200
    actorEnginePrepare_0059e191:
        FXCH st(2)
    actorEnginePrepare_0059e193:
        FCOMP dword ptr [actorCharacterLiteral_00901534]
    actorEnginePrepare_0059e199:
        FNSTSW ax
    actorEnginePrepare_0059e19b:
        SAHF
    actorEnginePrepare_0059e19c:
        JBE actorEnginePrepare_0059e1f5
    actorEnginePrepare_0059e19e:
        FLD dword ptr [esp + 0x2c]
    actorEnginePrepare_0059e1a2:
        FCOMP dword ptr [esp + 0x10]
    actorEnginePrepare_0059e1a6:
        FNSTSW ax
    actorEnginePrepare_0059e1a8:
        SAHF
    actorEnginePrepare_0059e1a9:
        JA actorEnginePrepare_0059e578
    actorEnginePrepare_0059e1af:
        FLD dword ptr [esp + 0x28]
    actorEnginePrepare_0059e1b3:
        FSUB dword ptr [esp + 0x24]
    actorEnginePrepare_0059e1b7:
        FST dword ptr [esp + 0x28]
    actorEnginePrepare_0059e1bb:
        FLD dword ptr [esp + 0x1c]
    actorEnginePrepare_0059e1bf:
        FCOMPP
    actorEnginePrepare_0059e1c1:
        FNSTSW ax
    actorEnginePrepare_0059e1c3:
        SAHF
    actorEnginePrepare_0059e1c4:
        JBE actorEnginePrepare_0059e57f
    actorEnginePrepare_0059e1ca:
        FLD dword ptr [esp + 0x14]
    actorEnginePrepare_0059e1ce:
        FCOMP dword ptr [esp + 0x20]
    actorEnginePrepare_0059e1d2:
        FNSTSW ax
    actorEnginePrepare_0059e1d4:
        SAHF
    actorEnginePrepare_0059e1d5:
        JA actorEnginePrepare_0059e586
    actorEnginePrepare_0059e1db:
        FXCH st(1)
    actorEnginePrepare_0059e1dd:
        FCOMP dword ptr [esp + 0x28]
    actorEnginePrepare_0059e1e1:
        FNSTSW ax
    actorEnginePrepare_0059e1e3:
        SAHF
    actorEnginePrepare_0059e1e4:
        JBE actorEnginePrepare_0059e1f7
    actorEnginePrepare_0059e1e6:
        FCOM dword ptr [esp + 0x20]
    actorEnginePrepare_0059e1ea:
        FNSTSW ax
    actorEnginePrepare_0059e1ec:
        SAHF
    actorEnginePrepare_0059e1ed:
        JA actorEnginePrepare_0059e1f7
    actorEnginePrepare_0059e1ef:
        FSTP st(0)
    actorEnginePrepare_0059e1f1:
        XOR edi, edi
    actorEnginePrepare_0059e1f3:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e1f5:
        FSTP st(1)
    actorEnginePrepare_0059e1f7:
        FSTP st(0)
    actorEnginePrepare_0059e1f9:
        MOV edi, 0xfff
    actorEnginePrepare_0059e1fe:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e200:
        FSTP st(0)
    actorEnginePrepare_0059e202:
        FSTP st(1)
    actorEnginePrepare_0059e204:
        FSTP st(0)
    actorEnginePrepare_0059e206:
        MOV edi, 0x4fff
    actorEnginePrepare_0059e20b:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e20d:
        FSTP st(2)
    actorEnginePrepare_0059e20f:
        FSTP st(2)
    actorEnginePrepare_0059e211:
        FSTP st(0)
    actorEnginePrepare_0059e213:
        FSTP st(0)
    actorEnginePrepare_0059e215:
        MOV edi, 0x8fff
    actorEnginePrepare_0059e21a:
        JMP actorEnginePrepare_0059e22b
    actorEnginePrepare_0059e21c:
        FSTP st(0)
    actorEnginePrepare_0059e21e:
        FSTP st(3)
    actorEnginePrepare_0059e220:
        FSTP st(2)
    actorEnginePrepare_0059e222:
        FSTP st(1)
    actorEnginePrepare_0059e224:
        FSTP st(0)
    actorEnginePrepare_0059e226:
        MOV edi, 0x1fff
    actorEnginePrepare_0059e22b:
        TEST edi, 0x1fff000
    actorEnginePrepare_0059e231:
        JE actorEnginePrepare_0059e23c
    actorEnginePrepare_0059e233:
        MOV byte ptr [ebp + 0xfa], 0
    actorEnginePrepare_0059e23a:
        XOR edx, edx
    actorEnginePrepare_0059e23c:
        TEST edx, edx
    actorEnginePrepare_0059e23e:
        JNE actorEnginePrepare_0059e24b
    actorEnginePrepare_0059e240:
        FSTP st(0)
    actorEnginePrepare_0059e242:
        ADD esp, 0x34
    actorEnginePrepare_0059e245:
        POP ebp
    actorEnginePrepare_0059e246:
        POP esi
    actorEnginePrepare_0059e247:
        POP edi
    actorEnginePrepare_0059e248:
        RET 4
    actorEnginePrepare_0059e24b:
        XOR edx, edx
    actorEnginePrepare_0059e24d:
        MOV edi, 1
    actorEnginePrepare_0059e252:
        FCOMP dword ptr [ebp + 0xec]
    actorEnginePrepare_0059e258:
        FNSTSW ax
    actorEnginePrepare_0059e25a:
        SAHF
    actorEnginePrepare_0059e25b:
        JB actorEnginePrepare_0059e25f
    actorEnginePrepare_0059e25d:
        MOV edi, edx
    actorEnginePrepare_0059e25f:
        AND edi, 0xff
    actorEnginePrepare_0059e265:
        CMP dword ptr [ebp + 0x50], 0
    actorEnginePrepare_0059e269:
        JE actorEnginePrepare_0059e27e
    actorEnginePrepare_0059e26b:
        MOVZX eax, byte ptr [ebp + 0xf8]
    actorEnginePrepare_0059e272:
        TEST eax, eax
    actorEnginePrepare_0059e274:
        JNE actorEnginePrepare_0059e27e
    actorEnginePrepare_0059e276:
        TEST edi, edi
    actorEnginePrepare_0059e278:
        JNE actorEnginePrepare_0059e394
    actorEnginePrepare_0059e27e:
        MOV eax, dword ptr [ebp]
    actorEnginePrepare_0059e281:
        MOV ecx, ebp
    actorEnginePrepare_0059e283:
        CALL dword ptr [eax + 0x60]
    actorEnginePrepare_0059e286:
        XOR edx, edx
    actorEnginePrepare_0059e288:
        LEA esi, [ebp + 0x40]
    actorEnginePrepare_0059e28b:
        MOV eax, dword ptr [esi + 4]
    actorEnginePrepare_0059e28e:
        TEST eax, eax
    actorEnginePrepare_0059e290:
        JLE actorEnginePrepare_0059e356
    actorEnginePrepare_0059e296:
        LEA edi, [edx + edx*8]
    actorEnginePrepare_0059e299:
        ADD edi, edi
    actorEnginePrepare_0059e29b:
        ADD edi, edi
    actorEnginePrepare_0059e29d:
        ADD edi, edi
    actorEnginePrepare_0059e29f:
        MOV dword ptr [esp], ebp
    actorEnginePrepare_0059e2a2:
        MOV dword ptr [esp + 8], esi
    actorEnginePrepare_0059e2a6:
        MOV dword ptr [esp + 4], ebx
    actorEnginePrepare_0059e2aa:
        MOV ebx, edx
    actorEnginePrepare_0059e2ac:
        MOV ecx, dword ptr [esp + 8]
    actorEnginePrepare_0059e2b0:
        MOV esi, dword ptr [ecx + 8]
    actorEnginePrepare_0059e2b3:
        LEA ebp, [edi + esi]
    actorEnginePrepare_0059e2b6:
        CMP dword ptr [ebp + 0x1c], 0
    actorEnginePrepare_0059e2ba:
        JE actorEnginePrepare_0059e33f
    actorEnginePrepare_0059e2c0:
        ADD ebp, 8
    actorEnginePrepare_0059e2c3:
        CMP dword ptr [edi + esi + 0x14], 0
    actorEnginePrepare_0059e2c8:
        JNE actorEnginePrepare_0059e2d2
    actorEnginePrepare_0059e2ca:
        XOR eax, eax
    actorEnginePrepare_0059e2cc:
        MOV dword ptr [esp + 0xc], eax
    actorEnginePrepare_0059e2d0:
        JMP actorEnginePrepare_0059e2da
    actorEnginePrepare_0059e2d2:
        MOV eax, dword ptr [edi + esi + 0x10]
    actorEnginePrepare_0059e2d6:
        MOV dword ptr [esp + 0xc], eax
    actorEnginePrepare_0059e2da:
        MOV ecx, ebp
    actorEnginePrepare_0059e2dc:
        CALL actorGeometryInvalidateBody
    actorEnginePrepare_0059e2e1:
        MOV eax, dword ptr [edi + esi + 0x1c]
    actorEnginePrepare_0059e2e5:
        MOV esi, dword ptr [eax + 0x3c]
    actorEnginePrepare_0059e2e8:
        MOV edx, dword ptr [esp + 0xc]
    actorEnginePrepare_0059e2ec:
        MOV dword ptr [edx + 0xc], esi
    actorEnginePrepare_0059e2ef:
        MOV esi, dword ptr [eax + 0x40]
    actorEnginePrepare_0059e2f2:
        MOV ecx, ebp
    actorEnginePrepare_0059e2f4:
        MOV dword ptr [edx + 0x10], esi
    actorEnginePrepare_0059e2f7:
        MOV esi, dword ptr [eax + 0x44]
    actorEnginePrepare_0059e2fa:
        MOV dword ptr [edx + 0x14], esi
    actorEnginePrepare_0059e2fd:
        MOV esi, dword ptr [eax + 0x48]
    actorEnginePrepare_0059e300:
        MOV dword ptr [edx + 0x18], esi
    actorEnginePrepare_0059e303:
        MOV esi, dword ptr [eax + 0x4c]
    actorEnginePrepare_0059e306:
        MOV dword ptr [edx + 0x1c], esi
    actorEnginePrepare_0059e309:
        MOV esi, dword ptr [eax + 0x50]
    actorEnginePrepare_0059e30c:
        MOV dword ptr [edx + 0x20], esi
    actorEnginePrepare_0059e30f:
        MOV esi, dword ptr [eax + 0x54]
    actorEnginePrepare_0059e312:
        MOV dword ptr [edx + 0x24], esi
    actorEnginePrepare_0059e315:
        MOV esi, dword ptr [eax + 0x58]
    actorEnginePrepare_0059e318:
        MOV dword ptr [edx + 0x28], esi
    actorEnginePrepare_0059e31b:
        MOV esi, dword ptr [eax + 0x5c]
    actorEnginePrepare_0059e31e:
        MOV dword ptr [edx + 0x2c], esi
    actorEnginePrepare_0059e321:
        MOV esi, dword ptr [eax + 0x60]
    actorEnginePrepare_0059e324:
        MOV dword ptr [edx + 0x30], esi
    actorEnginePrepare_0059e327:
        MOV esi, dword ptr [eax + 0x64]
    actorEnginePrepare_0059e32a:
        MOV dword ptr [edx + 0x34], esi
    actorEnginePrepare_0059e32d:
        MOV eax, dword ptr [eax + 0x68]
    actorEnginePrepare_0059e330:
        MOV dword ptr [edx + 0x38], eax
    actorEnginePrepare_0059e333:
        CALL actorGeometryBody
    actorEnginePrepare_0059e338:
        MOV eax, dword ptr [esp + 8]
    actorEnginePrepare_0059e33c:
        MOV eax, dword ptr [eax + 4]
    actorEnginePrepare_0059e33f:
        ADD edi, 0x48
    actorEnginePrepare_0059e342:
        INC ebx
    actorEnginePrepare_0059e343:
        CMP ebx, eax
    actorEnginePrepare_0059e345:
        JL actorEnginePrepare_0059e2ac
    actorEnginePrepare_0059e34b:
        MOV ebp, dword ptr [esp]
    actorEnginePrepare_0059e34e:
        MOV esi, dword ptr [esp + 8]
    actorEnginePrepare_0059e352:
        MOV ebx, dword ptr [esp + 4]
    actorEnginePrepare_0059e356:
        MOV ecx, dword ptr [ebp + 0x10]
    actorEnginePrepare_0059e359:
        TEST ecx, ecx
    actorEnginePrepare_0059e35b:
        JE actorEnginePrepare_0059e4f8
    actorEnginePrepare_0059e361:
        XOR edi, edi
    actorEnginePrepare_0059e363:
        CMP dword ptr [ebp + 0x18], 0
    actorEnginePrepare_0059e367:
        JLE actorEnginePrepare_0059e4ec
    actorEnginePrepare_0059e36d:
        MOV dword ptr [esp + 4], ebx
    actorEnginePrepare_0059e371:
        JMP actorEnginePrepare_0059e376
    actorEnginePrepare_0059e373:
        MOV ecx, dword ptr [ebp + 0x10]
    actorEnginePrepare_0059e376:
        MOV ebx, dword ptr [ebp + 0x1c]
    actorEnginePrepare_0059e379:
        MOV eax, dword ptr [ecx]
    actorEnginePrepare_0059e37b:
        MOV edx, dword ptr [ebx + edi*8 + 4]
    actorEnginePrepare_0059e37f:
        ADD edx, 0x3c
    actorEnginePrepare_0059e382:
        PUSH edx
    actorEnginePrepare_0059e383:
        PUSH dword ptr [ebx + edi*8]
    actorEnginePrepare_0059e386:
        CALL dword ptr [eax + 0x24]
    actorEnginePrepare_0059e389:
        INC edi
    actorEnginePrepare_0059e38a:
        CMP edi, dword ptr [ebp + 0x18]
    actorEnginePrepare_0059e38d:
        JL actorEnginePrepare_0059e373
    actorEnginePrepare_0059e38f:
        JMP actorEnginePrepare_0059e4e5
    actorEnginePrepare_0059e394:
        MOV ecx, esi
    actorEnginePrepare_0059e396:
        CALL actorGeometryInvalidateBody
    actorEnginePrepare_0059e39b:
        MOV ecx, dword ptr [ebp + 0x50]
    actorEnginePrepare_0059e39e:
        MOV edx, dword ptr [ebp + 0x54]
    actorEnginePrepare_0059e3a1:
        MOV eax, dword ptr [ecx + 0xa0]
    actorEnginePrepare_0059e3a7:
        TEST eax, eax
    actorEnginePrepare_0059e3a9:
        JE actorEnginePrepare_0059e3b5
    actorEnginePrepare_0059e3ab:
        ADD ecx, 0xc
    actorEnginePrepare_0059e3ae:
        PUSH eax
    actorEnginePrepare_0059e3af:
        PUSH edx
    actorEnginePrepare_0059e3b0:
        CALL EvaluateNativeActorBlend
    actorEnginePrepare_0059e3b5:
        MOV ecx, dword ptr [ebp + 0x60]
    actorEnginePrepare_0059e3b8:
        TEST ecx, ecx
    actorEnginePrepare_0059e3ba:
        JE actorEnginePrepare_0059e3c4
    actorEnginePrepare_0059e3bc:
        MOV eax, dword ptr [ecx]
    actorEnginePrepare_0059e3be:
        PUSH dword ptr [ebp + 0x64]
    actorEnginePrepare_0059e3c1:
        CALL dword ptr [eax + 8]
    actorEnginePrepare_0059e3c4:
        XOR edi, edi
    actorEnginePrepare_0059e3c6:
        CMP dword ptr [ebp + 0x6c], 0
    actorEnginePrepare_0059e3ca:
        JLE actorEnginePrepare_0059e3eb
    actorEnginePrepare_0059e3cc:
        MOV ecx, dword ptr [ebp + 0x50]
    actorEnginePrepare_0059e3cf:
        MOV edx, dword ptr [ebp + 0x70]
    actorEnginePrepare_0059e3d2:
        ADD ecx, 0xc
    actorEnginePrepare_0059e3d5:
        MOV eax, dword ptr [edx + edi*8]
    actorEnginePrepare_0059e3d8:
        ADD eax, 0xc
    actorEnginePrepare_0059e3db:
        PUSH eax
    actorEnginePrepare_0059e3dc:
        PUSH dword ptr [edx + edi*8 + 4]
    actorEnginePrepare_0059e3e0:
        CALL WriteNativeActorBlendMatrix
    actorEnginePrepare_0059e3e5:
        INC edi
    actorEnginePrepare_0059e3e6:
        CMP edi, dword ptr [ebp + 0x6c]
    actorEnginePrepare_0059e3e9:
        JL actorEnginePrepare_0059e3cc
    actorEnginePrepare_0059e3eb:
        MOV ecx, esi
    actorEnginePrepare_0059e3ed:
        CALL actorGeometryBody
    actorEnginePrepare_0059e3f2:
        MOV ecx, dword ptr [ebp + 0x50]
    actorEnginePrepare_0059e3f5:
        ADD ecx, 0xc
    actorEnginePrepare_0059e3f8:
        PUSH esi
    actorEnginePrepare_0059e3f9:
        PUSH dword ptr [ebp + 0x54]
    actorEnginePrepare_0059e3fc:
        CALL ApplyNativeActorPostBlends
    actorEnginePrepare_0059e401:
        MOV eax, dword ptr [ebp]
    actorEnginePrepare_0059e404:
        MOV ecx, ebp
    actorEnginePrepare_0059e406:
        CALL dword ptr [eax + 0x60]
    actorEnginePrepare_0059e409:
        MOV byte ptr [ebp + 0xf8], 1
    actorEnginePrepare_0059e410:
        XOR edx, edx
    actorEnginePrepare_0059e412:
        LEA esi, [ebp + 0x40]
    actorEnginePrepare_0059e415:
        MOV eax, dword ptr [esi + 4]
    actorEnginePrepare_0059e418:
        TEST eax, eax
    actorEnginePrepare_0059e41a:
        JLE actorEnginePrepare_0059e356
    actorEnginePrepare_0059e420:
        LEA edi, [edx + edx*8]
    actorEnginePrepare_0059e423:
        ADD edi, edi
    actorEnginePrepare_0059e425:
        ADD edi, edi
    actorEnginePrepare_0059e427:
        ADD edi, edi
    actorEnginePrepare_0059e429:
        MOV dword ptr [esp], ebp
    actorEnginePrepare_0059e42c:
        MOV dword ptr [esp + 8], esi
    actorEnginePrepare_0059e430:
        MOV dword ptr [esp + 4], ebx
    actorEnginePrepare_0059e434:
        MOV ebx, edx
    actorEnginePrepare_0059e436:
        MOV ecx, dword ptr [esp + 8]
    actorEnginePrepare_0059e43a:
        MOV esi, dword ptr [ecx + 8]
    actorEnginePrepare_0059e43d:
        LEA ebp, [edi + esi]
    actorEnginePrepare_0059e440:
        CMP dword ptr [ebp + 0x1c], 0
    actorEnginePrepare_0059e444:
        JE actorEnginePrepare_0059e4c9
    actorEnginePrepare_0059e44a:
        ADD ebp, 8
    actorEnginePrepare_0059e44d:
        CMP dword ptr [edi + esi + 0x14], 0
    actorEnginePrepare_0059e452:
        JNE actorEnginePrepare_0059e45c
    actorEnginePrepare_0059e454:
        XOR eax, eax
    actorEnginePrepare_0059e456:
        MOV dword ptr [esp + 0xc], eax
    actorEnginePrepare_0059e45a:
        JMP actorEnginePrepare_0059e464
    actorEnginePrepare_0059e45c:
        MOV eax, dword ptr [edi + esi + 0x10]
    actorEnginePrepare_0059e460:
        MOV dword ptr [esp + 0xc], eax
    actorEnginePrepare_0059e464:
        MOV ecx, ebp
    actorEnginePrepare_0059e466:
        CALL actorGeometryInvalidateBody
    actorEnginePrepare_0059e46b:
        MOV eax, dword ptr [edi + esi + 0x1c]
    actorEnginePrepare_0059e46f:
        MOV esi, dword ptr [eax + 0x3c]
    actorEnginePrepare_0059e472:
        MOV edx, dword ptr [esp + 0xc]
    actorEnginePrepare_0059e476:
        MOV dword ptr [edx + 0xc], esi
    actorEnginePrepare_0059e479:
        MOV esi, dword ptr [eax + 0x40]
    actorEnginePrepare_0059e47c:
        MOV ecx, ebp
    actorEnginePrepare_0059e47e:
        MOV dword ptr [edx + 0x10], esi
    actorEnginePrepare_0059e481:
        MOV esi, dword ptr [eax + 0x44]
    actorEnginePrepare_0059e484:
        MOV dword ptr [edx + 0x14], esi
    actorEnginePrepare_0059e487:
        MOV esi, dword ptr [eax + 0x48]
    actorEnginePrepare_0059e48a:
        MOV dword ptr [edx + 0x18], esi
    actorEnginePrepare_0059e48d:
        MOV esi, dword ptr [eax + 0x4c]
    actorEnginePrepare_0059e490:
        MOV dword ptr [edx + 0x1c], esi
    actorEnginePrepare_0059e493:
        MOV esi, dword ptr [eax + 0x50]
    actorEnginePrepare_0059e496:
        MOV dword ptr [edx + 0x20], esi
    actorEnginePrepare_0059e499:
        MOV esi, dword ptr [eax + 0x54]
    actorEnginePrepare_0059e49c:
        MOV dword ptr [edx + 0x24], esi
    actorEnginePrepare_0059e49f:
        MOV esi, dword ptr [eax + 0x58]
    actorEnginePrepare_0059e4a2:
        MOV dword ptr [edx + 0x28], esi
    actorEnginePrepare_0059e4a5:
        MOV esi, dword ptr [eax + 0x5c]
    actorEnginePrepare_0059e4a8:
        MOV dword ptr [edx + 0x2c], esi
    actorEnginePrepare_0059e4ab:
        MOV esi, dword ptr [eax + 0x60]
    actorEnginePrepare_0059e4ae:
        MOV dword ptr [edx + 0x30], esi
    actorEnginePrepare_0059e4b1:
        MOV esi, dword ptr [eax + 0x64]
    actorEnginePrepare_0059e4b4:
        MOV dword ptr [edx + 0x34], esi
    actorEnginePrepare_0059e4b7:
        MOV eax, dword ptr [eax + 0x68]
    actorEnginePrepare_0059e4ba:
        MOV dword ptr [edx + 0x38], eax
    actorEnginePrepare_0059e4bd:
        CALL actorGeometryBody
    actorEnginePrepare_0059e4c2:
        MOV eax, dword ptr [esp + 8]
    actorEnginePrepare_0059e4c6:
        MOV eax, dword ptr [eax + 4]
    actorEnginePrepare_0059e4c9:
        ADD edi, 0x48
    actorEnginePrepare_0059e4cc:
        INC ebx
    actorEnginePrepare_0059e4cd:
        CMP ebx, eax
    actorEnginePrepare_0059e4cf:
        JL actorEnginePrepare_0059e436
    actorEnginePrepare_0059e4d5:
        MOV ebp, dword ptr [esp]
    actorEnginePrepare_0059e4d8:
        MOV esi, dword ptr [esp + 8]
    actorEnginePrepare_0059e4dc:
        MOV ebx, dword ptr [esp + 4]
    actorEnginePrepare_0059e4e0:
        JMP actorEnginePrepare_0059e356
    actorEnginePrepare_0059e4e5:
        MOV ebx, dword ptr [esp + 4]
    actorEnginePrepare_0059e4e9:
        MOV ecx, dword ptr [ebp + 0x10]
    actorEnginePrepare_0059e4ec:
        MOV edx, dword ptr [ecx]
    actorEnginePrepare_0059e4ee:
        LEA eax, [ebp + 0x78]
    actorEnginePrepare_0059e4f1:
        PUSH eax
    actorEnginePrepare_0059e4f2:
        CALL dword ptr [edx + 0x2c]
    actorEnginePrepare_0059e4f5:
        MOV eax, dword ptr [esi + 4]
    actorEnginePrepare_0059e4f8:
        XOR edi, edi
    actorEnginePrepare_0059e4fa:
        TEST eax, eax
    actorEnginePrepare_0059e4fc:
        JLE actorEnginePrepare_0059e242
    actorEnginePrepare_0059e502:
        ADD ebp, 0x78
    actorEnginePrepare_0059e505:
        MOV dword ptr [esp + 4], ebx
    actorEnginePrepare_0059e509:
        LEA edx, [edi + edi*8]
    actorEnginePrepare_0059e50c:
        MOV ebx, dword ptr [esi + 8]
    actorEnginePrepare_0059e50f:
        MOV ecx, dword ptr [ebx + edx*8 + 4]
    actorEnginePrepare_0059e513:
        TEST ecx, ecx
    actorEnginePrepare_0059e515:
        JE actorEnginePrepare_0059e56a
    actorEnginePrepare_0059e517:
        XOR eax, eax
    actorEnginePrepare_0059e519:
        CMP dword ptr [ebx + edx*8 + 0x24], 0
    actorEnginePrepare_0059e51e:
        JLE actorEnginePrepare_0059e561
    actorEnginePrepare_0059e520:
        MOV dword ptr [esp], ebp
    actorEnginePrepare_0059e523:
        MOV ebp, eax
    actorEnginePrepare_0059e525:
        MOV dword ptr [esp + 0xc], edi
    actorEnginePrepare_0059e529:
        MOV dword ptr [esp + 8], esi
    actorEnginePrepare_0059e52d:
        MOV esi, edx
    actorEnginePrepare_0059e52f:
        JMP actorEnginePrepare_0059e535
    actorEnginePrepare_0059e531:
        MOV ecx, dword ptr [ebx + esi*8 + 4]
    actorEnginePrepare_0059e535:
        MOV edx, dword ptr [ebx + esi*8 + 0x28]
    actorEnginePrepare_0059e539:
        MOV eax, dword ptr [ecx]
    actorEnginePrepare_0059e53b:
        MOV edi, dword ptr [edx + ebp*8 + 4]
    actorEnginePrepare_0059e53f:
        ADD edi, 0x3c
    actorEnginePrepare_0059e542:
        PUSH edi
    actorEnginePrepare_0059e543:
        PUSH dword ptr [edx + ebp*8]
    actorEnginePrepare_0059e546:
        CALL dword ptr [eax + 0x24]
    actorEnginePrepare_0059e549:
        INC ebp
    actorEnginePrepare_0059e54a:
        CMP ebp, dword ptr [ebx + esi*8 + 0x24]
    actorEnginePrepare_0059e54e:
        JL actorEnginePrepare_0059e531
    actorEnginePrepare_0059e550:
        MOV edx, esi
    actorEnginePrepare_0059e552:
        MOV ebp, dword ptr [esp]
    actorEnginePrepare_0059e555:
        MOV edi, dword ptr [esp + 0xc]
    actorEnginePrepare_0059e559:
        MOV esi, dword ptr [esp + 8]
    actorEnginePrepare_0059e55d:
        MOV ecx, dword ptr [ebx + edx*8 + 4]
    actorEnginePrepare_0059e561:
        MOV eax, dword ptr [ecx]
    actorEnginePrepare_0059e563:
        PUSH ebp
    actorEnginePrepare_0059e564:
        CALL dword ptr [eax + 0x2c]
    actorEnginePrepare_0059e567:
        MOV eax, dword ptr [esi + 4]
    actorEnginePrepare_0059e56a:
        INC edi
    actorEnginePrepare_0059e56b:
        CMP edi, eax
    actorEnginePrepare_0059e56d:
        JL actorEnginePrepare_0059e509
    actorEnginePrepare_0059e56f:
        MOV ebx, dword ptr [esp + 4]
    actorEnginePrepare_0059e573:
        JMP actorEnginePrepare_0059e242
    actorEnginePrepare_0059e578:
        FSTP st(1)
    actorEnginePrepare_0059e57a:
        JMP actorEnginePrepare_0059e1f7
    actorEnginePrepare_0059e57f:
        FSTP st(1)
    actorEnginePrepare_0059e581:
        JMP actorEnginePrepare_0059e1f7
    actorEnginePrepare_0059e586:
        FSTP st(1)
    actorEnginePrepare_0059e588:
        JMP actorEnginePrepare_0059e1f7
    }
}
// END CHARACTER SOURCE KERNELS
NativeActorEngineCharacter& actorEngineStorage(NativeGamePlayerActor* value) noexcept {
    return *reinterpret_cast<NativeActorEngineCharacter*>(value); // actual character prefix
}
std::uint32_t __fastcall actorEngineCullingStatus(NativeGamePlayerActor* value, void*) {
    return actorEngineStorage(value).flagFA; //0059da3c RET0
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
    appendStateRecord(table.entries[index]->handlers, handler, 8); //no synthesized null skip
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
    std::memcpy(&node->local, transform, 0x30);
    tree.invalidated = -1; //00703ea0
}
void __fastcall actorEnginePosition(NativeGamePlayerActor* value, void*, const NativeScoreVector* position) {
    auto& tree = actorEngineStorage(value).tree;
    auto* node = tree.count ? tree.nodes : nullptr;
    std::memcpy(reinterpret_cast<std::uint8_t*>(node) + 0x30, position, 0x0c); //0059cbcc, no null skip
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
        auto* entry = table.entries + at; //captured before global heap callback
        if (entry->allocation) lrc_score_host::releaseAnyMemory(entry->allocation);
        entry->allocation = nullptr;
        entry->word04 = entry->word08 = 0;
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
    if (graph.postBlendAllocation) lrc_score_host::scoreAllocator->methods->release(
        lrc_score_host::scoreAllocator, graph.postBlendAllocation);
    graph.postBlendAllocation = nullptr;
    graph.postBlendAllocationSize = 0;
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
//005a7c8c preserves the getFloat x87 return below its duration clamp and
//reversal calculation. Its fourth stack argument is intentionally unused.
const float actorFifoZero=0.0f; //00901648
const float actorFifoOne=1.0f; //0090164c
const double actorFifoDoubleZero=0.0; //00901588
__declspec(naked) void __fastcall actorFifoBody(NativeActorAnimationNode*, void*,
    NativeActorAnimationState*, NativeActorAnimationNode*, float, float) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0xfffffff8
        PUSH EDI
        PUSH ESI
        PUSH EBX
        PUSH ESI
        MOV EDI,ECX
        MOV ESI,dword ptr [EBP + 0x8]
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        PUSH dword ptr [EDI + 0xc]
        CALL dword ptr [EAX + 0x28]
        MOV EBX,EAX
        MOV EDX,dword ptr [ESI]
        MOV ECX,ESI
        PUSH dword ptr [EDI + 0x10]
        CALL dword ptr [EDX + 0x8]
        FLD dword ptr [actorFifoZero]
        MOV EDX,dword ptr [EBX + 0x14]
        FLD dword ptr [EBP + 0x10]
        FCOM
        FNSTSW AX
        SAHF
        JC actor_fifo_005a7cc6
        FST st(1)
    actor_fifo_005a7cc6:
        FSTP st(0)
        TEST EDX,EDX
        JZ actor_fifo_005a7d62
        CMP EDX,0x1
        JNZ actor_fifo_005a7d25
        MOV EDX,dword ptr [EBP + 0xc]
        CMP EDX,dword ptr [EBX]
        JZ actor_fifo_005a7dd5
        FCOM double ptr [actorFifoDoubleZero]
        FNSTSW AX
        SAHF
        JBE actor_fifo_005a7d00
        MOV EDX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBX + 0x4],EDX
        FSTP dword ptr [EBX + 0xc]
        FSTP dword ptr [EBX + 0x18]
        MOV dword ptr [EBX + 0x14],0x2
        JMP actor_fifo_005a7d10
    actor_fifo_005a7d00:
        FSTP st(1)
        FSTP st(0)
        MOV EDX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBX],EDX
        MOV dword ptr [EBX + 0x14],0x1
    actor_fifo_005a7d10:
        MOV ECX,dword ptr [EBP + 0xc]
        MOV EAX,dword ptr [ECX]
        PUSH 0x1
        PUSH ESI
        CALL dword ptr [EAX + 0x3c]
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    actor_fifo_005a7d25:
        CMP EDX,0x2
        JZ actor_fifo_005a7d38
        FSTP st(1)
        FSTP st(0)
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    actor_fifo_005a7d38:
        MOV ECX,dword ptr [EBX + 0x4]
        MOV EDX,dword ptr [EBP + 0xc]
        CMP ECX,EDX
        JZ actor_fifo_005a7de3
        MOV EDX,dword ptr [EBP + 0xc]
        CMP EDX,dword ptr [EBX]
        JZ actor_fifo_005a7d7c
        FSTP st(1)
        MOV EDX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBX + 0x8],EDX
        FSTP dword ptr [EBX + 0x10]
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    actor_fifo_005a7d62:
        FSTP st(1)
        FSTP st(0)
        MOV EDX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBX],EDX
        MOV dword ptr [EBX + 0x14],0x1
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    actor_fifo_005a7d7c:
        FCOM double ptr [actorFifoDoubleZero]
        FNSTSW AX
        SAHF
        JBE actor_fifo_005a7dad
        FLD dword ptr [EBX + 0x18]
        FSUBR st(0), st(2)
        MOV EDX,dword ptr [EBP + 0xc]
        FDIV dword ptr [EBX + 0xc]
        FSUBR dword ptr [actorFifoOne]
        MOV dword ptr [EBX],ECX
        MOV dword ptr [EBX + 0x4],EDX
        FXCH
        FST dword ptr [EBX + 0xc]
        FCHS
        FMULP st(1), st(0)
        FADDP st(1), st(0)
        FSTP dword ptr [EBX + 0x18]
        JMP actor_fifo_005a7dc4
    actor_fifo_005a7dad:
        FSTP st(1)
        FSTP st(0)
        MOV EDX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBX],EDX
        MOV dword ptr [EBX + 0x4],0x0
        MOV dword ptr [EBX + 0x14],0x1
    actor_fifo_005a7dc4:
        MOV dword ptr [EBX + 0x8],0x0
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    actor_fifo_005a7dd5:
        FSTP st(1)
        FSTP st(0)
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    actor_fifo_005a7de3:
        FSTP st(1)
        FSTP st(0)
        POP ECX
        POP EBX
        POP ESI
        POP EDI
        MOV ESP,EBP
        POP EBP
        RET 0x10
    }
}
//0059cc00 is transcribed below as an x86 body to retain its x87 live stack,
//FSINCOS, argument offsets, and explicit float stores through all three rotations.
// Native0059cc00, literal instruction transcription; source calls only.
const float actorPoseOne = 1.0f; //00901528
const float actorPoseZero = 0.0f; //0090152c
__declspec(naked) void __fastcall actorInvalidateTree(NativeActorGeometryTree*, void*) {
    __asm {
        mov dword ptr [ecx + 0x10], -1
        ret
    }
}
__declspec(naked) void __fastcall actorEngineAngles(NativeGamePlayerActor*, void*, float, float, float) {
    __asm {
        PUSH EDI
        PUSH ESI
        SUB ESP,0x11c
        FLD dword ptr [ESP + 0x128]
        LEA ESI,[ECX + 0x28]
        CMP dword ptr [ECX + 0x34],0x0
        JNZ actor_angles_0059cc1c
        XOR ECX,ECX
        JMP actor_angles_0059cc1f
    actor_angles_0059cc1c:
        MOV ECX,dword ptr [ECX + 0x30]
    actor_angles_0059cc1f:
        LEA EDX,[ECX + 0xc]
        MOV EAX,dword ptr [ECX + 0x30]
        MOV dword ptr [ESP + 0x110],EAX
        MOV EDI,dword ptr [ECX + 0x34]
        MOV dword ptr [ESP + 0x114],EDI
        MOV EAX,dword ptr [ECX + 0x38]
        MOV dword ptr [ESP + 0x118],EAX
        XOR EAX,EAX
        MOV dword ptr [EDX],EAX
        MOV dword ptr [EDX + 0x4],EAX
        MOV dword ptr [EDX + 0x8],EAX
        MOV dword ptr [EDX + 0xc],EAX
        MOV dword ptr [EDX + 0x10],EAX
        MOV dword ptr [EDX + 0x14],EAX
        MOV dword ptr [EDX + 0x18],EAX
        MOV dword ptr [EDX + 0x1c],EAX
        MOV dword ptr [EDX + 0x20],EAX
        MOV dword ptr [EDX + 0x24],EAX
        MOV dword ptr [EDX + 0x28],EAX
        MOV dword ptr [EDX + 0x2c],EAX
        MOV EAX,0x3f800000
        XOR EDI,EDI
        MOV dword ptr [EDX + 0x20],EAX
        MOV dword ptr [EDX + 0x10],EAX
        MOV dword ptr [EDX],EAX
        MOV dword ptr [ESP + 0xe0],EDI
        MOV dword ptr [ESP + 0xe4],EDI
        MOV dword ptr [ESP + 0xe8],EDI
        MOV dword ptr [ESP + 0xec],EDI
        MOV dword ptr [ESP + 0xf0],EDI
        MOV dword ptr [ESP + 0xf4],EDI
        MOV dword ptr [ESP + 0xf8],EDI
        MOV dword ptr [ESP + 0xfc],EDI
        MOV dword ptr [ESP + 0x100],EDI
        MOV dword ptr [ESP + 0x104],EDI
        MOV dword ptr [ESP + 0x108],EDI
        MOV dword ptr [ESP + 0x10c],EDI
        MOV EDI,0x3f800000
        FLD dword ptr [actorPoseOne]
        FLD dword ptr [actorPoseOne]
        MOV dword ptr [ESP + 0xe0],EDI
        FXCH st(2)
        FCOM dword ptr [actorPoseZero]
        FNSTSW AX
        SAHF
        JZ actor_angles_0059d4ad
        FSTP st(2)
        FSTP st(0)
        FSINCOS
        FXCH
        FST dword ptr [ESP + 0x18]
        FLD st(1)
        FXCH st(2)
        FST dword ptr [ESP + 0x100]
        FST dword ptr [ESP + 0xf0]
        FXCH
        FST dword ptr [ESP + 0xfc]
        FCHS
        FST dword ptr [ESP + 0x28]
        FSTP dword ptr [ESP + 0xf4]
    actor_angles_0059cd25:
        FXCH
        FST dword ptr [ESP + 0x30]
        XOR EAX,EAX
        FLD dword ptr [EDX]
        FLD dword ptr [EDX + 0xc]
        FLD dword ptr [EDX + 0x18]
        FLD st(1)
        FLD st(1)
        FLD dword ptr [actorPoseOne]
        FMUL st(0), st(5)
        FXCH st(4)
        FMUL st(6), st(0)
        FXCH st(2)
        FMUL dword ptr [ESP + 0xe4]
        FADDP st(4), st(0)
        FLD dword ptr [ESP + 0xe8]
        FMUL st(1), st(0)
        FXCH
        FADDP st(4), st(0)
        FXCH st(3)
        FSTP dword ptr [ESP + 0xc]
        FLD st(3)
        FLD dword ptr [ESP + 0xec]
        FMUL st(1), st(0)
        FXCH st(6)
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 0x28]
        FMUL st(0), st(3)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x14]
        FLD st(3)
        FMUL dword ptr [ESP + 0xf8]
        FLD dword ptr [ESP + 0x18]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FLD st(6)
        FMUL st(0), st(3)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x4]
        FXCH st(3)
        FMUL dword ptr [ESP + 0x104]
        FADD dword ptr [EDX + 0x24]
        FXCH st(3)
        FMUL dword ptr [ESP + 0x108]
        FADDP st(3), st(0)
        FMUL dword ptr [ESP + 0x10c]
        FADDP st(2), st(0)
        FXCH
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [actorPoseOne]
        FLD dword ptr [EDX + 0x4]
        FMUL st(1), st(0)
        FLD dword ptr [EDX + 0x10]
        FLD st(0)
        FMUL dword ptr [ESP + 0xe4]
        FADDP st(3), st(0)
        FLD dword ptr [EDX + 0x1c]
        FLD st(0)
        FMUL st(0), st(5)
        FADDP st(4), st(0)
        FXCH st(3)
        FSTP dword ptr [ESP + 0x10]
        FLD st(1)
        FMUL st(0), st(5)
        FLD dword ptr [ESP + 0x30]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 0x28]
        FMUL st(0), st(4)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x1c]
        FLD st(1)
        FMUL dword ptr [ESP + 0xf8]
        FLD dword ptr [ESP + 0x18]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FLD st(6)
        FMUL st(0), st(4)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x104]
        FMUL st(2), st(0)
        FXCH st(2)
        FADD dword ptr [EDX + 0x28]
        FXCH
        FMUL dword ptr [ESP + 0x108]
        FADDP st(1), st(0)
        FXCH st(2)
        FMUL dword ptr [ESP + 0x10c]
        FADDP st(2), st(0)
        FXCH
        FSTP dword ptr [ESP + 0x2c]
        FLD dword ptr [EDX + 0x8]
        FLD dword ptr [actorPoseOne]
        FMUL st(0), st(1)
        FXCH
        FMUL st(4), st(0)
        FLD dword ptr [EDX + 0x14]
        FLD dword ptr [ESP + 0xe4]
        FMUL st(0), st(1)
        FADDP st(3), st(0)
        FLD dword ptr [EDX + 0x20]
        FMUL st(5), st(0)
        FXCH st(5)
        FADDP st(3), st(0)
        FXCH st(2)
        FSTP dword ptr [ESP + 0x24]
        FXCH st(3)
        FMUL st(5), st(0)
        FLD dword ptr [ESP + 0x30]
        FMUL st(0), st(2)
        FADDP st(5), st(0)
        FLD dword ptr [ESP + 0x28]
        FMUL st(0), st(1)
        FADDP st(5), st(0)
        FLD dword ptr [ESP + 0xf8]
        FMUL st(0), st(4)
        FXCH st(3)
        FMULP st(4), st(0)
        FLD dword ptr [ESP + 0x18]
        FMUL st(0), st(2)
        FADDP st(3), st(0)
        FXCH st(5)
        FADDP st(2), st(0)
        FXCH st(2)
        FADD dword ptr [EDX + 0x2c]
        FXCH st(2)
        FMUL dword ptr [ESP + 0x108]
        FADDP st(2), st(0)
        FXCH st(3)
        FMUL dword ptr [ESP + 0x10c]
        FADDP st(1), st(0)
        MOV dword ptr [ESP + 0x80],EAX
        MOV dword ptr [ESP + 0x84],EAX
        MOV dword ptr [ESP + 0x88],EAX
        MOV dword ptr [ESP + 0x8c],EAX
        MOV dword ptr [ESP + 0x90],EAX
        MOV dword ptr [ESP + 0x94],EAX
        MOV dword ptr [ESP + 0x98],EAX
        MOV dword ptr [ESP + 0x9c],EAX
        MOV dword ptr [ESP + 0xa0],EAX
        MOV dword ptr [ESP + 0xa4],EAX
        MOV dword ptr [ESP + 0xa8],EAX
        MOV dword ptr [ESP + 0xac],EAX
        FLD dword ptr [ESP + 0x34]
        MOV EDI,0x3f800000
        FLD dword ptr [actorPoseOne]
        MOV dword ptr [ESP + 0x90],EDI
        FLD dword ptr [actorPoseOne]
        FLD dword ptr [ESP + 0x12c]
        FCOMP dword ptr [actorPoseZero]
        FNSTSW AX
        SAHF
        JZ actor_angles_0059d484
        FSTP st(1)
        FSTP st(0)
        FLD dword ptr [ESP + 0x12c]
        FSINCOS
        FXCH
        FST dword ptr [ESP + 0x30]
        FLD st(1)
        FXCH st(2)
        FST dword ptr [ESP + 0x80]
        FST dword ptr [ESP + 0xa0]
        FXCH
        FST dword ptr [ESP + 0x88]
        FCHS
        FST dword ptr [ESP + 0x28]
        FSTP dword ptr [ESP + 0x98]
    actor_angles_0059cf79:
        FXCH
        FST dword ptr [ESP + 0x38]
        XOR EAX,EAX
        FXCH
        FST dword ptr [ESP + 0x3c]
        FXCH st(5)
        FSTP dword ptr [ESP + 0x40]
        FXCH st(3)
        FSTP dword ptr [ESP + 0x44]
        FXCH
        FSTP dword ptr [ESP + 0x48]
        FLD dword ptr [ESP + 0x4]
        FLD st(0)
        FMUL dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x14]
        FLD st(0)
        FMUL dword ptr [ESP + 0x84]
        FADDP st(2), st(0)
        FLD dword ptr [ESP + 0xc]
        FLD st(0)
        FMULP st(7), st(0)
        FXCH st(6)
        FADDP st(2), st(0)
        FXCH
        FSTP dword ptr [ESP]
        FLD st(1)
        FLD st(1)
        FXCH
        FMUL dword ptr [ESP + 0x94]
        FXCH
        FMUL dword ptr [actorPoseOne]
        FADDP st(1), st(0)
        FLD st(5)
        FLD dword ptr [ESP + 0x8c]
        FMUL st(1), st(0)
        FXCH
        FADDP st(2), st(0)
        FXCH
        FSTP dword ptr [ESP + 0x8]
        FLD st(2)
        FMULP st(5), st(0)
        FLD st(1)
        FMUL dword ptr [ESP + 0x9c]
        FADDP st(5), st(0)
        FLD st(5)
        FLD dword ptr [ESP + 0x28]
        FMUL st(1), st(0)
        FXCH
        FADDP st(6), st(0)
        FXCH st(5)
        FSTP dword ptr [ESP + 0x18]
        FXCH st(2)
        FMUL dword ptr [ESP + 0xac]
        FADDP st(3), st(0)
        FMUL dword ptr [ESP + 0xa8]
        FADDP st(2), st(0)
        FXCH st(3)
        FMUL dword ptr [ESP + 0xa4]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x20]
        FLD st(0)
        FMUL dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x1c]
        FLD st(0)
        FLD st(1)
        FXCH
        FMUL dword ptr [ESP + 0x84]
        FADDP st(3), st(0)
        FLD dword ptr [ESP + 0x10]
        FLD st(0)
        FMUL dword ptr [ESP + 0x3c]
        FADDP st(4), st(0)
        FXCH st(3)
        FSTP dword ptr [ESP + 0x4]
        FLD st(3)
        FMUL dword ptr [ESP + 0x94]
        FLD dword ptr [actorPoseOne]
        FMUL st(2), st(0)
        FXCH st(2)
        FADDP st(1), st(0)
        FLD st(3)
        FMULP st(7), st(0)
        FADDP st(6), st(0)
        FLD st(3)
        FXCH st(6)
        FSTP dword ptr [ESP + 0xc]
        FLD st(1)
        FXCH st(6)
        FMUL dword ptr [ESP + 0x38]
        FLD dword ptr [ESP + 0x9c]
        FMUL st(7), st(0)
        FXCH st(7)
        FADDP st(1), st(0)
        FLD st(3)
        FMUL st(0), st(6)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x14]
        FXCH st(3)
        FMUL dword ptr [ESP + 0xac]
        FLD dword ptr [ESP + 0x2c]
        FADDP st(1), st(0)
        FXCH
        FMUL dword ptr [ESP + 0xa8]
        FADDP st(1), st(0)
        FXCH
        FMUL dword ptr [ESP + 0xa4]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x2c]
        FLD dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x40]
        FMUL st(1), st(0)
        FLD dword ptr [ESP + 0x84]
        FLD dword ptr [ESP + 0x44]
        FMUL st(1), st(0)
        FXCH
        FADDP st(3), st(0)
        FMUL st(3), st(0)
        FLD dword ptr [ESP + 0x24]
        FXCH
        FMUL st(6), st(0)
        FXCH
        FMUL st(5), st(0)
        FLD dword ptr [ESP + 0x3c]
        FMUL st(0), st(1)
        FADDP st(4), st(0)
        FXCH st(3)
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x94]
        FMUL st(0), st(2)
        FADDP st(4), st(0)
        FLD dword ptr [ESP + 0x8c]
        FMUL st(0), st(3)
        FADDP st(4), st(0)
        FLD dword ptr [ESP + 0x38]
        FMUL st(0), st(2)
        FADDP st(6), st(0)
        FXCH st(4)
        FADDP st(5), st(0)
        FMUL dword ptr [ESP + 0xac]
        FLD dword ptr [ESP + 0x48]
        FADDP st(1), st(0)
        FXCH st(3)
        FMUL dword ptr [ESP + 0xa8]
        FADDP st(3), st(0)
        FMUL dword ptr [ESP + 0xa4]
        FADDP st(2), st(0)
        MOV dword ptr [ESP + 0xb0],EAX
        MOV dword ptr [ESP + 0xb4],EAX
        MOV dword ptr [ESP + 0xb8],EAX
        MOV dword ptr [ESP + 0xbc],EAX
        MOV dword ptr [ESP + 0xc0],EAX
        MOV dword ptr [ESP + 0xc4],EAX
        MOV dword ptr [ESP + 0xc8],EAX
        MOV dword ptr [ESP + 0xcc],EAX
        MOV dword ptr [ESP + 0xd0],EAX
        MOV dword ptr [ESP + 0xd4],EAX
        MOV dword ptr [ESP + 0xd8],EAX
        MOV dword ptr [ESP + 0xdc],EAX
        FLD dword ptr [ESP + 0x34]
        MOV EDI,0x3f800000
        MOV dword ptr [ESP + 0xd0],EDI
        FLD dword ptr [actorPoseOne]
        FLD dword ptr [actorPoseOne]
        FLD dword ptr [ESP + 0x130]
        FCOMP dword ptr [actorPoseZero]
        FNSTSW AX
        SAHF
        JZ actor_angles_0059d459
        FSTP st(1)
        FSTP st(0)
        FLD dword ptr [ESP + 0x130]
        FSINCOS
        FXCH
        FST dword ptr [ESP + 0x20]
        FLD st(1)
        FXCH st(2)
        FST dword ptr [ESP + 0xc0]
        FST dword ptr [ESP + 0xb0]
        FXCH
        FST dword ptr [ESP + 0xbc]
        FCHS
        FST dword ptr [ESP + 0x24]
        FSTP dword ptr [ESP + 0xb4]
    actor_angles_0059d208:
        FXCH
        FST dword ptr [ESP + 0x44]
        FXCH
        FST dword ptr [ESP + 0x40]
        FXCH st(5)
        FSTP dword ptr [ESP + 0x38]
        FXCH st(2)
        FSTP dword ptr [ESP + 0x4c]
        FXCH st(2)
        FSTP dword ptr [ESP + 0x48]
        FLD dword ptr [ESP + 0x18]
        FLD st(0)
        FMUL dword ptr [ESP + 0xb8]
        FLD dword ptr [ESP + 0x8]
        FLD st(0)
        FMUL dword ptr [ESP + 0x24]
        FADDP st(2), st(0)
        FLD dword ptr [ESP]
        FLD st(0)
        FMUL st(0), st(5)
        FADDP st(3), st(0)
        FLD st(1)
        FMULP st(7), st(0)
        FXCH st(2)
        FSTP dword ptr [ESP + 0x50]
        FLD st(2)
        FLD st(2)
        FXCH
        FMUL dword ptr [ESP + 0xc4]
        FADDP st(7), st(0)
        FLD st(2)
        FXCH
        FMUL dword ptr [ESP + 0x20]
        FADDP st(7), st(0)
        FLD st(1)
        FXCH st(7)
        FSTP dword ptr [ESP + 0x5c]
        FLD st(3)
        MOV EAX,dword ptr [ESP + 0x50]
        FMUL dword ptr [actorPoseOne]
        FXCH st(7)
        FMUL dword ptr [ESP + 0xcc]
        FADDP st(7), st(0)
        FLD dword ptr [ESP + 0xc8]
        FMUL st(1), st(0)
        FXCH
        FADDP st(7), st(0)
        FXCH st(6)
        FSTP dword ptr [ESP + 0x68]
        FLD dword ptr [ESP + 0xdc]
        FMUL st(3), st(0)
        FXCH st(3)
        FADDP st(5), st(0)
        FMUL dword ptr [ESP + 0xd8]
        FADDP st(4), st(0)
        FMUL dword ptr [ESP + 0xd4]
        FADDP st(3), st(0)
        FXCH st(2)
        FSTP dword ptr [ESP + 0x74]
        FLD dword ptr [ESP + 0x14]
        FLD st(0)
        FMUL dword ptr [ESP + 0xb8]
        FLD dword ptr [ESP + 0xc]
        FLD st(0)
        FMUL dword ptr [ESP + 0x24]
        FADDP st(2), st(0)
        FLD dword ptr [ESP + 0x4]
        FLD st(0)
        FMULP st(5), st(0)
        FXCH st(4)
        FADDP st(2), st(0)
        FLD st(0)
        FLD st(1)
        FXCH st(3)
        FSTP dword ptr [ESP + 0x54]
        FLD st(3)
        MOV EDI,dword ptr [ESP + 0x54]
        FMUL dword ptr [ESP + 0xc4]
        FXCH
        FMUL dword ptr [ESP + 0x40]
        FADDP st(1), st(0)
        FLD st(4)
        FMUL dword ptr [ESP + 0x20]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x60]
        FLD st(2)
        FXCH st(3)
        FMUL st(0), st(5)
        FXCH st(3)
        FMUL dword ptr [actorPoseOne]
        FLD dword ptr [ESP + 0xcc]
        FMUL st(3), st(0)
        FXCH st(3)
        FADDP st(1), st(0)
        FLD st(4)
        FMUL st(0), st(7)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x6c]
        FLD dword ptr [ESP + 0x2c]
        FADDP st(3), st(0)
        FMUL dword ptr [ESP + 0xd8]
        FADDP st(2), st(0)
        FXCH st(2)
        FMUL dword ptr [ESP + 0xd4]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x78]
        FLD dword ptr [ESP + 0xb8]
        FLD dword ptr [ESP + 0x38]
        FMUL st(1), st(0)
        FLD dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x4c]
        FMUL st(1), st(0)
        FXCH
        FADDP st(3), st(0)
        FLD dword ptr [ESP + 0x30]
        FXCH
        FMUL st(4), st(0)
        FXCH
        FMUL st(6), st(0)
        FLD dword ptr [ESP + 0x44]
        FMUL st(0), st(1)
        FADDP st(4), st(0)
        FXCH st(3)
        FSTP dword ptr [ESP + 0x58]
        FLD dword ptr [ESP + 0xc4]
        FMUL st(0), st(2)
        FLD dword ptr [ESP + 0x40]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 0x20]
        FMUL st(0), st(4)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x64]
        FLD dword ptr [actorPoseOne]
        FMUL st(0), st(2)
        FADDP st(4), st(0)
        FXCH st(5)
        FADDP st(3), st(0)
        FXCH st(2)
        FSTP dword ptr [ESP + 0x70]
        FXCH st(2)
        FMULP st(1), st(0)
        FLD dword ptr [ESP + 0x48]
        FADDP st(1), st(0)
        FXCH st(2)
        FMUL dword ptr [ESP + 0xd8]
        FADDP st(2), st(0)
        FMUL dword ptr [ESP + 0xd4]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x7c]
        MOV dword ptr [ECX + 0xc],EAX
        MOV dword ptr [ECX + 0x10],EDI
        MOV EAX,dword ptr [ESP + 0x58]
        MOV dword ptr [ECX + 0x14],EAX
        MOV EAX,dword ptr [ESP + 0x5c]
        MOV dword ptr [ECX + 0x18],EAX
        MOV EAX,dword ptr [ESP + 0x60]
        MOV dword ptr [ECX + 0x1c],EAX
        MOV EAX,dword ptr [ESP + 0x64]
        MOV dword ptr [ECX + 0x20],EAX
        MOV EAX,dword ptr [ESP + 0x68]
        MOV dword ptr [ECX + 0x24],EAX
        MOV EAX,dword ptr [ESP + 0x6c]
        MOV dword ptr [ECX + 0x28],EAX
        MOV EAX,dword ptr [ESP + 0x70]
        MOV dword ptr [ECX + 0x2c],EAX
        MOV EAX,dword ptr [ESP + 0x74]
        MOV dword ptr [ECX + 0x30],EAX
        MOV EAX,dword ptr [ESP + 0x78]
        MOV dword ptr [ECX + 0x34],EAX
        MOV EAX,dword ptr [ESP + 0x7c]
        MOV dword ptr [ECX + 0x38],EAX
        MOV ECX,dword ptr [ESP + 0x110]
        MOV dword ptr [EDX + 0x24],ECX
        MOV EAX,dword ptr [ESP + 0x114]
        MOV ECX,ESI
        MOV dword ptr [EDX + 0x28],EAX
        MOV EAX,dword ptr [ESP + 0x118]
        MOV dword ptr [EDX + 0x2c],EAX
        CALL actorInvalidateTree
        ADD ESP,0x11c
        POP ESI
        POP EDI
        RET 0xc
    actor_angles_0059d459:
        MOV dword ptr [ESP + 0xb0],EDI
        MOV dword ptr [ESP + 0xc0],EDI
        FLD dword ptr [ESP + 0xbc]
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0xb4]
        FSTP dword ptr [ESP + 0x24]
        FXCH
        JMP actor_angles_0059d208
    actor_angles_0059d484:
        MOV dword ptr [ESP + 0x80],EDI
        MOV dword ptr [ESP + 0xa0],EDI
        FLD dword ptr [ESP + 0x88]
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x98]
        FSTP dword ptr [ESP + 0x28]
        JMP actor_angles_0059cf79
    actor_angles_0059d4ad:
        FSTP st(0)
        MOV dword ptr [ESP + 0xf0],EDI
        MOV dword ptr [ESP + 0x100],EDI
        FLD dword ptr [ESP + 0xfc]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0xf4]
        FSTP dword ptr [ESP + 0x28]
        JMP actor_angles_0059cd25
    }
}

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
void __fastcall CalculateActorGeometryTransforms(NativeActorGeometryTree* tree, void*) {
    actorGeometryBody(tree, nullptr); //0070385c complete original x87 body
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
    actorCharacterCameraWords = &state.viewPosition.x;
    actorCharacterFrustumWords = state.frustumMatrix.value;
    actorCharacterFrustumPlaneWords = state.frustumPlaneScale;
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
    else appendStateRecord(table, &value, 0x3e8); //fallback result intentionally ignored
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
    //005add90 context ctor; preserved34..4b and the upper contextFlag bytes
    //retain allocator contents, exactly as the native object construction.
    graph->contextOwners.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    graph->contextRecords.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    graph->contextAllocation = nullptr;
    graph->contextAllocationSize = 0;
    graph->contextHeap40 = graph->contextHeap44 = graph->contextHeap48 = nullptr;
    InitializeActorNameMap(graph->contextNames, GameFoundationBridge::Required().RequiredDefaultAllocator(), 1);
    graph->contextIndices.initialize(lrc_score_host::scoreAllocator);
    graph->postBlendNodes.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
    graph->postBlendAllocation = nullptr;
    graph->postBlendAllocationSize = 0;
    *reinterpret_cast<std::uint8_t*>(&graph->contextFlag) = 0;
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
        appendStateRecord(graph.parameterTypes, type, 0x10);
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
        appendStateRecord(graph.parameterTypes, type, 0x10);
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
                appendStateRecord(graph.parameterTypes, 0, 0x10);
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
        const auto appended = appendUninitializedActor(table, 0x200);
        if (appended.construct) {
            table.entries[appended.index].name = nullptr;
            table.entries[appended.index].object = nullptr;
        }
        table.entries[appended.index].name = duplicateActorName(path);
        auto* captured = table.entries;
        auto* resource = ReadResource(path, state.sceneResourceClass, 1);
        assignActorReference(captured[appended.index].object, resource);
        object = table.entries[appended.index].object;
        if (!object) {
            auto* entry = table.entries + appended.index;
            if (entry->name) {
                lrc_score_host::scoreAllocator->methods->release(lrc_score_host::scoreAllocator, entry->name);
                entry->name = nullptr;
            }
            clearActorReference(entry->object);
            const auto remaining = table.count - appended.index - 1;
            if (remaining > 0) std::memmove(table.entries + appended.index, table.entries + appended.index + 1, remaining * 8);
            --table.count;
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
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* allocation = static_cast<NativeActorAnimationGraph*>(allocator->methods->allocate(allocator, 0x11c));
    auto* graph = allocation ? ConstructActorAnimationGraph(allocation) : nullptr;
    const auto* definition = document.FindNextBlock(document.FindName(blockName), -1);
    if (!definition) {
        for (std::int32_t at = 0; at < document.BlockCount(); ++at) document.GetBlock(at)->BlockName();
        return nullptr; // native misses leak the newly constructed graph, no invented Release
    }
    LocalActorString directory(path);
    ActorPathDirectory(directory.value);
    if (!(LoadNativeActorGraph(graph, definition, ActorStringText(directory.value), nullptr) & 0xffu)) return nullptr;
    const auto appended = appendUninitializedActor(table, 0x200);
    if (appended.construct) {
        auto& entry = table.entries[appended.index];
        entry.name = entry.blockName = nullptr;
        entry.graph = nullptr;
    }
    table.entries[appended.index].name = duplicateActorName(path);
    table.entries[appended.index].blockName = duplicateActorName(blockName);
    assignActorReference(table.entries[appended.index].graph, graph);
    return table.entries[appended.index].graph;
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
        const auto appended = appendUninitializedActor(table, 8);
        at = appended.index;
        if (appended.construct) {
            table.entries[at].name = {0, 0, nullptr, lrc_score_host::stringAllocator};
            if (!table.entries[at].name.allocator) table.entries[at].name.allocator = lrc_score_host::requiredStringAllocator();
        }
    }
    AssignActorString(table.entries[at].name, path);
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
    value->flagF8 = 0;
    value->visible = value->flagFA = 1;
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
            const auto appended = appendUninitializedActor(value->attachments, 4);
            if (appended.construct) initializeActorAttachment(value->attachments.entries[appended.index]);
            auto* target = value->attachments.entries + appended.index;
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
    value->noAnimationDistanceSquared = actorSquareDistance(scene->GetReal("no_anim_dist", 300.0f));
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
    value->noAnimationDistanceSquared = actorSquareDistance(animationDistance);
    std::memcpy(&value->noRenderDistance, &renderDistance, 4);
    std::memcpy(&value->boundingSphereRadius, &radius, 4);
    if (!value->resource) return 0;
    if (create) createActorSceneBindings(*value);
    assignActorReference(value->graph, graph);
    if (value->graph) {
        appendActorGraphMappings(*value);
        value->state = CreateActorAnimationState(value->graph);
        value->state->methods->setEventHandler(value->state, &value->channels);
        if (value->state) {
            value->state->methods->initialize(value->state);
            actorInitializeNodesBody(value->graph, nullptr, value->state);
            actorBindPostBlendBody(&ActorBlendOwner(*value->graph), nullptr, value->state, &value->tree);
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
        actorInitializeNodesBody(value->graph, nullptr, value->state);
        if (value->director) value->director->methods->setEventHandler(value->director, &value->channels);
        if (value->state) {
            value->state->methods->initialize(value->state); //the second initialize is native
            actorInitializeNodesBody(value->graph, nullptr, value->state);
            actorBindPostBlendBody(&ActorBlendOwner(*value->graph), nullptr, value->state, &value->tree);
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
        if (id != -1) appendStateRecord(value->graphNodes, NativeActorGraphNodeMapping{node, id}, 0x20);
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
        if (storage.types->entries[at] == 3) appendStateRecord(storage.timers, at, 8);
        if (storage.types->entries[at] == 8) appendStateRecord(storage.sequences, at, 1);
        if (storage.types->entries[at] == 6) appendStateRecord(storage.fifos, at, 1);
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
        cells[id].value.real = actorTimerAdvance(cells[id].value.real,
            scale ? cells[scale].value.real : 0.0f, delta, scale != 0);
    }
    for (std::int32_t at = 0; at < storage.sequences.count; ++at) {
        const auto id = storage.sequences.entries[at];
        auto* cells = storage.cells.entries; // native captures before getFloat callback
        if (cells[id].flags & 1u) continue;
        const float now = storage.state.methods->getFloat(&storage.state, storage.globalTimeParameter);
        auto* sequence = cells[id].value.sequence;
        const auto mode = sequence->mode;
        if (mode <= 1 && sequence->items.count == 0) continue;
        auto* first = sequence->items.entries;
        if (actorRemainingAtLeast(first->remaining, delta)) {
            first->remaining = actorRemainingSubtract(first->remaining, delta);
            continue;
        }
        if (mode <= 1) continue;
        if (mode == 2 && actorPositiveOverlap(first[1].overlap)) {
            sequence->mode = 3;
            if (first[1].flags & 1u) {
                auto* next = first[1].node;
                next->methods->resetTime(next, &storage.state, first->remaining);
                first = sequence->items.entries;
            }
            first->remaining = actorRemainingAdd(first->remaining, first[1].overlap);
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
        auto* fifo = reinterpret_cast<NativeActorInlineFifo*>(&cells[id].value);
        if (fifo->mode <= 1 || !actorFifoComplete(now, fifo->start, fifo->duration)) continue;
        fifo->current = fifo->next;
        auto* queued = fifo->queued;
        if (queued) {
            fifo->next = queued;
            fifo->duration = fifo->queuedDuration;
            fifo->queued = nullptr;
            fifo->start = now;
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
            const float phase = sequencePhase(now, sequence->blendStartTime, first[1].overlap);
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
            sequenceReverseTimes(now, phase, overlap, &sequence->blendStartTime,
                                 &sequence->items.entries[0].remaining);
            return;
        }
    }
    std::int32_t at = count;
    bool constructed = true;
    if (sequence->items.capacity >= count + 1) {
        sequence->items.count = count + 1;
    } else {
        const auto desired = count + 1 > sequence->items.capacity + 0x10
            ? count + 1 : sequence->items.capacity + 0x10;
        auto* allocator = sequence->items.allocator;
        auto* oldBuffer = sequence->items.entries;
        const auto inPlace = allocator->methods->hasCapacity(allocator, oldBuffer, desired * 0x10);
        const auto byteSize = allocator->methods->blockSize(allocator, oldBuffer);
        if (inPlace) {
            //005a5ccc..5ceb explicitly stores MOVZX DL as the pointer word.
            //Retain this observed success branch instead of inventing realloc.
            at = sequence->items.count;
            sequence->items.capacity = static_cast<std::int32_t>(byteSize >> 4);
            sequence->items.entries = reinterpret_cast<NativeActorSequenceItem*>(
                static_cast<std::uintptr_t>(static_cast<std::uint8_t>(inPlace)));
            ++sequence->items.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&sequence->items.entries),
                &sequence->items.capacity, &sequence->items.count, sequence->items.allocator,
                sequence->items.count, 1, 0x10, nullptr, 0x10);
            constructed = at >= 0;
        }
    }
    if (constructed) sequence->items.entries[at].node = nullptr;
    auto* item = sequence->items.entries + at;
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
    actorFifoBody(controller, nullptr, state, node, duration, unusedTime);
}
void ClearActorFifo(NativeActorAnimationNode* controller, NativeActorAnimationState* state, std::uint8_t preserve) {
    auto* typed = reinterpret_cast<NativeActorSequenceController*>(controller);
    auto* fifo = reinterpret_cast<NativeActorInlineFifo*>(state->methods->inlineWords(state, typed->sequenceParameter));
    if (preserve && fifo->current) {
        fifo->queued = nullptr;
        if (fifo->mode != 2) { fifo->next = nullptr; fifo->mode = 1; }
        return;
    }
    fifo->current = fifo->next = fifo->queued = nullptr;
    fifo->mode = 0;
    fifo->start = 0.0f; //005a60ec leaves duration/queuedDuration untouched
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

// Native scene instances already use these exact-ABI C++ virtual methods.
// Anonymous-namespace symbols cannot be linked from the generated race unit;
// expose stable jumps without changing the object, registers or stack layout.
#define LRC_RACE_SCENE_EXPORT(name, target) \
    extern "C" __declspec(naked) void name() { __asm { jmp target } }
LRC_RACE_SCENE_EXPORT(lrcActorSceneFlag04, actorSceneFlag04)
LRC_RACE_SCENE_EXPORT(lrcActorSceneFlag08, actorSceneFlag08)
LRC_RACE_SCENE_EXPORT(lrcActorSceneReleaseOwner, actorSceneReleaseOwner)
LRC_RACE_SCENE_EXPORT(lrcActorSceneAuxiliary, actorSceneAuxiliary)
LRC_RACE_SCENE_EXPORT(lrcActorSceneUpdatePresentation, actorSceneUpdatePresentation)
LRC_RACE_SCENE_EXPORT(lrcActorSceneSelectLevel, actorSceneSelectLevel)
LRC_RACE_SCENE_EXPORT(lrcActorScenePrepareRender, actorScenePrepareRender)
LRC_RACE_SCENE_EXPORT(lrcActorSceneSubmitRender, actorSceneSubmitRender)
LRC_RACE_SCENE_EXPORT(lrcActorSceneSubmitSecondaryRender, actorSceneSubmitSecondaryRender)
#undef LRC_RACE_SCENE_EXPORT
