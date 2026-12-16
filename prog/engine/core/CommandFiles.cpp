#include "CommandFiles.h"

namespace lrc::console {
namespace {
bool IsLineSeparator(unsigned char byte) noexcept {
    return byte == '\n' || byte == '\r' || byte == 0x1a;
}
} // namespace

CommandFileAccess MakeCommandFileAccess(foundation::FileSystemRegistry& registry) noexcept {
    return {&registry,
        [](void* context, const char* name, std::uint32_t flags) {
            return static_cast<foundation::FileSystemRegistry*>(context)->Open(name, flags);
        },
        [](void* context, foundation::FileHandle& handle) {
            return static_cast<foundation::FileSystemRegistry*>(context)->GetSize(handle);
        },
        [](void*, foundation::FileHandle& handle, void* destination, std::int32_t bytes) {
            return foundation::ReadFile(handle, destination, bytes);
        },
        [](void* context, foundation::FileHandle* handle) {
            return static_cast<foundation::FileSystemRegistry*>(context)->Close(handle);
        }};
}

bool ExecuteCommandFile(const char* filename, CommandDispatcher& commands,
    CommandFileAccess files, foundation::ContainerAllocator*& temporaryAllocator, Output output) {
    output.formatString(output.context, "\nProcessing commands from %s", filename);
    auto* handle = files.open(files.context, filename, 1);
    if (!handle) {
        output.print(output.context, "\nCan't open file");
        return false;
    }
    const auto size = files.size(files.context, *handle);
    if (size < 0) {
        files.close(files.context, handle);
        output.print(output.context, "\nError reading file");
        return false;
    }
    auto* bytes = static_cast<char*>(temporaryAllocator->allocate(
        temporaryAllocator->context, static_cast<std::uint32_t>(size) + 1));
    if (!bytes) {
        files.close(files.context, handle);
        output.print(output.context, "\nNot enough memory");
        return false;
    }
    if (files.read(files.context, *handle, bytes, size) != size) {
        temporaryAllocator->release(temporaryAllocator->context, bytes);
        files.close(files.context, handle);
        output.print(output.context, "\nError reading file");
        return false;
    }
    files.close(files.context, handle);
    for (std::int32_t position = 0; position < size; ++position) {
        if (IsLineSeparator(static_cast<unsigned char>(bytes[position]))) continue;
        auto* command = bytes + position;
        while (position < size && !IsLineSeparator(static_cast<unsigned char>(bytes[position])))
            ++position;
        bytes[position] = '\0';
        commands.Execute(command);
    }
    temporaryAllocator->release(temporaryAllocator->context, bytes);
    return true;
}

} // namespace lrc::console
