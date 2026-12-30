#include "GameActorResources.h"
#include "GameActorStorage.h"
#include <memory>
#include <new>
#include "GameFoundationBridge.h"
#include "recovery/foundation.h"
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc::game;
GameActorResourceServices* activeResources;
constexpr std::uint32_t vectorType = 0x577084e5, quaternionType = 0x39056464, scalarType = 0xee0bd66a;
constexpr std::uint32_t positionSemantic = 0xe66cf0cc, scaleSemantic = 0x48d43d77;
constexpr std::uint32_t rotationSemantic = 0x8d490ae4, linearSemantic = 0x31de5f48, angularSemantic = 0x09fd7093;
constexpr char linearVelocityName[] = "origin_lin_vel_node_name"; //00901740
constexpr char angularVelocityName[] = "origin_ang_vel_node_name"; //0090175c
constexpr char resourceSource[] = "../..\\prog/engine/anim_v20\\anim_channels.cpp"; //009e37ec
constexpr char trimCharacters[] = " \r\n\t"; //009e3834
constexpr char objectName[] = "DObject"; //009f8ddc

struct ResourceHeader { std::uint32_t magic, version, bytes, preserved0c; };
struct ResourceHeader200 { std::uint32_t nameBytes, timeCount, keyBytes, labelCount, typeCount; };
struct ResourceTypeHeader200 { std::uint32_t type, keyByteOffset, timeIndex, channelCount; };
struct ResourceHeader150 {
    std::uint32_t positionKeys, scaleKeys, rotationKeys;
    std::uint32_t positionNodes, scaleNodes, rotationNodes;
    std::uint32_t nameBytes, labelCount, linearVelocityKeys, angularVelocityKeys;
};
struct LegacyChannel { std::uint32_t semantic, keyCount, nodeCount; };
struct LegacyNode { std::uint32_t nameOffset, keyCount, weightBits; };

std::uint32_t bytesFor(std::uint32_t count, std::uint32_t stride) noexcept { return count * stride; }
void* allocate(NativeScoreAllocator* allocator, std::uint32_t bytes) {
    return allocator->methods->allocate(allocator, bytes);
}
char* duplicateName(const char* name, NativeScoreAllocator* allocator) {
    //007a7e74, including its supplied allocator, rather than String ownership.
    return lrc::foundation::DuplicateString(name, {allocator,
        [](void* context, std::size_t bytes) -> void* {
            return allocate(static_cast<NativeScoreAllocator*>(context), static_cast<std::uint32_t>(bytes));
        }});
}
void copyTrack(NativeActorAnimationTrack& destination, const NativeActorAnimationTrack& source) {
    destination.keys.raw = source.keys.raw;
    destination.ticks = source.ticks;
    destination.count = source.count;
}
void copyReal(float& destination, const float& source) { std::memcpy(&destination, &source, 4); }
void zeroTrack(NativeActorAnimationTrack& track) {
    track.keys.raw = nullptr; track.ticks = nullptr; track.count = 0;
}
template<class T> struct LocalTable {
    ScoreNativeTable<T> value;
    explicit LocalTable(NativeScoreAllocator* allocator) { value.initialize(allocator); }
    ~LocalTable() { if (value.entries) value.allocator->methods->release(value.allocator, value.entries); }
    LocalTable(const LocalTable&) = delete;
    void Reserve(std::int32_t count) {
        if (unsigned(count) > INT32_MAX / sizeof(T)) throw std::bad_alloc();
        if (count <= value.capacity) return;
        auto* allocator = value.allocator;
        auto* replacement = static_cast<T*>(allocator->methods->reallocate(allocator, value.entries,
            count * sizeof(T)));
        if (!replacement) throw std::bad_alloc();
        value.capacity = allocator->methods->blockSize(allocator, replacement) / sizeof(T);
        value.entries = replacement;
    }
    void Resize(std::int32_t count) {
        Reserve(count);
        value.count = count;
    }
    void Append(const T& item) {
        AppendActorRecord(value, item, 8);
    }
};
void replaceGroupArray(NativeActorAnimationChannel*& array, std::int32_t& count, std::int32_t added) {
    if (unsigned(added) > INT32_MAX / sizeof(NativeActorAnimationChannel)) throw std::bad_alloc();
    auto* heap = lrc_score_host::scoreAllocator;
    NativeActorAnimationChannel* next = nullptr;
    if (added) {
        next = static_cast<NativeActorAnimationChannel*>(allocate(heap, added * sizeof(*next)));
        if (!next) throw std::bad_alloc();
        std::memset(next, 0, added * sizeof(*next));
    }
    if (array) heap->methods->release(heap, array);
    count = added;
    array = next;
}
void allocateChannel(NativeActorAnimationChannel& channel, std::int32_t count, NativeScoreAllocator* allocator) {
    if (unsigned(count) > INT32_MAX / sizeof(NativeActorAnimationTrack)) throw std::bad_alloc();
    if (!count) return;
    channel.tracks = static_cast<NativeActorAnimationTrack*>(allocate(allocator, count * sizeof(*channel.tracks)));
    channel.names = static_cast<const char**>(allocate(allocator, count * sizeof(*channel.names)));
    channel.weights = static_cast<float*>(allocate(allocator, count * sizeof(*channel.weights)));
    if (!channel.tracks || !channel.names || !channel.weights) throw std::bad_alloc();
    channel.count = count;
}
void clearChannel(NativeActorAnimationChannel& channel) {
    if (channel.tracks) {
        std::memset(channel.tracks, 0, bytesFor(channel.count, 0x0c));
        lrc_score_host::releaseAnyMemory(channel.tracks);
        channel.tracks = nullptr;
    }
    if (channel.names) {
        std::memset(channel.names, 0, bytesFor(channel.count, 4));
        lrc_score_host::releaseAnyMemory(channel.names);
        channel.names = nullptr;
    }
    if (channel.weights) {
        std::memset(channel.weights, 0, bytesFor(channel.count, 4));
        lrc_score_host::releaseAnyMemory(channel.weights);
        channel.weights = nullptr;
    }
    channel.count = 0; //semantic retained; each pointer clears after the release callback
}
void initializeResourceFields(NativeActorAnimationResource& value, bool velocity) {
    value.vectorChannels = nullptr; value.vectorChannelCount = 0;
    value.quaternionChannels = nullptr; value.quaternionChannelCount = 0;
    value.scalarChannels = nullptr; value.scalarChannelCount = 0;
    value.labels = nullptr; value.labelCount = 0;
    value.position = value.scale = value.rotation = {};
    value.backingData = nullptr; value.source = nullptr;
    if (velocity) { zeroTrack(value.linearVelocity); zeroTrack(value.angularVelocity); }
}
void __fastcall resourceDestroy(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    DestroyNativeActorAnimationResource(reinterpret_cast<NativeActorAnimationResource*>(object), flags);
}
std::uint32_t __fastcall resourceZero(NativeActorReferenceObject*, void*) { return 0; } //00453994
void __fastcall resourceTrace(NativeActorReferenceObject* object, void*) { object->flags |= 1u; } //006881e0
void __fastcall resourceUntrace(NativeActorReferenceObject* object, void*) { object->flags &= ~1u; } //00688280
std::uint8_t __fastcall resourceIsClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    return id == GameActorEngineServices::Required().state.objectClass; //006881fc, no additional resource ID
}
const char* __fastcall resourceClassName(NativeActorReferenceObject*, void*) { return objectName; } //00688220
const NativeActorReferenceMethods resourceMethods{
    reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&resourceDestroy),
    {reinterpret_cast<std::uintptr_t>(&resourceZero), reinterpret_cast<std::uintptr_t>(&resourceTrace),
     reinterpret_cast<std::uintptr_t>(&resourceUntrace)},
    reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&resourceIsClass),
    reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&resourceClassName)
}; //actual table009e37c0
const char* animationName(const std::uint8_t* data, unsigned size, unsigned offset) {
    if (offset >= size || !std::memchr(data + offset, 0, size - offset))
        throw std::runtime_error("Invalid animation name");
    return reinterpret_cast<const char*>(data + offset);
}
void finishLabels(NativeActorAnimationResource& value, std::uint8_t* data, unsigned size) {
    for (int i = 0; i < value.labelCount; ++i) {
        auto& label = value.labels[i];
        const auto offset = reinterpret_cast<std::uintptr_t>(label.name);
        label.name = const_cast<char*>(animationName(data, size, offset));
    }
    for (std::int32_t at = 0; at < value.labelCount; ++at) {
        auto* name = value.labels[at].name;
        auto count = static_cast<std::int32_t>(std::strlen(name));
        while (count > 0 && std::strchr(trimCharacters, static_cast<unsigned char>(name[count - 1])))
            name[--count] = 0;
    }
}
void selectChannel(NativeActorAnimationChannel& target, NativeActorAnimationChannel* source,
                   NativeScoreAllocator* allocator) {
    clearChannel(target);
    if (!source) return;
    const auto count = source->count;
    allocateChannel(target, count, allocator);
    for (auto at = count - 1; at >= 0; --at) {
        copyTrack(target.tracks[at], source->tracks[at]);
        target.names[at] = source->names[at];
        copyReal(target.weights[at], source->weights[at]);
    }
    target.semantic = source->semantic;
}
bool readAnimationData(NativeActorAnimationResource& value, lrc::foundation::FileInput& input,
                       NativeScoreAllocator* allocator, std::uint64_t bytes, unsigned labels) {
    if (bytes > INT32_MAX || labels > INT32_MAX / sizeof(NativeActorAnimationLabel)) return false;
    value.backingData = allocate(allocator, bytes ? unsigned(bytes) : 1);
    if (!value.backingData) throw std::bad_alloc();
    input.Read(value.backingData, int(bytes));
    if (labels) {
        const auto size = labels * sizeof(NativeActorAnimationLabel);
        value.labels = static_cast<NativeActorAnimationLabel*>(allocate(lrc_score_host::scoreAllocator, size));
        if (!value.labels) throw std::bad_alloc();
        value.labelCount = int(labels);
        input.Read(value.labels, int(size));
    }
    return true;
}
std::uint8_t load200(NativeActorAnimationResource& value, lrc::foundation::FileInput& input,
    NativeScoreAllocator* allocator, const ResourceHeader& header) {
    ResourceHeader200 storage;
    input.Read(&storage, 0x14); //extended header is consumed before header-size validation
    if (header.bytes != 0x24) return 0;
    const auto bytes = storage.nameBytes + storage.timeCount * 4ull + storage.keyBytes;
    if (!readAnimationData(value, input, allocator, bytes, storage.labelCount)) return 0;
    auto* const data = static_cast<std::uint8_t*>(value.backingData);
    for (auto left = static_cast<std::int32_t>(storage.typeCount); --left >= 0;) {
        ResourceTypeHeader200 type;
        input.Read(&type, 0x10);
        if (type.keyByteOffset > storage.keyBytes || type.timeIndex > storage.timeCount) return 0;
        auto* keyBase = data + storage.nameBytes + storage.timeCount * 4 + type.keyByteOffset;
        auto* timeBase = data + storage.nameBytes + type.timeIndex * 4;
        NativeActorAnimationChannel** channels;
        std::int32_t* count;
        std::uint32_t stride;
        if (type.type == vectorType) { channels = &value.vectorChannels; count = &value.vectorChannelCount; stride = 0x30; }
        else if (type.type == quaternionType) { channels = &value.quaternionChannels; count = &value.quaternionChannelCount; stride = 0x40; }
        else if (type.type == scalarType) { channels = &value.scalarChannels; count = &value.scalarChannelCount; stride = 0x10; }
        else return 0;
        if (*channels || type.channelCount > INT32_MAX / sizeof(NativeActorAnimationChannel)) return 0;
        const auto channelCount = type.channelCount;
        replaceGroupArray(*channels, *count, static_cast<std::int32_t>(channelCount));
        LocalTable<std::int32_t> keyCounts(lrc_score_host::defaultAllocator);
        LocalTable<std::int32_t> nameOffsets(lrc_score_host::defaultAllocator);
        LocalTable<float> weights(lrc_score_host::defaultAllocator);
        std::uint32_t keyOffset = 0;
        for (std::uint32_t group = 0; group < channelCount; ++group) {
            std::uint32_t semantic, nodeCount;
            input.Read(&semantic, 4); input.Read(&nodeCount, 4);
            keyCounts.Resize(nodeCount); nameOffsets.Resize(nodeCount); weights.Resize(nodeCount);
            input.Read(keyCounts.value.entries, static_cast<std::int32_t>(nodeCount * 4));
            input.Read(nameOffsets.value.entries, static_cast<std::int32_t>(nodeCount * 4));
            input.Read(weights.value.entries, static_cast<std::int32_t>(nodeCount * 4));
            auto* const groupArray = *channels; //capture after allstream reads
            auto& channel = groupArray[group];
            channel.semantic = semantic;
            allocateChannel(channel, nodeCount, allocator);
            for (std::uint32_t node = 0; node < nodeCount; ++node) {
                channel.names[node] = animationName(data, storage.nameBytes, nameOffsets.value.entries[node]);
                const auto keys = keyCounts.value.entries[node];
                if (keys < 0 || keyOffset + unsigned(keys) > storage.timeCount - type.timeIndex ||
                    keyOffset + unsigned(keys) > (storage.keyBytes - type.keyByteOffset) / stride) return 0;
                channel.tracks[node].count = keys;
                channel.tracks[node].keys.raw = keyBase + keyOffset * stride;
                channel.tracks[node].ticks = reinterpret_cast<std::int32_t*>(timeBase + keyOffset * 4);
                copyReal(channel.weights[node], weights.value.entries[node]);
                keyOffset += static_cast<std::uint32_t>(keys);
            }
        } //temporary tables destruct weights,names,keycounts, using their captured allocators
    }
    finishLabels(value, data, storage.nameBytes);
    SelectNativeActorAnimationCommonChannels(value, allocator);
    return 1;
}
std::uint32_t prepareLegacyGroups(NativeActorAnimationChannel*& array, std::int32_t& count,
    const ScoreNativeTable<LegacyChannel>& descriptions, NativeScoreAllocator* allocator) {
    replaceGroupArray(array, count, descriptions.count);
    std::uint32_t keys = 0;
    for (auto group = count - 1; group >= 0; --group) {
        array[group].semantic = descriptions.entries[group].semantic;
        auto* const capturedArray = array;
        const auto nodes = descriptions.entries[group].nodeCount;
        allocateChannel(capturedArray[group], nodes, allocator);
        keys += descriptions.entries[group].keyCount;
        const auto semantic = array[group].semantic;
        if (semantic == linearSemantic || semantic == angularSemantic) array[group].weights[0] = 1;
        if (semantic == linearSemantic)
            array[group].names[0] = linearVelocityName;
        else if (semantic == angularSemantic)
            array[group].names[0] = angularVelocityName;
    }
    return keys;
}
void loadLegacyNodes(NativeActorAnimationChannel* channel, const LegacyNode* nodes,
    std::uint8_t* data, std::uint8_t* keys, std::uint8_t* times, std::uint32_t stride,
    std::uint32_t& keyOffset, std::uint32_t& timeOffset, unsigned nameBytes, unsigned keyCount) {
    if (!channel) return;
    for (std::int32_t node = 0; node < channel->count; ++node) {
        const auto& source = nodes[node];
        if (source.keyCount > keyCount - keyOffset) throw std::runtime_error("Invalid animation key count");
        channel->names[node] = animationName(data, nameBytes, source.nameOffset);
        channel->tracks[node].keys.raw = keys + keyOffset * stride;
        channel->tracks[node].ticks = reinterpret_cast<std::int32_t*>(times + timeOffset * 4);
        channel->tracks[node].count = source.keyCount;
        std::memcpy(channel->weights + node, &source.weightBits, 4);
        keyOffset += source.keyCount; timeOffset += source.keyCount;
    }
}
std::uint8_t load150(NativeActorAnimationResource& value, lrc::foundation::FileInput& input,
    NativeScoreAllocator* allocator, ResourceHeader& header) {
    ResourceHeader150 storage;
    input.Read(&storage, 0x28);
    if (header.version == 0x100 && header.bytes == 0x30) {
        header.version = 0x150; header.bytes = 0x38;
        storage.linearVelocityKeys = storage.angularVelocityKeys = 0;
        input.SeekRelative(-8); //old header consumed8 payload bytes above
    }
    if (header.version != 0x150 || header.bytes != 0x38) return 0;
    if (std::uint64_t(storage.positionKeys) + storage.scaleKeys > INT32_MAX / 48) return 0;
    LocalTable<LegacyChannel> vectors(lrc_score_host::defaultAllocator);
    if (storage.positionKeys) vectors.Append({positionSemantic, storage.positionKeys, storage.positionNodes});
    if (storage.scaleKeys) vectors.Append({scaleSemantic, storage.scaleKeys, storage.scaleNodes});
    if (storage.linearVelocityKeys) vectors.Append({linearSemantic, 0, 1});
    if (storage.angularVelocityKeys) vectors.Append({angularSemantic, 0, 1});
    LocalTable<LegacyChannel> quaternions(lrc_score_host::defaultAllocator);
    if (storage.rotationKeys) quaternions.Append({rotationSemantic, storage.rotationKeys, storage.rotationNodes});
    LocalTable<LegacyChannel> scalars(lrc_score_host::defaultAllocator); //original legacy format supplies none
    const auto vectorKeys = prepareLegacyGroups(value.vectorChannels, value.vectorChannelCount, vectors.value, allocator);
    const auto quaternionKeys = prepareLegacyGroups(value.quaternionChannels, value.quaternionChannelCount, quaternions.value, allocator);
    const auto scalarKeys = prepareLegacyGroups(value.scalarChannels, value.scalarChannelCount, scalars.value, allocator);
    const auto timeCount = std::uint64_t(vectorKeys) + quaternionKeys + scalarKeys;
    const auto bytes = vectorKeys * 48ull + quaternionKeys * 64ull + scalarKeys * 4ull +
                       timeCount * 4 + storage.nameBytes;
    if (storage.linearVelocityKeys > storage.positionKeys ||
        storage.angularVelocityKeys > storage.positionKeys - storage.linearVelocityKeys ||
        !readAnimationData(value, input, allocator, bytes, storage.labelCount)) return 0;
    auto* const data = static_cast<std::uint8_t*>(value.backingData);
    auto* const timeBase = data + storage.nameBytes;
    auto* const positionBase = timeBase + timeCount * 4;
    auto* const scaleBase = positionBase + storage.positionKeys * 0x30;
    auto* const rotationBase = scaleBase + storage.scaleKeys * 0x30;
    std::uint32_t positionOffset = 0, timeOffset = 0;
    auto* linear = FindNativeActorAnimationTrack(FindNativeActorAnimationChannel(value.vectorChannels,
        value.vectorChannelCount, linearSemantic), linearVelocityName);
    if (linear) {
        linear->count = storage.linearVelocityKeys;
        linear->keys.raw = positionBase;
        linear->ticks = reinterpret_cast<std::int32_t*>(timeBase);
        positionOffset = timeOffset = storage.linearVelocityKeys;
    }
    auto* angular = FindNativeActorAnimationTrack(FindNativeActorAnimationChannel(value.vectorChannels,
        value.vectorChannelCount, angularSemantic), angularVelocityName);
    if (angular) {
        angular->count = storage.angularVelocityKeys;
        angular->keys.raw = positionBase + positionOffset * 0x30;
        angular->ticks = reinterpret_cast<std::int32_t*>(timeBase + timeOffset * 4);
        positionOffset += storage.angularVelocityKeys; timeOffset += storage.angularVelocityKeys;
    }
    auto largest = storage.positionNodes;
    if (largest < storage.scaleNodes) largest = storage.scaleNodes;
    if (largest < storage.rotationNodes) largest = storage.rotationNodes;
    LocalTable<LegacyNode> nodes(lrc_score_host::defaultAllocator);
    nodes.Resize(largest);
    auto readNodes = [&](NativeActorAnimationChannel* channel, unsigned count, std::uint8_t* keys,
                         unsigned stride, unsigned& offset, unsigned total) {
        if (count) input.Read(nodes.value.entries, count * sizeof(LegacyNode));
        loadLegacyNodes(channel, nodes.value.entries, data, keys, timeBase, stride,
                        offset, timeOffset, storage.nameBytes, total);
    };
    readNodes(FindNativeActorAnimationChannel(value.vectorChannels, value.vectorChannelCount, positionSemantic),
              storage.positionNodes, positionBase, 48, positionOffset, storage.positionKeys);
    std::uint32_t scaleOffset = 0;
    readNodes(FindNativeActorAnimationChannel(value.vectorChannels, value.vectorChannelCount, scaleSemantic),
              storage.scaleNodes, scaleBase, 48, scaleOffset, storage.scaleKeys);
    std::uint32_t rotationOffset = 0;
    readNodes(FindNativeActorAnimationChannel(value.quaternionChannels, value.quaternionChannelCount, rotationSemantic),
              storage.rotationNodes, rotationBase, 64, rotationOffset, quaternionKeys);
    finishLabels(value, data, storage.nameBytes);
    if (positionOffset != storage.positionKeys || scaleOffset != storage.scaleKeys || rotationOffset != storage.rotationKeys)
        return 0; //partially populated owner remains; native caller may ignore this result
    SelectNativeActorAnimationCommonChannels(value, allocator);
    return 1;
}
void maskGroups(NativeActorAnimationResource& target, NativeActorAnimationChannel*& groups,
    std::int32_t& count, NativeActorAnimationChannel* NativeActorAnimationResource::* sourceGroups,
    std::int32_t NativeActorAnimationResource::* sourceCount, const lrc::foundation::NameMap32& mask,
    NativeScoreAllocator* allocator) {
    replaceGroupArray(groups, count, target.source->*sourceCount);
    for (auto group = count - 1; group >= 0; --group) {
        auto* const sourceArray = target.source->*sourceGroups;
        auto* const targetArray = groups;
        LocalTable<std::int32_t> selected(lrc_score_host::defaultAllocator);
        selected.Reserve(mask.count); //reserve before the first source-name lookup; count remains0
        for (std::int32_t node = 0; node < sourceArray[group].count; ++node)
            if (FindNativeGameName(mask, sourceArray[group].names[node]) != -1) selected.Append(node);
        allocateChannel(targetArray[group], selected.value.count, allocator);
        for (std::int32_t node = 0; node < targetArray[group].count; ++node) {
            const auto selectedNode = selected.value.entries[node];
            copyTrack(targetArray[group].tracks[node], sourceArray[group].tracks[selectedNode]);
            targetArray[group].names[node] = sourceArray[group].names[selectedNode];
            copyReal(targetArray[group].weights[node], sourceArray[group].weights[selectedNode]);
        }
        targetArray[group].semantic = sourceArray[group].semantic;
    }
}
struct FileCloser {
    lrc::foundation::FileHandle* handle;
    ~FileCloser() { if (handle) GameFoundationBridge::Required().Files().Close(handle); }
};
}

namespace lrc::game {

GameActorResourceServices::GameActorResourceServices(ScoreNativeTable<NativeActorAnimationCacheRecord>& cache)
    : animations(cache) {}
GameActorResourceServices::~GameActorResourceServices() { Deactivate(); }
void GameActorResourceServices::Activate() {
    if (activeResources && activeResources != this) throw std::logic_error("actor resource owner already active");
    activeResources = this;
}
void GameActorResourceServices::Deactivate() noexcept { if (activeResources == this) activeResources = nullptr; }
GameActorResourceServices& GameActorResourceServices::Required() {
    if (!activeResources) throw std::logic_error("actor resource owner is required");
    return *activeResources;
}
NativeActorAnimationResource* ConstructNativeActorAnimationResource(NativeActorAnimationResource* value) {
    ConstructActorReference(value->reference);
    value->reference.methods = &resourceMethods;
    initializeResourceFields(*value, true);
    return value;
}
void ClearNativeActorAnimationCommonChannels(NativeActorAnimationResource& value) {
    clearChannel(value.position); clearChannel(value.scale); clearChannel(value.rotation);
    zeroTrack(value.linearVelocity); zeroTrack(value.angularVelocity);
}
void DestroyNativeActorAnimationResource(NativeActorAnimationResource* value, std::uint32_t flags) {
    value->reference.methods = &resourceMethods;
    for (auto group = value->vectorChannelCount - 1; group >= 0; --group) clearChannel(value->vectorChannels[group]);
    for (auto group = value->quaternionChannelCount - 1; group >= 0; --group) clearChannel(value->quaternionChannels[group]);
    for (auto group = value->scalarChannelCount - 1; group >= 0; --group) clearChannel(value->scalarChannels[group]);
    ClearNativeActorAnimationCommonChannels(*value);
    auto* source = value->source;
    if (!source) {
        if (value->labels) {
            std::memset(value->labels, 0, bytesFor(value->labelCount, 8));
            lrc_score_host::releaseAnyMemory(value->labels);
            value->labels = nullptr; value->labelCount = 0;
        }
        if (value->backingData) {
            lrc_score_host::releaseAnyMemory(value->backingData);
            value->backingData = nullptr;
        }
        source = value->source; //reload after release callbacks in the unmasked path
    }
    value->source = nullptr;
    if (source) ReleaseActorReference(&source->reference);
    replaceGroupArray(value->scalarChannels, value->scalarChannelCount, 0);
    replaceGroupArray(value->quaternionChannels, value->quaternionChannelCount, 0);
    replaceGroupArray(value->vectorChannels, value->vectorChannelCount, 0);
    DestroyActorReference(value->reference);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
NativeActorAnimationChannel* FindNativeActorAnimationChannel(NativeActorAnimationChannel* channels,
    std::int32_t count, std::uint32_t semantic) {
    for (auto at = count - 1; at >= 0; --at) if (channels[at].semantic == semantic) return channels + at;
    return nullptr;
}
NativeActorAnimationTrack* FindNativeActorAnimationTrack(NativeActorAnimationChannel* channel, const char* name) {
    if (!channel) return nullptr;
    for (auto at = channel->count - 1; at >= 0; --at)
        if (_stricmp(name, channel->names[at]) == 0) return channel->tracks + at;
    return nullptr;
}
std::int32_t FindNativeActorAnimationLabel(NativeActorAnimationResource& value, const char* name, std::uint8_t required) {
    for (std::int32_t at = 0; at < value.labelCount; ++at)
        if (_stricmp(name, value.labels[at].name) == 0) return value.labels[at].tick;
    if (required) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(resourceSource, 0x27c);
        diagnostics.FatalWithShutdown("label <%s> not found", name);
    }
    return -1;
}
void SelectNativeActorAnimationCommonChannels(NativeActorAnimationResource& value, NativeScoreAllocator* allocator) {
    selectChannel(value.position, FindNativeActorAnimationChannel(value.vectorChannels, value.vectorChannelCount, positionSemantic), allocator);
    selectChannel(value.scale, FindNativeActorAnimationChannel(value.vectorChannels, value.vectorChannelCount, scaleSemantic), allocator);
    selectChannel(value.rotation, FindNativeActorAnimationChannel(value.quaternionChannels, value.quaternionChannelCount, rotationSemantic), allocator);
    auto* linear = FindNativeActorAnimationTrack(FindNativeActorAnimationChannel(value.vectorChannels,
        value.vectorChannelCount, linearSemantic), linearVelocityName);
    if (linear) { value.linearVelocity.count = linear->count; value.linearVelocity.keys.raw = linear->keys.raw; value.linearVelocity.ticks = linear->ticks; }
    else zeroTrack(value.linearVelocity);
    auto* angular = FindNativeActorAnimationTrack(FindNativeActorAnimationChannel(value.vectorChannels,
        value.vectorChannelCount, angularSemantic), angularVelocityName);
    if (angular) { value.angularVelocity.count = angular->count; value.angularVelocity.keys.raw = angular->keys.raw; value.angularVelocity.ticks = angular->ticks; }
    else zeroTrack(value.angularVelocity);
}
std::uint8_t LoadNativeActorAnimationResource(NativeActorAnimationResource& value, foundation::FileInput& input,
    NativeScoreAllocator* allocator) {
    if (value.source || value.backingData) return 0;
    ResourceHeader header;
    input.Read(&header, 0x10);
    if (header.magic != 0x4d494e41) return 0; //"ANIM"
    if (header.version <= 0x150) return load150(value, input, allocator, header);
    if (header.version == 0x200) return load200(value, input, allocator, header);
    return 0;
}
NativeActorAnimationResource* ConstructMaskedNativeActorAnimationResource(NativeActorAnimationResource* value,
    NativeActorAnimationResource* source, const foundation::NameMap32& mask, NativeScoreAllocator* allocator) {
    ConstructActorReference(value->reference);
    value->reference.methods = &resourceMethods;
    initializeResourceFields(*value, false); //masked constructor leaves velocity descriptors until SelectCommon
    if (source) AddActorReference(&source->reference); //temporary Ptr
    auto* previous = value->source;
    value->source = source;
    if (source) AddActorReference(&source->reference); //stored Ptr
    if (previous) ReleaseActorReference(&previous->reference);
    if (source) ReleaseActorReference(&source->reference); //temporary Ptr destructor
    value->backingData = value->source->backingData;
    value->labels = value->source->labels;
    value->labelCount = value->source->labelCount;
    maskGroups(*value, value->vectorChannels, value->vectorChannelCount,
        &NativeActorAnimationResource::vectorChannels, &NativeActorAnimationResource::vectorChannelCount, mask, allocator);
    maskGroups(*value, value->quaternionChannels, value->quaternionChannelCount,
        &NativeActorAnimationResource::quaternionChannels, &NativeActorAnimationResource::quaternionChannelCount, mask, allocator);
    maskGroups(*value, value->scalarChannels, value->scalarChannelCount,
        &NativeActorAnimationResource::scalarChannels, &NativeActorAnimationResource::scalarChannelCount, mask, allocator);
    SelectNativeActorAnimationCommonChannels(*value, allocator);
    return value;
}
NativeActorAnimationResource* __cdecl CreateMaskedNativeActorAnimation(NativeActorAnimationResource* source,
    const foundation::NameMap32* mask) {
    auto* value = static_cast<NativeActorAnimationResource*>(allocate(lrc_score_host::scoreAllocator, 0x88));
    return value ? ConstructMaskedNativeActorAnimationResource(value, source, *mask, lrc_score_host::scoreAllocator) : nullptr;
}
NativeActorAnimationResource* __fastcall LoadNativeActorAnimation(const char* filename) {
    auto& cache = GameActorResourceServices::Required().animations;
    for (auto at = cache.count - 1; at >= 0; --at) {
        if (_stricmp(filename, cache.entries[at].filename) == 0) {
            AddActorReference(&cache.entries[at].resource->reference); //unguarded native AddRef
            return cache.entries[at].resource; //reload after tracing callback
        }
    }
    auto* handle = GameFoundationBridge::Required().Files().Open(filename, 0x11);
    foundation::FileInput input(handle);
    FileCloser close{handle}; //close before the FileInput block-stack destructor, including unwind
    if (!handle) return nullptr;
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* value = static_cast<NativeActorAnimationResource*>(
        allocate(allocator, sizeof(NativeActorAnimationResource)));
    if (!value) return nullptr;
    auto destroy = [](NativeActorAnimationResource* resource) {
        DestroyNativeActorAnimationResource(resource, 1);
    };
    std::unique_ptr<NativeActorAnimationResource, decltype(destroy)> resource(
        ConstructNativeActorAnimationResource(value), destroy);
    if (!LoadNativeActorAnimationResource(*value, input, allocator)) return nullptr;
    auto release = [](char* text) { lrc_score_host::releaseAnyMemory(text); };
    std::unique_ptr<char, decltype(release)> name(duplicateName(filename, allocator), release);
    if (!name) return nullptr;

    const int at = AppendActorSlot(cache, 0x200);
    cache.entries[at] = {name.release(), resource.release()};
    AddActorReference(&value->reference); // cache
    AddActorReference(&value->reference); // caller
    return value;
}
NativeActorAnimationResource* __fastcall LoadMaskedNativeActorAnimation(const char* filename,
    const foundation::NameMap32* mask) {
    auto* source = LoadNativeActorAnimation(filename);
    auto* value = CreateMaskedNativeActorAnimation(source, mask);
    if (source) ReleaseActorReference(&source->reference);
    AddActorReference(&value->reference); //native does not test either allocation or file-load failure
    return value;
}
void ClearNativeActorAnimationCache() {
    auto& cache = GameActorResourceServices::Required().animations;
    for (std::int32_t at = 0; at < cache.count; ++at) {
        auto* const entries = cache.entries; //captured perentry, including after callbacks to prior records
        if (entries[at].filename) {
            auto* allocator = lrc_score_host::scoreAllocator;
            allocator->methods->release(allocator, entries[at].filename);
            entries[at].filename = nullptr;
        }
        ReleaseActorReference(&entries[at].resource->reference); //resource pointer retained until array release
    }
    if (cache.entries) cache.allocator->methods->release(cache.allocator, cache.entries);
    cache.entries = nullptr; cache.count = cache.capacity = 0;
}

}
