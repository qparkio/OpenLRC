#include "ShaderMeshChannelCollector.h"
#include <cstring>
#include <exception>

namespace dagor_native::shaders {
namespace {

template<class T>
std::int32_t Append(ShaderValueTable<T>& table) {
    const auto originalCount = table.storage.count;
    const auto requestedCount = originalCount + 1;
    if (requestedCount <= table.storage.capacity) {
        table.storage.count = requestedCount;
        return originalCount;
    }

    const auto reservedCount = (requestedCount + 31) / 32 * 32;
    auto& allocator = *table.allocator;
    auto* data = static_cast<unsigned char*>(allocator.reallocate(
        allocator.context, table.storage.data, std::uint32_t(reservedCount) * sizeof(T)));
    const auto bytes = allocator.getSize(allocator.context, data);
    if (data) {
        table.storage.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
        table.storage.data = data;
        const auto index = table.storage.count;
        ++table.storage.count;
        return index;
    }

    return lrc::foundation::InsertRecords(table.storage, allocator, originalCount,
                                          1, sizeof(T), nullptr, 32);
}

template<class T>
T& Record(ShaderValueTable<T>& table, std::int32_t index) {
    if (!table.storage.data || index < 0 || index >= table.storage.capacity)
        throw ShaderMeshChannelCollectorBoundary();
    return table[index];
}

template<class T>
void Release(ShaderValueTable<T>& table) {
    if (table.storage.data)
        table.allocator->release(table.allocator->context, table.storage.data);
    table.storage = {};
}

} // namespace

ShaderMeshChannelCollector::ShaderMeshChannelCollector(
    lrc::foundation::ContainerAllocator*& temporary) {
    auto* captured = temporary;
    channels.allocator = captured;
    vertexChannels.allocator = captured;
}

ShaderMeshChannelCollector::~ShaderMeshChannelCollector() {
    if (std::uncaught_exceptions())
        return;
    Release(vertexChannels);
    Release(channels);
}

void ShaderMeshChannelCollector::ResetCounts() noexcept {
    channels.storage.count = 0;
    vertexChannels.storage.count = 0;
}

void ShaderMeshChannelCollector::Add(
    std::int32_t first, std::int32_t second, std::int32_t third,
    std::int32_t fourth, std::int32_t fifth, std::int32_t sixth) {
    const MaterialMeshChannel value{{first, second, third, fourth, fifth, sixth}};
    for (std::int32_t index = 0; index < channels.storage.count; ++index) {
        if (!std::memcmp(Record(channels, index).words, value.words, sizeof(value)))
            return;
    }

    const auto channelIndex = Append(channels);
    Append(vertexChannels);
    auto& channel = Record(channels, channelIndex);
    channel = value;
    auto& vertex = Record(vertexChannels, channelIndex);
    std::memcpy(vertex.words, &channel.words[2], sizeof(vertex));
}

} // namespace dagor_native::shaders
