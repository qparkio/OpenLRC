#include "GameCarPlayerPaths.h"
#include "LadaGameMode.h"
#include "GameAIBehavior.h"
#include "TrackInfo.h"
#include "GameVehicleFactory.h"
#include "GameVehicleGroundTrace.h"
#include "ScoreReplayServices.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameDebugDrawing.h"
#include "recovery/foundation_sort.h"
#include "recovery/foundation.h"
#include <cstring>
#include <cstdarg>
#include <cstdlib>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
extern const NativeCarPathSegmentMethods pathAbstractMethods;
extern const NativeCarPathSegmentMethods pathLineMethods;
extern const NativeCarPathSegmentMethods pathCurveMethods;
NativeCarPlayerPathRegistry** pathRegistryCell;
std::uint32_t* pathRandomCell;
NativeScoreAllocator* pathDefaultAllocator;
NativeScoreAllocator* pathScoreAllocator;
NativeScoreAllocator* pathStringAllocator;
NativeScoreAllocator* pathTemporaryAllocator;
NativeVehicleGroundMeshes* pathGroundRegistry;
const foundation::MathTables* pathMathOwner;
const std::uint32_t* pathSqrtMantissas;
dagor_native::dx9::InitializingDriver** pathDriverCell;
void preparePathBindings() {
    if (!pathSqrtMantissas)
        throw std::logic_error("Canonical0067ae9c MathTables required for car paths");
    auto& foundation = GameFoundationBridge::Required();
    pathDefaultAllocator = foundation.DefaultAllocator();
    pathScoreAllocator = foundation.ScoreAllocator();
    pathStringAllocator = foundation.StringAllocator();
    pathTemporaryAllocator = foundation.TemporaryAllocator();
    pathRegistryCell = &GameCarPlayerServices::Required().state.paths;
    //Both owners expose the same actual LCG0092d8f4. Path construction has
    //no actor dependency; borrow the canonical game/foundation cell directly.
    pathRandomCell = &GameModeServices::Required().state.random;
    pathGroundRegistry = &GameVehicleFactory::Required().state.groundMeshes;
}
void preparePathDrawing() {
    preparePathBindings();
    pathDriverCell = &GameDebugDrawingServices::Required().resources.images.driver;
}
void* __cdecl pathMemoryCopy(void* destination, const void* source, std::uint32_t bytes) {
    return std::memcpy(destination, source, bytes); //007bde60, including overlapping native uses
}
void* __cdecl pathMemSet(void* destination, std::int32_t value, std::uint32_t bytes) {
    return std::memset(destination, value, bytes); //007be020
}
void __fastcall pathReleaseMemory(void* value) { lrc_score_host::releaseAnyMemory(value); }
void __fastcall pathDiagnosticContext(const char* file, std::int32_t line) { //0079455c
    GameFoundationBridge::Required().Diagnostics().SetContext(file, line);
}
void __cdecl pathDiagnostic(const char* format, ...) { //0079429c: shutdown flag1
    std::va_list arguments;
    va_start(arguments, format);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, format,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
std::int32_t __fastcall pathInsert(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, source, growth); //00796d70
}
using PathCompare = std::int32_t (__fastcall*)(const void*, const void*);
int comparePathRecord(void* context, const void* first, const void* second) {
    return reinterpret_cast<PathCompare>(context)(first, second);
}
void __fastcall pathSort(void* entries, std::int32_t count, std::uint32_t stride,
    PathCompare compare) {
    foundation::SortRecords(entries, count, stride, comparePathRecord,
        reinterpret_cast<void*>(compare)); //00795360 / existing Engine permutation
}
std::uint8_t __fastcall pathGroundElement(NativeVehicleGroundMeshes*, void*,
    const NativePhysicalSegmentElement* element, NativeScoreVector* onElement,
    NativeScoreVector* onTriangle, float* separation, const NativeScoreVector* direction) {
    return TracePhysicalGroundElement(element, onElement, onTriangle, separation, direction);
}
// Only these semantic readers see an Engine DataBlock. The geometry kernel
// never overlays the owning class with the original 0x30-byte representation.
std::int32_t __fastcall pathBlockFindName(const foundation::DataBlock* block, void*, const char* name) {
    return block->FindName(name); //00686d04, RET04
}
const foundation::DataBlock* __fastcall pathBlockFindNext(const foundation::DataBlock* block,
    void*, std::int32_t name, std::int32_t after) {
    return block->FindNextBlock(name, after); //00686c78, RET08
}
const foundation::DataBlock* __fastcall pathBlockAt(const foundation::DataBlock* block,
    void*, std::int32_t index) { return block->GetBlock(index); } //00686c5c, RET04
std::int32_t __fastcall pathParamNameId(const foundation::DataBlock* block, void*, std::int32_t index) {
    return block->FindName(block->ParamName(index)); //00681fd8, RET04
}
const char* __fastcall pathBlockStringAt(const foundation::DataBlock* block, void*, std::int32_t index) {
    return block->GetStr(index); //00686fc4, RET04; wrong type remains null
}
const char* __fastcall pathBlockString(const foundation::DataBlock* block, void*,
    const char* name, const char* fallback) { return block->GetStr(name, fallback); } //006873e0, RET08
std::uint8_t __fastcall pathBlockBool(const foundation::DataBlock* block, void*,
    const char* name, std::uint8_t fallback) { return block->GetBool(name, fallback); } //0068744c, RET08
float __fastcall pathBlockReal(const foundation::DataBlock* block, void*,
    const char* name, float fallback) { return block->GetReal(name, fallback); } //00687524, ST0/RET08
NativeScoreVector* __fastcall pathBlockPoint(const foundation::DataBlock* block, void*,
    NativeScoreVector* out, const char* name, const NativeScoreVector* fallback) {
    const auto value = block->GetPoint3(name, {fallback->x, fallback->y, fallback->z});
    out->x = value.x; out->y = value.y; out->z = value.z;
    return out; //0068763c, RET0c
}
std::int32_t __fastcall pathBlockParamCount(const foundation::DataBlock* block) noexcept {
    return block->ParamCount();
}
std::int32_t __fastcall pathBlockChildCount(const foundation::DataBlock* block) noexcept {
    return block->BlockCount();
}
std::int32_t __fastcall pathBlockNameId(const foundation::DataBlock* block) {
    return block->FindName(block->BlockName());
}
std::int32_t __cdecl pathCaseCompare(const char* first, const char* second) {
    return _stricmp(first, second); //007ce5cd, current CRT boundary
}
void releasePathTable(void* address) {
    auto& table = *static_cast<ScoreNativeTable<std::uint32_t>*>(address);
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void releasePathNames(void* address) { //00413604: forwards, reloading count each iteration
    auto& names = *static_cast<ScoreNativeTable<NativeScoreString>*>(address);
    for (std::int32_t i = 0; i < names.count; ++i) releasePathTable(names.entries + i);
    releasePathTable(address); //headers and individual strings are not cleared
}

//The naked numeric bodies retain their native local offsets. Before a call
//that may unwind, an integer-only snapshot records those locals in this outer
//C++ scope. Cleanup follows the observed MSVC unwind map rather than calling
//the original CRT handler or leaving owned temporary Tabs outside a lifetime.
struct PathKernelLifetime {
    std::uint32_t frame[0xc0];
    std::uint32_t frameBytes; //+300, copied by pathSnapshot without touching ST0
    std::uint32_t owner;
    bool armed = true;
    PathKernelLifetime(std::uint32_t bytes, std::uint32_t address)
        : frameBytes(bytes), owner(address) { frame[0xbf] = 0xffffffffu; }
    ~PathKernelLifetime();
};
static_assert(offsetof(PathKernelLifetime, frameBytes) == 0x300);
__declspec(naked) void __fastcall pathSnapshot(PathKernelLifetime*, const void*) {
    __asm {
        push esi
        push edi
        mov eax, dword ptr [ecx + 0x300]
        lea edi, [ecx + 0x300]
        sub edi, eax
        mov esi, edx
        sub esi, eax
        mov ecx, eax
        shr ecx, 2
        rep movsd
        pop edi
        pop esi
        ret
    }
}
PathKernelLifetime::~PathKernelLifetime() {
    if (!armed) return;
    auto* end = reinterpret_cast<unsigned char*>(frame + 0xc0);
    auto word = [end](std::int32_t offset) { return *reinterpret_cast<std::uint32_t*>(end + offset); };
    auto localTable = [&](std::int32_t offset) { releasePathTable(end + offset); };
    auto objectTable = [&](std::int32_t pointer, std::int32_t offset) {
        releasePathTable(reinterpret_cast<unsigned char*>(word(pointer)) + offset);
    };
    auto construction = [&](std::int32_t flag, std::int32_t phase, std::int32_t pointer) {
        if (word(flag) != 0 && word(phase) == 1)
            lrc_score_host::releaseAnyMemory(reinterpret_cast<void*>(word(pointer)));
    };
    auto state = static_cast<std::int32_t>(word(-4));
    while (state >= 0) {
        std::int32_t previous = -1;
        switch (owner) {
        case 0x43b834: //9c3f70, derived coefficients then parameter Tab/base
            if (state == 1) { objectTable(-0x24, 0x10); previous = 0; }
            else if (state == 0)
                *reinterpret_cast<const NativeCarPathSegmentMethods**>(word(-0x24)) = &pathAbstractMethods;
            break;
        case 0x43ba70: //9c3fa0
            if (state == 0) construction(-0x38, -0x30, -0x2c);
            else if (state == 1) construction(-0x3c, -0x34, -0x2c);
            break;
        case 0x43e6a8: //9c4020/9c4040, states4/5 have no reachable stores
            if (state == 0) releasePathNames(end - 0xbc);
            else if (state == 1 || state == 2 || state == 6) {
                //1/6 captured the original stack address of this same String.
                //Use its saved local header rather than the expired inner frame.
                localTable(-0xac); previous = 0;
            } else if (state == 3) previous = 2; //copy constructor's empty funclet
            else if (state == 7) { construction(-0x54, -0x50, -0xc0); previous = 0; }
            else if (state == 8) objectTable(-0x60, 0);
            break;
        case 0x43f224: //9c4098, resource allocation under construction
            if (state == 0) construction(-0x2c, -0x28, -0x30);
            break;
        case 0x43f454: //9c40c8, only the currently constructing allocation
            if (state == 0) construction(-0x128, -0x11c, -0xfc);
            if (state == 1) construction(-0x120, -0x114, -0x134);
            if (state == 2) construction(-0x1dc, -0x1d8, -0x218);
            if (state == 3) construction(-0x124, -0x118, -0xfc);
            if (state == 4) construction(-0x80, -0x7c, -0x88);
            break;
        case 0x44102c: //9c4110, four scratch Tabs
            if (state == 0) localTable(-0xb4);
            if (state == 1) { localTable(-0xa4); previous = 0; }
            if (state == 2) { localTable(-0x84); previous = 1; }
            if (state == 3) { localTable(-0x94); previous = 2; }
            break;
        case 0x441a54: //9c4150: pool itself is not an unwind-owned allocation
            if (state == 0) localTable(-0x68);
            if (state == 1) { construction(-0x54, -0x50, -0x4c); previous = 0; }
            break;
        case 0x441efc: //9c4180, partial graph-node destruction/constructors
            if (state <= 3) { objectTable(-0xa0, state * 0x10); previous = state - 1; }
            else if (state >= 5 && state <= 8) {
                objectTable(-0xa8, (state - 5) * 0x10);
                previous = state == 5 ? -1 : state - 1;
            }
            break;
        case 0x443030: //9c4228
            if (state == 0) localTable(-0x68);
            break;
        case 0x4434ac: //9c4250
            if (state == 0) objectTable(-0x210, 0);
            if (state == 2) objectTable(-0x218, 0);
            break;
        case 0x43d7d4: //9c3fd0, source drawing scratch Tabs
            if (state == 0) localTable(-0x60);
            if (state == 1) { localTable(-0x7c); previous = 0; }
            if (state == 2) { localTable(-0x8c); previous = 1; }
            break;
        }
        state = previous;
    }
}

// BEGIN CAR PATH REGISTRY KERNELS
const std::uint32_t pathRegistryLiteral_008f9c30=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c34=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c38=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c3c=0xbf800000u;
const std::uint32_t pathRegistryLiteral_008f9c40=0x3f800000u;
const std::uint32_t pathRegistryLiteral_008f9c44=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c48=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c4c=0x3f800000u;
const std::uint32_t pathRegistryLiteral_008f9c50=0x3e99999au;
const std::uint32_t pathRegistryLiteral_008f9c54=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c58=0x40400000u;
const std::uint32_t pathRegistryLiteral_008f9c5c=0x40000000u;
const std::uint32_t pathRegistryLiteral_008f9c60=0x40400000u;
const std::uint32_t pathRegistryLiteral_008f9c64=0x40000000u;
const std::uint32_t pathRegistryLiteral_008f9c68=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c6c=0x7f7fffffu;
const std::uint32_t pathRegistryLiteral_008f9c70=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9c74=0x3f800000u;
const std::uint32_t pathRegistryLiteral_008f9c78=0x40c00000u;
const std::uint32_t pathRegistryLiteral_008f9c7c=0x40000000u;
const std::uint32_t pathRegistryLiteral_008f9c80=0x40400000u;
const std::uint32_t pathRegistryLiteral_008f9c88=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9ccc=0x3f800000u;
const std::uint64_t pathRegistryLiteral_008f9c20=0x3ff0000000000000ull;
const std::uint32_t pathRegistryLiteral_008f9cd0=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9cd4=0x40400000u;
const std::uint32_t pathRegistryLiteral_008f9cd8=0x40000000u;
const std::uint32_t pathRegistryLiteral_008f9cdc=0x3ca3d70au;
const std::uint32_t pathRegistryLiteral_008f9ce0=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9ce8=0x3f800000u;
const std::uint32_t pathRegistryLiteral_008f9cec=0x3e99999au;
const std::uint32_t pathRegistryLiteral_008f9ce4=0x2edbe6ffu;
const std::uint32_t pathRegistryLiteral_008f9cf0=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9cf4=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9cf8=0x3f000000u;
const std::uint32_t pathRegistryLiteral_008f9cfc=0x3f800000u;
const std::uint32_t pathRegistryLiteral_008f9d00=0x3e99999au;
const std::uint32_t pathRegistryLiteral_008f9d04=0x40400000u;
const std::uint32_t pathRegistryLiteral_008f9d08=0x40000000u;
const std::uint32_t pathRegistryLiteral_008f9d0c=0x41100000u;
const std::uint32_t pathRegistryLiteral_008f9d10=0x41400000u;
const std::uint32_t pathRegistryLiteral_008f9d14=0x40800000u;
const std::uint32_t pathRegistryLiteral_008f9d18=0x40c00000u;
const std::uint32_t pathRegistryLiteral_008f9d1c=0x3f6325fcu;
const std::uint32_t pathRegistryLiteral_008f9d20=0x3de6d021u;
const std::uint32_t pathRegistryLiteral_008f9d24=0x40a00000u;
const std::uint32_t pathRegistryLiteral_008f9d28=0x41000000u;
const std::uint32_t pathRegistryLiteral_008f9d2c=0x3d638e39u;
const std::uint64_t pathRegistryLiteral_008f9c28=0x408f400000000000ull;
const std::uint32_t pathRegistryLiteral_008f9d30=0x3f000000u;
const std::uint32_t pathRegistryLiteral_008f9d38=0x7f7fffffu;
const std::uint32_t pathRegistryLiteral_008f9d34=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9d40=0x7f7fffffu;
const std::uint32_t pathRegistryLiteral_008f9d44=0x3f000000u;
const std::uint32_t pathRegistryLiteral_008f9d3c=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9d48=0x3fc00000u;
const std::uint32_t pathRegistryLiteral_008f9d4c=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9d54=0x3f000000u;
const std::uint32_t pathRegistryLiteral_008f9d5c=0x3f000000u;
const std::uint32_t pathRegistryLiteral_008f9d60=0x7f7fffffu;
const std::uint32_t pathRegistryLiteral_008f9d64=0x00000000u;
const std::uint32_t pathRegistryLiteral_008f9d68=0x40000000u;
const std::uint32_t pathRegistryLiteral_008f9d78=0x2edbe6ffu;
const std::uint32_t pathRegistryLiteral_008f9d88=0x3fe66666u;
const std::uint32_t pathRegistryLiteral_008f9d74=0x3f800000u;
const std::uint32_t pathRegistryLiteral_008f9d7c=0xbf800000u;
const char pathRegistryString_009c4384[]="cp_race";
const char pathRegistryString_009c438c[]="cp";
const char pathRegistryString_009c4390[]="timeout";
const char pathRegistryString_009c4398[]="segment";
const char pathRegistryString_009c43a0[]="checkpoint";
const char pathRegistryString_009c43ac[]="s";
const char pathRegistryString_009c43b0[]="t";
const char pathRegistryString_009c43b4[]="r";
const char pathRegistryString_009bd4a4[]="name";
const char pathRegistryString_009c43b8[]="a";
const char pathRegistryString_009c43bc[]="b";
const char pathRegistryString_009be034[]="ordered";
const char pathRegistryString_009c4350[]="../..\\LRC/prog/ai\\NewRoad.cpp";
const char pathRegistryString_009c43c0[]="found %d checkpoints of %d";
const char pathRegistryString_009bc520[]="";
const char pathRegistryString_009c4370[]="segment length = %f";
const char pathRegistryString_009c43e0[]="Checkpoints at {%.f, %.f, %f} and {%.f, %.f, %.f} are bound to the same vertex %d: {%.f, %.f, %.f}";
const char pathRegistryString_009c4474[]="v0 = %d, v1 = %d, p0 = {%.1f,%.1f,%.1f}, p1 = {%.1f,%.1f,%.1f}";
void __fastcall pathLineDestroy(NativeScorePathSegment*, void*, std::uint32_t);
void __fastcall pathCurveDestroyBody(NativeScorePathSegment*, void*, std::uint32_t, PathKernelLifetime*);
float __fastcall pathLineLength(NativeScorePathSegment*);
void __fastcall pathLinePosition(NativeScorePathSegment*, void*, NativeScoreVector*, float);
void __fastcall pathLineDirection(NativeScorePathSegment*, void*, NativeScoreVector*, float);
float __fastcall pathLineClosest(NativeScorePathSegment*, void*, const NativeScoreVector*);
void __fastcall pathLineWidth(NativeScorePathSegment*, void*, NativeCarPathWidth*, float);
float __fastcall pathLineCurvature(NativeScorePathSegment*, void*, float);
void __fastcall pathLineSplitBody(NativeScorePathSegment*, void*, float, NativeScorePathSegment**, NativeScorePathSegment**, PathKernelLifetime*);
std::int32_t __fastcall pathPieceIndex(NativeScorePathSegment*);
void __fastcall pathPieceSetIndex(NativeScorePathSegment*, void*, std::int32_t);
void __fastcall pathLineDrawBody(NativeScorePathSegment*);
float __fastcall pathCurveLength(NativeScorePathSegment*);
void __fastcall pathCurvePosition(NativeScorePathSegment*, void*, NativeScoreVector*, float);
void __fastcall pathCurveTangent(NativeScorePathSegment*, void*, NativeScoreVector*, float);
void __fastcall pathCurveDirection(NativeScorePathSegment*, void*, NativeScoreVector*, float);
float __fastcall pathCurveClosest(NativeScorePathSegment*, void*, const NativeScoreVector*);
void __fastcall pathCurveWidth(NativeScorePathSegment*, void*, NativeCarPathWidth*, float);
float __fastcall pathCurveCurvature(NativeScorePathSegment*, void*, float);
void __fastcall pathCurveSplit(NativeScorePathSegment*, void*, float, NativeScorePathSegment**, NativeScorePathSegment**);
std::int32_t __fastcall pathCurveCompare(const void*, const void*);
void __fastcall pathCurveDrawBody(NativeScorePathSegment*, PathKernelLifetime*);
void __fastcall pathReadBlockBody(const foundation::DataBlock*, PathKernelLifetime*);
void __fastcall pathGenerateSelectedBody(void*, PathKernelLifetime*);
std::uint32_t __fastcall pathAppendPieceBody(NativeScorePath*, void*, NativeScorePathSegment*, std::uint8_t, PathKernelLifetime*);
NativeCarPathResource* __fastcall pathConstructResource(NativeCarPathResource*);
void __fastcall pathRetainResource(NativeCarPathResource*);
void __fastcall pathGenerateOrdered(NativeScorePath*, void*);
void __fastcall pathGenerateUnorderedBody(NativeScorePath*, void*, PathKernelLifetime*);
void __fastcall pathGenerateResourcesBody(std::int32_t, PathKernelLifetime*);
NativeCarPlayerPathRegistry* __fastcall pathConstructRegistry(NativeCarPlayerPathRegistry*);
void __fastcall pathBuildGraphBody(NativeCarPlayerPathRegistry*, void*, float, PathKernelLifetime*);
void __fastcall pathJoinWaypoints(NativeCarPlayerPathRegistry*, void*, std::int32_t*, std::int32_t*, std::int32_t, std::int32_t, const NativeScoreVector*, const NativeScoreVector*);
void __fastcall pathDestroyTable(void*);
void __fastcall pathMapCheckpointsBody(NativeCarPlayerPathRegistry*, PathKernelLifetime*);
void __fastcall pathBuildObstaclesBody(NativeCarPlayerPathRegistry*, PathKernelLifetime*);
void __fastcall pathCurveDestroy(NativeScorePathSegment*, void*, std::uint32_t);
void __fastcall pathLineSplit(NativeScorePathSegment*, void*, float, NativeScorePathSegment**, NativeScorePathSegment**);
void __fastcall pathCurveDraw(NativeScorePathSegment*);
void __fastcall pathLineDraw(NativeScorePathSegment*);
std::uint32_t __fastcall pathAppendPiece(NativeScorePath*, void*, NativeScorePathSegment*, std::uint8_t);
void __fastcall pathGenerateUnordered(NativeScorePath*, void*);
void pathReadBlock(const foundation::DataBlock&);

__declspec(naked) void __fastcall pathLineDestroy(NativeScorePathSegment*, void*, std::uint32_t) { //0043b1f0
    __asm {
    pathLineDestroy_0043b1f0:
        MOV dword ptr [ecx], offset pathAbstractMethods
    pathLineDestroy_0043b1f6:
        TEST byte ptr [esp + 4], 1
    pathLineDestroy_0043b1fb:
        JNE pathLineDestroy_0043b200
    pathLineDestroy_0043b1fd:
        RET 4
    pathLineDestroy_0043b200:
        CALL pathReleaseMemory
    pathLineDestroy_0043b205:
        RET 4
    }
}
__declspec(naked) void __fastcall pathCurveDestroyBody(NativeScorePathSegment*, void*, std::uint32_t, PathKernelLifetime*) { //0043b834
    __asm {
    pathCurveDestroyBody_0043b834:
        PUSH ebp
    pathCurveDestroyBody_0043b835:
        MOV ebp, esp
    pathCurveDestroyBody_0043b837:
    pathCurveDestroyBody_0043b839:
    pathCurveDestroyBody_0043b83e:
    pathCurveDestroyBody_0043b844:
    pathCurveDestroyBody_0043b845:
    pathCurveDestroyBody_0043b84c:
        SUB esp, 40
        MOV dword ptr [ebp - 4], 0xffffffff
        PUSH eax
        MOV eax, dword ptr [ebp + 0xc]
        MOV dword ptr [ebp - 40], eax
        POP eax
    pathCurveDestroyBody_0043b84f:
        MOV dword ptr [ebp - 0x10], esp
    pathCurveDestroyBody_0043b852:
        MOV dword ptr [ebp - 0x20], edi
    pathCurveDestroyBody_0043b855:
        MOV dword ptr [ebp - 0x1c], esi
    pathCurveDestroyBody_0043b858:
        MOV dword ptr [ebp - 0x18], ebx
    pathCurveDestroyBody_0043b85b:
        MOV dword ptr [ebp - 0x14], ecx
    pathCurveDestroyBody_0043b85e:
        MOV dword ptr [ebp - 0x24], ecx
    pathCurveDestroyBody_0043b861:
        MOV dword ptr [ecx], offset pathCurveMethods
    pathCurveDestroyBody_0043b867:
        MOV dword ptr [ebp - 4], 0
    pathCurveDestroyBody_0043b86e:
        MOV dword ptr [ebp - 4], 1
    pathCurveDestroyBody_0043b875:
        MOV eax, ecx
    pathCurveDestroyBody_0043b877:
        MOV ecx, dword ptr [eax + 8]
    pathCurveDestroyBody_0043b87a:
        TEST ecx, ecx
    pathCurveDestroyBody_0043b87c:
        JE pathCurveDestroyBody_0043b88d
    pathCurveDestroyBody_0043b87e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 40]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathReleaseMemory
    pathCurveDestroyBody_0043b883:
        MOV eax, dword ptr [ebp - 0x14]
    pathCurveDestroyBody_0043b886:
        MOV dword ptr [eax + 8], 0
    pathCurveDestroyBody_0043b88d:
        MOV dword ptr [ebp - 4], 0
    pathCurveDestroyBody_0043b894:
        MOV edx, dword ptr [eax + 0x18]
    pathCurveDestroyBody_0043b897:
        TEST edx, edx
    pathCurveDestroyBody_0043b899:
        JE pathCurveDestroyBody_0043b8a4
    pathCurveDestroyBody_0043b89b:
        MOV ecx, dword ptr [eax + 0x1c]
    pathCurveDestroyBody_0043b89e:
        MOV ebx, dword ptr [ecx]
    pathCurveDestroyBody_0043b8a0:
        PUSH edx
    pathCurveDestroyBody_0043b8a1:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 40]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [ebx + 0x24]
    pathCurveDestroyBody_0043b8a4:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathCurveDestroyBody_0043b8ab:
        MOV eax, dword ptr [ebp - 0x14]
    pathCurveDestroyBody_0043b8ae:
        TEST byte ptr [ebp + 8], 1
    pathCurveDestroyBody_0043b8b2:
        MOV dword ptr [eax], offset pathAbstractMethods
    pathCurveDestroyBody_0043b8b8:
        JNE pathCurveDestroyBody_0043b8cd
    pathCurveDestroyBody_0043b8ba:
        MOV ebx, dword ptr [ebp - 0x18]
    pathCurveDestroyBody_0043b8bd:
    pathCurveDestroyBody_0043b8c0:
    pathCurveDestroyBody_0043b8c7:
        MOV esp, ebp
    pathCurveDestroyBody_0043b8c9:
        POP ebp
    pathCurveDestroyBody_0043b8ca:
        RET 8
    pathCurveDestroyBody_0043b8cd:
        MOV ecx, eax
    pathCurveDestroyBody_0043b8cf:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 40]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathReleaseMemory
    pathCurveDestroyBody_0043b8d4:
        JMP pathCurveDestroyBody_0043b8ba
    }
}
__declspec(naked) float __fastcall pathLineLength(NativeScorePathSegment*) { //0043b8d8
    __asm {
    pathLineLength_0043b8d8:
        FLD dword ptr [ecx + 0x40]
    pathLineLength_0043b8db:
        RET
    }
}
__declspec(naked) void __fastcall pathLinePosition(NativeScorePathSegment*, void*, NativeScoreVector*, float) { //0043b8dc
    __asm {
    pathLinePosition_0043b8dc:
        PUSH esi
    pathLinePosition_0043b8dd:
        FLD dword ptr [ecx + 0x40]
    pathLinePosition_0043b8e0:
        FLD dword ptr [pathRegistryLiteral_008f9c30]
    pathLinePosition_0043b8e6:
        FLD dword ptr [esp + 0xc]
    pathLinePosition_0043b8ea:
        FADD st(0), st(1)
    pathLinePosition_0043b8ec:
        FSTP dword ptr [esp]
    pathLinePosition_0043b8ef:
        MOV eax, dword ptr [esp]
    pathLinePosition_0043b8f2:
        MOV edx, eax
    pathLinePosition_0043b8f4:
        NOT edx
    pathLinePosition_0043b8f6:
        SAR edx, 0x1f
    pathLinePosition_0043b8f9:
        AND eax, edx
    pathLinePosition_0043b8fb:
        MOV dword ptr [esp], eax
    pathLinePosition_0043b8fe:
        FLD dword ptr [esp]
    pathLinePosition_0043b901:
        FADDP st(1), st(0)
    pathLinePosition_0043b903:
        FSUB st(0), st(1)
    pathLinePosition_0043b905:
        FSTP dword ptr [esp]
    pathLinePosition_0043b908:
        MOV edx, dword ptr [esp]
    pathLinePosition_0043b90b:
        MOV eax, edx
    pathLinePosition_0043b90d:
        SAR eax, 0x1f
    pathLinePosition_0043b910:
        AND edx, eax
    pathLinePosition_0043b912:
        MOV eax, dword ptr [esp + 8]
    pathLinePosition_0043b916:
        MOV dword ptr [esp], edx
    pathLinePosition_0043b919:
        FLD dword ptr [esp]
    pathLinePosition_0043b91c:
        FADDP st(1), st(0)
    pathLinePosition_0043b91e:
        FLD dword ptr [ecx + 8]
    pathLinePosition_0043b921:
        FLD dword ptr [ecx + 0x14]
    pathLinePosition_0043b924:
        FSUB st(0), st(1)
    pathLinePosition_0043b926:
        FMUL st(0), st(2)
    pathLinePosition_0043b928:
        FLD dword ptr [ecx + 0xc]
    pathLinePosition_0043b92b:
        FLD dword ptr [ecx + 0x18]
    pathLinePosition_0043b92e:
        FSUB st(0), st(1)
    pathLinePosition_0043b930:
        FMUL st(0), st(4)
    pathLinePosition_0043b932:
        FLD dword ptr [ecx + 0x10]
    pathLinePosition_0043b935:
        FLD dword ptr [ecx + 0x1c]
    pathLinePosition_0043b938:
        FSUB st(0), st(1)
    pathLinePosition_0043b93a:
        FMULP st(6), st(0)
    pathLinePosition_0043b93c:
        FLD dword ptr [ecx + 0x44]
    pathLinePosition_0043b93f:
        FMUL st(4), st(0)
    pathLinePosition_0043b941:
        FMUL st(2), st(0)
    pathLinePosition_0043b943:
        FMULP st(6), st(0)
    pathLinePosition_0043b945:
        FXCH st(4)
    pathLinePosition_0043b947:
        FADDP st(3), st(0)
    pathLinePosition_0043b949:
        FADDP st(1), st(0)
    pathLinePosition_0043b94b:
        FXCH st(2)
    pathLinePosition_0043b94d:
        FADDP st(3), st(0)
    pathLinePosition_0043b94f:
        FSTP dword ptr [eax]
    pathLinePosition_0043b951:
        FSTP dword ptr [eax + 4]
    pathLinePosition_0043b954:
        FSTP dword ptr [eax + 8]
    pathLinePosition_0043b957:
        POP ecx
    pathLinePosition_0043b958:
        RET 8
    }
}
__declspec(naked) void __fastcall pathLineDirection(NativeScorePathSegment*, void*, NativeScoreVector*, float) { //0043b95c
    __asm {
    pathLineDirection_0043b95c:
        MOV eax, dword ptr [esp + 4]
    pathLineDirection_0043b960:
        MOV edx, dword ptr [ecx + 0x34]
    pathLineDirection_0043b963:
        MOV dword ptr [eax], edx
    pathLineDirection_0043b965:
        MOV edx, dword ptr [ecx + 0x38]
    pathLineDirection_0043b968:
        MOV dword ptr [eax + 4], edx
    pathLineDirection_0043b96b:
        MOV edx, dword ptr [ecx + 0x3c]
    pathLineDirection_0043b96e:
        MOV dword ptr [eax + 8], edx
    pathLineDirection_0043b971:
        RET 8
    }
}
__declspec(naked) float __fastcall pathLineClosest(NativeScorePathSegment*, void*, const NativeScoreVector*) { //0043b974
    __asm {
    pathLineClosest_0043b974:
        PUSH esi
    pathLineClosest_0043b975:
        MOV eax, dword ptr [esp + 8]
    pathLineClosest_0043b979:
        FLD dword ptr [eax]
    pathLineClosest_0043b97b:
        FSUB dword ptr [ecx + 8]
    pathLineClosest_0043b97e:
        FLD dword ptr [eax + 4]
    pathLineClosest_0043b981:
        FSUB dword ptr [ecx + 0xc]
    pathLineClosest_0043b984:
        FLD dword ptr [eax + 8]
    pathLineClosest_0043b987:
        FSUB dword ptr [ecx + 0x10]
    pathLineClosest_0043b98a:
        FXCH st(2)
    pathLineClosest_0043b98c:
        FMUL dword ptr [ecx + 0x34]
    pathLineClosest_0043b98f:
        FXCH st(1)
    pathLineClosest_0043b991:
        FMUL dword ptr [ecx + 0x38]
    pathLineClosest_0043b994:
        FADDP st(1), st(0)
    pathLineClosest_0043b996:
        FXCH st(1)
    pathLineClosest_0043b998:
        FMUL dword ptr [ecx + 0x3c]
    pathLineClosest_0043b99b:
        FADDP st(1), st(0)
    pathLineClosest_0043b99d:
        FLD dword ptr [ecx + 0x40]
    pathLineClosest_0043b9a0:
        FLD dword ptr [pathRegistryLiteral_008f9c34]
    pathLineClosest_0043b9a6:
        FADD st(2), st(0)
    pathLineClosest_0043b9a8:
        FXCH st(2)
    pathLineClosest_0043b9aa:
        FSTP dword ptr [esp]
    pathLineClosest_0043b9ad:
        MOV eax, dword ptr [esp]
    pathLineClosest_0043b9b0:
        MOV edx, eax
    pathLineClosest_0043b9b2:
        NOT edx
    pathLineClosest_0043b9b4:
        SAR edx, 0x1f
    pathLineClosest_0043b9b7:
        AND eax, edx
    pathLineClosest_0043b9b9:
        MOV dword ptr [esp], eax
    pathLineClosest_0043b9bc:
        FLD dword ptr [esp]
    pathLineClosest_0043b9bf:
        FADDP st(2), st(0)
    pathLineClosest_0043b9c1:
        FSUB st(1), st(0)
    pathLineClosest_0043b9c3:
        FXCH st(1)
    pathLineClosest_0043b9c5:
        FSTP dword ptr [esp]
    pathLineClosest_0043b9c8:
        MOV edx, dword ptr [esp]
    pathLineClosest_0043b9cb:
        MOV eax, edx
    pathLineClosest_0043b9cd:
        SAR eax, 0x1f
    pathLineClosest_0043b9d0:
        AND edx, eax
    pathLineClosest_0043b9d2:
        MOV dword ptr [esp], edx
    pathLineClosest_0043b9d5:
        FLD dword ptr [esp]
    pathLineClosest_0043b9d8:
        FADDP st(1), st(0)
    pathLineClosest_0043b9da:
        POP ecx
    pathLineClosest_0043b9db:
        RET 4
    }
}
__declspec(naked) void __fastcall pathLineWidth(NativeScorePathSegment*, void*, NativeCarPathWidth*, float) { //0043b9e0
    __asm {
    pathLineWidth_0043b9e0:
        PUSH edi
    pathLineWidth_0043b9e1:
        PUSH esi
    pathLineWidth_0043b9e2:
        MOV eax, dword ptr [esp + 0xc]
    pathLineWidth_0043b9e6:
        MOVZX edx, byte ptr [ecx + 0x30]
    pathLineWidth_0043b9ea:
        TEST edx, edx
    pathLineWidth_0043b9ec:
        JE pathLineWidth_0043b9fe
    pathLineWidth_0043b9ee:
        MOV edx, dword ptr [ecx + 0x20]
    pathLineWidth_0043b9f1:
        MOV dword ptr [eax], edx
    pathLineWidth_0043b9f3:
        MOV ecx, dword ptr [ecx + 0x24]
    pathLineWidth_0043b9f6:
        MOV dword ptr [eax + 4], ecx
    pathLineWidth_0043b9f9:
        POP ecx
    pathLineWidth_0043b9fa:
        POP edi
    pathLineWidth_0043b9fb:
        RET 8
    pathLineWidth_0043b9fe:
        FLD dword ptr [ecx + 0x44]
    pathLineWidth_0043ba01:
        FMUL dword ptr [esp + 0x10]
    pathLineWidth_0043ba05:
        FADD dword ptr [pathRegistryLiteral_008f9c38]
    pathLineWidth_0043ba0b:
        FSTP dword ptr [esp]
    pathLineWidth_0043ba0e:
        MOV edi, dword ptr [esp]
    pathLineWidth_0043ba11:
        MOV edx, edi
    pathLineWidth_0043ba13:
        NOT edx
    pathLineWidth_0043ba15:
        SAR edx, 0x1f
    pathLineWidth_0043ba18:
        AND edi, edx
    pathLineWidth_0043ba1a:
        MOV dword ptr [esp], edi
    pathLineWidth_0043ba1d:
        FLD dword ptr [pathRegistryLiteral_008f9c3c]
    pathLineWidth_0043ba23:
        FADD dword ptr [esp]
    pathLineWidth_0043ba26:
        FSTP dword ptr [esp]
    pathLineWidth_0043ba29:
        MOV edi, dword ptr [esp]
    pathLineWidth_0043ba2c:
        MOV edx, edi
    pathLineWidth_0043ba2e:
        SAR edx, 0x1f
    pathLineWidth_0043ba31:
        AND edi, edx
    pathLineWidth_0043ba33:
        MOV dword ptr [esp], edi
    pathLineWidth_0043ba36:
        FLD dword ptr [pathRegistryLiteral_008f9c40]
    pathLineWidth_0043ba3c:
        FADD dword ptr [esp]
    pathLineWidth_0043ba3f:
        FLD dword ptr [ecx + 0x20]
    pathLineWidth_0043ba42:
        FLD dword ptr [ecx + 0x28]
    pathLineWidth_0043ba45:
        FSUB st(0), st(1)
    pathLineWidth_0043ba47:
        FMUL st(0), st(2)
    pathLineWidth_0043ba49:
        FADDP st(1), st(0)
    pathLineWidth_0043ba4b:
        FLD dword ptr [ecx + 0x24]
    pathLineWidth_0043ba4e:
        FLD dword ptr [ecx + 0x2c]
    pathLineWidth_0043ba51:
        FSUB st(0), st(1)
    pathLineWidth_0043ba53:
        FMULP st(3), st(0)
    pathLineWidth_0043ba55:
        FADDP st(2), st(0)
    pathLineWidth_0043ba57:
        FSTP dword ptr [eax]
    pathLineWidth_0043ba59:
        FSTP dword ptr [eax + 4]
    pathLineWidth_0043ba5c:
        POP ecx
    pathLineWidth_0043ba5d:
        POP edi
    pathLineWidth_0043ba5e:
        RET 8
    }
}
__declspec(naked) float __fastcall pathLineCurvature(NativeScorePathSegment*, void*, float) { //0043ba64
    __asm {
    pathLineCurvature_0043ba64:
        FLD dword ptr [pathRegistryLiteral_008f9c44]
    pathLineCurvature_0043ba6a:
        RET 4
    }
}
__declspec(naked) void __fastcall pathLineSplitBody(NativeScorePathSegment*, void*, float, NativeScorePathSegment**, NativeScorePathSegment**, PathKernelLifetime*) { //0043ba70
    __asm {
    pathLineSplitBody_0043ba70:
        PUSH ebp
    pathLineSplitBody_0043ba71:
        MOV ebp, esp
    pathLineSplitBody_0043ba73:
    pathLineSplitBody_0043ba75:
    pathLineSplitBody_0043ba7a:
    pathLineSplitBody_0043ba80:
    pathLineSplitBody_0043ba81:
    pathLineSplitBody_0043ba88:
        SUB esp, 144
        MOV dword ptr [ebp - 4], 0xffffffff
        PUSH eax
        MOV eax, dword ptr [ebp + 0x14]
        MOV dword ptr [ebp - 144], eax
        POP eax
    pathLineSplitBody_0043ba8e:
        MOV dword ptr [ebp - 0x10], esp
    pathLineSplitBody_0043ba91:
        MOV dword ptr [ebp - 0x28], edi
    pathLineSplitBody_0043ba94:
        MOV dword ptr [ebp - 0x24], esi
    pathLineSplitBody_0043ba97:
        MOV dword ptr [ebp - 0x20], ebx
    pathLineSplitBody_0043ba9a:
        MOV dword ptr [ebp - 0x18], ecx
    pathLineSplitBody_0043ba9d:
        MOV dword ptr [ebp - 0x30], 0
    pathLineSplitBody_0043baa4:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathLineSplitBody_0043baaa:
        MOV eax, dword ptr [ecx]
    pathLineSplitBody_0043baac:
        PUSH 0x48
    pathLineSplitBody_0043baae:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathLineSplitBody_0043bab1:
        MOV dword ptr [ebp - 0x2c], eax
    pathLineSplitBody_0043bab4:
        MOV dword ptr [ebp - 0x38], 0
    pathLineSplitBody_0043babb:
        MOV dword ptr [ebp - 4], 0
    pathLineSplitBody_0043bac2:
        TEST eax, eax
    pathLineSplitBody_0043bac4:
        JE pathLineSplitBody_0043baec
    pathLineSplitBody_0043bac6:
        MOV dword ptr [ebp - 0x38], 1
    pathLineSplitBody_0043bacd:
        MOV eax, dword ptr [ebp - 0x2c]
    pathLineSplitBody_0043bad0:
        MOV dword ptr [eax + 4], 0xffffffff
    pathLineSplitBody_0043bad7:
        MOV dword ptr [eax], offset pathLineMethods
    pathLineSplitBody_0043badd:
        MOV dword ptr [ebp - 0x30], 0
    pathLineSplitBody_0043bae4:
        MOV edx, dword ptr [ebp - 0x2c]
    pathLineSplitBody_0043bae7:
        MOV dword ptr [ebp - 0x1c], edx
    pathLineSplitBody_0043baea:
        JMP pathLineSplitBody_0043baf1
    pathLineSplitBody_0043baec:
        XOR eax, eax
    pathLineSplitBody_0043baee:
        MOV dword ptr [ebp - 0x1c], eax
    pathLineSplitBody_0043baf1:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathLineSplitBody_0043baf8:
        MOV dword ptr [ebp - 0x34], 0
    pathLineSplitBody_0043baff:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathLineSplitBody_0043bb05:
        MOV eax, dword ptr [ecx]
    pathLineSplitBody_0043bb07:
        PUSH 0x48
    pathLineSplitBody_0043bb09:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathLineSplitBody_0043bb0c:
        MOV dword ptr [ebp - 0x2c], eax
    pathLineSplitBody_0043bb0f:
        MOV dword ptr [ebp - 0x3c], 0
    pathLineSplitBody_0043bb16:
        MOV dword ptr [ebp - 4], 1
    pathLineSplitBody_0043bb1d:
        TEST eax, eax
    pathLineSplitBody_0043bb1f:
        JE pathLineSplitBody_0043bb44
    pathLineSplitBody_0043bb21:
        MOV dword ptr [ebp - 0x3c], 1
    pathLineSplitBody_0043bb28:
        MOV eax, dword ptr [ebp - 0x2c]
    pathLineSplitBody_0043bb2b:
        MOV dword ptr [eax + 4], 0xffffffff
    pathLineSplitBody_0043bb32:
        MOV dword ptr [eax], offset pathLineMethods
    pathLineSplitBody_0043bb38:
        MOV dword ptr [ebp - 0x34], 0
    pathLineSplitBody_0043bb3f:
        MOV ebx, dword ptr [ebp - 0x2c]
    pathLineSplitBody_0043bb42:
        JMP pathLineSplitBody_0043bb46
    pathLineSplitBody_0043bb44:
        XOR ebx, ebx
    pathLineSplitBody_0043bb46:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathLineSplitBody_0043bb4d:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bb50:
        MOV edx, dword ptr [ecx]
    pathLineSplitBody_0043bb52:
        LEA eax, [ebp - 0x68]
    pathLineSplitBody_0043bb55:
        PUSH 0
    pathLineSplitBody_0043bb57:
        PUSH eax
    pathLineSplitBody_0043bb58:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathLineSplitBody_0043bb5b:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bb5e:
        MOV esi, dword ptr [ecx]
    pathLineSplitBody_0043bb60:
        LEA edx, [ebp - 0x74]
    pathLineSplitBody_0043bb63:
        MOV eax, dword ptr [ebp + 8]
    pathLineSplitBody_0043bb66:
        PUSH eax
    pathLineSplitBody_0043bb67:
        PUSH edx
    pathLineSplitBody_0043bb68:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [esi + 8]
    pathLineSplitBody_0043bb6b:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bb6e:
        MOV edx, dword ptr [ecx]
    pathLineSplitBody_0043bb70:
        LEA eax, [ebp - 0x44]
    pathLineSplitBody_0043bb73:
        PUSH 0
    pathLineSplitBody_0043bb75:
        PUSH eax
    pathLineSplitBody_0043bb76:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathLineSplitBody_0043bb79:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bb7c:
        MOV esi, dword ptr [ecx]
    pathLineSplitBody_0043bb7e:
        LEA edx, [ebp - 0x4c]
    pathLineSplitBody_0043bb81:
        MOV eax, dword ptr [ebp + 8]
    pathLineSplitBody_0043bb84:
        PUSH eax
    pathLineSplitBody_0043bb85:
        PUSH edx
    pathLineSplitBody_0043bb86:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [esi + 0x18]
    pathLineSplitBody_0043bb89:
        MOV dword ptr [ebp - 0x14], ebx
    pathLineSplitBody_0043bb8c:
        MOV edx, dword ptr [ebp - 0x44]
    pathLineSplitBody_0043bb8f:
        MOV ecx, dword ptr [ebp - 0x40]
    pathLineSplitBody_0043bb92:
        MOV ebx, dword ptr [ebp - 0x4c]
    pathLineSplitBody_0043bb95:
        MOV esi, dword ptr [ebp - 0x48]
    pathLineSplitBody_0043bb98:
        MOV edi, dword ptr [ebp - 0x1c]
    pathLineSplitBody_0043bb9b:
        FLD dword ptr [ebp - 0x68]
    pathLineSplitBody_0043bb9e:
        MOV eax, dword ptr [ebp - 0x68]
    pathLineSplitBody_0043bba1:
        MOV dword ptr [edi + 8], eax
    pathLineSplitBody_0043bba4:
        MOV eax, dword ptr [ebp - 0x64]
    pathLineSplitBody_0043bba7:
        FLD dword ptr [ebp - 0x64]
    pathLineSplitBody_0043bbaa:
        MOV dword ptr [edi + 0xc], eax
    pathLineSplitBody_0043bbad:
        MOV eax, dword ptr [ebp - 0x60]
    pathLineSplitBody_0043bbb0:
        FLD dword ptr [ebp - 0x60]
    pathLineSplitBody_0043bbb3:
        MOV dword ptr [edi + 0x10], eax
    pathLineSplitBody_0043bbb6:
        MOV eax, dword ptr [ebp - 0x74]
    pathLineSplitBody_0043bbb9:
        FLD dword ptr [ebp - 0x74]
    pathLineSplitBody_0043bbbc:
        FSUBRP st(3), st(0)
    pathLineSplitBody_0043bbbe:
        FLD st(2)
    pathLineSplitBody_0043bbc0:
        MOV dword ptr [edi + 0x14], eax
    pathLineSplitBody_0043bbc3:
        MOV eax, dword ptr [ebp - 0x70]
    pathLineSplitBody_0043bbc6:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bbc8:
        FLD dword ptr [ebp - 0x70]
    pathLineSplitBody_0043bbcb:
        FSUBRP st(3), st(0)
    pathLineSplitBody_0043bbcd:
        FLD st(2)
    pathLineSplitBody_0043bbcf:
        MOV dword ptr [edi + 0x18], eax
    pathLineSplitBody_0043bbd2:
        MOV eax, dword ptr [ebp - 0x6c]
    pathLineSplitBody_0043bbd5:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bbd7:
        FLD dword ptr [ebp - 0x6c]
    pathLineSplitBody_0043bbda:
        FSUBRP st(3), st(0)
    pathLineSplitBody_0043bbdc:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bbde:
        MOV dword ptr [edi + 0x1c], eax
    pathLineSplitBody_0043bbe1:
        FLD st(1)
    pathLineSplitBody_0043bbe3:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bbe5:
        MOV dword ptr [edi + 0x20], edx
    pathLineSplitBody_0043bbe8:
        LEA edx, [edi + 0x14]
    pathLineSplitBody_0043bbeb:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bbed:
        MOV dword ptr [edi + 0x24], ecx
    pathLineSplitBody_0043bbf0:
        LEA ecx, [edi + 8]
    pathLineSplitBody_0043bbf3:
        FSQRT
    pathLineSplitBody_0043bbf5:
        MOV dword ptr [edi + 0x28], ebx
    pathLineSplitBody_0043bbf8:
        MOV ebx, dword ptr [ebp - 0x14]
    pathLineSplitBody_0043bbfb:
        MOV dword ptr [edi + 0x2c], esi
    pathLineSplitBody_0043bbfe:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043bc04:
        FCOM st(1)
    pathLineSplitBody_0043bc06:
        FNSTSW ax
    pathLineSplitBody_0043bc08:
        SAHF
    pathLineSplitBody_0043bc09:
        JE pathLineSplitBody_0043be7b
    pathLineSplitBody_0043bc0f:
        FXCH st(1)
    pathLineSplitBody_0043bc11:
        FDIV st(4), st(0)
    pathLineSplitBody_0043bc13:
        FDIV st(3), st(0)
    pathLineSplitBody_0043bc15:
        FDIVP st(2), st(0)
    pathLineSplitBody_0043bc17:
        MOV esi, edi
    pathLineSplitBody_0043bc19:
        FXCH st(3)
    pathLineSplitBody_0043bc1b:
        FSTP dword ptr [esi + 0x34]
    pathLineSplitBody_0043bc1e:
        FXCH st(1)
    pathLineSplitBody_0043bc20:
        FSTP dword ptr [esi + 0x38]
    pathLineSplitBody_0043bc23:
        FSTP dword ptr [esi + 0x3c]
    pathLineSplitBody_0043bc26:
        FLD dword ptr [edx]
    pathLineSplitBody_0043bc28:
        FSUB dword ptr [ecx]
    pathLineSplitBody_0043bc2a:
        FLD dword ptr [edx + 4]
    pathLineSplitBody_0043bc2d:
        FXCH st(1)
    pathLineSplitBody_0043bc2f:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bc31:
        FXCH st(1)
    pathLineSplitBody_0043bc33:
        FSUB dword ptr [ecx + 4]
    pathLineSplitBody_0043bc36:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bc38:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bc3a:
        FLD dword ptr [edx + 8]
    pathLineSplitBody_0043bc3d:
        FSUB dword ptr [ecx + 8]
    pathLineSplitBody_0043bc40:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bc42:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bc44:
        FSQRT
    pathLineSplitBody_0043bc46:
        FST dword ptr [esi + 0x40]
    pathLineSplitBody_0043bc49:
        FCOM st(1)
    pathLineSplitBody_0043bc4b:
        FXCH st(1)
    pathLineSplitBody_0043bc4d:
        FSTP st(0)
    pathLineSplitBody_0043bc4f:
        FNSTSW ax
    pathLineSplitBody_0043bc51:
        SAHF
    pathLineSplitBody_0043bc52:
        JE pathLineSplitBody_0043be6d
    pathLineSplitBody_0043bc58:
        FDIVR dword ptr [pathRegistryLiteral_008f9c4c]
    pathLineSplitBody_0043bc5e:
        MOV eax, esi
    pathLineSplitBody_0043bc60:
        FSTP dword ptr [eax + 0x44]
    pathLineSplitBody_0043bc63:
        MOV edx, esi
    pathLineSplitBody_0043bc65:
        LEA ecx, [edx + 0x20]
    pathLineSplitBody_0043bc68:
        LEA esi, [edx + 0x28]
    pathLineSplitBody_0043bc6b:
        FLD dword ptr [edx + 0x20]
    pathLineSplitBody_0043bc6e:
        FSUB dword ptr [edx + 0x28]
    pathLineSplitBody_0043bc71:
        FABS
    pathLineSplitBody_0043bc73:
        FLD dword ptr [pathRegistryLiteral_008f9c50]
    pathLineSplitBody_0043bc79:
        FXCH st(1)
    pathLineSplitBody_0043bc7b:
        FCOMP st(1)
    pathLineSplitBody_0043bc7d:
        FNSTSW ax
    pathLineSplitBody_0043bc7f:
        SAHF
    pathLineSplitBody_0043bc80:
        JB pathLineSplitBody_0043bc88
    pathLineSplitBody_0043bc82:
        FSTP st(0)
    pathLineSplitBody_0043bc84:
        XOR eax, eax
    pathLineSplitBody_0043bc86:
        JMP pathLineSplitBody_0043bca0
    pathLineSplitBody_0043bc88:
        FLD dword ptr [ecx + 4]
    pathLineSplitBody_0043bc8b:
        FSUB dword ptr [esi + 4]
    pathLineSplitBody_0043bc8e:
        FABS
    pathLineSplitBody_0043bc90:
        FCOMPP
    pathLineSplitBody_0043bc92:
        FNSTSW ax
    pathLineSplitBody_0043bc94:
        SAHF
    pathLineSplitBody_0043bc95:
        JAE pathLineSplitBody_0043bc9e
    pathLineSplitBody_0043bc97:
        MOV eax, 1
    pathLineSplitBody_0043bc9c:
        JMP pathLineSplitBody_0043bca0
    pathLineSplitBody_0043bc9e:
        XOR eax, eax
    pathLineSplitBody_0043bca0:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bca3:
        LEA esi, [ebp - 0x80]
    pathLineSplitBody_0043bca6:
        MOV byte ptr [edx + 0x30], al
    pathLineSplitBody_0043bca9:
        MOV edi, dword ptr [ecx]
    pathLineSplitBody_0043bcab:
        MOV eax, dword ptr [ebp + 8]
    pathLineSplitBody_0043bcae:
        PUSH eax
    pathLineSplitBody_0043bcaf:
        PUSH esi
    pathLineSplitBody_0043bcb0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 8]
    pathLineSplitBody_0043bcb3:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bcb6:
        MOV eax, dword ptr [ecx]
    pathLineSplitBody_0043bcb8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathLineSplitBody_0043bcbb:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bcbe:
        MOV edx, dword ptr [ecx]
    pathLineSplitBody_0043bcc0:
        ADD esp, -8
    pathLineSplitBody_0043bcc3:
        LEA eax, [ebp - 0x8c]
    pathLineSplitBody_0043bcc9:
        MOV dword ptr [esp], eax
    pathLineSplitBody_0043bccc:
        FSTP dword ptr [esp + 4]
    pathLineSplitBody_0043bcd0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathLineSplitBody_0043bcd3:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bcd6:
        MOV esi, dword ptr [ecx]
    pathLineSplitBody_0043bcd8:
        LEA edx, [ebp - 0x54]
    pathLineSplitBody_0043bcdb:
        MOV eax, dword ptr [ebp + 8]
    pathLineSplitBody_0043bcde:
        PUSH eax
    pathLineSplitBody_0043bcdf:
        PUSH edx
    pathLineSplitBody_0043bce0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [esi + 0x18]
    pathLineSplitBody_0043bce3:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bce6:
        MOV eax, dword ptr [ecx]
    pathLineSplitBody_0043bce8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathLineSplitBody_0043bceb:
        MOV ecx, dword ptr [ebp - 0x18]
    pathLineSplitBody_0043bcee:
        MOV edx, dword ptr [ecx]
    pathLineSplitBody_0043bcf0:
        ADD esp, -8
    pathLineSplitBody_0043bcf3:
        LEA eax, [ebp - 0x5c]
    pathLineSplitBody_0043bcf6:
        MOV dword ptr [esp], eax
    pathLineSplitBody_0043bcf9:
        FSTP dword ptr [esp + 4]
    pathLineSplitBody_0043bcfd:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 144]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathLineSplitBody_0043bd00:
        MOV edx, dword ptr [ebp - 0x54]
    pathLineSplitBody_0043bd03:
        MOV ecx, dword ptr [ebp - 0x50]
    pathLineSplitBody_0043bd06:
        MOV esi, dword ptr [ebp - 0x5c]
    pathLineSplitBody_0043bd09:
        MOV edi, dword ptr [ebp - 0x58]
    pathLineSplitBody_0043bd0c:
        MOV eax, dword ptr [ebp - 0x80]
    pathLineSplitBody_0043bd0f:
        FLD dword ptr [ebp - 0x80]
    pathLineSplitBody_0043bd12:
        MOV dword ptr [ebx + 8], eax
    pathLineSplitBody_0043bd15:
        MOV eax, dword ptr [ebp - 0x7c]
    pathLineSplitBody_0043bd18:
        FLD dword ptr [ebp - 0x7c]
    pathLineSplitBody_0043bd1b:
        MOV dword ptr [ebx + 0xc], eax
    pathLineSplitBody_0043bd1e:
        MOV eax, dword ptr [ebp - 0x78]
    pathLineSplitBody_0043bd21:
        FLD dword ptr [ebp - 0x78]
    pathLineSplitBody_0043bd24:
        MOV dword ptr [ebx + 0x10], eax
    pathLineSplitBody_0043bd27:
        MOV eax, dword ptr [ebp - 0x8c]
    pathLineSplitBody_0043bd2d:
        FLD dword ptr [ebp - 0x8c]
    pathLineSplitBody_0043bd33:
        MOV dword ptr [ebx + 0x14], eax
    pathLineSplitBody_0043bd36:
        MOV eax, dword ptr [ebp - 0x88]
    pathLineSplitBody_0043bd3c:
        FSUBRP st(3), st(0)
    pathLineSplitBody_0043bd3e:
        FLD dword ptr [ebp - 0x88]
    pathLineSplitBody_0043bd44:
        FSUBRP st(2), st(0)
    pathLineSplitBody_0043bd46:
        FLD st(2)
    pathLineSplitBody_0043bd48:
        MOV dword ptr [ebx + 0x18], eax
    pathLineSplitBody_0043bd4b:
        MOV eax, dword ptr [ebp - 0x84]
    pathLineSplitBody_0043bd51:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bd53:
        FLD dword ptr [ebp - 0x84]
    pathLineSplitBody_0043bd59:
        FSUBRP st(2), st(0)
    pathLineSplitBody_0043bd5b:
        FLD st(2)
    pathLineSplitBody_0043bd5d:
        MOV dword ptr [ebx + 0x1c], eax
    pathLineSplitBody_0043bd60:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bd62:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bd64:
        MOV dword ptr [ebx + 0x20], edx
    pathLineSplitBody_0043bd67:
        LEA edx, [ebx + 0x14]
    pathLineSplitBody_0043bd6a:
        FLD st(1)
    pathLineSplitBody_0043bd6c:
        MOV dword ptr [ebx + 0x24], ecx
    pathLineSplitBody_0043bd6f:
        LEA ecx, [ebx + 8]
    pathLineSplitBody_0043bd72:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bd74:
        MOV dword ptr [ebx + 0x28], esi
    pathLineSplitBody_0043bd77:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bd79:
        FSQRT
    pathLineSplitBody_0043bd7b:
        MOV dword ptr [ebx + 0x2c], edi
    pathLineSplitBody_0043bd7e:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043bd84:
        FCOM st(1)
    pathLineSplitBody_0043bd86:
        FNSTSW ax
    pathLineSplitBody_0043bd88:
        SAHF
    pathLineSplitBody_0043bd89:
        JE pathLineSplitBody_0043be48
    pathLineSplitBody_0043bd8f:
        FXCH st(1)
    pathLineSplitBody_0043bd91:
        FDIV st(4), st(0)
    pathLineSplitBody_0043bd93:
        FDIV st(3), st(0)
    pathLineSplitBody_0043bd95:
        FDIVP st(2), st(0)
    pathLineSplitBody_0043bd97:
        FXCH st(3)
    pathLineSplitBody_0043bd99:
        FSTP dword ptr [ebx + 0x34]
    pathLineSplitBody_0043bd9c:
        FXCH st(1)
    pathLineSplitBody_0043bd9e:
        FSTP dword ptr [ebx + 0x38]
    pathLineSplitBody_0043bda1:
        FSTP dword ptr [ebx + 0x3c]
    pathLineSplitBody_0043bda4:
        FLD dword ptr [edx]
    pathLineSplitBody_0043bda6:
        FSUB dword ptr [ecx]
    pathLineSplitBody_0043bda8:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bdaa:
        FLD dword ptr [edx + 4]
    pathLineSplitBody_0043bdad:
        FSUB dword ptr [ecx + 4]
    pathLineSplitBody_0043bdb0:
        FLD dword ptr [edx + 8]
    pathLineSplitBody_0043bdb3:
        FXCH st(1)
    pathLineSplitBody_0043bdb5:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bdb7:
        FADDP st(2), st(0)
    pathLineSplitBody_0043bdb9:
        FSUB dword ptr [ecx + 8]
    pathLineSplitBody_0043bdbc:
        FMUL st(0), st(0)
    pathLineSplitBody_0043bdbe:
        FADDP st(1), st(0)
    pathLineSplitBody_0043bdc0:
        FSQRT
    pathLineSplitBody_0043bdc2:
        FCOM st(1)
    pathLineSplitBody_0043bdc4:
        FXCH st(1)
    pathLineSplitBody_0043bdc6:
        FSTP st(0)
    pathLineSplitBody_0043bdc8:
        FNSTSW ax
    pathLineSplitBody_0043bdca:
        SAHF
    pathLineSplitBody_0043bdcb:
        FST dword ptr [ebx + 0x40]
    pathLineSplitBody_0043bdce:
        JE pathLineSplitBody_0043be3f
    pathLineSplitBody_0043bdd0:
        FLD dword ptr [pathRegistryLiteral_008f9c4c]
    pathLineSplitBody_0043bdd6:
        FDIVRP st(1), st(0)
    pathLineSplitBody_0043bdd8:
        FSTP dword ptr [ebx + 0x44]
    pathLineSplitBody_0043bddb:
        LEA edx, [ebx + 0x20]
    pathLineSplitBody_0043bdde:
        LEA ecx, [ebx + 0x28]
    pathLineSplitBody_0043bde1:
        FLD dword ptr [ebx + 0x20]
    pathLineSplitBody_0043bde4:
        FSUB dword ptr [ebx + 0x28]
    pathLineSplitBody_0043bde7:
        FABS
    pathLineSplitBody_0043bde9:
        FLD dword ptr [pathRegistryLiteral_008f9c50]
    pathLineSplitBody_0043bdef:
        FXCH st(1)
    pathLineSplitBody_0043bdf1:
        FCOMP st(1)
    pathLineSplitBody_0043bdf3:
        FNSTSW ax
    pathLineSplitBody_0043bdf5:
        SAHF
    pathLineSplitBody_0043bdf6:
        JB pathLineSplitBody_0043bdfe
    pathLineSplitBody_0043bdf8:
        FSTP st(0)
    pathLineSplitBody_0043bdfa:
        XOR eax, eax
    pathLineSplitBody_0043bdfc:
        JMP pathLineSplitBody_0043be16
    pathLineSplitBody_0043bdfe:
        FLD dword ptr [edx + 4]
    pathLineSplitBody_0043be01:
        FSUB dword ptr [ecx + 4]
    pathLineSplitBody_0043be04:
        FABS
    pathLineSplitBody_0043be06:
        FCOMPP
    pathLineSplitBody_0043be08:
        FNSTSW ax
    pathLineSplitBody_0043be0a:
        SAHF
    pathLineSplitBody_0043be0b:
        JAE pathLineSplitBody_0043be14
    pathLineSplitBody_0043be0d:
        MOV eax, 1
    pathLineSplitBody_0043be12:
        JMP pathLineSplitBody_0043be16
    pathLineSplitBody_0043be14:
        XOR eax, eax
    pathLineSplitBody_0043be16:
        MOV byte ptr [ebx + 0x30], al
    pathLineSplitBody_0043be19:
        MOV edx, dword ptr [ebp + 0xc]
    pathLineSplitBody_0043be1c:
        MOV eax, dword ptr [ebp - 0x1c]
    pathLineSplitBody_0043be1f:
        MOV dword ptr [edx], eax
    pathLineSplitBody_0043be21:
        MOV ecx, dword ptr [ebp + 0x10]
    pathLineSplitBody_0043be24:
        MOV edi, dword ptr [ebp - 0x28]
    pathLineSplitBody_0043be27:
        MOV dword ptr [ecx], ebx
    pathLineSplitBody_0043be29:
        MOV esi, dword ptr [ebp - 0x24]
    pathLineSplitBody_0043be2c:
        MOV ebx, dword ptr [ebp - 0x20]
    pathLineSplitBody_0043be2f:
    pathLineSplitBody_0043be32:
    pathLineSplitBody_0043be39:
        MOV esp, ebp
    pathLineSplitBody_0043be3b:
        POP ebp
    pathLineSplitBody_0043be3c:
        RET 16
    pathLineSplitBody_0043be3f:
        FSTP st(0)
    pathLineSplitBody_0043be41:
        XOR eax, eax
    pathLineSplitBody_0043be43:
        MOV dword ptr [ebx + 0x44], eax
    pathLineSplitBody_0043be46:
        JMP pathLineSplitBody_0043bddb
    pathLineSplitBody_0043be48:
        FSTP st(2)
    pathLineSplitBody_0043be4a:
        FSTP st(3)
    pathLineSplitBody_0043be4c:
        FSTP st(1)
    pathLineSplitBody_0043be4e:
        FSTP st(1)
    pathLineSplitBody_0043be50:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043be56:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043be5c:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043be62:
        FXCH st(1)
    pathLineSplitBody_0043be64:
        FXCH st(2)
    pathLineSplitBody_0043be66:
        FXCH st(3)
    pathLineSplitBody_0043be68:
        JMP pathLineSplitBody_0043bd97
    pathLineSplitBody_0043be6d:
        FSTP st(0)
    pathLineSplitBody_0043be6f:
        XOR eax, eax
    pathLineSplitBody_0043be71:
        MOV edx, esi
    pathLineSplitBody_0043be73:
        MOV dword ptr [edx + 0x44], eax
    pathLineSplitBody_0043be76:
        JMP pathLineSplitBody_0043bc63
    pathLineSplitBody_0043be7b:
        FSTP st(2)
    pathLineSplitBody_0043be7d:
        FSTP st(3)
    pathLineSplitBody_0043be7f:
        FSTP st(1)
    pathLineSplitBody_0043be81:
        FSTP st(1)
    pathLineSplitBody_0043be83:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043be89:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043be8f:
        FLD dword ptr [pathRegistryLiteral_008f9c48]
    pathLineSplitBody_0043be95:
        FXCH st(1)
    pathLineSplitBody_0043be97:
        FXCH st(2)
    pathLineSplitBody_0043be99:
        FXCH st(3)
    pathLineSplitBody_0043be9b:
        JMP pathLineSplitBody_0043bc17
    }
}
__declspec(naked) std::int32_t __fastcall pathPieceIndex(NativeScorePathSegment*) { //004dfdb4
    __asm {
    pathPieceIndex_004dfdb4:
        MOV eax, dword ptr [ecx + 4]
    pathPieceIndex_004dfdb7:
        RET
    }
}
__declspec(naked) void __fastcall pathPieceSetIndex(NativeScorePathSegment*, void*, std::int32_t) { //00772858
    __asm {
    pathPieceSetIndex_00772858:
        MOV eax, dword ptr [esp + 4]
    pathPieceSetIndex_0077285c:
        MOV dword ptr [ecx + 4], eax
    pathPieceSetIndex_0077285f:
        RET 4
    }
}
__declspec(naked) void __fastcall pathLineDrawBody(NativeScorePathSegment*) { //0043bea0
    __asm {
    pathLineDrawBody_0043bea0:
        PUSH ebx
    pathLineDrawBody_0043bea1:
        SUB esp, 0x7c
    pathLineDrawBody_0043bea4:
        MOV ebx, ecx
    pathLineDrawBody_0043bea6:
        MOV ecx, 0xc8
    pathLineDrawBody_0043beab:
        MOV byte ptr [esp + 0x70], cl
    pathLineDrawBody_0043beaf:
        XOR eax, eax
    pathLineDrawBody_0043beb1:
        MOV edx, 0xff
    pathLineDrawBody_0043beb6:
        MOV byte ptr [esp + 0x71], cl
    pathLineDrawBody_0043beba:
        MOV byte ptr [esp + 0x72], al
    pathLineDrawBody_0043bebe:
        MOV byte ptr [esp + 0x73], dl
    pathLineDrawBody_0043bec2:
        MOV byte ptr [esp + 0x78], al
    pathLineDrawBody_0043bec6:
        MOV byte ptr [esp + 0x79], cl
    pathLineDrawBody_0043beca:
        MOV byte ptr [esp + 0x7a], al
    pathLineDrawBody_0043bece:
        MOV byte ptr [esp + 0x7b], dl
    pathLineDrawBody_0043bed2:
        MOV byte ptr [esp + 0x74], cl
    pathLineDrawBody_0043bed6:
        MOV byte ptr [esp + 0x75], al
    pathLineDrawBody_0043beda:
        MOV ecx, 0x32
    pathLineDrawBody_0043bedf:
        MOV byte ptr [esp + 0x76], al
    pathLineDrawBody_0043bee3:
        MOV byte ptr [esp + 0x77], dl
    pathLineDrawBody_0043bee7:
        MOV byte ptr [esp + 0x6c], cl
    pathLineDrawBody_0043beeb:
        MOV byte ptr [esp + 0x6d], cl
    pathLineDrawBody_0043beef:
        MOV byte ptr [esp + 0x6e], al
    pathLineDrawBody_0043bef3:
        MOV byte ptr [esp + 0x6f], dl
    pathLineDrawBody_0043bef7:
        PUSH dword ptr [esp + 0x70]
    pathLineDrawBody_0043befb:
        PUSH dword ptr [ebx + 0x1c]
    pathLineDrawBody_0043befe:
        PUSH dword ptr [ebx + 0x18]
    pathLineDrawBody_0043bf01:
        PUSH dword ptr [ebx + 0x14]
    pathLineDrawBody_0043bf04:
        PUSH dword ptr [ebx + 0x10]
    pathLineDrawBody_0043bf07:
        PUSH dword ptr [ebx + 0xc]
    pathLineDrawBody_0043bf0a:
        PUSH dword ptr [ebx + 8]
    pathLineDrawBody_0043bf0d:
        CALL EngineDrawDebugLine0067f8e8
    pathLineDrawBody_0043bf12:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathLineDrawBody_0043bf18:
        MOV eax, dword ptr [ecx]
    pathLineDrawBody_0043bf1a:
        PUSH 5
    pathLineDrawBody_0043bf1c:
        CALL dword ptr [eax + 0x1e0]
    pathLineDrawBody_0043bf22:
        PUSH dword ptr [esp + 0x6c]
    pathLineDrawBody_0043bf26:
        PUSH dword ptr [ebx + 0x1c]
    pathLineDrawBody_0043bf29:
        PUSH dword ptr [ebx + 0x18]
    pathLineDrawBody_0043bf2c:
        PUSH dword ptr [ebx + 0x14]
    pathLineDrawBody_0043bf2f:
        PUSH dword ptr [ebx + 0x10]
    pathLineDrawBody_0043bf32:
        PUSH dword ptr [ebx + 0xc]
    pathLineDrawBody_0043bf35:
        PUSH dword ptr [ebx + 8]
    pathLineDrawBody_0043bf38:
        CALL EngineDrawDebugLine0067f8e8
    pathLineDrawBody_0043bf3d:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathLineDrawBody_0043bf43:
        MOV eax, dword ptr [ecx]
    pathLineDrawBody_0043bf45:
        PUSH 4
    pathLineDrawBody_0043bf47:
        CALL dword ptr [eax + 0x1e0]
    pathLineDrawBody_0043bf4d:
        FLD dword ptr [ebx + 0x38]
    pathLineDrawBody_0043bf50:
        FLD dword ptr [pathRegistryLiteral_008f9c54]
    pathLineDrawBody_0043bf56:
        FST dword ptr [esp]
    pathLineDrawBody_0043bf59:
        FMUL st(1), st(0)
    pathLineDrawBody_0043bf5b:
        FLD dword ptr [ebx + 0x3c]
    pathLineDrawBody_0043bf5e:
        FLD st(0)
    pathLineDrawBody_0043bf60:
        FSUBR st(0), st(3)
    pathLineDrawBody_0043bf62:
        FLD dword ptr [ebx + 0x34]
    pathLineDrawBody_0043bf65:
        FXCH st(2)
    pathLineDrawBody_0043bf67:
        FMUL st(0), st(3)
    pathLineDrawBody_0043bf69:
        FLD st(2)
    pathLineDrawBody_0043bf6b:
        FMUL st(0), st(4)
    pathLineDrawBody_0043bf6d:
        FADDP st(1), st(0)
    pathLineDrawBody_0043bf6f:
        FXCH st(4)
    pathLineDrawBody_0043bf71:
        FSUBP st(2), st(0)
    pathLineDrawBody_0043bf73:
        FXCH st(3)
    pathLineDrawBody_0043bf75:
        FST dword ptr [esp + 8]
    pathLineDrawBody_0043bf79:
        FLD st(3)
    pathLineDrawBody_0043bf7b:
        FMUL st(0), st(0)
    pathLineDrawBody_0043bf7d:
        FXCH st(2)
    pathLineDrawBody_0043bf7f:
        FST dword ptr [esp + 4]
    pathLineDrawBody_0043bf83:
        FXCH st(1)
    pathLineDrawBody_0043bf85:
        FMUL st(0), st(0)
    pathLineDrawBody_0043bf87:
        FADDP st(2), st(0)
    pathLineDrawBody_0043bf89:
        FMUL st(0), st(0)
    pathLineDrawBody_0043bf8b:
        FADDP st(1), st(0)
    pathLineDrawBody_0043bf8d:
        FSQRT
    pathLineDrawBody_0043bf8f:
        FCOM st(1)
    pathLineDrawBody_0043bf91:
        FXCH st(1)
    pathLineDrawBody_0043bf93:
        FSTP st(0)
    pathLineDrawBody_0043bf95:
        FNSTSW ax
    pathLineDrawBody_0043bf97:
        SAHF
    pathLineDrawBody_0043bf98:
        JE pathLineDrawBody_0043c1fe
    pathLineDrawBody_0043bf9e:
        FDIV st(1), st(0)
    pathLineDrawBody_0043bfa0:
        FXCH st(1)
    pathLineDrawBody_0043bfa2:
        FSTP dword ptr [esp]
    pathLineDrawBody_0043bfa5:
        FLD dword ptr [esp + 8]
    pathLineDrawBody_0043bfa9:
        FDIV st(0), st(1)
    pathLineDrawBody_0043bfab:
        FSTP dword ptr [esp + 8]
    pathLineDrawBody_0043bfaf:
        FLD dword ptr [esp + 4]
    pathLineDrawBody_0043bfb3:
        FDIVRP st(1), st(0)
    pathLineDrawBody_0043bfb5:
        FSTP dword ptr [esp + 4]
    pathLineDrawBody_0043bfb9:
        FLD dword ptr [ebx + 0x20]
    pathLineDrawBody_0043bfbc:
        FLD dword ptr [esp]
    pathLineDrawBody_0043bfbf:
        FLD st(0)
    pathLineDrawBody_0043bfc1:
        FMUL st(0), st(2)
    pathLineDrawBody_0043bfc3:
        FLD dword ptr [esp + 8]
    pathLineDrawBody_0043bfc7:
        FLD st(0)
    pathLineDrawBody_0043bfc9:
        FMUL st(0), st(4)
    pathLineDrawBody_0043bfcb:
        FLD dword ptr [esp + 4]
    pathLineDrawBody_0043bfcf:
        FMUL st(5), st(0)
    pathLineDrawBody_0043bfd1:
        FXCH st(3)
    pathLineDrawBody_0043bfd3:
        FADD dword ptr [ebx + 8]
    pathLineDrawBody_0043bfd6:
        FXCH st(1)
    pathLineDrawBody_0043bfd8:
        FADD dword ptr [ebx + 0xc]
    pathLineDrawBody_0043bfdb:
        FXCH st(5)
    pathLineDrawBody_0043bfdd:
        FADD dword ptr [ebx + 0x10]
    pathLineDrawBody_0043bfe0:
        FXCH st(1)
    pathLineDrawBody_0043bfe2:
        FSTP dword ptr [esp + 0x60]
    pathLineDrawBody_0043bfe6:
        FXCH st(4)
    pathLineDrawBody_0043bfe8:
        FSTP dword ptr [esp + 0x64]
    pathLineDrawBody_0043bfec:
        FXCH st(3)
    pathLineDrawBody_0043bfee:
        FSTP dword ptr [esp + 0x68]
    pathLineDrawBody_0043bff2:
        FLD dword ptr [ebx + 0x28]
    pathLineDrawBody_0043bff5:
        FMUL st(2), st(0)
    pathLineDrawBody_0043bff7:
        FMUL st(3), st(0)
    pathLineDrawBody_0043bff9:
        FMULP st(1), st(0)
    pathLineDrawBody_0043bffb:
        FXCH st(1)
    pathLineDrawBody_0043bffd:
        FADD dword ptr [ebx + 0x14]
    pathLineDrawBody_0043c000:
        FXCH st(2)
    pathLineDrawBody_0043c002:
        FADD dword ptr [ebx + 0x18]
    pathLineDrawBody_0043c005:
        FXCH st(1)
    pathLineDrawBody_0043c007:
        FADD dword ptr [ebx + 0x1c]
    pathLineDrawBody_0043c00a:
        FXCH st(2)
    pathLineDrawBody_0043c00c:
        FSTP dword ptr [esp + 0x54]
    pathLineDrawBody_0043c010:
        FSTP dword ptr [esp + 0x58]
    pathLineDrawBody_0043c014:
        FSTP dword ptr [esp + 0x5c]
    pathLineDrawBody_0043c018:
        PUSH dword ptr [esp + 0x78]
    pathLineDrawBody_0043c01c:
        PUSH dword ptr [esp + 0x60]
    pathLineDrawBody_0043c020:
        PUSH dword ptr [esp + 0x60]
    pathLineDrawBody_0043c024:
        PUSH dword ptr [esp + 0x60]
    pathLineDrawBody_0043c028:
        PUSH dword ptr [esp + 0x78]
    pathLineDrawBody_0043c02c:
        PUSH dword ptr [esp + 0x78]
    pathLineDrawBody_0043c030:
        PUSH dword ptr [esp + 0x78]
    pathLineDrawBody_0043c034:
        CALL EngineDrawDebugLine0067f8e8
    pathLineDrawBody_0043c039:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathLineDrawBody_0043c03f:
        MOV eax, dword ptr [ecx]
    pathLineDrawBody_0043c041:
        PUSH 5
    pathLineDrawBody_0043c043:
        CALL dword ptr [eax + 0x1e0]
    pathLineDrawBody_0043c049:
        FLD dword ptr [ebx + 0x20]
    pathLineDrawBody_0043c04c:
        FLD dword ptr [esp]
    pathLineDrawBody_0043c04f:
        FLD st(0)
    pathLineDrawBody_0043c051:
        FMUL st(0), st(2)
    pathLineDrawBody_0043c053:
        FLD dword ptr [esp + 8]
    pathLineDrawBody_0043c057:
        FLD st(0)
    pathLineDrawBody_0043c059:
        FMUL st(0), st(4)
    pathLineDrawBody_0043c05b:
        FLD dword ptr [esp + 4]
    pathLineDrawBody_0043c05f:
        FMUL st(5), st(0)
    pathLineDrawBody_0043c061:
        FXCH st(3)
    pathLineDrawBody_0043c063:
        FADD dword ptr [ebx + 8]
    pathLineDrawBody_0043c066:
        FXCH st(1)
    pathLineDrawBody_0043c068:
        FADD dword ptr [ebx + 0xc]
    pathLineDrawBody_0043c06b:
        FXCH st(5)
    pathLineDrawBody_0043c06d:
        FADD dword ptr [ebx + 0x10]
    pathLineDrawBody_0043c070:
        FXCH st(1)
    pathLineDrawBody_0043c072:
        FSTP dword ptr [esp + 0x48]
    pathLineDrawBody_0043c076:
        FXCH st(4)
    pathLineDrawBody_0043c078:
        FSTP dword ptr [esp + 0x4c]
    pathLineDrawBody_0043c07c:
        FXCH st(3)
    pathLineDrawBody_0043c07e:
        FSTP dword ptr [esp + 0x50]
    pathLineDrawBody_0043c082:
        FLD dword ptr [ebx + 0x28]
    pathLineDrawBody_0043c085:
        FMUL st(2), st(0)
    pathLineDrawBody_0043c087:
        FMUL st(3), st(0)
    pathLineDrawBody_0043c089:
        FMULP st(1), st(0)
    pathLineDrawBody_0043c08b:
        FXCH st(1)
    pathLineDrawBody_0043c08d:
        FADD dword ptr [ebx + 0x14]
    pathLineDrawBody_0043c090:
        FXCH st(2)
    pathLineDrawBody_0043c092:
        FADD dword ptr [ebx + 0x18]
    pathLineDrawBody_0043c095:
        FXCH st(1)
    pathLineDrawBody_0043c097:
        FADD dword ptr [ebx + 0x1c]
    pathLineDrawBody_0043c09a:
        FXCH st(2)
    pathLineDrawBody_0043c09c:
        FSTP dword ptr [esp + 0x3c]
    pathLineDrawBody_0043c0a0:
        FSTP dword ptr [esp + 0x40]
    pathLineDrawBody_0043c0a4:
        FSTP dword ptr [esp + 0x44]
    pathLineDrawBody_0043c0a8:
        PUSH dword ptr [esp + 0x78]
    pathLineDrawBody_0043c0ac:
        PUSH dword ptr [esp + 0x48]
    pathLineDrawBody_0043c0b0:
        PUSH dword ptr [esp + 0x48]
    pathLineDrawBody_0043c0b4:
        PUSH dword ptr [esp + 0x48]
    pathLineDrawBody_0043c0b8:
        PUSH dword ptr [esp + 0x60]
    pathLineDrawBody_0043c0bc:
        PUSH dword ptr [esp + 0x60]
    pathLineDrawBody_0043c0c0:
        PUSH dword ptr [esp + 0x60]
    pathLineDrawBody_0043c0c4:
        CALL EngineDrawDebugLine0067f8e8
    pathLineDrawBody_0043c0c9:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathLineDrawBody_0043c0cf:
        MOV eax, dword ptr [ecx]
    pathLineDrawBody_0043c0d1:
        PUSH 4
    pathLineDrawBody_0043c0d3:
        CALL dword ptr [eax + 0x1e0]
    pathLineDrawBody_0043c0d9:
        FLD dword ptr [ebx + 0x24]
    pathLineDrawBody_0043c0dc:
        FLD dword ptr [esp]
    pathLineDrawBody_0043c0df:
        FLD st(0)
    pathLineDrawBody_0043c0e1:
        FMUL st(0), st(2)
    pathLineDrawBody_0043c0e3:
        FLD dword ptr [esp + 8]
    pathLineDrawBody_0043c0e7:
        FLD st(0)
    pathLineDrawBody_0043c0e9:
        FMUL st(0), st(4)
    pathLineDrawBody_0043c0eb:
        FLD dword ptr [esp + 4]
    pathLineDrawBody_0043c0ef:
        FMUL st(5), st(0)
    pathLineDrawBody_0043c0f1:
        FXCH st(3)
    pathLineDrawBody_0043c0f3:
        FADD dword ptr [ebx + 8]
    pathLineDrawBody_0043c0f6:
        FXCH st(1)
    pathLineDrawBody_0043c0f8:
        FADD dword ptr [ebx + 0xc]
    pathLineDrawBody_0043c0fb:
        FXCH st(5)
    pathLineDrawBody_0043c0fd:
        FADD dword ptr [ebx + 0x10]
    pathLineDrawBody_0043c100:
        FXCH st(1)
    pathLineDrawBody_0043c102:
        FSTP dword ptr [esp + 0x30]
    pathLineDrawBody_0043c106:
        FXCH st(4)
    pathLineDrawBody_0043c108:
        FSTP dword ptr [esp + 0x34]
    pathLineDrawBody_0043c10c:
        FXCH st(3)
    pathLineDrawBody_0043c10e:
        FSTP dword ptr [esp + 0x38]
    pathLineDrawBody_0043c112:
        FLD dword ptr [ebx + 0x2c]
    pathLineDrawBody_0043c115:
        FMUL st(2), st(0)
    pathLineDrawBody_0043c117:
        FMUL st(3), st(0)
    pathLineDrawBody_0043c119:
        FMULP st(1), st(0)
    pathLineDrawBody_0043c11b:
        FXCH st(1)
    pathLineDrawBody_0043c11d:
        FADD dword ptr [ebx + 0x14]
    pathLineDrawBody_0043c120:
        FXCH st(2)
    pathLineDrawBody_0043c122:
        FADD dword ptr [ebx + 0x18]
    pathLineDrawBody_0043c125:
        FXCH st(1)
    pathLineDrawBody_0043c127:
        FADD dword ptr [ebx + 0x1c]
    pathLineDrawBody_0043c12a:
        FXCH st(2)
    pathLineDrawBody_0043c12c:
        FSTP dword ptr [esp + 0x24]
    pathLineDrawBody_0043c130:
        FSTP dword ptr [esp + 0x28]
    pathLineDrawBody_0043c134:
        FSTP dword ptr [esp + 0x2c]
    pathLineDrawBody_0043c138:
        PUSH dword ptr [esp + 0x74]
    pathLineDrawBody_0043c13c:
        PUSH dword ptr [esp + 0x30]
    pathLineDrawBody_0043c140:
        PUSH dword ptr [esp + 0x30]
    pathLineDrawBody_0043c144:
        PUSH dword ptr [esp + 0x30]
    pathLineDrawBody_0043c148:
        PUSH dword ptr [esp + 0x48]
    pathLineDrawBody_0043c14c:
        PUSH dword ptr [esp + 0x48]
    pathLineDrawBody_0043c150:
        PUSH dword ptr [esp + 0x48]
    pathLineDrawBody_0043c154:
        CALL EngineDrawDebugLine0067f8e8
    pathLineDrawBody_0043c159:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathLineDrawBody_0043c15f:
        MOV eax, dword ptr [ecx]
    pathLineDrawBody_0043c161:
        PUSH 5
    pathLineDrawBody_0043c163:
        CALL dword ptr [eax + 0x1e0]
    pathLineDrawBody_0043c169:
        FLD dword ptr [ebx + 0x24]
    pathLineDrawBody_0043c16c:
        FLD dword ptr [esp]
    pathLineDrawBody_0043c16f:
        FLD st(0)
    pathLineDrawBody_0043c171:
        FMUL st(0), st(2)
    pathLineDrawBody_0043c173:
        FLD dword ptr [esp + 8]
    pathLineDrawBody_0043c177:
        FLD st(0)
    pathLineDrawBody_0043c179:
        FMUL st(0), st(4)
    pathLineDrawBody_0043c17b:
        FLD dword ptr [esp + 4]
    pathLineDrawBody_0043c17f:
        FMUL st(5), st(0)
    pathLineDrawBody_0043c181:
        FXCH st(3)
    pathLineDrawBody_0043c183:
        FADD dword ptr [ebx + 8]
    pathLineDrawBody_0043c186:
        FXCH st(1)
    pathLineDrawBody_0043c188:
        FADD dword ptr [ebx + 0xc]
    pathLineDrawBody_0043c18b:
        FXCH st(5)
    pathLineDrawBody_0043c18d:
        FADD dword ptr [ebx + 0x10]
    pathLineDrawBody_0043c190:
        FXCH st(1)
    pathLineDrawBody_0043c192:
        FSTP dword ptr [esp + 0x18]
    pathLineDrawBody_0043c196:
        FXCH st(4)
    pathLineDrawBody_0043c198:
        FSTP dword ptr [esp + 0x1c]
    pathLineDrawBody_0043c19c:
        FXCH st(3)
    pathLineDrawBody_0043c19e:
        FSTP dword ptr [esp + 0x20]
    pathLineDrawBody_0043c1a2:
        FLD dword ptr [ebx + 0x2c]
    pathLineDrawBody_0043c1a5:
        FMUL st(2), st(0)
    pathLineDrawBody_0043c1a7:
        FMUL st(3), st(0)
    pathLineDrawBody_0043c1a9:
        FMULP st(1), st(0)
    pathLineDrawBody_0043c1ab:
        FXCH st(1)
    pathLineDrawBody_0043c1ad:
        FADD dword ptr [ebx + 0x14]
    pathLineDrawBody_0043c1b0:
        FXCH st(2)
    pathLineDrawBody_0043c1b2:
        FADD dword ptr [ebx + 0x18]
    pathLineDrawBody_0043c1b5:
        FXCH st(1)
    pathLineDrawBody_0043c1b7:
        FADD dword ptr [ebx + 0x1c]
    pathLineDrawBody_0043c1ba:
        FXCH st(2)
    pathLineDrawBody_0043c1bc:
        FSTP dword ptr [esp + 0xc]
    pathLineDrawBody_0043c1c0:
        FSTP dword ptr [esp + 0x10]
    pathLineDrawBody_0043c1c4:
        FSTP dword ptr [esp + 0x14]
    pathLineDrawBody_0043c1c8:
        PUSH dword ptr [esp + 0x74]
    pathLineDrawBody_0043c1cc:
        PUSH dword ptr [esp + 0x18]
    pathLineDrawBody_0043c1d0:
        PUSH dword ptr [esp + 0x18]
    pathLineDrawBody_0043c1d4:
        PUSH dword ptr [esp + 0x18]
    pathLineDrawBody_0043c1d8:
        PUSH dword ptr [esp + 0x30]
    pathLineDrawBody_0043c1dc:
        PUSH dword ptr [esp + 0x30]
    pathLineDrawBody_0043c1e0:
        PUSH dword ptr [esp + 0x30]
    pathLineDrawBody_0043c1e4:
        CALL EngineDrawDebugLine0067f8e8
    pathLineDrawBody_0043c1e9:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathLineDrawBody_0043c1ef:
        MOV eax, dword ptr [ecx]
    pathLineDrawBody_0043c1f1:
        PUSH 4
    pathLineDrawBody_0043c1f3:
        CALL dword ptr [eax + 0x1e0]
    pathLineDrawBody_0043c1f9:
        ADD esp, 0x7c
    pathLineDrawBody_0043c1fc:
        POP ebx
    pathLineDrawBody_0043c1fd:
        RET
    pathLineDrawBody_0043c1fe:
        FSTP st(0)
    pathLineDrawBody_0043c200:
        FSTP st(0)
    pathLineDrawBody_0043c202:
        FLD dword ptr [pathRegistryLiteral_008f9c54]
    pathLineDrawBody_0043c208:
        FSTP dword ptr [esp + 8]
    pathLineDrawBody_0043c20c:
        FLD dword ptr [pathRegistryLiteral_008f9c54]
    pathLineDrawBody_0043c212:
        FSTP dword ptr [esp + 4]
    pathLineDrawBody_0043c216:
        JMP pathLineDrawBody_0043bfb9
    }
}
__declspec(naked) float __fastcall pathCurveLength(NativeScorePathSegment*) { //0043c21c
    __asm {
    pathCurveLength_0043c21c:
        MOV eax, dword ptr [ecx + 8]
    pathCurveLength_0043c21f:
        FLD dword ptr [eax]
    pathCurveLength_0043c221:
        RET
    }
}
__declspec(naked) void __fastcall pathCurvePosition(NativeScorePathSegment*, void*, NativeScoreVector*, float) { //0043c224
    __asm {
    pathCurvePosition_0043c224:
        MOV eax, dword ptr [esp + 4]
    pathCurvePosition_0043c228:
        MOV edx, dword ptr [ecx + 8]
    pathCurvePosition_0043c22b:
        FLD dword ptr [esp + 8]
    pathCurvePosition_0043c22f:
        FMUL dword ptr [ecx + 0xc]
    pathCurvePosition_0043c232:
        FLD dword ptr [edx + 0x2c]
    pathCurvePosition_0043c235:
        FMUL st(0), st(1)
    pathCurvePosition_0043c237:
        FLD dword ptr [edx + 0x30]
    pathCurvePosition_0043c23a:
        FMUL st(0), st(2)
    pathCurvePosition_0043c23c:
        FLD dword ptr [edx + 0x34]
    pathCurvePosition_0043c23f:
        FMUL st(0), st(3)
    pathCurvePosition_0043c241:
        FXCH st(2)
    pathCurvePosition_0043c243:
        FADD dword ptr [edx + 0x20]
    pathCurvePosition_0043c246:
        FMUL st(0), st(3)
    pathCurvePosition_0043c248:
        FXCH st(1)
    pathCurvePosition_0043c24a:
        FADD dword ptr [edx + 0x24]
    pathCurvePosition_0043c24d:
        FMUL st(0), st(3)
    pathCurvePosition_0043c24f:
        FXCH st(2)
    pathCurvePosition_0043c251:
        FADD dword ptr [edx + 0x28]
    pathCurvePosition_0043c254:
        FMUL st(0), st(3)
    pathCurvePosition_0043c256:
        FXCH st(1)
    pathCurvePosition_0043c258:
        FADD dword ptr [edx + 0x14]
    pathCurvePosition_0043c25b:
        FMUL st(0), st(3)
    pathCurvePosition_0043c25d:
        FXCH st(2)
    pathCurvePosition_0043c25f:
        FADD dword ptr [edx + 0x18]
    pathCurvePosition_0043c262:
        FMUL st(0), st(3)
    pathCurvePosition_0043c264:
        FXCH st(1)
    pathCurvePosition_0043c266:
        FADD dword ptr [edx + 0x1c]
    pathCurvePosition_0043c269:
        FMULP st(3), st(0)
    pathCurvePosition_0043c26b:
        FXCH st(1)
    pathCurvePosition_0043c26d:
        FADD dword ptr [edx + 8]
    pathCurvePosition_0043c270:
        FXCH st(1)
    pathCurvePosition_0043c272:
        FADD dword ptr [edx + 0xc]
    pathCurvePosition_0043c275:
        FXCH st(2)
    pathCurvePosition_0043c277:
        FADD dword ptr [edx + 0x10]
    pathCurvePosition_0043c27a:
        FXCH st(1)
    pathCurvePosition_0043c27c:
        FSTP dword ptr [eax]
    pathCurvePosition_0043c27e:
        FXCH st(1)
    pathCurvePosition_0043c280:
        FSTP dword ptr [eax + 4]
    pathCurvePosition_0043c283:
        FSTP dword ptr [eax + 8]
    pathCurvePosition_0043c286:
        RET 8
    }
}
__declspec(naked) void __fastcall pathCurveTangent(NativeScorePathSegment*, void*, NativeScoreVector*, float) { //0043c28c
    __asm {
    pathCurveTangent_0043c28c:
        MOV eax, dword ptr [esp + 4]
    pathCurveTangent_0043c290:
        MOV edx, dword ptr [ecx + 8]
    pathCurveTangent_0043c293:
        FLD dword ptr [esp + 8]
    pathCurveTangent_0043c297:
        FMUL dword ptr [ecx + 0xc]
    pathCurveTangent_0043c29a:
        FLD dword ptr [pathRegistryLiteral_008f9c58]
    pathCurveTangent_0043c2a0:
        FLD dword ptr [edx + 0x2c]
    pathCurveTangent_0043c2a3:
        FMUL st(0), st(1)
    pathCurveTangent_0043c2a5:
        FMUL st(0), st(2)
    pathCurveTangent_0043c2a7:
        FLD dword ptr [edx + 0x30]
    pathCurveTangent_0043c2aa:
        FMUL st(0), st(2)
    pathCurveTangent_0043c2ac:
        FMUL st(0), st(3)
    pathCurveTangent_0043c2ae:
        FLD dword ptr [edx + 0x34]
    pathCurveTangent_0043c2b1:
        FMULP st(3), st(0)
    pathCurveTangent_0043c2b3:
        FXCH st(2)
    pathCurveTangent_0043c2b5:
        FMUL st(0), st(3)
    pathCurveTangent_0043c2b7:
        FLD dword ptr [pathRegistryLiteral_008f9c5c]
    pathCurveTangent_0043c2bd:
        FLD dword ptr [edx + 0x20]
    pathCurveTangent_0043c2c0:
        FMUL st(0), st(1)
    pathCurveTangent_0043c2c2:
        FADDP st(3), st(0)
    pathCurveTangent_0043c2c4:
        FXCH st(2)
    pathCurveTangent_0043c2c6:
        FMUL st(0), st(4)
    pathCurveTangent_0043c2c8:
        FLD dword ptr [edx + 0x24]
    pathCurveTangent_0043c2cb:
        FMUL st(0), st(3)
    pathCurveTangent_0043c2cd:
        FADDP st(4), st(0)
    pathCurveTangent_0043c2cf:
        FLD dword ptr [edx + 0x28]
    pathCurveTangent_0043c2d2:
        FMULP st(3), st(0)
    pathCurveTangent_0043c2d4:
        FXCH st(2)
    pathCurveTangent_0043c2d6:
        FADDP st(1), st(0)
    pathCurveTangent_0043c2d8:
        FXCH st(2)
    pathCurveTangent_0043c2da:
        FMUL st(0), st(3)
    pathCurveTangent_0043c2dc:
        FXCH st(3)
    pathCurveTangent_0043c2de:
        FMULP st(2), st(0)
    pathCurveTangent_0043c2e0:
        FADD dword ptr [edx + 0x14]
    pathCurveTangent_0043c2e3:
        FXCH st(2)
    pathCurveTangent_0043c2e5:
        FADD dword ptr [edx + 0x18]
    pathCurveTangent_0043c2e8:
        FXCH st(1)
    pathCurveTangent_0043c2ea:
        FADD dword ptr [edx + 0x1c]
    pathCurveTangent_0043c2ed:
        FXCH st(2)
    pathCurveTangent_0043c2ef:
        FSTP dword ptr [eax]
    pathCurveTangent_0043c2f1:
        FSTP dword ptr [eax + 4]
    pathCurveTangent_0043c2f4:
        FSTP dword ptr [eax + 8]
    pathCurveTangent_0043c2f7:
        RET 8
    }
}
__declspec(naked) void __fastcall pathCurveDirection(NativeScorePathSegment*, void*, NativeScoreVector*, float) { //0043c2fc
    __asm {
    pathCurveDirection_0043c2fc:
        MOV edx, dword ptr [esp + 4]
    pathCurveDirection_0043c300:
        MOV eax, dword ptr [ecx + 8]
    pathCurveDirection_0043c303:
        FLD dword ptr [esp + 8]
    pathCurveDirection_0043c307:
        FMUL dword ptr [ecx + 0xc]
    pathCurveDirection_0043c30a:
        FLD dword ptr [pathRegistryLiteral_008f9c60]
    pathCurveDirection_0043c310:
        FLD dword ptr [eax + 0x2c]
    pathCurveDirection_0043c313:
        FMUL st(0), st(1)
    pathCurveDirection_0043c315:
        FMUL st(0), st(2)
    pathCurveDirection_0043c317:
        FLD dword ptr [eax + 0x30]
    pathCurveDirection_0043c31a:
        FMUL st(0), st(2)
    pathCurveDirection_0043c31c:
        FMUL st(0), st(3)
    pathCurveDirection_0043c31e:
        FLD dword ptr [eax + 0x34]
    pathCurveDirection_0043c321:
        FMULP st(3), st(0)
    pathCurveDirection_0043c323:
        FXCH st(2)
    pathCurveDirection_0043c325:
        FMUL st(0), st(3)
    pathCurveDirection_0043c327:
        FLD dword ptr [pathRegistryLiteral_008f9c64]
    pathCurveDirection_0043c32d:
        FLD dword ptr [eax + 0x20]
    pathCurveDirection_0043c330:
        FMUL st(0), st(1)
    pathCurveDirection_0043c332:
        FADDP st(3), st(0)
    pathCurveDirection_0043c334:
        FXCH st(2)
    pathCurveDirection_0043c336:
        FMUL st(0), st(4)
    pathCurveDirection_0043c338:
        FLD dword ptr [eax + 0x24]
    pathCurveDirection_0043c33b:
        FMUL st(0), st(3)
    pathCurveDirection_0043c33d:
        FADDP st(4), st(0)
    pathCurveDirection_0043c33f:
        FLD dword ptr [eax + 0x28]
    pathCurveDirection_0043c342:
        FMULP st(3), st(0)
    pathCurveDirection_0043c344:
        FXCH st(2)
    pathCurveDirection_0043c346:
        FADDP st(1), st(0)
    pathCurveDirection_0043c348:
        FXCH st(2)
    pathCurveDirection_0043c34a:
        FMUL st(0), st(3)
    pathCurveDirection_0043c34c:
        FXCH st(3)
    pathCurveDirection_0043c34e:
        FMULP st(2), st(0)
    pathCurveDirection_0043c350:
        FADD dword ptr [eax + 0x14]
    pathCurveDirection_0043c353:
        FLD st(0)
    pathCurveDirection_0043c355:
        FMUL st(0), st(0)
    pathCurveDirection_0043c357:
        FXCH st(3)
    pathCurveDirection_0043c359:
        FADD dword ptr [eax + 0x18]
    pathCurveDirection_0043c35c:
        FLD st(0)
    pathCurveDirection_0043c35e:
        FMUL st(0), st(0)
    pathCurveDirection_0043c360:
        FXCH st(3)
    pathCurveDirection_0043c362:
        FADD dword ptr [eax + 0x1c]
    pathCurveDirection_0043c365:
        FXCH st(3)
    pathCurveDirection_0043c367:
        FADDP st(4), st(0)
    pathCurveDirection_0043c369:
        FLD st(2)
    pathCurveDirection_0043c36b:
        FMUL st(0), st(0)
    pathCurveDirection_0043c36d:
        FADDP st(4), st(0)
    pathCurveDirection_0043c36f:
        FXCH st(3)
    pathCurveDirection_0043c371:
        FSQRT
    pathCurveDirection_0043c373:
        FCOM dword ptr [pathRegistryLiteral_008f9c68]
    pathCurveDirection_0043c379:
        FNSTSW ax
    pathCurveDirection_0043c37b:
        SAHF
    pathCurveDirection_0043c37c:
        JE pathCurveDirection_0043c393
    pathCurveDirection_0043c37e:
        FDIV st(1), st(0)
    pathCurveDirection_0043c380:
        FDIV st(3), st(0)
    pathCurveDirection_0043c382:
        FDIVP st(2), st(0)
    pathCurveDirection_0043c384:
        FSTP dword ptr [edx]
    pathCurveDirection_0043c386:
        FXCH st(1)
    pathCurveDirection_0043c388:
        FSTP dword ptr [edx + 4]
    pathCurveDirection_0043c38b:
        FSTP dword ptr [edx + 8]
    pathCurveDirection_0043c38e:
        MOV eax, edx
    pathCurveDirection_0043c390:
        RET 8
    pathCurveDirection_0043c393:
        FSTP st(2)
    pathCurveDirection_0043c395:
        FSTP st(0)
    pathCurveDirection_0043c397:
        FSTP st(1)
    pathCurveDirection_0043c399:
        FSTP st(0)
    pathCurveDirection_0043c39b:
        XOR ecx, ecx
    pathCurveDirection_0043c39d:
        MOV dword ptr [edx], ecx
    pathCurveDirection_0043c39f:
        XOR ecx, ecx
    pathCurveDirection_0043c3a1:
        MOV dword ptr [edx + 4], ecx
    pathCurveDirection_0043c3a4:
        XOR ecx, ecx
    pathCurveDirection_0043c3a6:
        MOV dword ptr [edx + 8], ecx
    pathCurveDirection_0043c3a9:
        JMP pathCurveDirection_0043c38e
    }
}
__declspec(naked) float __fastcall pathCurveClosest(NativeScorePathSegment*, void*, const NativeScoreVector*) { //0043c3ac
    __asm {
    pathCurveClosest_0043c3ac:
        SUB esp, 0x3c
    pathCurveClosest_0043c3af:
        MOV edx, dword ptr [esp + 0x40]
    pathCurveClosest_0043c3b3:
        FLD dword ptr [pathRegistryLiteral_008f9c6c]
    pathCurveClosest_0043c3b9:
        FLD dword ptr [pathRegistryLiteral_008f9c70]
    pathCurveClosest_0043c3bf:
        FLD dword ptr [ecx + 0xc]
    pathCurveClosest_0043c3c2:
        FCOM st(1)
    pathCurveClosest_0043c3c4:
        FNSTSW ax
    pathCurveClosest_0043c3c6:
        SAHF
    pathCurveClosest_0043c3c7:
        JA pathCurveClosest_0043c3d5
    pathCurveClosest_0043c3c9:
        FSTP st(0)
    pathCurveClosest_0043c3cb:
        FSTP st(1)
    pathCurveClosest_0043c3cd:
        MOV ecx, dword ptr [ecx + 8]
    pathCurveClosest_0043c3d0:
        JMP pathCurveClosest_0043c4ec
    pathCurveClosest_0043c3d5:
        FLD dword ptr [pathRegistryLiteral_008f9c70]
    pathCurveClosest_0043c3db:
        MOV ecx, dword ptr [ecx + 8]
    pathCurveClosest_0043c3de:
        FSTP dword ptr [esp + 0x10]
    pathCurveClosest_0043c3e2:
        FLD dword ptr [ecx + 0x2c]
    pathCurveClosest_0043c3e5:
        FSTP dword ptr [esp + 0x14]
    pathCurveClosest_0043c3e9:
        FLD dword ptr [ecx + 0x30]
    pathCurveClosest_0043c3ec:
        FSTP dword ptr [esp + 0x18]
    pathCurveClosest_0043c3f0:
        FLD dword ptr [ecx + 0x34]
    pathCurveClosest_0043c3f3:
        FSTP dword ptr [esp + 0x1c]
    pathCurveClosest_0043c3f7:
        FLD dword ptr [ecx + 0x20]
    pathCurveClosest_0043c3fa:
        FSTP dword ptr [esp + 0x20]
    pathCurveClosest_0043c3fe:
        FLD dword ptr [ecx + 0x24]
    pathCurveClosest_0043c401:
        FSTP dword ptr [esp + 0x24]
    pathCurveClosest_0043c405:
        FLD dword ptr [ecx + 0x28]
    pathCurveClosest_0043c408:
        FSTP dword ptr [esp + 0x28]
    pathCurveClosest_0043c40c:
        FLD dword ptr [ecx + 0x14]
    pathCurveClosest_0043c40f:
        FSTP dword ptr [esp + 0x2c]
    pathCurveClosest_0043c413:
        FLD dword ptr [ecx + 0x18]
    pathCurveClosest_0043c416:
        FSTP dword ptr [esp + 0x30]
    pathCurveClosest_0043c41a:
        FLD dword ptr [ecx + 0x1c]
    pathCurveClosest_0043c41d:
        FSTP dword ptr [esp + 0x34]
    pathCurveClosest_0043c421:
        FLD dword ptr [ecx + 8]
    pathCurveClosest_0043c424:
        FSTP dword ptr [esp + 0x38]
    pathCurveClosest_0043c428:
        FLD dword ptr [ecx + 0xc]
    pathCurveClosest_0043c42b:
        FLD dword ptr [ecx + 0x10]
    pathCurveClosest_0043c42e:
        FLD dword ptr [edx]
    pathCurveClosest_0043c430:
        FLD dword ptr [edx + 4]
    pathCurveClosest_0043c433:
        FLD dword ptr [edx + 8]
    pathCurveClosest_0043c436:
        FSTP dword ptr [esp + 4]
    pathCurveClosest_0043c43a:
        FXCH st(2)
    pathCurveClosest_0043c43c:
        FSTP dword ptr [esp + 0xc]
    pathCurveClosest_0043c440:
        FXCH st(2)
    pathCurveClosest_0043c442:
        FSTP dword ptr [esp + 8]
    pathCurveClosest_0043c446:
        FXCH st(2)
    pathCurveClosest_0043c448:
        FSTP dword ptr [esp]
    pathCurveClosest_0043c44b:
        FLD dword ptr [esp + 0x10]
    pathCurveClosest_0043c44f:
        FLD dword ptr [esp + 0x14]
    pathCurveClosest_0043c453:
        FMUL st(0), st(1)
    pathCurveClosest_0043c455:
        FLD dword ptr [esp + 0x18]
    pathCurveClosest_0043c459:
        FMUL st(0), st(2)
    pathCurveClosest_0043c45b:
        FLD dword ptr [esp + 0x1c]
    pathCurveClosest_0043c45f:
        FMUL st(0), st(3)
    pathCurveClosest_0043c461:
        FXCH st(2)
    pathCurveClosest_0043c463:
        FADD dword ptr [esp + 0x20]
    pathCurveClosest_0043c467:
        FMUL st(0), st(3)
    pathCurveClosest_0043c469:
        FXCH st(1)
    pathCurveClosest_0043c46b:
        FADD dword ptr [esp + 0x24]
    pathCurveClosest_0043c46f:
        FMUL st(0), st(3)
    pathCurveClosest_0043c471:
        FXCH st(2)
    pathCurveClosest_0043c473:
        FADD dword ptr [esp + 0x28]
    pathCurveClosest_0043c477:
        FMUL st(0), st(3)
    pathCurveClosest_0043c479:
        FXCH st(1)
    pathCurveClosest_0043c47b:
        FADD dword ptr [esp + 0x2c]
    pathCurveClosest_0043c47f:
        FMUL st(0), st(3)
    pathCurveClosest_0043c481:
        FXCH st(2)
    pathCurveClosest_0043c483:
        FADD dword ptr [esp + 0x30]
    pathCurveClosest_0043c487:
        FMUL st(0), st(3)
    pathCurveClosest_0043c489:
        FXCH st(1)
    pathCurveClosest_0043c48b:
        FADD dword ptr [esp + 0x34]
    pathCurveClosest_0043c48f:
        FMUL st(0), st(3)
    pathCurveClosest_0043c491:
        FXCH st(2)
    pathCurveClosest_0043c493:
        FADD dword ptr [esp + 0x38]
    pathCurveClosest_0043c497:
        FSUBR st(0), st(4)
    pathCurveClosest_0043c499:
        FMUL st(0), st(0)
    pathCurveClosest_0043c49b:
        FXCH st(1)
    pathCurveClosest_0043c49d:
        FADD dword ptr [esp + 8]
    pathCurveClosest_0043c4a1:
        FSUBR st(0), st(5)
    pathCurveClosest_0043c4a3:
        FMUL st(0), st(0)
    pathCurveClosest_0043c4a5:
        FXCH st(2)
    pathCurveClosest_0043c4a7:
        FADD dword ptr [esp + 0xc]
    pathCurveClosest_0043c4ab:
        FXCH st(2)
    pathCurveClosest_0043c4ad:
        FADDP st(1), st(0)
    pathCurveClosest_0043c4af:
        FXCH st(1)
    pathCurveClosest_0043c4b1:
        FSUBR dword ptr [esp + 4]
    pathCurveClosest_0043c4b5:
        FMUL st(0), st(0)
    pathCurveClosest_0043c4b7:
        FADDP st(1), st(0)
    pathCurveClosest_0043c4b9:
        FCOM st(5)
    pathCurveClosest_0043c4bb:
        FNSTSW ax
    pathCurveClosest_0043c4bd:
        SAHF
    pathCurveClosest_0043c4be:
        JAE pathCurveClosest_0043c4d0
    pathCurveClosest_0043c4c0:
        FSTP st(5)
    pathCurveClosest_0043c4c2:
        FSTP st(3)
    pathCurveClosest_0043c4c4:
        FLD st(2)
    pathCurveClosest_0043c4c6:
        FLD st(4)
    pathCurveClosest_0043c4c8:
        FXCH st(5)
    pathCurveClosest_0043c4ca:
        FXCH st(1)
    pathCurveClosest_0043c4cc:
        FXCH st(4)
    pathCurveClosest_0043c4ce:
        FXCH st(1)
    pathCurveClosest_0043c4d0:
        FSTP st(0)
    pathCurveClosest_0043c4d2:
        FADD dword ptr [esp]
    pathCurveClosest_0043c4d5:
        FCOM dword ptr [pathRegistryLiteral_008f9c74]
    pathCurveClosest_0043c4db:
        FNSTSW ax
    pathCurveClosest_0043c4dd:
        SAHF
    pathCurveClosest_0043c4de:
        JB pathCurveClosest_0043c44f
    pathCurveClosest_0043c4e4:
        FSTP st(2)
    pathCurveClosest_0043c4e6:
        FSTP st(0)
    pathCurveClosest_0043c4e8:
        FSTP st(2)
    pathCurveClosest_0043c4ea:
        FSTP st(1)
    pathCurveClosest_0043c4ec:
        FMUL dword ptr [ecx]
    pathCurveClosest_0043c4ee:
        ADD esp, 0x3c
    pathCurveClosest_0043c4f1:
        RET 4
    }
}
__declspec(naked) void __fastcall pathCurveWidth(NativeScorePathSegment*, void*, NativeCarPathWidth*, float) { //0043c4f4
    __asm {
    pathCurveWidth_0043c4f4:
        PUSH edi
    pathCurveWidth_0043c4f5:
        SUB esp, 0x18
    pathCurveWidth_0043c4f8:
        MOV edi, dword ptr [ecx + 0x14]
    pathCurveWidth_0043c4fb:
        FLD dword ptr [esp + 0x24]
    pathCurveWidth_0043c4ff:
        DEC edi
    pathCurveWidth_0043c500:
        FNSTCW word ptr [esp]
    pathCurveWidth_0043c503:
        MOVZX eax, word ptr [esp]
    pathCurveWidth_0043c507:
        OR eax, 0xc00
    pathCurveWidth_0043c50c:
        MOV dword ptr [esp + 8], eax
    pathCurveWidth_0043c510:
        FLDCW word ptr [esp + 8]
    pathCurveWidth_0043c514:
        FISTP dword ptr [esp + 0x10]
    pathCurveWidth_0043c518:
        FLDCW word ptr [esp]
    pathCurveWidth_0043c51b:
        MOV edx, dword ptr [esp + 0x10]
    pathCurveWidth_0043c51f:
        CMP edx, edi
    pathCurveWidth_0043c521:
        JL pathCurveWidth_0043c525
    pathCurveWidth_0043c523:
        MOV edx, edi
    pathCurveWidth_0043c525:
        XOR eax, eax
    pathCurveWidth_0043c527:
        TEST edx, edx
    pathCurveWidth_0043c529:
        JGE pathCurveWidth_0043c52d
    pathCurveWidth_0043c52b:
        MOV edx, eax
    pathCurveWidth_0043c52d:
        MOV edi, dword ptr [ecx + 0x18]
    pathCurveWidth_0043c530:
        MOV ecx, dword ptr [edi + edx*8]
    pathCurveWidth_0043c533:
        MOV eax, dword ptr [esp + 0x20]
    pathCurveWidth_0043c537:
        MOV dword ptr [eax], ecx
    pathCurveWidth_0043c539:
        MOV edx, dword ptr [edi + edx*8 + 4]
    pathCurveWidth_0043c53d:
        MOV dword ptr [eax + 4], edx
    pathCurveWidth_0043c540:
        ADD esp, 0x18
    pathCurveWidth_0043c543:
        POP edi
    pathCurveWidth_0043c544:
        RET 8
    }
}
__declspec(naked) float __fastcall pathCurveCurvature(NativeScorePathSegment*, void*, float) { //0043c548
    __asm {
    pathCurveCurvature_0043c548:
        SUB esp, 0x18
    pathCurveCurvature_0043c54b:
        MOV eax, dword ptr [ecx + 8]
    pathCurveCurvature_0043c54e:
        XOR edx, edx
    pathCurveCurvature_0043c550:
        FLD dword ptr [esp + 0x1c]
    pathCurveCurvature_0043c554:
        FMUL dword ptr [ecx + 0xc]
    pathCurveCurvature_0043c557:
        FLD dword ptr [pathRegistryLiteral_008f9c78]
    pathCurveCurvature_0043c55d:
        FLD dword ptr [eax + 0x2c]
    pathCurveCurvature_0043c560:
        FMUL st(0), st(1)
    pathCurveCurvature_0043c562:
        FMUL st(0), st(2)
    pathCurveCurvature_0043c564:
        FLD dword ptr [eax + 0x30]
    pathCurveCurvature_0043c567:
        FMUL st(0), st(2)
    pathCurveCurvature_0043c569:
        FMUL st(0), st(3)
    pathCurveCurvature_0043c56b:
        FLD dword ptr [eax + 0x34]
    pathCurveCurvature_0043c56e:
        FMULP st(3), st(0)
    pathCurveCurvature_0043c570:
        FXCH st(2)
    pathCurveCurvature_0043c572:
        FMUL st(0), st(3)
    pathCurveCurvature_0043c574:
        FLD dword ptr [pathRegistryLiteral_008f9c7c]
    pathCurveCurvature_0043c57a:
        FLD dword ptr [eax + 0x20]
    pathCurveCurvature_0043c57d:
        FMUL st(0), st(1)
    pathCurveCurvature_0043c57f:
        FADDP st(3), st(0)
    pathCurveCurvature_0043c581:
        FLD dword ptr [eax + 0x24]
    pathCurveCurvature_0043c584:
        FMUL st(0), st(1)
    pathCurveCurvature_0043c586:
        FADDP st(4), st(0)
    pathCurveCurvature_0043c588:
        FLD dword ptr [eax + 0x28]
    pathCurveCurvature_0043c58b:
        FMUL st(0), st(1)
    pathCurveCurvature_0043c58d:
        FADDP st(2), st(0)
    pathCurveCurvature_0043c58f:
        FXCH st(2)
    pathCurveCurvature_0043c591:
        FSTP dword ptr [esp]
    pathCurveCurvature_0043c594:
        FXCH st(2)
    pathCurveCurvature_0043c596:
        FSTP dword ptr [esp + 4]
    pathCurveCurvature_0043c59a:
        FXCH st(1)
    pathCurveCurvature_0043c59c:
        FSTP dword ptr [esp + 8]
    pathCurveCurvature_0043c5a0:
        FLD dword ptr [pathRegistryLiteral_008f9c80]
    pathCurveCurvature_0043c5a6:
        FLD dword ptr [eax + 0x2c]
    pathCurveCurvature_0043c5a9:
        FMUL st(0), st(1)
    pathCurveCurvature_0043c5ab:
        FMUL st(0), st(3)
    pathCurveCurvature_0043c5ad:
        FLD dword ptr [eax + 0x30]
    pathCurveCurvature_0043c5b0:
        FMUL st(0), st(2)
    pathCurveCurvature_0043c5b2:
        FMUL st(0), st(4)
    pathCurveCurvature_0043c5b4:
        FLD dword ptr [eax + 0x34]
    pathCurveCurvature_0043c5b7:
        FMULP st(3), st(0)
    pathCurveCurvature_0043c5b9:
        FXCH st(2)
    pathCurveCurvature_0043c5bb:
        FMUL st(0), st(4)
    pathCurveCurvature_0043c5bd:
        FLD dword ptr [eax + 0x20]
    pathCurveCurvature_0043c5c0:
        FMUL st(0), st(4)
    pathCurveCurvature_0043c5c2:
        FADDP st(2), st(0)
    pathCurveCurvature_0043c5c4:
        FLD dword ptr [eax + 0x24]
    pathCurveCurvature_0043c5c7:
        FMUL st(0), st(4)
    pathCurveCurvature_0043c5c9:
        FADDP st(3), st(0)
    pathCurveCurvature_0043c5cb:
        FLD dword ptr [eax + 0x28]
    pathCurveCurvature_0043c5ce:
        FMULP st(4), st(0)
    pathCurveCurvature_0043c5d0:
        FADDP st(3), st(0)
    pathCurveCurvature_0043c5d2:
        FMUL st(0), st(3)
    pathCurveCurvature_0043c5d4:
        FXCH st(1)
    pathCurveCurvature_0043c5d6:
        FMUL st(0), st(3)
    pathCurveCurvature_0043c5d8:
        FXCH st(3)
    pathCurveCurvature_0043c5da:
        FMULP st(2), st(0)
    pathCurveCurvature_0043c5dc:
        FADD dword ptr [eax + 0x14]
    pathCurveCurvature_0043c5df:
        FXCH st(2)
    pathCurveCurvature_0043c5e1:
        FADD dword ptr [eax + 0x18]
    pathCurveCurvature_0043c5e4:
        FXCH st(1)
    pathCurveCurvature_0043c5e6:
        FADD dword ptr [eax + 0x1c]
    pathCurveCurvature_0043c5e9:
        FXCH st(2)
    pathCurveCurvature_0043c5eb:
        FSTP dword ptr [esp + 0xc]
    pathCurveCurvature_0043c5ef:
        FSTP dword ptr [esp + 0x10]
    pathCurveCurvature_0043c5f3:
        FSTP dword ptr [esp + 0x14]
    pathCurveCurvature_0043c5f7:
        MOV dword ptr [esp + 0x10], edx
    pathCurveCurvature_0043c5fb:
        MOV dword ptr [esp + 4], edx
    pathCurveCurvature_0043c5ff:
        FLD dword ptr [esp + 0xc]
    pathCurveCurvature_0043c603:
        FLD st(0)
    pathCurveCurvature_0043c605:
        FMUL st(0), st(0)
    pathCurveCurvature_0043c607:
        FLD dword ptr [esp + 0x10]
    pathCurveCurvature_0043c60b:
        FLD st(0)
    pathCurveCurvature_0043c60d:
        FMUL st(0), st(0)
    pathCurveCurvature_0043c60f:
        FLD dword ptr [esp + 0x14]
    pathCurveCurvature_0043c613:
        FXCH st(1)
    pathCurveCurvature_0043c615:
        FADDP st(3), st(0)
    pathCurveCurvature_0043c617:
        FLD st(0)
    pathCurveCurvature_0043c619:
        FMUL st(0), st(0)
    pathCurveCurvature_0043c61b:
        FADDP st(3), st(0)
    pathCurveCurvature_0043c61d:
        FLD st(1)
    pathCurveCurvature_0043c61f:
        FLD dword ptr [esp + 4]
    pathCurveCurvature_0043c623:
        FLD st(2)
    pathCurveCurvature_0043c625:
        FMUL st(0), st(1)
    pathCurveCurvature_0043c627:
        FLD dword ptr [esp + 8]
    pathCurveCurvature_0043c62b:
        FMUL st(3), st(0)
    pathCurveCurvature_0043c62d:
        FXCH st(1)
    pathCurveCurvature_0043c62f:
        FSUBP st(3), st(0)
    pathCurveCurvature_0043c631:
        FLD dword ptr [esp]
    pathCurveCurvature_0043c634:
        FMUL st(4), st(0)
    pathCurveCurvature_0043c636:
        FXCH st(1)
    pathCurveCurvature_0043c638:
        FMUL st(0), st(7)
    pathCurveCurvature_0043c63a:
        FSUBP st(4), st(0)
    pathCurveCurvature_0043c63c:
        FXCH st(1)
    pathCurveCurvature_0043c63e:
        FMULP st(6), st(0)
    pathCurveCurvature_0043c640:
        FMULP st(3), st(0)
    pathCurveCurvature_0043c642:
        FXCH st(2)
    pathCurveCurvature_0043c644:
        FSUBP st(4), st(0)
    pathCurveCurvature_0043c646:
        FXCH st(1)
    pathCurveCurvature_0043c648:
        FMUL st(0), st(0)
    pathCurveCurvature_0043c64a:
        FXCH st(1)
    pathCurveCurvature_0043c64c:
        FMUL st(0), st(0)
    pathCurveCurvature_0043c64e:
        FADDP st(1), st(0)
    pathCurveCurvature_0043c650:
        FXCH st(2)
    pathCurveCurvature_0043c652:
        FMUL st(0), st(0)
    pathCurveCurvature_0043c654:
        FADDP st(2), st(0)
    pathCurveCurvature_0043c656:
        FXCH st(1)
    pathCurveCurvature_0043c658:
        FSQRT
    pathCurveCurvature_0043c65a:
        FLD st(1)
    pathCurveCurvature_0043c65c:
        FSQRT
    pathCurveCurvature_0043c65e:
        FMULP st(2), st(0)
    pathCurveCurvature_0043c660:
        FDIVRP st(1), st(0)
    pathCurveCurvature_0043c662:
        ADD esp, 0x18
    pathCurveCurvature_0043c665:
        RET 4
    }
}
__declspec(naked) void __fastcall pathCurveSplit(NativeScorePathSegment*, void*, float, NativeScorePathSegment**, NativeScorePathSegment**) { //0043c668
    __asm {
    pathCurveSplit_0043c668:
        MOV eax, dword ptr [esp + 8]
    pathCurveSplit_0043c66c:
        MOV ecx, dword ptr [esp + 0xc]
    pathCurveSplit_0043c670:
        XOR edx, edx
    pathCurveSplit_0043c672:
        MOV dword ptr [eax], edx
    pathCurveSplit_0043c674:
        MOV dword ptr [ecx], edx
    pathCurveSplit_0043c676:
        RET 0xc
    }
}
__declspec(naked) std::int32_t __fastcall pathCurveCompare(const void*, const void*) { //0043c67c
    __asm {
    pathCurveCompare_0043c67c:
        FLD dword ptr [ecx + 4]
    pathCurveCompare_0043c67f:
        FSUB dword ptr [edx + 4]
    pathCurveCompare_0043c682:
        FLD dword ptr [pathRegistryLiteral_008f9c88]
    pathCurveCompare_0043c688:
        FCOM st(1)
    pathCurveCompare_0043c68a:
        FNSTSW ax
    pathCurveCompare_0043c68c:
        SAHF
    pathCurveCompare_0043c68d:
        JB pathCurveCompare_0043c69f
    pathCurveCompare_0043c68f:
        FCOMPP
    pathCurveCompare_0043c691:
        FNSTSW ax
    pathCurveCompare_0043c693:
        SAHF
    pathCurveCompare_0043c694:
        JBE pathCurveCompare_0043c69c
    pathCurveCompare_0043c696:
        MOV eax, 0xffffffff
    pathCurveCompare_0043c69b:
        RET
    pathCurveCompare_0043c69c:
        XOR eax, eax
    pathCurveCompare_0043c69e:
        RET
    pathCurveCompare_0043c69f:
        FSTP st(1)
    pathCurveCompare_0043c6a1:
        FSTP st(0)
    pathCurveCompare_0043c6a3:
        MOV eax, 1
    pathCurveCompare_0043c6a8:
        RET
    }
}
__declspec(naked) void __fastcall pathCurveDrawBody(NativeScorePathSegment*, PathKernelLifetime*) { //0043d7d4
    __asm {
    pathCurveDrawBody_0043d7d4:
        PUSH ebp
    pathCurveDrawBody_0043d7d5:
        MOV ebp, esp
    pathCurveDrawBody_0043d7d7:
    pathCurveDrawBody_0043d7d9:
    pathCurveDrawBody_0043d7de:
    pathCurveDrawBody_0043d7e4:
    pathCurveDrawBody_0043d7e5:
    pathCurveDrawBody_0043d7ec:
        SUB esp, 180
        MOV dword ptr [ebp - 4], 0xffffffff
        MOV dword ptr [ebp - 180], edx
    pathCurveDrawBody_0043d7f2:
        MOV dword ptr [ebp - 0x10], esp
    pathCurveDrawBody_0043d7f5:
        MOV dword ptr [ebp - 0x38], edi
    pathCurveDrawBody_0043d7f8:
        MOV dword ptr [ebp - 0x34], esi
    pathCurveDrawBody_0043d7fb:
        MOV dword ptr [ebp - 0x30], ebx
    pathCurveDrawBody_0043d7fe:
        MOV edx, dword ptr [ecx + 8]
    pathCurveDrawBody_0043d801:
        MOV dword ptr [ebp - 0x18], ecx
    pathCurveDrawBody_0043d804:
        FLD dword ptr [edx]
    pathCurveDrawBody_0043d806:
        FCOMP dword ptr [pathRegistryLiteral_008f9ccc]
    pathCurveDrawBody_0043d80c:
        FNSTSW ax
    pathCurveDrawBody_0043d80e:
        SAHF
    pathCurveDrawBody_0043d80f:
        JAE pathCurveDrawBody_0043d81f
    pathCurveDrawBody_0043d811:
    pathCurveDrawBody_0043d814:
    pathCurveDrawBody_0043d81b:
        MOV esp, ebp
    pathCurveDrawBody_0043d81d:
        POP ebp
    pathCurveDrawBody_0043d81e:
        RET
    pathCurveDrawBody_0043d81f:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathCurveDrawBody_0043d825:
        MOV eax, 0
    pathCurveDrawBody_0043d82a:
        MOV dword ptr [ebp - 0x58], eax
    pathCurveDrawBody_0043d82d:
        MOV dword ptr [ebp - 0x5c], eax
    pathCurveDrawBody_0043d830:
        MOV dword ptr [ebp - 0x60], eax
    pathCurveDrawBody_0043d833:
        MOV dword ptr [ebp - 0x54], edx
    pathCurveDrawBody_0043d836:
        MOV dword ptr [ebp - 4], 0
    pathCurveDrawBody_0043d83d:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathCurveDrawBody_0043d843:
        MOV eax, 0
    pathCurveDrawBody_0043d848:
        MOV dword ptr [ebp - 0x74], eax
    pathCurveDrawBody_0043d84b:
        MOV dword ptr [ebp - 0x78], eax
    pathCurveDrawBody_0043d84e:
        MOV dword ptr [ebp - 0x7c], eax
    pathCurveDrawBody_0043d851:
        MOV dword ptr [ebp - 0x70], edx
    pathCurveDrawBody_0043d854:
        MOV dword ptr [ebp - 4], 1
    pathCurveDrawBody_0043d85b:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathCurveDrawBody_0043d861:
        MOV eax, 0
    pathCurveDrawBody_0043d866:
        MOV dword ptr [ebp - 0x84], eax
    pathCurveDrawBody_0043d86c:
        MOV dword ptr [ebp - 0x88], eax
    pathCurveDrawBody_0043d872:
        MOV dword ptr [ebp - 0x8c], eax
    pathCurveDrawBody_0043d878:
        MOV dword ptr [ebp - 0x80], edx
    pathCurveDrawBody_0043d87b:
        MOV dword ptr [ebp - 4], 2
    pathCurveDrawBody_0043d882:
        MOV eax, ecx
    pathCurveDrawBody_0043d884:
        MOV edx, dword ptr [eax + 8]
    pathCurveDrawBody_0043d887:
        FLD qword ptr [pathRegistryLiteral_008f9c20]
    pathCurveDrawBody_0043d88d:
        FADD dword ptr [edx]
    pathCurveDrawBody_0043d88f:
        FNSTCW word ptr [ebp - 0x50]
    pathCurveDrawBody_0043d892:
        MOVZX eax, word ptr [ebp - 0x50]
    pathCurveDrawBody_0043d896:
        OR eax, 0xc00
    pathCurveDrawBody_0043d89b:
        MOV dword ptr [ebp - 0x48], eax
    pathCurveDrawBody_0043d89e:
        FLDCW word ptr [ebp - 0x48]
    pathCurveDrawBody_0043d8a1:
        FISTP dword ptr [ebp - 0x40]
    pathCurveDrawBody_0043d8a4:
        FLDCW word ptr [ebp - 0x50]
    pathCurveDrawBody_0043d8a7:
        MOV ebx, dword ptr [ebp - 0x40]
    pathCurveDrawBody_0043d8aa:
        TEST ebx, ebx
    pathCurveDrawBody_0043d8ac:
        JLE pathCurveDrawBody_0043e552
    pathCurveDrawBody_0043d8b2:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043d8b5:
        LEA eax, [ebx + edx]
    pathCurveDrawBody_0043d8b8:
        CMP eax, dword ptr [ebp - 0x60]
    pathCurveDrawBody_0043d8bb:
        JLE pathCurveDrawBody_0043d906
    pathCurveDrawBody_0043d8bd:
        MOV esi, dword ptr [ebp - 0x54]
    pathCurveDrawBody_0043d8c0:
        ADD edx, edx
    pathCurveDrawBody_0043d8c2:
        ADD edx, edx
    pathCurveDrawBody_0043d8c4:
        LEA eax, [edx + edx]
    pathCurveDrawBody_0043d8c7:
        ADD eax, edx
    pathCurveDrawBody_0043d8c9:
        ADD ebx, ebx
    pathCurveDrawBody_0043d8cb:
        ADD ebx, ebx
    pathCurveDrawBody_0043d8cd:
        LEA edx, [ebx + ebx]
    pathCurveDrawBody_0043d8d0:
        ADD edx, ebx
    pathCurveDrawBody_0043d8d2:
        ADD eax, edx
    pathCurveDrawBody_0043d8d4:
        MOV ebx, dword ptr [esi]
    pathCurveDrawBody_0043d8d6:
        MOV ecx, esi
    pathCurveDrawBody_0043d8d8:
        PUSH eax
    pathCurveDrawBody_0043d8d9:
        PUSH dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043d8dc:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [ebx + 0x20]
    pathCurveDrawBody_0043d8df:
        MOV ebx, eax
    pathCurveDrawBody_0043d8e1:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043d8e3:
        MOV ecx, esi
    pathCurveDrawBody_0043d8e5:
        PUSH ebx
    pathCurveDrawBody_0043d8e6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043d8e9:
        MOV edx, eax
    pathCurveDrawBody_0043d8eb:
        TEST ebx, ebx
    pathCurveDrawBody_0043d8ed:
        JE pathCurveDrawBody_0043e54a
    pathCurveDrawBody_0043d8f3:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043d8f8:
        MUL edx
    pathCurveDrawBody_0043d8fa:
        SHR edx, 3
    pathCurveDrawBody_0043d8fd:
        MOV dword ptr [ebp - 0x60], edx
    pathCurveDrawBody_0043d900:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043d903:
        MOV dword ptr [ebp - 0x58], ebx
    pathCurveDrawBody_0043d906:
        TEST edx, edx
    pathCurveDrawBody_0043d908:
        JLE pathCurveDrawBody_0043d95e
    pathCurveDrawBody_0043d90a:
        MOV ebx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043d90d:
        LEA eax, [edx + ebx]
    pathCurveDrawBody_0043d910:
        CMP eax, dword ptr [ebp - 0x7c]
    pathCurveDrawBody_0043d913:
        JLE pathCurveDrawBody_0043d95e
    pathCurveDrawBody_0043d915:
        MOV esi, dword ptr [ebp - 0x70]
    pathCurveDrawBody_0043d918:
        ADD ebx, ebx
    pathCurveDrawBody_0043d91a:
        ADD ebx, ebx
    pathCurveDrawBody_0043d91c:
        LEA eax, [ebx + ebx]
    pathCurveDrawBody_0043d91f:
        ADD eax, ebx
    pathCurveDrawBody_0043d921:
        ADD edx, edx
    pathCurveDrawBody_0043d923:
        ADD edx, edx
    pathCurveDrawBody_0043d925:
        LEA ebx, [edx + edx]
    pathCurveDrawBody_0043d928:
        ADD ebx, edx
    pathCurveDrawBody_0043d92a:
        ADD eax, ebx
    pathCurveDrawBody_0043d92c:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043d92e:
        MOV ecx, esi
    pathCurveDrawBody_0043d930:
        PUSH eax
    pathCurveDrawBody_0043d931:
        PUSH dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043d934:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043d937:
        MOV ebx, eax
    pathCurveDrawBody_0043d939:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043d93b:
        MOV ecx, esi
    pathCurveDrawBody_0043d93d:
        PUSH ebx
    pathCurveDrawBody_0043d93e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043d941:
        MOV edx, eax
    pathCurveDrawBody_0043d943:
        TEST ebx, ebx
    pathCurveDrawBody_0043d945:
        JE pathCurveDrawBody_0043e542
    pathCurveDrawBody_0043d94b:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043d950:
        MUL edx
    pathCurveDrawBody_0043d952:
        SHR edx, 3
    pathCurveDrawBody_0043d955:
        MOV dword ptr [ebp - 0x7c], edx
    pathCurveDrawBody_0043d958:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043d95b:
        MOV dword ptr [ebp - 0x74], ebx
    pathCurveDrawBody_0043d95e:
        TEST edx, edx
    pathCurveDrawBody_0043d960:
        JLE pathCurveDrawBody_0043d9c5
    pathCurveDrawBody_0043d962:
        MOV ebx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043d968:
        LEA eax, [edx + ebx]
    pathCurveDrawBody_0043d96b:
        CMP eax, dword ptr [ebp - 0x8c]
    pathCurveDrawBody_0043d971:
        JLE pathCurveDrawBody_0043d9c5
    pathCurveDrawBody_0043d973:
        MOV esi, dword ptr [ebp - 0x80]
    pathCurveDrawBody_0043d976:
        ADD ebx, ebx
    pathCurveDrawBody_0043d978:
        ADD ebx, ebx
    pathCurveDrawBody_0043d97a:
        LEA eax, [ebx + ebx]
    pathCurveDrawBody_0043d97d:
        ADD eax, ebx
    pathCurveDrawBody_0043d97f:
        ADD edx, edx
    pathCurveDrawBody_0043d981:
        ADD edx, edx
    pathCurveDrawBody_0043d983:
        LEA ebx, [edx + edx]
    pathCurveDrawBody_0043d986:
        ADD ebx, edx
    pathCurveDrawBody_0043d988:
        ADD eax, ebx
    pathCurveDrawBody_0043d98a:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043d98c:
        MOV ecx, esi
    pathCurveDrawBody_0043d98e:
        PUSH eax
    pathCurveDrawBody_0043d98f:
        PUSH dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043d995:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043d998:
        MOV ebx, eax
    pathCurveDrawBody_0043d99a:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043d99c:
        MOV ecx, esi
    pathCurveDrawBody_0043d99e:
        PUSH ebx
    pathCurveDrawBody_0043d99f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043d9a2:
        MOV edx, eax
    pathCurveDrawBody_0043d9a4:
        TEST ebx, ebx
    pathCurveDrawBody_0043d9a6:
        JE pathCurveDrawBody_0043e53a
    pathCurveDrawBody_0043d9ac:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043d9b1:
        MUL edx
    pathCurveDrawBody_0043d9b3:
        SHR edx, 3
    pathCurveDrawBody_0043d9b6:
        MOV dword ptr [ebp - 0x8c], edx
    pathCurveDrawBody_0043d9bc:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043d9bf:
        MOV dword ptr [ebp - 0x84], ebx
    pathCurveDrawBody_0043d9c5:
        MOV ecx, 0xc8
    pathCurveDrawBody_0043d9ca:
        XOR ebx, ebx
    pathCurveDrawBody_0043d9cc:
        MOV eax, 0xff
    pathCurveDrawBody_0043d9d1:
        MOV byte ptr [ebp - 0x90], cl
    pathCurveDrawBody_0043d9d7:
        MOV esi, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043d9da:
        MOV byte ptr [ebp - 0x8f], cl
    pathCurveDrawBody_0043d9e0:
        MOV byte ptr [ebp - 0x8e], bl
    pathCurveDrawBody_0043d9e6:
        MOV byte ptr [ebp - 0x8d], al
    pathCurveDrawBody_0043d9ec:
        MOV byte ptr [ebp - 0x94], bl
    pathCurveDrawBody_0043d9f2:
        MOV byte ptr [ebp - 0x93], cl
    pathCurveDrawBody_0043d9f8:
        MOV byte ptr [ebp - 0x92], bl
    pathCurveDrawBody_0043d9fe:
        MOV byte ptr [ebp - 0x91], al
    pathCurveDrawBody_0043da04:
        MOV byte ptr [ebp - 0x98], cl
    pathCurveDrawBody_0043da0a:
        MOV byte ptr [ebp - 0x97], bl
    pathCurveDrawBody_0043da10:
        MOV ecx, 0x32
    pathCurveDrawBody_0043da15:
        MOV byte ptr [ebp - 0x96], bl
    pathCurveDrawBody_0043da1b:
        MOV byte ptr [ebp - 0x95], al
    pathCurveDrawBody_0043da21:
        MOV byte ptr [ebp - 0x9c], cl
    pathCurveDrawBody_0043da27:
        MOV byte ptr [ebp - 0x9b], cl
    pathCurveDrawBody_0043da2d:
        MOV byte ptr [ebp - 0x9a], bl
    pathCurveDrawBody_0043da33:
        MOV byte ptr [ebp - 0x99], al
    pathCurveDrawBody_0043da39:
        MOV byte ptr [ebp - 0xa0], bl
    pathCurveDrawBody_0043da3f:
        MOV byte ptr [ebp - 0x9f], cl
    pathCurveDrawBody_0043da45:
        MOV byte ptr [ebp - 0x9e], bl
    pathCurveDrawBody_0043da4b:
        MOV byte ptr [ebp - 0x9d], al
    pathCurveDrawBody_0043da51:
        MOV byte ptr [ebp - 0xa4], cl
    pathCurveDrawBody_0043da57:
        MOV ecx, dword ptr [esi + 8]
    pathCurveDrawBody_0043da5a:
        MOV byte ptr [ebp - 0xa3], bl
    pathCurveDrawBody_0043da60:
        MOV byte ptr [ebp - 0xa2], bl
    pathCurveDrawBody_0043da66:
        MOV byte ptr [ebp - 0xa1], al
    pathCurveDrawBody_0043da6c:
        XOR ebx, ebx
    pathCurveDrawBody_0043da6e:
        FLD dword ptr [pathRegistryLiteral_008f9cd0]
    pathCurveDrawBody_0043da74:
        FSTP dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043da77:
        FLD dword ptr [pathRegistryLiteral_008f9cd0]
    pathCurveDrawBody_0043da7d:
        FSTP dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043da80:
        FLD dword ptr [ecx + 0x2c]
    pathCurveDrawBody_0043da83:
        FLD dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043da86:
        FMUL st(1), st(0)
    pathCurveDrawBody_0043da88:
        FLD dword ptr [ecx + 0x30]
    pathCurveDrawBody_0043da8b:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043da8d:
        FLD dword ptr [ecx + 0x34]
    pathCurveDrawBody_0043da90:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043da92:
        FXCH st(3)
    pathCurveDrawBody_0043da94:
        FADD dword ptr [ecx + 0x20]
    pathCurveDrawBody_0043da97:
        FXCH st(1)
    pathCurveDrawBody_0043da99:
        FADD dword ptr [ecx + 0x24]
    pathCurveDrawBody_0043da9c:
        FXCH st(1)
    pathCurveDrawBody_0043da9e:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043daa0:
        FXCH st(1)
    pathCurveDrawBody_0043daa2:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043daa4:
        FXCH st(3)
    pathCurveDrawBody_0043daa6:
        FADD dword ptr [ecx + 0x28]
    pathCurveDrawBody_0043daa9:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043daab:
        FXCH st(1)
    pathCurveDrawBody_0043daad:
        FADD dword ptr [ecx + 0x14]
    pathCurveDrawBody_0043dab0:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043dab2:
        FXCH st(3)
    pathCurveDrawBody_0043dab4:
        FADD dword ptr [ecx + 0x18]
    pathCurveDrawBody_0043dab7:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043dab9:
        FXCH st(1)
    pathCurveDrawBody_0043dabb:
        FADD dword ptr [ecx + 0x1c]
    pathCurveDrawBody_0043dabe:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043dac0:
        FXCH st(3)
    pathCurveDrawBody_0043dac2:
        FADD dword ptr [ecx + 8]
    pathCurveDrawBody_0043dac5:
        FXCH st(1)
    pathCurveDrawBody_0043dac7:
        FADD dword ptr [ecx + 0xc]
    pathCurveDrawBody_0043daca:
        FXCH st(3)
    pathCurveDrawBody_0043dacc:
        FADD dword ptr [ecx + 0x10]
    pathCurveDrawBody_0043dacf:
        FXCH st(1)
    pathCurveDrawBody_0043dad1:
        FSTP dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043dad4:
        FXCH st(2)
    pathCurveDrawBody_0043dad6:
        FST dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dad9:
        FXCH st(2)
    pathCurveDrawBody_0043dadb:
        FSTP dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043dade:
        FLD dword ptr [ecx + 0x2c]
    pathCurveDrawBody_0043dae1:
        FMUL dword ptr [pathRegistryLiteral_008f9cd4]
    pathCurveDrawBody_0043dae7:
        FLD dword ptr [ecx + 0x30]
    pathCurveDrawBody_0043daea:
        FXCH st(1)
    pathCurveDrawBody_0043daec:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043daee:
        FXCH st(1)
    pathCurveDrawBody_0043daf0:
        FMUL dword ptr [pathRegistryLiteral_008f9cd4]
    pathCurveDrawBody_0043daf6:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043daf8:
        FLD dword ptr [ecx + 0x34]
    pathCurveDrawBody_0043dafb:
        FMUL dword ptr [pathRegistryLiteral_008f9cd4]
    pathCurveDrawBody_0043db01:
        FMUL st(0), st(3)
    pathCurveDrawBody_0043db03:
        FLD dword ptr [ecx + 0x20]
    pathCurveDrawBody_0043db06:
        FMUL dword ptr [pathRegistryLiteral_008f9cd8]
    pathCurveDrawBody_0043db0c:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043db0e:
        FXCH st(2)
    pathCurveDrawBody_0043db10:
        FMUL st(0), st(3)
    pathCurveDrawBody_0043db12:
        FLD dword ptr [ecx + 0x24]
    pathCurveDrawBody_0043db15:
        FMUL dword ptr [pathRegistryLiteral_008f9cd8]
    pathCurveDrawBody_0043db1b:
        FLD dword ptr [ecx + 0x28]
    pathCurveDrawBody_0043db1e:
        FXCH st(1)
    pathCurveDrawBody_0043db20:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043db22:
        FXCH st(2)
    pathCurveDrawBody_0043db24:
        FMUL st(0), st(4)
    pathCurveDrawBody_0043db26:
        FXCH st(2)
    pathCurveDrawBody_0043db28:
        FMUL dword ptr [pathRegistryLiteral_008f9cd8]
    pathCurveDrawBody_0043db2e:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043db30:
        FXCH st(3)
    pathCurveDrawBody_0043db32:
        FMULP st(2), st(0)
    pathCurveDrawBody_0043db34:
        FXCH st(2)
    pathCurveDrawBody_0043db36:
        FADD dword ptr [ecx + 0x14]
    pathCurveDrawBody_0043db39:
        FXCH st(2)
    pathCurveDrawBody_0043db3b:
        FADD dword ptr [ecx + 0x18]
    pathCurveDrawBody_0043db3e:
        FXCH st(1)
    pathCurveDrawBody_0043db40:
        FADD dword ptr [ecx + 0x1c]
    pathCurveDrawBody_0043db43:
        FLD st(0)
    pathCurveDrawBody_0043db45:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043db48:
        FMUL st(3), st(0)
    pathCurveDrawBody_0043db4a:
        FXCH st(1)
    pathCurveDrawBody_0043db4c:
        FSUBR st(0), st(3)
    pathCurveDrawBody_0043db4e:
        FLD st(1)
    pathCurveDrawBody_0043db50:
        FMUL st(0), st(5)
    pathCurveDrawBody_0043db52:
        FXCH st(2)
    pathCurveDrawBody_0043db54:
        FMUL st(3), st(0)
    pathCurveDrawBody_0043db56:
        FXCH st(3)
    pathCurveDrawBody_0043db58:
        FADDP st(2), st(0)
    pathCurveDrawBody_0043db5a:
        FXCH st(3)
    pathCurveDrawBody_0043db5c:
        FSUBP st(4), st(0)
    pathCurveDrawBody_0043db5e:
        FLD st(2)
    pathCurveDrawBody_0043db60:
        FXCH st(1)
    pathCurveDrawBody_0043db62:
        FST dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043db65:
        FXCH st(1)
    pathCurveDrawBody_0043db67:
        FMUL st(0), st(0)
    pathCurveDrawBody_0043db69:
        FXCH st(4)
    pathCurveDrawBody_0043db6b:
        FST dword ptr [ebp - 0x14]
    pathCurveDrawBody_0043db6e:
        FXCH st(1)
    pathCurveDrawBody_0043db70:
        FMUL st(0), st(0)
    pathCurveDrawBody_0043db72:
        FADDP st(4), st(0)
    pathCurveDrawBody_0043db74:
        FMUL st(0), st(0)
    pathCurveDrawBody_0043db76:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043db78:
        FXCH st(2)
    pathCurveDrawBody_0043db7a:
        FSQRT
    pathCurveDrawBody_0043db7c:
        FCOM st(2)
    pathCurveDrawBody_0043db7e:
        FXCH st(2)
    pathCurveDrawBody_0043db80:
        FSTP st(0)
    pathCurveDrawBody_0043db82:
        FNSTSW ax
    pathCurveDrawBody_0043db84:
        SAHF
    pathCurveDrawBody_0043db85:
        JE pathCurveDrawBody_0043e528
    pathCurveDrawBody_0043db8b:
        FDIV st(0), st(1)
    pathCurveDrawBody_0043db8d:
        FSTP dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043db90:
        FLD dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043db93:
        FDIV st(0), st(1)
    pathCurveDrawBody_0043db95:
        FSTP dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043db98:
        FLD dword ptr [ebp - 0x14]
    pathCurveDrawBody_0043db9b:
        FDIVRP st(1), st(0)
    pathCurveDrawBody_0043db9d:
        FSTP dword ptr [ebp - 0x14]
    pathCurveDrawBody_0043dba0:
        FLD dword ptr [pathRegistryLiteral_008f9cdc]
    pathCurveDrawBody_0043dba6:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043dba8:
        LEA edi, [edx + 1]
    pathCurveDrawBody_0043dbab:
        FSTP dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dbae:
        MOV eax, dword ptr [ebp - 0x60]
    pathCurveDrawBody_0043dbb1:
        CMP edi, eax
    pathCurveDrawBody_0043dbb3:
        JG pathCurveDrawBody_0043dbde
    pathCurveDrawBody_0043dbb5:
        ADD edx, edx
    pathCurveDrawBody_0043dbb7:
        ADD edx, edx
    pathCurveDrawBody_0043dbb9:
        LEA esi, [edx + edx]
    pathCurveDrawBody_0043dbbc:
        ADD esi, edx
    pathCurveDrawBody_0043dbbe:
        ADD esi, dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043dbc1:
        MOV edx, dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043dbc4:
        MOV eax, dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dbc7:
        MOV ecx, dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043dbca:
        MOV dword ptr [esi], edx
    pathCurveDrawBody_0043dbcc:
        MOV dword ptr [esi + 4], eax
    pathCurveDrawBody_0043dbcf:
        MOV dword ptr [esi + 8], ecx
    pathCurveDrawBody_0043dbd2:
        MOV edi, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043dbd5:
        INC edi
    pathCurveDrawBody_0043dbd6:
        MOV dword ptr [ebp - 0x5c], edi
    pathCurveDrawBody_0043dbd9:
        JMP pathCurveDrawBody_0043dc5c
    pathCurveDrawBody_0043dbde:
        JLE pathCurveDrawBody_0043dbfb
    pathCurveDrawBody_0043dbe0:
        ADD edi, 7
    pathCurveDrawBody_0043dbe3:
        MOV eax, 0x80000001
    pathCurveDrawBody_0043dbe8:
        IMUL edi
    pathCurveDrawBody_0043dbea:
        ADD edx, edi
    pathCurveDrawBody_0043dbec:
        SAR edx, 2
    pathCurveDrawBody_0043dbef:
        SAR edi, 0x1f
    pathCurveDrawBody_0043dbf2:
        SUB edx, edi
    pathCurveDrawBody_0043dbf4:
        ADD edx, edx
    pathCurveDrawBody_0043dbf6:
        ADD edx, edx
    pathCurveDrawBody_0043dbf8:
        LEA edi, [edx + edx]
    pathCurveDrawBody_0043dbfb:
        MOV esi, dword ptr [ebp - 0x54]
    pathCurveDrawBody_0043dbfe:
        ADD edi, edi
    pathCurveDrawBody_0043dc00:
        ADD edi, edi
    pathCurveDrawBody_0043dc02:
        LEA eax, [edi + edi]
    pathCurveDrawBody_0043dc05:
        ADD eax, edi
    pathCurveDrawBody_0043dc07:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043dc09:
        PUSH eax
    pathCurveDrawBody_0043dc0a:
        MOV ecx, esi
    pathCurveDrawBody_0043dc0c:
        PUSH dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043dc0f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043dc12:
        MOV edi, eax
    pathCurveDrawBody_0043dc14:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043dc16:
        MOV ecx, esi
    pathCurveDrawBody_0043dc18:
        PUSH edi
    pathCurveDrawBody_0043dc19:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043dc1c:
        MOV edx, eax
    pathCurveDrawBody_0043dc1e:
        TEST edi, edi
    pathCurveDrawBody_0043dc20:
        JE pathCurveDrawBody_0043e504
    pathCurveDrawBody_0043dc26:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043dc2b:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043dc2e:
        MUL edx
    pathCurveDrawBody_0043dc30:
        SHR edx, 3
    pathCurveDrawBody_0043dc33:
        MOV dword ptr [ebp - 0x60], edx
    pathCurveDrawBody_0043dc36:
        MOV dword ptr [ebp - 0x58], edi
    pathCurveDrawBody_0043dc39:
        ADD ecx, ecx
    pathCurveDrawBody_0043dc3b:
        ADD ecx, ecx
    pathCurveDrawBody_0043dc3d:
        LEA edx, [ecx + ecx]
    pathCurveDrawBody_0043dc40:
        ADD edx, ecx
    pathCurveDrawBody_0043dc42:
        ADD edi, edx
    pathCurveDrawBody_0043dc44:
        MOV ecx, dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043dc47:
        MOV dword ptr [edi], ecx
    pathCurveDrawBody_0043dc49:
        MOV esi, dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dc4c:
        MOV edx, dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043dc4f:
        MOV dword ptr [edi + 4], esi
    pathCurveDrawBody_0043dc52:
        MOV dword ptr [edi + 8], edx
    pathCurveDrawBody_0043dc55:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043dc58:
        INC ecx
    pathCurveDrawBody_0043dc59:
        MOV dword ptr [ebp - 0x5c], ecx
    pathCurveDrawBody_0043dc5c:
        MOV eax, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043dc5f:
        CMP ebx, dword ptr [eax + 0x14]
    pathCurveDrawBody_0043dc62:
        JL pathCurveDrawBody_0043e26e
    pathCurveDrawBody_0043dc68:
        MOV edx, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043dc6b:
        MOV ecx, dword ptr [edx + 8]
    pathCurveDrawBody_0043dc6e:
        INC ebx
    pathCurveDrawBody_0043dc6f:
        FLD dword ptr [pathRegistryLiteral_008f9ccc]
    pathCurveDrawBody_0043dc75:
        FLD dword ptr [ecx]
    pathCurveDrawBody_0043dc77:
        FDIVR st(0), st(1)
    pathCurveDrawBody_0043dc79:
        FLD dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043dc7c:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043dc7e:
        FCOM st(1)
    pathCurveDrawBody_0043dc80:
        FXCH st(1)
    pathCurveDrawBody_0043dc82:
        FSTP st(0)
    pathCurveDrawBody_0043dc84:
        FNSTSW ax
    pathCurveDrawBody_0043dc86:
        SAHF
    pathCurveDrawBody_0043dc87:
        FSTP dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043dc8a:
        JAE pathCurveDrawBody_0043dc9d
    pathCurveDrawBody_0043dc8c:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043dc8f:
        FLD dword ptr [pathRegistryLiteral_008f9cd0]
    pathCurveDrawBody_0043dc95:
        FSTP dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043dc98:
        JMP pathCurveDrawBody_0043da80
    pathCurveDrawBody_0043dc9d:
        MOV eax, edx
    pathCurveDrawBody_0043dc9f:
        MOV edi, dword ptr [eax + 0x14]
    pathCurveDrawBody_0043dca2:
        TEST edi, edi
    pathCurveDrawBody_0043dca4:
        JE pathCurveDrawBody_0043e08c
    pathCurveDrawBody_0043dcaa:
        FLD dword ptr [ecx + 0x2c]
    pathCurveDrawBody_0043dcad:
        FLD dword ptr [ecx + 0x30]
    pathCurveDrawBody_0043dcb0:
        FLD dword ptr [ecx + 0x34]
    pathCurveDrawBody_0043dcb3:
        FXCH st(2)
    pathCurveDrawBody_0043dcb5:
        FADD dword ptr [ecx + 0x20]
    pathCurveDrawBody_0043dcb8:
        FXCH st(1)
    pathCurveDrawBody_0043dcba:
        FADD dword ptr [ecx + 0x24]
    pathCurveDrawBody_0043dcbd:
        FXCH st(2)
    pathCurveDrawBody_0043dcbf:
        FADD dword ptr [ecx + 0x28]
    pathCurveDrawBody_0043dcc2:
        FXCH st(1)
    pathCurveDrawBody_0043dcc4:
        FADD dword ptr [ecx + 0x14]
    pathCurveDrawBody_0043dcc7:
        FXCH st(2)
    pathCurveDrawBody_0043dcc9:
        FADD dword ptr [ecx + 0x18]
    pathCurveDrawBody_0043dccc:
        FXCH st(1)
    pathCurveDrawBody_0043dcce:
        FADD dword ptr [ecx + 0x1c]
    pathCurveDrawBody_0043dcd1:
        FXCH st(2)
    pathCurveDrawBody_0043dcd3:
        FADD dword ptr [ecx + 8]
    pathCurveDrawBody_0043dcd6:
        FXCH st(1)
    pathCurveDrawBody_0043dcd8:
        FADD dword ptr [ecx + 0xc]
    pathCurveDrawBody_0043dcdb:
        FXCH st(2)
    pathCurveDrawBody_0043dcdd:
        FADD dword ptr [ecx + 0x10]
    pathCurveDrawBody_0043dce0:
        FXCH st(1)
    pathCurveDrawBody_0043dce2:
        FSTP dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043dce5:
        FXCH st(1)
    pathCurveDrawBody_0043dce7:
        FST dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dcea:
        FXCH st(1)
    pathCurveDrawBody_0043dcec:
        FSTP dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043dcef:
        FLD dword ptr [pathRegistryLiteral_008f9cd4]
    pathCurveDrawBody_0043dcf5:
        FLD dword ptr [ecx + 0x2c]
    pathCurveDrawBody_0043dcf8:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043dcfa:
        FLD dword ptr [ecx + 0x30]
    pathCurveDrawBody_0043dcfd:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043dcff:
        FLD dword ptr [ecx + 0x34]
    pathCurveDrawBody_0043dd02:
        FMULP st(3), st(0)
    pathCurveDrawBody_0043dd04:
        FLD dword ptr [pathRegistryLiteral_008f9cd8]
    pathCurveDrawBody_0043dd0a:
        FLD dword ptr [ecx + 0x20]
    pathCurveDrawBody_0043dd0d:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043dd0f:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043dd11:
        FLD dword ptr [ecx + 0x24]
    pathCurveDrawBody_0043dd14:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043dd16:
        FADDP st(2), st(0)
    pathCurveDrawBody_0043dd18:
        FLD dword ptr [ecx + 0x28]
    pathCurveDrawBody_0043dd1b:
        FMULP st(1), st(0)
    pathCurveDrawBody_0043dd1d:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043dd1f:
        FXCH st(1)
    pathCurveDrawBody_0043dd21:
        FADD dword ptr [ecx + 0x14]
    pathCurveDrawBody_0043dd24:
        FXCH st(1)
    pathCurveDrawBody_0043dd26:
        FADD dword ptr [ecx + 0x18]
    pathCurveDrawBody_0043dd29:
        FXCH st(2)
    pathCurveDrawBody_0043dd2b:
        FADD dword ptr [ecx + 0x1c]
    pathCurveDrawBody_0043dd2e:
        FLD st(0)
    pathCurveDrawBody_0043dd30:
        FLD dword ptr [pathRegistryLiteral_008f9cd0]
    pathCurveDrawBody_0043dd36:
        FMUL st(4), st(0)
    pathCurveDrawBody_0043dd38:
        FXCH st(1)
    pathCurveDrawBody_0043dd3a:
        FSUBR st(0), st(4)
    pathCurveDrawBody_0043dd3c:
        FXCH st(1)
    pathCurveDrawBody_0043dd3e:
        FST dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043dd41:
        FLD st(0)
    pathCurveDrawBody_0043dd43:
        FMUL st(0), st(4)
    pathCurveDrawBody_0043dd45:
        FXCH st(1)
    pathCurveDrawBody_0043dd47:
        FMUL st(3), st(0)
    pathCurveDrawBody_0043dd49:
        FXCH st(3)
    pathCurveDrawBody_0043dd4b:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043dd4d:
        FXCH st(4)
    pathCurveDrawBody_0043dd4f:
        FSUBP st(3), st(0)
    pathCurveDrawBody_0043dd51:
        FXCH st(3)
    pathCurveDrawBody_0043dd53:
        FST dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043dd56:
        FLD st(3)
    pathCurveDrawBody_0043dd58:
        FMUL st(0), st(0)
    pathCurveDrawBody_0043dd5a:
        FXCH st(3)
    pathCurveDrawBody_0043dd5c:
        FST dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043dd5f:
        FXCH st(1)
    pathCurveDrawBody_0043dd61:
        FMUL st(0), st(0)
    pathCurveDrawBody_0043dd63:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043dd65:
        FMUL st(0), st(0)
    pathCurveDrawBody_0043dd67:
        FADDP st(2), st(0)
    pathCurveDrawBody_0043dd69:
        FXCH st(1)
    pathCurveDrawBody_0043dd6b:
        FSQRT
    pathCurveDrawBody_0043dd6d:
        FCOM st(1)
    pathCurveDrawBody_0043dd6f:
        FXCH st(1)
    pathCurveDrawBody_0043dd71:
        FSTP st(0)
    pathCurveDrawBody_0043dd73:
        FNSTSW ax
    pathCurveDrawBody_0043dd75:
        SAHF
    pathCurveDrawBody_0043dd76:
        JE pathCurveDrawBody_0043e253
    pathCurveDrawBody_0043dd7c:
        FDIV st(1), st(0)
    pathCurveDrawBody_0043dd7e:
        FXCH st(1)
    pathCurveDrawBody_0043dd80:
        FSTP dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043dd83:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043dd86:
        FDIV st(0), st(1)
    pathCurveDrawBody_0043dd88:
        FSTP dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043dd8b:
        FLD dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043dd8e:
        FDIVRP st(1), st(0)
    pathCurveDrawBody_0043dd90:
        FSTP dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043dd93:
        FLD dword ptr [pathRegistryLiteral_008f9cdc]
    pathCurveDrawBody_0043dd99:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043dd9b:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043dd9e:
        FSTP dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dda1:
        LEA edx, [ecx + 1]
    pathCurveDrawBody_0043dda4:
        MOV eax, dword ptr [ebp - 0x60]
    pathCurveDrawBody_0043dda7:
        CMP edx, eax
    pathCurveDrawBody_0043dda9:
        JG pathCurveDrawBody_0043dde3
    pathCurveDrawBody_0043ddab:
        ADD ecx, ecx
    pathCurveDrawBody_0043ddad:
        ADD ecx, ecx
    pathCurveDrawBody_0043ddaf:
        LEA ebx, [ecx + ecx]
    pathCurveDrawBody_0043ddb2:
        ADD ebx, ecx
    pathCurveDrawBody_0043ddb4:
        ADD ebx, dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043ddb7:
        MOV eax, dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043ddba:
        MOV edx, dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043ddbd:
        MOV ecx, dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043ddc0:
        MOV dword ptr [ebx], eax
    pathCurveDrawBody_0043ddc2:
        MOV dword ptr [ebx + 4], edx
    pathCurveDrawBody_0043ddc5:
        MOV dword ptr [ebx + 8], ecx
    pathCurveDrawBody_0043ddc8:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043ddcb:
        INC edx
    pathCurveDrawBody_0043ddcc:
        MOV eax, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043ddcf:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043ddd2:
        MOV edi, dword ptr [eax + 0x14]
    pathCurveDrawBody_0043ddd5:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043ddd8:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043dddb:
        MOV dword ptr [ebp - 0x5c], edx
    pathCurveDrawBody_0043ddde:
        JMP pathCurveDrawBody_0043de6f
    pathCurveDrawBody_0043dde3:
        JLE pathCurveDrawBody_0043ddff
    pathCurveDrawBody_0043dde5:
        ADD ecx, 8
    pathCurveDrawBody_0043dde8:
        MOV eax, 0x80000001
    pathCurveDrawBody_0043dded:
        IMUL ecx
    pathCurveDrawBody_0043ddef:
        ADD edx, ecx
    pathCurveDrawBody_0043ddf1:
        SAR edx, 2
    pathCurveDrawBody_0043ddf4:
        SAR ecx, 0x1f
    pathCurveDrawBody_0043ddf7:
        SUB edx, ecx
    pathCurveDrawBody_0043ddf9:
        ADD edx, edx
    pathCurveDrawBody_0043ddfb:
        ADD edx, edx
    pathCurveDrawBody_0043ddfd:
        ADD edx, edx
    pathCurveDrawBody_0043ddff:
        MOV esi, dword ptr [ebp - 0x54]
    pathCurveDrawBody_0043de02:
        ADD edx, edx
    pathCurveDrawBody_0043de04:
        ADD edx, edx
    pathCurveDrawBody_0043de06:
        LEA eax, [edx + edx]
    pathCurveDrawBody_0043de09:
        ADD eax, edx
    pathCurveDrawBody_0043de0b:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043de0d:
        PUSH eax
    pathCurveDrawBody_0043de0e:
        MOV ecx, esi
    pathCurveDrawBody_0043de10:
        PUSH dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043de13:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043de16:
        MOV ebx, eax
    pathCurveDrawBody_0043de18:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043de1a:
        MOV ecx, esi
    pathCurveDrawBody_0043de1c:
        PUSH ebx
    pathCurveDrawBody_0043de1d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043de20:
        MOV edx, eax
    pathCurveDrawBody_0043de22:
        TEST ebx, ebx
    pathCurveDrawBody_0043de24:
        JE pathCurveDrawBody_0043e220
    pathCurveDrawBody_0043de2a:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043de2f:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043de32:
        MUL edx
    pathCurveDrawBody_0043de34:
        SHR edx, 3
    pathCurveDrawBody_0043de37:
        MOV dword ptr [ebp - 0x60], edx
    pathCurveDrawBody_0043de3a:
        MOV dword ptr [ebp - 0x58], ebx
    pathCurveDrawBody_0043de3d:
        ADD ecx, ecx
    pathCurveDrawBody_0043de3f:
        ADD ecx, ecx
    pathCurveDrawBody_0043de41:
        LEA edx, [ecx + ecx]
    pathCurveDrawBody_0043de44:
        ADD edx, ecx
    pathCurveDrawBody_0043de46:
        ADD ebx, edx
    pathCurveDrawBody_0043de48:
        MOV ecx, dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043de4b:
        MOV dword ptr [ebx], ecx
    pathCurveDrawBody_0043de4d:
        MOV esi, dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043de50:
        MOV edi, dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043de53:
        MOV dword ptr [ebx + 4], esi
    pathCurveDrawBody_0043de56:
        MOV dword ptr [ebx + 8], edi
    pathCurveDrawBody_0043de59:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043de5c:
        INC ecx
    pathCurveDrawBody_0043de5d:
        MOV eax, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043de60:
        MOV edi, dword ptr [eax + 0x14]
    pathCurveDrawBody_0043de63:
        MOV dword ptr [ebp - 0x5c], ecx
    pathCurveDrawBody_0043de66:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043de69:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043de6c:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043de6f:
        LEA esi, [edi + edi]
    pathCurveDrawBody_0043de72:
        MOV ebx, dword ptr [eax + 0x18]
    pathCurveDrawBody_0043de75:
        FLD dword ptr [ebx + edi*8 - 8]
    pathCurveDrawBody_0043de79:
        MOV ecx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043de7c:
        LEA edx, [ecx + 1]
    pathCurveDrawBody_0043de7f:
        FLD dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043de82:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043de84:
        FADDP st(4), st(0)
    pathCurveDrawBody_0043de86:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043de89:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043de8b:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043de8d:
        FMUL dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043de90:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043de92:
        MOV eax, dword ptr [ebp - 0x7c]
    pathCurveDrawBody_0043de95:
        FXCH st(2)
    pathCurveDrawBody_0043de97:
        FSTP dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043de9d:
        CMP edx, eax
    pathCurveDrawBody_0043de9f:
        FSTP dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043dea5:
        FSTP dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043deab:
        JG pathCurveDrawBody_0043dee8
    pathCurveDrawBody_0043dead:
        ADD ecx, ecx
    pathCurveDrawBody_0043deaf:
        ADD ecx, ecx
    pathCurveDrawBody_0043deb1:
        LEA eax, [ecx + ecx]
    pathCurveDrawBody_0043deb4:
        ADD eax, ecx
    pathCurveDrawBody_0043deb6:
        ADD eax, dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043deb9:
        MOV edx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043debf:
        MOV ecx, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043dec5:
        MOV edi, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043decb:
        MOV dword ptr [eax], edx
    pathCurveDrawBody_0043decd:
        MOV dword ptr [eax + 4], ecx
    pathCurveDrawBody_0043ded0:
        MOV dword ptr [eax + 8], edi
    pathCurveDrawBody_0043ded3:
        MOV edx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043ded6:
        INC edx
    pathCurveDrawBody_0043ded7:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043deda:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043dedd:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043dee0:
        MOV dword ptr [ebp - 0x78], edx
    pathCurveDrawBody_0043dee3:
        JMP pathCurveDrawBody_0043df79
    pathCurveDrawBody_0043dee8:
        JLE pathCurveDrawBody_0043df04
    pathCurveDrawBody_0043deea:
        ADD ecx, 8
    pathCurveDrawBody_0043deed:
        MOV eax, 0x80000001
    pathCurveDrawBody_0043def2:
        IMUL ecx
    pathCurveDrawBody_0043def4:
        ADD edx, ecx
    pathCurveDrawBody_0043def6:
        SAR edx, 2
    pathCurveDrawBody_0043def9:
        SAR ecx, 0x1f
    pathCurveDrawBody_0043defc:
        SUB edx, ecx
    pathCurveDrawBody_0043defe:
        ADD edx, edx
    pathCurveDrawBody_0043df00:
        ADD edx, edx
    pathCurveDrawBody_0043df02:
        ADD edx, edx
    pathCurveDrawBody_0043df04:
        MOV ecx, dword ptr [ebp - 0x70]
    pathCurveDrawBody_0043df07:
        ADD edx, edx
    pathCurveDrawBody_0043df09:
        ADD edx, edx
    pathCurveDrawBody_0043df0b:
        MOV dword ptr [ebp - 0x2c], ecx
    pathCurveDrawBody_0043df0e:
        LEA eax, [edx + edx]
    pathCurveDrawBody_0043df11:
        ADD eax, edx
    pathCurveDrawBody_0043df13:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043df15:
        PUSH eax
    pathCurveDrawBody_0043df16:
        PUSH dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043df19:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043df1c:
        MOV edi, eax
    pathCurveDrawBody_0043df1e:
        MOV ecx, dword ptr [ebp - 0x2c]
    pathCurveDrawBody_0043df21:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043df23:
        PUSH edi
    pathCurveDrawBody_0043df24:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043df27:
        MOV edx, eax
    pathCurveDrawBody_0043df29:
        TEST edi, edi
    pathCurveDrawBody_0043df2b:
        JE pathCurveDrawBody_0043e1f0
    pathCurveDrawBody_0043df31:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043df36:
        MOV ecx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043df39:
        MUL edx
    pathCurveDrawBody_0043df3b:
        SHR edx, 3
    pathCurveDrawBody_0043df3e:
        MOV dword ptr [ebp - 0x7c], edx
    pathCurveDrawBody_0043df41:
        MOV dword ptr [ebp - 0x74], edi
    pathCurveDrawBody_0043df44:
        ADD ecx, ecx
    pathCurveDrawBody_0043df46:
        ADD ecx, ecx
    pathCurveDrawBody_0043df48:
        LEA edx, [ecx + ecx]
    pathCurveDrawBody_0043df4b:
        ADD edx, ecx
    pathCurveDrawBody_0043df4d:
        ADD edi, edx
    pathCurveDrawBody_0043df4f:
        MOV ecx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043df55:
        MOV dword ptr [edi], ecx
    pathCurveDrawBody_0043df57:
        MOV edx, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043df5d:
        MOV dword ptr [edi + 4], edx
    pathCurveDrawBody_0043df60:
        MOV edx, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043df66:
        MOV dword ptr [edi + 8], edx
    pathCurveDrawBody_0043df69:
        MOV ecx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043df6c:
        INC ecx
    pathCurveDrawBody_0043df6d:
        MOV dword ptr [ebp - 0x78], ecx
    pathCurveDrawBody_0043df70:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043df73:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043df76:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043df79:
        FLD dword ptr [ebx + esi*4 - 4]
    pathCurveDrawBody_0043df7d:
        MOV ecx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043df83:
        LEA edx, [ecx + 1]
    pathCurveDrawBody_0043df86:
        FLD dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043df89:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043df8b:
        FADDP st(4), st(0)
    pathCurveDrawBody_0043df8d:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043df90:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043df92:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043df94:
        FLD dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043df97:
        FMULP st(1), st(0)
    pathCurveDrawBody_0043df99:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043df9b:
        FXCH st(2)
    pathCurveDrawBody_0043df9d:
        FSTP dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043dfa3:
        MOV eax, dword ptr [ebp - 0x8c]
    pathCurveDrawBody_0043dfa9:
        CMP edx, eax
    pathCurveDrawBody_0043dfab:
        FSTP dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043dfb1:
        FSTP dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043dfb7:
        JG pathCurveDrawBody_0043dff4
    pathCurveDrawBody_0043dfb9:
        ADD ecx, ecx
    pathCurveDrawBody_0043dfbb:
        ADD ecx, ecx
    pathCurveDrawBody_0043dfbd:
        LEA ebx, [ecx + ecx]
    pathCurveDrawBody_0043dfc0:
        ADD ebx, ecx
    pathCurveDrawBody_0043dfc2:
        ADD ebx, dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043dfc8:
        MOV eax, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043dfce:
        MOV edx, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043dfd4:
        MOV ecx, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043dfda:
        MOV dword ptr [ebx], eax
    pathCurveDrawBody_0043dfdc:
        MOV dword ptr [ebx + 4], edx
    pathCurveDrawBody_0043dfdf:
        MOV dword ptr [ebx + 8], ecx
    pathCurveDrawBody_0043dfe2:
        MOV edx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043dfe8:
        INC edx
    pathCurveDrawBody_0043dfe9:
        MOV dword ptr [ebp - 0x88], edx
    pathCurveDrawBody_0043dfef:
        JMP pathCurveDrawBody_0043e08c
    pathCurveDrawBody_0043dff4:
        JLE pathCurveDrawBody_0043e010
    pathCurveDrawBody_0043dff6:
        ADD ecx, 8
    pathCurveDrawBody_0043dff9:
        MOV eax, 0x80000001
    pathCurveDrawBody_0043dffe:
        IMUL ecx
    pathCurveDrawBody_0043e000:
        ADD edx, ecx
    pathCurveDrawBody_0043e002:
        SAR edx, 2
    pathCurveDrawBody_0043e005:
        SAR ecx, 0x1f
    pathCurveDrawBody_0043e008:
        SUB edx, ecx
    pathCurveDrawBody_0043e00a:
        ADD edx, edx
    pathCurveDrawBody_0043e00c:
        ADD edx, edx
    pathCurveDrawBody_0043e00e:
        ADD edx, edx
    pathCurveDrawBody_0043e010:
        MOV esi, dword ptr [ebp - 0x80]
    pathCurveDrawBody_0043e013:
        ADD edx, edx
    pathCurveDrawBody_0043e015:
        ADD edx, edx
    pathCurveDrawBody_0043e017:
        LEA eax, [edx + edx]
    pathCurveDrawBody_0043e01a:
        ADD eax, edx
    pathCurveDrawBody_0043e01c:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043e01e:
        PUSH eax
    pathCurveDrawBody_0043e01f:
        MOV ecx, esi
    pathCurveDrawBody_0043e021:
        PUSH dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043e027:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043e02a:
        MOV ebx, eax
    pathCurveDrawBody_0043e02c:
        MOV edx, dword ptr [esi]
    pathCurveDrawBody_0043e02e:
        MOV ecx, esi
    pathCurveDrawBody_0043e030:
        PUSH ebx
    pathCurveDrawBody_0043e031:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043e034:
        MOV edx, eax
    pathCurveDrawBody_0043e036:
        TEST ebx, ebx
    pathCurveDrawBody_0043e038:
        JE pathCurveDrawBody_0043e1bd
    pathCurveDrawBody_0043e03e:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043e043:
        MOV ecx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e049:
        MUL edx
    pathCurveDrawBody_0043e04b:
        SHR edx, 3
    pathCurveDrawBody_0043e04e:
        MOV dword ptr [ebp - 0x8c], edx
    pathCurveDrawBody_0043e054:
        MOV dword ptr [ebp - 0x84], ebx
    pathCurveDrawBody_0043e05a:
        ADD ecx, ecx
    pathCurveDrawBody_0043e05c:
        ADD ecx, ecx
    pathCurveDrawBody_0043e05e:
        LEA edx, [ecx + ecx]
    pathCurveDrawBody_0043e061:
        ADD edx, ecx
    pathCurveDrawBody_0043e063:
        ADD ebx, edx
    pathCurveDrawBody_0043e065:
        MOV ecx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e06b:
        MOV dword ptr [ebx], ecx
    pathCurveDrawBody_0043e06d:
        MOV esi, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e073:
        MOV edi, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e079:
        MOV dword ptr [ebx + 4], esi
    pathCurveDrawBody_0043e07c:
        MOV dword ptr [ebx + 8], edi
    pathCurveDrawBody_0043e07f:
        MOV ecx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e085:
        INC ecx
    pathCurveDrawBody_0043e086:
        MOV dword ptr [ebp - 0x88], ecx
    pathCurveDrawBody_0043e08c:
        PUSH dword ptr [ebp - 0x90]
    pathCurveDrawBody_0043e092:
        MOV ecx, dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043e095:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e098:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL EngineDrawDebugPolyline0067f820
    pathCurveDrawBody_0043e09d:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathCurveDrawBody_0043e0a3:
        MOV eax, dword ptr [ecx]
    pathCurveDrawBody_0043e0a5:
        PUSH 5
    pathCurveDrawBody_0043e0a7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x1e0]
    pathCurveDrawBody_0043e0ad:
        PUSH dword ptr [ebp - 0x9c]
    pathCurveDrawBody_0043e0b3:
        MOV ecx, dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043e0b6:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e0b9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL EngineDrawDebugPolyline0067f820
    pathCurveDrawBody_0043e0be:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathCurveDrawBody_0043e0c4:
        MOV eax, dword ptr [ecx]
    pathCurveDrawBody_0043e0c6:
        PUSH 4
    pathCurveDrawBody_0043e0c8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x1e0]
    pathCurveDrawBody_0043e0ce:
        PUSH dword ptr [ebp - 0x94]
    pathCurveDrawBody_0043e0d4:
        MOV ecx, dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043e0d7:
        MOV edx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e0da:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL EngineDrawDebugPolyline0067f820
    pathCurveDrawBody_0043e0df:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathCurveDrawBody_0043e0e5:
        MOV eax, dword ptr [ecx]
    pathCurveDrawBody_0043e0e7:
        PUSH 5
    pathCurveDrawBody_0043e0e9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x1e0]
    pathCurveDrawBody_0043e0ef:
        PUSH dword ptr [ebp - 0xa0]
    pathCurveDrawBody_0043e0f5:
        MOV ecx, dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043e0f8:
        MOV edx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e0fb:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL EngineDrawDebugPolyline0067f820
    pathCurveDrawBody_0043e100:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathCurveDrawBody_0043e106:
        MOV eax, dword ptr [ecx]
    pathCurveDrawBody_0043e108:
        PUSH 4
    pathCurveDrawBody_0043e10a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x1e0]
    pathCurveDrawBody_0043e110:
        PUSH dword ptr [ebp - 0x98]
    pathCurveDrawBody_0043e116:
        MOV ecx, dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043e11c:
        MOV edx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e122:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL EngineDrawDebugPolyline0067f820
    pathCurveDrawBody_0043e127:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathCurveDrawBody_0043e12d:
        MOV eax, dword ptr [ecx]
    pathCurveDrawBody_0043e12f:
        PUSH 5
    pathCurveDrawBody_0043e131:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x1e0]
    pathCurveDrawBody_0043e137:
        PUSH dword ptr [ebp - 0xa4]
    pathCurveDrawBody_0043e13d:
        MOV ecx, dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043e143:
        MOV edx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e149:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL EngineDrawDebugPolyline0067f820
    pathCurveDrawBody_0043e14e:
        PUSH edx
        MOV edx, dword ptr [pathDriverCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathCurveDrawBody_0043e154:
        MOV eax, dword ptr [ecx]
    pathCurveDrawBody_0043e156:
        PUSH 4
    pathCurveDrawBody_0043e158:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x1e0]
    pathCurveDrawBody_0043e15e:
        MOV dword ptr [ebp - 4], 1
    pathCurveDrawBody_0043e165:
        MOV eax, dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043e16b:
        TEST eax, eax
    pathCurveDrawBody_0043e16d:
        JE pathCurveDrawBody_0043e178
    pathCurveDrawBody_0043e16f:
        MOV ecx, dword ptr [ebp - 0x80]
    pathCurveDrawBody_0043e172:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043e174:
        PUSH eax
    pathCurveDrawBody_0043e175:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathCurveDrawBody_0043e178:
        MOV dword ptr [ebp - 4], 0
    pathCurveDrawBody_0043e17f:
        MOV eax, dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043e182:
        TEST eax, eax
    pathCurveDrawBody_0043e184:
        JE pathCurveDrawBody_0043e18f
    pathCurveDrawBody_0043e186:
        MOV ecx, dword ptr [ebp - 0x70]
    pathCurveDrawBody_0043e189:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043e18b:
        PUSH eax
    pathCurveDrawBody_0043e18c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathCurveDrawBody_0043e18f:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathCurveDrawBody_0043e196:
        MOV eax, dword ptr [ebp - 0x58]
    pathCurveDrawBody_0043e199:
        TEST eax, eax
    pathCurveDrawBody_0043e19b:
        JE pathCurveDrawBody_0043e1a6
    pathCurveDrawBody_0043e19d:
        MOV ecx, dword ptr [ebp - 0x54]
    pathCurveDrawBody_0043e1a0:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043e1a2:
        PUSH eax
    pathCurveDrawBody_0043e1a3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathCurveDrawBody_0043e1a6:
        MOV edi, dword ptr [ebp - 0x38]
    pathCurveDrawBody_0043e1a9:
        MOV esi, dword ptr [ebp - 0x34]
    pathCurveDrawBody_0043e1ac:
        MOV ebx, dword ptr [ebp - 0x30]
    pathCurveDrawBody_0043e1af:
    pathCurveDrawBody_0043e1b2:
    pathCurveDrawBody_0043e1b9:
        MOV esp, ebp
    pathCurveDrawBody_0043e1bb:
        POP ebp
    pathCurveDrawBody_0043e1bc:
        RET
    pathCurveDrawBody_0043e1bd:
        LEA ebx, [ebp - 0x88]
    pathCurveDrawBody_0043e1c3:
        LEA eax, [ebp - 0xb0]
    pathCurveDrawBody_0043e1c9:
        LEA ecx, [ebp - 0x84]
    pathCurveDrawBody_0043e1cf:
        PUSH 8
    pathCurveDrawBody_0043e1d1:
        LEA edx, [ebp - 0x8c]
    pathCurveDrawBody_0043e1d7:
        PUSH eax
    pathCurveDrawBody_0043e1d8:
        PUSH 0xc
    pathCurveDrawBody_0043e1da:
        PUSH 1
    pathCurveDrawBody_0043e1dc:
        PUSH dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e1e2:
        PUSH dword ptr [ebp - 0x80]
    pathCurveDrawBody_0043e1e5:
        PUSH ebx
    pathCurveDrawBody_0043e1e6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathCurveDrawBody_0043e1eb:
        JMP pathCurveDrawBody_0043e08c
    pathCurveDrawBody_0043e1f0:
        LEA edi, [ebp - 0x78]
    pathCurveDrawBody_0043e1f3:
        LEA eax, [ebp - 0xb0]
    pathCurveDrawBody_0043e1f9:
        LEA ecx, [ebp - 0x74]
    pathCurveDrawBody_0043e1fc:
        PUSH 8
    pathCurveDrawBody_0043e1fe:
        LEA edx, [ebp - 0x7c]
    pathCurveDrawBody_0043e201:
        PUSH eax
    pathCurveDrawBody_0043e202:
        PUSH 0xc
    pathCurveDrawBody_0043e204:
        PUSH 1
    pathCurveDrawBody_0043e206:
        PUSH dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e209:
        PUSH dword ptr [ebp - 0x70]
    pathCurveDrawBody_0043e20c:
        PUSH edi
    pathCurveDrawBody_0043e20d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathCurveDrawBody_0043e212:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043e215:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043e218:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043e21b:
        JMP pathCurveDrawBody_0043df79
    pathCurveDrawBody_0043e220:
        LEA ebx, [ebp - 0x5c]
    pathCurveDrawBody_0043e223:
        LEA eax, [ebp - 0x6c]
    pathCurveDrawBody_0043e226:
        LEA ecx, [ebp - 0x58]
    pathCurveDrawBody_0043e229:
        PUSH 8
    pathCurveDrawBody_0043e22b:
        LEA edx, [ebp - 0x60]
    pathCurveDrawBody_0043e22e:
        PUSH eax
    pathCurveDrawBody_0043e22f:
        PUSH 0xc
    pathCurveDrawBody_0043e231:
        PUSH 1
    pathCurveDrawBody_0043e233:
        PUSH dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e236:
        PUSH dword ptr [ebp - 0x54]
    pathCurveDrawBody_0043e239:
        PUSH ebx
    pathCurveDrawBody_0043e23a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathCurveDrawBody_0043e23f:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043e242:
        MOV eax, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043e245:
        MOV edi, dword ptr [eax + 0x14]
    pathCurveDrawBody_0043e248:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043e24b:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043e24e:
        JMP pathCurveDrawBody_0043de6f
    pathCurveDrawBody_0043e253:
        FSTP st(0)
    pathCurveDrawBody_0043e255:
        FSTP st(0)
    pathCurveDrawBody_0043e257:
        FLD dword ptr [pathRegistryLiteral_008f9cd0]
    pathCurveDrawBody_0043e25d:
        FSTP dword ptr [ebp - 0x20]
    pathCurveDrawBody_0043e260:
        FLD dword ptr [pathRegistryLiteral_008f9cd0]
    pathCurveDrawBody_0043e266:
        FSTP dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043e269:
        JMP pathCurveDrawBody_0043dd93
    pathCurveDrawBody_0043e26e:
        LEA eax, [ebx + ebx]
    pathCurveDrawBody_0043e271:
        MOV edx, dword ptr [ebp - 0x18]
    pathCurveDrawBody_0043e274:
        MOV esi, dword ptr [edx + 0x18]
    pathCurveDrawBody_0043e277:
        MOV dword ptr [ebp - 0x2c], eax
    pathCurveDrawBody_0043e27a:
        MOV ecx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e27d:
        LEA edx, [ecx + 1]
    pathCurveDrawBody_0043e280:
        FLD dword ptr [esi + ebx*8]
    pathCurveDrawBody_0043e283:
        MOV eax, dword ptr [ebp - 0x7c]
    pathCurveDrawBody_0043e286:
        CMP edx, eax
    pathCurveDrawBody_0043e288:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043e28b:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043e28d:
        FLD dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043e290:
        FMUL st(0), st(2)
    pathCurveDrawBody_0043e292:
        FXCH st(2)
    pathCurveDrawBody_0043e294:
        FMUL dword ptr [ebp - 0x14]
    pathCurveDrawBody_0043e297:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043e29a:
        FADDP st(2), st(0)
    pathCurveDrawBody_0043e29c:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043e29f:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043e2a1:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043e2a4:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043e2a6:
        FXCH st(1)
    pathCurveDrawBody_0043e2a8:
        FSTP dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e2ae:
        FXCH st(1)
    pathCurveDrawBody_0043e2b0:
        FSTP dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e2b6:
        FSTP dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e2bc:
        JG pathCurveDrawBody_0043e2f9
    pathCurveDrawBody_0043e2be:
        ADD ecx, ecx
    pathCurveDrawBody_0043e2c0:
        ADD ecx, ecx
    pathCurveDrawBody_0043e2c2:
        LEA eax, [ecx + ecx]
    pathCurveDrawBody_0043e2c5:
        ADD eax, ecx
    pathCurveDrawBody_0043e2c7:
        ADD eax, dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043e2ca:
        MOV edx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e2d0:
        MOV ecx, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e2d6:
        MOV edi, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e2dc:
        MOV dword ptr [eax], edx
    pathCurveDrawBody_0043e2de:
        MOV dword ptr [eax + 4], ecx
    pathCurveDrawBody_0043e2e1:
        MOV dword ptr [eax + 8], edi
    pathCurveDrawBody_0043e2e4:
        MOV edx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e2e7:
        INC edx
    pathCurveDrawBody_0043e2e8:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043e2eb:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043e2ee:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043e2f1:
        MOV dword ptr [ebp - 0x78], edx
    pathCurveDrawBody_0043e2f4:
        JMP pathCurveDrawBody_0043e38a
    pathCurveDrawBody_0043e2f9:
        JLE pathCurveDrawBody_0043e315
    pathCurveDrawBody_0043e2fb:
        ADD ecx, 8
    pathCurveDrawBody_0043e2fe:
        MOV eax, 0x80000001
    pathCurveDrawBody_0043e303:
        IMUL ecx
    pathCurveDrawBody_0043e305:
        ADD edx, ecx
    pathCurveDrawBody_0043e307:
        SAR edx, 2
    pathCurveDrawBody_0043e30a:
        SAR ecx, 0x1f
    pathCurveDrawBody_0043e30d:
        SUB edx, ecx
    pathCurveDrawBody_0043e30f:
        ADD edx, edx
    pathCurveDrawBody_0043e311:
        ADD edx, edx
    pathCurveDrawBody_0043e313:
        ADD edx, edx
    pathCurveDrawBody_0043e315:
        MOV ecx, dword ptr [ebp - 0x70]
    pathCurveDrawBody_0043e318:
        ADD edx, edx
    pathCurveDrawBody_0043e31a:
        ADD edx, edx
    pathCurveDrawBody_0043e31c:
        MOV dword ptr [ebp - 0x1c], ecx
    pathCurveDrawBody_0043e31f:
        LEA eax, [edx + edx]
    pathCurveDrawBody_0043e322:
        ADD eax, edx
    pathCurveDrawBody_0043e324:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043e326:
        PUSH eax
    pathCurveDrawBody_0043e327:
        PUSH dword ptr [ebp - 0x74]
    pathCurveDrawBody_0043e32a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043e32d:
        MOV edi, eax
    pathCurveDrawBody_0043e32f:
        MOV ecx, dword ptr [ebp - 0x1c]
    pathCurveDrawBody_0043e332:
        MOV edx, dword ptr [ecx]
    pathCurveDrawBody_0043e334:
        PUSH edi
    pathCurveDrawBody_0043e335:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043e338:
        MOV edx, eax
    pathCurveDrawBody_0043e33a:
        TEST edi, edi
    pathCurveDrawBody_0043e33c:
        JE pathCurveDrawBody_0043e4d4
    pathCurveDrawBody_0043e342:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043e347:
        MOV ecx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e34a:
        MUL edx
    pathCurveDrawBody_0043e34c:
        SHR edx, 3
    pathCurveDrawBody_0043e34f:
        MOV dword ptr [ebp - 0x7c], edx
    pathCurveDrawBody_0043e352:
        MOV dword ptr [ebp - 0x74], edi
    pathCurveDrawBody_0043e355:
        ADD ecx, ecx
    pathCurveDrawBody_0043e357:
        ADD ecx, ecx
    pathCurveDrawBody_0043e359:
        LEA edx, [ecx + ecx]
    pathCurveDrawBody_0043e35c:
        ADD edx, ecx
    pathCurveDrawBody_0043e35e:
        ADD edi, edx
    pathCurveDrawBody_0043e360:
        MOV ecx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e366:
        MOV dword ptr [edi], ecx
    pathCurveDrawBody_0043e368:
        MOV edx, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e36e:
        MOV dword ptr [edi + 4], edx
    pathCurveDrawBody_0043e371:
        MOV edx, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e377:
        MOV dword ptr [edi + 8], edx
    pathCurveDrawBody_0043e37a:
        MOV ecx, dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e37d:
        INC ecx
    pathCurveDrawBody_0043e37e:
        MOV dword ptr [ebp - 0x78], ecx
    pathCurveDrawBody_0043e381:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043e384:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043e387:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043e38a:
        MOV eax, dword ptr [ebp - 0x2c]
    pathCurveDrawBody_0043e38d:
        MOV ecx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e393:
        LEA edx, [ecx + 1]
    pathCurveDrawBody_0043e396:
        FLD dword ptr [esi + eax*4 + 4]
    pathCurveDrawBody_0043e39a:
        MOV eax, dword ptr [ebp - 0x8c]
    pathCurveDrawBody_0043e3a0:
        CMP edx, eax
    pathCurveDrawBody_0043e3a2:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043e3a5:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043e3a7:
        FADDP st(4), st(0)
    pathCurveDrawBody_0043e3a9:
        FLD dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043e3ac:
        FMUL st(0), st(1)
    pathCurveDrawBody_0043e3ae:
        FADDP st(3), st(0)
    pathCurveDrawBody_0043e3b0:
        FLD dword ptr [ebp - 0x14]
    pathCurveDrawBody_0043e3b3:
        FMULP st(1), st(0)
    pathCurveDrawBody_0043e3b5:
        FADDP st(1), st(0)
    pathCurveDrawBody_0043e3b7:
        FXCH st(2)
    pathCurveDrawBody_0043e3b9:
        FSTP dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e3bf:
        FSTP dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e3c5:
        FSTP dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e3cb:
        JG pathCurveDrawBody_0043e408
    pathCurveDrawBody_0043e3cd:
        ADD ecx, ecx
    pathCurveDrawBody_0043e3cf:
        ADD ecx, ecx
    pathCurveDrawBody_0043e3d1:
        LEA esi, [ecx + ecx]
    pathCurveDrawBody_0043e3d4:
        ADD esi, ecx
    pathCurveDrawBody_0043e3d6:
        ADD esi, dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043e3dc:
        MOV ecx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e3e2:
        MOV eax, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e3e8:
        MOV edx, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e3ee:
        MOV dword ptr [esi], ecx
    pathCurveDrawBody_0043e3f0:
        MOV dword ptr [esi + 4], eax
    pathCurveDrawBody_0043e3f3:
        MOV dword ptr [esi + 8], edx
    pathCurveDrawBody_0043e3f6:
        MOV edx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e3fc:
        INC edx
    pathCurveDrawBody_0043e3fd:
        MOV dword ptr [ebp - 0x88], edx
    pathCurveDrawBody_0043e403:
        JMP pathCurveDrawBody_0043dc68
    pathCurveDrawBody_0043e408:
        JLE pathCurveDrawBody_0043e424
    pathCurveDrawBody_0043e40a:
        ADD ecx, 8
    pathCurveDrawBody_0043e40d:
        MOV eax, 0x80000001
    pathCurveDrawBody_0043e412:
        IMUL ecx
    pathCurveDrawBody_0043e414:
        ADD edx, ecx
    pathCurveDrawBody_0043e416:
        SAR edx, 2
    pathCurveDrawBody_0043e419:
        SAR ecx, 0x1f
    pathCurveDrawBody_0043e41c:
        SUB edx, ecx
    pathCurveDrawBody_0043e41e:
        ADD edx, edx
    pathCurveDrawBody_0043e420:
        ADD edx, edx
    pathCurveDrawBody_0043e422:
        ADD edx, edx
    pathCurveDrawBody_0043e424:
        MOV edi, dword ptr [ebp - 0x80]
    pathCurveDrawBody_0043e427:
        ADD edx, edx
    pathCurveDrawBody_0043e429:
        ADD edx, edx
    pathCurveDrawBody_0043e42b:
        LEA eax, [edx + edx]
    pathCurveDrawBody_0043e42e:
        ADD eax, edx
    pathCurveDrawBody_0043e430:
        MOV edx, dword ptr [edi]
    pathCurveDrawBody_0043e432:
        PUSH eax
    pathCurveDrawBody_0043e433:
        MOV ecx, edi
    pathCurveDrawBody_0043e435:
        PUSH dword ptr [ebp - 0x84]
    pathCurveDrawBody_0043e43b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathCurveDrawBody_0043e43e:
        MOV esi, eax
    pathCurveDrawBody_0043e440:
        MOV edx, dword ptr [edi]
    pathCurveDrawBody_0043e442:
        MOV ecx, edi
    pathCurveDrawBody_0043e444:
        PUSH esi
    pathCurveDrawBody_0043e445:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathCurveDrawBody_0043e448:
        MOV edx, eax
    pathCurveDrawBody_0043e44a:
        TEST esi, esi
    pathCurveDrawBody_0043e44c:
        JE pathCurveDrawBody_0043e4a1
    pathCurveDrawBody_0043e44e:
        MOV eax, 0xaaaaaaab
    pathCurveDrawBody_0043e453:
        MOV ecx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e459:
        MUL edx
    pathCurveDrawBody_0043e45b:
        SHR edx, 3
    pathCurveDrawBody_0043e45e:
        MOV dword ptr [ebp - 0x8c], edx
    pathCurveDrawBody_0043e464:
        MOV dword ptr [ebp - 0x84], esi
    pathCurveDrawBody_0043e46a:
        ADD ecx, ecx
    pathCurveDrawBody_0043e46c:
        ADD ecx, ecx
    pathCurveDrawBody_0043e46e:
        LEA edx, [ecx + ecx]
    pathCurveDrawBody_0043e471:
        ADD edx, ecx
    pathCurveDrawBody_0043e473:
        ADD esi, edx
    pathCurveDrawBody_0043e475:
        MOV ecx, dword ptr [ebp - 0xb0]
    pathCurveDrawBody_0043e47b:
        MOV dword ptr [esi], ecx
    pathCurveDrawBody_0043e47d:
        MOV edi, dword ptr [ebp - 0xac]
    pathCurveDrawBody_0043e483:
        MOV edx, dword ptr [ebp - 0xa8]
    pathCurveDrawBody_0043e489:
        MOV dword ptr [esi + 4], edi
    pathCurveDrawBody_0043e48c:
        MOV dword ptr [esi + 8], edx
    pathCurveDrawBody_0043e48f:
        MOV ecx, dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e495:
        INC ecx
    pathCurveDrawBody_0043e496:
        MOV dword ptr [ebp - 0x88], ecx
    pathCurveDrawBody_0043e49c:
        JMP pathCurveDrawBody_0043dc68
    pathCurveDrawBody_0043e4a1:
        LEA esi, [ebp - 0x88]
    pathCurveDrawBody_0043e4a7:
        LEA eax, [ebp - 0xb0]
    pathCurveDrawBody_0043e4ad:
        LEA ecx, [ebp - 0x84]
    pathCurveDrawBody_0043e4b3:
        PUSH 8
    pathCurveDrawBody_0043e4b5:
        LEA edx, [ebp - 0x8c]
    pathCurveDrawBody_0043e4bb:
        PUSH eax
    pathCurveDrawBody_0043e4bc:
        PUSH 0xc
    pathCurveDrawBody_0043e4be:
        PUSH 1
    pathCurveDrawBody_0043e4c0:
        PUSH dword ptr [ebp - 0x88]
    pathCurveDrawBody_0043e4c6:
        PUSH dword ptr [ebp - 0x80]
    pathCurveDrawBody_0043e4c9:
        PUSH esi
    pathCurveDrawBody_0043e4ca:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathCurveDrawBody_0043e4cf:
        JMP pathCurveDrawBody_0043dc68
    pathCurveDrawBody_0043e4d4:
        LEA edi, [ebp - 0x78]
    pathCurveDrawBody_0043e4d7:
        LEA eax, [ebp - 0xb0]
    pathCurveDrawBody_0043e4dd:
        LEA ecx, [ebp - 0x74]
    pathCurveDrawBody_0043e4e0:
        PUSH 8
    pathCurveDrawBody_0043e4e2:
        LEA edx, [ebp - 0x7c]
    pathCurveDrawBody_0043e4e5:
        PUSH eax
    pathCurveDrawBody_0043e4e6:
        PUSH 0xc
    pathCurveDrawBody_0043e4e8:
        PUSH 1
    pathCurveDrawBody_0043e4ea:
        PUSH dword ptr [ebp - 0x78]
    pathCurveDrawBody_0043e4ed:
        PUSH dword ptr [ebp - 0x70]
    pathCurveDrawBody_0043e4f0:
        PUSH edi
    pathCurveDrawBody_0043e4f1:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathCurveDrawBody_0043e4f6:
        FLD dword ptr [ebp - 0x6c]
    pathCurveDrawBody_0043e4f9:
        FLD dword ptr [ebp - 0x68]
    pathCurveDrawBody_0043e4fc:
        FLD dword ptr [ebp - 0x64]
    pathCurveDrawBody_0043e4ff:
        JMP pathCurveDrawBody_0043e38a
    pathCurveDrawBody_0043e504:
        LEA esi, [ebp - 0x5c]
    pathCurveDrawBody_0043e507:
        LEA eax, [ebp - 0x6c]
    pathCurveDrawBody_0043e50a:
        LEA ecx, [ebp - 0x58]
    pathCurveDrawBody_0043e50d:
        PUSH 8
    pathCurveDrawBody_0043e50f:
        LEA edx, [ebp - 0x60]
    pathCurveDrawBody_0043e512:
        PUSH eax
    pathCurveDrawBody_0043e513:
        PUSH 0xc
    pathCurveDrawBody_0043e515:
        PUSH 1
    pathCurveDrawBody_0043e517:
        PUSH dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e51a:
        PUSH dword ptr [ebp - 0x54]
    pathCurveDrawBody_0043e51d:
        PUSH esi
    pathCurveDrawBody_0043e51e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 180]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathCurveDrawBody_0043e523:
        JMP pathCurveDrawBody_0043dc5c
    pathCurveDrawBody_0043e528:
        FSTP st(1)
    pathCurveDrawBody_0043e52a:
        FSTP st(0)
    pathCurveDrawBody_0043e52c:
        FLD dword ptr [ebp - 0x24]
    pathCurveDrawBody_0043e52f:
        FST dword ptr [ebp - 0x14]
    pathCurveDrawBody_0043e532:
        FSTP dword ptr [ebp - 0x28]
    pathCurveDrawBody_0043e535:
        JMP pathCurveDrawBody_0043dba0
    pathCurveDrawBody_0043e53a:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e53d:
        JMP pathCurveDrawBody_0043d9c5
    pathCurveDrawBody_0043e542:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e545:
        JMP pathCurveDrawBody_0043d95e
    pathCurveDrawBody_0043e54a:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e54d:
        JMP pathCurveDrawBody_0043d906
    pathCurveDrawBody_0043e552:
        MOV edx, dword ptr [ebp - 0x5c]
    pathCurveDrawBody_0043e555:
        JMP pathCurveDrawBody_0043d906
    }
}
__declspec(naked) void __fastcall pathReadBlockBody(const foundation::DataBlock*, PathKernelLifetime*) { //0043e6a8
    __asm {
    pathReadBlockBody_0043e6a8:
        PUSH ebp
    pathReadBlockBody_0043e6a9:
        MOV ebp, esp
    pathReadBlockBody_0043e6ab:
    pathReadBlockBody_0043e6ad:
    pathReadBlockBody_0043e6b2:
    pathReadBlockBody_0043e6b8:
    pathReadBlockBody_0043e6b9:
    pathReadBlockBody_0043e6c0:
        SUB esp, 256
        MOV dword ptr [ebp - 4], 0xffffffff
        MOV dword ptr [ebp - 252], edx
    pathReadBlockBody_0043e6c6:
        MOV dword ptr [ebp - 0x10], esp
    pathReadBlockBody_0043e6c9:
        MOV dword ptr [ebp - 0x48], edi
    pathReadBlockBody_0043e6cc:
        MOV dword ptr [ebp - 0x44], esi
    pathReadBlockBody_0043e6cf:
        MOV dword ptr [ebp - 0x40], ebx
    pathReadBlockBody_0043e6d2:
        MOV dword ptr [ebp - 0x2c], ecx
    pathReadBlockBody_0043e6d5:
        PUSH offset pathRegistryString_009c4384
    pathReadBlockBody_0043e6da:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockFindName
    pathReadBlockBody_0043e6df:
        PUSH -1
    pathReadBlockBody_0043e6e1:
        MOV ecx, dword ptr [ebp - 0x2c]
    pathReadBlockBody_0043e6e4:
        PUSH eax
    pathReadBlockBody_0043e6e5:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockFindNext
    pathReadBlockBody_0043e6ea:
        MOV dword ptr [ebp - 0x38], eax
    pathReadBlockBody_0043e6ed:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathReadBlockBody_0043e6f3:
        MOV eax, 0
    pathReadBlockBody_0043e6f8:
        MOV dword ptr [ebp - 0xb4], eax
    pathReadBlockBody_0043e6fe:
        MOV dword ptr [ebp - 0xb8], eax
    pathReadBlockBody_0043e704:
        MOV dword ptr [ebp - 0xbc], eax
    pathReadBlockBody_0043e70a:
        MOV dword ptr [ebp - 0xb0], edx
    pathReadBlockBody_0043e710:
        MOV dword ptr [ebp - 4], 0
    pathReadBlockBody_0043e717:
        MOV eax, dword ptr [ebp - 0x38]
    pathReadBlockBody_0043e71a:
        TEST eax, eax
    pathReadBlockBody_0043e71c:
        JE pathReadBlockBody_0043f21a
    pathReadBlockBody_0043e722:
        PUSH offset pathRegistryString_009c438c
    pathReadBlockBody_0043e727:
        MOV ecx, eax
    pathReadBlockBody_0043e729:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockFindName
    pathReadBlockBody_0043e72e:
        MOV dword ptr [ebp - 0x34], eax
    pathReadBlockBody_0043e731:
        XOR eax, eax
    pathReadBlockBody_0043e733:
        MOV edx, dword ptr [ebp - 0x38]
    pathReadBlockBody_0043e736:
        PUSHFD
        PUSHAD
        MOV ecx, edx
        CALL pathBlockParamCount
        MOV dword ptr [ebp - 256], eax
        POPAD
        POPFD
        CMP dword ptr [ebp - 256], 0
    pathReadBlockBody_0043e73a:
        MOV dword ptr [ebp - 0x24], eax
    pathReadBlockBody_0043e73d:
        JLE pathReadBlockBody_0043e983
    pathReadBlockBody_0043e743:
        MOV eax, dword ptr [ebp - 0x24]
    pathReadBlockBody_0043e746:
        MOV ecx, dword ptr [ebp - 0x38]
    pathReadBlockBody_0043e749:
        PUSH eax
    pathReadBlockBody_0043e74a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathParamNameId
    pathReadBlockBody_0043e74f:
        MOV edx, dword ptr [ebp - 0x34]
    pathReadBlockBody_0043e752:
        CMP eax, edx
    pathReadBlockBody_0043e754:
        JNE pathReadBlockBody_0043e970
    pathReadBlockBody_0043e75a:
        MOV eax, dword ptr [ebp - 0x24]
    pathReadBlockBody_0043e75d:
        MOV ecx, dword ptr [ebp - 0x38]
    pathReadBlockBody_0043e760:
        PUSH eax
    pathReadBlockBody_0043e761:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockStringAt
    pathReadBlockBody_0043e766:
        MOV dword ptr [ebp - 0x28], eax
    pathReadBlockBody_0043e769:
        LEA eax, [ebp - 0xac]
    pathReadBlockBody_0043e76f:
        MOV ecx, dword ptr [pathStringAllocator]
    pathReadBlockBody_0043e775:
        MOV edx, 0
    pathReadBlockBody_0043e77a:
        MOV dword ptr [ebp - 0xf8], eax
    pathReadBlockBody_0043e780:
        MOV dword ptr [ebp - 0xa4], edx
    pathReadBlockBody_0043e786:
        MOV dword ptr [ebp - 0xa8], edx
    pathReadBlockBody_0043e78c:
        MOV dword ptr [ebp - 0xac], edx
    pathReadBlockBody_0043e792:
        MOV dword ptr [ebp - 0xa0], ecx
    pathReadBlockBody_0043e798:
        MOV dword ptr [ebp - 4], 1
    pathReadBlockBody_0043e79f:
        MOV eax, dword ptr [ebp - 0x28]
    pathReadBlockBody_0043e7a2:
        TEST eax, eax
    pathReadBlockBody_0043e7a4:
        JE pathReadBlockBody_0043e822
    pathReadBlockBody_0043e7aa:
        MOV edi, eax
    pathReadBlockBody_0043e7ac:
        XOR eax, eax
    pathReadBlockBody_0043e7ae:
        MOV dh, byte ptr [edi]
    pathReadBlockBody_0043e7b0:
        MOV ecx, edi
    pathReadBlockBody_0043e7b2:
        TEST dh, dh
    pathReadBlockBody_0043e7b4:
        JE pathReadBlockBody_0043e7be
    pathReadBlockBody_0043e7b6:
        INC ecx
    pathReadBlockBody_0043e7b7:
        INC eax
    pathReadBlockBody_0043e7b8:
        MOV dl, byte ptr [ecx]
    pathReadBlockBody_0043e7ba:
        TEST dl, dl
    pathReadBlockBody_0043e7bc:
        JNE pathReadBlockBody_0043e7b6
    pathReadBlockBody_0043e7be:
        MOV esi, eax
    pathReadBlockBody_0043e7c0:
        INC esi
    pathReadBlockBody_0043e7c1:
        CMP esi, dword ptr [ebp - 0xac]
    pathReadBlockBody_0043e7c7:
        JG pathReadBlockBody_0043e7d7
    pathReadBlockBody_0043e7c9:
        MOV dword ptr [ebp - 0xa8], esi
    pathReadBlockBody_0043e7cf:
        MOV ebx, dword ptr [ebp - 0xa4]
    pathReadBlockBody_0043e7d5:
        JMP pathReadBlockBody_0043e814
    pathReadBlockBody_0043e7d7:
        MOV ecx, dword ptr [ebp - 0xa0]
    pathReadBlockBody_0043e7dd:
        MOV edx, dword ptr [ecx]
    pathReadBlockBody_0043e7df:
        MOV dword ptr [ebp - 0x3c], ecx
    pathReadBlockBody_0043e7e2:
        PUSH esi
    pathReadBlockBody_0043e7e3:
        PUSH dword ptr [ebp - 0xa4]
    pathReadBlockBody_0043e7e9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathReadBlockBody_0043e7ec:
        MOV ebx, eax
    pathReadBlockBody_0043e7ee:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043e7f1:
        MOV edx, dword ptr [ecx]
    pathReadBlockBody_0043e7f3:
        PUSH ebx
    pathReadBlockBody_0043e7f4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathReadBlockBody_0043e7f7:
        TEST ebx, ebx
    pathReadBlockBody_0043e7f9:
        JE pathReadBlockBody_0043e822
    pathReadBlockBody_0043e7ff:
        MOV dword ptr [ebp - 0xa8], esi
    pathReadBlockBody_0043e805:
        SHR eax, 0
    pathReadBlockBody_0043e808:
        MOV dword ptr [ebp - 0xac], eax
    pathReadBlockBody_0043e80e:
        MOV dword ptr [ebp - 0xa4], ebx
    pathReadBlockBody_0043e814:
        PUSH esi
    pathReadBlockBody_0043e815:
        MOV edx, dword ptr [ebp - 0x28]
    pathReadBlockBody_0043e818:
        PUSH edx
    pathReadBlockBody_0043e819:
        PUSH ebx
    pathReadBlockBody_0043e81a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathMemoryCopy
    pathReadBlockBody_0043e81f:
        ADD esp, 0xc
    pathReadBlockBody_0043e822:
        MOV dword ptr [ebp - 4], 2
    pathReadBlockBody_0043e829:
        LEA eax, [ebp - 0xac]
    pathReadBlockBody_0043e82f:
        MOV edx, dword ptr [ebp - 0xb8]
    pathReadBlockBody_0043e835:
        MOV dword ptr [ebp - 0x18], eax
    pathReadBlockBody_0043e838:
        MOV eax, dword ptr [ebp - 0xbc]
    pathReadBlockBody_0043e83e:
        MOV dword ptr [ebp - 0x1c], edx
    pathReadBlockBody_0043e841:
        LEA edx, [edx + 1]
    pathReadBlockBody_0043e844:
        CMP edx, eax
    pathReadBlockBody_0043e846:
        JG pathReadBlockBody_0043e850
    pathReadBlockBody_0043e848:
        MOV dword ptr [ebp - 0xb8], edx
    pathReadBlockBody_0043e84e:
        JMP pathReadBlockBody_0043e8b2
    pathReadBlockBody_0043e850:
        ADD eax, 8
    pathReadBlockBody_0043e853:
        CMP edx, eax
    pathReadBlockBody_0043e855:
        MOV esi, dword ptr [ebp - 0xb0]
    pathReadBlockBody_0043e85b:
        JG pathReadBlockBody_0043e85f
    pathReadBlockBody_0043e85d:
        MOV edx, eax
    pathReadBlockBody_0043e85f:
        MOV eax, dword ptr [ebp - 0xb4]
    pathReadBlockBody_0043e865:
        ADD edx, edx
    pathReadBlockBody_0043e867:
        MOV dword ptr [ebp - 0x3c], eax
    pathReadBlockBody_0043e86a:
        ADD edx, edx
    pathReadBlockBody_0043e86c:
        ADD edx, edx
    pathReadBlockBody_0043e86e:
        ADD edx, edx
    pathReadBlockBody_0043e870:
        MOV ebx, dword ptr [esi]
    pathReadBlockBody_0043e872:
        MOV ecx, esi
    pathReadBlockBody_0043e874:
        PUSH edx
    pathReadBlockBody_0043e875:
        PUSH eax
    pathReadBlockBody_0043e876:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [ebx + 0x1c]
    pathReadBlockBody_0043e879:
        MOV ebx, eax
    pathReadBlockBody_0043e87b:
        MOV edi, dword ptr [esi]
    pathReadBlockBody_0043e87d:
        MOV edx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043e880:
        MOV ecx, esi
    pathReadBlockBody_0043e882:
        PUSH edx
    pathReadBlockBody_0043e883:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 8]
    pathReadBlockBody_0043e886:
        MOVZX ebx, bl
    pathReadBlockBody_0043e889:
        TEST ebx, ebx
    pathReadBlockBody_0043e88b:
        JE pathReadBlockBody_0043f1e0
    pathReadBlockBody_0043e891:
        MOV edx, dword ptr [ebp - 0xb8]
    pathReadBlockBody_0043e897:
        SHR eax, 4
    pathReadBlockBody_0043e89a:
        MOV dword ptr [ebp - 0x1c], edx
    pathReadBlockBody_0043e89d:
        MOV dword ptr [ebp - 0xbc], eax
    pathReadBlockBody_0043e8a3:
        MOV dword ptr [ebp - 0xb4], ebx
    pathReadBlockBody_0043e8a9:
        LEA eax, [edx + 1]
    pathReadBlockBody_0043e8ac:
        MOV dword ptr [ebp - 0xb8], eax
    pathReadBlockBody_0043e8b2:
        MOV eax, dword ptr [ebp - 0x1c]
    pathReadBlockBody_0043e8b5:
        LEA edx, [eax + 1]
    pathReadBlockBody_0043e8b8:
        CMP eax, edx
    pathReadBlockBody_0043e8ba:
        MOV dword ptr [ebp - 0x28], edx
    pathReadBlockBody_0043e8bd:
        JGE pathReadBlockBody_0043f1aa
    pathReadBlockBody_0043e8c3:
        MOV eax, dword ptr [ebp - 0x1c]
    pathReadBlockBody_0043e8c6:
        LEA edx, [eax + eax]
    pathReadBlockBody_0043e8c9:
        LEA ebx, [edx + edx]
    pathReadBlockBody_0043e8cc:
        MOV dword ptr [ebp - 0x3c], edx
    pathReadBlockBody_0043e8cf:
        ADD ebx, ebx
    pathReadBlockBody_0043e8d1:
        ADD ebx, ebx
    pathReadBlockBody_0043e8d3:
        MOV ecx, dword ptr [ebp - 0xb4]
    pathReadBlockBody_0043e8d9:
        ADD ebx, ecx
    pathReadBlockBody_0043e8db:
        MOV dword ptr [ebp - 0x30], ecx
    pathReadBlockBody_0043e8de:
        JE pathReadBlockBody_0043e955
    pathReadBlockBody_0043e8e0:
        MOV dword ptr [ebp - 4], 3
    pathReadBlockBody_0043e8e7:
        MOV edi, dword ptr [ebp - 0x18]
    pathReadBlockBody_0043e8ea:
        MOV esi, dword ptr [edi + 0xc]
    pathReadBlockBody_0043e8ed:
        MOV edx, ecx
    pathReadBlockBody_0043e8ef:
        MOV ebx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043e8f2:
        XOR eax, eax
    pathReadBlockBody_0043e8f4:
        MOV dword ptr [edx + ebx*8 + 0xc], esi
    pathReadBlockBody_0043e8f8:
        MOV dword ptr [edx + ebx*8 + 4], eax
    pathReadBlockBody_0043e8fc:
        MOV dword ptr [edx + ebx*8], eax
    pathReadBlockBody_0043e8ff:
        MOV eax, dword ptr [edi + 4]
    pathReadBlockBody_0043e902:
        TEST eax, eax
    pathReadBlockBody_0043e904:
        JNE pathReadBlockBody_0043e917
    pathReadBlockBody_0043e906:
        XOR ebx, ebx
    pathReadBlockBody_0043e908:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043e90b:
        MOV dword ptr [edx + ecx*8 + 8], 0
    pathReadBlockBody_0043e913:
        XOR eax, eax
    pathReadBlockBody_0043e915:
        JMP pathReadBlockBody_0043e937
    pathReadBlockBody_0043e917:
        MOV edx, dword ptr [esi]
    pathReadBlockBody_0043e919:
        MOV ecx, esi
    pathReadBlockBody_0043e91b:
        PUSH eax
    pathReadBlockBody_0043e91c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x10]
    pathReadBlockBody_0043e91f:
        MOV ebx, eax
    pathReadBlockBody_0043e921:
        MOV edx, dword ptr [esi]
    pathReadBlockBody_0043e923:
        MOV ecx, esi
    pathReadBlockBody_0043e925:
        PUSH ebx
    pathReadBlockBody_0043e926:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathReadBlockBody_0043e929:
        MOV edx, dword ptr [ebp - 0x30]
    pathReadBlockBody_0043e92c:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043e92f:
        TEST ebx, ebx
    pathReadBlockBody_0043e931:
        MOV dword ptr [edx + ecx*8 + 8], ebx
    pathReadBlockBody_0043e935:
        JE pathReadBlockBody_0043e94e
    pathReadBlockBody_0043e937:
        MOV esi, dword ptr [edi + 4]
    pathReadBlockBody_0043e93a:
        MOV dword ptr [edx + ecx*8 + 4], esi
    pathReadBlockBody_0043e93e:
        MOV dword ptr [edx + ecx*8], eax
    pathReadBlockBody_0043e941:
        PUSH esi
    pathReadBlockBody_0043e942:
        PUSH dword ptr [edi + 8]
    pathReadBlockBody_0043e945:
        PUSH ebx
    pathReadBlockBody_0043e946:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathMemoryCopy
    pathReadBlockBody_0043e94b:
        ADD esp, 0xc
    pathReadBlockBody_0043e94e:
        MOV dword ptr [ebp - 4], 2
    pathReadBlockBody_0043e955:
        MOV eax, dword ptr [ebp - 0x1c]
    pathReadBlockBody_0043e958:
        INC eax
    pathReadBlockBody_0043e959:
        MOV edx, dword ptr [ebp - 0x28]
    pathReadBlockBody_0043e95c:
        MOV dword ptr [ebp - 0x1c], eax
    pathReadBlockBody_0043e95f:
        ADD dword ptr [ebp - 0x18], 0x10
    pathReadBlockBody_0043e963:
        CMP eax, edx
    pathReadBlockBody_0043e965:
        JL pathReadBlockBody_0043e8c3
    pathReadBlockBody_0043e96b:
        JMP pathReadBlockBody_0043f1aa
    pathReadBlockBody_0043e970:
        MOV eax, dword ptr [ebp - 0x24]
    pathReadBlockBody_0043e973:
        INC eax
    pathReadBlockBody_0043e974:
        MOV edx, dword ptr [ebp - 0x38]
    pathReadBlockBody_0043e977:
        MOV dword ptr [ebp - 0x24], eax
    pathReadBlockBody_0043e97a:
        PUSHFD
        PUSHAD
        MOV ecx, edx
        CALL pathBlockParamCount
        MOV dword ptr [ebp - 256], eax
        POPAD
        POPFD
        CMP eax, dword ptr [ebp - 256]
    pathReadBlockBody_0043e97d:
        JL pathReadBlockBody_0043e743
    pathReadBlockBody_0043e983:
        PUSH 0
    pathReadBlockBody_0043e985:
        MOV ecx, edx
    pathReadBlockBody_0043e987:
        PUSH offset pathRegistryString_009c4390
    pathReadBlockBody_0043e98c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockReal
    pathReadBlockBody_0043e991:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathReadBlockBody_0043e996:
        FSTP dword ptr [eax + 0x24]
    pathReadBlockBody_0043e999:
        MOV edi, dword ptr [ebp - 0xb8]
    pathReadBlockBody_0043e99f:
        LEA esi, [eax + 0x10]
    pathReadBlockBody_0043e9a2:
        CMP edi, dword ptr [eax + 0x10]
    pathReadBlockBody_0043e9a5:
        JG pathReadBlockBody_0043e9ac
    pathReadBlockBody_0043e9a7:
        MOV dword ptr [esi + 4], edi
    pathReadBlockBody_0043e9aa:
        JMP pathReadBlockBody_0043e9ef
    pathReadBlockBody_0043e9ac:
        MOV ecx, dword ptr [esi + 0xc]
    pathReadBlockBody_0043e9af:
        LEA eax, [edi + edi*4]
    pathReadBlockBody_0043e9b2:
        ADD eax, eax
    pathReadBlockBody_0043e9b4:
        MOV dword ptr [ebp - 0x3c], ecx
    pathReadBlockBody_0043e9b7:
        ADD eax, eax
    pathReadBlockBody_0043e9b9:
        SUB eax, edi
    pathReadBlockBody_0043e9bb:
        ADD eax, eax
    pathReadBlockBody_0043e9bd:
        ADD eax, eax
    pathReadBlockBody_0043e9bf:
        ADD eax, eax
    pathReadBlockBody_0043e9c1:
        MOV edx, dword ptr [ecx]
    pathReadBlockBody_0043e9c3:
        PUSH eax
    pathReadBlockBody_0043e9c4:
        PUSH dword ptr [esi + 8]
    pathReadBlockBody_0043e9c7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathReadBlockBody_0043e9ca:
        MOV ebx, eax
    pathReadBlockBody_0043e9cc:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043e9cf:
        MOV edx, dword ptr [ecx]
    pathReadBlockBody_0043e9d1:
        PUSH ebx
    pathReadBlockBody_0043e9d2:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathReadBlockBody_0043e9d5:
        MOV edx, eax
    pathReadBlockBody_0043e9d7:
        TEST ebx, ebx
    pathReadBlockBody_0043e9d9:
        JE pathReadBlockBody_0043e9ef
    pathReadBlockBody_0043e9db:
        MOV dword ptr [esi + 4], edi
    pathReadBlockBody_0043e9de:
        SHR edx, 3
    pathReadBlockBody_0043e9e1:
        MOV eax, 0x1af286bd
    pathReadBlockBody_0043e9e6:
        MUL edx
    pathReadBlockBody_0043e9e8:
        SHR edx, 1
    pathReadBlockBody_0043e9ea:
        MOV dword ptr [esi], edx
    pathReadBlockBody_0043e9ec:
        MOV dword ptr [esi + 8], ebx
    pathReadBlockBody_0043e9ef:
        XOR eax, eax
    pathReadBlockBody_0043e9f1:
        MOV ecx, dword ptr [ebp - 0x2c]
    pathReadBlockBody_0043e9f4:
        MOV dword ptr [ebp - 0x34], eax
    pathReadBlockBody_0043e9f7:
        PUSH offset pathRegistryString_009c4398
    pathReadBlockBody_0043e9fc:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockFindName
    pathReadBlockBody_0043ea01:
        MOV dword ptr [ebp - 0x30], eax
    pathReadBlockBody_0043ea04:
        PUSH offset pathRegistryString_009c43a0
    pathReadBlockBody_0043ea09:
        MOV ecx, dword ptr [ebp - 0x2c]
    pathReadBlockBody_0043ea0c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockFindName
    pathReadBlockBody_0043ea11:
        MOV dword ptr [ebp - 0x3c], eax
    pathReadBlockBody_0043ea14:
        XOR eax, eax
    pathReadBlockBody_0043ea16:
        MOV edx, dword ptr [ebp - 0x2c]
    pathReadBlockBody_0043ea19:
        PUSHFD
        PUSHAD
        MOV ecx, edx
        CALL pathBlockChildCount
        MOV dword ptr [ebp - 256], eax
        POPAD
        POPFD
        CMP dword ptr [ebp - 256], 0
    pathReadBlockBody_0043ea1d:
        MOV dword ptr [ebp - 0x1c], eax
    pathReadBlockBody_0043ea20:
        JLE pathReadBlockBody_0043f046
    pathReadBlockBody_0043ea26:
        MOV eax, dword ptr [ebp - 0x1c]
    pathReadBlockBody_0043ea29:
        MOV ecx, dword ptr [ebp - 0x2c]
    pathReadBlockBody_0043ea2c:
        PUSH eax
    pathReadBlockBody_0043ea2d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockAt
    pathReadBlockBody_0043ea32:
        MOV esi, eax
    pathReadBlockBody_0043ea34:
        PUSHFD
        PUSHAD
        MOV ecx, esi
        CALL pathBlockNameId
        MOV dword ptr [ebp - 256], eax
        POPAD
        POPFD
        MOV ebx, dword ptr [ebp - 256]
    pathReadBlockBody_0043ea37:
        MOV edx, dword ptr [ebp - 0x30]
    pathReadBlockBody_0043ea3a:
        CMP ebx, edx
    pathReadBlockBody_0043ea3c:
        JNE pathReadBlockBody_0043ecda
    pathReadBlockBody_0043ea42:
        XOR edx, edx
    pathReadBlockBody_0043ea44:
        LEA edi, [ebp - 0x6c]
    pathReadBlockBody_0043ea47:
        LEA ebx, [ebp - 0x84]
    pathReadBlockBody_0043ea4d:
        MOV dword ptr [ebp - 0x84], edx
    pathReadBlockBody_0043ea53:
        MOV ecx, esi
    pathReadBlockBody_0043ea55:
        MOV dword ptr [ebp - 0x80], edx
    pathReadBlockBody_0043ea58:
        MOV dword ptr [ebp - 0x7c], edx
    pathReadBlockBody_0043ea5b:
        PUSH ebx
    pathReadBlockBody_0043ea5c:
        PUSH offset pathRegistryString_009c43ac
    pathReadBlockBody_0043ea61:
        PUSH edi
    pathReadBlockBody_0043ea62:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockPoint
    pathReadBlockBody_0043ea67:
        XOR edx, edx
    pathReadBlockBody_0043ea69:
        LEA edi, [ebp - 0x78]
    pathReadBlockBody_0043ea6c:
        LEA ebx, [ebp - 0x90]
    pathReadBlockBody_0043ea72:
        MOV dword ptr [ebp - 0x90], edx
    pathReadBlockBody_0043ea78:
        MOV ecx, esi
    pathReadBlockBody_0043ea7a:
        MOV dword ptr [ebp - 0x8c], edx
    pathReadBlockBody_0043ea80:
        MOV dword ptr [ebp - 0x88], edx
    pathReadBlockBody_0043ea86:
        PUSH ebx
    pathReadBlockBody_0043ea87:
        PUSH offset pathRegistryString_009c43b0
    pathReadBlockBody_0043ea8c:
        PUSH edi
    pathReadBlockBody_0043ea8d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockPoint
    pathReadBlockBody_0043ea92:
        PUSH 0
    pathReadBlockBody_0043ea94:
        MOV ecx, esi
    pathReadBlockBody_0043ea96:
        PUSH offset pathRegistryString_009c43b4
    pathReadBlockBody_0043ea9b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockReal
    pathReadBlockBody_0043eaa0:
        FSTP dword ptr [ebp - 0x20]
    pathReadBlockBody_0043eaa3:
        FLD dword ptr [ebp - 0x6c]
    pathReadBlockBody_0043eaa6:
        FSUB dword ptr [ebp - 0x78]
    pathReadBlockBody_0043eaa9:
        FLD dword ptr [ebp - 0x68]
    pathReadBlockBody_0043eaac:
        FXCH st(1)
    pathReadBlockBody_0043eaae:
        FMUL st(0), st(0)
    pathReadBlockBody_0043eab0:
        FXCH st(1)
    pathReadBlockBody_0043eab2:
        FSUB dword ptr [ebp - 0x74]
    pathReadBlockBody_0043eab5:
        FMUL st(0), st(0)
    pathReadBlockBody_0043eab7:
        FADDP st(1), st(0)
    pathReadBlockBody_0043eab9:
        FLD dword ptr [ebp - 0x64]
    pathReadBlockBody_0043eabc:
        FSUB dword ptr [ebp - 0x70]
    pathReadBlockBody_0043eabf:
        FMUL st(0), st(0)
    pathReadBlockBody_0043eac1:
        FADDP st(1), st(0)
    pathReadBlockBody_0043eac3:
        FLD dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043eac9:
        FXCH st(1)
    pathReadBlockBody_0043eacb:
        FCOMP st(1)
    pathReadBlockBody_0043eacd:
        FNSTSW ax
    pathReadBlockBody_0043eacf:
        SAHF
    pathReadBlockBody_0043ead0:
        JE pathReadBlockBody_008a78e6
    pathReadBlockBody_0043ead6:
        FLD dword ptr [ebp - 0x20]
    pathReadBlockBody_0043ead9:
        FCOMPP
    pathReadBlockBody_0043eadb:
        FNSTSW ax
    pathReadBlockBody_0043eadd:
        SAHF
    pathReadBlockBody_0043eade:
        JE pathReadBlockBody_0043ece1
    pathReadBlockBody_0043eae4:
        MOV dword ptr [ebp - 0x50], 0
    pathReadBlockBody_0043eaeb:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathReadBlockBody_0043eaf1:
        MOV eax, dword ptr [ecx]
    pathReadBlockBody_0043eaf3:
        PUSH 0x48
    pathReadBlockBody_0043eaf5:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathReadBlockBody_0043eaf8:
        MOV edx, eax
    pathReadBlockBody_0043eafa:
        MOV dword ptr [ebp - 0xc0], edx
    pathReadBlockBody_0043eb00:
        MOV dword ptr [ebp - 0x54], 0
    pathReadBlockBody_0043eb07:
        MOV dword ptr [ebp - 4], 7
    pathReadBlockBody_0043eb0e:
        TEST edx, edx
    pathReadBlockBody_0043eb10:
        JE pathReadBlockBody_0043eb38
    pathReadBlockBody_0043eb12:
        MOV ebx, 1
    pathReadBlockBody_0043eb17:
        MOV dword ptr [ebp - 0x50], ebx
    pathReadBlockBody_0043eb1a:
        MOV dword ptr [ebp - 0x54], ebx
    pathReadBlockBody_0043eb1d:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV ebx, dword ptr [edx]
        POP edx
    pathReadBlockBody_0043eb23:
        MOV ecx, dword ptr [ebx + 4]
    pathReadBlockBody_0043eb26:
        MOV dword ptr [edx + 4], ecx
    pathReadBlockBody_0043eb29:
        MOV dword ptr [edx], offset pathLineMethods
    pathReadBlockBody_0043eb2f:
        MOV dword ptr [ebp - 0x50], 0
    pathReadBlockBody_0043eb36:
        JMP pathReadBlockBody_0043eb40
    pathReadBlockBody_0043eb38:
        XOR edx, edx
    pathReadBlockBody_0043eb3a:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV ebx, dword ptr [edx]
        POP edx
    pathReadBlockBody_0043eb40:
        MOV dword ptr [ebp - 4], 0
    pathReadBlockBody_0043eb47:
        FLD dword ptr [ebp - 0x20]
    pathReadBlockBody_0043eb4a:
        FLD st(0)
    pathReadBlockBody_0043eb4c:
        FCHS
    pathReadBlockBody_0043eb4e:
        MOV ecx, dword ptr [ebp - 0x6c]
    pathReadBlockBody_0043eb51:
        FLD dword ptr [ebp - 0x6c]
    pathReadBlockBody_0043eb54:
        MOV dword ptr [edx + 8], ecx
    pathReadBlockBody_0043eb57:
        MOV esi, dword ptr [ebp - 0x68]
    pathReadBlockBody_0043eb5a:
        FLD dword ptr [ebp - 0x68]
    pathReadBlockBody_0043eb5d:
        MOV dword ptr [edx + 0xc], esi
    pathReadBlockBody_0043eb60:
        MOV edi, dword ptr [ebp - 0x64]
    pathReadBlockBody_0043eb63:
        LEA esi, [edx + 8]
    pathReadBlockBody_0043eb66:
        FLD dword ptr [ebp - 0x64]
    pathReadBlockBody_0043eb69:
        MOV dword ptr [edx + 0x10], edi
    pathReadBlockBody_0043eb6c:
        MOV ecx, dword ptr [ebp - 0x78]
    pathReadBlockBody_0043eb6f:
        FLD dword ptr [ebp - 0x78]
    pathReadBlockBody_0043eb72:
        MOV dword ptr [edx + 0x14], ecx
    pathReadBlockBody_0043eb75:
        MOV ecx, dword ptr [ebp - 0x74]
    pathReadBlockBody_0043eb78:
        FSUBRP st(3), st(0)
    pathReadBlockBody_0043eb7a:
        FLD dword ptr [ebp - 0x74]
    pathReadBlockBody_0043eb7d:
        FSUBRP st(2), st(0)
    pathReadBlockBody_0043eb7f:
        MOV dword ptr [edx + 0x18], ecx
    pathReadBlockBody_0043eb82:
        MOV ecx, dword ptr [ebp - 0x70]
    pathReadBlockBody_0043eb85:
        FLD dword ptr [ebp - 0x70]
    pathReadBlockBody_0043eb88:
        FSUBRP st(1), st(0)
    pathReadBlockBody_0043eb8a:
        MOV dword ptr [edx + 0x1c], ecx
    pathReadBlockBody_0043eb8d:
        LEA ecx, [edx + 0x14]
    pathReadBlockBody_0043eb90:
        FXCH st(3)
    pathReadBlockBody_0043eb92:
        FST dword ptr [edx + 0x20]
    pathReadBlockBody_0043eb95:
        FXCH st(4)
    pathReadBlockBody_0043eb97:
        FST dword ptr [edx + 0x24]
    pathReadBlockBody_0043eb9a:
        FXCH st(4)
    pathReadBlockBody_0043eb9c:
        FSTP dword ptr [edx + 0x28]
    pathReadBlockBody_0043eb9f:
        FLD st(0)
    pathReadBlockBody_0043eba1:
        FMUL st(0), st(0)
    pathReadBlockBody_0043eba3:
        FXCH st(4)
    pathReadBlockBody_0043eba5:
        FSTP dword ptr [edx + 0x2c]
    pathReadBlockBody_0043eba8:
        FLD st(1)
    pathReadBlockBody_0043ebaa:
        FMUL st(0), st(0)
    pathReadBlockBody_0043ebac:
        FADDP st(4), st(0)
    pathReadBlockBody_0043ebae:
        FLD st(2)
    pathReadBlockBody_0043ebb0:
        FMUL st(0), st(0)
    pathReadBlockBody_0043ebb2:
        FADDP st(4), st(0)
    pathReadBlockBody_0043ebb4:
        FXCH st(3)
    pathReadBlockBody_0043ebb6:
        FSQRT
    pathReadBlockBody_0043ebb8:
        FLD dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043ebbe:
        FCOM st(1)
    pathReadBlockBody_0043ebc0:
        FNSTSW ax
    pathReadBlockBody_0043ebc2:
        SAHF
    pathReadBlockBody_0043ebc3:
        JE pathReadBlockBody_0043f162
    pathReadBlockBody_0043ebc9:
        FXCH st(1)
    pathReadBlockBody_0043ebcb:
        FDIV st(2), st(0)
    pathReadBlockBody_0043ebcd:
        FDIV st(4), st(0)
    pathReadBlockBody_0043ebcf:
        FDIVP st(3), st(0)
    pathReadBlockBody_0043ebd1:
        FXCH st(1)
    pathReadBlockBody_0043ebd3:
        FSTP dword ptr [edx + 0x34]
    pathReadBlockBody_0043ebd6:
        FXCH st(2)
    pathReadBlockBody_0043ebd8:
        FSTP dword ptr [edx + 0x38]
    pathReadBlockBody_0043ebdb:
        FSTP dword ptr [edx + 0x3c]
    pathReadBlockBody_0043ebde:
        FLD dword ptr [ecx]
    pathReadBlockBody_0043ebe0:
        FSUB dword ptr [esi]
    pathReadBlockBody_0043ebe2:
        FMUL st(0), st(0)
    pathReadBlockBody_0043ebe4:
        FLD dword ptr [ecx + 4]
    pathReadBlockBody_0043ebe7:
        FSUB dword ptr [esi + 4]
    pathReadBlockBody_0043ebea:
        FLD dword ptr [ecx + 8]
    pathReadBlockBody_0043ebed:
        FXCH st(1)
    pathReadBlockBody_0043ebef:
        FMUL st(0), st(0)
    pathReadBlockBody_0043ebf1:
        FADDP st(2), st(0)
    pathReadBlockBody_0043ebf3:
        FSUB dword ptr [esi + 8]
    pathReadBlockBody_0043ebf6:
        FMUL st(0), st(0)
    pathReadBlockBody_0043ebf8:
        FADDP st(1), st(0)
    pathReadBlockBody_0043ebfa:
        FSQRT
    pathReadBlockBody_0043ebfc:
        FCOM st(1)
    pathReadBlockBody_0043ebfe:
        FXCH st(1)
    pathReadBlockBody_0043ec00:
        FSTP st(0)
    pathReadBlockBody_0043ec02:
        FNSTSW ax
    pathReadBlockBody_0043ec04:
        SAHF
    pathReadBlockBody_0043ec05:
        FST dword ptr [edx + 0x40]
    pathReadBlockBody_0043ec08:
        JE pathReadBlockBody_0043f156
    pathReadBlockBody_0043ec0e:
        FLD dword ptr [pathRegistryLiteral_008f9ce8]
    pathReadBlockBody_0043ec14:
        FDIVRP st(1), st(0)
    pathReadBlockBody_0043ec16:
        FSTP dword ptr [edx + 0x44]
    pathReadBlockBody_0043ec19:
        LEA ecx, [edx + 0x20]
    pathReadBlockBody_0043ec1c:
        LEA esi, [edx + 0x28]
    pathReadBlockBody_0043ec1f:
        FLD dword ptr [edx + 0x20]
    pathReadBlockBody_0043ec22:
        FSUB dword ptr [edx + 0x28]
    pathReadBlockBody_0043ec25:
        FABS
    pathReadBlockBody_0043ec27:
        FLD dword ptr [pathRegistryLiteral_008f9cec]
    pathReadBlockBody_0043ec2d:
        FXCH st(1)
    pathReadBlockBody_0043ec2f:
        FCOMP st(1)
    pathReadBlockBody_0043ec31:
        FNSTSW ax
    pathReadBlockBody_0043ec33:
        SAHF
    pathReadBlockBody_0043ec34:
        JB pathReadBlockBody_0043ec3c
    pathReadBlockBody_0043ec36:
        FSTP st(0)
    pathReadBlockBody_0043ec38:
        XOR ecx, ecx
    pathReadBlockBody_0043ec3a:
        JMP pathReadBlockBody_0043ec54
    pathReadBlockBody_0043ec3c:
        FLD dword ptr [ecx + 4]
    pathReadBlockBody_0043ec3f:
        FSUB dword ptr [esi + 4]
    pathReadBlockBody_0043ec42:
        FABS
    pathReadBlockBody_0043ec44:
        FCOMPP
    pathReadBlockBody_0043ec46:
        FNSTSW ax
    pathReadBlockBody_0043ec48:
        SAHF
    pathReadBlockBody_0043ec49:
        JAE pathReadBlockBody_0043ec52
    pathReadBlockBody_0043ec4b:
        MOV ecx, 1
    pathReadBlockBody_0043ec50:
        JMP pathReadBlockBody_0043ec54
    pathReadBlockBody_0043ec52:
        XOR ecx, ecx
    pathReadBlockBody_0043ec54:
        MOV byte ptr [edx + 0x30], cl
    pathReadBlockBody_0043ec57:
        MOV dword ptr [ebp - 0x4c], edx
    pathReadBlockBody_0043ec5a:
        MOV ecx, dword ptr [ebx + 4]
    pathReadBlockBody_0043ec5d:
        LEA edx, [ecx + 1]
    pathReadBlockBody_0043ec60:
        MOV eax, dword ptr [ebx]
    pathReadBlockBody_0043ec62:
        CMP edx, eax
    pathReadBlockBody_0043ec64:
        JG pathReadBlockBody_0043ec7b
    pathReadBlockBody_0043ec66:
        ADD ecx, ecx
    pathReadBlockBody_0043ec68:
        ADD ecx, ecx
    pathReadBlockBody_0043ec6a:
        ADD ecx, dword ptr [ebx + 8]
    pathReadBlockBody_0043ec6d:
        MOV eax, dword ptr [ebp - 0x4c]
    pathReadBlockBody_0043ec70:
        MOV dword ptr [ecx], eax
    pathReadBlockBody_0043ec72:
        MOV edx, dword ptr [ebx + 4]
    pathReadBlockBody_0043ec75:
        INC edx
    pathReadBlockBody_0043ec76:
        MOV dword ptr [ebx + 4], edx
    pathReadBlockBody_0043ec79:
        JMP pathReadBlockBody_0043ece1
    pathReadBlockBody_0043ec7b:
        JLE pathReadBlockBody_0043ec97
    pathReadBlockBody_0043ec7d:
        ADD ecx, 8
    pathReadBlockBody_0043ec80:
        MOV eax, 0x80000001
    pathReadBlockBody_0043ec85:
        IMUL ecx
    pathReadBlockBody_0043ec87:
        ADD edx, ecx
    pathReadBlockBody_0043ec89:
        SAR edx, 2
    pathReadBlockBody_0043ec8c:
        SAR ecx, 0x1f
    pathReadBlockBody_0043ec8f:
        SUB edx, ecx
    pathReadBlockBody_0043ec91:
        ADD edx, edx
    pathReadBlockBody_0043ec93:
        ADD edx, edx
    pathReadBlockBody_0043ec95:
        ADD edx, edx
    pathReadBlockBody_0043ec97:
        MOV edi, dword ptr [ebx + 0xc]
    pathReadBlockBody_0043ec9a:
        ADD edx, edx
    pathReadBlockBody_0043ec9c:
        ADD edx, edx
    pathReadBlockBody_0043ec9e:
        MOV eax, dword ptr [edi]
    pathReadBlockBody_0043eca0:
        MOV ecx, edi
    pathReadBlockBody_0043eca2:
        PUSH edx
    pathReadBlockBody_0043eca3:
        PUSH dword ptr [ebx + 8]
    pathReadBlockBody_0043eca6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathReadBlockBody_0043eca9:
        MOV esi, eax
    pathReadBlockBody_0043ecab:
        MOV edx, dword ptr [edi]
    pathReadBlockBody_0043ecad:
        MOV ecx, edi
    pathReadBlockBody_0043ecaf:
        PUSH esi
    pathReadBlockBody_0043ecb0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathReadBlockBody_0043ecb3:
        TEST esi, esi
    pathReadBlockBody_0043ecb5:
        JE pathReadBlockBody_0043f187
    pathReadBlockBody_0043ecbb:
        SHR eax, 2
    pathReadBlockBody_0043ecbe:
        MOV edx, dword ptr [ebx + 4]
    pathReadBlockBody_0043ecc1:
        MOV dword ptr [ebx], eax
    pathReadBlockBody_0043ecc3:
        MOV dword ptr [ebx + 8], esi
    pathReadBlockBody_0043ecc6:
        ADD edx, edx
    pathReadBlockBody_0043ecc8:
        ADD edx, edx
    pathReadBlockBody_0043ecca:
        ADD edx, esi
    pathReadBlockBody_0043eccc:
        MOV eax, dword ptr [ebp - 0x4c]
    pathReadBlockBody_0043eccf:
        MOV dword ptr [edx], eax
    pathReadBlockBody_0043ecd1:
        MOV edx, dword ptr [ebx + 4]
    pathReadBlockBody_0043ecd4:
        INC edx
    pathReadBlockBody_0043ecd5:
        MOV dword ptr [ebx + 4], edx
    pathReadBlockBody_0043ecd8:
        JMP pathReadBlockBody_0043ece1
    pathReadBlockBody_0043ecda:
        MOV edx, dword ptr [ebp - 0x3c]
    pathReadBlockBody_0043ecdd:
        CMP ebx, edx
    pathReadBlockBody_0043ecdf:
        JE pathReadBlockBody_0043ecf9
    pathReadBlockBody_0043ece1:
        MOV eax, dword ptr [ebp - 0x1c]
    pathReadBlockBody_0043ece4:
        INC eax
    pathReadBlockBody_0043ece5:
        MOV edx, dword ptr [ebp - 0x2c]
    pathReadBlockBody_0043ece8:
        MOV dword ptr [ebp - 0x1c], eax
    pathReadBlockBody_0043eceb:
        PUSHFD
        PUSHAD
        MOV ecx, edx
        CALL pathBlockChildCount
        MOV dword ptr [ebp - 256], eax
        POPAD
        POPFD
        CMP eax, dword ptr [ebp - 256]
    pathReadBlockBody_0043ecee:
        JL pathReadBlockBody_0043ea26
    pathReadBlockBody_0043ecf4:
        JMP pathReadBlockBody_0043f046
    pathReadBlockBody_0043ecf9:
        PUSH 0
    pathReadBlockBody_0043ecfb:
        MOV ecx, esi
    pathReadBlockBody_0043ecfd:
        PUSH offset pathRegistryString_009c43b4
    pathReadBlockBody_0043ed02:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockReal
    pathReadBlockBody_0043ed07:
        FSTP dword ptr [ebp - 0x20]
    pathReadBlockBody_0043ed0a:
        PUSH 0
    pathReadBlockBody_0043ed0c:
        MOV ecx, esi
    pathReadBlockBody_0043ed0e:
        PUSH offset pathRegistryString_009bd4a4
    pathReadBlockBody_0043ed13:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockString
    pathReadBlockBody_0043ed18:
        MOV dword ptr [ebp - 0x24], eax
    pathReadBlockBody_0043ed1b:
        MOV edx, eax
    pathReadBlockBody_0043ed1d:
        TEST edx, edx
    pathReadBlockBody_0043ed1f:
        JE pathReadBlockBody_0043ece1
    pathReadBlockBody_0043ed21:
        FLD dword ptr [ebp - 0x20]
    pathReadBlockBody_0043ed24:
        FCOMP dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043ed2a:
        FNSTSW ax
    pathReadBlockBody_0043ed2c:
        SAHF
    pathReadBlockBody_0043ed2d:
        JE pathReadBlockBody_0043ece1
    pathReadBlockBody_0043ed2f:
        XOR ebx, ebx
    pathReadBlockBody_0043ed31:
        CMP dword ptr [ebp - 0xb8], 0
    pathReadBlockBody_0043ed38:
        JLE pathReadBlockBody_0043ece1
    pathReadBlockBody_0043ed3a:
        LEA edi, [ebx + ebx]
    pathReadBlockBody_0043ed3d:
        MOV edx, dword ptr [ebp - 0xb4]
    pathReadBlockBody_0043ed43:
        MOV eax, dword ptr [edx + edi*8 + 8]
    pathReadBlockBody_0043ed47:
        TEST eax, eax
    pathReadBlockBody_0043ed49:
        JE pathReadBlockBody_0043f14c
    pathReadBlockBody_0043ed4f:
        CMP dword ptr [edx + edi*8 + 4], 0
    pathReadBlockBody_0043ed54:
        JLE pathReadBlockBody_0043f14c
    pathReadBlockBody_0043ed5a:
        PUSH eax
    pathReadBlockBody_0043ed5b:
        MOV edx, dword ptr [ebp - 0x24]
    pathReadBlockBody_0043ed5e:
        PUSH edx
    pathReadBlockBody_0043ed5f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathCaseCompare
    pathReadBlockBody_0043ed64:
        ADD esp, 8
    pathReadBlockBody_0043ed67:
        TEST eax, eax
    pathReadBlockBody_0043ed69:
        JNE pathReadBlockBody_0043f034
    pathReadBlockBody_0043ed6f:
        XOR edx, edx
    pathReadBlockBody_0043ed71:
        LEA edi, [ebp - 0xd8]
    pathReadBlockBody_0043ed77:
        MOV ecx, esi
    pathReadBlockBody_0043ed79:
        MOV dword ptr [ebp - 0xd8], edx
    pathReadBlockBody_0043ed7f:
        MOV dword ptr [ebp - 0xd4], edx
    pathReadBlockBody_0043ed85:
        MOV dword ptr [ebp - 0xd0], edx
    pathReadBlockBody_0043ed8b:
        LEA edx, [ebp - 0xe4]
    pathReadBlockBody_0043ed91:
        PUSH edi
    pathReadBlockBody_0043ed92:
        PUSH offset pathRegistryString_009c43b8
    pathReadBlockBody_0043ed97:
        PUSH edx
    pathReadBlockBody_0043ed98:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockPoint
    pathReadBlockBody_0043ed9d:
        XOR edx, edx
    pathReadBlockBody_0043ed9f:
        LEA edi, [ebp - 0xf0]
    pathReadBlockBody_0043eda5:
        MOV ecx, esi
    pathReadBlockBody_0043eda7:
        MOV dword ptr [ebp - 0xf0], edx
    pathReadBlockBody_0043edad:
        MOV dword ptr [ebp - 0xec], edx
    pathReadBlockBody_0043edb3:
        MOV dword ptr [ebp - 0xe8], edx
    pathReadBlockBody_0043edb9:
        LEA edx, [ebp - 0xcc]
    pathReadBlockBody_0043edbf:
        PUSH edi
    pathReadBlockBody_0043edc0:
        PUSH offset pathRegistryString_009c43bc
    pathReadBlockBody_0043edc5:
        PUSH edx
    pathReadBlockBody_0043edc6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockPoint
    pathReadBlockBody_0043edcb:
        PUSH eax
        MOV eax, dword ptr [pathRegistryCell]
        MOV edx, dword ptr [eax]
        POP eax
    pathReadBlockBody_0043edd1:
        LEA edi, [ebx + ebx*4]
    pathReadBlockBody_0043edd4:
        ADD edi, edi
    pathReadBlockBody_0043edd6:
        ADD edi, edi
    pathReadBlockBody_0043edd8:
        SUB edi, ebx
    pathReadBlockBody_0043edda:
        MOV edx, dword ptr [edx + 0x18]
    pathReadBlockBody_0043eddd:
        MOV dword ptr [ebp - 0x18], edi
    pathReadBlockBody_0043ede0:
        LEA edi, [edi + edi]
    pathReadBlockBody_0043ede3:
        ADD edi, edi
    pathReadBlockBody_0043ede5:
        ADD edi, edi
    pathReadBlockBody_0043ede7:
        MOV dword ptr [ebp - 0x28], edi
    pathReadBlockBody_0043edea:
        MOV dword ptr [ebp - 0x14], edx
    pathReadBlockBody_0043eded:
        LEA edx, [edx + edi]
    pathReadBlockBody_0043edf0:
        FLD dword ptr [ebp - 0x20]
    pathReadBlockBody_0043edf3:
        FST dword ptr [edx + 0x60]
    pathReadBlockBody_0043edf6:
        FMUL st(0), st(0)
    pathReadBlockBody_0043edf8:
        FSTP dword ptr [edx + 0x64]
    pathReadBlockBody_0043edfb:
        MOV edi, dword ptr [ebp - 0xe4]
    pathReadBlockBody_0043ee01:
        FLD dword ptr [ebp - 0xe4]
    pathReadBlockBody_0043ee07:
        MOV dword ptr [edx + 0x24], edi
    pathReadBlockBody_0043ee0a:
        MOV eax, dword ptr [ebp - 0xe0]
    pathReadBlockBody_0043ee10:
        FLD dword ptr [ebp - 0xe0]
    pathReadBlockBody_0043ee16:
        MOV dword ptr [edx + 0x28], eax
    pathReadBlockBody_0043ee19:
        MOV ecx, dword ptr [ebp - 0xdc]
    pathReadBlockBody_0043ee1f:
        FLD dword ptr [ebp - 0xdc]
    pathReadBlockBody_0043ee25:
        MOV dword ptr [edx + 0x2c], ecx
    pathReadBlockBody_0043ee28:
        MOV dword ptr [edx + 0x8c], edi
    pathReadBlockBody_0043ee2e:
        MOV dword ptr [edx + 0x90], eax
    pathReadBlockBody_0043ee34:
        MOV dword ptr [edx + 0x94], ecx
    pathReadBlockBody_0043ee3a:
        MOV dword ptr [edx + 0x80], edi
    pathReadBlockBody_0043ee40:
        MOV dword ptr [edx + 0x84], eax
    pathReadBlockBody_0043ee46:
        MOV dword ptr [edx + 0x88], ecx
    pathReadBlockBody_0043ee4c:
        FLD dword ptr [ebp - 0xcc]
    pathReadBlockBody_0043ee52:
        MOV edi, dword ptr [ebp - 0xcc]
    pathReadBlockBody_0043ee58:
        FSUBRP st(3), st(0)
    pathReadBlockBody_0043ee5a:
        MOV dword ptr [edx + 0x30], edi
    pathReadBlockBody_0043ee5d:
        MOV edi, dword ptr [ebp - 0xc8]
    pathReadBlockBody_0043ee63:
        FLD dword ptr [ebp - 0xc8]
    pathReadBlockBody_0043ee69:
        FSUBRP st(2), st(0)
    pathReadBlockBody_0043ee6b:
        MOV dword ptr [edx + 0x34], edi
    pathReadBlockBody_0043ee6e:
        MOV edi, dword ptr [ebp - 0xc4]
    pathReadBlockBody_0043ee74:
        FLD dword ptr [ebp - 0xc4]
    pathReadBlockBody_0043ee7a:
        FSUBRP st(1), st(0)
    pathReadBlockBody_0043ee7c:
        MOV dword ptr [edx + 0x38], edi
    pathReadBlockBody_0043ee7f:
        MOV edi, dword ptr [ebp - 0x18]
    pathReadBlockBody_0043ee82:
        FXCH st(2)
    pathReadBlockBody_0043ee84:
        FST dword ptr [edx + 0x3c]
    pathReadBlockBody_0043ee87:
        FXCH st(1)
    pathReadBlockBody_0043ee89:
        FST dword ptr [edx + 0x40]
    pathReadBlockBody_0043ee8c:
        FXCH st(2)
    pathReadBlockBody_0043ee8e:
        FST dword ptr [edx + 0x44]
    pathReadBlockBody_0043ee91:
        FXCH st(1)
    pathReadBlockBody_0043ee93:
        FST dword ptr [edx + 0x48]
    pathReadBlockBody_0043ee96:
        FXCH st(2)
    pathReadBlockBody_0043ee98:
        FST dword ptr [edx + 0x4c]
    pathReadBlockBody_0043ee9b:
        FXCH st(2)
    pathReadBlockBody_0043ee9d:
        FMUL st(0), st(0)
    pathReadBlockBody_0043ee9f:
        FXCH st(2)
    pathReadBlockBody_0043eea1:
        FMUL st(0), st(0)
    pathReadBlockBody_0043eea3:
        FXCH st(1)
    pathReadBlockBody_0043eea5:
        FST dword ptr [edx + 0x50]
    pathReadBlockBody_0043eea8:
        FXCH st(1)
    pathReadBlockBody_0043eeaa:
        FADDP st(2), st(0)
    pathReadBlockBody_0043eeac:
        FMUL st(0), st(0)
    pathReadBlockBody_0043eeae:
        FADDP st(1), st(0)
    pathReadBlockBody_0043eeb0:
        FLD dword ptr [pathRegistryLiteral_008f9ce4]
    pathReadBlockBody_0043eeb6:
        FCOM st(1)
    pathReadBlockBody_0043eeb8:
        FNSTSW ax
    pathReadBlockBody_0043eeba:
        SAHF
    pathReadBlockBody_0043eebb:
        JBE pathReadBlockBody_0043eebf
    pathReadBlockBody_0043eebd:
        FST st(1)
    pathReadBlockBody_0043eebf:
        FSTP st(0)
    pathReadBlockBody_0043eec1:
        FLD st(0)
    pathReadBlockBody_0043eec3:
        FSQRT
    pathReadBlockBody_0043eec5:
        FXCH st(1)
    pathReadBlockBody_0043eec7:
        FST dword ptr [edx + 0x6c]
    pathReadBlockBody_0043eeca:
        FXCH st(1)
    pathReadBlockBody_0043eecc:
        FST dword ptr [edx + 0x68]
    pathReadBlockBody_0043eecf:
        FCOM dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043eed5:
        FNSTSW ax
    pathReadBlockBody_0043eed7:
        SAHF
    pathReadBlockBody_0043eed8:
        MOV edx, dword ptr [ebp - 0x14]
    pathReadBlockBody_0043eedb:
        JE pathReadBlockBody_0043f12a
    pathReadBlockBody_0043eee1:
        FSTP st(1)
    pathReadBlockBody_0043eee3:
        MOV eax, dword ptr [ebp - 0x28]
    pathReadBlockBody_0043eee6:
        LEA ecx, [edx + eax + 0x48]
    pathReadBlockBody_0043eeea:
        FLD dword ptr [ecx]
    pathReadBlockBody_0043eeec:
        FDIV st(0), st(1)
    pathReadBlockBody_0043eeee:
        FSTP dword ptr [ecx]
    pathReadBlockBody_0043eef0:
        FLD dword ptr [ecx + 4]
    pathReadBlockBody_0043eef3:
        FDIV st(0), st(1)
    pathReadBlockBody_0043eef5:
        FSTP dword ptr [ecx + 4]
    pathReadBlockBody_0043eef8:
        FLD dword ptr [ecx + 8]
    pathReadBlockBody_0043eefb:
        FDIVRP st(1), st(0)
    pathReadBlockBody_0043eefd:
        FSTP dword ptr [ecx + 8]
    pathReadBlockBody_0043ef00:
        FLD dword ptr [ecx + 0x24]
    pathReadBlockBody_0043ef03:
        FLD dword ptr [edx + edi*8 + 0x3c]
    pathReadBlockBody_0043ef07:
        FDIV st(0), st(1)
    pathReadBlockBody_0043ef09:
        FLD dword ptr [edx + edi*8 + 0x40]
    pathReadBlockBody_0043ef0d:
        FDIV st(0), st(2)
    pathReadBlockBody_0043ef0f:
        FLD dword ptr [edx + edi*8 + 0x44]
    pathReadBlockBody_0043ef13:
        FDIVRP st(3), st(0)
    pathReadBlockBody_0043ef15:
        FXCH st(1)
    pathReadBlockBody_0043ef17:
        FSTP dword ptr [edx + edi*8 + 0x54]
    pathReadBlockBody_0043ef1b:
        FSTP dword ptr [edx + edi*8 + 0x58]
    pathReadBlockBody_0043ef1f:
        FSTP dword ptr [edx + edi*8 + 0x5c]
    pathReadBlockBody_0043ef23:
        FLD dword ptr [edx + edi*8 + 0x30]
    pathReadBlockBody_0043ef27:
        FLD dword ptr [edx + edi*8 + 0x80]
    pathReadBlockBody_0043ef2e:
        FCOM st(1)
    pathReadBlockBody_0043ef30:
        FNSTSW ax
    pathReadBlockBody_0043ef32:
        SAHF
    pathReadBlockBody_0043ef33:
        JA pathReadBlockBody_0043ef37
    pathReadBlockBody_0043ef35:
        FST st(1)
    pathReadBlockBody_0043ef37:
        FSTP st(0)
    pathReadBlockBody_0043ef39:
        FLD dword ptr [edx + edi*8 + 0x30]
    pathReadBlockBody_0043ef3d:
        FLD dword ptr [edx + edi*8 + 0x8c]
    pathReadBlockBody_0043ef44:
        FCOM st(1)
    pathReadBlockBody_0043ef46:
        FNSTSW ax
    pathReadBlockBody_0043ef48:
        SAHF
    pathReadBlockBody_0043ef49:
        JB pathReadBlockBody_0043ef4d
    pathReadBlockBody_0043ef4b:
        FST st(1)
    pathReadBlockBody_0043ef4d:
        FSTP st(0)
    pathReadBlockBody_0043ef4f:
        FLD dword ptr [edx + edi*8 + 0x34]
    pathReadBlockBody_0043ef53:
        FLD dword ptr [edx + edi*8 + 0x84]
    pathReadBlockBody_0043ef5a:
        FCOM st(1)
    pathReadBlockBody_0043ef5c:
        FNSTSW ax
    pathReadBlockBody_0043ef5e:
        SAHF
    pathReadBlockBody_0043ef5f:
        JA pathReadBlockBody_0043ef63
    pathReadBlockBody_0043ef61:
        FST st(1)
    pathReadBlockBody_0043ef63:
        FSTP st(0)
    pathReadBlockBody_0043ef65:
        FLD dword ptr [edx + edi*8 + 0x34]
    pathReadBlockBody_0043ef69:
        FLD dword ptr [edx + edi*8 + 0x90]
    pathReadBlockBody_0043ef70:
        FCOM st(1)
    pathReadBlockBody_0043ef72:
        FNSTSW ax
    pathReadBlockBody_0043ef74:
        SAHF
    pathReadBlockBody_0043ef75:
        JB pathReadBlockBody_0043ef79
    pathReadBlockBody_0043ef77:
        FST st(1)
    pathReadBlockBody_0043ef79:
        FSTP st(0)
    pathReadBlockBody_0043ef7b:
        FLD dword ptr [edx + edi*8 + 0x38]
    pathReadBlockBody_0043ef7f:
        FLD dword ptr [edx + edi*8 + 0x88]
    pathReadBlockBody_0043ef86:
        FCOM st(1)
    pathReadBlockBody_0043ef88:
        FNSTSW ax
    pathReadBlockBody_0043ef8a:
        SAHF
    pathReadBlockBody_0043ef8b:
        JA pathReadBlockBody_0043ef8f
    pathReadBlockBody_0043ef8d:
        FST st(1)
    pathReadBlockBody_0043ef8f:
        FSTP st(0)
    pathReadBlockBody_0043ef91:
        FLD dword ptr [edx + edi*8 + 0x38]
    pathReadBlockBody_0043ef95:
        FLD dword ptr [edx + edi*8 + 0x94]
    pathReadBlockBody_0043ef9c:
        FCOM st(1)
    pathReadBlockBody_0043ef9e:
        FNSTSW ax
    pathReadBlockBody_0043efa0:
        SAHF
    pathReadBlockBody_0043efa1:
        JB pathReadBlockBody_0043efa5
    pathReadBlockBody_0043efa3:
        FST st(1)
    pathReadBlockBody_0043efa5:
        FSTP st(0)
    pathReadBlockBody_0043efa7:
        FLD dword ptr [edx + edi*8 + 0x60]
    pathReadBlockBody_0043efab:
        FSUB st(6), st(0)
    pathReadBlockBody_0043efad:
        FSUB st(4), st(0)
    pathReadBlockBody_0043efaf:
        FSUBP st(2), st(0)
    pathReadBlockBody_0043efb1:
        FXCH st(5)
    pathReadBlockBody_0043efb3:
        FSTP dword ptr [edx + edi*8 + 0x80]
    pathReadBlockBody_0043efba:
        FXCH st(2)
    pathReadBlockBody_0043efbc:
        FSTP dword ptr [edx + edi*8 + 0x84]
    pathReadBlockBody_0043efc3:
        FXCH st(1)
    pathReadBlockBody_0043efc5:
        FSTP dword ptr [edx + edi*8 + 0x88]
    pathReadBlockBody_0043efcc:
        FLD dword ptr [edx + edi*8 + 0x60]
    pathReadBlockBody_0043efd0:
        FADD st(2), st(0)
    pathReadBlockBody_0043efd2:
        FADD st(1), st(0)
    pathReadBlockBody_0043efd4:
        FADDP st(3), st(0)
    pathReadBlockBody_0043efd6:
        FXCH st(1)
    pathReadBlockBody_0043efd8:
        FSTP dword ptr [edx + edi*8 + 0x8c]
    pathReadBlockBody_0043efdf:
        FSTP dword ptr [edx + edi*8 + 0x90]
    pathReadBlockBody_0043efe6:
        FSTP dword ptr [edx + edi*8 + 0x94]
    pathReadBlockBody_0043efed:
        FLD dword ptr [ecx]
    pathReadBlockBody_0043efef:
        FCHS
    pathReadBlockBody_0043eff1:
        FLD dword ptr [ecx + 4]
    pathReadBlockBody_0043eff4:
        FCHS
    pathReadBlockBody_0043eff6:
        FLD dword ptr [ecx + 8]
    pathReadBlockBody_0043eff9:
        FCHS
    pathReadBlockBody_0043effb:
        FXCH st(2)
    pathReadBlockBody_0043effd:
        FMUL dword ptr [edx + edi*8 + 0x24]
    pathReadBlockBody_0043f001:
        FXCH st(1)
    pathReadBlockBody_0043f003:
        FMUL dword ptr [edx + edi*8 + 0x28]
    pathReadBlockBody_0043f007:
        FADDP st(1), st(0)
    pathReadBlockBody_0043f009:
        FXCH st(1)
    pathReadBlockBody_0043f00b:
        FMUL dword ptr [edx + edi*8 + 0x2c]
    pathReadBlockBody_0043f00f:
        FADDP st(1), st(0)
    pathReadBlockBody_0043f011:
        FSTP dword ptr [edx + edi*8 + 0x78]
    pathReadBlockBody_0043f015:
        FLD dword ptr [ecx]
    pathReadBlockBody_0043f017:
        FMUL dword ptr [edx + edi*8 + 0x30]
    pathReadBlockBody_0043f01b:
        FLD dword ptr [ecx + 4]
    pathReadBlockBody_0043f01e:
        FMUL dword ptr [edx + edi*8 + 0x34]
    pathReadBlockBody_0043f022:
        FADDP st(1), st(0)
    pathReadBlockBody_0043f024:
        FLD dword ptr [ecx + 8]
    pathReadBlockBody_0043f027:
        FMUL dword ptr [edx + edi*8 + 0x38]
    pathReadBlockBody_0043f02b:
        FADDP st(1), st(0)
    pathReadBlockBody_0043f02d:
        FSTP dword ptr [edx + edi*8 + 0x7c]
    pathReadBlockBody_0043f031:
        INC dword ptr [ebp - 0x34]
    pathReadBlockBody_0043f034:
        INC ebx
    pathReadBlockBody_0043f035:
        CMP ebx, dword ptr [ebp - 0xb8]
    pathReadBlockBody_0043f03b:
        JL pathReadBlockBody_0043ed3a
    pathReadBlockBody_0043f041:
        JMP pathReadBlockBody_0043ece1
    pathReadBlockBody_0043f046:
        PUSH eax
        MOV eax, dword ptr [pathRegistryCell]
        MOV edx, dword ptr [eax]
        POP eax
    pathReadBlockBody_0043f04c:
        MOV eax, dword ptr [ebp - 0x34]
    pathReadBlockBody_0043f04f:
        CMP eax, dword ptr [edx + 0x14]
    pathReadBlockBody_0043f052:
        JNE pathReadBlockBody_0043f0fd
    pathReadBlockBody_0043f058:
        MOV eax, dword ptr [ebp - 0x38]
    pathReadBlockBody_0043f05b:
        TEST eax, eax
    pathReadBlockBody_0043f05d:
        JE pathReadBlockBody_0043f076
    pathReadBlockBody_0043f05f:
        PUSH 1
    pathReadBlockBody_0043f061:
        MOV ecx, eax
    pathReadBlockBody_0043f063:
        PUSH offset pathRegistryString_009be034
    pathReadBlockBody_0043f068:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathBlockBool
    pathReadBlockBody_0043f06d:
        PUSH eax
        MOV eax, dword ptr [pathRegistryCell]
        MOV edx, dword ptr [eax]
        POP eax
    pathReadBlockBody_0043f073:
        MOV byte ptr [edx + 0x20], al
    pathReadBlockBody_0043f076:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathReadBlockBody_0043f07d:
        XOR eax, eax
    pathReadBlockBody_0043f07f:
        CMP dword ptr [ebp - 0xb8], 0
    pathReadBlockBody_0043f086:
        MOV dword ptr [ebp - 0x24], eax
    pathReadBlockBody_0043f089:
        JLE pathReadBlockBody_0043f0d0
    pathReadBlockBody_0043f08b:
        MOV eax, dword ptr [ebp - 0x24]
    pathReadBlockBody_0043f08e:
        LEA edx, [eax + eax]
    pathReadBlockBody_0043f091:
        ADD edx, edx
    pathReadBlockBody_0043f093:
        ADD edx, edx
    pathReadBlockBody_0043f095:
        ADD edx, edx
    pathReadBlockBody_0043f097:
        ADD edx, dword ptr [ebp - 0xb4]
    pathReadBlockBody_0043f09d:
        MOV dword ptr [ebp - 0x60], edx
    pathReadBlockBody_0043f0a0:
        MOV dword ptr [ebp - 4], 8
    pathReadBlockBody_0043f0a7:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathReadBlockBody_0043f0ae:
        MOV eax, dword ptr [ebp - 0x60]
    pathReadBlockBody_0043f0b1:
        MOV edx, dword ptr [eax + 8]
    pathReadBlockBody_0043f0b4:
        TEST edx, edx
    pathReadBlockBody_0043f0b6:
        JE pathReadBlockBody_0043f0c1
    pathReadBlockBody_0043f0b8:
        MOV ecx, dword ptr [eax + 0xc]
    pathReadBlockBody_0043f0bb:
        MOV eax, dword ptr [ecx]
    pathReadBlockBody_0043f0bd:
        PUSH edx
    pathReadBlockBody_0043f0be:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathReadBlockBody_0043f0c1:
        MOV eax, dword ptr [ebp - 0x24]
    pathReadBlockBody_0043f0c4:
        INC eax
    pathReadBlockBody_0043f0c5:
        CMP eax, dword ptr [ebp - 0xb8]
    pathReadBlockBody_0043f0cb:
        MOV dword ptr [ebp - 0x24], eax
    pathReadBlockBody_0043f0ce:
        JL pathReadBlockBody_0043f08b
    pathReadBlockBody_0043f0d0:
        MOV eax, dword ptr [ebp - 0xb4]
    pathReadBlockBody_0043f0d6:
        TEST eax, eax
    pathReadBlockBody_0043f0d8:
        JE pathReadBlockBody_0043f0e6
    pathReadBlockBody_0043f0da:
        MOV ecx, dword ptr [ebp - 0xb0]
    pathReadBlockBody_0043f0e0:
        MOV edx, dword ptr [ecx]
    pathReadBlockBody_0043f0e2:
        PUSH eax
    pathReadBlockBody_0043f0e3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathReadBlockBody_0043f0e6:
        MOV edi, dword ptr [ebp - 0x48]
    pathReadBlockBody_0043f0e9:
        MOV esi, dword ptr [ebp - 0x44]
    pathReadBlockBody_0043f0ec:
        MOV ebx, dword ptr [ebp - 0x40]
    pathReadBlockBody_0043f0ef:
    pathReadBlockBody_0043f0f2:
    pathReadBlockBody_0043f0f9:
        MOV esp, ebp
    pathReadBlockBody_0043f0fb:
        POP ebp
    pathReadBlockBody_0043f0fc:
        RET
    pathReadBlockBody_0043f0fd:
        MOV ecx, offset pathRegistryString_009c4350
    pathReadBlockBody_0043f102:
        MOV edx, 0x3df
    pathReadBlockBody_0043f107:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathDiagnosticContext
    pathReadBlockBody_0043f10c:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathReadBlockBody_0043f111:
        MOV edx, dword ptr [ebp - 0x34]
    pathReadBlockBody_0043f114:
        PUSH dword ptr [eax + 0x14]
    pathReadBlockBody_0043f117:
        PUSH edx
    pathReadBlockBody_0043f118:
        PUSH offset pathRegistryString_009c43c0
    pathReadBlockBody_0043f11d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathDiagnostic
    pathReadBlockBody_0043f122:
        ADD esp, 0xc
    pathReadBlockBody_0043f125:
        JMP pathReadBlockBody_0043f058
    pathReadBlockBody_0043f12a:
        FSTP st(0)
    pathReadBlockBody_0043f12c:
        MOV dword ptr [edx + edi*8 + 0x48], 0x3f800000
    pathReadBlockBody_0043f134:
        XOR eax, eax
    pathReadBlockBody_0043f136:
        MOV dword ptr [edx + edi*8 + 0x4c], eax
    pathReadBlockBody_0043f13a:
        XOR eax, eax
    pathReadBlockBody_0043f13c:
        MOV dword ptr [edx + edi*8 + 0x50], eax
    pathReadBlockBody_0043f140:
        MOV eax, dword ptr [ebp - 0x28]
    pathReadBlockBody_0043f143:
        LEA ecx, [edx + eax + 0x48]
    pathReadBlockBody_0043f147:
        JMP pathReadBlockBody_0043ef03
    pathReadBlockBody_0043f14c:
        MOV eax, offset pathRegistryString_009bc520
    pathReadBlockBody_0043f151:
        JMP pathReadBlockBody_0043ed5a
    pathReadBlockBody_0043f156:
        FSTP st(0)
    pathReadBlockBody_0043f158:
        XOR ecx, ecx
    pathReadBlockBody_0043f15a:
        MOV dword ptr [edx + 0x44], ecx
    pathReadBlockBody_0043f15d:
        JMP pathReadBlockBody_0043ec19
    pathReadBlockBody_0043f162:
        FSTP st(2)
    pathReadBlockBody_0043f164:
        FSTP st(2)
    pathReadBlockBody_0043f166:
        FSTP st(2)
    pathReadBlockBody_0043f168:
        FSTP st(0)
    pathReadBlockBody_0043f16a:
        FLD dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043f170:
        FLD dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043f176:
        FLD dword ptr [pathRegistryLiteral_008f9ce0]
    pathReadBlockBody_0043f17c:
        FXCH st(2)
    pathReadBlockBody_0043f17e:
        FXCH st(1)
    pathReadBlockBody_0043f180:
        FXCH st(3)
    pathReadBlockBody_0043f182:
        JMP pathReadBlockBody_0043ebd1
    pathReadBlockBody_0043f187:
        LEA ecx, [ebx + 8]
    pathReadBlockBody_0043f18a:
        LEA esi, [ebx + 4]
    pathReadBlockBody_0043f18d:
        LEA eax, [ebp - 0x4c]
    pathReadBlockBody_0043f190:
        PUSH 8
    pathReadBlockBody_0043f192:
        MOV edx, ebx
    pathReadBlockBody_0043f194:
        PUSH eax
    pathReadBlockBody_0043f195:
        PUSH 4
    pathReadBlockBody_0043f197:
        PUSH 1
    pathReadBlockBody_0043f199:
        PUSH dword ptr [ebx + 4]
    pathReadBlockBody_0043f19c:
        PUSH dword ptr [ebx + 0xc]
    pathReadBlockBody_0043f19f:
        PUSH esi
    pathReadBlockBody_0043f1a0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathReadBlockBody_0043f1a5:
        JMP pathReadBlockBody_0043ece1
    pathReadBlockBody_0043f1aa:
        LEA eax, [ebp - 0xac]
    pathReadBlockBody_0043f1b0:
        MOV dword ptr [ebp - 0x58], eax
    pathReadBlockBody_0043f1b3:
        MOV dword ptr [ebp - 4], 6
    pathReadBlockBody_0043f1ba:
        MOV dword ptr [ebp - 4], 0
    pathReadBlockBody_0043f1c1:
        MOV eax, dword ptr [ebp - 0xa4]
    pathReadBlockBody_0043f1c7:
        TEST eax, eax
    pathReadBlockBody_0043f1c9:
        JE pathReadBlockBody_0043e970
    pathReadBlockBody_0043f1cf:
        MOV ecx, dword ptr [ebp - 0xa0]
    pathReadBlockBody_0043f1d5:
        MOV edx, dword ptr [ecx]
    pathReadBlockBody_0043f1d7:
        PUSH eax
    pathReadBlockBody_0043f1d8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathReadBlockBody_0043f1db:
        JMP pathReadBlockBody_0043e970
    pathReadBlockBody_0043f1e0:
        LEA ebx, [ebp - 0xb8]
    pathReadBlockBody_0043f1e6:
        MOV eax, dword ptr [ebp - 0x18]
    pathReadBlockBody_0043f1e9:
        LEA ecx, [ebp - 0xb4]
    pathReadBlockBody_0043f1ef:
        PUSH 8
    pathReadBlockBody_0043f1f1:
        LEA edx, [ebp - 0xbc]
    pathReadBlockBody_0043f1f7:
        PUSH eax
    pathReadBlockBody_0043f1f8:
        PUSH 0x10
    pathReadBlockBody_0043f1fa:
        PUSH 1
    pathReadBlockBody_0043f1fc:
        PUSH dword ptr [ebp - 0xb8]
    pathReadBlockBody_0043f202:
        PUSH dword ptr [ebp - 0xb0]
    pathReadBlockBody_0043f208:
        PUSH ebx
    pathReadBlockBody_0043f209:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 252]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathReadBlockBody_0043f20e:
        MOV dword ptr [ebp - 0x1c], eax
    pathReadBlockBody_0043f211:
        TEST eax, eax
    pathReadBlockBody_0043f213:
        JL pathReadBlockBody_0043f1aa
    pathReadBlockBody_0043f215:
        JMP pathReadBlockBody_0043e8b2
    pathReadBlockBody_0043f21a:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathReadBlockBody_0043f21f:
        JMP pathReadBlockBody_0043e999
    pathReadBlockBody_008a78e6:
        FSTP st(0)
    pathReadBlockBody_008a78e8:
        JMP pathReadBlockBody_0043ece1
    }
}
__declspec(naked) void __fastcall pathGenerateSelectedBody(void*, PathKernelLifetime*) { //0043f224
    __asm {
    pathGenerateSelectedBody_0043f224:
        PUSH ebp
    pathGenerateSelectedBody_0043f225:
        MOV ebp, esp
    pathGenerateSelectedBody_0043f227:
    pathGenerateSelectedBody_0043f229:
    pathGenerateSelectedBody_0043f22e:
    pathGenerateSelectedBody_0043f234:
    pathGenerateSelectedBody_0043f235:
    pathGenerateSelectedBody_0043f23c:
        SUB esp, 52
        MOV dword ptr [ebp - 4], 0xffffffff
        MOV dword ptr [ebp - 52], edx
    pathGenerateSelectedBody_0043f23f:
        MOV dword ptr [ebp - 0x10], esp
    pathGenerateSelectedBody_0043f242:
        MOV dword ptr [ebp - 0x20], edi
    pathGenerateSelectedBody_0043f245:
        MOV dword ptr [ebp - 0x1c], esi
    pathGenerateSelectedBody_0043f248:
        MOV dword ptr [ebp - 0x18], ebx
    pathGenerateSelectedBody_0043f24b:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathGenerateSelectedBody_0043f251:
        MOV dword ptr [ebp - 0x28], 0
    pathGenerateSelectedBody_0043f258:
        MOV eax, dword ptr [ecx]
    pathGenerateSelectedBody_0043f25a:
        PUSH 0x28
    pathGenerateSelectedBody_0043f25c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathGenerateSelectedBody_0043f25f:
        MOV dword ptr [ebp - 0x14], eax
    pathGenerateSelectedBody_0043f262:
        MOV dword ptr [ebp - 0x30], eax
    pathGenerateSelectedBody_0043f265:
        MOV dword ptr [ebp - 0x2c], 0
    pathGenerateSelectedBody_0043f26c:
        MOV dword ptr [ebp - 4], 0
    pathGenerateSelectedBody_0043f273:
        TEST eax, eax
    pathGenerateSelectedBody_0043f275:
        JE pathGenerateSelectedBody_0043f293
    pathGenerateSelectedBody_0043f277:
        MOV eax, 1
    pathGenerateSelectedBody_0043f27c:
        MOV ecx, dword ptr [ebp - 0x14]
    pathGenerateSelectedBody_0043f27f:
        MOV dword ptr [ebp - 0x28], eax
    pathGenerateSelectedBody_0043f282:
        MOV dword ptr [ebp - 0x2c], eax
    pathGenerateSelectedBody_0043f285:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathConstructResource
    pathGenerateSelectedBody_0043f28a:
        MOV dword ptr [ebp - 0x28], 0
    pathGenerateSelectedBody_0043f291:
        JMP pathGenerateSelectedBody_0043f298
    pathGenerateSelectedBody_0043f293:
        XOR eax, eax
    pathGenerateSelectedBody_0043f295:
        MOV dword ptr [ebp - 0x14], eax
    pathGenerateSelectedBody_0043f298:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathGenerateSelectedBody_0043f29f:
        MOV eax, dword ptr [ebp - 0x14]
    pathGenerateSelectedBody_0043f2a2:
        PUSH eax
        MOV eax, dword ptr [pathRegistryCell]
        MOV edx, dword ptr [eax]
        POP eax
    pathGenerateSelectedBody_0043f2a8:
        MOV dword ptr [ebp - 0x24], eax
    pathGenerateSelectedBody_0043f2ab:
        MOV ebx, dword ptr [edx + 0x58]
    pathGenerateSelectedBody_0043f2ae:
        MOV ecx, dword ptr [edx + 8]
    pathGenerateSelectedBody_0043f2b1:
        MOV ebx, dword ptr [ecx + ebx*4]
    pathGenerateSelectedBody_0043f2b4:
        PUSH 0
    pathGenerateSelectedBody_0043f2b6:
        MOV ecx, dword ptr [ebp - 0x14]
    pathGenerateSelectedBody_0043f2b9:
        PUSH ebx
    pathGenerateSelectedBody_0043f2ba:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathAppendPiece
    pathGenerateSelectedBody_0043f2bf:
        MOV eax, dword ptr [ebx]
    pathGenerateSelectedBody_0043f2c1:
        MOV ecx, ebx
    pathGenerateSelectedBody_0043f2c3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathGenerateSelectedBody_0043f2c6:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathGenerateSelectedBody_0043f2cc:
        LEA esi, [eax + eax*8]
    pathGenerateSelectedBody_0043f2cf:
        MOV edi, dword ptr [ecx + 0x30]
    pathGenerateSelectedBody_0043f2d2:
        MOV ebx, dword ptr [edi + esi*8 + 0x14]
    pathGenerateSelectedBody_0043f2d6:
        TEST ebx, ebx
    pathGenerateSelectedBody_0043f2d8:
        JE pathGenerateSelectedBody_0043f314
    pathGenerateSelectedBody_0043f2da:
        PUSH edx
        MOV edx, dword ptr [pathRandomCell]
        IMUL eax, dword ptr [edx], 0x41c64e6d
        POP edx
    pathGenerateSelectedBody_0043f2e4:
        ADD eax, 0x3039
    pathGenerateSelectedBody_0043f2e9:
        XOR edx, edx
    pathGenerateSelectedBody_0043f2eb:
        PUSH edx
        MOV edx, dword ptr [pathRandomCell]
        MOV dword ptr [edx], eax
        POP edx
    pathGenerateSelectedBody_0043f2f0:
        SHR eax, 0x10
    pathGenerateSelectedBody_0043f2f3:
        AND eax, 0x7fff
    pathGenerateSelectedBody_0043f2f8:
        IDIV ebx
    pathGenerateSelectedBody_0043f2fa:
        MOV ebx, dword ptr [edi + esi*8 + 0x18]
    pathGenerateSelectedBody_0043f2fe:
        MOV ebx, dword ptr [ebx + edx*4]
    pathGenerateSelectedBody_0043f301:
        MOV edi, dword ptr [ecx + 0x58]
    pathGenerateSelectedBody_0043f304:
        MOV esi, dword ptr [ecx + 8]
    pathGenerateSelectedBody_0043f307:
        CMP ebx, dword ptr [esi + edi*4]
    pathGenerateSelectedBody_0043f30a:
        JE pathGenerateSelectedBody_0043f314
    pathGenerateSelectedBody_0043f30c:
        MOV eax, dword ptr [ebp - 0x24]
    pathGenerateSelectedBody_0043f30f:
        MOV dword ptr [ebp - 0x14], eax
    pathGenerateSelectedBody_0043f312:
        JMP pathGenerateSelectedBody_0043f2b4
    pathGenerateSelectedBody_0043f314:
        MOV ebx, dword ptr [ebp - 0x24]
    pathGenerateSelectedBody_0043f317:
        MOV edi, dword ptr [ebx + 4]
    pathGenerateSelectedBody_0043f31a:
        CMP edi, dword ptr [ebx + 0x10]
    pathGenerateSelectedBody_0043f31d:
        JG pathGenerateSelectedBody_0043f324
    pathGenerateSelectedBody_0043f31f:
        MOV dword ptr [ebx + 0x14], edi
    pathGenerateSelectedBody_0043f322:
        JMP pathGenerateSelectedBody_0043f353
    pathGenerateSelectedBody_0043f324:
        MOV ecx, dword ptr [ebx + 0x1c]
    pathGenerateSelectedBody_0043f327:
        LEA eax, [edi + edi]
    pathGenerateSelectedBody_0043f32a:
        ADD eax, eax
    pathGenerateSelectedBody_0043f32c:
        MOV dword ptr [ebp - 0x14], ecx
    pathGenerateSelectedBody_0043f32f:
        MOV edx, dword ptr [ecx]
    pathGenerateSelectedBody_0043f331:
        PUSH eax
    pathGenerateSelectedBody_0043f332:
        PUSH dword ptr [ebx + 0x18]
    pathGenerateSelectedBody_0043f335:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathGenerateSelectedBody_0043f338:
        MOV esi, eax
    pathGenerateSelectedBody_0043f33a:
        MOV ecx, dword ptr [ebp - 0x14]
    pathGenerateSelectedBody_0043f33d:
        MOV edx, dword ptr [ecx]
    pathGenerateSelectedBody_0043f33f:
        PUSH esi
    pathGenerateSelectedBody_0043f340:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateSelectedBody_0043f343:
        TEST esi, esi
    pathGenerateSelectedBody_0043f345:
        JE pathGenerateSelectedBody_0043f353
    pathGenerateSelectedBody_0043f347:
        MOV dword ptr [ebx + 0x14], edi
    pathGenerateSelectedBody_0043f34a:
        SHR eax, 2
    pathGenerateSelectedBody_0043f34d:
        MOV dword ptr [ebx + 0x10], eax
    pathGenerateSelectedBody_0043f350:
        MOV dword ptr [ebx + 0x18], esi
    pathGenerateSelectedBody_0043f353:
        FLD dword ptr [pathRegistryLiteral_008f9cf0]
    pathGenerateSelectedBody_0043f359:
        XOR esi, esi
    pathGenerateSelectedBody_0043f35b:
        CMP dword ptr [ebx + 0x14], 0
    pathGenerateSelectedBody_0043f35f:
        MOV dword ptr [ebx + 0x20], 0
    pathGenerateSelectedBody_0043f366:
        JLE pathGenerateSelectedBody_008a791a
    pathGenerateSelectedBody_0043f36c:
        MOV eax, dword ptr [ebx + 0x18]
    pathGenerateSelectedBody_0043f36f:
        FSTP dword ptr [eax + esi*4]
    pathGenerateSelectedBody_0043f372:
        MOV edx, dword ptr [ebx + 8]
    pathGenerateSelectedBody_0043f375:
        MOV ecx, dword ptr [edx + esi*4]
    pathGenerateSelectedBody_0043f378:
        MOV edi, dword ptr [ecx]
    pathGenerateSelectedBody_0043f37a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 4]
    pathGenerateSelectedBody_0043f37d:
        FLD dword ptr [ebx + 0x20]
    pathGenerateSelectedBody_0043f380:
        FADDP st(1), st(0)
    pathGenerateSelectedBody_0043f382:
        INC esi
    pathGenerateSelectedBody_0043f383:
        FST dword ptr [ebx + 0x20]
    pathGenerateSelectedBody_0043f386:
        CMP esi, dword ptr [ebx + 0x14]
    pathGenerateSelectedBody_0043f389:
        JL pathGenerateSelectedBody_0043f36c
    pathGenerateSelectedBody_0043f38b:
        FSTP st(0)
    pathGenerateSelectedBody_0043f38d:
        MOV ecx, dword ptr [ebp - 0x24]
    pathGenerateSelectedBody_0043f390:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathRetainResource
    pathGenerateSelectedBody_0043f395:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateSelectedBody_0043f39b:
        LEA ebx, [esi + 0x38]
    pathGenerateSelectedBody_0043f39e:
        MOV ecx, dword ptr [esi + 0x3c]
    pathGenerateSelectedBody_0043f3a1:
        LEA edx, [ecx + 1]
    pathGenerateSelectedBody_0043f3a4:
        MOV eax, dword ptr [esi + 0x38]
    pathGenerateSelectedBody_0043f3a7:
        CMP edx, eax
    pathGenerateSelectedBody_0043f3a9:
        JG pathGenerateSelectedBody_0043f3c0
    pathGenerateSelectedBody_0043f3ab:
        ADD ecx, ecx
    pathGenerateSelectedBody_0043f3ad:
        ADD ecx, ecx
    pathGenerateSelectedBody_0043f3af:
        ADD ecx, dword ptr [esi + 0x40]
    pathGenerateSelectedBody_0043f3b2:
        MOV eax, dword ptr [ebp - 0x24]
    pathGenerateSelectedBody_0043f3b5:
        MOV dword ptr [ecx], eax
    pathGenerateSelectedBody_0043f3b7:
        MOV edx, dword ptr [esi + 0x3c]
    pathGenerateSelectedBody_0043f3ba:
        INC edx
    pathGenerateSelectedBody_0043f3bb:
        MOV dword ptr [esi + 0x3c], edx
    pathGenerateSelectedBody_0043f3be:
        JMP pathGenerateSelectedBody_0043f41c
    pathGenerateSelectedBody_0043f3c0:
        JLE pathGenerateSelectedBody_0043f3dc
    pathGenerateSelectedBody_0043f3c2:
        ADD ecx, 8
    pathGenerateSelectedBody_0043f3c5:
        MOV eax, 0x80000001
    pathGenerateSelectedBody_0043f3ca:
        IMUL ecx
    pathGenerateSelectedBody_0043f3cc:
        ADD edx, ecx
    pathGenerateSelectedBody_0043f3ce:
        SAR edx, 2
    pathGenerateSelectedBody_0043f3d1:
        SAR ecx, 0x1f
    pathGenerateSelectedBody_0043f3d4:
        SUB edx, ecx
    pathGenerateSelectedBody_0043f3d6:
        ADD edx, edx
    pathGenerateSelectedBody_0043f3d8:
        ADD edx, edx
    pathGenerateSelectedBody_0043f3da:
        ADD edx, edx
    pathGenerateSelectedBody_0043f3dc:
        MOV ecx, dword ptr [esi + 0x44]
    pathGenerateSelectedBody_0043f3df:
        ADD edx, edx
    pathGenerateSelectedBody_0043f3e1:
        ADD edx, edx
    pathGenerateSelectedBody_0043f3e3:
        MOV dword ptr [ebp - 0x14], ecx
    pathGenerateSelectedBody_0043f3e6:
        MOV eax, dword ptr [ecx]
    pathGenerateSelectedBody_0043f3e8:
        PUSH edx
    pathGenerateSelectedBody_0043f3e9:
        PUSH dword ptr [esi + 0x40]
    pathGenerateSelectedBody_0043f3ec:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathGenerateSelectedBody_0043f3ef:
        MOV edi, eax
    pathGenerateSelectedBody_0043f3f1:
        MOV ecx, dword ptr [ebp - 0x14]
    pathGenerateSelectedBody_0043f3f4:
        MOV edx, dword ptr [ecx]
    pathGenerateSelectedBody_0043f3f6:
        PUSH edi
    pathGenerateSelectedBody_0043f3f7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateSelectedBody_0043f3fa:
        TEST edi, edi
    pathGenerateSelectedBody_0043f3fc:
        JE pathGenerateSelectedBody_0043f433
    pathGenerateSelectedBody_0043f3fe:
        SHR eax, 2
    pathGenerateSelectedBody_0043f401:
        MOV edx, dword ptr [esi + 0x3c]
    pathGenerateSelectedBody_0043f404:
        MOV dword ptr [esi + 0x38], eax
    pathGenerateSelectedBody_0043f407:
        MOV dword ptr [esi + 0x40], edi
    pathGenerateSelectedBody_0043f40a:
        ADD edx, edx
    pathGenerateSelectedBody_0043f40c:
        ADD edx, edx
    pathGenerateSelectedBody_0043f40e:
        ADD edx, edi
    pathGenerateSelectedBody_0043f410:
        MOV eax, dword ptr [ebp - 0x24]
    pathGenerateSelectedBody_0043f413:
        MOV dword ptr [edx], eax
    pathGenerateSelectedBody_0043f415:
        MOV edx, dword ptr [esi + 0x3c]
    pathGenerateSelectedBody_0043f418:
        INC edx
    pathGenerateSelectedBody_0043f419:
        MOV dword ptr [esi + 0x3c], edx
    pathGenerateSelectedBody_0043f41c:
        MOV edi, dword ptr [ebp - 0x20]
    pathGenerateSelectedBody_0043f41f:
        MOV esi, dword ptr [ebp - 0x1c]
    pathGenerateSelectedBody_0043f422:
        MOV ebx, dword ptr [ebp - 0x18]
    pathGenerateSelectedBody_0043f425:
    pathGenerateSelectedBody_0043f428:
    pathGenerateSelectedBody_0043f42f:
        MOV esp, ebp
    pathGenerateSelectedBody_0043f431:
        POP ebp
    pathGenerateSelectedBody_0043f432:
        RET
    pathGenerateSelectedBody_0043f433:
        LEA ecx, [esi + 0x40]
    pathGenerateSelectedBody_0043f436:
        LEA edi, [esi + 0x3c]
    pathGenerateSelectedBody_0043f439:
        LEA eax, [ebp - 0x24]
    pathGenerateSelectedBody_0043f43c:
        PUSH 8
    pathGenerateSelectedBody_0043f43e:
        MOV edx, ebx
    pathGenerateSelectedBody_0043f440:
        PUSH eax
    pathGenerateSelectedBody_0043f441:
        PUSH 4
    pathGenerateSelectedBody_0043f443:
        PUSH 1
    pathGenerateSelectedBody_0043f445:
        PUSH dword ptr [esi + 0x3c]
    pathGenerateSelectedBody_0043f448:
        PUSH dword ptr [esi + 0x44]
    pathGenerateSelectedBody_0043f44b:
        PUSH edi
    pathGenerateSelectedBody_0043f44c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 52]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathGenerateSelectedBody_0043f451:
        JMP pathGenerateSelectedBody_0043f41c
    pathGenerateSelectedBody_008a791a:
        FSTP st(0)
    pathGenerateSelectedBody_008a791c:
        JMP pathGenerateSelectedBody_0043f38d
    }
}
__declspec(naked) std::uint32_t __fastcall pathAppendPieceBody(NativeScorePath*, void*, NativeScorePathSegment*, std::uint8_t, PathKernelLifetime*) { //0043f454
    __asm {
    pathAppendPieceBody_0043f454:
        PUSH ebx
    pathAppendPieceBody_0043f455:
        MOV ebx, esp
    pathAppendPieceBody_0043f457:
        AND esp, 0xffffffe0
    pathAppendPieceBody_0043f45a:
        PUSH ebp
    pathAppendPieceBody_0043f45b:
        PUSH ebp
    pathAppendPieceBody_0043f45c:
        MOV ebp, dword ptr [ebx + 4]
    pathAppendPieceBody_0043f45f:
        MOV dword ptr [esp + 4], ebp
    pathAppendPieceBody_0043f463:
        MOV ebp, esp
    pathAppendPieceBody_0043f465:
    pathAppendPieceBody_0043f467:
    pathAppendPieceBody_0043f46c:
    pathAppendPieceBody_0043f472:
    pathAppendPieceBody_0043f473:
    pathAppendPieceBody_0043f47a:
        SUB esp, 540
        MOV dword ptr [ebp - 4], 0xffffffff
        PUSH eax
        MOV eax, dword ptr [ebx + 0x10]
        MOV dword ptr [ebp - 540], eax
        POP eax
    pathAppendPieceBody_0043f480:
        MOV dword ptr [ebp - 0x10], esp
    pathAppendPieceBody_0043f483:
        MOV dword ptr [ebp - 0x14], ebx
    pathAppendPieceBody_0043f486:
        MOV dword ptr [ebp - 0x58], edi
    pathAppendPieceBody_0043f489:
        MOV dword ptr [ebp - 0x54], esi
    pathAppendPieceBody_0043f48c:
        XOR esi, esi
    pathAppendPieceBody_0043f48e:
        MOV dword ptr [ebp - 0x30], ecx
    pathAppendPieceBody_0043f491:
        MOV ecx, dword ptr [ecx + 4]
    pathAppendPieceBody_0043f494:
        TEST ecx, ecx
    pathAppendPieceBody_0043f496:
        JE pathAppendPieceBody_0043f552
    pathAppendPieceBody_0043f49c:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043f49f:
        MOV edx, dword ptr [eax + 8]
    pathAppendPieceBody_0043f4a2:
        MOV ecx, dword ptr [edx + ecx*4 - 4]
    pathAppendPieceBody_0043f4a6:
        MOV dword ptr [ebp - 0x34], ecx
    pathAppendPieceBody_0043f4a9:
        MOV edi, dword ptr [ecx]
    pathAppendPieceBody_0043f4ab:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 4]
    pathAppendPieceBody_0043f4ae:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f4b1:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f4b3:
        ADD esp, -8
    pathAppendPieceBody_0043f4b6:
        LEA eax, [ebp - 0x90]
    pathAppendPieceBody_0043f4bc:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043f4bf:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043f4c3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043f4c6:
        MOVZX eax, byte ptr [ebx + 0xc]
    pathAppendPieceBody_0043f4ca:
        TEST eax, eax
    pathAppendPieceBody_0043f4cc:
        JNE pathAppendPieceBody_0043f4d6
    pathAppendPieceBody_0043f4ce:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0043f4d4:
        JMP pathAppendPieceBody_0043f4de
    pathAppendPieceBody_0043f4d6:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f4d9:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f4db:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f4de:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f4e1:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f4e3:
        ADD esp, -8
    pathAppendPieceBody_0043f4e6:
        LEA eax, [ebp - 0x98]
    pathAppendPieceBody_0043f4ec:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043f4ef:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043f4f3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043f4f6:
        FLD dword ptr [pathRegistryLiteral_008f9cf8]
    pathAppendPieceBody_0043f4fc:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f4ff:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f501:
        FLD dword ptr [ebp - 0x8c]
    pathAppendPieceBody_0043f507:
        FSUB dword ptr [ebp - 0x90]
    pathAppendPieceBody_0043f50d:
        FMUL st(0), st(1)
    pathAppendPieceBody_0043f50f:
        FSTP dword ptr [ebp - 0x4c]
    pathAppendPieceBody_0043f512:
        FLD dword ptr [ebp - 0x94]
    pathAppendPieceBody_0043f518:
        FSUB dword ptr [ebp - 0x98]
    pathAppendPieceBody_0043f51e:
        FMULP st(1), st(0)
    pathAppendPieceBody_0043f520:
        FSTP dword ptr [ebp - 0x38]
    pathAppendPieceBody_0043f523:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f526:
        FLD dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_0043f52c:
        FADD dword ptr [ebp - 0x4c]
    pathAppendPieceBody_0043f52f:
        FCOMPP
    pathAppendPieceBody_0043f531:
        FNSTSW ax
    pathAppendPieceBody_0043f533:
        SAHF
    pathAppendPieceBody_0043f534:
        JAE pathAppendPieceBody_0043f552
    pathAppendPieceBody_0043f536:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f539:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f53b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f53e:
        FLD dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_0043f544:
        FADD dword ptr [ebp - 0x38]
    pathAppendPieceBody_0043f547:
        FCOMPP
    pathAppendPieceBody_0043f549:
        FNSTSW ax
    pathAppendPieceBody_0043f54b:
        SAHF
    pathAppendPieceBody_0043f54c:
        JB pathAppendPieceBody_0043f9df
    pathAppendPieceBody_0043f552:
        TEST esi, esi
    pathAppendPieceBody_0043f554:
        JNE pathAppendPieceBody_0043f9c1
    pathAppendPieceBody_0043f55a:
        MOV dword ptr [ebp - 0x7c], 0
    pathAppendPieceBody_0043f561:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathAppendPieceBody_0043f567:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f569:
        PUSH 0x48
    pathAppendPieceBody_0043f56b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathAppendPieceBody_0043f56e:
        MOV dword ptr [ebp - 0x34], eax
    pathAppendPieceBody_0043f571:
        MOV dword ptr [ebp - 0x88], eax
    pathAppendPieceBody_0043f577:
        MOV dword ptr [ebp - 0x80], 0
    pathAppendPieceBody_0043f57e:
        MOV dword ptr [ebp - 4], 4
    pathAppendPieceBody_0043f585:
        TEST eax, eax
    pathAppendPieceBody_0043f587:
        JE pathAppendPieceBody_0043f5b1
    pathAppendPieceBody_0043f589:
        MOV eax, 1
    pathAppendPieceBody_0043f58e:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f591:
        MOV dword ptr [ebp - 0x7c], eax
    pathAppendPieceBody_0043f594:
        MOV dword ptr [ebp - 0x80], eax
    pathAppendPieceBody_0043f597:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f599:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathAppendPieceBody_0043f59c:
        MOV edx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f59f:
        MOV dword ptr [edx + 4], eax
    pathAppendPieceBody_0043f5a2:
        MOV dword ptr [edx], offset pathLineMethods
    pathAppendPieceBody_0043f5a8:
        MOV dword ptr [ebp - 0x7c], 0
    pathAppendPieceBody_0043f5af:
        JMP pathAppendPieceBody_0043f5b6
    pathAppendPieceBody_0043f5b1:
        XOR eax, eax
    pathAppendPieceBody_0043f5b3:
        MOV dword ptr [ebp - 0x34], eax
    pathAppendPieceBody_0043f5b6:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathAppendPieceBody_0043f5bd:
        MOVZX eax, byte ptr [ebx + 0xc]
    pathAppendPieceBody_0043f5c1:
        TEST eax, eax
    pathAppendPieceBody_0043f5c3:
        JNE pathAppendPieceBody_0043f77b
    pathAppendPieceBody_0043f5c9:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f5cc:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f5ce:
        LEA eax, [ebp - 0xe4]
    pathAppendPieceBody_0043f5d4:
        PUSH 0
    pathAppendPieceBody_0043f5d6:
        PUSH eax
    pathAppendPieceBody_0043f5d7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043f5da:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f5dd:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f5df:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f5e2:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f5e5:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f5e7:
        ADD esp, -8
    pathAppendPieceBody_0043f5ea:
        LEA eax, [ebp - 0xf0]
    pathAppendPieceBody_0043f5f0:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043f5f3:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043f5f7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043f5fa:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f5fd:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f5ff:
        LEA eax, [ebp - 0xb8]
    pathAppendPieceBody_0043f605:
        PUSH 0
    pathAppendPieceBody_0043f607:
        PUSH eax
    pathAppendPieceBody_0043f608:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043f60b:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f60e:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f610:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f613:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f616:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f618:
        ADD esp, -8
    pathAppendPieceBody_0043f61b:
        LEA eax, [ebp - 0xc0]
    pathAppendPieceBody_0043f621:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043f624:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043f628:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043f62b:
        MOV ecx, dword ptr [ebp - 0xb8]
    pathAppendPieceBody_0043f631:
        MOV esi, dword ptr [ebp - 0xb4]
    pathAppendPieceBody_0043f637:
        MOV edi, dword ptr [ebp - 0xc0]
    pathAppendPieceBody_0043f63d:
        MOV eax, dword ptr [ebp - 0xbc]
    pathAppendPieceBody_0043f643:
        MOV edx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f646:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_0043f649:
        MOV eax, dword ptr [ebp - 0xe4]
    pathAppendPieceBody_0043f64f:
        FLD dword ptr [ebp - 0xe4]
    pathAppendPieceBody_0043f655:
        MOV dword ptr [edx + 8], eax
    pathAppendPieceBody_0043f658:
        MOV eax, dword ptr [ebp - 0xe0]
    pathAppendPieceBody_0043f65e:
        FLD dword ptr [ebp - 0xe0]
    pathAppendPieceBody_0043f664:
        MOV dword ptr [edx + 0xc], eax
    pathAppendPieceBody_0043f667:
        MOV eax, dword ptr [ebp - 0xdc]
    pathAppendPieceBody_0043f66d:
        FLD dword ptr [ebp - 0xdc]
    pathAppendPieceBody_0043f673:
        MOV dword ptr [edx + 0x10], eax
    pathAppendPieceBody_0043f676:
        MOV eax, dword ptr [ebp - 0xf0]
    pathAppendPieceBody_0043f67c:
        FLD dword ptr [ebp - 0xf0]
    pathAppendPieceBody_0043f682:
        MOV dword ptr [edx + 0x14], eax
    pathAppendPieceBody_0043f685:
        MOV eax, dword ptr [ebp - 0xec]
    pathAppendPieceBody_0043f68b:
        FSUBRP st(3), st(0)
    pathAppendPieceBody_0043f68d:
        FLD dword ptr [ebp - 0xec]
    pathAppendPieceBody_0043f693:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_0043f695:
        FLD st(2)
    pathAppendPieceBody_0043f697:
        MOV dword ptr [edx + 0x18], eax
    pathAppendPieceBody_0043f69a:
        MOV eax, dword ptr [ebp - 0xe8]
    pathAppendPieceBody_0043f6a0:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f6a2:
        FLD dword ptr [ebp - 0xe8]
    pathAppendPieceBody_0043f6a8:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_0043f6aa:
        FLD st(2)
    pathAppendPieceBody_0043f6ac:
        MOV dword ptr [edx + 0x1c], eax
    pathAppendPieceBody_0043f6af:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_0043f6b2:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f6b4:
        MOV dword ptr [edx + 0x20], ecx
    pathAppendPieceBody_0043f6b7:
        LEA ecx, [edx + 0x14]
    pathAppendPieceBody_0043f6ba:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f6bc:
        MOV dword ptr [edx + 0x24], esi
    pathAppendPieceBody_0043f6bf:
        FLD st(1)
    pathAppendPieceBody_0043f6c1:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f6c3:
        MOV dword ptr [edx + 0x28], edi
    pathAppendPieceBody_0043f6c6:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f6c8:
        FSQRT
    pathAppendPieceBody_0043f6ca:
        MOV dword ptr [edx + 0x2c], eax
    pathAppendPieceBody_0043f6cd:
        LEA edx, [edx + 8]
    pathAppendPieceBody_0043f6d0:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0043f6d6:
        FCOM st(1)
    pathAppendPieceBody_0043f6d8:
        FNSTSW ax
    pathAppendPieceBody_0043f6da:
        SAHF
    pathAppendPieceBody_0043f6db:
        JE pathAppendPieceBody_004408b0
    pathAppendPieceBody_0043f6e1:
        FXCH st(1)
    pathAppendPieceBody_0043f6e3:
        FDIV st(4), st(0)
    pathAppendPieceBody_0043f6e5:
        FDIV st(3), st(0)
    pathAppendPieceBody_0043f6e7:
        FDIVP st(2), st(0)
    pathAppendPieceBody_0043f6e9:
        MOV esi, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f6ec:
        FXCH st(3)
    pathAppendPieceBody_0043f6ee:
        FSTP dword ptr [esi + 0x34]
    pathAppendPieceBody_0043f6f1:
        FXCH st(1)
    pathAppendPieceBody_0043f6f3:
        FSTP dword ptr [esi + 0x38]
    pathAppendPieceBody_0043f6f6:
        FSTP dword ptr [esi + 0x3c]
    pathAppendPieceBody_0043f6f9:
        FLD dword ptr [ecx]
    pathAppendPieceBody_0043f6fb:
        FSUB dword ptr [edx]
    pathAppendPieceBody_0043f6fd:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_0043f700:
        FXCH st(1)
    pathAppendPieceBody_0043f702:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f704:
        FXCH st(1)
    pathAppendPieceBody_0043f706:
        FSUB dword ptr [edx + 4]
    pathAppendPieceBody_0043f709:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f70b:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f70d:
        FLD dword ptr [ecx + 8]
    pathAppendPieceBody_0043f710:
        FSUB dword ptr [edx + 8]
    pathAppendPieceBody_0043f713:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f715:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f717:
        FSQRT
    pathAppendPieceBody_0043f719:
        FST dword ptr [esi + 0x40]
    pathAppendPieceBody_0043f71c:
        FCOM st(1)
    pathAppendPieceBody_0043f71e:
        FXCH st(1)
    pathAppendPieceBody_0043f720:
        FSTP st(0)
    pathAppendPieceBody_0043f722:
        FNSTSW ax
    pathAppendPieceBody_0043f724:
        SAHF
    pathAppendPieceBody_0043f725:
        JE pathAppendPieceBody_004408a2
    pathAppendPieceBody_0043f72b:
        FDIVR dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_0043f731:
        MOV eax, esi
    pathAppendPieceBody_0043f733:
        FSTP dword ptr [eax + 0x44]
    pathAppendPieceBody_0043f736:
        MOV edx, esi
    pathAppendPieceBody_0043f738:
        LEA ecx, [edx + 0x20]
    pathAppendPieceBody_0043f73b:
        LEA esi, [edx + 0x28]
    pathAppendPieceBody_0043f73e:
        FLD dword ptr [edx + 0x20]
    pathAppendPieceBody_0043f741:
        FSUB dword ptr [edx + 0x28]
    pathAppendPieceBody_0043f744:
        FABS
    pathAppendPieceBody_0043f746:
        FLD dword ptr [pathRegistryLiteral_008f9d00]
    pathAppendPieceBody_0043f74c:
        FXCH st(1)
    pathAppendPieceBody_0043f74e:
        FCOMP st(1)
    pathAppendPieceBody_0043f750:
        FNSTSW ax
    pathAppendPieceBody_0043f752:
        SAHF
    pathAppendPieceBody_0043f753:
        JB pathAppendPieceBody_0043f75b
    pathAppendPieceBody_0043f755:
        FSTP st(0)
    pathAppendPieceBody_0043f757:
        XOR eax, eax
    pathAppendPieceBody_0043f759:
        JMP pathAppendPieceBody_0043f773
    pathAppendPieceBody_0043f75b:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_0043f75e:
        FSUB dword ptr [esi + 4]
    pathAppendPieceBody_0043f761:
        FABS
    pathAppendPieceBody_0043f763:
        FCOMPP
    pathAppendPieceBody_0043f765:
        FNSTSW ax
    pathAppendPieceBody_0043f767:
        SAHF
    pathAppendPieceBody_0043f768:
        JAE pathAppendPieceBody_0043f771
    pathAppendPieceBody_0043f76a:
        MOV eax, 1
    pathAppendPieceBody_0043f76f:
        JMP pathAppendPieceBody_0043f773
    pathAppendPieceBody_0043f771:
        XOR eax, eax
    pathAppendPieceBody_0043f773:
        MOV byte ptr [edx + 0x30], al
    pathAppendPieceBody_0043f776:
        JMP pathAppendPieceBody_0043f928
    pathAppendPieceBody_0043f77b:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f77e:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f780:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f783:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f786:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f788:
        ADD esp, -8
    pathAppendPieceBody_0043f78b:
        LEA eax, [ebp - 0xcc]
    pathAppendPieceBody_0043f791:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043f794:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043f798:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043f79b:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f79e:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f7a0:
        LEA eax, [ebp - 0xd8]
    pathAppendPieceBody_0043f7a6:
        PUSH 0
    pathAppendPieceBody_0043f7a8:
        PUSH eax
    pathAppendPieceBody_0043f7a9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043f7ac:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f7af:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f7b1:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f7b4:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f7b7:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f7b9:
        ADD esp, -8
    pathAppendPieceBody_0043f7bc:
        LEA eax, [ebp - 0xa8]
    pathAppendPieceBody_0043f7c2:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043f7c5:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043f7c9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043f7cc:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043f7cf:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f7d1:
        LEA eax, [ebp - 0xb0]
    pathAppendPieceBody_0043f7d7:
        PUSH 0
    pathAppendPieceBody_0043f7d9:
        PUSH eax
    pathAppendPieceBody_0043f7da:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043f7dd:
        MOV ecx, dword ptr [ebp - 0xa8]
    pathAppendPieceBody_0043f7e3:
        MOV esi, dword ptr [ebp - 0xa4]
    pathAppendPieceBody_0043f7e9:
        MOV edi, dword ptr [ebp - 0xb0]
    pathAppendPieceBody_0043f7ef:
        MOV eax, dword ptr [ebp - 0xac]
    pathAppendPieceBody_0043f7f5:
        MOV edx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f7f8:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_0043f7fb:
        MOV eax, dword ptr [ebp - 0xcc]
    pathAppendPieceBody_0043f801:
        FLD dword ptr [ebp - 0xcc]
    pathAppendPieceBody_0043f807:
        MOV dword ptr [edx + 8], eax
    pathAppendPieceBody_0043f80a:
        MOV eax, dword ptr [ebp - 0xc8]
    pathAppendPieceBody_0043f810:
        FLD dword ptr [ebp - 0xc8]
    pathAppendPieceBody_0043f816:
        MOV dword ptr [edx + 0xc], eax
    pathAppendPieceBody_0043f819:
        MOV eax, dword ptr [ebp - 0xc4]
    pathAppendPieceBody_0043f81f:
        FLD dword ptr [ebp - 0xc4]
    pathAppendPieceBody_0043f825:
        MOV dword ptr [edx + 0x10], eax
    pathAppendPieceBody_0043f828:
        MOV eax, dword ptr [ebp - 0xd8]
    pathAppendPieceBody_0043f82e:
        FLD dword ptr [ebp - 0xd8]
    pathAppendPieceBody_0043f834:
        MOV dword ptr [edx + 0x14], eax
    pathAppendPieceBody_0043f837:
        MOV eax, dword ptr [ebp - 0xd4]
    pathAppendPieceBody_0043f83d:
        FSUBRP st(3), st(0)
    pathAppendPieceBody_0043f83f:
        FLD dword ptr [ebp - 0xd4]
    pathAppendPieceBody_0043f845:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_0043f847:
        FLD st(2)
    pathAppendPieceBody_0043f849:
        MOV dword ptr [edx + 0x18], eax
    pathAppendPieceBody_0043f84c:
        MOV eax, dword ptr [ebp - 0xd0]
    pathAppendPieceBody_0043f852:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f854:
        FLD dword ptr [ebp - 0xd0]
    pathAppendPieceBody_0043f85a:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_0043f85c:
        FLD st(2)
    pathAppendPieceBody_0043f85e:
        MOV dword ptr [edx + 0x1c], eax
    pathAppendPieceBody_0043f861:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_0043f864:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f866:
        MOV dword ptr [edx + 0x20], ecx
    pathAppendPieceBody_0043f869:
        LEA ecx, [edx + 0x14]
    pathAppendPieceBody_0043f86c:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f86e:
        MOV dword ptr [edx + 0x24], esi
    pathAppendPieceBody_0043f871:
        FLD st(1)
    pathAppendPieceBody_0043f873:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f875:
        MOV dword ptr [edx + 0x28], edi
    pathAppendPieceBody_0043f878:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f87a:
        FSQRT
    pathAppendPieceBody_0043f87c:
        MOV dword ptr [edx + 0x2c], eax
    pathAppendPieceBody_0043f87f:
        LEA edx, [edx + 8]
    pathAppendPieceBody_0043f882:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0043f888:
        FCOM st(1)
    pathAppendPieceBody_0043f88a:
        FNSTSW ax
    pathAppendPieceBody_0043f88c:
        SAHF
    pathAppendPieceBody_0043f88d:
        JE pathAppendPieceBody_0044090a
    pathAppendPieceBody_0043f893:
        FXCH st(1)
    pathAppendPieceBody_0043f895:
        FDIV st(4), st(0)
    pathAppendPieceBody_0043f897:
        FDIV st(3), st(0)
    pathAppendPieceBody_0043f899:
        FDIVP st(2), st(0)
    pathAppendPieceBody_0043f89b:
        MOV esi, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f89e:
        FXCH st(3)
    pathAppendPieceBody_0043f8a0:
        FSTP dword ptr [esi + 0x34]
    pathAppendPieceBody_0043f8a3:
        FXCH st(1)
    pathAppendPieceBody_0043f8a5:
        FSTP dword ptr [esi + 0x38]
    pathAppendPieceBody_0043f8a8:
        FSTP dword ptr [esi + 0x3c]
    pathAppendPieceBody_0043f8ab:
        FLD dword ptr [ecx]
    pathAppendPieceBody_0043f8ad:
        FSUB dword ptr [edx]
    pathAppendPieceBody_0043f8af:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_0043f8b2:
        FXCH st(1)
    pathAppendPieceBody_0043f8b4:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f8b6:
        FXCH st(1)
    pathAppendPieceBody_0043f8b8:
        FSUB dword ptr [edx + 4]
    pathAppendPieceBody_0043f8bb:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f8bd:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f8bf:
        FLD dword ptr [ecx + 8]
    pathAppendPieceBody_0043f8c2:
        FSUB dword ptr [edx + 8]
    pathAppendPieceBody_0043f8c5:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043f8c7:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043f8c9:
        FSQRT
    pathAppendPieceBody_0043f8cb:
        FST dword ptr [esi + 0x40]
    pathAppendPieceBody_0043f8ce:
        FCOM st(1)
    pathAppendPieceBody_0043f8d0:
        FXCH st(1)
    pathAppendPieceBody_0043f8d2:
        FSTP st(0)
    pathAppendPieceBody_0043f8d4:
        FNSTSW ax
    pathAppendPieceBody_0043f8d6:
        SAHF
    pathAppendPieceBody_0043f8d7:
        JE pathAppendPieceBody_004408fc
    pathAppendPieceBody_0043f8dd:
        FDIVR dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_0043f8e3:
        MOV eax, esi
    pathAppendPieceBody_0043f8e5:
        FSTP dword ptr [eax + 0x44]
    pathAppendPieceBody_0043f8e8:
        MOV edx, esi
    pathAppendPieceBody_0043f8ea:
        LEA ecx, [edx + 0x20]
    pathAppendPieceBody_0043f8ed:
        LEA esi, [edx + 0x28]
    pathAppendPieceBody_0043f8f0:
        FLD dword ptr [edx + 0x20]
    pathAppendPieceBody_0043f8f3:
        FSUB dword ptr [edx + 0x28]
    pathAppendPieceBody_0043f8f6:
        FABS
    pathAppendPieceBody_0043f8f8:
        FLD dword ptr [pathRegistryLiteral_008f9d00]
    pathAppendPieceBody_0043f8fe:
        FXCH st(1)
    pathAppendPieceBody_0043f900:
        FCOMP st(1)
    pathAppendPieceBody_0043f902:
        FNSTSW ax
    pathAppendPieceBody_0043f904:
        SAHF
    pathAppendPieceBody_0043f905:
        JB pathAppendPieceBody_0043f90d
    pathAppendPieceBody_0043f907:
        FSTP st(0)
    pathAppendPieceBody_0043f909:
        XOR eax, eax
    pathAppendPieceBody_0043f90b:
        JMP pathAppendPieceBody_0043f925
    pathAppendPieceBody_0043f90d:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_0043f910:
        FSUB dword ptr [esi + 4]
    pathAppendPieceBody_0043f913:
        FABS
    pathAppendPieceBody_0043f915:
        FCOMPP
    pathAppendPieceBody_0043f917:
        FNSTSW ax
    pathAppendPieceBody_0043f919:
        SAHF
    pathAppendPieceBody_0043f91a:
        JAE pathAppendPieceBody_0043f923
    pathAppendPieceBody_0043f91c:
        MOV eax, 1
    pathAppendPieceBody_0043f921:
        JMP pathAppendPieceBody_0043f925
    pathAppendPieceBody_0043f923:
        XOR eax, eax
    pathAppendPieceBody_0043f925:
        MOV byte ptr [edx + 0x30], al
    pathAppendPieceBody_0043f928:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043f92b:
        MOV dword ptr [ebp - 0x84], edx
    pathAppendPieceBody_0043f931:
        MOV ecx, dword ptr [eax + 4]
    pathAppendPieceBody_0043f934:
        LEA edx, [ecx + 1]
    pathAppendPieceBody_0043f937:
        MOV eax, dword ptr [eax]
    pathAppendPieceBody_0043f939:
        CMP edx, eax
    pathAppendPieceBody_0043f93b:
        JG pathAppendPieceBody_0043f958
    pathAppendPieceBody_0043f93d:
        ADD ecx, ecx
    pathAppendPieceBody_0043f93f:
        ADD ecx, ecx
    pathAppendPieceBody_0043f941:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043f944:
        ADD ecx, dword ptr [eax + 8]
    pathAppendPieceBody_0043f947:
        MOV edx, dword ptr [ebp - 0x84]
    pathAppendPieceBody_0043f94d:
        MOV dword ptr [ecx], edx
    pathAppendPieceBody_0043f94f:
        MOV edx, dword ptr [eax + 4]
    pathAppendPieceBody_0043f952:
        INC edx
    pathAppendPieceBody_0043f953:
        MOV dword ptr [eax + 4], edx
    pathAppendPieceBody_0043f956:
        JMP pathAppendPieceBody_0043f9c1
    pathAppendPieceBody_0043f958:
        JLE pathAppendPieceBody_0043f974
    pathAppendPieceBody_0043f95a:
        ADD ecx, 8
    pathAppendPieceBody_0043f95d:
        MOV eax, 0x80000001
    pathAppendPieceBody_0043f962:
        IMUL ecx
    pathAppendPieceBody_0043f964:
        ADD edx, ecx
    pathAppendPieceBody_0043f966:
        SAR edx, 2
    pathAppendPieceBody_0043f969:
        SAR ecx, 0x1f
    pathAppendPieceBody_0043f96c:
        SUB edx, ecx
    pathAppendPieceBody_0043f96e:
        ADD edx, edx
    pathAppendPieceBody_0043f970:
        ADD edx, edx
    pathAppendPieceBody_0043f972:
        ADD edx, edx
    pathAppendPieceBody_0043f974:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043f977:
        MOV esi, dword ptr [eax + 0xc]
    pathAppendPieceBody_0043f97a:
        ADD edx, edx
    pathAppendPieceBody_0043f97c:
        ADD edx, edx
    pathAppendPieceBody_0043f97e:
        MOV edi, dword ptr [esi]
    pathAppendPieceBody_0043f980:
        MOV ecx, esi
    pathAppendPieceBody_0043f982:
        PUSH edx
    pathAppendPieceBody_0043f983:
        PUSH dword ptr [eax + 8]
    pathAppendPieceBody_0043f986:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x20]
    pathAppendPieceBody_0043f989:
        MOV edi, eax
    pathAppendPieceBody_0043f98b:
        MOV edx, dword ptr [esi]
    pathAppendPieceBody_0043f98d:
        MOV ecx, esi
    pathAppendPieceBody_0043f98f:
        PUSH edi
    pathAppendPieceBody_0043f990:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043f993:
        TEST edi, edi
    pathAppendPieceBody_0043f995:
        JE pathAppendPieceBody_004408d5
    pathAppendPieceBody_0043f99b:
        SHR eax, 2
    pathAppendPieceBody_0043f99e:
        MOV edx, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043f9a1:
        MOV dword ptr [edx], eax
    pathAppendPieceBody_0043f9a3:
        MOV dword ptr [edx + 8], edi
    pathAppendPieceBody_0043f9a6:
        MOV edx, dword ptr [edx + 4]
    pathAppendPieceBody_0043f9a9:
        ADD edx, edx
    pathAppendPieceBody_0043f9ab:
        ADD edx, edx
    pathAppendPieceBody_0043f9ad:
        ADD edx, edi
    pathAppendPieceBody_0043f9af:
        MOV eax, dword ptr [ebp - 0x84]
    pathAppendPieceBody_0043f9b5:
        MOV dword ptr [edx], eax
    pathAppendPieceBody_0043f9b7:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043f9ba:
        MOV edx, dword ptr [eax + 4]
    pathAppendPieceBody_0043f9bd:
        INC edx
    pathAppendPieceBody_0043f9be:
        MOV dword ptr [eax + 4], edx
    pathAppendPieceBody_0043f9c1:
        MOV eax, 1
    pathAppendPieceBody_0043f9c6:
        MOV edi, dword ptr [ebp - 0x58]
    pathAppendPieceBody_0043f9c9:
        MOV esi, dword ptr [ebp - 0x54]
    pathAppendPieceBody_0043f9cc:
    pathAppendPieceBody_0043f9cf:
    pathAppendPieceBody_0043f9d6:
        MOV esp, ebp
    pathAppendPieceBody_0043f9d8:
        POP ebp
    pathAppendPieceBody_0043f9d9:
        MOV esp, ebx
    pathAppendPieceBody_0043f9db:
        POP ebx
    pathAppendPieceBody_0043f9dc:
        RET 12
    pathAppendPieceBody_0043f9df:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f9e2:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043f9e4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043f9e7:
        FSTP dword ptr [ebp - 0x48]
    pathAppendPieceBody_0043f9ea:
        FLD dword ptr [ebp - 0x48]
    pathAppendPieceBody_0043f9ed:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043f9f0:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043f9f2:
        FSUB dword ptr [ebp - 0x4c]
    pathAppendPieceBody_0043f9f5:
        ADD esp, -8
    pathAppendPieceBody_0043f9f8:
        LEA eax, [ebp - 0x198]
    pathAppendPieceBody_0043f9fe:
        FST dword ptr [ebp - 0x48]
    pathAppendPieceBody_0043fa01:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fa04:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fa08:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043fa0b:
        MOV eax, dword ptr [ebp - 0x198]
    pathAppendPieceBody_0043fa11:
        MOV edx, dword ptr [ebp - 0x194]
    pathAppendPieceBody_0043fa17:
        MOV esi, dword ptr [ebp - 0x190]
    pathAppendPieceBody_0043fa1d:
        MOV dword ptr [ebp - 0x1d4], eax
    pathAppendPieceBody_0043fa23:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043fa26:
        MOV dword ptr [ebp - 0x1d0], edx
    pathAppendPieceBody_0043fa2c:
        MOV dword ptr [ebp - 0x1cc], esi
    pathAppendPieceBody_0043fa32:
        MOV edi, dword ptr [ecx]
    pathAppendPieceBody_0043fa34:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 4]
    pathAppendPieceBody_0043fa37:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043fa3a:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fa3c:
        ADD esp, -8
    pathAppendPieceBody_0043fa3f:
        LEA eax, [ebp - 0x1a4]
    pathAppendPieceBody_0043fa45:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fa48:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fa4c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043fa4f:
        MOV eax, dword ptr [ebp - 0x1a4]
    pathAppendPieceBody_0043fa55:
        MOV dword ptr [ebp - 0x1c8], eax
    pathAppendPieceBody_0043fa5b:
        MOV edx, dword ptr [ebp - 0x1a0]
    pathAppendPieceBody_0043fa61:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathAppendPieceBody_0043fa67:
        MOV dword ptr [ebp - 0x1c4], edx
    pathAppendPieceBody_0043fa6d:
        MOV esi, dword ptr [ebp - 0x19c]
    pathAppendPieceBody_0043fa73:
        MOV dword ptr [ebp - 0x1c0], esi
    pathAppendPieceBody_0043fa79:
        MOV dword ptr [ebp - 0x11c], 0
    pathAppendPieceBody_0043fa83:
        MOV edi, dword ptr [ecx]
    pathAppendPieceBody_0043fa85:
        PUSH 0x48
    pathAppendPieceBody_0043fa87:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x10]
    pathAppendPieceBody_0043fa8a:
        MOV dword ptr [ebp - 0xfc], eax
    pathAppendPieceBody_0043fa90:
        MOV dword ptr [ebp - 0x128], 0
    pathAppendPieceBody_0043fa9a:
        MOV dword ptr [ebp - 4], 0
    pathAppendPieceBody_0043faa1:
        TEST eax, eax
    pathAppendPieceBody_0043faa3:
        JE pathAppendPieceBody_0043fae2
    pathAppendPieceBody_0043faa5:
        MOV eax, 1
    pathAppendPieceBody_0043faaa:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043faad:
        MOV dword ptr [ebp - 0x11c], eax
    pathAppendPieceBody_0043fab3:
        MOV dword ptr [ebp - 0x128], eax
    pathAppendPieceBody_0043fab9:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fabb:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathAppendPieceBody_0043fabe:
        MOV edx, dword ptr [ebp - 0xfc]
    pathAppendPieceBody_0043fac4:
        MOV dword ptr [edx + 4], eax
    pathAppendPieceBody_0043fac7:
        MOV dword ptr [edx], offset pathLineMethods
    pathAppendPieceBody_0043facd:
        MOV eax, dword ptr [ebp - 0xfc]
    pathAppendPieceBody_0043fad3:
        MOV dword ptr [ebp - 0x11c], 0
    pathAppendPieceBody_0043fadd:
        MOV dword ptr [ebp - 0x50], eax
    pathAppendPieceBody_0043fae0:
        JMP pathAppendPieceBody_0043fae7
    pathAppendPieceBody_0043fae2:
        XOR eax, eax
    pathAppendPieceBody_0043fae4:
        MOV dword ptr [ebp - 0x50], eax
    pathAppendPieceBody_0043fae7:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathAppendPieceBody_0043faee:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043faf1:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043faf3:
        LEA eax, [ebp - 0x174]
    pathAppendPieceBody_0043faf9:
        PUSH 0
    pathAppendPieceBody_0043fafb:
        PUSH eax
    pathAppendPieceBody_0043fafc:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043faff:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043fb02:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fb04:
        LEA eax, [ebp - 0x160]
    pathAppendPieceBody_0043fb0a:
        PUSH 0
    pathAppendPieceBody_0043fb0c:
        PUSH eax
    pathAppendPieceBody_0043fb0d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043fb10:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043fb13:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fb15:
        ADD esp, -8
    pathAppendPieceBody_0043fb18:
        LEA eax, [ebp - 0x168]
    pathAppendPieceBody_0043fb1e:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fb21:
        FLD dword ptr [ebp - 0x48]
    pathAppendPieceBody_0043fb24:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fb28:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043fb2b:
        MOV ecx, dword ptr [ebp - 0x160]
    pathAppendPieceBody_0043fb31:
        MOV esi, dword ptr [ebp - 0x15c]
    pathAppendPieceBody_0043fb37:
        MOV edi, dword ptr [ebp - 0x168]
    pathAppendPieceBody_0043fb3d:
        MOV eax, dword ptr [ebp - 0x164]
    pathAppendPieceBody_0043fb43:
        MOV edx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_0043fb46:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_0043fb49:
        MOV eax, dword ptr [ebp - 0x174]
    pathAppendPieceBody_0043fb4f:
        FLD dword ptr [ebp - 0x174]
    pathAppendPieceBody_0043fb55:
        MOV dword ptr [edx + 8], eax
    pathAppendPieceBody_0043fb58:
        MOV eax, dword ptr [ebp - 0x170]
    pathAppendPieceBody_0043fb5e:
        FLD dword ptr [ebp - 0x170]
    pathAppendPieceBody_0043fb64:
        MOV dword ptr [edx + 0xc], eax
    pathAppendPieceBody_0043fb67:
        MOV eax, dword ptr [ebp - 0x16c]
    pathAppendPieceBody_0043fb6d:
        FLD dword ptr [ebp - 0x16c]
    pathAppendPieceBody_0043fb73:
        MOV dword ptr [edx + 0x10], eax
    pathAppendPieceBody_0043fb76:
        MOV eax, dword ptr [ebp - 0x1d4]
    pathAppendPieceBody_0043fb7c:
        FLD dword ptr [ebp - 0x1d4]
    pathAppendPieceBody_0043fb82:
        MOV dword ptr [edx + 0x14], eax
    pathAppendPieceBody_0043fb85:
        MOV eax, dword ptr [ebp - 0x1d0]
    pathAppendPieceBody_0043fb8b:
        FSUBRP st(3), st(0)
    pathAppendPieceBody_0043fb8d:
        FLD dword ptr [ebp - 0x1d0]
    pathAppendPieceBody_0043fb93:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_0043fb95:
        FLD st(2)
    pathAppendPieceBody_0043fb97:
        MOV dword ptr [edx + 0x18], eax
    pathAppendPieceBody_0043fb9a:
        MOV eax, dword ptr [ebp - 0x1cc]
    pathAppendPieceBody_0043fba0:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043fba2:
        FLD dword ptr [ebp - 0x1cc]
    pathAppendPieceBody_0043fba8:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_0043fbaa:
        FLD st(2)
    pathAppendPieceBody_0043fbac:
        MOV dword ptr [edx + 0x1c], eax
    pathAppendPieceBody_0043fbaf:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_0043fbb2:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043fbb4:
        MOV dword ptr [edx + 0x20], ecx
    pathAppendPieceBody_0043fbb7:
        LEA ecx, [edx + 0x14]
    pathAppendPieceBody_0043fbba:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043fbbc:
        MOV dword ptr [edx + 0x24], esi
    pathAppendPieceBody_0043fbbf:
        FLD st(1)
    pathAppendPieceBody_0043fbc1:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043fbc3:
        MOV dword ptr [edx + 0x28], edi
    pathAppendPieceBody_0043fbc6:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043fbc8:
        FSQRT
    pathAppendPieceBody_0043fbca:
        MOV dword ptr [edx + 0x2c], eax
    pathAppendPieceBody_0043fbcd:
        LEA edx, [edx + 8]
    pathAppendPieceBody_0043fbd0:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0043fbd6:
        FCOM st(1)
    pathAppendPieceBody_0043fbd8:
        FNSTSW ax
    pathAppendPieceBody_0043fbda:
        SAHF
    pathAppendPieceBody_0043fbdb:
        JE pathAppendPieceBody_004409b1
    pathAppendPieceBody_0043fbe1:
        FXCH st(1)
    pathAppendPieceBody_0043fbe3:
        FDIV st(4), st(0)
    pathAppendPieceBody_0043fbe5:
        FDIV st(3), st(0)
    pathAppendPieceBody_0043fbe7:
        FDIVP st(2), st(0)
    pathAppendPieceBody_0043fbe9:
        MOV esi, dword ptr [ebp - 0x50]
    pathAppendPieceBody_0043fbec:
        FXCH st(3)
    pathAppendPieceBody_0043fbee:
        FSTP dword ptr [esi + 0x34]
    pathAppendPieceBody_0043fbf1:
        FXCH st(1)
    pathAppendPieceBody_0043fbf3:
        FSTP dword ptr [esi + 0x38]
    pathAppendPieceBody_0043fbf6:
        FSTP dword ptr [esi + 0x3c]
    pathAppendPieceBody_0043fbf9:
        FLD dword ptr [ecx]
    pathAppendPieceBody_0043fbfb:
        FSUB dword ptr [edx]
    pathAppendPieceBody_0043fbfd:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_0043fc00:
        FXCH st(1)
    pathAppendPieceBody_0043fc02:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043fc04:
        FXCH st(1)
    pathAppendPieceBody_0043fc06:
        FSUB dword ptr [edx + 4]
    pathAppendPieceBody_0043fc09:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043fc0b:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043fc0d:
        FLD dword ptr [ecx + 8]
    pathAppendPieceBody_0043fc10:
        FSUB dword ptr [edx + 8]
    pathAppendPieceBody_0043fc13:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043fc15:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043fc17:
        FSQRT
    pathAppendPieceBody_0043fc19:
        FST dword ptr [esi + 0x40]
    pathAppendPieceBody_0043fc1c:
        FCOM st(1)
    pathAppendPieceBody_0043fc1e:
        FNSTSW ax
    pathAppendPieceBody_0043fc20:
        SAHF
    pathAppendPieceBody_0043fc21:
        JE pathAppendPieceBody_004409a3
    pathAppendPieceBody_0043fc27:
        FDIVR dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_0043fc2d:
        MOV eax, esi
    pathAppendPieceBody_0043fc2f:
        FSTP dword ptr [eax + 0x44]
    pathAppendPieceBody_0043fc32:
        MOV edx, esi
    pathAppendPieceBody_0043fc34:
        LEA ecx, [edx + 0x20]
    pathAppendPieceBody_0043fc37:
        LEA esi, [edx + 0x28]
    pathAppendPieceBody_0043fc3a:
        FLD dword ptr [edx + 0x20]
    pathAppendPieceBody_0043fc3d:
        FSUB dword ptr [edx + 0x28]
    pathAppendPieceBody_0043fc40:
        FABS
    pathAppendPieceBody_0043fc42:
        FLD dword ptr [pathRegistryLiteral_008f9d00]
    pathAppendPieceBody_0043fc48:
        FXCH st(1)
    pathAppendPieceBody_0043fc4a:
        FCOMP st(1)
    pathAppendPieceBody_0043fc4c:
        FNSTSW ax
    pathAppendPieceBody_0043fc4e:
        SAHF
    pathAppendPieceBody_0043fc4f:
        JB pathAppendPieceBody_0043fc57
    pathAppendPieceBody_0043fc51:
        FSTP st(0)
    pathAppendPieceBody_0043fc53:
        XOR eax, eax
    pathAppendPieceBody_0043fc55:
        JMP pathAppendPieceBody_0043fc6f
    pathAppendPieceBody_0043fc57:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_0043fc5a:
        FSUB dword ptr [esi + 4]
    pathAppendPieceBody_0043fc5d:
        FABS
    pathAppendPieceBody_0043fc5f:
        FCOMPP
    pathAppendPieceBody_0043fc61:
        FNSTSW ax
    pathAppendPieceBody_0043fc63:
        SAHF
    pathAppendPieceBody_0043fc64:
        JAE pathAppendPieceBody_0043fc6d
    pathAppendPieceBody_0043fc66:
        MOV eax, 1
    pathAppendPieceBody_0043fc6b:
        JMP pathAppendPieceBody_0043fc6f
    pathAppendPieceBody_0043fc6d:
        XOR eax, eax
    pathAppendPieceBody_0043fc6f:
        MOVZX edi, byte ptr [ebx + 0xc]
    pathAppendPieceBody_0043fc73:
        TEST edi, edi
    pathAppendPieceBody_0043fc75:
        MOV byte ptr [edx + 0x30], al
    pathAppendPieceBody_0043fc78:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0043fc7b:
        MOV esi, dword ptr [eax + 4]
    pathAppendPieceBody_0043fc7e:
        MOV ecx, dword ptr [eax + 8]
    pathAppendPieceBody_0043fc81:
        MOV dword ptr [ecx + esi*4 - 4], edx
    pathAppendPieceBody_0043fc85:
        JE pathAppendPieceBody_0043fc91
    pathAppendPieceBody_0043fc87:
        FSTP st(0)
    pathAppendPieceBody_0043fc89:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043fc8c:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043fc8e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043fc91:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043fc94:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fc96:
        ADD esp, -8
    pathAppendPieceBody_0043fc99:
        LEA eax, [ebp - 0x180]
    pathAppendPieceBody_0043fc9f:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fca2:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fca6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043fca9:
        MOV eax, dword ptr [ebp - 0x180]
    pathAppendPieceBody_0043fcaf:
        MOVZX esi, byte ptr [ebx + 0xc]
    pathAppendPieceBody_0043fcb3:
        TEST esi, esi
    pathAppendPieceBody_0043fcb5:
        MOV dword ptr [ebp - 0x1bc], eax
    pathAppendPieceBody_0043fcbb:
        MOV edx, dword ptr [ebp - 0x17c]
    pathAppendPieceBody_0043fcc1:
        MOV dword ptr [ebp - 0x1b8], edx
    pathAppendPieceBody_0043fcc7:
        MOV ecx, dword ptr [ebp - 0x178]
    pathAppendPieceBody_0043fccd:
        MOV dword ptr [ebp - 0x1b4], ecx
    pathAppendPieceBody_0043fcd3:
        JNE pathAppendPieceBody_0043fcda
    pathAppendPieceBody_0043fcd5:
        FLD dword ptr [ebp - 0x38]
    pathAppendPieceBody_0043fcd8:
        JMP pathAppendPieceBody_0043fce5
    pathAppendPieceBody_0043fcda:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043fcdd:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043fcdf:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043fce2:
        FSUB dword ptr [ebp - 0x38]
    pathAppendPieceBody_0043fce5:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043fce8:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fcea:
        ADD esp, -8
    pathAppendPieceBody_0043fced:
        LEA eax, [ebp - 0x18c]
    pathAppendPieceBody_0043fcf3:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fcf6:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fcfa:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0043fcfd:
        MOV eax, dword ptr [ebp - 0x18c]
    pathAppendPieceBody_0043fd03:
        MOV dword ptr [ebp - 0x1b0], eax
    pathAppendPieceBody_0043fd09:
        MOV edx, dword ptr [ebp - 0x188]
    pathAppendPieceBody_0043fd0f:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathAppendPieceBody_0043fd15:
        MOV dword ptr [ebp - 0x1ac], edx
    pathAppendPieceBody_0043fd1b:
        MOV esi, dword ptr [ebp - 0x184]
    pathAppendPieceBody_0043fd21:
        MOV dword ptr [ebp - 0x1a8], esi
    pathAppendPieceBody_0043fd27:
        MOV dword ptr [ebp - 0x114], 0
    pathAppendPieceBody_0043fd31:
        MOV edi, dword ptr [ecx]
    pathAppendPieceBody_0043fd33:
        PUSH 0x20
    pathAppendPieceBody_0043fd35:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x10]
    pathAppendPieceBody_0043fd38:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_0043fd3b:
        MOV dword ptr [ebp - 0x134], eax
    pathAppendPieceBody_0043fd41:
        MOV dword ptr [ebp - 0x120], 0
    pathAppendPieceBody_0043fd4b:
        MOV dword ptr [ebp - 4], 1
    pathAppendPieceBody_0043fd52:
        TEST eax, eax
    pathAppendPieceBody_0043fd54:
        JE pathAppendPieceBody_0043fd8d
    pathAppendPieceBody_0043fd56:
        MOV dword ptr [ebp - 0x120], 1
    pathAppendPieceBody_0043fd60:
        MOV edx, eax
    pathAppendPieceBody_0043fd62:
        XOR ecx, ecx
    pathAppendPieceBody_0043fd64:
        MOV dword ptr [edx + 4], 0xffffffff
    pathAppendPieceBody_0043fd6b:
        MOV dword ptr [edx], offset pathCurveMethods
    pathAppendPieceBody_0043fd71:
        MOV eax, dword ptr [pathScoreAllocator]
    pathAppendPieceBody_0043fd76:
        MOV dword ptr [edx + 0x18], ecx
    pathAppendPieceBody_0043fd79:
        MOV dword ptr [edx + 0x14], ecx
    pathAppendPieceBody_0043fd7c:
        MOV dword ptr [edx + 0x10], ecx
    pathAppendPieceBody_0043fd7f:
        MOV dword ptr [edx + 0x1c], eax
    pathAppendPieceBody_0043fd82:
        MOV dword ptr [edx + 8], ecx
    pathAppendPieceBody_0043fd85:
        MOV dword ptr [ebp - 0x114], ecx
    pathAppendPieceBody_0043fd8b:
        JMP pathAppendPieceBody_0043fd92
    pathAppendPieceBody_0043fd8d:
        XOR eax, eax
    pathAppendPieceBody_0043fd8f:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_0043fd92:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathAppendPieceBody_0043fd99:
        MOV ecx, dword ptr [ebp - 0x34]
    pathAppendPieceBody_0043fd9c:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fd9e:
        ADD esp, -8
    pathAppendPieceBody_0043fda1:
        LEA eax, [ebp - 0xa0]
    pathAppendPieceBody_0043fda7:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fdaa:
        FLD dword ptr [ebp - 0x48]
    pathAppendPieceBody_0043fdad:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fdb1:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043fdb4:
        MOVZX eax, byte ptr [ebx + 0xc]
    pathAppendPieceBody_0043fdb8:
        TEST eax, eax
    pathAppendPieceBody_0043fdba:
        JNE pathAppendPieceBody_0043fdc1
    pathAppendPieceBody_0043fdbc:
        FLD dword ptr [ebp - 0x38]
    pathAppendPieceBody_0043fdbf:
        JMP pathAppendPieceBody_0043fdcc
    pathAppendPieceBody_0043fdc1:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043fdc4:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0043fdc6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0043fdc9:
        FSUB dword ptr [ebp - 0x38]
    pathAppendPieceBody_0043fdcc:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0043fdcf:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0043fdd1:
        ADD esp, -8
    pathAppendPieceBody_0043fdd4:
        LEA eax, [ebp - 0xf8]
    pathAppendPieceBody_0043fdda:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0043fddd:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0043fde1:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_0043fde4:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_0043fde7:
        MOV edx, dword ptr [eax + 8]
    pathAppendPieceBody_0043fdea:
        TEST edx, edx
    pathAppendPieceBody_0043fdec:
        MOV dword ptr [ebp - 0x50], edx
    pathAppendPieceBody_0043fdef:
        JE pathAppendPieceBody_0044093b
    pathAppendPieceBody_0043fdf5:
        MOV edx, dword ptr [ebp - 0x1d4]
    pathAppendPieceBody_0043fdfb:
        MOV eax, dword ptr [ebp - 0x50]
    pathAppendPieceBody_0043fdfe:
        MOV dword ptr [eax + 8], edx
    pathAppendPieceBody_0043fe01:
        MOV ecx, dword ptr [ebp - 0x1d0]
    pathAppendPieceBody_0043fe07:
        MOV dword ptr [eax + 0xc], ecx
    pathAppendPieceBody_0043fe0a:
        MOV esi, dword ptr [ebp - 0x1cc]
    pathAppendPieceBody_0043fe10:
        MOV dword ptr [eax + 0x10], esi
    pathAppendPieceBody_0043fe13:
        FLD dword ptr [ebp - 0x1c8]
    pathAppendPieceBody_0043fe19:
        FSUB dword ptr [ebp - 0x1d4]
    pathAppendPieceBody_0043fe1f:
        FLD dword ptr [ebp - 0x1c4]
    pathAppendPieceBody_0043fe25:
        FSUB dword ptr [ebp - 0x1d0]
    pathAppendPieceBody_0043fe2b:
        FLD dword ptr [ebp - 0x1c0]
    pathAppendPieceBody_0043fe31:
        FSUB dword ptr [ebp - 0x1cc]
    pathAppendPieceBody_0043fe37:
        FXCH st(2)
    pathAppendPieceBody_0043fe39:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043fe3f:
        FST dword ptr [ebp - 0x2c]
    pathAppendPieceBody_0043fe42:
        FXCH st(1)
    pathAppendPieceBody_0043fe44:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043fe4a:
        FST dword ptr [ebp - 0x28]
    pathAppendPieceBody_0043fe4d:
        FXCH st(2)
    pathAppendPieceBody_0043fe4f:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043fe55:
        FST dword ptr [ebp - 0x24]
    pathAppendPieceBody_0043fe58:
        FXCH st(1)
    pathAppendPieceBody_0043fe5a:
        FSTP dword ptr [ebp - 0x140]
    pathAppendPieceBody_0043fe60:
        FXCH st(1)
    pathAppendPieceBody_0043fe62:
        FSTP dword ptr [ebp - 0x13c]
    pathAppendPieceBody_0043fe68:
        MOV edi, dword ptr [ebp - 0x140]
    pathAppendPieceBody_0043fe6e:
        MOV edx, dword ptr [ebp - 0x13c]
    pathAppendPieceBody_0043fe74:
        FSTP dword ptr [ebp - 0x138]
    pathAppendPieceBody_0043fe7a:
        MOV dword ptr [eax + 0x14], edi
    pathAppendPieceBody_0043fe7d:
        MOV dword ptr [eax + 0x18], edx
    pathAppendPieceBody_0043fe80:
        MOV edx, dword ptr [ebp - 0x138]
    pathAppendPieceBody_0043fe86:
        MOV dword ptr [eax + 0x1c], edx
    pathAppendPieceBody_0043fe89:
        FLD dword ptr [ebp - 0x1c8]
    pathAppendPieceBody_0043fe8f:
        FMUL dword ptr [pathRegistryLiteral_008f9d08]
    pathAppendPieceBody_0043fe95:
        FLD dword ptr [ebp - 0x1c4]
    pathAppendPieceBody_0043fe9b:
        FMUL dword ptr [pathRegistryLiteral_008f9d08]
    pathAppendPieceBody_0043fea1:
        FLD dword ptr [ebp - 0x1c0]
    pathAppendPieceBody_0043fea7:
        FMUL dword ptr [pathRegistryLiteral_008f9d08]
    pathAppendPieceBody_0043fead:
        FXCH st(2)
    pathAppendPieceBody_0043feaf:
        FSUBR dword ptr [ebp - 0x1d4]
    pathAppendPieceBody_0043feb5:
        FXCH st(1)
    pathAppendPieceBody_0043feb7:
        FSUBR dword ptr [ebp - 0x1d0]
    pathAppendPieceBody_0043febd:
        FXCH st(2)
    pathAppendPieceBody_0043febf:
        FSUBR dword ptr [ebp - 0x1cc]
    pathAppendPieceBody_0043fec5:
        FXCH st(1)
    pathAppendPieceBody_0043fec7:
        FADD dword ptr [ebp - 0x1bc]
    pathAppendPieceBody_0043fecd:
        FXCH st(2)
    pathAppendPieceBody_0043fecf:
        FADD dword ptr [ebp - 0x1b8]
    pathAppendPieceBody_0043fed5:
        FXCH st(1)
    pathAppendPieceBody_0043fed7:
        FADD dword ptr [ebp - 0x1b4]
    pathAppendPieceBody_0043fedd:
        FXCH st(2)
    pathAppendPieceBody_0043fedf:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043fee5:
        FXCH st(1)
    pathAppendPieceBody_0043fee7:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043feed:
        FXCH st(2)
    pathAppendPieceBody_0043feef:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043fef5:
        FST dword ptr [ebp - 0x20]
    pathAppendPieceBody_0043fef8:
        FXCH st(1)
    pathAppendPieceBody_0043fefa:
        FST dword ptr [ebp - 0x14c]
    pathAppendPieceBody_0043ff00:
        FXCH st(2)
    pathAppendPieceBody_0043ff02:
        FST dword ptr [ebp - 0x148]
    pathAppendPieceBody_0043ff08:
        MOV edx, dword ptr [ebp - 0x14c]
    pathAppendPieceBody_0043ff0e:
        FXCH st(1)
    pathAppendPieceBody_0043ff10:
        FSTP dword ptr [ebp - 0x144]
    pathAppendPieceBody_0043ff16:
        MOV dword ptr [eax + 0x20], edx
    pathAppendPieceBody_0043ff19:
        MOV edx, dword ptr [ebp - 0x148]
    pathAppendPieceBody_0043ff1f:
        MOV dword ptr [eax + 0x24], edx
    pathAppendPieceBody_0043ff22:
        MOV edx, dword ptr [ebp - 0x144]
    pathAppendPieceBody_0043ff28:
        MOV dword ptr [eax + 0x28], edx
    pathAppendPieceBody_0043ff2b:
        FLD dword ptr [ebp - 0x1b0]
    pathAppendPieceBody_0043ff31:
        FSUB dword ptr [ebp - 0x1d4]
    pathAppendPieceBody_0043ff37:
        FLD dword ptr [ebp - 0x1ac]
    pathAppendPieceBody_0043ff3d:
        FSUB dword ptr [ebp - 0x1d0]
    pathAppendPieceBody_0043ff43:
        FLD dword ptr [ebp - 0x1a8]
    pathAppendPieceBody_0043ff49:
        FSUB dword ptr [ebp - 0x1cc]
    pathAppendPieceBody_0043ff4f:
        FLD dword ptr [ebp - 0x1c8]
    pathAppendPieceBody_0043ff55:
        FSUB dword ptr [ebp - 0x1bc]
    pathAppendPieceBody_0043ff5b:
        FLD dword ptr [ebp - 0x1c4]
    pathAppendPieceBody_0043ff61:
        FSUB dword ptr [ebp - 0x1b8]
    pathAppendPieceBody_0043ff67:
        FLD dword ptr [ebp - 0x1c0]
    pathAppendPieceBody_0043ff6d:
        FSUB dword ptr [ebp - 0x1b4]
    pathAppendPieceBody_0043ff73:
        FXCH st(2)
    pathAppendPieceBody_0043ff75:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043ff7b:
        FADDP st(5), st(0)
    pathAppendPieceBody_0043ff7d:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043ff83:
        FADDP st(3), st(0)
    pathAppendPieceBody_0043ff85:
        FLD st(3)
    pathAppendPieceBody_0043ff87:
        FXCH st(1)
    pathAppendPieceBody_0043ff89:
        FMUL dword ptr [pathRegistryLiteral_008f9d04]
    pathAppendPieceBody_0043ff8f:
        FADDP st(2), st(0)
    pathAppendPieceBody_0043ff91:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043ff93:
        FXCH st(3)
    pathAppendPieceBody_0043ff95:
        FST dword ptr [ebp - 0x158]
    pathAppendPieceBody_0043ff9b:
        MOV edx, dword ptr [ebp - 0x158]
    pathAppendPieceBody_0043ffa1:
        FLD st(2)
    pathAppendPieceBody_0043ffa3:
        FXCH st(3)
    pathAppendPieceBody_0043ffa5:
        FST dword ptr [ebp - 0x154]
    pathAppendPieceBody_0043ffab:
        FXCH st(3)
    pathAppendPieceBody_0043ffad:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043ffaf:
        FADDP st(4), st(0)
    pathAppendPieceBody_0043ffb1:
        FXCH st(1)
    pathAppendPieceBody_0043ffb3:
        FST dword ptr [ebp - 0x150]
    pathAppendPieceBody_0043ffb9:
        FLD st(0)
    pathAppendPieceBody_0043ffbb:
        FMUL st(0), st(0)
    pathAppendPieceBody_0043ffbd:
        MOV dword ptr [eax + 0x2c], edx
    pathAppendPieceBody_0043ffc0:
        MOV edx, dword ptr [ebp - 0x154]
    pathAppendPieceBody_0043ffc6:
        FADDP st(4), st(0)
    pathAppendPieceBody_0043ffc8:
        MOV dword ptr [eax + 0x30], edx
    pathAppendPieceBody_0043ffcb:
        MOV edx, dword ptr [ebp - 0x150]
    pathAppendPieceBody_0043ffd1:
        FLD st(1)
    pathAppendPieceBody_0043ffd3:
        MOV dword ptr [eax + 0x34], edx
    pathAppendPieceBody_0043ffd6:
        FMUL st(0), st(6)
    pathAppendPieceBody_0043ffd8:
        FLD st(3)
    pathAppendPieceBody_0043ffda:
        FXCH st(5)
    pathAppendPieceBody_0043ffdc:
        FMUL dword ptr [pathRegistryLiteral_008f9d0c]
    pathAppendPieceBody_0043ffe2:
        FXCH st(5)
    pathAppendPieceBody_0043ffe4:
        FMUL st(0), st(6)
    pathAppendPieceBody_0043ffe6:
        FADDP st(1), st(0)
    pathAppendPieceBody_0043ffe8:
        FXCH st(4)
    pathAppendPieceBody_0043ffea:
        FSTP dword ptr [ebp - 0x48]
    pathAppendPieceBody_0043ffed:
        FLD st(0)
    pathAppendPieceBody_0043ffef:
        FLD dword ptr [ebp - 0x20]
    pathAppendPieceBody_0043fff2:
        FMUL st(1), st(0)
    pathAppendPieceBody_0043fff4:
        FXCH st(1)
    pathAppendPieceBody_0043fff6:
        FADDP st(5), st(0)
    pathAppendPieceBody_0043fff8:
        FXCH st(4)
    pathAppendPieceBody_0043fffa:
        FMUL dword ptr [pathRegistryLiteral_008f9d10]
    pathAppendPieceBody_00440000:
        FLD st(5)
    pathAppendPieceBody_00440002:
        FMUL st(0), st(0)
    pathAppendPieceBody_00440004:
        FXCH st(1)
    pathAppendPieceBody_00440006:
        FSTP dword ptr [ebp - 0x4c]
    pathAppendPieceBody_00440009:
        FLD st(6)
    pathAppendPieceBody_0044000b:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044000d:
        FADDP st(1), st(0)
    pathAppendPieceBody_0044000f:
        FXCH st(4)
    pathAppendPieceBody_00440011:
        FMUL st(0), st(0)
    pathAppendPieceBody_00440013:
        FADDP st(4), st(0)
    pathAppendPieceBody_00440015:
        FLD dword ptr [ebp - 0x2c]
    pathAppendPieceBody_00440018:
        FMUL st(2), st(0)
    pathAppendPieceBody_0044001a:
        FMUL st(6), st(0)
    pathAppendPieceBody_0044001c:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044001e:
        FLD dword ptr [ebp - 0x28]
    pathAppendPieceBody_00440021:
        FMUL st(4), st(0)
    pathAppendPieceBody_00440023:
        FXCH st(4)
    pathAppendPieceBody_00440025:
        FADDP st(3), st(0)
    pathAppendPieceBody_00440027:
        FLD dword ptr [ebp - 0x24]
    pathAppendPieceBody_0044002a:
        FMUL st(2), st(0)
    pathAppendPieceBody_0044002c:
        FXCH st(2)
    pathAppendPieceBody_0044002e:
        FADDP st(3), st(0)
    pathAppendPieceBody_00440030:
        FXCH st(4)
    pathAppendPieceBody_00440032:
        FMUL dword ptr [pathRegistryLiteral_008f9d14]
    pathAppendPieceBody_00440038:
        FXCH st(3)
    pathAppendPieceBody_0044003a:
        FMUL st(5), st(0)
    pathAppendPieceBody_0044003c:
        FXCH st(5)
    pathAppendPieceBody_0044003e:
        FADDP st(6), st(0)
    pathAppendPieceBody_00440040:
        FXCH st(1)
    pathAppendPieceBody_00440042:
        FMUL dword ptr [pathRegistryLiteral_008f9d18]
    pathAppendPieceBody_00440048:
        FADDP st(2), st(0)
    pathAppendPieceBody_0044004a:
        FXCH st(3)
    pathAppendPieceBody_0044004c:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044004e:
        FLD dword ptr [ebp - 0x20]
    pathAppendPieceBody_00440051:
        FMUL st(0), st(4)
    pathAppendPieceBody_00440053:
        FADDP st(5), st(0)
    pathAppendPieceBody_00440055:
        FXCH st(4)
    pathAppendPieceBody_00440057:
        FMUL dword ptr [pathRegistryLiteral_008f9d14]
    pathAppendPieceBody_0044005d:
        FXCH st(4)
    pathAppendPieceBody_0044005f:
        FADDP st(2), st(0)
    pathAppendPieceBody_00440061:
        FXCH st(2)
    pathAppendPieceBody_00440063:
        FMUL st(0), st(0)
    pathAppendPieceBody_00440065:
        FADDP st(1), st(0)
    pathAppendPieceBody_00440067:
        FLD dword ptr [pathRegistryLiteral_008f9d1c]
    pathAppendPieceBody_0044006d:
        FLD st(0)
    pathAppendPieceBody_0044006f:
        FMUL dword ptr [ebp - 0x48]
    pathAppendPieceBody_00440072:
        FADD dword ptr [ebp - 0x4c]
    pathAppendPieceBody_00440075:
        FMUL st(0), st(1)
    pathAppendPieceBody_00440077:
        FADD st(0), st(3)
    pathAppendPieceBody_00440079:
        FMUL st(0), st(1)
    pathAppendPieceBody_0044007b:
        FADD st(0), st(4)
    pathAppendPieceBody_0044007d:
        FMULP st(1), st(0)
    pathAppendPieceBody_0044007f:
        FADD st(0), st(1)
    pathAppendPieceBody_00440081:
        FSTP dword ptr [ebp - 0x100]
    pathAppendPieceBody_00440087:
        MOV ecx, dword ptr [ebp - 0x100]
    pathAppendPieceBody_0044008d:
        TEST ecx, ecx
    pathAppendPieceBody_0044008f:
        JNE pathAppendPieceBody_004400a1
    pathAppendPieceBody_00440091:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440097:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0044009d:
        FXCH st(1)
    pathAppendPieceBody_0044009f:
        JMP pathAppendPieceBody_004400d6
    pathAppendPieceBody_004400a1:
        MOV eax, ecx
    pathAppendPieceBody_004400a3:
        SHR eax, 8
    pathAppendPieceBody_004400a6:
        MOVZX edx, ax
    pathAppendPieceBody_004400a9:
        ADD ecx, 0xc0800000
    pathAppendPieceBody_004400af:
        SHR ecx, 1
    pathAppendPieceBody_004400b1:
        ADD ecx, 0x3f800000
    pathAppendPieceBody_004400b7:
        AND ecx, 0x7f800000
    pathAppendPieceBody_004400bd:
        PUSH eax
        MOV eax, dword ptr [pathSqrtMantissas]
        OR ecx, dword ptr [eax + edx*4]
        POP eax
    pathAppendPieceBody_004400c4:
        MOV dword ptr [ebp - 0x100], ecx
    pathAppendPieceBody_004400ca:
        FLD dword ptr [ebp - 0x100]
    pathAppendPieceBody_004400d0:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004400d6:
        FLD dword ptr [pathRegistryLiteral_008f9cf8]
    pathAppendPieceBody_004400dc:
        FLD dword ptr [ebp - 0x48]
    pathAppendPieceBody_004400df:
        FMUL st(0), st(1)
    pathAppendPieceBody_004400e1:
        FADD dword ptr [ebp - 0x4c]
    pathAppendPieceBody_004400e4:
        FMUL st(0), st(1)
    pathAppendPieceBody_004400e6:
        FADD st(0), st(5)
    pathAppendPieceBody_004400e8:
        FMUL st(0), st(1)
    pathAppendPieceBody_004400ea:
        FADD st(0), st(6)
    pathAppendPieceBody_004400ec:
        FMULP st(1), st(0)
    pathAppendPieceBody_004400ee:
        FADD st(0), st(3)
    pathAppendPieceBody_004400f0:
        FSTP dword ptr [ebp - 0x108]
    pathAppendPieceBody_004400f6:
        MOV ecx, dword ptr [ebp - 0x108]
    pathAppendPieceBody_004400fc:
        TEST ecx, ecx
    pathAppendPieceBody_004400fe:
        JNE pathAppendPieceBody_00440104
    pathAppendPieceBody_00440100:
        FLD st(0)
    pathAppendPieceBody_00440102:
        JMP pathAppendPieceBody_00440133
    pathAppendPieceBody_00440104:
        MOV eax, ecx
    pathAppendPieceBody_00440106:
        SHR eax, 8
    pathAppendPieceBody_00440109:
        MOVZX edx, ax
    pathAppendPieceBody_0044010c:
        ADD ecx, 0xc0800000
    pathAppendPieceBody_00440112:
        SHR ecx, 1
    pathAppendPieceBody_00440114:
        ADD ecx, 0x3f800000
    pathAppendPieceBody_0044011a:
        AND ecx, 0x7f800000
    pathAppendPieceBody_00440120:
        PUSH eax
        MOV eax, dword ptr [pathSqrtMantissas]
        OR ecx, dword ptr [eax + edx*4]
        POP eax
    pathAppendPieceBody_00440127:
        MOV dword ptr [ebp - 0x108], ecx
    pathAppendPieceBody_0044012d:
        FLD dword ptr [ebp - 0x108]
    pathAppendPieceBody_00440133:
        FLD dword ptr [pathRegistryLiteral_008f9d20]
    pathAppendPieceBody_00440139:
        FLD dword ptr [ebp - 0x48]
    pathAppendPieceBody_0044013c:
        FMUL st(0), st(1)
    pathAppendPieceBody_0044013e:
        FADD dword ptr [ebp - 0x4c]
    pathAppendPieceBody_00440141:
        FMUL st(0), st(1)
    pathAppendPieceBody_00440143:
        FADDP st(6), st(0)
    pathAppendPieceBody_00440145:
        FMUL st(5), st(0)
    pathAppendPieceBody_00440147:
        FXCH st(6)
    pathAppendPieceBody_00440149:
        FADDP st(5), st(0)
    pathAppendPieceBody_0044014b:
        FXCH st(5)
    pathAppendPieceBody_0044014d:
        FMULP st(4), st(0)
    pathAppendPieceBody_0044014f:
        FXCH st(2)
    pathAppendPieceBody_00440151:
        FADDP st(3), st(0)
    pathAppendPieceBody_00440153:
        FXCH st(2)
    pathAppendPieceBody_00440155:
        FSTP dword ptr [ebp - 0x110]
    pathAppendPieceBody_0044015b:
        MOV ecx, dword ptr [ebp - 0x110]
    pathAppendPieceBody_00440161:
        TEST ecx, ecx
    pathAppendPieceBody_00440163:
        JNE pathAppendPieceBody_00440169
    pathAppendPieceBody_00440165:
        FLD st(0)
    pathAppendPieceBody_00440167:
        JMP pathAppendPieceBody_00440198
    pathAppendPieceBody_00440169:
        MOV eax, ecx
    pathAppendPieceBody_0044016b:
        SHR eax, 8
    pathAppendPieceBody_0044016e:
        MOVZX edx, ax
    pathAppendPieceBody_00440171:
        ADD ecx, 0xc0800000
    pathAppendPieceBody_00440177:
        SHR ecx, 1
    pathAppendPieceBody_00440179:
        ADD ecx, 0x3f800000
    pathAppendPieceBody_0044017f:
        AND ecx, 0x7f800000
    pathAppendPieceBody_00440185:
        PUSH eax
        MOV eax, dword ptr [pathSqrtMantissas]
        OR ecx, dword ptr [eax + edx*4]
        POP eax
    pathAppendPieceBody_0044018c:
        MOV dword ptr [ebp - 0x110], ecx
    pathAppendPieceBody_00440192:
        FLD dword ptr [ebp - 0x110]
    pathAppendPieceBody_00440198:
        FLD dword ptr [pathRegistryLiteral_008f9d24]
    pathAppendPieceBody_0044019e:
        FMUL st(3), st(0)
    pathAppendPieceBody_004401a0:
        FMULP st(1), st(0)
    pathAppendPieceBody_004401a2:
        FXCH st(3)
    pathAppendPieceBody_004401a4:
        FMUL dword ptr [pathRegistryLiteral_008f9d28]
    pathAppendPieceBody_004401aa:
        FADDP st(2), st(0)
    pathAppendPieceBody_004401ac:
        FXCH st(2)
    pathAppendPieceBody_004401ae:
        FADDP st(1), st(0)
    pathAppendPieceBody_004401b0:
        FMUL dword ptr [pathRegistryLiteral_008f9d2c]
    pathAppendPieceBody_004401b6:
        MOV edx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_004401b9:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_004401bc:
        FSTP dword ptr [edx]
    pathAppendPieceBody_004401be:
        MOV edx, dword ptr [ecx + 8]
    pathAppendPieceBody_004401c1:
        FLD dword ptr [edx]
    pathAppendPieceBody_004401c3:
        FCOM st(1)
    pathAppendPieceBody_004401c5:
        FNSTSW ax
    pathAppendPieceBody_004401c7:
        SAHF
    pathAppendPieceBody_004401c8:
        JE pathAppendPieceBody_0044092f
    pathAppendPieceBody_004401ce:
        FSTP st(1)
    pathAppendPieceBody_004401d0:
        FDIVR dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_004401d6:
        MOV eax, ecx
    pathAppendPieceBody_004401d8:
        FSTP dword ptr [eax + 0xc]
    pathAppendPieceBody_004401db:
        FLD dword ptr [edx]
    pathAppendPieceBody_004401dd:
        FCOM qword ptr [pathRegistryLiteral_008f9c28]
    pathAppendPieceBody_004401e3:
        FNSTSW ax
    pathAppendPieceBody_004401e5:
        SAHF
    pathAppendPieceBody_004401e6:
        JBE pathAppendPieceBody_0044021f
    pathAppendPieceBody_004401e8:
        FSTP st(0)
    pathAppendPieceBody_004401ea:
        MOV ecx, offset pathRegistryString_009c4350
    pathAppendPieceBody_004401ef:
        MOV edx, 0xfa
    pathAppendPieceBody_004401f4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathDiagnosticContext
    pathAppendPieceBody_004401f9:
        ADD esp, -0xc
    pathAppendPieceBody_004401fc:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_004401ff:
        MOV edx, dword ptr [eax + 8]
    pathAppendPieceBody_00440202:
        MOV dword ptr [esp], offset pathRegistryString_009c4370
    pathAppendPieceBody_00440209:
        FLD dword ptr [edx]
    pathAppendPieceBody_0044020b:
        FSTP qword ptr [esp + 4]
    pathAppendPieceBody_0044020f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathDiagnostic
    pathAppendPieceBody_00440214:
        ADD esp, 0xc
    pathAppendPieceBody_00440217:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_0044021a:
        MOV edx, dword ptr [eax + 8]
    pathAppendPieceBody_0044021d:
        FLD dword ptr [edx]
    pathAppendPieceBody_0044021f:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_00440222:
        FNSTCW word ptr [ebp - 0x78]
    pathAppendPieceBody_00440225:
        MOVZX eax, word ptr [ebp - 0x78]
    pathAppendPieceBody_00440229:
        OR eax, 0xc00
    pathAppendPieceBody_0044022e:
        MOV dword ptr [ebp - 0x70], eax
    pathAppendPieceBody_00440231:
        FLDCW word ptr [ebp - 0x70]
    pathAppendPieceBody_00440234:
        FISTP dword ptr [ebp - 0x68]
    pathAppendPieceBody_00440237:
        FLDCW word ptr [ebp - 0x78]
    pathAppendPieceBody_0044023a:
        MOV edx, dword ptr [ebp - 0x68]
    pathAppendPieceBody_0044023d:
        LEA eax, [ecx + 0x10]
    pathAppendPieceBody_00440240:
        MOV dword ptr [ebp - 0x40], edx
    pathAppendPieceBody_00440243:
        CMP edx, dword ptr [ecx + 0x10]
    pathAppendPieceBody_00440246:
        MOV dword ptr [ebp - 0x44], eax
    pathAppendPieceBody_00440249:
        JG pathAppendPieceBody_00440255
    pathAppendPieceBody_0044024b:
        MOV edx, eax
    pathAppendPieceBody_0044024d:
        MOV eax, dword ptr [ebp - 0x40]
    pathAppendPieceBody_00440250:
        MOV dword ptr [edx + 4], eax
    pathAppendPieceBody_00440253:
        JMP pathAppendPieceBody_0044028f
    pathAppendPieceBody_00440255:
        MOV esi, eax
    pathAppendPieceBody_00440257:
        MOV ecx, dword ptr [esi + 0xc]
    pathAppendPieceBody_0044025a:
        MOV eax, edx
    pathAppendPieceBody_0044025c:
        MOV dword ptr [ebp - 0x50], ecx
    pathAppendPieceBody_0044025f:
        LEA edx, [eax + eax]
    pathAppendPieceBody_00440262:
        ADD edx, edx
    pathAppendPieceBody_00440264:
        ADD edx, edx
    pathAppendPieceBody_00440266:
        MOV edi, dword ptr [ecx]
    pathAppendPieceBody_00440268:
        PUSH edx
    pathAppendPieceBody_00440269:
        PUSH dword ptr [esi + 8]
    pathAppendPieceBody_0044026c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x20]
    pathAppendPieceBody_0044026f:
        MOV esi, eax
    pathAppendPieceBody_00440271:
        MOV ecx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_00440274:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_00440276:
        PUSH esi
    pathAppendPieceBody_00440277:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_0044027a:
        TEST esi, esi
    pathAppendPieceBody_0044027c:
        JE pathAppendPieceBody_0044028f
    pathAppendPieceBody_0044027e:
        MOV ecx, dword ptr [ebp - 0x44]
    pathAppendPieceBody_00440281:
        MOV edx, dword ptr [ebp - 0x40]
    pathAppendPieceBody_00440284:
        SHR eax, 3
    pathAppendPieceBody_00440287:
        MOV dword ptr [ecx + 4], edx
    pathAppendPieceBody_0044028a:
        MOV dword ptr [ecx], eax
    pathAppendPieceBody_0044028c:
        MOV dword ptr [ecx + 8], esi
    pathAppendPieceBody_0044028f:
        XOR eax, eax
    pathAppendPieceBody_00440291:
        MOV edx, dword ptr [ebp - 0x40]
    pathAppendPieceBody_00440294:
        TEST edx, edx
    pathAppendPieceBody_00440296:
        JLE pathAppendPieceBody_004402e1
    pathAppendPieceBody_00440298:
        FLD dword ptr [ebp - 0xa0]
    pathAppendPieceBody_0044029e:
        MOV edx, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_004402a1:
        MOV ecx, dword ptr [ebp - 0x44]
    pathAppendPieceBody_004402a4:
        FLD dword ptr [ebp - 0xf8]
    pathAppendPieceBody_004402aa:
        FSUB st(0), st(1)
    pathAppendPieceBody_004402ac:
        MOV esi, dword ptr [ecx + 8]
    pathAppendPieceBody_004402af:
        FLD dword ptr [ebp - 0x9c]
    pathAppendPieceBody_004402b5:
        MOV edi, dword ptr [ebp - 0x40]
    pathAppendPieceBody_004402b8:
        FLD dword ptr [ebp - 0xf4]
    pathAppendPieceBody_004402be:
        FSUB st(0), st(1)
    pathAppendPieceBody_004402c0:
        MOV dword ptr [ebp - 0x60], eax
    pathAppendPieceBody_004402c3:
        FILD dword ptr [ebp - 0x60]
    pathAppendPieceBody_004402c6:
        FMUL dword ptr [edx + 0xc]
    pathAppendPieceBody_004402c9:
        FMUL st(3), st(0)
    pathAppendPieceBody_004402cb:
        FMULP st(1), st(0)
    pathAppendPieceBody_004402cd:
        FXCH st(2)
    pathAppendPieceBody_004402cf:
        FADDP st(3), st(0)
    pathAppendPieceBody_004402d1:
        FADDP st(1), st(0)
    pathAppendPieceBody_004402d3:
        FXCH st(1)
    pathAppendPieceBody_004402d5:
        FSTP dword ptr [esi + eax*8]
    pathAppendPieceBody_004402d8:
        FSTP dword ptr [esi + eax*8 + 4]
    pathAppendPieceBody_004402dc:
        INC eax
    pathAppendPieceBody_004402dd:
        CMP eax, edi
    pathAppendPieceBody_004402df:
        JL pathAppendPieceBody_00440298
    pathAppendPieceBody_004402e1:
        MOV edx, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_004402e4:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_004402e7:
        MOV dword ptr [ebp - 0x12c], edx
    pathAppendPieceBody_004402ed:
        MOV ecx, dword ptr [eax + 4]
    pathAppendPieceBody_004402f0:
        LEA edx, [ecx + 1]
    pathAppendPieceBody_004402f3:
        MOV eax, dword ptr [eax]
    pathAppendPieceBody_004402f5:
        CMP edx, eax
    pathAppendPieceBody_004402f7:
        JG pathAppendPieceBody_00440314
    pathAppendPieceBody_004402f9:
        ADD ecx, ecx
    pathAppendPieceBody_004402fb:
        ADD ecx, ecx
    pathAppendPieceBody_004402fd:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_00440300:
        ADD ecx, dword ptr [eax + 8]
    pathAppendPieceBody_00440303:
        MOV edx, dword ptr [ebp - 0x12c]
    pathAppendPieceBody_00440309:
        MOV dword ptr [ecx], edx
    pathAppendPieceBody_0044030b:
        MOV edx, dword ptr [eax + 4]
    pathAppendPieceBody_0044030e:
        INC edx
    pathAppendPieceBody_0044030f:
        MOV dword ptr [eax + 4], edx
    pathAppendPieceBody_00440312:
        JMP pathAppendPieceBody_0044037f
    pathAppendPieceBody_00440314:
        JLE pathAppendPieceBody_00440330
    pathAppendPieceBody_00440316:
        ADD ecx, 8
    pathAppendPieceBody_00440319:
        MOV eax, 0x80000001
    pathAppendPieceBody_0044031e:
        IMUL ecx
    pathAppendPieceBody_00440320:
        ADD edx, ecx
    pathAppendPieceBody_00440322:
        SAR edx, 2
    pathAppendPieceBody_00440325:
        SAR ecx, 0x1f
    pathAppendPieceBody_00440328:
        SUB edx, ecx
    pathAppendPieceBody_0044032a:
        ADD edx, edx
    pathAppendPieceBody_0044032c:
        ADD edx, edx
    pathAppendPieceBody_0044032e:
        ADD edx, edx
    pathAppendPieceBody_00440330:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_00440333:
        MOV ecx, dword ptr [eax + 0xc]
    pathAppendPieceBody_00440336:
        ADD edx, edx
    pathAppendPieceBody_00440338:
        MOV dword ptr [ebp - 0x50], ecx
    pathAppendPieceBody_0044033b:
        ADD edx, edx
    pathAppendPieceBody_0044033d:
        MOV esi, dword ptr [ecx]
    pathAppendPieceBody_0044033f:
        PUSH edx
    pathAppendPieceBody_00440340:
        PUSH dword ptr [eax + 8]
    pathAppendPieceBody_00440343:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [esi + 0x20]
    pathAppendPieceBody_00440346:
        MOV esi, eax
    pathAppendPieceBody_00440348:
        MOV ecx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_0044034b:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0044034d:
        PUSH esi
    pathAppendPieceBody_0044034e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_00440351:
        TEST esi, esi
    pathAppendPieceBody_00440353:
        JE pathAppendPieceBody_0044087b
    pathAppendPieceBody_00440359:
        SHR eax, 2
    pathAppendPieceBody_0044035c:
        MOV edx, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0044035f:
        MOV dword ptr [edx], eax
    pathAppendPieceBody_00440361:
        MOV dword ptr [edx + 8], esi
    pathAppendPieceBody_00440364:
        MOV edx, dword ptr [edx + 4]
    pathAppendPieceBody_00440367:
        ADD edx, edx
    pathAppendPieceBody_00440369:
        ADD edx, edx
    pathAppendPieceBody_0044036b:
        ADD edx, esi
    pathAppendPieceBody_0044036d:
        MOV eax, dword ptr [ebp - 0x12c]
    pathAppendPieceBody_00440373:
        MOV dword ptr [edx], eax
    pathAppendPieceBody_00440375:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_00440378:
        MOV edx, dword ptr [eax + 4]
    pathAppendPieceBody_0044037b:
        INC edx
    pathAppendPieceBody_0044037c:
        MOV dword ptr [eax + 4], edx
    pathAppendPieceBody_0044037f:
        MOV dword ptr [ebp - 0x118], 0
    pathAppendPieceBody_00440389:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathAppendPieceBody_0044038f:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_00440391:
        PUSH 0x48
    pathAppendPieceBody_00440393:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathAppendPieceBody_00440396:
        MOV dword ptr [ebp - 0xfc], eax
    pathAppendPieceBody_0044039c:
        MOV dword ptr [ebp - 0x124], 0
    pathAppendPieceBody_004403a6:
        MOV dword ptr [ebp - 4], 3
    pathAppendPieceBody_004403ad:
        TEST eax, eax
    pathAppendPieceBody_004403af:
        JE pathAppendPieceBody_004403ee
    pathAppendPieceBody_004403b1:
        MOV eax, 1
    pathAppendPieceBody_004403b6:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_004403b9:
        MOV dword ptr [ebp - 0x118], eax
    pathAppendPieceBody_004403bf:
        MOV dword ptr [ebp - 0x124], eax
    pathAppendPieceBody_004403c5:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_004403c7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathAppendPieceBody_004403ca:
        MOV edx, dword ptr [ebp - 0xfc]
    pathAppendPieceBody_004403d0:
        MOV dword ptr [edx + 4], eax
    pathAppendPieceBody_004403d3:
        MOV dword ptr [edx], offset pathLineMethods
    pathAppendPieceBody_004403d9:
        MOV eax, dword ptr [ebp - 0xfc]
    pathAppendPieceBody_004403df:
        MOV dword ptr [ebp - 0x118], 0
    pathAppendPieceBody_004403e9:
        MOV dword ptr [ebp - 0x50], eax
    pathAppendPieceBody_004403ec:
        JMP pathAppendPieceBody_004403f3
    pathAppendPieceBody_004403ee:
        XOR eax, eax
    pathAppendPieceBody_004403f0:
        MOV dword ptr [ebp - 0x50], eax
    pathAppendPieceBody_004403f3:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathAppendPieceBody_004403fa:
        MOVZX eax, byte ptr [ebx + 0xc]
    pathAppendPieceBody_004403fe:
        TEST eax, eax
    pathAppendPieceBody_00440400:
        JNE pathAppendPieceBody_004405b1
    pathAppendPieceBody_00440406:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_00440409:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0044040b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_0044040e:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_00440411:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_00440413:
        ADD esp, -8
    pathAppendPieceBody_00440416:
        LEA eax, [ebp - 0x214]
    pathAppendPieceBody_0044041c:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0044041f:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_00440423:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_00440426:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_00440429:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0044042b:
        ADD esp, -8
    pathAppendPieceBody_0044042e:
        LEA eax, [ebp - 0x1f4]
    pathAppendPieceBody_00440434:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_00440437:
        FLD dword ptr [ebp - 0x38]
    pathAppendPieceBody_0044043a:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0044043e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_00440441:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_00440444:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_00440446:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_00440449:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_0044044c:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_0044044e:
        ADD esp, -8
    pathAppendPieceBody_00440451:
        LEA eax, [ebp - 0x1fc]
    pathAppendPieceBody_00440457:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_0044045a:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_0044045e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_00440461:
        MOV ecx, dword ptr [ebp - 0x1f4]
    pathAppendPieceBody_00440467:
        MOV esi, dword ptr [ebp - 0x1f0]
    pathAppendPieceBody_0044046d:
        MOV edi, dword ptr [ebp - 0x1fc]
    pathAppendPieceBody_00440473:
        MOV eax, dword ptr [ebp - 0x1f8]
    pathAppendPieceBody_00440479:
        MOV edx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_0044047c:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_0044047f:
        MOV eax, dword ptr [ebp - 0x1b0]
    pathAppendPieceBody_00440485:
        FLD dword ptr [ebp - 0x1b0]
    pathAppendPieceBody_0044048b:
        MOV dword ptr [edx + 8], eax
    pathAppendPieceBody_0044048e:
        MOV eax, dword ptr [ebp - 0x1ac]
    pathAppendPieceBody_00440494:
        FLD dword ptr [ebp - 0x1ac]
    pathAppendPieceBody_0044049a:
        MOV dword ptr [edx + 0xc], eax
    pathAppendPieceBody_0044049d:
        MOV eax, dword ptr [ebp - 0x1a8]
    pathAppendPieceBody_004404a3:
        FLD dword ptr [ebp - 0x1a8]
    pathAppendPieceBody_004404a9:
        MOV dword ptr [edx + 0x10], eax
    pathAppendPieceBody_004404ac:
        MOV eax, dword ptr [ebp - 0x214]
    pathAppendPieceBody_004404b2:
        FLD dword ptr [ebp - 0x214]
    pathAppendPieceBody_004404b8:
        MOV dword ptr [edx + 0x14], eax
    pathAppendPieceBody_004404bb:
        MOV eax, dword ptr [ebp - 0x210]
    pathAppendPieceBody_004404c1:
        FSUBRP st(3), st(0)
    pathAppendPieceBody_004404c3:
        FLD dword ptr [ebp - 0x210]
    pathAppendPieceBody_004404c9:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_004404cb:
        FLD st(2)
    pathAppendPieceBody_004404cd:
        MOV dword ptr [edx + 0x18], eax
    pathAppendPieceBody_004404d0:
        MOV eax, dword ptr [ebp - 0x20c]
    pathAppendPieceBody_004404d6:
        FMUL st(0), st(0)
    pathAppendPieceBody_004404d8:
        FLD dword ptr [ebp - 0x20c]
    pathAppendPieceBody_004404de:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_004404e0:
        FLD st(2)
    pathAppendPieceBody_004404e2:
        MOV dword ptr [edx + 0x1c], eax
    pathAppendPieceBody_004404e5:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_004404e8:
        FMUL st(0), st(0)
    pathAppendPieceBody_004404ea:
        MOV dword ptr [edx + 0x20], ecx
    pathAppendPieceBody_004404ed:
        LEA ecx, [edx + 0x14]
    pathAppendPieceBody_004404f0:
        FADDP st(1), st(0)
    pathAppendPieceBody_004404f2:
        MOV dword ptr [edx + 0x24], esi
    pathAppendPieceBody_004404f5:
        FLD st(1)
    pathAppendPieceBody_004404f7:
        FMUL st(0), st(0)
    pathAppendPieceBody_004404f9:
        MOV dword ptr [edx + 0x28], edi
    pathAppendPieceBody_004404fc:
        FADDP st(1), st(0)
    pathAppendPieceBody_004404fe:
        FSQRT
    pathAppendPieceBody_00440500:
        MOV dword ptr [edx + 0x2c], eax
    pathAppendPieceBody_00440503:
        LEA edx, [edx + 8]
    pathAppendPieceBody_00440506:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0044050c:
        FCOM st(1)
    pathAppendPieceBody_0044050e:
        FNSTSW ax
    pathAppendPieceBody_00440510:
        SAHF
    pathAppendPieceBody_00440511:
        JE pathAppendPieceBody_004407ff
    pathAppendPieceBody_00440517:
        FXCH st(1)
    pathAppendPieceBody_00440519:
        FDIV st(4), st(0)
    pathAppendPieceBody_0044051b:
        FDIV st(3), st(0)
    pathAppendPieceBody_0044051d:
        FDIVP st(2), st(0)
    pathAppendPieceBody_0044051f:
        MOV esi, dword ptr [ebp - 0x50]
    pathAppendPieceBody_00440522:
        FXCH st(3)
    pathAppendPieceBody_00440524:
        FSTP dword ptr [esi + 0x34]
    pathAppendPieceBody_00440527:
        FXCH st(1)
    pathAppendPieceBody_00440529:
        FSTP dword ptr [esi + 0x38]
    pathAppendPieceBody_0044052c:
        FSTP dword ptr [esi + 0x3c]
    pathAppendPieceBody_0044052f:
        FLD dword ptr [ecx]
    pathAppendPieceBody_00440531:
        FSUB dword ptr [edx]
    pathAppendPieceBody_00440533:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_00440536:
        FXCH st(1)
    pathAppendPieceBody_00440538:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044053a:
        FXCH st(1)
    pathAppendPieceBody_0044053c:
        FSUB dword ptr [edx + 4]
    pathAppendPieceBody_0044053f:
        FMUL st(0), st(0)
    pathAppendPieceBody_00440541:
        FADDP st(1), st(0)
    pathAppendPieceBody_00440543:
        FLD dword ptr [ecx + 8]
    pathAppendPieceBody_00440546:
        FSUB dword ptr [edx + 8]
    pathAppendPieceBody_00440549:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044054b:
        FADDP st(1), st(0)
    pathAppendPieceBody_0044054d:
        FSQRT
    pathAppendPieceBody_0044054f:
        FST dword ptr [esi + 0x40]
    pathAppendPieceBody_00440552:
        FCOM st(1)
    pathAppendPieceBody_00440554:
        FXCH st(1)
    pathAppendPieceBody_00440556:
        FSTP st(0)
    pathAppendPieceBody_00440558:
        FNSTSW ax
    pathAppendPieceBody_0044055a:
        SAHF
    pathAppendPieceBody_0044055b:
        JE pathAppendPieceBody_004407f1
    pathAppendPieceBody_00440561:
        FDIVR dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_00440567:
        MOV eax, esi
    pathAppendPieceBody_00440569:
        FSTP dword ptr [eax + 0x44]
    pathAppendPieceBody_0044056c:
        MOV edx, esi
    pathAppendPieceBody_0044056e:
        LEA ecx, [edx + 0x20]
    pathAppendPieceBody_00440571:
        LEA esi, [edx + 0x28]
    pathAppendPieceBody_00440574:
        FLD dword ptr [edx + 0x20]
    pathAppendPieceBody_00440577:
        FSUB dword ptr [edx + 0x28]
    pathAppendPieceBody_0044057a:
        FABS
    pathAppendPieceBody_0044057c:
        FLD dword ptr [pathRegistryLiteral_008f9d00]
    pathAppendPieceBody_00440582:
        FXCH st(1)
    pathAppendPieceBody_00440584:
        FCOMP st(1)
    pathAppendPieceBody_00440586:
        FNSTSW ax
    pathAppendPieceBody_00440588:
        SAHF
    pathAppendPieceBody_00440589:
        JB pathAppendPieceBody_00440591
    pathAppendPieceBody_0044058b:
        FSTP st(0)
    pathAppendPieceBody_0044058d:
        XOR eax, eax
    pathAppendPieceBody_0044058f:
        JMP pathAppendPieceBody_004405a9
    pathAppendPieceBody_00440591:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_00440594:
        FSUB dword ptr [esi + 4]
    pathAppendPieceBody_00440597:
        FABS
    pathAppendPieceBody_00440599:
        FCOMPP
    pathAppendPieceBody_0044059b:
        FNSTSW ax
    pathAppendPieceBody_0044059d:
        SAHF
    pathAppendPieceBody_0044059e:
        JAE pathAppendPieceBody_004405a7
    pathAppendPieceBody_004405a0:
        MOV eax, 1
    pathAppendPieceBody_004405a5:
        JMP pathAppendPieceBody_004405a9
    pathAppendPieceBody_004405a7:
        XOR eax, eax
    pathAppendPieceBody_004405a9:
        MOV byte ptr [edx + 0x30], al
    pathAppendPieceBody_004405ac:
        JMP pathAppendPieceBody_00440741
    pathAppendPieceBody_004405b1:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_004405b4:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_004405b6:
        LEA eax, [ebp - 0x208]
    pathAppendPieceBody_004405bc:
        PUSH 0
    pathAppendPieceBody_004405be:
        PUSH eax
    pathAppendPieceBody_004405bf:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_004405c2:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_004405c5:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_004405c7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathAppendPieceBody_004405ca:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_004405cd:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_004405cf:
        ADD esp, -8
    pathAppendPieceBody_004405d2:
        LEA eax, [ebp - 0x1e4]
    pathAppendPieceBody_004405d8:
        MOV dword ptr [esp], eax
    pathAppendPieceBody_004405db:
        FSUB dword ptr [ebp - 0x38]
    pathAppendPieceBody_004405de:
        FSTP dword ptr [esp + 4]
    pathAppendPieceBody_004405e2:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_004405e5:
        MOV ecx, dword ptr [ebx + 8]
    pathAppendPieceBody_004405e8:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_004405ea:
        LEA eax, [ebp - 0x1ec]
    pathAppendPieceBody_004405f0:
        PUSH 0
    pathAppendPieceBody_004405f2:
        PUSH eax
    pathAppendPieceBody_004405f3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathAppendPieceBody_004405f6:
        MOV ecx, dword ptr [ebp - 0x1e4]
    pathAppendPieceBody_004405fc:
        MOV esi, dword ptr [ebp - 0x1e0]
    pathAppendPieceBody_00440602:
        MOV edi, dword ptr [ebp - 0x1ec]
    pathAppendPieceBody_00440608:
        MOV eax, dword ptr [ebp - 0x1e8]
    pathAppendPieceBody_0044060e:
        MOV edx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_00440611:
        MOV dword ptr [ebp - 0x3c], eax
    pathAppendPieceBody_00440614:
        MOV eax, dword ptr [ebp - 0x1b0]
    pathAppendPieceBody_0044061a:
        FLD dword ptr [ebp - 0x1b0]
    pathAppendPieceBody_00440620:
        MOV dword ptr [edx + 8], eax
    pathAppendPieceBody_00440623:
        MOV eax, dword ptr [ebp - 0x1ac]
    pathAppendPieceBody_00440629:
        FLD dword ptr [ebp - 0x1ac]
    pathAppendPieceBody_0044062f:
        MOV dword ptr [edx + 0xc], eax
    pathAppendPieceBody_00440632:
        MOV eax, dword ptr [ebp - 0x1a8]
    pathAppendPieceBody_00440638:
        FLD dword ptr [ebp - 0x1a8]
    pathAppendPieceBody_0044063e:
        MOV dword ptr [edx + 0x10], eax
    pathAppendPieceBody_00440641:
        MOV eax, dword ptr [ebp - 0x208]
    pathAppendPieceBody_00440647:
        FLD dword ptr [ebp - 0x208]
    pathAppendPieceBody_0044064d:
        MOV dword ptr [edx + 0x14], eax
    pathAppendPieceBody_00440650:
        MOV eax, dword ptr [ebp - 0x204]
    pathAppendPieceBody_00440656:
        FSUBRP st(3), st(0)
    pathAppendPieceBody_00440658:
        FLD dword ptr [ebp - 0x204]
    pathAppendPieceBody_0044065e:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_00440660:
        FLD st(2)
    pathAppendPieceBody_00440662:
        MOV dword ptr [edx + 0x18], eax
    pathAppendPieceBody_00440665:
        MOV eax, dword ptr [ebp - 0x200]
    pathAppendPieceBody_0044066b:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044066d:
        FLD dword ptr [ebp - 0x200]
    pathAppendPieceBody_00440673:
        FSUBRP st(2), st(0)
    pathAppendPieceBody_00440675:
        FLD st(2)
    pathAppendPieceBody_00440677:
        MOV dword ptr [edx + 0x1c], eax
    pathAppendPieceBody_0044067a:
        MOV eax, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_0044067d:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044067f:
        MOV dword ptr [edx + 0x20], ecx
    pathAppendPieceBody_00440682:
        LEA ecx, [edx + 0x14]
    pathAppendPieceBody_00440685:
        FADDP st(1), st(0)
    pathAppendPieceBody_00440687:
        MOV dword ptr [edx + 0x24], esi
    pathAppendPieceBody_0044068a:
        FLD st(1)
    pathAppendPieceBody_0044068c:
        FMUL st(0), st(0)
    pathAppendPieceBody_0044068e:
        MOV dword ptr [edx + 0x28], edi
    pathAppendPieceBody_00440691:
        FADDP st(1), st(0)
    pathAppendPieceBody_00440693:
        FSQRT
    pathAppendPieceBody_00440695:
        MOV dword ptr [edx + 0x2c], eax
    pathAppendPieceBody_00440698:
        LEA edx, [edx + 8]
    pathAppendPieceBody_0044069b:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004406a1:
        FCOM st(1)
    pathAppendPieceBody_004406a3:
        FNSTSW ax
    pathAppendPieceBody_004406a5:
        SAHF
    pathAppendPieceBody_004406a6:
        JE pathAppendPieceBody_00440856
    pathAppendPieceBody_004406ac:
        FXCH st(1)
    pathAppendPieceBody_004406ae:
        FDIV st(4), st(0)
    pathAppendPieceBody_004406b0:
        FDIV st(3), st(0)
    pathAppendPieceBody_004406b2:
        FDIVP st(2), st(0)
    pathAppendPieceBody_004406b4:
        MOV esi, dword ptr [ebp - 0x50]
    pathAppendPieceBody_004406b7:
        FXCH st(3)
    pathAppendPieceBody_004406b9:
        FSTP dword ptr [esi + 0x34]
    pathAppendPieceBody_004406bc:
        FXCH st(1)
    pathAppendPieceBody_004406be:
        FSTP dword ptr [esi + 0x38]
    pathAppendPieceBody_004406c1:
        FSTP dword ptr [esi + 0x3c]
    pathAppendPieceBody_004406c4:
        FLD dword ptr [ecx]
    pathAppendPieceBody_004406c6:
        FSUB dword ptr [edx]
    pathAppendPieceBody_004406c8:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_004406cb:
        FXCH st(1)
    pathAppendPieceBody_004406cd:
        FMUL st(0), st(0)
    pathAppendPieceBody_004406cf:
        FXCH st(1)
    pathAppendPieceBody_004406d1:
        FSUB dword ptr [edx + 4]
    pathAppendPieceBody_004406d4:
        FMUL st(0), st(0)
    pathAppendPieceBody_004406d6:
        FADDP st(1), st(0)
    pathAppendPieceBody_004406d8:
        FLD dword ptr [ecx + 8]
    pathAppendPieceBody_004406db:
        FSUB dword ptr [edx + 8]
    pathAppendPieceBody_004406de:
        FMUL st(0), st(0)
    pathAppendPieceBody_004406e0:
        FADDP st(1), st(0)
    pathAppendPieceBody_004406e2:
        FSQRT
    pathAppendPieceBody_004406e4:
        FST dword ptr [esi + 0x40]
    pathAppendPieceBody_004406e7:
        FCOM st(1)
    pathAppendPieceBody_004406e9:
        FXCH st(1)
    pathAppendPieceBody_004406eb:
        FSTP st(0)
    pathAppendPieceBody_004406ed:
        FNSTSW ax
    pathAppendPieceBody_004406ef:
        SAHF
    pathAppendPieceBody_004406f0:
        JE pathAppendPieceBody_00440848
    pathAppendPieceBody_004406f6:
        FDIVR dword ptr [pathRegistryLiteral_008f9cfc]
    pathAppendPieceBody_004406fc:
        MOV eax, esi
    pathAppendPieceBody_004406fe:
        FSTP dword ptr [eax + 0x44]
    pathAppendPieceBody_00440701:
        MOV edx, esi
    pathAppendPieceBody_00440703:
        LEA ecx, [edx + 0x20]
    pathAppendPieceBody_00440706:
        LEA esi, [edx + 0x28]
    pathAppendPieceBody_00440709:
        FLD dword ptr [edx + 0x20]
    pathAppendPieceBody_0044070c:
        FSUB dword ptr [edx + 0x28]
    pathAppendPieceBody_0044070f:
        FABS
    pathAppendPieceBody_00440711:
        FLD dword ptr [pathRegistryLiteral_008f9d00]
    pathAppendPieceBody_00440717:
        FXCH st(1)
    pathAppendPieceBody_00440719:
        FCOMP st(1)
    pathAppendPieceBody_0044071b:
        FNSTSW ax
    pathAppendPieceBody_0044071d:
        SAHF
    pathAppendPieceBody_0044071e:
        JB pathAppendPieceBody_00440726
    pathAppendPieceBody_00440720:
        FSTP st(0)
    pathAppendPieceBody_00440722:
        XOR eax, eax
    pathAppendPieceBody_00440724:
        JMP pathAppendPieceBody_0044073e
    pathAppendPieceBody_00440726:
        FLD dword ptr [ecx + 4]
    pathAppendPieceBody_00440729:
        FSUB dword ptr [esi + 4]
    pathAppendPieceBody_0044072c:
        FABS
    pathAppendPieceBody_0044072e:
        FCOMPP
    pathAppendPieceBody_00440730:
        FNSTSW ax
    pathAppendPieceBody_00440732:
        SAHF
    pathAppendPieceBody_00440733:
        JAE pathAppendPieceBody_0044073c
    pathAppendPieceBody_00440735:
        MOV eax, 1
    pathAppendPieceBody_0044073a:
        JMP pathAppendPieceBody_0044073e
    pathAppendPieceBody_0044073c:
        XOR eax, eax
    pathAppendPieceBody_0044073e:
        MOV byte ptr [edx + 0x30], al
    pathAppendPieceBody_00440741:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_00440744:
        MOV dword ptr [ebp - 0x130], edx
    pathAppendPieceBody_0044074a:
        MOV ecx, dword ptr [eax + 4]
    pathAppendPieceBody_0044074d:
        LEA edx, [ecx + 1]
    pathAppendPieceBody_00440750:
        MOV eax, dword ptr [eax]
    pathAppendPieceBody_00440752:
        CMP edx, eax
    pathAppendPieceBody_00440754:
        JG pathAppendPieceBody_00440771
    pathAppendPieceBody_00440756:
        ADD ecx, ecx
    pathAppendPieceBody_00440758:
        ADD ecx, ecx
    pathAppendPieceBody_0044075a:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0044075d:
        ADD ecx, dword ptr [eax + 8]
    pathAppendPieceBody_00440760:
        MOV edx, dword ptr [ebp - 0x130]
    pathAppendPieceBody_00440766:
        MOV dword ptr [ecx], edx
    pathAppendPieceBody_00440768:
        MOV edx, dword ptr [eax + 4]
    pathAppendPieceBody_0044076b:
        INC edx
    pathAppendPieceBody_0044076c:
        MOV dword ptr [eax + 4], edx
    pathAppendPieceBody_0044076f:
        JMP pathAppendPieceBody_004407d8
    pathAppendPieceBody_00440771:
        JLE pathAppendPieceBody_0044078d
    pathAppendPieceBody_00440773:
        ADD ecx, 8
    pathAppendPieceBody_00440776:
        MOV eax, 0x80000001
    pathAppendPieceBody_0044077b:
        IMUL ecx
    pathAppendPieceBody_0044077d:
        ADD edx, ecx
    pathAppendPieceBody_0044077f:
        SAR edx, 2
    pathAppendPieceBody_00440782:
        SAR ecx, 0x1f
    pathAppendPieceBody_00440785:
        SUB edx, ecx
    pathAppendPieceBody_00440787:
        ADD edx, edx
    pathAppendPieceBody_00440789:
        ADD edx, edx
    pathAppendPieceBody_0044078b:
        ADD edx, edx
    pathAppendPieceBody_0044078d:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_00440790:
        MOV ecx, dword ptr [eax + 0xc]
    pathAppendPieceBody_00440793:
        ADD edx, edx
    pathAppendPieceBody_00440795:
        MOV dword ptr [ebp - 0x50], ecx
    pathAppendPieceBody_00440798:
        ADD edx, edx
    pathAppendPieceBody_0044079a:
        MOV esi, dword ptr [ecx]
    pathAppendPieceBody_0044079c:
        PUSH edx
    pathAppendPieceBody_0044079d:
        PUSH dword ptr [eax + 8]
    pathAppendPieceBody_004407a0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [esi + 0x20]
    pathAppendPieceBody_004407a3:
        MOV esi, eax
    pathAppendPieceBody_004407a5:
        MOV ecx, dword ptr [ebp - 0x50]
    pathAppendPieceBody_004407a8:
        MOV edx, dword ptr [ecx]
    pathAppendPieceBody_004407aa:
        PUSH esi
    pathAppendPieceBody_004407ab:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathAppendPieceBody_004407ae:
        TEST esi, esi
    pathAppendPieceBody_004407b0:
        JE pathAppendPieceBody_00440824
    pathAppendPieceBody_004407b2:
        SHR eax, 2
    pathAppendPieceBody_004407b5:
        MOV edx, dword ptr [ebp - 0x30]
    pathAppendPieceBody_004407b8:
        MOV dword ptr [edx], eax
    pathAppendPieceBody_004407ba:
        MOV dword ptr [edx + 8], esi
    pathAppendPieceBody_004407bd:
        MOV edx, dword ptr [edx + 4]
    pathAppendPieceBody_004407c0:
        ADD edx, edx
    pathAppendPieceBody_004407c2:
        ADD edx, edx
    pathAppendPieceBody_004407c4:
        ADD edx, esi
    pathAppendPieceBody_004407c6:
        MOV eax, dword ptr [ebp - 0x130]
    pathAppendPieceBody_004407cc:
        MOV dword ptr [edx], eax
    pathAppendPieceBody_004407ce:
        MOV eax, dword ptr [ebp - 0x30]
    pathAppendPieceBody_004407d1:
        MOV edx, dword ptr [eax + 4]
    pathAppendPieceBody_004407d4:
        INC edx
    pathAppendPieceBody_004407d5:
        MOV dword ptr [eax + 4], edx
    pathAppendPieceBody_004407d8:
        MOV eax, dword ptr [ebp - 0x34]
    pathAppendPieceBody_004407db:
        TEST eax, eax
    pathAppendPieceBody_004407dd:
        JE pathAppendPieceBody_004407e7
    pathAppendPieceBody_004407df:
        MOV ecx, eax
    pathAppendPieceBody_004407e1:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_004407e3:
        PUSH 1
    pathAppendPieceBody_004407e5:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax]
    pathAppendPieceBody_004407e7:
        MOV esi, 1
    pathAppendPieceBody_004407ec:
        JMP pathAppendPieceBody_0043f552
    pathAppendPieceBody_004407f1:
        FSTP st(0)
    pathAppendPieceBody_004407f3:
        XOR eax, eax
    pathAppendPieceBody_004407f5:
        MOV edx, esi
    pathAppendPieceBody_004407f7:
        MOV dword ptr [edx + 0x44], eax
    pathAppendPieceBody_004407fa:
        JMP pathAppendPieceBody_0044056c
    pathAppendPieceBody_004407ff:
        FSTP st(2)
    pathAppendPieceBody_00440801:
        FSTP st(3)
    pathAppendPieceBody_00440803:
        FSTP st(1)
    pathAppendPieceBody_00440805:
        FSTP st(1)
    pathAppendPieceBody_00440807:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0044080d:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440813:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440819:
        FXCH st(1)
    pathAppendPieceBody_0044081b:
        FXCH st(2)
    pathAppendPieceBody_0044081d:
        FXCH st(3)
    pathAppendPieceBody_0044081f:
        JMP pathAppendPieceBody_0044051f
    pathAppendPieceBody_00440824:
        MOV edx, dword ptr [ebp - 0x30]
    pathAppendPieceBody_00440827:
        LEA ecx, [edx + 8]
    pathAppendPieceBody_0044082a:
        LEA esi, [edx + 4]
    pathAppendPieceBody_0044082d:
        LEA eax, [ebp - 0x130]
    pathAppendPieceBody_00440833:
        PUSH 8
    pathAppendPieceBody_00440835:
        PUSH eax
    pathAppendPieceBody_00440836:
        PUSH 4
    pathAppendPieceBody_00440838:
        PUSH 1
    pathAppendPieceBody_0044083a:
        PUSH dword ptr [edx + 4]
    pathAppendPieceBody_0044083d:
        PUSH dword ptr [edx + 0xc]
    pathAppendPieceBody_00440840:
        PUSH esi
    pathAppendPieceBody_00440841:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathAppendPieceBody_00440846:
        JMP pathAppendPieceBody_004407d8
    pathAppendPieceBody_00440848:
        FSTP st(0)
    pathAppendPieceBody_0044084a:
        XOR eax, eax
    pathAppendPieceBody_0044084c:
        MOV edx, esi
    pathAppendPieceBody_0044084e:
        MOV dword ptr [edx + 0x44], eax
    pathAppendPieceBody_00440851:
        JMP pathAppendPieceBody_00440701
    pathAppendPieceBody_00440856:
        FSTP st(2)
    pathAppendPieceBody_00440858:
        FSTP st(3)
    pathAppendPieceBody_0044085a:
        FSTP st(1)
    pathAppendPieceBody_0044085c:
        FSTP st(1)
    pathAppendPieceBody_0044085e:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440864:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0044086a:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440870:
        FXCH st(1)
    pathAppendPieceBody_00440872:
        FXCH st(2)
    pathAppendPieceBody_00440874:
        FXCH st(3)
    pathAppendPieceBody_00440876:
        JMP pathAppendPieceBody_004406b4
    pathAppendPieceBody_0044087b:
        MOV edx, dword ptr [ebp - 0x30]
    pathAppendPieceBody_0044087e:
        LEA ecx, [edx + 8]
    pathAppendPieceBody_00440881:
        LEA esi, [edx + 4]
    pathAppendPieceBody_00440884:
        LEA eax, [ebp - 0x12c]
    pathAppendPieceBody_0044088a:
        PUSH 8
    pathAppendPieceBody_0044088c:
        PUSH eax
    pathAppendPieceBody_0044088d:
        PUSH 4
    pathAppendPieceBody_0044088f:
        PUSH 1
    pathAppendPieceBody_00440891:
        PUSH dword ptr [edx + 4]
    pathAppendPieceBody_00440894:
        PUSH dword ptr [edx + 0xc]
    pathAppendPieceBody_00440897:
        PUSH esi
    pathAppendPieceBody_00440898:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathAppendPieceBody_0044089d:
        JMP pathAppendPieceBody_0044037f
    pathAppendPieceBody_004408a2:
        FSTP st(0)
    pathAppendPieceBody_004408a4:
        XOR eax, eax
    pathAppendPieceBody_004408a6:
        MOV edx, esi
    pathAppendPieceBody_004408a8:
        MOV dword ptr [edx + 0x44], eax
    pathAppendPieceBody_004408ab:
        JMP pathAppendPieceBody_0043f736
    pathAppendPieceBody_004408b0:
        FSTP st(2)
    pathAppendPieceBody_004408b2:
        FSTP st(3)
    pathAppendPieceBody_004408b4:
        FSTP st(1)
    pathAppendPieceBody_004408b6:
        FSTP st(1)
    pathAppendPieceBody_004408b8:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004408be:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004408c4:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004408ca:
        FXCH st(1)
    pathAppendPieceBody_004408cc:
        FXCH st(2)
    pathAppendPieceBody_004408ce:
        FXCH st(3)
    pathAppendPieceBody_004408d0:
        JMP pathAppendPieceBody_0043f6e9
    pathAppendPieceBody_004408d5:
        MOV edx, dword ptr [ebp - 0x30]
    pathAppendPieceBody_004408d8:
        LEA ecx, [edx + 8]
    pathAppendPieceBody_004408db:
        LEA esi, [edx + 4]
    pathAppendPieceBody_004408de:
        LEA eax, [ebp - 0x84]
    pathAppendPieceBody_004408e4:
        PUSH 8
    pathAppendPieceBody_004408e6:
        PUSH eax
    pathAppendPieceBody_004408e7:
        PUSH 4
    pathAppendPieceBody_004408e9:
        PUSH 1
    pathAppendPieceBody_004408eb:
        PUSH dword ptr [edx + 4]
    pathAppendPieceBody_004408ee:
        PUSH dword ptr [edx + 0xc]
    pathAppendPieceBody_004408f1:
        PUSH esi
    pathAppendPieceBody_004408f2:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathAppendPieceBody_004408f7:
        JMP pathAppendPieceBody_0043f9c1
    pathAppendPieceBody_004408fc:
        FSTP st(0)
    pathAppendPieceBody_004408fe:
        XOR eax, eax
    pathAppendPieceBody_00440900:
        MOV edx, esi
    pathAppendPieceBody_00440902:
        MOV dword ptr [edx + 0x44], eax
    pathAppendPieceBody_00440905:
        JMP pathAppendPieceBody_0043f8e8
    pathAppendPieceBody_0044090a:
        FSTP st(2)
    pathAppendPieceBody_0044090c:
        FSTP st(3)
    pathAppendPieceBody_0044090e:
        FSTP st(1)
    pathAppendPieceBody_00440910:
        FSTP st(1)
    pathAppendPieceBody_00440912:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440918:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_0044091e:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_00440924:
        FXCH st(1)
    pathAppendPieceBody_00440926:
        FXCH st(2)
    pathAppendPieceBody_00440928:
        FXCH st(3)
    pathAppendPieceBody_0044092a:
        JMP pathAppendPieceBody_0043f89b
    pathAppendPieceBody_0044092f:
        FSTP st(0)
    pathAppendPieceBody_00440931:
        MOV eax, ecx
    pathAppendPieceBody_00440933:
        FSTP dword ptr [eax + 0xc]
    pathAppendPieceBody_00440936:
        JMP pathAppendPieceBody_004401db
    pathAppendPieceBody_0044093b:
        MOV dword ptr [ebp - 0x1d8], 0
    pathAppendPieceBody_00440945:
        MOV ecx, dword ptr [pathDefaultAllocator]
    pathAppendPieceBody_0044094b:
        MOV eax, dword ptr [ecx]
    pathAppendPieceBody_0044094d:
        PUSH 0x38
    pathAppendPieceBody_0044094f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathAppendPieceBody_00440952:
        MOV dword ptr [ebp - 0x50], eax
    pathAppendPieceBody_00440955:
        MOV dword ptr [ebp - 0x218], eax
    pathAppendPieceBody_0044095b:
        MOV dword ptr [ebp - 0x1dc], 0
    pathAppendPieceBody_00440965:
        MOV dword ptr [ebp - 4], 2
    pathAppendPieceBody_0044096c:
        TEST eax, eax
    pathAppendPieceBody_0044096e:
        JE pathAppendPieceBody_0044098c
    pathAppendPieceBody_00440970:
        MOV dword ptr [ebp - 0x1dc], 1
    pathAppendPieceBody_0044097a:
        MOV dword ptr [eax], 0x3f800000
    pathAppendPieceBody_00440980:
        MOV dword ptr [ebp - 0x1d8], 0
    pathAppendPieceBody_0044098a:
        JMP pathAppendPieceBody_00440991
    pathAppendPieceBody_0044098c:
        XOR eax, eax
    pathAppendPieceBody_0044098e:
        MOV dword ptr [ebp - 0x50], eax
    pathAppendPieceBody_00440991:
        MOV edx, dword ptr [ebp - 0x3c]
    pathAppendPieceBody_00440994:
        MOV dword ptr [edx + 8], eax
    pathAppendPieceBody_00440997:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathAppendPieceBody_0044099e:
        JMP pathAppendPieceBody_0043fdf5
    pathAppendPieceBody_004409a3:
        FSTP st(0)
    pathAppendPieceBody_004409a5:
        XOR eax, eax
    pathAppendPieceBody_004409a7:
        MOV edx, esi
    pathAppendPieceBody_004409a9:
        MOV dword ptr [edx + 0x44], eax
    pathAppendPieceBody_004409ac:
        JMP pathAppendPieceBody_0043fc32
    pathAppendPieceBody_004409b1:
        FSTP st(4)
    pathAppendPieceBody_004409b3:
        FSTP st(1)
    pathAppendPieceBody_004409b5:
        FSTP st(1)
    pathAppendPieceBody_004409b7:
        FSTP st(0)
    pathAppendPieceBody_004409b9:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004409bf:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004409c5:
        FLD dword ptr [pathRegistryLiteral_008f9cf4]
    pathAppendPieceBody_004409cb:
        FXCH st(1)
    pathAppendPieceBody_004409cd:
        FXCH st(2)
    pathAppendPieceBody_004409cf:
        FXCH st(3)
    pathAppendPieceBody_004409d1:
        JMP pathAppendPieceBody_0043fbe9
    }
}
__declspec(naked) NativeCarPathResource* __fastcall pathConstructResource(NativeCarPathResource*) { //004409e0
    __asm {
    pathConstructResource_004409e0:
        MOV eax, ecx
    pathConstructResource_004409e2:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructResource_004409e8:
        XOR edx, edx
    pathConstructResource_004409ea:
        MOV dword ptr [eax + 8], edx
    pathConstructResource_004409ed:
        MOV dword ptr [eax + 4], edx
    pathConstructResource_004409f0:
        MOV dword ptr [eax], edx
    pathConstructResource_004409f2:
        MOV dword ptr [eax + 0xc], ecx
    pathConstructResource_004409f5:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructResource_004409fb:
        MOV dword ptr [eax + 0x18], edx
    pathConstructResource_004409fe:
        MOV dword ptr [eax + 0x14], edx
    pathConstructResource_00440a01:
        MOV dword ptr [eax + 0x10], edx
    pathConstructResource_00440a04:
        MOV dword ptr [eax + 0x1c], ecx
    pathConstructResource_00440a07:
        MOV dword ptr [eax + 0x24], edx
    pathConstructResource_00440a0a:
        RET
    }
}
__declspec(naked) void __fastcall pathRetainResource(NativeCarPathResource*) { //00440a0c
    __asm {
    pathRetainResource_00440a0c:
        INC dword ptr [ecx + 0x24]
    pathRetainResource_00440a0f:
        RET
    }
}
__declspec(naked) void __fastcall pathGenerateOrdered(NativeScorePath*, void*) { //00440a10
    __asm {
    pathGenerateOrdered_00440a10:
        PUSH ebp
    pathGenerateOrdered_00440a11:
        MOV ebp, esp
    pathGenerateOrdered_00440a13:
        AND esp, 0xffffffe0
    pathGenerateOrdered_00440a16:
        PUSH edi
    pathGenerateOrdered_00440a17:
        PUSH esi
    pathGenerateOrdered_00440a18:
        PUSH ebx
    pathGenerateOrdered_00440a19:
        SUB esp, 0xf4
    pathGenerateOrdered_00440a1f:
        XOR ebx, ebx
    pathGenerateOrdered_00440a21:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateOrdered_00440a27:
        LEA eax, [esi + 0x10]
    pathGenerateOrdered_00440a2a:
        CMP dword ptr [eax + 4], 0
    pathGenerateOrdered_00440a2e:
        JLE pathGenerateOrdered_00440f68
    pathGenerateOrdered_00440a34:
        LEA edi, [ebx + ebx*4]
    pathGenerateOrdered_00440a37:
        ADD edi, edi
    pathGenerateOrdered_00440a39:
        ADD edi, edi
    pathGenerateOrdered_00440a3b:
        SUB edi, ebx
    pathGenerateOrdered_00440a3d:
        ADD edi, edi
    pathGenerateOrdered_00440a3f:
        ADD edi, edi
    pathGenerateOrdered_00440a41:
        ADD edi, edi
    pathGenerateOrdered_00440a43:
        MOV dword ptr [esp + 0xc0], edi
    pathGenerateOrdered_00440a4a:
        MOV dword ptr [esp + 0xc8], ebx
    pathGenerateOrdered_00440a51:
        MOV dword ptr [esp + 0xcc], ecx
    pathGenerateOrdered_00440a58:
        MOV dword ptr [esp + 0xd0], edx
    pathGenerateOrdered_00440a5f:
        MOV edx, dword ptr [esp + 0xc8]
    pathGenerateOrdered_00440a66:
        TEST edx, edx
    pathGenerateOrdered_00440a68:
        JNE pathGenerateOrdered_00440aa8
    pathGenerateOrdered_00440a6a:
        MOV eax, dword ptr [esi + 0x58]
    pathGenerateOrdered_00440a6d:
        MOV esi, dword ptr [esi + 8]
    pathGenerateOrdered_00440a70:
        MOV ecx, dword ptr [esi + eax*4]
    pathGenerateOrdered_00440a73:
        MOV ebx, dword ptr [ecx]
    pathGenerateOrdered_00440a75:
        LEA edx, [esp + 0x50]
    pathGenerateOrdered_00440a79:
        PUSH 0
    pathGenerateOrdered_00440a7b:
        PUSH edx
    pathGenerateOrdered_00440a7c:
        CALL dword ptr [ebx + 8]
    pathGenerateOrdered_00440a7f:
        MOV eax, dword ptr [esp + 0x50]
    pathGenerateOrdered_00440a83:
        MOV edx, dword ptr [esp + 0x54]
    pathGenerateOrdered_00440a87:
        MOV ecx, dword ptr [esp + 0x58]
    pathGenerateOrdered_00440a8b:
        MOV dword ptr [esp + 0x74], eax
    pathGenerateOrdered_00440a8f:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateOrdered_00440a95:
        LEA eax, [esi + 0x10]
    pathGenerateOrdered_00440a98:
        MOV dword ptr [esp + 0x78], edx
    pathGenerateOrdered_00440a9c:
        MOV dword ptr [esp + 0x7c], ecx
    pathGenerateOrdered_00440aa0:
        FLD dword ptr [pathRegistryLiteral_008f9d30]
    pathGenerateOrdered_00440aa6:
        JMP pathGenerateOrdered_00440afe
    pathGenerateOrdered_00440aa8:
        MOV ecx, dword ptr [eax + 8]
    pathGenerateOrdered_00440aab:
        MOV edx, dword ptr [esp + 0xc0]
    pathGenerateOrdered_00440ab2:
        FLD dword ptr [edx + ecx - 0x74]
    pathGenerateOrdered_00440ab6:
        FADD dword ptr [edx + ecx - 0x68]
    pathGenerateOrdered_00440aba:
        FLD dword ptr [edx + ecx - 0x70]
    pathGenerateOrdered_00440abe:
        FADD dword ptr [edx + ecx - 0x64]
    pathGenerateOrdered_00440ac2:
        FLD dword ptr [edx + ecx - 0x6c]
    pathGenerateOrdered_00440ac6:
        FADD dword ptr [edx + ecx - 0x60]
    pathGenerateOrdered_00440aca:
        FLD dword ptr [pathRegistryLiteral_008f9d30]
    pathGenerateOrdered_00440ad0:
        FMUL st(3), st(0)
    pathGenerateOrdered_00440ad2:
        FMUL st(2), st(0)
    pathGenerateOrdered_00440ad4:
        FMUL st(1), st(0)
    pathGenerateOrdered_00440ad6:
        FXCH st(3)
    pathGenerateOrdered_00440ad8:
        FSTP dword ptr [esp + 0x5c]
    pathGenerateOrdered_00440adc:
        FXCH st(1)
    pathGenerateOrdered_00440ade:
        FSTP dword ptr [esp + 0x60]
    pathGenerateOrdered_00440ae2:
        MOV ebx, dword ptr [esp + 0x5c]
    pathGenerateOrdered_00440ae6:
        MOV edi, dword ptr [esp + 0x60]
    pathGenerateOrdered_00440aea:
        FSTP dword ptr [esp + 0x64]
    pathGenerateOrdered_00440aee:
        MOV edx, dword ptr [esp + 0x64]
    pathGenerateOrdered_00440af2:
        MOV dword ptr [esp + 0x74], ebx
    pathGenerateOrdered_00440af6:
        MOV dword ptr [esp + 0x78], edi
    pathGenerateOrdered_00440afa:
        MOV dword ptr [esp + 0x7c], edx
    pathGenerateOrdered_00440afe:
        MOV ebx, dword ptr [eax + 8]
    pathGenerateOrdered_00440b01:
        MOV edx, dword ptr [esp + 0xc0]
    pathGenerateOrdered_00440b08:
        FLD dword ptr [edx + ebx + 0x24]
    pathGenerateOrdered_00440b0c:
        FADD dword ptr [edx + ebx + 0x30]
    pathGenerateOrdered_00440b10:
        FLD dword ptr [edx + ebx + 0x28]
    pathGenerateOrdered_00440b14:
        FXCH st(1)
    pathGenerateOrdered_00440b16:
        FMUL st(0), st(2)
    pathGenerateOrdered_00440b18:
        FXCH st(1)
    pathGenerateOrdered_00440b1a:
        FADD dword ptr [edx + ebx + 0x34]
    pathGenerateOrdered_00440b1e:
        FMUL st(0), st(2)
    pathGenerateOrdered_00440b20:
        FLD dword ptr [edx + ebx + 0x2c]
    pathGenerateOrdered_00440b24:
        FADD dword ptr [edx + ebx + 0x38]
    pathGenerateOrdered_00440b28:
        FMULP st(3), st(0)
    pathGenerateOrdered_00440b2a:
        XOR ebx, ebx
    pathGenerateOrdered_00440b2c:
        LEA edx, [esi + 0x68]
    pathGenerateOrdered_00440b2f:
        FXCH st(1)
    pathGenerateOrdered_00440b31:
        FSTP dword ptr [esp + 0x68]
    pathGenerateOrdered_00440b35:
        MOV eax, dword ptr [esp + 0x68]
    pathGenerateOrdered_00440b39:
        FSTP dword ptr [esp + 0x6c]
    pathGenerateOrdered_00440b3d:
        MOV ecx, dword ptr [esp + 0x6c]
    pathGenerateOrdered_00440b41:
        FSTP dword ptr [esp + 0x70]
    pathGenerateOrdered_00440b45:
        MOV edi, dword ptr [esp + 0x70]
    pathGenerateOrdered_00440b49:
        MOV dword ptr [esp + 0x80], eax
    pathGenerateOrdered_00440b50:
        XOR eax, eax
    pathGenerateOrdered_00440b52:
        MOV dword ptr [esp + 0x84], ecx
    pathGenerateOrdered_00440b59:
        MOV dword ptr [esp + 0x88], edi
    pathGenerateOrdered_00440b60:
        MOV dword ptr [esp + 0xbc], eax
    pathGenerateOrdered_00440b67:
        MOV eax, dword ptr [esi + 0x6c]
    pathGenerateOrdered_00440b6a:
        TEST eax, eax
    pathGenerateOrdered_00440b6c:
        FLD dword ptr [pathRegistryLiteral_008f9d38]
    pathGenerateOrdered_00440b72:
        FLD dword ptr [pathRegistryLiteral_008f9d38]
    pathGenerateOrdered_00440b78:
        MOV dword ptr [esp + 0xe4], eax
    pathGenerateOrdered_00440b7f:
        JLE pathGenerateOrdered_00441017
    pathGenerateOrdered_00440b85:
        MOV ecx, dword ptr [edx + 8]
    pathGenerateOrdered_00440b88:
        LEA eax, [ebx + ebx]
    pathGenerateOrdered_00440b8b:
        ADD eax, eax
    pathGenerateOrdered_00440b8d:
        FLD dword ptr [esp + 0x74]
    pathGenerateOrdered_00440b91:
        LEA edi, [eax + eax]
    pathGenerateOrdered_00440b94:
        ADD edi, edi
    pathGenerateOrdered_00440b96:
        FLD dword ptr [esp + 0x78]
    pathGenerateOrdered_00440b9a:
        ADD edi, edi
    pathGenerateOrdered_00440b9c:
        SUB edi, eax
    pathGenerateOrdered_00440b9e:
        FLD dword ptr [esp + 0x7c]
    pathGenerateOrdered_00440ba2:
        LEA ecx, [ecx + edi + 0x10]
    pathGenerateOrdered_00440ba6:
        MOV edi, dword ptr [esp + 0xbc]
    pathGenerateOrdered_00440bad:
        MOV dword ptr [esp + 0xc4], esi
    pathGenerateOrdered_00440bb4:
        MOV esi, dword ptr [esp + 0xe4]
    pathGenerateOrdered_00440bbb:
        FLD dword ptr [ecx]
    pathGenerateOrdered_00440bbd:
        FSUB st(0), st(3)
    pathGenerateOrdered_00440bbf:
        FMUL st(0), st(0)
    pathGenerateOrdered_00440bc1:
        FLD dword ptr [ecx + 4]
    pathGenerateOrdered_00440bc4:
        FSUB st(0), st(3)
    pathGenerateOrdered_00440bc6:
        FMUL st(0), st(0)
    pathGenerateOrdered_00440bc8:
        FLD dword ptr [ecx + 8]
    pathGenerateOrdered_00440bcb:
        FSUB st(0), st(3)
    pathGenerateOrdered_00440bcd:
        FXCH st(1)
    pathGenerateOrdered_00440bcf:
        FADDP st(2), st(0)
    pathGenerateOrdered_00440bd1:
        FMUL st(0), st(0)
    pathGenerateOrdered_00440bd3:
        FADDP st(1), st(0)
    pathGenerateOrdered_00440bd5:
        FCOM st(4)
    pathGenerateOrdered_00440bd7:
        FNSTSW ax
    pathGenerateOrdered_00440bd9:
        SAHF
    pathGenerateOrdered_00440bda:
        JAE pathGenerateOrdered_00440be4
    pathGenerateOrdered_00440bdc:
        FSTP st(4)
    pathGenerateOrdered_00440bde:
        FLD st(3)
    pathGenerateOrdered_00440be0:
        MOV edi, ebx
    pathGenerateOrdered_00440be2:
        FXCH st(4)
    pathGenerateOrdered_00440be4:
        FSTP st(0)
    pathGenerateOrdered_00440be6:
        ADD ecx, 0x1c
    pathGenerateOrdered_00440be9:
        INC ebx
    pathGenerateOrdered_00440bea:
        CMP ebx, esi
    pathGenerateOrdered_00440bec:
        JL pathGenerateOrdered_00440bbb
    pathGenerateOrdered_00440bee:
        FSTP st(0)
    pathGenerateOrdered_00440bf0:
        FSTP st(0)
    pathGenerateOrdered_00440bf2:
        FSTP st(0)
    pathGenerateOrdered_00440bf4:
        FSTP st(0)
    pathGenerateOrdered_00440bf6:
        MOV dword ptr [esp + 0xbc], edi
    pathGenerateOrdered_00440bfd:
        MOV esi, dword ptr [esp + 0xc4]
    pathGenerateOrdered_00440c04:
        XOR ebx, ebx
    pathGenerateOrdered_00440c06:
        XOR ecx, ecx
    pathGenerateOrdered_00440c08:
        MOV eax, dword ptr [esp + 0xe4]
    pathGenerateOrdered_00440c0f:
        TEST eax, eax
    pathGenerateOrdered_00440c11:
        JLE pathGenerateOrdered_0044101e
    pathGenerateOrdered_00440c17:
        MOV edx, dword ptr [edx + 8]
    pathGenerateOrdered_00440c1a:
        LEA eax, [ecx + ecx]
    pathGenerateOrdered_00440c1d:
        ADD eax, eax
    pathGenerateOrdered_00440c1f:
        FLD dword ptr [esp + 0x80]
    pathGenerateOrdered_00440c26:
        LEA edi, [eax + eax]
    pathGenerateOrdered_00440c29:
        ADD edi, edi
    pathGenerateOrdered_00440c2b:
        FLD dword ptr [esp + 0x84]
    pathGenerateOrdered_00440c32:
        ADD edi, edi
    pathGenerateOrdered_00440c34:
        SUB edi, eax
    pathGenerateOrdered_00440c36:
        FLD dword ptr [esp + 0x88]
    pathGenerateOrdered_00440c3d:
        LEA edx, [edx + edi + 0x10]
    pathGenerateOrdered_00440c41:
        MOV edi, dword ptr [esp + 0xe4]
    pathGenerateOrdered_00440c48:
        FLD dword ptr [edx]
    pathGenerateOrdered_00440c4a:
        FSUB st(0), st(3)
    pathGenerateOrdered_00440c4c:
        FMUL st(0), st(0)
    pathGenerateOrdered_00440c4e:
        FLD dword ptr [edx + 4]
    pathGenerateOrdered_00440c51:
        FSUB st(0), st(3)
    pathGenerateOrdered_00440c53:
        FMUL st(0), st(0)
    pathGenerateOrdered_00440c55:
        FLD dword ptr [edx + 8]
    pathGenerateOrdered_00440c58:
        FSUB st(0), st(3)
    pathGenerateOrdered_00440c5a:
        FXCH st(1)
    pathGenerateOrdered_00440c5c:
        FADDP st(2), st(0)
    pathGenerateOrdered_00440c5e:
        FMUL st(0), st(0)
    pathGenerateOrdered_00440c60:
        FADDP st(1), st(0)
    pathGenerateOrdered_00440c62:
        FCOM st(4)
    pathGenerateOrdered_00440c64:
        FNSTSW ax
    pathGenerateOrdered_00440c66:
        SAHF
    pathGenerateOrdered_00440c67:
        JAE pathGenerateOrdered_00440c71
    pathGenerateOrdered_00440c69:
        FSTP st(4)
    pathGenerateOrdered_00440c6b:
        FLD st(3)
    pathGenerateOrdered_00440c6d:
        MOV ebx, ecx
    pathGenerateOrdered_00440c6f:
        FXCH st(4)
    pathGenerateOrdered_00440c71:
        FSTP st(0)
    pathGenerateOrdered_00440c73:
        ADD edx, 0x1c
    pathGenerateOrdered_00440c76:
        INC ecx
    pathGenerateOrdered_00440c77:
        CMP ecx, edi
    pathGenerateOrdered_00440c79:
        JL pathGenerateOrdered_00440c48
    pathGenerateOrdered_00440c7b:
        FSTP st(3)
    pathGenerateOrdered_00440c7d:
        FSTP st(2)
    pathGenerateOrdered_00440c7f:
        FSTP st(1)
    pathGenerateOrdered_00440c81:
        FSTP st(0)
    pathGenerateOrdered_00440c83:
        MOV eax, dword ptr [esp + 0xbc]
    pathGenerateOrdered_00440c8a:
        CMP eax, ebx
    pathGenerateOrdered_00440c8c:
        JE pathGenerateOrdered_00440f7f
    pathGenerateOrdered_00440c92:
        MOV eax, dword ptr [esp + 0xd0]
    pathGenerateOrdered_00440c99:
        MOV ecx, dword ptr [eax + 4]
    pathGenerateOrdered_00440c9c:
        TEST ecx, ecx
    pathGenerateOrdered_00440c9e:
        JLE pathGenerateOrdered_00440f75
    pathGenerateOrdered_00440ca4:
        MOV edx, dword ptr [eax + 8]
    pathGenerateOrdered_00440ca7:
        MOV edi, 0
    pathGenerateOrdered_00440cac:
        JLE pathGenerateOrdered_00440cf7
    pathGenerateOrdered_00440cae:
        LEA eax, [edi + edi]
    pathGenerateOrdered_00440cb1:
        ADD eax, eax
    pathGenerateOrdered_00440cb3:
        SUB eax, edi
    pathGenerateOrdered_00440cb5:
        ADD eax, eax
    pathGenerateOrdered_00440cb7:
        ADD eax, eax
    pathGenerateOrdered_00440cb9:
        ADD eax, eax
    pathGenerateOrdered_00440cbb:
        ADD eax, edx
    pathGenerateOrdered_00440cbd:
        MOV dword ptr [esp + 0xc4], esi
    pathGenerateOrdered_00440cc4:
        CMP edi, ebx
    pathGenerateOrdered_00440cc6:
        JNE pathGenerateOrdered_00440cd0
    pathGenerateOrdered_00440cc8:
        FLD dword ptr [pathRegistryLiteral_008f9d34]
    pathGenerateOrdered_00440cce:
        JMP pathGenerateOrdered_00440cd6
    pathGenerateOrdered_00440cd0:
        FLD dword ptr [pathRegistryLiteral_008f9d38]
    pathGenerateOrdered_00440cd6:
        FSTP dword ptr [eax + 8]
    pathGenerateOrdered_00440cd9:
        MOV esi, 0xffffffff
    pathGenerateOrdered_00440cde:
        INC edi
    pathGenerateOrdered_00440cdf:
        MOV byte ptr [eax + 0xc], 0
    pathGenerateOrdered_00440ce3:
        MOV dword ptr [eax + 0x10], esi
    pathGenerateOrdered_00440ce6:
        MOV dword ptr [eax + 0x14], esi
    pathGenerateOrdered_00440ce9:
        ADD eax, 0x18
    pathGenerateOrdered_00440cec:
        CMP edi, ecx
    pathGenerateOrdered_00440cee:
        JL pathGenerateOrdered_00440cc4
    pathGenerateOrdered_00440cf0:
        MOV esi, dword ptr [esp + 0xc4]
    pathGenerateOrdered_00440cf7:
        XOR eax, eax
    pathGenerateOrdered_00440cf9:
        TEST ecx, ecx
    pathGenerateOrdered_00440cfb:
        JLE pathGenerateOrdered_00440e9b
    pathGenerateOrdered_00440d01:
        MOV dword ptr [esp + 0xb4], eax
    pathGenerateOrdered_00440d08:
        MOV dword ptr [esp + 0xb8], ebx
    pathGenerateOrdered_00440d0f:
        MOV dword ptr [esp + 0xc4], esi
    pathGenerateOrdered_00440d16:
        MOV eax, 0xffffffff
    pathGenerateOrdered_00440d1b:
        MOV edi, 0x7fffffff
    pathGenerateOrdered_00440d20:
        XOR esi, esi
    pathGenerateOrdered_00440d22:
        INC dword ptr [esp + 0xb4]
    pathGenerateOrdered_00440d29:
        TEST ecx, ecx
    pathGenerateOrdered_00440d2b:
        JLE pathGenerateOrdered_00440e7e
    pathGenerateOrdered_00440d31:
        LEA ebx, [esi + esi]
    pathGenerateOrdered_00440d34:
        ADD ebx, ebx
    pathGenerateOrdered_00440d36:
        SUB ebx, esi
    pathGenerateOrdered_00440d38:
        ADD ebx, ebx
    pathGenerateOrdered_00440d3a:
        ADD ebx, ebx
    pathGenerateOrdered_00440d3c:
        ADD ebx, ebx
    pathGenerateOrdered_00440d3e:
        MOV dword ptr [esp + 0xd4], eax
    pathGenerateOrdered_00440d45:
        MOVZX eax, byte ptr [ebx + edx + 0xc]
    pathGenerateOrdered_00440d4a:
        TEST eax, eax
    pathGenerateOrdered_00440d4c:
        JNE pathGenerateOrdered_00440da9
    pathGenerateOrdered_00440d4e:
        FLD dword ptr [ebx + edx + 8]
    pathGenerateOrdered_00440d52:
        MOV dword ptr [esp + 0x90], edi
    pathGenerateOrdered_00440d59:
        FILD dword ptr [esp + 0x90]
    pathGenerateOrdered_00440d60:
        FCOMP st(1)
    pathGenerateOrdered_00440d62:
        FNSTSW ax
    pathGenerateOrdered_00440d64:
        SAHF
    pathGenerateOrdered_00440d65:
        JBE pathGenerateOrdered_00441025
    pathGenerateOrdered_00440d6b:
        MOV dword ptr [esp + 0xd4], esi
    pathGenerateOrdered_00440d72:
        FNSTCW word ptr [esp + 0x98]
    pathGenerateOrdered_00440d79:
        MOVZX eax, word ptr [esp + 0x98]
    pathGenerateOrdered_00440d81:
        OR eax, 0xc00
    pathGenerateOrdered_00440d86:
        MOV dword ptr [esp + 0xa0], eax
    pathGenerateOrdered_00440d8d:
        FLDCW word ptr [esp + 0xa0]
    pathGenerateOrdered_00440d94:
        FISTP dword ptr [esp + 0xa8]
    pathGenerateOrdered_00440d9b:
        FLDCW word ptr [esp + 0x98]
    pathGenerateOrdered_00440da2:
        MOV edi, dword ptr [esp + 0xa8]
    pathGenerateOrdered_00440da9:
        ADD ebx, 0x18
    pathGenerateOrdered_00440dac:
        INC esi
    pathGenerateOrdered_00440dad:
        CMP esi, ecx
    pathGenerateOrdered_00440daf:
        JL pathGenerateOrdered_00440d45
    pathGenerateOrdered_00440db1:
        MOV eax, dword ptr [esp + 0xd4]
    pathGenerateOrdered_00440db8:
        TEST eax, eax
    pathGenerateOrdered_00440dba:
        JL pathGenerateOrdered_00440e7e
    pathGenerateOrdered_00440dc0:
        LEA ebx, [eax + eax]
    pathGenerateOrdered_00440dc3:
        ADD ebx, ebx
    pathGenerateOrdered_00440dc5:
        SUB ebx, eax
    pathGenerateOrdered_00440dc7:
        ADD ebx, ebx
    pathGenerateOrdered_00440dc9:
        ADD ebx, ebx
    pathGenerateOrdered_00440dcb:
        ADD ebx, ebx
    pathGenerateOrdered_00440dcd:
        ADD ebx, edx
    pathGenerateOrdered_00440dcf:
        XOR esi, esi
    pathGenerateOrdered_00440dd1:
        MOV edi, dword ptr [ebx + 4]
    pathGenerateOrdered_00440dd4:
        MOV dword ptr [esp + 0xe4], esi
    pathGenerateOrdered_00440ddb:
        TEST edi, edi
    pathGenerateOrdered_00440ddd:
        MOV dword ptr [esp + 0xe0], edi
    pathGenerateOrdered_00440de4:
        JLE pathGenerateOrdered_00440e7a
    pathGenerateOrdered_00440dea:
        LEA edi, [esi + esi]
    pathGenerateOrdered_00440ded:
        ADD edi, edi
    pathGenerateOrdered_00440def:
        LEA esi, [edi + edi]
    pathGenerateOrdered_00440df2:
        ADD esi, edi
    pathGenerateOrdered_00440df4:
        MOV dword ptr [esp + 0xdc], esi
    pathGenerateOrdered_00440dfb:
        MOV dword ptr [esp + 0xd4], eax
    pathGenerateOrdered_00440e02:
        MOV dword ptr [esp + 0xd8], edx
    pathGenerateOrdered_00440e09:
        MOV edx, esi
    pathGenerateOrdered_00440e0b:
        MOV dword ptr [esp + 0xb0], ecx
    pathGenerateOrdered_00440e12:
        MOV ecx, dword ptr [esp + 0xe4]
    pathGenerateOrdered_00440e19:
        MOV eax, dword ptr [ebx]
    pathGenerateOrdered_00440e1b:
        MOV edi, dword ptr [edx + eax + 4]
    pathGenerateOrdered_00440e1f:
        LEA esi, [edi + edi]
    pathGenerateOrdered_00440e22:
        ADD esi, esi
    pathGenerateOrdered_00440e24:
        SUB esi, edi
    pathGenerateOrdered_00440e26:
        ADD esi, esi
    pathGenerateOrdered_00440e28:
        ADD esi, esi
    pathGenerateOrdered_00440e2a:
        ADD esi, esi
    pathGenerateOrdered_00440e2c:
        ADD esi, dword ptr [esp + 0xd8]
    pathGenerateOrdered_00440e33:
        FLD dword ptr [ebx + 8]
    pathGenerateOrdered_00440e36:
        FADD dword ptr [edx + eax]
    pathGenerateOrdered_00440e39:
        FCOM dword ptr [esi + 8]
    pathGenerateOrdered_00440e3c:
        FNSTSW ax
    pathGenerateOrdered_00440e3e:
        SAHF
    pathGenerateOrdered_00440e3f:
        JAE pathGenerateOrdered_00440e5b
    pathGenerateOrdered_00440e41:
        FST dword ptr [esi + 8]
    pathGenerateOrdered_00440e44:
        MOV eax, dword ptr [esp + 0xd4]
    pathGenerateOrdered_00440e4b:
        MOV dword ptr [esi + 0x10], eax
    pathGenerateOrdered_00440e4e:
        MOV dword ptr [esi + 0x14], ecx
    pathGenerateOrdered_00440e51:
        MOV esi, dword ptr [ebx + 4]
    pathGenerateOrdered_00440e54:
        MOV dword ptr [esp + 0xe0], esi
    pathGenerateOrdered_00440e5b:
        FSTP st(0)
    pathGenerateOrdered_00440e5d:
        ADD edx, 0xc
    pathGenerateOrdered_00440e60:
        INC ecx
    pathGenerateOrdered_00440e61:
        MOV eax, dword ptr [esp + 0xe0]
    pathGenerateOrdered_00440e68:
        CMP ecx, eax
    pathGenerateOrdered_00440e6a:
        JL pathGenerateOrdered_00440e19
    pathGenerateOrdered_00440e6c:
        MOV edx, dword ptr [esp + 0xd8]
    pathGenerateOrdered_00440e73:
        MOV ecx, dword ptr [esp + 0xb0]
    pathGenerateOrdered_00440e7a:
        MOV byte ptr [ebx + 0xc], 1
    pathGenerateOrdered_00440e7e:
        MOV eax, dword ptr [esp + 0xb4]
    pathGenerateOrdered_00440e85:
        CMP eax, ecx
    pathGenerateOrdered_00440e87:
        JL pathGenerateOrdered_00440d16
    pathGenerateOrdered_00440e8d:
        MOV ebx, dword ptr [esp + 0xb8]
    pathGenerateOrdered_00440e94:
        MOV esi, dword ptr [esp + 0xc4]
    pathGenerateOrdered_00440e9b:
        MOV eax, dword ptr [esp + 0xbc]
    pathGenerateOrdered_00440ea2:
        CMP eax, ebx
    pathGenerateOrdered_00440ea4:
        JE pathGenerateOrdered_00440f42
    pathGenerateOrdered_00440eaa:
        MOV eax, dword ptr [esp + 0xd0]
    pathGenerateOrdered_00440eb1:
        MOV edx, dword ptr [eax + 8]
    pathGenerateOrdered_00440eb4:
        MOV eax, dword ptr [esp + 0xbc]
    pathGenerateOrdered_00440ebb:
        MOV dword ptr [esp + 0xb8], ebx
    pathGenerateOrdered_00440ec2:
        JMP pathGenerateOrdered_00440eca
    pathGenerateOrdered_00440ec4:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateOrdered_00440eca:
        LEA edi, [eax + eax]
    pathGenerateOrdered_00440ecd:
        ADD edi, edi
    pathGenerateOrdered_00440ecf:
        SUB edi, eax
    pathGenerateOrdered_00440ed1:
        MOV dword ptr [esp + 0xe4], edi
    pathGenerateOrdered_00440ed8:
        MOV ebx, dword ptr [edx + edi*8 + 0x10]
    pathGenerateOrdered_00440edc:
        LEA ecx, [ebx + ebx]
    pathGenerateOrdered_00440edf:
        ADD ecx, ecx
    pathGenerateOrdered_00440ee1:
        SUB ecx, ebx
    pathGenerateOrdered_00440ee3:
        MOV edi, dword ptr [edx + edi*8 + 0x14]
    pathGenerateOrdered_00440ee7:
        ADD edi, edi
    pathGenerateOrdered_00440ee9:
        ADD edi, edi
    pathGenerateOrdered_00440eeb:
        LEA ebx, [edi + edi]
    pathGenerateOrdered_00440eee:
        ADD ebx, edi
    pathGenerateOrdered_00440ef0:
        MOV edx, dword ptr [edx + ecx*8]
    pathGenerateOrdered_00440ef3:
        MOV edx, dword ptr [edx + ebx + 8]
    pathGenerateOrdered_00440ef7:
        MOV edi, dword ptr [esi + 8]
    pathGenerateOrdered_00440efa:
        LEA ecx, [edx + edx*8]
    pathGenerateOrdered_00440efd:
        MOV esi, dword ptr [esi + 0x30]
    pathGenerateOrdered_00440f00:
        CMP eax, dword ptr [esi + ecx*8 + 0x44]
    pathGenerateOrdered_00440f04:
        MOV eax, 0
    pathGenerateOrdered_00440f09:
        SETE al
    pathGenerateOrdered_00440f0c:
        PUSH eax
    pathGenerateOrdered_00440f0d:
        PUSH dword ptr [edi + edx*4]
    pathGenerateOrdered_00440f10:
        MOV ecx, dword ptr [esp + 0xd4]
    pathGenerateOrdered_00440f17:
        CALL pathAppendPiece
    pathGenerateOrdered_00440f1c:
        MOV edx, dword ptr [esp + 0xd0]
    pathGenerateOrdered_00440f23:
        MOV edx, dword ptr [edx + 8]
    pathGenerateOrdered_00440f26:
        MOV eax, dword ptr [esp + 0xe4]
    pathGenerateOrdered_00440f2d:
        MOV eax, dword ptr [edx + eax*8 + 0x10]
    pathGenerateOrdered_00440f31:
        MOV ecx, dword ptr [esp + 0xb8]
    pathGenerateOrdered_00440f38:
        CMP eax, ecx
    pathGenerateOrdered_00440f3a:
        JNE pathGenerateOrdered_00440ec4
    pathGenerateOrdered_00440f3c:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateOrdered_00440f42:
        ADD dword ptr [esp + 0xc0], 0x98
    pathGenerateOrdered_00440f4d:
        MOV edx, dword ptr [esp + 0xc8]
    pathGenerateOrdered_00440f54:
        INC edx
    pathGenerateOrdered_00440f55:
        MOV dword ptr [esp + 0xc8], edx
    pathGenerateOrdered_00440f5c:
        LEA eax, [esi + 0x10]
    pathGenerateOrdered_00440f5f:
        CMP edx, dword ptr [eax + 4]
    pathGenerateOrdered_00440f62:
        JL pathGenerateOrdered_00440a5f
    pathGenerateOrdered_00440f68:
        ADD esp, 0xf4
    pathGenerateOrdered_00440f6e:
        POP ebx
    pathGenerateOrdered_00440f6f:
        POP esi
    pathGenerateOrdered_00440f70:
        POP edi
    pathGenerateOrdered_00440f71:
        MOV esp, ebp
    pathGenerateOrdered_00440f73:
        POP ebp
    pathGenerateOrdered_00440f74:
        RET
    pathGenerateOrdered_00440f75:
        MOV edx, 0
    pathGenerateOrdered_00440f7a:
        JMP pathGenerateOrdered_00440ca7
    pathGenerateOrdered_00440f7f:
        MOV ecx, offset pathRegistryString_009c4350
    pathGenerateOrdered_00440f84:
        MOV edx, 0x46f
    pathGenerateOrdered_00440f89:
        CALL pathDiagnosticContext
    pathGenerateOrdered_00440f8e:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateOrdered_00440f93:
        MOV edi, dword ptr [eax + 0x70]
    pathGenerateOrdered_00440f96:
        MOV ecx, dword ptr [esp + 0xbc]
    pathGenerateOrdered_00440f9d:
        LEA edx, [ecx + ecx]
    pathGenerateOrdered_00440fa0:
        ADD edx, edx
    pathGenerateOrdered_00440fa2:
        LEA esi, [edx + edx]
    pathGenerateOrdered_00440fa5:
        ADD esi, esi
    pathGenerateOrdered_00440fa7:
        ADD esi, esi
    pathGenerateOrdered_00440fa9:
        SUB esi, edx
    pathGenerateOrdered_00440fab:
        MOV dword ptr [esp], offset pathRegistryString_009c43e0
    pathGenerateOrdered_00440fb2:
        FLD dword ptr [esp + 0x74]
    pathGenerateOrdered_00440fb6:
        FSTP qword ptr [esp + 4]
    pathGenerateOrdered_00440fba:
        FLD dword ptr [esp + 0x78]
    pathGenerateOrdered_00440fbe:
        FSTP qword ptr [esp + 0xc]
    pathGenerateOrdered_00440fc2:
        FLD dword ptr [esp + 0x7c]
    pathGenerateOrdered_00440fc6:
        FSTP qword ptr [esp + 0x14]
    pathGenerateOrdered_00440fca:
        FLD dword ptr [esp + 0x80]
    pathGenerateOrdered_00440fd1:
        FSTP qword ptr [esp + 0x1c]
    pathGenerateOrdered_00440fd5:
        FLD dword ptr [esp + 0x84]
    pathGenerateOrdered_00440fdc:
        FSTP qword ptr [esp + 0x24]
    pathGenerateOrdered_00440fe0:
        FLD dword ptr [esp + 0x88]
    pathGenerateOrdered_00440fe7:
        FSTP qword ptr [esp + 0x2c]
    pathGenerateOrdered_00440feb:
        MOV dword ptr [esp + 0x34], ecx
    pathGenerateOrdered_00440fef:
        FLD dword ptr [esi + edi + 0x10]
    pathGenerateOrdered_00440ff3:
        FSTP qword ptr [esp + 0x38]
    pathGenerateOrdered_00440ff7:
        FLD dword ptr [esi + edi + 0x14]
    pathGenerateOrdered_00440ffb:
        FSTP qword ptr [esp + 0x40]
    pathGenerateOrdered_00440fff:
        FLD dword ptr [esi + edi + 0x18]
    pathGenerateOrdered_00441003:
        FSTP qword ptr [esp + 0x48]
    pathGenerateOrdered_00441007:
        CALL pathDiagnostic
    pathGenerateOrdered_0044100c:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateOrdered_00441012:
        JMP pathGenerateOrdered_00440c92
    pathGenerateOrdered_00441017:
        FSTP st(0)
    pathGenerateOrdered_00441019:
        JMP pathGenerateOrdered_00440c04
    pathGenerateOrdered_0044101e:
        FSTP st(0)
    pathGenerateOrdered_00441020:
        JMP pathGenerateOrdered_00440c83
    pathGenerateOrdered_00441025:
        FSTP st(0)
    pathGenerateOrdered_00441027:
        JMP pathGenerateOrdered_00440da9
    }
}
__declspec(naked) void __fastcall pathGenerateUnorderedBody(NativeScorePath*, void*, PathKernelLifetime*) { //0044102c
    __asm {
    pathGenerateUnorderedBody_0044102c:
        PUSH ebx
    pathGenerateUnorderedBody_0044102d:
        MOV ebx, esp
    pathGenerateUnorderedBody_0044102f:
        AND esp, 0xfffffff8
    pathGenerateUnorderedBody_00441032:
        PUSH ebp
    pathGenerateUnorderedBody_00441033:
        PUSH ebp
    pathGenerateUnorderedBody_00441034:
        MOV ebp, dword ptr [ebx + 4]
    pathGenerateUnorderedBody_00441037:
        MOV dword ptr [esp + 4], ebp
    pathGenerateUnorderedBody_0044103b:
        MOV ebp, esp
    pathGenerateUnorderedBody_0044103d:
    pathGenerateUnorderedBody_0044103f:
    pathGenerateUnorderedBody_00441044:
    pathGenerateUnorderedBody_0044104a:
    pathGenerateUnorderedBody_0044104b:
    pathGenerateUnorderedBody_00441052:
        SUB esp, 244
        MOV dword ptr [ebp - 4], 0xffffffff
        PUSH eax
        MOV eax, dword ptr [ebx + 8]
        MOV dword ptr [ebp - 244], eax
        POP eax
    pathGenerateUnorderedBody_00441058:
        MOV dword ptr [ebp - 0x10], esp
    pathGenerateUnorderedBody_0044105b:
        MOV dword ptr [ebp - 0x14], ebx
    pathGenerateUnorderedBody_0044105e:
        MOV dword ptr [ebp - 0x48], edi
    pathGenerateUnorderedBody_00441061:
        MOV dword ptr [ebp - 0x44], esi
    pathGenerateUnorderedBody_00441064:
        MOV dword ptr [ebp - 0x30], edx
    pathGenerateUnorderedBody_00441067:
        MOV dword ptr [ebp - 0x38], ecx
    pathGenerateUnorderedBody_0044106a:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_0044106f:
        MOV edx, dword ptr [eax + 0x58]
    pathGenerateUnorderedBody_00441072:
        MOV eax, dword ptr [eax + 8]
    pathGenerateUnorderedBody_00441075:
        MOV ecx, dword ptr [eax + edx*4]
    pathGenerateUnorderedBody_00441078:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_0044107a:
        LEA eax, [ebp - 0xcc]
    pathGenerateUnorderedBody_00441080:
        PUSH 0
    pathGenerateUnorderedBody_00441082:
        PUSH eax
    pathGenerateUnorderedBody_00441083:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateUnorderedBody_00441086:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_0044108c:
        MOV edx, dword ptr [esi + 0x58]
    pathGenerateUnorderedBody_0044108f:
        MOV eax, dword ptr [esi + 8]
    pathGenerateUnorderedBody_00441092:
        MOV esi, dword ptr [eax + edx*4]
    pathGenerateUnorderedBody_00441095:
        MOV ecx, dword ptr [eax + edx*4]
    pathGenerateUnorderedBody_00441098:
        MOV edi, dword ptr [ecx]
    pathGenerateUnorderedBody_0044109a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 4]
    pathGenerateUnorderedBody_0044109d:
        LEA eax, [ebp - 0xc0]
    pathGenerateUnorderedBody_004410a3:
        MOV edx, dword ptr [esi]
    pathGenerateUnorderedBody_004410a5:
        ADD esp, -8
    pathGenerateUnorderedBody_004410a8:
        MOV dword ptr [esp], eax
    pathGenerateUnorderedBody_004410ab:
        MOV ecx, esi
    pathGenerateUnorderedBody_004410ad:
        FSTP dword ptr [esp + 4]
    pathGenerateUnorderedBody_004410b1:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateUnorderedBody_004410b4:
        PUSH eax
        MOV eax, dword ptr [pathRegistryCell]
        MOV edx, dword ptr [eax]
        POP eax
    pathGenerateUnorderedBody_004410ba:
        MOV dword ptr [ebp - 0x40], edx
    pathGenerateUnorderedBody_004410bd:
        FLD dword ptr [ebp - 0xcc]
    pathGenerateUnorderedBody_004410c3:
        FLD st(0)
    pathGenerateUnorderedBody_004410c5:
        FLD dword ptr [edx + 0x5c]
    pathGenerateUnorderedBody_004410c8:
        FSUB st(1), st(0)
    pathGenerateUnorderedBody_004410ca:
        FXCH st(1)
    pathGenerateUnorderedBody_004410cc:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004410ce:
        FLD dword ptr [ebp - 0xc8]
    pathGenerateUnorderedBody_004410d4:
        FLD st(0)
    pathGenerateUnorderedBody_004410d6:
        FLD dword ptr [edx + 0x60]
    pathGenerateUnorderedBody_004410d9:
        FSUB st(1), st(0)
    pathGenerateUnorderedBody_004410db:
        FXCH st(1)
    pathGenerateUnorderedBody_004410dd:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004410df:
        FLD dword ptr [edx + 0x64]
    pathGenerateUnorderedBody_004410e2:
        FXCH st(1)
    pathGenerateUnorderedBody_004410e4:
        FADDP st(4), st(0)
    pathGenerateUnorderedBody_004410e6:
        FLD dword ptr [ebp - 0xc4]
    pathGenerateUnorderedBody_004410ec:
        FSUB st(0), st(1)
    pathGenerateUnorderedBody_004410ee:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004410f0:
        FADDP st(4), st(0)
    pathGenerateUnorderedBody_004410f2:
        FLD dword ptr [ebp - 0xc0]
    pathGenerateUnorderedBody_004410f8:
        FSUBR st(5), st(0)
    pathGenerateUnorderedBody_004410fa:
        FXCH st(5)
    pathGenerateUnorderedBody_004410fc:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004410fe:
        FXCH st(2)
    pathGenerateUnorderedBody_00441100:
        FSUBR dword ptr [ebp - 0xbc]
    pathGenerateUnorderedBody_00441106:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_00441108:
        FADDP st(2), st(0)
    pathGenerateUnorderedBody_0044110a:
        FLD dword ptr [ebp - 0xb8]
    pathGenerateUnorderedBody_00441110:
        FSUBR st(1), st(0)
    pathGenerateUnorderedBody_00441112:
        FXCH st(1)
    pathGenerateUnorderedBody_00441114:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_00441116:
        FADDP st(2), st(0)
    pathGenerateUnorderedBody_00441118:
        FXCH st(3)
    pathGenerateUnorderedBody_0044111a:
        FCOMPP
    pathGenerateUnorderedBody_0044111c:
        FNSTSW ax
    pathGenerateUnorderedBody_0044111e:
        SAHF
    pathGenerateUnorderedBody_0044111f:
        FLD dword ptr [ebp - 0xc4]
    pathGenerateUnorderedBody_00441125:
        FLD dword ptr [ebp - 0xbc]
    pathGenerateUnorderedBody_0044112b:
        JAE pathGenerateUnorderedBody_0044119a
    pathGenerateUnorderedBody_0044112d:
        FSTP st(4)
    pathGenerateUnorderedBody_0044112f:
        FSTP st(2)
    pathGenerateUnorderedBody_00441131:
        FSTP st(2)
    pathGenerateUnorderedBody_00441133:
        XOR ecx, ecx
    pathGenerateUnorderedBody_00441135:
        MOV eax, edx
    pathGenerateUnorderedBody_00441137:
        MOV edx, dword ptr [eax + 0x6c]
    pathGenerateUnorderedBody_0044113a:
        MOV dword ptr [ebp - 0x2c], ecx
    pathGenerateUnorderedBody_0044113d:
        XOR ecx, ecx
    pathGenerateUnorderedBody_0044113f:
        TEST edx, edx
    pathGenerateUnorderedBody_00441141:
        FLD dword ptr [pathRegistryLiteral_008f9d40]
    pathGenerateUnorderedBody_00441147:
        JLE pathGenerateUnorderedBody_008a7a68
    pathGenerateUnorderedBody_0044114d:
        MOV esi, dword ptr [eax + 0x70]
    pathGenerateUnorderedBody_00441150:
        MOV dword ptr [ebp - 0x3c], esi
    pathGenerateUnorderedBody_00441153:
        LEA esi, [ecx + ecx]
    pathGenerateUnorderedBody_00441156:
        ADD esi, esi
    pathGenerateUnorderedBody_00441158:
        LEA edi, [esi + esi]
    pathGenerateUnorderedBody_0044115b:
        ADD edi, edi
    pathGenerateUnorderedBody_0044115d:
        ADD edi, edi
    pathGenerateUnorderedBody_0044115f:
        SUB edi, esi
    pathGenerateUnorderedBody_00441161:
        MOV eax, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_00441164:
        FLD dword ptr [edi + eax + 0x10]
    pathGenerateUnorderedBody_00441168:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_0044116a:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_0044116c:
        FLD dword ptr [edi + eax + 0x14]
    pathGenerateUnorderedBody_00441170:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_00441172:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_00441174:
        FLD dword ptr [edi + eax + 0x18]
    pathGenerateUnorderedBody_00441178:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_0044117a:
        FXCH st(1)
    pathGenerateUnorderedBody_0044117c:
        FADDP st(2), st(0)
    pathGenerateUnorderedBody_0044117e:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_00441180:
        FADDP st(1), st(0)
    pathGenerateUnorderedBody_00441182:
        FCOM st(1)
    pathGenerateUnorderedBody_00441184:
        FNSTSW ax
    pathGenerateUnorderedBody_00441186:
        SAHF
    pathGenerateUnorderedBody_00441187:
        JAE pathGenerateUnorderedBody_0044118e
    pathGenerateUnorderedBody_00441189:
        FST st(1)
    pathGenerateUnorderedBody_0044118b:
        MOV dword ptr [ebp - 0x2c], ecx
    pathGenerateUnorderedBody_0044118e:
        FSTP st(0)
    pathGenerateUnorderedBody_00441190:
        INC ecx
    pathGenerateUnorderedBody_00441191:
        CMP ecx, edx
    pathGenerateUnorderedBody_00441193:
        JL pathGenerateUnorderedBody_00441153
    pathGenerateUnorderedBody_00441195:
        JMP pathGenerateUnorderedBody_00441a45
    pathGenerateUnorderedBody_0044119a:
        FSTP st(2)
    pathGenerateUnorderedBody_0044119c:
        FSTP st(4)
    pathGenerateUnorderedBody_0044119e:
        FSTP st(3)
    pathGenerateUnorderedBody_004411a0:
        XOR ecx, ecx
    pathGenerateUnorderedBody_004411a2:
        MOV eax, edx
    pathGenerateUnorderedBody_004411a4:
        MOV edx, dword ptr [eax + 0x6c]
    pathGenerateUnorderedBody_004411a7:
        MOV dword ptr [ebp - 0x2c], ecx
    pathGenerateUnorderedBody_004411aa:
        XOR ecx, ecx
    pathGenerateUnorderedBody_004411ac:
        TEST edx, edx
    pathGenerateUnorderedBody_004411ae:
        FLD dword ptr [pathRegistryLiteral_008f9d40]
    pathGenerateUnorderedBody_004411b4:
        JLE pathGenerateUnorderedBody_008a7a75
    pathGenerateUnorderedBody_004411ba:
        MOV esi, dword ptr [eax + 0x70]
    pathGenerateUnorderedBody_004411bd:
        MOV dword ptr [ebp - 0x3c], esi
    pathGenerateUnorderedBody_004411c0:
        LEA esi, [ecx + ecx]
    pathGenerateUnorderedBody_004411c3:
        ADD esi, esi
    pathGenerateUnorderedBody_004411c5:
        LEA edi, [esi + esi]
    pathGenerateUnorderedBody_004411c8:
        ADD edi, edi
    pathGenerateUnorderedBody_004411ca:
        ADD edi, edi
    pathGenerateUnorderedBody_004411cc:
        SUB edi, esi
    pathGenerateUnorderedBody_004411ce:
        MOV eax, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_004411d1:
        FLD dword ptr [edi + eax + 0x10]
    pathGenerateUnorderedBody_004411d5:
        FSUB st(0), st(3)
    pathGenerateUnorderedBody_004411d7:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004411d9:
        FLD dword ptr [edi + eax + 0x14]
    pathGenerateUnorderedBody_004411dd:
        FSUB st(0), st(5)
    pathGenerateUnorderedBody_004411df:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004411e1:
        FLD dword ptr [edi + eax + 0x18]
    pathGenerateUnorderedBody_004411e5:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_004411e7:
        FXCH st(1)
    pathGenerateUnorderedBody_004411e9:
        FADDP st(2), st(0)
    pathGenerateUnorderedBody_004411eb:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_004411ed:
        FADDP st(1), st(0)
    pathGenerateUnorderedBody_004411ef:
        FCOM st(1)
    pathGenerateUnorderedBody_004411f1:
        FNSTSW ax
    pathGenerateUnorderedBody_004411f3:
        SAHF
    pathGenerateUnorderedBody_004411f4:
        JAE pathGenerateUnorderedBody_004411fb
    pathGenerateUnorderedBody_004411f6:
        FST st(1)
    pathGenerateUnorderedBody_004411f8:
        MOV dword ptr [ebp - 0x2c], ecx
    pathGenerateUnorderedBody_004411fb:
        FSTP st(0)
    pathGenerateUnorderedBody_004411fd:
        INC ecx
    pathGenerateUnorderedBody_004411fe:
        CMP ecx, edx
    pathGenerateUnorderedBody_00441200:
        JL pathGenerateUnorderedBody_004411c0
    pathGenerateUnorderedBody_00441202:
        FSTP st(2)
    pathGenerateUnorderedBody_00441204:
        FSTP st(0)
    pathGenerateUnorderedBody_00441206:
        FSTP st(1)
    pathGenerateUnorderedBody_00441208:
        FSTP st(0)
    pathGenerateUnorderedBody_0044120a:
        MOV eax, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_0044120d:
        MOV esi, dword ptr [eax + 0x58]
    pathGenerateUnorderedBody_00441210:
        MOV edx, dword ptr [eax + 8]
    pathGenerateUnorderedBody_00441213:
        MOV ecx, dword ptr [edx + esi*4]
    pathGenerateUnorderedBody_00441216:
        MOV eax, dword ptr [ecx]
    pathGenerateUnorderedBody_00441218:
        LEA edi, [ebp - 0xd8]
    pathGenerateUnorderedBody_0044121e:
        PUSH 0
    pathGenerateUnorderedBody_00441220:
        PUSH edi
    pathGenerateUnorderedBody_00441221:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathGenerateUnorderedBody_00441224:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_00441229:
        MOV esi, dword ptr [eax + 0x58]
    pathGenerateUnorderedBody_0044122c:
        MOV edx, dword ptr [eax + 8]
    pathGenerateUnorderedBody_0044122f:
        MOV ecx, dword ptr [edx + esi*4]
    pathGenerateUnorderedBody_00441232:
        MOV eax, dword ptr [ecx]
    pathGenerateUnorderedBody_00441234:
        LEA edi, [ebp - 0xe4]
    pathGenerateUnorderedBody_0044123a:
        PUSH 0
    pathGenerateUnorderedBody_0044123c:
        PUSH edi
    pathGenerateUnorderedBody_0044123d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathGenerateUnorderedBody_00441240:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_00441245:
        MOV esi, dword ptr [eax + 0x58]
    pathGenerateUnorderedBody_00441248:
        MOV edx, dword ptr [eax + 8]
    pathGenerateUnorderedBody_0044124b:
        MOV ecx, dword ptr [edx + esi*4]
    pathGenerateUnorderedBody_0044124e:
        MOV eax, dword ptr [ecx]
    pathGenerateUnorderedBody_00441250:
        LEA edi, [ebp - 0xf0]
    pathGenerateUnorderedBody_00441256:
        PUSH 0
    pathGenerateUnorderedBody_00441258:
        PUSH edi
    pathGenerateUnorderedBody_00441259:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathGenerateUnorderedBody_0044125c:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathGenerateUnorderedBody_00441262:
        MOV eax, 0
    pathGenerateUnorderedBody_00441267:
        MOV dword ptr [ebp - 0xac], eax
    pathGenerateUnorderedBody_0044126d:
        MOV dword ptr [ebp - 0xb0], eax
    pathGenerateUnorderedBody_00441273:
        MOV dword ptr [ebp - 0xb4], eax
    pathGenerateUnorderedBody_00441279:
        MOV dword ptr [ebp - 0xa8], edx
    pathGenerateUnorderedBody_0044127f:
        MOV dword ptr [ebp - 4], 0
    pathGenerateUnorderedBody_00441286:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_0044128b:
        LEA edx, [eax + 0x10]
    pathGenerateUnorderedBody_0044128e:
        MOV edi, dword ptr [edx + 4]
    pathGenerateUnorderedBody_00441291:
        MOV dword ptr [ebp - 0x3c], eax
    pathGenerateUnorderedBody_00441294:
        CMP edi, dword ptr [ebp - 0xb4]
    pathGenerateUnorderedBody_0044129a:
        MOV dword ptr [ebp - 0x40], edx
    pathGenerateUnorderedBody_0044129d:
        JG pathGenerateUnorderedBody_004412a7
    pathGenerateUnorderedBody_0044129f:
        MOV dword ptr [ebp - 0xb0], edi
    pathGenerateUnorderedBody_004412a5:
        JMP pathGenerateUnorderedBody_004412f7
    pathGenerateUnorderedBody_004412a7:
        MOV ecx, dword ptr [ebp - 0xa8]
    pathGenerateUnorderedBody_004412ad:
        LEA eax, [edi + edi]
    pathGenerateUnorderedBody_004412b0:
        ADD eax, eax
    pathGenerateUnorderedBody_004412b2:
        MOV dword ptr [ebp - 0x40], ecx
    pathGenerateUnorderedBody_004412b5:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_004412b7:
        PUSH eax
    pathGenerateUnorderedBody_004412b8:
        PUSH dword ptr [ebp - 0xac]
    pathGenerateUnorderedBody_004412be:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathGenerateUnorderedBody_004412c1:
        MOV esi, eax
    pathGenerateUnorderedBody_004412c3:
        MOV ecx, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_004412c6:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_004412c8:
        PUSH esi
    pathGenerateUnorderedBody_004412c9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateUnorderedBody_004412cc:
        TEST esi, esi
    pathGenerateUnorderedBody_004412ce:
        JE pathGenerateUnorderedBody_00441a32
    pathGenerateUnorderedBody_004412d4:
        MOV dword ptr [ebp - 0xb0], edi
    pathGenerateUnorderedBody_004412da:
        SHR eax, 2
    pathGenerateUnorderedBody_004412dd:
        MOV dword ptr [ebp - 0xb4], eax
    pathGenerateUnorderedBody_004412e3:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_004412e8:
        LEA edx, [eax + 0x10]
    pathGenerateUnorderedBody_004412eb:
        MOV dword ptr [ebp - 0xac], esi
    pathGenerateUnorderedBody_004412f1:
        MOV dword ptr [ebp - 0x3c], eax
    pathGenerateUnorderedBody_004412f4:
        MOV dword ptr [ebp - 0x40], edx
    pathGenerateUnorderedBody_004412f7:
        XOR eax, eax
    pathGenerateUnorderedBody_004412f9:
        CMP dword ptr [edx + 4], 0
    pathGenerateUnorderedBody_004412fd:
        MOV dword ptr [ebp - 0x34], eax
    pathGenerateUnorderedBody_00441300:
        JLE pathGenerateUnorderedBody_004413cc
    pathGenerateUnorderedBody_00441306:
        ADD dword ptr [ebp - 0x3c], 0x68
    pathGenerateUnorderedBody_0044130a:
        FLD dword ptr [pathRegistryLiteral_008f9d44]
    pathGenerateUnorderedBody_00441310:
        MOV esi, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_00441313:
        MOV eax, dword ptr [esi + 8]
    pathGenerateUnorderedBody_00441316:
        MOV edi, dword ptr [ebp - 0x34]
    pathGenerateUnorderedBody_00441319:
        LEA edx, [edi + edi*4]
    pathGenerateUnorderedBody_0044131c:
        ADD edx, edx
    pathGenerateUnorderedBody_0044131e:
        ADD edx, edx
    pathGenerateUnorderedBody_00441320:
        SUB edx, edi
    pathGenerateUnorderedBody_00441322:
        XOR edi, edi
    pathGenerateUnorderedBody_00441324:
        XOR esi, esi
    pathGenerateUnorderedBody_00441326:
        FLD dword ptr [eax + edx*8 + 0x24]
    pathGenerateUnorderedBody_0044132a:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_0044132d:
        MOV ecx, dword ptr [ecx + 4]
    pathGenerateUnorderedBody_00441330:
        FADD dword ptr [eax + edx*8 + 0x30]
    pathGenerateUnorderedBody_00441334:
        FMUL st(0), st(1)
    pathGenerateUnorderedBody_00441336:
        TEST ecx, ecx
    pathGenerateUnorderedBody_00441338:
        FLD dword ptr [eax + edx*8 + 0x28]
    pathGenerateUnorderedBody_0044133c:
        FADD dword ptr [eax + edx*8 + 0x34]
    pathGenerateUnorderedBody_00441340:
        FLD dword ptr [eax + edx*8 + 0x2c]
    pathGenerateUnorderedBody_00441344:
        FXCH st(1)
    pathGenerateUnorderedBody_00441346:
        FMUL st(0), st(3)
    pathGenerateUnorderedBody_00441348:
        FXCH st(1)
    pathGenerateUnorderedBody_0044134a:
        FADD dword ptr [eax + edx*8 + 0x38]
    pathGenerateUnorderedBody_0044134e:
        FMUL st(0), st(3)
    pathGenerateUnorderedBody_00441350:
        FLD dword ptr [pathRegistryLiteral_008f9d40]
    pathGenerateUnorderedBody_00441356:
        JLE pathGenerateUnorderedBody_008a7a82
    pathGenerateUnorderedBody_0044135c:
        MOV eax, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_0044135f:
        MOV edx, dword ptr [eax + 8]
    pathGenerateUnorderedBody_00441362:
        MOV dword ptr [ebp - 0x28], edx
    pathGenerateUnorderedBody_00441365:
        LEA eax, [esi + esi]
    pathGenerateUnorderedBody_00441368:
        ADD eax, eax
    pathGenerateUnorderedBody_0044136a:
        LEA edx, [eax + eax]
    pathGenerateUnorderedBody_0044136d:
        ADD edx, edx
    pathGenerateUnorderedBody_0044136f:
        ADD edx, edx
    pathGenerateUnorderedBody_00441371:
        SUB edx, eax
    pathGenerateUnorderedBody_00441373:
        MOV eax, dword ptr [ebp - 0x28]
    pathGenerateUnorderedBody_00441376:
        FLD dword ptr [edx + eax + 0x10]
    pathGenerateUnorderedBody_0044137a:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_0044137c:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_0044137e:
        FLD dword ptr [edx + eax + 0x14]
    pathGenerateUnorderedBody_00441382:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_00441384:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_00441386:
        FLD dword ptr [edx + eax + 0x18]
    pathGenerateUnorderedBody_0044138a:
        FSUB st(0), st(4)
    pathGenerateUnorderedBody_0044138c:
        FXCH st(1)
    pathGenerateUnorderedBody_0044138e:
        FADDP st(2), st(0)
    pathGenerateUnorderedBody_00441390:
        FMUL st(0), st(0)
    pathGenerateUnorderedBody_00441392:
        FADDP st(1), st(0)
    pathGenerateUnorderedBody_00441394:
        FCOM st(1)
    pathGenerateUnorderedBody_00441396:
        FNSTSW ax
    pathGenerateUnorderedBody_00441398:
        SAHF
    pathGenerateUnorderedBody_00441399:
        JAE pathGenerateUnorderedBody_0044139f
    pathGenerateUnorderedBody_0044139b:
        FST st(1)
    pathGenerateUnorderedBody_0044139d:
        MOV edi, esi
    pathGenerateUnorderedBody_0044139f:
        FSTP st(0)
    pathGenerateUnorderedBody_004413a1:
        INC esi
    pathGenerateUnorderedBody_004413a2:
        CMP esi, ecx
    pathGenerateUnorderedBody_004413a4:
        JL pathGenerateUnorderedBody_00441365
    pathGenerateUnorderedBody_004413a6:
        FSTP st(1)
    pathGenerateUnorderedBody_004413a8:
        FSTP st(1)
    pathGenerateUnorderedBody_004413aa:
        FSTP st(1)
    pathGenerateUnorderedBody_004413ac:
        FSTP st(0)
    pathGenerateUnorderedBody_004413ae:
        MOV eax, dword ptr [ebp - 0xac]
    pathGenerateUnorderedBody_004413b4:
        MOV edx, dword ptr [ebp - 0x34]
    pathGenerateUnorderedBody_004413b7:
        MOV ecx, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_004413ba:
        MOV dword ptr [eax + edx*4], edi
    pathGenerateUnorderedBody_004413bd:
        INC edx
    pathGenerateUnorderedBody_004413be:
        CMP edx, dword ptr [ecx + 4]
    pathGenerateUnorderedBody_004413c1:
        MOV dword ptr [ebp - 0x34], edx
    pathGenerateUnorderedBody_004413c4:
        JL pathGenerateUnorderedBody_00441310
    pathGenerateUnorderedBody_004413ca:
        FSTP st(0)
    pathGenerateUnorderedBody_004413cc:
        CMP dword ptr [ebp - 0xb0], 0
    pathGenerateUnorderedBody_004413d3:
        JE pathGenerateUnorderedBody_00441977
    pathGenerateUnorderedBody_004413d9:
        MOV eax, dword ptr [ebp - 0x30]
    pathGenerateUnorderedBody_004413dc:
        MOV edx, dword ptr [eax + 4]
    pathGenerateUnorderedBody_004413df:
        TEST edx, edx
    pathGenerateUnorderedBody_004413e1:
        MOV dword ptr [ebp - 0x3c], edx
    pathGenerateUnorderedBody_004413e4:
        JLE pathGenerateUnorderedBody_00441a28
    pathGenerateUnorderedBody_004413ea:
        MOV edx, dword ptr [eax + 8]
    pathGenerateUnorderedBody_004413ed:
        MOV dword ptr [ebp - 0x24], edx
    pathGenerateUnorderedBody_004413f0:
        XOR eax, eax
    pathGenerateUnorderedBody_004413f2:
        MOV edx, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_004413f5:
        TEST edx, edx
    pathGenerateUnorderedBody_004413f7:
        JLE pathGenerateUnorderedBody_00441438
    pathGenerateUnorderedBody_004413f9:
        LEA ecx, [eax + eax]
    pathGenerateUnorderedBody_004413fc:
        ADD ecx, ecx
    pathGenerateUnorderedBody_004413fe:
        SUB ecx, eax
    pathGenerateUnorderedBody_00441400:
        ADD ecx, ecx
    pathGenerateUnorderedBody_00441402:
        ADD ecx, ecx
    pathGenerateUnorderedBody_00441404:
        ADD ecx, ecx
    pathGenerateUnorderedBody_00441406:
        ADD ecx, dword ptr [ebp - 0x24]
    pathGenerateUnorderedBody_00441409:
        MOV edx, dword ptr [ebp - 0x2c]
    pathGenerateUnorderedBody_0044140c:
        CMP eax, edx
    pathGenerateUnorderedBody_0044140e:
        JNE pathGenerateUnorderedBody_00441418
    pathGenerateUnorderedBody_00441410:
        FLD dword ptr [pathRegistryLiteral_008f9d3c]
    pathGenerateUnorderedBody_00441416:
        JMP pathGenerateUnorderedBody_0044141e
    pathGenerateUnorderedBody_00441418:
        FLD dword ptr [pathRegistryLiteral_008f9d40]
    pathGenerateUnorderedBody_0044141e:
        FSTP dword ptr [ecx + 8]
    pathGenerateUnorderedBody_00441421:
        MOV edx, 0xffffffff
    pathGenerateUnorderedBody_00441426:
        INC eax
    pathGenerateUnorderedBody_00441427:
        MOV byte ptr [ecx + 0xc], 0
    pathGenerateUnorderedBody_0044142b:
        MOV dword ptr [ecx + 0x10], edx
    pathGenerateUnorderedBody_0044142e:
        MOV dword ptr [ecx + 0x14], edx
    pathGenerateUnorderedBody_00441431:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_00441434:
        CMP eax, ecx
    pathGenerateUnorderedBody_00441436:
        JL pathGenerateUnorderedBody_004413f9
    pathGenerateUnorderedBody_00441438:
        XOR eax, eax
    pathGenerateUnorderedBody_0044143a:
        MOV edx, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_0044143d:
        TEST edx, edx
    pathGenerateUnorderedBody_0044143f:
        MOV dword ptr [ebp - 0x34], eax
    pathGenerateUnorderedBody_00441442:
        JLE pathGenerateUnorderedBody_0044154c
    pathGenerateUnorderedBody_00441448:
        MOV edx, 0xffffffff
    pathGenerateUnorderedBody_0044144d:
        MOV ecx, 0x7fffffff
    pathGenerateUnorderedBody_00441452:
        MOV eax, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_00441455:
        MOV dword ptr [ebp - 0x28], edx
    pathGenerateUnorderedBody_00441458:
        XOR edx, edx
    pathGenerateUnorderedBody_0044145a:
        TEST eax, eax
    pathGenerateUnorderedBody_0044145c:
        JLE pathGenerateUnorderedBody_0044153a
    pathGenerateUnorderedBody_00441462:
        LEA eax, [edx + edx]
    pathGenerateUnorderedBody_00441465:
        ADD eax, eax
    pathGenerateUnorderedBody_00441467:
        SUB eax, edx
    pathGenerateUnorderedBody_00441469:
        MOV esi, dword ptr [ebp - 0x24]
    pathGenerateUnorderedBody_0044146c:
        MOVZX edi, byte ptr [esi + eax*8 + 0xc]
    pathGenerateUnorderedBody_00441471:
        TEST edi, edi
    pathGenerateUnorderedBody_00441473:
        JNE pathGenerateUnorderedBody_004414a8
    pathGenerateUnorderedBody_00441475:
        FLD dword ptr [esi + eax*8 + 8]
    pathGenerateUnorderedBody_00441479:
        MOV dword ptr [ebp - 0x68], ecx
    pathGenerateUnorderedBody_0044147c:
        FILD dword ptr [ebp - 0x68]
    pathGenerateUnorderedBody_0044147f:
        FCOMP st(1)
    pathGenerateUnorderedBody_00441481:
        FNSTSW ax
    pathGenerateUnorderedBody_00441483:
        SAHF
    pathGenerateUnorderedBody_00441484:
        JBE pathGenerateUnorderedBody_008a7a8f
    pathGenerateUnorderedBody_0044148a:
        MOV dword ptr [ebp - 0x28], edx
    pathGenerateUnorderedBody_0044148d:
        FNSTCW word ptr [ebp - 0x60]
    pathGenerateUnorderedBody_00441490:
        MOVZX eax, word ptr [ebp - 0x60]
    pathGenerateUnorderedBody_00441494:
        OR eax, 0xc00
    pathGenerateUnorderedBody_00441499:
        MOV dword ptr [ebp - 0x58], eax
    pathGenerateUnorderedBody_0044149c:
        FLDCW word ptr [ebp - 0x58]
    pathGenerateUnorderedBody_0044149f:
        FISTP dword ptr [ebp - 0x50]
    pathGenerateUnorderedBody_004414a2:
        FLDCW word ptr [ebp - 0x60]
    pathGenerateUnorderedBody_004414a5:
        MOV ecx, dword ptr [ebp - 0x50]
    pathGenerateUnorderedBody_004414a8:
        INC edx
    pathGenerateUnorderedBody_004414a9:
        MOV eax, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_004414ac:
        CMP edx, eax
    pathGenerateUnorderedBody_004414ae:
        JL pathGenerateUnorderedBody_00441462
    pathGenerateUnorderedBody_004414b0:
        MOV eax, dword ptr [ebp - 0x28]
    pathGenerateUnorderedBody_004414b3:
        TEST eax, eax
    pathGenerateUnorderedBody_004414b5:
        JL pathGenerateUnorderedBody_0044153a
    pathGenerateUnorderedBody_004414bb:
        LEA edx, [eax + eax]
    pathGenerateUnorderedBody_004414be:
        ADD edx, edx
    pathGenerateUnorderedBody_004414c0:
        SUB edx, eax
    pathGenerateUnorderedBody_004414c2:
        ADD edx, edx
    pathGenerateUnorderedBody_004414c4:
        ADD edx, edx
    pathGenerateUnorderedBody_004414c6:
        ADD edx, edx
    pathGenerateUnorderedBody_004414c8:
        XOR eax, eax
    pathGenerateUnorderedBody_004414ca:
        ADD edx, dword ptr [ebp - 0x24]
    pathGenerateUnorderedBody_004414cd:
        MOV ecx, dword ptr [edx + 4]
    pathGenerateUnorderedBody_004414d0:
        TEST ecx, ecx
    pathGenerateUnorderedBody_004414d2:
        MOV dword ptr [ebp - 0x20], edx
    pathGenerateUnorderedBody_004414d5:
        MOV dword ptr [ebp - 0x40], ecx
    pathGenerateUnorderedBody_004414d8:
        JLE pathGenerateUnorderedBody_00441533
    pathGenerateUnorderedBody_004414da:
        MOV dword ptr [ebp - 0x18], eax
    pathGenerateUnorderedBody_004414dd:
        LEA esi, [eax + eax]
    pathGenerateUnorderedBody_004414e0:
        ADD esi, esi
    pathGenerateUnorderedBody_004414e2:
        LEA edx, [esi + esi]
    pathGenerateUnorderedBody_004414e5:
        ADD edx, esi
    pathGenerateUnorderedBody_004414e7:
        MOV eax, dword ptr [ebp - 0x20]
    pathGenerateUnorderedBody_004414ea:
        MOV esi, dword ptr [eax]
    pathGenerateUnorderedBody_004414ec:
        MOV edi, dword ptr [edx + esi + 4]
    pathGenerateUnorderedBody_004414f0:
        LEA ecx, [edi + edi]
    pathGenerateUnorderedBody_004414f3:
        ADD ecx, ecx
    pathGenerateUnorderedBody_004414f5:
        SUB ecx, edi
    pathGenerateUnorderedBody_004414f7:
        ADD ecx, ecx
    pathGenerateUnorderedBody_004414f9:
        ADD ecx, ecx
    pathGenerateUnorderedBody_004414fb:
        ADD ecx, ecx
    pathGenerateUnorderedBody_004414fd:
        ADD ecx, dword ptr [ebp - 0x24]
    pathGenerateUnorderedBody_00441500:
        MOV dword ptr [ebp - 0x1c], ecx
    pathGenerateUnorderedBody_00441503:
        FLD dword ptr [eax + 8]
    pathGenerateUnorderedBody_00441506:
        FADD dword ptr [edx + esi]
    pathGenerateUnorderedBody_00441509:
        FCOM dword ptr [ecx + 8]
    pathGenerateUnorderedBody_0044150c:
        FNSTSW ax
    pathGenerateUnorderedBody_0044150e:
        SAHF
    pathGenerateUnorderedBody_0044150f:
        MOV eax, dword ptr [ebp - 0x18]
    pathGenerateUnorderedBody_00441512:
        JAE pathGenerateUnorderedBody_00441529
    pathGenerateUnorderedBody_00441514:
        MOV edx, dword ptr [ebp - 0x28]
    pathGenerateUnorderedBody_00441517:
        MOV esi, dword ptr [ebp - 0x20]
    pathGenerateUnorderedBody_0044151a:
        FST dword ptr [ecx + 8]
    pathGenerateUnorderedBody_0044151d:
        MOV dword ptr [ecx + 0x10], edx
    pathGenerateUnorderedBody_00441520:
        MOV dword ptr [ecx + 0x14], eax
    pathGenerateUnorderedBody_00441523:
        MOV edi, dword ptr [esi + 4]
    pathGenerateUnorderedBody_00441526:
        MOV dword ptr [ebp - 0x40], edi
    pathGenerateUnorderedBody_00441529:
        FSTP st(0)
    pathGenerateUnorderedBody_0044152b:
        INC eax
    pathGenerateUnorderedBody_0044152c:
        MOV edx, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_0044152f:
        CMP eax, edx
    pathGenerateUnorderedBody_00441531:
        JL pathGenerateUnorderedBody_004414da
    pathGenerateUnorderedBody_00441533:
        MOV eax, dword ptr [ebp - 0x20]
    pathGenerateUnorderedBody_00441536:
        MOV byte ptr [eax + 0xc], 1
    pathGenerateUnorderedBody_0044153a:
        MOV eax, dword ptr [ebp - 0x34]
    pathGenerateUnorderedBody_0044153d:
        INC eax
    pathGenerateUnorderedBody_0044153e:
        MOV edx, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_00441541:
        MOV dword ptr [ebp - 0x34], eax
    pathGenerateUnorderedBody_00441544:
        CMP eax, edx
    pathGenerateUnorderedBody_00441546:
        JL pathGenerateUnorderedBody_00441448
    pathGenerateUnorderedBody_0044154c:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathGenerateUnorderedBody_00441552:
        MOV eax, 0
    pathGenerateUnorderedBody_00441557:
        MOV dword ptr [ebp - 0x9c], eax
    pathGenerateUnorderedBody_0044155d:
        MOV dword ptr [ebp - 0xa0], eax
    pathGenerateUnorderedBody_00441563:
        MOV dword ptr [ebp - 0xa4], eax
    pathGenerateUnorderedBody_00441569:
        MOV dword ptr [ebp - 0x98], edx
    pathGenerateUnorderedBody_0044156f:
        MOV dword ptr [ebp - 4], 1
    pathGenerateUnorderedBody_00441576:
        MOV esi, dword ptr [ebp - 0xb0]
    pathGenerateUnorderedBody_0044157c:
        CMP esi, dword ptr [ebp - 0xa4]
    pathGenerateUnorderedBody_00441582:
        JG pathGenerateUnorderedBody_00441592
    pathGenerateUnorderedBody_00441584:
        MOV dword ptr [ebp - 0xa0], esi
    pathGenerateUnorderedBody_0044158a:
        MOV edi, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441590:
        JMP pathGenerateUnorderedBody_004415dc
    pathGenerateUnorderedBody_00441592:
        MOV ecx, dword ptr [ebp - 0x98]
    pathGenerateUnorderedBody_00441598:
        LEA eax, [esi + esi]
    pathGenerateUnorderedBody_0044159b:
        ADD eax, eax
    pathGenerateUnorderedBody_0044159d:
        MOV dword ptr [ebp - 0x40], ecx
    pathGenerateUnorderedBody_004415a0:
        ADD eax, eax
    pathGenerateUnorderedBody_004415a2:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_004415a4:
        PUSH eax
    pathGenerateUnorderedBody_004415a5:
        PUSH dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_004415ab:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathGenerateUnorderedBody_004415ae:
        MOV edi, eax
    pathGenerateUnorderedBody_004415b0:
        MOV ecx, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_004415b3:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_004415b5:
        PUSH edi
    pathGenerateUnorderedBody_004415b6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateUnorderedBody_004415b9:
        TEST edi, edi
    pathGenerateUnorderedBody_004415bb:
        JE pathGenerateUnorderedBody_00441a17
    pathGenerateUnorderedBody_004415c1:
        MOV dword ptr [ebp - 0xa0], esi
    pathGenerateUnorderedBody_004415c7:
        SHR eax, 3
    pathGenerateUnorderedBody_004415ca:
        MOV esi, dword ptr [ebp - 0xb0]
    pathGenerateUnorderedBody_004415d0:
        MOV dword ptr [ebp - 0xa4], eax
    pathGenerateUnorderedBody_004415d6:
        MOV dword ptr [ebp - 0x9c], edi
    pathGenerateUnorderedBody_004415dc:
        XOR edx, edx
    pathGenerateUnorderedBody_004415de:
        TEST esi, esi
    pathGenerateUnorderedBody_004415e0:
        JLE pathGenerateUnorderedBody_00441620
    pathGenerateUnorderedBody_004415e2:
        MOV dword ptr [edi + edx*8], edx
    pathGenerateUnorderedBody_004415e5:
        MOV eax, dword ptr [ebp - 0xac]
    pathGenerateUnorderedBody_004415eb:
        MOV ecx, dword ptr [eax + edx*4]
    pathGenerateUnorderedBody_004415ee:
        LEA eax, [ecx + ecx]
    pathGenerateUnorderedBody_004415f1:
        ADD eax, eax
    pathGenerateUnorderedBody_004415f3:
        SUB eax, ecx
    pathGenerateUnorderedBody_004415f5:
        MOV esi, dword ptr [ebp - 0x30]
    pathGenerateUnorderedBody_004415f8:
        MOV edi, dword ptr [esi + 8]
    pathGenerateUnorderedBody_004415fb:
        MOV eax, dword ptr [edi + eax*8 + 8]
    pathGenerateUnorderedBody_004415ff:
        MOV ecx, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441605:
        MOV dword ptr [ecx + edx*8 + 4], eax
    pathGenerateUnorderedBody_00441609:
        INC edx
    pathGenerateUnorderedBody_0044160a:
        CMP edx, dword ptr [ebp - 0xb0]
    pathGenerateUnorderedBody_00441610:
        JGE pathGenerateUnorderedBody_0044161a
    pathGenerateUnorderedBody_00441612:
        MOV edi, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441618:
        JMP pathGenerateUnorderedBody_004415e2
    pathGenerateUnorderedBody_0044161a:
        MOV edi, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441620:
        PUSH offset pathCurveCompare
    pathGenerateUnorderedBody_00441625:
        MOV ecx, edi
    pathGenerateUnorderedBody_00441627:
        MOV edx, dword ptr [ebp - 0xa0]
    pathGenerateUnorderedBody_0044162d:
        PUSH 8
    pathGenerateUnorderedBody_0044162f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathSort
    pathGenerateUnorderedBody_00441634:
        MOV ecx, 1
    pathGenerateUnorderedBody_00441639:
        MOV edi, 1
    pathGenerateUnorderedBody_0044163e:
        MOV edx, dword ptr [ebp - 0xa0]
    pathGenerateUnorderedBody_00441644:
        CMP edx, 1
    pathGenerateUnorderedBody_00441647:
        JLE pathGenerateUnorderedBody_00441a0c
    pathGenerateUnorderedBody_0044164d:
        MOV esi, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441653:
        FLD dword ptr [esi + 4]
    pathGenerateUnorderedBody_00441656:
        FMUL dword ptr [pathRegistryLiteral_008f9d48]
    pathGenerateUnorderedBody_0044165c:
        FCOM dword ptr [esi + 0xc]
    pathGenerateUnorderedBody_0044165f:
        FNSTSW ax
    pathGenerateUnorderedBody_00441661:
        SAHF
    pathGenerateUnorderedBody_00441662:
        JBE pathGenerateUnorderedBody_008a7a96
    pathGenerateUnorderedBody_00441668:
        INC ecx
    pathGenerateUnorderedBody_00441669:
        INC edi
    pathGenerateUnorderedBody_0044166a:
        CMP edi, edx
    pathGenerateUnorderedBody_0044166c:
        JGE pathGenerateUnorderedBody_0044167c
    pathGenerateUnorderedBody_0044166e:
        FCOM dword ptr [esi + edi*8 + 4]
    pathGenerateUnorderedBody_00441672:
        FNSTSW ax
    pathGenerateUnorderedBody_00441674:
        SAHF
    pathGenerateUnorderedBody_00441675:
        JA pathGenerateUnorderedBody_00441668
    pathGenerateUnorderedBody_00441677:
        JMP pathGenerateUnorderedBody_004419ab
    pathGenerateUnorderedBody_0044167c:
        FSTP st(0)
    pathGenerateUnorderedBody_0044167e:
        PUSH edx
        MOV edx, dword ptr [pathRandomCell]
        IMUL eax, dword ptr [edx], 0x41c64e6d
        POP edx
    pathGenerateUnorderedBody_00441688:
        ADD eax, 0x3039
    pathGenerateUnorderedBody_0044168d:
        XOR edx, edx
    pathGenerateUnorderedBody_0044168f:
        PUSH edx
        MOV edx, dword ptr [pathRandomCell]
        MOV dword ptr [edx], eax
        POP edx
    pathGenerateUnorderedBody_00441694:
        SHR eax, 0x10
    pathGenerateUnorderedBody_00441697:
        AND eax, 0x7fff
    pathGenerateUnorderedBody_0044169c:
        IDIV ecx
    pathGenerateUnorderedBody_0044169e:
        MOV esi, dword ptr [esi + edx*8]
    pathGenerateUnorderedBody_004416a1:
        MOV ecx, dword ptr [ebp - 0xac]
    pathGenerateUnorderedBody_004416a7:
        LEA edx, [esi + esi]
    pathGenerateUnorderedBody_004416aa:
        ADD edx, edx
    pathGenerateUnorderedBody_004416ac:
        LEA edi, [ecx + edx]
    pathGenerateUnorderedBody_004416af:
        MOV dword ptr [ebp - 0x3c], edi
    pathGenerateUnorderedBody_004416b2:
        MOV eax, dword ptr [edi]
    pathGenerateUnorderedBody_004416b4:
        MOV dword ptr [ebp - 0x40], eax
    pathGenerateUnorderedBody_004416b7:
        MOV eax, dword ptr [ebp - 0xb0]
    pathGenerateUnorderedBody_004416bd:
        MOV edi, eax
    pathGenerateUnorderedBody_004416bf:
        SUB edi, esi
    pathGenerateUnorderedBody_004416c1:
        DEC edi
    pathGenerateUnorderedBody_004416c2:
        TEST edi, edi
    pathGenerateUnorderedBody_004416c4:
        JLE pathGenerateUnorderedBody_004416ec
    pathGenerateUnorderedBody_004416c6:
        LEA edx, [ecx + edx + 4]
    pathGenerateUnorderedBody_004416ca:
        LEA eax, [eax + eax - 2]
    pathGenerateUnorderedBody_004416ce:
        ADD eax, eax
    pathGenerateUnorderedBody_004416d0:
        NEG esi
    pathGenerateUnorderedBody_004416d2:
        ADD esi, esi
    pathGenerateUnorderedBody_004416d4:
        ADD esi, esi
    pathGenerateUnorderedBody_004416d6:
        ADD eax, esi
    pathGenerateUnorderedBody_004416d8:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathGenerateUnorderedBody_004416db:
        PUSH eax
    pathGenerateUnorderedBody_004416dc:
        PUSH edx
    pathGenerateUnorderedBody_004416dd:
        PUSH ecx
    pathGenerateUnorderedBody_004416de:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathMemoryCopy
    pathGenerateUnorderedBody_004416e3:
        ADD esp, 0xc
    pathGenerateUnorderedBody_004416e6:
        MOV eax, dword ptr [ebp - 0xb0]
    pathGenerateUnorderedBody_004416ec:
        DEC eax
    pathGenerateUnorderedBody_004416ed:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathGenerateUnorderedBody_004416f3:
        MOV dword ptr [ebp - 0xb0], eax
    pathGenerateUnorderedBody_004416f9:
        MOV eax, 0
    pathGenerateUnorderedBody_004416fe:
        MOV dword ptr [ebp - 0x7c], eax
    pathGenerateUnorderedBody_00441701:
        MOV dword ptr [ebp - 0x80], eax
    pathGenerateUnorderedBody_00441704:
        MOV dword ptr [ebp - 0x84], eax
    pathGenerateUnorderedBody_0044170a:
        MOV dword ptr [ebp - 0x78], edx
    pathGenerateUnorderedBody_0044170d:
        MOV dword ptr [ebp - 4], 2
    pathGenerateUnorderedBody_00441714:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathGenerateUnorderedBody_0044171a:
        MOV eax, 0
    pathGenerateUnorderedBody_0044171f:
        MOV dword ptr [ebp - 0x8c], eax
    pathGenerateUnorderedBody_00441725:
        MOV dword ptr [ebp - 0x90], eax
    pathGenerateUnorderedBody_0044172b:
        MOV dword ptr [ebp - 0x94], eax
    pathGenerateUnorderedBody_00441731:
        MOV dword ptr [ebp - 0x88], edx
    pathGenerateUnorderedBody_00441737:
        MOV dword ptr [ebp - 4], 3
    pathGenerateUnorderedBody_0044173e:
        MOV eax, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_00441741:
        MOV edx, dword ptr [ebp - 0x2c]
    pathGenerateUnorderedBody_00441744:
        MOV dword ptr [ebp - 0x70], eax
    pathGenerateUnorderedBody_00441747:
        CMP eax, edx
    pathGenerateUnorderedBody_00441749:
        JE pathGenerateUnorderedBody_004418ca
    pathGenerateUnorderedBody_0044174f:
        MOV edx, dword ptr [ebp - 0x30]
    pathGenerateUnorderedBody_00441752:
        MOV edx, dword ptr [edx + 8]
    pathGenerateUnorderedBody_00441755:
        LEA esi, [eax + eax]
    pathGenerateUnorderedBody_00441758:
        ADD esi, esi
    pathGenerateUnorderedBody_0044175a:
        SUB esi, eax
    pathGenerateUnorderedBody_0044175c:
        MOV ecx, dword ptr [edx + esi*8 + 0x10]
    pathGenerateUnorderedBody_00441760:
        LEA eax, [ecx + ecx]
    pathGenerateUnorderedBody_00441763:
        ADD eax, eax
    pathGenerateUnorderedBody_00441765:
        SUB eax, ecx
    pathGenerateUnorderedBody_00441767:
        MOV edi, dword ptr [edx + esi*8 + 0x14]
    pathGenerateUnorderedBody_0044176b:
        ADD edi, edi
    pathGenerateUnorderedBody_0044176d:
        ADD edi, edi
    pathGenerateUnorderedBody_0044176f:
        LEA ecx, [edi + edi]
    pathGenerateUnorderedBody_00441772:
        ADD ecx, edi
    pathGenerateUnorderedBody_00441774:
        MOV edx, dword ptr [edx + eax*8]
    pathGenerateUnorderedBody_00441777:
        MOV eax, dword ptr [edx + ecx + 8]
    pathGenerateUnorderedBody_0044177b:
        MOV ecx, dword ptr [ebp - 0x80]
    pathGenerateUnorderedBody_0044177e:
        MOV dword ptr [ebp - 0x74], eax
    pathGenerateUnorderedBody_00441781:
        LEA edx, [ecx + 1]
    pathGenerateUnorderedBody_00441784:
        MOV eax, dword ptr [ebp - 0x84]
    pathGenerateUnorderedBody_0044178a:
        CMP edx, eax
    pathGenerateUnorderedBody_0044178c:
        JG pathGenerateUnorderedBody_004417a3
    pathGenerateUnorderedBody_0044178e:
        ADD ecx, ecx
    pathGenerateUnorderedBody_00441790:
        ADD ecx, ecx
    pathGenerateUnorderedBody_00441792:
        ADD ecx, dword ptr [ebp - 0x7c]
    pathGenerateUnorderedBody_00441795:
        MOV eax, dword ptr [ebp - 0x74]
    pathGenerateUnorderedBody_00441798:
        MOV dword ptr [ecx], eax
    pathGenerateUnorderedBody_0044179a:
        MOV edx, dword ptr [ebp - 0x80]
    pathGenerateUnorderedBody_0044179d:
        INC edx
    pathGenerateUnorderedBody_0044179e:
        MOV dword ptr [ebp - 0x80], edx
    pathGenerateUnorderedBody_004417a1:
        JMP pathGenerateUnorderedBody_00441804
    pathGenerateUnorderedBody_004417a3:
        JLE pathGenerateUnorderedBody_004417bf
    pathGenerateUnorderedBody_004417a5:
        ADD ecx, 8
    pathGenerateUnorderedBody_004417a8:
        MOV eax, 0x80000001
    pathGenerateUnorderedBody_004417ad:
        IMUL ecx
    pathGenerateUnorderedBody_004417af:
        ADD edx, ecx
    pathGenerateUnorderedBody_004417b1:
        SAR edx, 2
    pathGenerateUnorderedBody_004417b4:
        SAR ecx, 0x1f
    pathGenerateUnorderedBody_004417b7:
        SUB edx, ecx
    pathGenerateUnorderedBody_004417b9:
        ADD edx, edx
    pathGenerateUnorderedBody_004417bb:
        ADD edx, edx
    pathGenerateUnorderedBody_004417bd:
        ADD edx, edx
    pathGenerateUnorderedBody_004417bf:
        MOV edi, dword ptr [ebp - 0x78]
    pathGenerateUnorderedBody_004417c2:
        ADD edx, edx
    pathGenerateUnorderedBody_004417c4:
        ADD edx, edx
    pathGenerateUnorderedBody_004417c6:
        MOV eax, dword ptr [edi]
    pathGenerateUnorderedBody_004417c8:
        MOV ecx, edi
    pathGenerateUnorderedBody_004417ca:
        PUSH edx
    pathGenerateUnorderedBody_004417cb:
        PUSH dword ptr [ebp - 0x7c]
    pathGenerateUnorderedBody_004417ce:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathGenerateUnorderedBody_004417d1:
        MOV esi, eax
    pathGenerateUnorderedBody_004417d3:
        MOV edx, dword ptr [edi]
    pathGenerateUnorderedBody_004417d5:
        MOV ecx, edi
    pathGenerateUnorderedBody_004417d7:
        PUSH esi
    pathGenerateUnorderedBody_004417d8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateUnorderedBody_004417db:
        TEST esi, esi
    pathGenerateUnorderedBody_004417dd:
        JE pathGenerateUnorderedBody_004419e5
    pathGenerateUnorderedBody_004417e3:
        SHR eax, 2
    pathGenerateUnorderedBody_004417e6:
        MOV edx, dword ptr [ebp - 0x80]
    pathGenerateUnorderedBody_004417e9:
        MOV dword ptr [ebp - 0x84], eax
    pathGenerateUnorderedBody_004417ef:
        MOV dword ptr [ebp - 0x7c], esi
    pathGenerateUnorderedBody_004417f2:
        ADD edx, edx
    pathGenerateUnorderedBody_004417f4:
        ADD edx, edx
    pathGenerateUnorderedBody_004417f6:
        ADD esi, edx
    pathGenerateUnorderedBody_004417f8:
        MOV edx, dword ptr [ebp - 0x74]
    pathGenerateUnorderedBody_004417fb:
        MOV dword ptr [esi], edx
    pathGenerateUnorderedBody_004417fd:
        MOV edx, dword ptr [ebp - 0x80]
    pathGenerateUnorderedBody_00441800:
        INC edx
    pathGenerateUnorderedBody_00441801:
        MOV dword ptr [ebp - 0x80], edx
    pathGenerateUnorderedBody_00441804:
        MOV ecx, dword ptr [ebp - 0x90]
    pathGenerateUnorderedBody_0044180a:
        LEA edx, [ecx + 1]
    pathGenerateUnorderedBody_0044180d:
        MOV eax, dword ptr [ebp - 0x94]
    pathGenerateUnorderedBody_00441813:
        CMP edx, eax
    pathGenerateUnorderedBody_00441815:
        JG pathGenerateUnorderedBody_00441835
    pathGenerateUnorderedBody_00441817:
        ADD ecx, ecx
    pathGenerateUnorderedBody_00441819:
        ADD ecx, ecx
    pathGenerateUnorderedBody_0044181b:
        ADD ecx, dword ptr [ebp - 0x8c]
    pathGenerateUnorderedBody_00441821:
        MOV eax, dword ptr [ebp - 0x70]
    pathGenerateUnorderedBody_00441824:
        MOV dword ptr [ecx], eax
    pathGenerateUnorderedBody_00441826:
        MOV edx, dword ptr [ebp - 0x90]
    pathGenerateUnorderedBody_0044182c:
        INC edx
    pathGenerateUnorderedBody_0044182d:
        MOV dword ptr [ebp - 0x90], edx
    pathGenerateUnorderedBody_00441833:
        JMP pathGenerateUnorderedBody_004418a8
    pathGenerateUnorderedBody_00441835:
        JLE pathGenerateUnorderedBody_00441851
    pathGenerateUnorderedBody_00441837:
        ADD ecx, 8
    pathGenerateUnorderedBody_0044183a:
        MOV eax, 0x80000001
    pathGenerateUnorderedBody_0044183f:
        IMUL ecx
    pathGenerateUnorderedBody_00441841:
        ADD edx, ecx
    pathGenerateUnorderedBody_00441843:
        SAR edx, 2
    pathGenerateUnorderedBody_00441846:
        SAR ecx, 0x1f
    pathGenerateUnorderedBody_00441849:
        SUB edx, ecx
    pathGenerateUnorderedBody_0044184b:
        ADD edx, edx
    pathGenerateUnorderedBody_0044184d:
        ADD edx, edx
    pathGenerateUnorderedBody_0044184f:
        ADD edx, edx
    pathGenerateUnorderedBody_00441851:
        MOV edi, dword ptr [ebp - 0x88]
    pathGenerateUnorderedBody_00441857:
        ADD edx, edx
    pathGenerateUnorderedBody_00441859:
        ADD edx, edx
    pathGenerateUnorderedBody_0044185b:
        MOV eax, dword ptr [edi]
    pathGenerateUnorderedBody_0044185d:
        MOV ecx, edi
    pathGenerateUnorderedBody_0044185f:
        PUSH edx
    pathGenerateUnorderedBody_00441860:
        PUSH dword ptr [ebp - 0x8c]
    pathGenerateUnorderedBody_00441866:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathGenerateUnorderedBody_00441869:
        MOV esi, eax
    pathGenerateUnorderedBody_0044186b:
        MOV edx, dword ptr [edi]
    pathGenerateUnorderedBody_0044186d:
        MOV ecx, edi
    pathGenerateUnorderedBody_0044186f:
        PUSH esi
    pathGenerateUnorderedBody_00441870:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateUnorderedBody_00441873:
        TEST esi, esi
    pathGenerateUnorderedBody_00441875:
        JE pathGenerateUnorderedBody_004419b2
    pathGenerateUnorderedBody_0044187b:
        SHR eax, 2
    pathGenerateUnorderedBody_0044187e:
        MOV edx, dword ptr [ebp - 0x90]
    pathGenerateUnorderedBody_00441884:
        MOV dword ptr [ebp - 0x94], eax
    pathGenerateUnorderedBody_0044188a:
        MOV dword ptr [ebp - 0x8c], esi
    pathGenerateUnorderedBody_00441890:
        ADD edx, edx
    pathGenerateUnorderedBody_00441892:
        ADD edx, edx
    pathGenerateUnorderedBody_00441894:
        ADD esi, edx
    pathGenerateUnorderedBody_00441896:
        MOV edx, dword ptr [ebp - 0x70]
    pathGenerateUnorderedBody_00441899:
        MOV dword ptr [esi], edx
    pathGenerateUnorderedBody_0044189b:
        MOV edx, dword ptr [ebp - 0x90]
    pathGenerateUnorderedBody_004418a1:
        INC edx
    pathGenerateUnorderedBody_004418a2:
        MOV dword ptr [ebp - 0x90], edx
    pathGenerateUnorderedBody_004418a8:
        MOV eax, dword ptr [ebp - 0x70]
    pathGenerateUnorderedBody_004418ab:
        MOV edx, dword ptr [ebp - 0x30]
    pathGenerateUnorderedBody_004418ae:
        MOV edx, dword ptr [edx + 8]
    pathGenerateUnorderedBody_004418b1:
        LEA ecx, [eax + eax]
    pathGenerateUnorderedBody_004418b4:
        ADD ecx, ecx
    pathGenerateUnorderedBody_004418b6:
        SUB ecx, eax
    pathGenerateUnorderedBody_004418b8:
        MOV eax, dword ptr [edx + ecx*8 + 0x10]
    pathGenerateUnorderedBody_004418bc:
        MOV esi, dword ptr [ebp - 0x2c]
    pathGenerateUnorderedBody_004418bf:
        CMP eax, esi
    pathGenerateUnorderedBody_004418c1:
        MOV dword ptr [ebp - 0x70], eax
    pathGenerateUnorderedBody_004418c4:
        JNE pathGenerateUnorderedBody_00441755
    pathGenerateUnorderedBody_004418ca:
        MOV esi, dword ptr [ebp - 0x80]
    pathGenerateUnorderedBody_004418cd:
        DEC esi
    pathGenerateUnorderedBody_004418ce:
        TEST esi, esi
    pathGenerateUnorderedBody_004418d0:
        JL pathGenerateUnorderedBody_00441913
    pathGenerateUnorderedBody_004418d2:
        MOV eax, dword ptr [ebp - 0x7c]
    pathGenerateUnorderedBody_004418d5:
        MOV edx, dword ptr [eax + esi*4]
    pathGenerateUnorderedBody_004418d8:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV ecx, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_004418de:
        MOV eax, dword ptr [ecx + 8]
    pathGenerateUnorderedBody_004418e1:
        MOV ecx, dword ptr [ecx + 0x30]
    pathGenerateUnorderedBody_004418e4:
        MOV edi, dword ptr [ebp - 0x8c]
    pathGenerateUnorderedBody_004418ea:
        MOV dword ptr [ebp - 0x18], eax
    pathGenerateUnorderedBody_004418ed:
        LEA eax, [edx + edx*8]
    pathGenerateUnorderedBody_004418f0:
        MOV eax, dword ptr [ecx + eax*8 + 0x44]
    pathGenerateUnorderedBody_004418f4:
        CMP eax, dword ptr [edi + esi*4]
    pathGenerateUnorderedBody_004418f7:
        MOV eax, 0
    pathGenerateUnorderedBody_004418fc:
        MOV ecx, dword ptr [ebp - 0x38]
    pathGenerateUnorderedBody_004418ff:
        SETNE al
    pathGenerateUnorderedBody_00441902:
        PUSH eax
    pathGenerateUnorderedBody_00441903:
        MOV eax, dword ptr [ebp - 0x18]
    pathGenerateUnorderedBody_00441906:
        PUSH dword ptr [eax + edx*4]
    pathGenerateUnorderedBody_00441909:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathAppendPiece
    pathGenerateUnorderedBody_0044190e:
        DEC esi
    pathGenerateUnorderedBody_0044190f:
        TEST esi, esi
    pathGenerateUnorderedBody_00441911:
        JGE pathGenerateUnorderedBody_004418d2
    pathGenerateUnorderedBody_00441913:
        MOV eax, dword ptr [ebp - 0x40]
    pathGenerateUnorderedBody_00441916:
        MOV dword ptr [ebp - 0x2c], eax
    pathGenerateUnorderedBody_00441919:
        MOV dword ptr [ebp - 4], 2
    pathGenerateUnorderedBody_00441920:
        MOV eax, dword ptr [ebp - 0x8c]
    pathGenerateUnorderedBody_00441926:
        TEST eax, eax
    pathGenerateUnorderedBody_00441928:
        JE pathGenerateUnorderedBody_00441936
    pathGenerateUnorderedBody_0044192a:
        MOV ecx, dword ptr [ebp - 0x88]
    pathGenerateUnorderedBody_00441930:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_00441932:
        PUSH eax
    pathGenerateUnorderedBody_00441933:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathGenerateUnorderedBody_00441936:
        MOV dword ptr [ebp - 4], 1
    pathGenerateUnorderedBody_0044193d:
        MOV eax, dword ptr [ebp - 0x7c]
    pathGenerateUnorderedBody_00441940:
        TEST eax, eax
    pathGenerateUnorderedBody_00441942:
        JE pathGenerateUnorderedBody_0044194d
    pathGenerateUnorderedBody_00441944:
        MOV ecx, dword ptr [ebp - 0x78]
    pathGenerateUnorderedBody_00441947:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_00441949:
        PUSH eax
    pathGenerateUnorderedBody_0044194a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathGenerateUnorderedBody_0044194d:
        MOV dword ptr [ebp - 4], 0
    pathGenerateUnorderedBody_00441954:
        MOV eax, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_0044195a:
        TEST eax, eax
    pathGenerateUnorderedBody_0044195c:
        JE pathGenerateUnorderedBody_0044196a
    pathGenerateUnorderedBody_0044195e:
        MOV ecx, dword ptr [ebp - 0x98]
    pathGenerateUnorderedBody_00441964:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_00441966:
        PUSH eax
    pathGenerateUnorderedBody_00441967:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathGenerateUnorderedBody_0044196a:
        CMP dword ptr [ebp - 0xb0], 0
    pathGenerateUnorderedBody_00441971:
        JNE pathGenerateUnorderedBody_004413d9
    pathGenerateUnorderedBody_00441977:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathGenerateUnorderedBody_0044197e:
        MOV eax, dword ptr [ebp - 0xac]
    pathGenerateUnorderedBody_00441984:
        TEST eax, eax
    pathGenerateUnorderedBody_00441986:
        JE pathGenerateUnorderedBody_00441994
    pathGenerateUnorderedBody_00441988:
        MOV ecx, dword ptr [ebp - 0xa8]
    pathGenerateUnorderedBody_0044198e:
        MOV edx, dword ptr [ecx]
    pathGenerateUnorderedBody_00441990:
        PUSH eax
    pathGenerateUnorderedBody_00441991:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathGenerateUnorderedBody_00441994:
        MOV edi, dword ptr [ebp - 0x48]
    pathGenerateUnorderedBody_00441997:
        MOV esi, dword ptr [ebp - 0x44]
    pathGenerateUnorderedBody_0044199a:
    pathGenerateUnorderedBody_0044199d:
    pathGenerateUnorderedBody_004419a4:
        MOV esp, ebp
    pathGenerateUnorderedBody_004419a6:
        POP ebp
    pathGenerateUnorderedBody_004419a7:
        MOV esp, ebx
    pathGenerateUnorderedBody_004419a9:
        POP ebx
    pathGenerateUnorderedBody_004419aa:
        RET 4
    pathGenerateUnorderedBody_004419ab:
        FSTP st(0)
    pathGenerateUnorderedBody_004419ad:
        JMP pathGenerateUnorderedBody_0044167e
    pathGenerateUnorderedBody_004419b2:
        LEA esi, [ebp - 0x90]
    pathGenerateUnorderedBody_004419b8:
        LEA eax, [ebp - 0x70]
    pathGenerateUnorderedBody_004419bb:
        LEA ecx, [ebp - 0x8c]
    pathGenerateUnorderedBody_004419c1:
        PUSH 8
    pathGenerateUnorderedBody_004419c3:
        LEA edx, [ebp - 0x94]
    pathGenerateUnorderedBody_004419c9:
        PUSH eax
    pathGenerateUnorderedBody_004419ca:
        PUSH 4
    pathGenerateUnorderedBody_004419cc:
        PUSH 1
    pathGenerateUnorderedBody_004419ce:
        PUSH dword ptr [ebp - 0x90]
    pathGenerateUnorderedBody_004419d4:
        PUSH dword ptr [ebp - 0x88]
    pathGenerateUnorderedBody_004419da:
        PUSH esi
    pathGenerateUnorderedBody_004419db:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathGenerateUnorderedBody_004419e0:
        JMP pathGenerateUnorderedBody_004418a8
    pathGenerateUnorderedBody_004419e5:
        LEA esi, [ebp - 0x80]
    pathGenerateUnorderedBody_004419e8:
        LEA eax, [ebp - 0x74]
    pathGenerateUnorderedBody_004419eb:
        LEA ecx, [ebp - 0x7c]
    pathGenerateUnorderedBody_004419ee:
        PUSH 8
    pathGenerateUnorderedBody_004419f0:
        LEA edx, [ebp - 0x84]
    pathGenerateUnorderedBody_004419f6:
        PUSH eax
    pathGenerateUnorderedBody_004419f7:
        PUSH 4
    pathGenerateUnorderedBody_004419f9:
        PUSH 1
    pathGenerateUnorderedBody_004419fb:
        PUSH dword ptr [ebp - 0x80]
    pathGenerateUnorderedBody_004419fe:
        PUSH dword ptr [ebp - 0x78]
    pathGenerateUnorderedBody_00441a01:
        PUSH esi
    pathGenerateUnorderedBody_00441a02:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 244]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathGenerateUnorderedBody_00441a07:
        JMP pathGenerateUnorderedBody_00441804
    pathGenerateUnorderedBody_00441a0c:
        MOV esi, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441a12:
        JMP pathGenerateUnorderedBody_0044167e
    pathGenerateUnorderedBody_00441a17:
        MOV esi, dword ptr [ebp - 0xb0]
    pathGenerateUnorderedBody_00441a1d:
        MOV edi, dword ptr [ebp - 0x9c]
    pathGenerateUnorderedBody_00441a23:
        JMP pathGenerateUnorderedBody_004415dc
    pathGenerateUnorderedBody_00441a28:
        XOR eax, eax
    pathGenerateUnorderedBody_00441a2a:
        MOV dword ptr [ebp - 0x24], eax
    pathGenerateUnorderedBody_00441a2d:
        JMP pathGenerateUnorderedBody_004413f0
    pathGenerateUnorderedBody_00441a32:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateUnorderedBody_00441a37:
        LEA edx, [eax + 0x10]
    pathGenerateUnorderedBody_00441a3a:
        MOV dword ptr [ebp - 0x3c], eax
    pathGenerateUnorderedBody_00441a3d:
        MOV dword ptr [ebp - 0x40], edx
    pathGenerateUnorderedBody_00441a40:
        JMP pathGenerateUnorderedBody_004412f7
    pathGenerateUnorderedBody_00441a45:
        FSTP st(2)
    pathGenerateUnorderedBody_00441a47:
        FSTP st(2)
    pathGenerateUnorderedBody_00441a49:
        FSTP st(1)
    pathGenerateUnorderedBody_00441a4b:
        FSTP st(0)
    pathGenerateUnorderedBody_00441a4d:
        JMP pathGenerateUnorderedBody_0044120a
    pathGenerateUnorderedBody_008a7a68:
        FSTP st(2)
    pathGenerateUnorderedBody_008a7a6a:
        FSTP st(2)
    pathGenerateUnorderedBody_008a7a6c:
        FSTP st(1)
    pathGenerateUnorderedBody_008a7a6e:
        FSTP st(0)
    pathGenerateUnorderedBody_008a7a70:
        JMP pathGenerateUnorderedBody_0044120a
    pathGenerateUnorderedBody_008a7a75:
        FSTP st(2)
    pathGenerateUnorderedBody_008a7a77:
        FSTP st(0)
    pathGenerateUnorderedBody_008a7a79:
        FSTP st(1)
    pathGenerateUnorderedBody_008a7a7b:
        FSTP st(0)
    pathGenerateUnorderedBody_008a7a7d:
        JMP pathGenerateUnorderedBody_0044120a
    pathGenerateUnorderedBody_008a7a82:
        FSTP st(1)
    pathGenerateUnorderedBody_008a7a84:
        FSTP st(1)
    pathGenerateUnorderedBody_008a7a86:
        FSTP st(1)
    pathGenerateUnorderedBody_008a7a88:
        FSTP st(0)
    pathGenerateUnorderedBody_008a7a8a:
        JMP pathGenerateUnorderedBody_004413ae
    pathGenerateUnorderedBody_008a7a8f:
        FSTP st(0)
    pathGenerateUnorderedBody_008a7a91:
        JMP pathGenerateUnorderedBody_004414a8
    pathGenerateUnorderedBody_008a7a96:
        FSTP st(0)
    pathGenerateUnorderedBody_008a7a98:
        JMP pathGenerateUnorderedBody_0044167e
    }
}
__declspec(naked) void __fastcall pathGenerateResourcesBody(std::int32_t, PathKernelLifetime*) { //00441a54
    __asm {
    pathGenerateResourcesBody_00441a54:
        PUSH ebp
    pathGenerateResourcesBody_00441a55:
        MOV ebp, esp
    pathGenerateResourcesBody_00441a57:
    pathGenerateResourcesBody_00441a59:
    pathGenerateResourcesBody_00441a5e:
    pathGenerateResourcesBody_00441a64:
    pathGenerateResourcesBody_00441a65:
    pathGenerateResourcesBody_00441a6c:
        SUB esp, 108
        MOV dword ptr [ebp - 4], 0xffffffff
        MOV dword ptr [ebp - 108], edx
    pathGenerateResourcesBody_00441a6f:
        MOV dword ptr [ebp - 0x10], esp
    pathGenerateResourcesBody_00441a72:
        MOV dword ptr [ebp - 0x40], ebx
    pathGenerateResourcesBody_00441a75:
        MOV dword ptr [ebp - 0x48], edi
    pathGenerateResourcesBody_00441a78:
        MOV dword ptr [ebp - 0x44], esi
    pathGenerateResourcesBody_00441a7b:
        MOV dword ptr [ebp - 0x38], ecx
    pathGenerateResourcesBody_00441a7e:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathGenerateResourcesBody_00441a84:
        MOV eax, 0
    pathGenerateResourcesBody_00441a89:
        MOV dword ptr [ebp - 0x60], eax
    pathGenerateResourcesBody_00441a8c:
        MOV dword ptr [ebp - 0x64], eax
    pathGenerateResourcesBody_00441a8f:
        MOV dword ptr [ebp - 0x68], eax
    pathGenerateResourcesBody_00441a92:
        MOV dword ptr [ebp - 0x5c], edx
    pathGenerateResourcesBody_00441a95:
        MOV dword ptr [ebp - 4], 0
    pathGenerateResourcesBody_00441a9c:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateResourcesBody_00441aa2:
        ADD esi, 0x68
    pathGenerateResourcesBody_00441aa5:
        MOV ebx, dword ptr [esi + 4]
    pathGenerateResourcesBody_00441aa8:
        CMP ebx, dword ptr [ebp - 0x68]
    pathGenerateResourcesBody_00441aab:
        JG pathGenerateResourcesBody_00441ab2
    pathGenerateResourcesBody_00441aad:
        MOV dword ptr [ebp - 0x64], ebx
    pathGenerateResourcesBody_00441ab0:
        JMP pathGenerateResourcesBody_00441afd
    pathGenerateResourcesBody_00441ab2:
        MOV edi, dword ptr [ebp - 0x5c]
    pathGenerateResourcesBody_00441ab5:
        LEA eax, [ebx + ebx]
    pathGenerateResourcesBody_00441ab8:
        ADD eax, eax
    pathGenerateResourcesBody_00441aba:
        SUB eax, ebx
    pathGenerateResourcesBody_00441abc:
        ADD eax, eax
    pathGenerateResourcesBody_00441abe:
        ADD eax, eax
    pathGenerateResourcesBody_00441ac0:
        ADD eax, eax
    pathGenerateResourcesBody_00441ac2:
        MOV edx, dword ptr [edi]
    pathGenerateResourcesBody_00441ac4:
        MOV ecx, edi
    pathGenerateResourcesBody_00441ac6:
        PUSH eax
    pathGenerateResourcesBody_00441ac7:
        PUSH dword ptr [ebp - 0x60]
    pathGenerateResourcesBody_00441aca:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathGenerateResourcesBody_00441acd:
        MOV esi, eax
    pathGenerateResourcesBody_00441acf:
        MOV edx, dword ptr [edi]
    pathGenerateResourcesBody_00441ad1:
        MOV ecx, edi
    pathGenerateResourcesBody_00441ad3:
        PUSH esi
    pathGenerateResourcesBody_00441ad4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateResourcesBody_00441ad7:
        MOV edx, eax
    pathGenerateResourcesBody_00441ad9:
        TEST esi, esi
    pathGenerateResourcesBody_00441adb:
        JE pathGenerateResourcesBody_00441e72
    pathGenerateResourcesBody_00441ae1:
        MOV dword ptr [ebp - 0x64], ebx
    pathGenerateResourcesBody_00441ae4:
        MOV eax, 0xaaaaaaab
    pathGenerateResourcesBody_00441ae9:
        MUL edx
    pathGenerateResourcesBody_00441aeb:
        SHR edx, 4
    pathGenerateResourcesBody_00441aee:
        MOV dword ptr [ebp - 0x68], edx
    pathGenerateResourcesBody_00441af1:
        MOV dword ptr [ebp - 0x60], esi
    pathGenerateResourcesBody_00441af4:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateResourcesBody_00441afa:
        ADD esi, 0x68
    pathGenerateResourcesBody_00441afd:
        TEST ebx, ebx
    pathGenerateResourcesBody_00441aff:
        JLE pathGenerateResourcesBody_00441e6b
    pathGenerateResourcesBody_00441b05:
        MOV edx, dword ptr [ebp - 0x60]
    pathGenerateResourcesBody_00441b08:
        LEA eax, [ebx + ebx]
    pathGenerateResourcesBody_00441b0b:
        ADD eax, eax
    pathGenerateResourcesBody_00441b0d:
        SUB eax, ebx
    pathGenerateResourcesBody_00441b0f:
        ADD eax, eax
    pathGenerateResourcesBody_00441b11:
        ADD eax, eax
    pathGenerateResourcesBody_00441b13:
        ADD eax, eax
    pathGenerateResourcesBody_00441b15:
        PUSH eax
    pathGenerateResourcesBody_00441b16:
        PUSH 0
    pathGenerateResourcesBody_00441b18:
        PUSH edx
    pathGenerateResourcesBody_00441b19:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathMemSet
    pathGenerateResourcesBody_00441b1e:
        ADD esp, 0xc
    pathGenerateResourcesBody_00441b21:
        XOR edx, edx
    pathGenerateResourcesBody_00441b23:
        XOR ecx, ecx
    pathGenerateResourcesBody_00441b25:
        MOV eax, dword ptr [esi + 4]
    pathGenerateResourcesBody_00441b28:
        TEST eax, eax
    pathGenerateResourcesBody_00441b2a:
        JLE pathGenerateResourcesBody_00441b46
    pathGenerateResourcesBody_00441b2c:
        MOV edi, dword ptr [esi + 8]
    pathGenerateResourcesBody_00441b2f:
        LEA ebx, [ecx + ecx]
    pathGenerateResourcesBody_00441b32:
        ADD ebx, ebx
    pathGenerateResourcesBody_00441b34:
        LEA esi, [ebx + ebx]
    pathGenerateResourcesBody_00441b37:
        ADD esi, esi
    pathGenerateResourcesBody_00441b39:
        ADD esi, esi
    pathGenerateResourcesBody_00441b3b:
        SUB esi, ebx
    pathGenerateResourcesBody_00441b3d:
        ADD edx, dword ptr [esi + edi + 4]
    pathGenerateResourcesBody_00441b41:
        INC ecx
    pathGenerateResourcesBody_00441b42:
        CMP ecx, eax
    pathGenerateResourcesBody_00441b44:
        JL pathGenerateResourcesBody_00441b2f
    pathGenerateResourcesBody_00441b46:
        ADD edx, edx
    pathGenerateResourcesBody_00441b48:
        ADD edx, edx
    pathGenerateResourcesBody_00441b4a:
        LEA eax, [edx + edx]
    pathGenerateResourcesBody_00441b4d:
        ADD eax, edx
    pathGenerateResourcesBody_00441b4f:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathGenerateResourcesBody_00441b55:
        MOV edx, dword ptr [ecx]
    pathGenerateResourcesBody_00441b57:
        PUSH eax
    pathGenerateResourcesBody_00441b58:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x10]
    pathGenerateResourcesBody_00441b5b:
        MOV dword ptr [ebp - 0x3c], eax
    pathGenerateResourcesBody_00441b5e:
        XOR eax, eax
    pathGenerateResourcesBody_00441b60:
        XOR edx, edx
    pathGenerateResourcesBody_00441b62:
        MOV dword ptr [ebp - 0x34], eax
    pathGenerateResourcesBody_00441b65:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateResourcesBody_00441b6a:
        LEA ebx, [eax + 0x68]
    pathGenerateResourcesBody_00441b6d:
        MOV dword ptr [ebp - 0x28], edx
    pathGenerateResourcesBody_00441b70:
        CMP dword ptr [ebx + 4], 0
    pathGenerateResourcesBody_00441b74:
        JLE pathGenerateResourcesBody_00441c50
    pathGenerateResourcesBody_00441b7a:
        MOV dword ptr [ebp - 0x14], eax
    pathGenerateResourcesBody_00441b7d:
        MOV edi, dword ptr [ebp - 0x28]
    pathGenerateResourcesBody_00441b80:
        LEA edx, [edi + edi]
    pathGenerateResourcesBody_00441b83:
        MOV dword ptr [ebp - 0x18], ebx
    pathGenerateResourcesBody_00441b86:
        ADD edx, edx
    pathGenerateResourcesBody_00441b88:
        SUB edx, edi
    pathGenerateResourcesBody_00441b8a:
        MOV dword ptr [ebp - 0x20], edx
    pathGenerateResourcesBody_00441b8d:
        MOV ecx, dword ptr [ebp - 0x60]
    pathGenerateResourcesBody_00441b90:
        LEA esi, [edi + edi]
    pathGenerateResourcesBody_00441b93:
        MOV dword ptr [ebp - 0x24], ecx
    pathGenerateResourcesBody_00441b96:
        ADD esi, esi
    pathGenerateResourcesBody_00441b98:
        LEA eax, [esi + esi]
    pathGenerateResourcesBody_00441b9b:
        ADD eax, eax
    pathGenerateResourcesBody_00441b9d:
        ADD eax, eax
    pathGenerateResourcesBody_00441b9f:
        SUB eax, esi
    pathGenerateResourcesBody_00441ba1:
        MOV dword ptr [ebp - 0x2c], eax
    pathGenerateResourcesBody_00441ba4:
        MOV ebx, dword ptr [ebx + 8]
    pathGenerateResourcesBody_00441ba7:
        MOV eax, dword ptr [eax + ebx + 4]
    pathGenerateResourcesBody_00441bab:
        MOV dword ptr [ebp - 0x30], ebx
    pathGenerateResourcesBody_00441bae:
        MOV esi, dword ptr [ebp - 0x34]
    pathGenerateResourcesBody_00441bb1:
        LEA ebx, [esi + esi]
    pathGenerateResourcesBody_00441bb4:
        MOV dword ptr [ecx + edx*8 + 4], eax
    pathGenerateResourcesBody_00441bb8:
        ADD ebx, ebx
    pathGenerateResourcesBody_00441bba:
        LEA edi, [ebx + ebx]
    pathGenerateResourcesBody_00441bbd:
        ADD edi, ebx
    pathGenerateResourcesBody_00441bbf:
        ADD esi, eax
    pathGenerateResourcesBody_00441bc1:
        MOV ebx, dword ptr [ebp - 0x18]
    pathGenerateResourcesBody_00441bc4:
        ADD edi, dword ptr [ebp - 0x3c]
    pathGenerateResourcesBody_00441bc7:
        TEST eax, eax
    pathGenerateResourcesBody_00441bc9:
        MOV eax, dword ptr [ebp - 0x14]
    pathGenerateResourcesBody_00441bcc:
        MOV dword ptr [ecx + edx*8], edi
    pathGenerateResourcesBody_00441bcf:
        MOV dword ptr [ebp - 0x34], esi
    pathGenerateResourcesBody_00441bd2:
        MOV esi, 0
    pathGenerateResourcesBody_00441bd7:
        JLE pathGenerateResourcesBody_00441c40
    pathGenerateResourcesBody_00441bd9:
        LEA ebx, [esi + esi]
    pathGenerateResourcesBody_00441bdc:
        ADD ebx, ebx
    pathGenerateResourcesBody_00441bde:
        LEA edx, [ebx + ebx]
    pathGenerateResourcesBody_00441be1:
        ADD edx, ebx
    pathGenerateResourcesBody_00441be3:
        ADD edi, edx
    pathGenerateResourcesBody_00441be5:
        MOV ecx, dword ptr [ebp - 0x30]
    pathGenerateResourcesBody_00441be8:
        MOV edx, dword ptr [ebp - 0x2c]
    pathGenerateResourcesBody_00441beb:
        MOV edx, dword ptr [edx + ecx + 8]
    pathGenerateResourcesBody_00441bef:
        MOV ebx, dword ptr [edx + esi*4]
    pathGenerateResourcesBody_00441bf2:
        MOV eax, dword ptr [eax + 8]
    pathGenerateResourcesBody_00441bf5:
        MOV ecx, dword ptr [eax + ebx*4]
    pathGenerateResourcesBody_00441bf8:
        MOV eax, dword ptr [ecx]
    pathGenerateResourcesBody_00441bfa:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathGenerateResourcesBody_00441bfd:
        FSTP dword ptr [edi]
    pathGenerateResourcesBody_00441bff:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV eax, dword ptr [edx]
        POP edx
    pathGenerateResourcesBody_00441c04:
        MOV edx, dword ptr [eax + 0x30]
    pathGenerateResourcesBody_00441c07:
        MOV dword ptr [ebp - 0x18], edx
    pathGenerateResourcesBody_00441c0a:
        LEA ecx, [ebx + ebx*8]
    pathGenerateResourcesBody_00441c0d:
        MOV dword ptr [ebp - 0x1c], ecx
    pathGenerateResourcesBody_00441c10:
        MOV ecx, dword ptr [edx + ecx*8 + 0x40]
    pathGenerateResourcesBody_00441c14:
        MOV edx, dword ptr [ebp - 0x28]
    pathGenerateResourcesBody_00441c17:
        CMP ecx, edx
    pathGenerateResourcesBody_00441c19:
        JNE pathGenerateResourcesBody_00441c25
    pathGenerateResourcesBody_00441c1b:
        MOV ecx, dword ptr [ebp - 0x1c]
    pathGenerateResourcesBody_00441c1e:
        MOV edx, dword ptr [ebp - 0x18]
    pathGenerateResourcesBody_00441c21:
        MOV ecx, dword ptr [edx + ecx*8 + 0x44]
    pathGenerateResourcesBody_00441c25:
        MOV dword ptr [edi + 4], ecx
    pathGenerateResourcesBody_00441c28:
        INC esi
    pathGenerateResourcesBody_00441c29:
        MOV edx, dword ptr [ebp - 0x24]
    pathGenerateResourcesBody_00441c2c:
        MOV dword ptr [edi + 8], ebx
    pathGenerateResourcesBody_00441c2f:
        MOV ecx, dword ptr [ebp - 0x20]
    pathGenerateResourcesBody_00441c32:
        CMP esi, dword ptr [edx + ecx*8 + 4]
    pathGenerateResourcesBody_00441c36:
        JGE pathGenerateResourcesBody_00441c3d
    pathGenerateResourcesBody_00441c38:
        MOV edi, dword ptr [edx + ecx*8]
    pathGenerateResourcesBody_00441c3b:
        JMP pathGenerateResourcesBody_00441bd9
    pathGenerateResourcesBody_00441c3d:
        LEA ebx, [eax + 0x68]
    pathGenerateResourcesBody_00441c40:
        MOV edx, dword ptr [ebp - 0x28]
    pathGenerateResourcesBody_00441c43:
        INC edx
    pathGenerateResourcesBody_00441c44:
        CMP edx, dword ptr [ebx + 4]
    pathGenerateResourcesBody_00441c47:
        MOV dword ptr [ebp - 0x28], edx
    pathGenerateResourcesBody_00441c4a:
        JL pathGenerateResourcesBody_00441b7a
    pathGenerateResourcesBody_00441c50:
        MOVZX eax, byte ptr [eax + 0x20]
    pathGenerateResourcesBody_00441c54:
        TEST eax, eax
    pathGenerateResourcesBody_00441c56:
        JE pathGenerateResourcesBody_00441c60
    pathGenerateResourcesBody_00441c58:
        MOV eax, 1
    pathGenerateResourcesBody_00441c5d:
        MOV dword ptr [ebp - 0x38], eax
    pathGenerateResourcesBody_00441c60:
        XOR eax, eax
    pathGenerateResourcesBody_00441c62:
        MOV edx, dword ptr [ebp - 0x38]
    pathGenerateResourcesBody_00441c65:
        TEST edx, edx
    pathGenerateResourcesBody_00441c67:
        MOV dword ptr [ebp - 0x30], eax
    pathGenerateResourcesBody_00441c6a:
        JLE pathGenerateResourcesBody_00441e15
    pathGenerateResourcesBody_00441c70:
        MOV dword ptr [ebp - 0x50], 0
    pathGenerateResourcesBody_00441c77:
        MOV ecx, dword ptr [pathTemporaryAllocator]
    pathGenerateResourcesBody_00441c7d:
        MOV eax, dword ptr [ecx]
    pathGenerateResourcesBody_00441c7f:
        PUSH 0x28
    pathGenerateResourcesBody_00441c81:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x10]
    pathGenerateResourcesBody_00441c84:
        MOV dword ptr [ebp - 0x58], eax
    pathGenerateResourcesBody_00441c87:
        MOV dword ptr [ebp - 0x54], 0
    pathGenerateResourcesBody_00441c8e:
        MOV dword ptr [ebp - 4], 1
    pathGenerateResourcesBody_00441c95:
        TEST eax, eax
    pathGenerateResourcesBody_00441c97:
        JE pathGenerateResourcesBody_00441ccd
    pathGenerateResourcesBody_00441c99:
        MOV dword ptr [ebp - 0x54], 1
    pathGenerateResourcesBody_00441ca0:
        MOV edx, dword ptr [pathScoreAllocator]
    pathGenerateResourcesBody_00441ca6:
        XOR ebx, ebx
    pathGenerateResourcesBody_00441ca8:
        MOV dword ptr [eax + 8], ebx
    pathGenerateResourcesBody_00441cab:
        MOV dword ptr [eax + 4], ebx
    pathGenerateResourcesBody_00441cae:
        MOV dword ptr [eax], ebx
    pathGenerateResourcesBody_00441cb0:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathGenerateResourcesBody_00441cb6:
        MOV dword ptr [eax + 0xc], edx
    pathGenerateResourcesBody_00441cb9:
        MOV dword ptr [eax + 0x18], ebx
    pathGenerateResourcesBody_00441cbc:
        MOV dword ptr [eax + 0x14], ebx
    pathGenerateResourcesBody_00441cbf:
        MOV dword ptr [eax + 0x10], ebx
    pathGenerateResourcesBody_00441cc2:
        MOV dword ptr [eax + 0x1c], ecx
    pathGenerateResourcesBody_00441cc5:
        MOV dword ptr [eax + 0x24], ebx
    pathGenerateResourcesBody_00441cc8:
        MOV dword ptr [ebp - 0x50], ebx
    pathGenerateResourcesBody_00441ccb:
        JMP pathGenerateResourcesBody_00441ccf
    pathGenerateResourcesBody_00441ccd:
        XOR eax, eax
    pathGenerateResourcesBody_00441ccf:
        MOV dword ptr [ebp - 4], 0
    pathGenerateResourcesBody_00441cd6:
        MOV dword ptr [ebp - 0x4c], eax
    pathGenerateResourcesBody_00441cd9:
        PUSH eax
        MOV eax, dword ptr [pathRegistryCell]
        MOV edx, dword ptr [eax]
        POP eax
    pathGenerateResourcesBody_00441cdf:
        MOVZX ecx, byte ptr [edx + 0x20]
    pathGenerateResourcesBody_00441ce3:
        TEST ecx, ecx
    pathGenerateResourcesBody_00441ce5:
        JE pathGenerateResourcesBody_00441cf3
    pathGenerateResourcesBody_00441ce7:
        MOV ecx, eax
    pathGenerateResourcesBody_00441ce9:
        LEA edx, [ebp - 0x68]
    pathGenerateResourcesBody_00441cec:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathGenerateOrdered
    pathGenerateResourcesBody_00441cf1:
        JMP pathGenerateResourcesBody_00441cfd
    pathGenerateResourcesBody_00441cf3:
        MOV ecx, eax
    pathGenerateResourcesBody_00441cf5:
        LEA edx, [ebp - 0x68]
    pathGenerateResourcesBody_00441cf8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathGenerateUnordered
    pathGenerateResourcesBody_00441cfd:
        MOV ebx, dword ptr [ebp - 0x4c]
    pathGenerateResourcesBody_00441d00:
        MOV edi, dword ptr [ebx + 4]
    pathGenerateResourcesBody_00441d03:
        CMP edi, dword ptr [ebx + 0x10]
    pathGenerateResourcesBody_00441d06:
        JG pathGenerateResourcesBody_00441d0d
    pathGenerateResourcesBody_00441d08:
        MOV dword ptr [ebx + 0x14], edi
    pathGenerateResourcesBody_00441d0b:
        JMP pathGenerateResourcesBody_00441d3c
    pathGenerateResourcesBody_00441d0d:
        MOV ecx, dword ptr [ebx + 0x1c]
    pathGenerateResourcesBody_00441d10:
        LEA eax, [edi + edi]
    pathGenerateResourcesBody_00441d13:
        ADD eax, eax
    pathGenerateResourcesBody_00441d15:
        MOV dword ptr [ebp - 0x34], ecx
    pathGenerateResourcesBody_00441d18:
        MOV edx, dword ptr [ecx]
    pathGenerateResourcesBody_00441d1a:
        PUSH eax
    pathGenerateResourcesBody_00441d1b:
        PUSH dword ptr [ebx + 0x18]
    pathGenerateResourcesBody_00441d1e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathGenerateResourcesBody_00441d21:
        MOV esi, eax
    pathGenerateResourcesBody_00441d23:
        MOV ecx, dword ptr [ebp - 0x34]
    pathGenerateResourcesBody_00441d26:
        MOV edx, dword ptr [ecx]
    pathGenerateResourcesBody_00441d28:
        PUSH esi
    pathGenerateResourcesBody_00441d29:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateResourcesBody_00441d2c:
        TEST esi, esi
    pathGenerateResourcesBody_00441d2e:
        JE pathGenerateResourcesBody_00441d3c
    pathGenerateResourcesBody_00441d30:
        MOV dword ptr [ebx + 0x14], edi
    pathGenerateResourcesBody_00441d33:
        SHR eax, 2
    pathGenerateResourcesBody_00441d36:
        MOV dword ptr [ebx + 0x10], eax
    pathGenerateResourcesBody_00441d39:
        MOV dword ptr [ebx + 0x18], esi
    pathGenerateResourcesBody_00441d3c:
        FLD dword ptr [pathRegistryLiteral_008f9d4c]
    pathGenerateResourcesBody_00441d42:
        XOR esi, esi
    pathGenerateResourcesBody_00441d44:
        CMP dword ptr [ebx + 0x14], 0
    pathGenerateResourcesBody_00441d48:
        MOV dword ptr [ebx + 0x20], 0
    pathGenerateResourcesBody_00441d4f:
        JLE pathGenerateResourcesBody_008a7ad9
    pathGenerateResourcesBody_00441d55:
        MOV eax, dword ptr [ebx + 0x18]
    pathGenerateResourcesBody_00441d58:
        FSTP dword ptr [eax + esi*4]
    pathGenerateResourcesBody_00441d5b:
        MOV edx, dword ptr [ebx + 8]
    pathGenerateResourcesBody_00441d5e:
        MOV ecx, dword ptr [edx + esi*4]
    pathGenerateResourcesBody_00441d61:
        MOV edi, dword ptr [ecx]
    pathGenerateResourcesBody_00441d63:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 4]
    pathGenerateResourcesBody_00441d66:
        FLD dword ptr [ebx + 0x20]
    pathGenerateResourcesBody_00441d69:
        FADDP st(1), st(0)
    pathGenerateResourcesBody_00441d6b:
        INC esi
    pathGenerateResourcesBody_00441d6c:
        FST dword ptr [ebx + 0x20]
    pathGenerateResourcesBody_00441d6f:
        CMP esi, dword ptr [ebx + 0x14]
    pathGenerateResourcesBody_00441d72:
        JL pathGenerateResourcesBody_00441d55
    pathGenerateResourcesBody_00441d74:
        FSTP st(0)
    pathGenerateResourcesBody_00441d76:
        MOV eax, dword ptr [ebp - 0x4c]
    pathGenerateResourcesBody_00441d79:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateResourcesBody_00441d7f:
        LEA ebx, [esi + 0x38]
    pathGenerateResourcesBody_00441d82:
        INC dword ptr [eax + 0x24]
    pathGenerateResourcesBody_00441d85:
        MOV ecx, dword ptr [esi + 0x3c]
    pathGenerateResourcesBody_00441d88:
        LEA edx, [ecx + 1]
    pathGenerateResourcesBody_00441d8b:
        MOV eax, dword ptr [esi + 0x38]
    pathGenerateResourcesBody_00441d8e:
        CMP edx, eax
    pathGenerateResourcesBody_00441d90:
        JG pathGenerateResourcesBody_00441da7
    pathGenerateResourcesBody_00441d92:
        ADD ecx, ecx
    pathGenerateResourcesBody_00441d94:
        ADD ecx, ecx
    pathGenerateResourcesBody_00441d96:
        ADD ecx, dword ptr [esi + 0x40]
    pathGenerateResourcesBody_00441d99:
        MOV eax, dword ptr [ebp - 0x4c]
    pathGenerateResourcesBody_00441d9c:
        MOV dword ptr [ecx], eax
    pathGenerateResourcesBody_00441d9e:
        MOV edx, dword ptr [esi + 0x3c]
    pathGenerateResourcesBody_00441da1:
        INC edx
    pathGenerateResourcesBody_00441da2:
        MOV dword ptr [esi + 0x3c], edx
    pathGenerateResourcesBody_00441da5:
        JMP pathGenerateResourcesBody_00441e03
    pathGenerateResourcesBody_00441da7:
        JLE pathGenerateResourcesBody_00441dc3
    pathGenerateResourcesBody_00441da9:
        ADD ecx, 8
    pathGenerateResourcesBody_00441dac:
        MOV eax, 0x80000001
    pathGenerateResourcesBody_00441db1:
        IMUL ecx
    pathGenerateResourcesBody_00441db3:
        ADD edx, ecx
    pathGenerateResourcesBody_00441db5:
        SAR edx, 2
    pathGenerateResourcesBody_00441db8:
        SAR ecx, 0x1f
    pathGenerateResourcesBody_00441dbb:
        SUB edx, ecx
    pathGenerateResourcesBody_00441dbd:
        ADD edx, edx
    pathGenerateResourcesBody_00441dbf:
        ADD edx, edx
    pathGenerateResourcesBody_00441dc1:
        ADD edx, edx
    pathGenerateResourcesBody_00441dc3:
        MOV ecx, dword ptr [esi + 0x44]
    pathGenerateResourcesBody_00441dc6:
        ADD edx, edx
    pathGenerateResourcesBody_00441dc8:
        ADD edx, edx
    pathGenerateResourcesBody_00441dca:
        MOV dword ptr [ebp - 0x34], ecx
    pathGenerateResourcesBody_00441dcd:
        MOV eax, dword ptr [ecx]
    pathGenerateResourcesBody_00441dcf:
        PUSH edx
    pathGenerateResourcesBody_00441dd0:
        PUSH dword ptr [esi + 0x40]
    pathGenerateResourcesBody_00441dd3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathGenerateResourcesBody_00441dd6:
        MOV edi, eax
    pathGenerateResourcesBody_00441dd8:
        MOV ecx, dword ptr [ebp - 0x34]
    pathGenerateResourcesBody_00441ddb:
        MOV edx, dword ptr [ecx]
    pathGenerateResourcesBody_00441ddd:
        PUSH edi
    pathGenerateResourcesBody_00441dde:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathGenerateResourcesBody_00441de1:
        TEST edi, edi
    pathGenerateResourcesBody_00441de3:
        JE pathGenerateResourcesBody_00441e4b
    pathGenerateResourcesBody_00441de5:
        SHR eax, 2
    pathGenerateResourcesBody_00441de8:
        MOV edx, dword ptr [esi + 0x3c]
    pathGenerateResourcesBody_00441deb:
        MOV dword ptr [esi + 0x38], eax
    pathGenerateResourcesBody_00441dee:
        MOV dword ptr [esi + 0x40], edi
    pathGenerateResourcesBody_00441df1:
        ADD edx, edx
    pathGenerateResourcesBody_00441df3:
        ADD edx, edx
    pathGenerateResourcesBody_00441df5:
        ADD edx, edi
    pathGenerateResourcesBody_00441df7:
        MOV eax, dword ptr [ebp - 0x4c]
    pathGenerateResourcesBody_00441dfa:
        MOV dword ptr [edx], eax
    pathGenerateResourcesBody_00441dfc:
        MOV edx, dword ptr [esi + 0x3c]
    pathGenerateResourcesBody_00441dff:
        INC edx
    pathGenerateResourcesBody_00441e00:
        MOV dword ptr [esi + 0x3c], edx
    pathGenerateResourcesBody_00441e03:
        MOV eax, dword ptr [ebp - 0x30]
    pathGenerateResourcesBody_00441e06:
        INC eax
    pathGenerateResourcesBody_00441e07:
        MOV edx, dword ptr [ebp - 0x38]
    pathGenerateResourcesBody_00441e0a:
        MOV dword ptr [ebp - 0x30], eax
    pathGenerateResourcesBody_00441e0d:
        CMP eax, edx
    pathGenerateResourcesBody_00441e0f:
        JL pathGenerateResourcesBody_00441c70
    pathGenerateResourcesBody_00441e15:
        MOV ecx, dword ptr [ebp - 0x3c]
    pathGenerateResourcesBody_00441e18:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathReleaseMemory
    pathGenerateResourcesBody_00441e1d:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathGenerateResourcesBody_00441e24:
        MOV eax, dword ptr [ebp - 0x60]
    pathGenerateResourcesBody_00441e27:
        TEST eax, eax
    pathGenerateResourcesBody_00441e29:
        JE pathGenerateResourcesBody_00441e34
    pathGenerateResourcesBody_00441e2b:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathGenerateResourcesBody_00441e2e:
        MOV edx, dword ptr [ecx]
    pathGenerateResourcesBody_00441e30:
        PUSH eax
    pathGenerateResourcesBody_00441e31:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathGenerateResourcesBody_00441e34:
        MOV edi, dword ptr [ebp - 0x48]
    pathGenerateResourcesBody_00441e37:
        MOV esi, dword ptr [ebp - 0x44]
    pathGenerateResourcesBody_00441e3a:
        MOV ebx, dword ptr [ebp - 0x40]
    pathGenerateResourcesBody_00441e3d:
    pathGenerateResourcesBody_00441e40:
    pathGenerateResourcesBody_00441e47:
        MOV esp, ebp
    pathGenerateResourcesBody_00441e49:
        POP ebp
    pathGenerateResourcesBody_00441e4a:
        RET
    pathGenerateResourcesBody_00441e4b:
        LEA ecx, [esi + 0x40]
    pathGenerateResourcesBody_00441e4e:
        LEA edi, [esi + 0x3c]
    pathGenerateResourcesBody_00441e51:
        LEA eax, [ebp - 0x4c]
    pathGenerateResourcesBody_00441e54:
        PUSH 8
    pathGenerateResourcesBody_00441e56:
        MOV edx, ebx
    pathGenerateResourcesBody_00441e58:
        PUSH eax
    pathGenerateResourcesBody_00441e59:
        PUSH 4
    pathGenerateResourcesBody_00441e5b:
        PUSH 1
    pathGenerateResourcesBody_00441e5d:
        PUSH dword ptr [esi + 0x3c]
    pathGenerateResourcesBody_00441e60:
        PUSH dword ptr [esi + 0x44]
    pathGenerateResourcesBody_00441e63:
        PUSH edi
    pathGenerateResourcesBody_00441e64:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathGenerateResourcesBody_00441e69:
        JMP pathGenerateResourcesBody_00441e03
    pathGenerateResourcesBody_00441e6b:
        XOR edx, edx
    pathGenerateResourcesBody_00441e6d:
        JMP pathGenerateResourcesBody_00441b08
    pathGenerateResourcesBody_00441e72:
        MOV ebx, dword ptr [ebp - 0x64]
    pathGenerateResourcesBody_00441e75:
        PUSH edx
        MOV edx, dword ptr [pathRegistryCell]
        MOV esi, dword ptr [edx]
        POP edx
    pathGenerateResourcesBody_00441e7b:
        ADD esi, 0x68
    pathGenerateResourcesBody_00441e7e:
        JMP pathGenerateResourcesBody_00441afd
    pathGenerateResourcesBody_008a7ad9:
        FSTP st(0)
    pathGenerateResourcesBody_008a7adb:
        JMP pathGenerateResourcesBody_00441d76
    }
}
__declspec(naked) NativeCarPlayerPathRegistry* __fastcall pathConstructRegistry(NativeCarPlayerPathRegistry*) { //00441e84
    __asm {
    pathConstructRegistry_00441e84:
        MOV eax, ecx
    pathConstructRegistry_00441e86:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructRegistry_00441e8c:
        XOR edx, edx
    pathConstructRegistry_00441e8e:
        MOV dword ptr [eax + 8], edx
    pathConstructRegistry_00441e91:
        MOV dword ptr [eax + 4], edx
    pathConstructRegistry_00441e94:
        MOV dword ptr [eax], edx
    pathConstructRegistry_00441e96:
        MOV dword ptr [eax + 0xc], ecx
    pathConstructRegistry_00441e99:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructRegistry_00441e9f:
        MOV dword ptr [eax + 0x18], edx
    pathConstructRegistry_00441ea2:
        MOV dword ptr [eax + 0x14], edx
    pathConstructRegistry_00441ea5:
        MOV dword ptr [eax + 0x10], edx
    pathConstructRegistry_00441ea8:
        MOV dword ptr [eax + 0x1c], ecx
    pathConstructRegistry_00441eab:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructRegistry_00441eb1:
        MOV dword ptr [eax + 0x30], edx
    pathConstructRegistry_00441eb4:
        MOV dword ptr [eax + 0x2c], edx
    pathConstructRegistry_00441eb7:
        MOV dword ptr [eax + 0x28], edx
    pathConstructRegistry_00441eba:
        MOV dword ptr [eax + 0x34], ecx
    pathConstructRegistry_00441ebd:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructRegistry_00441ec3:
        MOV dword ptr [eax + 0x40], edx
    pathConstructRegistry_00441ec6:
        MOV dword ptr [eax + 0x3c], edx
    pathConstructRegistry_00441ec9:
        MOV dword ptr [eax + 0x38], edx
    pathConstructRegistry_00441ecc:
        MOV dword ptr [eax + 0x44], ecx
    pathConstructRegistry_00441ecf:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructRegistry_00441ed5:
        MOV dword ptr [eax + 0x50], edx
    pathConstructRegistry_00441ed8:
        MOV dword ptr [eax + 0x4c], edx
    pathConstructRegistry_00441edb:
        MOV dword ptr [eax + 0x48], edx
    pathConstructRegistry_00441ede:
        MOV dword ptr [eax + 0x54], ecx
    pathConstructRegistry_00441ee1:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathConstructRegistry_00441ee7:
        MOV dword ptr [eax + 0x70], edx
    pathConstructRegistry_00441eea:
        MOV dword ptr [eax + 0x6c], edx
    pathConstructRegistry_00441eed:
        MOV dword ptr [eax + 0x68], edx
    pathConstructRegistry_00441ef0:
        MOV dword ptr [eax + 0x74], ecx
    pathConstructRegistry_00441ef3:
        MOV dword ptr [eax + 0x58], 0xffffffff
    pathConstructRegistry_00441efa:
        RET
    }
}
__declspec(naked) void __fastcall pathBuildGraphBody(NativeCarPlayerPathRegistry*, void*, float, PathKernelLifetime*) { //00441efc
    __asm {
    pathBuildGraphBody_00441efc:
        PUSH ebx
    pathBuildGraphBody_00441efd:
        MOV ebx, esp
    pathBuildGraphBody_00441eff:
        AND esp, 0xfffffff8
    pathBuildGraphBody_00441f02:
        PUSH ebp
    pathBuildGraphBody_00441f03:
        PUSH ebp
    pathBuildGraphBody_00441f04:
        MOV ebp, dword ptr [ebx + 4]
    pathBuildGraphBody_00441f07:
        MOV dword ptr [esp + 4], ebp
    pathBuildGraphBody_00441f0b:
        MOV ebp, esp
    pathBuildGraphBody_00441f0d:
    pathBuildGraphBody_00441f0f:
    pathBuildGraphBody_00441f14:
    pathBuildGraphBody_00441f1a:
    pathBuildGraphBody_00441f1b:
    pathBuildGraphBody_00441f22:
        SUB esp, 212
        MOV dword ptr [ebp - 4], 0xffffffff
        PUSH eax
        MOV eax, dword ptr [ebx + 0xc]
        MOV dword ptr [ebp - 212], eax
        POP eax
    pathBuildGraphBody_00441f28:
        MOV dword ptr [ebp - 0x10], esp
    pathBuildGraphBody_00441f2b:
        MOV dword ptr [ebp - 0x14], ebx
    pathBuildGraphBody_00441f2e:
        MOV dword ptr [ebp - 0x50], edi
    pathBuildGraphBody_00441f31:
        MOV dword ptr [ebp - 0x4c], esi
    pathBuildGraphBody_00441f34:
        MOV eax, dword ptr [ecx + 4]
    pathBuildGraphBody_00441f37:
        MOV dword ptr [ebp - 0x20], ecx
    pathBuildGraphBody_00441f3a:
        CMP eax, dword ptr [ecx + 0x28]
    pathBuildGraphBody_00441f3d:
        MOV dword ptr [ebp - 0x44], eax
    pathBuildGraphBody_00441f40:
        JG pathBuildGraphBody_004420c6
    pathBuildGraphBody_00441f46:
        MOV ecx, dword ptr [ecx + 0x2c]
    pathBuildGraphBody_00441f49:
        CMP ecx, eax
    pathBuildGraphBody_00441f4b:
        JGE pathBuildGraphBody_00441ff2
    pathBuildGraphBody_00441f51:
        CMP ecx, eax
    pathBuildGraphBody_00441f53:
        JGE pathBuildGraphBody_0044226c
    pathBuildGraphBody_00441f59:
        LEA edx, [ecx + ecx*8]
    pathBuildGraphBody_00441f5c:
        LEA esi, [edx + edx]
    pathBuildGraphBody_00441f5f:
        ADD esi, esi
    pathBuildGraphBody_00441f61:
        ADD esi, esi
    pathBuildGraphBody_00441f63:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00441f66:
        MOV eax, dword ptr [eax + 0x30]
    pathBuildGraphBody_00441f69:
        ADD esi, eax
    pathBuildGraphBody_00441f6b:
        JE pathBuildGraphBody_00441fe1
    pathBuildGraphBody_00441f6d:
        MOV dword ptr [ebp - 4], 4
    pathBuildGraphBody_00441f74:
        MOV edi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00441f7a:
        XOR esi, esi
    pathBuildGraphBody_00441f7c:
        MOV dword ptr [eax + edx*8 + 8], esi
    pathBuildGraphBody_00441f80:
        MOV dword ptr [eax + edx*8 + 4], esi
    pathBuildGraphBody_00441f84:
        MOV dword ptr [eax + edx*8], esi
    pathBuildGraphBody_00441f87:
        MOV dword ptr [eax + edx*8 + 0xc], edi
    pathBuildGraphBody_00441f8b:
        MOV edi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00441f91:
        MOV dword ptr [eax + edx*8 + 0x18], esi
    pathBuildGraphBody_00441f95:
        MOV dword ptr [eax + edx*8 + 0x14], esi
    pathBuildGraphBody_00441f99:
        MOV dword ptr [eax + edx*8 + 0x10], esi
    pathBuildGraphBody_00441f9d:
        MOV dword ptr [eax + edx*8 + 0x1c], edi
    pathBuildGraphBody_00441fa1:
        MOV edi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00441fa7:
        MOV dword ptr [eax + edx*8 + 0x28], esi
    pathBuildGraphBody_00441fab:
        MOV dword ptr [eax + edx*8 + 0x24], esi
    pathBuildGraphBody_00441faf:
        MOV dword ptr [eax + edx*8 + 0x20], esi
    pathBuildGraphBody_00441fb3:
        MOV dword ptr [eax + edx*8 + 0x2c], edi
    pathBuildGraphBody_00441fb7:
        MOV edi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00441fbd:
        MOV dword ptr [eax + edx*8 + 0x38], esi
    pathBuildGraphBody_00441fc1:
        MOV dword ptr [eax + edx*8 + 0x34], esi
    pathBuildGraphBody_00441fc5:
        MOV dword ptr [eax + edx*8 + 0x30], esi
    pathBuildGraphBody_00441fc9:
        MOV dword ptr [eax + edx*8 + 0x3c], edi
    pathBuildGraphBody_00441fcd:
        MOV esi, 0xffffffff
    pathBuildGraphBody_00441fd2:
        MOV dword ptr [eax + edx*8 + 0x40], esi
    pathBuildGraphBody_00441fd6:
        MOV dword ptr [eax + edx*8 + 0x44], esi
    pathBuildGraphBody_00441fda:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathBuildGraphBody_00441fe1:
        INC ecx
    pathBuildGraphBody_00441fe2:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00441fe5:
        CMP ecx, eax
    pathBuildGraphBody_00441fe7:
        JL pathBuildGraphBody_00441f59
    pathBuildGraphBody_00441fed:
        JMP pathBuildGraphBody_0044226c
    pathBuildGraphBody_00441ff2:
        CMP eax, ecx
    pathBuildGraphBody_00441ff4:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_00441ff7:
        JGE pathBuildGraphBody_0044226c
    pathBuildGraphBody_00441ffd:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442000:
        LEA ecx, [eax + eax*8]
    pathBuildGraphBody_00442003:
        ADD ecx, ecx
    pathBuildGraphBody_00442005:
        ADD ecx, ecx
    pathBuildGraphBody_00442007:
        ADD ecx, ecx
    pathBuildGraphBody_00442009:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044200c:
        ADD ecx, dword ptr [edx + 0x30]
    pathBuildGraphBody_0044200f:
        MOV dword ptr [ebp - 0xa0], ecx
    pathBuildGraphBody_00442015:
        MOV dword ptr [ebp - 4], 0
    pathBuildGraphBody_0044201c:
        MOV dword ptr [ebp - 4], 1
    pathBuildGraphBody_00442023:
        MOV dword ptr [ebp - 4], 2
    pathBuildGraphBody_0044202a:
        MOV dword ptr [ebp - 4], 3
    pathBuildGraphBody_00442031:
        MOV dword ptr [ebp - 4], 2
    pathBuildGraphBody_00442038:
        MOV eax, dword ptr [ebp - 0xa0]
    pathBuildGraphBody_0044203e:
        LEA edx, [eax + 0x30]
    pathBuildGraphBody_00442041:
        MOV esi, dword ptr [eax + 0x38]
    pathBuildGraphBody_00442044:
        TEST esi, esi
    pathBuildGraphBody_00442046:
        JE pathBuildGraphBody_00442057
    pathBuildGraphBody_00442048:
        MOV ecx, dword ptr [edx + 0xc]
    pathBuildGraphBody_0044204b:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044204d:
        PUSH esi
    pathBuildGraphBody_0044204e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_00442051:
        MOV eax, dword ptr [ebp - 0xa0]
    pathBuildGraphBody_00442057:
        MOV dword ptr [ebp - 4], 1
    pathBuildGraphBody_0044205e:
        LEA edx, [eax + 0x20]
    pathBuildGraphBody_00442061:
        MOV esi, dword ptr [eax + 0x28]
    pathBuildGraphBody_00442064:
        TEST esi, esi
    pathBuildGraphBody_00442066:
        JE pathBuildGraphBody_00442077
    pathBuildGraphBody_00442068:
        MOV ecx, dword ptr [edx + 0xc]
    pathBuildGraphBody_0044206b:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044206d:
        PUSH esi
    pathBuildGraphBody_0044206e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_00442071:
        MOV eax, dword ptr [ebp - 0xa0]
    pathBuildGraphBody_00442077:
        MOV dword ptr [ebp - 4], 0
    pathBuildGraphBody_0044207e:
        LEA edx, [eax + 0x10]
    pathBuildGraphBody_00442081:
        MOV esi, dword ptr [eax + 0x18]
    pathBuildGraphBody_00442084:
        TEST esi, esi
    pathBuildGraphBody_00442086:
        JE pathBuildGraphBody_00442097
    pathBuildGraphBody_00442088:
        MOV ecx, dword ptr [edx + 0xc]
    pathBuildGraphBody_0044208b:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044208d:
        PUSH esi
    pathBuildGraphBody_0044208e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_00442091:
        MOV eax, dword ptr [ebp - 0xa0]
    pathBuildGraphBody_00442097:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathBuildGraphBody_0044209e:
        MOV edx, dword ptr [eax + 8]
    pathBuildGraphBody_004420a1:
        TEST edx, edx
    pathBuildGraphBody_004420a3:
        JE pathBuildGraphBody_004420ae
    pathBuildGraphBody_004420a5:
        MOV ecx, dword ptr [eax + 0xc]
    pathBuildGraphBody_004420a8:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_004420aa:
        PUSH edx
    pathBuildGraphBody_004420ab:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_004420ae:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildGraphBody_004420b1:
        INC eax
    pathBuildGraphBody_004420b2:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004420b5:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_004420b8:
        CMP eax, dword ptr [edx + 0x2c]
    pathBuildGraphBody_004420bb:
        JL pathBuildGraphBody_00441ffd
    pathBuildGraphBody_004420c1:
        JMP pathBuildGraphBody_0044226c
    pathBuildGraphBody_004420c6:
        MOV esi, ecx
    pathBuildGraphBody_004420c8:
        MOV ecx, dword ptr [esi + 0x34]
    pathBuildGraphBody_004420cb:
        MOV dword ptr [ebp - 0x48], ecx
    pathBuildGraphBody_004420ce:
        LEA edx, [eax + eax*8]
    pathBuildGraphBody_004420d1:
        ADD edx, edx
    pathBuildGraphBody_004420d3:
        ADD edx, edx
    pathBuildGraphBody_004420d5:
        ADD edx, edx
    pathBuildGraphBody_004420d7:
        MOV edi, dword ptr [ecx]
    pathBuildGraphBody_004420d9:
        PUSH edx
    pathBuildGraphBody_004420da:
        PUSH dword ptr [esi + 0x30]
    pathBuildGraphBody_004420dd:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x20]
    pathBuildGraphBody_004420e0:
        MOV esi, eax
    pathBuildGraphBody_004420e2:
        MOV ecx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_004420e5:
        MOV edx, dword ptr [ecx]
    pathBuildGraphBody_004420e7:
        PUSH esi
    pathBuildGraphBody_004420e8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathBuildGraphBody_004420eb:
        MOV edx, eax
    pathBuildGraphBody_004420ed:
        TEST esi, esi
    pathBuildGraphBody_004420ef:
        JE pathBuildGraphBody_00442275
    pathBuildGraphBody_004420f5:
        MOV eax, 0x38e38e39
    pathBuildGraphBody_004420fa:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004420fd:
        MOV edi, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442100:
        MUL edx
    pathBuildGraphBody_00442102:
        SHR edx, 4
    pathBuildGraphBody_00442105:
        MOV dword ptr [ecx + 0x28], edx
    pathBuildGraphBody_00442108:
        MOV dword ptr [ecx + 0x30], esi
    pathBuildGraphBody_0044210b:
        MOV ecx, dword ptr [ecx + 0x2c]
    pathBuildGraphBody_0044210e:
        CMP ecx, edi
    pathBuildGraphBody_00442110:
        JGE pathBuildGraphBody_00442195
    pathBuildGraphBody_00442116:
        MOV edx, edi
    pathBuildGraphBody_00442118:
        CMP ecx, edx
    pathBuildGraphBody_0044211a:
        JGE pathBuildGraphBody_00442abf
    pathBuildGraphBody_00442120:
        LEA edx, [ecx + ecx*8]
    pathBuildGraphBody_00442123:
        ADD edx, edx
    pathBuildGraphBody_00442125:
        ADD edx, edx
    pathBuildGraphBody_00442127:
        ADD edx, edx
    pathBuildGraphBody_00442129:
        ADD edx, esi
    pathBuildGraphBody_0044212b:
        JE pathBuildGraphBody_00442181
    pathBuildGraphBody_0044212d:
        MOV esi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00442133:
        XOR eax, eax
    pathBuildGraphBody_00442135:
        MOV dword ptr [edx + 8], eax
    pathBuildGraphBody_00442138:
        MOV dword ptr [edx + 4], eax
    pathBuildGraphBody_0044213b:
        MOV dword ptr [edx], eax
    pathBuildGraphBody_0044213d:
        MOV edi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00442143:
        MOV dword ptr [edx + 0xc], esi
    pathBuildGraphBody_00442146:
        MOV dword ptr [edx + 0x18], eax
    pathBuildGraphBody_00442149:
        MOV dword ptr [edx + 0x14], eax
    pathBuildGraphBody_0044214c:
        MOV dword ptr [edx + 0x10], eax
    pathBuildGraphBody_0044214f:
        MOV dword ptr [edx + 0x1c], edi
    pathBuildGraphBody_00442152:
        MOV esi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_00442158:
        MOV dword ptr [edx + 0x28], eax
    pathBuildGraphBody_0044215b:
        MOV dword ptr [edx + 0x24], eax
    pathBuildGraphBody_0044215e:
        MOV dword ptr [edx + 0x20], eax
    pathBuildGraphBody_00442161:
        MOV dword ptr [edx + 0x2c], esi
    pathBuildGraphBody_00442164:
        MOV esi, dword ptr [pathScoreAllocator]
    pathBuildGraphBody_0044216a:
        MOV dword ptr [edx + 0x38], eax
    pathBuildGraphBody_0044216d:
        MOV dword ptr [edx + 0x34], eax
    pathBuildGraphBody_00442170:
        MOV dword ptr [edx + 0x30], eax
    pathBuildGraphBody_00442173:
        MOV dword ptr [edx + 0x3c], esi
    pathBuildGraphBody_00442176:
        MOV eax, 0xffffffff
    pathBuildGraphBody_0044217b:
        MOV dword ptr [edx + 0x40], eax
    pathBuildGraphBody_0044217e:
        MOV dword ptr [edx + 0x44], eax
    pathBuildGraphBody_00442181:
        INC ecx
    pathBuildGraphBody_00442182:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442185:
        CMP ecx, eax
    pathBuildGraphBody_00442187:
        JGE pathBuildGraphBody_00442abf
    pathBuildGraphBody_0044218d:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442190:
        MOV esi, dword ptr [eax + 0x30]
    pathBuildGraphBody_00442193:
        JMP pathBuildGraphBody_00442120
    pathBuildGraphBody_00442195:
        MOV edx, edi
    pathBuildGraphBody_00442197:
        CMP edx, ecx
    pathBuildGraphBody_00442199:
        MOV dword ptr [ebp - 0x48], edx
    pathBuildGraphBody_0044219c:
        JGE pathBuildGraphBody_00442abf
    pathBuildGraphBody_004421a2:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_004421a5:
        LEA ecx, [edx + edx*8]
    pathBuildGraphBody_004421a8:
        ADD ecx, ecx
    pathBuildGraphBody_004421aa:
        ADD ecx, ecx
    pathBuildGraphBody_004421ac:
        ADD ecx, ecx
    pathBuildGraphBody_004421ae:
        ADD ecx, esi
    pathBuildGraphBody_004421b0:
        MOV dword ptr [ebp - 0xa8], ecx
    pathBuildGraphBody_004421b6:
        MOV dword ptr [ebp - 4], 5
    pathBuildGraphBody_004421bd:
        MOV dword ptr [ebp - 4], 6
    pathBuildGraphBody_004421c4:
        MOV dword ptr [ebp - 4], 7
    pathBuildGraphBody_004421cb:
        MOV dword ptr [ebp - 4], 8
    pathBuildGraphBody_004421d2:
        MOV dword ptr [ebp - 4], 7
    pathBuildGraphBody_004421d9:
        MOV eax, dword ptr [ebp - 0xa8]
    pathBuildGraphBody_004421df:
        LEA edx, [eax + 0x30]
    pathBuildGraphBody_004421e2:
        MOV esi, dword ptr [eax + 0x38]
    pathBuildGraphBody_004421e5:
        TEST esi, esi
    pathBuildGraphBody_004421e7:
        JE pathBuildGraphBody_004421f8
    pathBuildGraphBody_004421e9:
        MOV ecx, dword ptr [edx + 0xc]
    pathBuildGraphBody_004421ec:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_004421ee:
        PUSH esi
    pathBuildGraphBody_004421ef:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_004421f2:
        MOV eax, dword ptr [ebp - 0xa8]
    pathBuildGraphBody_004421f8:
        MOV dword ptr [ebp - 4], 6
    pathBuildGraphBody_004421ff:
        LEA edx, [eax + 0x20]
    pathBuildGraphBody_00442202:
        MOV esi, dword ptr [eax + 0x28]
    pathBuildGraphBody_00442205:
        TEST esi, esi
    pathBuildGraphBody_00442207:
        JE pathBuildGraphBody_00442218
    pathBuildGraphBody_00442209:
        MOV ecx, dword ptr [edx + 0xc]
    pathBuildGraphBody_0044220c:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044220e:
        PUSH esi
    pathBuildGraphBody_0044220f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_00442212:
        MOV eax, dword ptr [ebp - 0xa8]
    pathBuildGraphBody_00442218:
        MOV dword ptr [ebp - 4], 5
    pathBuildGraphBody_0044221f:
        LEA edx, [eax + 0x10]
    pathBuildGraphBody_00442222:
        MOV esi, dword ptr [eax + 0x18]
    pathBuildGraphBody_00442225:
        TEST esi, esi
    pathBuildGraphBody_00442227:
        JE pathBuildGraphBody_00442238
    pathBuildGraphBody_00442229:
        MOV ecx, dword ptr [edx + 0xc]
    pathBuildGraphBody_0044222c:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044222e:
        PUSH esi
    pathBuildGraphBody_0044222f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_00442232:
        MOV eax, dword ptr [ebp - 0xa8]
    pathBuildGraphBody_00442238:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathBuildGraphBody_0044223f:
        MOV edx, dword ptr [eax + 8]
    pathBuildGraphBody_00442242:
        TEST edx, edx
    pathBuildGraphBody_00442244:
        JE pathBuildGraphBody_0044224f
    pathBuildGraphBody_00442246:
        MOV ecx, dword ptr [eax + 0xc]
    pathBuildGraphBody_00442249:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044224b:
        PUSH edx
    pathBuildGraphBody_0044224c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildGraphBody_0044224f:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442252:
        INC eax
    pathBuildGraphBody_00442253:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442256:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_00442259:
        CMP eax, dword ptr [edx + 0x2c]
    pathBuildGraphBody_0044225c:
        JGE pathBuildGraphBody_00442abf
    pathBuildGraphBody_00442262:
        MOV eax, edx
    pathBuildGraphBody_00442264:
        MOV esi, dword ptr [eax + 0x30]
    pathBuildGraphBody_00442267:
        JMP pathBuildGraphBody_004421a2
    pathBuildGraphBody_0044226c:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_0044226f:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442272:
        MOV dword ptr [edx + 0x2c], eax
    pathBuildGraphBody_00442275:
        XOR eax, eax
    pathBuildGraphBody_00442277:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044227a:
        MOV dword ptr [ebp - 0x30], eax
    pathBuildGraphBody_0044227d:
        MOV eax, dword ptr [edx + 4]
    pathBuildGraphBody_00442280:
        TEST eax, eax
    pathBuildGraphBody_00442282:
        JLE pathBuildGraphBody_004428c7
    pathBuildGraphBody_00442288:
        MOV esi, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044228b:
        MOV eax, dword ptr [esi + 8]
    pathBuildGraphBody_0044228e:
        MOV edx, dword ptr [ebp - 0x30]
    pathBuildGraphBody_00442291:
        MOV esi, dword ptr [eax + edx*4]
    pathBuildGraphBody_00442294:
        MOV eax, dword ptr [esi]
    pathBuildGraphBody_00442296:
        LEA edi, [ebp - 0x80]
    pathBuildGraphBody_00442299:
        PUSH 0
    pathBuildGraphBody_0044229b:
        MOV ecx, esi
    pathBuildGraphBody_0044229d:
        PUSH edi
    pathBuildGraphBody_0044229e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_004422a1:
        MOV eax, dword ptr [esi]
    pathBuildGraphBody_004422a3:
        MOV ecx, esi
    pathBuildGraphBody_004422a5:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathBuildGraphBody_004422a8:
        MOV edx, dword ptr [esi]
    pathBuildGraphBody_004422aa:
        ADD esp, -8
    pathBuildGraphBody_004422ad:
        LEA eax, [ebp - 0x8c]
    pathBuildGraphBody_004422b3:
        MOV dword ptr [esp], eax
    pathBuildGraphBody_004422b6:
        MOV ecx, esi
    pathBuildGraphBody_004422b8:
        FSTP dword ptr [esp + 4]
    pathBuildGraphBody_004422bc:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathBuildGraphBody_004422bf:
        MOV edx, dword ptr [esi]
    pathBuildGraphBody_004422c1:
        LEA eax, [ebp - 0xb8]
    pathBuildGraphBody_004422c7:
        MOV ecx, esi
    pathBuildGraphBody_004422c9:
        PUSH 0
    pathBuildGraphBody_004422cb:
        PUSH eax
    pathBuildGraphBody_004422cc:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathBuildGraphBody_004422cf:
        MOV eax, dword ptr [esi]
    pathBuildGraphBody_004422d1:
        MOV ecx, esi
    pathBuildGraphBody_004422d3:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathBuildGraphBody_004422d6:
        MOV edx, dword ptr [esi]
    pathBuildGraphBody_004422d8:
        ADD esp, -8
    pathBuildGraphBody_004422db:
        LEA eax, [ebp - 0xb0]
    pathBuildGraphBody_004422e1:
        MOV dword ptr [esp], eax
    pathBuildGraphBody_004422e4:
        MOV ecx, esi
    pathBuildGraphBody_004422e6:
        FSTP dword ptr [esp + 4]
    pathBuildGraphBody_004422ea:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathBuildGraphBody_004422ed:
        FLD dword ptr [pathRegistryLiteral_008f9d54]
    pathBuildGraphBody_004422f3:
        XOR esi, esi
    pathBuildGraphBody_004422f5:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004422f8:
        FLD dword ptr [ebp - 0xb4]
    pathBuildGraphBody_004422fe:
        MOV eax, dword ptr [eax + 4]
    pathBuildGraphBody_00442301:
        TEST eax, eax
    pathBuildGraphBody_00442303:
        FSUB dword ptr [ebp - 0xb8]
    pathBuildGraphBody_00442309:
        FMUL st(0), st(1)
    pathBuildGraphBody_0044230b:
        FLD dword ptr [ebx + 8]
    pathBuildGraphBody_0044230e:
        FMUL st(1), st(0)
    pathBuildGraphBody_00442310:
        FXCH st(1)
    pathBuildGraphBody_00442312:
        FSTP dword ptr [ebp - 0x3c]
    pathBuildGraphBody_00442315:
        FLD dword ptr [ebp - 0xac]
    pathBuildGraphBody_0044231b:
        FSUB dword ptr [ebp - 0xb0]
    pathBuildGraphBody_00442321:
        FMULP st(2), st(0)
    pathBuildGraphBody_00442323:
        FMULP st(1), st(0)
    pathBuildGraphBody_00442325:
        FSTP dword ptr [ebp - 0x40]
    pathBuildGraphBody_00442328:
        JLE pathBuildGraphBody_004428b8
    pathBuildGraphBody_0044232e:
        MOV edx, dword ptr [ebp - 0x30]
    pathBuildGraphBody_00442331:
        LEA ecx, [edx + edx*8]
    pathBuildGraphBody_00442334:
        LEA edi, [ecx + ecx]
    pathBuildGraphBody_00442337:
        MOV dword ptr [ebp - 0x34], ecx
    pathBuildGraphBody_0044233a:
        ADD edi, edi
    pathBuildGraphBody_0044233c:
        ADD edi, edi
    pathBuildGraphBody_0044233e:
        MOV dword ptr [ebp - 0x44], edi
    pathBuildGraphBody_00442341:
        MOV edx, dword ptr [ebp - 0x30]
    pathBuildGraphBody_00442344:
        CMP esi, edx
    pathBuildGraphBody_00442346:
        JE pathBuildGraphBody_004428af
    pathBuildGraphBody_0044234c:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044234f:
        MOV edx, dword ptr [eax + 8]
    pathBuildGraphBody_00442352:
        MOV ecx, dword ptr [edx + esi*4]
    pathBuildGraphBody_00442355:
        MOV dword ptr [ebp - 0x5c], ecx
    pathBuildGraphBody_00442358:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044235a:
        LEA edi, [ebp - 0x68]
    pathBuildGraphBody_0044235d:
        PUSH 0
    pathBuildGraphBody_0044235f:
        PUSH edi
    pathBuildGraphBody_00442360:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_00442363:
        MOV edi, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442366:
        MOV eax, dword ptr [edi]
    pathBuildGraphBody_00442368:
        MOV ecx, edi
    pathBuildGraphBody_0044236a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathBuildGraphBody_0044236d:
        MOV edx, dword ptr [edi]
    pathBuildGraphBody_0044236f:
        ADD esp, -8
    pathBuildGraphBody_00442372:
        LEA eax, [ebp - 0x74]
    pathBuildGraphBody_00442375:
        MOV dword ptr [esp], eax
    pathBuildGraphBody_00442378:
        MOV ecx, edi
    pathBuildGraphBody_0044237a:
        FSTP dword ptr [esp + 4]
    pathBuildGraphBody_0044237e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathBuildGraphBody_00442381:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442384:
        MOV edx, dword ptr [ecx]
    pathBuildGraphBody_00442386:
        LEA eax, [ebp - 0x9c]
    pathBuildGraphBody_0044238c:
        PUSH 0
    pathBuildGraphBody_0044238e:
        PUSH eax
    pathBuildGraphBody_0044238f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathBuildGraphBody_00442392:
        MOV edi, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442395:
        MOV eax, dword ptr [edi]
    pathBuildGraphBody_00442397:
        MOV ecx, edi
    pathBuildGraphBody_00442399:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathBuildGraphBody_0044239c:
        MOV edx, dword ptr [edi]
    pathBuildGraphBody_0044239e:
        ADD esp, -8
    pathBuildGraphBody_004423a1:
        LEA eax, [ebp - 0x94]
    pathBuildGraphBody_004423a7:
        MOV dword ptr [esp], eax
    pathBuildGraphBody_004423aa:
        MOV ecx, edi
    pathBuildGraphBody_004423ac:
        FSTP dword ptr [esp + 4]
    pathBuildGraphBody_004423b0:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathBuildGraphBody_004423b3:
        FLD dword ptr [ebp - 0x98]
    pathBuildGraphBody_004423b9:
        FSUB dword ptr [ebp - 0x9c]
    pathBuildGraphBody_004423bf:
        FMUL dword ptr [pathRegistryLiteral_008f9d54]
    pathBuildGraphBody_004423c5:
        FLD dword ptr [ebx + 8]
    pathBuildGraphBody_004423c8:
        FMUL st(1), st(0)
    pathBuildGraphBody_004423ca:
        FXCH st(1)
    pathBuildGraphBody_004423cc:
        FST dword ptr [ebp - 0x24]
    pathBuildGraphBody_004423cf:
        FLD dword ptr [ebp - 0x90]
    pathBuildGraphBody_004423d5:
        FSUB dword ptr [ebp - 0x94]
    pathBuildGraphBody_004423db:
        FMUL dword ptr [pathRegistryLiteral_008f9d54]
    pathBuildGraphBody_004423e1:
        FMULP st(2), st(0)
    pathBuildGraphBody_004423e3:
        FXCH st(1)
    pathBuildGraphBody_004423e5:
        FSTP dword ptr [ebp - 0x28]
    pathBuildGraphBody_004423e8:
        FLD dword ptr [ebp - 0x80]
    pathBuildGraphBody_004423eb:
        FLD dword ptr [ebp - 0x68]
    pathBuildGraphBody_004423ee:
        FSUBR st(0), st(1)
    pathBuildGraphBody_004423f0:
        FMUL st(0), st(0)
    pathBuildGraphBody_004423f2:
        FLD dword ptr [ebp - 0x7c]
    pathBuildGraphBody_004423f5:
        FLD dword ptr [ebp - 0x64]
    pathBuildGraphBody_004423f8:
        FSUBR st(0), st(1)
    pathBuildGraphBody_004423fa:
        FMUL st(0), st(0)
    pathBuildGraphBody_004423fc:
        FADDP st(2), st(0)
    pathBuildGraphBody_004423fe:
        FLD dword ptr [ebp - 0x78]
    pathBuildGraphBody_00442401:
        FLD dword ptr [ebp - 0x60]
    pathBuildGraphBody_00442404:
        FSUBR st(0), st(1)
    pathBuildGraphBody_00442406:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442408:
        FADDP st(3), st(0)
    pathBuildGraphBody_0044240a:
        FLD dword ptr [ebp - 0x3c]
    pathBuildGraphBody_0044240d:
        FADDP st(5), st(0)
    pathBuildGraphBody_0044240f:
        FXCH st(4)
    pathBuildGraphBody_00442411:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442413:
        FCOMP st(2)
    pathBuildGraphBody_00442415:
        FXCH st(1)
    pathBuildGraphBody_00442417:
        FSTP st(0)
    pathBuildGraphBody_00442419:
        FNSTSW ax
    pathBuildGraphBody_0044241b:
        SAHF
    pathBuildGraphBody_0044241c:
        FXCH st(1)
    pathBuildGraphBody_0044241e:
        FXCH st(2)
    pathBuildGraphBody_00442420:
        JBE pathBuildGraphBody_0044251c
    pathBuildGraphBody_00442426:
        FSTP st(0)
    pathBuildGraphBody_00442428:
        FSTP st(0)
    pathBuildGraphBody_0044242a:
        FSTP st(0)
    pathBuildGraphBody_0044242c:
        MOV edi, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044242f:
        MOV edi, dword ptr [edi + 0x30]
    pathBuildGraphBody_00442432:
        MOV edx, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442435:
        LEA eax, [edx + edi]
    pathBuildGraphBody_00442438:
        MOV ecx, dword ptr [eax + 4]
    pathBuildGraphBody_0044243b:
        LEA edx, [ecx + 1]
    pathBuildGraphBody_0044243e:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_00442441:
        MOV eax, dword ptr [eax]
    pathBuildGraphBody_00442443:
        CMP edx, eax
    pathBuildGraphBody_00442445:
        JG pathBuildGraphBody_00442465
    pathBuildGraphBody_00442447:
        ADD ecx, ecx
    pathBuildGraphBody_00442449:
        ADD ecx, ecx
    pathBuildGraphBody_0044244b:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_0044244e:
        ADD ecx, dword ptr [edi + eax*8 + 8]
    pathBuildGraphBody_00442452:
        MOV edx, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442455:
        MOV dword ptr [ecx], edx
    pathBuildGraphBody_00442457:
        MOV edx, dword ptr [edi + eax*8 + 4]
    pathBuildGraphBody_0044245b:
        INC edx
    pathBuildGraphBody_0044245c:
        MOV dword ptr [edi + eax*8 + 4], edx
    pathBuildGraphBody_00442460:
        JMP pathBuildGraphBody_004424e5
    pathBuildGraphBody_00442465:
        JLE pathBuildGraphBody_00442481
    pathBuildGraphBody_00442467:
        ADD ecx, 8
    pathBuildGraphBody_0044246a:
        MOV eax, 0x80000001
    pathBuildGraphBody_0044246f:
        IMUL ecx
    pathBuildGraphBody_00442471:
        ADD edx, ecx
    pathBuildGraphBody_00442473:
        SAR edx, 2
    pathBuildGraphBody_00442476:
        SAR ecx, 0x1f
    pathBuildGraphBody_00442479:
        SUB edx, ecx
    pathBuildGraphBody_0044247b:
        ADD edx, edx
    pathBuildGraphBody_0044247d:
        ADD edx, edx
    pathBuildGraphBody_0044247f:
        ADD edx, edx
    pathBuildGraphBody_00442481:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_00442484:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442487:
        MOV ecx, dword ptr [edi + esi*8 + 0xc]
    pathBuildGraphBody_0044248b:
        MOV dword ptr [ebp - 0x38], ecx
    pathBuildGraphBody_0044248e:
        ADD edx, edx
    pathBuildGraphBody_00442490:
        ADD edx, edx
    pathBuildGraphBody_00442492:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_00442494:
        PUSH edx
    pathBuildGraphBody_00442495:
        PUSH dword ptr [edi + esi*8 + 8]
    pathBuildGraphBody_00442499:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_0044249c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathBuildGraphBody_0044249f:
        MOV dword ptr [ebp - 0x2c], eax
    pathBuildGraphBody_004424a2:
        MOV ecx, dword ptr [ebp - 0x38]
    pathBuildGraphBody_004424a5:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_004424a7:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004424aa:
        PUSH edx
    pathBuildGraphBody_004424ab:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_004424ae:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004424b1:
        TEST edx, edx
    pathBuildGraphBody_004424b3:
        JE pathBuildGraphBody_00442a97
    pathBuildGraphBody_004424b9:
        SHR eax, 2
    pathBuildGraphBody_004424bc:
        MOV edx, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004424bf:
        MOV dword ptr [edi + edx*8], eax
    pathBuildGraphBody_004424c2:
        MOV eax, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004424c5:
        MOV dword ptr [edi + edx*8 + 8], eax
    pathBuildGraphBody_004424c9:
        MOV edx, dword ptr [edi + edx*8 + 4]
    pathBuildGraphBody_004424cd:
        ADD edx, edx
    pathBuildGraphBody_004424cf:
        ADD edx, edx
    pathBuildGraphBody_004424d1:
        MOV eax, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_004424d4:
        ADD edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004424d7:
        MOV dword ptr [edx], eax
    pathBuildGraphBody_004424d9:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004424dc:
        MOV edx, dword ptr [edi + eax*8 + 4]
    pathBuildGraphBody_004424e0:
        INC edx
    pathBuildGraphBody_004424e1:
        MOV dword ptr [edi + eax*8 + 4], edx
    pathBuildGraphBody_004424e5:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004424e8:
        MOV edx, dword ptr [ecx + 0x30]
    pathBuildGraphBody_004424eb:
        LEA edi, [esi + esi*8]
    pathBuildGraphBody_004424ee:
        ADD edi, edi
    pathBuildGraphBody_004424f0:
        ADD edi, edi
    pathBuildGraphBody_004424f2:
        ADD edi, edi
    pathBuildGraphBody_004424f4:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_004424f7:
        LEA eax, [edx + eax + 0x40]
    pathBuildGraphBody_004424fb:
        LEA edx, [edx + edi + 0x40]
    pathBuildGraphBody_004424ff:
        LEA edi, [ebp - 0x68]
    pathBuildGraphBody_00442502:
        PUSH edi
    pathBuildGraphBody_00442503:
        LEA edi, [ebp - 0x80]
    pathBuildGraphBody_00442506:
        PUSH edi
    pathBuildGraphBody_00442507:
        MOV edi, dword ptr [ebp - 0x30]
    pathBuildGraphBody_0044250a:
        PUSH esi
    pathBuildGraphBody_0044250b:
        PUSH edi
    pathBuildGraphBody_0044250c:
        PUSH edx
    pathBuildGraphBody_0044250d:
        PUSH eax
    pathBuildGraphBody_0044250e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathJoinWaypoints
    pathBuildGraphBody_00442513:
        FLD dword ptr [ebp - 0x80]
    pathBuildGraphBody_00442516:
        FLD dword ptr [ebp - 0x7c]
    pathBuildGraphBody_00442519:
        FLD dword ptr [ebp - 0x78]
    pathBuildGraphBody_0044251c:
        FLD dword ptr [ebp - 0x74]
    pathBuildGraphBody_0044251f:
        FSUB st(3), st(0)
    pathBuildGraphBody_00442521:
        FXCH st(3)
    pathBuildGraphBody_00442523:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442525:
        FLD dword ptr [ebp - 0x70]
    pathBuildGraphBody_00442528:
        FSUB st(3), st(0)
    pathBuildGraphBody_0044252a:
        FXCH st(3)
    pathBuildGraphBody_0044252c:
        FMUL st(0), st(0)
    pathBuildGraphBody_0044252e:
        FLD dword ptr [ebp - 0x6c]
    pathBuildGraphBody_00442531:
        FSUB st(3), st(0)
    pathBuildGraphBody_00442533:
        FXCH st(1)
    pathBuildGraphBody_00442535:
        FADDP st(2), st(0)
    pathBuildGraphBody_00442537:
        FXCH st(2)
    pathBuildGraphBody_00442539:
        FMUL st(0), st(0)
    pathBuildGraphBody_0044253b:
        FADDP st(1), st(0)
    pathBuildGraphBody_0044253d:
        FLD dword ptr [ebp - 0x3c]
    pathBuildGraphBody_00442540:
        FADD dword ptr [ebp - 0x28]
    pathBuildGraphBody_00442543:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442545:
        FCOMPP
    pathBuildGraphBody_00442547:
        FNSTSW ax
    pathBuildGraphBody_00442549:
        SAHF
    pathBuildGraphBody_0044254a:
        JBE pathBuildGraphBody_00442648
    pathBuildGraphBody_00442550:
        FSTP st(1)
    pathBuildGraphBody_00442552:
        FSTP st(0)
    pathBuildGraphBody_00442554:
        FSTP st(0)
    pathBuildGraphBody_00442556:
        MOV edi, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442559:
        MOV edi, dword ptr [edi + 0x30]
    pathBuildGraphBody_0044255c:
        MOV edx, dword ptr [ebp - 0x44]
    pathBuildGraphBody_0044255f:
        LEA eax, [edi + edx + 0x30]
    pathBuildGraphBody_00442563:
        MOV ecx, dword ptr [eax + 4]
    pathBuildGraphBody_00442566:
        LEA edx, [ecx + 1]
    pathBuildGraphBody_00442569:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_0044256c:
        MOV eax, dword ptr [eax]
    pathBuildGraphBody_0044256e:
        CMP edx, eax
    pathBuildGraphBody_00442570:
        JG pathBuildGraphBody_00442590
    pathBuildGraphBody_00442572:
        ADD ecx, ecx
    pathBuildGraphBody_00442574:
        ADD ecx, ecx
    pathBuildGraphBody_00442576:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442579:
        ADD ecx, dword ptr [edi + eax*8 + 0x38]
    pathBuildGraphBody_0044257d:
        MOV edx, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442580:
        MOV dword ptr [ecx], edx
    pathBuildGraphBody_00442582:
        MOV edx, dword ptr [edi + eax*8 + 0x34]
    pathBuildGraphBody_00442586:
        INC edx
    pathBuildGraphBody_00442587:
        MOV dword ptr [edi + eax*8 + 0x34], edx
    pathBuildGraphBody_0044258b:
        JMP pathBuildGraphBody_00442611
    pathBuildGraphBody_00442590:
        JLE pathBuildGraphBody_004425ac
    pathBuildGraphBody_00442592:
        ADD ecx, 8
    pathBuildGraphBody_00442595:
        MOV eax, 0x80000001
    pathBuildGraphBody_0044259a:
        IMUL ecx
    pathBuildGraphBody_0044259c:
        ADD edx, ecx
    pathBuildGraphBody_0044259e:
        SAR edx, 2
    pathBuildGraphBody_004425a1:
        SAR ecx, 0x1f
    pathBuildGraphBody_004425a4:
        SUB edx, ecx
    pathBuildGraphBody_004425a6:
        ADD edx, edx
    pathBuildGraphBody_004425a8:
        ADD edx, edx
    pathBuildGraphBody_004425aa:
        ADD edx, edx
    pathBuildGraphBody_004425ac:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_004425af:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004425b2:
        MOV ecx, dword ptr [edi + esi*8 + 0x3c]
    pathBuildGraphBody_004425b6:
        MOV dword ptr [ebp - 0x38], ecx
    pathBuildGraphBody_004425b9:
        ADD edx, edx
    pathBuildGraphBody_004425bb:
        ADD edx, edx
    pathBuildGraphBody_004425bd:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_004425bf:
        PUSH edx
    pathBuildGraphBody_004425c0:
        PUSH dword ptr [edi + esi*8 + 0x38]
    pathBuildGraphBody_004425c4:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_004425c7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathBuildGraphBody_004425ca:
        MOV dword ptr [ebp - 0x2c], eax
    pathBuildGraphBody_004425cd:
        MOV ecx, dword ptr [ebp - 0x38]
    pathBuildGraphBody_004425d0:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_004425d2:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004425d5:
        PUSH edx
    pathBuildGraphBody_004425d6:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_004425d9:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004425dc:
        TEST edx, edx
    pathBuildGraphBody_004425de:
        JE pathBuildGraphBody_00442a0a
    pathBuildGraphBody_004425e4:
        SHR eax, 2
    pathBuildGraphBody_004425e7:
        MOV edx, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004425ea:
        MOV dword ptr [edi + edx*8 + 0x30], eax
    pathBuildGraphBody_004425ee:
        MOV eax, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_004425f1:
        MOV dword ptr [edi + edx*8 + 0x38], eax
    pathBuildGraphBody_004425f5:
        MOV edx, dword ptr [edi + edx*8 + 0x34]
    pathBuildGraphBody_004425f9:
        ADD edx, edx
    pathBuildGraphBody_004425fb:
        ADD edx, edx
    pathBuildGraphBody_004425fd:
        MOV eax, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442600:
        ADD edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442603:
        MOV dword ptr [edx], eax
    pathBuildGraphBody_00442605:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442608:
        MOV edx, dword ptr [edi + eax*8 + 0x34]
    pathBuildGraphBody_0044260c:
        INC edx
    pathBuildGraphBody_0044260d:
        MOV dword ptr [edi + eax*8 + 0x34], edx
    pathBuildGraphBody_00442611:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442614:
        MOV edx, dword ptr [ecx + 0x30]
    pathBuildGraphBody_00442617:
        LEA edi, [esi + esi*8]
    pathBuildGraphBody_0044261a:
        ADD edi, edi
    pathBuildGraphBody_0044261c:
        ADD edi, edi
    pathBuildGraphBody_0044261e:
        ADD edi, edi
    pathBuildGraphBody_00442620:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442623:
        LEA eax, [edx + eax + 0x40]
    pathBuildGraphBody_00442627:
        LEA edx, [edx + edi + 0x44]
    pathBuildGraphBody_0044262b:
        LEA edi, [ebp - 0x74]
    pathBuildGraphBody_0044262e:
        PUSH edi
    pathBuildGraphBody_0044262f:
        LEA edi, [ebp - 0x80]
    pathBuildGraphBody_00442632:
        PUSH edi
    pathBuildGraphBody_00442633:
        MOV edi, dword ptr [ebp - 0x30]
    pathBuildGraphBody_00442636:
        PUSH esi
    pathBuildGraphBody_00442637:
        PUSH edi
    pathBuildGraphBody_00442638:
        PUSH edx
    pathBuildGraphBody_00442639:
        PUSH eax
    pathBuildGraphBody_0044263a:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathJoinWaypoints
    pathBuildGraphBody_0044263f:
        FLD dword ptr [ebp - 0x74]
    pathBuildGraphBody_00442642:
        FLD dword ptr [ebp - 0x70]
    pathBuildGraphBody_00442645:
        FLD dword ptr [ebp - 0x6c]
    pathBuildGraphBody_00442648:
        FLD dword ptr [ebp - 0x8c]
    pathBuildGraphBody_0044264e:
        FSUBR st(3), st(0)
    pathBuildGraphBody_00442650:
        FXCH st(3)
    pathBuildGraphBody_00442652:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442654:
        FLD dword ptr [ebp - 0x88]
    pathBuildGraphBody_0044265a:
        FSUBR st(3), st(0)
    pathBuildGraphBody_0044265c:
        FXCH st(3)
    pathBuildGraphBody_0044265e:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442660:
        FLD dword ptr [ebp - 0x84]
    pathBuildGraphBody_00442666:
        FSUBR st(3), st(0)
    pathBuildGraphBody_00442668:
        FXCH st(1)
    pathBuildGraphBody_0044266a:
        FADDP st(2), st(0)
    pathBuildGraphBody_0044266c:
        FXCH st(2)
    pathBuildGraphBody_0044266e:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442670:
        FADDP st(1), st(0)
    pathBuildGraphBody_00442672:
        FLD dword ptr [ebp - 0x28]
    pathBuildGraphBody_00442675:
        FADD dword ptr [ebp - 0x40]
    pathBuildGraphBody_00442678:
        FMUL st(0), st(0)
    pathBuildGraphBody_0044267a:
        FCOMPP
    pathBuildGraphBody_0044267c:
        FNSTSW ax
    pathBuildGraphBody_0044267e:
        SAHF
    pathBuildGraphBody_0044267f:
        JBE pathBuildGraphBody_00442789
    pathBuildGraphBody_00442685:
        FSTP st(1)
    pathBuildGraphBody_00442687:
        FSTP st(1)
    pathBuildGraphBody_00442689:
        FSTP st(0)
    pathBuildGraphBody_0044268b:
        MOV edi, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044268e:
        MOV edi, dword ptr [edi + 0x30]
    pathBuildGraphBody_00442691:
        MOV edx, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442694:
        LEA eax, [edi + edx + 0x20]
    pathBuildGraphBody_00442698:
        MOV ecx, dword ptr [eax + 4]
    pathBuildGraphBody_0044269b:
        LEA edx, [ecx + 1]
    pathBuildGraphBody_0044269e:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_004426a1:
        MOV eax, dword ptr [eax]
    pathBuildGraphBody_004426a3:
        CMP edx, eax
    pathBuildGraphBody_004426a5:
        JG pathBuildGraphBody_004426c5
    pathBuildGraphBody_004426a7:
        ADD ecx, ecx
    pathBuildGraphBody_004426a9:
        ADD ecx, ecx
    pathBuildGraphBody_004426ab:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004426ae:
        ADD ecx, dword ptr [edi + eax*8 + 0x28]
    pathBuildGraphBody_004426b2:
        MOV edx, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_004426b5:
        MOV dword ptr [ecx], edx
    pathBuildGraphBody_004426b7:
        MOV edx, dword ptr [edi + eax*8 + 0x24]
    pathBuildGraphBody_004426bb:
        INC edx
    pathBuildGraphBody_004426bc:
        MOV dword ptr [edi + eax*8 + 0x24], edx
    pathBuildGraphBody_004426c0:
        JMP pathBuildGraphBody_00442746
    pathBuildGraphBody_004426c5:
        JLE pathBuildGraphBody_004426e1
    pathBuildGraphBody_004426c7:
        ADD ecx, 8
    pathBuildGraphBody_004426ca:
        MOV eax, 0x80000001
    pathBuildGraphBody_004426cf:
        IMUL ecx
    pathBuildGraphBody_004426d1:
        ADD edx, ecx
    pathBuildGraphBody_004426d3:
        SAR edx, 2
    pathBuildGraphBody_004426d6:
        SAR ecx, 0x1f
    pathBuildGraphBody_004426d9:
        SUB edx, ecx
    pathBuildGraphBody_004426db:
        ADD edx, edx
    pathBuildGraphBody_004426dd:
        ADD edx, edx
    pathBuildGraphBody_004426df:
        ADD edx, edx
    pathBuildGraphBody_004426e1:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_004426e4:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004426e7:
        MOV ecx, dword ptr [edi + esi*8 + 0x2c]
    pathBuildGraphBody_004426eb:
        MOV dword ptr [ebp - 0x38], ecx
    pathBuildGraphBody_004426ee:
        ADD edx, edx
    pathBuildGraphBody_004426f0:
        ADD edx, edx
    pathBuildGraphBody_004426f2:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_004426f4:
        PUSH edx
    pathBuildGraphBody_004426f5:
        PUSH dword ptr [edi + esi*8 + 0x28]
    pathBuildGraphBody_004426f9:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_004426fc:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathBuildGraphBody_004426ff:
        MOV dword ptr [ebp - 0x2c], eax
    pathBuildGraphBody_00442702:
        MOV ecx, dword ptr [ebp - 0x38]
    pathBuildGraphBody_00442705:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_00442707:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_0044270a:
        PUSH edx
    pathBuildGraphBody_0044270b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_0044270e:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442711:
        TEST edx, edx
    pathBuildGraphBody_00442713:
        JE pathBuildGraphBody_00442a39
    pathBuildGraphBody_00442719:
        SHR eax, 2
    pathBuildGraphBody_0044271c:
        MOV edx, dword ptr [ebp - 0x34]
    pathBuildGraphBody_0044271f:
        MOV dword ptr [edi + edx*8 + 0x20], eax
    pathBuildGraphBody_00442723:
        MOV eax, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442726:
        MOV dword ptr [edi + edx*8 + 0x28], eax
    pathBuildGraphBody_0044272a:
        MOV edx, dword ptr [edi + edx*8 + 0x24]
    pathBuildGraphBody_0044272e:
        ADD edx, edx
    pathBuildGraphBody_00442730:
        ADD edx, edx
    pathBuildGraphBody_00442732:
        MOV eax, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_00442735:
        ADD edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442738:
        MOV dword ptr [edx], eax
    pathBuildGraphBody_0044273a:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_0044273d:
        MOV edx, dword ptr [edi + eax*8 + 0x24]
    pathBuildGraphBody_00442741:
        INC edx
    pathBuildGraphBody_00442742:
        MOV dword ptr [edi + eax*8 + 0x24], edx
    pathBuildGraphBody_00442746:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442749:
        MOV edx, dword ptr [ecx + 0x30]
    pathBuildGraphBody_0044274c:
        LEA edi, [esi + esi*8]
    pathBuildGraphBody_0044274f:
        ADD edi, edi
    pathBuildGraphBody_00442751:
        ADD edi, edi
    pathBuildGraphBody_00442753:
        ADD edi, edi
    pathBuildGraphBody_00442755:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442758:
        LEA eax, [edx + eax + 0x44]
    pathBuildGraphBody_0044275c:
        LEA edx, [edx + edi + 0x44]
    pathBuildGraphBody_00442760:
        LEA edi, [ebp - 0x74]
    pathBuildGraphBody_00442763:
        PUSH edi
    pathBuildGraphBody_00442764:
        LEA edi, [ebp - 0x8c]
    pathBuildGraphBody_0044276a:
        PUSH edi
    pathBuildGraphBody_0044276b:
        MOV edi, dword ptr [ebp - 0x30]
    pathBuildGraphBody_0044276e:
        PUSH esi
    pathBuildGraphBody_0044276f:
        PUSH edi
    pathBuildGraphBody_00442770:
        PUSH edx
    pathBuildGraphBody_00442771:
        PUSH eax
    pathBuildGraphBody_00442772:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathJoinWaypoints
    pathBuildGraphBody_00442777:
        FLD dword ptr [ebp - 0x8c]
    pathBuildGraphBody_0044277d:
        FLD dword ptr [ebp - 0x88]
    pathBuildGraphBody_00442783:
        FLD dword ptr [ebp - 0x84]
    pathBuildGraphBody_00442789:
        FXCH st(2)
    pathBuildGraphBody_0044278b:
        FSUB dword ptr [ebp - 0x68]
    pathBuildGraphBody_0044278e:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442790:
        FXCH st(1)
    pathBuildGraphBody_00442792:
        FSUB dword ptr [ebp - 0x64]
    pathBuildGraphBody_00442795:
        FMUL st(0), st(0)
    pathBuildGraphBody_00442797:
        FADDP st(1), st(0)
    pathBuildGraphBody_00442799:
        FXCH st(1)
    pathBuildGraphBody_0044279b:
        FSUB dword ptr [ebp - 0x60]
    pathBuildGraphBody_0044279e:
        FMUL st(0), st(0)
    pathBuildGraphBody_004427a0:
        FADDP st(1), st(0)
    pathBuildGraphBody_004427a2:
        FLD dword ptr [ebp - 0x24]
    pathBuildGraphBody_004427a5:
        FADD dword ptr [ebp - 0x40]
    pathBuildGraphBody_004427a8:
        FMUL st(0), st(0)
    pathBuildGraphBody_004427aa:
        FCOMPP
    pathBuildGraphBody_004427ac:
        FNSTSW ax
    pathBuildGraphBody_004427ae:
        SAHF
    pathBuildGraphBody_004427af:
        JBE pathBuildGraphBody_004428a9
    pathBuildGraphBody_004427b5:
        MOV edi, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004427b8:
        MOV edi, dword ptr [edi + 0x30]
    pathBuildGraphBody_004427bb:
        MOV edx, dword ptr [ebp - 0x44]
    pathBuildGraphBody_004427be:
        LEA eax, [edi + edx + 0x10]
    pathBuildGraphBody_004427c2:
        MOV ecx, dword ptr [eax + 4]
    pathBuildGraphBody_004427c5:
        LEA edx, [ecx + 1]
    pathBuildGraphBody_004427c8:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildGraphBody_004427cb:
        MOV eax, dword ptr [eax]
    pathBuildGraphBody_004427cd:
        CMP edx, eax
    pathBuildGraphBody_004427cf:
        JG pathBuildGraphBody_004427ef
    pathBuildGraphBody_004427d1:
        ADD ecx, ecx
    pathBuildGraphBody_004427d3:
        ADD ecx, ecx
    pathBuildGraphBody_004427d5:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_004427d8:
        ADD ecx, dword ptr [edi + eax*8 + 0x18]
    pathBuildGraphBody_004427dc:
        MOV edx, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_004427df:
        MOV dword ptr [ecx], edx
    pathBuildGraphBody_004427e1:
        MOV edx, dword ptr [edi + eax*8 + 0x14]
    pathBuildGraphBody_004427e5:
        INC edx
    pathBuildGraphBody_004427e6:
        MOV dword ptr [edi + eax*8 + 0x14], edx
    pathBuildGraphBody_004427ea:
        JMP pathBuildGraphBody_00442870
    pathBuildGraphBody_004427ef:
        JLE pathBuildGraphBody_0044280b
    pathBuildGraphBody_004427f1:
        ADD ecx, 8
    pathBuildGraphBody_004427f4:
        MOV eax, 0x80000001
    pathBuildGraphBody_004427f9:
        IMUL ecx
    pathBuildGraphBody_004427fb:
        ADD edx, ecx
    pathBuildGraphBody_004427fd:
        SAR edx, 2
    pathBuildGraphBody_00442800:
        SAR ecx, 0x1f
    pathBuildGraphBody_00442803:
        SUB edx, ecx
    pathBuildGraphBody_00442805:
        ADD edx, edx
    pathBuildGraphBody_00442807:
        ADD edx, edx
    pathBuildGraphBody_00442809:
        ADD edx, edx
    pathBuildGraphBody_0044280b:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_0044280e:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442811:
        MOV ecx, dword ptr [edi + esi*8 + 0x1c]
    pathBuildGraphBody_00442815:
        MOV dword ptr [ebp - 0x38], ecx
    pathBuildGraphBody_00442818:
        ADD edx, edx
    pathBuildGraphBody_0044281a:
        ADD edx, edx
    pathBuildGraphBody_0044281c:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_0044281e:
        PUSH edx
    pathBuildGraphBody_0044281f:
        PUSH dword ptr [edi + esi*8 + 0x18]
    pathBuildGraphBody_00442823:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_00442826:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathBuildGraphBody_00442829:
        MOV dword ptr [ebp - 0x2c], eax
    pathBuildGraphBody_0044282c:
        MOV ecx, dword ptr [ebp - 0x38]
    pathBuildGraphBody_0044282f:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_00442831:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442834:
        PUSH edx
    pathBuildGraphBody_00442835:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_00442838:
        MOV edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_0044283b:
        TEST edx, edx
    pathBuildGraphBody_0044283d:
        JE pathBuildGraphBody_00442a68
    pathBuildGraphBody_00442843:
        SHR eax, 2
    pathBuildGraphBody_00442846:
        MOV edx, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442849:
        MOV dword ptr [edi + edx*8 + 0x10], eax
    pathBuildGraphBody_0044284d:
        MOV eax, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442850:
        MOV dword ptr [edi + edx*8 + 0x18], eax
    pathBuildGraphBody_00442854:
        MOV edx, dword ptr [edi + edx*8 + 0x14]
    pathBuildGraphBody_00442858:
        ADD edx, edx
    pathBuildGraphBody_0044285a:
        ADD edx, edx
    pathBuildGraphBody_0044285c:
        MOV eax, dword ptr [ebp - 0x5c]
    pathBuildGraphBody_0044285f:
        ADD edx, dword ptr [ebp - 0x2c]
    pathBuildGraphBody_00442862:
        MOV dword ptr [edx], eax
    pathBuildGraphBody_00442864:
        MOV eax, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442867:
        MOV edx, dword ptr [edi + eax*8 + 0x14]
    pathBuildGraphBody_0044286b:
        INC edx
    pathBuildGraphBody_0044286c:
        MOV dword ptr [edi + eax*8 + 0x14], edx
    pathBuildGraphBody_00442870:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442873:
        MOV edx, dword ptr [ecx + 0x30]
    pathBuildGraphBody_00442876:
        LEA edi, [esi + esi*8]
    pathBuildGraphBody_00442879:
        ADD edi, edi
    pathBuildGraphBody_0044287b:
        ADD edi, edi
    pathBuildGraphBody_0044287d:
        ADD edi, edi
    pathBuildGraphBody_0044287f:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442882:
        LEA eax, [edx + eax + 0x44]
    pathBuildGraphBody_00442886:
        LEA edx, [edx + edi + 0x40]
    pathBuildGraphBody_0044288a:
        LEA edi, [ebp - 0x68]
    pathBuildGraphBody_0044288d:
        PUSH edi
    pathBuildGraphBody_0044288e:
        LEA edi, [ebp - 0x8c]
    pathBuildGraphBody_00442894:
        PUSH edi
    pathBuildGraphBody_00442895:
        MOV edi, dword ptr [ebp - 0x30]
    pathBuildGraphBody_00442898:
        PUSH esi
    pathBuildGraphBody_00442899:
        PUSH edi
    pathBuildGraphBody_0044289a:
        PUSH edx
    pathBuildGraphBody_0044289b:
        PUSH eax
    pathBuildGraphBody_0044289c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathJoinWaypoints
    pathBuildGraphBody_004428a1:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004428a4:
        MOV eax, dword ptr [eax + 4]
    pathBuildGraphBody_004428a7:
        JMP pathBuildGraphBody_004428af
    pathBuildGraphBody_004428a9:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004428ac:
        MOV eax, dword ptr [eax + 4]
    pathBuildGraphBody_004428af:
        INC esi
    pathBuildGraphBody_004428b0:
        CMP esi, eax
    pathBuildGraphBody_004428b2:
        JL pathBuildGraphBody_00442341
    pathBuildGraphBody_004428b8:
        MOV edx, dword ptr [ebp - 0x30]
    pathBuildGraphBody_004428bb:
        INC edx
    pathBuildGraphBody_004428bc:
        CMP edx, eax
    pathBuildGraphBody_004428be:
        MOV dword ptr [ebp - 0x30], edx
    pathBuildGraphBody_004428c1:
        JL pathBuildGraphBody_00442288
    pathBuildGraphBody_004428c7:
        XOR edi, edi
    pathBuildGraphBody_004428c9:
        TEST eax, eax
    pathBuildGraphBody_004428cb:
        JLE pathBuildGraphBody_0044299a
    pathBuildGraphBody_004428d1:
        LEA esi, [edi + edi*8]
    pathBuildGraphBody_004428d4:
        LEA edx, [esi + esi]
    pathBuildGraphBody_004428d7:
        ADD edx, edx
    pathBuildGraphBody_004428d9:
        MOV dword ptr [ebp - 0x38], esi
    pathBuildGraphBody_004428dc:
        ADD edx, edx
    pathBuildGraphBody_004428de:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004428e1:
        MOV dword ptr [ebp - 0x44], edx
    pathBuildGraphBody_004428e4:
        MOV esi, dword ptr [eax + 0x30]
    pathBuildGraphBody_004428e7:
        LEA ecx, [esi + edx]
    pathBuildGraphBody_004428ea:
        CMP dword ptr [ecx + 4], 0
    pathBuildGraphBody_004428ee:
        JNE pathBuildGraphBody_00442932
    pathBuildGraphBody_004428f0:
        MOV eax, dword ptr [ebp - 0x38]
    pathBuildGraphBody_004428f3:
        CMP dword ptr [esi + eax*8 + 0x34], 0
    pathBuildGraphBody_004428f8:
        JNE pathBuildGraphBody_00442932
    pathBuildGraphBody_004428fa:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004428fd:
        MOV eax, dword ptr [edx + 8]
    pathBuildGraphBody_00442900:
        MOV ecx, dword ptr [eax + edi*4]
    pathBuildGraphBody_00442903:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_00442905:
        LEA edx, [ebp - 0xc4]
    pathBuildGraphBody_0044290b:
        PUSH 0
    pathBuildGraphBody_0044290d:
        PUSH edx
    pathBuildGraphBody_0044290e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_00442911:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442914:
        LEA ecx, [esi + eax + 0x40]
    pathBuildGraphBody_00442918:
        LEA eax, [ebp - 0xc4]
    pathBuildGraphBody_0044291e:
        LEA edx, [ebp - 0xc4]
    pathBuildGraphBody_00442924:
        PUSH edx
    pathBuildGraphBody_00442925:
        PUSH eax
    pathBuildGraphBody_00442926:
        PUSH edi
    pathBuildGraphBody_00442927:
        PUSH edi
    pathBuildGraphBody_00442928:
        PUSH ecx
    pathBuildGraphBody_00442929:
        PUSH ecx
    pathBuildGraphBody_0044292a:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044292d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathJoinWaypoints
    pathBuildGraphBody_00442932:
        MOV eax, dword ptr [ebp - 0x38]
    pathBuildGraphBody_00442935:
        CMP dword ptr [esi + eax*8 + 0x14], 0
    pathBuildGraphBody_0044293a:
        JNE pathBuildGraphBody_0044298d
    pathBuildGraphBody_0044293c:
        CMP dword ptr [esi + eax*8 + 0x24], 0
    pathBuildGraphBody_00442941:
        JNE pathBuildGraphBody_0044298d
    pathBuildGraphBody_00442943:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442946:
        MOV edx, dword ptr [eax + 8]
    pathBuildGraphBody_00442949:
        MOV ecx, dword ptr [edx + edi*4]
    pathBuildGraphBody_0044294c:
        MOV dword ptr [ebp - 0x48], ecx
    pathBuildGraphBody_0044294f:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_00442951:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathBuildGraphBody_00442954:
        MOV ecx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442957:
        MOV eax, dword ptr [ecx]
    pathBuildGraphBody_00442959:
        ADD esp, -8
    pathBuildGraphBody_0044295c:
        LEA edx, [ebp - 0xd0]
    pathBuildGraphBody_00442962:
        MOV dword ptr [esp], edx
    pathBuildGraphBody_00442965:
        FSTP dword ptr [esp + 4]
    pathBuildGraphBody_00442969:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildGraphBody_0044296c:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_0044296f:
        LEA eax, [esi + eax + 0x44]
    pathBuildGraphBody_00442973:
        LEA esi, [ebp - 0xd0]
    pathBuildGraphBody_00442979:
        LEA edx, [ebp - 0xd0]
    pathBuildGraphBody_0044297f:
        MOV ecx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442982:
        PUSH edx
    pathBuildGraphBody_00442983:
        PUSH esi
    pathBuildGraphBody_00442984:
        PUSH edi
    pathBuildGraphBody_00442985:
        PUSH edi
    pathBuildGraphBody_00442986:
        PUSH eax
    pathBuildGraphBody_00442987:
        PUSH eax
    pathBuildGraphBody_00442988:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathJoinWaypoints
    pathBuildGraphBody_0044298d:
        INC edi
    pathBuildGraphBody_0044298e:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442991:
        CMP edi, dword ptr [eax + 4]
    pathBuildGraphBody_00442994:
        JL pathBuildGraphBody_004428d1
    pathBuildGraphBody_0044299a:
        XOR ecx, ecx
    pathBuildGraphBody_0044299c:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_0044299f:
        MOV edx, dword ptr [eax + 0x6c]
    pathBuildGraphBody_004429a2:
        TEST edx, edx
    pathBuildGraphBody_004429a4:
        JLE pathBuildGraphBody_004429f1
    pathBuildGraphBody_004429a6:
        LEA esi, [ecx + ecx]
    pathBuildGraphBody_004429a9:
        ADD esi, esi
    pathBuildGraphBody_004429ab:
        LEA eax, [esi + esi]
    pathBuildGraphBody_004429ae:
        ADD eax, eax
    pathBuildGraphBody_004429b0:
        ADD eax, eax
    pathBuildGraphBody_004429b2:
        SUB eax, esi
    pathBuildGraphBody_004429b4:
        MOV edi, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004429b7:
        MOV edi, dword ptr [edi + 0x70]
    pathBuildGraphBody_004429ba:
        MOV esi, dword ptr [eax + edi + 4]
    pathBuildGraphBody_004429be:
        TEST esi, esi
    pathBuildGraphBody_004429c0:
        JE pathBuildGraphBody_004429ec
    pathBuildGraphBody_004429c2:
        MOV dword ptr [ebp - 0x58], esi
    pathBuildGraphBody_004429c5:
        FILD dword ptr [ebp - 0x58]
    pathBuildGraphBody_004429c8:
        FLD dword ptr [eax + edi + 0x10]
    pathBuildGraphBody_004429cc:
        FDIV st(0), st(1)
    pathBuildGraphBody_004429ce:
        FSTP dword ptr [eax + edi + 0x10]
    pathBuildGraphBody_004429d2:
        FLD dword ptr [eax + edi + 0x14]
    pathBuildGraphBody_004429d6:
        FDIV st(0), st(1)
    pathBuildGraphBody_004429d8:
        FSTP dword ptr [eax + edi + 0x14]
    pathBuildGraphBody_004429dc:
        FLD dword ptr [eax + edi + 0x18]
    pathBuildGraphBody_004429e0:
        FDIVRP st(1), st(0)
    pathBuildGraphBody_004429e2:
        FSTP dword ptr [eax + edi + 0x18]
    pathBuildGraphBody_004429e6:
        MOV eax, dword ptr [ebp - 0x20]
    pathBuildGraphBody_004429e9:
        MOV edx, dword ptr [eax + 0x6c]
    pathBuildGraphBody_004429ec:
        INC ecx
    pathBuildGraphBody_004429ed:
        CMP ecx, edx
    pathBuildGraphBody_004429ef:
        JL pathBuildGraphBody_004429a6
    pathBuildGraphBody_004429f1:
        MOV edi, dword ptr [ebp - 0x50]
    pathBuildGraphBody_004429f4:
        MOV esi, dword ptr [ebp - 0x4c]
    pathBuildGraphBody_004429f7:
    pathBuildGraphBody_004429fa:
    pathBuildGraphBody_00442a01:
        MOV esp, ebp
    pathBuildGraphBody_00442a03:
        POP ebp
    pathBuildGraphBody_00442a04:
        MOV esp, ebx
    pathBuildGraphBody_00442a06:
        POP ebx
    pathBuildGraphBody_00442a07:
        RET 8
    pathBuildGraphBody_00442a0a:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_00442a0d:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442a10:
        LEA ecx, [edx + 8]
    pathBuildGraphBody_00442a13:
        LEA eax, [edx + 4]
    pathBuildGraphBody_00442a16:
        LEA esi, [ebp - 0x5c]
    pathBuildGraphBody_00442a19:
        PUSH 8
    pathBuildGraphBody_00442a1b:
        PUSH esi
    pathBuildGraphBody_00442a1c:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442a1f:
        PUSH 4
    pathBuildGraphBody_00442a21:
        PUSH 1
    pathBuildGraphBody_00442a23:
        PUSH dword ptr [edi + esi*8 + 0x34]
    pathBuildGraphBody_00442a27:
        PUSH dword ptr [edi + esi*8 + 0x3c]
    pathBuildGraphBody_00442a2b:
        PUSH eax
    pathBuildGraphBody_00442a2c:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_00442a2f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathBuildGraphBody_00442a34:
        JMP pathBuildGraphBody_00442611
    pathBuildGraphBody_00442a39:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_00442a3c:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442a3f:
        LEA ecx, [edx + 8]
    pathBuildGraphBody_00442a42:
        LEA eax, [edx + 4]
    pathBuildGraphBody_00442a45:
        LEA esi, [ebp - 0x5c]
    pathBuildGraphBody_00442a48:
        PUSH 8
    pathBuildGraphBody_00442a4a:
        PUSH esi
    pathBuildGraphBody_00442a4b:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442a4e:
        PUSH 4
    pathBuildGraphBody_00442a50:
        PUSH 1
    pathBuildGraphBody_00442a52:
        PUSH dword ptr [edi + esi*8 + 0x24]
    pathBuildGraphBody_00442a56:
        PUSH dword ptr [edi + esi*8 + 0x2c]
    pathBuildGraphBody_00442a5a:
        PUSH eax
    pathBuildGraphBody_00442a5b:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_00442a5e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathBuildGraphBody_00442a63:
        JMP pathBuildGraphBody_00442746
    pathBuildGraphBody_00442a68:
        MOV dword ptr [ebp - 0x1c], esi
    pathBuildGraphBody_00442a6b:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442a6e:
        LEA ecx, [edx + 8]
    pathBuildGraphBody_00442a71:
        LEA eax, [edx + 4]
    pathBuildGraphBody_00442a74:
        LEA esi, [ebp - 0x5c]
    pathBuildGraphBody_00442a77:
        PUSH 8
    pathBuildGraphBody_00442a79:
        PUSH esi
    pathBuildGraphBody_00442a7a:
        MOV esi, dword ptr [ebp - 0x34]
    pathBuildGraphBody_00442a7d:
        PUSH 4
    pathBuildGraphBody_00442a7f:
        PUSH 1
    pathBuildGraphBody_00442a81:
        PUSH dword ptr [edi + esi*8 + 0x14]
    pathBuildGraphBody_00442a85:
        PUSH dword ptr [edi + esi*8 + 0x1c]
    pathBuildGraphBody_00442a89:
        PUSH eax
    pathBuildGraphBody_00442a8a:
        MOV esi, dword ptr [ebp - 0x1c]
    pathBuildGraphBody_00442a8d:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathBuildGraphBody_00442a92:
        JMP pathBuildGraphBody_00442870
    pathBuildGraphBody_00442a97:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442a9a:
        LEA ecx, [edi + eax + 8]
    pathBuildGraphBody_00442a9e:
        LEA eax, [edi + eax + 4]
    pathBuildGraphBody_00442aa2:
        LEA edi, [ebp - 0x5c]
    pathBuildGraphBody_00442aa5:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildGraphBody_00442aa8:
        PUSH 8
    pathBuildGraphBody_00442aaa:
        PUSH edi
    pathBuildGraphBody_00442aab:
        PUSH 4
    pathBuildGraphBody_00442aad:
        PUSH 1
    pathBuildGraphBody_00442aaf:
        PUSH dword ptr [eax]
    pathBuildGraphBody_00442ab1:
        PUSH dword ptr [eax + 8]
    pathBuildGraphBody_00442ab4:
        PUSH eax
    pathBuildGraphBody_00442ab5:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 212]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathBuildGraphBody_00442aba:
        JMP pathBuildGraphBody_004424e5
    pathBuildGraphBody_00442abf:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildGraphBody_00442ac2:
        MOV edx, dword ptr [ebp - 0x20]
    pathBuildGraphBody_00442ac5:
        MOV dword ptr [edx + 0x2c], eax
    pathBuildGraphBody_00442ac8:
        JMP pathBuildGraphBody_00442275
    }
}
__declspec(naked) void __fastcall pathJoinWaypoints(NativeCarPlayerPathRegistry*, void*, std::int32_t*, std::int32_t*, std::int32_t, std::int32_t, const NativeScoreVector*, const NativeScoreVector*) { //00442ad0
    __asm {
    pathJoinWaypoints_00442ad0:
        PUSH ebx
    pathJoinWaypoints_00442ad1:
        MOV ebx, esp
    pathJoinWaypoints_00442ad3:
        AND esp, 0xffffffe0
    pathJoinWaypoints_00442ad6:
        PUSH ebp
    pathJoinWaypoints_00442ad7:
        PUSH ebp
    pathJoinWaypoints_00442ad8:
        MOV ebp, dword ptr [ebx + 4]
    pathJoinWaypoints_00442adb:
        MOV dword ptr [esp + 4], ebp
    pathJoinWaypoints_00442adf:
        MOV ebp, esp
    pathJoinWaypoints_00442ae1:
    pathJoinWaypoints_00442ae3:
    pathJoinWaypoints_00442ae8:
    pathJoinWaypoints_00442aee:
    pathJoinWaypoints_00442aef:
    pathJoinWaypoints_00442af6:
        SUB esp, 88
        MOV dword ptr [ebp - 4], 0xffffffff
    pathJoinWaypoints_00442af9:
        MOV dword ptr [ebp - 0x10], esp
    pathJoinWaypoints_00442afc:
        MOV dword ptr [ebp - 0x14], ebx
    pathJoinWaypoints_00442aff:
        MOV dword ptr [ebp - 0x38], edi
    pathJoinWaypoints_00442b02:
        MOV dword ptr [ebp - 0x34], esi
    pathJoinWaypoints_00442b05:
        MOV dword ptr [ebp - 0x24], ecx
    pathJoinWaypoints_00442b08:
        MOV eax, dword ptr [ebx + 8]
    pathJoinWaypoints_00442b0b:
        MOV edx, dword ptr [eax]
    pathJoinWaypoints_00442b0d:
        CMP edx, -1
    pathJoinWaypoints_00442b10:
        MOV dword ptr [ebp - 0x2c], edx
    pathJoinWaypoints_00442b13:
        JE pathJoinWaypoints_00443001
    pathJoinWaypoints_00442b19:
        MOV eax, dword ptr [ebx + 0xc]
    pathJoinWaypoints_00442b1c:
        MOV edx, dword ptr [eax]
    pathJoinWaypoints_00442b1e:
        CMP edx, -1
    pathJoinWaypoints_00442b21:
        MOV dword ptr [ebp - 0x28], edx
    pathJoinWaypoints_00442b24:
        JE pathJoinWaypoints_00442ff8
    pathJoinWaypoints_00442b2a:
        MOV eax, 1
    pathJoinWaypoints_00442b2f:
        XOR edx, edx
    pathJoinWaypoints_00442b31:
        MOV byte ptr [ebp - 0x3c], al
    pathJoinWaypoints_00442b34:
        ADD ecx, 0x68
    pathJoinWaypoints_00442b37:
        MOV byte ptr [ebp - 0x3b], al
    pathJoinWaypoints_00442b3a:
        MOV eax, dword ptr [ecx + 4]
    pathJoinWaypoints_00442b3d:
        TEST eax, eax
    pathJoinWaypoints_00442b3f:
        MOV dword ptr [ebp - 0x30], edx
    pathJoinWaypoints_00442b42:
        MOV dword ptr [ebp - 0x24], ecx
    pathJoinWaypoints_00442b45:
        JLE pathJoinWaypoints_00442bd9
    pathJoinWaypoints_00442b4b:
        MOV esi, dword ptr [ebp - 0x30]
    pathJoinWaypoints_00442b4e:
        LEA ecx, [esi + esi]
    pathJoinWaypoints_00442b51:
        ADD ecx, ecx
    pathJoinWaypoints_00442b53:
        LEA esi, [ecx + ecx]
    pathJoinWaypoints_00442b56:
        ADD esi, esi
    pathJoinWaypoints_00442b58:
        ADD esi, esi
    pathJoinWaypoints_00442b5a:
        SUB esi, ecx
    pathJoinWaypoints_00442b5c:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442b5f:
        MOV edi, dword ptr [edx + 8]
    pathJoinWaypoints_00442b62:
        MOV dword ptr [ebp - 0x1c], edi
    pathJoinWaypoints_00442b65:
        XOR ecx, ecx
    pathJoinWaypoints_00442b67:
        CMP dword ptr [esi + edi + 4], 0
    pathJoinWaypoints_00442b6c:
        JLE pathJoinWaypoints_00442bca
    pathJoinWaypoints_00442b6e:
        MOVZX eax, byte ptr [ebp - 0x3c]
    pathJoinWaypoints_00442b72:
        MOV dword ptr [ebp - 0x20], eax
    pathJoinWaypoints_00442b75:
        MOV edx, dword ptr [ebp - 0x1c]
    pathJoinWaypoints_00442b78:
        MOV eax, dword ptr [esi + edx + 8]
    pathJoinWaypoints_00442b7c:
        LEA edx, [ecx + ecx]
    pathJoinWaypoints_00442b7f:
        MOV eax, dword ptr [eax + ecx*4]
    pathJoinWaypoints_00442b82:
        MOV edi, dword ptr [ebx + 0x10]
    pathJoinWaypoints_00442b85:
        CMP eax, edi
    pathJoinWaypoints_00442b87:
        JNE pathJoinWaypoints_00442b9c
    pathJoinWaypoints_00442b89:
        XOR eax, eax
    pathJoinWaypoints_00442b8b:
        MOV edi, dword ptr [ebp - 0x1c]
    pathJoinWaypoints_00442b8e:
        MOV dword ptr [ebp - 0x20], eax
    pathJoinWaypoints_00442b91:
        MOV byte ptr [ebp - 0x3c], 0
    pathJoinWaypoints_00442b95:
        MOV eax, dword ptr [esi + edi + 8]
    pathJoinWaypoints_00442b99:
        MOV eax, dword ptr [eax + edx*2]
    pathJoinWaypoints_00442b9c:
        MOV edx, dword ptr [ebx + 0x14]
    pathJoinWaypoints_00442b9f:
        CMP eax, edx
    pathJoinWaypoints_00442ba1:
        JNE pathJoinWaypoints_00442ba7
    pathJoinWaypoints_00442ba3:
        MOV byte ptr [ebp - 0x3b], 0
    pathJoinWaypoints_00442ba7:
        MOV eax, dword ptr [ebp - 0x20]
    pathJoinWaypoints_00442baa:
        TEST eax, eax
    pathJoinWaypoints_00442bac:
        JNE pathJoinWaypoints_00442bba
    pathJoinWaypoints_00442bae:
        MOVZX eax, byte ptr [ebp - 0x3b]
    pathJoinWaypoints_00442bb2:
        TEST eax, eax
    pathJoinWaypoints_00442bb4:
        JE pathJoinWaypoints_00442e43
    pathJoinWaypoints_00442bba:
        INC ecx
    pathJoinWaypoints_00442bbb:
        MOV eax, dword ptr [ebp - 0x1c]
    pathJoinWaypoints_00442bbe:
        CMP ecx, dword ptr [esi + eax + 4]
    pathJoinWaypoints_00442bc2:
        JL pathJoinWaypoints_00442b75
    pathJoinWaypoints_00442bc4:
        MOV eax, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442bc7:
        MOV eax, dword ptr [eax + 4]
    pathJoinWaypoints_00442bca:
        MOV edx, dword ptr [ebp - 0x30]
    pathJoinWaypoints_00442bcd:
        INC edx
    pathJoinWaypoints_00442bce:
        CMP edx, eax
    pathJoinWaypoints_00442bd0:
        MOV dword ptr [ebp - 0x30], edx
    pathJoinWaypoints_00442bd3:
        JL pathJoinWaypoints_00442b4b
    pathJoinWaypoints_00442bd9:
        MOV eax, dword ptr [ebp - 0x2c]
    pathJoinWaypoints_00442bdc:
        CMP eax, -1
    pathJoinWaypoints_00442bdf:
        JE pathJoinWaypoints_00442ec0
    pathJoinWaypoints_00442be5:
        MOV edx, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442be8:
        MOV eax, dword ptr [ebp - 0x2c]
    pathJoinWaypoints_00442beb:
        CMP eax, edx
    pathJoinWaypoints_00442bed:
        JE pathJoinWaypoints_00442c80
    pathJoinWaypoints_00442bf3:
        CMP eax, -1
    pathJoinWaypoints_00442bf6:
        JE pathJoinWaypoints_00442c80
    pathJoinWaypoints_00442bfc:
        MOV eax, edx
    pathJoinWaypoints_00442bfe:
        CMP eax, -1
    pathJoinWaypoints_00442c01:
        JE pathJoinWaypoints_00442c80
    pathJoinWaypoints_00442c03:
        MOV ecx, offset pathRegistryString_009c4350
    pathJoinWaypoints_00442c08:
        MOV edx, 0x287
    pathJoinWaypoints_00442c0d:
        CALL pathDiagnosticContext
    pathJoinWaypoints_00442c12:
        ADD esp, -0x3c
    pathJoinWaypoints_00442c15:
        MOV eax, dword ptr [ebx + 8]
    pathJoinWaypoints_00442c18:
        MOV edx, dword ptr [eax]
    pathJoinWaypoints_00442c1a:
        MOV dword ptr [esp], offset pathRegistryString_009c4474
    pathJoinWaypoints_00442c21:
        MOV ecx, dword ptr [ebx + 0xc]
    pathJoinWaypoints_00442c24:
        MOV esi, dword ptr [ecx]
    pathJoinWaypoints_00442c26:
        MOV dword ptr [esp + 4], edx
    pathJoinWaypoints_00442c2a:
        MOV edi, dword ptr [ebx + 0x18]
    pathJoinWaypoints_00442c2d:
        MOV eax, dword ptr [ebx + 0x18]
    pathJoinWaypoints_00442c30:
        MOV dword ptr [esp + 8], esi
    pathJoinWaypoints_00442c34:
        FLD dword ptr [edi]
    pathJoinWaypoints_00442c36:
        FSTP qword ptr [esp + 0xc]
    pathJoinWaypoints_00442c3a:
        FLD dword ptr [eax + 4]
    pathJoinWaypoints_00442c3d:
        FSTP qword ptr [esp + 0x14]
    pathJoinWaypoints_00442c41:
        MOV eax, dword ptr [ebx + 0x18]
    pathJoinWaypoints_00442c44:
        FLD dword ptr [eax + 8]
    pathJoinWaypoints_00442c47:
        MOV eax, dword ptr [ebx + 0x1c]
    pathJoinWaypoints_00442c4a:
        FSTP qword ptr [esp + 0x1c]
    pathJoinWaypoints_00442c4e:
        FLD dword ptr [eax]
    pathJoinWaypoints_00442c50:
        FSTP qword ptr [esp + 0x24]
    pathJoinWaypoints_00442c54:
        MOV eax, dword ptr [ebx + 0x1c]
    pathJoinWaypoints_00442c57:
        FLD dword ptr [eax + 4]
    pathJoinWaypoints_00442c5a:
        MOV eax, dword ptr [ebx + 0x1c]
    pathJoinWaypoints_00442c5d:
        FSTP qword ptr [esp + 0x2c]
    pathJoinWaypoints_00442c61:
        FLD dword ptr [eax + 8]
    pathJoinWaypoints_00442c64:
        FSTP qword ptr [esp + 0x34]
    pathJoinWaypoints_00442c68:
        CALL pathDiagnostic
    pathJoinWaypoints_00442c6d:
        ADD esp, 0x3c
    pathJoinWaypoints_00442c70:
        MOV eax, dword ptr [ebx + 8]
    pathJoinWaypoints_00442c73:
        MOV edx, dword ptr [eax]
    pathJoinWaypoints_00442c75:
        MOV ecx, dword ptr [ebx + 0xc]
    pathJoinWaypoints_00442c78:
        MOV dword ptr [ebp - 0x2c], edx
    pathJoinWaypoints_00442c7b:
        MOV esi, dword ptr [ecx]
    pathJoinWaypoints_00442c7d:
        MOV dword ptr [ebp - 0x28], esi
    pathJoinWaypoints_00442c80:
        MOV eax, dword ptr [ebp - 0x2c]
    pathJoinWaypoints_00442c83:
        TEST eax, eax
    pathJoinWaypoints_00442c85:
        JL pathJoinWaypoints_00442e9f
    pathJoinWaypoints_00442c8b:
        MOV ecx, eax
    pathJoinWaypoints_00442c8d:
        LEA eax, [ecx + ecx]
    pathJoinWaypoints_00442c90:
        ADD eax, eax
    pathJoinWaypoints_00442c92:
        LEA esi, [eax + eax]
    pathJoinWaypoints_00442c95:
        ADD esi, esi
    pathJoinWaypoints_00442c97:
        ADD esi, esi
    pathJoinWaypoints_00442c99:
        SUB esi, eax
    pathJoinWaypoints_00442c9b:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442c9e:
        MOV edi, dword ptr [ebx + 0xc]
    pathJoinWaypoints_00442ca1:
        ADD esi, dword ptr [edx + 8]
    pathJoinWaypoints_00442ca4:
        MOV dword ptr [edi], ecx
    pathJoinWaypoints_00442ca6:
        MOV dword ptr [ebp - 0x48], esi
    pathJoinWaypoints_00442ca9:
        MOV eax, dword ptr [ebx + 0x10]
    pathJoinWaypoints_00442cac:
        MOV edx, dword ptr [ebx + 0x18]
    pathJoinWaypoints_00442caf:
        MOV dword ptr [ebp - 0x44], eax
    pathJoinWaypoints_00442cb2:
        XOR eax, eax
    pathJoinWaypoints_00442cb4:
        MOV dword ptr [ebp - 0x40], edx
    pathJoinWaypoints_00442cb7:
        MOV ecx, dword ptr [esi + 4]
    pathJoinWaypoints_00442cba:
        TEST ecx, ecx
    pathJoinWaypoints_00442cbc:
        MOV dword ptr [ebp - 0x24], ecx
    pathJoinWaypoints_00442cbf:
        JLE pathJoinWaypoints_00442cd8
    pathJoinWaypoints_00442cc1:
        MOV ecx, dword ptr [esi + 8]
    pathJoinWaypoints_00442cc4:
        MOV edx, dword ptr [ebx + 0x10]
    pathJoinWaypoints_00442cc7:
        CMP edx, dword ptr [ecx + eax*4]
    pathJoinWaypoints_00442cca:
        JE pathJoinWaypoints_00442d7e
    pathJoinWaypoints_00442cd0:
        INC eax
    pathJoinWaypoints_00442cd1:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442cd4:
        CMP eax, edx
    pathJoinWaypoints_00442cd6:
        JL pathJoinWaypoints_00442cc4
    pathJoinWaypoints_00442cd8:
        MOV eax, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442cdb:
        LEA edx, [eax + 1]
    pathJoinWaypoints_00442cde:
        MOV eax, dword ptr [esi]
    pathJoinWaypoints_00442ce0:
        CMP edx, eax
    pathJoinWaypoints_00442ce2:
        JG pathJoinWaypoints_00442cfc
    pathJoinWaypoints_00442ce4:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442ce7:
        ADD edx, edx
    pathJoinWaypoints_00442ce9:
        ADD edx, edx
    pathJoinWaypoints_00442ceb:
        ADD edx, dword ptr [esi + 8]
    pathJoinWaypoints_00442cee:
        MOV eax, dword ptr [ebp - 0x44]
    pathJoinWaypoints_00442cf1:
        MOV dword ptr [edx], eax
    pathJoinWaypoints_00442cf3:
        MOV edx, dword ptr [esi + 4]
    pathJoinWaypoints_00442cf6:
        INC edx
    pathJoinWaypoints_00442cf7:
        MOV dword ptr [esi + 4], edx
    pathJoinWaypoints_00442cfa:
        JMP pathJoinWaypoints_00442d5e
    pathJoinWaypoints_00442cfc:
        JLE pathJoinWaypoints_00442d1b
    pathJoinWaypoints_00442cfe:
        MOV ecx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442d01:
        ADD ecx, 8
    pathJoinWaypoints_00442d04:
        MOV eax, 0x80000001
    pathJoinWaypoints_00442d09:
        IMUL ecx
    pathJoinWaypoints_00442d0b:
        ADD edx, ecx
    pathJoinWaypoints_00442d0d:
        SAR edx, 2
    pathJoinWaypoints_00442d10:
        SAR ecx, 0x1f
    pathJoinWaypoints_00442d13:
        SUB edx, ecx
    pathJoinWaypoints_00442d15:
        ADD edx, edx
    pathJoinWaypoints_00442d17:
        ADD edx, edx
    pathJoinWaypoints_00442d19:
        ADD edx, edx
    pathJoinWaypoints_00442d1b:
        MOV ecx, dword ptr [esi + 0xc]
    pathJoinWaypoints_00442d1e:
        ADD edx, edx
    pathJoinWaypoints_00442d20:
        ADD edx, edx
    pathJoinWaypoints_00442d22:
        MOV dword ptr [ebp - 0x28], ecx
    pathJoinWaypoints_00442d25:
        MOV eax, dword ptr [ecx]
    pathJoinWaypoints_00442d27:
        PUSH edx
    pathJoinWaypoints_00442d28:
        PUSH dword ptr [esi + 8]
    pathJoinWaypoints_00442d2b:
        CALL dword ptr [eax + 0x20]
    pathJoinWaypoints_00442d2e:
        MOV edi, eax
    pathJoinWaypoints_00442d30:
        MOV ecx, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442d33:
        MOV edx, dword ptr [ecx]
    pathJoinWaypoints_00442d35:
        PUSH edi
    pathJoinWaypoints_00442d36:
        CALL dword ptr [edx + 8]
    pathJoinWaypoints_00442d39:
        TEST edi, edi
    pathJoinWaypoints_00442d3b:
        JE pathJoinWaypoints_00442e7c
    pathJoinWaypoints_00442d41:
        SHR eax, 2
    pathJoinWaypoints_00442d44:
        MOV edx, dword ptr [esi + 4]
    pathJoinWaypoints_00442d47:
        MOV dword ptr [esi], eax
    pathJoinWaypoints_00442d49:
        MOV dword ptr [esi + 8], edi
    pathJoinWaypoints_00442d4c:
        ADD edx, edx
    pathJoinWaypoints_00442d4e:
        ADD edx, edx
    pathJoinWaypoints_00442d50:
        ADD edx, edi
    pathJoinWaypoints_00442d52:
        MOV eax, dword ptr [ebp - 0x44]
    pathJoinWaypoints_00442d55:
        MOV dword ptr [edx], eax
    pathJoinWaypoints_00442d57:
        MOV edx, dword ptr [esi + 4]
    pathJoinWaypoints_00442d5a:
        INC edx
    pathJoinWaypoints_00442d5b:
        MOV dword ptr [esi + 4], edx
    pathJoinWaypoints_00442d5e:
        MOV edx, dword ptr [ebp - 0x48]
    pathJoinWaypoints_00442d61:
        MOV eax, dword ptr [ebp - 0x40]
    pathJoinWaypoints_00442d64:
        FLD dword ptr [edx + 0x10]
    pathJoinWaypoints_00442d67:
        FADD dword ptr [eax]
    pathJoinWaypoints_00442d69:
        FSTP dword ptr [edx + 0x10]
    pathJoinWaypoints_00442d6c:
        FLD dword ptr [edx + 0x14]
    pathJoinWaypoints_00442d6f:
        FADD dword ptr [eax + 4]
    pathJoinWaypoints_00442d72:
        FSTP dword ptr [edx + 0x14]
    pathJoinWaypoints_00442d75:
        FLD dword ptr [edx + 0x18]
    pathJoinWaypoints_00442d78:
        FADD dword ptr [eax + 8]
    pathJoinWaypoints_00442d7b:
        FSTP dword ptr [edx + 0x18]
    pathJoinWaypoints_00442d7e:
        MOV dword ptr [ebp - 0x58], esi
    pathJoinWaypoints_00442d81:
        MOV eax, dword ptr [ebx + 0x14]
    pathJoinWaypoints_00442d84:
        MOV edx, dword ptr [ebx + 0x1c]
    pathJoinWaypoints_00442d87:
        MOV dword ptr [ebp - 0x54], eax
    pathJoinWaypoints_00442d8a:
        XOR edi, edi
    pathJoinWaypoints_00442d8c:
        MOV dword ptr [ebp - 0x50], edx
    pathJoinWaypoints_00442d8f:
        MOV ecx, dword ptr [esi + 4]
    pathJoinWaypoints_00442d92:
        TEST ecx, ecx
    pathJoinWaypoints_00442d94:
        JLE pathJoinWaypoints_00442daa
    pathJoinWaypoints_00442d96:
        MOV edx, dword ptr [esi + 8]
    pathJoinWaypoints_00442d99:
        MOV eax, dword ptr [ebx + 0x14]
    pathJoinWaypoints_00442d9c:
        CMP eax, dword ptr [edx + edi*4]
    pathJoinWaypoints_00442d9f:
        JE pathJoinWaypoints_00442e43
    pathJoinWaypoints_00442da5:
        INC edi
    pathJoinWaypoints_00442da6:
        CMP edi, ecx
    pathJoinWaypoints_00442da8:
        JL pathJoinWaypoints_00442d99
    pathJoinWaypoints_00442daa:
        LEA edx, [ecx + 1]
    pathJoinWaypoints_00442dad:
        MOV eax, dword ptr [esi]
    pathJoinWaypoints_00442daf:
        CMP edx, eax
    pathJoinWaypoints_00442db1:
        JG pathJoinWaypoints_00442dc8
    pathJoinWaypoints_00442db3:
        ADD ecx, ecx
    pathJoinWaypoints_00442db5:
        ADD ecx, ecx
    pathJoinWaypoints_00442db7:
        ADD ecx, dword ptr [esi + 8]
    pathJoinWaypoints_00442dba:
        MOV eax, dword ptr [ebp - 0x54]
    pathJoinWaypoints_00442dbd:
        MOV dword ptr [ecx], eax
    pathJoinWaypoints_00442dbf:
        MOV edx, dword ptr [esi + 4]
    pathJoinWaypoints_00442dc2:
        INC edx
    pathJoinWaypoints_00442dc3:
        MOV dword ptr [esi + 4], edx
    pathJoinWaypoints_00442dc6:
        JMP pathJoinWaypoints_00442e23
    pathJoinWaypoints_00442dc8:
        JLE pathJoinWaypoints_00442de4
    pathJoinWaypoints_00442dca:
        ADD ecx, 8
    pathJoinWaypoints_00442dcd:
        MOV eax, 0x80000001
    pathJoinWaypoints_00442dd2:
        IMUL ecx
    pathJoinWaypoints_00442dd4:
        ADD edx, ecx
    pathJoinWaypoints_00442dd6:
        SAR edx, 2
    pathJoinWaypoints_00442dd9:
        SAR ecx, 0x1f
    pathJoinWaypoints_00442ddc:
        SUB edx, ecx
    pathJoinWaypoints_00442dde:
        ADD edx, edx
    pathJoinWaypoints_00442de0:
        ADD edx, edx
    pathJoinWaypoints_00442de2:
        ADD edx, edx
    pathJoinWaypoints_00442de4:
        MOV ecx, dword ptr [esi + 0xc]
    pathJoinWaypoints_00442de7:
        ADD edx, edx
    pathJoinWaypoints_00442de9:
        ADD edx, edx
    pathJoinWaypoints_00442deb:
        MOV dword ptr [ebp - 0x28], ecx
    pathJoinWaypoints_00442dee:
        MOV eax, dword ptr [ecx]
    pathJoinWaypoints_00442df0:
        PUSH edx
    pathJoinWaypoints_00442df1:
        PUSH dword ptr [esi + 8]
    pathJoinWaypoints_00442df4:
        CALL dword ptr [eax + 0x20]
    pathJoinWaypoints_00442df7:
        MOV edi, eax
    pathJoinWaypoints_00442df9:
        MOV ecx, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442dfc:
        MOV edx, dword ptr [ecx]
    pathJoinWaypoints_00442dfe:
        PUSH edi
    pathJoinWaypoints_00442dff:
        CALL dword ptr [edx + 8]
    pathJoinWaypoints_00442e02:
        TEST edi, edi
    pathJoinWaypoints_00442e04:
        JE pathJoinWaypoints_00442e5c
    pathJoinWaypoints_00442e06:
        SHR eax, 2
    pathJoinWaypoints_00442e09:
        MOV edx, dword ptr [esi + 4]
    pathJoinWaypoints_00442e0c:
        MOV dword ptr [esi], eax
    pathJoinWaypoints_00442e0e:
        MOV dword ptr [esi + 8], edi
    pathJoinWaypoints_00442e11:
        ADD edx, edx
    pathJoinWaypoints_00442e13:
        ADD edx, edx
    pathJoinWaypoints_00442e15:
        ADD edx, edi
    pathJoinWaypoints_00442e17:
        MOV eax, dword ptr [ebp - 0x54]
    pathJoinWaypoints_00442e1a:
        MOV dword ptr [edx], eax
    pathJoinWaypoints_00442e1c:
        MOV edx, dword ptr [esi + 4]
    pathJoinWaypoints_00442e1f:
        INC edx
    pathJoinWaypoints_00442e20:
        MOV dword ptr [esi + 4], edx
    pathJoinWaypoints_00442e23:
        MOV edx, dword ptr [ebp - 0x58]
    pathJoinWaypoints_00442e26:
        MOV eax, dword ptr [ebp - 0x50]
    pathJoinWaypoints_00442e29:
        FLD dword ptr [edx + 0x10]
    pathJoinWaypoints_00442e2c:
        FADD dword ptr [eax]
    pathJoinWaypoints_00442e2e:
        FSTP dword ptr [edx + 0x10]
    pathJoinWaypoints_00442e31:
        FLD dword ptr [edx + 0x14]
    pathJoinWaypoints_00442e34:
        FADD dword ptr [eax + 4]
    pathJoinWaypoints_00442e37:
        FSTP dword ptr [edx + 0x14]
    pathJoinWaypoints_00442e3a:
        FLD dword ptr [edx + 0x18]
    pathJoinWaypoints_00442e3d:
        FADD dword ptr [eax + 8]
    pathJoinWaypoints_00442e40:
        FSTP dword ptr [edx + 0x18]
    pathJoinWaypoints_00442e43:
        MOV edi, dword ptr [ebp - 0x38]
    pathJoinWaypoints_00442e46:
        MOV esi, dword ptr [ebp - 0x34]
    pathJoinWaypoints_00442e49:
    pathJoinWaypoints_00442e4c:
    pathJoinWaypoints_00442e53:
        MOV esp, ebp
    pathJoinWaypoints_00442e55:
        POP ebp
    pathJoinWaypoints_00442e56:
        MOV esp, ebx
    pathJoinWaypoints_00442e58:
        POP ebx
    pathJoinWaypoints_00442e59:
        RET 0x18
    pathJoinWaypoints_00442e5c:
        LEA ecx, [esi + 8]
    pathJoinWaypoints_00442e5f:
        LEA edi, [esi + 4]
    pathJoinWaypoints_00442e62:
        LEA eax, [ebp - 0x54]
    pathJoinWaypoints_00442e65:
        PUSH 8
    pathJoinWaypoints_00442e67:
        MOV edx, esi
    pathJoinWaypoints_00442e69:
        PUSH eax
    pathJoinWaypoints_00442e6a:
        PUSH 4
    pathJoinWaypoints_00442e6c:
        PUSH 1
    pathJoinWaypoints_00442e6e:
        PUSH dword ptr [esi + 4]
    pathJoinWaypoints_00442e71:
        PUSH dword ptr [esi + 0xc]
    pathJoinWaypoints_00442e74:
        PUSH edi
    pathJoinWaypoints_00442e75:
        CALL pathInsert
    pathJoinWaypoints_00442e7a:
        JMP pathJoinWaypoints_00442e23
    pathJoinWaypoints_00442e7c:
        LEA ecx, [esi + 8]
    pathJoinWaypoints_00442e7f:
        LEA edi, [esi + 4]
    pathJoinWaypoints_00442e82:
        LEA eax, [ebp - 0x44]
    pathJoinWaypoints_00442e85:
        PUSH 8
    pathJoinWaypoints_00442e87:
        MOV edx, esi
    pathJoinWaypoints_00442e89:
        PUSH eax
    pathJoinWaypoints_00442e8a:
        PUSH 4
    pathJoinWaypoints_00442e8c:
        PUSH 1
    pathJoinWaypoints_00442e8e:
        PUSH dword ptr [esi + 4]
    pathJoinWaypoints_00442e91:
        PUSH dword ptr [esi + 0xc]
    pathJoinWaypoints_00442e94:
        PUSH edi
    pathJoinWaypoints_00442e95:
        CALL pathInsert
    pathJoinWaypoints_00442e9a:
        JMP pathJoinWaypoints_00442d5e
    pathJoinWaypoints_00442e9f:
        MOV edi, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442ea2:
        LEA eax, [edi + edi]
    pathJoinWaypoints_00442ea5:
        ADD eax, eax
    pathJoinWaypoints_00442ea7:
        LEA esi, [eax + eax]
    pathJoinWaypoints_00442eaa:
        ADD esi, esi
    pathJoinWaypoints_00442eac:
        ADD esi, esi
    pathJoinWaypoints_00442eae:
        SUB esi, eax
    pathJoinWaypoints_00442eb0:
        MOV ecx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442eb3:
        MOV eax, dword ptr [ebx + 8]
    pathJoinWaypoints_00442eb6:
        ADD esi, dword ptr [ecx + 8]
    pathJoinWaypoints_00442eb9:
        MOV dword ptr [eax], edi
    pathJoinWaypoints_00442ebb:
        JMP pathJoinWaypoints_00442ca6
    pathJoinWaypoints_00442ec0:
        MOV eax, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442ec3:
        CMP eax, -1
    pathJoinWaypoints_00442ec6:
        JNE pathJoinWaypoints_00442be5
    pathJoinWaypoints_00442ecc:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442ecf:
        MOV eax, dword ptr [edx + 4]
    pathJoinWaypoints_00442ed2:
        MOV edx, dword ptr [edx]
    pathJoinWaypoints_00442ed4:
        MOV dword ptr [ebp - 0x28], eax
    pathJoinWaypoints_00442ed7:
        LEA eax, [eax + 1]
    pathJoinWaypoints_00442eda:
        CMP eax, edx
    pathJoinWaypoints_00442edc:
        JG pathJoinWaypoints_00442ee9
    pathJoinWaypoints_00442ede:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442ee1:
        MOV esi, dword ptr [edx + 8]
    pathJoinWaypoints_00442ee4:
        MOV dword ptr [edx + 4], eax
    pathJoinWaypoints_00442ee7:
        JMP pathJoinWaypoints_00442f51
    pathJoinWaypoints_00442ee9:
        ADD edx, 8
    pathJoinWaypoints_00442eec:
        CMP eax, edx
    pathJoinWaypoints_00442eee:
        JG pathJoinWaypoints_00442ef2
    pathJoinWaypoints_00442ef0:
        MOV eax, edx
    pathJoinWaypoints_00442ef2:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442ef5:
        MOV ecx, dword ptr [edx + 0xc]
    pathJoinWaypoints_00442ef8:
        MOV dword ptr [ebp - 0x28], ecx
    pathJoinWaypoints_00442efb:
        MOV edi, dword ptr [edx + 8]
    pathJoinWaypoints_00442efe:
        ADD eax, eax
    pathJoinWaypoints_00442f00:
        MOV dword ptr [ebp - 0x2c], edi
    pathJoinWaypoints_00442f03:
        ADD eax, eax
    pathJoinWaypoints_00442f05:
        LEA esi, [eax + eax]
    pathJoinWaypoints_00442f08:
        ADD esi, esi
    pathJoinWaypoints_00442f0a:
        ADD esi, esi
    pathJoinWaypoints_00442f0c:
        SUB esi, eax
    pathJoinWaypoints_00442f0e:
        MOV eax, dword ptr [ecx]
    pathJoinWaypoints_00442f10:
        PUSH esi
    pathJoinWaypoints_00442f11:
        PUSH edi
    pathJoinWaypoints_00442f12:
        CALL dword ptr [eax + 0x1c]
    pathJoinWaypoints_00442f15:
        MOV dword ptr [ebp - 0x30], eax
    pathJoinWaypoints_00442f18:
        MOV ecx, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442f1b:
        MOV edx, dword ptr [ecx]
    pathJoinWaypoints_00442f1d:
        MOV eax, edi
    pathJoinWaypoints_00442f1f:
        PUSH eax
    pathJoinWaypoints_00442f20:
        CALL dword ptr [edx + 8]
    pathJoinWaypoints_00442f23:
        MOV edx, eax
    pathJoinWaypoints_00442f25:
        MOV esi, dword ptr [ebp - 0x30]
    pathJoinWaypoints_00442f28:
        AND esi, 0xff
    pathJoinWaypoints_00442f2e:
        TEST esi, esi
    pathJoinWaypoints_00442f30:
        JE pathJoinWaypoints_00442fc1
    pathJoinWaypoints_00442f36:
        MOV ecx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442f39:
        MOV edi, dword ptr [ecx + 4]
    pathJoinWaypoints_00442f3c:
        SHR edx, 2
    pathJoinWaypoints_00442f3f:
        MOV dword ptr [ebp - 0x28], edi
    pathJoinWaypoints_00442f42:
        MOV eax, 0x24924925
    pathJoinWaypoints_00442f47:
        MUL edx
    pathJoinWaypoints_00442f49:
        MOV dword ptr [ecx], edx
    pathJoinWaypoints_00442f4b:
        MOV dword ptr [ecx + 8], esi
    pathJoinWaypoints_00442f4e:
        INC dword ptr [ecx + 4]
    pathJoinWaypoints_00442f51:
        MOV eax, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442f54:
        LEA ecx, [eax + 1]
    pathJoinWaypoints_00442f57:
        MOV dword ptr [ebp - 0x30], ecx
    pathJoinWaypoints_00442f5a:
        CMP eax, ecx
    pathJoinWaypoints_00442f5c:
        JGE pathJoinWaypoints_00442f9f
    pathJoinWaypoints_00442f5e:
        LEA ecx, [eax + eax]
    pathJoinWaypoints_00442f61:
        ADD ecx, ecx
    pathJoinWaypoints_00442f63:
        LEA edi, [ecx + ecx]
    pathJoinWaypoints_00442f66:
        ADD edi, edi
    pathJoinWaypoints_00442f68:
        ADD edi, edi
    pathJoinWaypoints_00442f6a:
        SUB edi, ecx
    pathJoinWaypoints_00442f6c:
        ADD edi, esi
    pathJoinWaypoints_00442f6e:
        MOV dword ptr [ebp - 0x2c], edi
    pathJoinWaypoints_00442f71:
        JE pathJoinWaypoints_00442f97
    pathJoinWaypoints_00442f73:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathJoinWaypoints_00442f79:
        XOR edx, edx
    pathJoinWaypoints_00442f7b:
        MOV dword ptr [edi + 8], edx
    pathJoinWaypoints_00442f7e:
        XOR esi, esi
    pathJoinWaypoints_00442f80:
        MOV dword ptr [edi + 4], edx
    pathJoinWaypoints_00442f83:
        MOV dword ptr [edi], edx
    pathJoinWaypoints_00442f85:
        MOV dword ptr [edi + 0xc], ecx
    pathJoinWaypoints_00442f88:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442f8b:
        MOV dword ptr [edi + 0x10], esi
    pathJoinWaypoints_00442f8e:
        MOV dword ptr [edi + 0x14], esi
    pathJoinWaypoints_00442f91:
        MOV dword ptr [edi + 0x18], esi
    pathJoinWaypoints_00442f94:
        MOV esi, dword ptr [edx + 8]
    pathJoinWaypoints_00442f97:
        INC eax
    pathJoinWaypoints_00442f98:
        MOV ecx, dword ptr [ebp - 0x30]
    pathJoinWaypoints_00442f9b:
        CMP eax, ecx
    pathJoinWaypoints_00442f9d:
        JL pathJoinWaypoints_00442f5e
    pathJoinWaypoints_00442f9f:
        MOV eax, dword ptr [ebp - 0x28]
    pathJoinWaypoints_00442fa2:
        LEA ecx, [eax + eax]
    pathJoinWaypoints_00442fa5:
        ADD ecx, ecx
    pathJoinWaypoints_00442fa7:
        LEA edi, [ecx + ecx]
    pathJoinWaypoints_00442faa:
        ADD edi, edi
    pathJoinWaypoints_00442fac:
        ADD edi, edi
    pathJoinWaypoints_00442fae:
        SUB edi, ecx
    pathJoinWaypoints_00442fb0:
        ADD esi, edi
    pathJoinWaypoints_00442fb2:
        MOV ecx, dword ptr [ebx + 8]
    pathJoinWaypoints_00442fb5:
        MOV dword ptr [ecx], eax
    pathJoinWaypoints_00442fb7:
        MOV ecx, dword ptr [ebx + 0xc]
    pathJoinWaypoints_00442fba:
        MOV dword ptr [ecx], eax
    pathJoinWaypoints_00442fbc:
        JMP pathJoinWaypoints_00442ca6
    pathJoinWaypoints_00442fc1:
        MOV edx, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442fc4:
        LEA ecx, [edx + 8]
    pathJoinWaypoints_00442fc7:
        LEA eax, [edx + 4]
    pathJoinWaypoints_00442fca:
        PUSH 8
    pathJoinWaypoints_00442fcc:
        PUSH 0
    pathJoinWaypoints_00442fce:
        PUSH 0x1c
    pathJoinWaypoints_00442fd0:
        PUSH 1
    pathJoinWaypoints_00442fd2:
        PUSH dword ptr [edx + 4]
    pathJoinWaypoints_00442fd5:
        PUSH dword ptr [edx + 0xc]
    pathJoinWaypoints_00442fd8:
        PUSH eax
    pathJoinWaypoints_00442fd9:
        CALL pathInsert
    pathJoinWaypoints_00442fde:
        MOV dword ptr [ebp - 0x28], eax
    pathJoinWaypoints_00442fe1:
        TEST eax, eax
    pathJoinWaypoints_00442fe3:
        JL pathJoinWaypoints_00442ff0
    pathJoinWaypoints_00442fe5:
        MOV eax, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442fe8:
        MOV esi, dword ptr [eax + 8]
    pathJoinWaypoints_00442feb:
        JMP pathJoinWaypoints_00442f51
    pathJoinWaypoints_00442ff0:
        MOV eax, dword ptr [ebp - 0x24]
    pathJoinWaypoints_00442ff3:
        MOV esi, dword ptr [eax + 8]
    pathJoinWaypoints_00442ff6:
        JMP pathJoinWaypoints_00442f9f
    pathJoinWaypoints_00442ff8:
        ADD dword ptr [ebp - 0x24], 0x68
    pathJoinWaypoints_00442ffc:
        JMP pathJoinWaypoints_00442bd9
    pathJoinWaypoints_00443001:
        MOV eax, dword ptr [ebx + 0xc]
    pathJoinWaypoints_00443004:
        MOV edx, dword ptr [eax]
    pathJoinWaypoints_00443006:
        MOV dword ptr [ebp - 0x28], edx
    pathJoinWaypoints_00443009:
        ADD dword ptr [ebp - 0x24], 0x68
    pathJoinWaypoints_0044300d:
        JMP pathJoinWaypoints_00442bd9
    }
}
__declspec(naked) void __fastcall pathDestroyTable(void*) { //0044301c
    __asm {
    pathDestroyTable_0044301c:
        MOV eax, dword ptr [ecx + 8]
    pathDestroyTable_0044301f:
        TEST eax, eax
    pathDestroyTable_00443021:
        JE pathDestroyTable_0044302c
    pathDestroyTable_00443023:
        MOV ecx, dword ptr [ecx + 0xc]
    pathDestroyTable_00443026:
        MOV edx, dword ptr [ecx]
    pathDestroyTable_00443028:
        PUSH eax
    pathDestroyTable_00443029:
        CALL dword ptr [edx + 0x24]
    pathDestroyTable_0044302c:
        RET
    }
}
__declspec(naked) void __fastcall pathMapCheckpointsBody(NativeCarPlayerPathRegistry*, PathKernelLifetime*) { //00443030
    __asm {
    pathMapCheckpointsBody_00443030:
        PUSH ebx
    pathMapCheckpointsBody_00443031:
        MOV ebx, esp
    pathMapCheckpointsBody_00443033:
        AND esp, 0xfffffff8
    pathMapCheckpointsBody_00443036:
        PUSH ebp
    pathMapCheckpointsBody_00443037:
        PUSH ebp
    pathMapCheckpointsBody_00443038:
        MOV ebp, dword ptr [ebx + 4]
    pathMapCheckpointsBody_0044303b:
        MOV dword ptr [esp + 4], ebp
    pathMapCheckpointsBody_0044303f:
        MOV ebp, esp
    pathMapCheckpointsBody_00443041:
    pathMapCheckpointsBody_00443043:
    pathMapCheckpointsBody_00443048:
    pathMapCheckpointsBody_0044304e:
    pathMapCheckpointsBody_0044304f:
    pathMapCheckpointsBody_00443056:
        SUB esp, 108
        MOV dword ptr [ebp - 4], 0xffffffff
        MOV dword ptr [ebp - 108], edx
    pathMapCheckpointsBody_00443059:
        MOV dword ptr [ebp - 0x10], esp
    pathMapCheckpointsBody_0044305c:
        MOV dword ptr [ebp - 0x14], ebx
    pathMapCheckpointsBody_0044305f:
        MOV dword ptr [ebp - 0x38], edi
    pathMapCheckpointsBody_00443062:
        MOV dword ptr [ebp - 0x34], esi
    pathMapCheckpointsBody_00443065:
        CMP dword ptr [ecx + 0x14], 0
    pathMapCheckpointsBody_00443069:
        MOV dword ptr [ebp - 0x18], ecx
    pathMapCheckpointsBody_0044306c:
        JNE pathMapCheckpointsBody_0044307f
    pathMapCheckpointsBody_0044306e:
    pathMapCheckpointsBody_00443071:
    pathMapCheckpointsBody_00443078:
        MOV esp, ebp
    pathMapCheckpointsBody_0044307a:
        POP ebp
    pathMapCheckpointsBody_0044307b:
        MOV esp, ebx
    pathMapCheckpointsBody_0044307d:
        POP ebx
    pathMapCheckpointsBody_0044307e:
        RET
    pathMapCheckpointsBody_0044307f:
        MOV edx, dword ptr [pathDefaultAllocator]
    pathMapCheckpointsBody_00443085:
        MOV eax, 0
    pathMapCheckpointsBody_0044308a:
        MOV dword ptr [ebp - 0x60], eax
    pathMapCheckpointsBody_0044308d:
        MOV dword ptr [ebp - 0x64], eax
    pathMapCheckpointsBody_00443090:
        MOV dword ptr [ebp - 0x68], eax
    pathMapCheckpointsBody_00443093:
        MOV dword ptr [ebp - 0x5c], edx
    pathMapCheckpointsBody_00443096:
        MOV dword ptr [ebp - 4], 0
    pathMapCheckpointsBody_0044309d:
        MOV eax, ecx
    pathMapCheckpointsBody_0044309f:
        MOV edi, dword ptr [eax + 0x14]
    pathMapCheckpointsBody_004430a2:
        CMP edi, dword ptr [ebp - 0x68]
    pathMapCheckpointsBody_004430a5:
        JG pathMapCheckpointsBody_004430ac
    pathMapCheckpointsBody_004430a7:
        MOV dword ptr [ebp - 0x64], edi
    pathMapCheckpointsBody_004430aa:
        JMP pathMapCheckpointsBody_004430e5
    pathMapCheckpointsBody_004430ac:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathMapCheckpointsBody_004430af:
        LEA eax, [edi + edi]
    pathMapCheckpointsBody_004430b2:
        ADD eax, eax
    pathMapCheckpointsBody_004430b4:
        MOV dword ptr [ebp - 0x30], ecx
    pathMapCheckpointsBody_004430b7:
        MOV edx, dword ptr [ecx]
    pathMapCheckpointsBody_004430b9:
        PUSH eax
    pathMapCheckpointsBody_004430ba:
        PUSH dword ptr [ebp - 0x60]
    pathMapCheckpointsBody_004430bd:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x20]
    pathMapCheckpointsBody_004430c0:
        MOV esi, eax
    pathMapCheckpointsBody_004430c2:
        MOV ecx, dword ptr [ebp - 0x30]
    pathMapCheckpointsBody_004430c5:
        MOV edx, dword ptr [ecx]
    pathMapCheckpointsBody_004430c7:
        PUSH esi
    pathMapCheckpointsBody_004430c8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathMapCheckpointsBody_004430cb:
        TEST esi, esi
    pathMapCheckpointsBody_004430cd:
        JE pathMapCheckpointsBody_0044349e
    pathMapCheckpointsBody_004430d3:
        MOV dword ptr [ebp - 0x64], edi
    pathMapCheckpointsBody_004430d6:
        SHR eax, 2
    pathMapCheckpointsBody_004430d9:
        MOV dword ptr [ebp - 0x68], eax
    pathMapCheckpointsBody_004430dc:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004430df:
        MOV edi, dword ptr [eax + 0x14]
    pathMapCheckpointsBody_004430e2:
        MOV dword ptr [ebp - 0x60], esi
    pathMapCheckpointsBody_004430e5:
        XOR eax, eax
    pathMapCheckpointsBody_004430e7:
        TEST edi, edi
    pathMapCheckpointsBody_004430e9:
        MOV dword ptr [ebp - 0x28], eax
    pathMapCheckpointsBody_004430ec:
        JLE pathMapCheckpointsBody_004433fc
    pathMapCheckpointsBody_004430f2:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004430f5:
        MOV ecx, dword ptr [eax + 0x18]
    pathMapCheckpointsBody_004430f8:
        MOV edx, dword ptr [ebp - 0x28]
    pathMapCheckpointsBody_004430fb:
        LEA esi, [edx + edx*4]
    pathMapCheckpointsBody_004430fe:
        ADD esi, esi
    pathMapCheckpointsBody_00443100:
        ADD esi, esi
    pathMapCheckpointsBody_00443102:
        SUB esi, edx
    pathMapCheckpointsBody_00443104:
        MOV edi, 0xffffffff
    pathMapCheckpointsBody_00443109:
        CMP dword ptr [eax + 4], 0
    pathMapCheckpointsBody_0044310d:
        MOV dword ptr [ebp - 0x2c], esi
    pathMapCheckpointsBody_00443110:
        FLD dword ptr [ecx + esi*8 + 0x24]
    pathMapCheckpointsBody_00443114:
        FADD dword ptr [ecx + esi*8 + 0x30]
    pathMapCheckpointsBody_00443118:
        FLD dword ptr [ecx + esi*8 + 0x28]
    pathMapCheckpointsBody_0044311c:
        FADD dword ptr [ecx + esi*8 + 0x34]
    pathMapCheckpointsBody_00443120:
        FLD dword ptr [ecx + esi*8 + 0x2c]
    pathMapCheckpointsBody_00443124:
        FADD dword ptr [ecx + esi*8 + 0x38]
    pathMapCheckpointsBody_00443128:
        FLD dword ptr [pathRegistryLiteral_008f9d5c]
    pathMapCheckpointsBody_0044312e:
        FMUL st(3), st(0)
    pathMapCheckpointsBody_00443130:
        FMUL st(2), st(0)
    pathMapCheckpointsBody_00443132:
        FMULP st(1), st(0)
    pathMapCheckpointsBody_00443134:
        FXCH st(2)
    pathMapCheckpointsBody_00443136:
        FSTP dword ptr [ebp - 0x44]
    pathMapCheckpointsBody_00443139:
        FSTP dword ptr [ebp - 0x40]
    pathMapCheckpointsBody_0044313c:
        FSTP dword ptr [ebp - 0x3c]
    pathMapCheckpointsBody_0044313f:
        MOV dword ptr [ebp - 0x1c], edi
    pathMapCheckpointsBody_00443142:
        FLD dword ptr [pathRegistryLiteral_008f9d60]
    pathMapCheckpointsBody_00443148:
        MOV edi, 0
    pathMapCheckpointsBody_0044314d:
        FSTP dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_00443150:
        JLE pathMapCheckpointsBody_004431bb
    pathMapCheckpointsBody_00443152:
        LEA esi, [edi + edi]
    pathMapCheckpointsBody_00443155:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443158:
        MOV eax, dword ptr [edx + 8]
    pathMapCheckpointsBody_0044315b:
        MOV ecx, dword ptr [eax + edi*4]
    pathMapCheckpointsBody_0044315e:
        MOV eax, dword ptr [ecx]
    pathMapCheckpointsBody_00443160:
        LEA edx, [ebp - 0x44]
    pathMapCheckpointsBody_00443163:
        PUSH edx
    pathMapCheckpointsBody_00443164:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x14]
    pathMapCheckpointsBody_00443167:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044316a:
        MOV edx, dword ptr [eax + 8]
    pathMapCheckpointsBody_0044316d:
        MOV ecx, dword ptr [edx + esi*2]
    pathMapCheckpointsBody_00443170:
        MOV eax, dword ptr [ecx]
    pathMapCheckpointsBody_00443172:
        ADD esp, -8
    pathMapCheckpointsBody_00443175:
        LEA esi, [ebp - 0x50]
    pathMapCheckpointsBody_00443178:
        MOV dword ptr [esp], esi
    pathMapCheckpointsBody_0044317b:
        FSTP dword ptr [esp + 4]
    pathMapCheckpointsBody_0044317f:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathMapCheckpointsBody_00443182:
        FLD dword ptr [ebp - 0x50]
    pathMapCheckpointsBody_00443185:
        FSUB dword ptr [ebp - 0x44]
    pathMapCheckpointsBody_00443188:
        FLD dword ptr [ebp - 0x4c]
    pathMapCheckpointsBody_0044318b:
        FXCH st(1)
    pathMapCheckpointsBody_0044318d:
        FMUL st(0), st(0)
    pathMapCheckpointsBody_0044318f:
        FXCH st(1)
    pathMapCheckpointsBody_00443191:
        FSUB dword ptr [ebp - 0x40]
    pathMapCheckpointsBody_00443194:
        FMUL st(0), st(0)
    pathMapCheckpointsBody_00443196:
        FADDP st(1), st(0)
    pathMapCheckpointsBody_00443198:
        FLD dword ptr [ebp - 0x48]
    pathMapCheckpointsBody_0044319b:
        FSUB dword ptr [ebp - 0x3c]
    pathMapCheckpointsBody_0044319e:
        FMUL st(0), st(0)
    pathMapCheckpointsBody_004431a0:
        FADDP st(1), st(0)
    pathMapCheckpointsBody_004431a2:
        FCOM dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_004431a5:
        FNSTSW ax
    pathMapCheckpointsBody_004431a7:
        SAHF
    pathMapCheckpointsBody_004431a8:
        JAE pathMapCheckpointsBody_004431b0
    pathMapCheckpointsBody_004431aa:
        FST dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_004431ad:
        MOV dword ptr [ebp - 0x1c], edi
    pathMapCheckpointsBody_004431b0:
        FSTP st(0)
    pathMapCheckpointsBody_004431b2:
        INC edi
    pathMapCheckpointsBody_004431b3:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004431b6:
        CMP edi, dword ptr [eax + 4]
    pathMapCheckpointsBody_004431b9:
        JL pathMapCheckpointsBody_00443152
    pathMapCheckpointsBody_004431bb:
        MOV edi, dword ptr [ebp - 0x1c]
    pathMapCheckpointsBody_004431be:
        LEA esi, [edi + edi]
    pathMapCheckpointsBody_004431c1:
        ADD esi, esi
    pathMapCheckpointsBody_004431c3:
        MOV dword ptr [ebp - 0x30], esi
    pathMapCheckpointsBody_004431c6:
        MOV edx, dword ptr [eax + 8]
    pathMapCheckpointsBody_004431c9:
        MOV esi, dword ptr [edx + edi*4]
    pathMapCheckpointsBody_004431cc:
        MOV edx, dword ptr [esi]
    pathMapCheckpointsBody_004431ce:
        LEA eax, [ebp - 0x44]
    pathMapCheckpointsBody_004431d1:
        PUSH eax
    pathMapCheckpointsBody_004431d2:
        MOV ecx, esi
    pathMapCheckpointsBody_004431d4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x14]
    pathMapCheckpointsBody_004431d7:
        FSTP dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_004431da:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004431dd:
        MOV edi, dword ptr [edx + 0x18]
    pathMapCheckpointsBody_004431e0:
        MOV eax, dword ptr [ebp - 0x2c]
    pathMapCheckpointsBody_004431e3:
        MOV dword ptr [ebp - 0x24], edi
    pathMapCheckpointsBody_004431e6:
        FLD dword ptr [edi + eax*8 + 0x68]
    pathMapCheckpointsBody_004431ea:
        FMUL dword ptr [pathRegistryLiteral_008f9d5c]
    pathMapCheckpointsBody_004431f0:
        FADD dword ptr [edi + eax*8 + 0x60]
    pathMapCheckpointsBody_004431f4:
        FLD dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_004431f7:
        FCOMPP
    pathMapCheckpointsBody_004431f9:
        FNSTSW ax
    pathMapCheckpointsBody_004431fb:
        SAHF
    pathMapCheckpointsBody_004431fc:
        JBE pathMapCheckpointsBody_004433e9
    pathMapCheckpointsBody_00443202:
        MOV eax, dword ptr [esi]
    pathMapCheckpointsBody_00443204:
        MOV ecx, esi
    pathMapCheckpointsBody_00443206:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathMapCheckpointsBody_00443209:
        MOV edi, dword ptr [ebp - 0x2c]
    pathMapCheckpointsBody_0044320c:
        MOV edx, dword ptr [ebp - 0x24]
    pathMapCheckpointsBody_0044320f:
        FLD dword ptr [edx + edi*8 + 0x68]
    pathMapCheckpointsBody_00443213:
        FMUL dword ptr [pathRegistryLiteral_008f9d5c]
    pathMapCheckpointsBody_00443219:
        FADD dword ptr [edx + edi*8 + 0x60]
    pathMapCheckpointsBody_0044321d:
        FSUBP st(1), st(0)
    pathMapCheckpointsBody_0044321f:
        FLD dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_00443222:
        FCOMPP
    pathMapCheckpointsBody_00443224:
        FNSTSW ax
    pathMapCheckpointsBody_00443226:
        SAHF
    pathMapCheckpointsBody_00443227:
        JAE pathMapCheckpointsBody_004433e9
    pathMapCheckpointsBody_0044322d:
        MOV edi, dword ptr [esi]
    pathMapCheckpointsBody_0044322f:
        ADD esp, -0xc
    pathMapCheckpointsBody_00443232:
        LEA eax, [ebp - 0x58]
    pathMapCheckpointsBody_00443235:
        FLD dword ptr [ebp - 0x20]
    pathMapCheckpointsBody_00443238:
        LEA edx, [ebp - 0x54]
    pathMapCheckpointsBody_0044323b:
        MOV ecx, esi
    pathMapCheckpointsBody_0044323d:
        FSTP dword ptr [esp]
    pathMapCheckpointsBody_00443240:
        MOV dword ptr [esp + 4], eax
    pathMapCheckpointsBody_00443244:
        MOV dword ptr [esp + 8], edx
    pathMapCheckpointsBody_00443248:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x20]
    pathMapCheckpointsBody_0044324b:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044324e:
        MOV edx, dword ptr [eax + 4]
    pathMapCheckpointsBody_00443251:
        MOV dword ptr [ebp - 0x2c], edx
    pathMapCheckpointsBody_00443254:
        SUB edx, dword ptr [ebp - 0x1c]
    pathMapCheckpointsBody_00443257:
        DEC edx
    pathMapCheckpointsBody_00443258:
        TEST edx, edx
    pathMapCheckpointsBody_0044325a:
        JLE pathMapCheckpointsBody_00443293
    pathMapCheckpointsBody_0044325c:
        MOV edi, eax
    pathMapCheckpointsBody_0044325e:
        MOV edi, dword ptr [edi + 8]
    pathMapCheckpointsBody_00443261:
        MOV eax, dword ptr [ebp - 0x30]
    pathMapCheckpointsBody_00443264:
        LEA edx, [eax + edi]
    pathMapCheckpointsBody_00443267:
        LEA eax, [eax + edi + 4]
    pathMapCheckpointsBody_0044326b:
        MOV edi, dword ptr [ebp - 0x1c]
    pathMapCheckpointsBody_0044326e:
        NEG edi
    pathMapCheckpointsBody_00443270:
        ADD edi, edi
    pathMapCheckpointsBody_00443272:
        ADD edi, edi
    pathMapCheckpointsBody_00443274:
        MOV ecx, dword ptr [ebp - 0x2c]
    pathMapCheckpointsBody_00443277:
        ADD ecx, ecx
    pathMapCheckpointsBody_00443279:
        ADD ecx, ecx
    pathMapCheckpointsBody_0044327b:
        LEA edi, [edi + ecx - 4]
    pathMapCheckpointsBody_0044327f:
        PUSH edi
    pathMapCheckpointsBody_00443280:
        PUSH eax
    pathMapCheckpointsBody_00443281:
        PUSH edx
    pathMapCheckpointsBody_00443282:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathMemoryCopy
    pathMapCheckpointsBody_00443287:
        ADD esp, 0xc
    pathMapCheckpointsBody_0044328a:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044328d:
        MOV edx, dword ptr [eax + 4]
    pathMapCheckpointsBody_00443290:
        MOV dword ptr [ebp - 0x2c], edx
    pathMapCheckpointsBody_00443293:
        MOV edi, dword ptr [ebp - 0x2c]
    pathMapCheckpointsBody_00443296:
        LEA eax, [edi - 1]
    pathMapCheckpointsBody_00443299:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044329c:
        MOV dword ptr [edx + 4], eax
    pathMapCheckpointsBody_0044329f:
        MOV edx, dword ptr [edx]
    pathMapCheckpointsBody_004432a1:
        CMP edi, edx
    pathMapCheckpointsBody_004432a3:
        JG pathMapCheckpointsBody_004432ca
    pathMapCheckpointsBody_004432a5:
        ADD eax, eax
    pathMapCheckpointsBody_004432a7:
        ADD eax, eax
    pathMapCheckpointsBody_004432a9:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004432ac:
        ADD eax, dword ptr [edx + 8]
    pathMapCheckpointsBody_004432af:
        MOV edi, dword ptr [ebp - 0x58]
    pathMapCheckpointsBody_004432b2:
        MOV dword ptr [eax], edi
    pathMapCheckpointsBody_004432b4:
        MOV eax, edx
    pathMapCheckpointsBody_004432b6:
        MOV edx, dword ptr [eax + 4]
    pathMapCheckpointsBody_004432b9:
        INC edx
    pathMapCheckpointsBody_004432ba:
        MOV dword ptr [ebp - 0x2c], edx
    pathMapCheckpointsBody_004432bd:
        MOV eax, edx
    pathMapCheckpointsBody_004432bf:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004432c2:
        MOV dword ptr [edx + 4], eax
    pathMapCheckpointsBody_004432c5:
        JMP pathMapCheckpointsBody_0044334a
    pathMapCheckpointsBody_004432ca:
        MOV eax, edi
    pathMapCheckpointsBody_004432cc:
        CMP eax, edx
    pathMapCheckpointsBody_004432ce:
        JLE pathMapCheckpointsBody_004432ee
    pathMapCheckpointsBody_004432d0:
        ADD edi, 7
    pathMapCheckpointsBody_004432d3:
        MOV eax, 0x80000001
    pathMapCheckpointsBody_004432d8:
        IMUL edi
    pathMapCheckpointsBody_004432da:
        ADD edx, edi
    pathMapCheckpointsBody_004432dc:
        SAR edx, 2
    pathMapCheckpointsBody_004432df:
        SAR edi, 0x1f
    pathMapCheckpointsBody_004432e2:
        SUB edx, edi
    pathMapCheckpointsBody_004432e4:
        ADD edx, edx
    pathMapCheckpointsBody_004432e6:
        ADD edx, edx
    pathMapCheckpointsBody_004432e8:
        LEA eax, [edx + edx]
    pathMapCheckpointsBody_004432eb:
        MOV dword ptr [ebp - 0x2c], eax
    pathMapCheckpointsBody_004432ee:
        MOV edi, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004432f1:
        MOV ecx, dword ptr [edi + 0xc]
    pathMapCheckpointsBody_004432f4:
        MOV edx, eax
    pathMapCheckpointsBody_004432f6:
        MOV dword ptr [ebp - 0x30], ecx
    pathMapCheckpointsBody_004432f9:
        ADD edx, edx
    pathMapCheckpointsBody_004432fb:
        ADD edx, edx
    pathMapCheckpointsBody_004432fd:
        MOV eax, dword ptr [ecx]
    pathMapCheckpointsBody_004432ff:
        PUSH edx
    pathMapCheckpointsBody_00443300:
        PUSH dword ptr [edi + 8]
    pathMapCheckpointsBody_00443303:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathMapCheckpointsBody_00443306:
        MOV edi, eax
    pathMapCheckpointsBody_00443308:
        MOV ecx, dword ptr [ebp - 0x30]
    pathMapCheckpointsBody_0044330b:
        MOV edx, dword ptr [ecx]
    pathMapCheckpointsBody_0044330d:
        PUSH edi
    pathMapCheckpointsBody_0044330e:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathMapCheckpointsBody_00443311:
        TEST edi, edi
    pathMapCheckpointsBody_00443313:
        JE pathMapCheckpointsBody_00443471
    pathMapCheckpointsBody_00443319:
        SHR eax, 2
    pathMapCheckpointsBody_0044331c:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044331f:
        MOV dword ptr [edx], eax
    pathMapCheckpointsBody_00443321:
        MOV dword ptr [edx + 8], edi
    pathMapCheckpointsBody_00443324:
        MOV edx, dword ptr [edx + 4]
    pathMapCheckpointsBody_00443327:
        MOV dword ptr [ebp - 0x2c], edx
    pathMapCheckpointsBody_0044332a:
        ADD edx, edx
    pathMapCheckpointsBody_0044332c:
        ADD edx, edx
    pathMapCheckpointsBody_0044332e:
        ADD edx, edi
    pathMapCheckpointsBody_00443330:
        MOV edi, dword ptr [ebp - 0x58]
    pathMapCheckpointsBody_00443333:
        MOV dword ptr [edx], edi
    pathMapCheckpointsBody_00443335:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443338:
        MOV edx, dword ptr [eax + 4]
    pathMapCheckpointsBody_0044333b:
        MOV dword ptr [ebp - 0x2c], edx
    pathMapCheckpointsBody_0044333e:
        MOV eax, edx
    pathMapCheckpointsBody_00443340:
        INC eax
    pathMapCheckpointsBody_00443341:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443344:
        MOV dword ptr [ebp - 0x2c], eax
    pathMapCheckpointsBody_00443347:
        MOV dword ptr [edx + 4], eax
    pathMapCheckpointsBody_0044334a:
        MOV edi, dword ptr [ebp - 0x2c]
    pathMapCheckpointsBody_0044334d:
        LEA edi, [edi + 1]
    pathMapCheckpointsBody_00443350:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443353:
        MOV eax, dword ptr [eax]
    pathMapCheckpointsBody_00443355:
        CMP edi, eax
    pathMapCheckpointsBody_00443357:
        JG pathMapCheckpointsBody_00443374
    pathMapCheckpointsBody_00443359:
        MOV edi, dword ptr [ebp - 0x2c]
    pathMapCheckpointsBody_0044335c:
        ADD edi, edi
    pathMapCheckpointsBody_0044335e:
        ADD edi, edi
    pathMapCheckpointsBody_00443360:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443363:
        ADD edi, dword ptr [eax + 8]
    pathMapCheckpointsBody_00443366:
        MOV edx, dword ptr [ebp - 0x54]
    pathMapCheckpointsBody_00443369:
        MOV dword ptr [edi], edx
    pathMapCheckpointsBody_0044336b:
        MOV edi, dword ptr [eax + 4]
    pathMapCheckpointsBody_0044336e:
        INC edi
    pathMapCheckpointsBody_0044336f:
        MOV dword ptr [eax + 4], edi
    pathMapCheckpointsBody_00443372:
        JMP pathMapCheckpointsBody_004433dd
    pathMapCheckpointsBody_00443374:
        JLE pathMapCheckpointsBody_00443391
    pathMapCheckpointsBody_00443376:
        ADD edi, 7
    pathMapCheckpointsBody_00443379:
        MOV eax, 0x80000001
    pathMapCheckpointsBody_0044337e:
        IMUL edi
    pathMapCheckpointsBody_00443380:
        ADD edx, edi
    pathMapCheckpointsBody_00443382:
        SAR edx, 2
    pathMapCheckpointsBody_00443385:
        SAR edi, 0x1f
    pathMapCheckpointsBody_00443388:
        SUB edx, edi
    pathMapCheckpointsBody_0044338a:
        ADD edx, edx
    pathMapCheckpointsBody_0044338c:
        ADD edx, edx
    pathMapCheckpointsBody_0044338e:
        LEA edi, [edx + edx]
    pathMapCheckpointsBody_00443391:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443394:
        MOV ecx, dword ptr [edx + 0xc]
    pathMapCheckpointsBody_00443397:
        ADD edi, edi
    pathMapCheckpointsBody_00443399:
        MOV dword ptr [ebp - 0x30], ecx
    pathMapCheckpointsBody_0044339c:
        ADD edi, edi
    pathMapCheckpointsBody_0044339e:
        MOV eax, dword ptr [ecx]
    pathMapCheckpointsBody_004433a0:
        PUSH edi
    pathMapCheckpointsBody_004433a1:
        PUSH dword ptr [edx + 8]
    pathMapCheckpointsBody_004433a4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathMapCheckpointsBody_004433a7:
        MOV edi, eax
    pathMapCheckpointsBody_004433a9:
        MOV ecx, dword ptr [ebp - 0x30]
    pathMapCheckpointsBody_004433ac:
        MOV edx, dword ptr [ecx]
    pathMapCheckpointsBody_004433ae:
        PUSH edi
    pathMapCheckpointsBody_004433af:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathMapCheckpointsBody_004433b2:
        TEST edi, edi
    pathMapCheckpointsBody_004433b4:
        JE pathMapCheckpointsBody_0044344d
    pathMapCheckpointsBody_004433ba:
        SHR eax, 2
    pathMapCheckpointsBody_004433bd:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004433c0:
        MOV dword ptr [edx], eax
    pathMapCheckpointsBody_004433c2:
        MOV dword ptr [edx + 8], edi
    pathMapCheckpointsBody_004433c5:
        MOV edx, dword ptr [edx + 4]
    pathMapCheckpointsBody_004433c8:
        ADD edx, edx
    pathMapCheckpointsBody_004433ca:
        ADD edx, edx
    pathMapCheckpointsBody_004433cc:
        ADD edx, edi
    pathMapCheckpointsBody_004433ce:
        MOV eax, dword ptr [ebp - 0x54]
    pathMapCheckpointsBody_004433d1:
        MOV dword ptr [edx], eax
    pathMapCheckpointsBody_004433d3:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004433d6:
        MOV edx, dword ptr [eax + 4]
    pathMapCheckpointsBody_004433d9:
        INC edx
    pathMapCheckpointsBody_004433da:
        MOV dword ptr [eax + 4], edx
    pathMapCheckpointsBody_004433dd:
        TEST esi, esi
    pathMapCheckpointsBody_004433df:
        JE pathMapCheckpointsBody_004433e9
    pathMapCheckpointsBody_004433e1:
        MOV eax, dword ptr [esi]
    pathMapCheckpointsBody_004433e3:
        MOV ecx, esi
    pathMapCheckpointsBody_004433e5:
        PUSH 1
    pathMapCheckpointsBody_004433e7:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax]
    pathMapCheckpointsBody_004433e9:
        MOV eax, dword ptr [ebp - 0x28]
    pathMapCheckpointsBody_004433ec:
        INC eax
    pathMapCheckpointsBody_004433ed:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004433f0:
        MOV dword ptr [ebp - 0x28], eax
    pathMapCheckpointsBody_004433f3:
        CMP eax, dword ptr [edx + 0x14]
    pathMapCheckpointsBody_004433f6:
        JL pathMapCheckpointsBody_004430f2
    pathMapCheckpointsBody_004433fc:
        XOR esi, esi
    pathMapCheckpointsBody_004433fe:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443401:
        CMP dword ptr [eax + 4], 0
    pathMapCheckpointsBody_00443405:
        JLE pathMapCheckpointsBody_0044341f
    pathMapCheckpointsBody_00443407:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044340a:
        MOV edx, dword ptr [eax + 8]
    pathMapCheckpointsBody_0044340d:
        MOV ecx, dword ptr [edx + esi*4]
    pathMapCheckpointsBody_00443410:
        MOV edi, dword ptr [ecx]
    pathMapCheckpointsBody_00443412:
        PUSH esi
    pathMapCheckpointsBody_00443413:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x28]
    pathMapCheckpointsBody_00443416:
        INC esi
    pathMapCheckpointsBody_00443417:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_0044341a:
        CMP esi, dword ptr [eax + 4]
    pathMapCheckpointsBody_0044341d:
        JL pathMapCheckpointsBody_00443407
    pathMapCheckpointsBody_0044341f:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathMapCheckpointsBody_00443426:
        MOV eax, dword ptr [ebp - 0x60]
    pathMapCheckpointsBody_00443429:
        TEST eax, eax
    pathMapCheckpointsBody_0044342b:
        JE pathMapCheckpointsBody_00443436
    pathMapCheckpointsBody_0044342d:
        MOV ecx, dword ptr [ebp - 0x5c]
    pathMapCheckpointsBody_00443430:
        MOV edx, dword ptr [ecx]
    pathMapCheckpointsBody_00443432:
        PUSH eax
    pathMapCheckpointsBody_00443433:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    pathMapCheckpointsBody_00443436:
        MOV edi, dword ptr [ebp - 0x38]
    pathMapCheckpointsBody_00443439:
        MOV esi, dword ptr [ebp - 0x34]
    pathMapCheckpointsBody_0044343c:
    pathMapCheckpointsBody_0044343f:
    pathMapCheckpointsBody_00443446:
        MOV esp, ebp
    pathMapCheckpointsBody_00443448:
        POP ebp
    pathMapCheckpointsBody_00443449:
        MOV esp, ebx
    pathMapCheckpointsBody_0044344b:
        POP ebx
    pathMapCheckpointsBody_0044344c:
        RET
    pathMapCheckpointsBody_0044344d:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443450:
        LEA ecx, [edx + 8]
    pathMapCheckpointsBody_00443453:
        LEA edi, [edx + 4]
    pathMapCheckpointsBody_00443456:
        LEA eax, [ebp - 0x54]
    pathMapCheckpointsBody_00443459:
        PUSH 8
    pathMapCheckpointsBody_0044345b:
        PUSH eax
    pathMapCheckpointsBody_0044345c:
        PUSH 4
    pathMapCheckpointsBody_0044345e:
        PUSH 1
    pathMapCheckpointsBody_00443460:
        PUSH dword ptr [edx + 4]
    pathMapCheckpointsBody_00443463:
        PUSH dword ptr [edx + 0xc]
    pathMapCheckpointsBody_00443466:
        PUSH edi
    pathMapCheckpointsBody_00443467:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathMapCheckpointsBody_0044346c:
        JMP pathMapCheckpointsBody_004433dd
    pathMapCheckpointsBody_00443471:
        MOV edx, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443474:
        LEA ecx, [edx + 8]
    pathMapCheckpointsBody_00443477:
        LEA edi, [edx + 4]
    pathMapCheckpointsBody_0044347a:
        LEA eax, [ebp - 0x58]
    pathMapCheckpointsBody_0044347d:
        PUSH 8
    pathMapCheckpointsBody_0044347f:
        PUSH eax
    pathMapCheckpointsBody_00443480:
        PUSH 4
    pathMapCheckpointsBody_00443482:
        PUSH 1
    pathMapCheckpointsBody_00443484:
        PUSH dword ptr [edx + 4]
    pathMapCheckpointsBody_00443487:
        PUSH dword ptr [edx + 0xc]
    pathMapCheckpointsBody_0044348a:
        PUSH edi
    pathMapCheckpointsBody_0044348b:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 108]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathMapCheckpointsBody_00443490:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_00443493:
        MOV edx, dword ptr [eax + 4]
    pathMapCheckpointsBody_00443496:
        MOV dword ptr [ebp - 0x2c], edx
    pathMapCheckpointsBody_00443499:
        JMP pathMapCheckpointsBody_0044334a
    pathMapCheckpointsBody_0044349e:
        MOV eax, dword ptr [ebp - 0x18]
    pathMapCheckpointsBody_004434a1:
        MOV edi, dword ptr [eax + 0x14]
    pathMapCheckpointsBody_004434a4:
        JMP pathMapCheckpointsBody_004430e5
    }
}
__declspec(naked) void __fastcall pathBuildObstaclesBody(NativeCarPlayerPathRegistry*, PathKernelLifetime*) { //004434ac
    __asm {
    pathBuildObstaclesBody_004434ac:
        PUSH ebp
    pathBuildObstaclesBody_004434ad:
        MOV ebp, esp
    pathBuildObstaclesBody_004434af:
    pathBuildObstaclesBody_004434b1:
    pathBuildObstaclesBody_004434b6:
    pathBuildObstaclesBody_004434bc:
    pathBuildObstaclesBody_004434bd:
    pathBuildObstaclesBody_004434c4:
        SUB esp, 540
        MOV dword ptr [ebp - 4], 0xffffffff
        MOV dword ptr [ebp - 540], edx
    pathBuildObstaclesBody_004434ca:
        MOV dword ptr [ebp - 0x10], esp
    pathBuildObstaclesBody_004434cd:
        MOV dword ptr [ebp - 0x58], edi
    pathBuildObstaclesBody_004434d0:
        MOV dword ptr [ebp - 0x54], esi
    pathBuildObstaclesBody_004434d3:
        MOV dword ptr [ebp - 0x50], ebx
    pathBuildObstaclesBody_004434d6:
        MOV eax, dword ptr [ecx + 4]
    pathBuildObstaclesBody_004434d9:
        MOV dword ptr [ebp - 0x40], ecx
    pathBuildObstaclesBody_004434dc:
        CMP eax, dword ptr [ecx + 0x48]
    pathBuildObstaclesBody_004434df:
        MOV dword ptr [ebp - 0x48], eax
    pathBuildObstaclesBody_004434e2:
        JG pathBuildObstaclesBody_00443598
    pathBuildObstaclesBody_004434e8:
        MOV ecx, dword ptr [ecx + 0x4c]
    pathBuildObstaclesBody_004434eb:
        CMP ecx, eax
    pathBuildObstaclesBody_004434ed:
        JGE pathBuildObstaclesBody_0044353d
    pathBuildObstaclesBody_004434ef:
        CMP ecx, eax
    pathBuildObstaclesBody_004434f1:
        JGE pathBuildObstaclesBody_00443672
    pathBuildObstaclesBody_004434f7:
        LEA edx, [ecx + ecx]
    pathBuildObstaclesBody_004434fa:
        LEA ebx, [edx + edx]
    pathBuildObstaclesBody_004434fd:
        ADD ebx, ebx
    pathBuildObstaclesBody_004434ff:
        ADD ebx, ebx
    pathBuildObstaclesBody_00443501:
        MOV eax, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00443504:
        MOV eax, dword ptr [eax + 0x50]
    pathBuildObstaclesBody_00443507:
        ADD ebx, eax
    pathBuildObstaclesBody_00443509:
        JE pathBuildObstaclesBody_00443530
    pathBuildObstaclesBody_0044350b:
        MOV dword ptr [ebp - 4], 1
    pathBuildObstaclesBody_00443512:
        MOV esi, dword ptr [pathScoreAllocator]
    pathBuildObstaclesBody_00443518:
        XOR ebx, ebx
    pathBuildObstaclesBody_0044351a:
        MOV dword ptr [eax + edx*8 + 8], ebx
    pathBuildObstaclesBody_0044351e:
        MOV dword ptr [eax + edx*8 + 4], ebx
    pathBuildObstaclesBody_00443522:
        MOV dword ptr [eax + edx*8], ebx
    pathBuildObstaclesBody_00443525:
        MOV dword ptr [eax + edx*8 + 0xc], esi
    pathBuildObstaclesBody_00443529:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathBuildObstaclesBody_00443530:
        INC ecx
    pathBuildObstaclesBody_00443531:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_00443534:
        CMP ecx, eax
    pathBuildObstaclesBody_00443536:
        JL pathBuildObstaclesBody_004434f7
    pathBuildObstaclesBody_00443538:
        JMP pathBuildObstaclesBody_00443672
    pathBuildObstaclesBody_0044353d:
        CMP eax, ecx
    pathBuildObstaclesBody_0044353f:
        MOV dword ptr [ebp - 0x4c], eax
    pathBuildObstaclesBody_00443542:
        JGE pathBuildObstaclesBody_00443672
    pathBuildObstaclesBody_00443548:
        MOV eax, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_0044354b:
        LEA ecx, [eax + eax]
    pathBuildObstaclesBody_0044354e:
        ADD ecx, ecx
    pathBuildObstaclesBody_00443550:
        ADD ecx, ecx
    pathBuildObstaclesBody_00443552:
        ADD ecx, ecx
    pathBuildObstaclesBody_00443554:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00443557:
        ADD ecx, dword ptr [edx + 0x50]
    pathBuildObstaclesBody_0044355a:
        MOV dword ptr [ebp - 0x210], ecx
    pathBuildObstaclesBody_00443560:
        MOV dword ptr [ebp - 4], 0
    pathBuildObstaclesBody_00443567:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathBuildObstaclesBody_0044356e:
        MOV eax, dword ptr [ebp - 0x210]
    pathBuildObstaclesBody_00443574:
        MOV edx, dword ptr [eax + 8]
    pathBuildObstaclesBody_00443577:
        TEST edx, edx
    pathBuildObstaclesBody_00443579:
        JE pathBuildObstaclesBody_00443584
    pathBuildObstaclesBody_0044357b:
        MOV ecx, dword ptr [eax + 0xc]
    pathBuildObstaclesBody_0044357e:
        MOV eax, dword ptr [ecx]
    pathBuildObstaclesBody_00443580:
        PUSH edx
    pathBuildObstaclesBody_00443581:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildObstaclesBody_00443584:
        MOV eax, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_00443587:
        INC eax
    pathBuildObstaclesBody_00443588:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_0044358b:
        MOV dword ptr [ebp - 0x4c], eax
    pathBuildObstaclesBody_0044358e:
        CMP eax, dword ptr [edx + 0x4c]
    pathBuildObstaclesBody_00443591:
        JL pathBuildObstaclesBody_00443548
    pathBuildObstaclesBody_00443593:
        JMP pathBuildObstaclesBody_00443672
    pathBuildObstaclesBody_00443598:
        MOV ebx, ecx
    pathBuildObstaclesBody_0044359a:
        MOV esi, dword ptr [ebx + 0x54]
    pathBuildObstaclesBody_0044359d:
        LEA edx, [eax + eax]
    pathBuildObstaclesBody_004435a0:
        ADD edx, edx
    pathBuildObstaclesBody_004435a2:
        ADD edx, edx
    pathBuildObstaclesBody_004435a4:
        ADD edx, edx
    pathBuildObstaclesBody_004435a6:
        MOV edi, dword ptr [esi]
    pathBuildObstaclesBody_004435a8:
        MOV ecx, esi
    pathBuildObstaclesBody_004435aa:
        PUSH edx
    pathBuildObstaclesBody_004435ab:
        PUSH dword ptr [ebx + 0x50]
    pathBuildObstaclesBody_004435ae:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edi + 0x20]
    pathBuildObstaclesBody_004435b1:
        MOV ebx, eax
    pathBuildObstaclesBody_004435b3:
        MOV edx, dword ptr [esi]
    pathBuildObstaclesBody_004435b5:
        MOV ecx, esi
    pathBuildObstaclesBody_004435b7:
        PUSH ebx
    pathBuildObstaclesBody_004435b8:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathBuildObstaclesBody_004435bb:
        TEST ebx, ebx
    pathBuildObstaclesBody_004435bd:
        JE pathBuildObstaclesBody_0044367b
    pathBuildObstaclesBody_004435c3:
        SHR eax, 4
    pathBuildObstaclesBody_004435c6:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_004435c9:
        MOV ecx, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_004435cc:
        MOV dword ptr [edx + 0x48], eax
    pathBuildObstaclesBody_004435cf:
        MOV dword ptr [edx + 0x50], ebx
    pathBuildObstaclesBody_004435d2:
        MOV edx, dword ptr [edx + 0x4c]
    pathBuildObstaclesBody_004435d5:
        CMP edx, ecx
    pathBuildObstaclesBody_004435d7:
        JGE pathBuildObstaclesBody_00443615
    pathBuildObstaclesBody_004435d9:
        CMP edx, ecx
    pathBuildObstaclesBody_004435db:
        JGE pathBuildObstaclesBody_0044402b
    pathBuildObstaclesBody_004435e1:
        LEA esi, [edx + edx]
    pathBuildObstaclesBody_004435e4:
        ADD esi, esi
    pathBuildObstaclesBody_004435e6:
        ADD esi, esi
    pathBuildObstaclesBody_004435e8:
        ADD esi, esi
    pathBuildObstaclesBody_004435ea:
        ADD esi, ebx
    pathBuildObstaclesBody_004435ec:
        JE pathBuildObstaclesBody_00443601
    pathBuildObstaclesBody_004435ee:
        MOV ecx, dword ptr [pathScoreAllocator]
    pathBuildObstaclesBody_004435f4:
        XOR eax, eax
    pathBuildObstaclesBody_004435f6:
        MOV dword ptr [esi + 8], eax
    pathBuildObstaclesBody_004435f9:
        MOV dword ptr [esi + 4], eax
    pathBuildObstaclesBody_004435fc:
        MOV dword ptr [esi], eax
    pathBuildObstaclesBody_004435fe:
        MOV dword ptr [esi + 0xc], ecx
    pathBuildObstaclesBody_00443601:
        INC edx
    pathBuildObstaclesBody_00443602:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_00443605:
        CMP edx, eax
    pathBuildObstaclesBody_00443607:
        JGE pathBuildObstaclesBody_0044402b
    pathBuildObstaclesBody_0044360d:
        MOV eax, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00443610:
        MOV ebx, dword ptr [eax + 0x50]
    pathBuildObstaclesBody_00443613:
        JMP pathBuildObstaclesBody_004435e1
    pathBuildObstaclesBody_00443615:
        CMP ecx, edx
    pathBuildObstaclesBody_00443617:
        MOV dword ptr [ebp - 0x4c], ecx
    pathBuildObstaclesBody_0044361a:
        JGE pathBuildObstaclesBody_0044402b
    pathBuildObstaclesBody_00443620:
        MOV edx, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_00443623:
        LEA ecx, [edx + edx]
    pathBuildObstaclesBody_00443626:
        ADD ecx, ecx
    pathBuildObstaclesBody_00443628:
        ADD ecx, ecx
    pathBuildObstaclesBody_0044362a:
        ADD ecx, ecx
    pathBuildObstaclesBody_0044362c:
        ADD ecx, ebx
    pathBuildObstaclesBody_0044362e:
        MOV dword ptr [ebp - 0x218], ecx
    pathBuildObstaclesBody_00443634:
        MOV dword ptr [ebp - 4], 2
    pathBuildObstaclesBody_0044363b:
        MOV dword ptr [ebp - 4], 0xffffffff
    pathBuildObstaclesBody_00443642:
        MOV eax, dword ptr [ebp - 0x218]
    pathBuildObstaclesBody_00443648:
        MOV edx, dword ptr [eax + 8]
    pathBuildObstaclesBody_0044364b:
        TEST edx, edx
    pathBuildObstaclesBody_0044364d:
        JE pathBuildObstaclesBody_00443658
    pathBuildObstaclesBody_0044364f:
        MOV ecx, dword ptr [eax + 0xc]
    pathBuildObstaclesBody_00443652:
        MOV eax, dword ptr [ecx]
    pathBuildObstaclesBody_00443654:
        PUSH edx
    pathBuildObstaclesBody_00443655:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    pathBuildObstaclesBody_00443658:
        MOV eax, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_0044365b:
        INC eax
    pathBuildObstaclesBody_0044365c:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_0044365f:
        MOV dword ptr [ebp - 0x4c], eax
    pathBuildObstaclesBody_00443662:
        CMP eax, dword ptr [edx + 0x4c]
    pathBuildObstaclesBody_00443665:
        JGE pathBuildObstaclesBody_0044402b
    pathBuildObstaclesBody_0044366b:
        MOV eax, edx
    pathBuildObstaclesBody_0044366d:
        MOV ebx, dword ptr [eax + 0x50]
    pathBuildObstaclesBody_00443670:
        JMP pathBuildObstaclesBody_00443620
    pathBuildObstaclesBody_00443672:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_00443675:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00443678:
        MOV dword ptr [edx + 0x4c], eax
    pathBuildObstaclesBody_0044367b:
        XOR eax, eax
    pathBuildObstaclesBody_0044367d:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_00443680:
        TEST edx, edx
    pathBuildObstaclesBody_00443682:
        MOV dword ptr [ebp - 0x4c], eax
    pathBuildObstaclesBody_00443685:
        JLE pathBuildObstaclesBody_00443fd0
    pathBuildObstaclesBody_0044368b:
        MOV edi, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_0044368e:
        MOV eax, dword ptr [edi + 8]
    pathBuildObstaclesBody_00443691:
        MOV edx, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_00443694:
        MOV edi, dword ptr [eax + edx*4]
    pathBuildObstaclesBody_00443697:
        MOV ebx, dword ptr [edi]
    pathBuildObstaclesBody_00443699:
        MOV ecx, edi
    pathBuildObstaclesBody_0044369b:
        FLD dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_004436a1:
        FSTP dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_004436a4:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [ebx + 4]
    pathBuildObstaclesBody_004436a7:
        FCOMP dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_004436ad:
        FNSTSW ax
    pathBuildObstaclesBody_004436af:
        SAHF
    pathBuildObstaclesBody_004436b0:
        JBE pathBuildObstaclesBody_00443fbe
    pathBuildObstaclesBody_004436b6:
        MOV esi, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_004436b9:
        LEA esi, [esi + esi]
    pathBuildObstaclesBody_004436bc:
        LEA eax, [esi + esi]
    pathBuildObstaclesBody_004436bf:
        ADD eax, eax
    pathBuildObstaclesBody_004436c1:
        ADD eax, eax
    pathBuildObstaclesBody_004436c3:
        MOV dword ptr [ebp - 0x44], eax
    pathBuildObstaclesBody_004436c6:
        MOV edx, dword ptr [edi]
    pathBuildObstaclesBody_004436c8:
        ADD esp, -8
    pathBuildObstaclesBody_004436cb:
        LEA eax, [ebp - 0x114]
    pathBuildObstaclesBody_004436d1:
        MOV dword ptr [esp], eax
    pathBuildObstaclesBody_004436d4:
        MOV ecx, edi
    pathBuildObstaclesBody_004436d6:
        FLD dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_004436d9:
        FSTP dword ptr [esp + 4]
    pathBuildObstaclesBody_004436dd:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    pathBuildObstaclesBody_004436e0:
        FLD dword ptr [pathRegistryLiteral_008f9d68]
    pathBuildObstaclesBody_004436e6:
        ADD esp, -8
    pathBuildObstaclesBody_004436e9:
        LEA eax, [ebp - 0x108]
    pathBuildObstaclesBody_004436ef:
        FADD dword ptr [ebp - 0x110]
    pathBuildObstaclesBody_004436f5:
        MOV ecx, edi
    pathBuildObstaclesBody_004436f7:
        FSTP dword ptr [ebp - 0x110]
    pathBuildObstaclesBody_004436fd:
        MOV edx, dword ptr [edi]
    pathBuildObstaclesBody_004436ff:
        MOV dword ptr [esp], eax
    pathBuildObstaclesBody_00443702:
        FLD dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_00443705:
        FSTP dword ptr [esp + 4]
    pathBuildObstaclesBody_00443709:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x18]
    pathBuildObstaclesBody_0044370c:
        MOV edx, dword ptr [edi]
    pathBuildObstaclesBody_0044370e:
        ADD esp, -8
    pathBuildObstaclesBody_00443711:
        LEA eax, [ebp - 0x138]
    pathBuildObstaclesBody_00443717:
        MOV dword ptr [esp], eax
    pathBuildObstaclesBody_0044371a:
        MOV ecx, edi
    pathBuildObstaclesBody_0044371c:
        FLD dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_0044371f:
        FSTP dword ptr [esp + 4]
    pathBuildObstaclesBody_00443723:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [edx + 0x10]
    pathBuildObstaclesBody_00443726:
        FLD dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_0044372c:
        FLD dword ptr [ebp - 0x134]
    pathBuildObstaclesBody_00443732:
        FMUL st(0), st(1)
    pathBuildObstaclesBody_00443734:
        FLD dword ptr [ebp - 0x130]
    pathBuildObstaclesBody_0044373a:
        FLD st(0)
    pathBuildObstaclesBody_0044373c:
        FSUBR st(0), st(2)
    pathBuildObstaclesBody_0044373e:
        FXCH st(1)
    pathBuildObstaclesBody_00443740:
        FMUL st(0), st(3)
    pathBuildObstaclesBody_00443742:
        FXCH st(1)
    pathBuildObstaclesBody_00443744:
        FST dword ptr [ebp - 0x24]
    pathBuildObstaclesBody_00443747:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_00443749:
        FLD dword ptr [ebp - 0x138]
    pathBuildObstaclesBody_0044374f:
        FLD st(0)
    pathBuildObstaclesBody_00443751:
        FMUL st(0), st(5)
    pathBuildObstaclesBody_00443753:
        FSUBP st(3), st(0)
    pathBuildObstaclesBody_00443755:
        FSUBRP st(3), st(0)
    pathBuildObstaclesBody_00443757:
        FXCH st(1)
    pathBuildObstaclesBody_00443759:
        FST dword ptr [ebp - 0x20]
    pathBuildObstaclesBody_0044375c:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_0044375e:
        FXCH st(2)
    pathBuildObstaclesBody_00443760:
        FST dword ptr [ebp - 0x14]
    pathBuildObstaclesBody_00443763:
        FXCH st(2)
    pathBuildObstaclesBody_00443765:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_00443767:
        FXCH st(1)
    pathBuildObstaclesBody_00443769:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_0044376b:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_0044376d:
        FSQRT
    pathBuildObstaclesBody_0044376f:
        FCOM st(1)
    pathBuildObstaclesBody_00443771:
        FXCH st(1)
    pathBuildObstaclesBody_00443773:
        FSTP st(0)
    pathBuildObstaclesBody_00443775:
        FNSTSW ax
    pathBuildObstaclesBody_00443777:
        SAHF
    pathBuildObstaclesBody_00443778:
        JE pathBuildObstaclesBody_00444009
    pathBuildObstaclesBody_0044377e:
        FLD dword ptr [ebp - 0x24]
    pathBuildObstaclesBody_00443781:
        FDIV st(0), st(1)
    pathBuildObstaclesBody_00443783:
        FSTP dword ptr [ebp - 0x24]
    pathBuildObstaclesBody_00443786:
        FLD dword ptr [ebp - 0x20]
    pathBuildObstaclesBody_00443789:
        FDIV st(0), st(1)
    pathBuildObstaclesBody_0044378b:
        FSTP dword ptr [ebp - 0x20]
    pathBuildObstaclesBody_0044378e:
        FLD dword ptr [ebp - 0x14]
    pathBuildObstaclesBody_00443791:
        FDIVRP st(1), st(0)
    pathBuildObstaclesBody_00443793:
        FSTP dword ptr [ebp - 0x14]
    pathBuildObstaclesBody_00443796:
        FLD dword ptr [ebp - 0x104]
    pathBuildObstaclesBody_0044379c:
        FSUB dword ptr [ebp - 0x108]
    pathBuildObstaclesBody_004437a2:
        FCOMP dword ptr [pathRegistryLiteral_008f9d68]
    pathBuildObstaclesBody_004437a8:
        FNSTSW ax
    pathBuildObstaclesBody_004437aa:
        SAHF
    pathBuildObstaclesBody_004437ab:
        JB pathBuildObstaclesBody_00443b38
    pathBuildObstaclesBody_004437b1:
        MOV edx, 0x7f7fffff
    pathBuildObstaclesBody_004437b6:
        MOV ebx, 0xff7fffff
    pathBuildObstaclesBody_004437bb:
        MOV eax, 0x3f800000
    pathBuildObstaclesBody_004437c0:
        MOV dword ptr [ebp - 0x5c], edx
    pathBuildObstaclesBody_004437c3:
        MOV dword ptr [ebp - 0x200], edx
    pathBuildObstaclesBody_004437c9:
        MOV dword ptr [ebp - 0x1fc], edx
    pathBuildObstaclesBody_004437cf:
        MOV dword ptr [ebp - 0x1f8], edx
    pathBuildObstaclesBody_004437d5:
        MOV dword ptr [ebp - 0x174], 0x7f7fffff
    pathBuildObstaclesBody_004437df:
        MOV dword ptr [ebp - 0x170], 0x7f7fffff
    pathBuildObstaclesBody_004437e9:
        MOV dword ptr [ebp - 0x16c], 0x7f7fffff
    pathBuildObstaclesBody_004437f3:
        MOV dword ptr [ebp - 0x20c], ebx
    pathBuildObstaclesBody_004437f9:
        MOV dword ptr [ebp - 0x208], ebx
    pathBuildObstaclesBody_004437ff:
        MOV dword ptr [ebp - 0x204], ebx
    pathBuildObstaclesBody_00443805:
        MOV dword ptr [ebp - 0x168], 0xff7fffff
    pathBuildObstaclesBody_0044380f:
        MOV dword ptr [ebp - 0x164], 0xff7fffff
    pathBuildObstaclesBody_00443819:
        MOV dword ptr [ebp - 0x160], 0xff7fffff
    pathBuildObstaclesBody_00443823:
        FLD dword ptr [ebp - 0x108]
    pathBuildObstaclesBody_00443829:
        FLD dword ptr [ebp - 0x24]
    pathBuildObstaclesBody_0044382c:
        FLD st(0)
    pathBuildObstaclesBody_0044382e:
        FMUL st(0), st(2)
    pathBuildObstaclesBody_00443830:
        FLD dword ptr [ebp - 0x20]
    pathBuildObstaclesBody_00443833:
        FLD st(0)
    pathBuildObstaclesBody_00443835:
        FMUL st(0), st(4)
    pathBuildObstaclesBody_00443837:
        FLD dword ptr [ebp - 0x14]
    pathBuildObstaclesBody_0044383a:
        FMUL st(5), st(0)
    pathBuildObstaclesBody_0044383c:
        FLD st(4)
    pathBuildObstaclesBody_0044383e:
        FXCH st(4)
    pathBuildObstaclesBody_00443840:
        FADD dword ptr [ebp - 0x114]
    pathBuildObstaclesBody_00443846:
        FADD st(0), st(5)
    pathBuildObstaclesBody_00443848:
        FXCH st(2)
    pathBuildObstaclesBody_0044384a:
        FADD dword ptr [ebp - 0x110]
    pathBuildObstaclesBody_00443850:
        FADD st(0), st(3)
    pathBuildObstaclesBody_00443852:
        FXCH st(6)
    pathBuildObstaclesBody_00443854:
        FADD dword ptr [ebp - 0x10c]
    pathBuildObstaclesBody_0044385a:
        FADD st(0), st(1)
    pathBuildObstaclesBody_0044385c:
        FSTP dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_0044385f:
        FLD st(2)
    pathBuildObstaclesBody_00443861:
        FLD dword ptr [ebp - 0x104]
    pathBuildObstaclesBody_00443867:
        FMUL st(5), st(0)
    pathBuildObstaclesBody_00443869:
        FMUL st(1), st(0)
    pathBuildObstaclesBody_0044386b:
        FMUL st(0), st(2)
    pathBuildObstaclesBody_0044386d:
        FXCH st(5)
    pathBuildObstaclesBody_0044386f:
        FADD dword ptr [ebp - 0x114]
    pathBuildObstaclesBody_00443875:
        FXCH st(1)
    pathBuildObstaclesBody_00443877:
        FADD dword ptr [ebp - 0x110]
    pathBuildObstaclesBody_0044387d:
        FXCH st(6)
    pathBuildObstaclesBody_0044387f:
        FSUBP st(1), st(0)
    pathBuildObstaclesBody_00443881:
        FXCH st(3)
    pathBuildObstaclesBody_00443883:
        FSUBP st(5), st(0)
    pathBuildObstaclesBody_00443885:
        FXCH st(3)
    pathBuildObstaclesBody_00443887:
        FADD dword ptr [ebp - 0x10c]
    pathBuildObstaclesBody_0044388d:
        FSUBRP st(3), st(0)
    pathBuildObstaclesBody_0044388f:
        FXCH st(1)
    pathBuildObstaclesBody_00443891:
        FST dword ptr [ebp - 0x34]
    pathBuildObstaclesBody_00443894:
        MOV dword ptr [ebp - 0x194], eax
    pathBuildObstaclesBody_0044389a:
        MOV dword ptr [ebp - 0x190], eax
    pathBuildObstaclesBody_004438a0:
        FXCH st(1)
    pathBuildObstaclesBody_004438a2:
        FSTP dword ptr [ebp - 0x1d0]
    pathBuildObstaclesBody_004438a8:
        FXCH st(3)
    pathBuildObstaclesBody_004438aa:
        FSTP dword ptr [ebp - 0x1cc]
    pathBuildObstaclesBody_004438b0:
        MOV eax, dword ptr [ebp - 0x1d0]
    pathBuildObstaclesBody_004438b6:
        FLD dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_004438b9:
        FSTP dword ptr [ebp - 0x1c8]
    pathBuildObstaclesBody_004438bf:
        MOV dword ptr [ebp - 0x168], eax
    pathBuildObstaclesBody_004438c5:
        MOV edx, dword ptr [ebp - 0x1cc]
    pathBuildObstaclesBody_004438cb:
        MOV dword ptr [ebp - 0x164], edx
    pathBuildObstaclesBody_004438d1:
        MOV ebx, dword ptr [ebp - 0x1c8]
    pathBuildObstaclesBody_004438d7:
        MOV dword ptr [ebp - 0x160], ebx
    pathBuildObstaclesBody_004438dd:
        MOV dword ptr [ebp - 0x174], eax
    pathBuildObstaclesBody_004438e3:
        MOV dword ptr [ebp - 0x170], edx
    pathBuildObstaclesBody_004438e9:
        MOV dword ptr [ebp - 0x16c], ebx
    pathBuildObstaclesBody_004438ef:
        FXCH st(2)
    pathBuildObstaclesBody_004438f1:
        FST dword ptr [ebp - 0x1c4]
    pathBuildObstaclesBody_004438f7:
        FXCH st(1)
    pathBuildObstaclesBody_004438f9:
        FST dword ptr [ebp - 0x1c0]
    pathBuildObstaclesBody_004438ff:
        FXCH st(2)
    pathBuildObstaclesBody_00443901:
        FST dword ptr [ebp - 0x1bc]
    pathBuildObstaclesBody_00443907:
        FLD dword ptr [ebp - 0x1d0]
    pathBuildObstaclesBody_0044390d:
        FSUBP st(2), st(0)
    pathBuildObstaclesBody_0044390f:
        FLD st(1)
    pathBuildObstaclesBody_00443911:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_00443913:
        FXCH st(3)
    pathBuildObstaclesBody_00443915:
        FSUB dword ptr [ebp - 0x1cc]
    pathBuildObstaclesBody_0044391b:
        FLD st(0)
    pathBuildObstaclesBody_0044391d:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_0044391f:
        FXCH st(2)
    pathBuildObstaclesBody_00443921:
        FSUB dword ptr [ebp - 0x1c8]
    pathBuildObstaclesBody_00443927:
        FXCH st(2)
    pathBuildObstaclesBody_00443929:
        FADDP st(4), st(0)
    pathBuildObstaclesBody_0044392b:
        FLD st(1)
    pathBuildObstaclesBody_0044392d:
        FXCH st(3)
    pathBuildObstaclesBody_0044392f:
        FST dword ptr [ebp - 0x1b8]
    pathBuildObstaclesBody_00443935:
        FXCH st(3)
    pathBuildObstaclesBody_00443937:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_00443939:
        FADDP st(4), st(0)
    pathBuildObstaclesBody_0044393b:
        FST dword ptr [ebp - 0x1b4]
    pathBuildObstaclesBody_00443941:
        FXCH st(1)
    pathBuildObstaclesBody_00443943:
        FST dword ptr [ebp - 0x1b0]
    pathBuildObstaclesBody_00443949:
        FLD dword ptr [pathRegistryLiteral_008f9d78]
    pathBuildObstaclesBody_0044394f:
        FCOM st(4)
    pathBuildObstaclesBody_00443951:
        FNSTSW ax
    pathBuildObstaclesBody_00443953:
        SAHF
    pathBuildObstaclesBody_00443954:
        JBE pathBuildObstaclesBody_00443958
    pathBuildObstaclesBody_00443956:
        FST st(4)
    pathBuildObstaclesBody_00443958:
        FSTP st(0)
    pathBuildObstaclesBody_0044395a:
        FXCH st(3)
    pathBuildObstaclesBody_0044395c:
        FST dword ptr [ebp - 0x3c]
    pathBuildObstaclesBody_0044395f:
        FST dword ptr [ebp - 0x188]
    pathBuildObstaclesBody_00443965:
        FSQRT
    pathBuildObstaclesBody_00443967:
        FST dword ptr [ebp - 0x18c]
    pathBuildObstaclesBody_0044396d:
        FCOM dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_00443973:
        FNSTSW ax
    pathBuildObstaclesBody_00443975:
        SAHF
    pathBuildObstaclesBody_00443976:
        JE pathBuildObstaclesBody_00443fe7
    pathBuildObstaclesBody_0044397c:
        FLD st(2)
    pathBuildObstaclesBody_0044397e:
        FDIV st(0), st(1)
    pathBuildObstaclesBody_00443980:
        FLD st(2)
    pathBuildObstaclesBody_00443982:
        FXCH st(1)
    pathBuildObstaclesBody_00443984:
        FSTP dword ptr [ebp - 0x1ac]
    pathBuildObstaclesBody_0044398a:
        FDIV st(0), st(1)
    pathBuildObstaclesBody_0044398c:
        FXCH st(1)
    pathBuildObstaclesBody_0044398e:
        FDIVR st(0), st(4)
    pathBuildObstaclesBody_00443990:
        FXCH st(1)
    pathBuildObstaclesBody_00443992:
        FSTP dword ptr [ebp - 0x1a8]
    pathBuildObstaclesBody_00443998:
        FSTP dword ptr [ebp - 0x1a4]
    pathBuildObstaclesBody_0044399e:
        FLD dword ptr [ebp - 0x3c]
    pathBuildObstaclesBody_004439a1:
        FDIV st(2), st(0)
    pathBuildObstaclesBody_004439a3:
        FDIV st(1), st(0)
    pathBuildObstaclesBody_004439a5:
        FDIVP st(3), st(0)
    pathBuildObstaclesBody_004439a7:
        XOR edx, edx
    pathBuildObstaclesBody_004439a9:
        XOR ebx, ebx
    pathBuildObstaclesBody_004439ab:
        FXCH st(1)
    pathBuildObstaclesBody_004439ad:
        FSTP dword ptr [ebp - 0x1a0]
    pathBuildObstaclesBody_004439b3:
        LEA ecx, [ebp - 0x150]
    pathBuildObstaclesBody_004439b9:
        FSTP dword ptr [ebp - 0x19c]
    pathBuildObstaclesBody_004439bf:
        FSTP dword ptr [ebp - 0x198]
    pathBuildObstaclesBody_004439c5:
        FLD dword ptr [ebp - 0x174]
    pathBuildObstaclesBody_004439cb:
        FLD dword ptr [ebp - 0x34]
    pathBuildObstaclesBody_004439ce:
        FCOM st(1)
    pathBuildObstaclesBody_004439d0:
        FNSTSW ax
    pathBuildObstaclesBody_004439d2:
        SAHF
    pathBuildObstaclesBody_004439d3:
        JAE pathBuildObstaclesBody_004439d7
    pathBuildObstaclesBody_004439d5:
        FST st(1)
    pathBuildObstaclesBody_004439d7:
        FLD dword ptr [ebp - 0x168]
    pathBuildObstaclesBody_004439dd:
        FCOM st(1)
    pathBuildObstaclesBody_004439df:
        FNSTSW ax
    pathBuildObstaclesBody_004439e1:
        SAHF
    pathBuildObstaclesBody_004439e2:
        JB pathBuildObstaclesBody_004439e6
    pathBuildObstaclesBody_004439e4:
        FST st(1)
    pathBuildObstaclesBody_004439e6:
        FSTP st(0)
    pathBuildObstaclesBody_004439e8:
        FST dword ptr [ebp - 0x168]
    pathBuildObstaclesBody_004439ee:
        FLD dword ptr [ebp - 0x1c0]
    pathBuildObstaclesBody_004439f4:
        FLD dword ptr [ebp - 0x170]
    pathBuildObstaclesBody_004439fa:
        FCOM st(1)
    pathBuildObstaclesBody_004439fc:
        FNSTSW ax
    pathBuildObstaclesBody_004439fe:
        SAHF
    pathBuildObstaclesBody_004439ff:
        FXCH st(1)
    pathBuildObstaclesBody_00443a01:
        JBE pathBuildObstaclesBody_00443a05
    pathBuildObstaclesBody_00443a03:
        FST st(1)
    pathBuildObstaclesBody_00443a05:
        FLD dword ptr [ebp - 0x164]
    pathBuildObstaclesBody_00443a0b:
        FCOM st(1)
    pathBuildObstaclesBody_00443a0d:
        FNSTSW ax
    pathBuildObstaclesBody_00443a0f:
        SAHF
    pathBuildObstaclesBody_00443a10:
        JB pathBuildObstaclesBody_00443a14
    pathBuildObstaclesBody_00443a12:
        FST st(1)
    pathBuildObstaclesBody_00443a14:
        FSTP st(0)
    pathBuildObstaclesBody_00443a16:
        FST dword ptr [ebp - 0x164]
    pathBuildObstaclesBody_00443a1c:
        FLD dword ptr [ebp - 0x1bc]
    pathBuildObstaclesBody_00443a22:
        FLD dword ptr [ebp - 0x16c]
    pathBuildObstaclesBody_00443a28:
        FCOM st(1)
    pathBuildObstaclesBody_00443a2a:
        FNSTSW ax
    pathBuildObstaclesBody_00443a2c:
        SAHF
    pathBuildObstaclesBody_00443a2d:
        FXCH st(1)
    pathBuildObstaclesBody_00443a2f:
        JBE pathBuildObstaclesBody_00443a33
    pathBuildObstaclesBody_00443a31:
        FST st(1)
    pathBuildObstaclesBody_00443a33:
        FLD dword ptr [ebp - 0x160]
    pathBuildObstaclesBody_00443a39:
        FCOM st(1)
    pathBuildObstaclesBody_00443a3b:
        FNSTSW ax
    pathBuildObstaclesBody_00443a3d:
        SAHF
    pathBuildObstaclesBody_00443a3e:
        MOV eax, 0
    pathBuildObstaclesBody_00443a43:
        JB pathBuildObstaclesBody_00443a47
    pathBuildObstaclesBody_00443a45:
        FST st(1)
    pathBuildObstaclesBody_00443a47:
        FSTP st(0)
    pathBuildObstaclesBody_00443a49:
        FST dword ptr [ebp - 0x160]
    pathBuildObstaclesBody_00443a4f:
        FXCH st(5)
    pathBuildObstaclesBody_00443a51:
        FSUB dword ptr [ebp - 0x194]
    pathBuildObstaclesBody_00443a57:
        FSTP dword ptr [ebp - 0x174]
    pathBuildObstaclesBody_00443a5d:
        FXCH st(2)
    pathBuildObstaclesBody_00443a5f:
        FSUB dword ptr [ebp - 0x194]
    pathBuildObstaclesBody_00443a65:
        FSTP dword ptr [ebp - 0x170]
    pathBuildObstaclesBody_00443a6b:
        FXCH st(1)
    pathBuildObstaclesBody_00443a6d:
        FSUB dword ptr [ebp - 0x194]
    pathBuildObstaclesBody_00443a73:
        FSTP dword ptr [ebp - 0x16c]
    pathBuildObstaclesBody_00443a79:
        FLD dword ptr [ebp - 0x194]
    pathBuildObstaclesBody_00443a7f:
        FADD st(2), st(0)
    pathBuildObstaclesBody_00443a81:
        FADD st(1), st(0)
    pathBuildObstaclesBody_00443a83:
        FXCH st(2)
    pathBuildObstaclesBody_00443a85:
        FSTP dword ptr [ebp - 0x168]
    pathBuildObstaclesBody_00443a8b:
        FXCH st(1)
    pathBuildObstaclesBody_00443a8d:
        FADDP st(2), st(0)
    pathBuildObstaclesBody_00443a8f:
        FSTP dword ptr [ebp - 0x164]
    pathBuildObstaclesBody_00443a95:
        FSTP dword ptr [ebp - 0x160]
    pathBuildObstaclesBody_00443a9b:
        FLD dword ptr [ebp - 0x1ac]
    pathBuildObstaclesBody_00443aa1:
        FLD st(0)
    pathBuildObstaclesBody_00443aa3:
        FCHS
    pathBuildObstaclesBody_00443aa5:
        FLD dword ptr [ebp - 0x1a8]
    pathBuildObstaclesBody_00443aab:
        FLD st(0)
    pathBuildObstaclesBody_00443aad:
        FCHS
    pathBuildObstaclesBody_00443aaf:
        FLD dword ptr [ebp - 0x1a4]
    pathBuildObstaclesBody_00443ab5:
        FLD st(0)
    pathBuildObstaclesBody_00443ab7:
        FCHS
    pathBuildObstaclesBody_00443ab9:
        FXCH st(4)
    pathBuildObstaclesBody_00443abb:
        FMUL dword ptr [ebp - 0x1d0]
    pathBuildObstaclesBody_00443ac1:
        FXCH st(2)
    pathBuildObstaclesBody_00443ac3:
        FMUL dword ptr [ebp - 0x1cc]
    pathBuildObstaclesBody_00443ac9:
        FADDP st(2), st(0)
    pathBuildObstaclesBody_00443acb:
        FXCH st(3)
    pathBuildObstaclesBody_00443acd:
        FMUL dword ptr [ebp - 0x1c8]
    pathBuildObstaclesBody_00443ad3:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_00443ad5:
        FSTP dword ptr [ebp - 0x17c]
    pathBuildObstaclesBody_00443adb:
        FXCH st(2)
    pathBuildObstaclesBody_00443add:
        FMUL dword ptr [ebp - 0x1c4]
    pathBuildObstaclesBody_00443ae3:
        FXCH st(2)
    pathBuildObstaclesBody_00443ae5:
        FMUL dword ptr [ebp - 0x1c0]
    pathBuildObstaclesBody_00443aeb:
        FADDP st(2), st(0)
    pathBuildObstaclesBody_00443aed:
        FMUL dword ptr [ebp - 0x1bc]
    pathBuildObstaclesBody_00443af3:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_00443af5:
        FSTP dword ptr [ebp - 0x178]
    pathBuildObstaclesBody_00443afb:
        MOV dword ptr [ebp - 0x15c], edx
    pathBuildObstaclesBody_00443b01:
        LEA edx, [ebp - 0x5c]
    pathBuildObstaclesBody_00443b04:
        MOV dword ptr [ebp - 0x158], ebx
    pathBuildObstaclesBody_00443b0a:
        LEA ebx, [ebp - 0x144]
    pathBuildObstaclesBody_00443b10:
        MOV dword ptr [ebp - 0x154], eax
    pathBuildObstaclesBody_00443b16:
        LEA eax, [ebp - 0x15c]
    pathBuildObstaclesBody_00443b1c:
        PUSH eax
    pathBuildObstaclesBody_00443b1d:
        LEA eax, [ebp - 0x1f4]
    pathBuildObstaclesBody_00443b23:
        PUSH edx
    pathBuildObstaclesBody_00443b24:
        PUSH ebx
    pathBuildObstaclesBody_00443b25:
        PUSH ecx
    pathBuildObstaclesBody_00443b26:
        MOV ecx, dword ptr [pathGroundRegistry]
    pathBuildObstaclesBody_00443b2b:
        PUSH eax
    pathBuildObstaclesBody_00443b2c:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathGroundElement
    pathBuildObstaclesBody_00443b31:
        MOVZX eax, al
    pathBuildObstaclesBody_00443b34:
        TEST eax, eax
    pathBuildObstaclesBody_00443b36:
        JNE pathBuildObstaclesBody_00443b5e
    pathBuildObstaclesBody_00443b38:
        FLD dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_00443b3b:
        MOV eax, dword ptr [edi]
    pathBuildObstaclesBody_00443b3d:
        MOV ecx, edi
    pathBuildObstaclesBody_00443b3f:
        FADD dword ptr [pathRegistryLiteral_008f9d88]
    pathBuildObstaclesBody_00443b45:
        FSTP dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_00443b48:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 4]
    pathBuildObstaclesBody_00443b4b:
        FLD dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_00443b4e:
        FCOMPP
    pathBuildObstaclesBody_00443b50:
        FNSTSW ax
    pathBuildObstaclesBody_00443b52:
        SAHF
    pathBuildObstaclesBody_00443b53:
        JB pathBuildObstaclesBody_004436c6
    pathBuildObstaclesBody_00443b59:
        JMP pathBuildObstaclesBody_00443fbe
    pathBuildObstaclesBody_00443b5e:
        FLD dword ptr [pathRegistryLiteral_008f9d74]
    pathBuildObstaclesBody_00443b64:
        FLD dword ptr [ebp - 0x108]
    pathBuildObstaclesBody_00443b6a:
        FADD st(0), st(1)
    pathBuildObstaclesBody_00443b6c:
        FST dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_00443b6f:
        FLD dword ptr [pathRegistryLiteral_008f9d7c]
    pathBuildObstaclesBody_00443b75:
        FADD dword ptr [ebp - 0x104]
    pathBuildObstaclesBody_00443b7b:
        FCOMPP
    pathBuildObstaclesBody_00443b7d:
        FNSTSW ax
    pathBuildObstaclesBody_00443b7f:
        SAHF
    pathBuildObstaclesBody_00443b80:
        JB pathBuildObstaclesBody_008a7bf5
    pathBuildObstaclesBody_00443b86:
        FLD dword ptr [ebp - 0x24]
    pathBuildObstaclesBody_00443b89:
        MOV edx, 0x7f7fffff
    pathBuildObstaclesBody_00443b8e:
        MOV ebx, 0xff7fffff
    pathBuildObstaclesBody_00443b93:
        FLD dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_00443b96:
        FMUL st(1), st(0)
    pathBuildObstaclesBody_00443b98:
        FLD dword ptr [ebp - 0x20]
    pathBuildObstaclesBody_00443b9b:
        FMUL st(0), st(1)
    pathBuildObstaclesBody_00443b9d:
        FLD dword ptr [ebp - 0x14]
    pathBuildObstaclesBody_00443ba0:
        FMULP st(2), st(0)
    pathBuildObstaclesBody_00443ba2:
        FXCH st(2)
    pathBuildObstaclesBody_00443ba4:
        FADD dword ptr [ebp - 0x114]
    pathBuildObstaclesBody_00443baa:
        FST dword ptr [ebp - 0x2c]
    pathBuildObstaclesBody_00443bad:
        FXCH st(2)
    pathBuildObstaclesBody_00443baf:
        FADD dword ptr [ebp - 0x110]
    pathBuildObstaclesBody_00443bb5:
        FST dword ptr [ebp - 0x3c]
    pathBuildObstaclesBody_00443bb8:
        FXCH st(1)
    pathBuildObstaclesBody_00443bba:
        FADD dword ptr [ebp - 0x10c]
    pathBuildObstaclesBody_00443bc0:
        FST dword ptr [ebp - 0x34]
    pathBuildObstaclesBody_00443bc3:
        MOV dword ptr [ebp - 0x120], edx
    pathBuildObstaclesBody_00443bc9:
        MOV dword ptr [ebp - 0x11c], edx
    pathBuildObstaclesBody_00443bcf:
        MOV dword ptr [ebp - 0x118], edx
    pathBuildObstaclesBody_00443bd5:
        MOV dword ptr [ebp - 0x12c], ebx
    pathBuildObstaclesBody_00443bdb:
        MOV dword ptr [ebp - 0x128], ebx
    pathBuildObstaclesBody_00443be1:
        MOV dword ptr [ebp - 0x124], ebx
    pathBuildObstaclesBody_00443be7:
        MOV dword ptr [ebp - 0x74], 0xff7fffff
    pathBuildObstaclesBody_00443bee:
        MOV dword ptr [ebp - 0x70], 0xff7fffff
    pathBuildObstaclesBody_00443bf5:
        MOV dword ptr [ebp - 0x6c], 0xff7fffff
    pathBuildObstaclesBody_00443bfc:
        MOV dword ptr [ebp - 0xa0], 0x3fb5c28f
    pathBuildObstaclesBody_00443c06:
        MOV dword ptr [ebp - 0x9c], 0x40010cb2
    pathBuildObstaclesBody_00443c10:
        FXCH st(2)
    pathBuildObstaclesBody_00443c12:
        FST dword ptr [ebp - 0xdc]
    pathBuildObstaclesBody_00443c18:
        FXCH st(1)
    pathBuildObstaclesBody_00443c1a:
        FST dword ptr [ebp - 0xd8]
    pathBuildObstaclesBody_00443c20:
        MOV eax, dword ptr [ebp - 0xdc]
    pathBuildObstaclesBody_00443c26:
        FXCH st(2)
    pathBuildObstaclesBody_00443c28:
        FST dword ptr [ebp - 0xd4]
    pathBuildObstaclesBody_00443c2e:
        MOV dword ptr [ebp - 0x74], eax
    pathBuildObstaclesBody_00443c31:
        MOV ebx, dword ptr [ebp - 0xd8]
    pathBuildObstaclesBody_00443c37:
        MOV dword ptr [ebp - 0x70], ebx
    pathBuildObstaclesBody_00443c3a:
        MOV ecx, dword ptr [ebp - 0xd4]
    pathBuildObstaclesBody_00443c40:
        MOV dword ptr [ebp - 0x6c], ecx
    pathBuildObstaclesBody_00443c43:
        MOV dword ptr [ebp - 0x80], eax
    pathBuildObstaclesBody_00443c46:
        MOV dword ptr [ebp - 0x7c], ebx
    pathBuildObstaclesBody_00443c49:
        MOV dword ptr [ebp - 0x78], ecx
    pathBuildObstaclesBody_00443c4c:
        XOR ebx, ebx
    pathBuildObstaclesBody_00443c4e:
        FXCH st(1)
    pathBuildObstaclesBody_00443c50:
        FST dword ptr [ebp - 0xd0]
    pathBuildObstaclesBody_00443c56:
        FXCH st(2)
    pathBuildObstaclesBody_00443c58:
        FST dword ptr [ebp - 0xcc]
    pathBuildObstaclesBody_00443c5e:
        FXCH st(1)
    pathBuildObstaclesBody_00443c60:
        FST dword ptr [ebp - 0xc8]
    pathBuildObstaclesBody_00443c66:
        FLD dword ptr [ebp - 0xdc]
    pathBuildObstaclesBody_00443c6c:
        FSUBP st(3), st(0)
    pathBuildObstaclesBody_00443c6e:
        FLD dword ptr [ebp - 0xd8]
    pathBuildObstaclesBody_00443c74:
        FSUBP st(2), st(0)
    pathBuildObstaclesBody_00443c76:
        FLD st(1)
    pathBuildObstaclesBody_00443c78:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_00443c7a:
        FLD dword ptr [ebp - 0xd4]
    pathBuildObstaclesBody_00443c80:
        FSUBP st(2), st(0)
    pathBuildObstaclesBody_00443c82:
        FLD st(3)
    pathBuildObstaclesBody_00443c84:
        FXCH st(4)
    pathBuildObstaclesBody_00443c86:
        FST dword ptr [ebp - 0xc4]
    pathBuildObstaclesBody_00443c8c:
        FXCH st(4)
    pathBuildObstaclesBody_00443c8e:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_00443c90:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_00443c92:
        FXCH st(2)
    pathBuildObstaclesBody_00443c94:
        FST dword ptr [ebp - 0xc0]
    pathBuildObstaclesBody_00443c9a:
        FLD st(1)
    pathBuildObstaclesBody_00443c9c:
        FMUL st(0), st(0)
    pathBuildObstaclesBody_00443c9e:
        FXCH st(2)
    pathBuildObstaclesBody_00443ca0:
        FST dword ptr [ebp - 0xbc]
    pathBuildObstaclesBody_00443ca6:
        FXCH st(2)
    pathBuildObstaclesBody_00443ca8:
        FADDP st(3), st(0)
    pathBuildObstaclesBody_00443caa:
        FLD dword ptr [pathRegistryLiteral_008f9d78]
    pathBuildObstaclesBody_00443cb0:
        FCOM st(3)
    pathBuildObstaclesBody_00443cb2:
        FNSTSW ax
    pathBuildObstaclesBody_00443cb4:
        SAHF
    pathBuildObstaclesBody_00443cb5:
        JBE pathBuildObstaclesBody_00443cb9
    pathBuildObstaclesBody_00443cb7:
        FST st(3)
    pathBuildObstaclesBody_00443cb9:
        FSTP st(0)
    pathBuildObstaclesBody_00443cbb:
        FLD st(2)
    pathBuildObstaclesBody_00443cbd:
        FSQRT
    pathBuildObstaclesBody_00443cbf:
        FXCH st(3)
    pathBuildObstaclesBody_00443cc1:
        FST dword ptr [ebp - 0x94]
    pathBuildObstaclesBody_00443cc7:
        FXCH st(3)
    pathBuildObstaclesBody_00443cc9:
        FST dword ptr [ebp - 0x98]
    pathBuildObstaclesBody_00443ccf:
        FCOM dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_00443cd5:
        FNSTSW ax
    pathBuildObstaclesBody_00443cd7:
        SAHF
    pathBuildObstaclesBody_00443cd8:
        JE pathBuildObstaclesBody_00443fa3
    pathBuildObstaclesBody_00443cde:
        FSTP st(5)
    pathBuildObstaclesBody_00443ce0:
        FLD st(3)
    pathBuildObstaclesBody_00443ce2:
        FDIV st(0), st(5)
    pathBuildObstaclesBody_00443ce4:
        FLD st(1)
    pathBuildObstaclesBody_00443ce6:
        FXCH st(1)
    pathBuildObstaclesBody_00443ce8:
        FSTP dword ptr [ebp - 0xb8]
    pathBuildObstaclesBody_00443cee:
        FDIV st(0), st(5)
    pathBuildObstaclesBody_00443cf0:
        FXCH st(2)
    pathBuildObstaclesBody_00443cf2:
        FDIVR st(5), st(0)
    pathBuildObstaclesBody_00443cf4:
        FXCH st(2)
    pathBuildObstaclesBody_00443cf6:
        FSTP dword ptr [ebp - 0xb4]
    pathBuildObstaclesBody_00443cfc:
        FXCH st(4)
    pathBuildObstaclesBody_00443cfe:
        FSTP dword ptr [ebp - 0xb0]
    pathBuildObstaclesBody_00443d04:
        FXCH st(1)
    pathBuildObstaclesBody_00443d06:
        FDIV st(2), st(0)
    pathBuildObstaclesBody_00443d08:
        FDIV st(3), st(0)
    pathBuildObstaclesBody_00443d0a:
        FDIVP st(1), st(0)
    pathBuildObstaclesBody_00443d0c:
        FXCH st(1)
    pathBuildObstaclesBody_00443d0e:
        FSTP dword ptr [ebp - 0xac]
    pathBuildObstaclesBody_00443d14:
        LEA ecx, [ebp - 0x150]
    pathBuildObstaclesBody_00443d1a:
        FXCH st(1)
    pathBuildObstaclesBody_00443d1c:
        FSTP dword ptr [ebp - 0xa8]
    pathBuildObstaclesBody_00443d22:
        FSTP dword ptr [ebp - 0xa4]
    pathBuildObstaclesBody_00443d28:
        FLD dword ptr [ebp - 0x80]
    pathBuildObstaclesBody_00443d2b:
        FLD dword ptr [ebp - 0x2c]
    pathBuildObstaclesBody_00443d2e:
        FCOM st(1)
    pathBuildObstaclesBody_00443d30:
        FNSTSW ax
    pathBuildObstaclesBody_00443d32:
        SAHF
    pathBuildObstaclesBody_00443d33:
        JAE pathBuildObstaclesBody_00443d37
    pathBuildObstaclesBody_00443d35:
        FST st(1)
    pathBuildObstaclesBody_00443d37:
        FLD dword ptr [ebp - 0x74]
    pathBuildObstaclesBody_00443d3a:
        FCOM st(1)
    pathBuildObstaclesBody_00443d3c:
        FNSTSW ax
    pathBuildObstaclesBody_00443d3e:
        SAHF
    pathBuildObstaclesBody_00443d3f:
        FXCH st(1)
    pathBuildObstaclesBody_00443d41:
        JAE pathBuildObstaclesBody_00443d45
    pathBuildObstaclesBody_00443d43:
        FST st(1)
    pathBuildObstaclesBody_00443d45:
        FSTP st(0)
    pathBuildObstaclesBody_00443d47:
        FST dword ptr [ebp - 0x74]
    pathBuildObstaclesBody_00443d4a:
        FLD dword ptr [ebp - 0xcc]
    pathBuildObstaclesBody_00443d50:
        FLD dword ptr [ebp - 0x7c]
    pathBuildObstaclesBody_00443d53:
        FCOM st(1)
    pathBuildObstaclesBody_00443d55:
        FNSTSW ax
    pathBuildObstaclesBody_00443d57:
        SAHF
    pathBuildObstaclesBody_00443d58:
        FXCH st(1)
    pathBuildObstaclesBody_00443d5a:
        JBE pathBuildObstaclesBody_00443d5e
    pathBuildObstaclesBody_00443d5c:
        FST st(1)
    pathBuildObstaclesBody_00443d5e:
        FLD dword ptr [ebp - 0x70]
    pathBuildObstaclesBody_00443d61:
        FCOM st(1)
    pathBuildObstaclesBody_00443d63:
        FNSTSW ax
    pathBuildObstaclesBody_00443d65:
        SAHF
    pathBuildObstaclesBody_00443d66:
        JB pathBuildObstaclesBody_00443d6a
    pathBuildObstaclesBody_00443d68:
        FST st(1)
    pathBuildObstaclesBody_00443d6a:
        FSTP st(0)
    pathBuildObstaclesBody_00443d6c:
        FST dword ptr [ebp - 0x70]
    pathBuildObstaclesBody_00443d6f:
        FLD dword ptr [ebp - 0xc8]
    pathBuildObstaclesBody_00443d75:
        FLD dword ptr [ebp - 0x78]
    pathBuildObstaclesBody_00443d78:
        FCOM st(1)
    pathBuildObstaclesBody_00443d7a:
        FNSTSW ax
    pathBuildObstaclesBody_00443d7c:
        SAHF
    pathBuildObstaclesBody_00443d7d:
        FXCH st(1)
    pathBuildObstaclesBody_00443d7f:
        JBE pathBuildObstaclesBody_00443d83
    pathBuildObstaclesBody_00443d81:
        FST st(1)
    pathBuildObstaclesBody_00443d83:
        FLD dword ptr [ebp - 0x6c]
    pathBuildObstaclesBody_00443d86:
        FCOM st(1)
    pathBuildObstaclesBody_00443d88:
        FNSTSW ax
    pathBuildObstaclesBody_00443d8a:
        SAHF
    pathBuildObstaclesBody_00443d8b:
        LEA eax, [ebp - 0x144]
    pathBuildObstaclesBody_00443d91:
        JB pathBuildObstaclesBody_00443d95
    pathBuildObstaclesBody_00443d93:
        FST st(1)
    pathBuildObstaclesBody_00443d95:
        FSTP st(0)
    pathBuildObstaclesBody_00443d97:
        FST dword ptr [ebp - 0x6c]
    pathBuildObstaclesBody_00443d9a:
        FXCH st(5)
    pathBuildObstaclesBody_00443d9c:
        FSUB dword ptr [ebp - 0xa0]
    pathBuildObstaclesBody_00443da2:
        FSTP dword ptr [ebp - 0x80]
    pathBuildObstaclesBody_00443da5:
        FXCH st(2)
    pathBuildObstaclesBody_00443da7:
        FSUB dword ptr [ebp - 0xa0]
    pathBuildObstaclesBody_00443dad:
        FSTP dword ptr [ebp - 0x7c]
    pathBuildObstaclesBody_00443db0:
        FXCH st(1)
    pathBuildObstaclesBody_00443db2:
        FSUB dword ptr [ebp - 0xa0]
    pathBuildObstaclesBody_00443db8:
        FSTP dword ptr [ebp - 0x78]
    pathBuildObstaclesBody_00443dbb:
        FLD dword ptr [ebp - 0xa0]
    pathBuildObstaclesBody_00443dc1:
        FADD st(2), st(0)
    pathBuildObstaclesBody_00443dc3:
        FADD st(1), st(0)
    pathBuildObstaclesBody_00443dc5:
        FXCH st(2)
    pathBuildObstaclesBody_00443dc7:
        FSTP dword ptr [ebp - 0x74]
    pathBuildObstaclesBody_00443dca:
        FXCH st(1)
    pathBuildObstaclesBody_00443dcc:
        FADDP st(2), st(0)
    pathBuildObstaclesBody_00443dce:
        FSTP dword ptr [ebp - 0x70]
    pathBuildObstaclesBody_00443dd1:
        FSTP dword ptr [ebp - 0x6c]
    pathBuildObstaclesBody_00443dd4:
        FLD dword ptr [ebp - 0xb8]
    pathBuildObstaclesBody_00443dda:
        FLD st(0)
    pathBuildObstaclesBody_00443ddc:
        FCHS
    pathBuildObstaclesBody_00443dde:
        FLD dword ptr [ebp - 0xb4]
    pathBuildObstaclesBody_00443de4:
        FLD st(0)
    pathBuildObstaclesBody_00443de6:
        FCHS
    pathBuildObstaclesBody_00443de8:
        FLD dword ptr [ebp - 0xb0]
    pathBuildObstaclesBody_00443dee:
        FLD st(0)
    pathBuildObstaclesBody_00443df0:
        FCHS
    pathBuildObstaclesBody_00443df2:
        FXCH st(4)
    pathBuildObstaclesBody_00443df4:
        FMUL dword ptr [ebp - 0xdc]
    pathBuildObstaclesBody_00443dfa:
        FXCH st(2)
    pathBuildObstaclesBody_00443dfc:
        FMUL dword ptr [ebp - 0xd8]
    pathBuildObstaclesBody_00443e02:
        FADDP st(2), st(0)
    pathBuildObstaclesBody_00443e04:
        FXCH st(3)
    pathBuildObstaclesBody_00443e06:
        FMUL dword ptr [ebp - 0xd4]
    pathBuildObstaclesBody_00443e0c:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_00443e0e:
        FSTP dword ptr [ebp - 0x88]
    pathBuildObstaclesBody_00443e14:
        FXCH st(2)
    pathBuildObstaclesBody_00443e16:
        FMUL dword ptr [ebp - 0xd0]
    pathBuildObstaclesBody_00443e1c:
        FXCH st(2)
    pathBuildObstaclesBody_00443e1e:
        FMUL dword ptr [ebp - 0xcc]
    pathBuildObstaclesBody_00443e24:
        FADDP st(2), st(0)
    pathBuildObstaclesBody_00443e26:
        FMUL dword ptr [ebp - 0xc8]
    pathBuildObstaclesBody_00443e2c:
        FADDP st(1), st(0)
    pathBuildObstaclesBody_00443e2e:
        FSTP dword ptr [ebp - 0x84]
    pathBuildObstaclesBody_00443e34:
        MOV dword ptr [ebp - 0x5c], edx
    pathBuildObstaclesBody_00443e37:
        LEA edx, [ebp - 0x68]
    pathBuildObstaclesBody_00443e3a:
        MOV dword ptr [ebp - 0x68], ebx
    pathBuildObstaclesBody_00443e3d:
        MOV dword ptr [ebp - 0x64], ebx
    pathBuildObstaclesBody_00443e40:
        MOV dword ptr [ebp - 0x60], ebx
    pathBuildObstaclesBody_00443e43:
        LEA ebx, [ebp - 0x5c]
    pathBuildObstaclesBody_00443e46:
        PUSH edx
    pathBuildObstaclesBody_00443e47:
        PUSH ebx
    pathBuildObstaclesBody_00443e48:
        PUSH eax
    pathBuildObstaclesBody_00443e49:
        LEA eax, [ebp - 0x100]
    pathBuildObstaclesBody_00443e4f:
        PUSH ecx
    pathBuildObstaclesBody_00443e50:
        MOV ecx, dword ptr [pathGroundRegistry]
    pathBuildObstaclesBody_00443e55:
        PUSH eax
    pathBuildObstaclesBody_00443e56:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathGroundElement
    pathBuildObstaclesBody_00443e5b:
        MOVZX eax, al
    pathBuildObstaclesBody_00443e5e:
        TEST eax, eax
    pathBuildObstaclesBody_00443e60:
        JE pathBuildObstaclesBody_00443f51
    pathBuildObstaclesBody_00443e66:
        MOV ebx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00443e69:
        MOV ebx, dword ptr [ebx + 0x50]
    pathBuildObstaclesBody_00443e6c:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildObstaclesBody_00443e6f:
        LEA edx, [eax + ebx]
    pathBuildObstaclesBody_00443e72:
        MOV eax, dword ptr [edx + 4]
    pathBuildObstaclesBody_00443e75:
        LEA ecx, [eax + 1]
    pathBuildObstaclesBody_00443e78:
        MOV dword ptr [ebp - 0x38], edx
    pathBuildObstaclesBody_00443e7b:
        MOV edx, dword ptr [edx]
    pathBuildObstaclesBody_00443e7d:
        CMP ecx, edx
    pathBuildObstaclesBody_00443e7f:
        JG pathBuildObstaclesBody_00443e8a
    pathBuildObstaclesBody_00443e81:
        MOV dword ptr [ebx + esi*8 + 4], ecx
    pathBuildObstaclesBody_00443e85:
        JMP pathBuildObstaclesBody_00443f08
    pathBuildObstaclesBody_00443e8a:
        JLE pathBuildObstaclesBody_00443ea7
    pathBuildObstaclesBody_00443e8c:
        ADD ecx, 7
    pathBuildObstaclesBody_00443e8f:
        MOV eax, 0x80000001
    pathBuildObstaclesBody_00443e94:
        IMUL ecx
    pathBuildObstaclesBody_00443e96:
        ADD edx, ecx
    pathBuildObstaclesBody_00443e98:
        SAR edx, 2
    pathBuildObstaclesBody_00443e9b:
        SAR ecx, 0x1f
    pathBuildObstaclesBody_00443e9e:
        SUB edx, ecx
    pathBuildObstaclesBody_00443ea0:
        ADD edx, edx
    pathBuildObstaclesBody_00443ea2:
        ADD edx, edx
    pathBuildObstaclesBody_00443ea4:
        LEA ecx, [edx + edx]
    pathBuildObstaclesBody_00443ea7:
        MOV edx, dword ptr [ebx + esi*8 + 0xc]
    pathBuildObstaclesBody_00443eab:
        ADD ecx, ecx
    pathBuildObstaclesBody_00443ead:
        ADD ecx, ecx
    pathBuildObstaclesBody_00443eaf:
        MOV dword ptr [ebp - 0x30], edx
    pathBuildObstaclesBody_00443eb2:
        LEA eax, [ecx + ecx]
    pathBuildObstaclesBody_00443eb5:
        ADD eax, eax
    pathBuildObstaclesBody_00443eb7:
        ADD eax, eax
    pathBuildObstaclesBody_00443eb9:
        SUB eax, ecx
    pathBuildObstaclesBody_00443ebb:
        MOV ecx, dword ptr [edx]
    pathBuildObstaclesBody_00443ebd:
        MOV dword ptr [ebp - 0x28], ecx
    pathBuildObstaclesBody_00443ec0:
        MOV ecx, edx
    pathBuildObstaclesBody_00443ec2:
        PUSH eax
    pathBuildObstaclesBody_00443ec3:
        MOV eax, dword ptr [ebp - 0x28]
    pathBuildObstaclesBody_00443ec6:
        PUSH dword ptr [ebx + esi*8 + 8]
    pathBuildObstaclesBody_00443eca:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    pathBuildObstaclesBody_00443ecd:
        MOV dword ptr [ebp - 0x28], eax
    pathBuildObstaclesBody_00443ed0:
        MOV ecx, dword ptr [ebp - 0x30]
    pathBuildObstaclesBody_00443ed3:
        MOV eax, dword ptr [ecx]
    pathBuildObstaclesBody_00443ed5:
        MOV edx, dword ptr [ebp - 0x28]
    pathBuildObstaclesBody_00443ed8:
        PUSH edx
    pathBuildObstaclesBody_00443ed9:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL dword ptr [eax + 8]
    pathBuildObstaclesBody_00443edc:
        MOV ecx, eax
    pathBuildObstaclesBody_00443ede:
        MOV edx, dword ptr [ebp - 0x28]
    pathBuildObstaclesBody_00443ee1:
        TEST edx, edx
    pathBuildObstaclesBody_00443ee3:
        JE pathBuildObstaclesBody_00443f7d
    pathBuildObstaclesBody_00443ee9:
        SHR ecx, 2
    pathBuildObstaclesBody_00443eec:
        MOV eax, 0x24924925
    pathBuildObstaclesBody_00443ef1:
        MUL ecx
    pathBuildObstaclesBody_00443ef3:
        MOV eax, dword ptr [ebp - 0x28]
    pathBuildObstaclesBody_00443ef6:
        MOV dword ptr [ebx + esi*8], edx
    pathBuildObstaclesBody_00443ef9:
        MOV dword ptr [ebx + esi*8 + 8], eax
    pathBuildObstaclesBody_00443efd:
        MOV eax, dword ptr [ebx + esi*8 + 4]
    pathBuildObstaclesBody_00443f01:
        LEA edx, [eax + 1]
    pathBuildObstaclesBody_00443f04:
        MOV dword ptr [ebx + esi*8 + 4], edx
    pathBuildObstaclesBody_00443f08:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00443f0b:
        MOV ebx, dword ptr [edx + 0x50]
    pathBuildObstaclesBody_00443f0e:
        ADD eax, eax
    pathBuildObstaclesBody_00443f10:
        ADD eax, eax
    pathBuildObstaclesBody_00443f12:
        LEA edx, [eax + eax]
    pathBuildObstaclesBody_00443f15:
        ADD edx, edx
    pathBuildObstaclesBody_00443f17:
        ADD edx, edx
    pathBuildObstaclesBody_00443f19:
        SUB edx, eax
    pathBuildObstaclesBody_00443f1b:
        MOV eax, dword ptr [ebx + esi*8 + 8]
    pathBuildObstaclesBody_00443f1f:
        FLD dword ptr [ebp - 0x2c]
    pathBuildObstaclesBody_00443f22:
        FSTP dword ptr [edx + eax]
    pathBuildObstaclesBody_00443f25:
        FLD dword ptr [ebp - 0x3c]
    pathBuildObstaclesBody_00443f28:
        FSTP dword ptr [edx + eax + 4]
    pathBuildObstaclesBody_00443f2c:
        FLD dword ptr [ebp - 0x34]
    pathBuildObstaclesBody_00443f2f:
        FSTP dword ptr [edx + eax + 8]
    pathBuildObstaclesBody_00443f33:
        MOV dword ptr [edx + eax + 0xc], 0x3fb5c28f
    pathBuildObstaclesBody_00443f3b:
        MOV dword ptr [edx + eax + 0x10], 0x40010cb2
    pathBuildObstaclesBody_00443f43:
        FLD dword ptr [ebp - 0x1c]
    pathBuildObstaclesBody_00443f46:
        FSTP dword ptr [edx + eax + 0x18]
    pathBuildObstaclesBody_00443f4a:
        FLD dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_00443f4d:
        FSTP dword ptr [edx + eax + 0x14]
    pathBuildObstaclesBody_00443f51:
        FLD dword ptr [pathRegistryLiteral_008f9d74]
    pathBuildObstaclesBody_00443f57:
        FLD dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_00443f5a:
        FADD st(0), st(1)
    pathBuildObstaclesBody_00443f5c:
        FST dword ptr [ebp - 0x18]
    pathBuildObstaclesBody_00443f5f:
        FLD dword ptr [pathRegistryLiteral_008f9d7c]
    pathBuildObstaclesBody_00443f65:
        FADD dword ptr [ebp - 0x104]
    pathBuildObstaclesBody_00443f6b:
        FCOMPP
    pathBuildObstaclesBody_00443f6d:
        FNSTSW ax
    pathBuildObstaclesBody_00443f6f:
        SAHF
    pathBuildObstaclesBody_00443f70:
        JAE pathBuildObstaclesBody_00443b86
    pathBuildObstaclesBody_00443f76:
        FSTP st(0)
    pathBuildObstaclesBody_00443f78:
        JMP pathBuildObstaclesBody_00443b38
    pathBuildObstaclesBody_00443f7d:
        MOV eax, dword ptr [ebp - 0x44]
    pathBuildObstaclesBody_00443f80:
        LEA ecx, [ebx + eax + 8]
    pathBuildObstaclesBody_00443f84:
        LEA ebx, [ebx + eax + 4]
    pathBuildObstaclesBody_00443f88:
        PUSH 8
    pathBuildObstaclesBody_00443f8a:
        MOV edx, dword ptr [ebp - 0x38]
    pathBuildObstaclesBody_00443f8d:
        PUSH 0
    pathBuildObstaclesBody_00443f8f:
        PUSH 0x1c
    pathBuildObstaclesBody_00443f91:
        PUSH 1
    pathBuildObstaclesBody_00443f93:
        PUSH dword ptr [ebx]
    pathBuildObstaclesBody_00443f95:
        PUSH dword ptr [ebx + 8]
    pathBuildObstaclesBody_00443f98:
        PUSH ebx
    pathBuildObstaclesBody_00443f99:
        PUSHFD
        PUSHAD
        MOV ecx, dword ptr [ebp - 540]
        MOV edx, ebp
        CALL pathSnapshot
        POPAD
        POPFD
        CALL pathInsert
    pathBuildObstaclesBody_00443f9e:
        JMP pathBuildObstaclesBody_00443f08
    pathBuildObstaclesBody_00443fa3:
        FSTP st(0)
    pathBuildObstaclesBody_00443fa5:
        FXCH st(4)
    pathBuildObstaclesBody_00443fa7:
        FSTP dword ptr [ebp - 0xb8]
    pathBuildObstaclesBody_00443fad:
        MOV dword ptr [ebp - 0xb4], ebx
    pathBuildObstaclesBody_00443fb3:
        MOV dword ptr [ebp - 0xb0], ebx
    pathBuildObstaclesBody_00443fb9:
        JMP pathBuildObstaclesBody_00443d04
    pathBuildObstaclesBody_00443fbe:
        MOV eax, dword ptr [ebp - 0x4c]
    pathBuildObstaclesBody_00443fc1:
        INC eax
    pathBuildObstaclesBody_00443fc2:
        MOV edx, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_00443fc5:
        MOV dword ptr [ebp - 0x4c], eax
    pathBuildObstaclesBody_00443fc8:
        CMP eax, edx
    pathBuildObstaclesBody_00443fca:
        JL pathBuildObstaclesBody_0044368b
    pathBuildObstaclesBody_00443fd0:
        MOV edi, dword ptr [ebp - 0x58]
    pathBuildObstaclesBody_00443fd3:
        MOV esi, dword ptr [ebp - 0x54]
    pathBuildObstaclesBody_00443fd6:
        MOV ebx, dword ptr [ebp - 0x50]
    pathBuildObstaclesBody_00443fd9:
    pathBuildObstaclesBody_00443fdc:
    pathBuildObstaclesBody_00443fe3:
        MOV esp, ebp
    pathBuildObstaclesBody_00443fe5:
        POP ebp
    pathBuildObstaclesBody_00443fe6:
        RET
    pathBuildObstaclesBody_00443fe7:
        FSTP st(0)
    pathBuildObstaclesBody_00443fe9:
        MOV eax, 0x3f800000
    pathBuildObstaclesBody_00443fee:
        XOR edx, edx
    pathBuildObstaclesBody_00443ff0:
        XOR ebx, ebx
    pathBuildObstaclesBody_00443ff2:
        MOV dword ptr [ebp - 0x1ac], eax
    pathBuildObstaclesBody_00443ff8:
        MOV dword ptr [ebp - 0x1a8], edx
    pathBuildObstaclesBody_00443ffe:
        MOV dword ptr [ebp - 0x1a4], ebx
    pathBuildObstaclesBody_00444004:
        JMP pathBuildObstaclesBody_0044399e
    pathBuildObstaclesBody_00444009:
        FSTP st(0)
    pathBuildObstaclesBody_0044400b:
        FLD dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_00444011:
        FSTP dword ptr [ebp - 0x24]
    pathBuildObstaclesBody_00444014:
        FLD dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_0044401a:
        FSTP dword ptr [ebp - 0x20]
    pathBuildObstaclesBody_0044401d:
        FLD dword ptr [pathRegistryLiteral_008f9d64]
    pathBuildObstaclesBody_00444023:
        FSTP dword ptr [ebp - 0x14]
    pathBuildObstaclesBody_00444026:
        JMP pathBuildObstaclesBody_00443796
    pathBuildObstaclesBody_0044402b:
        MOV eax, dword ptr [ebp - 0x48]
    pathBuildObstaclesBody_0044402e:
        MOV edx, dword ptr [ebp - 0x40]
    pathBuildObstaclesBody_00444031:
        MOV dword ptr [edx + 0x4c], eax
    pathBuildObstaclesBody_00444034:
        JMP pathBuildObstaclesBody_0044367b
    pathBuildObstaclesBody_008a7bf5:
        FSTP st(0)
    pathBuildObstaclesBody_008a7bf7:
        JMP pathBuildObstaclesBody_00443b38
    }
}

void __fastcall pathCurveDestroy(NativeScorePathSegment* value, void*, std::uint32_t flags) {
    preparePathBindings(); PathKernelLifetime lifetime(36, 0x43b834);
    pathCurveDestroyBody(value, nullptr, flags, &lifetime); lifetime.armed = false;
}
void __fastcall pathLineSplit(NativeScorePathSegment* value, void*, float parameter,
    NativeScorePathSegment** first, NativeScorePathSegment** second) {
    preparePathBindings(); PathKernelLifetime lifetime(140, 0x43ba70);
    pathLineSplitBody(value, nullptr, parameter, first, second, &lifetime); lifetime.armed = false;
}
void __fastcall pathLineDraw(NativeScorePathSegment* value) {
    preparePathDrawing(); pathLineDrawBody(value);
}
void __fastcall pathCurveDraw(NativeScorePathSegment* value) {
    preparePathDrawing(); PathKernelLifetime lifetime(176, 0x43d7d4);
    pathCurveDrawBody(value, &lifetime); lifetime.armed = false;
}
std::uint32_t __fastcall pathAppendPiece(NativeScorePath* path, void*, NativeScorePathSegment* piece,
    std::uint8_t reversed) {
    preparePathBindings(); PathKernelLifetime lifetime(536, 0x43f454);
    const auto result = pathAppendPieceBody(path, nullptr, piece, reversed, &lifetime);
    lifetime.armed = false; return result;
}
void __fastcall pathGenerateUnordered(NativeScorePath* path, void* graph) {
    preparePathBindings(); PathKernelLifetime lifetime(240, 0x44102c);
    pathGenerateUnorderedBody(path, graph, &lifetime); lifetime.armed = false;
}
void pathReadBlock(const foundation::DataBlock& block) {
    preparePathBindings(); PathKernelLifetime lifetime(248, 0x43e6a8);
    pathReadBlockBody(&block, &lifetime); lifetime.armed = false;
}

// END CAR PATH REGISTRY KERNELS

// BEGIN CAR PATH SEGMENT TABLES
const NativeCarPathSegmentMethods pathAbstractMethods{
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::destroy)>(&pathLineDestroy),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::length)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::position)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::tangent)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::direction)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::closestParameter)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::width)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::curvature)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::split)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::obstacleGroup)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::setIndex)>(&_purecall),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::draw)>(&_purecall)
};
const NativeCarPathSegmentMethods pathLineMethods{
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::destroy)>(&pathLineDestroy),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::length)>(&pathLineLength),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::position)>(&pathLinePosition),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::tangent)>(&pathLineDirection),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::direction)>(&pathLineDirection),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::closestParameter)>(&pathLineClosest),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::width)>(&pathLineWidth),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::curvature)>(&pathLineCurvature),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::split)>(&pathLineSplit),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::obstacleGroup)>(&pathPieceIndex),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::setIndex)>(&pathPieceSetIndex),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::draw)>(&pathLineDraw)
};
const NativeCarPathSegmentMethods pathCurveMethods{
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::destroy)>(&pathCurveDestroy),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::length)>(&pathCurveLength),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::position)>(&pathCurvePosition),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::tangent)>(&pathCurveTangent),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::direction)>(&pathCurveDirection),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::closestParameter)>(&pathCurveClosest),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::width)>(&pathCurveWidth),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::curvature)>(&pathCurveCurvature),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::split)>(&pathCurveSplit),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::obstacleGroup)>(&pathPieceIndex),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::setIndex)>(&pathPieceSetIndex),
    reinterpret_cast<decltype(NativeCarPathSegmentMethods::draw)>(&pathCurveDraw)
};
// END CAR PATH SEGMENT TABLES
}

// BEGIN CAR PATH REGISTRY PUBLIC

NativeCarPlayerPathRegistry* ConstructGameCarPlayerPaths(NativeCarPlayerPathRegistry* value) {
    preparePathBindings(); return pathConstructRegistry(value);
}
void __fastcall BuildGameCarPathGraph(NativeCarPlayerPathRegistry* value, void*, float coefficient) {
    preparePathBindings(); PathKernelLifetime lifetime(208, 0x441efc);
    pathBuildGraphBody(value, nullptr, coefficient, &lifetime); lifetime.armed = false;
}
void __fastcall MapGameCarPathCheckpoints(NativeCarPlayerPathRegistry* value) {
    preparePathBindings(); PathKernelLifetime lifetime(104, 0x443030);
    pathMapCheckpointsBody(value, &lifetime); lifetime.armed = false;
}
void __fastcall BuildGameCarPathObstacles(NativeCarPlayerPathRegistry* value) {
    preparePathBindings(); PathKernelLifetime lifetime(536, 0x4434ac);
    pathBuildObstaclesBody(value, &lifetime); lifetime.armed = false;
}
void __fastcall GenerateGameCarPlayerPaths(std::int32_t requested) {
    preparePathBindings(); PathKernelLifetime lifetime(104, 0x441a54);
    pathGenerateResourcesBody(requested, &lifetime); lifetime.armed = false;
}
void GenerateSelectedGameCarPlayerPath() {
    preparePathBindings(); PathKernelLifetime lifetime(48, 0x43f224);
    pathGenerateSelectedBody(nullptr, &lifetime); lifetime.armed = false;
}

// END CAR PATH REGISTRY PUBLIC
// BEGIN CAR PATH LOAD
namespace {
//00453994 is the literal empty callback observed at both loader phases.
void __fastcall pathLoaderPhase(std::uint32_t) {}
const std::uint32_t pathStartMinimum = 0x7f7fffffu; //008f9d98
__declspec(naked) void __fastcall pathSelectStart(NativeCarPlayerPathRegistry*, const NativeScoreVector*) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        SUB esp, 0x98
        MOV dword ptr [ebp - 0x98], edi
        MOV dword ptr [ebp - 0x94], esi
        MOV dword ptr [ebp - 0x90], ebx
        MOV dword ptr [ebp - 0x84], ecx
        MOV eax, dword ptr [edx]
        MOV dword ptr [ebp - 0x24], eax
        MOV eax, dword ptr [edx + 4]
        MOV dword ptr [ebp - 0x20], eax
        MOV eax, dword ptr [edx + 8]
        MOV dword ptr [ebp - 0x1c], eax
    pathSelectStart_00444279:
        FLD dword ptr [pathStartMinimum]
    pathSelectStart_0044427f:
        XOR edi, edi
    pathSelectStart_00444281:
        MOV eax, dword ptr [ebp - 0x84]
    pathSelectStart_00444287:
        FSTP dword ptr [ebp - 0x88]
    pathSelectStart_0044428d:
        CMP dword ptr [eax + 4], 0
    pathSelectStart_00444291:
        JLE pathSelectStart_done
    pathSelectStart_00444297:
        MOV esi, dword ptr [ebp - 0x84]
    pathSelectStart_0044429d:
        MOV eax, dword ptr [esi + 8]
    pathSelectStart_004442a0:
        MOV esi, dword ptr [eax + edi*4]
    pathSelectStart_004442a3:
        MOV eax, dword ptr [esi]
    pathSelectStart_004442a5:
        LEA edx, [ebp - 0x24]
    pathSelectStart_004442a8:
        MOV ecx, esi
    pathSelectStart_004442aa:
        PUSH edx
    pathSelectStart_004442ab:
        CALL dword ptr [eax + 0x14]
    pathSelectStart_004442ae:
        MOV edx, dword ptr [esi]
    pathSelectStart_004442b0:
        ADD esp, -8
    pathSelectStart_004442b3:
        LEA eax, [ebp - 0x34]
    pathSelectStart_004442b6:
        MOV dword ptr [esp], eax
    pathSelectStart_004442b9:
        MOV ecx, esi
    pathSelectStart_004442bb:
        FSTP dword ptr [esp + 4]
    pathSelectStart_004442bf:
        CALL dword ptr [edx + 8]
    pathSelectStart_004442c2:
        FLD dword ptr [ebp - 0x34]
    pathSelectStart_004442c5:
        FSUB dword ptr [ebp - 0x24]
    pathSelectStart_004442c8:
        FLD dword ptr [ebp - 0x30]
    pathSelectStart_004442cb:
        FXCH st(1)
    pathSelectStart_004442cd:
        FMUL st(0), st(0)
    pathSelectStart_004442cf:
        FXCH st(1)
    pathSelectStart_004442d1:
        FSUB dword ptr [ebp - 0x20]
    pathSelectStart_004442d4:
        FMUL st(0), st(0)
    pathSelectStart_004442d6:
        FADDP st(1), st(0)
    pathSelectStart_004442d8:
        FLD dword ptr [ebp - 0x2c]
    pathSelectStart_004442db:
        FSUB dword ptr [ebp - 0x1c]
    pathSelectStart_004442de:
        FMUL st(0), st(0)
    pathSelectStart_004442e0:
        FADDP st(1), st(0)
    pathSelectStart_004442e2:
        FCOM dword ptr [ebp - 0x88]
    pathSelectStart_004442e8:
        FNSTSW ax
    pathSelectStart_004442ea:
        SAHF
    pathSelectStart_004442eb:
        JAE pathSelectStart_0044430e
    pathSelectStart_004442ed:
        FST dword ptr [ebp - 0x88]
    pathSelectStart_004442f3:
        MOV esi, dword ptr [ebp - 0x84]
    pathSelectStart_004442f9:
        MOV dword ptr [esi + 0x58], edi
    pathSelectStart_004442fc:
        MOV eax, dword ptr [ebp - 0x24]
    pathSelectStart_004442ff:
        MOV dword ptr [esi + 0x5c], eax
    pathSelectStart_00444302:
        MOV edx, dword ptr [ebp - 0x20]
    pathSelectStart_00444305:
        MOV dword ptr [esi + 0x60], edx
    pathSelectStart_00444308:
        MOV ecx, dword ptr [ebp - 0x1c]
    pathSelectStart_0044430b:
        MOV dword ptr [esi + 0x64], ecx
    pathSelectStart_0044430e:
        FSTP st(0)
    pathSelectStart_00444310:
        INC edi
    pathSelectStart_00444311:
        MOV eax, dword ptr [ebp - 0x84]
    pathSelectStart_00444317:
        CMP edi, dword ptr [eax + 4]
    pathSelectStart_0044431a:
        JL pathSelectStart_00444297
    pathSelectStart_00444320:
        JMP pathSelectStart_done
    pathSelectStart_done:
        MOV edi, dword ptr [ebp - 0x98]
        MOV esi, dword ptr [ebp - 0x94]
        MOV ebx, dword ptr [ebp - 0x90]
        MOV esp, ebp
        POP ebp
        RET
    }
}
}

//0044403c: filename ECX, requested count EDX, raceMode stack RET04.
void BindGameCarPlayerPathMath(const foundation::MathTables& tables) {
    if (pathMathOwner && pathMathOwner != &tables)
        throw std::logic_error("Car-path MathTables owner already bound");
    pathMathOwner = &tables;
    pathSqrtMantissas = tables.SqrtMantissas().data();
}
void UnbindGameCarPlayerPathMath(const foundation::MathTables& tables) noexcept {
    if (pathMathOwner != &tables) return;
    pathSqrtMantissas = nullptr;
    pathMathOwner = nullptr;
}

//0044403c: filename ECX, requested count EDX, raceMode stack RET04.
void LoadGameCarPlayerPaths(const char* filename, std::int32_t requestedPathCount,
    std::int32_t raceMode) {
    preparePathBindings();
    pathLoaderPhase(1);
    (void)NativeRaceModeName(raceMode); //004fd020, observed discarded result
    auto* registry = static_cast<NativeCarPlayerPathRegistry*>(
        pathTemporaryAllocator->methods->allocate(pathTemporaryAllocator, 0x78));
    if (registry) pathConstructRegistry(registry); //integer-only constructor00441e84
    *pathRegistryCell = registry; //old00930ca0 is not released by453994
    if (!filename) return;
    foundation::DataBlock block;
    (void)LoadActorDataBlock(block, filename); //682000 constructor/load bridge
    if (block.BlockCount() == 0 && block.ParamCount() == 0) return;
    pathReadBlock(block);
    registry = *pathRegistryCell; //native reloads the canonical cell after parser
    if (registry->paths.count == 0) return;
    MapGameCarPathCheckpoints(registry);
    BuildGameCarPathGraph(*pathRegistryCell, nullptr, raceMode == 7 ? 3.0f : 0.5f);
    registry = *pathRegistryCell;
    registry->selectedIndex = 0; //selectedStart is untouched unless a closer piece wins
    const auto& settings = AIBehaviorChild(block, "settings"); //first resets canonical009a10e8
    if (settings.FindNextParam(settings.FindName("start"), -1) >= 0) {
        NativeScoreVector point;
        const NativeScoreVector fallback{0.0f, 0.0f, 0.0f};
        pathBlockPoint(&settings, nullptr, &point, "start", &fallback);
        pathSelectStart(registry, &point); //copy requested point, not projected point
    }
    BuildGameCarPathObstacles(*pathRegistryCell);
    if (raceMode == 7) GenerateGameCarPlayerPaths(requestedPathCount);
    else GenerateSelectedGameCarPlayerPath();
    pathLoaderPhase(0);
    //The semantic owning DataBlock ends here, after generation and final phase.
}

// END CAR PATH LOAD
}
