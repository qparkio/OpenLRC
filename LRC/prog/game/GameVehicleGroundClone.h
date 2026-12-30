#pragma once
#include "GameVehicleGroundTrace.h"
#include "GameGarageVisualServices.h"

struct NativeVehicleGroundClone;
struct NativeVehicleGroundCloneMethods {
    void (__thiscall* destroy)(NativeVehicleGroundClone*, std::uint32_t); //+00
    void (__thiscall* reset)(NativeVehicleGroundClone*); //+04
    std::uint8_t (__thiscall* exceedsRatio)(NativeVehicleGroundClone*, float); //+08
    std::int32_t (__thiscall* recordCount)(NativeVehicleGroundClone*); //+0c
    std::int32_t (__thiscall* count10)(NativeVehicleGroundClone*); //+10
};
struct NativeVehicleGroundClone {
    const NativeVehicleGroundCloneMethods* methods;
    std::uint32_t kind;
    NativeScoreVector minimum, maximum;
};
struct NativeVehicleGroundCloneRecord {
    const std::uint32_t* packedTriangle; // points into a mesh leaf, including its flags
    std::int32_t prepared; // 0 normal only, 1 triangle plane, 2 edge planes
    NativeScoreVector normal;
    NativeScoreVector center;
    NativeScoreVector vertices[3];
    float radius, radiusSquared;
    float plane;
    float edgePlanes[3];
    NativeScoreVector inward[3];
};
static_assert(offsetof(NativeVehicleGroundCloneRecord, inward) == 0x5c);
struct NativeVehicleGroundMeshClone {
    NativeVehicleGroundClone base; //methods00a10614
    ScoreNativeTable<NativeVehicleGroundCloneRecord> records; //+20
    NativeGarageBitMask visited; //+30, word capacity and bit count
    std::int32_t ratioDenominator; //+40, initialized to-1
};
struct NativeVehicleGroundCloneEntry {
    NativeVehicleGroundMeshEntry* source; //borrowed actual source record
    NativeVehicleGroundMeshClone* clone; //owned
};
struct NativeVehicleGroundCollectionClone {
    NativeVehicleGroundClone base; //methods009ff464
    std::int32_t revision; //+20
    ScoreNativeTable<NativeVehicleGroundCloneEntry> meshes; //+24
};

namespace lrc::game {
void RefreshVehicleGroundCollection(NativeVehicleGroundCollectionClone&, NativeVehicleGroundMeshes&,
    std::int32_t revision);
NativeVehicleGroundCollectionClone* __cdecl CreatePhysicalGroundCache();
void __fastcall GatherPhysicalGround(NativeVehicleGroundCollectionClone*, const NativeScoreBoundingBox*);
float __fastcall TracePhysicalGroundCache(const NativePhysicalSegmentElement*, NativeScoreVector* onElement,
    NativeScoreVector* onTriangle, NativeScoreVector* normal, NativeVehicleGroundCollectionClone*, int* material);
NativeVehicleGroundMeshClone* CreateVehicleGroundMeshClone(NativeVehicleGroundMesh*); //007db6d0
NativeVehicleGroundCollectionClone* CreateVehicleGroundCollectionClone(
    NativeVehicleGroundMeshes&, std::int32_t& revision); //006d46dc, actual source+20
void DestroyVehicleGroundMeshClone(NativeVehicleGroundMeshClone*, std::uint32_t); //007da4d4
void DestroyVehicleGroundCollectionClone(NativeVehicleGroundCollectionClone*, std::uint32_t); //006d5110
}
static_assert(sizeof(NativeVehicleGroundCloneMethods) == 0x14);
static_assert(sizeof(NativeVehicleGroundClone) == 0x20);
static_assert(sizeof(NativeVehicleGroundCloneRecord) == 0x80);
static_assert(sizeof(NativeVehicleGroundMeshClone) == 0x44);
static_assert(offsetof(NativeVehicleGroundMeshClone, records) == 0x20);
static_assert(offsetof(NativeVehicleGroundMeshClone, visited) == 0x30);
static_assert(offsetof(NativeVehicleGroundMeshClone, ratioDenominator) == 0x40);
static_assert(sizeof(NativeVehicleGroundCloneEntry) == 8);
static_assert(sizeof(NativeVehicleGroundCollectionClone) == 0x34);
static_assert(offsetof(NativeVehicleGroundCollectionClone, revision) == 0x20);
static_assert(offsetof(NativeVehicleGroundCollectionClone, meshes) == 0x24);
