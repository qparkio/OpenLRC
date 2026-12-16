#pragma once
#include "MaterialElement.h"

namespace dagor_native::shaders {

// Host composition only. The native allocation remains a distinct 0x9C-byte
// reservation; its bytes cannot hold the larger semantic ShaderElement.
struct MaterialElementHostMemory {
    lrc::foundation::ContainerAllocator*& permanent;
    void* deleteContext;
    void (*globalDelete)(void*, void*);

};

ShaderElement* ConstructOwnedMaterialElement(
    MaterialElementHostMemory&, MaterialElementRuntime&, MaterialElementCode&,
    ShaderMaterial&, const void* unused, MaterialElementProgress*);

// Used by actual lazy acquisition: code selection occurs after reservation,
// preserving possible allocator callbacks that replace the description.
ShaderElement* ConstructOwnedMaterialElementByCodeId(
    MaterialElementHostMemory&, MaterialElementRuntime&, std::int32_t codeId,
    ShaderMaterial&, const void* unused, MaterialElementProgress*);

} // namespace dagor_native::shaders
