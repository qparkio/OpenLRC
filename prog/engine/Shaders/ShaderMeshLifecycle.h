#pragma once
#include "MaterialObject.h"
#include "ShaderMeshData.h"
#include "ShaderMeshGpuData.h"
#include "RenderElementCache.h"
#include "../recovery/foundation.h"

namespace dagor_native::shaders {

struct ShaderMeshGeometryTables {
    ShaderValueTable<RenderCachedGeometry> first, second;
};

struct ShaderMeshAuxiliaryRow {
    std::uint32_t property00;
    ShaderValueTable<std::uint32_t> values;
};

struct ShaderMeshInputRuntime {
    std::int32_t& loadCount; // shared original scratch word 009BA3E8
};

struct ShaderMeshSubmissionRuntime {
    RenderElementCacheRuntime& cache;
    ShaderMeshDeclarationRuntime& vertices;
    void* context;
    std::int32_t (*materialDynamicTexture)(void*, ShaderMaterial&); // material virtual +2C
    void (*renderImmediate)(void*, ShaderElement&, std::int32_t firstVertex,
        std::int32_t vertices, std::int32_t firstFace, std::int32_t faces); // element virtual +24
};

class ShaderMeshLifecycleStorageBoundary : public std::runtime_error {
public:
    ShaderMeshLifecycleStorageBoundary()
        : std::runtime_error("original shader mesh lifecycle reaches invalid storage") {}
};

// Native material virtual +70 is supplied explicitly. It is not the vtable
// of the host ShaderMaterial/DObject classes.
struct ShaderMeshParameterProvider {
    void* context;
    std::uint8_t (*setParameter)(void*, lrc::foundation::DObject&,
        std::int32_t parameter, const void* value);
};

struct ShaderMeshObjectWriter {
    void* context;
    std::uint32_t (*materialIndex)(void*, lrc::foundation::DObject*); // native +00
    std::uint32_t (*vertexIndex)(void*, lrc::foundation::DObject*); // native +08
    void (*visitVertices)(void*, lrc::foundation::DObject*); // native +04
};

struct ShaderMeshObjectReader {
    void* context;
    lrc::foundation::DObject* (*material)(void*, std::uint32_t); // native +00
    lrc::foundation::DObject* (*vertices)(void*, std::uint32_t); // native +04
};

struct ShaderMeshVertexFactoryEntry {
    GlobalVertexData* vertices;
    lrc::foundation::DObject* source;
};

struct ShaderMeshVertexFactory {
    void* context;
    GlobalVertexData* (*resolve)(void*, lrc::foundation::DObject*, std::int32_t);
};

struct ShaderMeshBuildRuntime {
    lrc::foundation::ContainerAllocator*& objects; // 009B6A38, default factory reservation
    lrc::foundation::ContainerAllocator*& temporary; // 009B6A28
    void* context;
    ShaderElement* (*acquireElement)(void*, ShaderMaterial&, std::uint32_t first,
        std::uint32_t second, std::uint32_t third); // material virtual +5C
    GlobalVertexData* (*resolveDefault)(void*, ShaderValueTable<ShaderMeshVertexFactoryEntry>&,
        lrc::foundation::DObject*, std::int32_t); // external actual 0041B278
    void (*globalDelete)(void*, void*); // 007A792C
};

void BuildShaderMeshGeometry(ShaderMeshBuildRuntime&, ShaderMeshGeometryTables&,
    std::uint32_t& totalFaces, ShaderMeshData&, std::uint32_t first,
    std::uint32_t second, ShaderMeshVertexFactory*, std::uint32_t third); // 0064C4C4
void BuildShaderMeshGeometryWithDefaults(ShaderMeshBuildRuntime&, ShaderMeshGeometryTables&,
    std::uint32_t& totalFaces, ShaderMeshData&, std::uint32_t first,
    std::uint32_t second, std::uint32_t third); // 0064C4A8
void AppendShaderMeshVertexSlice(lrc::foundation::EngineDiagnostics&, GlobalVertexDataSrc& destination,
    GlobalVertexDataSrc& source, std::int32_t firstVertex, std::int32_t vertices,
    std::int32_t firstIndex, std::int32_t faces, std::int32_t property44Increment); // 0064B960

void WriteShaderMeshInputRow(ShaderMeshDataEntry&, lrc::foundation::ByteOutput&,
    ShaderMeshObjectWriter&); // 0064BE94
void WriteShaderMeshInput(ShaderMeshData&, lrc::foundation::ByteOutput&,
    ShaderMeshObjectWriter&); // 0064B254
void ReadShaderMeshInputRow(ShaderMeshDataEntry&, lrc::foundation::ByteInput&,
    ShaderMeshObjectReader&); // 0064BF70
void VisitShaderMeshInputVertices(ShaderMeshData&, ShaderMeshObjectWriter&); // 0064B8EC
void ReadShaderMeshInput(ShaderMeshInputRuntime&, ShaderMeshData&,
    lrc::foundation::ByteInput&, ShaderMeshObjectReader&); // 0064B2F4
void DestroyShaderMeshAuxiliaryRows(ShaderValueTable<ShaderMeshAuxiliaryRow>&); // 0064B1B0
std::int32_t ShaderMeshVertexDeclaration(const GlobalVertexData&,
    const ShaderMeshDeclarationRuntime&); // 0064C1C4
std::int32_t ShaderMeshVertexStride(const GlobalVertexData&,
    const ShaderMeshDeclarationRuntime&); // 0064C1D0
void BindShaderMeshVertices(GlobalVertexData&, ShaderMeshDeclarationRuntime&); // 0064C0E0
void SubmitShaderMeshGeometryTable(ShaderMeshSubmissionRuntime&,
    ShaderValueTable<RenderCachedGeometry>&); // 0064CE08
void SubmitFirstShaderMeshGeometry(ShaderMeshSubmissionRuntime&,
    ShaderMeshGeometryTables&); // 0064CE00
void SubmitSecondShaderMeshGeometry(ShaderMeshSubmissionRuntime&,
    ShaderMeshGeometryTables&); // 0064D084

void DestroyShaderMeshGeometryTable(ShaderValueTable<RenderCachedGeometry>&); // 0064C1DC
void DestroyShaderMeshGeometryTables(ShaderMeshGeometryTables&); // 0064C2D4
std::uint32_t SetShaderMeshInputParameter(ShaderMeshParameterProvider&,
    ShaderMeshData&, std::int32_t, const void*); // 0064B84C
std::uint32_t SetShaderMeshGeometryParameter(ShaderMeshParameterProvider&,
    ShaderMeshGeometryTables&, std::int32_t, const void*); // 0064D090

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(ShaderMeshGeometryTables) == 32);
static_assert(sizeof(ShaderMeshAuxiliaryRow) == 20);
static_assert(offsetof(ShaderMeshAuxiliaryRow, values) == 4);
#endif

} // namespace dagor_native::shaders
