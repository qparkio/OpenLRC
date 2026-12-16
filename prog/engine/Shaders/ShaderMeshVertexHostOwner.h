#pragma once
#include "ShaderMeshVertexData.h"

namespace dagor_native::shaders {

struct ShaderMeshVertexHostMemory {
    lrc::foundation::ContainerAllocator*& temporary;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
};

// Builder 0064864E requests 0x5C through current 009B6A28. The semantic host
// object uses separately aligned storage, then executes the recovered ctor.
GlobalVertexDataSrc* ConstructOwnedShaderMeshVertexData(
    ShaderMeshVertexHostMemory&, ShaderVertexDataRuntime&,
    const ShaderValueTable<ShaderVertexChannel>&);

} // namespace dagor_native::shaders
