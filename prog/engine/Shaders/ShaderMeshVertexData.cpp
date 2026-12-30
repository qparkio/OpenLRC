#include "ShaderVertexStreams.h"
#include <new>
#include "../include/native_shader_functions.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
template <class T>
void InitializeVertexArray(ShaderValueTable<T>& table, lrc::foundation::ContainerAllocator* allocator) {
    table.storage = {};
    table.allocator = allocator;
}
template <class T> void ReleaseVertexArray(ShaderValueTable<T>& table) {
    if (table.storage.data) table.allocator->release(table.allocator->context, table.storage.data);
}
template <class T>
void LoadVertexArray(ShaderValueTable<T>& table, lrc::foundation::ByteInput& input,
                     std::int32_t& serializedCount) {
    input.Read(&serializedCount, sizeof(serializedCount));
    const auto count = serializedCount;
    if (count < 0 || count > INT32_MAX / std::int32_t(sizeof(T)))
        throw lrc::foundation::StreamError("Invalid vertex array size");
    const auto bytes = static_cast<std::int32_t>(count * sizeof(T));
    auto& storage = table.storage;
    if (count > storage.capacity) {
        auto& alloc = *table.allocator;
        auto* data = static_cast<unsigned char*>(alloc.reallocate(alloc.context, storage.data, bytes));
        if (!data) throw std::bad_alloc();
        storage.data = data;
        storage.capacity = static_cast<std::int32_t>(alloc.getSize(alloc.context, data) / sizeof(T));
    }
    storage.count = count;
    if (count) input.Read(storage.data, bytes);
}
} // namespace
GlobalVertexDataSrc::GlobalVertexDataSrc(ShaderVertexDataRuntime& runtime) : DObject(runtime.objects) {
    InitializeVertexArray(vertices, runtime.temporaryArrays);
    InitializeVertexArray(indices16, runtime.temporaryArrays);
    InitializeVertexArray(indices32, runtime.temporaryArrays);
    vertexCount = 0;
    property40 = 0;
    property44 = 0;
    InitializeVertexArray(channels, runtime.temporaryArrays);
    property58 = 0;
}
GlobalVertexDataSrc::GlobalVertexDataSrc(ShaderVertexDataRuntime& runtime, const ShaderVertexChannel* source,
                                         std::int32_t count)
    : GlobalVertexDataSrc(runtime) {
    auto& allocator = *channels.allocator;
    const auto requested = std::uint32_t(count) * std::uint32_t(sizeof(ShaderVertexChannel));
    auto* data = static_cast<unsigned char*>(allocator.allocate(allocator.context, requested));
    const auto bytes = allocator.getSize(allocator.context, data);
    if (data) {
        if (channels.storage.data) allocator.release(allocator.context, channels.storage.data);
        channels.storage = {static_cast<std::int32_t>(bytes / sizeof(ShaderVertexChannel)), count, data};
        if (requested) std::memcpy(data, source, requested);
    }
    for (std::int32_t i = 0; i < channels.storage.count; ++i)
        property58 = static_cast<std::int32_t>(std::uint32_t(property58) +
                                               ShaderParameterStorageSize(channels[i].words[0]));
}
GlobalVertexDataSrc::~GlobalVertexDataSrc() noexcept(false) {
    ReleaseVertexArray(channels);
    ReleaseVertexArray(indices32);
    ReleaseVertexArray(indices16);
    ReleaseVertexArray(vertices);
}
const char* GlobalVertexDataSrc::ClassName() const {
    return "GlobalVertexDataSrc";
}
void GlobalVertexDataSrc::BindHostDeletion(void* context,
                                           void (*destroy)(void*, GlobalVertexDataSrc&)) noexcept {
    hostDeleteContext_ = context;
    hostDelete_ = destroy;
}
void GlobalVertexDataSrc::DeleteThis() {
    if (hostDelete_)
        hostDelete_(hostDeleteContext_, *this);
    else
        lrc::foundation::DObject::DeleteThis();
}
void GlobalVertexDataSrc::Load(lrc::foundation::ByteInput& input) {
    std::int32_t scratch;
    VertexStreams(*this).Load(input, scratch);
}

void ShaderVertexStreams::Load(lrc::foundation::ByteInput& input, std::int32_t& serializedCount) {
    LoadVertexArray(vertices, input, serializedCount);
    LoadVertexArray(indices16, input, serializedCount);
    input.Read(&vertexCount, 4);
    input.Read(&faceCount, 4);
    input.Read(&stride, 4);
    input.Read(&flags, 4);
    LoadVertexArray(channels, input, serializedCount);
    if (!indices16.storage.count && vertexCount >= 0xffff) LoadVertexArray(indices32, input, serializedCount);
}
} // namespace dagor_native::shaders
