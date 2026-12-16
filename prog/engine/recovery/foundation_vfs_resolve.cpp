#include "foundation_vfs.h"

namespace lrc::foundation {
bool FileSystemRegistry::ResolvePhysicalPath(StringBuffer& name,
        ContainerAllocator& temporaryStrings) {
    for (std::int32_t index=0;index<Count();++index) {
        auto* filesystem=At(index);
        if (!filesystem || filesystem->IsArchive()) continue;
        // Both callbacks can replace the current registry slot. The native
        // routine reloads it, and the potentially changed input String, again.
        filesystem=At(index);
        if (!filesystem->Exists(name.CStr())) continue;
        StringBuffer result(temporaryStrings);
        At(index)->GetPhysicalPath(name.CStr(),result);
        name.Assign(result.CStr());
        // Native success describes finding a readable physical backend. It
        // remains true for an empty result and for failed output reallocation.
        return true;
    }
    return false;
}
}
