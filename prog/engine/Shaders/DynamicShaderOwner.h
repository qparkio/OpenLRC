#pragma once
#include "ShaderMeshLifecycle.h"
#include <array>

namespace dagor_native::shaders {

struct DynamicShaderParameter {
    std::array<std::uint32_t, 4> words;
};

struct DynamicShaderOwner {
    ShaderMeshGeometryTables geometry; // +00
    std::uint32_t property20;
    ShaderValueTable<std::int32_t> remap; // +24
    std::uint32_t property34, property38;
    ShaderValueTable<DynamicShaderParameter> parameters; // +3C
};

struct DynamicShaderInput {
    ShaderMeshData& geometry;
    ShaderValueTable<std::int32_t>& remap;
    std::uint32_t& property30;
    std::uint32_t& property34;
};

struct DynamicShaderOwnedPair {
    lrc::foundation::DObject* first;
    lrc::foundation::DObject* second;
};

struct DynamicShaderOwnerRuntime {
    lrc::foundation::ContainerAllocator*& permanent; // 009B6A30
    ShaderMeshSubmissionRuntime& submission;
    void* context;
    void (*setVertexParameters)(void*, ShaderMaterial&,
        ShaderValueTable<DynamicShaderParameter>&); // material virtual +78
    void (*globalDelete)(void*, void*); // original 007A792C; construction failure cleanup
    std::uint8_t (*resizeInPlace)(void*, lrc::foundation::ContainerAllocator&,
        void*, std::uint32_t); // allocator virtual +1C
};

struct DynamicShaderRemapProvider {
    void* context;
    double (*lookup)(void*, std::int32_t); // provider virtual +1C; x87 result discarded
};

// The DataBlock subsystem and material virtuals are explicit dependencies;
// these callbacks do not describe a host vtable or recover their callees.
struct DynamicShaderMaterialProvider {
    lrc::foundation::ContainerAllocator*& permanent;
    lrc::foundation::EngineDiagnostics& diagnostics;
    void* context;
    void* (*constructBlock)(void*, void* nativeReservation); // 00698448, native 0x8C
    void (*loadBlock)(void*, void*, const char*); // block virtual +28
    ShaderMaterial* (*createMaterial)(void*, void*, std::uint32_t flags); // 00650DD4, EDX=0
    void (*releaseBlock)(void*, void*); // 00697DCC
    std::uint8_t (*setChannels)(void*, ShaderMaterial&, std::uint32_t,
        std::int32_t, const ShaderVertexChannel*); // material virtual +60
    void (*materialName)(void*, ShaderMaterial&, ShaderGlobalText&); // material virtual +84
    ShaderElement* (*acquireElement)(void*, ShaderMaterial&, std::uint32_t,
        std::uint32_t, std::uint32_t); // material virtual +5C
    void (*globalDelete)(void*, void*); // original cdecl 00401000 -> 007A792C
};

void InitializeDynamicShaderOwner(DynamicShaderOwnerRuntime&, DynamicShaderOwner&); // 008956E0
void DestroyDynamicShaderOwner(DynamicShaderOwner&); // 00895714
void SubmitFirstDynamicShaderGeometry(DynamicShaderOwnerRuntime&, DynamicShaderOwner&); // 00895CF4
void SubmitSecondDynamicShaderGeometry(DynamicShaderOwnerRuntime&, DynamicShaderOwner&); // 00895D50
void InitializeDynamicShaderParameters(DynamicShaderOwner&, DynamicShaderRemapProvider&); // 00895DAC
void ReadDynamicShaderInput(ShaderMeshInputRuntime&, DynamicShaderInput&,
    lrc::foundation::ByteInput&, ShaderMeshObjectReader&); // 0089563C
void ResetDynamicShaderOwnedPair(DynamicShaderOwnedPair&); // 00895E68
DynamicShaderOwner* CloneDynamicShaderOwner(DynamicShaderOwnerRuntime&,
    const DynamicShaderOwner&); // 008957AC
void BuildDynamicShaderOwner(DynamicShaderOwnerRuntime&, ShaderMeshBuildRuntime&,
    DynamicShaderOwner&, DynamicShaderInput&, ShaderMeshVertexFactory*); // 00895BD8
void CreateDynamicShaderMaterialPair(DynamicShaderMaterialProvider&, DynamicShaderOwnedPair&,
    const char* resource, std::int32_t channelCount, const ShaderVertexChannel*,
    const char* diagnosticName); // 00895F48

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(DynamicShaderOwner) == 0x4c);
static_assert(offsetof(DynamicShaderOwner, remap) == 0x24);
static_assert(offsetof(DynamicShaderOwner, parameters) == 0x3c);
static_assert(sizeof(DynamicShaderParameter) == 16);
#endif

} // namespace dagor_native::shaders
