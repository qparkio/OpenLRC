#include "GameVehicleGroundTrace.h"
#include "GameVehicleFactory.h"
#include "GameVehicleFactoryGeometry.h"
#include <cstring>

namespace {
#include "GameVehicleGroundConstants.inc"

extern "C" {
static void* __cdecl groundClear(void* target, std::int32_t value, std::size_t bytes) {
    return std::memset(target, value, bytes); // 007be020
}
__declspec(naked) static std::uint32_t __cdecl groundSignBit(std::uint32_t) {
    __asm { // 007abf48 observes the stored float's sign word, including NaNs.
        MOV EAX,dword ptr [ESP + 4]
        SHR EAX,31
        RET
    }
}
__declspec(naked) static std::int32_t __fastcall groundBoxIntersection(
    const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*, float*) {
    __asm {
#include "GameVehicleGround007da64c.inc"
    }
}
__declspec(naked) static void* __fastcall groundTreeLeaf(NativeGroundTreeBranch*,
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
#include "GameVehicleGround007ddcd8.inc"
    }
}
__declspec(naked) static std::int32_t __fastcall groundHierarchyTrace(
    NativeVehicleGroundMesh*, void*, const NativeScoreVector*, const NativeScoreVector*,
    float*, NativeGroundHierarchyNode*) {
    __asm {
#include "GameVehicleGround007ddd78.inc"
    }
}
__declspec(naked) static std::int32_t __fastcall groundMeshTrace(
    NativeVehicleGroundMesh*, void*, const NativeScoreVector*, const NativeScoreVector*,
    float*, std::int32_t) {
    __asm {
#include "GameVehicleGround007dc2bc.inc"
    }
}
__declspec(naked) static std::int32_t __fastcall groundNormalizedTrace(
    NativeVehicleGroundMesh*, void*, const NativeScoreVector*, const NativeScoreVector*,
    float*, std::int32_t) {
    __asm {
#include "GameVehicleGround007dd778.inc"
    }
}
__declspec(naked) static std::uint8_t __fastcall groundMeshAnyTrace(NativeVehicleGroundMesh*,
    void*, const NativeScoreVector*, const NativeScoreVector*, float) {
    __asm { //007dc298: use normalized inputs directly, no second normalization
        LEA EAX,[ESP+0xc]
        PUSH -1
        PUSH EAX
        PUSH dword ptr [ESP+0x10]
        PUSH dword ptr [ESP+0x10]
        CALL groundMeshTrace
        TEST EAX,EAX
        MOV EAX,0
        SETGE AL
        RET 0xc
    }
}
__declspec(naked) static std::uint8_t __fastcall groundAnyMeshes(NativeVehicleGroundMeshes*,
    void*, const NativeScoreVector*, const NativeScoreVector*, float) {
    __asm {
#include "GameVehicleGround006d4318.inc"
    }
}
__declspec(naked) static std::uint8_t __fastcall groundAnyNormalized(NativeVehicleGroundMeshes*,
    void*, const NativeScoreVector*, const NativeScoreVector*, float) {
    __asm {
#include "GameVehicleGround006d4374.inc"
    }
}
__declspec(naked) static std::uint8_t __fastcall groundElementTriangle(NativeVehicleGroundMesh*,
    void*, std::uint32_t packedTriangle, const lrc::game::NativePhysicalSegmentElement*,
    NativeScoreVector*, NativeScoreVector*, float*, const NativeScoreVector*) {
    __asm {
#include "GameVehicleGround007df7c0.inc"
    }
}
__declspec(naked) static std::int32_t __fastcall groundElementHierarchy(NativeVehicleGroundMesh*,
    void*, const lrc::game::NativePhysicalSegmentElement*, NativeScoreVector*, NativeScoreVector*,
    float*, const NativeScoreVector*, NativeGroundHierarchyNode*) {
    __asm {
#include "GameVehicleGround007de5f8.inc"
    }
}
__declspec(naked) static std::int32_t __fastcall groundMeshElement(NativeVehicleGroundMesh*,
    void*, const lrc::game::NativePhysicalSegmentElement*, NativeScoreVector*, NativeScoreVector*,
    float*, const NativeScoreVector*) {
    __asm {
#include "GameVehicleGround007dbc5c.inc"
    }
}
}
}

namespace lrc::game {
__declspec(naked) void* __fastcall FindVehicleGroundTreeLeaf(NativeGroundTreeBranch*,void*,
    std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm { JMP groundTreeLeaf }
}

std::int32_t TraceVehicleGroundElement(NativeVehicleGroundMesh* mesh,
    const NativePhysicalSegmentElement* element, NativeScoreVector* elementContact,
    NativeScoreVector* triangleContact, float* separation, const NativeScoreVector* direction) {
    return groundMeshElement(mesh, nullptr, element, elementContact, triangleContact, separation, direction);
}
// A hit narrows the next search. Keep visiting later meshes with the updated
// distance, even when the first mesh already reported a contact.
template<class Trace>
static std::uint32_t traceGroundEntries(NativeVehicleGroundMeshes& meshes, Trace trace) {
    std::uint32_t hit = 0;
    for (std::int32_t i = 0; i < meshes.count; ++i) {
        auto* mesh = meshes.entries[i].mesh;
        if (mesh && trace(mesh) != -1) hit = 1;
    }
    return hit;
}

std::uint32_t __fastcall TraceGroundElements(NativeVehicleGroundMeshes* meshes, void*,
    const NativePhysicalSegmentElement* element, NativeScoreVector* elementContact,
    NativeScoreVector* triangleContact, float* separation, const NativeScoreVector* direction) {
    return traceGroundEntries(*meshes, [&](NativeVehicleGroundMesh* mesh) {
        return TraceVehicleGroundElement(mesh, element, elementContact, triangleContact, separation, direction);
    });
}

std::uint32_t __fastcall TraceGroundRay(NativeVehicleGroundMeshes* meshes, void*,
    const NativeScoreVector* point, const NativeScoreVector* direction, float* distance) {
    return traceGroundEntries(*meshes, [&](NativeVehicleGroundMesh* mesh) {
        return TraceVehicleGroundMesh(mesh, point, direction, distance, -1);
    });
}

std::uint8_t TracePhysicalGroundElement(const NativePhysicalSegmentElement* element,
    NativeScoreVector* elementContact, NativeScoreVector* triangleContact,
    float* separation, const NativeScoreVector* direction) {
    return static_cast<std::uint8_t>(TraceGroundElements(&GameVehicleFactory::Required().state.groundMeshes,
        nullptr, element, elementContact, triangleContact, separation, direction));
}

std::uint8_t __fastcall TracePhysicalGroundDistance(const NativeScoreVector* point,
    const NativeScoreVector* direction, float distance) {
    return groundAnyNormalized(&GameVehicleFactory::Required().state.groundMeshes,
        nullptr, point, direction, distance);
}

std::int32_t TraceVehicleGroundMesh(NativeVehicleGroundMesh* mesh,
    const NativeScoreVector* point, const NativeScoreVector* direction,
    float* distance, std::int32_t excludedTriangle) {
    return groundNormalizedTrace(mesh, nullptr, point, direction, distance, excludedTriangle);
}

std::uint8_t TraceVehicleGroundMeshes(NativeVehicleGroundMeshes& meshes,
    const NativeScoreVector* point, const NativeScoreVector* direction,
    float* distance, std::int32_t* material) {
    std::uint8_t hit = 0;
    auto count = meshes.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto& entry = meshes.entries[index]; //006d41f4 reloads the table each iteration
        if (entry.mesh) {
            const auto triangle = TraceVehicleGroundMesh(entry.mesh, point, direction, distance, -1);
            if (triangle != -1) {
                *material = entry.triangleMaterials[triangle];
                hit = 1;
            }
            // 006d4242/4b re-read count after each actual trace; null entries
            // continue with the previously captured table and count.
            count = meshes.count;
        }
    }
    return hit;
}

std::uint8_t TracePhysicalGround(const NativeScoreVector* point,
    const NativeScoreVector* direction, float* distance, std::int32_t* material) {
    // The original fastcall wrapper supplies the real009309e0 owner in ECX.
    return TraceVehicleGroundMeshes(GameVehicleFactory::Required().state.groundMeshes,
        point, direction, distance, material);
}

std::uint8_t __fastcall TracePhysicalGroundNormal(const NativeScoreVector* point,
    const NativeScoreVector* direction,float* distance,NativeScoreVector* normal,
    std::int32_t* material) {
    auto& meshes=GameVehicleFactory::Required().state.groundMeshes;
    std::uint8_t hit=0;
    auto count=meshes.count;
    for(std::int32_t index=0;index<count;++index) {
        auto& entry=meshes.entries[index]; //006d40bc reloads the table even for null meshes
        if(entry.mesh) {
            const auto triangle=TraceVehicleGroundMesh(entry.mesh,point,direction,distance,-1);
            if(triangle!=-1) {
                *material=entry.triangleMaterials[triangle];
                //006d4105 reloads the same entry after writing material. Each
                //normal word is read immediately before its destination store.
                const auto* source=&entry.mesh->triangleBounds[triangle].normal;
                __asm {
                    mov edx,source
                    mov eax,normal
                    mov ecx,dword ptr [edx]
                    mov dword ptr [eax],ecx
                    mov ecx,dword ptr [edx+4]
                    mov dword ptr [eax+4],ecx
                    mov ecx,dword ptr [edx+8]
                    mov dword ptr [eax+8],ecx
                }
                hit=1;
            }
            count=meshes.count; //006d413c/006d4141, after every real trace
        }
    }
    return hit;
}

}
