#pragma once
#include "MaterialElementHostOwner.h"
#include "MaterialMeshChannels.h"

namespace dagor_native::shaders {

struct MaterialElementAcquireRuntime {
    ShaderVariantValueRuntime& variants;
    const ShaderNameRegistry& names;
    MaterialElementRuntime& elements;
    MaterialElementHostMemory& memory;
};

// Actual entry 0065286C; a borrowed result. Native invalid slot/code spans and
// reentrant lifetime violations remain outside this host composition domain.
lrc::foundation::DObject* AcquireMaterialElement(
    MaterialElementAcquireRuntime&, ShaderMaterial&,
    const ShaderValueTable<MaterialVariantOverride>*, const void* unused = nullptr,
    MaterialElementProgress* progress = nullptr);

} // namespace dagor_native::shaders
