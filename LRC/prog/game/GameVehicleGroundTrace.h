#pragma once

#include "ScoreGameplayNative.h"

namespace lrc::game { struct NativePhysicalSegmentElement; }

// MeshRay's native storage is distinct from the Engine CollisionMesh facade.
// The tracing kernels mutate only the visited triangle words and their range.
struct NativeGroundHierarchyNode {
    NativeScoreVector center;
    float radiusSquared;
    NativeGroundHierarchyNode* left; // null selects the packed triangle leaf
    union {
        NativeGroundHierarchyNode* right;
        std::uint32_t* triangleBegin;
    };
    std::uint32_t* triangleEnd;
};
struct NativeGroundTreeBranch { void* children[8]; };
struct NativeGroundTreeRoot {
    NativeGroundTreeBranch branch;
    std::int32_t coordinates[3];
};
struct NativeGroundTree {
    NativeGroundTreeRoot* roots; // +00, contiguous 0x2c-byte roots
    std::int32_t count;
    std::int32_t depth;
    std::int32_t span;
};
struct NativeGroundTriangle { std::int32_t vertices[3]; };
struct NativeGroundTriangleBounds {
    NativeScoreVector normal; //+00,007df7c0 directional inclusion and contacts
    NativeScoreVector center;
    float radiusSquared;
};
struct NativeVehicleGroundMesh {
    std::uintptr_t methods;
    float barycentricU, barycentricV; // +04/+08, last ray hit
    std::uint32_t includedTriangleFlags; // +0c, packed triangle word's high byte
    std::uint32_t excludedTriangleFlags; // +10
    std::uint32_t visitedCapacity, visitedCount; // words allocated and live bits
    std::uint32_t* visitedTriangles; // +1c, one bit per triangle
    NativeScoreAllocator* visitedAllocator;
    std::int32_t visitedMinimum; // +24
    std::int32_t visitedMaximum; // +28
    NativeScoreVector minimum; // +2c
    NativeScoreVector maximum; // +38
    std::uint8_t unknown44[0x14];
    NativeScoreVector cellSize; // +58
    std::int32_t cellMinimum[3]; // +64
    std::int32_t cellMaximum[3]; // +70
    NativeScoreVector* vertices; // +7c
    std::int32_t vertexCount;
    NativeGroundTriangle* triangles; // +84
    std::int32_t triangleCount; // +88
    NativeGroundTriangleBounds* triangleBounds; // +8c
    std::uint32_t* packedTriangles;
    std::uint32_t packedTriangleCount;
    NativeGroundTree* tree; // +98
};
struct NativeVehicleGroundMeshEntry {
    NativeVehicleGroundMesh* mesh;
    std::int32_t* triangleMaterials;
    std::uint32_t unknown08;
};
using NativeVehicleGroundMeshes = ScoreNativeTable<NativeVehicleGroundMeshEntry>;
//006d4e90 constructs this single native owner. Its three fields are also
//borrowed by World and Factory; raw contact methods read revision at+20.
struct NativeVehicleGroundRegistry {
    NativeVehicleGroundMeshes meshes;
    ScoreNativeTable<std::int32_t> resourceIds;
    std::int32_t revision;
};
static_assert(sizeof(NativeVehicleGroundRegistry)==0x24);
static_assert(offsetof(NativeVehicleGroundRegistry, resourceIds)==0x10);
static_assert(offsetof(NativeVehicleGroundRegistry, revision)==0x20);

namespace lrc::game {

// 007dd778 ->007dc2bc. The supplied distance is in original direction units;
// the wrapper normalizes for traversal and converts a successful result back.
std::int32_t TraceVehicleGroundMesh(NativeVehicleGroundMesh*,
    const NativeScoreVector*, const NativeScoreVector*, float*, std::int32_t excludedTriangle);

// 006d4250 / 006d42b8. Preserve the full register result for physical contacts.
std::uint32_t __fastcall TraceGroundElements(NativeVehicleGroundMeshes* meshes, void*,
    const NativePhysicalSegmentElement* element, NativeScoreVector* elementContact,
    NativeScoreVector* triangleContact, float* separation, const NativeScoreVector* direction);
std::uint32_t __fastcall TraceGroundRay(NativeVehicleGroundMeshes* meshes, void*,
    const NativeScoreVector* point, const NativeScoreVector* direction, float* distance);

// 006d41d0, including the native live count/table reload after non-null meshes.
std::uint8_t TraceVehicleGroundMeshes(NativeVehicleGroundMeshes&,
    const NativeScoreVector*, const NativeScoreVector*, float*, std::int32_t* material);
std::uint8_t __fastcall TracePhysicalGroundDistance(const NativeScoreVector*,
    const NativeScoreVector*, float); //00467bc4→006d4374→006d4318
std::uint8_t __fastcall TracePhysicalGroundNormal(const NativeScoreVector*,
    const NativeScoreVector*,float*,NativeScoreVector*,std::int32_t*); //00467c2c→006d4098

//006d4250→007dbc5c. Each improving triangle writes the contact on the
//element, the contact on the triangle, and a strictly smaller separation.
//The final direction filters triangle facing; it is not normalized here.
std::int32_t TraceVehicleGroundElement(NativeVehicleGroundMesh*,
    const NativePhysicalSegmentElement*, NativeScoreVector* elementContact,
    NativeScoreVector* triangleContact, float* separation, const NativeScoreVector* direction);
std::uint8_t TracePhysicalGroundElement(const NativePhysicalSegmentElement*,
    NativeScoreVector* elementContact, NativeScoreVector* triangleContact,
    float* separation, const NativeScoreVector* direction);
//007ddcd8, the same native octree traversal used by the mesh tracing kernels.
//The branch returns its original packed leaf pointer and keeps RET10.
void* __fastcall FindVehicleGroundTreeLeaf(NativeGroundTreeBranch*, void*,
    std::uint32_t x, std::uint32_t y, std::uint32_t z, std::uint32_t span);

}

static_assert(sizeof(NativeGroundHierarchyNode) == 0x1c);
static_assert(sizeof(NativeGroundTreeRoot) == 0x2c);
static_assert(sizeof(NativeGroundTree) == 0x10);
static_assert(sizeof(NativeGroundTriangleBounds) == 0x1c);
static_assert(offsetof(NativeVehicleGroundMesh, visitedTriangles) == 0x1c);
static_assert(offsetof(NativeVehicleGroundMesh, minimum) == 0x2c);
static_assert(offsetof(NativeVehicleGroundMesh, cellSize) == 0x58);
static_assert(offsetof(NativeVehicleGroundMesh, cellMinimum) == 0x64);
static_assert(offsetof(NativeVehicleGroundMesh, cellMaximum) == 0x70);
static_assert(offsetof(NativeVehicleGroundMesh, vertices) == 0x7c);
static_assert(offsetof(NativeVehicleGroundMesh, triangleCount) == 0x88);
static_assert(offsetof(NativeVehicleGroundMesh, tree) == 0x98);
static_assert(sizeof(NativeVehicleGroundMesh) == 0x9c);
static_assert(sizeof(NativeVehicleGroundMeshEntry) == 0x0c);
