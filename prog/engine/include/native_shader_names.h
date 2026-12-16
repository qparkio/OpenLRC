#pragma once
#include "native_shader_globals.h"
#include <stdexcept>

namespace dagor_native::shaders {
// Relocated 00934548..54 and the string allocator provider 009B6A34. This is
// explicit host ownership, not a declaration of an original allocator vtable.
struct ShaderNameRegistry {
    lrc::foundation::RawStorage storage;
    lrc::foundation::ContainerAllocator* records=nullptr;
    lrc::foundation::ContainerAllocator* strings=nullptr;
    void* capacityContext=nullptr;
    bool (*hasCapacity)(void*,void*,std::uint32_t bytes)=nullptr; // native allocator +1C
};
class InvalidShaderNameCapacity final:public std::logic_error {
public:InvalidShaderNameCapacity():std::logic_error("native shader-name growth stores bool 1 as data pointer"){}
};
// Case-sensitive interning, including empty strings; there is no reference
// count or remove-one operation in this registry. Names are valid C strings.
std::int32_t InternShaderName(ShaderNameRegistry&,const char*); //00646BAC
void ClearShaderNames(ShaderNameRegistry&); //00646EB4
} // namespace dagor_native::shaders
