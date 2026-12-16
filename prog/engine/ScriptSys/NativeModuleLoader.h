#pragma once
#include "NativeModuleVfs.h"
#include "../recovery/foundation_string_format.h"

namespace dagor::script {
// 00584EE8 remains a separate module-interface producer. The caller supplies
// that operation explicitly; there is no assumed-success initialization here.
struct NativeModuleInterfaceInitializer {
    void* context;
    void (*ensure)(void*);
};
class NativeModuleLoader {
public:
    NativeModuleLoader(NativeModuleRegistry& modules,lrc::foundation::FileSystemRegistry& files,
        lrc::foundation::ContainerAllocator*& currentStrings,lrc::foundation::FormatWorkspace& formatting,
        NativeModuleInterfaceInitializer initializer)
        :modules_(modules),files_(files),currentStrings_(currentStrings),formatting_(formatting),interface_(initializer) {}
    int load(const char* path); // 00584964: formats path.pdl, real VFS flags 0x11
    int load(const char* path,NativeModuleInput&,std::int32_t length); // 00584BC4
private:
    void formatName(lrc::foundation::StringBuffer&,const char* path);
    NativeModuleRegistry& modules_;
    lrc::foundation::FileSystemRegistry& files_;
    lrc::foundation::ContainerAllocator*& currentStrings_;
    lrc::foundation::FormatWorkspace& formatting_;
    NativeModuleInterfaceInitializer interface_;
};
} // namespace dagor::script
