#pragma once
#include "game/ScoreNativeStorage.h"
#include "Shaders/ShaderMeshPacking.h"

namespace lrc::game {
struct NativeGameMeshExtraChannel {
    ScoreNativeTable<dagor_native::shaders::ShaderMeshFaceCorners> corners;
    ScoreNativeTable<std::uint8_t> values;
    std::uint8_t type,stride,usage,index;
};
// These are native captured-allocator headers, not owning semantic Engine Tabs.
struct NativeGameMeshPacking {
    ScoreNativeTable<dagor_native::shaders::ShaderMeshPoint3> vertices;
    ScoreNativeTable<dagor_native::shaders::ShaderMeshInputFace> faces;
    ScoreNativeTable<dagor_native::shaders::ShaderMeshTexCoord> texCoords[10];
    ScoreNativeTable<dagor_native::shaders::ShaderMeshFaceCorners> texCorners[10];
    ScoreNativeTable<std::array<float,4>> colors;
    ScoreNativeTable<dagor_native::shaders::ShaderMeshFaceCorners> normalCorners;
    ScoreNativeTable<std::int32_t> faceWords,groupOffsets;
    ScoreNativeTable<dagor_native::shaders::ShaderMeshFaceCorners> groupCorners;
    ScoreNativeTable<dagor_native::shaders::ShaderMeshPoint3> faceNormals,groupNormals;
    ScoreNativeTable<std::uint8_t> faceFlags;
    ScoreNativeTable<NativeGameMeshExtraChannel> extraChannels;
};
NativeGameMeshPacking* __fastcall ConstructGameMeshPacking(NativeGameMeshPacking*); //0069a740
void __fastcall DestroyGameMeshPacking(NativeGameMeshPacking*); //00428c7c,shared original packing destructor
std::uint32_t __fastcall ReorderGameMeshFaces(NativeGameMeshPacking*,void*,
    const std::int32_t* order,std::int32_t firstFace,std::int32_t faceCount); //0069b4cc,RET0c
bool SortGameMeshFaces(NativeGameMeshPacking&);
int FindGameMeshChannel(const NativeGameMeshPacking&, int usage, int index);
int CreateGameMeshChannel(NativeGameMeshPacking&, int type, int usage, int index);
bool ResizeGameMeshChannel(NativeGameMeshExtraChannel&, int samples, int type);
bool BuildGameMeshTangents(NativeGameMeshPacking&, int usage, int tangentIndex, int bitangentIndex);

using NativeGameVertexFaceMap=ScoreNativeTable<ScoreNativeTable<std::int32_t>>;
std::uint32_t __fastcall BuildGameMeshVertexFaceMap(NativeGameMeshPacking*,void*,
    NativeGameVertexFaceMap*,std::int32_t firstFace,std::int32_t faceCount); //0069f48c,RET0c
void __fastcall DestroyGameMeshVertexFaceMap(NativeGameVertexFaceMap*); //0069f3e8
std::uint8_t __fastcall ResizeGameMeshFaces(NativeGameMeshPacking*,void*,std::int32_t); //0069a968,RET04
std::uint8_t __fastcall BuildGameMeshNormals(NativeGameMeshPacking*); //0069ae14
std::uint8_t __fastcall BuildGameMeshNormalGroups(NativeGameMeshPacking*); //0069e7f8
}
static_assert(sizeof(lrc::game::NativeGameMeshExtraChannel)==36);
static_assert(sizeof(lrc::game::NativeGameMeshPacking)==0x1f0);
static_assert(offsetof(lrc::game::NativeGameMeshPacking,faceWords)==0x180);
static_assert(offsetof(lrc::game::NativeGameMeshPacking,extraChannels)==0x1e0);
