#include "GameAIPathPlanner.h"
#include "GameAISourceBindings.h"
#include "GameCarPlayerPaths.h"
#include "GameAIDebug.h"
#include <cstring>

namespace lrc::game {
using lrc_score_host::defaultAllocator;
namespace {
template<class T, class F> T slot(F value) { return reinterpret_cast<T>(value); }
void __fastcall destroyCallback(NativeAIPathCallback* value, void*, std::uint32_t flags) { //00450d90,empty body0044016c
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
const NativeAIPathCallbackMethods callbackMethods = { //009c5b48
    slot<decltype(NativeAIPathCallbackMethods::destroy)>(&destroyCallback),
    slot<decltype(NativeAIPathCallbackMethods::choose)>(&AIPathCallbackChoose),
    slot<decltype(NativeAIPathCallbackMethods::minimum)>(&AIPathCallbackMinimum)};
}
const NativeAIPathCallbackMethods& AIPathCallbackMethods() { return callbackMethods; }
NativeAIPathPlanner* ConstructAIPathPlanner(NativeAIPathPlanner* value, NativeAIPathCallback* callback, std::uint32_t flags) { //00453998
    value->wordsfa8[9] = flags;
    value->callback = callback;
    callback->planner = value; //original unchecked callback pointer
    std::memset(value->wordsfa8, 0, 8 * 4); //fa8..fc4
    value->wordsfa8[8] = 0xffffffffu; //fc8
    value->positiveLimit = 200;
    value->negativeLimit = 100;
    for (std::int32_t i = 0; i < 100; ++i) {
        auto& positive = value->forward[i];
        auto& negative = value->reverse[i];
        const auto first = value->positiveLimit;
        const auto second = -value->negativeLimit;
        __asm {
            fild first
            mov eax, value
        }
        float positiveCost, negativeCost;
        __asm {
            fstp positiveCost
            fild second
            fstp negativeCost
        }
        positive.cost = positiveCost;
        positive.coefficient = 0;
        positive.active = 0;
        negative.cost = negativeCost;
        negative.coefficient = 0;
        negative.active = 0;
        //linkedIndex and interval are not initialized by00453998.
    }
    return value;
}
void DestroyAIPathPlanner(NativeAIPathPlanner* value, std::uint32_t flags) { //00453a58/00450bbc
    if (value->callback) { value->callback->methods->destroy(value->callback, 1); value->callback = nullptr; }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}

namespace {
std::uint32_t __fastcall advanceAIPathPlannerBody(NativeAIPathPlanner*, ScoreNativeTable<NativeAITrafficBox>*); //00453b54
void __fastcall drawAIPathPlannerBody(NativeAIPathPlanner*, ScoreNativeTable<NativeScoreVector>*); //00454e00
void __fastcall queryAITrafficBoxes(const NativeScoreVector* position, ScoreNativeTable<NativeAITrafficBox>* output, float radius) {
    GameAIPlayerServices::Required().traffic.QueryBoxes(*position, radius, *output); //deferred00405b30 boundary
}
void __fastcall releaseAITrafficBoxes(ScoreNativeTable<NativeAITrafficBox>* value, void*) { value->release(); }
void __fastcall releaseAIPlannerPoints(ScoreNativeTable<NativeScoreVector>* value, void*) { value->release(); }
struct TrafficLifetime {
    ScoreNativeTable<NativeAITrafficBox> value{0,0,nullptr,nullptr};
    ~TrafficLifetime() noexcept(false) { if (value.entries) value.allocator->methods->release(value.allocator, value.entries); }
};
struct PointsLifetime {
    ScoreNativeTable<NativeScoreVector> value{0,0,nullptr,nullptr};
    ~PointsLifetime() noexcept(false) { if (value.entries) value.allocator->methods->release(value.allocator, value.entries); }
};
std::int32_t __fastcall aiInsertArray(void** destination, void* table, std::int32_t* count,
    NativeScoreAllocator* allocator, std::int32_t at, std::int32_t added,
    std::uint32_t size, const void* source, std::uint32_t growth) {
    auto* capacity = static_cast<std::int32_t*>(table);
    return lrc_score_host::insertArray(destination, capacity, count, allocator, at, added, size, source, growth);
}
}
void __fastcall AdvanceAIPathPlanner(NativeAIPathPlanner* value, void*) { //00453b54
    TrafficLifetime lifetime;
    advanceAIPathPlannerBody(value, &lifetime.value);
}
void __fastcall DrawAIPathPlanner(NativeAIPathPlanner* value, void*) { //00454e00
    PointsLifetime lifetime;
    drawAIPathPlannerBody(value, &lifetime.value);
}

// BEGIN AI PLANNER SOURCE KERNELS
const std::uint32_t aiplannerLiteral_008fa294 = 0x3f800000u;
const std::uint32_t aiplannerLiteral_008fa2ac = 0x00000000u;
const std::uint32_t aiplannerLiteral_008fa2b0 = 0x3f000000u;
const std::uint32_t aiplannerLiteral_008fa300 = 0x3e99999au;
const std::uint32_t aiplannerLiteral_008fa2b4 = 0xbe19999au;
const std::uint32_t aiplannerLiteral_008fa2b8 = 0x3e19999au;
const std::uint32_t aiplannerLiteral_008fa2bc = 0x42480000u;
const std::uint32_t aiplannerLiteral_008fa2c0 = 0x00000000u;
const std::uint32_t aiplannerLiteral_008fa2d8 = 0x00000000u;
const std::uint64_t aiplannerLiteral_008fa268 = 0x3fe999999999999aull;
const std::uint32_t aiplannerLiteral_008fa2dc = 0x00000000u;
const std::uint64_t aiplannerLiteral_008fa270 = 0x3fe999999999999aull;
const std::uint32_t aiplannerLiteral_008fa2f4 = 0x3e99999au;
const std::uint32_t aiplannerLiteral_008fa2e8 = 0xbe19999au;
const std::uint32_t aiplannerLiteral_008fa2ec = 0x3e19999au;
const std::uint32_t aiplannerLiteral_008fa2f0 = 0x42480000u;
const std::uint32_t aiplannerLiteral_008fa2f8 = 0x41200000u;
const std::uint32_t aiplannerLiteral_008fa298 = 0x00000000u;
const std::uint32_t aiplannerLiteral_008fa2a0 = 0xbe19999au;
const std::uint32_t aiplannerLiteral_008fa2a4 = 0x3e19999au;
const std::uint32_t aiplannerLiteral_008fa2a8 = 0x42480000u;
const std::uint32_t aiplannerLiteral_008fa2c4 = 0x3dcccccdu;
const std::uint32_t aiplannerLiteral_008fa2c8 = 0x00000000u;
const std::uint32_t aiplannerLiteral_008fa2cc = 0x3e99999au;

void __fastcall SetAIPathPlannerOwner(NativeAIPathPlanner*, void*, NativeAIPlayer*);
void __fastcall SetAIPathPlannerOwnerAndRange(NativeAIPathPlanner*, void*, NativeGameCarPlayer*, float);
void __fastcall SetAIPathPlannerVehicleState(NativeAIPathPlanner*, void*, NativeGameCarPlayer*, float, float);
std::uint32_t __fastcall WriteAIPathIntersection(NativeAIPathPlanner*, void*, NativeAIPathInterval*, float, const float*, const NativeScoreTransform*, const float*);
NativeAIPathInterval* __stdcall WriteAIPathInterval(NativeAIPathInterval*, float, float);
void __fastcall ApplyAIPathPenalty(NativeAIPathPlanner*, void*, NativeAIPathInterval*, float, float, float, float);
std::uint32_t __fastcall ChooseAIPathPlannerTarget(NativeAIPathPlanner*, void*, float*, float*);
std::int32_t __fastcall FindAIPathObstruction(NativeAIPathPlanner*, void*, std::int32_t, float, std::int32_t, float, std::int32_t);
std::uint32_t __fastcall AIPathCallbackMinimum(NativeAIPathCallback*, void*, float, float*);
std::uint32_t __fastcall AIPathCallbackChoose(NativeAIPathCallback*, void*, float*, float*);
__declspec(naked) void __fastcall SetAIPathPlannerOwner(NativeAIPathPlanner*, void*, NativeAIPlayer*) { //00453a7c
    __asm {
    SetAIPathPlannerOwner_00453a7c:
        MOV eax, dword ptr [esp + 4]
    SetAIPathPlannerOwner_00453a80:
        MOV edx, dword ptr [eax + 8]
    SetAIPathPlannerOwner_00453a83:
        ADD esp, -8
    SetAIPathPlannerOwner_00453a86:
        MOV dword ptr [esp], eax
    SetAIPathPlannerOwner_00453a89:
        FLD dword ptr [aiplannerLiteral_008fa294]
    SetAIPathPlannerOwner_00453a8f:
        FSUB dword ptr [eax + 0xf8]
    SetAIPathPlannerOwner_00453a95:
        FMUL dword ptr [edx + 0x2e4]
    SetAIPathPlannerOwner_00453a9b:
        FSTP dword ptr [esp + 4]
    SetAIPathPlannerOwner_00453a9f:
        CALL SetAIPathPlannerOwnerAndRange
    SetAIPathPlannerOwner_00453aa4:
        RET 4
    }
}
__declspec(naked) void __fastcall SetAIPathPlannerOwnerAndRange(NativeAIPathPlanner*, void*, NativeGameCarPlayer*, float) { //00453aa8
    __asm {
    SetAIPathPlannerOwnerAndRange_00453aa8:
        PUSH edi
    SetAIPathPlannerOwnerAndRange_00453aa9:
        PUSH esi
    SetAIPathPlannerOwnerAndRange_00453aaa:
        MOV edi, ecx
    SetAIPathPlannerOwnerAndRange_00453aac:
        MOV esi, dword ptr [esp + 0xc]
    SetAIPathPlannerOwnerAndRange_00453ab0:
        MOV eax, dword ptr [esi]
    SetAIPathPlannerOwnerAndRange_00453ab2:
        MOV ecx, esi
    SetAIPathPlannerOwnerAndRange_00453ab4:
        CALL dword ptr [eax + 0x34]
    SetAIPathPlannerOwnerAndRange_00453ab7:
        ADD esp, -0xc
    SetAIPathPlannerOwnerAndRange_00453aba:
        MOV eax, dword ptr [esp + 0x1c]
    SetAIPathPlannerOwnerAndRange_00453abe:
        MOV ecx, edi
    SetAIPathPlannerOwnerAndRange_00453ac0:
        MOV dword ptr [esp], esi
    SetAIPathPlannerOwnerAndRange_00453ac3:
        FSTP dword ptr [esp + 4]
    SetAIPathPlannerOwnerAndRange_00453ac7:
        MOV dword ptr [esp + 8], eax
    SetAIPathPlannerOwnerAndRange_00453acb:
        CALL SetAIPathPlannerVehicleState
    SetAIPathPlannerOwnerAndRange_00453ad0:
        POP esi
    SetAIPathPlannerOwnerAndRange_00453ad1:
        POP edi
    SetAIPathPlannerOwnerAndRange_00453ad2:
        RET 8
    }
}
__declspec(naked) void __fastcall SetAIPathPlannerVehicleState(NativeAIPathPlanner*, void*, NativeGameCarPlayer*, float, float) { //00453ad8
    __asm {
    SetAIPathPlannerVehicleState_00453ad8:
        PUSH esi
    SetAIPathPlannerVehicleState_00453ad9:
        PUSH ebp
    SetAIPathPlannerVehicleState_00453ada:
        MOV esi, ecx
    SetAIPathPlannerVehicleState_00453adc:
        MOV ebp, dword ptr [esp + 0xc]
    SetAIPathPlannerVehicleState_00453ae0:
        MOV dword ptr [esi + 0xfbc], ebp
    SetAIPathPlannerVehicleState_00453ae6:
        MOV edx, dword ptr [ebp + 8]
    SetAIPathPlannerVehicleState_00453ae9:
        MOV eax, dword ptr [edx + 0x2e4]
    SetAIPathPlannerVehicleState_00453aef:
        LEA edx, [esi + 0xfa8]
    SetAIPathPlannerVehicleState_00453af5:
        MOV dword ptr [esi + 0xfb4], eax
    SetAIPathPlannerVehicleState_00453afb:
        MOV ecx, dword ptr [ebp + 8]
    SetAIPathPlannerVehicleState_00453afe:
        MOV eax, dword ptr [ecx]
    SetAIPathPlannerVehicleState_00453b00:
        PUSH edx
    SetAIPathPlannerVehicleState_00453b01:
        CALL dword ptr [eax + 4]
    SetAIPathPlannerVehicleState_00453b04:
        MOV eax, dword ptr [ebp + 0xc]
    SetAIPathPlannerVehicleState_00453b07:
        MOV edx, dword ptr [esp + 0x14]
    SetAIPathPlannerVehicleState_00453b0b:
        MOV dword ptr [esi + 0xfb8], eax
    SetAIPathPlannerVehicleState_00453b11:
        MOV dword ptr [esi + 0xfc0], edx
    SetAIPathPlannerVehicleState_00453b17:
        CMP dword ptr [ebp + 0x24], 0
    SetAIPathPlannerVehicleState_00453b1b:
        JE SetAIPathPlannerVehicleState_00453b35
    SetAIPathPlannerVehicleState_00453b1d:
        MOV eax, dword ptr [ebp + 0x2c]
    SetAIPathPlannerVehicleState_00453b20:
        MOV dword ptr [esi + 0xfc4], eax
    SetAIPathPlannerVehicleState_00453b26:
        MOV dword ptr [esi + 0xfc8], 0xffffffff
    SetAIPathPlannerVehicleState_00453b30:
        POP ebp
    SetAIPathPlannerVehicleState_00453b31:
        POP esi
    SetAIPathPlannerVehicleState_00453b32:
        RET 0xc
    SetAIPathPlannerVehicleState_00453b35:
        MOV eax, dword ptr [esp + 0x10]
    SetAIPathPlannerVehicleState_00453b39:
        MOV ecx, ebp
    SetAIPathPlannerVehicleState_00453b3b:
        MOV dword ptr [esi + 0xfc4], eax
    SetAIPathPlannerVehicleState_00453b41:
        MOV edx, dword ptr [ebp]
    SetAIPathPlannerVehicleState_00453b44:
        CALL dword ptr [edx + 0x30]
    SetAIPathPlannerVehicleState_00453b47:
        MOV dword ptr [esi + 0xfc8], eax
    SetAIPathPlannerVehicleState_00453b4d:
        POP ebp
    SetAIPathPlannerVehicleState_00453b4e:
        POP esi
    SetAIPathPlannerVehicleState_00453b4f:
        RET 0xc
    }
}
__declspec(naked) std::uint32_t __fastcall WriteAIPathIntersection(NativeAIPathPlanner*, void*, NativeAIPathInterval*, float, const float*, const NativeScoreTransform*, const float*) { //00454728
    __asm {
    WriteAIPathIntersection_00454728:
        PUSH ebp
    WriteAIPathIntersection_00454729:
        MOV ebp, esp
    WriteAIPathIntersection_0045472b:
        SUB esp, 0xc4
    WriteAIPathIntersection_00454731:
        MOV dword ptr [ebp - 0x1c], edi
    WriteAIPathIntersection_00454734:
        MOV dword ptr [ebp - 0x18], esi
    WriteAIPathIntersection_00454737:
        MOV dword ptr [ebp - 0x14], ebx
    WriteAIPathIntersection_0045473a:
        MOV ebx, ecx
    WriteAIPathIntersection_0045473c:
        MOV edx, dword ptr [ebp + 0x10]
    WriteAIPathIntersection_0045473f:
        MOV eax, dword ptr [edx]
    WriteAIPathIntersection_00454741:
        XOR ecx, ecx
    WriteAIPathIntersection_00454743:
        MOV dword ptr [ebp - 0x4c], eax
    WriteAIPathIntersection_00454746:
        MOV eax, dword ptr [edx + 8]
    WriteAIPathIntersection_00454749:
        MOV esi, dword ptr [ebp - 0x4c]
    WriteAIPathIntersection_0045474c:
        MOV dword ptr [ebp - 0x44], eax
    WriteAIPathIntersection_0045474f:
        MOV eax, dword ptr [edx + 0xc]
    WriteAIPathIntersection_00454752:
        MOV dword ptr [ebp - 0x40], eax
    WriteAIPathIntersection_00454755:
        MOV eax, dword ptr [edx + 0x14]
    WriteAIPathIntersection_00454758:
        MOV edx, dword ptr [ebp - 0x44]
    WriteAIPathIntersection_0045475b:
        MOV dword ptr [ebp - 0x38], eax
    WriteAIPathIntersection_0045475e:
        MOV eax, dword ptr [ebp - 0x40]
    WriteAIPathIntersection_00454761:
        MOV edi, dword ptr [ebp - 0x38]
    WriteAIPathIntersection_00454764:
        FLD dword ptr [aiplannerLiteral_008fa2ac]
    WriteAIPathIntersection_0045476a:
        MOV dword ptr [ebp - 0x48], ecx
    WriteAIPathIntersection_0045476d:
        MOV dword ptr [ebp - 0x3c], ecx
    WriteAIPathIntersection_00454770:
        MOV dword ptr [ebp - 0x70], eax
    WriteAIPathIntersection_00454773:
        MOV dword ptr [ebp - 0x6c], ecx
    WriteAIPathIntersection_00454776:
        MOV dword ptr [ebp - 0x68], edx
    WriteAIPathIntersection_00454779:
        MOV dword ptr [ebp - 0x7c], esi
    WriteAIPathIntersection_0045477c:
        MOV dword ptr [ebp - 0x78], ecx
    WriteAIPathIntersection_0045477f:
        MOV dword ptr [ebp - 0x74], edi
    WriteAIPathIntersection_00454782:
        MOV dword ptr [ebp - 0x64], eax
    WriteAIPathIntersection_00454785:
        MOV dword ptr [ebp - 0x60], 0
    WriteAIPathIntersection_0045478c:
        MOV dword ptr [ebp - 0x5c], edx
    WriteAIPathIntersection_0045478f:
        MOV dword ptr [ebp - 0x58], esi
    WriteAIPathIntersection_00454792:
        MOV edx, dword ptr [ebp + 0x14]
    WriteAIPathIntersection_00454795:
        MOV dword ptr [ebp - 0x54], 0
    WriteAIPathIntersection_0045479c:
        MOV dword ptr [ebp - 0x50], edi
    WriteAIPathIntersection_0045479f:
        FLD dword ptr [edx]
    WriteAIPathIntersection_004547a1:
        FMUL dword ptr [ebp - 0x4c]
    WriteAIPathIntersection_004547a4:
        FADD dword ptr [edx + 0x24]
    WriteAIPathIntersection_004547a7:
        FLD dword ptr [edx + 0xc]
    WriteAIPathIntersection_004547aa:
        FMUL dword ptr [ebp - 0x48]
    WriteAIPathIntersection_004547ad:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004547af:
        FLD dword ptr [edx + 0x18]
    WriteAIPathIntersection_004547b2:
        FMUL dword ptr [ebp - 0x44]
    WriteAIPathIntersection_004547b5:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004547b7:
        FSTP dword ptr [ebp - 0x88]
    WriteAIPathIntersection_004547bd:
        FLD dword ptr [edx + 4]
    WriteAIPathIntersection_004547c0:
        FMUL dword ptr [ebp - 0x4c]
    WriteAIPathIntersection_004547c3:
        FADD dword ptr [edx + 0x28]
    WriteAIPathIntersection_004547c6:
        FLD dword ptr [edx + 0x10]
    WriteAIPathIntersection_004547c9:
        FMUL dword ptr [ebp - 0x48]
    WriteAIPathIntersection_004547cc:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004547ce:
        FLD dword ptr [edx + 0x1c]
    WriteAIPathIntersection_004547d1:
        FMUL dword ptr [ebp - 0x44]
    WriteAIPathIntersection_004547d4:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004547d6:
        FSTP dword ptr [ebp - 0x84]
    WriteAIPathIntersection_004547dc:
        FLD dword ptr [edx + 8]
    WriteAIPathIntersection_004547df:
        FMUL dword ptr [ebp - 0x4c]
    WriteAIPathIntersection_004547e2:
        FADD dword ptr [edx + 0x2c]
    WriteAIPathIntersection_004547e5:
        FLD dword ptr [edx + 0x14]
    WriteAIPathIntersection_004547e8:
        FMUL dword ptr [ebp - 0x48]
    WriteAIPathIntersection_004547eb:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004547ed:
        FLD dword ptr [edx + 0x20]
    WriteAIPathIntersection_004547f0:
        FMUL dword ptr [ebp - 0x44]
    WriteAIPathIntersection_004547f3:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004547f5:
        FSTP dword ptr [ebp - 0x80]
    WriteAIPathIntersection_004547f8:
        MOV eax, dword ptr [ebp - 0x88]
    WriteAIPathIntersection_004547fe:
        MOV dword ptr [ebp - 0x4c], eax
    WriteAIPathIntersection_00454801:
        MOV eax, dword ptr [ebp - 0x84]
    WriteAIPathIntersection_00454807:
        MOV dword ptr [ebp - 0x48], eax
    WriteAIPathIntersection_0045480a:
        MOV eax, dword ptr [ebp - 0x80]
    WriteAIPathIntersection_0045480d:
        MOV dword ptr [ebp - 0x44], eax
    WriteAIPathIntersection_00454810:
        FLD dword ptr [edx]
    WriteAIPathIntersection_00454812:
        FMUL dword ptr [ebp - 0x40]
    WriteAIPathIntersection_00454815:
        FADD dword ptr [edx + 0x24]
    WriteAIPathIntersection_00454818:
        FLD dword ptr [edx + 0xc]
    WriteAIPathIntersection_0045481b:
        FMUL dword ptr [ebp - 0x3c]
    WriteAIPathIntersection_0045481e:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454820:
        FLD dword ptr [edx + 0x18]
    WriteAIPathIntersection_00454823:
        FMUL dword ptr [ebp - 0x38]
    WriteAIPathIntersection_00454826:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454828:
        FSTP dword ptr [ebp - 0x94]
    WriteAIPathIntersection_0045482e:
        FLD dword ptr [edx + 4]
    WriteAIPathIntersection_00454831:
        FMUL dword ptr [ebp - 0x40]
    WriteAIPathIntersection_00454834:
        FADD dword ptr [edx + 0x28]
    WriteAIPathIntersection_00454837:
        FLD dword ptr [edx + 0x10]
    WriteAIPathIntersection_0045483a:
        FMUL dword ptr [ebp - 0x3c]
    WriteAIPathIntersection_0045483d:
        FADDP st(1), st(0)
    WriteAIPathIntersection_0045483f:
        FLD dword ptr [edx + 0x1c]
    WriteAIPathIntersection_00454842:
        FMUL dword ptr [ebp - 0x38]
    WriteAIPathIntersection_00454845:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454847:
        FSTP dword ptr [ebp - 0x90]
    WriteAIPathIntersection_0045484d:
        FLD dword ptr [edx + 8]
    WriteAIPathIntersection_00454850:
        FMUL dword ptr [ebp - 0x40]
    WriteAIPathIntersection_00454853:
        FADD dword ptr [edx + 0x2c]
    WriteAIPathIntersection_00454856:
        FLD dword ptr [edx + 0x14]
    WriteAIPathIntersection_00454859:
        FMUL dword ptr [ebp - 0x3c]
    WriteAIPathIntersection_0045485c:
        FADDP st(1), st(0)
    WriteAIPathIntersection_0045485e:
        FLD dword ptr [edx + 0x20]
    WriteAIPathIntersection_00454861:
        FMUL dword ptr [ebp - 0x38]
    WriteAIPathIntersection_00454864:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454866:
        FSTP dword ptr [ebp - 0x8c]
    WriteAIPathIntersection_0045486c:
        MOV eax, dword ptr [ebp - 0x94]
    WriteAIPathIntersection_00454872:
        MOV dword ptr [ebp - 0x40], eax
    WriteAIPathIntersection_00454875:
        MOV eax, dword ptr [ebp - 0x8c]
    WriteAIPathIntersection_0045487b:
        MOV dword ptr [ebp - 0x38], eax
    WriteAIPathIntersection_0045487e:
        MOV dword ptr [ebp - 0x3c], ecx
    WriteAIPathIntersection_00454881:
        MOV dword ptr [ebp - 0x48], ecx
    WriteAIPathIntersection_00454884:
        FLD dword ptr [edx]
    WriteAIPathIntersection_00454886:
        FMUL dword ptr [ebp - 0x64]
    WriteAIPathIntersection_00454889:
        FADD dword ptr [edx + 0x24]
    WriteAIPathIntersection_0045488c:
        FLD dword ptr [edx + 0xc]
    WriteAIPathIntersection_0045488f:
        FMUL dword ptr [ebp - 0x60]
    WriteAIPathIntersection_00454892:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454894:
        FLD dword ptr [edx + 0x18]
    WriteAIPathIntersection_00454897:
        FMUL dword ptr [ebp - 0x5c]
    WriteAIPathIntersection_0045489a:
        FADDP st(1), st(0)
    WriteAIPathIntersection_0045489c:
        FSTP dword ptr [ebp - 0xa0]
    WriteAIPathIntersection_004548a2:
        FLD dword ptr [edx + 4]
    WriteAIPathIntersection_004548a5:
        FMUL dword ptr [ebp - 0x64]
    WriteAIPathIntersection_004548a8:
        FADD dword ptr [edx + 0x28]
    WriteAIPathIntersection_004548ab:
        FLD dword ptr [edx + 0x10]
    WriteAIPathIntersection_004548ae:
        FMUL dword ptr [ebp - 0x60]
    WriteAIPathIntersection_004548b1:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004548b3:
        FLD dword ptr [edx + 0x1c]
    WriteAIPathIntersection_004548b6:
        FMUL dword ptr [ebp - 0x5c]
    WriteAIPathIntersection_004548b9:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004548bb:
        FSTP dword ptr [ebp - 0x9c]
    WriteAIPathIntersection_004548c1:
        FLD dword ptr [edx + 8]
    WriteAIPathIntersection_004548c4:
        FMUL dword ptr [ebp - 0x64]
    WriteAIPathIntersection_004548c7:
        FADD dword ptr [edx + 0x2c]
    WriteAIPathIntersection_004548ca:
        FLD dword ptr [edx + 0x14]
    WriteAIPathIntersection_004548cd:
        FMUL dword ptr [ebp - 0x60]
    WriteAIPathIntersection_004548d0:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004548d2:
        FLD dword ptr [edx + 0x20]
    WriteAIPathIntersection_004548d5:
        FMUL dword ptr [ebp - 0x5c]
    WriteAIPathIntersection_004548d8:
        FADDP st(1), st(0)
    WriteAIPathIntersection_004548da:
        FSTP dword ptr [ebp - 0x98]
    WriteAIPathIntersection_004548e0:
        MOV eax, dword ptr [ebp - 0xa0]
    WriteAIPathIntersection_004548e6:
        MOV dword ptr [ebp - 0x64], eax
    WriteAIPathIntersection_004548e9:
        MOV eax, dword ptr [ebp - 0x9c]
    WriteAIPathIntersection_004548ef:
        MOV dword ptr [ebp - 0x60], eax
    WriteAIPathIntersection_004548f2:
        MOV eax, dword ptr [ebp - 0x98]
    WriteAIPathIntersection_004548f8:
        MOV dword ptr [ebp - 0x5c], eax
    WriteAIPathIntersection_004548fb:
        FLD dword ptr [edx]
    WriteAIPathIntersection_004548fd:
        FMUL dword ptr [ebp - 0x58]
    WriteAIPathIntersection_00454900:
        FADD dword ptr [edx + 0x24]
    WriteAIPathIntersection_00454903:
        FLD dword ptr [edx + 0xc]
    WriteAIPathIntersection_00454906:
        FMUL dword ptr [ebp - 0x54]
    WriteAIPathIntersection_00454909:
        FADDP st(1), st(0)
    WriteAIPathIntersection_0045490b:
        FLD dword ptr [edx + 0x18]
    WriteAIPathIntersection_0045490e:
        FMUL dword ptr [ebp - 0x50]
    WriteAIPathIntersection_00454911:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454913:
        FSTP dword ptr [ebp - 0xac]
    WriteAIPathIntersection_00454919:
        FLD dword ptr [edx + 4]
    WriteAIPathIntersection_0045491c:
        FMUL dword ptr [ebp - 0x58]
    WriteAIPathIntersection_0045491f:
        FADD dword ptr [edx + 0x28]
    WriteAIPathIntersection_00454922:
        FLD dword ptr [edx + 0x10]
    WriteAIPathIntersection_00454925:
        FMUL dword ptr [ebp - 0x54]
    WriteAIPathIntersection_00454928:
        FADDP st(1), st(0)
    WriteAIPathIntersection_0045492a:
        FLD dword ptr [edx + 0x1c]
    WriteAIPathIntersection_0045492d:
        FMUL dword ptr [ebp - 0x50]
    WriteAIPathIntersection_00454930:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454932:
        FSTP dword ptr [ebp - 0xa8]
    WriteAIPathIntersection_00454938:
        FLD dword ptr [edx + 8]
    WriteAIPathIntersection_0045493b:
        FMUL dword ptr [ebp - 0x58]
    WriteAIPathIntersection_0045493e:
        FADD dword ptr [edx + 0x2c]
    WriteAIPathIntersection_00454941:
        FLD dword ptr [edx + 0x14]
    WriteAIPathIntersection_00454944:
        FMUL dword ptr [ebp - 0x54]
    WriteAIPathIntersection_00454947:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454949:
        FLD dword ptr [edx + 0x20]
    WriteAIPathIntersection_0045494c:
        FMUL dword ptr [ebp - 0x50]
    WriteAIPathIntersection_0045494f:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454951:
        FSTP dword ptr [ebp - 0xa4]
    WriteAIPathIntersection_00454957:
        MOV eax, dword ptr [ebp - 0xac]
    WriteAIPathIntersection_0045495d:
        MOV dword ptr [ebp - 0x58], eax
    WriteAIPathIntersection_00454960:
        MOV eax, dword ptr [ebp - 0xa4]
    WriteAIPathIntersection_00454966:
        MOV dword ptr [ebp - 0x50], eax
    WriteAIPathIntersection_00454969:
        MOV dword ptr [ebp - 0x54], ecx
    WriteAIPathIntersection_0045496c:
        MOV dword ptr [ebp - 0x60], ecx
    WriteAIPathIntersection_0045496f:
        FLD dword ptr [ebp - 0x40]
    WriteAIPathIntersection_00454972:
        FSUB dword ptr [ebp - 0x4c]
    WriteAIPathIntersection_00454975:
        FLD dword ptr [ebp - 0x3c]
    WriteAIPathIntersection_00454978:
        FLD st(1)
    WriteAIPathIntersection_0045497a:
        FMUL st(0), st(0)
    WriteAIPathIntersection_0045497c:
        FXCH st(1)
    WriteAIPathIntersection_0045497e:
        FSUB dword ptr [ebp - 0x48]
    WriteAIPathIntersection_00454981:
        FLD st(0)
    WriteAIPathIntersection_00454983:
        FMUL st(0), st(0)
    WriteAIPathIntersection_00454985:
        FLD dword ptr [ebp - 0x38]
    WriteAIPathIntersection_00454988:
        FXCH st(1)
    WriteAIPathIntersection_0045498a:
        FADDP st(3), st(0)
    WriteAIPathIntersection_0045498c:
        FSUB dword ptr [ebp - 0x44]
    WriteAIPathIntersection_0045498f:
        FLD st(0)
    WriteAIPathIntersection_00454991:
        FMUL st(0), st(0)
    WriteAIPathIntersection_00454993:
        FXCH st(4)
    WriteAIPathIntersection_00454995:
        FST dword ptr [ebp - 0xb8]
    WriteAIPathIntersection_0045499b:
        MOV eax, dword ptr [ebp - 0xb8]
    WriteAIPathIntersection_004549a1:
        FXCH st(4)
    WriteAIPathIntersection_004549a3:
        FADDP st(3), st(0)
    WriteAIPathIntersection_004549a5:
        FXCH st(1)
    WriteAIPathIntersection_004549a7:
        FST dword ptr [ebp - 0xb4]
    WriteAIPathIntersection_004549ad:
        FXCH st(2)
    WriteAIPathIntersection_004549af:
        FSQRT
    WriteAIPathIntersection_004549b1:
        FXCH st(1)
    WriteAIPathIntersection_004549b3:
        FST dword ptr [ebp - 0xb0]
    WriteAIPathIntersection_004549b9:
        MOV dword ptr [ebp - 0x34], eax
    WriteAIPathIntersection_004549bc:
        MOV eax, dword ptr [ebp - 0xb4]
    WriteAIPathIntersection_004549c2:
        MOV dword ptr [ebp - 0x30], eax
    WriteAIPathIntersection_004549c5:
        MOV eax, dword ptr [ebp - 0xb0]
    WriteAIPathIntersection_004549cb:
        MOV dword ptr [ebp - 0x2c], eax
    WriteAIPathIntersection_004549ce:
        FXCH st(1)
    WriteAIPathIntersection_004549d0:
        FST dword ptr [ebp - 8]
    WriteAIPathIntersection_004549d3:
        FCOMP st(4)
    WriteAIPathIntersection_004549d5:
        FNSTSW ax
    WriteAIPathIntersection_004549d7:
        SAHF
    WriteAIPathIntersection_004549d8:
        JE WriteAIPathIntersection_00454b1c
    WriteAIPathIntersection_004549de:
        FLD dword ptr [ebp - 8]
    WriteAIPathIntersection_004549e1:
        FDIV st(3), st(0)
    WriteAIPathIntersection_004549e3:
        FDIV st(2), st(0)
    WriteAIPathIntersection_004549e5:
        FXCH st(3)
    WriteAIPathIntersection_004549e7:
        FST dword ptr [ebp - 0x34]
    WriteAIPathIntersection_004549ea:
        FXCH st(3)
    WriteAIPathIntersection_004549ec:
        FDIVP st(1), st(0)
    WriteAIPathIntersection_004549ee:
        FXCH st(1)
    WriteAIPathIntersection_004549f0:
        FST dword ptr [ebp - 0x30]
    WriteAIPathIntersection_004549f3:
        FXCH st(1)
    WriteAIPathIntersection_004549f5:
        FST dword ptr [ebp - 0x2c]
    WriteAIPathIntersection_004549f8:
        FLD dword ptr [ebp - 0x58]
    WriteAIPathIntersection_004549fb:
        FSUB dword ptr [ebp - 0x64]
    WriteAIPathIntersection_004549fe:
        FST dword ptr [ebp - 0x10]
    WriteAIPathIntersection_00454a01:
        FLD dword ptr [ebp - 0x54]
    WriteAIPathIntersection_00454a04:
        FSUB dword ptr [ebp - 0x60]
    WriteAIPathIntersection_00454a07:
        FLD st(0)
    WriteAIPathIntersection_00454a09:
        FMUL st(0), st(0)
    WriteAIPathIntersection_00454a0b:
        FLD dword ptr [ebp - 0x50]
    WriteAIPathIntersection_00454a0e:
        FSUB dword ptr [ebp - 0x5c]
    WriteAIPathIntersection_00454a11:
        FST dword ptr [ebp - 4]
    WriteAIPathIntersection_00454a14:
        FXCH st(3)
    WriteAIPathIntersection_00454a16:
        FST dword ptr [ebp - 0xc4]
    WriteAIPathIntersection_00454a1c:
        FXCH st(2)
    WriteAIPathIntersection_00454a1e:
        FST dword ptr [ebp - 0xc0]
    WriteAIPathIntersection_00454a24:
        MOV edx, dword ptr [ebp - 0xc4]
    WriteAIPathIntersection_00454a2a:
        MOV esi, dword ptr [ebp - 0xc0]
    WriteAIPathIntersection_00454a30:
        FXCH st(3)
    WriteAIPathIntersection_00454a32:
        FST dword ptr [ebp - 0xbc]
    WriteAIPathIntersection_00454a38:
        MOV edi, dword ptr [ebp - 0xbc]
    WriteAIPathIntersection_00454a3e:
        MOV dword ptr [ebp - 0x28], edx
    WriteAIPathIntersection_00454a41:
        FMUL st(0), st(0)
    WriteAIPathIntersection_00454a43:
        MOV dword ptr [ebp - 0x24], esi
    WriteAIPathIntersection_00454a46:
        FXCH st(2)
    WriteAIPathIntersection_00454a48:
        FMUL st(0), st(0)
    WriteAIPathIntersection_00454a4a:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454a4c:
        MOV dword ptr [ebp - 0x20], edi
    WriteAIPathIntersection_00454a4f:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454a51:
        FSQRT
    WriteAIPathIntersection_00454a53:
        FST dword ptr [ebp - 0xc]
    WriteAIPathIntersection_00454a56:
        FCOMP st(5)
    WriteAIPathIntersection_00454a58:
        FNSTSW ax
    WriteAIPathIntersection_00454a5a:
        SAHF
    WriteAIPathIntersection_00454a5b:
        FLD dword ptr [ebp - 4]
    WriteAIPathIntersection_00454a5e:
        JE WriteAIPathIntersection_00454af8
    WriteAIPathIntersection_00454a64:
        FSTP st(5)
    WriteAIPathIntersection_00454a66:
        FLD dword ptr [ebp - 0x10]
    WriteAIPathIntersection_00454a69:
        FLD dword ptr [ebp - 0xc]
    WriteAIPathIntersection_00454a6c:
        FDIV st(1), st(0)
    WriteAIPathIntersection_00454a6e:
        FDIV st(2), st(0)
    WriteAIPathIntersection_00454a70:
        FDIVP st(6), st(0)
    WriteAIPathIntersection_00454a72:
        FST dword ptr [ebp - 0x28]
    WriteAIPathIntersection_00454a75:
        FXCH st(1)
    WriteAIPathIntersection_00454a77:
        FST dword ptr [ebp - 0x24]
    WriteAIPathIntersection_00454a7a:
        FXCH st(5)
    WriteAIPathIntersection_00454a7c:
        FST dword ptr [ebp - 0x20]
    WriteAIPathIntersection_00454a7f:
        FSTP dword ptr [ebp - 4]
    WriteAIPathIntersection_00454a82:
        MOV edx, dword ptr [ebp + 0x18]
    WriteAIPathIntersection_00454a85:
        ADD esp, -0xc
    WriteAIPathIntersection_00454a88:
        FLD dword ptr [edx]
    WriteAIPathIntersection_00454a8a:
        FMUL st(4), st(0)
    WriteAIPathIntersection_00454a8c:
        FMULP st(1), st(0)
    WriteAIPathIntersection_00454a8e:
        FLD dword ptr [edx + 4]
    WriteAIPathIntersection_00454a91:
        FMUL st(3), st(0)
    WriteAIPathIntersection_00454a93:
        FXCH st(3)
    WriteAIPathIntersection_00454a95:
        FADDP st(4), st(0)
    WriteAIPathIntersection_00454a97:
        FLD dword ptr [edx + 8]
    WriteAIPathIntersection_00454a9a:
        FMUL st(2), st(0)
    WriteAIPathIntersection_00454a9c:
        FXCH st(2)
    WriteAIPathIntersection_00454a9e:
        FADDP st(4), st(0)
    WriteAIPathIntersection_00454aa0:
        FXCH st(3)
    WriteAIPathIntersection_00454aa2:
        FABS
    WriteAIPathIntersection_00454aa4:
        FXCH st(4)
    WriteAIPathIntersection_00454aa6:
        FMULP st(2), st(0)
    WriteAIPathIntersection_00454aa8:
        FXCH st(1)
    WriteAIPathIntersection_00454aaa:
        FADDP st(2), st(0)
    WriteAIPathIntersection_00454aac:
        FXCH st(2)
    WriteAIPathIntersection_00454aae:
        FMUL dword ptr [ebp - 8]
    WriteAIPathIntersection_00454ab1:
        MOV esi, dword ptr [ebp + 8]
    WriteAIPathIntersection_00454ab4:
        MOV edi, dword ptr [ebp + 0xc]
    WriteAIPathIntersection_00454ab7:
        FXCH st(2)
    WriteAIPathIntersection_00454ab9:
        FMUL dword ptr [ebp - 4]
    WriteAIPathIntersection_00454abc:
        FADDP st(1), st(0)
    WriteAIPathIntersection_00454abe:
        FABS
    WriteAIPathIntersection_00454ac0:
        FMUL dword ptr [ebp - 0xc]
    WriteAIPathIntersection_00454ac3:
        FCOM st(1)
    WriteAIPathIntersection_00454ac5:
        FNSTSW ax
    WriteAIPathIntersection_00454ac7:
        SAHF
    WriteAIPathIntersection_00454ac8:
        JB WriteAIPathIntersection_00454acc
    WriteAIPathIntersection_00454aca:
        FST st(1)
    WriteAIPathIntersection_00454acc:
        FSTP st(0)
    WriteAIPathIntersection_00454ace:
        MOV ecx, ebx
    WriteAIPathIntersection_00454ad0:
        MOV dword ptr [esp], esi
    WriteAIPathIntersection_00454ad3:
        MOV dword ptr [esp + 4], edi
    WriteAIPathIntersection_00454ad7:
        FMUL dword ptr [aiplannerLiteral_008fa2b0]
    WriteAIPathIntersection_00454add:
        FSTP dword ptr [esp + 8]
    WriteAIPathIntersection_00454ae1:
        CALL WriteAIPathInterval
    WriteAIPathIntersection_00454ae6:
        MOV eax, dword ptr [ebp + 8]
    WriteAIPathIntersection_00454ae9:
        MOV ebx, dword ptr [ebp - 0x14]
    WriteAIPathIntersection_00454aec:
        MOV esi, dword ptr [ebp - 0x18]
    WriteAIPathIntersection_00454aef:
        MOV edi, dword ptr [ebp - 0x1c]
    WriteAIPathIntersection_00454af2:
        MOV esp, ebp
    WriteAIPathIntersection_00454af4:
        POP ebp
    WriteAIPathIntersection_00454af5:
        RET 0x14
    WriteAIPathIntersection_00454af8:
        FSTP st(0)
    WriteAIPathIntersection_00454afa:
        FSTP st(0)
    WriteAIPathIntersection_00454afc:
        FLD dword ptr [aiplannerLiteral_008fa2ac]
    WriteAIPathIntersection_00454b02:
        XOR eax, eax
    WriteAIPathIntersection_00454b04:
        MOV dword ptr [ebp - 0x20], eax
    WriteAIPathIntersection_00454b07:
        FLD dword ptr [aiplannerLiteral_008fa2ac]
    WriteAIPathIntersection_00454b0d:
        MOV dword ptr [ebp - 0x24], eax
    WriteAIPathIntersection_00454b10:
        MOV dword ptr [ebp - 0x28], eax
    WriteAIPathIntersection_00454b13:
        FXCH st(5)
    WriteAIPathIntersection_00454b15:
        FXCH st(1)
    WriteAIPathIntersection_00454b17:
        JMP WriteAIPathIntersection_00454a7f
    WriteAIPathIntersection_00454b1c:
        FSTP st(0)
    WriteAIPathIntersection_00454b1e:
        FSTP st(0)
    WriteAIPathIntersection_00454b20:
        FSTP st(0)
    WriteAIPathIntersection_00454b22:
        FLD dword ptr [aiplannerLiteral_008fa2ac]
    WriteAIPathIntersection_00454b28:
        XOR eax, eax
    WriteAIPathIntersection_00454b2a:
        MOV dword ptr [ebp - 0x2c], eax
    WriteAIPathIntersection_00454b2d:
        FLD dword ptr [aiplannerLiteral_008fa2ac]
    WriteAIPathIntersection_00454b33:
        MOV dword ptr [ebp - 0x30], eax
    WriteAIPathIntersection_00454b36:
        FLD dword ptr [aiplannerLiteral_008fa2ac]
    WriteAIPathIntersection_00454b3c:
        MOV dword ptr [ebp - 0x34], eax
    WriteAIPathIntersection_00454b3f:
        FXCH st(2)
    WriteAIPathIntersection_00454b41:
        JMP WriteAIPathIntersection_004549f8
    }
}
__declspec(naked) NativeAIPathInterval* __stdcall WriteAIPathInterval(NativeAIPathInterval*, float, float) { //00454b48
    __asm {
    WriteAIPathInterval_00454b48:
        SUB esp, 0x18
    WriteAIPathInterval_00454b4b:
        MOV ecx, dword ptr [esp + 0x1c]
    WriteAIPathInterval_00454b4f:
        FLD dword ptr [esp + 0x20]
    WriteAIPathInterval_00454b53:
        FLD dword ptr [esp + 0x24]
    WriteAIPathInterval_00454b57:
        FLD dword ptr [aiplannerLiteral_008fa300]
    WriteAIPathInterval_00454b5d:
        FLD dword ptr [aiplannerLiteral_008fa2b4]
    WriteAIPathInterval_00454b63:
        FADD st(0), st(3)
    WriteAIPathInterval_00454b65:
        FSUB st(0), st(2)
    WriteAIPathInterval_00454b67:
        FDIV st(0), st(1)
    WriteAIPathInterval_00454b69:
        FNSTCW word ptr [esp]
    WriteAIPathInterval_00454b6c:
        MOVZX eax, word ptr [esp]
    WriteAIPathInterval_00454b70:
        AND eax, 0xfffff3ff
    WriteAIPathInterval_00454b75:
        OR eax, 0x400
    WriteAIPathInterval_00454b7a:
        MOV dword ptr [esp + 8], eax
    WriteAIPathInterval_00454b7e:
        FLDCW word ptr [esp + 8]
    WriteAIPathInterval_00454b82:
        FRNDINT
    WriteAIPathInterval_00454b84:
        FLDCW word ptr [esp]
    WriteAIPathInterval_00454b87:
        FLD dword ptr [aiplannerLiteral_008fa2b8]
    WriteAIPathInterval_00454b8d:
        FADDP st(4), st(0)
    WriteAIPathInterval_00454b8f:
        FXCH st(2)
    WriteAIPathInterval_00454b91:
        FADDP st(3), st(0)
    WriteAIPathInterval_00454b93:
        FDIVP st(2), st(0)
    WriteAIPathInterval_00454b95:
        FXCH st(1)
    WriteAIPathInterval_00454b97:
        FCHS
    WriteAIPathInterval_00454b99:
        FNSTCW word ptr [esp]
    WriteAIPathInterval_00454b9c:
        MOVZX eax, word ptr [esp]
    WriteAIPathInterval_00454ba0:
        AND eax, 0xfffff3ff
    WriteAIPathInterval_00454ba5:
        OR eax, 0x400
    WriteAIPathInterval_00454baa:
        MOV dword ptr [esp + 8], eax
    WriteAIPathInterval_00454bae:
        FLDCW word ptr [esp + 8]
    WriteAIPathInterval_00454bb2:
        FRNDINT
    WriteAIPathInterval_00454bb4:
        FLDCW word ptr [esp]
    WriteAIPathInterval_00454bb7:
        FCHS
    WriteAIPathInterval_00454bb9:
        FLD dword ptr [aiplannerLiteral_008fa2bc]
    WriteAIPathInterval_00454bbf:
        FADD st(2), st(0)
    WriteAIPathInterval_00454bc1:
        FADDP st(1), st(0)
    WriteAIPathInterval_00454bc3:
        FXCH st(1)
    WriteAIPathInterval_00454bc5:
        FNSTCW word ptr [esp]
    WriteAIPathInterval_00454bc8:
        MOVZX eax, word ptr [esp]
    WriteAIPathInterval_00454bcc:
        OR eax, 0xc00
    WriteAIPathInterval_00454bd1:
        MOV dword ptr [esp + 8], eax
    WriteAIPathInterval_00454bd5:
        FLDCW word ptr [esp + 8]
    WriteAIPathInterval_00454bd9:
        FISTP dword ptr [esp + 0x10]
    WriteAIPathInterval_00454bdd:
        FLDCW word ptr [esp]
    WriteAIPathInterval_00454be0:
        MOV edx, dword ptr [esp + 0x10]
    WriteAIPathInterval_00454be4:
        FNSTCW word ptr [esp]
    WriteAIPathInterval_00454be7:
        MOVZX eax, word ptr [esp]
    WriteAIPathInterval_00454beb:
        OR eax, 0xc00
    WriteAIPathInterval_00454bf0:
        MOV dword ptr [esp + 8], eax
    WriteAIPathInterval_00454bf4:
        FLDCW word ptr [esp + 8]
    WriteAIPathInterval_00454bf8:
        FISTP dword ptr [esp + 0x10]
    WriteAIPathInterval_00454bfc:
        FLDCW word ptr [esp]
    WriteAIPathInterval_00454bff:
        MOV eax, dword ptr [esp + 0x10]
    WriteAIPathInterval_00454c03:
        TEST edx, edx
    WriteAIPathInterval_00454c05:
        MOV dword ptr [ecx], edx
    WriteAIPathInterval_00454c07:
        MOV dword ptr [ecx + 4], eax
    WriteAIPathInterval_00454c0a:
        JL WriteAIPathInterval_00454c23
    WriteAIPathInterval_00454c0c:
        MOV eax, dword ptr [ecx + 4]
    WriteAIPathInterval_00454c0f:
        CMP eax, 0x64
    WriteAIPathInterval_00454c12:
        JL WriteAIPathInterval_00454c1b
    WriteAIPathInterval_00454c14:
        MOV dword ptr [ecx + 4], 0x63
    WriteAIPathInterval_00454c1b:
        MOV eax, ecx
    WriteAIPathInterval_00454c1d:
        ADD esp, 0x18
    WriteAIPathInterval_00454c20:
        RET 0xc
    WriteAIPathInterval_00454c23:
        MOV dword ptr [ecx], 0
    WriteAIPathInterval_00454c29:
        JMP WriteAIPathInterval_00454c0c
    }
}
__declspec(naked) void __fastcall ApplyAIPathPenalty(NativeAIPathPlanner*, void*, NativeAIPathInterval*, float, float, float, float) { //00454c2c
    __asm {
    ApplyAIPathPenalty_00454c2c:
        PUSH ebx
    ApplyAIPathPenalty_00454c2d:
        SUB esp, 0x10
    ApplyAIPathPenalty_00454c30:
        MOV edx, ecx
    ApplyAIPathPenalty_00454c32:
        MOV eax, dword ptr [esp + 0x18]
    ApplyAIPathPenalty_00454c36:
        FLD dword ptr [esp + 0x1c]
    ApplyAIPathPenalty_00454c3a:
        MOV ebx, dword ptr [eax + 4]
    ApplyAIPathPenalty_00454c3d:
        MOV ecx, dword ptr [eax]
    ApplyAIPathPenalty_00454c3f:
        CMP ecx, ebx
    ApplyAIPathPenalty_00454c41:
        JG ApplyAIPathPenalty_00454dd3
    ApplyAIPathPenalty_00454c47:
        FLD st(0)
    ApplyAIPathPenalty_00454c49:
        FLD dword ptr [aiplannerLiteral_008fa2c0]
    ApplyAIPathPenalty_00454c4f:
        FCOM st(2)
    ApplyAIPathPenalty_00454c51:
        FNSTSW ax
    ApplyAIPathPenalty_00454c53:
        SAHF
    ApplyAIPathPenalty_00454c54:
        JBE ApplyAIPathPenalty_00454c60
    ApplyAIPathPenalty_00454c56:
        FSTP st(1)
    ApplyAIPathPenalty_00454c58:
        FLD dword ptr [esp + 0x28]
    ApplyAIPathPenalty_00454c5c:
        FADD st(0), st(2)
    ApplyAIPathPenalty_00454c5e:
        FXCH st(1)
    ApplyAIPathPenalty_00454c60:
        FCOM st(2)
    ApplyAIPathPenalty_00454c62:
        FNSTSW ax
    ApplyAIPathPenalty_00454c64:
        SAHF
    ApplyAIPathPenalty_00454c65:
        JAE ApplyAIPathPenalty_00454c6d
    ApplyAIPathPenalty_00454c67:
        FLD dword ptr [esp + 0x28]
    ApplyAIPathPenalty_00454c6b:
        FSUBP st(3), st(0)
    ApplyAIPathPenalty_00454c6d:
        MOV dword ptr [esp + 0xc], ecx
    ApplyAIPathPenalty_00454c71:
        FCOMP st(1)
    ApplyAIPathPenalty_00454c73:
        FNSTSW ax
    ApplyAIPathPenalty_00454c75:
        SAHF
    ApplyAIPathPenalty_00454c76:
        MOV ecx, 1
    ApplyAIPathPenalty_00454c7b:
        MOV eax, 0
    ApplyAIPathPenalty_00454c80:
        JBE ApplyAIPathPenalty_00454c84
    ApplyAIPathPenalty_00454c82:
        MOV ecx, eax
    ApplyAIPathPenalty_00454c84:
        MOVZX ecx, cl
    ApplyAIPathPenalty_00454c87:
        TEST ecx, ecx
    ApplyAIPathPenalty_00454c89:
        MOV ecx, dword ptr [esp + 0xc]
    ApplyAIPathPenalty_00454c8d:
        JE ApplyAIPathPenalty_00454c9d
    ApplyAIPathPenalty_00454c8f:
        MOV eax, dword ptr [edx + 0xfcc]
    ApplyAIPathPenalty_00454c95:
        TEST al, 1
    ApplyAIPathPenalty_00454c97:
        JNE ApplyAIPathPenalty_00454cb6
    ApplyAIPathPenalty_00454c99:
        FSTP st(0)
    ApplyAIPathPenalty_00454c9b:
        JMP ApplyAIPathPenalty_00454ca5
    ApplyAIPathPenalty_00454c9d:
        FSTP st(0)
    ApplyAIPathPenalty_00454c9f:
        MOV eax, dword ptr [edx + 0xfcc]
    ApplyAIPathPenalty_00454ca5:
        TEST al, 2
    ApplyAIPathPenalty_00454ca7:
        JNE ApplyAIPathPenalty_00454d44
    ApplyAIPathPenalty_00454cad:
        FSTP st(0)
    ApplyAIPathPenalty_00454caf:
        ADD esp, 0x10
    ApplyAIPathPenalty_00454cb2:
        POP ebx
    ApplyAIPathPenalty_00454cb3:
        RET 0x14
    ApplyAIPathPenalty_00454cb6:
        FSTP st(1)
    ApplyAIPathPenalty_00454cb8:
        CMP ecx, ebx
    ApplyAIPathPenalty_00454cba:
        JG ApplyAIPathPenalty_00454dda
    ApplyAIPathPenalty_00454cc0:
        LEA eax, [ecx + ecx*4]
    ApplyAIPathPenalty_00454cc3:
        ADD eax, eax
    ApplyAIPathPenalty_00454cc5:
        ADD eax, eax
    ApplyAIPathPenalty_00454cc7:
        LEA edx, [edx + eax + 8]
    ApplyAIPathPenalty_00454ccb:
        MOV ebx, dword ptr [esp + 0x24]
    ApplyAIPathPenalty_00454ccf:
        MOV dword ptr [esp + 8], esi
    ApplyAIPathPenalty_00454cd3:
        MOV esi, dword ptr [esp + 0x18]
    ApplyAIPathPenalty_00454cd7:
        MOV dword ptr [esp + 4], edi
    ApplyAIPathPenalty_00454cdb:
        MOV dword ptr [esp], ebp
    ApplyAIPathPenalty_00454cde:
        MOV ebp, dword ptr [esp + 0x20]
    ApplyAIPathPenalty_00454ce2:
        FCOM dword ptr [edx]
    ApplyAIPathPenalty_00454ce4:
        FNSTSW ax
    ApplyAIPathPenalty_00454ce6:
        SAHF
    ApplyAIPathPenalty_00454ce7:
        JB ApplyAIPathPenalty_00454cf2
    ApplyAIPathPenalty_00454ce9:
        MOV dword ptr [edx + 0x10], 0
    ApplyAIPathPenalty_00454cf0:
        JMP ApplyAIPathPenalty_00454d22
    ApplyAIPathPenalty_00454cf2:
        FST dword ptr [edx]
    ApplyAIPathPenalty_00454cf4:
        MOV dword ptr [edx + 4], ebx
    ApplyAIPathPenalty_00454cf7:
        MOV edi, dword ptr [esi]
    ApplyAIPathPenalty_00454cf9:
        ADD edi, dword ptr [esi + 4]
    ApplyAIPathPenalty_00454cfc:
        MOV eax, edi
    ApplyAIPathPenalty_00454cfe:
        SHR eax, 0x1f
    ApplyAIPathPenalty_00454d01:
        ADD edi, eax
    ApplyAIPathPenalty_00454d03:
        SAR edi, 1
    ApplyAIPathPenalty_00454d05:
        MOV dword ptr [edx + 8], edi
    ApplyAIPathPenalty_00454d08:
        MOV edi, dword ptr [esi + 4]
    ApplyAIPathPenalty_00454d0b:
        SUB edi, dword ptr [esi]
    ApplyAIPathPenalty_00454d0d:
        MOV eax, edi
    ApplyAIPathPenalty_00454d0f:
        SHR eax, 0x1f
    ApplyAIPathPenalty_00454d12:
        ADD edi, eax
    ApplyAIPathPenalty_00454d14:
        SAR edi, 1
    ApplyAIPathPenalty_00454d16:
        TEST ebp, ebp
    ApplyAIPathPenalty_00454d18:
        MOV dword ptr [edx + 0xc], edi
    ApplyAIPathPenalty_00454d1b:
        JE ApplyAIPathPenalty_00454d3d
    ApplyAIPathPenalty_00454d1d:
        MOV eax, ebp
    ApplyAIPathPenalty_00454d1f:
        MOV dword ptr [edx + 0x10], eax
    ApplyAIPathPenalty_00454d22:
        ADD edx, 0x14
    ApplyAIPathPenalty_00454d25:
        INC ecx
    ApplyAIPathPenalty_00454d26:
        CMP ecx, dword ptr [esi + 4]
    ApplyAIPathPenalty_00454d29:
        JLE ApplyAIPathPenalty_00454ce2
    ApplyAIPathPenalty_00454d2b:
        FSTP st(0)
    ApplyAIPathPenalty_00454d2d:
        MOV esi, dword ptr [esp + 8]
    ApplyAIPathPenalty_00454d31:
        MOV edi, dword ptr [esp + 4]
    ApplyAIPathPenalty_00454d35:
        MOV ebp, dword ptr [esp]
    ApplyAIPathPenalty_00454d38:
        JMP ApplyAIPathPenalty_00454caf
    ApplyAIPathPenalty_00454d3d:
        MOV eax, 0xffffffff
    ApplyAIPathPenalty_00454d42:
        JMP ApplyAIPathPenalty_00454d1f
    ApplyAIPathPenalty_00454d44:
        CMP ecx, ebx
    ApplyAIPathPenalty_00454d46:
        JG ApplyAIPathPenalty_00454de1
    ApplyAIPathPenalty_00454d4c:
        LEA eax, [ecx + ecx*4]
    ApplyAIPathPenalty_00454d4f:
        ADD eax, eax
    ApplyAIPathPenalty_00454d51:
        ADD eax, eax
    ApplyAIPathPenalty_00454d53:
        LEA edx, [edx + eax + 0x7d8]
    ApplyAIPathPenalty_00454d5a:
        MOV ebx, dword ptr [esp + 0x24]
    ApplyAIPathPenalty_00454d5e:
        MOV dword ptr [esp + 8], esi
    ApplyAIPathPenalty_00454d62:
        MOV esi, dword ptr [esp + 0x18]
    ApplyAIPathPenalty_00454d66:
        MOV dword ptr [esp + 4], edi
    ApplyAIPathPenalty_00454d6a:
        MOV dword ptr [esp], ebp
    ApplyAIPathPenalty_00454d6d:
        MOV ebp, dword ptr [esp + 0x20]
    ApplyAIPathPenalty_00454d71:
        FCOM dword ptr [edx]
    ApplyAIPathPenalty_00454d73:
        FNSTSW ax
    ApplyAIPathPenalty_00454d75:
        SAHF
    ApplyAIPathPenalty_00454d76:
        JA ApplyAIPathPenalty_00454d81
    ApplyAIPathPenalty_00454d78:
        MOV dword ptr [edx + 0x10], 0
    ApplyAIPathPenalty_00454d7f:
        JMP ApplyAIPathPenalty_00454db1
    ApplyAIPathPenalty_00454d81:
        FST dword ptr [edx]
    ApplyAIPathPenalty_00454d83:
        MOV dword ptr [edx + 4], ebx
    ApplyAIPathPenalty_00454d86:
        MOV edi, dword ptr [esi]
    ApplyAIPathPenalty_00454d88:
        ADD edi, dword ptr [esi + 4]
    ApplyAIPathPenalty_00454d8b:
        MOV eax, edi
    ApplyAIPathPenalty_00454d8d:
        SHR eax, 0x1f
    ApplyAIPathPenalty_00454d90:
        ADD edi, eax
    ApplyAIPathPenalty_00454d92:
        SAR edi, 1
    ApplyAIPathPenalty_00454d94:
        MOV dword ptr [edx + 8], edi
    ApplyAIPathPenalty_00454d97:
        MOV edi, dword ptr [esi + 4]
    ApplyAIPathPenalty_00454d9a:
        SUB edi, dword ptr [esi]
    ApplyAIPathPenalty_00454d9c:
        MOV eax, edi
    ApplyAIPathPenalty_00454d9e:
        SHR eax, 0x1f
    ApplyAIPathPenalty_00454da1:
        ADD edi, eax
    ApplyAIPathPenalty_00454da3:
        SAR edi, 1
    ApplyAIPathPenalty_00454da5:
        TEST ebp, ebp
    ApplyAIPathPenalty_00454da7:
        MOV dword ptr [edx + 0xc], edi
    ApplyAIPathPenalty_00454daa:
        JE ApplyAIPathPenalty_00454dcc
    ApplyAIPathPenalty_00454dac:
        MOV eax, ebp
    ApplyAIPathPenalty_00454dae:
        MOV dword ptr [edx + 0x10], eax
    ApplyAIPathPenalty_00454db1:
        ADD edx, 0x14
    ApplyAIPathPenalty_00454db4:
        INC ecx
    ApplyAIPathPenalty_00454db5:
        CMP ecx, dword ptr [esi + 4]
    ApplyAIPathPenalty_00454db8:
        JLE ApplyAIPathPenalty_00454d71
    ApplyAIPathPenalty_00454dba:
        FSTP st(0)
    ApplyAIPathPenalty_00454dbc:
        MOV esi, dword ptr [esp + 8]
    ApplyAIPathPenalty_00454dc0:
        MOV edi, dword ptr [esp + 4]
    ApplyAIPathPenalty_00454dc4:
        MOV ebp, dword ptr [esp]
    ApplyAIPathPenalty_00454dc7:
        JMP ApplyAIPathPenalty_00454caf
    ApplyAIPathPenalty_00454dcc:
        MOV eax, 0xffffffff
    ApplyAIPathPenalty_00454dd1:
        JMP ApplyAIPathPenalty_00454dae
    ApplyAIPathPenalty_00454dd3:
        FSTP st(0)
    ApplyAIPathPenalty_00454dd5:
        JMP ApplyAIPathPenalty_00454caf
    ApplyAIPathPenalty_00454dda:
        FSTP st(0)
    ApplyAIPathPenalty_00454ddc:
        JMP ApplyAIPathPenalty_00454caf
    ApplyAIPathPenalty_00454de1:
        FSTP st(0)
    ApplyAIPathPenalty_00454de3:
        JMP ApplyAIPathPenalty_00454caf
    }
}
__declspec(naked) std::uint32_t __fastcall ChooseAIPathPlannerTarget(NativeAIPathPlanner*, void*, float*, float*) { //00454de8
    __asm {
    ChooseAIPathPlannerTarget_00454de8:
        MOV ecx, dword ptr [ecx + 0xfd0]
    ChooseAIPathPlannerTarget_00454dee:
        MOV eax, dword ptr [ecx]
    ChooseAIPathPlannerTarget_00454df0:
        PUSH dword ptr [esp + 8]
    ChooseAIPathPlannerTarget_00454df4:
        PUSH dword ptr [esp + 8]
    ChooseAIPathPlannerTarget_00454df8:
        CALL dword ptr [eax + 4]
    ChooseAIPathPlannerTarget_00454dfb:
        RET 8
    }
}
__declspec(naked) std::int32_t __fastcall FindAIPathObstruction(NativeAIPathPlanner*, void*, std::int32_t, float, std::int32_t, float, std::int32_t) { //00455fec
    __asm {
    FindAIPathObstruction_00455fec:
        PUSH edi
    FindAIPathObstruction_00455fed:
        PUSH esi
    FindAIPathObstruction_00455fee:
        PUSH ebp
    FindAIPathObstruction_00455fef:
        PUSH ebx
    FindAIPathObstruction_00455ff0:
        SUB esp, 0x3c
    FindAIPathObstruction_00455ff3:
        MOV edi, ecx
    FindAIPathObstruction_00455ff5:
        MOV eax, dword ptr [esp + 0x50]
    FindAIPathObstruction_00455ff9:
        MOV ebx, dword ptr [esp + 0x54]
    FindAIPathObstruction_00455ffd:
        MOV esi, dword ptr [esp + 0x58]
    FindAIPathObstruction_00456001:
        MOV ebp, dword ptr [esp + 0x5c]
    FindAIPathObstruction_00456005:
        LEA eax, [eax - 0x32]
    FindAIPathObstruction_00456008:
        MOV dword ptr [esp + 8], eax
    FindAIPathObstruction_0045600c:
        FILD dword ptr [esp + 8]
    FindAIPathObstruction_00456010:
        FMUL dword ptr [aiplannerLiteral_008fa300]
    FindAIPathObstruction_00456016:
        FSTP dword ptr [esp + 0x30]
    FindAIPathObstruction_0045601a:
        FILD dword ptr [esp + 0x58]
    FindAIPathObstruction_0045601e:
        FABS
    FindAIPathObstruction_00456020:
        FNSTCW word ptr [esp + 0x10]
    FindAIPathObstruction_00456024:
        MOVZX eax, word ptr [esp + 0x10]
    FindAIPathObstruction_00456029:
        OR eax, 0xc00
    FindAIPathObstruction_0045602e:
        MOV dword ptr [esp + 0x18], eax
    FindAIPathObstruction_00456032:
        FLDCW word ptr [esp + 0x18]
    FindAIPathObstruction_00456036:
        FISTP dword ptr [esp + 0x20]
    FindAIPathObstruction_0045603a:
        FLDCW word ptr [esp + 0x10]
    FindAIPathObstruction_0045603e:
        MOV ecx, dword ptr [esp + 0x20]
    FindAIPathObstruction_00456042:
        MOV eax, dword ptr [esp + 0x60]
    FindAIPathObstruction_00456046:
        MOV dword ptr [esp + 0x34], ecx
    FindAIPathObstruction_0045604a:
        CDQ
    FindAIPathObstruction_0045604b:
        IDIV ecx
    FindAIPathObstruction_0045604d:
        MOV dword ptr [esp + 0x38], eax
    FindAIPathObstruction_00456051:
        MOV eax, dword ptr [edi + 0xfbc]
    FindAIPathObstruction_00456057:
        MOV eax, dword ptr [eax + 0x24]
    FindAIPathObstruction_0045605a:
        TEST eax, eax
    FindAIPathObstruction_0045605c:
        JE FindAIPathObstruction_00456164
    FindAIPathObstruction_00456062:
        FLD dword ptr [eax + 0x20]
    FindAIPathObstruction_00456065:
        MOV ecx, dword ptr [esp + 0x38]
    FindAIPathObstruction_00456069:
        FNSTCW word ptr [esp + 0x10]
    FindAIPathObstruction_0045606d:
        MOVZX eax, word ptr [esp + 0x10]
    FindAIPathObstruction_00456072:
        OR eax, 0xc00
    FindAIPathObstruction_00456077:
        MOV dword ptr [esp + 0x18], eax
    FindAIPathObstruction_0045607b:
        FLDCW word ptr [esp + 0x18]
    FindAIPathObstruction_0045607f:
        FISTP dword ptr [esp + 0x20]
    FindAIPathObstruction_00456083:
        FLDCW word ptr [esp + 0x10]
    FindAIPathObstruction_00456087:
        MOV edx, dword ptr [esp + 0x20]
    FindAIPathObstruction_0045608b:
        XOR eax, eax
    FindAIPathObstruction_0045608d:
        TEST ecx, ecx
    FindAIPathObstruction_0045608f:
        JL FindAIPathObstruction_004560eb
    FindAIPathObstruction_00456091:
        MOV ebp, eax
    FindAIPathObstruction_00456093:
        MOV esi, edx
    FindAIPathObstruction_00456095:
        ADD ebx, dword ptr [esp + 0x58]
    FindAIPathObstruction_00456099:
        CMP ebx, esi
    FindAIPathObstruction_0045609b:
        JL FindAIPathObstruction_004560a2
    FindAIPathObstruction_0045609d:
        LEA ebx, [esi - 1]
    FindAIPathObstruction_004560a0:
        JMP FindAIPathObstruction_004560aa
    FindAIPathObstruction_004560a2:
        XOR eax, eax
    FindAIPathObstruction_004560a4:
        TEST ebx, ebx
    FindAIPathObstruction_004560a6:
        JGE FindAIPathObstruction_004560aa
    FindAIPathObstruction_004560a8:
        MOV ebx, eax
    FindAIPathObstruction_004560aa:
        MOV eax, dword ptr [edi + 0xfbc]
    FindAIPathObstruction_004560b0:
        MOV ecx, dword ptr [eax + 0x24]
    FindAIPathObstruction_004560b3:
        TEST ecx, ecx
    FindAIPathObstruction_004560b5:
        JE FindAIPathObstruction_00456111
    FindAIPathObstruction_004560b7:
        LEA edx, [esp]
    FindAIPathObstruction_004560ba:
        PUSH dword ptr [eax + 0x2c]
    FindAIPathObstruction_004560bd:
        PUSH dword ptr [eax + 0x28]
    FindAIPathObstruction_004560c0:
        PUSH edx
    FindAIPathObstruction_004560c1:
        CALL WriteGameCarPathWidth
    FindAIPathObstruction_004560c6:
        FLD dword ptr [esp + 0x30]
    FindAIPathObstruction_004560ca:
        FCOMP dword ptr [esp]
    FindAIPathObstruction_004560cd:
        FNSTSW ax
    FindAIPathObstruction_004560cf:
        SAHF
    FindAIPathObstruction_004560d0:
        JB FindAIPathObstruction_00456105
    FindAIPathObstruction_004560d2:
        FLD dword ptr [esp + 0x30]
    FindAIPathObstruction_004560d6:
        FCOMP dword ptr [esp + 4]
    FindAIPathObstruction_004560da:
        FNSTSW ax
    FindAIPathObstruction_004560dc:
        SAHF
    FindAIPathObstruction_004560dd:
        JA FindAIPathObstruction_004560f9
    FindAIPathObstruction_004560df:
        ADD ebp, dword ptr [esp + 0x34]
    FindAIPathObstruction_004560e3:
        MOV eax, dword ptr [esp + 0x38]
    FindAIPathObstruction_004560e7:
        CMP ebp, eax
    FindAIPathObstruction_004560e9:
        JLE FindAIPathObstruction_00456095
    FindAIPathObstruction_004560eb:
        MOV eax, dword ptr [esp + 0x60]
    FindAIPathObstruction_004560ef:
        ADD esp, 0x3c
    FindAIPathObstruction_004560f2:
        POP ebx
    FindAIPathObstruction_004560f3:
        POP ebp
    FindAIPathObstruction_004560f4:
        POP esi
    FindAIPathObstruction_004560f5:
        POP edi
    FindAIPathObstruction_004560f6:
        RET 0x14
    FindAIPathObstruction_004560f9:
        MOV eax, ebp
    FindAIPathObstruction_004560fb:
        ADD esp, 0x3c
    FindAIPathObstruction_004560fe:
        POP ebx
    FindAIPathObstruction_004560ff:
        POP ebp
    FindAIPathObstruction_00456100:
        POP esi
    FindAIPathObstruction_00456101:
        POP edi
    FindAIPathObstruction_00456102:
        RET 0x14
    FindAIPathObstruction_00456105:
        MOV eax, ebp
    FindAIPathObstruction_00456107:
        ADD esp, 0x3c
    FindAIPathObstruction_0045610a:
        POP ebx
    FindAIPathObstruction_0045610b:
        POP ebp
    FindAIPathObstruction_0045610c:
        POP esi
    FindAIPathObstruction_0045610d:
        POP edi
    FindAIPathObstruction_0045610e:
        RET 0x14
    FindAIPathObstruction_00456111:
        CALL aiRoadRegistry
    FindAIPathObstruction_00456116:
        MOV ecx, eax
    FindAIPathObstruction_00456118:
        ADD esp, -8
    FindAIPathObstruction_0045611b:
        MOV eax, dword ptr [esp + 0x64]
    FindAIPathObstruction_0045611f:
        MOV dword ptr [esp + 0x30], ebx
    FindAIPathObstruction_00456123:
        FILD dword ptr [esp + 0x30]
    FindAIPathObstruction_00456127:
        FSTP dword ptr [esp]
    FindAIPathObstruction_0045612a:
        MOV dword ptr [esp + 4], eax
    FindAIPathObstruction_0045612e:
        CALL aiRoadCurve
    FindAIPathObstruction_00456133:
        MOV edx, eax
    FindAIPathObstruction_00456135:
        FLD dword ptr [esp + 0x30]
    FindAIPathObstruction_00456139:
        FCOMP dword ptr [edx]
    FindAIPathObstruction_0045613b:
        FNSTSW ax
    FindAIPathObstruction_0045613d:
        SAHF
    FindAIPathObstruction_0045613e:
        JB FindAIPathObstruction_00456158
    FindAIPathObstruction_00456140:
        FLD dword ptr [esp + 0x30]
    FindAIPathObstruction_00456144:
        FCOMP dword ptr [edx + 4]
    FindAIPathObstruction_00456147:
        FNSTSW ax
    FindAIPathObstruction_00456149:
        SAHF
    FindAIPathObstruction_0045614a:
        JBE FindAIPathObstruction_004560df
    FindAIPathObstruction_0045614c:
        MOV eax, ebp
    FindAIPathObstruction_0045614e:
        ADD esp, 0x3c
    FindAIPathObstruction_00456151:
        POP ebx
    FindAIPathObstruction_00456152:
        POP ebp
    FindAIPathObstruction_00456153:
        POP esi
    FindAIPathObstruction_00456154:
        POP edi
    FindAIPathObstruction_00456155:
        RET 0x14
    FindAIPathObstruction_00456158:
        MOV eax, ebp
    FindAIPathObstruction_0045615a:
        ADD esp, 0x3c
    FindAIPathObstruction_0045615d:
        POP ebx
    FindAIPathObstruction_0045615e:
        POP ebp
    FindAIPathObstruction_0045615f:
        POP esi
    FindAIPathObstruction_00456160:
        POP edi
    FindAIPathObstruction_00456161:
        RET 0x14
    FindAIPathObstruction_00456164:
        CALL aiRoadRegistry
    FindAIPathObstruction_00456169:
        PUSH ebp
    FindAIPathObstruction_0045616a:
        MOV ecx, eax
    FindAIPathObstruction_0045616c:
        CALL aiTrackLength
    FindAIPathObstruction_00456171:
        JMP FindAIPathObstruction_00456065
    }
}
__declspec(naked) std::uint32_t __fastcall AIPathCallbackMinimum(NativeAIPathCallback*, void*, float, float*) { //00455738
    __asm {
    AIPathCallbackMinimum_00455738:
        PUSH ebp
    AIPathCallbackMinimum_00455739:
        SUB esp, 0x1c
    AIPathCallbackMinimum_0045573c:
        MOV ebp, ecx
    AIPathCallbackMinimum_0045573e:
        MOV ecx, dword ptr [ebp + 4]
    AIPathCallbackMinimum_00455741:
        LEA eax, [esp]
    AIPathCallbackMinimum_00455744:
        PUSH dword ptr [ecx + 0xfb4]
    AIPathCallbackMinimum_0045574a:
        PUSH dword ptr [esp + 0x28]
    AIPathCallbackMinimum_0045574e:
        PUSH eax
    AIPathCallbackMinimum_0045574f:
        CALL WriteAIPathInterval
    AIPathCallbackMinimum_00455754:
        MOV eax, dword ptr [ebp + 4]
    AIPathCallbackMinimum_00455757:
        MOV edx, dword ptr [esp + 4]
    AIPathCallbackMinimum_0045575b:
        TEST edx, edx
    AIPathCallbackMinimum_0045575d:
        JL AIPathCallbackMinimum_00455843
    AIPathCallbackMinimum_00455763:
        MOV ecx, dword ptr [esp]
    AIPathCallbackMinimum_00455766:
        CMP ecx, 0x64
    AIPathCallbackMinimum_00455769:
        JGE AIPathCallbackMinimum_00455843
    AIPathCallbackMinimum_0045576f:
        FILD dword ptr [eax]
    AIPathCallbackMinimum_00455771:
        CMP ecx, edx
    AIPathCallbackMinimum_00455773:
        JG AIPathCallbackMinimum_00455849
    AIPathCallbackMinimum_00455779:
        MOV dword ptr [esp + 0x10], ebx
    AIPathCallbackMinimum_0045577d:
        MOV ebx, eax
    AIPathCallbackMinimum_0045577f:
        MOV dword ptr [esp + 0x14], esi
    AIPathCallbackMinimum_00455783:
        MOV dword ptr [esp + 0x18], edi
    AIPathCallbackMinimum_00455787:
        TEST ecx, ecx
    AIPathCallbackMinimum_00455789:
        JL AIPathCallbackMinimum_00455790
    AIPathCallbackMinimum_0045578b:
        CMP ecx, 0x64
    AIPathCallbackMinimum_0045578e:
        JL AIPathCallbackMinimum_004557a2
    AIPathCallbackMinimum_00455790:
        FLD dword ptr [aiplannerLiteral_008fa2d8]
    AIPathCallbackMinimum_00455796:
        LEA esi, [ecx + ecx*4]
    AIPathCallbackMinimum_00455799:
        ADD esi, esi
    AIPathCallbackMinimum_0045579b:
        ADD esi, esi
    AIPathCallbackMinimum_0045579d:
        LEA edi, [ebx + esi]
    AIPathCallbackMinimum_004557a0:
        JMP AIPathCallbackMinimum_004557b8
    AIPathCallbackMinimum_004557a2:
        LEA esi, [ecx + ecx*4]
    AIPathCallbackMinimum_004557a5:
        ADD esi, esi
    AIPathCallbackMinimum_004557a7:
        ADD esi, esi
    AIPathCallbackMinimum_004557a9:
        LEA edi, [ebx + esi]
    AIPathCallbackMinimum_004557ac:
        FLD dword ptr [edi + 0xc]
    AIPathCallbackMinimum_004557af:
        FMUL qword ptr [aiplannerLiteral_008fa268]
    AIPathCallbackMinimum_004557b5:
        FADD dword ptr [edi + 8]
    AIPathCallbackMinimum_004557b8:
        CMP dword ptr [esi + ebx + 0x18], 0
    AIPathCallbackMinimum_004557bd:
        JE AIPathCallbackMinimum_00455821
    AIPathCallbackMinimum_004557bf:
        FILD dword ptr [esi + ebx + 0x14]
    AIPathCallbackMinimum_004557c3:
        MOV esi, dword ptr [edi + 0x10]
    AIPathCallbackMinimum_004557c6:
        FSUB dword ptr [ebx + 0xfc0]
    AIPathCallbackMinimum_004557cc:
        FLD st(0)
    AIPathCallbackMinimum_004557ce:
        FILD dword ptr [edi + 0x10]
    AIPathCallbackMinimum_004557d1:
        FSUBR st(1), st(0)
    AIPathCallbackMinimum_004557d3:
        MOV dword ptr [esp + 8], ecx
    AIPathCallbackMinimum_004557d7:
        FILD dword ptr [esp + 8]
    AIPathCallbackMinimum_004557db:
        FCOM st(2)
    AIPathCallbackMinimum_004557dd:
        FXCH st(2)
    AIPathCallbackMinimum_004557df:
        FSTP st(0)
    AIPathCallbackMinimum_004557e1:
        FNSTSW ax
    AIPathCallbackMinimum_004557e3:
        SAHF
    AIPathCallbackMinimum_004557e4:
        JAE AIPathCallbackMinimum_004557f7
    AIPathCallbackMinimum_004557e6:
        FADD st(0), st(2)
    AIPathCallbackMinimum_004557e8:
        FCOM st(1)
    AIPathCallbackMinimum_004557ea:
        FNSTSW ax
    AIPathCallbackMinimum_004557ec:
        SAHF
    AIPathCallbackMinimum_004557ed:
        JAE AIPathCallbackMinimum_004557f7
    AIPathCallbackMinimum_004557ef:
        FSTP st(2)
    AIPathCallbackMinimum_004557f1:
        FSTP st(0)
    AIPathCallbackMinimum_004557f3:
        FSTP st(0)
    AIPathCallbackMinimum_004557f5:
        JMP AIPathCallbackMinimum_00455821
    AIPathCallbackMinimum_004557f7:
        FSTP st(3)
    AIPathCallbackMinimum_004557f9:
        FSTP st(2)
    AIPathCallbackMinimum_004557fb:
        FSTP st(1)
    AIPathCallbackMinimum_004557fd:
        FSTP st(0)
    AIPathCallbackMinimum_004557ff:
        TEST esi, esi
    AIPathCallbackMinimum_00455801:
        JL AIPathCallbackMinimum_00455808
    AIPathCallbackMinimum_00455803:
        CMP esi, 0x64
    AIPathCallbackMinimum_00455806:
        JL AIPathCallbackMinimum_00455810
    AIPathCallbackMinimum_00455808:
        FLD dword ptr [aiplannerLiteral_008fa2d8]
    AIPathCallbackMinimum_0045580e:
        JMP AIPathCallbackMinimum_00455821
    AIPathCallbackMinimum_00455810:
        LEA esi, [esi + esi*4]
    AIPathCallbackMinimum_00455813:
        FLD dword ptr [ebx + esi*4 + 0xc]
    AIPathCallbackMinimum_00455817:
        FMUL qword ptr [aiplannerLiteral_008fa268]
    AIPathCallbackMinimum_0045581d:
        FADD dword ptr [ebx + esi*4 + 8]
    AIPathCallbackMinimum_00455821:
        FCOM st(1)
    AIPathCallbackMinimum_00455823:
        FNSTSW ax
    AIPathCallbackMinimum_00455825:
        SAHF
    AIPathCallbackMinimum_00455826:
        JAE AIPathCallbackMinimum_0045582a
    AIPathCallbackMinimum_00455828:
        FST st(1)
    AIPathCallbackMinimum_0045582a:
        FSTP st(0)
    AIPathCallbackMinimum_0045582c:
        INC ecx
    AIPathCallbackMinimum_0045582d:
        CMP ecx, edx
    AIPathCallbackMinimum_0045582f:
        JLE AIPathCallbackMinimum_00455787
    AIPathCallbackMinimum_00455835:
        MOV ebx, dword ptr [esp + 0x10]
    AIPathCallbackMinimum_00455839:
        MOV esi, dword ptr [esp + 0x14]
    AIPathCallbackMinimum_0045583d:
        MOV edi, dword ptr [esp + 0x18]
    AIPathCallbackMinimum_00455841:
        JMP AIPathCallbackMinimum_00455849
    AIPathCallbackMinimum_00455843:
        FLD dword ptr [aiplannerLiteral_008fa2d8]
    AIPathCallbackMinimum_00455849:
        MOV edx, dword ptr [esp + 0x28]
    AIPathCallbackMinimum_0045584d:
        FST dword ptr [edx]
    AIPathCallbackMinimum_0045584f:
        MOV ecx, dword ptr [ebp + 4]
    AIPathCallbackMinimum_00455852:
        XOR ebp, ebp
    AIPathCallbackMinimum_00455854:
        FILD dword ptr [ecx]
    AIPathCallbackMinimum_00455856:
        FCOMPP
    AIPathCallbackMinimum_00455858:
        FNSTSW ax
    AIPathCallbackMinimum_0045585a:
        SAHF
    AIPathCallbackMinimum_0045585b:
        MOV eax, 1
    AIPathCallbackMinimum_00455860:
        JE AIPathCallbackMinimum_00455864
    AIPathCallbackMinimum_00455862:
        MOV eax, ebp
    AIPathCallbackMinimum_00455864:
        MOVZX eax, al
    AIPathCallbackMinimum_00455867:
        ADD esp, 0x1c
    AIPathCallbackMinimum_0045586a:
        POP ebp
    AIPathCallbackMinimum_0045586b:
        RET 8
    }
}
__declspec(naked) std::uint32_t __fastcall AIPathCallbackChoose(NativeAIPathCallback*, void*, float*, float*) { //00455870
    __asm {
    AIPathCallbackChoose_00455870:
        PUSH ebp
    AIPathCallbackChoose_00455871:
        SUB esp, 0x5c
    AIPathCallbackChoose_00455874:
        MOV ebp, ecx
    AIPathCallbackChoose_00455876:
        MOV ecx, dword ptr [ebp + 4]
    AIPathCallbackChoose_00455879:
        PUSH edx
        MOV edx, dword ptr [aiChoiceSearchLimitWord]
        FLD dword ptr [edx]
        POP edx
    AIPathCallbackChoose_0045587f:
        LEA eax, [esp]
    AIPathCallbackChoose_00455882:
        FSTP dword ptr [esp + 0x58]
    AIPathCallbackChoose_00455886:
        FLD dword ptr [ecx + 0xfb4]
    AIPathCallbackChoose_0045588c:
        FSTP dword ptr [esp + 0x54]
    AIPathCallbackChoose_00455890:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455896:
        FSTP dword ptr [esp + 0x48]
    AIPathCallbackChoose_0045589a:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_004558a0:
        FSTP dword ptr [esp + 0x50]
    AIPathCallbackChoose_004558a4:
        PUSH dword ptr [ecx + 0xfb4]
    AIPathCallbackChoose_004558aa:
        PUSH dword ptr [ecx + 0xfb8]
    AIPathCallbackChoose_004558b0:
        PUSH eax
    AIPathCallbackChoose_004558b1:
        CALL WriteAIPathInterval
    AIPathCallbackChoose_004558b6:
        MOV eax, dword ptr [ebp + 4]
    AIPathCallbackChoose_004558b9:
        MOV edx, dword ptr [esp + 4]
    AIPathCallbackChoose_004558bd:
        TEST edx, edx
    AIPathCallbackChoose_004558bf:
        JL AIPathCallbackChoose_004559a5
    AIPathCallbackChoose_004558c5:
        MOV ecx, dword ptr [esp]
    AIPathCallbackChoose_004558c8:
        CMP ecx, 0x64
    AIPathCallbackChoose_004558cb:
        JGE AIPathCallbackChoose_004559a5
    AIPathCallbackChoose_004558d1:
        FILD dword ptr [eax]
    AIPathCallbackChoose_004558d3:
        CMP ecx, edx
    AIPathCallbackChoose_004558d5:
        JG AIPathCallbackChoose_004559ab
    AIPathCallbackChoose_004558db:
        MOV dword ptr [esp + 0x38], ebx
    AIPathCallbackChoose_004558df:
        MOV ebx, eax
    AIPathCallbackChoose_004558e1:
        MOV dword ptr [esp + 0x3c], esi
    AIPathCallbackChoose_004558e5:
        MOV dword ptr [esp + 0x40], edi
    AIPathCallbackChoose_004558e9:
        TEST ecx, ecx
    AIPathCallbackChoose_004558eb:
        JL AIPathCallbackChoose_004558f2
    AIPathCallbackChoose_004558ed:
        CMP ecx, 0x64
    AIPathCallbackChoose_004558f0:
        JL AIPathCallbackChoose_00455904
    AIPathCallbackChoose_004558f2:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_004558f8:
        LEA esi, [ecx + ecx*4]
    AIPathCallbackChoose_004558fb:
        ADD esi, esi
    AIPathCallbackChoose_004558fd:
        ADD esi, esi
    AIPathCallbackChoose_004558ff:
        LEA edi, [ebx + esi]
    AIPathCallbackChoose_00455902:
        JMP AIPathCallbackChoose_0045591a
    AIPathCallbackChoose_00455904:
        LEA esi, [ecx + ecx*4]
    AIPathCallbackChoose_00455907:
        ADD esi, esi
    AIPathCallbackChoose_00455909:
        ADD esi, esi
    AIPathCallbackChoose_0045590b:
        LEA edi, [ebx + esi]
    AIPathCallbackChoose_0045590e:
        FLD dword ptr [edi + 0xc]
    AIPathCallbackChoose_00455911:
        FMUL qword ptr [aiplannerLiteral_008fa270]
    AIPathCallbackChoose_00455917:
        FADD dword ptr [edi + 8]
    AIPathCallbackChoose_0045591a:
        CMP dword ptr [esi + ebx + 0x18], 0
    AIPathCallbackChoose_0045591f:
        JE AIPathCallbackChoose_00455983
    AIPathCallbackChoose_00455921:
        FILD dword ptr [esi + ebx + 0x14]
    AIPathCallbackChoose_00455925:
        MOV esi, dword ptr [edi + 0x10]
    AIPathCallbackChoose_00455928:
        FSUB dword ptr [ebx + 0xfc0]
    AIPathCallbackChoose_0045592e:
        FLD st(0)
    AIPathCallbackChoose_00455930:
        FILD dword ptr [edi + 0x10]
    AIPathCallbackChoose_00455933:
        FSUBR st(1), st(0)
    AIPathCallbackChoose_00455935:
        MOV dword ptr [esp + 0x28], ecx
    AIPathCallbackChoose_00455939:
        FILD dword ptr [esp + 0x28]
    AIPathCallbackChoose_0045593d:
        FCOM st(2)
    AIPathCallbackChoose_0045593f:
        FXCH st(2)
    AIPathCallbackChoose_00455941:
        FSTP st(0)
    AIPathCallbackChoose_00455943:
        FNSTSW ax
    AIPathCallbackChoose_00455945:
        SAHF
    AIPathCallbackChoose_00455946:
        JAE AIPathCallbackChoose_00455959
    AIPathCallbackChoose_00455948:
        FADD st(0), st(2)
    AIPathCallbackChoose_0045594a:
        FCOM st(1)
    AIPathCallbackChoose_0045594c:
        FNSTSW ax
    AIPathCallbackChoose_0045594e:
        SAHF
    AIPathCallbackChoose_0045594f:
        JAE AIPathCallbackChoose_00455959
    AIPathCallbackChoose_00455951:
        FSTP st(2)
    AIPathCallbackChoose_00455953:
        FSTP st(0)
    AIPathCallbackChoose_00455955:
        FSTP st(0)
    AIPathCallbackChoose_00455957:
        JMP AIPathCallbackChoose_00455983
    AIPathCallbackChoose_00455959:
        FSTP st(3)
    AIPathCallbackChoose_0045595b:
        FSTP st(2)
    AIPathCallbackChoose_0045595d:
        FSTP st(1)
    AIPathCallbackChoose_0045595f:
        FSTP st(0)
    AIPathCallbackChoose_00455961:
        TEST esi, esi
    AIPathCallbackChoose_00455963:
        JL AIPathCallbackChoose_0045596a
    AIPathCallbackChoose_00455965:
        CMP esi, 0x64
    AIPathCallbackChoose_00455968:
        JL AIPathCallbackChoose_00455972
    AIPathCallbackChoose_0045596a:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455970:
        JMP AIPathCallbackChoose_00455983
    AIPathCallbackChoose_00455972:
        LEA esi, [esi + esi*4]
    AIPathCallbackChoose_00455975:
        FLD dword ptr [ebx + esi*4 + 0xc]
    AIPathCallbackChoose_00455979:
        FMUL qword ptr [aiplannerLiteral_008fa270]
    AIPathCallbackChoose_0045597f:
        FADD dword ptr [ebx + esi*4 + 8]
    AIPathCallbackChoose_00455983:
        FCOM st(1)
    AIPathCallbackChoose_00455985:
        FNSTSW ax
    AIPathCallbackChoose_00455987:
        SAHF
    AIPathCallbackChoose_00455988:
        JAE AIPathCallbackChoose_0045598c
    AIPathCallbackChoose_0045598a:
        FST st(1)
    AIPathCallbackChoose_0045598c:
        FSTP st(0)
    AIPathCallbackChoose_0045598e:
        INC ecx
    AIPathCallbackChoose_0045598f:
        CMP ecx, edx
    AIPathCallbackChoose_00455991:
        JLE AIPathCallbackChoose_004558e9
    AIPathCallbackChoose_00455997:
        MOV ebx, dword ptr [esp + 0x38]
    AIPathCallbackChoose_0045599b:
        MOV esi, dword ptr [esp + 0x3c]
    AIPathCallbackChoose_0045599f:
        MOV edi, dword ptr [esp + 0x40]
    AIPathCallbackChoose_004559a3:
        JMP AIPathCallbackChoose_004559ab
    AIPathCallbackChoose_004559a5:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_004559ab:
        MOV edx, dword ptr [esp + 0x68]
    AIPathCallbackChoose_004559af:
        FST dword ptr [edx]
    AIPathCallbackChoose_004559b1:
        MOV edx, dword ptr [ebp + 4]
    AIPathCallbackChoose_004559b4:
        FILD dword ptr [edx]
    AIPathCallbackChoose_004559b6:
        FCOMPP
    AIPathCallbackChoose_004559b8:
        FNSTSW ax
    AIPathCallbackChoose_004559ba:
        SAHF
    AIPathCallbackChoose_004559bb:
        JE AIPathCallbackChoose_00455f6b
    AIPathCallbackChoose_004559c1:
        PUSH edx
        MOV edx, dword ptr [aiChoiceFlagsWord]
        MOVZX eax, byte ptr [edx]
        POP edx
    AIPathCallbackChoose_004559c8:
        TEST al, 1
    AIPathCallbackChoose_004559ca:
        JNE AIPathCallbackChoose_004559f5
    AIPathCallbackChoose_004559cc:
        OR eax, 0xffffff01
    AIPathCallbackChoose_004559d1:
        PUSH edx
        MOV edx, dword ptr [aiChoiceFlagsWord]
        MOV byte ptr [edx], al
        POP edx
    AIPathCallbackChoose_004559d6:
        PUSH edx
        MOV edx, dword ptr [aiChoiceMinimumWord]
        MOV dword ptr [edx], 0xc1700001
        POP edx
    AIPathCallbackChoose_004559e0:
        PUSH edx
        MOV edx, dword ptr [aiChoiceMaximumWord]
        MOV dword ptr [edx], 0x41700001
        POP edx
    AIPathCallbackChoose_004559ea:
        PUSH OFFSET aiChoiceExit
    AIPathCallbackChoose_004559ef:
        CALL aiRegisterExit
    AIPathCallbackChoose_004559f4:
        POP ecx
    AIPathCallbackChoose_004559f5:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_004559fb:
        FLD dword ptr [esp + 0x58]
    AIPathCallbackChoose_004559ff:
        FCOMP dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455a05:
        FNSTSW ax
    AIPathCallbackChoose_00455a07:
        SAHF
    AIPathCallbackChoose_00455a08:
        JBE AIPathCallbackChoose_00455f83
    AIPathCallbackChoose_00455a0e:
        MOV edx, dword ptr [ebp + 4]
    AIPathCallbackChoose_00455a11:
        FLD dword ptr [aiplannerLiteral_008fa2f4]
    AIPathCallbackChoose_00455a17:
        FLD dword ptr [aiplannerLiteral_008fa2e8]
    AIPathCallbackChoose_00455a1d:
        FLD dword ptr [esp + 0x54]
    AIPathCallbackChoose_00455a21:
        FSUB st(1), st(0)
    AIPathCallbackChoose_00455a23:
        FLD dword ptr [aiplannerLiteral_008fa300]
    AIPathCallbackChoose_00455a29:
        FXCH st(1)
    AIPathCallbackChoose_00455a2b:
        FADD dword ptr [aiplannerLiteral_008fa2ec]
    AIPathCallbackChoose_00455a31:
        FSTP dword ptr [esp + 0x54]
    AIPathCallbackChoose_00455a35:
        FLD dword ptr [aiplannerLiteral_008fa2f0]
    AIPathCallbackChoose_00455a3b:
        FLD qword ptr [aiplannerLiteral_008fa270]
    AIPathCallbackChoose_00455a41:
        MOV dword ptr [esp + 0x38], ebx
    AIPathCallbackChoose_00455a45:
        MOV dword ptr [esp + 0x3c], esi
    AIPathCallbackChoose_00455a49:
        MOV dword ptr [esp + 0x40], edi
    AIPathCallbackChoose_00455a4d:
        FSTP st(0)
    AIPathCallbackChoose_00455a4f:
        FSTP st(0)
    AIPathCallbackChoose_00455a51:
        FSTP st(0)
    AIPathCallbackChoose_00455a53:
        FSTP dword ptr [esp + 0x4c]
    AIPathCallbackChoose_00455a57:
        FLD dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455a5b:
        FLD dword ptr [edx + 0xfb8]
    AIPathCallbackChoose_00455a61:
        FLD st(3)
    AIPathCallbackChoose_00455a63:
        FADD st(0), st(1)
    AIPathCallbackChoose_00455a65:
        PUSH edx
        MOV edx, dword ptr [aiChoiceMinimumWord]
        FLD dword ptr [edx]
        POP edx
    AIPathCallbackChoose_00455a6b:
        PUSH edx
        MOV edx, dword ptr [aiChoiceMaximumWord]
        FLD dword ptr [edx]
        POP edx
    AIPathCallbackChoose_00455a71:
        FCOM st(1)
    AIPathCallbackChoose_00455a73:
        FNSTSW ax
    AIPathCallbackChoose_00455a75:
        SAHF
    AIPathCallbackChoose_00455a76:
        JBE AIPathCallbackChoose_00455a7f
    AIPathCallbackChoose_00455a78:
        MOV ecx, dword ptr [aiChoiceMinimumWord]
    AIPathCallbackChoose_00455a7d:
        JMP AIPathCallbackChoose_00455a84
    AIPathCallbackChoose_00455a7f:
        MOV ecx, dword ptr [aiChoiceMaximumWord]
    AIPathCallbackChoose_00455a84:
        FXCH st(2)
    AIPathCallbackChoose_00455a86:
        FCOM dword ptr [ecx]
    AIPathCallbackChoose_00455a88:
        FNSTSW ax
    AIPathCallbackChoose_00455a8a:
        SAHF
    AIPathCallbackChoose_00455a8b:
        JAE AIPathCallbackChoose_00455a91
    AIPathCallbackChoose_00455a8d:
        XOR eax, eax
    AIPathCallbackChoose_00455a8f:
        JMP AIPathCallbackChoose_00455ab8
    AIPathCallbackChoose_00455a91:
        FXCH st(1)
    AIPathCallbackChoose_00455a93:
        FCOM st(2)
    AIPathCallbackChoose_00455a95:
        FNSTSW ax
    AIPathCallbackChoose_00455a97:
        SAHF
    AIPathCallbackChoose_00455a98:
        JBE AIPathCallbackChoose_00455aa1
    AIPathCallbackChoose_00455a9a:
        MOV ecx, dword ptr [aiChoiceMinimumWord]
    AIPathCallbackChoose_00455a9f:
        JMP AIPathCallbackChoose_00455aa6
    AIPathCallbackChoose_00455aa1:
        MOV ecx, dword ptr [aiChoiceMaximumWord]
    AIPathCallbackChoose_00455aa6:
        FXCH st(1)
    AIPathCallbackChoose_00455aa8:
        FCOM dword ptr [ecx]
    AIPathCallbackChoose_00455aaa:
        FNSTSW ax
    AIPathCallbackChoose_00455aac:
        SAHF
    AIPathCallbackChoose_00455aad:
        JA AIPathCallbackChoose_00455ab6
    AIPathCallbackChoose_00455aaf:
        MOV eax, 1
    AIPathCallbackChoose_00455ab4:
        JMP AIPathCallbackChoose_00455ab8
    AIPathCallbackChoose_00455ab6:
        XOR eax, eax
    AIPathCallbackChoose_00455ab8:
        TEST eax, eax
    AIPathCallbackChoose_00455aba:
        JNE AIPathCallbackChoose_00455ac3
    AIPathCallbackChoose_00455abc:
        FSTP st(0)
    AIPathCallbackChoose_00455abe:
        JMP AIPathCallbackChoose_00455cc4
    AIPathCallbackChoose_00455ac3:
        FSTP st(3)
    AIPathCallbackChoose_00455ac5:
        FSTP st(0)
    AIPathCallbackChoose_00455ac7:
        FSTP st(0)
    AIPathCallbackChoose_00455ac9:
        FLD dword ptr [esp + 0x4c]
    AIPathCallbackChoose_00455acd:
        FADD st(0), st(1)
    AIPathCallbackChoose_00455acf:
        FLD dword ptr [aiplannerLiteral_008fa300]
    AIPathCallbackChoose_00455ad5:
        FDIV st(1), st(0)
    AIPathCallbackChoose_00455ad7:
        FXCH st(1)
    AIPathCallbackChoose_00455ad9:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455add:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455ae2:
        AND eax, 0xfffff3ff
    AIPathCallbackChoose_00455ae7:
        OR eax, 0x400
    AIPathCallbackChoose_00455aec:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455af0:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455af4:
        FRNDINT
    AIPathCallbackChoose_00455af6:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455afa:
        FLD dword ptr [esp + 0x54]
    AIPathCallbackChoose_00455afe:
        FADD st(0), st(3)
    AIPathCallbackChoose_00455b00:
        FDIVRP st(2), st(0)
    AIPathCallbackChoose_00455b02:
        FXCH st(1)
    AIPathCallbackChoose_00455b04:
        FCHS
    AIPathCallbackChoose_00455b06:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b0a:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b0f:
        AND eax, 0xfffff3ff
    AIPathCallbackChoose_00455b14:
        OR eax, 0x400
    AIPathCallbackChoose_00455b19:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455b1d:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455b21:
        FRNDINT
    AIPathCallbackChoose_00455b23:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b27:
        FCHS
    AIPathCallbackChoose_00455b29:
        FLD dword ptr [aiplannerLiteral_008fa2f0]
    AIPathCallbackChoose_00455b2f:
        FADD st(2), st(0)
    AIPathCallbackChoose_00455b31:
        FADDP st(1), st(0)
    AIPathCallbackChoose_00455b33:
        FXCH st(1)
    AIPathCallbackChoose_00455b35:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b39:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b3e:
        OR eax, 0xc00
    AIPathCallbackChoose_00455b43:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455b47:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455b4b:
        FISTP dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455b4f:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b53:
        MOV esi, dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455b57:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b5b:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b60:
        OR eax, 0xc00
    AIPathCallbackChoose_00455b65:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455b69:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455b6d:
        FISTP dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455b71:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455b75:
        MOV eax, dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455b79:
        TEST esi, esi
    AIPathCallbackChoose_00455b7b:
        MOV dword ptr [esp + 0x10], esi
    AIPathCallbackChoose_00455b7f:
        MOV dword ptr [esp + 0x14], eax
    AIPathCallbackChoose_00455b83:
        JL AIPathCallbackChoose_00455f5c
    AIPathCallbackChoose_00455b89:
        MOV ebx, dword ptr [esp + 0x14]
    AIPathCallbackChoose_00455b8d:
        CMP ebx, 0x64
    AIPathCallbackChoose_00455b90:
        JL AIPathCallbackChoose_00455b9f
    AIPathCallbackChoose_00455b92:
        MOV ebx, 0x63
    AIPathCallbackChoose_00455b97:
        MOV dword ptr [esp + 0x14], 0x63
    AIPathCallbackChoose_00455b9f:
        MOV edx, dword ptr [ebp + 4]
    AIPathCallbackChoose_00455ba2:
        TEST ebx, ebx
    AIPathCallbackChoose_00455ba4:
        JL AIPathCallbackChoose_00455c8b
    AIPathCallbackChoose_00455baa:
        CMP esi, 0x64
    AIPathCallbackChoose_00455bad:
        JGE AIPathCallbackChoose_00455c8b
    AIPathCallbackChoose_00455bb3:
        FILD dword ptr [edx]
    AIPathCallbackChoose_00455bb5:
        CMP esi, ebx
    AIPathCallbackChoose_00455bb7:
        JG AIPathCallbackChoose_00455c91
    AIPathCallbackChoose_00455bbd:
        LEA ecx, [esi + esi*4]
    AIPathCallbackChoose_00455bc0:
        ADD ecx, ecx
    AIPathCallbackChoose_00455bc2:
        ADD ecx, ecx
    AIPathCallbackChoose_00455bc4:
        FSTP st(3)
    AIPathCallbackChoose_00455bc6:
        FXCH st(3)
    AIPathCallbackChoose_00455bc8:
        FSTP dword ptr [esp + 0x44]
    AIPathCallbackChoose_00455bcc:
        FSTP dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455bd0:
        FLD qword ptr [aiplannerLiteral_008fa270]
    AIPathCallbackChoose_00455bd6:
        TEST esi, esi
    AIPathCallbackChoose_00455bd8:
        JL AIPathCallbackChoose_00455bdf
    AIPathCallbackChoose_00455bda:
        CMP esi, 0x64
    AIPathCallbackChoose_00455bdd:
        JL AIPathCallbackChoose_00455bea
    AIPathCallbackChoose_00455bdf:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455be5:
        LEA eax, [edx + ecx]
    AIPathCallbackChoose_00455be8:
        JMP AIPathCallbackChoose_00455bf5
    AIPathCallbackChoose_00455bea:
        LEA eax, [edx + ecx]
    AIPathCallbackChoose_00455bed:
        FLD dword ptr [eax + 0xc]
    AIPathCallbackChoose_00455bf0:
        FMUL st(0), st(1)
    AIPathCallbackChoose_00455bf2:
        FADD dword ptr [eax + 8]
    AIPathCallbackChoose_00455bf5:
        CMP dword ptr [eax + 0x18], 0
    AIPathCallbackChoose_00455bf9:
        JE AIPathCallbackChoose_00455c58
    AIPathCallbackChoose_00455bfb:
        FILD dword ptr [eax + 0x14]
    AIPathCallbackChoose_00455bfe:
        MOV edi, dword ptr [eax + 0x10]
    AIPathCallbackChoose_00455c01:
        FSUB dword ptr [edx + 0xfc0]
    AIPathCallbackChoose_00455c07:
        FLD st(0)
    AIPathCallbackChoose_00455c09:
        FILD dword ptr [eax + 0x10]
    AIPathCallbackChoose_00455c0c:
        FSUBR st(1), st(0)
    AIPathCallbackChoose_00455c0e:
        MOV dword ptr [esp + 0x28], esi
    AIPathCallbackChoose_00455c12:
        FILD dword ptr [esp + 0x28]
    AIPathCallbackChoose_00455c16:
        FCOM st(2)
    AIPathCallbackChoose_00455c18:
        FXCH st(2)
    AIPathCallbackChoose_00455c1a:
        FSTP st(0)
    AIPathCallbackChoose_00455c1c:
        FNSTSW ax
    AIPathCallbackChoose_00455c1e:
        SAHF
    AIPathCallbackChoose_00455c1f:
        JAE AIPathCallbackChoose_00455c32
    AIPathCallbackChoose_00455c21:
        FADD st(0), st(2)
    AIPathCallbackChoose_00455c23:
        FCOM st(1)
    AIPathCallbackChoose_00455c25:
        FNSTSW ax
    AIPathCallbackChoose_00455c27:
        SAHF
    AIPathCallbackChoose_00455c28:
        JAE AIPathCallbackChoose_00455c32
    AIPathCallbackChoose_00455c2a:
        FSTP st(2)
    AIPathCallbackChoose_00455c2c:
        FSTP st(0)
    AIPathCallbackChoose_00455c2e:
        FSTP st(0)
    AIPathCallbackChoose_00455c30:
        JMP AIPathCallbackChoose_00455c58
    AIPathCallbackChoose_00455c32:
        FSTP st(3)
    AIPathCallbackChoose_00455c34:
        FSTP st(2)
    AIPathCallbackChoose_00455c36:
        FSTP st(1)
    AIPathCallbackChoose_00455c38:
        FSTP st(0)
    AIPathCallbackChoose_00455c3a:
        TEST edi, edi
    AIPathCallbackChoose_00455c3c:
        JL AIPathCallbackChoose_00455c43
    AIPathCallbackChoose_00455c3e:
        CMP edi, 0x64
    AIPathCallbackChoose_00455c41:
        JL AIPathCallbackChoose_00455c4b
    AIPathCallbackChoose_00455c43:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455c49:
        JMP AIPathCallbackChoose_00455c58
    AIPathCallbackChoose_00455c4b:
        LEA eax, [edi + edi*4]
    AIPathCallbackChoose_00455c4e:
        FLD dword ptr [edx + eax*4 + 0xc]
    AIPathCallbackChoose_00455c52:
        FMUL st(0), st(1)
    AIPathCallbackChoose_00455c54:
        FADD dword ptr [edx + eax*4 + 8]
    AIPathCallbackChoose_00455c58:
        FCOM st(2)
    AIPathCallbackChoose_00455c5a:
        FNSTSW ax
    AIPathCallbackChoose_00455c5c:
        SAHF
    AIPathCallbackChoose_00455c5d:
        JAE AIPathCallbackChoose_00455c61
    AIPathCallbackChoose_00455c5f:
        FST st(2)
    AIPathCallbackChoose_00455c61:
        FSTP st(0)
    AIPathCallbackChoose_00455c63:
        ADD ecx, 0x14
    AIPathCallbackChoose_00455c66:
        INC esi
    AIPathCallbackChoose_00455c67:
        CMP esi, ebx
    AIPathCallbackChoose_00455c69:
        JLE AIPathCallbackChoose_00455bd6
    AIPathCallbackChoose_00455c6f:
        FSTP st(0)
    AIPathCallbackChoose_00455c71:
        FLD dword ptr [aiplannerLiteral_008fa2f4]
    AIPathCallbackChoose_00455c77:
        FLD dword ptr [esp + 0x44]
    AIPathCallbackChoose_00455c7b:
        FLD dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455c7f:
        FXCH st(2)
    AIPathCallbackChoose_00455c81:
        FXCH st(3)
    AIPathCallbackChoose_00455c83:
        FXCH st(1)
    AIPathCallbackChoose_00455c85:
        FXCH st(4)
    AIPathCallbackChoose_00455c87:
        FXCH st(1)
    AIPathCallbackChoose_00455c89:
        JMP AIPathCallbackChoose_00455c91
    AIPathCallbackChoose_00455c8b:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455c91:
        FLD dword ptr [edx + 0xfb8]
    AIPathCallbackChoose_00455c97:
        FXCH st(1)
    AIPathCallbackChoose_00455c99:
        FCOM st(3)
    AIPathCallbackChoose_00455c9b:
        FNSTSW ax
    AIPathCallbackChoose_00455c9d:
        SAHF
    AIPathCallbackChoose_00455c9e:
        PUSH edx
        MOV edx, dword ptr [aiChoiceMinimumWord]
        FLD dword ptr [edx]
        POP edx
    AIPathCallbackChoose_00455ca4:
        PUSH edx
        MOV edx, dword ptr [aiChoiceMaximumWord]
        FLD dword ptr [edx]
        POP edx
    AIPathCallbackChoose_00455caa:
        JBE AIPathCallbackChoose_00455cbc
    AIPathCallbackChoose_00455cac:
        FSTP st(5)
    AIPathCallbackChoose_00455cae:
        FXCH st(3)
    AIPathCallbackChoose_00455cb0:
        FSTP dword ptr [esp + 0x50]
    AIPathCallbackChoose_00455cb4:
        FXCH st(3)
    AIPathCallbackChoose_00455cb6:
        FXCH st(1)
    AIPathCallbackChoose_00455cb8:
        FXCH st(2)
    AIPathCallbackChoose_00455cba:
        JMP AIPathCallbackChoose_00455cc4
    AIPathCallbackChoose_00455cbc:
        FSTP st(2)
    AIPathCallbackChoose_00455cbe:
        FSTP st(3)
    AIPathCallbackChoose_00455cc0:
        FXCH st(1)
    AIPathCallbackChoose_00455cc2:
        FXCH st(2)
    AIPathCallbackChoose_00455cc4:
        FXCH st(2)
    AIPathCallbackChoose_00455cc6:
        FSUB st(0), st(5)
    AIPathCallbackChoose_00455cc8:
        FXCH st(2)
    AIPathCallbackChoose_00455cca:
        FCOM st(1)
    AIPathCallbackChoose_00455ccc:
        FNSTSW ax
    AIPathCallbackChoose_00455cce:
        SAHF
    AIPathCallbackChoose_00455ccf:
        JAE AIPathCallbackChoose_00455cd8
    AIPathCallbackChoose_00455cd1:
        MOV ecx, dword ptr [aiChoiceMinimumWord]
    AIPathCallbackChoose_00455cd6:
        JMP AIPathCallbackChoose_00455cdd
    AIPathCallbackChoose_00455cd8:
        MOV ecx, dword ptr [aiChoiceMaximumWord]
    AIPathCallbackChoose_00455cdd:
        FXCH st(2)
    AIPathCallbackChoose_00455cdf:
        FCOM dword ptr [ecx]
    AIPathCallbackChoose_00455ce1:
        FNSTSW ax
    AIPathCallbackChoose_00455ce3:
        SAHF
    AIPathCallbackChoose_00455ce4:
        JAE AIPathCallbackChoose_00455cee
    AIPathCallbackChoose_00455ce6:
        FSTP st(2)
    AIPathCallbackChoose_00455ce8:
        FSTP st(0)
    AIPathCallbackChoose_00455cea:
        XOR eax, eax
    AIPathCallbackChoose_00455cec:
        JMP AIPathCallbackChoose_00455d13
    AIPathCallbackChoose_00455cee:
        FXCH st(2)
    AIPathCallbackChoose_00455cf0:
        FCOMPP
    AIPathCallbackChoose_00455cf2:
        FNSTSW ax
    AIPathCallbackChoose_00455cf4:
        SAHF
    AIPathCallbackChoose_00455cf5:
        JBE AIPathCallbackChoose_00455cfe
    AIPathCallbackChoose_00455cf7:
        MOV ecx, dword ptr [aiChoiceMinimumWord]
    AIPathCallbackChoose_00455cfc:
        JMP AIPathCallbackChoose_00455d03
    AIPathCallbackChoose_00455cfe:
        MOV ecx, dword ptr [aiChoiceMaximumWord]
    AIPathCallbackChoose_00455d03:
        FCOM dword ptr [ecx]
    AIPathCallbackChoose_00455d05:
        FNSTSW ax
    AIPathCallbackChoose_00455d07:
        SAHF
    AIPathCallbackChoose_00455d08:
        JA AIPathCallbackChoose_00455d11
    AIPathCallbackChoose_00455d0a:
        MOV eax, 1
    AIPathCallbackChoose_00455d0f:
        JMP AIPathCallbackChoose_00455d13
    AIPathCallbackChoose_00455d11:
        XOR eax, eax
    AIPathCallbackChoose_00455d13:
        TEST eax, eax
    AIPathCallbackChoose_00455d15:
        JE AIPathCallbackChoose_00455ef4
    AIPathCallbackChoose_00455d1b:
        FLD dword ptr [esp + 0x4c]
    AIPathCallbackChoose_00455d1f:
        FADD st(0), st(1)
    AIPathCallbackChoose_00455d21:
        FLD dword ptr [aiplannerLiteral_008fa300]
    AIPathCallbackChoose_00455d27:
        FDIV st(1), st(0)
    AIPathCallbackChoose_00455d29:
        FXCH st(1)
    AIPathCallbackChoose_00455d2b:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d2f:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d34:
        AND eax, 0xfffff3ff
    AIPathCallbackChoose_00455d39:
        OR eax, 0x400
    AIPathCallbackChoose_00455d3e:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455d42:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455d46:
        FRNDINT
    AIPathCallbackChoose_00455d48:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d4c:
        FLD dword ptr [esp + 0x54]
    AIPathCallbackChoose_00455d50:
        FADD st(0), st(3)
    AIPathCallbackChoose_00455d52:
        FDIVRP st(2), st(0)
    AIPathCallbackChoose_00455d54:
        FXCH st(1)
    AIPathCallbackChoose_00455d56:
        FCHS
    AIPathCallbackChoose_00455d58:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d5c:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d61:
        AND eax, 0xfffff3ff
    AIPathCallbackChoose_00455d66:
        OR eax, 0x400
    AIPathCallbackChoose_00455d6b:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455d6f:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455d73:
        FRNDINT
    AIPathCallbackChoose_00455d75:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d79:
        FCHS
    AIPathCallbackChoose_00455d7b:
        FLD dword ptr [aiplannerLiteral_008fa2f0]
    AIPathCallbackChoose_00455d81:
        FADD st(2), st(0)
    AIPathCallbackChoose_00455d83:
        FADDP st(1), st(0)
    AIPathCallbackChoose_00455d85:
        FXCH st(1)
    AIPathCallbackChoose_00455d87:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d8b:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455d90:
        OR eax, 0xc00
    AIPathCallbackChoose_00455d95:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455d99:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455d9d:
        FISTP dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455da1:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455da5:
        MOV esi, dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455da9:
        FNSTCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455dad:
        MOVZX eax, word ptr [esp + 0x18]
    AIPathCallbackChoose_00455db2:
        OR eax, 0xc00
    AIPathCallbackChoose_00455db7:
        MOV dword ptr [esp + 0x20], eax
    AIPathCallbackChoose_00455dbb:
        FLDCW word ptr [esp + 0x20]
    AIPathCallbackChoose_00455dbf:
        FISTP dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455dc3:
        FLDCW word ptr [esp + 0x18]
    AIPathCallbackChoose_00455dc7:
        MOV eax, dword ptr [esp + 0x30]
    AIPathCallbackChoose_00455dcb:
        TEST esi, esi
    AIPathCallbackChoose_00455dcd:
        MOV dword ptr [esp + 8], esi
    AIPathCallbackChoose_00455dd1:
        MOV dword ptr [esp + 0xc], eax
    AIPathCallbackChoose_00455dd5:
        JL AIPathCallbackChoose_00455f4d
    AIPathCallbackChoose_00455ddb:
        MOV ebx, dword ptr [esp + 0xc]
    AIPathCallbackChoose_00455ddf:
        CMP ebx, 0x64
    AIPathCallbackChoose_00455de2:
        JL AIPathCallbackChoose_00455df1
    AIPathCallbackChoose_00455de4:
        MOV ebx, 0x63
    AIPathCallbackChoose_00455de9:
        MOV dword ptr [esp + 0xc], 0x63
    AIPathCallbackChoose_00455df1:
        MOV edx, dword ptr [ebp + 4]
    AIPathCallbackChoose_00455df4:
        TEST ebx, ebx
    AIPathCallbackChoose_00455df6:
        JL AIPathCallbackChoose_00455edd
    AIPathCallbackChoose_00455dfc:
        CMP esi, 0x64
    AIPathCallbackChoose_00455dff:
        JGE AIPathCallbackChoose_00455edd
    AIPathCallbackChoose_00455e05:
        FILD dword ptr [edx]
    AIPathCallbackChoose_00455e07:
        CMP esi, ebx
    AIPathCallbackChoose_00455e09:
        JG AIPathCallbackChoose_00455ee3
    AIPathCallbackChoose_00455e0f:
        LEA ecx, [esi + esi*4]
    AIPathCallbackChoose_00455e12:
        ADD ecx, ecx
    AIPathCallbackChoose_00455e14:
        ADD ecx, ecx
    AIPathCallbackChoose_00455e16:
        FSTP st(3)
    AIPathCallbackChoose_00455e18:
        FXCH st(3)
    AIPathCallbackChoose_00455e1a:
        FSTP dword ptr [esp + 0x44]
    AIPathCallbackChoose_00455e1e:
        FSTP dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455e22:
        FLD qword ptr [aiplannerLiteral_008fa270]
    AIPathCallbackChoose_00455e28:
        TEST esi, esi
    AIPathCallbackChoose_00455e2a:
        JL AIPathCallbackChoose_00455e31
    AIPathCallbackChoose_00455e2c:
        CMP esi, 0x64
    AIPathCallbackChoose_00455e2f:
        JL AIPathCallbackChoose_00455e3c
    AIPathCallbackChoose_00455e31:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455e37:
        LEA eax, [edx + ecx]
    AIPathCallbackChoose_00455e3a:
        JMP AIPathCallbackChoose_00455e47
    AIPathCallbackChoose_00455e3c:
        LEA eax, [edx + ecx]
    AIPathCallbackChoose_00455e3f:
        FLD dword ptr [eax + 0xc]
    AIPathCallbackChoose_00455e42:
        FMUL st(0), st(1)
    AIPathCallbackChoose_00455e44:
        FADD dword ptr [eax + 8]
    AIPathCallbackChoose_00455e47:
        CMP dword ptr [eax + 0x18], 0
    AIPathCallbackChoose_00455e4b:
        JE AIPathCallbackChoose_00455eaa
    AIPathCallbackChoose_00455e4d:
        FILD dword ptr [eax + 0x14]
    AIPathCallbackChoose_00455e50:
        MOV edi, dword ptr [eax + 0x10]
    AIPathCallbackChoose_00455e53:
        FSUB dword ptr [edx + 0xfc0]
    AIPathCallbackChoose_00455e59:
        FLD st(0)
    AIPathCallbackChoose_00455e5b:
        FILD dword ptr [eax + 0x10]
    AIPathCallbackChoose_00455e5e:
        FSUBR st(1), st(0)
    AIPathCallbackChoose_00455e60:
        MOV dword ptr [esp + 0x28], esi
    AIPathCallbackChoose_00455e64:
        FILD dword ptr [esp + 0x28]
    AIPathCallbackChoose_00455e68:
        FCOM st(2)
    AIPathCallbackChoose_00455e6a:
        FXCH st(2)
    AIPathCallbackChoose_00455e6c:
        FSTP st(0)
    AIPathCallbackChoose_00455e6e:
        FNSTSW ax
    AIPathCallbackChoose_00455e70:
        SAHF
    AIPathCallbackChoose_00455e71:
        JAE AIPathCallbackChoose_00455e84
    AIPathCallbackChoose_00455e73:
        FADD st(0), st(2)
    AIPathCallbackChoose_00455e75:
        FCOM st(1)
    AIPathCallbackChoose_00455e77:
        FNSTSW ax
    AIPathCallbackChoose_00455e79:
        SAHF
    AIPathCallbackChoose_00455e7a:
        JAE AIPathCallbackChoose_00455e84
    AIPathCallbackChoose_00455e7c:
        FSTP st(2)
    AIPathCallbackChoose_00455e7e:
        FSTP st(0)
    AIPathCallbackChoose_00455e80:
        FSTP st(0)
    AIPathCallbackChoose_00455e82:
        JMP AIPathCallbackChoose_00455eaa
    AIPathCallbackChoose_00455e84:
        FSTP st(3)
    AIPathCallbackChoose_00455e86:
        FSTP st(2)
    AIPathCallbackChoose_00455e88:
        FSTP st(1)
    AIPathCallbackChoose_00455e8a:
        FSTP st(0)
    AIPathCallbackChoose_00455e8c:
        TEST edi, edi
    AIPathCallbackChoose_00455e8e:
        JL AIPathCallbackChoose_00455e95
    AIPathCallbackChoose_00455e90:
        CMP edi, 0x64
    AIPathCallbackChoose_00455e93:
        JL AIPathCallbackChoose_00455e9d
    AIPathCallbackChoose_00455e95:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455e9b:
        JMP AIPathCallbackChoose_00455eaa
    AIPathCallbackChoose_00455e9d:
        LEA eax, [edi + edi*4]
    AIPathCallbackChoose_00455ea0:
        FLD dword ptr [edx + eax*4 + 0xc]
    AIPathCallbackChoose_00455ea4:
        FMUL st(0), st(1)
    AIPathCallbackChoose_00455ea6:
        FADD dword ptr [edx + eax*4 + 8]
    AIPathCallbackChoose_00455eaa:
        FCOM st(2)
    AIPathCallbackChoose_00455eac:
        FNSTSW ax
    AIPathCallbackChoose_00455eae:
        SAHF
    AIPathCallbackChoose_00455eaf:
        JAE AIPathCallbackChoose_00455eb3
    AIPathCallbackChoose_00455eb1:
        FST st(2)
    AIPathCallbackChoose_00455eb3:
        FSTP st(0)
    AIPathCallbackChoose_00455eb5:
        ADD ecx, 0x14
    AIPathCallbackChoose_00455eb8:
        INC esi
    AIPathCallbackChoose_00455eb9:
        CMP esi, ebx
    AIPathCallbackChoose_00455ebb:
        JLE AIPathCallbackChoose_00455e28
    AIPathCallbackChoose_00455ec1:
        FSTP st(0)
    AIPathCallbackChoose_00455ec3:
        FLD dword ptr [aiplannerLiteral_008fa2f4]
    AIPathCallbackChoose_00455ec9:
        FLD dword ptr [esp + 0x44]
    AIPathCallbackChoose_00455ecd:
        FLD dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455ed1:
        FXCH st(2)
    AIPathCallbackChoose_00455ed3:
        FXCH st(3)
    AIPathCallbackChoose_00455ed5:
        FXCH st(4)
    AIPathCallbackChoose_00455ed7:
        FXCH st(1)
    AIPathCallbackChoose_00455ed9:
        FXCH st(4)
    AIPathCallbackChoose_00455edb:
        JMP AIPathCallbackChoose_00455ee3
    AIPathCallbackChoose_00455edd:
        FLD dword ptr [aiplannerLiteral_008fa2dc]
    AIPathCallbackChoose_00455ee3:
        FCOM st(2)
    AIPathCallbackChoose_00455ee5:
        FNSTSW ax
    AIPathCallbackChoose_00455ee7:
        SAHF
    AIPathCallbackChoose_00455ee8:
        JBE AIPathCallbackChoose_00455f87
    AIPathCallbackChoose_00455eee:
        FSTP st(2)
    AIPathCallbackChoose_00455ef0:
        FST dword ptr [esp + 0x50]
    AIPathCallbackChoose_00455ef4:
        FSTP st(0)
    AIPathCallbackChoose_00455ef6:
        FXCH st(1)
    AIPathCallbackChoose_00455ef8:
        FADD st(2), st(0)
    AIPathCallbackChoose_00455efa:
        FXCH st(2)
    AIPathCallbackChoose_00455efc:
        FCOM dword ptr [esp + 0x58]
    AIPathCallbackChoose_00455f00:
        FNSTSW ax
    AIPathCallbackChoose_00455f02:
        SAHF
    AIPathCallbackChoose_00455f03:
        FXCH st(2)
    AIPathCallbackChoose_00455f05:
        FXCH st(1)
    AIPathCallbackChoose_00455f07:
        JB AIPathCallbackChoose_00455a5b
    AIPathCallbackChoose_00455f0d:
        FSTP st(1)
    AIPathCallbackChoose_00455f0f:
        FSTP st(1)
    AIPathCallbackChoose_00455f11:
        FSTP dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455f15:
        MOV ebx, dword ptr [esp + 0x38]
    AIPathCallbackChoose_00455f19:
        MOV esi, dword ptr [esp + 0x3c]
    AIPathCallbackChoose_00455f1d:
        MOV edi, dword ptr [esp + 0x40]
    AIPathCallbackChoose_00455f21:
        MOV edx, dword ptr [esp + 0x64]
    AIPathCallbackChoose_00455f25:
        XOR ecx, ecx
    AIPathCallbackChoose_00455f27:
        FLD dword ptr [esp + 0x50]
    AIPathCallbackChoose_00455f2b:
        FSTP dword ptr [edx]
    AIPathCallbackChoose_00455f2d:
        FLD dword ptr [esp + 0x48]
    AIPathCallbackChoose_00455f31:
        FCOMP dword ptr [aiplannerLiteral_008fa2f8]
    AIPathCallbackChoose_00455f37:
        FNSTSW ax
    AIPathCallbackChoose_00455f39:
        SAHF
    AIPathCallbackChoose_00455f3a:
        MOV eax, 1
    AIPathCallbackChoose_00455f3f:
        JAE AIPathCallbackChoose_00455f43
    AIPathCallbackChoose_00455f41:
        MOV eax, ecx
    AIPathCallbackChoose_00455f43:
        MOVZX eax, al
    AIPathCallbackChoose_00455f46:
        ADD esp, 0x5c
    AIPathCallbackChoose_00455f49:
        POP ebp
    AIPathCallbackChoose_00455f4a:
        RET 8
    AIPathCallbackChoose_00455f4d:
        XOR esi, esi
    AIPathCallbackChoose_00455f4f:
        MOV dword ptr [esp + 8], 0
    AIPathCallbackChoose_00455f57:
        JMP AIPathCallbackChoose_00455ddb
    AIPathCallbackChoose_00455f5c:
        XOR esi, esi
    AIPathCallbackChoose_00455f5e:
        MOV dword ptr [esp + 0x10], 0
    AIPathCallbackChoose_00455f66:
        JMP AIPathCallbackChoose_00455b89
    AIPathCallbackChoose_00455f6b:
        MOV edx, dword ptr [edx + 0xfb8]
    AIPathCallbackChoose_00455f71:
        MOV ecx, dword ptr [esp + 0x64]
    AIPathCallbackChoose_00455f75:
        MOV eax, 1
    AIPathCallbackChoose_00455f7a:
        MOV dword ptr [ecx], edx
    AIPathCallbackChoose_00455f7c:
        ADD esp, 0x5c
    AIPathCallbackChoose_00455f7f:
        POP ebp
    AIPathCallbackChoose_00455f80:
        RET 8
    AIPathCallbackChoose_00455f83:
        FSTP st(0)
    AIPathCallbackChoose_00455f85:
        JMP AIPathCallbackChoose_00455f21
    AIPathCallbackChoose_00455f87:
        FSTP st(0)
    AIPathCallbackChoose_00455f89:
        JMP AIPathCallbackChoose_00455ef4
    }
}
namespace {
__declspec(naked) std::uint32_t __fastcall advanceAIPathPlannerBody(NativeAIPathPlanner*, ScoreNativeTable<NativeAITrafficBox>*) { //00453b54
    __asm {
    advanceAIPathPlannerBody_00453b54:
        PUSH ebp
    advanceAIPathPlannerBody_00453b55:
        MOV ebp, esp
    advanceAIPathPlannerBody_00453b57:
        SUB ESP, 328
        MOV dword ptr [ebp - 0ch], edx
    advanceAIPathPlannerBody_00453b59:
    advanceAIPathPlannerBody_00453b5e:
    advanceAIPathPlannerBody_00453b64:
    advanceAIPathPlannerBody_00453b65:
    advanceAIPathPlannerBody_00453b6c:
    advanceAIPathPlannerBody_00453b72:
    advanceAIPathPlannerBody_00453b75:
        MOV dword ptr [ebp - 0x3c], edi
    advanceAIPathPlannerBody_00453b78:
        MOV dword ptr [ebp - 0x38], esi
    advanceAIPathPlannerBody_00453b7b:
        MOV dword ptr [ebp - 0x34], ebx
    advanceAIPathPlannerBody_00453b7e:
        MOV dword ptr [ebp - 0x14], ecx
    advanceAIPathPlannerBody_00453b81:
        XOR esi, esi
    advanceAIPathPlannerBody_00453b83:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453b89:
        LEA ebx, [esi + esi*4]
    advanceAIPathPlannerBody_00453b8c:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453b8f:
        FILD dword ptr [eax]
    advanceAIPathPlannerBody_00453b91:
        FSTP dword ptr [eax + ebx*4 + 8]
    advanceAIPathPlannerBody_00453b95:
        FST dword ptr [eax + ebx*4 + 0xc]
    advanceAIPathPlannerBody_00453b99:
        MOV eax, dword ptr [eax + 0xfcc]
    advanceAIPathPlannerBody_00453b9f:
        TEST al, 1
    advanceAIPathPlannerBody_00453ba1:
        JNE advanceAIPathPlannerBody_004546c9
    advanceAIPathPlannerBody_00453ba7:
        TEST al, 2
    advanceAIPathPlannerBody_00453ba9:
        JNE advanceAIPathPlannerBody_00454669
    advanceAIPathPlannerBody_00453baf:
        INC esi
    advanceAIPathPlannerBody_00453bb0:
        CMP esi, 0x64
    advanceAIPathPlannerBody_00453bb3:
        JL advanceAIPathPlannerBody_00453b89
    advanceAIPathPlannerBody_00453bb5:
        FSTP st(0)
    advanceAIPathPlannerBody_00453bb7:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453bba:
        MOV edx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00453bc0:
        MOV ecx, dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_00453bc3:
        TEST ecx, ecx
    advanceAIPathPlannerBody_00453bc5:
        JE advanceAIPathPlannerBody_004545ae
    advanceAIPathPlannerBody_00453bcb:
        LEA ebx, [ebp - 0xd0]
    advanceAIPathPlannerBody_00453bd1:
        PUSH dword ptr [eax + 0xfc4]
    advanceAIPathPlannerBody_00453bd7:
        PUSH dword ptr [edx + 0x28]
    advanceAIPathPlannerBody_00453bda:
        PUSH ebx
    advanceAIPathPlannerBody_00453bdb:
        CALL WriteGameCarPathTangent
    advanceAIPathPlannerBody_00453be0:
        FLD dword ptr [ebp - 0xd0]
    advanceAIPathPlannerBody_00453be6:
        FLD st(0)
    advanceAIPathPlannerBody_00453be8:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453bea:
        FLD dword ptr [ebp - 0xcc]
    advanceAIPathPlannerBody_00453bf0:
        FLD st(0)
    advanceAIPathPlannerBody_00453bf2:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453bf4:
        FLD dword ptr [ebp - 0xc8]
    advanceAIPathPlannerBody_00453bfa:
        FXCH st(1)
    advanceAIPathPlannerBody_00453bfc:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00453bfe:
        FLD st(0)
    advanceAIPathPlannerBody_00453c00:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453c02:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00453c04:
        FXCH st(2)
    advanceAIPathPlannerBody_00453c06:
        FSQRT
    advanceAIPathPlannerBody_00453c08:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453c0e:
        FCOM st(1)
    advanceAIPathPlannerBody_00453c10:
        FNSTSW ax
    advanceAIPathPlannerBody_00453c12:
        SAHF
    advanceAIPathPlannerBody_00453c13:
        FSTP dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00453c16:
        JE advanceAIPathPlannerBody_00454595
    advanceAIPathPlannerBody_00453c1c:
        FDIV st(3), st(0)
    advanceAIPathPlannerBody_00453c1e:
        FDIV st(1), st(0)
    advanceAIPathPlannerBody_00453c20:
        FXCH st(3)
    advanceAIPathPlannerBody_00453c22:
        FSTP dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00453c25:
        FXCH st(2)
    advanceAIPathPlannerBody_00453c27:
        FDIVP st(1), st(0)
    advanceAIPathPlannerBody_00453c29:
        FLD dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00453c2c:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453c2f:
        MOV edx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00453c35:
        FMUL dword ptr [eax + 0xfa8]
    advanceAIPathPlannerBody_00453c3b:
        MOV ecx, dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_00453c3e:
        FXCH st(2)
    advanceAIPathPlannerBody_00453c40:
        FMUL dword ptr [eax + 0xfac]
    advanceAIPathPlannerBody_00453c46:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_00453c48:
        FMUL dword ptr [eax + 0xfb0]
    advanceAIPathPlannerBody_00453c4e:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00453c50:
        FSTP dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00453c53:
        FLD dword ptr [ecx + 0x20]
    advanceAIPathPlannerBody_00453c56:
        FSTP dword ptr [ebp - 0x20]
    advanceAIPathPlannerBody_00453c59:
        XOR edi, edi
    advanceAIPathPlannerBody_00453c5b:
        CALL aiActivePlayerCount
    advanceAIPathPlannerBody_00453c60:
        TEST eax, eax
    advanceAIPathPlannerBody_00453c62:
        JLE advanceAIPathPlannerBody_00453fe8
    advanceAIPathPlannerBody_00453c68:
        MOV ecx, edi
    advanceAIPathPlannerBody_00453c6a:
        CALL aiActivePlayer
    advanceAIPathPlannerBody_00453c6f:
        MOV ebx, eax
    advanceAIPathPlannerBody_00453c71:
        TEST ebx, ebx
    advanceAIPathPlannerBody_00453c73:
        JE advanceAIPathPlannerBody_00453c7d
    advanceAIPathPlannerBody_00453c75:
        MOV esi, dword ptr [ebx + 0x94]
    advanceAIPathPlannerBody_00453c7b:
        JMP advanceAIPathPlannerBody_00453c7f
    advanceAIPathPlannerBody_00453c7d:
        XOR esi, esi
    advanceAIPathPlannerBody_00453c7f:
        TEST esi, esi
    advanceAIPathPlannerBody_00453c81:
        JE advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453c87:
        MOV edx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453c8a:
        MOV edx, dword ptr [edx + 0xfbc]
    advanceAIPathPlannerBody_00453c90:
        CMP esi, edx
    advanceAIPathPlannerBody_00453c92:
        JE advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453c98:
        MOV eax, dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_00453c9b:
        TEST eax, eax
    advanceAIPathPlannerBody_00453c9d:
        JE advanceAIPathPlannerBody_004544f0
    advanceAIPathPlannerBody_00453ca3:
        CMP eax, dword ptr [esi + 0x24]
    advanceAIPathPlannerBody_00453ca6:
        JE advanceAIPathPlannerBody_00453cf7
    advanceAIPathPlannerBody_00453ca8:
        MOV ecx, dword ptr [edx + 0x28]
    advanceAIPathPlannerBody_00453cab:
        TEST ecx, ecx
    advanceAIPathPlannerBody_00453cad:
        JL advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453cb3:
        CMP dword ptr [esi + 0x28], 0
    advanceAIPathPlannerBody_00453cb7:
        JL advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453cbd:
        MOV edx, dword ptr [eax + 8]
    advanceAIPathPlannerBody_00453cc0:
        MOV ecx, dword ptr [edx + ecx*4]
    advanceAIPathPlannerBody_00453cc3:
        MOV edx, dword ptr [ecx]
    advanceAIPathPlannerBody_00453cc5:
        CALL dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_00453cc8:
        MOV dword ptr [ebp - 0x2c], eax
    advanceAIPathPlannerBody_00453ccb:
        MOV edx, dword ptr [esi + 0x24]
    advanceAIPathPlannerBody_00453cce:
        MOV eax, dword ptr [esi + 0x28]
    advanceAIPathPlannerBody_00453cd1:
        MOV edx, dword ptr [edx + 8]
    advanceAIPathPlannerBody_00453cd4:
        MOV ecx, dword ptr [edx + eax*4]
    advanceAIPathPlannerBody_00453cd7:
        MOV edx, dword ptr [ecx]
    advanceAIPathPlannerBody_00453cd9:
        CALL dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_00453cdc:
        MOV edx, dword ptr [ebp - 0x2c]
    advanceAIPathPlannerBody_00453cdf:
        TEST edx, edx
    advanceAIPathPlannerBody_00453ce1:
        JL advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453ce7:
        TEST eax, eax
    advanceAIPathPlannerBody_00453ce9:
        JL advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453cef:
        CMP edx, eax
    advanceAIPathPlannerBody_00453cf1:
        JNE advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453cf7:
        MOV ebx, dword ptr [ebx + 0x94]
    advanceAIPathPlannerBody_00453cfd:
        MOV ecx, dword ptr [ebx + 8]
    advanceAIPathPlannerBody_00453d00:
        MOV eax, dword ptr [ecx]
    advanceAIPathPlannerBody_00453d02:
        LEA edx, [ebp - 0x13c]
    advanceAIPathPlannerBody_00453d08:
        PUSH edx
    advanceAIPathPlannerBody_00453d09:
        CALL dword ptr [eax]
    advanceAIPathPlannerBody_00453d0b:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453d0e:
        MOV eax, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00453d14:
        MOV ecx, dword ptr [eax + 0x24]
    advanceAIPathPlannerBody_00453d17:
        TEST ecx, ecx
    advanceAIPathPlannerBody_00453d19:
        JE advanceAIPathPlannerBody_0045452e
    advanceAIPathPlannerBody_00453d1f:
        LEA edx, [ebp - 0xdc]
    advanceAIPathPlannerBody_00453d25:
        PUSH dword ptr [eax + 0x2c]
    advanceAIPathPlannerBody_00453d28:
        PUSH dword ptr [eax + 0x28]
    advanceAIPathPlannerBody_00453d2b:
        PUSH edx
    advanceAIPathPlannerBody_00453d2c:
        CALL WriteGameCarPathTangent
    advanceAIPathPlannerBody_00453d31:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453d37:
        FLD dword ptr [ebp - 0xd8]
    advanceAIPathPlannerBody_00453d3d:
        FMUL st(0), st(1)
    advanceAIPathPlannerBody_00453d3f:
        FLD dword ptr [ebp - 0xd4]
    advanceAIPathPlannerBody_00453d45:
        FLD st(0)
    advanceAIPathPlannerBody_00453d47:
        FSUBR st(0), st(2)
    advanceAIPathPlannerBody_00453d49:
        FXCH st(1)
    advanceAIPathPlannerBody_00453d4b:
        FMUL st(0), st(3)
    advanceAIPathPlannerBody_00453d4d:
        FLD dword ptr [ebp - 0xdc]
    advanceAIPathPlannerBody_00453d53:
        FLD st(0)
    advanceAIPathPlannerBody_00453d55:
        FMUL st(0), st(5)
    advanceAIPathPlannerBody_00453d57:
        FSUBP st(2), st(0)
    advanceAIPathPlannerBody_00453d59:
        FSUBRP st(3), st(0)
    advanceAIPathPlannerBody_00453d5b:
        FLD st(1)
    advanceAIPathPlannerBody_00453d5d:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453d5f:
        FLD st(1)
    advanceAIPathPlannerBody_00453d61:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453d63:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00453d65:
        FLD st(3)
    advanceAIPathPlannerBody_00453d67:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453d69:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00453d6b:
        FSQRT
    advanceAIPathPlannerBody_00453d6d:
        FCOM st(4)
    advanceAIPathPlannerBody_00453d6f:
        FNSTSW ax
    advanceAIPathPlannerBody_00453d71:
        SAHF
    advanceAIPathPlannerBody_00453d72:
        JE advanceAIPathPlannerBody_0045450f
    advanceAIPathPlannerBody_00453d78:
        FSTP st(4)
    advanceAIPathPlannerBody_00453d7a:
        FXCH st(1)
    advanceAIPathPlannerBody_00453d7c:
        FDIV st(0), st(3)
    advanceAIPathPlannerBody_00453d7e:
        FXCH st(1)
    advanceAIPathPlannerBody_00453d80:
        FDIV st(0), st(3)
    advanceAIPathPlannerBody_00453d82:
        FXCH st(3)
    advanceAIPathPlannerBody_00453d84:
        FDIVP st(2), st(0)
    advanceAIPathPlannerBody_00453d86:
        FSTP dword ptr [ebp - 0xc4]
    advanceAIPathPlannerBody_00453d8c:
        FXCH st(1)
    advanceAIPathPlannerBody_00453d8e:
        FSTP dword ptr [ebp - 0xc0]
    advanceAIPathPlannerBody_00453d94:
        FSTP dword ptr [ebp - 0xbc]
    advanceAIPathPlannerBody_00453d9a:
        MOV ecx, dword ptr [ebx + 8]
    advanceAIPathPlannerBody_00453d9d:
        MOV eax, dword ptr [ecx]
    advanceAIPathPlannerBody_00453d9f:
        CALL dword ptr [eax + 0x8c]
    advanceAIPathPlannerBody_00453da5:
        MOV ecx, eax
    advanceAIPathPlannerBody_00453da7:
        LEA eax, [ebp - 0x13c]
    advanceAIPathPlannerBody_00453dad:
        LEA edx, [ebp - 0xc4]
    advanceAIPathPlannerBody_00453db3:
        PUSH edx
    advanceAIPathPlannerBody_00453db4:
        PUSH eax
    advanceAIPathPlannerBody_00453db5:
        PUSH ecx
    advanceAIPathPlannerBody_00453db6:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453db9:
        PUSH dword ptr [ebx + 0xc]
    advanceAIPathPlannerBody_00453dbc:
        LEA ebx, [ebp - 0xb8]
    advanceAIPathPlannerBody_00453dc2:
        PUSH ebx
    advanceAIPathPlannerBody_00453dc3:
        CALL WriteAIPathIntersection
    advanceAIPathPlannerBody_00453dc8:
        MOV edx, dword ptr [ebp - 0xb8]
    advanceAIPathPlannerBody_00453dce:
        MOV eax, dword ptr [ebp - 0xb4]
    advanceAIPathPlannerBody_00453dd4:
        CMP edx, eax
    advanceAIPathPlannerBody_00453dd6:
        MOV dword ptr [ebp - 0x18], eax
    advanceAIPathPlannerBody_00453dd9:
        JLE advanceAIPathPlannerBody_00453dee
    advanceAIPathPlannerBody_00453ddb:
        INC edi
    advanceAIPathPlannerBody_00453ddc:
        CALL aiActivePlayerCount
    advanceAIPathPlannerBody_00453de1:
        CMP edi, eax
    advanceAIPathPlannerBody_00453de3:
        JL advanceAIPathPlannerBody_00453c68
    advanceAIPathPlannerBody_00453de9:
        JMP advanceAIPathPlannerBody_00453fe8
    advanceAIPathPlannerBody_00453dee:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453df4:
        CMP edx, eax
    advanceAIPathPlannerBody_00453df6:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453dfc:
        JG advanceAIPathPlannerBody_008a8cb2
    advanceAIPathPlannerBody_00453e02:
        LEA ecx, [edx + edx*4]
    advanceAIPathPlannerBody_00453e05:
        MOV ebx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453e08:
        INC edx
    advanceAIPathPlannerBody_00453e09:
        FLD dword ptr [ebx + ecx*4 + 8]
    advanceAIPathPlannerBody_00453e0d:
        FCOM st(2)
    advanceAIPathPlannerBody_00453e0f:
        FNSTSW ax
    advanceAIPathPlannerBody_00453e11:
        SAHF
    advanceAIPathPlannerBody_00453e12:
        JBE advanceAIPathPlannerBody_00453e16
    advanceAIPathPlannerBody_00453e14:
        FST st(2)
    advanceAIPathPlannerBody_00453e16:
        FSTP st(0)
    advanceAIPathPlannerBody_00453e18:
        FLD dword ptr [ebx + ecx*4 + 0x7d8]
    advanceAIPathPlannerBody_00453e1f:
        FCOM st(1)
    advanceAIPathPlannerBody_00453e21:
        FNSTSW ax
    advanceAIPathPlannerBody_00453e23:
        SAHF
    advanceAIPathPlannerBody_00453e24:
        MOV eax, dword ptr [ebp - 0x18]
    advanceAIPathPlannerBody_00453e27:
        JAE advanceAIPathPlannerBody_00453e2b
    advanceAIPathPlannerBody_00453e29:
        FST st(1)
    advanceAIPathPlannerBody_00453e2b:
        FSTP st(0)
    advanceAIPathPlannerBody_00453e2d:
        CMP edx, eax
    advanceAIPathPlannerBody_00453e2f:
        JLE advanceAIPathPlannerBody_00453e02
    advanceAIPathPlannerBody_00453e31:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453e37:
        FCOMP st(2)
    advanceAIPathPlannerBody_00453e39:
        FXCH st(1)
    advanceAIPathPlannerBody_00453e3b:
        FSTP st(0)
    advanceAIPathPlannerBody_00453e3d:
        FNSTSW ax
    advanceAIPathPlannerBody_00453e3f:
        SAHF
    advanceAIPathPlannerBody_00453e40:
        JB advanceAIPathPlannerBody_00453e53
    advanceAIPathPlannerBody_00453e42:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453e48:
        FCOMP st(1)
    advanceAIPathPlannerBody_00453e4a:
        FNSTSW ax
    advanceAIPathPlannerBody_00453e4c:
        SAHF
    advanceAIPathPlannerBody_00453e4d:
        JA advanceAIPathPlannerBody_00453e53
    advanceAIPathPlannerBody_00453e4f:
        FSTP st(0)
    advanceAIPathPlannerBody_00453e51:
        JMP advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453e53:
        FSTP st(0)
    advanceAIPathPlannerBody_00453e55:
        MOV ecx, dword ptr [esi + 8]
    advanceAIPathPlannerBody_00453e58:
        MOV edx, dword ptr [ecx]
    advanceAIPathPlannerBody_00453e5a:
        LEA eax, [ebp - 0x10c]
    advanceAIPathPlannerBody_00453e60:
        PUSH eax
    advanceAIPathPlannerBody_00453e61:
        CALL dword ptr [edx + 4]
    advanceAIPathPlannerBody_00453e64:
        MOV eax, ebx
    advanceAIPathPlannerBody_00453e66:
        MOV edx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00453e6c:
        CMP dword ptr [edx + 0x24], 0
    advanceAIPathPlannerBody_00453e70:
        JE advanceAIPathPlannerBody_00453f31
    advanceAIPathPlannerBody_00453e76:
        LEA eax, [ebp - 0x100]
    advanceAIPathPlannerBody_00453e7c:
        MOV ecx, dword ptr [esi + 0x24]
    advanceAIPathPlannerBody_00453e7f:
        PUSH dword ptr [esi + 0x2c]
    advanceAIPathPlannerBody_00453e82:
        PUSH dword ptr [esi + 0x28]
    advanceAIPathPlannerBody_00453e85:
        PUSH eax
    advanceAIPathPlannerBody_00453e86:
        CALL WriteGameCarPathTangent
    advanceAIPathPlannerBody_00453e8b:
        FLD dword ptr [ebp - 0x100]
    advanceAIPathPlannerBody_00453e91:
        FLD st(0)
    advanceAIPathPlannerBody_00453e93:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453e95:
        FLD dword ptr [ebp - 0xfc]
    advanceAIPathPlannerBody_00453e9b:
        FLD st(0)
    advanceAIPathPlannerBody_00453e9d:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453e9f:
        FLD dword ptr [ebp - 0xf8]
    advanceAIPathPlannerBody_00453ea5:
        FXCH st(1)
    advanceAIPathPlannerBody_00453ea7:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00453ea9:
        FLD st(0)
    advanceAIPathPlannerBody_00453eab:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453ead:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00453eaf:
        FXCH st(2)
    advanceAIPathPlannerBody_00453eb1:
        FSQRT
    advanceAIPathPlannerBody_00453eb3:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453eb9:
        FCOM st(1)
    advanceAIPathPlannerBody_00453ebb:
        FNSTSW ax
    advanceAIPathPlannerBody_00453ebd:
        SAHF
    advanceAIPathPlannerBody_00453ebe:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453ec1:
        JE advanceAIPathPlannerBody_004544d7
    advanceAIPathPlannerBody_00453ec7:
        FDIV st(3), st(0)
    advanceAIPathPlannerBody_00453ec9:
        FDIV st(1), st(0)
    advanceAIPathPlannerBody_00453ecb:
        FXCH st(3)
    advanceAIPathPlannerBody_00453ecd:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453ed0:
        FXCH st(2)
    advanceAIPathPlannerBody_00453ed2:
        FDIVP st(1), st(0)
    advanceAIPathPlannerBody_00453ed4:
        FLD dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453ed7:
        FMUL dword ptr [ebp - 0x10c]
    advanceAIPathPlannerBody_00453edd:
        FXCH st(2)
    advanceAIPathPlannerBody_00453edf:
        FMUL dword ptr [ebp - 0x108]
    advanceAIPathPlannerBody_00453ee5:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_00453ee7:
        FMUL dword ptr [ebp - 0x104]
    advanceAIPathPlannerBody_00453eed:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00453eef:
        FSUB dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00453ef2:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453ef5:
        MOV eax, dword ptr [esi]
    advanceAIPathPlannerBody_00453ef7:
        MOV ecx, esi
    advanceAIPathPlannerBody_00453ef9:
        CALL dword ptr [eax + 0x34]
    advanceAIPathPlannerBody_00453efc:
        ADD esp, -0x14
    advanceAIPathPlannerBody_00453eff:
        LEA eax, [ebp - 0xb8]
    advanceAIPathPlannerBody_00453f05:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453f08:
        MOV dword ptr [esp], eax
    advanceAIPathPlannerBody_00453f0b:
        FSUB dword ptr [ecx + 0xfc4]
    advanceAIPathPlannerBody_00453f11:
        FSTP dword ptr [esp + 4]
    advanceAIPathPlannerBody_00453f15:
        MOV dword ptr [esp + 8], esi
    advanceAIPathPlannerBody_00453f19:
        FLD dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453f1c:
        FSTP dword ptr [esp + 0xc]
    advanceAIPathPlannerBody_00453f20:
        FLD dword ptr [ebp - 0x20]
    advanceAIPathPlannerBody_00453f23:
        FSTP dword ptr [esp + 0x10]
    advanceAIPathPlannerBody_00453f27:
        CALL ApplyAIPathPenalty
    advanceAIPathPlannerBody_00453f2c:
        JMP advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_00453f31:
        CALL aiRoadRegistry
    advanceAIPathPlannerBody_00453f36:
        MOV ebx, eax
    advanceAIPathPlannerBody_00453f38:
        MOV edx, dword ptr [esi]
    advanceAIPathPlannerBody_00453f3a:
        MOV ecx, esi
    advanceAIPathPlannerBody_00453f3c:
        CALL dword ptr [edx + 0x34]
    advanceAIPathPlannerBody_00453f3f:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453f42:
        MOV edx, dword ptr [esi]
    advanceAIPathPlannerBody_00453f44:
        MOV ecx, esi
    advanceAIPathPlannerBody_00453f46:
        CALL dword ptr [edx + 0x30]
    advanceAIPathPlannerBody_00453f49:
        ADD esp, -0xc
    advanceAIPathPlannerBody_00453f4c:
        LEA edx, [ebp - 0x148]
    advanceAIPathPlannerBody_00453f52:
        MOV ecx, ebx
    advanceAIPathPlannerBody_00453f54:
        MOV dword ptr [esp], edx
    advanceAIPathPlannerBody_00453f57:
        FLD dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453f5a:
        FSTP dword ptr [esp + 4]
    advanceAIPathPlannerBody_00453f5e:
        MOV dword ptr [esp + 8], eax
    advanceAIPathPlannerBody_00453f62:
        CALL aiRoadTangent
    advanceAIPathPlannerBody_00453f67:
        FLD dword ptr [ebp - 0x148]
    advanceAIPathPlannerBody_00453f6d:
        FLD st(0)
    advanceAIPathPlannerBody_00453f6f:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453f71:
        FLD dword ptr [ebp - 0x144]
    advanceAIPathPlannerBody_00453f77:
        FLD st(0)
    advanceAIPathPlannerBody_00453f79:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453f7b:
        FLD dword ptr [ebp - 0x140]
    advanceAIPathPlannerBody_00453f81:
        FXCH st(1)
    advanceAIPathPlannerBody_00453f83:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00453f85:
        FLD st(0)
    advanceAIPathPlannerBody_00453f87:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00453f89:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00453f8b:
        FXCH st(2)
    advanceAIPathPlannerBody_00453f8d:
        FSQRT
    advanceAIPathPlannerBody_00453f8f:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453f95:
        FCOM st(1)
    advanceAIPathPlannerBody_00453f97:
        FNSTSW ax
    advanceAIPathPlannerBody_00453f99:
        SAHF
    advanceAIPathPlannerBody_00453f9a:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453f9d:
        JE advanceAIPathPlannerBody_00453fd2
    advanceAIPathPlannerBody_00453f9f:
        FDIV st(3), st(0)
    advanceAIPathPlannerBody_00453fa1:
        FDIV st(1), st(0)
    advanceAIPathPlannerBody_00453fa3:
        FXCH st(3)
    advanceAIPathPlannerBody_00453fa5:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453fa8:
        FXCH st(2)
    advanceAIPathPlannerBody_00453faa:
        FDIVP st(1), st(0)
    advanceAIPathPlannerBody_00453fac:
        FLD dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453faf:
        FMUL dword ptr [ebp - 0x10c]
    advanceAIPathPlannerBody_00453fb5:
        FXCH st(2)
    advanceAIPathPlannerBody_00453fb7:
        FMUL dword ptr [ebp - 0x108]
    advanceAIPathPlannerBody_00453fbd:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_00453fbf:
        FMUL dword ptr [ebp - 0x104]
    advanceAIPathPlannerBody_00453fc5:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00453fc7:
        FSUB dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00453fca:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00453fcd:
        JMP advanceAIPathPlannerBody_00453ef5
    advanceAIPathPlannerBody_00453fd2:
        FSTP st(1)
    advanceAIPathPlannerBody_00453fd4:
        FSTP st(1)
    advanceAIPathPlannerBody_00453fd6:
        FSTP st(1)
    advanceAIPathPlannerBody_00453fd8:
        FSTP st(0)
    advanceAIPathPlannerBody_00453fda:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453fe0:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00453fe6:
        JMP advanceAIPathPlannerBody_00453fac
    advanceAIPathPlannerBody_00453fe8:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00453feb:
        MOV edx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00453ff1:
        CMP dword ptr [edx + 0x24], 0
    advanceAIPathPlannerBody_00453ff5:
        JE advanceAIPathPlannerBody_0045446d
    advanceAIPathPlannerBody_00453ffb:
        MOV edx, dword ptr [defaultAllocator]
    advanceAIPathPlannerBody_00454001:
        MOV eax, 0
    advanceAIPathPlannerBody_00454006:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], eax
        POP edx
    advanceAIPathPlannerBody_0045400c:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 4], eax
        POP edx
    advanceAIPathPlannerBody_00454012:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx], eax
        POP edx
    advanceAIPathPlannerBody_00454018:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax + 12], edx
        POP eax
    advanceAIPathPlannerBody_0045401e:
    advanceAIPathPlannerBody_00454025:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00454028:
        MOV ebx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_0045402e:
        MOV ecx, dword ptr [ebx + 8]
    advanceAIPathPlannerBody_00454031:
        ADD ecx, 0x180
    advanceAIPathPlannerBody_00454037:
        MOV edx, dword ptr [ebp - 0ch]
    advanceAIPathPlannerBody_0045403d:
        PUSH 0x43480000
    advanceAIPathPlannerBody_00454042:
        CALL queryAITrafficBoxes
    advanceAIPathPlannerBody_00454047:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045404a:
        MOV ecx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00454050:
        MOV edx, dword ptr [ecx + 0x24]
    advanceAIPathPlannerBody_00454053:
        MOV dword ptr [ebp - 0x2c], edx
    advanceAIPathPlannerBody_00454056:
        XOR esi, esi
    advanceAIPathPlannerBody_00454058:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        CMP dword ptr [edx + 4], 0
        POP edx
    advanceAIPathPlannerBody_0045405f:
        JLE advanceAIPathPlannerBody_00454251
    advanceAIPathPlannerBody_00454065:
        LEA ebx, [esi + esi]
    advanceAIPathPlannerBody_00454068:
        ADD ebx, ebx
    advanceAIPathPlannerBody_0045406a:
        SUB ebx, esi
    advanceAIPathPlannerBody_0045406c:
        ADD ebx, ebx
    advanceAIPathPlannerBody_0045406e:
        ADD ebx, ebx
    advanceAIPathPlannerBody_00454070:
        LEA edi, [ebx + ebx]
    advanceAIPathPlannerBody_00454073:
        ADD edi, edi
    advanceAIPathPlannerBody_00454075:
        ADD edi, edi
    advanceAIPathPlannerBody_00454077:
        SUB edi, ebx
    advanceAIPathPlannerBody_00454079:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx + 8]
        POP edx
    advanceAIPathPlannerBody_0045407f:
        LEA ebx, [eax + edi]
    advanceAIPathPlannerBody_00454082:
        LEA edx, [eax + edi + 0x18]
    advanceAIPathPlannerBody_00454086:
        MOV dword ptr [ebp - 0x18], eax
    advanceAIPathPlannerBody_00454089:
        MOV eax, dword ptr [ebx + 0x3c]
    advanceAIPathPlannerBody_0045408c:
        LEA ecx, [ebp - 0x88]
    advanceAIPathPlannerBody_00454092:
        MOV dword ptr [ebp - 0x1c], edx
    advanceAIPathPlannerBody_00454095:
        LEA edx, [ebp - 0x94]
    advanceAIPathPlannerBody_0045409b:
        MOV dword ptr [ebp - 0x88], eax
    advanceAIPathPlannerBody_004540a1:
        MOV eax, dword ptr [ebx + 0x40]
    advanceAIPathPlannerBody_004540a4:
        MOV dword ptr [ebp - 0x84], eax
    advanceAIPathPlannerBody_004540aa:
        MOV eax, dword ptr [ebx + 0x44]
    advanceAIPathPlannerBody_004540ad:
        MOV dword ptr [ebp - 0x80], eax
    advanceAIPathPlannerBody_004540b0:
        LEA eax, [ebp - 0x68]
    advanceAIPathPlannerBody_004540b3:
        PUSH eax
    advanceAIPathPlannerBody_004540b4:
        PUSH edx
    advanceAIPathPlannerBody_004540b5:
        PUSH ecx
    advanceAIPathPlannerBody_004540b6:
        MOV ecx, dword ptr [ebp - 0x2c]
    advanceAIPathPlannerBody_004540b9:
        CALL FindGameCarPathParameter
    advanceAIPathPlannerBody_004540be:
        LEA edx, [ebp - 0x74]
    advanceAIPathPlannerBody_004540c1:
        MOV ecx, dword ptr [ebp - 0x2c]
    advanceAIPathPlannerBody_004540c4:
        PUSH dword ptr [ebp - 0x68]
    advanceAIPathPlannerBody_004540c7:
        PUSH eax
    advanceAIPathPlannerBody_004540c8:
        PUSH edx
    advanceAIPathPlannerBody_004540c9:
        CALL WriteGameCarPathTangent
    advanceAIPathPlannerBody_004540ce:
        FLD dword ptr [ebp - 0x94]
    advanceAIPathPlannerBody_004540d4:
        MOV edx, dword ptr [ebp - 0x18]
    advanceAIPathPlannerBody_004540d7:
        FSUB dword ptr [edi + edx + 0x3c]
    advanceAIPathPlannerBody_004540db:
        FLD st(0)
    advanceAIPathPlannerBody_004540dd:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004540df:
        FLD dword ptr [ebp - 0x90]
    advanceAIPathPlannerBody_004540e5:
        FSUB dword ptr [edi + edx + 0x40]
    advanceAIPathPlannerBody_004540e9:
        FLD dword ptr [ebp - 0x8c]
    advanceAIPathPlannerBody_004540ef:
        FXCH st(1)
    advanceAIPathPlannerBody_004540f1:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004540f3:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_004540f5:
        FSUB dword ptr [edi + edx + 0x44]
    advanceAIPathPlannerBody_004540f9:
        FLD st(0)
    advanceAIPathPlannerBody_004540fb:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004540fd:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_004540ff:
        FXCH st(1)
    advanceAIPathPlannerBody_00454101:
        FSQRT
    advanceAIPathPlannerBody_00454103:
        FLD dword ptr [ebp - 0x6c]
    advanceAIPathPlannerBody_00454106:
        FLD st(0)
    advanceAIPathPlannerBody_00454108:
        FCHS
    advanceAIPathPlannerBody_0045410a:
        FLD dword ptr [ebp - 0x74]
    advanceAIPathPlannerBody_0045410d:
        FXCH st(1)
    advanceAIPathPlannerBody_0045410f:
        FMULP st(5), st(0)
    advanceAIPathPlannerBody_00454111:
        FMUL st(3), st(0)
    advanceAIPathPlannerBody_00454113:
        FXCH st(3)
    advanceAIPathPlannerBody_00454115:
        FADDP st(4), st(0)
    advanceAIPathPlannerBody_00454117:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_0045411d:
        FXCH st(4)
    advanceAIPathPlannerBody_0045411f:
        FCOMP st(4)
    advanceAIPathPlannerBody_00454121:
        FNSTSW ax
    advanceAIPathPlannerBody_00454123:
        SAHF
    advanceAIPathPlannerBody_00454124:
        JBE advanceAIPathPlannerBody_0045412c
    advanceAIPathPlannerBody_00454126:
        FXCH st(1)
    advanceAIPathPlannerBody_00454128:
        FCHS
    advanceAIPathPlannerBody_0045412a:
        FXCH st(1)
    advanceAIPathPlannerBody_0045412c:
        FLD dword ptr [ebp - 0x70]
    advanceAIPathPlannerBody_0045412f:
        FMUL st(0), st(4)
    advanceAIPathPlannerBody_00454131:
        FLD st(1)
    advanceAIPathPlannerBody_00454133:
        FSUBR st(0), st(1)
    advanceAIPathPlannerBody_00454135:
        FXCH st(2)
    advanceAIPathPlannerBody_00454137:
        FMUL st(0), st(5)
    advanceAIPathPlannerBody_00454139:
        FLD st(4)
    advanceAIPathPlannerBody_0045413b:
        FMUL st(0), st(6)
    advanceAIPathPlannerBody_0045413d:
        FSUBP st(1), st(0)
    advanceAIPathPlannerBody_0045413f:
        FXCH st(1)
    advanceAIPathPlannerBody_00454141:
        FSUBP st(4), st(0)
    advanceAIPathPlannerBody_00454143:
        FLD st(1)
    advanceAIPathPlannerBody_00454145:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00454147:
        FLD st(1)
    advanceAIPathPlannerBody_00454149:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_0045414b:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_0045414d:
        FLD st(4)
    advanceAIPathPlannerBody_0045414f:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_00454151:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00454153:
        FSQRT
    advanceAIPathPlannerBody_00454155:
        FCOM st(5)
    advanceAIPathPlannerBody_00454157:
        FXCH st(5)
    advanceAIPathPlannerBody_00454159:
        FSTP st(0)
    advanceAIPathPlannerBody_0045415b:
        FNSTSW ax
    advanceAIPathPlannerBody_0045415d:
        SAHF
    advanceAIPathPlannerBody_0045415e:
        JE advanceAIPathPlannerBody_004544b2
    advanceAIPathPlannerBody_00454164:
        FXCH st(1)
    advanceAIPathPlannerBody_00454166:
        FDIV st(0), st(4)
    advanceAIPathPlannerBody_00454168:
        FXCH st(1)
    advanceAIPathPlannerBody_0045416a:
        FDIV st(0), st(4)
    advanceAIPathPlannerBody_0045416c:
        FXCH st(4)
    advanceAIPathPlannerBody_0045416e:
        FDIVP st(3), st(0)
    advanceAIPathPlannerBody_00454170:
        FSTP dword ptr [ebp - 0xa0]
    advanceAIPathPlannerBody_00454176:
        FXCH st(2)
    advanceAIPathPlannerBody_00454178:
        FSTP dword ptr [ebp - 0x9c]
    advanceAIPathPlannerBody_0045417e:
        FSTP dword ptr [ebp - 0x98]
    advanceAIPathPlannerBody_00454184:
        ADD esp, -0x14
    advanceAIPathPlannerBody_00454187:
        LEA eax, [ebp - 0x7c]
    advanceAIPathPlannerBody_0045418a:
        MOV edx, dword ptr [ebp - 0x1c]
    advanceAIPathPlannerBody_0045418d:
        MOV dword ptr [esp], eax
    advanceAIPathPlannerBody_00454190:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00454193:
        FSTP dword ptr [esp + 4]
    advanceAIPathPlannerBody_00454197:
        MOV dword ptr [esp + 8], ebx
    advanceAIPathPlannerBody_0045419b:
        MOV dword ptr [esp + 0xc], edx
    advanceAIPathPlannerBody_0045419f:
        LEA ebx, [ebp - 0xa0]
    advanceAIPathPlannerBody_004541a5:
        MOV dword ptr [esp + 0x10], ebx
    advanceAIPathPlannerBody_004541a9:
        CALL WriteAIPathIntersection
    advanceAIPathPlannerBody_004541ae:
        MOV eax, dword ptr [ebp - 0x7c]
    advanceAIPathPlannerBody_004541b1:
        CMP eax, dword ptr [ebp - 0x78]
    advanceAIPathPlannerBody_004541b4:
        JG advanceAIPathPlannerBody_0045423b
    advanceAIPathPlannerBody_004541ba:
        FLD dword ptr [ebp - 0x6c]
    advanceAIPathPlannerBody_004541bd:
        FLD st(0)
    advanceAIPathPlannerBody_004541bf:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004541c1:
        FLD dword ptr [ebp - 0x74]
    advanceAIPathPlannerBody_004541c4:
        FLD st(0)
    advanceAIPathPlannerBody_004541c6:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004541c8:
        FLD dword ptr [ebp - 0x70]
    advanceAIPathPlannerBody_004541cb:
        FLD st(0)
    advanceAIPathPlannerBody_004541cd:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004541cf:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_004541d1:
        FXCH st(3)
    advanceAIPathPlannerBody_004541d3:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_004541d5:
        FSQRT
    advanceAIPathPlannerBody_004541d7:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004541dd:
        FCOM st(1)
    advanceAIPathPlannerBody_004541df:
        FNSTSW ax
    advanceAIPathPlannerBody_004541e1:
        SAHF
    advanceAIPathPlannerBody_004541e2:
        JE advanceAIPathPlannerBody_00454497
    advanceAIPathPlannerBody_004541e8:
        FSTP st(0)
    advanceAIPathPlannerBody_004541ea:
        FDIV st(1), st(0)
    advanceAIPathPlannerBody_004541ec:
        FDIV st(2), st(0)
    advanceAIPathPlannerBody_004541ee:
        FDIVP st(3), st(0)
    advanceAIPathPlannerBody_004541f0:
        MOV eax, dword ptr [ebp - 0x18]
    advanceAIPathPlannerBody_004541f3:
        ADD esp, -0x14
    advanceAIPathPlannerBody_004541f6:
        LEA edx, [ebp - 0x7c]
    advanceAIPathPlannerBody_004541f9:
        FMUL dword ptr [edi + eax + 0x48]
    advanceAIPathPlannerBody_004541fd:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00454200:
        FXCH st(1)
    advanceAIPathPlannerBody_00454202:
        FMUL dword ptr [edi + eax + 0x4c]
    advanceAIPathPlannerBody_00454206:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00454208:
        FXCH st(1)
    advanceAIPathPlannerBody_0045420a:
        FMUL dword ptr [edi + eax + 0x50]
    advanceAIPathPlannerBody_0045420e:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00454210:
        FSUB dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00454213:
        MOV dword ptr [esp], edx
    advanceAIPathPlannerBody_00454216:
        FLD dword ptr [ebp - 0x68]
    advanceAIPathPlannerBody_00454219:
        FSUB dword ptr [ecx + 0xfc4]
    advanceAIPathPlannerBody_0045421f:
        FSTP dword ptr [esp + 4]
    advanceAIPathPlannerBody_00454223:
        MOV dword ptr [esp + 8], 0
    advanceAIPathPlannerBody_0045422b:
        FSTP dword ptr [esp + 0xc]
    advanceAIPathPlannerBody_0045422f:
        FLD dword ptr [ebp - 0x20]
    advanceAIPathPlannerBody_00454232:
        FSTP dword ptr [esp + 0x10]
    advanceAIPathPlannerBody_00454236:
        CALL ApplyAIPathPenalty
    advanceAIPathPlannerBody_0045423b:
        INC esi
    advanceAIPathPlannerBody_0045423c:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        CMP esi, dword ptr [edx + 4]
        POP edx
    advanceAIPathPlannerBody_00454242:
        JL advanceAIPathPlannerBody_00454065
    advanceAIPathPlannerBody_00454248:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045424b:
        MOV ecx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00454251:
        MOV eax, dword ptr [ecx + 0x28]
    advanceAIPathPlannerBody_00454254:
        TEST eax, eax
    advanceAIPathPlannerBody_00454256:
        MOV dword ptr [ebp - 0x24], eax
    advanceAIPathPlannerBody_00454259:
        JL advanceAIPathPlannerBody_00454450
    advanceAIPathPlannerBody_0045425f:
        MOV edx, dword ptr [ecx + 0x24]
    advanceAIPathPlannerBody_00454262:
        CMP eax, dword ptr [edx + 4]
    advanceAIPathPlannerBody_00454265:
        JGE advanceAIPathPlannerBody_00454450
    advanceAIPathPlannerBody_0045426b:
        MOV ecx, dword ptr [edx + 0x18]
    advanceAIPathPlannerBody_0045426e:
        MOV edx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00454271:
        MOV ebx, eax
    advanceAIPathPlannerBody_00454273:
        FILD dword ptr [edx]
    advanceAIPathPlannerBody_00454275:
        FADD dword ptr [edx + 0xfc4]
    advanceAIPathPlannerBody_0045427b:
        FCOMP dword ptr [ecx + ebx*4]
    advanceAIPathPlannerBody_0045427e:
        FNSTSW ax
    advanceAIPathPlannerBody_00454280:
        SAHF
    advanceAIPathPlannerBody_00454281:
        JBE advanceAIPathPlannerBody_00454450
    advanceAIPathPlannerBody_00454287:
        MOV eax, ebx
    advanceAIPathPlannerBody_00454289:
        LEA edx, [eax + eax]
    advanceAIPathPlannerBody_0045428c:
        ADD edx, edx
    advanceAIPathPlannerBody_0045428e:
        MOV dword ptr [ebp - 0x2c], edx
    advanceAIPathPlannerBody_00454291:
        CALL CurrentGameCarPlayerPaths
    advanceAIPathPlannerBody_00454296:
        MOV dword ptr [ebp - 0x18], eax
    advanceAIPathPlannerBody_00454299:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045429c:
        MOV edx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_004542a2:
        MOV ebx, dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_004542a5:
        MOV edi, dword ptr [ebx + 8]
    advanceAIPathPlannerBody_004542a8:
        MOV esi, dword ptr [ebp - 0x2c]
    advanceAIPathPlannerBody_004542ab:
        MOV ecx, dword ptr [esi + edi]
    advanceAIPathPlannerBody_004542ae:
        MOV eax, dword ptr [ecx]
    advanceAIPathPlannerBody_004542b0:
        CALL dword ptr [eax + 0x24]
    advanceAIPathPlannerBody_004542b3:
        MOV dword ptr [ebp - 0x1c], eax
    advanceAIPathPlannerBody_004542b6:
        TEST eax, eax
    advanceAIPathPlannerBody_004542b8:
        JL advanceAIPathPlannerBody_00454414
    advanceAIPathPlannerBody_004542be:
        XOR esi, esi
    advanceAIPathPlannerBody_004542c0:
        MOV eax, dword ptr [ebp - 0x18]
    advanceAIPathPlannerBody_004542c3:
        MOV eax, dword ptr [eax + 0x50]
    advanceAIPathPlannerBody_004542c6:
        MOV edx, dword ptr [ebp - 0x1c]
    advanceAIPathPlannerBody_004542c9:
        ADD edx, edx
    advanceAIPathPlannerBody_004542cb:
        ADD edx, edx
    advanceAIPathPlannerBody_004542cd:
        ADD edx, edx
    advanceAIPathPlannerBody_004542cf:
        ADD edx, edx
    advanceAIPathPlannerBody_004542d1:
        ADD eax, edx
    advanceAIPathPlannerBody_004542d3:
        MOV dword ptr [ebp - 0x1c], edx
    advanceAIPathPlannerBody_004542d6:
        CMP dword ptr [eax + 4], 0
    advanceAIPathPlannerBody_004542da:
        JLE advanceAIPathPlannerBody_00454414
    advanceAIPathPlannerBody_004542e0:
        LEA edx, [esi + esi]
    advanceAIPathPlannerBody_004542e3:
        ADD edx, edx
    advanceAIPathPlannerBody_004542e5:
        LEA ebx, [edx + edx]
    advanceAIPathPlannerBody_004542e8:
        ADD ebx, ebx
    advanceAIPathPlannerBody_004542ea:
        ADD ebx, ebx
    advanceAIPathPlannerBody_004542ec:
        SUB ebx, edx
    advanceAIPathPlannerBody_004542ee:
        MOV edx, dword ptr [eax + 8]
    advanceAIPathPlannerBody_004542f1:
        FLD dword ptr [ebx + edx + 0x14]
    advanceAIPathPlannerBody_004542f5:
        FLD dword ptr [ebx + edx + 0xc]
    advanceAIPathPlannerBody_004542f9:
        FLD dword ptr [aiplannerLiteral_008fa300]
    advanceAIPathPlannerBody_004542ff:
        FLD dword ptr [aiplannerLiteral_008fa2a0]
    advanceAIPathPlannerBody_00454305:
        FADD st(0), st(3)
    advanceAIPathPlannerBody_00454307:
        FSUB st(0), st(2)
    advanceAIPathPlannerBody_00454309:
        FDIV st(0), st(1)
    advanceAIPathPlannerBody_0045430b:
        FNSTCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_0045430e:
        MOVZX eax, word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454312:
        AND eax, 0xfffff3ff
    advanceAIPathPlannerBody_00454317:
        OR eax, 0x400
    advanceAIPathPlannerBody_0045431c:
        MOV dword ptr [ebp - 0x54], eax
    advanceAIPathPlannerBody_0045431f:
        FLDCW word ptr [ebp - 0x54]
    advanceAIPathPlannerBody_00454322:
        FRNDINT
    advanceAIPathPlannerBody_00454324:
        FLDCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454327:
        FLD dword ptr [aiplannerLiteral_008fa2a4]
    advanceAIPathPlannerBody_0045432d:
        FADDP st(4), st(0)
    advanceAIPathPlannerBody_0045432f:
        FXCH st(2)
    advanceAIPathPlannerBody_00454331:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_00454333:
        FDIVP st(2), st(0)
    advanceAIPathPlannerBody_00454335:
        FXCH st(1)
    advanceAIPathPlannerBody_00454337:
        FCHS
    advanceAIPathPlannerBody_00454339:
        FNSTCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_0045433c:
        MOVZX eax, word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454340:
        AND eax, 0xfffff3ff
    advanceAIPathPlannerBody_00454345:
        OR eax, 0x400
    advanceAIPathPlannerBody_0045434a:
        MOV dword ptr [ebp - 0x54], eax
    advanceAIPathPlannerBody_0045434d:
        FLDCW word ptr [ebp - 0x54]
    advanceAIPathPlannerBody_00454350:
        FRNDINT
    advanceAIPathPlannerBody_00454352:
        FLDCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454355:
        FCHS
    advanceAIPathPlannerBody_00454357:
        FLD dword ptr [aiplannerLiteral_008fa2a8]
    advanceAIPathPlannerBody_0045435d:
        FADD st(2), st(0)
    advanceAIPathPlannerBody_0045435f:
        FXCH st(2)
    advanceAIPathPlannerBody_00454361:
        FNSTCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454364:
        MOVZX eax, word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454368:
        OR eax, 0xc00
    advanceAIPathPlannerBody_0045436d:
        MOV dword ptr [ebp - 0x54], eax
    advanceAIPathPlannerBody_00454370:
        FLDCW word ptr [ebp - 0x54]
    advanceAIPathPlannerBody_00454373:
        FISTP dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_00454376:
        FLDCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454379:
        MOV ecx, dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_0045437c:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_0045437e:
        FNSTCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454381:
        MOVZX eax, word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454385:
        OR eax, 0xc00
    advanceAIPathPlannerBody_0045438a:
        MOV dword ptr [ebp - 0x54], eax
    advanceAIPathPlannerBody_0045438d:
        FLDCW word ptr [ebp - 0x54]
    advanceAIPathPlannerBody_00454390:
        FISTP dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_00454393:
        FLDCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454396:
        MOV eax, dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_00454399:
        TEST ecx, ecx
    advanceAIPathPlannerBody_0045439b:
        MOV dword ptr [ebp - 0x64], ecx
    advanceAIPathPlannerBody_0045439e:
        MOV dword ptr [ebp - 0x60], eax
    advanceAIPathPlannerBody_004543a1:
        JL advanceAIPathPlannerBody_00454489
    advanceAIPathPlannerBody_004543a7:
        MOV eax, dword ptr [ebp - 0x60]
    advanceAIPathPlannerBody_004543aa:
        CMP eax, 0x64
    advanceAIPathPlannerBody_004543ad:
        JL advanceAIPathPlannerBody_004543bb
    advanceAIPathPlannerBody_004543af:
        MOV eax, 0x63
    advanceAIPathPlannerBody_004543b4:
        MOV dword ptr [ebp - 0x60], 0x63
    advanceAIPathPlannerBody_004543bb:
        CMP ecx, eax
    advanceAIPathPlannerBody_004543bd:
        JGE advanceAIPathPlannerBody_00454401
    advanceAIPathPlannerBody_004543bf:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_004543c2:
        MOV edi, dword ptr [ecx + 0xfbc]
    advanceAIPathPlannerBody_004543c8:
        MOV eax, dword ptr [edi + 0x24]
    advanceAIPathPlannerBody_004543cb:
        MOV eax, dword ptr [eax + 0x18]
    advanceAIPathPlannerBody_004543ce:
        ADD esp, -0x14
    advanceAIPathPlannerBody_004543d1:
        LEA edi, [ebp - 0x64]
    advanceAIPathPlannerBody_004543d4:
        MOV dword ptr [esp], edi
    advanceAIPathPlannerBody_004543d7:
        FLD dword ptr [ebx + edx + 0x18]
    advanceAIPathPlannerBody_004543db:
        FSUB dword ptr [ecx + 0xfc4]
    advanceAIPathPlannerBody_004543e1:
        MOV edx, dword ptr [ebp - 0x2c]
    advanceAIPathPlannerBody_004543e4:
        XOR ebx, ebx
    advanceAIPathPlannerBody_004543e6:
        FADD dword ptr [edx + eax]
    advanceAIPathPlannerBody_004543e9:
        FSTP dword ptr [esp + 4]
    advanceAIPathPlannerBody_004543ed:
        MOV dword ptr [esp + 8], ebx
    advanceAIPathPlannerBody_004543f1:
        MOV dword ptr [esp + 0xc], ebx
    advanceAIPathPlannerBody_004543f5:
        FLD dword ptr [ebp - 0x20]
    advanceAIPathPlannerBody_004543f8:
        FSTP dword ptr [esp + 0x10]
    advanceAIPathPlannerBody_004543fc:
        CALL ApplyAIPathPenalty
    advanceAIPathPlannerBody_00454401:
        INC esi
    advanceAIPathPlannerBody_00454402:
        MOV eax, dword ptr [ebp - 0x18]
    advanceAIPathPlannerBody_00454405:
        MOV eax, dword ptr [eax + 0x50]
    advanceAIPathPlannerBody_00454408:
        ADD eax, dword ptr [ebp - 0x1c]
    advanceAIPathPlannerBody_0045440b:
        CMP esi, dword ptr [eax + 4]
    advanceAIPathPlannerBody_0045440e:
        JL advanceAIPathPlannerBody_004542e0
    advanceAIPathPlannerBody_00454414:
        MOV ecx, dword ptr [ebp - 0x24]
    advanceAIPathPlannerBody_00454417:
        INC ecx
    advanceAIPathPlannerBody_00454418:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045441b:
        MOV dword ptr [ebp - 0x24], ecx
    advanceAIPathPlannerBody_0045441e:
        MOV edx, dword ptr [eax + 0xfbc]
    advanceAIPathPlannerBody_00454424:
        MOV eax, dword ptr [edx + 0x24]
    advanceAIPathPlannerBody_00454427:
        CMP ecx, dword ptr [eax + 4]
    advanceAIPathPlannerBody_0045442a:
        JGE advanceAIPathPlannerBody_00454450
    advanceAIPathPlannerBody_0045442c:
        MOV ebx, dword ptr [eax + 0x18]
    advanceAIPathPlannerBody_0045442f:
        MOV edx, ecx
    advanceAIPathPlannerBody_00454431:
        LEA esi, [edx + edx]
    advanceAIPathPlannerBody_00454434:
        ADD esi, esi
    advanceAIPathPlannerBody_00454436:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00454439:
        MOV dword ptr [ebp - 0x2c], esi
    advanceAIPathPlannerBody_0045443c:
        FILD dword ptr [ecx]
    advanceAIPathPlannerBody_0045443e:
        FADD dword ptr [ecx + 0xfc4]
    advanceAIPathPlannerBody_00454444:
        FCOMP dword ptr [ebx + esi]
    advanceAIPathPlannerBody_00454447:
        FNSTSW ax
    advanceAIPathPlannerBody_00454449:
        SAHF
    advanceAIPathPlannerBody_0045444a:
        JA advanceAIPathPlannerBody_00454291
    advanceAIPathPlannerBody_00454450:
    advanceAIPathPlannerBody_00454457:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx + 8]
        POP edx
    advanceAIPathPlannerBody_0045445d:
        TEST eax, eax
    advanceAIPathPlannerBody_0045445f:
        JE advanceAIPathPlannerBody_0045446d
    advanceAIPathPlannerBody_00454461:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 12]
        POP edx
    advanceAIPathPlannerBody_00454467:
        MOV edx, dword ptr [ecx]
    advanceAIPathPlannerBody_00454469:
        PUSH eax
    advanceAIPathPlannerBody_0045446a:
        ADD ESP, 4
        MOV ECX, dword ptr [ebp - 0ch]
        CALL releaseAITrafficBoxes
    advanceAIPathPlannerBody_0045446d:
        MOV eax, 1
    advanceAIPathPlannerBody_00454472:
        MOV edi, dword ptr [ebp - 0x3c]
    advanceAIPathPlannerBody_00454475:
        MOV esi, dword ptr [ebp - 0x38]
    advanceAIPathPlannerBody_00454478:
        MOV ebx, dword ptr [ebp - 0x34]
    advanceAIPathPlannerBody_0045447b:
    advanceAIPathPlannerBody_0045447e:
    advanceAIPathPlannerBody_00454485:
        MOV esp, ebp
    advanceAIPathPlannerBody_00454487:
        POP ebp
    advanceAIPathPlannerBody_00454488:
        RET
    advanceAIPathPlannerBody_00454489:
        XOR ecx, ecx
    advanceAIPathPlannerBody_0045448b:
        MOV dword ptr [ebp - 0x64], 0
    advanceAIPathPlannerBody_00454492:
        JMP advanceAIPathPlannerBody_004543a7
    advanceAIPathPlannerBody_00454497:
        FSTP st(2)
    advanceAIPathPlannerBody_00454499:
        FSTP st(0)
    advanceAIPathPlannerBody_0045449b:
        FSTP st(1)
    advanceAIPathPlannerBody_0045449d:
        FSTP st(1)
    advanceAIPathPlannerBody_0045449f:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004544a5:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004544ab:
        FXCH st(2)
    advanceAIPathPlannerBody_004544ad:
        JMP advanceAIPathPlannerBody_004541f0
    advanceAIPathPlannerBody_004544b2:
        FSTP st(1)
    advanceAIPathPlannerBody_004544b4:
        FSTP st(0)
    advanceAIPathPlannerBody_004544b6:
        FSTP st(1)
    advanceAIPathPlannerBody_004544b8:
        FSTP st(1)
    advanceAIPathPlannerBody_004544ba:
        XOR eax, eax
    advanceAIPathPlannerBody_004544bc:
        XOR edx, edx
    advanceAIPathPlannerBody_004544be:
        XOR ecx, ecx
    advanceAIPathPlannerBody_004544c0:
        MOV dword ptr [ebp - 0xa0], eax
    advanceAIPathPlannerBody_004544c6:
        MOV dword ptr [ebp - 0x9c], edx
    advanceAIPathPlannerBody_004544cc:
        MOV dword ptr [ebp - 0x98], ecx
    advanceAIPathPlannerBody_004544d2:
        JMP advanceAIPathPlannerBody_00454184
    advanceAIPathPlannerBody_004544d7:
        FSTP st(1)
    advanceAIPathPlannerBody_004544d9:
        FSTP st(1)
    advanceAIPathPlannerBody_004544db:
        FSTP st(1)
    advanceAIPathPlannerBody_004544dd:
        FSTP st(0)
    advanceAIPathPlannerBody_004544df:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004544e5:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004544eb:
        JMP advanceAIPathPlannerBody_00453ed4
    advanceAIPathPlannerBody_004544f0:
        MOV ecx, dword ptr [ebx + 0x94]
    advanceAIPathPlannerBody_004544f6:
        MOV edx, dword ptr [ecx]
    advanceAIPathPlannerBody_004544f8:
        CALL dword ptr [edx + 0x30]
    advanceAIPathPlannerBody_004544fb:
        MOV edx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_004544fe:
        CMP eax, dword ptr [edx + 0xfc8]
    advanceAIPathPlannerBody_00454504:
        JNE advanceAIPathPlannerBody_00453ddb
    advanceAIPathPlannerBody_0045450a:
        JMP advanceAIPathPlannerBody_00453cf7
    advanceAIPathPlannerBody_0045450f:
        FSTP st(3)
    advanceAIPathPlannerBody_00454511:
        FSTP st(1)
    advanceAIPathPlannerBody_00454513:
        FSTP st(0)
    advanceAIPathPlannerBody_00454515:
        FSTP st(0)
    advanceAIPathPlannerBody_00454517:
        FST dword ptr [ebp - 0xbc]
    advanceAIPathPlannerBody_0045451d:
        FST dword ptr [ebp - 0xc0]
    advanceAIPathPlannerBody_00454523:
        FSTP dword ptr [ebp - 0xc4]
    advanceAIPathPlannerBody_00454529:
        JMP advanceAIPathPlannerBody_00453d9a
    advanceAIPathPlannerBody_0045452e:
        CALL aiRoadRegistry
    advanceAIPathPlannerBody_00454533:
        MOV dword ptr [ebp - 0x2c], eax
    advanceAIPathPlannerBody_00454536:
        MOV eax, dword ptr [ebx]
    advanceAIPathPlannerBody_00454538:
        MOV ecx, ebx
    advanceAIPathPlannerBody_0045453a:
        CALL dword ptr [eax + 0x34]
    advanceAIPathPlannerBody_0045453d:
        FSTP dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00454540:
        MOV eax, dword ptr [ebx]
    advanceAIPathPlannerBody_00454542:
        MOV ecx, ebx
    advanceAIPathPlannerBody_00454544:
        CALL dword ptr [eax + 0x30]
    advanceAIPathPlannerBody_00454547:
        ADD esp, -0xc
    advanceAIPathPlannerBody_0045454a:
        LEA edx, [ebp - 0xf4]
    advanceAIPathPlannerBody_00454550:
        MOV ecx, dword ptr [ebp - 0x2c]
    advanceAIPathPlannerBody_00454553:
        MOV dword ptr [esp], edx
    advanceAIPathPlannerBody_00454556:
        FLD dword ptr [ebp - 0x30]
    advanceAIPathPlannerBody_00454559:
        FSTP dword ptr [esp + 4]
    advanceAIPathPlannerBody_0045455d:
        MOV dword ptr [esp + 8], eax
    advanceAIPathPlannerBody_00454561:
        CALL aiRoadTangent
    advanceAIPathPlannerBody_00454566:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_0045456c:
        FLD dword ptr [ebp - 0xf0]
    advanceAIPathPlannerBody_00454572:
        FMUL st(0), st(1)
    advanceAIPathPlannerBody_00454574:
        FLD dword ptr [ebp - 0xec]
    advanceAIPathPlannerBody_0045457a:
        FLD st(0)
    advanceAIPathPlannerBody_0045457c:
        FSUBR st(0), st(2)
    advanceAIPathPlannerBody_0045457e:
        FXCH st(1)
    advanceAIPathPlannerBody_00454580:
        FMUL st(0), st(3)
    advanceAIPathPlannerBody_00454582:
        FLD dword ptr [ebp - 0xf4]
    advanceAIPathPlannerBody_00454588:
        FLD st(0)
    advanceAIPathPlannerBody_0045458a:
        FMUL st(0), st(5)
    advanceAIPathPlannerBody_0045458c:
        FSUBP st(2), st(0)
    advanceAIPathPlannerBody_0045458e:
        FSUBRP st(3), st(0)
    advanceAIPathPlannerBody_00454590:
        JMP advanceAIPathPlannerBody_00453d5b
    advanceAIPathPlannerBody_00454595:
        FSTP st(1)
    advanceAIPathPlannerBody_00454597:
        FSTP st(1)
    advanceAIPathPlannerBody_00454599:
        FSTP st(1)
    advanceAIPathPlannerBody_0045459b:
        FSTP st(0)
    advanceAIPathPlannerBody_0045459d:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004545a3:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004545a9:
        JMP advanceAIPathPlannerBody_00453c29
    advanceAIPathPlannerBody_004545ae:
        CALL aiRoadRegistry
    advanceAIPathPlannerBody_004545b3:
        LEA ebx, [ebp - 0xe8]
    advanceAIPathPlannerBody_004545b9:
        MOV edx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_004545bc:
        MOV ecx, eax
    advanceAIPathPlannerBody_004545be:
        PUSH dword ptr [edx + 0xfc8]
    advanceAIPathPlannerBody_004545c4:
        PUSH dword ptr [edx + 0xfc4]
    advanceAIPathPlannerBody_004545ca:
        PUSH ebx
    advanceAIPathPlannerBody_004545cb:
        CALL aiRoadTangent
    advanceAIPathPlannerBody_004545d0:
        FLD dword ptr [ebp - 0xe8]
    advanceAIPathPlannerBody_004545d6:
        FLD st(0)
    advanceAIPathPlannerBody_004545d8:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004545da:
        FLD dword ptr [ebp - 0xe4]
    advanceAIPathPlannerBody_004545e0:
        FLD st(0)
    advanceAIPathPlannerBody_004545e2:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004545e4:
        FLD dword ptr [ebp - 0xe0]
    advanceAIPathPlannerBody_004545ea:
        FXCH st(1)
    advanceAIPathPlannerBody_004545ec:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_004545ee:
        FLD st(0)
    advanceAIPathPlannerBody_004545f0:
        FMUL st(0), st(0)
    advanceAIPathPlannerBody_004545f2:
        FADDP st(3), st(0)
    advanceAIPathPlannerBody_004545f4:
        FXCH st(2)
    advanceAIPathPlannerBody_004545f6:
        FSQRT
    advanceAIPathPlannerBody_004545f8:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004545fe:
        FCOM st(1)
    advanceAIPathPlannerBody_00454600:
        FNSTSW ax
    advanceAIPathPlannerBody_00454602:
        SAHF
    advanceAIPathPlannerBody_00454603:
        FSTP dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00454606:
        JE advanceAIPathPlannerBody_00454653
    advanceAIPathPlannerBody_00454608:
        FDIV st(3), st(0)
    advanceAIPathPlannerBody_0045460a:
        FDIV st(1), st(0)
    advanceAIPathPlannerBody_0045460c:
        FXCH st(3)
    advanceAIPathPlannerBody_0045460e:
        FSTP dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00454611:
        FXCH st(2)
    advanceAIPathPlannerBody_00454613:
        FDIVP st(1), st(0)
    advanceAIPathPlannerBody_00454615:
        FLD dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00454618:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045461b:
        FMUL dword ptr [eax + 0xfa8]
    advanceAIPathPlannerBody_00454621:
        FXCH st(2)
    advanceAIPathPlannerBody_00454623:
        FMUL dword ptr [eax + 0xfac]
    advanceAIPathPlannerBody_00454629:
        FADDP st(2), st(0)
    advanceAIPathPlannerBody_0045462b:
        FMUL dword ptr [eax + 0xfb0]
    advanceAIPathPlannerBody_00454631:
        FADDP st(1), st(0)
    advanceAIPathPlannerBody_00454633:
        FSTP dword ptr [ebp - 0x28]
    advanceAIPathPlannerBody_00454636:
        CALL aiRoadRegistry
    advanceAIPathPlannerBody_0045463b:
        MOV edx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045463e:
        MOV ecx, eax
    advanceAIPathPlannerBody_00454640:
        PUSH dword ptr [edx + 0xfc8]
    advanceAIPathPlannerBody_00454646:
        CALL aiTrackLength
    advanceAIPathPlannerBody_0045464b:
        FSTP dword ptr [ebp - 0x20]
    advanceAIPathPlannerBody_0045464e:
        JMP advanceAIPathPlannerBody_00453c59
    advanceAIPathPlannerBody_00454653:
        FSTP st(1)
    advanceAIPathPlannerBody_00454655:
        FSTP st(1)
    advanceAIPathPlannerBody_00454657:
        FSTP st(1)
    advanceAIPathPlannerBody_00454659:
        FSTP st(0)
    advanceAIPathPlannerBody_0045465b:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00454661:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00454667:
        JMP advanceAIPathPlannerBody_00454615
    advanceAIPathPlannerBody_00454669:
        FSTP st(0)
    advanceAIPathPlannerBody_0045466b:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_0045466e:
        FLD dword ptr [ecx + 0xfc4]
    advanceAIPathPlannerBody_00454674:
        FNSTCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_00454677:
        MOVZX eax, word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_0045467b:
        OR eax, 0xc00
    advanceAIPathPlannerBody_00454680:
        MOV dword ptr [ebp - 0x54], eax
    advanceAIPathPlannerBody_00454683:
        FLDCW word ptr [ebp - 0x54]
    advanceAIPathPlannerBody_00454686:
        FISTP dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_00454689:
        FLDCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_0045468c:
        MOV eax, dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_0045468f:
        PUSH dword ptr [ecx + 4]
    advanceAIPathPlannerBody_00454692:
        PUSH dword ptr [ecx + 0xfc8]
    advanceAIPathPlannerBody_00454698:
        PUSH -1
    advanceAIPathPlannerBody_0045469a:
        PUSH eax
    advanceAIPathPlannerBody_0045469b:
        PUSH esi
    advanceAIPathPlannerBody_0045469c:
        CALL FindAIPathObstruction
    advanceAIPathPlannerBody_004546a1:
        NEG eax
    advanceAIPathPlannerBody_004546a3:
        MOV dword ptr [ebp - 0x44], eax
    advanceAIPathPlannerBody_004546a6:
        FILD dword ptr [ebp - 0x44]
    advanceAIPathPlannerBody_004546a9:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_004546ac:
        FSTP dword ptr [eax + ebx*4 + 0x7d8]
    advanceAIPathPlannerBody_004546b3:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_004546b9:
        MOV dword ptr [eax + ebx*4 + 0x7dc], 0
    advanceAIPathPlannerBody_004546c4:
        JMP advanceAIPathPlannerBody_00453baf
    advanceAIPathPlannerBody_004546c9:
        FSTP st(0)
    advanceAIPathPlannerBody_004546cb:
        MOV ecx, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_004546ce:
        FLD dword ptr [ecx + 0xfc4]
    advanceAIPathPlannerBody_004546d4:
        FNSTCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_004546d7:
        MOVZX eax, word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_004546db:
        OR eax, 0xc00
    advanceAIPathPlannerBody_004546e0:
        MOV dword ptr [ebp - 0x54], eax
    advanceAIPathPlannerBody_004546e3:
        FLDCW word ptr [ebp - 0x54]
    advanceAIPathPlannerBody_004546e6:
        FISTP dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_004546e9:
        FLDCW word ptr [ebp - 0x5c]
    advanceAIPathPlannerBody_004546ec:
        MOV eax, dword ptr [ebp - 0x4c]
    advanceAIPathPlannerBody_004546ef:
        PUSH dword ptr [ecx]
    advanceAIPathPlannerBody_004546f1:
        PUSH dword ptr [ecx + 0xfc8]
    advanceAIPathPlannerBody_004546f7:
        PUSH 1
    advanceAIPathPlannerBody_004546f9:
        PUSH eax
    advanceAIPathPlannerBody_004546fa:
        PUSH esi
    advanceAIPathPlannerBody_004546fb:
        CALL FindAIPathObstruction
    advanceAIPathPlannerBody_00454700:
        MOV dword ptr [ebp - 0x44], eax
    advanceAIPathPlannerBody_00454703:
        MOV eax, dword ptr [ebp - 0x14]
    advanceAIPathPlannerBody_00454706:
        FILD dword ptr [ebp - 0x44]
    advanceAIPathPlannerBody_00454709:
        FSTP dword ptr [eax + ebx*4 + 8]
    advanceAIPathPlannerBody_0045470d:
        FLD dword ptr [aiplannerLiteral_008fa298]
    advanceAIPathPlannerBody_00454713:
        MOV dword ptr [eax + ebx*4 + 0xc], 0
    advanceAIPathPlannerBody_0045471b:
        MOV eax, dword ptr [eax + 0xfcc]
    advanceAIPathPlannerBody_00454721:
        JMP advanceAIPathPlannerBody_00453ba7
    advanceAIPathPlannerBody_008a8cb2:
        FSTP st(1)
    advanceAIPathPlannerBody_008a8cb4:
        FSTP st(0)
    advanceAIPathPlannerBody_008a8cb6:
        JMP advanceAIPathPlannerBody_00453ddb
    }
}
}
namespace {
__declspec(naked) void __fastcall drawAIPathPlannerBody(NativeAIPathPlanner*, ScoreNativeTable<NativeScoreVector>*) { //00454e00
    __asm {
    drawAIPathPlannerBody_00454e00:
        PUSH ebp
    drawAIPathPlannerBody_00454e01:
        MOV ebp, esp
    drawAIPathPlannerBody_00454e03:
        SUB ESP, 188
        MOV dword ptr [ebp - 0ch], edx
    drawAIPathPlannerBody_00454e05:
    drawAIPathPlannerBody_00454e0a:
    drawAIPathPlannerBody_00454e10:
    drawAIPathPlannerBody_00454e11:
    drawAIPathPlannerBody_00454e18:
    drawAIPathPlannerBody_00454e1e:
    drawAIPathPlannerBody_00454e21:
        MOV dword ptr [ebp - 0x3c], edi
    drawAIPathPlannerBody_00454e24:
        MOV dword ptr [ebp - 0x38], esi
    drawAIPathPlannerBody_00454e27:
        MOV dword ptr [ebp - 0x34], ebx
    drawAIPathPlannerBody_00454e2a:
        MOV dword ptr [ebp - 0x14], ecx
    drawAIPathPlannerBody_00454e2d:
        MOV edx, dword ptr [defaultAllocator]
    drawAIPathPlannerBody_00454e33:
        MOV eax, 0
    drawAIPathPlannerBody_00454e38:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], eax
        POP edx
    drawAIPathPlannerBody_00454e3b:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 4], eax
        POP edx
    drawAIPathPlannerBody_00454e3e:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx], eax
        POP edx
    drawAIPathPlannerBody_00454e44:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax + 12], edx
        POP eax
    drawAIPathPlannerBody_00454e47:
    drawAIPathPlannerBody_00454e4e:
        MOV ebx, dword ptr [ecx]
    drawAIPathPlannerBody_00454e50:
        MOV eax, 0x66666667
    drawAIPathPlannerBody_00454e55:
        IMUL ebx
    drawAIPathPlannerBody_00454e57:
        SAR edx, 3
    drawAIPathPlannerBody_00454e5a:
        SAR ebx, 0x1f
    drawAIPathPlannerBody_00454e5d:
        SUB edx, ebx
    drawAIPathPlannerBody_00454e5f:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_00454e62:
        MOV dword ptr [ebp - 0x2c], edx
    drawAIPathPlannerBody_00454e65:
        LEA esi, [eax + 0x15]
    drawAIPathPlannerBody_00454e68:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        CMP esi, dword ptr [edx]
        POP edx
    drawAIPathPlannerBody_00454e6e:
        JLE drawAIPathPlannerBody_00454eac
    drawAIPathPlannerBody_00454e70:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV esi, dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_00454e73:
        LEA eax, [eax + eax + 0x2a]
    drawAIPathPlannerBody_00454e77:
        ADD eax, eax
    drawAIPathPlannerBody_00454e79:
        LEA edx, [eax + eax]
    drawAIPathPlannerBody_00454e7c:
        ADD edx, eax
    drawAIPathPlannerBody_00454e7e:
        MOV ebx, dword ptr [esi]
    drawAIPathPlannerBody_00454e80:
        PUSH edx
    drawAIPathPlannerBody_00454e81:
        MOV ecx, esi
    drawAIPathPlannerBody_00454e83:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00454e86:
        CALL dword ptr [ebx + 0x20]
    drawAIPathPlannerBody_00454e89:
        MOV ebx, eax
    drawAIPathPlannerBody_00454e8b:
        MOV edx, dword ptr [esi]
    drawAIPathPlannerBody_00454e8d:
        MOV ecx, esi
    drawAIPathPlannerBody_00454e8f:
        PUSH ebx
    drawAIPathPlannerBody_00454e90:
        CALL dword ptr [edx + 8]
    drawAIPathPlannerBody_00454e93:
        MOV edx, eax
    drawAIPathPlannerBody_00454e95:
        TEST ebx, ebx
    drawAIPathPlannerBody_00454e97:
        JE drawAIPathPlannerBody_00454eac
    drawAIPathPlannerBody_00454e99:
        MOV eax, 0xaaaaaaab
    drawAIPathPlannerBody_00454e9e:
        MUL edx
    drawAIPathPlannerBody_00454ea0:
        SHR edx, 3
    drawAIPathPlannerBody_00454ea3:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax], edx
        POP eax
    drawAIPathPlannerBody_00454ea9:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], ebx
        POP edx
    drawAIPathPlannerBody_00454eac:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00454eaf:
        MOV edx, dword ptr [eax + 0xfbc]
    drawAIPathPlannerBody_00454eb5:
        MOV eax, dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00454eb8:
        TEST eax, eax
    drawAIPathPlannerBody_00454eba:
        JE drawAIPathPlannerBody_0045571b
    drawAIPathPlannerBody_00454ec0:
        FLD dword ptr [eax + 0x20]
    drawAIPathPlannerBody_00454ec3:
        MOV edx, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00454ec6:
        FNSTCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454ec9:
        MOVZX eax, word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454ecd:
        OR eax, 0xc00
    drawAIPathPlannerBody_00454ed2:
        MOV dword ptr [ebp - 0x54], eax
    drawAIPathPlannerBody_00454ed5:
        FLDCW word ptr [ebp - 0x54]
    drawAIPathPlannerBody_00454ed8:
        FISTP dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00454edb:
        FLDCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454ede:
        MOV eax, dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00454ee1:
        MOV dword ptr [ebp - 0x24], eax
    drawAIPathPlannerBody_00454ee4:
        MOV eax, dword ptr [edx + 0xfcc]
    drawAIPathPlannerBody_00454eea:
        TEST al, 1
    drawAIPathPlannerBody_00454eec:
        JE drawAIPathPlannerBody_004551ed
    drawAIPathPlannerBody_00454ef2:
        XOR eax, eax
    drawAIPathPlannerBody_00454ef4:
        MOV edx, dword ptr [ebp - 0x2c]
    drawAIPathPlannerBody_00454ef7:
        MOV dword ptr [ebp - 0x1c], eax
    drawAIPathPlannerBody_00454efa:
        MOV dword ptr [ebp - 0x44], edx
    drawAIPathPlannerBody_00454efd:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00454f00:
        FSTP dword ptr [ebp - 0x30]
    drawAIPathPlannerBody_00454f03:
        MOV edx, dword ptr [ebp - 0x1c]
    drawAIPathPlannerBody_00454f06:
        LEA ebx, [edx + edx*4]
    drawAIPathPlannerBody_00454f09:
        MOV ecx, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00454f0c:
        FLD dword ptr [ecx + ebx*4 + 8]
    drawAIPathPlannerBody_00454f10:
        FST dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_00454f13:
        FCOMP dword ptr [aiplannerLiteral_008fa2c4]
    drawAIPathPlannerBody_00454f19:
        FNSTSW ax
    drawAIPathPlannerBody_00454f1b:
        SAHF
    drawAIPathPlannerBody_00454f1c:
        JA drawAIPathPlannerBody_00454f2f
    drawAIPathPlannerBody_00454f1e:
        MOV eax, dword ptr [ebp - 0x1c]
    drawAIPathPlannerBody_00454f21:
        INC eax
    drawAIPathPlannerBody_00454f22:
        CMP eax, 0x64
    drawAIPathPlannerBody_00454f25:
        MOV dword ptr [ebp - 0x1c], eax
    drawAIPathPlannerBody_00454f28:
        JL drawAIPathPlannerBody_00454f03
    drawAIPathPlannerBody_00454f2a:
        JMP drawAIPathPlannerBody_0045552b
    drawAIPathPlannerBody_00454f2f:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00454f32:
        TEST eax, eax
    drawAIPathPlannerBody_00454f34:
        JE drawAIPathPlannerBody_00454f3f
    drawAIPathPlannerBody_00454f36:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_00454f39:
        MOV edx, dword ptr [ecx]
    drawAIPathPlannerBody_00454f3b:
        PUSH eax
    drawAIPathPlannerBody_00454f3c:
        CALL dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00454f3f:
        XOR ecx, ecx
    drawAIPathPlannerBody_00454f41:
        XOR esi, esi
    drawAIPathPlannerBody_00454f43:
        XOR edx, edx
    drawAIPathPlannerBody_00454f45:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], esi
        POP edx
    drawAIPathPlannerBody_00454f48:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 4], esi
        POP edx
    drawAIPathPlannerBody_00454f4b:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx], esi
        POP edx
    drawAIPathPlannerBody_00454f51:
        XOR esi, esi
    drawAIPathPlannerBody_00454f53:
        FLD dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_00454f56:
        FDIV dword ptr [ebp - 0x30]
    drawAIPathPlannerBody_00454f59:
        FNSTCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454f5c:
        MOVZX eax, word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454f60:
        OR eax, 0xc00
    drawAIPathPlannerBody_00454f65:
        MOV dword ptr [ebp - 0x54], eax
    drawAIPathPlannerBody_00454f68:
        FLDCW word ptr [ebp - 0x54]
    drawAIPathPlannerBody_00454f6b:
        FISTP dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00454f6e:
        FLDCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454f71:
        MOV eax, dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00454f74:
        TEST eax, eax
    drawAIPathPlannerBody_00454f76:
        MOV dword ptr [ebp - 0x28], eax
    drawAIPathPlannerBody_00454f79:
        JLE drawAIPathPlannerBody_0045554c
    drawAIPathPlannerBody_00454f7f:
        MOV eax, dword ptr [ebp - 0x1c]
    drawAIPathPlannerBody_00454f82:
        LEA edx, [eax - 0x31]
    drawAIPathPlannerBody_00454f85:
        MOV dword ptr [ebp - 0x44], edx
    drawAIPathPlannerBody_00454f88:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00454f8b:
        FSTP dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_00454f8e:
        MOV ebx, dword ptr [ebp - 0x2c]
    drawAIPathPlannerBody_00454f91:
        IMUL ebx, esi
    drawAIPathPlannerBody_00454f94:
        MOV dword ptr [ebp - 0x44], ebx
    drawAIPathPlannerBody_00454f97:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00454f9a:
        MOV edx, dword ptr [ebp - 0x24]
    drawAIPathPlannerBody_00454f9d:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00454fa0:
        FADD dword ptr [eax + 0xfc4]
    drawAIPathPlannerBody_00454fa6:
        FNSTCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454fa9:
        MOVZX eax, word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454fad:
        OR eax, 0xc00
    drawAIPathPlannerBody_00454fb2:
        MOV dword ptr [ebp - 0x54], eax
    drawAIPathPlannerBody_00454fb5:
        FLDCW word ptr [ebp - 0x54]
    drawAIPathPlannerBody_00454fb8:
        FISTP dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00454fbb:
        FLDCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00454fbe:
        MOV ebx, dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00454fc1:
        CMP ebx, edx
    drawAIPathPlannerBody_00454fc3:
        JLE drawAIPathPlannerBody_00454fde
    drawAIPathPlannerBody_00454fc5:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00454fc8:
        MOV edx, dword ptr [eax + 0xfbc]
    drawAIPathPlannerBody_00454fce:
        MOV ecx, dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00454fd1:
        TEST ecx, ecx
    drawAIPathPlannerBody_00454fd3:
        JE drawAIPathPlannerBody_00455539
    drawAIPathPlannerBody_00454fd9:
        SUB ebx, dword ptr [ebp - 0x24]
    drawAIPathPlannerBody_00454fdc:
        JMP drawAIPathPlannerBody_00454fea
    drawAIPathPlannerBody_00454fde:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00454fe1:
        MOV edx, dword ptr [eax + 0xfbc]
    drawAIPathPlannerBody_00454fe7:
        MOV ecx, dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00454fea:
        TEST ecx, ecx
    drawAIPathPlannerBody_00454fec:
        JE drawAIPathPlannerBody_004555ca
    drawAIPathPlannerBody_00454ff2:
        MOV dword ptr [ebp - 0x44], ebx
    drawAIPathPlannerBody_00454ff5:
        ADD esp, -0xc
    drawAIPathPlannerBody_00454ff8:
        LEA eax, [ebp - 0xa8]
    drawAIPathPlannerBody_00454ffe:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00455001:
        MOV edx, dword ptr [edx + 0x28]
    drawAIPathPlannerBody_00455004:
        FST dword ptr [ebp - 0x18]
    drawAIPathPlannerBody_00455007:
        MOV dword ptr [esp], eax
    drawAIPathPlannerBody_0045500a:
        MOV dword ptr [esp + 4], edx
    drawAIPathPlannerBody_0045500e:
        FSTP dword ptr [esp + 8]
    drawAIPathPlannerBody_00455012:
        CALL WriteGameCarPathPosition
    drawAIPathPlannerBody_00455017:
        MOV eax, dword ptr [ebp - 0xa8]
    drawAIPathPlannerBody_0045501d:
        MOV edx, dword ptr [ebp - 0xa4]
    drawAIPathPlannerBody_00455023:
        MOV ebx, dword ptr [ebp - 0xa0]
    drawAIPathPlannerBody_00455029:
        MOV dword ptr [ebp - 0x68], eax
    drawAIPathPlannerBody_0045502c:
        MOV edi, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_0045502f:
        ADD esp, -0xc
    drawAIPathPlannerBody_00455032:
        MOV dword ptr [ebp - 0x64], edx
    drawAIPathPlannerBody_00455035:
        MOV edx, dword ptr [edi + 0xfbc]
    drawAIPathPlannerBody_0045503b:
        LEA eax, [ebp - 0x90]
    drawAIPathPlannerBody_00455041:
        MOV dword ptr [ebp - 0x60], ebx
    drawAIPathPlannerBody_00455044:
        MOV ecx, dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00455047:
        MOV dword ptr [esp], eax
    drawAIPathPlannerBody_0045504a:
        MOV eax, dword ptr [edx + 0x28]
    drawAIPathPlannerBody_0045504d:
        MOV dword ptr [esp + 4], eax
    drawAIPathPlannerBody_00455051:
        FLD dword ptr [ebp - 0x18]
    drawAIPathPlannerBody_00455054:
        FSTP dword ptr [esp + 8]
    drawAIPathPlannerBody_00455058:
        CALL WriteGameCarPathTangent
    drawAIPathPlannerBody_0045505d:
        FLD dword ptr [ebp - 0x90]
    drawAIPathPlannerBody_00455063:
        FLD st(0)
    drawAIPathPlannerBody_00455065:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_00455067:
        FLD dword ptr [ebp - 0x8c]
    drawAIPathPlannerBody_0045506d:
        FLD st(0)
    drawAIPathPlannerBody_0045506f:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_00455071:
        FLD dword ptr [ebp - 0x88]
    drawAIPathPlannerBody_00455077:
        FXCH st(1)
    drawAIPathPlannerBody_00455079:
        FADDP st(3), st(0)
    drawAIPathPlannerBody_0045507b:
        FLD st(0)
    drawAIPathPlannerBody_0045507d:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_0045507f:
        FADDP st(3), st(0)
    drawAIPathPlannerBody_00455081:
        FXCH st(2)
    drawAIPathPlannerBody_00455083:
        FSQRT
    drawAIPathPlannerBody_00455085:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_0045508b:
        FCOM st(1)
    drawAIPathPlannerBody_0045508d:
        FNSTSW ax
    drawAIPathPlannerBody_0045508f:
        SAHF
    drawAIPathPlannerBody_00455090:
        JE drawAIPathPlannerBody_004555a7
    drawAIPathPlannerBody_00455096:
        FXCH st(1)
    drawAIPathPlannerBody_00455098:
        FDIV st(4), st(0)
    drawAIPathPlannerBody_0045509a:
        FDIV st(2), st(0)
    drawAIPathPlannerBody_0045509c:
        FDIVP st(3), st(0)
    drawAIPathPlannerBody_0045509e:
        FXCH st(3)
    drawAIPathPlannerBody_004550a0:
        FST dword ptr [ebp - 0x74]
    drawAIPathPlannerBody_004550a3:
        FXCH st(1)
    drawAIPathPlannerBody_004550a5:
        FST dword ptr [ebp - 0x70]
    drawAIPathPlannerBody_004550a8:
        FXCH st(2)
    drawAIPathPlannerBody_004550aa:
        FST dword ptr [ebp - 0x6c]
    drawAIPathPlannerBody_004550ad:
        FXCH st(1)
    drawAIPathPlannerBody_004550af:
        FXCH st(3)
    drawAIPathPlannerBody_004550b1:
        FXCH st(2)
    drawAIPathPlannerBody_004550b3:
        FXCH st(3)
    drawAIPathPlannerBody_004550b5:
        FXCH st(2)
    drawAIPathPlannerBody_004550b7:
        FMUL st(3), st(0)
    drawAIPathPlannerBody_004550b9:
        FLD st(1)
    drawAIPathPlannerBody_004550bb:
        FSUBR st(0), st(4)
    drawAIPathPlannerBody_004550bd:
        FXCH st(1)
    drawAIPathPlannerBody_004550bf:
        FMUL st(2), st(0)
    drawAIPathPlannerBody_004550c1:
        FLD st(3)
    drawAIPathPlannerBody_004550c3:
        FMUL st(0), st(1)
    drawAIPathPlannerBody_004550c5:
        FSUBP st(3), st(0)
    drawAIPathPlannerBody_004550c7:
        FXCH st(4)
    drawAIPathPlannerBody_004550c9:
        FSUBP st(3), st(0)
    drawAIPathPlannerBody_004550cb:
        FLD st(0)
    drawAIPathPlannerBody_004550cd:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_004550cf:
        FLD st(2)
    drawAIPathPlannerBody_004550d1:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_004550d3:
        FADDP st(1), st(0)
    drawAIPathPlannerBody_004550d5:
        FLD st(3)
    drawAIPathPlannerBody_004550d7:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_004550d9:
        FADDP st(1), st(0)
    drawAIPathPlannerBody_004550db:
        FSQRT
    drawAIPathPlannerBody_004550dd:
        FCOM st(4)
    drawAIPathPlannerBody_004550df:
        FNSTSW ax
    drawAIPathPlannerBody_004550e1:
        SAHF
    drawAIPathPlannerBody_004550e2:
        JE drawAIPathPlannerBody_00455594
    drawAIPathPlannerBody_004550e8:
        FDIV st(1), st(0)
    drawAIPathPlannerBody_004550ea:
        FDIV st(2), st(0)
    drawAIPathPlannerBody_004550ec:
        FDIVP st(3), st(0)
    drawAIPathPlannerBody_004550ee:
        FLD dword ptr [aiplannerLiteral_008fa2cc]
    drawAIPathPlannerBody_004550f4:
        FMUL st(1), st(0)
    drawAIPathPlannerBody_004550f6:
        FMUL st(2), st(0)
    drawAIPathPlannerBody_004550f8:
        FMULP st(3), st(0)
    drawAIPathPlannerBody_004550fa:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_004550fd:
        LEA edx, [ecx + 1]
    drawAIPathPlannerBody_00455100:
        FLD dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_00455103:
        FMUL st(1), st(0)
    drawAIPathPlannerBody_00455105:
        FMUL st(2), st(0)
    drawAIPathPlannerBody_00455107:
        FMULP st(3), st(0)
    drawAIPathPlannerBody_00455109:
        FADD st(0), st(3)
    drawAIPathPlannerBody_0045510b:
        FXCH st(2)
    drawAIPathPlannerBody_0045510d:
        FADDP st(3), st(0)
    drawAIPathPlannerBody_0045510f:
        FADD dword ptr [aiplannerLiteral_008fa2c4]
    drawAIPathPlannerBody_00455115:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx]
        POP edx
    drawAIPathPlannerBody_0045511b:
        CMP edx, eax
    drawAIPathPlannerBody_0045511d:
        FXCH st(1)
    drawAIPathPlannerBody_0045511f:
        FADD dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_00455122:
        FSTP dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_00455125:
        FADD dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_00455128:
        FSTP dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_0045512b:
        FADD dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_0045512e:
        FSTP dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_00455131:
        JG drawAIPathPlannerBody_0045515c
    drawAIPathPlannerBody_00455133:
        ADD ecx, ecx
    drawAIPathPlannerBody_00455135:
        ADD ecx, ecx
    drawAIPathPlannerBody_00455137:
        LEA ebx, [ecx + ecx]
    drawAIPathPlannerBody_0045513a:
        ADD ebx, ecx
    drawAIPathPlannerBody_0045513c:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        ADD ebx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_0045513f:
        MOV ecx, dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_00455142:
        MOV eax, dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_00455145:
        MOV edx, dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_00455148:
        MOV dword ptr [ebx], ecx
    drawAIPathPlannerBody_0045514a:
        MOV dword ptr [ebx + 4], eax
    drawAIPathPlannerBody_0045514d:
        MOV dword ptr [ebx + 8], edx
    drawAIPathPlannerBody_00455150:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_00455153:
        INC edx
    drawAIPathPlannerBody_00455154:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax + 4], edx
        POP eax
    drawAIPathPlannerBody_00455157:
        JMP drawAIPathPlannerBody_004551dc
    drawAIPathPlannerBody_0045515c:
        JLE drawAIPathPlannerBody_00455178
    drawAIPathPlannerBody_0045515e:
        ADD ecx, 8
    drawAIPathPlannerBody_00455161:
        MOV eax, 0x80000001
    drawAIPathPlannerBody_00455166:
        IMUL ecx
    drawAIPathPlannerBody_00455168:
        ADD edx, ecx
    drawAIPathPlannerBody_0045516a:
        SAR edx, 2
    drawAIPathPlannerBody_0045516d:
        SAR ecx, 0x1f
    drawAIPathPlannerBody_00455170:
        SUB edx, ecx
    drawAIPathPlannerBody_00455172:
        ADD edx, edx
    drawAIPathPlannerBody_00455174:
        ADD edx, edx
    drawAIPathPlannerBody_00455176:
        ADD edx, edx
    drawAIPathPlannerBody_00455178:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV edi, dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_0045517b:
        ADD edx, edx
    drawAIPathPlannerBody_0045517d:
        ADD edx, edx
    drawAIPathPlannerBody_0045517f:
        LEA eax, [edx + edx]
    drawAIPathPlannerBody_00455182:
        ADD eax, edx
    drawAIPathPlannerBody_00455184:
        MOV edx, dword ptr [edi]
    drawAIPathPlannerBody_00455186:
        PUSH eax
    drawAIPathPlannerBody_00455187:
        MOV ecx, edi
    drawAIPathPlannerBody_00455189:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_0045518c:
        CALL dword ptr [edx + 0x20]
    drawAIPathPlannerBody_0045518f:
        MOV ebx, eax
    drawAIPathPlannerBody_00455191:
        MOV edx, dword ptr [edi]
    drawAIPathPlannerBody_00455193:
        MOV ecx, edi
    drawAIPathPlannerBody_00455195:
        PUSH ebx
    drawAIPathPlannerBody_00455196:
        CALL dword ptr [edx + 8]
    drawAIPathPlannerBody_00455199:
        MOV edx, eax
    drawAIPathPlannerBody_0045519b:
        TEST ebx, ebx
    drawAIPathPlannerBody_0045519d:
        JE drawAIPathPlannerBody_0045556d
    drawAIPathPlannerBody_004551a3:
        MOV eax, 0xaaaaaaab
    drawAIPathPlannerBody_004551a8:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_004551ab:
        MUL edx
    drawAIPathPlannerBody_004551ad:
        SHR edx, 3
    drawAIPathPlannerBody_004551b0:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax], edx
        POP eax
    drawAIPathPlannerBody_004551b6:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], ebx
        POP edx
    drawAIPathPlannerBody_004551b9:
        ADD ecx, ecx
    drawAIPathPlannerBody_004551bb:
        ADD ecx, ecx
    drawAIPathPlannerBody_004551bd:
        LEA edx, [ecx + ecx]
    drawAIPathPlannerBody_004551c0:
        ADD edx, ecx
    drawAIPathPlannerBody_004551c2:
        ADD ebx, edx
    drawAIPathPlannerBody_004551c4:
        MOV ecx, dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_004551c7:
        MOV dword ptr [ebx], ecx
    drawAIPathPlannerBody_004551c9:
        MOV edi, dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_004551cc:
        MOV edx, dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_004551cf:
        MOV dword ptr [ebx + 4], edi
    drawAIPathPlannerBody_004551d2:
        MOV dword ptr [ebx + 8], edx
    drawAIPathPlannerBody_004551d5:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_004551d8:
        INC ecx
    drawAIPathPlannerBody_004551d9:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 4], ecx
        POP edx
    drawAIPathPlannerBody_004551dc:
        INC esi
    drawAIPathPlannerBody_004551dd:
        MOV eax, dword ptr [ebp - 0x28]
    drawAIPathPlannerBody_004551e0:
        CMP esi, eax
    drawAIPathPlannerBody_004551e2:
        JL drawAIPathPlannerBody_00454f8e
    drawAIPathPlannerBody_004551e8:
        JMP drawAIPathPlannerBody_00455565
    drawAIPathPlannerBody_004551ed:
        TEST al, 2
    drawAIPathPlannerBody_004551ef:
        JE drawAIPathPlannerBody_004554fd
    drawAIPathPlannerBody_004551f5:
        XOR eax, eax
    drawAIPathPlannerBody_004551f7:
        MOV edx, dword ptr [ebp - 0x2c]
    drawAIPathPlannerBody_004551fa:
        MOV dword ptr [ebp - 0x1c], eax
    drawAIPathPlannerBody_004551fd:
        MOV dword ptr [ebp - 0x44], edx
    drawAIPathPlannerBody_00455200:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00455203:
        FSTP dword ptr [ebp - 0x30]
    drawAIPathPlannerBody_00455206:
        MOV edx, dword ptr [ebp - 0x1c]
    drawAIPathPlannerBody_00455209:
        LEA ebx, [edx + edx*4]
    drawAIPathPlannerBody_0045520c:
        MOV ecx, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_0045520f:
        FLD dword ptr [ecx + ebx*4 + 0x7d8]
    drawAIPathPlannerBody_00455216:
        FABS
    drawAIPathPlannerBody_00455218:
        FST dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_0045521b:
        FCOMP dword ptr [aiplannerLiteral_008fa2c4]
    drawAIPathPlannerBody_00455221:
        FNSTSW ax
    drawAIPathPlannerBody_00455223:
        SAHF
    drawAIPathPlannerBody_00455224:
        JA drawAIPathPlannerBody_00455237
    drawAIPathPlannerBody_00455226:
        MOV eax, dword ptr [ebp - 0x1c]
    drawAIPathPlannerBody_00455229:
        INC eax
    drawAIPathPlannerBody_0045522a:
        CMP eax, 0x64
    drawAIPathPlannerBody_0045522d:
        MOV dword ptr [ebp - 0x1c], eax
    drawAIPathPlannerBody_00455230:
        JL drawAIPathPlannerBody_00455206
    drawAIPathPlannerBody_00455232:
        JMP drawAIPathPlannerBody_004554fd
    drawAIPathPlannerBody_00455237:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_0045523a:
        TEST eax, eax
    drawAIPathPlannerBody_0045523c:
        JE drawAIPathPlannerBody_00455247
    drawAIPathPlannerBody_0045523e:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_00455241:
        MOV edx, dword ptr [ecx]
    drawAIPathPlannerBody_00455243:
        PUSH eax
    drawAIPathPlannerBody_00455244:
        CALL dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00455247:
        XOR ecx, ecx
    drawAIPathPlannerBody_00455249:
        XOR esi, esi
    drawAIPathPlannerBody_0045524b:
        XOR edx, edx
    drawAIPathPlannerBody_0045524d:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], esi
        POP edx
    drawAIPathPlannerBody_00455250:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 4], esi
        POP edx
    drawAIPathPlannerBody_00455253:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx], esi
        POP edx
    drawAIPathPlannerBody_00455259:
        XOR esi, esi
    drawAIPathPlannerBody_0045525b:
        FLD dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_0045525e:
        FDIV dword ptr [ebp - 0x30]
    drawAIPathPlannerBody_00455261:
        FNSTCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00455264:
        MOVZX eax, word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00455268:
        OR eax, 0xc00
    drawAIPathPlannerBody_0045526d:
        MOV dword ptr [ebp - 0x54], eax
    drawAIPathPlannerBody_00455270:
        FLDCW word ptr [ebp - 0x54]
    drawAIPathPlannerBody_00455273:
        FISTP dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_00455276:
        FLDCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_00455279:
        MOV eax, dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_0045527c:
        TEST eax, eax
    drawAIPathPlannerBody_0045527e:
        MOV dword ptr [ebp - 0x28], eax
    drawAIPathPlannerBody_00455281:
        JLE drawAIPathPlannerBody_00455627
    drawAIPathPlannerBody_00455287:
        MOV eax, dword ptr [ebp - 0x1c]
    drawAIPathPlannerBody_0045528a:
        LEA edx, [eax - 0x31]
    drawAIPathPlannerBody_0045528d:
        MOV dword ptr [ebp - 0x44], edx
    drawAIPathPlannerBody_00455290:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00455293:
        FSTP dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_00455296:
        MOV ebx, dword ptr [ebp - 0x2c]
    drawAIPathPlannerBody_00455299:
        IMUL ebx, esi
    drawAIPathPlannerBody_0045529c:
        MOV dword ptr [ebp - 0x44], ebx
    drawAIPathPlannerBody_0045529f:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_004552a2:
        MOV edx, dword ptr [ebp - 0x24]
    drawAIPathPlannerBody_004552a5:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_004552a8:
        FSUBR dword ptr [eax + 0xfc4]
    drawAIPathPlannerBody_004552ae:
        FNSTCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_004552b1:
        MOVZX eax, word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_004552b5:
        OR eax, 0xc00
    drawAIPathPlannerBody_004552ba:
        MOV dword ptr [ebp - 0x54], eax
    drawAIPathPlannerBody_004552bd:
        FLDCW word ptr [ebp - 0x54]
    drawAIPathPlannerBody_004552c0:
        FISTP dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_004552c3:
        FLDCW word ptr [ebp - 0x5c]
    drawAIPathPlannerBody_004552c6:
        MOV ebx, dword ptr [ebp - 0x4c]
    drawAIPathPlannerBody_004552c9:
        CMP ebx, edx
    drawAIPathPlannerBody_004552cb:
        JLE drawAIPathPlannerBody_004552e6
    drawAIPathPlannerBody_004552cd:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_004552d0:
        MOV eax, dword ptr [eax + 0xfbc]
    drawAIPathPlannerBody_004552d6:
        MOV ecx, dword ptr [eax + 0x24]
    drawAIPathPlannerBody_004552d9:
        TEST ecx, ecx
    drawAIPathPlannerBody_004552db:
        JE drawAIPathPlannerBody_00455611
    drawAIPathPlannerBody_004552e1:
        SUB ebx, dword ptr [ebp - 0x24]
    drawAIPathPlannerBody_004552e4:
        JMP drawAIPathPlannerBody_004552fa
    drawAIPathPlannerBody_004552e6:
        TEST ebx, ebx
    drawAIPathPlannerBody_004552e8:
        JL drawAIPathPlannerBody_004556ec
    drawAIPathPlannerBody_004552ee:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_004552f1:
        MOV eax, dword ptr [eax + 0xfbc]
    drawAIPathPlannerBody_004552f7:
        MOV ecx, dword ptr [eax + 0x24]
    drawAIPathPlannerBody_004552fa:
        TEST ecx, ecx
    drawAIPathPlannerBody_004552fc:
        JE drawAIPathPlannerBody_004556a5
    drawAIPathPlannerBody_00455302:
        MOV dword ptr [ebp - 0x44], ebx
    drawAIPathPlannerBody_00455305:
        ADD esp, -0xc
    drawAIPathPlannerBody_00455308:
        LEA edx, [ebp - 0xb4]
    drawAIPathPlannerBody_0045530e:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_00455311:
        MOV eax, dword ptr [eax + 0x28]
    drawAIPathPlannerBody_00455314:
        FST dword ptr [ebp - 0x18]
    drawAIPathPlannerBody_00455317:
        MOV dword ptr [esp], edx
    drawAIPathPlannerBody_0045531a:
        MOV dword ptr [esp + 4], eax
    drawAIPathPlannerBody_0045531e:
        FSTP dword ptr [esp + 8]
    drawAIPathPlannerBody_00455322:
        CALL WriteGameCarPathPosition
    drawAIPathPlannerBody_00455327:
        MOV eax, dword ptr [ebp - 0xb4]
    drawAIPathPlannerBody_0045532d:
        MOV edx, dword ptr [ebp - 0xb0]
    drawAIPathPlannerBody_00455333:
        MOV ebx, dword ptr [ebp - 0xac]
    drawAIPathPlannerBody_00455339:
        MOV dword ptr [ebp - 0x68], eax
    drawAIPathPlannerBody_0045533c:
        MOV edi, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_0045533f:
        ADD esp, -0xc
    drawAIPathPlannerBody_00455342:
        MOV dword ptr [ebp - 0x64], edx
    drawAIPathPlannerBody_00455345:
        MOV edx, dword ptr [edi + 0xfbc]
    drawAIPathPlannerBody_0045534b:
        LEA eax, [ebp - 0x9c]
    drawAIPathPlannerBody_00455351:
        MOV dword ptr [ebp - 0x60], ebx
    drawAIPathPlannerBody_00455354:
        MOV ecx, dword ptr [edx + 0x24]
    drawAIPathPlannerBody_00455357:
        MOV dword ptr [esp], eax
    drawAIPathPlannerBody_0045535a:
        MOV eax, dword ptr [edx + 0x28]
    drawAIPathPlannerBody_0045535d:
        MOV dword ptr [esp + 4], eax
    drawAIPathPlannerBody_00455361:
        FLD dword ptr [ebp - 0x18]
    drawAIPathPlannerBody_00455364:
        FSTP dword ptr [esp + 8]
    drawAIPathPlannerBody_00455368:
        CALL WriteGameCarPathTangent
    drawAIPathPlannerBody_0045536d:
        FLD dword ptr [ebp - 0x9c]
    drawAIPathPlannerBody_00455373:
        FLD st(0)
    drawAIPathPlannerBody_00455375:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_00455377:
        FLD dword ptr [ebp - 0x98]
    drawAIPathPlannerBody_0045537d:
        FLD st(0)
    drawAIPathPlannerBody_0045537f:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_00455381:
        FLD dword ptr [ebp - 0x94]
    drawAIPathPlannerBody_00455387:
        FXCH st(1)
    drawAIPathPlannerBody_00455389:
        FADDP st(3), st(0)
    drawAIPathPlannerBody_0045538b:
        FLD st(0)
    drawAIPathPlannerBody_0045538d:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_0045538f:
        FADDP st(3), st(0)
    drawAIPathPlannerBody_00455391:
        FXCH st(2)
    drawAIPathPlannerBody_00455393:
        FSQRT
    drawAIPathPlannerBody_00455395:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_0045539b:
        FCOM st(1)
    drawAIPathPlannerBody_0045539d:
        FNSTSW ax
    drawAIPathPlannerBody_0045539f:
        SAHF
    drawAIPathPlannerBody_004553a0:
        JE drawAIPathPlannerBody_00455682
    drawAIPathPlannerBody_004553a6:
        FXCH st(1)
    drawAIPathPlannerBody_004553a8:
        FDIV st(4), st(0)
    drawAIPathPlannerBody_004553aa:
        FDIV st(2), st(0)
    drawAIPathPlannerBody_004553ac:
        FDIVP st(3), st(0)
    drawAIPathPlannerBody_004553ae:
        FXCH st(3)
    drawAIPathPlannerBody_004553b0:
        FST dword ptr [ebp - 0x74]
    drawAIPathPlannerBody_004553b3:
        FXCH st(1)
    drawAIPathPlannerBody_004553b5:
        FST dword ptr [ebp - 0x70]
    drawAIPathPlannerBody_004553b8:
        FXCH st(2)
    drawAIPathPlannerBody_004553ba:
        FST dword ptr [ebp - 0x6c]
    drawAIPathPlannerBody_004553bd:
        FXCH st(1)
    drawAIPathPlannerBody_004553bf:
        FXCH st(3)
    drawAIPathPlannerBody_004553c1:
        FXCH st(2)
    drawAIPathPlannerBody_004553c3:
        FXCH st(3)
    drawAIPathPlannerBody_004553c5:
        FXCH st(2)
    drawAIPathPlannerBody_004553c7:
        FMUL st(3), st(0)
    drawAIPathPlannerBody_004553c9:
        FLD st(1)
    drawAIPathPlannerBody_004553cb:
        FSUBR st(0), st(4)
    drawAIPathPlannerBody_004553cd:
        FXCH st(1)
    drawAIPathPlannerBody_004553cf:
        FMUL st(2), st(0)
    drawAIPathPlannerBody_004553d1:
        FLD st(3)
    drawAIPathPlannerBody_004553d3:
        FMUL st(0), st(1)
    drawAIPathPlannerBody_004553d5:
        FSUBP st(3), st(0)
    drawAIPathPlannerBody_004553d7:
        FXCH st(4)
    drawAIPathPlannerBody_004553d9:
        FSUBP st(3), st(0)
    drawAIPathPlannerBody_004553db:
        FLD st(0)
    drawAIPathPlannerBody_004553dd:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_004553df:
        FLD st(2)
    drawAIPathPlannerBody_004553e1:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_004553e3:
        FADDP st(1), st(0)
    drawAIPathPlannerBody_004553e5:
        FLD st(3)
    drawAIPathPlannerBody_004553e7:
        FMUL st(0), st(0)
    drawAIPathPlannerBody_004553e9:
        FADDP st(1), st(0)
    drawAIPathPlannerBody_004553eb:
        FSQRT
    drawAIPathPlannerBody_004553ed:
        FCOM st(4)
    drawAIPathPlannerBody_004553ef:
        FNSTSW ax
    drawAIPathPlannerBody_004553f1:
        SAHF
    drawAIPathPlannerBody_004553f2:
        JE drawAIPathPlannerBody_0045566f
    drawAIPathPlannerBody_004553f8:
        FDIV st(1), st(0)
    drawAIPathPlannerBody_004553fa:
        FDIV st(2), st(0)
    drawAIPathPlannerBody_004553fc:
        FDIVP st(3), st(0)
    drawAIPathPlannerBody_004553fe:
        FLD dword ptr [aiplannerLiteral_008fa2cc]
    drawAIPathPlannerBody_00455404:
        FMUL st(1), st(0)
    drawAIPathPlannerBody_00455406:
        FMUL st(2), st(0)
    drawAIPathPlannerBody_00455408:
        FMULP st(3), st(0)
    drawAIPathPlannerBody_0045540a:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_0045540d:
        LEA edx, [ecx + 1]
    drawAIPathPlannerBody_00455410:
        FLD dword ptr [ebp - 0x20]
    drawAIPathPlannerBody_00455413:
        FMUL st(1), st(0)
    drawAIPathPlannerBody_00455415:
        FMUL st(2), st(0)
    drawAIPathPlannerBody_00455417:
        FMULP st(3), st(0)
    drawAIPathPlannerBody_00455419:
        FADD st(0), st(3)
    drawAIPathPlannerBody_0045541b:
        FXCH st(2)
    drawAIPathPlannerBody_0045541d:
        FADDP st(3), st(0)
    drawAIPathPlannerBody_0045541f:
        FADD dword ptr [aiplannerLiteral_008fa2c4]
    drawAIPathPlannerBody_00455425:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx]
        POP edx
    drawAIPathPlannerBody_0045542b:
        CMP edx, eax
    drawAIPathPlannerBody_0045542d:
        FXCH st(1)
    drawAIPathPlannerBody_0045542f:
        FADD dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_00455432:
        FSTP dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_00455435:
        FADD dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_00455438:
        FSTP dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_0045543b:
        FADD dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_0045543e:
        FSTP dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_00455441:
        JG drawAIPathPlannerBody_0045546c
    drawAIPathPlannerBody_00455443:
        ADD ecx, ecx
    drawAIPathPlannerBody_00455445:
        ADD ecx, ecx
    drawAIPathPlannerBody_00455447:
        LEA ebx, [ecx + ecx]
    drawAIPathPlannerBody_0045544a:
        ADD ebx, ecx
    drawAIPathPlannerBody_0045544c:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        ADD ebx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_0045544f:
        MOV ecx, dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_00455452:
        MOV eax, dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_00455455:
        MOV edx, dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_00455458:
        MOV dword ptr [ebx], ecx
    drawAIPathPlannerBody_0045545a:
        MOV dword ptr [ebx + 4], eax
    drawAIPathPlannerBody_0045545d:
        MOV dword ptr [ebx + 8], edx
    drawAIPathPlannerBody_00455460:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_00455463:
        INC edx
    drawAIPathPlannerBody_00455464:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax + 4], edx
        POP eax
    drawAIPathPlannerBody_00455467:
        JMP drawAIPathPlannerBody_004554ec
    drawAIPathPlannerBody_0045546c:
        JLE drawAIPathPlannerBody_00455488
    drawAIPathPlannerBody_0045546e:
        ADD ecx, 8
    drawAIPathPlannerBody_00455471:
        MOV eax, 0x80000001
    drawAIPathPlannerBody_00455476:
        IMUL ecx
    drawAIPathPlannerBody_00455478:
        ADD edx, ecx
    drawAIPathPlannerBody_0045547a:
        SAR edx, 2
    drawAIPathPlannerBody_0045547d:
        SAR ecx, 0x1f
    drawAIPathPlannerBody_00455480:
        SUB edx, ecx
    drawAIPathPlannerBody_00455482:
        ADD edx, edx
    drawAIPathPlannerBody_00455484:
        ADD edx, edx
    drawAIPathPlannerBody_00455486:
        ADD edx, edx
    drawAIPathPlannerBody_00455488:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV edi, dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_0045548b:
        ADD edx, edx
    drawAIPathPlannerBody_0045548d:
        ADD edx, edx
    drawAIPathPlannerBody_0045548f:
        LEA eax, [edx + edx]
    drawAIPathPlannerBody_00455492:
        ADD eax, edx
    drawAIPathPlannerBody_00455494:
        MOV edx, dword ptr [edi]
    drawAIPathPlannerBody_00455496:
        PUSH eax
    drawAIPathPlannerBody_00455497:
        MOV ecx, edi
    drawAIPathPlannerBody_00455499:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_0045549c:
        CALL dword ptr [edx + 0x20]
    drawAIPathPlannerBody_0045549f:
        MOV ebx, eax
    drawAIPathPlannerBody_004554a1:
        MOV edx, dword ptr [edi]
    drawAIPathPlannerBody_004554a3:
        MOV ecx, edi
    drawAIPathPlannerBody_004554a5:
        PUSH ebx
    drawAIPathPlannerBody_004554a6:
        CALL dword ptr [edx + 8]
    drawAIPathPlannerBody_004554a9:
        MOV edx, eax
    drawAIPathPlannerBody_004554ab:
        TEST ebx, ebx
    drawAIPathPlannerBody_004554ad:
        JE drawAIPathPlannerBody_00455648
    drawAIPathPlannerBody_004554b3:
        MOV eax, 0xaaaaaaab
    drawAIPathPlannerBody_004554b8:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_004554bb:
        MUL edx
    drawAIPathPlannerBody_004554bd:
        SHR edx, 3
    drawAIPathPlannerBody_004554c0:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV dword ptr [eax], edx
        POP eax
    drawAIPathPlannerBody_004554c6:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 8], ebx
        POP edx
    drawAIPathPlannerBody_004554c9:
        ADD ecx, ecx
    drawAIPathPlannerBody_004554cb:
        ADD ecx, ecx
    drawAIPathPlannerBody_004554cd:
        LEA edx, [ecx + ecx]
    drawAIPathPlannerBody_004554d0:
        ADD edx, ecx
    drawAIPathPlannerBody_004554d2:
        ADD ebx, edx
    drawAIPathPlannerBody_004554d4:
        MOV ecx, dword ptr [ebp - 0x68]
    drawAIPathPlannerBody_004554d7:
        MOV dword ptr [ebx], ecx
    drawAIPathPlannerBody_004554d9:
        MOV edi, dword ptr [ebp - 0x64]
    drawAIPathPlannerBody_004554dc:
        MOV edx, dword ptr [ebp - 0x60]
    drawAIPathPlannerBody_004554df:
        MOV dword ptr [ebx + 4], edi
    drawAIPathPlannerBody_004554e2:
        MOV dword ptr [ebx + 8], edx
    drawAIPathPlannerBody_004554e5:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_004554e8:
        INC ecx
    drawAIPathPlannerBody_004554e9:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV dword ptr [edx + 4], ecx
        POP edx
    drawAIPathPlannerBody_004554ec:
        INC esi
    drawAIPathPlannerBody_004554ed:
        MOV eax, dword ptr [ebp - 0x28]
    drawAIPathPlannerBody_004554f0:
        CMP esi, eax
    drawAIPathPlannerBody_004554f2:
        JL drawAIPathPlannerBody_00455296
    drawAIPathPlannerBody_004554f8:
        JMP drawAIPathPlannerBody_00455640
    drawAIPathPlannerBody_004554fd:
    drawAIPathPlannerBody_00455504:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV eax, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00455507:
        TEST eax, eax
    drawAIPathPlannerBody_00455509:
        JE drawAIPathPlannerBody_00455514
    drawAIPathPlannerBody_0045550b:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_0045550e:
        MOV edx, dword ptr [ecx]
    drawAIPathPlannerBody_00455510:
        PUSH eax
    drawAIPathPlannerBody_00455511:
        ADD ESP, 4
        MOV ECX, dword ptr [ebp - 0ch]
        CALL releaseAIPlannerPoints
    drawAIPathPlannerBody_00455514:
        MOV edi, dword ptr [ebp - 0x3c]
    drawAIPathPlannerBody_00455517:
        MOV esi, dword ptr [ebp - 0x38]
    drawAIPathPlannerBody_0045551a:
        MOV ebx, dword ptr [ebp - 0x34]
    drawAIPathPlannerBody_0045551d:
    drawAIPathPlannerBody_00455520:
    drawAIPathPlannerBody_00455527:
        MOV esp, ebp
    drawAIPathPlannerBody_00455529:
        POP ebp
    drawAIPathPlannerBody_0045552a:
        RET
    drawAIPathPlannerBody_0045552b:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_0045552e:
        MOV eax, dword ptr [eax + 0xfcc]
    drawAIPathPlannerBody_00455534:
        JMP drawAIPathPlannerBody_004551ed
    drawAIPathPlannerBody_00455539:
        CMP dword ptr [eax + 0xfc8], 0
    drawAIPathPlannerBody_00455540:
        JLE drawAIPathPlannerBody_00454fd9
    drawAIPathPlannerBody_00455546:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00455549:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_0045554c:
        MOV dword ptr [ebp - 0xb8], 0xffff0000
    drawAIPathPlannerBody_00455556:
        PUSH 0xffff0000
    drawAIPathPlannerBody_0045555b:
        CALL DrawAIPlannerPolyline
    drawAIPathPlannerBody_00455560:
        JMP drawAIPathPlannerBody_00454f1e
    drawAIPathPlannerBody_00455565:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00455568:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_0045556b:
        JMP drawAIPathPlannerBody_0045554c
    drawAIPathPlannerBody_0045556d:
        MOV ebx, dword ptr [ebp - 0ch]
        LEA ebx, [ebx + 4]
    drawAIPathPlannerBody_00455570:
        LEA eax, [ebp - 0x68]
    drawAIPathPlannerBody_00455573:
        MOV ecx, dword ptr [ebp - 0ch]
        LEA ecx, [ecx + 8]
    drawAIPathPlannerBody_00455576:
        PUSH 8
    drawAIPathPlannerBody_00455578:
        MOV edx, dword ptr [ebp - 0ch]
    drawAIPathPlannerBody_0045557e:
        PUSH eax
    drawAIPathPlannerBody_0045557f:
        PUSH 0xc
    drawAIPathPlannerBody_00455581:
        PUSH 1
    drawAIPathPlannerBody_00455583:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_00455586:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_00455589:
        PUSH ebx
    drawAIPathPlannerBody_0045558a:
        CALL aiInsertArray
    drawAIPathPlannerBody_0045558f:
        JMP drawAIPathPlannerBody_004551dc
    drawAIPathPlannerBody_00455594:
        FSTP st(1)
    drawAIPathPlannerBody_00455596:
        FSTP st(1)
    drawAIPathPlannerBody_00455598:
        FSTP st(1)
    drawAIPathPlannerBody_0045559a:
        FSTP st(0)
    drawAIPathPlannerBody_0045559c:
        FLD st(0)
    drawAIPathPlannerBody_0045559e:
        FLD st(1)
    drawAIPathPlannerBody_004555a0:
        FLD st(2)
    drawAIPathPlannerBody_004555a2:
        JMP drawAIPathPlannerBody_004550ee
    drawAIPathPlannerBody_004555a7:
        FSTP st(3)
    drawAIPathPlannerBody_004555a9:
        FSTP st(1)
    drawAIPathPlannerBody_004555ab:
        FSTP st(2)
    drawAIPathPlannerBody_004555ad:
        FSTP st(1)
    drawAIPathPlannerBody_004555af:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_004555b5:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_004555bb:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_004555c1:
        FXCH st(2)
    drawAIPathPlannerBody_004555c3:
        FXCH st(3)
    drawAIPathPlannerBody_004555c5:
        JMP drawAIPathPlannerBody_0045509e
    drawAIPathPlannerBody_004555ca:
        CALL aiRoadRegistry
    drawAIPathPlannerBody_004555cf:
        MOV dword ptr [ebp - 0x44], ebx
    drawAIPathPlannerBody_004555d2:
        ADD esp, -0x10
    drawAIPathPlannerBody_004555d5:
        LEA edx, [ebp - 0x68]
    drawAIPathPlannerBody_004555d8:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_004555db:
        LEA ebx, [ebp - 0x74]
    drawAIPathPlannerBody_004555de:
        MOV edi, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_004555e1:
        FSTP dword ptr [esp]
    drawAIPathPlannerBody_004555e4:
        MOV ecx, eax
    drawAIPathPlannerBody_004555e6:
        MOV dword ptr [esp + 4], edx
    drawAIPathPlannerBody_004555ea:
        MOV edx, dword ptr [edi + 0xfc8]
    drawAIPathPlannerBody_004555f0:
        MOV dword ptr [esp + 8], ebx
    drawAIPathPlannerBody_004555f4:
        MOV dword ptr [esp + 0xc], edx
    drawAIPathPlannerBody_004555f8:
        CALL WriteGameRoadFrame
    drawAIPathPlannerBody_004555fd:
        FLD dword ptr [ebp - 0x70]
    drawAIPathPlannerBody_00455600:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_00455606:
        FLD dword ptr [ebp - 0x6c]
    drawAIPathPlannerBody_00455609:
        FLD dword ptr [ebp - 0x74]
    drawAIPathPlannerBody_0045560c:
        JMP drawAIPathPlannerBody_004550b5
    drawAIPathPlannerBody_00455611:
        MOV edx, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00455614:
        CMP dword ptr [edx + 0xfc8], 0
    drawAIPathPlannerBody_0045561b:
        JLE drawAIPathPlannerBody_004552e1
    drawAIPathPlannerBody_00455621:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00455624:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_00455627:
        MOV dword ptr [ebp - 0xbc], 0xffffff00
    drawAIPathPlannerBody_00455631:
        PUSH 0xffffff00
    drawAIPathPlannerBody_00455636:
        CALL DrawAIPlannerPolyline
    drawAIPathPlannerBody_0045563b:
        JMP drawAIPathPlannerBody_00455226
    drawAIPathPlannerBody_00455640:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00455643:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_00455646:
        JMP drawAIPathPlannerBody_00455627
    drawAIPathPlannerBody_00455648:
        MOV ebx, dword ptr [ebp - 0ch]
        LEA ebx, [ebx + 4]
    drawAIPathPlannerBody_0045564b:
        LEA eax, [ebp - 0x68]
    drawAIPathPlannerBody_0045564e:
        MOV ecx, dword ptr [ebp - 0ch]
        LEA ecx, [ecx + 8]
    drawAIPathPlannerBody_00455651:
        PUSH 8
    drawAIPathPlannerBody_00455653:
        MOV edx, dword ptr [ebp - 0ch]
    drawAIPathPlannerBody_00455659:
        PUSH eax
    drawAIPathPlannerBody_0045565a:
        PUSH 0xc
    drawAIPathPlannerBody_0045565c:
        PUSH 1
    drawAIPathPlannerBody_0045565e:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 4]
        POP edx
    drawAIPathPlannerBody_00455661:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        PUSH dword ptr [edx + 12]
        POP edx
    drawAIPathPlannerBody_00455664:
        PUSH ebx
    drawAIPathPlannerBody_00455665:
        CALL aiInsertArray
    drawAIPathPlannerBody_0045566a:
        JMP drawAIPathPlannerBody_004554ec
    drawAIPathPlannerBody_0045566f:
        FSTP st(1)
    drawAIPathPlannerBody_00455671:
        FSTP st(1)
    drawAIPathPlannerBody_00455673:
        FSTP st(1)
    drawAIPathPlannerBody_00455675:
        FSTP st(0)
    drawAIPathPlannerBody_00455677:
        FLD st(0)
    drawAIPathPlannerBody_00455679:
        FLD st(1)
    drawAIPathPlannerBody_0045567b:
        FLD st(2)
    drawAIPathPlannerBody_0045567d:
        JMP drawAIPathPlannerBody_004553fe
    drawAIPathPlannerBody_00455682:
        FSTP st(3)
    drawAIPathPlannerBody_00455684:
        FSTP st(1)
    drawAIPathPlannerBody_00455686:
        FSTP st(2)
    drawAIPathPlannerBody_00455688:
        FSTP st(1)
    drawAIPathPlannerBody_0045568a:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_00455690:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_00455696:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_0045569c:
        FXCH st(2)
    drawAIPathPlannerBody_0045569e:
        FXCH st(3)
    drawAIPathPlannerBody_004556a0:
        JMP drawAIPathPlannerBody_004553ae
    drawAIPathPlannerBody_004556a5:
        CALL aiRoadRegistry
    drawAIPathPlannerBody_004556aa:
        MOV dword ptr [ebp - 0x44], ebx
    drawAIPathPlannerBody_004556ad:
        ADD esp, -0x10
    drawAIPathPlannerBody_004556b0:
        LEA edx, [ebp - 0x68]
    drawAIPathPlannerBody_004556b3:
        FILD dword ptr [ebp - 0x44]
    drawAIPathPlannerBody_004556b6:
        LEA ebx, [ebp - 0x74]
    drawAIPathPlannerBody_004556b9:
        MOV edi, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_004556bc:
        FSTP dword ptr [esp]
    drawAIPathPlannerBody_004556bf:
        MOV ecx, eax
    drawAIPathPlannerBody_004556c1:
        MOV dword ptr [esp + 4], edx
    drawAIPathPlannerBody_004556c5:
        MOV edx, dword ptr [edi + 0xfc8]
    drawAIPathPlannerBody_004556cb:
        MOV dword ptr [esp + 8], ebx
    drawAIPathPlannerBody_004556cf:
        MOV dword ptr [esp + 0xc], edx
    drawAIPathPlannerBody_004556d3:
        CALL WriteGameRoadFrame
    drawAIPathPlannerBody_004556d8:
        FLD dword ptr [ebp - 0x70]
    drawAIPathPlannerBody_004556db:
        FLD dword ptr [aiplannerLiteral_008fa2c8]
    drawAIPathPlannerBody_004556e1:
        FLD dword ptr [ebp - 0x6c]
    drawAIPathPlannerBody_004556e4:
        FLD dword ptr [ebp - 0x74]
    drawAIPathPlannerBody_004556e7:
        JMP drawAIPathPlannerBody_004553c5
    drawAIPathPlannerBody_004556ec:
        MOV eax, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_004556ef:
        MOV eax, dword ptr [eax + 0xfbc]
    drawAIPathPlannerBody_004556f5:
        MOV ecx, dword ptr [eax + 0x24]
    drawAIPathPlannerBody_004556f8:
        TEST ecx, ecx
    drawAIPathPlannerBody_004556fa:
        JE drawAIPathPlannerBody_00455704
    drawAIPathPlannerBody_004556fc:
        ADD ebx, dword ptr [ebp - 0x24]
    drawAIPathPlannerBody_004556ff:
        JMP drawAIPathPlannerBody_004552fa
    drawAIPathPlannerBody_00455704:
        MOV edx, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00455707:
        CMP dword ptr [edx + 0xfc8], 0
    drawAIPathPlannerBody_0045570e:
        JLE drawAIPathPlannerBody_004556fc
    drawAIPathPlannerBody_00455710:
        PUSH edx
        MOV edx, dword ptr [ebp - 0ch]
        MOV ecx, dword ptr [edx + 8]
        POP edx
    drawAIPathPlannerBody_00455713:
        PUSH eax
        MOV eax, dword ptr [ebp - 0ch]
        MOV edx, dword ptr [eax + 4]
        POP eax
    drawAIPathPlannerBody_00455716:
        JMP drawAIPathPlannerBody_00455627
    drawAIPathPlannerBody_0045571b:
        CALL aiRoadRegistry
    drawAIPathPlannerBody_00455720:
        MOV edx, dword ptr [ebp - 0x14]
    drawAIPathPlannerBody_00455723:
        MOV ecx, eax
    drawAIPathPlannerBody_00455725:
        PUSH dword ptr [edx + 0xfc8]
    drawAIPathPlannerBody_0045572b:
        CALL aiTrackLength
    drawAIPathPlannerBody_00455730:
        JMP drawAIPathPlannerBody_00454ec3
    }
}
}
// END AI PLANNER SOURCE KERNELS
}
