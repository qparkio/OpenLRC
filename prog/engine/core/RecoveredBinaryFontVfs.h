#pragma once
#include "RecoveredBinaryFont.h"
#include "../recovery/foundation_vfs.h"
namespace lrc::fonts {
inline BinaryFontFiles BinaryFontFilesFromRegistry(foundation::FileSystemRegistry& registry) {
    return {&registry,
        [](void* p,const char* name,std::uint32_t flags){return static_cast<foundation::FileSystemRegistry*>(p)->Open(name,flags);},
        [](void* p,foundation::FileHandle& file){return static_cast<foundation::FileSystemRegistry*>(p)->GetSize(file);},
        [](void* p,foundation::FileHandle* file){return static_cast<foundation::FileSystemRegistry*>(p)->Close(file);}};
}
}
