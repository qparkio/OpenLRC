#include "GameCarPlayerPaths.h"
#include "ScoreGameplayContext.h"

namespace lrc::game {
float __fastcall RoadClosestParameter(const NativeScoreVector*, const NativeScoreSpline*,
    float, float, float, NativeScoreVector*); //canonical00458eb8,ScoreRoadPosition.cpp

namespace {
NativeScoreSpline* __fastcall pathFindSpline(NativeScoreRoadRegistry* registry, void*, std::int32_t id) {
    return registry->findSpline(id); //00458324
}
void releaseTabStorage(void* entries, NativeScoreAllocator* allocator) {
    if (entries) allocator->methods->release(allocator, entries);
}
}
NativeCarPlayerPathRegistry* CurrentGameCarPlayerPaths() { //0043d018
    auto* registry=GameCarPlayerServices::Required().state.paths;
    return registry;
}
void DestroyGameCarPlayerPath(NativeScorePath* value, std::uint32_t flags) { //0043b208
    //The two Tab destructors are the native unwind states1/0. They free storage
    //without clearing the headers, including when a segment destructor throws.
    struct Tables {
        NativeScorePath* value;
        ~Tables() {
            releaseTabStorage(value->distances.entries, value->distances.allocator);
            releaseTabStorage(value->segments.entries, value->segments.allocator);
        }
    };
    {
        Tables lifetime{value};
        auto count = value->segments.count;
        for (std::int32_t i = 0; i < count; ++i) {
            if (auto* segment = value->segments.entries[i]) {
                reinterpret_cast<const NativeCarPathSegmentMethods*>(segment->methods)->destroy(segment, 1);
                count = value->segments.count;
            }
        }
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void __fastcall ReleaseGameCarPlayerPath(NativeScorePath* value) { //0043d6f4
    auto* resource = reinterpret_cast<NativeCarPathResource*>(value);
    if (--resource->references == 0) DestroyGameCarPlayerPath(value, 1);
}

namespace {
//Tab destructors release storage without resetting the header. Nested-array
//element destructors run forwards and reload count, as0043b2e8 observes.
template<class T> struct PathTabLifetime {
    ScoreNativeTable<T>& value;
    ~PathTabLifetime() noexcept(false) {
        releaseTabStorage(value.entries, value.allocator);
    }
};
template<class T> PathTabLifetime(ScoreNativeTable<T>&) -> PathTabLifetime<T>;
void destroyPathWaypoints(ScoreNativeTable<NativeCarPathWaypoint>& table) {
    PathTabLifetime outer{table};
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& item = table.entries[i].segments;
        releaseTabStorage(item.entries, item.allocator);
    }
}
void destroyPathObstacles(ScoreNativeTable<ScoreNativeTable<NativeCarPathObstacle>>& table) {
    PathTabLifetime outer{table};
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& item = table.entries[i];
        releaseTabStorage(item.entries, item.allocator);
    }
}
void destroyPathGraph(ScoreNativeTable<NativeCarPathGraphNode>& table) {
    PathTabLifetime outer{table};
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& item = table.entries[i];
        PathTabLifetime first{item.neighbors[0]};
        PathTabLifetime second{item.neighbors[1]};
        PathTabLifetime third{item.neighbors[2]};
        PathTabLifetime fourth{item.neighbors[3]};
    }
}
struct PathGraphLifetime {
    ScoreNativeTable<NativeCarPathGraphNode>& value;
    ~PathGraphLifetime() noexcept(false) { destroyPathGraph(value); }
};
struct PathObstacleLifetime {
    ScoreNativeTable<ScoreNativeTable<NativeCarPathObstacle>>& value;
    ~PathObstacleLifetime() noexcept(false) { destroyPathObstacles(value); }
};
struct PathWaypointLifetime {
    ScoreNativeTable<NativeCarPathWaypoint>& value;
    ~PathWaypointLifetime() noexcept(false) { destroyPathWaypoints(value); }
};
}
void DestroyGameCarPlayerPaths(NativeCarPlayerPathRegistry* value, std::uint32_t flags) {
    { //0043b2e8 states0..5 correspond to these six inline Tabs.
        PathTabLifetime pieces{value->paths};
        PathTabLifetime checkpoints{value->checkpoints};
        PathGraphLifetime graph{value->table28};
        PathTabLifetime resources{value->table38};
        PathObstacleLifetime obstacles{value->obstacleGroups};
        PathWaypointLifetime waypoints{value->waypoints};
        auto count = value->paths.count;
        for (std::int32_t i = 0; i < count; ++i) {
            if (auto* piece = value->paths.entries[i]) {
                reinterpret_cast<const NativeCarPathSegmentMethods*>(piece->methods)->destroy(piece, 1);
                count = value->paths.count;
            }
        }
        for (std::int32_t i = 0; i < value->table38.count; ++i) {
            auto* resource = value->table38.entries[i]; //native has no null guard before decrement
            if (--resource->references == 0 && resource)
                DestroyGameCarPlayerPath(&resource->path, 1);
        }
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value); //0043b2c8
}
void ClearGameCarPlayerPaths() { //0043cff8
    auto& selected = GameCarPlayerServices::Required().state.paths;
    if (selected) {
        DestroyGameCarPlayerPaths(selected, 1);
        selected = nullptr;
    }
}
void ModeOwnerCall0043cff8() { ClearGameCarPlayerPaths(); }

// BEGIN CAR PATH SOURCE KERNELS
const std::uint32_t carpathsLiteral_008fa354 = 0x7f7fffffu;
const std::uint32_t carpathsLiteral_008fa358 = 0x38d1b717u;
const std::uint32_t carpathsLiteral_008fa35c = 0x3f800000u;
const std::uint32_t carpathsLiteral_008fa364 = 0xbf800000u;
const std::uint32_t carpathsLiteral_008fa368 = 0x3f800000u;
const std::uint32_t carpathsLiteral_008fa340 = 0x3f800000u;
const std::uint32_t carpathsLiteral_008fa344 = 0x40400000u;
const std::uint32_t carpathsLiteral_008fa348 = 0x40000000u;
const std::uint32_t carpathsLiteral_008f9c9c = 0x00000000u;
const std::uint32_t carpathsLiteral_008f9ca0 = 0x00000000u;
const std::uint32_t carpathsLiteral_008f9ca4 = 0x00000000u;
const std::uint32_t carpathsLiteral_008f9cac = 0x7f7fffffu;
const std::uint32_t carpathsLiteral_008f9cb0 = 0x7f7fffffu;
const std::uint32_t carpathsLiteral_008f9cbc = 0x7f7fffffu;
const std::uint32_t carpathsLiteral_008f9cc8 = 0x3f000000u;
std::int32_t __fastcall FindGameCarPlayerNearestRoad(NativeScoreRoadRegistry*, void*, const NativeScoreVector*);
void __fastcall WriteGameRoadPosition(NativeScoreRoadRegistry*, void*, NativeScoreVector*, float, std::int32_t);
std::uint32_t __fastcall WriteGameRoadFrame(NativeScoreRoadRegistry*, void*, float, NativeScoreVector*, NativeScoreVector*, std::int32_t);
float __fastcall ScaleGameRoadParameter(NativeScoreRoad*, void*, float);
void __fastcall WriteGameCarPathPosition(NativeScorePath*, void*, NativeScoreVector*, std::int32_t, float);
void __fastcall WriteGameCarPathTangent(NativeScorePath*, void*, NativeScoreVector*, std::int32_t, float);
void __fastcall WriteGameCarPathWidth(NativeScorePath*, void*, NativeCarPathWidth*, std::int32_t, float);
std::int32_t __fastcall FindGameCarPathParameter(NativeScorePath*, void*, const NativeScoreVector*, NativeScoreVector*, float*);
std::int32_t __fastcall FindGameCarPathParameterInRange(NativeScorePath*, void*, std::int32_t, float, float, const NativeScoreVector*, NativeScoreVector*, float*);
std::int32_t __fastcall FindGameCarPathWaypoint(NativeCarPlayerPathRegistry*, void*, const NativeScoreVector*);
void __fastcall WriteGameCarCheckpointCenter(NativeCarPlayerPathRegistry*, void*, NativeScoreVector*, std::int32_t);
__declspec(naked) std::int32_t __fastcall FindGameCarPlayerNearestRoad(NativeScoreRoadRegistry*, void*, const NativeScoreVector*) { //00456d88
    __asm {
    FindGameCarPlayerNearestRoad_00456d88:
        SUB esp, 0x20
    FindGameCarPlayerNearestRoad_00456d8b:
        FLD dword ptr [carpathsLiteral_008fa354]
    FindGameCarPlayerNearestRoad_00456d91:
        XOR edx, edx
    FindGameCarPlayerNearestRoad_00456d93:
        XOR eax, eax
    FindGameCarPlayerNearestRoad_00456d95:
        CMP dword ptr [ecx + 0x14], 0
    FindGameCarPlayerNearestRoad_00456d99:
        JLE FindGameCarPlayerNearestRoad_00456e7f
    FindGameCarPlayerNearestRoad_00456d9f:
        MOV dword ptr [esp + 0x18], ebx
    FindGameCarPlayerNearestRoad_00456da3:
        MOV ebx, eax
    FindGameCarPlayerNearestRoad_00456da5:
        MOV dword ptr [esp + 0x14], esi
    FindGameCarPlayerNearestRoad_00456da9:
        MOV esi, ecx
    FindGameCarPlayerNearestRoad_00456dab:
        MOV dword ptr [esp + 0x10], edi
    FindGameCarPlayerNearestRoad_00456daf:
        MOV edi, dword ptr [esp + 0x24]
    FindGameCarPlayerNearestRoad_00456db3:
        MOV dword ptr [esp + 0xc], ebp
    FindGameCarPlayerNearestRoad_00456db7:
        MOV ebp, edx
    FindGameCarPlayerNearestRoad_00456db9:
        FSTP dword ptr [esp + 0x1c]
    FindGameCarPlayerNearestRoad_00456dbd:
        PUSH ebx
    FindGameCarPlayerNearestRoad_00456dbe:
        MOV ecx, esi
    FindGameCarPlayerNearestRoad_00456dc0:
        CALL pathFindSpline
    FindGameCarPlayerNearestRoad_00456dc5:
        MOV edx, eax
    FindGameCarPlayerNearestRoad_00456dc7:
        TEST edx, edx
    FindGameCarPlayerNearestRoad_00456dc9:
        JE FindGameCarPlayerNearestRoad_00456e77
    FindGameCarPlayerNearestRoad_00456dcf:
        FLD dword ptr [edx]
    FindGameCarPlayerNearestRoad_00456dd1:
        MOV ecx, dword ptr [edx]
    FindGameCarPlayerNearestRoad_00456dd3:
        ADD esp, -0x10
    FindGameCarPlayerNearestRoad_00456dd6:
        FMUL dword ptr [carpathsLiteral_008fa358]
    FindGameCarPlayerNearestRoad_00456ddc:
        FLD dword ptr [carpathsLiteral_008fa35c]
    FindGameCarPlayerNearestRoad_00456de2:
        FCOM st(1)
    FindGameCarPlayerNearestRoad_00456de4:
        FNSTSW ax
    FindGameCarPlayerNearestRoad_00456de6:
        SAHF
    FindGameCarPlayerNearestRoad_00456de7:
        JBE FindGameCarPlayerNearestRoad_00456deb
    FindGameCarPlayerNearestRoad_00456de9:
        FST st(1)
    FindGameCarPlayerNearestRoad_00456deb:
        FSTP st(0)
    FindGameCarPlayerNearestRoad_00456ded:
        MOV eax, 0
    FindGameCarPlayerNearestRoad_00456df2:
        MOV dword ptr [esp], eax
    FindGameCarPlayerNearestRoad_00456df5:
        MOV dword ptr [esp + 4], ecx
    FindGameCarPlayerNearestRoad_00456df9:
        FSTP dword ptr [esp + 8]
    FindGameCarPlayerNearestRoad_00456dfd:
        MOV ecx, edi
    FindGameCarPlayerNearestRoad_00456dff:
        MOV dword ptr [esp + 0xc], eax
    FindGameCarPlayerNearestRoad_00456e03:
        CALL RoadClosestParameter
    FindGameCarPlayerNearestRoad_00456e08:
        ADD esp, -0xc
    FindGameCarPlayerNearestRoad_00456e0b:
        LEA eax, [esp + 0xc]
    FindGameCarPlayerNearestRoad_00456e0f:
        MOV ecx, esi
    FindGameCarPlayerNearestRoad_00456e11:
        MOV dword ptr [esp], eax
    FindGameCarPlayerNearestRoad_00456e14:
        FSTP dword ptr [esp + 4]
    FindGameCarPlayerNearestRoad_00456e18:
        MOV dword ptr [esp + 8], ebx
    FindGameCarPlayerNearestRoad_00456e1c:
        CALL WriteGameRoadPosition
    FindGameCarPlayerNearestRoad_00456e21:
        FLD dword ptr [esp]
    FindGameCarPlayerNearestRoad_00456e24:
        FSUB dword ptr [edi]
    FindGameCarPlayerNearestRoad_00456e26:
        FLD dword ptr [esp + 4]
    FindGameCarPlayerNearestRoad_00456e2a:
        FXCH st(1)
    FindGameCarPlayerNearestRoad_00456e2c:
        FMUL st(0), st(0)
    FindGameCarPlayerNearestRoad_00456e2e:
        FXCH st(1)
    FindGameCarPlayerNearestRoad_00456e30:
        FSUB dword ptr [edi + 4]
    FindGameCarPlayerNearestRoad_00456e33:
        FMUL st(0), st(0)
    FindGameCarPlayerNearestRoad_00456e35:
        FADDP st(1), st(0)
    FindGameCarPlayerNearestRoad_00456e37:
        FLD dword ptr [esp + 8]
    FindGameCarPlayerNearestRoad_00456e3b:
        FSUB dword ptr [edi + 8]
    FindGameCarPlayerNearestRoad_00456e3e:
        FMUL st(0), st(0)
    FindGameCarPlayerNearestRoad_00456e40:
        FADDP st(1), st(0)
    FindGameCarPlayerNearestRoad_00456e42:
        FCOM dword ptr [esp + 0x1c]
    FindGameCarPlayerNearestRoad_00456e46:
        FNSTSW ax
    FindGameCarPlayerNearestRoad_00456e48:
        SAHF
    FindGameCarPlayerNearestRoad_00456e49:
        JAE FindGameCarPlayerNearestRoad_00456e51
    FindGameCarPlayerNearestRoad_00456e4b:
        MOV ebp, ebx
    FindGameCarPlayerNearestRoad_00456e4d:
        FST dword ptr [esp + 0x1c]
    FindGameCarPlayerNearestRoad_00456e51:
        FSTP st(0)
    FindGameCarPlayerNearestRoad_00456e53:
        INC ebx
    FindGameCarPlayerNearestRoad_00456e54:
        CMP ebx, dword ptr [esi + 0x14]
    FindGameCarPlayerNearestRoad_00456e57:
        JL FindGameCarPlayerNearestRoad_00456dbd
    FindGameCarPlayerNearestRoad_00456e5d:
        MOV edx, ebp
    FindGameCarPlayerNearestRoad_00456e5f:
        MOV ebx, dword ptr [esp + 0x18]
    FindGameCarPlayerNearestRoad_00456e63:
        MOV esi, dword ptr [esp + 0x14]
    FindGameCarPlayerNearestRoad_00456e67:
        MOV edi, dword ptr [esp + 0x10]
    FindGameCarPlayerNearestRoad_00456e6b:
        MOV ebp, dword ptr [esp + 0xc]
    FindGameCarPlayerNearestRoad_00456e6f:
        MOV eax, edx
    FindGameCarPlayerNearestRoad_00456e71:
        ADD esp, 0x20
    FindGameCarPlayerNearestRoad_00456e74:
        RET 4
    FindGameCarPlayerNearestRoad_00456e77:
        FLD dword ptr [carpathsLiteral_008fa364]
    FindGameCarPlayerNearestRoad_00456e7d:
        JMP FindGameCarPlayerNearestRoad_00456e08
    FindGameCarPlayerNearestRoad_00456e7f:
        FSTP st(0)
    FindGameCarPlayerNearestRoad_00456e81:
        JMP FindGameCarPlayerNearestRoad_00456e6f
    }
}
__declspec(naked) void __fastcall WriteGameRoadPosition(NativeScoreRoadRegistry*, void*, NativeScoreVector*, float, std::int32_t) { //00456e84
    __asm {
    WriteGameRoadPosition_00456e84:
        PUSH edi
    WriteGameRoadPosition_00456e85:
        PUSH ebp
    WriteGameRoadPosition_00456e86:
        SUB esp, 8
    WriteGameRoadPosition_00456e89:
        PUSH dword ptr [esp + 0x1c]
    WriteGameRoadPosition_00456e8d:
        CALL pathFindSpline
    WriteGameRoadPosition_00456e92:
        TEST eax, eax
    WriteGameRoadPosition_00456e94:
        JE WriteGameRoadPosition_0045702c
    WriteGameRoadPosition_00456e9a:
        XOR edi, edi
    WriteGameRoadPosition_00456e9c:
        MOV edx, dword ptr [eax + 8]
    WriteGameRoadPosition_00456e9f:
        MOV ebp, edx
    WriteGameRoadPosition_00456ea1:
        DEC ebp
    WriteGameRoadPosition_00456ea2:
        JNE WriteGameRoadPosition_00456ea9
    WriteGameRoadPosition_00456ea4:
        MOV ecx, dword ptr [eax + 0xc]
    WriteGameRoadPosition_00456ea7:
        JMP WriteGameRoadPosition_00456eb8
    WriteGameRoadPosition_00456ea9:
        MOV ecx, dword ptr [eax + 0xc]
    WriteGameRoadPosition_00456eac:
        FLD dword ptr [esp + 0x18]
    WriteGameRoadPosition_00456eb0:
        FCOMP dword ptr [ecx + 4]
    WriteGameRoadPosition_00456eb3:
        FNSTSW ax
    WriteGameRoadPosition_00456eb5:
        SAHF
    WriteGameRoadPosition_00456eb6:
        JA WriteGameRoadPosition_00456ec5
    WriteGameRoadPosition_00456eb8:
        FLD dword ptr [ecx]
    WriteGameRoadPosition_00456eba:
        XOR ebp, ebp
    WriteGameRoadPosition_00456ebc:
        FDIVR dword ptr [esp + 0x18]
    WriteGameRoadPosition_00456ec0:
        JMP WriteGameRoadPosition_00456f7e
    WriteGameRoadPosition_00456ec5:
        LEA eax, [edx + edx - 2]
    WriteGameRoadPosition_00456ec9:
        ADD eax, eax
    WriteGameRoadPosition_00456ecb:
        ADD eax, eax
    WriteGameRoadPosition_00456ecd:
        SUB eax, ebp
    WriteGameRoadPosition_00456ecf:
        FLD dword ptr [ecx + eax*8 - 0x34]
    WriteGameRoadPosition_00456ed3:
        FCOM dword ptr [esp + 0x18]
    WriteGameRoadPosition_00456ed7:
        FNSTSW ax
    WriteGameRoadPosition_00456ed9:
        SAHF
    WriteGameRoadPosition_00456eda:
        JBE WriteGameRoadPosition_00456f6d
    WriteGameRoadPosition_00456ee0:
        FSTP st(0)
    WriteGameRoadPosition_00456ee2:
        TEST ebp, ebp
    WriteGameRoadPosition_00456ee4:
        JL WriteGameRoadPosition_00456f50
    WriteGameRoadPosition_00456ee6:
        MOV dword ptr [esp], ebx
    WriteGameRoadPosition_00456ee9:
        MOV dword ptr [esp + 4], esi
    WriteGameRoadPosition_00456eed:
        FLD dword ptr [esp + 0x18]
    WriteGameRoadPosition_00456ef1:
        LEA ebx, [ebp + edi]
    WriteGameRoadPosition_00456ef5:
        MOV eax, ebx
    WriteGameRoadPosition_00456ef7:
        SHR eax, 0x1f
    WriteGameRoadPosition_00456efa:
        ADD ebx, eax
    WriteGameRoadPosition_00456efc:
        SAR ebx, 1
    WriteGameRoadPosition_00456efe:
        LEA edx, [ebx + ebx]
    WriteGameRoadPosition_00456f01:
        ADD edx, edx
    WriteGameRoadPosition_00456f03:
        ADD edx, edx
    WriteGameRoadPosition_00456f05:
        SUB edx, ebx
    WriteGameRoadPosition_00456f07:
        ADD edx, edx
    WriteGameRoadPosition_00456f09:
        ADD edx, edx
    WriteGameRoadPosition_00456f0b:
        ADD edx, edx
    WriteGameRoadPosition_00456f0d:
        ADD edx, ecx
    WriteGameRoadPosition_00456f0f:
        CMP ebx, edi
    WriteGameRoadPosition_00456f11:
        FLD dword ptr [edx + 4]
    WriteGameRoadPosition_00456f14:
        JE WriteGameRoadPosition_00457010
    WriteGameRoadPosition_00456f1a:
        FCOM st(1)
    WriteGameRoadPosition_00456f1c:
        FNSTSW ax
    WriteGameRoadPosition_00456f1e:
        SAHF
    WriteGameRoadPosition_00456f1f:
        JAE WriteGameRoadPosition_00456f27
    WriteGameRoadPosition_00456f21:
        FSTP st(0)
    WriteGameRoadPosition_00456f23:
        MOV edi, ebx
    WriteGameRoadPosition_00456f25:
        JMP WriteGameRoadPosition_00456f43
    WriteGameRoadPosition_00456f27:
        LEA esi, [ebx + ebx]
    WriteGameRoadPosition_00456f2a:
        ADD esi, esi
    WriteGameRoadPosition_00456f2c:
        ADD esi, esi
    WriteGameRoadPosition_00456f2e:
        SUB esi, ebx
    WriteGameRoadPosition_00456f30:
        FXCH st(1)
    WriteGameRoadPosition_00456f32:
        FCOM dword ptr [ecx + esi*8 - 0x34]
    WriteGameRoadPosition_00456f36:
        FNSTSW ax
    WriteGameRoadPosition_00456f38:
        SAHF
    WriteGameRoadPosition_00456f39:
        JAE WriteGameRoadPosition_00456ff4
    WriteGameRoadPosition_00456f3f:
        FSTP st(1)
    WriteGameRoadPosition_00456f41:
        MOV ebp, ebx
    WriteGameRoadPosition_00456f43:
        CMP edi, ebp
    WriteGameRoadPosition_00456f45:
        JLE WriteGameRoadPosition_00456ef1
    WriteGameRoadPosition_00456f47:
        FSTP st(0)
    WriteGameRoadPosition_00456f49:
        MOV ebx, dword ptr [esp]
    WriteGameRoadPosition_00456f4c:
        MOV esi, dword ptr [esp + 4]
    WriteGameRoadPosition_00456f50:
        LEA eax, [ebp + ebp]
    WriteGameRoadPosition_00456f54:
        ADD eax, eax
    WriteGameRoadPosition_00456f56:
        ADD eax, eax
    WriteGameRoadPosition_00456f58:
        SUB eax, ebp
    WriteGameRoadPosition_00456f5a:
        FLD dword ptr [ecx + eax*8 + 4]
    WriteGameRoadPosition_00456f5e:
        FSUBR dword ptr [esp + 0x18]
    WriteGameRoadPosition_00456f62:
        FDIV dword ptr [ecx + eax*8]
    WriteGameRoadPosition_00456f65:
        FADD dword ptr [carpathsLiteral_008fa368]
    WriteGameRoadPosition_00456f6b:
        JMP WriteGameRoadPosition_00456f7e
    WriteGameRoadPosition_00456f6d:
        LEA eax, [edx + edx - 2]
    WriteGameRoadPosition_00456f71:
        ADD eax, eax
    WriteGameRoadPosition_00456f73:
        ADD eax, eax
    WriteGameRoadPosition_00456f75:
        SUB eax, ebp
    WriteGameRoadPosition_00456f77:
        FSUBR dword ptr [esp + 0x18]
    WriteGameRoadPosition_00456f7b:
        FDIV dword ptr [ecx + eax*8]
    WriteGameRoadPosition_00456f7e:
        LEA edx, [ebp + ebp]
    WriteGameRoadPosition_00456f82:
        ADD edx, edx
    WriteGameRoadPosition_00456f84:
        ADD edx, edx
    WriteGameRoadPosition_00456f86:
        SUB edx, ebp
    WriteGameRoadPosition_00456f88:
        MOV eax, dword ptr [esp + 0x14]
    WriteGameRoadPosition_00456f8c:
        FLD dword ptr [ecx + edx*8 + 0x2c]
    WriteGameRoadPosition_00456f90:
        FMUL st(0), st(1)
    WriteGameRoadPosition_00456f92:
        FLD dword ptr [ecx + edx*8 + 0x30]
    WriteGameRoadPosition_00456f96:
        FMUL st(0), st(2)
    WriteGameRoadPosition_00456f98:
        FLD dword ptr [ecx + edx*8 + 0x34]
    WriteGameRoadPosition_00456f9c:
        FMUL st(0), st(3)
    WriteGameRoadPosition_00456f9e:
        FXCH st(2)
    WriteGameRoadPosition_00456fa0:
        FADD dword ptr [ecx + edx*8 + 0x20]
    WriteGameRoadPosition_00456fa4:
        FMUL st(0), st(3)
    WriteGameRoadPosition_00456fa6:
        FXCH st(1)
    WriteGameRoadPosition_00456fa8:
        FADD dword ptr [ecx + edx*8 + 0x24]
    WriteGameRoadPosition_00456fac:
        FMUL st(0), st(3)
    WriteGameRoadPosition_00456fae:
        FXCH st(2)
    WriteGameRoadPosition_00456fb0:
        FADD dword ptr [ecx + edx*8 + 0x28]
    WriteGameRoadPosition_00456fb4:
        FMUL st(0), st(3)
    WriteGameRoadPosition_00456fb6:
        FXCH st(1)
    WriteGameRoadPosition_00456fb8:
        FADD dword ptr [ecx + edx*8 + 0x14]
    WriteGameRoadPosition_00456fbc:
        FMUL st(0), st(3)
    WriteGameRoadPosition_00456fbe:
        FXCH st(2)
    WriteGameRoadPosition_00456fc0:
        FADD dword ptr [ecx + edx*8 + 0x18]
    WriteGameRoadPosition_00456fc4:
        FMUL st(0), st(3)
    WriteGameRoadPosition_00456fc6:
        FXCH st(1)
    WriteGameRoadPosition_00456fc8:
        FADD dword ptr [ecx + edx*8 + 0x1c]
    WriteGameRoadPosition_00456fcc:
        FMULP st(3), st(0)
    WriteGameRoadPosition_00456fce:
        FXCH st(1)
    WriteGameRoadPosition_00456fd0:
        FADD dword ptr [ecx + edx*8 + 8]
    WriteGameRoadPosition_00456fd4:
        FXCH st(1)
    WriteGameRoadPosition_00456fd6:
        FADD dword ptr [ecx + edx*8 + 0xc]
    WriteGameRoadPosition_00456fda:
        FXCH st(2)
    WriteGameRoadPosition_00456fdc:
        FADD dword ptr [ecx + edx*8 + 0x10]
    WriteGameRoadPosition_00456fe0:
        FXCH st(1)
    WriteGameRoadPosition_00456fe2:
        FSTP dword ptr [eax]
    WriteGameRoadPosition_00456fe4:
        FXCH st(1)
    WriteGameRoadPosition_00456fe6:
        FSTP dword ptr [eax + 4]
    WriteGameRoadPosition_00456fe9:
        FSTP dword ptr [eax + 8]
    WriteGameRoadPosition_00456fec:
        ADD esp, 8
    WriteGameRoadPosition_00456fef:
        POP ebp
    WriteGameRoadPosition_00456ff0:
        POP edi
    WriteGameRoadPosition_00456ff1:
        RET 0xc
    WriteGameRoadPosition_00456ff4:
        FSTP st(0)
    WriteGameRoadPosition_00456ff6:
        MOV ebp, ebx
    WriteGameRoadPosition_00456ff8:
        MOV ebx, dword ptr [esp]
    WriteGameRoadPosition_00456ffb:
        MOV esi, dword ptr [esp + 4]
    WriteGameRoadPosition_00456fff:
        FSUBR dword ptr [esp + 0x18]
    WriteGameRoadPosition_00457003:
        FDIV dword ptr [edx]
    WriteGameRoadPosition_00457005:
        FADD dword ptr [carpathsLiteral_008fa368]
    WriteGameRoadPosition_0045700b:
        JMP WriteGameRoadPosition_00456f7e
    WriteGameRoadPosition_00457010:
        FSTP st(1)
    WriteGameRoadPosition_00457012:
        MOV ebx, dword ptr [esp]
    WriteGameRoadPosition_00457015:
        MOV esi, dword ptr [esp + 4]
    WriteGameRoadPosition_00457019:
        FSUBR dword ptr [esp + 0x18]
    WriteGameRoadPosition_0045701d:
        MOV ebp, edi
    WriteGameRoadPosition_0045701f:
        FDIV dword ptr [edx]
    WriteGameRoadPosition_00457021:
        FADD dword ptr [carpathsLiteral_008fa368]
    WriteGameRoadPosition_00457027:
        JMP WriteGameRoadPosition_00456f7e
    WriteGameRoadPosition_0045702c:
        XOR edx, edx
    WriteGameRoadPosition_0045702e:
        MOV eax, dword ptr [esp + 0x14]
    WriteGameRoadPosition_00457032:
        MOV dword ptr [eax], edx
    WriteGameRoadPosition_00457034:
        MOV dword ptr [eax + 4], edx
    WriteGameRoadPosition_00457037:
        MOV dword ptr [eax + 8], edx
    WriteGameRoadPosition_0045703a:
        ADD esp, 8
    WriteGameRoadPosition_0045703d:
        POP ebp
    WriteGameRoadPosition_0045703e:
        POP edi
    WriteGameRoadPosition_0045703f:
        RET 0xc
    }
}
__declspec(naked) std::uint32_t __fastcall WriteGameRoadFrame(NativeScoreRoadRegistry*, void*, float, NativeScoreVector*, NativeScoreVector*, std::int32_t) { //004568f4
    __asm {
    WriteGameRoadFrame_004568f4:
        PUSH edi
    WriteGameRoadFrame_004568f5:
        PUSH esi
    WriteGameRoadFrame_004568f6:
        PUSH ebp
    WriteGameRoadFrame_004568f7:
        PUSH esi
    WriteGameRoadFrame_004568f8:
        PUSH dword ptr [esp + 0x20]
    WriteGameRoadFrame_004568fc:
        CALL pathFindSpline
    WriteGameRoadFrame_00456901:
        MOV edx, eax
    WriteGameRoadFrame_00456903:
        TEST edx, edx
    WriteGameRoadFrame_00456905:
        JE WriteGameRoadFrame_00456c13
    WriteGameRoadFrame_0045690b:
        XOR edi, edi
    WriteGameRoadFrame_0045690d:
        MOV ecx, dword ptr [edx + 8]
    WriteGameRoadFrame_00456910:
        MOV esi, ecx
    WriteGameRoadFrame_00456912:
        DEC esi
    WriteGameRoadFrame_00456913:
        JNE WriteGameRoadFrame_0045691a
    WriteGameRoadFrame_00456915:
        MOV ebp, dword ptr [edx + 0xc]
    WriteGameRoadFrame_00456918:
        JMP WriteGameRoadFrame_00456929
    WriteGameRoadFrame_0045691a:
        MOV ebp, dword ptr [edx + 0xc]
    WriteGameRoadFrame_0045691d:
        FLD dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456921:
        FCOMP dword ptr [ebp + 4]
    WriteGameRoadFrame_00456924:
        FNSTSW ax
    WriteGameRoadFrame_00456926:
        SAHF
    WriteGameRoadFrame_00456927:
        JA WriteGameRoadFrame_00456937
    WriteGameRoadFrame_00456929:
        FLD dword ptr [ebp]
    WriteGameRoadFrame_0045692c:
        XOR esi, esi
    WriteGameRoadFrame_0045692e:
        FDIVR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456932:
        JMP WriteGameRoadFrame_004569e8
    WriteGameRoadFrame_00456937:
        LEA eax, [ecx + ecx - 2]
    WriteGameRoadFrame_0045693b:
        ADD eax, eax
    WriteGameRoadFrame_0045693d:
        ADD eax, eax
    WriteGameRoadFrame_0045693f:
        SUB eax, esi
    WriteGameRoadFrame_00456941:
        FLD dword ptr [ebp + eax*8 - 0x34]
    WriteGameRoadFrame_00456945:
        FCOM dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456949:
        FNSTSW ax
    WriteGameRoadFrame_0045694b:
        SAHF
    WriteGameRoadFrame_0045694c:
        JBE WriteGameRoadFrame_004569d6
    WriteGameRoadFrame_00456952:
        FSTP st(0)
    WriteGameRoadFrame_00456954:
        TEST esi, esi
    WriteGameRoadFrame_00456956:
        JL WriteGameRoadFrame_004569b9
    WriteGameRoadFrame_00456958:
        MOV dword ptr [esp], ebx
    WriteGameRoadFrame_0045695b:
        FLD dword ptr [esp + 0x14]
    WriteGameRoadFrame_0045695f:
        LEA ebx, [esi + edi]
    WriteGameRoadFrame_00456962:
        MOV ecx, ebx
    WriteGameRoadFrame_00456964:
        SHR ecx, 0x1f
    WriteGameRoadFrame_00456967:
        ADD ebx, ecx
    WriteGameRoadFrame_00456969:
        SAR ebx, 1
    WriteGameRoadFrame_0045696b:
        LEA ecx, [ebx + ebx]
    WriteGameRoadFrame_0045696e:
        ADD ecx, ecx
    WriteGameRoadFrame_00456970:
        ADD ecx, ecx
    WriteGameRoadFrame_00456972:
        SUB ecx, ebx
    WriteGameRoadFrame_00456974:
        ADD ecx, ecx
    WriteGameRoadFrame_00456976:
        ADD ecx, ecx
    WriteGameRoadFrame_00456978:
        ADD ecx, ecx
    WriteGameRoadFrame_0045697a:
        ADD ecx, ebp
    WriteGameRoadFrame_0045697c:
        CMP ebx, edi
    WriteGameRoadFrame_0045697e:
        FLD dword ptr [ecx + 4]
    WriteGameRoadFrame_00456981:
        JE WriteGameRoadFrame_00456bcb
    WriteGameRoadFrame_00456987:
        FCOM st(1)
    WriteGameRoadFrame_00456989:
        FNSTSW ax
    WriteGameRoadFrame_0045698b:
        SAHF
    WriteGameRoadFrame_0045698c:
        JAE WriteGameRoadFrame_00456994
    WriteGameRoadFrame_0045698e:
        FSTP st(0)
    WriteGameRoadFrame_00456990:
        MOV edi, ebx
    WriteGameRoadFrame_00456992:
        JMP WriteGameRoadFrame_004569b0
    WriteGameRoadFrame_00456994:
        LEA esi, [ebx + ebx]
    WriteGameRoadFrame_00456997:
        ADD esi, esi
    WriteGameRoadFrame_00456999:
        ADD esi, esi
    WriteGameRoadFrame_0045699b:
        SUB esi, ebx
    WriteGameRoadFrame_0045699d:
        FXCH st(1)
    WriteGameRoadFrame_0045699f:
        FCOM dword ptr [ebp + esi*8 - 0x34]
    WriteGameRoadFrame_004569a3:
        FNSTSW ax
    WriteGameRoadFrame_004569a5:
        SAHF
    WriteGameRoadFrame_004569a6:
        JAE WriteGameRoadFrame_00456bb3
    WriteGameRoadFrame_004569ac:
        FSTP st(1)
    WriteGameRoadFrame_004569ae:
        MOV esi, ebx
    WriteGameRoadFrame_004569b0:
        CMP edi, esi
    WriteGameRoadFrame_004569b2:
        JLE WriteGameRoadFrame_0045695f
    WriteGameRoadFrame_004569b4:
        FSTP st(0)
    WriteGameRoadFrame_004569b6:
        MOV ebx, dword ptr [esp]
    WriteGameRoadFrame_004569b9:
        LEA ecx, [esi + esi]
    WriteGameRoadFrame_004569bc:
        ADD ecx, ecx
    WriteGameRoadFrame_004569be:
        ADD ecx, ecx
    WriteGameRoadFrame_004569c0:
        SUB ecx, esi
    WriteGameRoadFrame_004569c2:
        FLD dword ptr [ebp + ecx*8 + 4]
    WriteGameRoadFrame_004569c6:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_004569ca:
        FDIV dword ptr [ebp + ecx*8]
    WriteGameRoadFrame_004569ce:
        FADD dword ptr [carpathsLiteral_008fa340]
    WriteGameRoadFrame_004569d4:
        JMP WriteGameRoadFrame_004569e8
    WriteGameRoadFrame_004569d6:
        LEA ecx, [ecx + ecx - 2]
    WriteGameRoadFrame_004569da:
        ADD ecx, ecx
    WriteGameRoadFrame_004569dc:
        ADD ecx, ecx
    WriteGameRoadFrame_004569de:
        SUB ecx, esi
    WriteGameRoadFrame_004569e0:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_004569e4:
        FDIV dword ptr [ebp + ecx*8]
    WriteGameRoadFrame_004569e8:
        LEA ecx, [esi + esi]
    WriteGameRoadFrame_004569eb:
        ADD ecx, ecx
    WriteGameRoadFrame_004569ed:
        ADD ecx, ecx
    WriteGameRoadFrame_004569ef:
        SUB ecx, esi
    WriteGameRoadFrame_004569f1:
        FLD dword ptr [ebp + ecx*8 + 0x2c]
    WriteGameRoadFrame_004569f5:
        FMUL st(0), st(1)
    WriteGameRoadFrame_004569f7:
        FLD dword ptr [ebp + ecx*8 + 0x30]
    WriteGameRoadFrame_004569fb:
        FMUL st(0), st(2)
    WriteGameRoadFrame_004569fd:
        FLD dword ptr [ebp + ecx*8 + 0x34]
    WriteGameRoadFrame_00456a01:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456a03:
        FXCH st(2)
    WriteGameRoadFrame_00456a05:
        FADD dword ptr [ebp + ecx*8 + 0x20]
    WriteGameRoadFrame_00456a09:
        FXCH st(1)
    WriteGameRoadFrame_00456a0b:
        FADD dword ptr [ebp + ecx*8 + 0x24]
    WriteGameRoadFrame_00456a0f:
        FXCH st(1)
    WriteGameRoadFrame_00456a11:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456a13:
        FXCH st(1)
    WriteGameRoadFrame_00456a15:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456a17:
        FXCH st(2)
    WriteGameRoadFrame_00456a19:
        FADD dword ptr [ebp + ecx*8 + 0x28]
    WriteGameRoadFrame_00456a1d:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456a1f:
        FXCH st(1)
    WriteGameRoadFrame_00456a21:
        FADD dword ptr [ebp + ecx*8 + 0x14]
    WriteGameRoadFrame_00456a25:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456a27:
        FXCH st(2)
    WriteGameRoadFrame_00456a29:
        FADD dword ptr [ebp + ecx*8 + 0x18]
    WriteGameRoadFrame_00456a2d:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456a2f:
        FXCH st(1)
    WriteGameRoadFrame_00456a31:
        FADD dword ptr [ebp + ecx*8 + 0x1c]
    WriteGameRoadFrame_00456a35:
        FMULP st(3), st(0)
    WriteGameRoadFrame_00456a37:
        FXCH st(1)
    WriteGameRoadFrame_00456a39:
        FADD dword ptr [ebp + ecx*8 + 8]
    WriteGameRoadFrame_00456a3d:
        FXCH st(1)
    WriteGameRoadFrame_00456a3f:
        FADD dword ptr [ebp + ecx*8 + 0xc]
    WriteGameRoadFrame_00456a43:
        FXCH st(2)
    WriteGameRoadFrame_00456a45:
        FADD dword ptr [ebp + ecx*8 + 0x10]
    WriteGameRoadFrame_00456a49:
        MOV ebp, dword ptr [esp + 0x18]
    WriteGameRoadFrame_00456a4d:
        FXCH st(1)
    WriteGameRoadFrame_00456a4f:
        FSTP dword ptr [ebp]
    WriteGameRoadFrame_00456a52:
        FXCH st(1)
    WriteGameRoadFrame_00456a54:
        FSTP dword ptr [ebp + 4]
    WriteGameRoadFrame_00456a57:
        FSTP dword ptr [ebp + 8]
    WriteGameRoadFrame_00456a5a:
        XOR ebp, ebp
    WriteGameRoadFrame_00456a5c:
        MOV esi, dword ptr [edx + 8]
    WriteGameRoadFrame_00456a5f:
        MOV ecx, esi
    WriteGameRoadFrame_00456a61:
        DEC ecx
    WriteGameRoadFrame_00456a62:
        JNE WriteGameRoadFrame_00456a69
    WriteGameRoadFrame_00456a64:
        MOV edx, dword ptr [edx + 0xc]
    WriteGameRoadFrame_00456a67:
        JMP WriteGameRoadFrame_00456a78
    WriteGameRoadFrame_00456a69:
        MOV edx, dword ptr [edx + 0xc]
    WriteGameRoadFrame_00456a6c:
        FLD dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456a70:
        FCOMP dword ptr [edx + 4]
    WriteGameRoadFrame_00456a73:
        FNSTSW ax
    WriteGameRoadFrame_00456a75:
        SAHF
    WriteGameRoadFrame_00456a76:
        JA WriteGameRoadFrame_00456a85
    WriteGameRoadFrame_00456a78:
        FLD dword ptr [edx]
    WriteGameRoadFrame_00456a7a:
        XOR ecx, ecx
    WriteGameRoadFrame_00456a7c:
        FDIVR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456a80:
        JMP WriteGameRoadFrame_00456b34
    WriteGameRoadFrame_00456a85:
        LEA edi, [esi + esi - 2]
    WriteGameRoadFrame_00456a89:
        ADD edi, edi
    WriteGameRoadFrame_00456a8b:
        ADD edi, edi
    WriteGameRoadFrame_00456a8d:
        SUB edi, ecx
    WriteGameRoadFrame_00456a8f:
        FLD dword ptr [edx + edi*8 - 0x34]
    WriteGameRoadFrame_00456a93:
        FCOM dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456a97:
        FNSTSW ax
    WriteGameRoadFrame_00456a99:
        SAHF
    WriteGameRoadFrame_00456a9a:
        JBE WriteGameRoadFrame_00456b23
    WriteGameRoadFrame_00456aa0:
        FSTP st(0)
    WriteGameRoadFrame_00456aa2:
        TEST ecx, ecx
    WriteGameRoadFrame_00456aa4:
        JL WriteGameRoadFrame_00456b07
    WriteGameRoadFrame_00456aa6:
        MOV dword ptr [esp], ebx
    WriteGameRoadFrame_00456aa9:
        FLD dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456aad:
        LEA edi, [ecx + ebp]
    WriteGameRoadFrame_00456ab0:
        MOV eax, edi
    WriteGameRoadFrame_00456ab2:
        SHR eax, 0x1f
    WriteGameRoadFrame_00456ab5:
        ADD edi, eax
    WriteGameRoadFrame_00456ab7:
        SAR edi, 1
    WriteGameRoadFrame_00456ab9:
        LEA esi, [edi + edi]
    WriteGameRoadFrame_00456abc:
        ADD esi, esi
    WriteGameRoadFrame_00456abe:
        ADD esi, esi
    WriteGameRoadFrame_00456ac0:
        SUB esi, edi
    WriteGameRoadFrame_00456ac2:
        ADD esi, esi
    WriteGameRoadFrame_00456ac4:
        ADD esi, esi
    WriteGameRoadFrame_00456ac6:
        ADD esi, esi
    WriteGameRoadFrame_00456ac8:
        ADD esi, edx
    WriteGameRoadFrame_00456aca:
        CMP edi, ebp
    WriteGameRoadFrame_00456acc:
        FLD dword ptr [esi + 4]
    WriteGameRoadFrame_00456acf:
        JE WriteGameRoadFrame_00456bfb
    WriteGameRoadFrame_00456ad5:
        FCOM st(1)
    WriteGameRoadFrame_00456ad7:
        FNSTSW ax
    WriteGameRoadFrame_00456ad9:
        SAHF
    WriteGameRoadFrame_00456ada:
        JAE WriteGameRoadFrame_00456ae2
    WriteGameRoadFrame_00456adc:
        FSTP st(0)
    WriteGameRoadFrame_00456ade:
        MOV ebp, edi
    WriteGameRoadFrame_00456ae0:
        JMP WriteGameRoadFrame_00456afe
    WriteGameRoadFrame_00456ae2:
        LEA ecx, [edi + edi]
    WriteGameRoadFrame_00456ae5:
        ADD ecx, ecx
    WriteGameRoadFrame_00456ae7:
        ADD ecx, ecx
    WriteGameRoadFrame_00456ae9:
        SUB ecx, edi
    WriteGameRoadFrame_00456aeb:
        FXCH st(1)
    WriteGameRoadFrame_00456aed:
        FCOM dword ptr [edx + ecx*8 - 0x34]
    WriteGameRoadFrame_00456af1:
        FNSTSW ax
    WriteGameRoadFrame_00456af3:
        SAHF
    WriteGameRoadFrame_00456af4:
        JAE WriteGameRoadFrame_00456be3
    WriteGameRoadFrame_00456afa:
        FSTP st(1)
    WriteGameRoadFrame_00456afc:
        MOV ecx, edi
    WriteGameRoadFrame_00456afe:
        CMP ebp, ecx
    WriteGameRoadFrame_00456b00:
        JLE WriteGameRoadFrame_00456aad
    WriteGameRoadFrame_00456b02:
        FSTP st(0)
    WriteGameRoadFrame_00456b04:
        MOV ebx, dword ptr [esp]
    WriteGameRoadFrame_00456b07:
        LEA eax, [ecx + ecx]
    WriteGameRoadFrame_00456b0a:
        ADD eax, eax
    WriteGameRoadFrame_00456b0c:
        ADD eax, eax
    WriteGameRoadFrame_00456b0e:
        SUB eax, ecx
    WriteGameRoadFrame_00456b10:
        FLD dword ptr [edx + eax*8 + 4]
    WriteGameRoadFrame_00456b14:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456b18:
        FDIV dword ptr [edx + eax*8]
    WriteGameRoadFrame_00456b1b:
        FADD dword ptr [carpathsLiteral_008fa340]
    WriteGameRoadFrame_00456b21:
        JMP WriteGameRoadFrame_00456b34
    WriteGameRoadFrame_00456b23:
        LEA eax, [esi + esi - 2]
    WriteGameRoadFrame_00456b27:
        ADD eax, eax
    WriteGameRoadFrame_00456b29:
        ADD eax, eax
    WriteGameRoadFrame_00456b2b:
        SUB eax, ecx
    WriteGameRoadFrame_00456b2d:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456b31:
        FDIV dword ptr [edx + eax*8]
    WriteGameRoadFrame_00456b34:
        LEA eax, [ecx + ecx]
    WriteGameRoadFrame_00456b37:
        ADD eax, eax
    WriteGameRoadFrame_00456b39:
        ADD eax, eax
    WriteGameRoadFrame_00456b3b:
        SUB eax, ecx
    WriteGameRoadFrame_00456b3d:
        FLD dword ptr [carpathsLiteral_008fa344]
    WriteGameRoadFrame_00456b43:
        FLD dword ptr [edx + eax*8 + 0x2c]
    WriteGameRoadFrame_00456b47:
        FMUL st(0), st(1)
    WriteGameRoadFrame_00456b49:
        FMUL st(0), st(2)
    WriteGameRoadFrame_00456b4b:
        FLD dword ptr [edx + eax*8 + 0x30]
    WriteGameRoadFrame_00456b4f:
        FMUL st(0), st(2)
    WriteGameRoadFrame_00456b51:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456b53:
        FLD dword ptr [edx + eax*8 + 0x34]
    WriteGameRoadFrame_00456b57:
        FMULP st(3), st(0)
    WriteGameRoadFrame_00456b59:
        FXCH st(2)
    WriteGameRoadFrame_00456b5b:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456b5d:
        FLD dword ptr [carpathsLiteral_008fa348]
    WriteGameRoadFrame_00456b63:
        FLD dword ptr [edx + eax*8 + 0x20]
    WriteGameRoadFrame_00456b67:
        FMUL st(0), st(1)
    WriteGameRoadFrame_00456b69:
        FADDP st(3), st(0)
    WriteGameRoadFrame_00456b6b:
        FXCH st(2)
    WriteGameRoadFrame_00456b6d:
        FMUL st(0), st(4)
    WriteGameRoadFrame_00456b6f:
        FLD dword ptr [edx + eax*8 + 0x24]
    WriteGameRoadFrame_00456b73:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456b75:
        FADDP st(4), st(0)
    WriteGameRoadFrame_00456b77:
        FLD dword ptr [edx + eax*8 + 0x28]
    WriteGameRoadFrame_00456b7b:
        FMULP st(3), st(0)
    WriteGameRoadFrame_00456b7d:
        FXCH st(2)
    WriteGameRoadFrame_00456b7f:
        FADDP st(1), st(0)
    WriteGameRoadFrame_00456b81:
        FXCH st(2)
    WriteGameRoadFrame_00456b83:
        FMUL st(0), st(3)
    WriteGameRoadFrame_00456b85:
        FXCH st(3)
    WriteGameRoadFrame_00456b87:
        FMULP st(2), st(0)
    WriteGameRoadFrame_00456b89:
        FADD dword ptr [edx + eax*8 + 0x14]
    WriteGameRoadFrame_00456b8d:
        FXCH st(2)
    WriteGameRoadFrame_00456b8f:
        FADD dword ptr [edx + eax*8 + 0x18]
    WriteGameRoadFrame_00456b93:
        FXCH st(1)
    WriteGameRoadFrame_00456b95:
        FADD dword ptr [edx + eax*8 + 0x1c]
    WriteGameRoadFrame_00456b99:
        MOV edx, dword ptr [esp + 0x1c]
    WriteGameRoadFrame_00456b9d:
        MOV eax, 1
    WriteGameRoadFrame_00456ba2:
        FXCH st(2)
    WriteGameRoadFrame_00456ba4:
        FSTP dword ptr [edx]
    WriteGameRoadFrame_00456ba6:
        FSTP dword ptr [edx + 4]
    WriteGameRoadFrame_00456ba9:
        FSTP dword ptr [edx + 8]
    WriteGameRoadFrame_00456bac:
        POP ecx
    WriteGameRoadFrame_00456bad:
        POP ebp
    WriteGameRoadFrame_00456bae:
        POP esi
    WriteGameRoadFrame_00456baf:
        POP edi
    WriteGameRoadFrame_00456bb0:
        RET 0x10
    WriteGameRoadFrame_00456bb3:
        FSTP st(0)
    WriteGameRoadFrame_00456bb5:
        MOV esi, ebx
    WriteGameRoadFrame_00456bb7:
        MOV ebx, dword ptr [esp]
    WriteGameRoadFrame_00456bba:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456bbe:
        FDIV dword ptr [ecx]
    WriteGameRoadFrame_00456bc0:
        FADD dword ptr [carpathsLiteral_008fa340]
    WriteGameRoadFrame_00456bc6:
        JMP WriteGameRoadFrame_004569e8
    WriteGameRoadFrame_00456bcb:
        FSTP st(1)
    WriteGameRoadFrame_00456bcd:
        MOV ebx, dword ptr [esp]
    WriteGameRoadFrame_00456bd0:
        MOV esi, edi
    WriteGameRoadFrame_00456bd2:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456bd6:
        FDIV dword ptr [ecx]
    WriteGameRoadFrame_00456bd8:
        FADD dword ptr [carpathsLiteral_008fa340]
    WriteGameRoadFrame_00456bde:
        JMP WriteGameRoadFrame_004569e8
    WriteGameRoadFrame_00456be3:
        FSTP st(0)
    WriteGameRoadFrame_00456be5:
        MOV ebx, dword ptr [esp]
    WriteGameRoadFrame_00456be8:
        MOV ecx, edi
    WriteGameRoadFrame_00456bea:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456bee:
        FDIV dword ptr [esi]
    WriteGameRoadFrame_00456bf0:
        FADD dword ptr [carpathsLiteral_008fa340]
    WriteGameRoadFrame_00456bf6:
        JMP WriteGameRoadFrame_00456b34
    WriteGameRoadFrame_00456bfb:
        FSTP st(1)
    WriteGameRoadFrame_00456bfd:
        MOV ebx, dword ptr [esp]
    WriteGameRoadFrame_00456c00:
        MOV ecx, ebp
    WriteGameRoadFrame_00456c02:
        FSUBR dword ptr [esp + 0x14]
    WriteGameRoadFrame_00456c06:
        FDIV dword ptr [esi]
    WriteGameRoadFrame_00456c08:
        FADD dword ptr [carpathsLiteral_008fa340]
    WriteGameRoadFrame_00456c0e:
        JMP WriteGameRoadFrame_00456b34
    WriteGameRoadFrame_00456c13:
        XOR eax, eax
    WriteGameRoadFrame_00456c15:
        POP ecx
    WriteGameRoadFrame_00456c16:
        POP ebp
    WriteGameRoadFrame_00456c17:
        POP esi
    WriteGameRoadFrame_00456c18:
        POP edi
    WriteGameRoadFrame_00456c19:
        RET 0x10
    }
}
__declspec(naked) float __fastcall ScaleGameRoadParameter(NativeScoreRoad*, void*, float) { //0045706c
    __asm {
    ScaleGameRoadParameter_0045706c:
        FLD dword ptr [ecx + 0x48]
    ScaleGameRoadParameter_0045706f:
        FMUL dword ptr [esp + 4]
    ScaleGameRoadParameter_00457073:
        RET 4
    }
}
__declspec(naked) void __fastcall WriteGameCarPathPosition(NativeScorePath*, void*, NativeScoreVector*, std::int32_t, float) { //0043d020
    __asm {
    WriteGameCarPathPosition_0043d020:
        PUSH edi
    WriteGameCarPathPosition_0043d021:
        PUSH esi
    WriteGameCarPathPosition_0043d022:
        PUSH ebp
    WriteGameCarPathPosition_0043d023:
        PUSH ebx
    WriteGameCarPathPosition_0043d024:
        PUSH esi
    WriteGameCarPathPosition_0043d025:
        MOV esi, ecx
    WriteGameCarPathPosition_0043d027:
        MOV ebx, dword ptr [esp + 0x1c]
    WriteGameCarPathPosition_0043d02b:
        TEST ebx, ebx
    WriteGameCarPathPosition_0043d02d:
        JL WriteGameCarPathPosition_0043d06c
    WriteGameCarPathPosition_0043d02f:
        LEA ebp, [esi + 0x10]
    WriteGameCarPathPosition_0043d032:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathPosition_0043d035:
        LEA ecx, [ebx + ebx]
    WriteGameCarPathPosition_0043d038:
        LEA edi, [ecx + ecx]
    WriteGameCarPathPosition_0043d03b:
        ADD edi, edx
    WriteGameCarPathPosition_0043d03d:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d041:
        FCOMP dword ptr [edi]
    WriteGameCarPathPosition_0043d043:
        FNSTSW ax
    WriteGameCarPathPosition_0043d045:
        SAHF
    WriteGameCarPathPosition_0043d046:
        JB WriteGameCarPathPosition_0043d072
    WriteGameCarPathPosition_0043d048:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathPosition_0043d04b:
        MOV ecx, dword ptr [eax + ecx*2]
    WriteGameCarPathPosition_0043d04e:
        MOV edx, dword ptr [ecx]
    WriteGameCarPathPosition_0043d050:
        CALL dword ptr [edx + 4]
    WriteGameCarPathPosition_0043d053:
        FLD dword ptr [edi]
    WriteGameCarPathPosition_0043d055:
        FADDP st(1), st(0)
    WriteGameCarPathPosition_0043d057:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d05b:
        FCOMPP
    WriteGameCarPathPosition_0043d05d:
        FNSTSW ax
    WriteGameCarPathPosition_0043d05f:
        SAHF
    WriteGameCarPathPosition_0043d060:
        JBE WriteGameCarPathPosition_0043d067
    WriteGameCarPathPosition_0043d062:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathPosition_0043d065:
        JMP WriteGameCarPathPosition_0043d072
    WriteGameCarPathPosition_0043d067:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathPosition_0043d06a:
        JMP WriteGameCarPathPosition_0043d0e5
    WriteGameCarPathPosition_0043d06c:
        LEA ebp, [esi + 0x10]
    WriteGameCarPathPosition_0043d06f:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathPosition_0043d072:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d076:
        FCOMP dword ptr [carpathsLiteral_008f9c9c]
    WriteGameCarPathPosition_0043d07c:
        FNSTSW ax
    WriteGameCarPathPosition_0043d07e:
        SAHF
    WriteGameCarPathPosition_0043d07f:
        JB WriteGameCarPathPosition_0043d0e3
    WriteGameCarPathPosition_0043d081:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d085:
        FCOMP dword ptr [esi + 0x20]
    WriteGameCarPathPosition_0043d088:
        FNSTSW ax
    WriteGameCarPathPosition_0043d08a:
        SAHF
    WriteGameCarPathPosition_0043d08b:
        JAE WriteGameCarPathPosition_0043d0dd
    WriteGameCarPathPosition_0043d08d:
        XOR ebx, ebx
    WriteGameCarPathPosition_0043d08f:
        MOV ecx, dword ptr [esi + 4]
    WriteGameCarPathPosition_0043d092:
        TEST ecx, ecx
    WriteGameCarPathPosition_0043d094:
        JLE WriteGameCarPathPosition_0043d0d9
    WriteGameCarPathPosition_0043d096:
        LEA edi, [ebx + ebx]
    WriteGameCarPathPosition_0043d099:
        ADD edi, edi
    WriteGameCarPathPosition_0043d09b:
        MOV dword ptr [esp], ebp
    WriteGameCarPathPosition_0043d09e:
        LEA ebp, [edx + edi]
    WriteGameCarPathPosition_0043d0a1:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d0a5:
        FCOMP dword ptr [edx + ebx*4]
    WriteGameCarPathPosition_0043d0a8:
        FNSTSW ax
    WriteGameCarPathPosition_0043d0aa:
        SAHF
    WriteGameCarPathPosition_0043d0ab:
        JB WriteGameCarPathPosition_0043d0d1
    WriteGameCarPathPosition_0043d0ad:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathPosition_0043d0b0:
        MOV ecx, dword ptr [eax + edi]
    WriteGameCarPathPosition_0043d0b3:
        MOV edx, dword ptr [ecx]
    WriteGameCarPathPosition_0043d0b5:
        CALL dword ptr [edx + 4]
    WriteGameCarPathPosition_0043d0b8:
        FLD dword ptr [ebp]
    WriteGameCarPathPosition_0043d0bb:
        FADDP st(1), st(0)
    WriteGameCarPathPosition_0043d0bd:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d0c1:
        FCOMPP
    WriteGameCarPathPosition_0043d0c3:
        FNSTSW ax
    WriteGameCarPathPosition_0043d0c5:
        SAHF
    WriteGameCarPathPosition_0043d0c6:
        JBE WriteGameCarPathPosition_0043d111
    WriteGameCarPathPosition_0043d0c8:
        MOV ecx, dword ptr [esi + 4]
    WriteGameCarPathPosition_0043d0cb:
        MOV eax, dword ptr [esp]
    WriteGameCarPathPosition_0043d0ce:
        MOV edx, dword ptr [eax + 8]
    WriteGameCarPathPosition_0043d0d1:
        ADD edi, 4
    WriteGameCarPathPosition_0043d0d4:
        INC ebx
    WriteGameCarPathPosition_0043d0d5:
        CMP ebx, ecx
    WriteGameCarPathPosition_0043d0d7:
        JL WriteGameCarPathPosition_0043d09e
    WriteGameCarPathPosition_0043d0d9:
        XOR ebx, ebx
    WriteGameCarPathPosition_0043d0db:
        JMP WriteGameCarPathPosition_0043d0e5
    WriteGameCarPathPosition_0043d0dd:
        MOV ebx, dword ptr [esi + 4]
    WriteGameCarPathPosition_0043d0e0:
        DEC ebx
    WriteGameCarPathPosition_0043d0e1:
        JMP WriteGameCarPathPosition_0043d0e5
    WriteGameCarPathPosition_0043d0e3:
        XOR ebx, ebx
    WriteGameCarPathPosition_0043d0e5:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathPosition_0043d0e8:
        MOV ecx, dword ptr [eax + ebx*4]
    WriteGameCarPathPosition_0043d0eb:
        MOV esi, dword ptr [ecx]
    WriteGameCarPathPosition_0043d0ed:
        ADD esp, -8
    WriteGameCarPathPosition_0043d0f0:
        MOV ebp, dword ptr [esp + 0x20]
    WriteGameCarPathPosition_0043d0f4:
        MOV dword ptr [esp], ebp
    WriteGameCarPathPosition_0043d0f7:
        FLD dword ptr [edx + ebx*4]
    WriteGameCarPathPosition_0043d0fa:
        FSUBR dword ptr [esp + 0x28]
    WriteGameCarPathPosition_0043d0fe:
        FSTP dword ptr [esp + 4]
    WriteGameCarPathPosition_0043d102:
        CALL dword ptr [esi + 8]
    WriteGameCarPathPosition_0043d105:
        MOV eax, dword ptr [esp + 0x18]
    WriteGameCarPathPosition_0043d109:
        POP ecx
    WriteGameCarPathPosition_0043d10a:
        POP ebx
    WriteGameCarPathPosition_0043d10b:
        POP ebp
    WriteGameCarPathPosition_0043d10c:
        POP esi
    WriteGameCarPathPosition_0043d10d:
        POP edi
    WriteGameCarPathPosition_0043d10e:
        RET 0xc
    WriteGameCarPathPosition_0043d111:
        MOV ebp, dword ptr [esp]
    WriteGameCarPathPosition_0043d114:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathPosition_0043d117:
        JMP WriteGameCarPathPosition_0043d0e5
    }
}
__declspec(naked) void __fastcall WriteGameCarPathTangent(NativeScorePath*, void*, NativeScoreVector*, std::int32_t, float) { //0043d11c
    __asm {
    WriteGameCarPathTangent_0043d11c:
        PUSH edi
    WriteGameCarPathTangent_0043d11d:
        PUSH esi
    WriteGameCarPathTangent_0043d11e:
        PUSH ebp
    WriteGameCarPathTangent_0043d11f:
        PUSH ebx
    WriteGameCarPathTangent_0043d120:
        PUSH esi
    WriteGameCarPathTangent_0043d121:
        MOV esi, ecx
    WriteGameCarPathTangent_0043d123:
        MOV ebx, dword ptr [esp + 0x1c]
    WriteGameCarPathTangent_0043d127:
        TEST ebx, ebx
    WriteGameCarPathTangent_0043d129:
        JL WriteGameCarPathTangent_0043d168
    WriteGameCarPathTangent_0043d12b:
        LEA ebp, [esi + 0x10]
    WriteGameCarPathTangent_0043d12e:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathTangent_0043d131:
        LEA ecx, [ebx + ebx]
    WriteGameCarPathTangent_0043d134:
        LEA edi, [ecx + ecx]
    WriteGameCarPathTangent_0043d137:
        ADD edi, edx
    WriteGameCarPathTangent_0043d139:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d13d:
        FCOMP dword ptr [edi]
    WriteGameCarPathTangent_0043d13f:
        FNSTSW ax
    WriteGameCarPathTangent_0043d141:
        SAHF
    WriteGameCarPathTangent_0043d142:
        JB WriteGameCarPathTangent_0043d16e
    WriteGameCarPathTangent_0043d144:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathTangent_0043d147:
        MOV ecx, dword ptr [eax + ecx*2]
    WriteGameCarPathTangent_0043d14a:
        MOV edx, dword ptr [ecx]
    WriteGameCarPathTangent_0043d14c:
        CALL dword ptr [edx + 4]
    WriteGameCarPathTangent_0043d14f:
        FLD dword ptr [edi]
    WriteGameCarPathTangent_0043d151:
        FADDP st(1), st(0)
    WriteGameCarPathTangent_0043d153:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d157:
        FCOMPP
    WriteGameCarPathTangent_0043d159:
        FNSTSW ax
    WriteGameCarPathTangent_0043d15b:
        SAHF
    WriteGameCarPathTangent_0043d15c:
        JBE WriteGameCarPathTangent_0043d163
    WriteGameCarPathTangent_0043d15e:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathTangent_0043d161:
        JMP WriteGameCarPathTangent_0043d16e
    WriteGameCarPathTangent_0043d163:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathTangent_0043d166:
        JMP WriteGameCarPathTangent_0043d1e1
    WriteGameCarPathTangent_0043d168:
        LEA ebp, [esi + 0x10]
    WriteGameCarPathTangent_0043d16b:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathTangent_0043d16e:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d172:
        FCOMP dword ptr [carpathsLiteral_008f9ca0]
    WriteGameCarPathTangent_0043d178:
        FNSTSW ax
    WriteGameCarPathTangent_0043d17a:
        SAHF
    WriteGameCarPathTangent_0043d17b:
        JB WriteGameCarPathTangent_0043d1df
    WriteGameCarPathTangent_0043d17d:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d181:
        FCOMP dword ptr [esi + 0x20]
    WriteGameCarPathTangent_0043d184:
        FNSTSW ax
    WriteGameCarPathTangent_0043d186:
        SAHF
    WriteGameCarPathTangent_0043d187:
        JAE WriteGameCarPathTangent_0043d1d9
    WriteGameCarPathTangent_0043d189:
        XOR ebx, ebx
    WriteGameCarPathTangent_0043d18b:
        MOV ecx, dword ptr [esi + 4]
    WriteGameCarPathTangent_0043d18e:
        TEST ecx, ecx
    WriteGameCarPathTangent_0043d190:
        JLE WriteGameCarPathTangent_0043d1d5
    WriteGameCarPathTangent_0043d192:
        LEA edi, [ebx + ebx]
    WriteGameCarPathTangent_0043d195:
        ADD edi, edi
    WriteGameCarPathTangent_0043d197:
        MOV dword ptr [esp], ebp
    WriteGameCarPathTangent_0043d19a:
        LEA ebp, [edx + edi]
    WriteGameCarPathTangent_0043d19d:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d1a1:
        FCOMP dword ptr [edx + ebx*4]
    WriteGameCarPathTangent_0043d1a4:
        FNSTSW ax
    WriteGameCarPathTangent_0043d1a6:
        SAHF
    WriteGameCarPathTangent_0043d1a7:
        JB WriteGameCarPathTangent_0043d1cd
    WriteGameCarPathTangent_0043d1a9:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathTangent_0043d1ac:
        MOV ecx, dword ptr [eax + edi]
    WriteGameCarPathTangent_0043d1af:
        MOV edx, dword ptr [ecx]
    WriteGameCarPathTangent_0043d1b1:
        CALL dword ptr [edx + 4]
    WriteGameCarPathTangent_0043d1b4:
        FLD dword ptr [ebp]
    WriteGameCarPathTangent_0043d1b7:
        FADDP st(1), st(0)
    WriteGameCarPathTangent_0043d1b9:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d1bd:
        FCOMPP
    WriteGameCarPathTangent_0043d1bf:
        FNSTSW ax
    WriteGameCarPathTangent_0043d1c1:
        SAHF
    WriteGameCarPathTangent_0043d1c2:
        JBE WriteGameCarPathTangent_0043d20d
    WriteGameCarPathTangent_0043d1c4:
        MOV ecx, dword ptr [esi + 4]
    WriteGameCarPathTangent_0043d1c7:
        MOV eax, dword ptr [esp]
    WriteGameCarPathTangent_0043d1ca:
        MOV edx, dword ptr [eax + 8]
    WriteGameCarPathTangent_0043d1cd:
        ADD edi, 4
    WriteGameCarPathTangent_0043d1d0:
        INC ebx
    WriteGameCarPathTangent_0043d1d1:
        CMP ebx, ecx
    WriteGameCarPathTangent_0043d1d3:
        JL WriteGameCarPathTangent_0043d19a
    WriteGameCarPathTangent_0043d1d5:
        XOR ebx, ebx
    WriteGameCarPathTangent_0043d1d7:
        JMP WriteGameCarPathTangent_0043d1e1
    WriteGameCarPathTangent_0043d1d9:
        MOV ebx, dword ptr [esi + 4]
    WriteGameCarPathTangent_0043d1dc:
        DEC ebx
    WriteGameCarPathTangent_0043d1dd:
        JMP WriteGameCarPathTangent_0043d1e1
    WriteGameCarPathTangent_0043d1df:
        XOR ebx, ebx
    WriteGameCarPathTangent_0043d1e1:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathTangent_0043d1e4:
        MOV ecx, dword ptr [eax + ebx*4]
    WriteGameCarPathTangent_0043d1e7:
        MOV esi, dword ptr [ecx]
    WriteGameCarPathTangent_0043d1e9:
        ADD esp, -8
    WriteGameCarPathTangent_0043d1ec:
        MOV ebp, dword ptr [esp + 0x20]
    WriteGameCarPathTangent_0043d1f0:
        MOV dword ptr [esp], ebp
    WriteGameCarPathTangent_0043d1f3:
        FLD dword ptr [edx + ebx*4]
    WriteGameCarPathTangent_0043d1f6:
        FSUBR dword ptr [esp + 0x28]
    WriteGameCarPathTangent_0043d1fa:
        FSTP dword ptr [esp + 4]
    WriteGameCarPathTangent_0043d1fe:
        CALL dword ptr [esi + 0xc]
    WriteGameCarPathTangent_0043d201:
        MOV eax, dword ptr [esp + 0x18]
    WriteGameCarPathTangent_0043d205:
        POP ecx
    WriteGameCarPathTangent_0043d206:
        POP ebx
    WriteGameCarPathTangent_0043d207:
        POP ebp
    WriteGameCarPathTangent_0043d208:
        POP esi
    WriteGameCarPathTangent_0043d209:
        POP edi
    WriteGameCarPathTangent_0043d20a:
        RET 0xc
    WriteGameCarPathTangent_0043d20d:
        MOV ebp, dword ptr [esp]
    WriteGameCarPathTangent_0043d210:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathTangent_0043d213:
        JMP WriteGameCarPathTangent_0043d1e1
    }
}
__declspec(naked) void __fastcall WriteGameCarPathWidth(NativeScorePath*, void*, NativeCarPathWidth*, std::int32_t, float) { //0043d218
    __asm {
    WriteGameCarPathWidth_0043d218:
        PUSH edi
    WriteGameCarPathWidth_0043d219:
        PUSH esi
    WriteGameCarPathWidth_0043d21a:
        PUSH ebp
    WriteGameCarPathWidth_0043d21b:
        PUSH ebx
    WriteGameCarPathWidth_0043d21c:
        PUSH esi
    WriteGameCarPathWidth_0043d21d:
        MOV esi, ecx
    WriteGameCarPathWidth_0043d21f:
        MOV ebx, dword ptr [esp + 0x1c]
    WriteGameCarPathWidth_0043d223:
        TEST ebx, ebx
    WriteGameCarPathWidth_0043d225:
        JL WriteGameCarPathWidth_0043d264
    WriteGameCarPathWidth_0043d227:
        LEA ebp, [esi + 0x10]
    WriteGameCarPathWidth_0043d22a:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathWidth_0043d22d:
        LEA ecx, [ebx + ebx]
    WriteGameCarPathWidth_0043d230:
        LEA edi, [ecx + ecx]
    WriteGameCarPathWidth_0043d233:
        ADD edi, edx
    WriteGameCarPathWidth_0043d235:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d239:
        FCOMP dword ptr [edi]
    WriteGameCarPathWidth_0043d23b:
        FNSTSW ax
    WriteGameCarPathWidth_0043d23d:
        SAHF
    WriteGameCarPathWidth_0043d23e:
        JB WriteGameCarPathWidth_0043d26a
    WriteGameCarPathWidth_0043d240:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathWidth_0043d243:
        MOV ecx, dword ptr [eax + ecx*2]
    WriteGameCarPathWidth_0043d246:
        MOV edx, dword ptr [ecx]
    WriteGameCarPathWidth_0043d248:
        CALL dword ptr [edx + 4]
    WriteGameCarPathWidth_0043d24b:
        FLD dword ptr [edi]
    WriteGameCarPathWidth_0043d24d:
        FADDP st(1), st(0)
    WriteGameCarPathWidth_0043d24f:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d253:
        FCOMPP
    WriteGameCarPathWidth_0043d255:
        FNSTSW ax
    WriteGameCarPathWidth_0043d257:
        SAHF
    WriteGameCarPathWidth_0043d258:
        JBE WriteGameCarPathWidth_0043d25f
    WriteGameCarPathWidth_0043d25a:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathWidth_0043d25d:
        JMP WriteGameCarPathWidth_0043d26a
    WriteGameCarPathWidth_0043d25f:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathWidth_0043d262:
        JMP WriteGameCarPathWidth_0043d2dd
    WriteGameCarPathWidth_0043d264:
        LEA ebp, [esi + 0x10]
    WriteGameCarPathWidth_0043d267:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathWidth_0043d26a:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d26e:
        FCOMP dword ptr [carpathsLiteral_008f9ca4]
    WriteGameCarPathWidth_0043d274:
        FNSTSW ax
    WriteGameCarPathWidth_0043d276:
        SAHF
    WriteGameCarPathWidth_0043d277:
        JB WriteGameCarPathWidth_0043d2db
    WriteGameCarPathWidth_0043d279:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d27d:
        FCOMP dword ptr [esi + 0x20]
    WriteGameCarPathWidth_0043d280:
        FNSTSW ax
    WriteGameCarPathWidth_0043d282:
        SAHF
    WriteGameCarPathWidth_0043d283:
        JAE WriteGameCarPathWidth_0043d2d5
    WriteGameCarPathWidth_0043d285:
        XOR ebx, ebx
    WriteGameCarPathWidth_0043d287:
        MOV ecx, dword ptr [esi + 4]
    WriteGameCarPathWidth_0043d28a:
        TEST ecx, ecx
    WriteGameCarPathWidth_0043d28c:
        JLE WriteGameCarPathWidth_0043d2d1
    WriteGameCarPathWidth_0043d28e:
        LEA edi, [ebx + ebx]
    WriteGameCarPathWidth_0043d291:
        ADD edi, edi
    WriteGameCarPathWidth_0043d293:
        MOV dword ptr [esp], ebp
    WriteGameCarPathWidth_0043d296:
        LEA ebp, [edx + edi]
    WriteGameCarPathWidth_0043d299:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d29d:
        FCOMP dword ptr [edx + ebx*4]
    WriteGameCarPathWidth_0043d2a0:
        FNSTSW ax
    WriteGameCarPathWidth_0043d2a2:
        SAHF
    WriteGameCarPathWidth_0043d2a3:
        JB WriteGameCarPathWidth_0043d2c9
    WriteGameCarPathWidth_0043d2a5:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathWidth_0043d2a8:
        MOV ecx, dword ptr [eax + edi]
    WriteGameCarPathWidth_0043d2ab:
        MOV edx, dword ptr [ecx]
    WriteGameCarPathWidth_0043d2ad:
        CALL dword ptr [edx + 4]
    WriteGameCarPathWidth_0043d2b0:
        FLD dword ptr [ebp]
    WriteGameCarPathWidth_0043d2b3:
        FADDP st(1), st(0)
    WriteGameCarPathWidth_0043d2b5:
        FLD dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d2b9:
        FCOMPP
    WriteGameCarPathWidth_0043d2bb:
        FNSTSW ax
    WriteGameCarPathWidth_0043d2bd:
        SAHF
    WriteGameCarPathWidth_0043d2be:
        JBE WriteGameCarPathWidth_0043d309
    WriteGameCarPathWidth_0043d2c0:
        MOV ecx, dword ptr [esi + 4]
    WriteGameCarPathWidth_0043d2c3:
        MOV eax, dword ptr [esp]
    WriteGameCarPathWidth_0043d2c6:
        MOV edx, dword ptr [eax + 8]
    WriteGameCarPathWidth_0043d2c9:
        ADD edi, 4
    WriteGameCarPathWidth_0043d2cc:
        INC ebx
    WriteGameCarPathWidth_0043d2cd:
        CMP ebx, ecx
    WriteGameCarPathWidth_0043d2cf:
        JL WriteGameCarPathWidth_0043d296
    WriteGameCarPathWidth_0043d2d1:
        XOR ebx, ebx
    WriteGameCarPathWidth_0043d2d3:
        JMP WriteGameCarPathWidth_0043d2dd
    WriteGameCarPathWidth_0043d2d5:
        MOV ebx, dword ptr [esi + 4]
    WriteGameCarPathWidth_0043d2d8:
        DEC ebx
    WriteGameCarPathWidth_0043d2d9:
        JMP WriteGameCarPathWidth_0043d2dd
    WriteGameCarPathWidth_0043d2db:
        XOR ebx, ebx
    WriteGameCarPathWidth_0043d2dd:
        MOV eax, dword ptr [esi + 8]
    WriteGameCarPathWidth_0043d2e0:
        MOV ecx, dword ptr [eax + ebx*4]
    WriteGameCarPathWidth_0043d2e3:
        MOV esi, dword ptr [ecx]
    WriteGameCarPathWidth_0043d2e5:
        ADD esp, -8
    WriteGameCarPathWidth_0043d2e8:
        MOV ebp, dword ptr [esp + 0x20]
    WriteGameCarPathWidth_0043d2ec:
        MOV dword ptr [esp], ebp
    WriteGameCarPathWidth_0043d2ef:
        FLD dword ptr [edx + ebx*4]
    WriteGameCarPathWidth_0043d2f2:
        FSUBR dword ptr [esp + 0x28]
    WriteGameCarPathWidth_0043d2f6:
        FSTP dword ptr [esp + 4]
    WriteGameCarPathWidth_0043d2fa:
        CALL dword ptr [esi + 0x18]
    WriteGameCarPathWidth_0043d2fd:
        MOV eax, dword ptr [esp + 0x18]
    WriteGameCarPathWidth_0043d301:
        POP ecx
    WriteGameCarPathWidth_0043d302:
        POP ebx
    WriteGameCarPathWidth_0043d303:
        POP ebp
    WriteGameCarPathWidth_0043d304:
        POP esi
    WriteGameCarPathWidth_0043d305:
        POP edi
    WriteGameCarPathWidth_0043d306:
        RET 0xc
    WriteGameCarPathWidth_0043d309:
        MOV ebp, dword ptr [esp]
    WriteGameCarPathWidth_0043d30c:
        MOV edx, dword ptr [ebp + 8]
    WriteGameCarPathWidth_0043d30f:
        JMP WriteGameCarPathWidth_0043d2dd
    }
}
__declspec(naked) std::int32_t __fastcall FindGameCarPathParameter(NativeScorePath*, void*, const NativeScoreVector*, NativeScoreVector*, float*) { //0043d400
    __asm {
    FindGameCarPathParameter_0043d400:
        SUB esp, 0x28
    FindGameCarPathParameter_0043d403:
        MOV edx, ecx
    FindGameCarPathParameter_0043d405:
        MOV ecx, 0xffffffff
    FindGameCarPathParameter_0043d40a:
        XOR eax, eax
    FindGameCarPathParameter_0043d40c:
        CMP dword ptr [edx + 4], 0
    FindGameCarPathParameter_0043d410:
        FLD dword ptr [carpathsLiteral_008f9cac]
    FindGameCarPathParameter_0043d416:
        JLE FindGameCarPathParameter_0043d4e8
    FindGameCarPathParameter_0043d41c:
        MOV dword ptr [esp + 0x1c], ecx
    FindGameCarPathParameter_0043d420:
        MOV dword ptr [esp + 0x18], ebx
    FindGameCarPathParameter_0043d424:
        MOV dword ptr [esp + 0x14], esi
    FindGameCarPathParameter_0043d428:
        MOV ebx, eax
    FindGameCarPathParameter_0043d42a:
        MOV esi, dword ptr [esp + 0x2c]
    FindGameCarPathParameter_0043d42e:
        MOV dword ptr [esp + 0x10], edi
    FindGameCarPathParameter_0043d432:
        MOV dword ptr [esp + 0xc], ebp
    FindGameCarPathParameter_0043d436:
        FSTP dword ptr [esp + 0x20]
    FindGameCarPathParameter_0043d43a:
        MOV ebp, edx
    FindGameCarPathParameter_0043d43c:
        MOV edi, dword ptr [ebp + 8]
    FindGameCarPathParameter_0043d43f:
        MOV ecx, dword ptr [edi + ebx*4]
    FindGameCarPathParameter_0043d442:
        MOV edi, dword ptr [ecx]
    FindGameCarPathParameter_0043d444:
        PUSH esi
    FindGameCarPathParameter_0043d445:
        CALL dword ptr [edi + 0x14]
    FindGameCarPathParameter_0043d448:
        FSTP dword ptr [esp + 0x24]
    FindGameCarPathParameter_0043d44c:
        MOV edi, dword ptr [ebp + 8]
    FindGameCarPathParameter_0043d44f:
        MOV ecx, dword ptr [edi + ebx*4]
    FindGameCarPathParameter_0043d452:
        MOV eax, dword ptr [ecx]
    FindGameCarPathParameter_0043d454:
        ADD esp, -8
    FindGameCarPathParameter_0043d457:
        LEA edi, [esp + 8]
    FindGameCarPathParameter_0043d45b:
        MOV dword ptr [esp], edi
    FindGameCarPathParameter_0043d45e:
        FLD dword ptr [esp + 0x2c]
    FindGameCarPathParameter_0043d462:
        FSTP dword ptr [esp + 4]
    FindGameCarPathParameter_0043d466:
        CALL dword ptr [eax + 8]
    FindGameCarPathParameter_0043d469:
        FLD dword ptr [esp]
    FindGameCarPathParameter_0043d46c:
        MOV edx, dword ptr [esp]
    FindGameCarPathParameter_0043d46f:
        MOV ecx, dword ptr [esp + 4]
    FindGameCarPathParameter_0043d473:
        FSUB dword ptr [esi]
    FindGameCarPathParameter_0043d475:
        MOV edi, dword ptr [esp + 8]
    FindGameCarPathParameter_0043d479:
        FMUL st(0), st(0)
    FindGameCarPathParameter_0043d47b:
        FLD dword ptr [esp + 4]
    FindGameCarPathParameter_0043d47f:
        FSUB dword ptr [esi + 4]
    FindGameCarPathParameter_0043d482:
        FLD dword ptr [esp + 8]
    FindGameCarPathParameter_0043d486:
        FXCH st(1)
    FindGameCarPathParameter_0043d488:
        FMUL st(0), st(0)
    FindGameCarPathParameter_0043d48a:
        FADDP st(2), st(0)
    FindGameCarPathParameter_0043d48c:
        FSUB dword ptr [esi + 8]
    FindGameCarPathParameter_0043d48f:
        FMUL st(0), st(0)
    FindGameCarPathParameter_0043d491:
        FADDP st(1), st(0)
    FindGameCarPathParameter_0043d493:
        FCOM dword ptr [esp + 0x20]
    FindGameCarPathParameter_0043d497:
        FNSTSW ax
    FindGameCarPathParameter_0043d499:
        SAHF
    FindGameCarPathParameter_0043d49a:
        JAE FindGameCarPathParameter_0043d4c0
    FindGameCarPathParameter_0043d49c:
        MOV dword ptr [esp + 0x1c], ebx
    FindGameCarPathParameter_0043d4a0:
        MOV eax, dword ptr [esp + 0x30]
    FindGameCarPathParameter_0043d4a4:
        FST dword ptr [esp + 0x20]
    FindGameCarPathParameter_0043d4a8:
        MOV dword ptr [eax], edx
    FindGameCarPathParameter_0043d4aa:
        MOV dword ptr [eax + 4], ecx
    FindGameCarPathParameter_0043d4ad:
        MOV dword ptr [eax + 8], edi
    FindGameCarPathParameter_0043d4b0:
        MOV ecx, dword ptr [ebp + 0x18]
    FindGameCarPathParameter_0043d4b3:
        MOV edi, dword ptr [esp + 0x34]
    FindGameCarPathParameter_0043d4b7:
        FLD dword ptr [esp + 0x24]
    FindGameCarPathParameter_0043d4bb:
        FADD dword ptr [ecx + ebx*4]
    FindGameCarPathParameter_0043d4be:
        FSTP dword ptr [edi]
    FindGameCarPathParameter_0043d4c0:
        FSTP st(0)
    FindGameCarPathParameter_0043d4c2:
        INC ebx
    FindGameCarPathParameter_0043d4c3:
        CMP ebx, dword ptr [ebp + 4]
    FindGameCarPathParameter_0043d4c6:
        JL FindGameCarPathParameter_0043d43c
    FindGameCarPathParameter_0043d4cc:
        MOV ecx, dword ptr [esp + 0x1c]
    FindGameCarPathParameter_0043d4d0:
        MOV ebx, dword ptr [esp + 0x18]
    FindGameCarPathParameter_0043d4d4:
        MOV esi, dword ptr [esp + 0x14]
    FindGameCarPathParameter_0043d4d8:
        MOV edi, dword ptr [esp + 0x10]
    FindGameCarPathParameter_0043d4dc:
        MOV ebp, dword ptr [esp + 0xc]
    FindGameCarPathParameter_0043d4e0:
        MOV eax, ecx
    FindGameCarPathParameter_0043d4e2:
        ADD esp, 0x28
    FindGameCarPathParameter_0043d4e5:
        RET 0xc
    FindGameCarPathParameter_0043d4e8:
        FSTP st(0)
    FindGameCarPathParameter_0043d4ea:
        JMP FindGameCarPathParameter_0043d4e0
    }
}
__declspec(naked) std::int32_t __fastcall FindGameCarPathParameterInRange(NativeScorePath*, void*, std::int32_t, float, float, const NativeScoreVector*, NativeScoreVector*, float*) { //0043d4ec
    __asm {
    FindGameCarPathParameterInRange_0043d4ec:
        PUSH edi
    FindGameCarPathParameterInRange_0043d4ed:
        PUSH esi
    FindGameCarPathParameterInRange_0043d4ee:
        PUSH ebp
    FindGameCarPathParameterInRange_0043d4ef:
        PUSH ebx
    FindGameCarPathParameterInRange_0043d4f0:
        SUB esp, 0x2c
    FindGameCarPathParameterInRange_0043d4f3:
        MOV ebx, ecx
    FindGameCarPathParameterInRange_0043d4f5:
        FLD dword ptr [esp + 0x48]
    FindGameCarPathParameterInRange_0043d4f9:
        MOV esi, 0xffffffff
    FindGameCarPathParameterInRange_0043d4fe:
        XOR eax, eax
    FindGameCarPathParameterInRange_0043d500:
        FLD dword ptr [carpathsLiteral_008f9cb0]
    FindGameCarPathParameterInRange_0043d506:
        CMP dword ptr [ebx + 4], 0
    FindGameCarPathParameterInRange_0043d50a:
        JLE FindGameCarPathParameterInRange_0043d6ec
    FindGameCarPathParameterInRange_0043d510:
        FLD dword ptr [esp + 0x44]
    FindGameCarPathParameterInRange_0043d514:
        FSUB st(0), st(2)
    FindGameCarPathParameterInRange_0043d516:
        MOV ebp, dword ptr [esp + 0x4c]
    FindGameCarPathParameterInRange_0043d51a:
        FLD dword ptr [esp + 0x44]
    FindGameCarPathParameterInRange_0043d51e:
        FADDP st(3), st(0)
    FindGameCarPathParameterInRange_0043d520:
        MOV dword ptr [esp], esi
    FindGameCarPathParameterInRange_0043d523:
        MOV esi, eax
    FindGameCarPathParameterInRange_0043d525:
        FXCH st(2)
    FindGameCarPathParameterInRange_0043d527:
        FSTP dword ptr [esp + 8]
    FindGameCarPathParameterInRange_0043d52b:
        FXCH st(1)
    FindGameCarPathParameterInRange_0043d52d:
        FSTP dword ptr [esp + 0x10]
    FindGameCarPathParameterInRange_0043d531:
        FSTP dword ptr [esp + 4]
    FindGameCarPathParameterInRange_0043d535:
        MOV edi, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d538:
        MOV edx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d53b:
        MOV ecx, dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d53e:
        MOV edx, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d540:
        CALL dword ptr [edx + 4]
    FindGameCarPathParameterInRange_0043d543:
        FLD dword ptr [edi + esi*4]
    FindGameCarPathParameterInRange_0043d546:
        FADDP st(1), st(0)
    FindGameCarPathParameterInRange_0043d548:
        FCOMP dword ptr [esp + 0x10]
    FindGameCarPathParameterInRange_0043d54c:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d54e:
        SAHF
    FindGameCarPathParameterInRange_0043d54f:
        JAE FindGameCarPathParameterInRange_0043d556
    FindGameCarPathParameterInRange_0043d551:
        MOV edi, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d554:
        JMP FindGameCarPathParameterInRange_0043d565
    FindGameCarPathParameterInRange_0043d556:
        MOV edi, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d559:
        FLD dword ptr [esp + 8]
    FindGameCarPathParameterInRange_0043d55d:
        FCOMP dword ptr [edi + esi*4]
    FindGameCarPathParameterInRange_0043d560:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d562:
        SAHF
    FindGameCarPathParameterInRange_0043d563:
        JAE FindGameCarPathParameterInRange_0043d59f
    FindGameCarPathParameterInRange_0043d565:
        MOV edx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d568:
        MOV ecx, dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d56b:
        MOV edx, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d56d:
        CALL dword ptr [edx + 4]
    FindGameCarPathParameterInRange_0043d570:
        FLD dword ptr [ebx + 0x20]
    FindGameCarPathParameterInRange_0043d573:
        FLD dword ptr [edi + esi*4]
    FindGameCarPathParameterInRange_0043d576:
        FADDP st(2), st(0)
    FindGameCarPathParameterInRange_0043d578:
        FLD dword ptr [esp + 0x10]
    FindGameCarPathParameterInRange_0043d57c:
        FADD st(0), st(1)
    FindGameCarPathParameterInRange_0043d57e:
        FCOMP st(2)
    FindGameCarPathParameterInRange_0043d580:
        FXCH st(1)
    FindGameCarPathParameterInRange_0043d582:
        FSTP st(0)
    FindGameCarPathParameterInRange_0043d584:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d586:
        SAHF
    FindGameCarPathParameterInRange_0043d587:
        JBE FindGameCarPathParameterInRange_0043d590
    FindGameCarPathParameterInRange_0043d589:
        FSTP st(0)
    FindGameCarPathParameterInRange_0043d58b:
        MOV edi, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d58e:
        JMP FindGameCarPathParameterInRange_0043d5a6
    FindGameCarPathParameterInRange_0043d590:
        MOV edi, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d593:
        FADD dword ptr [esp + 8]
    FindGameCarPathParameterInRange_0043d597:
        FCOMP dword ptr [edi + esi*4]
    FindGameCarPathParameterInRange_0043d59a:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d59c:
        SAHF
    FindGameCarPathParameterInRange_0043d59d:
        JB FindGameCarPathParameterInRange_0043d5a6
    FindGameCarPathParameterInRange_0043d59f:
        MOV edx, 1
    FindGameCarPathParameterInRange_0043d5a4:
        JMP FindGameCarPathParameterInRange_0043d5e8
    FindGameCarPathParameterInRange_0043d5a6:
        MOV edx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d5a9:
        MOV ecx, dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d5ac:
        MOV edx, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d5ae:
        CALL dword ptr [edx + 4]
    FindGameCarPathParameterInRange_0043d5b1:
        FLD dword ptr [ebx + 0x20]
    FindGameCarPathParameterInRange_0043d5b4:
        FLD dword ptr [edi + esi*4]
    FindGameCarPathParameterInRange_0043d5b7:
        FADDP st(2), st(0)
    FindGameCarPathParameterInRange_0043d5b9:
        FLD dword ptr [esp + 0x10]
    FindGameCarPathParameterInRange_0043d5bd:
        FSUB st(0), st(1)
    FindGameCarPathParameterInRange_0043d5bf:
        FCOMP st(2)
    FindGameCarPathParameterInRange_0043d5c1:
        FXCH st(1)
    FindGameCarPathParameterInRange_0043d5c3:
        FSTP st(0)
    FindGameCarPathParameterInRange_0043d5c5:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d5c7:
        SAHF
    FindGameCarPathParameterInRange_0043d5c8:
        JBE FindGameCarPathParameterInRange_0043d5d0
    FindGameCarPathParameterInRange_0043d5ca:
        FSTP st(0)
    FindGameCarPathParameterInRange_0043d5cc:
        XOR edx, edx
    FindGameCarPathParameterInRange_0043d5ce:
        JMP FindGameCarPathParameterInRange_0043d5e8
    FindGameCarPathParameterInRange_0043d5d0:
        MOV edx, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d5d3:
        FSUBR dword ptr [esp + 8]
    FindGameCarPathParameterInRange_0043d5d7:
        FCOMP dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d5da:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d5dc:
        SAHF
    FindGameCarPathParameterInRange_0043d5dd:
        JB FindGameCarPathParameterInRange_0043d5e6
    FindGameCarPathParameterInRange_0043d5df:
        MOV edx, 1
    FindGameCarPathParameterInRange_0043d5e4:
        JMP FindGameCarPathParameterInRange_0043d5e8
    FindGameCarPathParameterInRange_0043d5e6:
        XOR edx, edx
    FindGameCarPathParameterInRange_0043d5e8:
        TEST edx, edx
    FindGameCarPathParameterInRange_0043d5ea:
        JE FindGameCarPathParameterInRange_0043d67a
    FindGameCarPathParameterInRange_0043d5f0:
        MOV edx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d5f3:
        MOV ecx, dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d5f6:
        MOV edi, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d5f8:
        PUSH ebp
    FindGameCarPathParameterInRange_0043d5f9:
        CALL dword ptr [edi + 0x14]
    FindGameCarPathParameterInRange_0043d5fc:
        FSTP dword ptr [esp + 0xc]
    FindGameCarPathParameterInRange_0043d600:
        MOV edx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d603:
        MOV ecx, dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d606:
        MOV edx, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d608:
        ADD esp, -8
    FindGameCarPathParameterInRange_0043d60b:
        LEA edi, [esp + 0x28]
    FindGameCarPathParameterInRange_0043d60f:
        MOV dword ptr [esp], edi
    FindGameCarPathParameterInRange_0043d612:
        FLD dword ptr [esp + 0x14]
    FindGameCarPathParameterInRange_0043d616:
        FSTP dword ptr [esp + 4]
    FindGameCarPathParameterInRange_0043d61a:
        CALL dword ptr [edx + 8]
    FindGameCarPathParameterInRange_0043d61d:
        FLD dword ptr [esp + 0x20]
    FindGameCarPathParameterInRange_0043d621:
        MOV edx, dword ptr [esp + 0x20]
    FindGameCarPathParameterInRange_0043d625:
        MOV ecx, dword ptr [esp + 0x24]
    FindGameCarPathParameterInRange_0043d629:
        FSUB dword ptr [ebp]
    FindGameCarPathParameterInRange_0043d62c:
        MOV edi, dword ptr [esp + 0x28]
    FindGameCarPathParameterInRange_0043d630:
        FMUL st(0), st(0)
    FindGameCarPathParameterInRange_0043d632:
        FLD dword ptr [esp + 0x24]
    FindGameCarPathParameterInRange_0043d636:
        FSUB dword ptr [ebp + 4]
    FindGameCarPathParameterInRange_0043d639:
        FLD dword ptr [esp + 0x28]
    FindGameCarPathParameterInRange_0043d63d:
        FXCH st(1)
    FindGameCarPathParameterInRange_0043d63f:
        FMUL st(0), st(0)
    FindGameCarPathParameterInRange_0043d641:
        FADDP st(2), st(0)
    FindGameCarPathParameterInRange_0043d643:
        FSUB dword ptr [ebp + 8]
    FindGameCarPathParameterInRange_0043d646:
        FMUL st(0), st(0)
    FindGameCarPathParameterInRange_0043d648:
        FADDP st(1), st(0)
    FindGameCarPathParameterInRange_0043d64a:
        FCOM dword ptr [esp + 4]
    FindGameCarPathParameterInRange_0043d64e:
        FNSTSW ax
    FindGameCarPathParameterInRange_0043d650:
        SAHF
    FindGameCarPathParameterInRange_0043d651:
        JB FindGameCarPathParameterInRange_0043d657
    FindGameCarPathParameterInRange_0043d653:
        FSTP st(0)
    FindGameCarPathParameterInRange_0043d655:
        JMP FindGameCarPathParameterInRange_0043d67a
    FindGameCarPathParameterInRange_0043d657:
        MOV dword ptr [esp], esi
    FindGameCarPathParameterInRange_0043d65a:
        MOV eax, dword ptr [esp + 0x50]
    FindGameCarPathParameterInRange_0043d65e:
        FSTP dword ptr [esp + 4]
    FindGameCarPathParameterInRange_0043d662:
        MOV dword ptr [eax], edx
    FindGameCarPathParameterInRange_0043d664:
        MOV dword ptr [eax + 4], ecx
    FindGameCarPathParameterInRange_0043d667:
        MOV ecx, dword ptr [esp + 0x54]
    FindGameCarPathParameterInRange_0043d66b:
        MOV dword ptr [eax + 8], edi
    FindGameCarPathParameterInRange_0043d66e:
        MOV edx, dword ptr [ebx + 0x18]
    FindGameCarPathParameterInRange_0043d671:
        FLD dword ptr [esp + 0xc]
    FindGameCarPathParameterInRange_0043d675:
        FADD dword ptr [edx + esi*4]
    FindGameCarPathParameterInRange_0043d678:
        FSTP dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d67a:
        INC esi
    FindGameCarPathParameterInRange_0043d67b:
        CMP esi, dword ptr [ebx + 4]
    FindGameCarPathParameterInRange_0043d67e:
        JL FindGameCarPathParameterInRange_0043d535
    FindGameCarPathParameterInRange_0043d684:
        MOV esi, dword ptr [esp]
    FindGameCarPathParameterInRange_0043d687:
        TEST esi, esi
    FindGameCarPathParameterInRange_0043d689:
        JL FindGameCarPathParameterInRange_0043d697
    FindGameCarPathParameterInRange_0043d68b:
        MOV eax, esi
    FindGameCarPathParameterInRange_0043d68d:
        ADD esp, 0x2c
    FindGameCarPathParameterInRange_0043d690:
        POP ebx
    FindGameCarPathParameterInRange_0043d691:
        POP ebp
    FindGameCarPathParameterInRange_0043d692:
        POP esi
    FindGameCarPathParameterInRange_0043d693:
        POP edi
    FindGameCarPathParameterInRange_0043d694:
        RET 0x18
    FindGameCarPathParameterInRange_0043d697:
        MOV esi, dword ptr [esp + 0x40]
    FindGameCarPathParameterInRange_0043d69b:
        MOV edx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d69e:
        MOV eax, dword ptr [esp + 0x40]
    FindGameCarPathParameterInRange_0043d6a2:
        MOV ecx, dword ptr [edx + eax*4]
    FindGameCarPathParameterInRange_0043d6a5:
        MOV eax, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d6a7:
        MOV edx, dword ptr [esp + 0x4c]
    FindGameCarPathParameterInRange_0043d6ab:
        PUSH edx
    FindGameCarPathParameterInRange_0043d6ac:
        CALL dword ptr [eax + 0x14]
    FindGameCarPathParameterInRange_0043d6af:
        MOV edx, dword ptr [esp + 0x54]
    FindGameCarPathParameterInRange_0043d6b3:
        FST dword ptr [edx]
    FindGameCarPathParameterInRange_0043d6b5:
        MOV ebx, dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d6b8:
        MOV edx, dword ptr [esp + 0x40]
    FindGameCarPathParameterInRange_0043d6bc:
        MOV ecx, dword ptr [ebx + edx*4]
    FindGameCarPathParameterInRange_0043d6bf:
        MOV ebx, dword ptr [ecx]
    FindGameCarPathParameterInRange_0043d6c1:
        ADD esp, -8
    FindGameCarPathParameterInRange_0043d6c4:
        LEA edx, [esp + 0x1c]
    FindGameCarPathParameterInRange_0043d6c8:
        MOV dword ptr [esp], edx
    FindGameCarPathParameterInRange_0043d6cb:
        FSTP dword ptr [esp + 4]
    FindGameCarPathParameterInRange_0043d6cf:
        CALL dword ptr [ebx + 8]
    FindGameCarPathParameterInRange_0043d6d2:
        MOV edx, dword ptr [esp + 0x14]
    FindGameCarPathParameterInRange_0043d6d6:
        MOV eax, dword ptr [esp + 0x50]
    FindGameCarPathParameterInRange_0043d6da:
        MOV dword ptr [eax], edx
    FindGameCarPathParameterInRange_0043d6dc:
        MOV ecx, dword ptr [esp + 0x18]
    FindGameCarPathParameterInRange_0043d6e0:
        MOV dword ptr [eax + 4], ecx
    FindGameCarPathParameterInRange_0043d6e3:
        MOV ebx, dword ptr [esp + 0x1c]
    FindGameCarPathParameterInRange_0043d6e7:
        MOV dword ptr [eax + 8], ebx
    FindGameCarPathParameterInRange_0043d6ea:
        JMP FindGameCarPathParameterInRange_0043d68b
    FindGameCarPathParameterInRange_0043d6ec:
        FSTP st(1)
    FindGameCarPathParameterInRange_0043d6ee:
        FSTP st(0)
    FindGameCarPathParameterInRange_0043d6f0:
        JMP FindGameCarPathParameterInRange_0043d697
    }
}
__declspec(naked) std::int32_t __fastcall FindGameCarPathWaypoint(NativeCarPlayerPathRegistry*, void*, const NativeScoreVector*) { //0043d70c
    __asm {
    FindGameCarPathWaypoint_0043d70c:
        PUSH edi
    FindGameCarPathWaypoint_0043d70d:
        PUSH esi
    FindGameCarPathWaypoint_0043d70e:
        PUSH ebx
    FindGameCarPathWaypoint_0043d70f:
        MOV eax, ecx
    FindGameCarPathWaypoint_0043d711:
        MOV esi, dword ptr [esp + 0x10]
    FindGameCarPathWaypoint_0043d715:
        XOR ebx, ebx
    FindGameCarPathWaypoint_0043d717:
        XOR ecx, ecx
    FindGameCarPathWaypoint_0043d719:
        MOV edx, dword ptr [eax + 0x6c]
    FindGameCarPathWaypoint_0043d71c:
        FLD dword ptr [carpathsLiteral_008f9cbc]
    FindGameCarPathWaypoint_0043d722:
        TEST edx, edx
    FindGameCarPathWaypoint_0043d724:
        JLE FindGameCarPathWaypoint_0043d786
    FindGameCarPathWaypoint_0043d726:
        MOV eax, dword ptr [eax + 0x70]
    FindGameCarPathWaypoint_0043d729:
        FLD dword ptr [esi]
    FindGameCarPathWaypoint_0043d72b:
        FLD dword ptr [esi + 4]
    FindGameCarPathWaypoint_0043d72e:
        FLD dword ptr [esi + 8]
    FindGameCarPathWaypoint_0043d731:
        LEA esi, [ecx + ecx]
    FindGameCarPathWaypoint_0043d734:
        ADD esi, esi
    FindGameCarPathWaypoint_0043d736:
        LEA edi, [esi + esi]
    FindGameCarPathWaypoint_0043d739:
        ADD edi, edi
    FindGameCarPathWaypoint_0043d73b:
        ADD edi, edi
    FindGameCarPathWaypoint_0043d73d:
        SUB edi, esi
    FindGameCarPathWaypoint_0043d73f:
        LEA esi, [eax + edi + 0x10]
    FindGameCarPathWaypoint_0043d743:
        FLD dword ptr [esi]
    FindGameCarPathWaypoint_0043d745:
        FSUB st(0), st(3)
    FindGameCarPathWaypoint_0043d747:
        FMUL st(0), st(0)
    FindGameCarPathWaypoint_0043d749:
        FLD dword ptr [esi + 4]
    FindGameCarPathWaypoint_0043d74c:
        FSUB st(0), st(3)
    FindGameCarPathWaypoint_0043d74e:
        FMUL st(0), st(0)
    FindGameCarPathWaypoint_0043d750:
        FLD dword ptr [esi + 8]
    FindGameCarPathWaypoint_0043d753:
        FSUB st(0), st(3)
    FindGameCarPathWaypoint_0043d755:
        FXCH st(1)
    FindGameCarPathWaypoint_0043d757:
        FADDP st(2), st(0)
    FindGameCarPathWaypoint_0043d759:
        FMUL st(0), st(0)
    FindGameCarPathWaypoint_0043d75b:
        FADDP st(1), st(0)
    FindGameCarPathWaypoint_0043d75d:
        FCOM st(4)
    FindGameCarPathWaypoint_0043d75f:
        FNSTSW ax
    FindGameCarPathWaypoint_0043d761:
        SAHF
    FindGameCarPathWaypoint_0043d762:
        JAE FindGameCarPathWaypoint_0043d76c
    FindGameCarPathWaypoint_0043d764:
        FSTP st(4)
    FindGameCarPathWaypoint_0043d766:
        FLD st(3)
    FindGameCarPathWaypoint_0043d768:
        MOV ebx, ecx
    FindGameCarPathWaypoint_0043d76a:
        FXCH st(4)
    FindGameCarPathWaypoint_0043d76c:
        FSTP st(0)
    FindGameCarPathWaypoint_0043d76e:
        ADD esi, 0x1c
    FindGameCarPathWaypoint_0043d771:
        INC ecx
    FindGameCarPathWaypoint_0043d772:
        CMP ecx, edx
    FindGameCarPathWaypoint_0043d774:
        JL FindGameCarPathWaypoint_0043d743
    FindGameCarPathWaypoint_0043d776:
        FSTP st(0)
    FindGameCarPathWaypoint_0043d778:
        FSTP st(0)
    FindGameCarPathWaypoint_0043d77a:
        FSTP st(0)
    FindGameCarPathWaypoint_0043d77c:
        FSTP st(0)
    FindGameCarPathWaypoint_0043d77e:
        MOV eax, ebx
    FindGameCarPathWaypoint_0043d780:
        POP ebx
    FindGameCarPathWaypoint_0043d781:
        POP esi
    FindGameCarPathWaypoint_0043d782:
        POP edi
    FindGameCarPathWaypoint_0043d783:
        RET 4
    FindGameCarPathWaypoint_0043d786:
        FSTP st(0)
    FindGameCarPathWaypoint_0043d788:
        JMP FindGameCarPathWaypoint_0043d77e
    }
}
__declspec(naked) void __fastcall WriteGameCarCheckpointCenter(NativeCarPlayerPathRegistry*, void*, NativeScoreVector*, std::int32_t) { //0043d78c
    __asm {
    WriteGameCarCheckpointCenter_0043d78c:
        MOV edx, dword ptr [esp + 8]
    WriteGameCarCheckpointCenter_0043d790:
        MOV eax, dword ptr [ecx + 0x18]
    WriteGameCarCheckpointCenter_0043d793:
        LEA ecx, [edx + edx*4]
    WriteGameCarCheckpointCenter_0043d796:
        ADD ecx, ecx
    WriteGameCarCheckpointCenter_0043d798:
        ADD ecx, ecx
    WriteGameCarCheckpointCenter_0043d79a:
        SUB ecx, edx
    WriteGameCarCheckpointCenter_0043d79c:
        FLD dword ptr [eax + ecx*8 + 0x24]
    WriteGameCarCheckpointCenter_0043d7a0:
        FADD dword ptr [eax + ecx*8 + 0x30]
    WriteGameCarCheckpointCenter_0043d7a4:
        FLD dword ptr [eax + ecx*8 + 0x28]
    WriteGameCarCheckpointCenter_0043d7a8:
        FADD dword ptr [eax + ecx*8 + 0x34]
    WriteGameCarCheckpointCenter_0043d7ac:
        FLD dword ptr [eax + ecx*8 + 0x2c]
    WriteGameCarCheckpointCenter_0043d7b0:
        FADD dword ptr [eax + ecx*8 + 0x38]
    WriteGameCarCheckpointCenter_0043d7b4:
        FLD dword ptr [carpathsLiteral_008f9cc8]
    WriteGameCarCheckpointCenter_0043d7ba:
        FMUL st(3), st(0)
    WriteGameCarCheckpointCenter_0043d7bc:
        FMUL st(2), st(0)
    WriteGameCarCheckpointCenter_0043d7be:
        FMULP st(1), st(0)
    WriteGameCarCheckpointCenter_0043d7c0:
        MOV eax, dword ptr [esp + 4]
    WriteGameCarCheckpointCenter_0043d7c4:
        FXCH st(2)
    WriteGameCarCheckpointCenter_0043d7c6:
        FSTP dword ptr [eax]
    WriteGameCarCheckpointCenter_0043d7c8:
        FSTP dword ptr [eax + 4]
    WriteGameCarCheckpointCenter_0043d7cb:
        FSTP dword ptr [eax + 8]
    WriteGameCarCheckpointCenter_0043d7ce:
        RET 8
    }
}
// END CAR PATH SOURCE KERNELS
}
