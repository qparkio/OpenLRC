#pragma once
#include "GameShaderMeshBridge.h"
#include "GameProcessCarModelScene.h"

namespace lrc::game {
struct NativeSkinnedMeshBone {
    NativeScoreTransform bind;
    std::int32_t transformId;
};
struct NativeSkinnedMeshPalette {
    NativeGameShaderMaterial* material;
    ScoreNativeTable<std::uint8_t> bones;
};
//00899B4C: genuine0x50 input; its mesh is the ordinary00647D78 prefix.
struct NativeSkinnedMeshData {
    const void* methods;
    NativeGameShaderMeshData mesh;
    ScoreNativeTable<NativeSkinnedMeshBone> bones;
    ScoreNativeTable<NativeSkinnedMeshPalette> palettes;
    std::int32_t map44,map48;
    std::uint32_t flags;
};
struct NativeSkinnedRuntimeBone {
    NativeScoreTransform bind,posed;
    std::int32_t transformId;
};
struct NativeSkinnedRuntimePalette {
    NativeGameShaderMaterial* material;
    ScoreNativeTable<std::array<float,4>> parameters; //three transposed rows per bone
    ScoreNativeTable<std::uint8_t> bones;
};
//008987A4: exact0x48 GPU owner; not a DObject and not a semantic ShaderMesh.
struct NativeSkinnedShaderMesh {
    const void* methods;
    ScoreNativeTable<NativeSkinnedRuntimeBone> bones;
    ScoreNativeTable<NativeSkinnedRuntimePalette> palettes;
    NativeGameShaderMesh mesh;
};
NativeSkinnedMeshData* CreateGameSkinnedMeshData();
NativeSkinnedMeshData* CloneGameSkinnedMeshData(const NativeSkinnedMeshData&);
void DestroyGameSkinnedMeshData(NativeSkinnedMeshData*);
NativeSkinnedShaderMesh* BuildGameSkinnedShaderMesh(const NativeSkinnedMeshData&,
    NativeGameMeshVertexFactory*);
NativeSkinnedShaderMesh* CloneGameSkinnedShaderMesh(const NativeSkinnedShaderMesh&);
void DestroyGameSkinnedShaderMesh(NativeSkinnedShaderMesh*);
NativeSkinnedMeshData* __fastcall CopySkinInput(NativeSkinnedMeshData*, void*);
NativeSkinnedShaderMesh* __fastcall CopySkinGeometry(NativeSkinnedShaderMesh*, void*);
std::int32_t __fastcall BuildSkinGeometry(NativeSkinnedShaderMesh*, void*,
    const NativeSkinnedMeshData*, NativeGameMeshVertexFactory*);
void __fastcall PrepareGameSkinnedShaderMesh(NativeSkinnedShaderMesh*,void*,NativeActorSceneInstance*); //00899458,RET4
void SubmitFirstGameSkinnedShaderMesh(NativeSkinnedShaderMesh&); //008993A0
void SubmitSecondGameSkinnedShaderMesh(NativeSkinnedShaderMesh&); //008993FC
void ValidateGameSkinnedShaderMesh(const NativeSkinnedShaderMesh&,const NativeActorSceneInstance&);

static_assert(sizeof(NativeSkinnedMeshBone)==0x34);
static_assert(sizeof(NativeSkinnedMeshPalette)==0x14);
static_assert(sizeof(NativeSkinnedMeshData)==0x50);
static_assert(offsetof(NativeSkinnedMeshData,bones)==0x24);
static_assert(offsetof(NativeSkinnedMeshData,palettes)==0x34);
static_assert(sizeof(NativeSkinnedRuntimeBone)==0x64);
static_assert(sizeof(NativeSkinnedRuntimePalette)==0x24);
static_assert(sizeof(NativeSkinnedShaderMesh)==0x48);
static_assert(offsetof(NativeSkinnedShaderMesh,bones)==4);
static_assert(offsetof(NativeSkinnedShaderMesh,palettes)==0x14);
static_assert(offsetof(NativeSkinnedShaderMesh,mesh)==0x24);
}
