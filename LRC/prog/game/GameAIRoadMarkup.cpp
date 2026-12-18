#include "GameAIRoadMarkup.h"
#include "GameAIStrategy.h"
#include "GameAIBehavior.h"
#include "GameAISourceBindings.h"
#include "GameCarPlayerPaths.h"
#include "GameVehicleFactory.h"
#include "GameAIDebug.h"
#include "integration/GameDebugDrawing.h"
#include "car/VehicleScoreDamage.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "recovery/physical_materials.h"
#include <cstring>
#include <cmath>
#include <new>
#include <initializer_list>

namespace lrc::game {
//Definitions belong to the single native renderer adapter owned by root.
namespace {
struct RoadMarkupParameters {
    float straightCurvature, minimumStraightLength, handbrakeCurvature;
    float handbrakeExtent, handbrakeMinimumLength;
    std::int32_t jumpFilterOrder;
    float jumpHeight, jumpReserve;
};
struct RoadMarkupLifetime {
    void* first = nullptr;
    void* second = nullptr;
    ~RoadMarkupLifetime() {
        if (second) lrc_score_host::releaseAnyMemory(second);
        if (first) lrc_score_host::releaseAnyMemory(first);
    }
};
struct JumpMarkupParameters {
    NativeScoreVector first, second;
    float radius;
};
struct RoadDrawingLifetime {
    ScoreNativeTable<NativeScoreVector> points;
    ~RoadDrawingLifetime() {
        if (points.entries) points.allocator->methods->release(points.allocator, points.entries);
    }
};
NativeAIRoadMarkupCache* nativeRoadCache = nullptr;
NativeAIJumpMarkupCache* nativeJumpCache = nullptr;
void releaseTabBuffer(void* entries, NativeScoreAllocator* allocator) {
    if (entries) allocator->methods->release(allocator, entries);
}
void __cdecl destroyRoadCache() { //0045c924,three native unwind owners
    struct TabLifetime {
        ScoreNativeTable<NativeAIRoadMarkupSection>& value;
        ~TabLifetime() { releaseTabBuffer(value.entries, value.allocator); }
    };
    TabLifetime first{nativeRoadCache->groundGapSections};
    TabLifetime second{nativeRoadCache->straightSections};
    releaseTabBuffer(nativeRoadCache->handbrakeSections.entries,
        nativeRoadCache->handbrakeSections.allocator);
}
void __cdecl destroyJumpCache() { //0045c9cc,no header reset
    releaseTabBuffer(nativeJumpCache->sections.entries, nativeJumpCache->sections.allocator);
}
NativeScoreAllocator* roadMarkupScoreAllocator() { //007a7e44
    return GameFoundationBridge::Required().RequiredScoreAllocator();
}
void* __cdecl roadMarkupMemset(void* target, std::int32_t fill, std::uint32_t size) {
    return std::memset(target, fill, size); //007be020,only the memory operation
}
std::uint8_t __fastcall roadMarkupGroundTrace(const NativeScoreVector* point,
    const NativeScoreVector* direction, float* distance, std::int32_t* material) {
    return TracePhysicalGround(point, direction, distance, material); //00467c48
}
const float* __fastcall roadMarkupAutoReset(std::int32_t material) {
    return &car::VehicleScoreDamageServices::Required().materials.Material(material).autoReset;
}
std::int32_t __fastcall roadMarkupInsert(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* records, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, records, growth);
}
// BEGIN AI ROAD MARKUP SOURCE KERNELS
const std::uint32_t roadMarkupLiteral_008fa430=0x00000000u;
const std::uint32_t roadMarkupLiteral_008fa434=0x42480000u;
const std::uint32_t roadMarkupLiteral_008fa440=0x3f000000u;
const std::uint32_t roadMarkupLiteral_008fa43c=0x41200000u;
const std::uint32_t roadMarkupLiteral_008fa448=0xb8d1b717u;
const std::uint32_t roadMarkupLiteral_008fa450=0x40c00000u;
const std::uint32_t roadMarkupLiteral_008fa428=0x40000000u;
const std::uint32_t roadMarkupLiteral_008fa454=0x40400000u;
const std::uint32_t roadMarkupLiteral_008fa44c=0x3f800000u;
const std::uint32_t roadMarkupLiteral_008fa458=0x40200000u;
const std::uint32_t roadMarkupLiteral_008fa444=0xbf000000u;
__declspec(naked) void __fastcall roadMarkupBody(NativeAIRoadMarkupCache*, const RoadMarkupParameters*, RoadMarkupLifetime*) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        SUB ESP, 164h
        MOV dword ptr [ebp - 90h], EDI
        MOV dword ptr [ebp - 8ch], ESI
        MOV dword ptr [ebp - 88h], EBX
        MOV dword ptr [ebp - 34h], ECX
        MOV EAX, dword ptr [edx + 0]
        MOV dword ptr [ebp - 60], EAX
        MOV EAX, dword ptr [edx + 4]
        MOV dword ptr [ebp - 76], EAX
        MOV EAX, dword ptr [edx + 8]
        MOV dword ptr [ebp - 68], EAX
        MOV EAX, dword ptr [edx + 12]
        MOV dword ptr [ebp - 88], EAX
        MOV EAX, dword ptr [edx + 16]
        MOV dword ptr [ebp - 80], EAX
        MOV EAX, dword ptr [edx + 20]
        MOV dword ptr [ebp - 96], EAX
        MOV EAX, dword ptr [edx + 24]
        MOV dword ptr [ebp - 72], EAX
        MOV EAX, dword ptr [edx + 28]
        MOV dword ptr [ebp - 84], EAX
    roadMarkupBody_0045b39b:
        CALL aiRoadRegistry
    roadMarkupBody_0045b3a0:
        MOV dword ptr [ebp - 0x30], eax
    roadMarkupBody_0045b3a3:
        XOR eax, eax
    roadMarkupBody_0045b3a5:
        MOV ecx, dword ptr [ebp - 0x30]
    roadMarkupBody_0045b3a8:
        MOV dword ptr [ebp - 0x20], eax
    roadMarkupBody_0045b3ab:
        CALL aiRoadCount
    roadMarkupBody_0045b3b0:
        TEST eax, eax
    roadMarkupBody_0045b3b2:
        JLE roadMarkupBody_0045ba36
    roadMarkupBody_0045b3b8:
        MOV edx, dword ptr [ebp - 0x60]
    roadMarkupBody_0045b3bb:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045b3be:
        LEA ecx, [eax + 8]
    roadMarkupBody_0045b3c1:
        MOV dword ptr [ebp - 0xa0], edx
    roadMarkupBody_0045b3c7:
        LEA ebx, [eax + 4]
    roadMarkupBody_0045b3ca:
        LEA esi, [eax + 0x10]
    roadMarkupBody_0045b3cd:
        FILD dword ptr [ebp - 0xa0]
    roadMarkupBody_0045b3d3:
        LEA edi, [eax + 0x18]
    roadMarkupBody_0045b3d6:
        FSTP dword ptr [ebp - 0x5c]
    roadMarkupBody_0045b3d9:
        MOV dword ptr [ebp - 0x84], ecx
    roadMarkupBody_0045b3df:
        MOV dword ptr [ebp - 0x70], ebx
    roadMarkupBody_0045b3e2:
        LEA ecx, [eax + 0x14]
    roadMarkupBody_0045b3e5:
        MOV dword ptr [ebp - 0x7c], esi
    roadMarkupBody_0045b3e8:
        MOV dword ptr [ebp - 0x78], edi
    roadMarkupBody_0045b3eb:
        MOV dword ptr [ebp - 0x6c], ecx
    roadMarkupBody_0045b3ee:
        LEA ecx, [eax + 0x20]
    roadMarkupBody_0045b3f1:
        MOV dword ptr [ebp - 0x74], ecx
    roadMarkupBody_0045b3f4:
        LEA ecx, [eax + 0x28]
    roadMarkupBody_0045b3f7:
        LEA eax, [eax + 0x24]
    roadMarkupBody_0045b3fa:
        MOV dword ptr [ebp - 0x80], ecx
    roadMarkupBody_0045b3fd:
        MOV dword ptr [ebp - 0x68], eax
    roadMarkupBody_0045b400:
        LEA eax, [edx + edx]
    roadMarkupBody_0045b403:
        ADD eax, eax
    roadMarkupBody_0045b405:
        MOV dword ptr [ebp - 0x64], eax
    roadMarkupBody_0045b408:
        MOV dword ptr [ebp - 0xd8], 0
    roadMarkupBody_0045b412:
        MOV eax, dword ptr [ebp - 0x60]
    roadMarkupBody_0045b415:
        CMP eax, 2
    roadMarkupBody_0045b418:
        JL roadMarkupBody_0045b45d
    roadMarkupBody_0045b41e:
        CALL roadMarkupScoreAllocator
    roadMarkupBody_0045b423:
        MOV ebx, dword ptr [eax]
    roadMarkupBody_0045b425:
        MOV edx, dword ptr [ebp - 0x64]
    roadMarkupBody_0045b428:
        MOV ecx, eax
    roadMarkupBody_0045b42a:
        PUSH edx
    roadMarkupBody_0045b42b:
        CALL dword ptr [ebx + 0x10]
    roadMarkupBody_0045b42e:
        MOV dword ptr [ebp - 0xd8], eax
    roadMarkupBody_0045b434:
        MOV edx, dword ptr [ebp - 0x64]
    roadMarkupBody_0045b437:
        PUSH edx
    roadMarkupBody_0045b438:
        PUSH 0
    roadMarkupBody_0045b43a:
        PUSH eax
    roadMarkupBody_0045b43b:
        CALL roadMarkupMemset
    roadMarkupBody_0045b440:
        ADD esp, 0xc
    roadMarkupBody_0045b443:
        MOV eax, dword ptr [ebp - 0x60]
    roadMarkupBody_0045b446:
        MOV edx, 0
    roadMarkupBody_0045b44b:
        MOV dword ptr [ebp - 0xd4], eax
    roadMarkupBody_0045b451:
        MOV dword ptr [ebp - 0xd0], edx
    roadMarkupBody_0045b457:
        MOV dword ptr [ebp - 0xcc], edx
    roadMarkupBody_0045b45d:
        PUSH EAX
        PUSH EDX
        MOV EDX, dword ptr [ebp + 8]
        MOV EAX, dword ptr [ebp - 216]
        MOV dword ptr [edx + 0], EAX
        POP EDX
        POP EAX
    roadMarkupBody_0045b464:
        MOV dword ptr [ebp - 0xc8], 0
    roadMarkupBody_0045b46e:
        CALL roadMarkupScoreAllocator
    roadMarkupBody_0045b473:
        MOV edx, dword ptr [eax]
    roadMarkupBody_0045b475:
        MOV ecx, eax
    roadMarkupBody_0045b477:
        PUSH 0x28
    roadMarkupBody_0045b479:
        CALL dword ptr [edx + 0x10]
    roadMarkupBody_0045b47c:
        MOV dword ptr [ebp - 0xc8], eax
    roadMarkupBody_0045b482:
        MOV edx, 0
    roadMarkupBody_0045b487:
        MOV dword ptr [eax], edx
    roadMarkupBody_0045b489:
        MOV dword ptr [eax + 4], edx
    roadMarkupBody_0045b48c:
        MOV dword ptr [eax + 8], edx
    roadMarkupBody_0045b48f:
        MOV dword ptr [eax + 0xc], edx
    roadMarkupBody_0045b492:
        MOV dword ptr [eax + 0x10], edx
    roadMarkupBody_0045b495:
        MOV dword ptr [eax + 0x14], edx
    roadMarkupBody_0045b498:
        MOV dword ptr [eax + 0x18], edx
    roadMarkupBody_0045b49b:
        MOV dword ptr [eax + 0x1c], edx
    roadMarkupBody_0045b49e:
        MOV dword ptr [eax + 0x20], edx
    roadMarkupBody_0045b4a1:
        MOV dword ptr [eax + 0x24], edx
    roadMarkupBody_0045b4a4:
        MOV dword ptr [ebp - 0xc4], 0xa
    roadMarkupBody_0045b4ae:
        MOV eax, 0
    roadMarkupBody_0045b4b3:
        MOV dword ptr [ebp - 0xc0], eax
    roadMarkupBody_0045b4b9:
        MOV dword ptr [ebp - 0xbc], eax
    roadMarkupBody_0045b4bf:
        PUSH EAX
        PUSH EDX
        MOV EDX, dword ptr [ebp + 8]
        MOV EAX, dword ptr [ebp - 200]
        MOV dword ptr [edx + 4], EAX
        POP EDX
        POP EAX
    roadMarkupBody_0045b4c6:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b4cc:
        MOV ecx, dword ptr [ebp - 0x30]
    roadMarkupBody_0045b4cf:
        FSTP dword ptr [ebp - 0x2c]
    roadMarkupBody_0045b4d2:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b4d8:
        FSTP dword ptr [ebp - 0x28]
    roadMarkupBody_0045b4db:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b4e1:
        FSTP dword ptr [ebp - 0x24]
    roadMarkupBody_0045b4e4:
        PUSH -1
    roadMarkupBody_0045b4e6:
        CALL aiFindSpline
    roadMarkupBody_0045b4eb:
        MOV dword ptr [ebp - 0x18], eax
    roadMarkupBody_0045b4ee:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b4f4:
        MOV eax, dword ptr [ebp - 0x20]
    roadMarkupBody_0045b4f7:
        MOV ecx, dword ptr [ebp - 0x30]
    roadMarkupBody_0045b4fa:
        FSTP dword ptr [ebp - 0x14]
    roadMarkupBody_0045b4fd:
        PUSH eax
    roadMarkupBody_0045b4fe:
        CALL aiTrackLength
    roadMarkupBody_0045b503:
        FCOMP dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b509:
        FNSTSW ax
    roadMarkupBody_0045b50b:
        SAHF
    roadMarkupBody_0045b50c:
        JBE roadMarkupBody_0045b9e0
    roadMarkupBody_0045b512:
        ADD esp, -0x10
    roadMarkupBody_0045b515:
        LEA eax, [ebp - 0xfc]
    roadMarkupBody_0045b51b:
        LEA edx, [ebp - 0x108]
    roadMarkupBody_0045b521:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b524:
        MOV ebx, dword ptr [ebp - 0x20]
    roadMarkupBody_0045b527:
        MOV ecx, dword ptr [ebp - 0x30]
    roadMarkupBody_0045b52a:
        FSTP dword ptr [esp]
    roadMarkupBody_0045b52d:
        MOV dword ptr [esp + 4], eax
    roadMarkupBody_0045b531:
        MOV dword ptr [esp + 8], edx
    roadMarkupBody_0045b535:
        MOV dword ptr [esp + 0xc], ebx
    roadMarkupBody_0045b539:
        CALL WriteGameRoadFrame
    roadMarkupBody_0045b53e:
        MOV dword ptr [ebp - 0xb4], 0x42480000
    roadMarkupBody_0045b548:
        XOR eax, eax
    roadMarkupBody_0045b54a:
        LEA esi, [ebp - 0xb4]
    roadMarkupBody_0045b550:
        MOV dword ptr [ebp - 0xb0], eax
    roadMarkupBody_0045b556:
        LEA ebx, [ebp - 0xb0]
    roadMarkupBody_0045b55c:
        LEA ecx, [ebp - 0xfc]
    roadMarkupBody_0045b562:
        MOV dword ptr [ebp - 0xf0], eax
    roadMarkupBody_0045b568:
        LEA edx, [ebp - 0xf0]
    roadMarkupBody_0045b56e:
        MOV dword ptr [ebp - 0xec], 0xbf800000
    roadMarkupBody_0045b578:
        MOV dword ptr [ebp - 0xe8], eax
    roadMarkupBody_0045b57e:
        PUSH ebx
    roadMarkupBody_0045b57f:
        PUSH esi
    roadMarkupBody_0045b580:
        CALL roadMarkupGroundTrace
    roadMarkupBody_0045b585:
        MOVZX eax, al
    roadMarkupBody_0045b588:
        TEST eax, eax
    roadMarkupBody_0045b58a:
        JE roadMarkupBody_0045b5f2
    roadMarkupBody_0045b58c:
        MOV ecx, dword ptr [ebp - 0xb0]
    roadMarkupBody_0045b592:
        CALL roadMarkupAutoReset
    roadMarkupBody_0045b597:
        FLD dword ptr [eax]
    roadMarkupBody_0045b59a:
        FCOMP dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b5a0:
        FNSTSW ax
    roadMarkupBody_0045b5a2:
        SAHF
    roadMarkupBody_0045b5a3:
        JAE roadMarkupBody_0045b5f2
    roadMarkupBody_0045b5a5:
        MOV eax, dword ptr [ebp - 0xb4]
    roadMarkupBody_0045b5ab:
        MOV edx, dword ptr [ebp - 0xd8]
    roadMarkupBody_0045b5b1:
        MOV ecx, dword ptr [ebp - 0xd0]
    roadMarkupBody_0045b5b7:
        FLD dword ptr [ebp - 0xcc]
    roadMarkupBody_0045b5bd:
        FSUB dword ptr [edx + ecx*4]
    roadMarkupBody_0045b5c0:
        FADD dword ptr [ebp - 0xb4]
    roadMarkupBody_0045b5c6:
        FSTP dword ptr [ebp - 0xcc]
    roadMarkupBody_0045b5cc:
        MOV dword ptr [edx + ecx*4], eax
    roadMarkupBody_0045b5cf:
        MOV ebx, dword ptr [ebp - 0xd0]
    roadMarkupBody_0045b5d5:
        INC ebx
    roadMarkupBody_0045b5d6:
        MOV dword ptr [ebp - 0xd0], ebx
    roadMarkupBody_0045b5dc:
        MOV eax, dword ptr [ebp - 0xd4]
    roadMarkupBody_0045b5e2:
        CMP ebx, eax
    roadMarkupBody_0045b5e4:
        JL roadMarkupBody_0045b63b
    roadMarkupBody_0045b5e6:
        MOV dword ptr [ebp - 0xd0], 0
    roadMarkupBody_0045b5f0:
        JMP roadMarkupBody_0045b63b
    roadMarkupBody_0045b5f2:
        MOV eax, dword ptr [ebp - 0xd8]
    roadMarkupBody_0045b5f8:
        MOV edx, dword ptr [ebp - 0xd0]
    roadMarkupBody_0045b5fe:
        FLD dword ptr [ebp - 0xcc]
    roadMarkupBody_0045b604:
        FSUB dword ptr [eax + edx*4]
    roadMarkupBody_0045b607:
        FADD dword ptr [roadMarkupLiteral_008fa434]
    roadMarkupBody_0045b60d:
        FSTP dword ptr [ebp - 0xcc]
    roadMarkupBody_0045b613:
        MOV dword ptr [eax + edx*4], 0x42480000
    roadMarkupBody_0045b61a:
        MOV ecx, dword ptr [ebp - 0xd0]
    roadMarkupBody_0045b620:
        INC ecx
    roadMarkupBody_0045b621:
        MOV dword ptr [ebp - 0xd0], ecx
    roadMarkupBody_0045b627:
        MOV eax, dword ptr [ebp - 0xd4]
    roadMarkupBody_0045b62d:
        CMP ecx, eax
    roadMarkupBody_0045b62f:
        JL roadMarkupBody_0045b63b
    roadMarkupBody_0045b631:
        MOV dword ptr [ebp - 0xd0], 0
    roadMarkupBody_0045b63b:
        MOV dword ptr [ebp - 0x98], eax
    roadMarkupBody_0045b641:
        FILD dword ptr [ebp - 0x98]
    roadMarkupBody_0045b647:
        FDIVR dword ptr [ebp - 0xcc]
    roadMarkupBody_0045b64d:
        FCOMP dword ptr [ebp - 0x48]
    roadMarkupBody_0045b650:
        FNSTSW ax
    roadMarkupBody_0045b652:
        SAHF
    roadMarkupBody_0045b653:
        JBE roadMarkupBody_0045b669
    roadMarkupBody_0045b655:
        FLD dword ptr [ebp - 0x2c]
    roadMarkupBody_0045b658:
        FADD dword ptr [roadMarkupLiteral_008fa440]
    roadMarkupBody_0045b65e:
        FSTP dword ptr [ebp - 0x2c]
    roadMarkupBody_0045b661:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b667:
        JMP roadMarkupBody_0045b68a
    roadMarkupBody_0045b669:
        FLD dword ptr [ebp - 0x2c]
    roadMarkupBody_0045b66c:
        FCOMP dword ptr [roadMarkupLiteral_008fa43c]
    roadMarkupBody_0045b672:
        FNSTSW ax
    roadMarkupBody_0045b674:
        SAHF
    roadMarkupBody_0045b675:
        JA roadMarkupBody_0045bd57
    roadMarkupBody_0045b67b:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b681:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045b687:
        FSTP dword ptr [ebp - 0x2c]
    roadMarkupBody_0045b68a:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b68d:
        MOV eax, dword ptr [ebp - 0x18]
    roadMarkupBody_0045b690:
        MOVZX edx, byte ptr [eax + 0x14]
    roadMarkupBody_0045b694:
        TEST edx, edx
    roadMarkupBody_0045b696:
        JE roadMarkupBody_0045b6b8
    roadMarkupBody_0045b698:
        MOV edx, eax
    roadMarkupBody_0045b69a:
        FLD dword ptr [edx]
    roadMarkupBody_0045b69c:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b69f:
        FCOMP st(1)
    roadMarkupBody_0045b6a1:
        FNSTSW ax
    roadMarkupBody_0045b6a3:
        SAHF
    roadMarkupBody_0045b6a4:
        JBE roadMarkupBody_0045ba68
    roadMarkupBody_0045b6aa:
        FSUB st(1), st(0)
    roadMarkupBody_0045b6ac:
        FCOM st(1)
    roadMarkupBody_0045b6ae:
        FNSTSW ax
    roadMarkupBody_0045b6b0:
        SAHF
    roadMarkupBody_0045b6b1:
        JB roadMarkupBody_0045b6aa
    roadMarkupBody_0045b6b3:
        JMP roadMarkupBody_0045ba68
    roadMarkupBody_0045b6b8:
        FSTP st(0)
    roadMarkupBody_0045b6ba:
        MOV edx, eax
    roadMarkupBody_0045b6bc:
        FLD dword ptr [edx]
    roadMarkupBody_0045b6be:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b6c1:
        FCOMP st(1)
    roadMarkupBody_0045b6c3:
        FNSTSW ax
    roadMarkupBody_0045b6c5:
        SAHF
    roadMarkupBody_0045b6c6:
        JBE roadMarkupBody_0045b6d2
    roadMarkupBody_0045b6c8:
        FLD dword ptr [roadMarkupLiteral_008fa448]
    roadMarkupBody_0045b6ce:
        FADDP st(1), st(0)
    roadMarkupBody_0045b6d0:
        JMP roadMarkupBody_0045b6e6
    roadMarkupBody_0045b6d2:
        FSTP st(0)
    roadMarkupBody_0045b6d4:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b6d7:
        FCOM st(1)
    roadMarkupBody_0045b6d9:
        FNSTSW ax
    roadMarkupBody_0045b6db:
        SAHF
    roadMarkupBody_0045b6dc:
        FLD st(1)
    roadMarkupBody_0045b6de:
        FXCH st(1)
    roadMarkupBody_0045b6e0:
        JB roadMarkupBody_0045b6e4
    roadMarkupBody_0045b6e2:
        FST st(1)
    roadMarkupBody_0045b6e4:
        FSTP st(0)
    roadMarkupBody_0045b6e6:
        XOR edx, edx
    roadMarkupBody_0045b6e8:
        MOV eax, dword ptr [ebp - 0x18]
    roadMarkupBody_0045b6eb:
        MOV esi, dword ptr [eax + 8]
    roadMarkupBody_0045b6ee:
        MOV ecx, esi
    roadMarkupBody_0045b6f0:
        DEC ecx
    roadMarkupBody_0045b6f1:
        JNE roadMarkupBody_0045b6f8
    roadMarkupBody_0045b6f3:
        MOV ebx, dword ptr [eax + 0xc]
    roadMarkupBody_0045b6f6:
        JMP roadMarkupBody_0045b705
    roadMarkupBody_0045b6f8:
        MOV ebx, eax
    roadMarkupBody_0045b6fa:
        MOV ebx, dword ptr [ebx + 0xc]
    roadMarkupBody_0045b6fd:
        FCOM dword ptr [ebx + 4]
    roadMarkupBody_0045b700:
        FNSTSW ax
    roadMarkupBody_0045b702:
        SAHF
    roadMarkupBody_0045b703:
        JA roadMarkupBody_0045b714
    roadMarkupBody_0045b705:
        FDIV dword ptr [ebx]
    roadMarkupBody_0045b707:
        XOR ecx, ecx
    roadMarkupBody_0045b709:
        FSTP dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b70f:
        JMP roadMarkupBody_0045b7a2
    roadMarkupBody_0045b714:
        LEA edi, [esi + esi - 2]
    roadMarkupBody_0045b718:
        ADD edi, edi
    roadMarkupBody_0045b71a:
        ADD edi, edi
    roadMarkupBody_0045b71c:
        SUB edi, ecx
    roadMarkupBody_0045b71e:
        FLD dword ptr [ebx + edi*8 - 0x34]
    roadMarkupBody_0045b722:
        FCOM st(1)
    roadMarkupBody_0045b724:
        FNSTSW ax
    roadMarkupBody_0045b726:
        SAHF
    roadMarkupBody_0045b727:
        JBE roadMarkupBody_0045b78d
    roadMarkupBody_0045b729:
        FSTP st(0)
    roadMarkupBody_0045b72b:
        TEST ecx, ecx
    roadMarkupBody_0045b72d:
        JL roadMarkupBody_0045ba85
    roadMarkupBody_0045b733:
        LEA edi, [ecx + edx]
    roadMarkupBody_0045b736:
        MOV eax, edi
    roadMarkupBody_0045b738:
        SHR eax, 0x1f
    roadMarkupBody_0045b73b:
        ADD edi, eax
    roadMarkupBody_0045b73d:
        SAR edi, 1
    roadMarkupBody_0045b73f:
        LEA esi, [edi + edi]
    roadMarkupBody_0045b742:
        ADD esi, esi
    roadMarkupBody_0045b744:
        ADD esi, esi
    roadMarkupBody_0045b746:
        SUB esi, edi
    roadMarkupBody_0045b748:
        ADD esi, esi
    roadMarkupBody_0045b74a:
        ADD esi, esi
    roadMarkupBody_0045b74c:
        ADD esi, esi
    roadMarkupBody_0045b74e:
        ADD esi, ebx
    roadMarkupBody_0045b750:
        CMP edi, edx
    roadMarkupBody_0045b752:
        FLD dword ptr [esi + 4]
    roadMarkupBody_0045b755:
        JE roadMarkupBody_0045babd
    roadMarkupBody_0045b75b:
        FCOM st(1)
    roadMarkupBody_0045b75d:
        FNSTSW ax
    roadMarkupBody_0045b75f:
        SAHF
    roadMarkupBody_0045b760:
        JAE roadMarkupBody_0045b768
    roadMarkupBody_0045b762:
        FSTP st(0)
    roadMarkupBody_0045b764:
        MOV edx, edi
    roadMarkupBody_0045b766:
        JMP roadMarkupBody_0045b784
    roadMarkupBody_0045b768:
        LEA ecx, [edi + edi]
    roadMarkupBody_0045b76b:
        ADD ecx, ecx
    roadMarkupBody_0045b76d:
        ADD ecx, ecx
    roadMarkupBody_0045b76f:
        SUB ecx, edi
    roadMarkupBody_0045b771:
        FXCH st(1)
    roadMarkupBody_0045b773:
        FCOM dword ptr [ebx + ecx*8 - 0x34]
    roadMarkupBody_0045b777:
        FNSTSW ax
    roadMarkupBody_0045b779:
        SAHF
    roadMarkupBody_0045b77a:
        JAE roadMarkupBody_0045baa6
    roadMarkupBody_0045b780:
        FSTP st(1)
    roadMarkupBody_0045b782:
        MOV ecx, edi
    roadMarkupBody_0045b784:
        CMP edx, ecx
    roadMarkupBody_0045b786:
        JLE roadMarkupBody_0045b733
    roadMarkupBody_0045b788:
        JMP roadMarkupBody_0045ba85
    roadMarkupBody_0045b78d:
        LEA eax, [esi + esi - 2]
    roadMarkupBody_0045b791:
        ADD eax, eax
    roadMarkupBody_0045b793:
        ADD eax, eax
    roadMarkupBody_0045b795:
        SUB eax, ecx
    roadMarkupBody_0045b797:
        FSUBP st(1), st(0)
    roadMarkupBody_0045b799:
        FDIV dword ptr [ebx + eax*8]
    roadMarkupBody_0045b79c:
        FSTP dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b7a2:
        LEA edx, [ecx + ecx]
    roadMarkupBody_0045b7a5:
        ADD edx, edx
    roadMarkupBody_0045b7a7:
        ADD edx, edx
    roadMarkupBody_0045b7a9:
        SUB edx, ecx
    roadMarkupBody_0045b7ab:
        MOV ecx, dword ptr [ebp - 0x18]
    roadMarkupBody_0045b7ae:
        MOV eax, dword ptr [ecx + 0xc]
    roadMarkupBody_0045b7b1:
        FLD dword ptr [eax + edx*8 + 0x2c]
    roadMarkupBody_0045b7b5:
        FLD st(1)
    roadMarkupBody_0045b7b7:
        FXCH st(1)
    roadMarkupBody_0045b7b9:
        FMUL dword ptr [roadMarkupLiteral_008fa450]
    roadMarkupBody_0045b7bf:
        FLD dword ptr [eax + edx*8 + 0x30]
    roadMarkupBody_0045b7c3:
        FMUL dword ptr [roadMarkupLiteral_008fa450]
    roadMarkupBody_0045b7c9:
        FLD dword ptr [eax + edx*8 + 0x34]
    roadMarkupBody_0045b7cd:
        FMUL dword ptr [roadMarkupLiteral_008fa450]
    roadMarkupBody_0045b7d3:
        FXCH st(2)
    roadMarkupBody_0045b7d5:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b7db:
        FXCH st(1)
    roadMarkupBody_0045b7dd:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b7e3:
        FXCH st(2)
    roadMarkupBody_0045b7e5:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b7eb:
        FLD dword ptr [eax + edx*8 + 0x20]
    roadMarkupBody_0045b7ef:
        FMUL dword ptr [roadMarkupLiteral_008fa428]
    roadMarkupBody_0045b7f5:
        FLD dword ptr [eax + edx*8 + 0x24]
    roadMarkupBody_0045b7f9:
        FXCH st(1)
    roadMarkupBody_0045b7fb:
        FADDP st(3), st(0)
    roadMarkupBody_0045b7fd:
        FLD st(5)
    roadMarkupBody_0045b7ff:
        FXCH st(1)
    roadMarkupBody_0045b801:
        FMUL dword ptr [roadMarkupLiteral_008fa428]
    roadMarkupBody_0045b807:
        FADDP st(4), st(0)
    roadMarkupBody_0045b809:
        FLD dword ptr [eax + edx*8 + 0x28]
    roadMarkupBody_0045b80d:
        FMUL dword ptr [roadMarkupLiteral_008fa428]
    roadMarkupBody_0045b813:
        FADDP st(2), st(0)
    roadMarkupBody_0045b815:
        FXCH st(2)
    roadMarkupBody_0045b817:
        FSTP dword ptr [ebp - 0xe4]
    roadMarkupBody_0045b81d:
        FXCH st(2)
    roadMarkupBody_0045b81f:
        FSTP dword ptr [ebp - 0xe0]
    roadMarkupBody_0045b825:
        FXCH st(1)
    roadMarkupBody_0045b827:
        FSTP dword ptr [ebp - 0xdc]
    roadMarkupBody_0045b82d:
        FLD dword ptr [eax + edx*8 + 0x2c]
    roadMarkupBody_0045b831:
        FMUL dword ptr [roadMarkupLiteral_008fa454]
    roadMarkupBody_0045b837:
        FLD dword ptr [eax + edx*8 + 0x34]
    roadMarkupBody_0045b83b:
        FMUL dword ptr [roadMarkupLiteral_008fa454]
    roadMarkupBody_0045b841:
        FXCH st(1)
    roadMarkupBody_0045b843:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b849:
        FXCH st(1)
    roadMarkupBody_0045b84b:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b851:
        FLD dword ptr [eax + edx*8 + 0x20]
    roadMarkupBody_0045b855:
        FMUL dword ptr [roadMarkupLiteral_008fa428]
    roadMarkupBody_0045b85b:
        FLD dword ptr [eax + edx*8 + 0x28]
    roadMarkupBody_0045b85f:
        FXCH st(1)
    roadMarkupBody_0045b861:
        FADDP st(3), st(0)
    roadMarkupBody_0045b863:
        FLD st(4)
    roadMarkupBody_0045b865:
        FXCH st(1)
    roadMarkupBody_0045b867:
        FMUL dword ptr [roadMarkupLiteral_008fa428]
    roadMarkupBody_0045b86d:
        FADDP st(2), st(0)
    roadMarkupBody_0045b86f:
        FMUL st(0), st(0)
    roadMarkupBody_0045b871:
        FXCH st(2)
    roadMarkupBody_0045b873:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b879:
        FXCH st(1)
    roadMarkupBody_0045b87b:
        FMUL dword ptr [ebp - 0xb8]
    roadMarkupBody_0045b881:
        FXCH st(1)
    roadMarkupBody_0045b883:
        FADD dword ptr [eax + edx*8 + 0x14]
    roadMarkupBody_0045b887:
        FXCH st(1)
    roadMarkupBody_0045b889:
        FADD dword ptr [eax + edx*8 + 0x1c]
    roadMarkupBody_0045b88d:
        FXCH st(1)
    roadMarkupBody_0045b88f:
        FSTP dword ptr [ebp - 0xac]
    roadMarkupBody_0045b895:
        FSTP dword ptr [ebp - 0xa4]
    roadMarkupBody_0045b89b:
        FXCH st(3)
    roadMarkupBody_0045b89d:
        FST dword ptr [ebp - 0xa8]
    roadMarkupBody_0045b8a3:
        FST dword ptr [ebp - 0xe0]
    roadMarkupBody_0045b8a9:
        FLD dword ptr [ebp - 0xac]
    roadMarkupBody_0045b8af:
        FLD st(0)
    roadMarkupBody_0045b8b1:
        FMUL st(0), st(0)
    roadMarkupBody_0045b8b3:
        FLD dword ptr [ebp - 0xa4]
    roadMarkupBody_0045b8b9:
        FXCH st(6)
    roadMarkupBody_0045b8bb:
        FADDP st(1), st(0)
    roadMarkupBody_0045b8bd:
        FLD st(5)
    roadMarkupBody_0045b8bf:
        FMUL st(0), st(0)
    roadMarkupBody_0045b8c1:
        FADDP st(1), st(0)
    roadMarkupBody_0045b8c3:
        FXCH st(3)
    roadMarkupBody_0045b8c5:
        FMUL st(0), st(5)
    roadMarkupBody_0045b8c7:
        FLD dword ptr [ebp - 0xdc]
    roadMarkupBody_0045b8cd:
        FLD st(0)
    roadMarkupBody_0045b8cf:
        FMUL st(0), st(6)
    roadMarkupBody_0045b8d1:
        FSUBRP st(2), st(0)
    roadMarkupBody_0045b8d3:
        FMUL st(0), st(2)
    roadMarkupBody_0045b8d5:
        FXCH st(2)
    roadMarkupBody_0045b8d7:
        FMUL st(0), st(3)
    roadMarkupBody_0045b8d9:
        FLD dword ptr [ebp - 0xe4]
    roadMarkupBody_0045b8df:
        FMUL st(7), st(0)
    roadMarkupBody_0045b8e1:
        FXCH st(3)
    roadMarkupBody_0045b8e3:
        FSUBP st(7), st(0)
    roadMarkupBody_0045b8e5:
        FXCH st(2)
    roadMarkupBody_0045b8e7:
        FMULP st(5), st(0)
    roadMarkupBody_0045b8e9:
        FXCH st(4)
    roadMarkupBody_0045b8eb:
        FSUBP st(1), st(0)
    roadMarkupBody_0045b8ed:
        FXCH st(3)
    roadMarkupBody_0045b8ef:
        FMUL st(0), st(0)
    roadMarkupBody_0045b8f1:
        FXCH st(4)
    roadMarkupBody_0045b8f3:
        FMUL st(0), st(0)
    roadMarkupBody_0045b8f5:
        FADDP st(4), st(0)
    roadMarkupBody_0045b8f7:
        FXCH st(2)
    roadMarkupBody_0045b8f9:
        FMUL st(0), st(0)
    roadMarkupBody_0045b8fb:
        FADDP st(3), st(0)
    roadMarkupBody_0045b8fd:
        FXCH st(2)
    roadMarkupBody_0045b8ff:
        FSQRT
    roadMarkupBody_0045b901:
        FLD st(2)
    roadMarkupBody_0045b903:
        FSQRT
    roadMarkupBody_0045b905:
        FMULP st(3), st(0)
    roadMarkupBody_0045b907:
        FDIVRP st(2), st(0)
    roadMarkupBody_0045b909:
        MOV ebx, dword ptr [ebp - 0xc8]
    roadMarkupBody_0045b90f:
        MOV esi, dword ptr [ebp - 0xc0]
    roadMarkupBody_0045b915:
        FLD dword ptr [ebp - 0xbc]
    roadMarkupBody_0045b91b:
        FSUB dword ptr [ebx + esi*4]
    roadMarkupBody_0045b91e:
        FADD st(0), st(2)
    roadMarkupBody_0045b920:
        FSTP dword ptr [ebp - 0xbc]
    roadMarkupBody_0045b926:
        FXCH st(1)
    roadMarkupBody_0045b928:
        FSTP dword ptr [ebx + esi*4]
    roadMarkupBody_0045b92b:
        MOV edi, dword ptr [ebp - 0xc0]
    roadMarkupBody_0045b931:
        INC edi
    roadMarkupBody_0045b932:
        MOV dword ptr [ebp - 0xc0], edi
    roadMarkupBody_0045b938:
        MOV eax, dword ptr [ebp - 0xc4]
    roadMarkupBody_0045b93e:
        CMP edi, eax
    roadMarkupBody_0045b940:
        JL roadMarkupBody_0045b94c
    roadMarkupBody_0045b942:
        MOV dword ptr [ebp - 0xc0], 0
    roadMarkupBody_0045b94c:
        MOV dword ptr [ebp - 0x98], eax
    roadMarkupBody_0045b952:
        FILD dword ptr [ebp - 0x98]
    roadMarkupBody_0045b958:
        FDIVR dword ptr [ebp - 0xbc]
    roadMarkupBody_0045b95e:
        FST dword ptr [ebp - 0x1c]
    roadMarkupBody_0045b961:
        FCOMP dword ptr [ebp - 0x3c]
    roadMarkupBody_0045b964:
        FNSTSW ax
    roadMarkupBody_0045b966:
        SAHF
    roadMarkupBody_0045b967:
        JAE roadMarkupBody_0045b977
    roadMarkupBody_0045b969:
        FLD dword ptr [ebp - 0x28]
    roadMarkupBody_0045b96c:
        FADD dword ptr [roadMarkupLiteral_008fa440]
    roadMarkupBody_0045b972:
        FSTP dword ptr [ebp - 0x28]
    roadMarkupBody_0045b975:
        JMP roadMarkupBody_0045b989
    roadMarkupBody_0045b977:
        FLD dword ptr [ebp - 0x28]
    roadMarkupBody_0045b97a:
        FCOMP dword ptr [ebp - 0x4c]
    roadMarkupBody_0045b97d:
        FNSTSW ax
    roadMarkupBody_0045b97f:
        SAHF
    roadMarkupBody_0045b980:
        JA roadMarkupBody_0045bc18
    roadMarkupBody_0045b986:
        FST dword ptr [ebp - 0x28]
    roadMarkupBody_0045b989:
        FLD dword ptr [ebp - 0x1c]
    roadMarkupBody_0045b98c:
        FCOMP dword ptr [ebp - 0x44]
    roadMarkupBody_0045b98f:
        FNSTSW ax
    roadMarkupBody_0045b991:
        SAHF
    roadMarkupBody_0045b992:
        JBE roadMarkupBody_0045b9a6
    roadMarkupBody_0045b994:
        FSTP st(0)
    roadMarkupBody_0045b996:
        FLD dword ptr [roadMarkupLiteral_008fa440]
    roadMarkupBody_0045b99c:
        FLD dword ptr [ebp - 0x24]
    roadMarkupBody_0045b99f:
        FADD st(0), st(1)
    roadMarkupBody_0045b9a1:
        FSTP dword ptr [ebp - 0x24]
    roadMarkupBody_0045b9a4:
        JMP roadMarkupBody_0045b9be
    roadMarkupBody_0045b9a6:
        FLD dword ptr [ebp - 0x24]
    roadMarkupBody_0045b9a9:
        FCOMP dword ptr [ebp - 0x50]
    roadMarkupBody_0045b9ac:
        FNSTSW ax
    roadMarkupBody_0045b9ae:
        SAHF
    roadMarkupBody_0045b9af:
        JA roadMarkupBody_0045bad4
    roadMarkupBody_0045b9b5:
        FSTP dword ptr [ebp - 0x24]
    roadMarkupBody_0045b9b8:
        FLD dword ptr [roadMarkupLiteral_008fa440]
    roadMarkupBody_0045b9be:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b9c1:
        FADDP st(1), st(0)
    roadMarkupBody_0045b9c3:
        MOV eax, dword ptr [ebp - 0x20]
    roadMarkupBody_0045b9c6:
        FSTP dword ptr [ebp - 0x14]
    roadMarkupBody_0045b9c9:
        MOV ecx, dword ptr [ebp - 0x30]
    roadMarkupBody_0045b9cc:
        PUSH eax
    roadMarkupBody_0045b9cd:
        CALL aiTrackLength
    roadMarkupBody_0045b9d2:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045b9d5:
        FCOMPP
    roadMarkupBody_0045b9d7:
        FNSTSW ax
    roadMarkupBody_0045b9d9:
        SAHF
    roadMarkupBody_0045b9da:
        JB roadMarkupBody_0045b512
    roadMarkupBody_0045b9e0:
        PUSH EAX
        PUSH EDX
        MOV EDX, dword ptr [ebp + 8]
        MOV dword ptr [edx + 4], 0
        POP EDX
        POP EAX
    roadMarkupBody_0045b9e7:
        MOV ecx, dword ptr [ebp - 0xc8]
    roadMarkupBody_0045b9ed:
        TEST ecx, ecx
    roadMarkupBody_0045b9ef:
        JE roadMarkupBody_0045b9f6
    roadMarkupBody_0045b9f1:
        CALL lrc_score_host::releaseAnyMemory
    roadMarkupBody_0045b9f6:
        MOV dword ptr [ebp - 0xc8], 0
    roadMarkupBody_0045ba00:
        PUSH EAX
        PUSH EDX
        MOV EDX, dword ptr [ebp + 8]
        MOV dword ptr [edx + 0], 0
        POP EDX
        POP EAX
    roadMarkupBody_0045ba07:
        MOV ecx, dword ptr [ebp - 0xd8]
    roadMarkupBody_0045ba0d:
        TEST ecx, ecx
    roadMarkupBody_0045ba0f:
        JE roadMarkupBody_0045ba16
    roadMarkupBody_0045ba11:
        CALL lrc_score_host::releaseAnyMemory
    roadMarkupBody_0045ba16:
        MOV dword ptr [ebp - 0xd8], 0
    roadMarkupBody_0045ba20:
        MOV ecx, dword ptr [ebp - 0x30]
    roadMarkupBody_0045ba23:
        INC dword ptr [ebp - 0x20]
    roadMarkupBody_0045ba26:
        CALL aiRoadCount
    roadMarkupBody_0045ba2b:
        MOV edx, dword ptr [ebp - 0x20]
    roadMarkupBody_0045ba2e:
        CMP edx, eax
    roadMarkupBody_0045ba30:
        JL roadMarkupBody_0045b408
    roadMarkupBody_0045ba36:
    roadMarkupBody_0045ba3d:
    roadMarkupBody_0045ba43:
    roadMarkupBody_0045ba48:
        MOV edi, dword ptr [ebp - 0x90]
    roadMarkupBody_0045ba4e:
        MOV esi, dword ptr [ebp - 0x8c]
    roadMarkupBody_0045ba54:
        MOV ebx, dword ptr [ebp - 0x88]
    roadMarkupBody_0045ba5a:
    roadMarkupBody_0045ba5d:
    roadMarkupBody_0045ba64:
        MOV esp, ebp
    roadMarkupBody_0045ba66:
        POP ebp
    roadMarkupBody_0045ba67:
        RET 4
    roadMarkupBody_0045ba68:
        FXCH st(1)
    roadMarkupBody_0045ba6a:
        FCOM st(2)
    roadMarkupBody_0045ba6c:
        FNSTSW ax
    roadMarkupBody_0045ba6e:
        SAHF
    roadMarkupBody_0045ba6f:
        JAE roadMarkupBody_008a921a
    roadMarkupBody_0045ba75:
        FADD st(0), st(1)
    roadMarkupBody_0045ba77:
        FCOM st(2)
    roadMarkupBody_0045ba79:
        FNSTSW ax
    roadMarkupBody_0045ba7b:
        SAHF
    roadMarkupBody_0045ba7c:
        JB roadMarkupBody_0045ba75
    roadMarkupBody_0045ba7e:
        FSTP st(1)
    roadMarkupBody_0045ba80:
        JMP roadMarkupBody_0045b6e6
    roadMarkupBody_0045ba85:
        LEA eax, [ecx + ecx]
    roadMarkupBody_0045ba88:
        ADD eax, eax
    roadMarkupBody_0045ba8a:
        ADD eax, eax
    roadMarkupBody_0045ba8c:
        SUB eax, ecx
    roadMarkupBody_0045ba8e:
        FSUB dword ptr [ebx + eax*8 + 4]
    roadMarkupBody_0045ba92:
        FDIV dword ptr [ebx + eax*8]
    roadMarkupBody_0045ba95:
        FADD dword ptr [roadMarkupLiteral_008fa44c]
    roadMarkupBody_0045ba9b:
        FSTP dword ptr [ebp - 0xb8]
    roadMarkupBody_0045baa1:
        JMP roadMarkupBody_0045b7a2
    roadMarkupBody_0045baa6:
        FSUBRP st(1), st(0)
    roadMarkupBody_0045baa8:
        MOV ecx, edi
    roadMarkupBody_0045baaa:
        FDIV dword ptr [esi]
    roadMarkupBody_0045baac:
        FADD dword ptr [roadMarkupLiteral_008fa44c]
    roadMarkupBody_0045bab2:
        FSTP dword ptr [ebp - 0xb8]
    roadMarkupBody_0045bab8:
        JMP roadMarkupBody_0045b7a2
    roadMarkupBody_0045babd:
        FSUBP st(1), st(0)
    roadMarkupBody_0045babf:
        MOV ecx, edx
    roadMarkupBody_0045bac1:
        FDIV dword ptr [esi]
    roadMarkupBody_0045bac3:
        FADD dword ptr [roadMarkupLiteral_008fa44c]
    roadMarkupBody_0045bac9:
        FSTP dword ptr [ebp - 0xb8]
    roadMarkupBody_0045bacf:
        JMP roadMarkupBody_0045b7a2
    roadMarkupBody_0045bad4:
        FSTP st(0)
    roadMarkupBody_0045bad6:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045bad9:
        MOV edx, dword ptr [ebp - 0x20]
    roadMarkupBody_0045badc:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045badf:
        FSUB dword ptr [roadMarkupLiteral_008fa458]
    roadMarkupBody_0045bae5:
        MOV dword ptr [ebp - 0x12c], edx
    roadMarkupBody_0045baeb:
        FLD dword ptr [ebp - 0x24]
    roadMarkupBody_0045baee:
        FADD dword ptr [ebp - 0x58]
    roadMarkupBody_0045baf1:
        FCHS
    roadMarkupBody_0045baf3:
        FADD st(0), st(1)
    roadMarkupBody_0045baf5:
        FSTP dword ptr [ebp - 0x128]
    roadMarkupBody_0045bafb:
        FSTP dword ptr [ebp - 0x124]
    roadMarkupBody_0045bb01:
        MOV ecx, dword ptr [eax + 0x24]
    roadMarkupBody_0045bb04:
        LEA edx, [ecx + 1]
    roadMarkupBody_0045bb07:
        MOV eax, dword ptr [eax + 0x20]
    roadMarkupBody_0045bb0a:
        CMP edx, eax
    roadMarkupBody_0045bb0c:
        JG roadMarkupBody_0045bb4b
    roadMarkupBody_0045bb0e:
        ADD ecx, ecx
    roadMarkupBody_0045bb10:
        ADD ecx, ecx
    roadMarkupBody_0045bb12:
        LEA esi, [ecx + ecx]
    roadMarkupBody_0045bb15:
        ADD esi, ecx
    roadMarkupBody_0045bb17:
        MOV ecx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bb1a:
        ADD esi, dword ptr [ecx + 0x28]
    roadMarkupBody_0045bb1d:
        MOV eax, dword ptr [ebp - 0x12c]
    roadMarkupBody_0045bb23:
        MOV edx, dword ptr [ebp - 0x128]
    roadMarkupBody_0045bb29:
        MOV dword ptr [esi], eax
    roadMarkupBody_0045bb2b:
        MOV ebx, dword ptr [ebp - 0x124]
    roadMarkupBody_0045bb31:
        MOV dword ptr [esi + 4], edx
    roadMarkupBody_0045bb34:
        MOV dword ptr [esi + 8], ebx
    roadMarkupBody_0045bb37:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045bb3d:
        MOV eax, ecx
    roadMarkupBody_0045bb3f:
        MOV edx, dword ptr [eax + 0x24]
    roadMarkupBody_0045bb42:
        INC edx
    roadMarkupBody_0045bb43:
        MOV dword ptr [eax + 0x24], edx
    roadMarkupBody_0045bb46:
        JMP roadMarkupBody_0045b9b5
    roadMarkupBody_0045bb4b:
        JLE roadMarkupBody_0045bb67
    roadMarkupBody_0045bb4d:
        ADD ecx, 8
    roadMarkupBody_0045bb50:
        MOV eax, 0x80000001
    roadMarkupBody_0045bb55:
        IMUL ecx
    roadMarkupBody_0045bb57:
        ADD edx, ecx
    roadMarkupBody_0045bb59:
        SAR edx, 2
    roadMarkupBody_0045bb5c:
        SAR ecx, 0x1f
    roadMarkupBody_0045bb5f:
        SUB edx, ecx
    roadMarkupBody_0045bb61:
        ADD edx, edx
    roadMarkupBody_0045bb63:
        ADD edx, edx
    roadMarkupBody_0045bb65:
        ADD edx, edx
    roadMarkupBody_0045bb67:
        MOV ebx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bb6a:
        MOV ecx, dword ptr [ebx + 0x2c]
    roadMarkupBody_0045bb6d:
        ADD edx, edx
    roadMarkupBody_0045bb6f:
        MOV dword ptr [ebp - 0x40], ecx
    roadMarkupBody_0045bb72:
        ADD edx, edx
    roadMarkupBody_0045bb74:
        LEA eax, [edx + edx]
    roadMarkupBody_0045bb77:
        ADD eax, edx
    roadMarkupBody_0045bb79:
        MOV edx, dword ptr [ecx]
    roadMarkupBody_0045bb7b:
        PUSH eax
    roadMarkupBody_0045bb7c:
        PUSH dword ptr [ebx + 0x28]
    roadMarkupBody_0045bb7f:
        CALL dword ptr [edx + 0x20]
    roadMarkupBody_0045bb82:
        MOV dword ptr [ebp - 0x38], eax
    roadMarkupBody_0045bb85:
        MOV ecx, dword ptr [ebp - 0x40]
    roadMarkupBody_0045bb88:
        MOV edx, dword ptr [ecx]
    roadMarkupBody_0045bb8a:
        PUSH eax
    roadMarkupBody_0045bb8b:
        CALL dword ptr [edx + 8]
    roadMarkupBody_0045bb8e:
        MOV ecx, eax
    roadMarkupBody_0045bb90:
        MOV edx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045bb93:
        TEST edx, edx
    roadMarkupBody_0045bb95:
        JE roadMarkupBody_0045bbeb
    roadMarkupBody_0045bb97:
        MOV eax, 0xaaaaaaab
    roadMarkupBody_0045bb9c:
        MUL ecx
    roadMarkupBody_0045bb9e:
        SHR edx, 3
    roadMarkupBody_0045bba1:
        MOV dword ptr [ebx + 0x20], edx
    roadMarkupBody_0045bba4:
        MOV ecx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045bba7:
        MOV eax, dword ptr [ebx + 0x24]
    roadMarkupBody_0045bbaa:
        MOV dword ptr [ebx + 0x28], ecx
    roadMarkupBody_0045bbad:
        ADD eax, eax
    roadMarkupBody_0045bbaf:
        ADD eax, eax
    roadMarkupBody_0045bbb1:
        LEA ebx, [eax + eax]
    roadMarkupBody_0045bbb4:
        ADD ebx, eax
    roadMarkupBody_0045bbb6:
        MOV eax, dword ptr [ebp - 0x12c]
    roadMarkupBody_0045bbbc:
        MOV edx, dword ptr [ebp - 0x128]
    roadMarkupBody_0045bbc2:
        ADD ebx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045bbc5:
        MOV ecx, dword ptr [ebp - 0x124]
    roadMarkupBody_0045bbcb:
        MOV dword ptr [ebx], eax
    roadMarkupBody_0045bbcd:
        MOV dword ptr [ebx + 4], edx
    roadMarkupBody_0045bbd0:
        MOV dword ptr [ebx + 8], ecx
    roadMarkupBody_0045bbd3:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bbd6:
        MOV eax, dword ptr [eax + 0x24]
    roadMarkupBody_0045bbd9:
        INC eax
    roadMarkupBody_0045bbda:
        MOV edx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bbdd:
        MOV dword ptr [edx + 0x24], eax
    roadMarkupBody_0045bbe0:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045bbe6:
        JMP roadMarkupBody_0045b9b5
    roadMarkupBody_0045bbeb:
        LEA eax, [ebp - 0x12c]
    roadMarkupBody_0045bbf1:
        MOV esi, dword ptr [ebp - 0x68]
    roadMarkupBody_0045bbf4:
        PUSH 8
    roadMarkupBody_0045bbf6:
        MOV ecx, dword ptr [ebp - 0x80]
    roadMarkupBody_0045bbf9:
        PUSH eax
    roadMarkupBody_0045bbfa:
        MOV edx, dword ptr [ebp - 0x74]
    roadMarkupBody_0045bbfd:
        PUSH 0xc
    roadMarkupBody_0045bbff:
        PUSH 1
    roadMarkupBody_0045bc01:
        PUSH dword ptr [ebx + 0x24]
    roadMarkupBody_0045bc04:
        PUSH dword ptr [ebx + 0x2c]
    roadMarkupBody_0045bc07:
        PUSH esi
    roadMarkupBody_0045bc08:
        CALL roadMarkupInsert
    roadMarkupBody_0045bc0d:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045bc13:
        JMP roadMarkupBody_0045b9b5
    roadMarkupBody_0045bc18:
        FSTP st(0)
    roadMarkupBody_0045bc1a:
        FLD dword ptr [ebp - 0x14]
    roadMarkupBody_0045bc1d:
        MOV edx, dword ptr [ebp - 0x20]
    roadMarkupBody_0045bc20:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bc23:
        FSUB dword ptr [roadMarkupLiteral_008fa458]
    roadMarkupBody_0045bc29:
        MOV dword ptr [ebp - 0x120], edx
    roadMarkupBody_0045bc2f:
        FLD dword ptr [ebp - 0x28]
    roadMarkupBody_0045bc32:
        FSUBR st(0), st(1)
    roadMarkupBody_0045bc34:
        FSTP dword ptr [ebp - 0x11c]
    roadMarkupBody_0045bc3a:
        FSTP dword ptr [ebp - 0x118]
    roadMarkupBody_0045bc40:
        MOV ecx, dword ptr [eax + 0x14]
    roadMarkupBody_0045bc43:
        LEA edx, [ecx + 1]
    roadMarkupBody_0045bc46:
        MOV eax, dword ptr [eax + 0x10]
    roadMarkupBody_0045bc49:
        CMP edx, eax
    roadMarkupBody_0045bc4b:
        JG roadMarkupBody_0045bc8a
    roadMarkupBody_0045bc4d:
        ADD ecx, ecx
    roadMarkupBody_0045bc4f:
        ADD ecx, ecx
    roadMarkupBody_0045bc51:
        LEA esi, [ecx + ecx]
    roadMarkupBody_0045bc54:
        ADD esi, ecx
    roadMarkupBody_0045bc56:
        MOV ecx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bc59:
        ADD esi, dword ptr [ecx + 0x18]
    roadMarkupBody_0045bc5c:
        MOV eax, dword ptr [ebp - 0x120]
    roadMarkupBody_0045bc62:
        MOV edx, dword ptr [ebp - 0x11c]
    roadMarkupBody_0045bc68:
        MOV dword ptr [esi], eax
    roadMarkupBody_0045bc6a:
        MOV ebx, dword ptr [ebp - 0x118]
    roadMarkupBody_0045bc70:
        MOV dword ptr [esi + 4], edx
    roadMarkupBody_0045bc73:
        MOV dword ptr [esi + 8], ebx
    roadMarkupBody_0045bc76:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045bc7c:
        MOV eax, ecx
    roadMarkupBody_0045bc7e:
        MOV edx, dword ptr [eax + 0x14]
    roadMarkupBody_0045bc81:
        INC edx
    roadMarkupBody_0045bc82:
        MOV dword ptr [eax + 0x14], edx
    roadMarkupBody_0045bc85:
        JMP roadMarkupBody_0045b986
    roadMarkupBody_0045bc8a:
        JLE roadMarkupBody_0045bca6
    roadMarkupBody_0045bc8c:
        ADD ecx, 8
    roadMarkupBody_0045bc8f:
        MOV eax, 0x80000001
    roadMarkupBody_0045bc94:
        IMUL ecx
    roadMarkupBody_0045bc96:
        ADD edx, ecx
    roadMarkupBody_0045bc98:
        SAR edx, 2
    roadMarkupBody_0045bc9b:
        SAR ecx, 0x1f
    roadMarkupBody_0045bc9e:
        SUB edx, ecx
    roadMarkupBody_0045bca0:
        ADD edx, edx
    roadMarkupBody_0045bca2:
        ADD edx, edx
    roadMarkupBody_0045bca4:
        ADD edx, edx
    roadMarkupBody_0045bca6:
        MOV ebx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bca9:
        MOV ecx, dword ptr [ebx + 0x1c]
    roadMarkupBody_0045bcac:
        ADD edx, edx
    roadMarkupBody_0045bcae:
        MOV dword ptr [ebp - 0x40], ecx
    roadMarkupBody_0045bcb1:
        ADD edx, edx
    roadMarkupBody_0045bcb3:
        LEA eax, [edx + edx]
    roadMarkupBody_0045bcb6:
        ADD eax, edx
    roadMarkupBody_0045bcb8:
        MOV edx, dword ptr [ecx]
    roadMarkupBody_0045bcba:
        PUSH eax
    roadMarkupBody_0045bcbb:
        PUSH dword ptr [ebx + 0x18]
    roadMarkupBody_0045bcbe:
        CALL dword ptr [edx + 0x20]
    roadMarkupBody_0045bcc1:
        MOV dword ptr [ebp - 0x38], eax
    roadMarkupBody_0045bcc4:
        MOV ecx, dword ptr [ebp - 0x40]
    roadMarkupBody_0045bcc7:
        MOV edx, dword ptr [ecx]
    roadMarkupBody_0045bcc9:
        PUSH eax
    roadMarkupBody_0045bcca:
        CALL dword ptr [edx + 8]
    roadMarkupBody_0045bccd:
        MOV ecx, eax
    roadMarkupBody_0045bccf:
        MOV edx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045bcd2:
        TEST edx, edx
    roadMarkupBody_0045bcd4:
        JE roadMarkupBody_0045bd2a
    roadMarkupBody_0045bcd6:
        MOV eax, 0xaaaaaaab
    roadMarkupBody_0045bcdb:
        MUL ecx
    roadMarkupBody_0045bcdd:
        SHR edx, 3
    roadMarkupBody_0045bce0:
        MOV dword ptr [ebx + 0x10], edx
    roadMarkupBody_0045bce3:
        MOV ecx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045bce6:
        MOV eax, dword ptr [ebx + 0x14]
    roadMarkupBody_0045bce9:
        MOV dword ptr [ebx + 0x18], ecx
    roadMarkupBody_0045bcec:
        ADD eax, eax
    roadMarkupBody_0045bcee:
        ADD eax, eax
    roadMarkupBody_0045bcf0:
        LEA ebx, [eax + eax]
    roadMarkupBody_0045bcf3:
        ADD ebx, eax
    roadMarkupBody_0045bcf5:
        MOV eax, dword ptr [ebp - 0x120]
    roadMarkupBody_0045bcfb:
        MOV edx, dword ptr [ebp - 0x11c]
    roadMarkupBody_0045bd01:
        ADD ebx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045bd04:
        MOV ecx, dword ptr [ebp - 0x118]
    roadMarkupBody_0045bd0a:
        MOV dword ptr [ebx], eax
    roadMarkupBody_0045bd0c:
        MOV dword ptr [ebx + 4], edx
    roadMarkupBody_0045bd0f:
        MOV dword ptr [ebx + 8], ecx
    roadMarkupBody_0045bd12:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bd15:
        MOV eax, dword ptr [eax + 0x14]
    roadMarkupBody_0045bd18:
        INC eax
    roadMarkupBody_0045bd19:
        MOV edx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bd1c:
        MOV dword ptr [edx + 0x14], eax
    roadMarkupBody_0045bd1f:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045bd25:
        JMP roadMarkupBody_0045b986
    roadMarkupBody_0045bd2a:
        LEA eax, [ebp - 0x120]
    roadMarkupBody_0045bd30:
        MOV esi, dword ptr [ebp - 0x6c]
    roadMarkupBody_0045bd33:
        PUSH 8
    roadMarkupBody_0045bd35:
        MOV ecx, dword ptr [ebp - 0x78]
    roadMarkupBody_0045bd38:
        PUSH eax
    roadMarkupBody_0045bd39:
        MOV edx, dword ptr [ebp - 0x7c]
    roadMarkupBody_0045bd3c:
        PUSH 0xc
    roadMarkupBody_0045bd3e:
        PUSH 1
    roadMarkupBody_0045bd40:
        PUSH dword ptr [ebx + 0x14]
    roadMarkupBody_0045bd43:
        PUSH dword ptr [ebx + 0x1c]
    roadMarkupBody_0045bd46:
        PUSH esi
    roadMarkupBody_0045bd47:
        CALL roadMarkupInsert
    roadMarkupBody_0045bd4c:
        FLD dword ptr [roadMarkupLiteral_008fa430]
    roadMarkupBody_0045bd52:
        JMP roadMarkupBody_0045b986
    roadMarkupBody_0045bd57:
        FLD dword ptr [roadMarkupLiteral_008fa440]
    roadMarkupBody_0045bd5d:
        MOV edx, dword ptr [ebp - 0x20]
    roadMarkupBody_0045bd60:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bd63:
        FMUL dword ptr [ebp - 0x5c]
    roadMarkupBody_0045bd66:
        FMUL dword ptr [roadMarkupLiteral_008fa444]
    roadMarkupBody_0045bd6c:
        FSUB dword ptr [ebp - 0x54]
    roadMarkupBody_0045bd6f:
        FADD dword ptr [ebp - 0x14]
    roadMarkupBody_0045bd72:
        MOV dword ptr [ebp - 0x114], edx
    roadMarkupBody_0045bd78:
        FLD dword ptr [ebp - 0x2c]
    roadMarkupBody_0045bd7b:
        FSUBR st(0), st(1)
    roadMarkupBody_0045bd7d:
        FSTP dword ptr [ebp - 0x110]
    roadMarkupBody_0045bd83:
        FSTP dword ptr [ebp - 0x10c]
    roadMarkupBody_0045bd89:
        MOV ecx, dword ptr [eax + 4]
    roadMarkupBody_0045bd8c:
        LEA edx, [ecx + 1]
    roadMarkupBody_0045bd8f:
        MOV eax, dword ptr [eax]
    roadMarkupBody_0045bd91:
        CMP edx, eax
    roadMarkupBody_0045bd93:
        JG roadMarkupBody_0045bdcc
    roadMarkupBody_0045bd95:
        ADD ecx, ecx
    roadMarkupBody_0045bd97:
        ADD ecx, ecx
    roadMarkupBody_0045bd99:
        LEA esi, [ecx + ecx]
    roadMarkupBody_0045bd9c:
        ADD esi, ecx
    roadMarkupBody_0045bd9e:
        MOV ecx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bda1:
        ADD esi, dword ptr [ecx + 8]
    roadMarkupBody_0045bda4:
        MOV eax, dword ptr [ebp - 0x114]
    roadMarkupBody_0045bdaa:
        MOV edx, dword ptr [ebp - 0x110]
    roadMarkupBody_0045bdb0:
        MOV dword ptr [esi], eax
    roadMarkupBody_0045bdb2:
        MOV ebx, dword ptr [ebp - 0x10c]
    roadMarkupBody_0045bdb8:
        MOV dword ptr [esi + 4], edx
    roadMarkupBody_0045bdbb:
        MOV dword ptr [esi + 8], ebx
    roadMarkupBody_0045bdbe:
        MOV eax, ecx
    roadMarkupBody_0045bdc0:
        MOV edx, dword ptr [eax + 4]
    roadMarkupBody_0045bdc3:
        INC edx
    roadMarkupBody_0045bdc4:
        MOV dword ptr [eax + 4], edx
    roadMarkupBody_0045bdc7:
        JMP roadMarkupBody_0045b67b
    roadMarkupBody_0045bdcc:
        JLE roadMarkupBody_0045bde8
    roadMarkupBody_0045bdce:
        ADD ecx, 8
    roadMarkupBody_0045bdd1:
        MOV eax, 0x80000001
    roadMarkupBody_0045bdd6:
        IMUL ecx
    roadMarkupBody_0045bdd8:
        ADD edx, ecx
    roadMarkupBody_0045bdda:
        SAR edx, 2
    roadMarkupBody_0045bddd:
        SAR ecx, 0x1f
    roadMarkupBody_0045bde0:
        SUB edx, ecx
    roadMarkupBody_0045bde2:
        ADD edx, edx
    roadMarkupBody_0045bde4:
        ADD edx, edx
    roadMarkupBody_0045bde6:
        ADD edx, edx
    roadMarkupBody_0045bde8:
        MOV ebx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045bdeb:
        MOV ecx, dword ptr [ebx + 0xc]
    roadMarkupBody_0045bdee:
        ADD edx, edx
    roadMarkupBody_0045bdf0:
        MOV dword ptr [ebp - 0x40], ecx
    roadMarkupBody_0045bdf3:
        ADD edx, edx
    roadMarkupBody_0045bdf5:
        LEA eax, [edx + edx]
    roadMarkupBody_0045bdf8:
        ADD eax, edx
    roadMarkupBody_0045bdfa:
        MOV edx, dword ptr [ecx]
    roadMarkupBody_0045bdfc:
        PUSH eax
    roadMarkupBody_0045bdfd:
        PUSH dword ptr [ebx + 8]
    roadMarkupBody_0045be00:
        CALL dword ptr [edx + 0x20]
    roadMarkupBody_0045be03:
        MOV dword ptr [ebp - 0x38], eax
    roadMarkupBody_0045be06:
        MOV ecx, dword ptr [ebp - 0x40]
    roadMarkupBody_0045be09:
        MOV edx, dword ptr [ecx]
    roadMarkupBody_0045be0b:
        PUSH eax
    roadMarkupBody_0045be0c:
        CALL dword ptr [edx + 8]
    roadMarkupBody_0045be0f:
        MOV ecx, eax
    roadMarkupBody_0045be11:
        MOV edx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045be14:
        TEST edx, edx
    roadMarkupBody_0045be16:
        JE roadMarkupBody_0045be65
    roadMarkupBody_0045be18:
        MOV eax, 0xaaaaaaab
    roadMarkupBody_0045be1d:
        MUL ecx
    roadMarkupBody_0045be1f:
        SHR edx, 3
    roadMarkupBody_0045be22:
        MOV dword ptr [ebx], edx
    roadMarkupBody_0045be24:
        MOV ecx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045be27:
        MOV eax, dword ptr [ebx + 4]
    roadMarkupBody_0045be2a:
        MOV dword ptr [ebx + 8], ecx
    roadMarkupBody_0045be2d:
        ADD eax, eax
    roadMarkupBody_0045be2f:
        ADD eax, eax
    roadMarkupBody_0045be31:
        LEA ebx, [eax + eax]
    roadMarkupBody_0045be34:
        ADD ebx, eax
    roadMarkupBody_0045be36:
        MOV eax, dword ptr [ebp - 0x114]
    roadMarkupBody_0045be3c:
        MOV edx, dword ptr [ebp - 0x110]
    roadMarkupBody_0045be42:
        ADD ebx, dword ptr [ebp - 0x38]
    roadMarkupBody_0045be45:
        MOV ecx, dword ptr [ebp - 0x10c]
    roadMarkupBody_0045be4b:
        MOV dword ptr [ebx], eax
    roadMarkupBody_0045be4d:
        MOV dword ptr [ebx + 4], edx
    roadMarkupBody_0045be50:
        MOV dword ptr [ebx + 8], ecx
    roadMarkupBody_0045be53:
        MOV eax, dword ptr [ebp - 0x34]
    roadMarkupBody_0045be56:
        MOV eax, dword ptr [eax + 4]
    roadMarkupBody_0045be59:
        INC eax
    roadMarkupBody_0045be5a:
        MOV edx, dword ptr [ebp - 0x34]
    roadMarkupBody_0045be5d:
        MOV dword ptr [edx + 4], eax
    roadMarkupBody_0045be60:
        JMP roadMarkupBody_0045b67b
    roadMarkupBody_0045be65:
        LEA eax, [ebp - 0x114]
    roadMarkupBody_0045be6b:
        MOV edx, ebx
    roadMarkupBody_0045be6d:
        MOV ebx, dword ptr [ebp - 0x70]
    roadMarkupBody_0045be70:
        PUSH 8
    roadMarkupBody_0045be72:
        MOV ecx, dword ptr [ebp - 0x84]
    roadMarkupBody_0045be78:
        PUSH eax
    roadMarkupBody_0045be79:
        PUSH 0xc
    roadMarkupBody_0045be7b:
        PUSH 1
    roadMarkupBody_0045be7d:
        PUSH dword ptr [edx + 4]
    roadMarkupBody_0045be80:
        PUSH dword ptr [edx + 0xc]
    roadMarkupBody_0045be83:
        PUSH ebx
    roadMarkupBody_0045be84:
        CALL roadMarkupInsert
    roadMarkupBody_0045be89:
        JMP roadMarkupBody_0045b67b
    roadMarkupBody_008a921a:
        FSTP st(1)
    roadMarkupBody_008a921c:
        JMP roadMarkupBody_0045b6e6
    }
}
// END AI ROAD MARKUP SOURCE KERNELS
// BEGIN AI JUMP MARKUP SOURCE KERNELS
const std::uint32_t jumpMarkupLiteral_008fa484=0x2edbe6ffu;
const std::uint32_t jumpMarkupLiteral_008fa47c=0x00000000u;
const std::uint32_t jumpMarkupLiteral_008fa488=0x3f800000u;
__declspec(naked) void __fastcall jumpMarkupRecordBody(NativeAIJumpMarkupRecord*, const JumpMarkupParameters*) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        SUB ESP, 148h
        MOV dword ptr [ebp - 38h], EDI
        MOV dword ptr [ebp - 34h], ESI
        MOV dword ptr [ebp - 30h], EBX
        MOV dword ptr [ebp - 14h], ECX
        MOV EAX, dword ptr [edx + 0]
        MOV dword ptr [ebp - 232], EAX
        MOV EAX, dword ptr [edx + 4]
        MOV dword ptr [ebp - 228], EAX
        MOV EAX, dword ptr [edx + 8]
        MOV dword ptr [ebp - 224], EAX
        MOV EAX, dword ptr [edx + 12]
        MOV dword ptr [ebp - 220], EAX
        MOV EAX, dword ptr [edx + 16]
        MOV dword ptr [ebp - 216], EAX
        MOV EAX, dword ptr [edx + 20]
        MOV dword ptr [ebp - 212], EAX
        FLD dword ptr [edx + 24]
    jumpMarkupRecordBody_0045cbab:
        FLD dword ptr [ebp - 0xe8]
    jumpMarkupRecordBody_0045cbb1:
        MOV esi, dword ptr [ebp - 0xe8]
    jumpMarkupRecordBody_0045cbb7:
        MOV ecx, dword ptr [ebp - 0xe4]
    jumpMarkupRecordBody_0045cbbd:
        MOV dword ptr [ebp - 0xd0], esi
    jumpMarkupRecordBody_0045cbc3:
        MOV edx, dword ptr [ebp - 0xe0]
    jumpMarkupRecordBody_0045cbc9:
        MOV edi, dword ptr [ebp - 0xdc]
    jumpMarkupRecordBody_0045cbcf:
        FLD dword ptr [ebp - 0xe4]
    jumpMarkupRecordBody_0045cbd5:
        MOV eax, dword ptr [ebp - 0xd8]
    jumpMarkupRecordBody_0045cbdb:
        FST dword ptr [ebp - 0x18]
    jumpMarkupRecordBody_0045cbde:
        MOV dword ptr [ebp - 0xcc], ecx
    jumpMarkupRecordBody_0045cbe4:
        FLD dword ptr [ebp - 0xe0]
    jumpMarkupRecordBody_0045cbea:
        FST dword ptr [ebp - 0x1c]
    jumpMarkupRecordBody_0045cbed:
        MOV dword ptr [ebp - 0xc8], edx
    jumpMarkupRecordBody_0045cbf3:
        FLD dword ptr [ebp - 0xdc]
    jumpMarkupRecordBody_0045cbf9:
        FST dword ptr [ebp - 0x20]
    jumpMarkupRecordBody_0045cbfc:
        FSUB st(0), st(3)
    jumpMarkupRecordBody_0045cbfe:
        MOV dword ptr [ebp - 0xc4], edi
    jumpMarkupRecordBody_0045cc04:
        FLD dword ptr [ebp - 0xd8]
    jumpMarkupRecordBody_0045cc0a:
        FST dword ptr [ebp - 0x24]
    jumpMarkupRecordBody_0045cc0d:
        FSUBRP st(3), st(0)
    jumpMarkupRecordBody_0045cc0f:
        MOV dword ptr [ebp - 0xc0], eax
    jumpMarkupRecordBody_0045cc15:
        MOV eax, dword ptr [ebp - 0xd4]
    jumpMarkupRecordBody_0045cc1b:
        FLD st(0)
    jumpMarkupRecordBody_0045cc1d:
        FLD dword ptr [ebp - 0xd4]
    jumpMarkupRecordBody_0045cc23:
        FXCH st(1)
    jumpMarkupRecordBody_0045cc25:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045cc27:
        FLD st(4)
    jumpMarkupRecordBody_0045cc29:
        FXCH st(2)
    jumpMarkupRecordBody_0045cc2b:
        FST dword ptr [ebp - 0x28]
    jumpMarkupRecordBody_0045cc2e:
        FSUBRP st(4), st(0)
    jumpMarkupRecordBody_0045cc30:
        MOV dword ptr [ebp - 0xbc], eax
    jumpMarkupRecordBody_0045cc36:
        FXCH st(1)
    jumpMarkupRecordBody_0045cc38:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045cc3a:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045cc3c:
        FLD st(2)
    jumpMarkupRecordBody_0045cc3e:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045cc40:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045cc42:
        FLD dword ptr [jumpMarkupLiteral_008fa484]
    jumpMarkupRecordBody_0045cc48:
        FCOM st(1)
    jumpMarkupRecordBody_0045cc4a:
        FNSTSW ax
    jumpMarkupRecordBody_0045cc4c:
        SAHF
    jumpMarkupRecordBody_0045cc4d:
        JBE jumpMarkupRecordBody_0045cc51
    jumpMarkupRecordBody_0045cc4f:
        FST st(1)
    jumpMarkupRecordBody_0045cc51:
        FSTP st(0)
    jumpMarkupRecordBody_0045cc53:
        FST dword ptr [ebp - 0x64]
    jumpMarkupRecordBody_0045cc56:
        FSQRT
    jumpMarkupRecordBody_0045cc58:
        FST dword ptr [ebp - 0x68]
    jumpMarkupRecordBody_0045cc5b:
        FCOM dword ptr [jumpMarkupLiteral_008fa47c]
    jumpMarkupRecordBody_0045cc61:
        FNSTSW ax
    jumpMarkupRecordBody_0045cc63:
        SAHF
    jumpMarkupRecordBody_0045cc64:
        JE jumpMarkupRecordBody_0045d04f
    jumpMarkupRecordBody_0045cc6a:
        FDIV st(1), st(0)
    jumpMarkupRecordBody_0045cc6c:
        FDIV st(3), st(0)
    jumpMarkupRecordBody_0045cc6e:
        FDIVP st(2), st(0)
    jumpMarkupRecordBody_0045cc70:
        FST dword ptr [ebp - 0xb8]
    jumpMarkupRecordBody_0045cc76:
        FXCH st(2)
    jumpMarkupRecordBody_0045cc78:
        FST dword ptr [ebp - 0xb4]
    jumpMarkupRecordBody_0045cc7e:
        FXCH st(1)
    jumpMarkupRecordBody_0045cc80:
        FST dword ptr [ebp - 0xb0]
    jumpMarkupRecordBody_0045cc86:
        FLD st(2)
    jumpMarkupRecordBody_0045cc88:
        FCHS
    jumpMarkupRecordBody_0045cc8a:
        FLD st(2)
    jumpMarkupRecordBody_0045cc8c:
        FCHS
    jumpMarkupRecordBody_0045cc8e:
        FLD st(2)
    jumpMarkupRecordBody_0045cc90:
        FCHS
    jumpMarkupRecordBody_0045cc92:
        FXCH st(6)
    jumpMarkupRecordBody_0045cc94:
        FMULP st(2), st(0)
    jumpMarkupRecordBody_0045cc96:
        FMUL dword ptr [ebp - 0x18]
    jumpMarkupRecordBody_0045cc99:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045cc9b:
        FXCH st(4)
    jumpMarkupRecordBody_0045cc9d:
        FMUL dword ptr [ebp - 0x1c]
    jumpMarkupRecordBody_0045cca0:
        FADDP st(4), st(0)
    jumpMarkupRecordBody_0045cca2:
        FXCH st(3)
    jumpMarkupRecordBody_0045cca4:
        FSTP dword ptr [ebp - 0x60]
    jumpMarkupRecordBody_0045cca7:
        FXCH st(1)
    jumpMarkupRecordBody_0045cca9:
        FMUL dword ptr [ebp - 0x20]
    jumpMarkupRecordBody_0045ccac:
        FXCH st(1)
    jumpMarkupRecordBody_0045ccae:
        FMUL dword ptr [ebp - 0x24]
    jumpMarkupRecordBody_0045ccb1:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045ccb3:
        FXCH st(1)
    jumpMarkupRecordBody_0045ccb5:
        FMUL dword ptr [ebp - 0x28]
    jumpMarkupRecordBody_0045ccb8:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045ccba:
        FSTP dword ptr [ebp - 0x5c]
    jumpMarkupRecordBody_0045ccbd:
        FST dword ptr [ebp - 0x70]
    jumpMarkupRecordBody_0045ccc0:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045ccc2:
        FSTP dword ptr [ebp - 0x6c]
    jumpMarkupRecordBody_0045ccc5:
        MOV dword ptr [ebp - 0xac], esi
    jumpMarkupRecordBody_0045cccb:
        MOV dword ptr [ebp - 0xa8], ecx
    jumpMarkupRecordBody_0045ccd1:
        MOV dword ptr [ebp - 0xa4], edx
    jumpMarkupRecordBody_0045ccd7:
        MOV dword ptr [ebp - 0x44], esi
    jumpMarkupRecordBody_0045ccda:
        MOV edx, dword ptr [ebp - 0xa8]
    jumpMarkupRecordBody_0045cce0:
        MOV dword ptr [ebp - 0x40], edx
    jumpMarkupRecordBody_0045cce3:
        MOV ecx, dword ptr [ebp - 0xa4]
    jumpMarkupRecordBody_0045cce9:
        MOV dword ptr [ebp - 0x3c], ecx
    jumpMarkupRecordBody_0045ccec:
        MOV edi, dword ptr [ebp - 0xd8]
    jumpMarkupRecordBody_0045ccf2:
        MOV eax, dword ptr [ebp - 0xd4]
    jumpMarkupRecordBody_0045ccf8:
        MOV dword ptr [ebp - 0x50], esi
    jumpMarkupRecordBody_0045ccfb:
        MOV esi, dword ptr [ebp - 0xdc]
    jumpMarkupRecordBody_0045cd01:
        MOV dword ptr [ebp - 0x4c], edx
    jumpMarkupRecordBody_0045cd04:
        MOV dword ptr [ebp - 0x48], ecx
    jumpMarkupRecordBody_0045cd07:
        FLD dword ptr [ebp - 0xdc]
    jumpMarkupRecordBody_0045cd0d:
        MOV dword ptr [ebp - 0xa0], esi
    jumpMarkupRecordBody_0045cd13:
        FLD dword ptr [ebp - 0xd8]
    jumpMarkupRecordBody_0045cd19:
        MOV dword ptr [ebp - 0x9c], edi
    jumpMarkupRecordBody_0045cd1f:
        FLD dword ptr [ebp - 0xd4]
    jumpMarkupRecordBody_0045cd25:
        MOV dword ptr [ebp - 0x98], eax
    jumpMarkupRecordBody_0045cd2b:
        FLD dword ptr [ebp - 0xac]
    jumpMarkupRecordBody_0045cd31:
        FSUBR st(0), st(3)
    jumpMarkupRecordBody_0045cd33:
        FLD st(0)
    jumpMarkupRecordBody_0045cd35:
        FXCH st(3)
    jumpMarkupRecordBody_0045cd37:
        FSUB dword ptr [ebp - 0xa8]
    jumpMarkupRecordBody_0045cd3d:
        FXCH st(3)
    jumpMarkupRecordBody_0045cd3f:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045cd41:
        FLD st(3)
    jumpMarkupRecordBody_0045cd43:
        FXCH st(3)
    jumpMarkupRecordBody_0045cd45:
        FSUB dword ptr [ebp - 0xa4]
    jumpMarkupRecordBody_0045cd4b:
        FXCH st(3)
    jumpMarkupRecordBody_0045cd4d:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045cd4f:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045cd51:
        FXCH st(1)
    jumpMarkupRecordBody_0045cd53:
        FST dword ptr [ebp - 0x94]
    jumpMarkupRecordBody_0045cd59:
        FLD st(2)
    jumpMarkupRecordBody_0045cd5b:
        FMUL st(0), st(0)
    jumpMarkupRecordBody_0045cd5d:
        FXCH st(4)
    jumpMarkupRecordBody_0045cd5f:
        FST dword ptr [ebp - 0x90]
    jumpMarkupRecordBody_0045cd65:
        FXCH st(4)
    jumpMarkupRecordBody_0045cd67:
        FADDP st(2), st(0)
    jumpMarkupRecordBody_0045cd69:
        FXCH st(2)
    jumpMarkupRecordBody_0045cd6b:
        FST dword ptr [ebp - 0x8c]
    jumpMarkupRecordBody_0045cd71:
        FLD dword ptr [jumpMarkupLiteral_008fa484]
    jumpMarkupRecordBody_0045cd77:
        FCOM st(2)
    jumpMarkupRecordBody_0045cd79:
        FNSTSW ax
    jumpMarkupRecordBody_0045cd7b:
        SAHF
    jumpMarkupRecordBody_0045cd7c:
        JBE jumpMarkupRecordBody_0045cd80
    jumpMarkupRecordBody_0045cd7e:
        FST st(2)
    jumpMarkupRecordBody_0045cd80:
        FSTP st(0)
    jumpMarkupRecordBody_0045cd82:
        FLD st(1)
    jumpMarkupRecordBody_0045cd84:
        FSQRT
    jumpMarkupRecordBody_0045cd86:
        FXCH st(2)
    jumpMarkupRecordBody_0045cd88:
        FST dword ptr [ebp - 0x64]
    jumpMarkupRecordBody_0045cd8b:
        FXCH st(2)
    jumpMarkupRecordBody_0045cd8d:
        FST dword ptr [ebp - 0x68]
    jumpMarkupRecordBody_0045cd90:
        FCOM dword ptr [jumpMarkupLiteral_008fa47c]
    jumpMarkupRecordBody_0045cd96:
        FNSTSW ax
    jumpMarkupRecordBody_0045cd98:
        SAHF
    jumpMarkupRecordBody_0045cd99:
        JE jumpMarkupRecordBody_0045d031
    jumpMarkupRecordBody_0045cd9f:
        FLD st(3)
    jumpMarkupRecordBody_0045cda1:
        FDIV st(0), st(1)
    jumpMarkupRecordBody_0045cda3:
        FLD st(5)
    jumpMarkupRecordBody_0045cda5:
        FXCH st(1)
    jumpMarkupRecordBody_0045cda7:
        FSTP dword ptr [ebp - 0x88]
    jumpMarkupRecordBody_0045cdad:
        FDIV st(0), st(1)
    jumpMarkupRecordBody_0045cdaf:
        FXCH st(1)
    jumpMarkupRecordBody_0045cdb1:
        FDIVR st(0), st(2)
    jumpMarkupRecordBody_0045cdb3:
        FXCH st(1)
    jumpMarkupRecordBody_0045cdb5:
        FSTP dword ptr [ebp - 0x84]
    jumpMarkupRecordBody_0045cdbb:
        FSTP dword ptr [ebp - 0x80]
    jumpMarkupRecordBody_0045cdbe:
        FXCH st(1)
    jumpMarkupRecordBody_0045cdc0:
        FDIV st(2), st(0)
    jumpMarkupRecordBody_0045cdc2:
        FDIV st(3), st(0)
    jumpMarkupRecordBody_0045cdc4:
        FDIVP st(1), st(0)
    jumpMarkupRecordBody_0045cdc6:
        FXCH st(1)
    jumpMarkupRecordBody_0045cdc8:
        FSTP dword ptr [ebp - 0x7c]
    jumpMarkupRecordBody_0045cdcb:
        MOV esi, dword ptr [ebp - 0x14]
    jumpMarkupRecordBody_0045cdce:
        FXCH st(1)
    jumpMarkupRecordBody_0045cdd0:
        FSTP dword ptr [ebp - 0x78]
    jumpMarkupRecordBody_0045cdd3:
        FSTP dword ptr [ebp - 0x74]
    jumpMarkupRecordBody_0045cdd6:
        FLD dword ptr [ebp - 0x50]
    jumpMarkupRecordBody_0045cdd9:
        FCOM st(1)
    jumpMarkupRecordBody_0045cddb:
        FNSTSW ax
    jumpMarkupRecordBody_0045cddd:
        SAHF
    jumpMarkupRecordBody_0045cdde:
        FXCH st(1)
    jumpMarkupRecordBody_0045cde0:
        JBE jumpMarkupRecordBody_0045cde4
    jumpMarkupRecordBody_0045cde2:
        FST st(1)
    jumpMarkupRecordBody_0045cde4:
        FLD dword ptr [ebp - 0x44]
    jumpMarkupRecordBody_0045cde7:
        FCOM st(1)
    jumpMarkupRecordBody_0045cde9:
        FNSTSW ax
    jumpMarkupRecordBody_0045cdeb:
        SAHF
    jumpMarkupRecordBody_0045cdec:
        JB jumpMarkupRecordBody_0045cdf0
    jumpMarkupRecordBody_0045cdee:
        FST st(1)
    jumpMarkupRecordBody_0045cdf0:
        FSTP st(0)
    jumpMarkupRecordBody_0045cdf2:
        FST dword ptr [ebp - 0x44]
    jumpMarkupRecordBody_0045cdf5:
        FLD dword ptr [ebp - 0x9c]
    jumpMarkupRecordBody_0045cdfb:
        FLD dword ptr [ebp - 0x4c]
    jumpMarkupRecordBody_0045cdfe:
        FCOM st(1)
    jumpMarkupRecordBody_0045ce00:
        FNSTSW ax
    jumpMarkupRecordBody_0045ce02:
        SAHF
    jumpMarkupRecordBody_0045ce03:
        FXCH st(1)
    jumpMarkupRecordBody_0045ce05:
        JBE jumpMarkupRecordBody_0045ce09
    jumpMarkupRecordBody_0045ce07:
        FST st(1)
    jumpMarkupRecordBody_0045ce09:
        FLD dword ptr [ebp - 0x40]
    jumpMarkupRecordBody_0045ce0c:
        FCOM st(1)
    jumpMarkupRecordBody_0045ce0e:
        FNSTSW ax
    jumpMarkupRecordBody_0045ce10:
        SAHF
    jumpMarkupRecordBody_0045ce11:
        JB jumpMarkupRecordBody_0045ce15
    jumpMarkupRecordBody_0045ce13:
        FST st(1)
    jumpMarkupRecordBody_0045ce15:
        FSTP st(0)
    jumpMarkupRecordBody_0045ce17:
        FST dword ptr [ebp - 0x40]
    jumpMarkupRecordBody_0045ce1a:
        FLD dword ptr [ebp - 0x98]
    jumpMarkupRecordBody_0045ce20:
        FLD dword ptr [ebp - 0x48]
    jumpMarkupRecordBody_0045ce23:
        FCOM st(1)
    jumpMarkupRecordBody_0045ce25:
        FNSTSW ax
    jumpMarkupRecordBody_0045ce27:
        SAHF
    jumpMarkupRecordBody_0045ce28:
        FXCH st(1)
    jumpMarkupRecordBody_0045ce2a:
        JBE jumpMarkupRecordBody_0045ce2e
    jumpMarkupRecordBody_0045ce2c:
        FST st(1)
    jumpMarkupRecordBody_0045ce2e:
        FLD dword ptr [ebp - 0x3c]
    jumpMarkupRecordBody_0045ce31:
        FCOM st(1)
    jumpMarkupRecordBody_0045ce33:
        FNSTSW ax
    jumpMarkupRecordBody_0045ce35:
        SAHF
    jumpMarkupRecordBody_0045ce36:
        JB jumpMarkupRecordBody_0045ce3a
    jumpMarkupRecordBody_0045ce38:
        FST st(1)
    jumpMarkupRecordBody_0045ce3a:
        FSTP st(0)
    jumpMarkupRecordBody_0045ce3c:
        FST dword ptr [ebp - 0x3c]
    jumpMarkupRecordBody_0045ce3f:
        FLD dword ptr [ebp - 0x70]
    jumpMarkupRecordBody_0045ce42:
        FSUB st(6), st(0)
    jumpMarkupRecordBody_0045ce44:
        FSUB st(4), st(0)
    jumpMarkupRecordBody_0045ce46:
        FXCH st(6)
    jumpMarkupRecordBody_0045ce48:
        FSTP dword ptr [ebp - 0x50]
    jumpMarkupRecordBody_0045ce4b:
        FXCH st(5)
    jumpMarkupRecordBody_0045ce4d:
        FSUBP st(1), st(0)
    jumpMarkupRecordBody_0045ce4f:
        FXCH st(2)
    jumpMarkupRecordBody_0045ce51:
        FSTP dword ptr [ebp - 0x4c]
    jumpMarkupRecordBody_0045ce54:
        FXCH st(1)
    jumpMarkupRecordBody_0045ce56:
        FSTP dword ptr [ebp - 0x48]
    jumpMarkupRecordBody_0045ce59:
        FLD dword ptr [ebp - 0x70]
    jumpMarkupRecordBody_0045ce5c:
        FADD st(2), st(0)
    jumpMarkupRecordBody_0045ce5e:
        FADD st(1), st(0)
    jumpMarkupRecordBody_0045ce60:
        FXCH st(2)
    jumpMarkupRecordBody_0045ce62:
        FSTP dword ptr [ebp - 0x44]
    jumpMarkupRecordBody_0045ce65:
        FXCH st(1)
    jumpMarkupRecordBody_0045ce67:
        FADDP st(2), st(0)
    jumpMarkupRecordBody_0045ce69:
        FSTP dword ptr [ebp - 0x40]
    jumpMarkupRecordBody_0045ce6c:
        FSTP dword ptr [ebp - 0x3c]
    jumpMarkupRecordBody_0045ce6f:
        FLD dword ptr [ebp - 0x88]
    jumpMarkupRecordBody_0045ce75:
        FLD st(0)
    jumpMarkupRecordBody_0045ce77:
        FCHS
    jumpMarkupRecordBody_0045ce79:
        FLD dword ptr [ebp - 0x84]
    jumpMarkupRecordBody_0045ce7f:
        FLD st(0)
    jumpMarkupRecordBody_0045ce81:
        FCHS
    jumpMarkupRecordBody_0045ce83:
        FLD dword ptr [ebp - 0x80]
    jumpMarkupRecordBody_0045ce86:
        FLD st(0)
    jumpMarkupRecordBody_0045ce88:
        FCHS
    jumpMarkupRecordBody_0045ce8a:
        FXCH st(4)
    jumpMarkupRecordBody_0045ce8c:
        FMUL dword ptr [ebp - 0xac]
    jumpMarkupRecordBody_0045ce92:
        FXCH st(2)
    jumpMarkupRecordBody_0045ce94:
        FMUL dword ptr [ebp - 0xa8]
    jumpMarkupRecordBody_0045ce9a:
        FADDP st(2), st(0)
    jumpMarkupRecordBody_0045ce9c:
        FXCH st(3)
    jumpMarkupRecordBody_0045ce9e:
        FMUL dword ptr [ebp - 0xa4]
    jumpMarkupRecordBody_0045cea4:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045cea6:
        FSTP dword ptr [ebp - 0x58]
    jumpMarkupRecordBody_0045cea9:
        FXCH st(2)
    jumpMarkupRecordBody_0045ceab:
        FMUL dword ptr [ebp - 0xa0]
    jumpMarkupRecordBody_0045ceb1:
        FXCH st(2)
    jumpMarkupRecordBody_0045ceb3:
        FMUL dword ptr [ebp - 0x9c]
    jumpMarkupRecordBody_0045ceb9:
        FADDP st(2), st(0)
    jumpMarkupRecordBody_0045cebb:
        FMUL dword ptr [ebp - 0x98]
    jumpMarkupRecordBody_0045cec1:
        FADDP st(1), st(0)
    jumpMarkupRecordBody_0045cec3:
        FSTP dword ptr [ebp - 0x54]
    jumpMarkupRecordBody_0045cec6:
        MOV EDI, dword ptr [ebp - 14h]
        LEA ESI, [ebp - 0d0h]
        MOV ECX, 38
        REP MOVSD
        MOV EDI, dword ptr [ebp - 38h]
        MOV ESI, dword ptr [ebp - 34h]
        MOV EBX, dword ptr [ebp - 30h]
        MOV ESP, EBP
        POP EBP
        RET
    jumpMarkupRecordBody_0045d031:
        FSTP st(0)
    jumpMarkupRecordBody_0045d033:
        MOV dword ptr [ebp - 0x88], 0x3f800000
    jumpMarkupRecordBody_0045d03d:
        XOR eax, eax
    jumpMarkupRecordBody_0045d03f:
        XOR edx, edx
    jumpMarkupRecordBody_0045d041:
        MOV dword ptr [ebp - 0x84], eax
    jumpMarkupRecordBody_0045d047:
        MOV dword ptr [ebp - 0x80], edx
    jumpMarkupRecordBody_0045d04a:
        JMP jumpMarkupRecordBody_0045cdbe
    jumpMarkupRecordBody_0045d04f:
        FSTP st(1)
    jumpMarkupRecordBody_0045d051:
        FSTP st(2)
    jumpMarkupRecordBody_0045d053:
        FSTP st(1)
    jumpMarkupRecordBody_0045d055:
        FSTP st(0)
    jumpMarkupRecordBody_0045d057:
        FLD dword ptr [jumpMarkupLiteral_008fa488]
    jumpMarkupRecordBody_0045d05d:
        XOR eax, eax
    jumpMarkupRecordBody_0045d05f:
        XOR edi, edi
    jumpMarkupRecordBody_0045d061:
        MOV dword ptr [ebp - 0xb8], 0x3f800000
    jumpMarkupRecordBody_0045d06b:
        FLD dword ptr [jumpMarkupLiteral_008fa47c]
    jumpMarkupRecordBody_0045d071:
        MOV dword ptr [ebp - 0xb4], eax
    jumpMarkupRecordBody_0045d077:
        FLD dword ptr [jumpMarkupLiteral_008fa47c]
    jumpMarkupRecordBody_0045d07d:
        MOV dword ptr [ebp - 0xb0], edi
    jumpMarkupRecordBody_0045d083:
        JMP jumpMarkupRecordBody_0045cc86
    }
}
void drawRoadLayer(const ScoreNativeTable<NativeAIRoadMarkupSection>& sections,
                   ScoreNativeTable<NativeScoreVector>& points, float height, std::uint32_t color) {
    for (int i = 0; i < sections.count; ++i) {
        const auto& section = sections.entries[i];
        points.count = 0;
        auto sample = [&](float distance) {
            NativeScoreVector position{}, tangent{};
            WriteGameRoadFrame(aiRoadRegistry(), nullptr, distance, &position, &tangent, section.road);
            position.y += height;
            if (points.append(position) < 0) throw std::bad_alloc();
        };
        // Include the end exactly once, including for a zero-length interval.
        for (float distance = section.begin; distance < section.end;) {
            sample(distance);
            const auto next = double(distance) + 1;
            if (!(next < section.end) || float(next) <= distance) break;
            distance = float(next);
        }
        sample(section.end);
        DrawAIPlannerPolyline(points.entries, points.count, color);
    }
}

bool jumpInUse(const NativeAIJumpMarkupRecord& jump) {
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* player = aiActivePlayer(i);
        if (!player || !player->liveCar) continue;
        auto* car = GameCarPlayerStorage(player->liveCar);
        if ((car->methods->query(player->liveCar, 0x24f815d4u) & 0xffu) &&
            reinterpret_cast<const NativeAIPlayer*>(car)->targets.jump == &jump)
            return true;
    }
    return false;
}

void drawJumpVolume(const NativeAIJumpMarkupRecord& jump, std::uint32_t color) {
    const auto& a = jump.firstCopy;
    const auto& b = jump.secondCopy;
    const auto& axis = jump.normalizedDisplacement;
    const double radius = jump.radius;
    EngineDrawDebugSphere0067f3fc(&a, nullptr, jump.radius, color);
    EngineDrawDebugSphere0067f3fc(&b, nullptr, jump.radius, color);
    auto line = [&](const NativeScoreVector& offset) {
        EngineDrawDebugLine0067f8e8(a.x + offset.x, a.y + offset.y, a.z + offset.z,
                                    b.x + offset.x, b.y + offset.y, b.z + offset.z, color);
    };
    line({});
    // Choose a perpendicular even when the axis is parallel to X. The original
    // renderer normalizes before scaling and rounds the two axes separately.
    NativeScoreVector side = std::abs(axis.x) < .999f
        ? NativeScoreVector{0, axis.z, -axis.y} : NativeScoreVector{axis.z, 0, -axis.x};
    const double length = std::sqrt(double(side.x)*side.x + double(side.y)*side.y + double(side.z)*side.z);
    const double x = length ? float(side.x / length) * radius : 0;
    const double y = length ? float(side.y / length) * radius : 0;
    const double z = length ? float(side.z / length) * radius : 0;
    side = {float(x), float(y), float(z)};
    const double nx = y*axis.z - z*axis.y;
    const double ny = z*axis.x - x*axis.z;
    const double nz = x*axis.y - y*axis.x;
    const double magnitude = std::sqrt(nx*nx + ny*ny + nz*nz);
    NativeScoreVector up{};
    if (magnitude) {
        // Only X is kept at full precision across normalization.
        const auto scale = [&](double component) {
            return float(float(component / magnitude) * radius);
        };
        up = {scale(nx), scale(float(ny)), scale(float(nz))};
    }
    for (const auto& offset : {side, up}) {
        line(offset);
        line({-offset.x, -offset.y, -offset.z});
    }
}

// END AI JUMP MARKUP SOURCE KERNELS
void appendJumpRecord(NativeAIJumpMarkupCache& cache, const NativeAIJumpMarkupRecord& record) {
    auto& table = cache.sections;
    if (table.count + 1 > table.capacity) {
        const auto blocks = ((table.count + 8) / 8) * 8;
        auto* allocator = table.allocator;
        auto* storage = static_cast<NativeAIJumpMarkupRecord*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(blocks) * 0x98u));
        const auto bytes = allocator->methods->blockSize(allocator, storage); //also onNULL
        if (!storage) {
            roadMarkupInsert(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 0x98, &record, 8);
            return;
        }
        table.capacity = static_cast<std::int32_t>(bytes / 0x98u);
        table.entries = storage;
    }
    std::memcpy(table.entries + table.count, &record, 0x98);
    ++table.count;
}
}
void BuildAIRoadMarkup() { //0045b26c,semantic DataBlock boundary precedes native math
    foundation::DataBlock block;
    LoadActorDataBlock(block, "resources/game/ai.blk");
    const auto& values = AIBehaviorChild(block, "autoMarkup");
    RoadMarkupParameters parameters;
    parameters.straightCurvature = values.GetReal("straightCurvThreshold", 0.001f);
    parameters.minimumStraightLength = values.GetReal("minStraightLen", 20);
    parameters.handbrakeCurvature = values.GetReal("hbrCurvThreshold", 0.005f);
    parameters.handbrakeExtent = values.GetReal("hbrExtent", 20);
    parameters.handbrakeMinimumLength = values.GetReal("hbrMinLen", 5);
    parameters.jumpFilterOrder = values.GetInt("jumpFilterOrder", 5);
    parameters.jumpHeight = values.GetReal("jumpHeightVal", 2);
    parameters.jumpReserve = values.GetReal("jumpReserve", 4);
    RoadMarkupLifetime lifetime;
    roadMarkupBody(&GameAIStrategyServices::Required().state.roadMarkup,
        &parameters, &lifetime);
}
void LoadAIJumpMarkup(foundation::IniReader& reader) { //0045d088→0045ca4c
    ClearAIJumpMarkup();
    const auto* helpers = reader.GetString("aihelpers", nullptr);
    if (helpers) {
        foundation::DataBlock block;
        LoadActorDataBlock(block, helpers);
        //The original gates on FindName then visits every child, without a
        //second name comparison. A block named wallJump need not be the child.
        if (block.FindName("wallJump") >= 0) {
            for (std::int32_t index = 0; index < block.BlockCount(); ++index) {
                const auto* child = block.GetBlock(index);
                const auto first = child->GetPoint3("s", {0,0,0});
                const auto second = child->GetPoint3("t", {0,0,0});
                JumpMarkupParameters parameters{{first.x, first.y, first.z},
                    {second.x, second.y, second.z}, child->GetReal("r", 10)};
                NativeAIJumpMarkupRecord record;
                jumpMarkupRecordBody(&record, &parameters);
                appendJumpRecord(GameAIStrategyServices::Required().state.jumpMarkup, record);
            }
        }
    } //native helper DataBlock dies before IniReader section selection
    reader.SelectSection("ai");
    const auto input = ScoreIniReal(reader, "minJumpSpeed", 100);
    auto* output = &GameAIStrategyServices::Required().state.jumpMarkup.parameter;
    const std::uint32_t scale = 0x40666666u; //008fa490
    __asm {
        fld input
        fdiv dword ptr [scale]
        mov eax, output
        fstp dword ptr [eax]
    }
}
void __fastcall DrawRoadSections(const NativeAIRoadMarkupCache* cache) { //0045bf38
    RoadDrawingLifetime lifetime;
    auto& points = lifetime.points;
    points.initialize(lrc_score_host::defaultAllocator);
    drawRoadLayer(cache->groundGapSections, points, .5f, 0xff00c800u);
    drawRoadLayer(cache->straightSections, points, .8f, 0xff0000c8u);
    drawRoadLayer(cache->handbrakeSections, points, 1.1f, 0xffc80000u);
}
void __fastcall DrawJumpSections(const NativeAIJumpMarkupCache* cache) { //0045c310
    for (int i = 0; i < cache->sections.count; ++i) {
        const auto& jump = cache->sections.entries[i];
        drawJumpVolume(jump, jumpInUse(jump) ? 0xffff7800u : 0xffc8c800u);
    }
}
void DrawAIRoadMarkup() {
    DrawRoadSections(&GameAIStrategyServices::Required().state.roadMarkup);
}
void DrawAIJumpMarkup() {
    DrawJumpSections(&GameAIStrategyServices::Required().state.jumpMarkup);
}
void InitializeAIBehaviorRoadCaches() { //0045c824/0045c908
    auto& state = GameAIStrategyServices::Required().state;
    state.roadMarkupControl = 0;
    state.roadMarkupDisplay = 1;
    nativeRoadCache = &state.roadMarkup;
    nativeJumpCache = &state.jumpMarkup;
    nativeRoadCache->groundGapSections.initialize(roadMarkupScoreAllocator());
    try {
        nativeRoadCache->straightSections.initialize(roadMarkupScoreAllocator());
        try { nativeRoadCache->handbrakeSections.initialize(roadMarkupScoreAllocator()); }
        catch (...) {
            releaseTabBuffer(nativeRoadCache->straightSections.entries, nativeRoadCache->straightSections.allocator);
            throw;
        }
    } catch (...) {
        releaseTabBuffer(nativeRoadCache->groundGapSections.entries, nativeRoadCache->groundGapSections.allocator);
        throw;
    }
    aiRegisterExit(&destroyRoadCache); //original entry007be280
    nativeJumpCache->sections.initialize(roadMarkupScoreAllocator()); //preserves parameter
    aiRegisterExit(&destroyJumpCache);
}
void DestroyAIBehaviorRoadCaches() { //same order as the two CRT callbacks
    destroyJumpCache();
    destroyRoadCache();
}
void ClearAIRoadMarkup() { //0045bee0,each next data pointer is captured before zeroing
    auto& cache = GameAIStrategyServices::Required().state.roadMarkup;
    auto& first = cache.groundGapSections;
    if (first.entries) first.allocator->methods->release(first.allocator, first.entries);
    auto* secondEntries = cache.straightSections.entries;
    first.entries = nullptr; first.count = first.capacity = 0;
    auto& second = cache.straightSections;
    if (secondEntries) second.allocator->methods->release(second.allocator, secondEntries);
    auto* thirdEntries = cache.handbrakeSections.entries;
    second.entries = nullptr; second.count = second.capacity = 0;
    auto& third = cache.handbrakeSections;
    if (thirdEntries) third.allocator->methods->release(third.allocator, thirdEntries);
    third.entries = nullptr; third.count = third.capacity = 0;
}
void ClearAIJumpMarkup() { //0045ca2c,preserves header+00 and allocator+10
    auto& sections = GameAIStrategyServices::Required().state.jumpMarkup.sections;
    if (sections.entries) sections.allocator->methods->release(sections.allocator, sections.entries);
    sections.entries = nullptr; sections.count = sections.capacity = 0;
}
void ClearAIBehaviorRoadCaches() { //00450e48
    ClearAIRoadMarkup();
    ClearAIJumpMarkup();
}
}
