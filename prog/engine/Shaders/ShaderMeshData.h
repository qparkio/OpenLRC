#pragma once
#include "ShaderMeshVertexData.h"

namespace dagor_native::shaders {
struct ShaderMeshDataEntry {
    lrc::foundation::DObject* material; //+00, owned
    std::uint32_t property04;
    lrc::foundation::DObject* vertexData; //+08, owned GlobalVertexDataSrc in build
    std::uint32_t properties0c[6];
};
class ShaderMeshData {
public:
    explicit ShaderMeshData(lrc::foundation::ContainerAllocator*& temporaryArrays); //00647D78
    ~ShaderMeshData() noexcept(false); //00647E68
    ShaderMeshData(const ShaderMeshData&)=delete;
    ShaderMeshData& operator=(const ShaderMeshData&)=delete;
    ShaderValueTable<ShaderMeshDataEntry> entries00,entries10;
};
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderMeshDataEntry)==36 && offsetof(ShaderMeshDataEntry,vertexData)==8);
static_assert(sizeof(ShaderMeshData)==32 && offsetof(ShaderMeshData,entries10)==16);
#endif
}
