#include "ApplicationCommandNames.h"
#include <algorithm>
#include <cstring>

namespace lrc::core {
void ConstructCommandName(console::ConsoleStoredString& result, foundation::ContainerAllocator*& current,
                          const char* text) {
    result = {{}, current};
    if (!text) return;
    // Null construction leaves count zero; assignment of null would instead
    // allocate a one-byte empty string, so those are not interchangeable.
    auto& allocator = *result.allocator;
    const auto count = static_cast<std::uint32_t>(std::strlen(text) + 1);
    auto* data = static_cast<unsigned char*>(allocator.reallocate(allocator.context, nullptr, count));
    const auto capacity = allocator.getSize(allocator.context, data);
    if (!data) return;
    result.bytes = {static_cast<std::int32_t>(capacity), static_cast<std::int32_t>(count), data};
    std::memcpy(data, text, count);
}

namespace {
void CopyName(console::ConsoleStoredString& destination, const console::ConsoleStoredString& source) {
    destination.allocator = source.allocator;
    destination.bytes.count = destination.bytes.capacity = 0;
    auto& allocator = *source.allocator;
    const auto count = source.bytes.count;
    unsigned char* data = nullptr;
    std::uint32_t capacity = 0;
    if (count) {
        data = static_cast<unsigned char*>(allocator.allocate(allocator.context, count));
        capacity = allocator.getSize(allocator.context, data);
    }
    destination.bytes.data = data;
    if (count && !data) return;
    destination.bytes.count = count;
    destination.bytes.capacity = static_cast<std::int32_t>(capacity);
    if (count) std::memcpy(data, source.bytes.data, count);
}
void Append(console::ConsoleStringArray& output, const console::ConsoleStoredString& value,
            CommandNameResize resize) {
    auto& storage = output.strings;
    auto index = storage.count;
    if (storage.count + 1 > storage.capacity) {
        const auto bytes = static_cast<std::uint32_t>(std::max(storage.count + 1, storage.capacity + 8)) * 16u;
        auto& allocator = *output.allocator;
        void* old = storage.data;
        const auto grown = static_cast<std::uint8_t>(resize.resizeInPlace(resize.context, allocator, old, bytes));
        const auto actual = allocator.getSize(allocator.context, old);
        if (grown) {
            // 006CC5BB truncates the resize return to BL, then 006CC5D4
            // stores that byte as the data pointer. It does NOT retain old.
            // Windows cannot supply readable records at addresses 1..255.
            // Preserve the observable metadata and stop at this original
            // invalid-memory boundary instead of silently fixing the defect.
            index = storage.count;
            storage.capacity = static_cast<std::int32_t>(actual >> 4);
            storage.data = reinterpret_cast<unsigned char*>(std::uintptr_t(grown));
            storage.count = index + 1;
            throw InvalidCommandNameStorage{grown};
        }
        index = foundation::InsertRecords(storage, allocator, storage.count, 1, 16, &value, 8);
        if (index < 0) return;
    } else {
        ++storage.count;
    }
    CopyName(reinterpret_cast<console::ConsoleStoredString*>(storage.data)[index], value);
}
}

void AppendMainCommandNames(console::ConsoleStringArray& output, foundation::ContainerAllocator*& current,
                           CommandNameResize resize) {
    // Original order, including sndinfo (advertised but not handled) and the
    // absence of nodebugtex/debugmark (handled but not advertised).
    static const char* const names[] = {
        "texinfo", "quit", "fatality", "gpfault", "stkoverflow", "intdbz", "floatdbz", "reloadui",
        "screenshot", "screenshotfmt", "screenmovie", "cubeshot", "logwarn", "logerr", "startlog",
        "closelog", "restart", "drawfps", "markmem", "unmarkmem", "memspoil", "memleaks", "meminfo",
        "logmeminfo", "d3dinfo", "sndinfo", "logcharmap", "resettex", "gamma", "shadows", "debugtex"
    };
    for (const char* name : names) {
        console::ConsoleStoredString temporary;
        ConstructCommandName(temporary, current, name);
        Append(output, temporary, resize);
        if (temporary.bytes.data) temporary.allocator->release(temporary.allocator->context, temporary.bytes.data);
    }
}

void DeleteMainConsoleProcessor(console::ProcessorRecord* record, std::uint32_t flags,
                                foundation::ContainerAllocator& heap) {
    console::DestroyProcessorBase(*record);
    if (flags & 1) heap.release(heap.context, record);
}
}
