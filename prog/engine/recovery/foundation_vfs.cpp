#include "foundation_vfs.h"
#include <cstring>
#include <new>

namespace lrc::foundation {
FileSystemRegistry::FileSystemRegistry(ContainerAllocator& allocator,
        FileDescriptorHeap descriptorHeap, FileSearchWorkspace& workspace) noexcept
    : allocator_(&allocator), descriptorHeap_(descriptorHeap), workspace_(workspace) {
    static_assert(sizeof(RegisteredFileSystem*) == 4, "original registry contains x86 pointers");
    static_assert(sizeof(FileHandle) == 8, "original descriptors have two x86 words");
}
FileSystemRegistry::~FileSystemRegistry() { Clear(); }
RegisteredFileSystem* FileSystemRegistry::At(std::int32_t index) const noexcept {
    return reinterpret_cast<RegisteredFileSystem**>(entries_.data)[index];
}
RegisteredFileSystem* FileSystemRegistry::Register(RegisteredFileSystem* filesystem,
                                                 std::int32_t priority) {
    if (!filesystem || !filesystem->IsReady()) return nullptr;
    std::int32_t index;
    if (priority == 0) {
        index = entries_.count;
        if (entries_.count + 1 > entries_.capacity) {
            const auto requested = static_cast<std::uint32_t>((entries_.count + 8) / 8 * 8) * 4;
            auto* replacement = static_cast<unsigned char*>(allocator_->reallocate(
                allocator_->context, entries_.data, requested));
            const auto actual = allocator_->getSize(allocator_->context, replacement);
            if (!replacement) {
                index = InsertRecords(entries_, *allocator_, entries_.count, 1, 4, &filesystem, 8);
                return index < 0 ? nullptr : filesystem;
            }
            entries_.data = replacement;
            entries_.capacity = static_cast<std::int32_t>(actual / 4);
        }
        reinterpret_cast<RegisteredFileSystem**>(entries_.data)[entries_.count++] = filesystem;
    } else if (priority == 1) {
        index = InsertRecords(entries_, *allocator_, 0, 1, 4, &filesystem, 8);
    } else return nullptr; // readiness was still queried before this branch
    return index < 0 ? nullptr : filesystem;
}
void FileSystemRegistry::Clear() {
    for (std::int32_t index = 0; index < entries_.count; ++index)
        if (auto* filesystem = At(index)) filesystem->Destroy();
    if (entries_.data) allocator_->release(allocator_->context, entries_.data);
    entries_ = {};
}
FileHandle* FileSystemRegistry::Open(const char* name, std::uint32_t flags) {
    // Exactly one leading slash is removed, not every slash or a drive prefix.
    if (*name == '\\' || *name == '/') ++name;
    auto* storage = descriptorHeap_.allocate(descriptorHeap_.context, 8);
    if (!storage) return nullptr;
    auto* descriptor = new (storage) FileHandle; // native allocation bytes remain uninitialized
    for (std::int32_t index = 0; index < entries_.count; ++index) {
        if (auto* filesystem = At(index)) {
            const auto id = filesystem->Open(name, flags);
            // Native stores even failed -1 results in the allocated descriptor.
            descriptor->id = id;
            if (id != 0xffffffffu) {
                // Re-read the registry slot AFTER Open: a callback may replace
                // the registered filesystem or relocate the complete array.
                new (descriptor) FileHandle{At(index), id};
                if (observer_.opened) observer_.opened(observer_.context, name, flags);
                return descriptor;
            }
        }
    }
    descriptorHeap_.release(descriptorHeap_.context, descriptor);
    return nullptr;
}
bool FileSystemRegistry::Close(FileHandle* descriptor) {
    if (!descriptor) return false;
    auto* filesystem = static_cast<RegisteredFileSystem*>(descriptor->filesystem);
    if (!filesystem->Close(descriptor->id)) return false;
    descriptorHeap_.release(descriptorHeap_.context, descriptor);
    return true;
}
std::int32_t FileSystemRegistry::GetSize(FileHandle& descriptor) {
    return static_cast<RegisteredFileSystem*>(descriptor.filesystem)->GetSize(descriptor.id);
}
bool FileSystemRegistry::FindFirst(const char* pattern, std::uint32_t flags, FileSearch* result) {
    if (!result) return false;
    result->filesystemIndex = -1;
    std::strncpy(result->pattern, pattern, 227);
    result->pattern[227] = '\0';
    result->flags = flags & 0xff;
    for (std::int32_t index = 0; index < entries_.count; ++index) {
        if (auto* filesystem = At(index)) {
            // First search gets the full query and flags. Subsequent backends
            // reached through FindNext receive the truncated saved versions.
            if (filesystem->FindFirst(pattern, flags, *result)) {
                result->filesystemIndex = index;
                return true;
            }
        }
    }
    return false;
}
bool FileSystemRegistry::FindNext(FileSearch& result) {
    // Native requires a valid current filesystem; unlike FindClose it has no
    // index guard. Caller must not FindNext after failed FindFirst/Clear.
    if (At(result.filesystemIndex)->FindNext(result)) return true;
    workspace_.temporary = result;
    for (auto index = result.filesystemIndex + 1; index < entries_.count; ++index) {
        if (auto* filesystem = At(index)) {
            if (filesystem->FindFirst(result.pattern, result.flags & 0xff, workspace_.temporary)) {
                At(result.filesystemIndex)->FindClose(result);
                result = workspace_.temporary;
                result.filesystemIndex = index;
                return true;
            }
        }
    }
    // No later match: current search remains open; caller must close it.
    return false;
}
std::int32_t FileSystemRegistry::FindClose(FileSearch& result) {
    if (result.filesystemIndex < 0 || result.filesystemIndex >= entries_.count) return 0;
    return At(result.filesystemIndex)->FindClose(result);
}
} // namespace lrc::foundation
