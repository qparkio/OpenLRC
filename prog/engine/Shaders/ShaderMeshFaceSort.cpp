#include "ShaderMeshFaceSort.h"
namespace dagor_native::shaders {
bool SortShaderMeshFaces(ShaderMeshPermutationRuntime& runtime,ShaderMeshFaceOrderRuntime& context,ShaderMeshPermutationInput& input) {
    // Original captures the temporary allocator before reading the face count.
    auto& allocator=*runtime.temporaryArrays;
    std::int32_t* indices=nullptr;
    const auto count=input.faces.storage.count;
    if(count>0){indices=static_cast<std::int32_t*>(allocator.reallocate(allocator.context,nullptr,static_cast<std::uint32_t>(count)*4));allocator.getSize(allocator.context,indices);if(!indices)return false;}
    struct Owner {lrc::foundation::ContainerAllocator& allocator;std::int32_t* pointer;~Owner(){if(pointer)allocator.release(allocator.context,pointer);}} owner{allocator,indices};
    for(std::int32_t i=0;i<count;++i)indices[i]=i;
    context.faces=reinterpret_cast<const ShaderMeshInputFace*>(input.faces.storage.data);
    if(indices && count>=2)SortShaderMeshFaceIndices(context,indices,count);
    return PermuteShaderMeshFaces(runtime,input,indices,0,-1);
}
}
