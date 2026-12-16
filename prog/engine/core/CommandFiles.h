#pragma once
#include "CommandDispatcher.h"
#include "../recovery/foundation_vfs.h"

namespace lrc::console {

struct CommandFileAccess {
    void* context;
    foundation::FileHandle* (*open)(void*, const char*, std::uint32_t flags);
    std::int32_t (*size)(void*, foundation::FileHandle&);
    std::int32_t (*read)(void*, foundation::FileHandle&, void*, std::int32_t);
    bool (*close)(void*, foundation::FileHandle*);
};

// Composition adapter to the already recovered VFS and file functions.
CommandFileAccess MakeCommandFileAccess(foundation::FileSystemRegistry&) noexcept;

bool ExecuteCommandFile(const char* filename, CommandDispatcher& commands,
                        CommandFileAccess files,
                        foundation::ContainerAllocator*& temporaryAllocator,
                        Output output); // 0067D79C

} // namespace lrc::console
