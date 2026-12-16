#include "GameActorBlendContext.h"
#include "GameActorLeaves.h"
#include "GameActorResources.h"
#include "GameFoundationBridge.h"
#include <cstring>
#include <cstdarg>

namespace {
void* __cdecl actorBlendZero(void* destination, std::int32_t value, std::uint32_t bytes) { //007be020
    return std::memset(destination, value, bytes);
}
void __fastcall actorBlendDiagnosticContext(const char* file, std::int32_t line) { //0079455c
    lrc::game::GameFoundationBridge::Required().Diagnostics().SetContext(file, line);
}
void __cdecl actorBlendDiagnostic(const char* format, ...) { //00794288, raw cdecl argument bridge
    std::va_list arguments;
    va_start(arguments, format);
    lrc::game::GameFoundationBridge::Required().Diagnostics().VFatal(
        0, format, reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
// BEGIN BLEND LITERALS
const std::uint64_t actorBlendLiteral_00901690=0x3f50624dd2f1a9fcull;
const std::uint32_t actorBlendLiteral_009016c0=0x00000000u;
const std::uint32_t actorBlendLiteral_009016c4=0x3f000000u;
const std::uint32_t actorBlendLiteral_009016bc=0x3f800000u;
const std::uint32_t actorBlendLiteral_009016c8=0xbf52a2d1u;
const std::uint32_t actorBlendLiteral_009016cc=0x3f15e2d1u;
const std::uint32_t actorBlendLiteral_009016d0=0xc0400000u;
const std::uint32_t actorBlendLiteral_009016d4=0x3f82be63u;
const std::uint32_t actorBlendLiteral_009016d8=0xbf758559u;
const std::uint32_t actorBlendLiteral_009016dc=0xbf0852f1u;
const std::uint64_t actorBlendLiteral_00901698=0x3fed496aa2603cacull;
const std::uint64_t actorBlendLiteral_009016a0=0x3fe4de2a2212797full;
const std::uint32_t actorBlendLiteral_009016e0=0x40000000u;
const std::uint32_t actorBlendLiteral_009016f0=0xbf000000u;
const std::uint32_t actorBlendLiteral_009016f4=0x40000000u;
const std::uint32_t actorBlendLiteral_009016ec=0x00000000u;
const std::uint32_t actorBlendLiteral_009016e4=0x00000000u;
const std::uint64_t actorBlendLiteral_009016a8=0x3f50624dd2f1a9fcull;
const std::uint32_t actorBlendLiteral_009016e8=0x3f800000u;
const char actorBlendText_009e2ef8[]="../..\\prog/engine/anim_v20\\anim_graph.cpp";
const char actorBlendText_009e2fc0[]="pos: Need to increase max anims for node %d and name=%s, j=%d, targetChN=%d: %d\n";
const char actorBlendText_009e3020[]="scl: Need to increase max anims for node %d and name=%s, j=%d, targetChN=%d: %d\n";
const char actorBlendText_009e3080[]="rot: Need to increase max anims for node %d and name=%s, j=%d, targetChN=%d: %d\n";
// END BLEND LITERALS
}

namespace lrc::game {
NativeActorBlendOwner& ActorBlendOwner(NativeActorAnimationGraph& graph) {
    return *reinterpret_cast<NativeActorBlendOwner*>(&graph.contextOwners); //observed graph+0c storage
}
void PrepareNativeActorBlend(NativeActorBlendOwner& owner) { //005a9c94, complete lazy-cache source body
    if (*reinterpret_cast<std::uint8_t*>(&owner.ready)) return;
    ClearActorNameMap(owner.names);
    for (std::int32_t at = 0; at < owner.records.count; ++at) {
        auto* record = owner.records.entries + at;
        if (record->allocation) lrc_score_host::releaseAnyMemory(record->allocation);
        record->allocation = nullptr;
        record->word04 = record->word08 = 0;
    }
    owner.records.count = 0;
    const auto wanted = owner.leaves.count;
    bool resized = wanted <= owner.records.capacity;
    if (!resized) {
        auto* allocator = owner.records.allocator;
        auto* replacement = static_cast<NativeActorGraphBuffer*>(allocator->methods->reallocate(
            allocator, owner.records.entries, static_cast<std::uint32_t>(wanted) * 0x0cu));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (replacement) {
            owner.records.capacity = static_cast<std::int32_t>(bytes / 0x0cu);
            owner.records.entries = replacement;
            resized = true;
        }
    }
    if (resized) {
        if (owner.records.count < wanted) {
            for (auto at = owner.records.count; at < wanted; ++at) {
                auto* record = owner.records.entries + at;
                if (record) { record->allocation = nullptr; record->word04 = record->word08 = 0; }
            }
        } else {
            for (auto at = wanted; at < owner.records.count; ++at) {
                auto* record = owner.records.entries + at;
                if (record->allocation) lrc_score_host::releaseAnyMemory(record->allocation);
                record->allocation = nullptr; record->word04 = record->word08 = 0;
            }
        }
        owner.records.count = wanted;
    }
    //Native frees these fields without first clearing their stored words.
    if (owner.positions) lrc_score_host::releaseAnyMemory(owner.positions);
    if (owner.scales) lrc_score_host::releaseAnyMemory(owner.scales);
    if (owner.rotations) lrc_score_host::releaseAnyMemory(owner.rotations);
    for (auto at = owner.leaves.count - 1; at >= 0; --at) {
        auto* leaf = reinterpret_cast<NativeActorBlendLeaf*>(owner.leaves.entries[at]);
        if (!leaf || !leaf->resource) continue;
        auto* resource = leaf->resource;
        auto* record = owner.records.entries + at;
        const auto positions = resource->position.count;
        const auto scales = resource->scale.count;
        const auto rotations = resource->rotation.count;
        if (record->allocation) lrc_score_host::releaseAnyMemory(record->allocation);
        auto* allocator = lrc_score_host::scoreAllocator;
        auto* ids = static_cast<std::int32_t*>(allocator->methods->allocate(allocator,
            (static_cast<std::uint32_t>(positions) + static_cast<std::uint32_t>(scales) +
             static_cast<std::uint32_t>(rotations)) * 4u));
        record->allocation = ids;
        record->word04 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(ids)) +
            static_cast<std::uint32_t>(positions) * 4u;
        record->word08 = record->word04 + static_cast<std::uint32_t>(scales) * 4u;
    }
    for (auto at = owner.leaves.count - 1; at >= 0; --at) {
        auto* leaf = reinterpret_cast<NativeActorBlendLeaf*>(owner.leaves.entries[at]);
        if (!leaf || !leaf->resource) continue;
        auto* resource = leaf->resource;
        auto* record = owner.records.entries + at;
        for (auto index = resource->position.count - 1; index >= 0; --index)
            static_cast<std::int32_t*>(record->allocation)[index] =
                AddNativeGameName(owner.names, resource->position.names[index]);
        for (auto index = resource->scale.count - 1; index >= 0; --index)
            reinterpret_cast<std::int32_t*>(static_cast<std::uintptr_t>(record->word04))[index] =
                AddNativeGameName(owner.names, resource->scale.names[index]);
        for (auto index = resource->rotation.count - 1; index >= 0; --index)
            reinterpret_cast<std::int32_t*>(static_cast<std::uintptr_t>(record->word08))[index] =
                AddNativeGameName(owner.names, resource->rotation.names[index]);
    }
    if (owner.weights) {
        auto* allocator = lrc_score_host::scoreAllocator;
        allocator->methods->release(allocator, owner.weights); //direct native slot+24
    }
    owner.weights = nullptr;
    owner.weightCount = owner.leaves.count;
    if (owner.weightCount > 0) {
        auto* allocator = lrc_score_host::scoreAllocator;
        owner.weights = static_cast<NativeActorBlendContext*>(allocator->methods->allocate(
            allocator, static_cast<std::uint32_t>(owner.weightCount) * 4u));
    }
    auto* allocator = lrc_score_host::scoreAllocator;
    owner.positions = static_cast<NativeActorBlendVectorRecord*>(allocator->methods->allocate(
        allocator, static_cast<std::uint32_t>(owner.names.count) * 0x78u));
    allocator = lrc_score_host::scoreAllocator;
    owner.scales = static_cast<NativeActorBlendVectorRecord*>(allocator->methods->allocate(
        allocator, static_cast<std::uint32_t>(owner.names.count) * 0x78u));
    allocator = lrc_score_host::scoreAllocator;
    owner.rotations = static_cast<NativeActorBlendQuaternionRecord*>(allocator->methods->allocate(
        allocator, static_cast<std::uint32_t>(owner.names.count) * 0x94u));
    std::memset(owner.positions, 0, static_cast<std::uint32_t>(owner.names.count) * 0x78u);
    std::memset(owner.scales, 0, static_cast<std::uint32_t>(owner.names.count) * 0x78u);
    for (std::int32_t at = 0; at < owner.names.count; ++at) {
        auto* record = owner.scales + at;
        record->value.x = record->value.y = record->value.z = 1.0f;
    }
    std::memset(owner.rotations, 0, static_cast<std::uint32_t>(owner.names.count) * 0x94u);
    const auto flagsWanted = owner.names.count;
    *reinterpret_cast<std::uint8_t*>(&owner.ready) = 1; //before the possibly failing flag realloc
    if (flagsWanted > owner.nodeFlags.capacity) {
        auto* flagAllocator = owner.nodeFlags.allocator;
        auto* replacement = static_cast<std::uint8_t*>(flagAllocator->methods->reallocate(
            flagAllocator, owner.nodeFlags.entries, static_cast<std::uint32_t>(flagsWanted)));
        const auto bytes = flagAllocator->methods->blockSize(flagAllocator, replacement);
        if (replacement) {
            owner.nodeFlags.capacity = static_cast<std::int32_t>(bytes);
            owner.nodeFlags.count = flagsWanted;
            owner.nodeFlags.entries = replacement;
        }
    } else owner.nodeFlags.count = flagsWanted;
    std::memset(owner.nodeFlags.entries, 0, static_cast<std::uint32_t>(owner.nodeFlags.count));
}
// BEGIN BLEND KERNELS
__declspec(naked) void __fastcall EvaluateNativeActorBlend(NativeActorBlendOwner*, void*, NativeActorAnimationState*, NativeActorAnimationNode*) { //005aa830, original complete body
    __asm {
    EvaluateNativeActorBlend_005aa830:
        PUSH ebp
    EvaluateNativeActorBlend_005aa831:
        MOV ebp, esp
    EvaluateNativeActorBlend_005aa833:
        AND esp, 0xfffffff8
    EvaluateNativeActorBlend_005aa836:
        PUSH edi
    EvaluateNativeActorBlend_005aa837:
        PUSH esi
    EvaluateNativeActorBlend_005aa838:
        PUSH ebx
    EvaluateNativeActorBlend_005aa839:
        SUB esp, 0x154
    EvaluateNativeActorBlend_005aa83f:
        MOV esi, ecx
    EvaluateNativeActorBlend_005aa841:
        MOV edi, dword ptr [esi + 0x5c]
    EvaluateNativeActorBlend_005aa844:
        MOV ebx, dword ptr [esi + 4]
    EvaluateNativeActorBlend_005aa847:
        MOV eax, dword ptr [esi + 0x24]
    EvaluateNativeActorBlend_005aa84a:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa84c:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa84e:
        PUSH eax
    EvaluateNativeActorBlend_005aa84f:
        PUSH 0
    EvaluateNativeActorBlend_005aa851:
        PUSH dword ptr [esi + 0x20]
    EvaluateNativeActorBlend_005aa854:
        CALL actorBlendZero
    EvaluateNativeActorBlend_005aa859:
        MOV eax, dword ptr [esi + 0x8c]
    EvaluateNativeActorBlend_005aa85f:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa861:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa863:
        PUSH eax
    EvaluateNativeActorBlend_005aa864:
        PUSH 0
    EvaluateNativeActorBlend_005aa866:
        PUSH dword ptr [esi + 0x88]
    EvaluateNativeActorBlend_005aa86c:
        CALL actorBlendZero
    EvaluateNativeActorBlend_005aa871:
        ADD esp, 0x18
    EvaluateNativeActorBlend_005aa874:
        MOV ecx, dword ptr [ebp + 0xc]
    EvaluateNativeActorBlend_005aa877:
        MOV eax, dword ptr [ecx]
    EvaluateNativeActorBlend_005aa879:
        PUSH dword ptr [esi + 0x20]
    EvaluateNativeActorBlend_005aa87c:
        PUSH 0x3f800000
    EvaluateNativeActorBlend_005aa881:
        PUSH dword ptr [ebp + 8]
    EvaluateNativeActorBlend_005aa884:
        CALL dword ptr [eax + 0x1c]
    EvaluateNativeActorBlend_005aa887:
        XOR eax, eax
    EvaluateNativeActorBlend_005aa889:
        TEST edi, edi
    EvaluateNativeActorBlend_005aa88b:
        JLE EvaluateNativeActorBlend_005aa903
    EvaluateNativeActorBlend_005aa88d:
        LEA edx, [eax + eax]
    EvaluateNativeActorBlend_005aa890:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa892:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa894:
        LEA ecx, [edx + edx]
    EvaluateNativeActorBlend_005aa897:
        ADD ecx, ecx
    EvaluateNativeActorBlend_005aa899:
        ADD ecx, ecx
    EvaluateNativeActorBlend_005aa89b:
        ADD ecx, ecx
    EvaluateNativeActorBlend_005aa89d:
        SUB ecx, edx
    EvaluateNativeActorBlend_005aa89f:
        LEA edx, [eax + eax*8]
    EvaluateNativeActorBlend_005aa8a2:
        LEA edx, [eax + edx*4]
    EvaluateNativeActorBlend_005aa8a5:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa8a7:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa8a9:
        MOV dword ptr [esp + 0x14], ebx
    EvaluateNativeActorBlend_005aa8ad:
        XOR ebx, ebx
    EvaluateNativeActorBlend_005aa8af:
        MOV dword ptr [esp + 0x10], edi
    EvaluateNativeActorBlend_005aa8b3:
        MOV dword ptr [esp + 0x54], eax
    EvaluateNativeActorBlend_005aa8b7:
        MOV edi, dword ptr [esi + 0x40]
    EvaluateNativeActorBlend_005aa8ba:
        XOR eax, eax
    EvaluateNativeActorBlend_005aa8bc:
        MOV dword ptr [ecx + edi + 0x74], eax
    EvaluateNativeActorBlend_005aa8c0:
        MOV edi, dword ptr [esi + 0x40]
    EvaluateNativeActorBlend_005aa8c3:
        MOV dword ptr [ecx + edi + 0x70], ebx
    EvaluateNativeActorBlend_005aa8c7:
        MOV edi, dword ptr [esi + 0x44]
    EvaluateNativeActorBlend_005aa8ca:
        MOV dword ptr [ecx + edi + 0x74], eax
    EvaluateNativeActorBlend_005aa8ce:
        MOV edi, dword ptr [esi + 0x44]
    EvaluateNativeActorBlend_005aa8d1:
        MOV dword ptr [ecx + edi + 0x70], ebx
    EvaluateNativeActorBlend_005aa8d5:
        MOV edi, dword ptr [esi + 0x48]
    EvaluateNativeActorBlend_005aa8d8:
        ADD ecx, 0x78
    EvaluateNativeActorBlend_005aa8db:
        MOV dword ptr [edx + edi + 0x90], eax
    EvaluateNativeActorBlend_005aa8e2:
        MOV eax, dword ptr [esi + 0x48]
    EvaluateNativeActorBlend_005aa8e5:
        MOV edi, dword ptr [esp + 0x10]
    EvaluateNativeActorBlend_005aa8e9:
        MOV dword ptr [edx + eax + 0x8c], ebx
    EvaluateNativeActorBlend_005aa8f0:
        ADD edx, 0x94
    EvaluateNativeActorBlend_005aa8f6:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005aa8fa:
        INC eax
    EvaluateNativeActorBlend_005aa8fb:
        CMP eax, edi
    EvaluateNativeActorBlend_005aa8fd:
        JL EvaluateNativeActorBlend_005aa8b3
    EvaluateNativeActorBlend_005aa8ff:
        MOV ebx, dword ptr [esp + 0x14]
    EvaluateNativeActorBlend_005aa903:
        XOR edx, edx
    EvaluateNativeActorBlend_005aa905:
        TEST ebx, ebx
    EvaluateNativeActorBlend_005aa907:
        JLE EvaluateNativeActorBlend_005abf5a
    EvaluateNativeActorBlend_005aa90d:
        MOV dword ptr [esp + 0x10], edi
    EvaluateNativeActorBlend_005aa911:
        MOV eax, dword ptr [esi + 8]
    EvaluateNativeActorBlend_005aa914:
        MOV ecx, dword ptr [eax + edx*4]
    EvaluateNativeActorBlend_005aa917:
        TEST ecx, ecx
    EvaluateNativeActorBlend_005aa919:
        JE EvaluateNativeActorBlend_005abf4d
    EvaluateNativeActorBlend_005aa91f:
        CMP dword ptr [ecx + 0xc], 0
    EvaluateNativeActorBlend_005aa923:
        JE EvaluateNativeActorBlend_005abf4d
    EvaluateNativeActorBlend_005aa929:
        MOV edi, dword ptr [esi + 0x20]
    EvaluateNativeActorBlend_005aa92c:
        FLD dword ptr [edi + edx*4]
    EvaluateNativeActorBlend_005aa92f:
        FCOM qword ptr [actorBlendLiteral_00901690]
    EvaluateNativeActorBlend_005aa935:
        FNSTSW ax
    EvaluateNativeActorBlend_005aa937:
        SAHF
    EvaluateNativeActorBlend_005aa938:
        JAE EvaluateNativeActorBlend_005aa941
    EvaluateNativeActorBlend_005aa93a:
        FSTP st(0)
    EvaluateNativeActorBlend_005aa93c:
        JMP EvaluateNativeActorBlend_005abf4d
    EvaluateNativeActorBlend_005aa941:
        MOV dword ptr [esp + 0x20], edx
    EvaluateNativeActorBlend_005aa945:
        MOV eax, dword ptr [ecx + 0xc]
    EvaluateNativeActorBlend_005aa948:
        MOV edi, dword ptr [ecx + 0xc]
    EvaluateNativeActorBlend_005aa94b:
        MOV dword ptr [esp + 0x34], eax
    EvaluateNativeActorBlend_005aa94f:
        LEA edx, [edx + edx]
    EvaluateNativeActorBlend_005aa952:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa954:
        MOV dword ptr [esp + 0x18], edi
    EvaluateNativeActorBlend_005aa958:
        MOV edi, dword ptr [ecx + 0xc]
    EvaluateNativeActorBlend_005aa95b:
        MOV ecx, dword ptr [ecx + 0x18]
    EvaluateNativeActorBlend_005aa95e:
        MOV dword ptr [esp + 0x1c], edi
    EvaluateNativeActorBlend_005aa962:
        LEA edi, [edx + edx]
    EvaluateNativeActorBlend_005aa965:
        ADD edi, edx
    EvaluateNativeActorBlend_005aa967:
        MOV dword ptr [esp + 0x2c], edi
    EvaluateNativeActorBlend_005aa96b:
        MOV edx, dword ptr [esi + 0x18]
    EvaluateNativeActorBlend_005aa96e:
        XOR edi, edi
    EvaluateNativeActorBlend_005aa970:
        MOV dword ptr [esp + 0x28], edx
    EvaluateNativeActorBlend_005aa974:
        MOV edx, dword ptr [esp + 0x20]
    EvaluateNativeActorBlend_005aa978:
        MOV dword ptr [esp + 0x30], ecx
    EvaluateNativeActorBlend_005aa97c:
        MOV ecx, dword ptr [eax + 0x30]
    EvaluateNativeActorBlend_005aa97f:
        TEST ecx, ecx
    EvaluateNativeActorBlend_005aa981:
        JLE EvaluateNativeActorBlend_005aabf7
    EvaluateNativeActorBlend_005aa987:
        MOV dword ptr [esp + 0x20], edx
    EvaluateNativeActorBlend_005aa98b:
        MOV dword ptr [esp + 0x14], ebx
    EvaluateNativeActorBlend_005aa98f:
        MOV dword ptr [esp + 0x24], esi
    EvaluateNativeActorBlend_005aa993:
        FSTP dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aa997:
        MOV edx, dword ptr [esp + 0x28]
    EvaluateNativeActorBlend_005aa99b:
        MOV eax, dword ptr [esp + 0x2c]
    EvaluateNativeActorBlend_005aa99f:
        MOV ebx, dword ptr [eax + edx]
    EvaluateNativeActorBlend_005aa9a2:
        MOV ebx, dword ptr [ebx + edi*4]
    EvaluateNativeActorBlend_005aa9a5:
        TEST ebx, ebx
    EvaluateNativeActorBlend_005aa9a7:
        JL EvaluateNativeActorBlend_005aabde
    EvaluateNativeActorBlend_005aa9ad:
        MOV edx, dword ptr [esp + 0x34]
    EvaluateNativeActorBlend_005aa9b1:
        MOV esi, dword ptr [edx + 0x38]
    EvaluateNativeActorBlend_005aa9b4:
        FLD dword ptr [esi + edi*4]
    EvaluateNativeActorBlend_005aa9b7:
        FMUL dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aa9bb:
        FST dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005aa9bf:
        FCOMP qword ptr [actorBlendLiteral_00901690]
    EvaluateNativeActorBlend_005aa9c5:
        FNSTSW ax
    EvaluateNativeActorBlend_005aa9c7:
        SAHF
    EvaluateNativeActorBlend_005aa9c8:
        JB EvaluateNativeActorBlend_005aabde
    EvaluateNativeActorBlend_005aa9ce:
        LEA edx, [edi + edi]
    EvaluateNativeActorBlend_005aa9d1:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa9d3:
        LEA esi, [edx + edx]
    EvaluateNativeActorBlend_005aa9d6:
        ADD esi, edx
    EvaluateNativeActorBlend_005aa9d8:
        MOV ecx, dword ptr [esp + 0x34]
    EvaluateNativeActorBlend_005aa9dc:
        MOV eax, dword ptr [ecx + 0x2c]
    EvaluateNativeActorBlend_005aa9df:
        MOV dword ptr [esp + 0x48], eax
    EvaluateNativeActorBlend_005aa9e3:
        LEA edx, [ebx + ebx]
    EvaluateNativeActorBlend_005aa9e6:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa9e8:
        ADD edx, edx
    EvaluateNativeActorBlend_005aa9ea:
        LEA eax, [edx + edx]
    EvaluateNativeActorBlend_005aa9ed:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa9ef:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa9f1:
        ADD eax, eax
    EvaluateNativeActorBlend_005aa9f3:
        SUB eax, edx
    EvaluateNativeActorBlend_005aa9f5:
        MOV dword ptr [esp + 0x44], eax
    EvaluateNativeActorBlend_005aa9f9:
        MOV edx, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005aa9fd:
        MOV edx, dword ptr [edx + 0x40]
    EvaluateNativeActorBlend_005aaa00:
        MOV dword ptr [esp + 0x40], edx
    EvaluateNativeActorBlend_005aaa04:
        LEA eax, [edx + eax]
    EvaluateNativeActorBlend_005aaa07:
        MOV edx, dword ptr [eax + 0x74]
    EvaluateNativeActorBlend_005aaa0a:
        MOV dword ptr [esp + 0x3c], eax
    EvaluateNativeActorBlend_005aaa0e:
        CMP edx, 7
    EvaluateNativeActorBlend_005aaa11:
        JGE EvaluateNativeActorBlend_005acc02
    EvaluateNativeActorBlend_005aaa17:
        MOV eax, dword ptr [esp + 0x3c]
    EvaluateNativeActorBlend_005aaa1b:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005aaa1f:
        FSTP dword ptr [eax + edx*4 + 0x54]
    EvaluateNativeActorBlend_005aaa23:
        MOV edx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005aaa27:
        MOV ebx, dword ptr [esi + edx + 8]
    EvaluateNativeActorBlend_005aaa2b:
        CMP ebx, 1
    EvaluateNativeActorBlend_005aaa2e:
        JE EvaluateNativeActorBlend_005acbdb
    EvaluateNativeActorBlend_005aaa34:
        MOV ecx, edx
    EvaluateNativeActorBlend_005aaa36:
        MOV ecx, dword ptr [esi + ecx + 4]
    EvaluateNativeActorBlend_005aaa3a:
        MOV eax, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aaa3e:
        CMP eax, dword ptr [ecx]
    EvaluateNativeActorBlend_005aaa40:
        JLE EvaluateNativeActorBlend_005aab6c
    EvaluateNativeActorBlend_005aaa46:
        CMP eax, dword ptr [ecx + ebx*4 - 4]
    EvaluateNativeActorBlend_005aaa4a:
        JGE EvaluateNativeActorBlend_005aab3d
    EvaluateNativeActorBlend_005aaa50:
        XOR edx, edx
    EvaluateNativeActorBlend_005aaa52:
        LEA eax, [ebx - 1]
    EvaluateNativeActorBlend_005aaa55:
        DEC ebx
    EvaluateNativeActorBlend_005aaa56:
        CMP ebx, 1
    EvaluateNativeActorBlend_005aaa59:
        JLE EvaluateNativeActorBlend_005aaa97
    EvaluateNativeActorBlend_005aaa5b:
        MOV dword ptr [esp + 0x54], esi
    EvaluateNativeActorBlend_005aaa5f:
        MOV esi, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aaa63:
        MOV dword ptr [esp + 0x50], edi
    EvaluateNativeActorBlend_005aaa67:
        LEA ebx, [eax + edx]
    EvaluateNativeActorBlend_005aaa6a:
        MOV edi, ebx
    EvaluateNativeActorBlend_005aaa6c:
        SHR edi, 0x1f
    EvaluateNativeActorBlend_005aaa6f:
        ADD ebx, edi
    EvaluateNativeActorBlend_005aaa71:
        SAR ebx, 1
    EvaluateNativeActorBlend_005aaa73:
        MOV edi, dword ptr [ecx + ebx*4]
    EvaluateNativeActorBlend_005aaa76:
        CMP edi, esi
    EvaluateNativeActorBlend_005aaa78:
        JE EvaluateNativeActorBlend_005aca28
    EvaluateNativeActorBlend_005aaa7e:
        JGE EvaluateNativeActorBlend_005aaa84
    EvaluateNativeActorBlend_005aaa80:
        MOV edx, ebx
    EvaluateNativeActorBlend_005aaa82:
        JMP EvaluateNativeActorBlend_005aaa86
    EvaluateNativeActorBlend_005aaa84:
        MOV eax, ebx
    EvaluateNativeActorBlend_005aaa86:
        MOV ebx, eax
    EvaluateNativeActorBlend_005aaa88:
        SUB ebx, edx
    EvaluateNativeActorBlend_005aaa8a:
        CMP ebx, 1
    EvaluateNativeActorBlend_005aaa8d:
        JG EvaluateNativeActorBlend_005aaa67
    EvaluateNativeActorBlend_005aaa8f:
        MOV esi, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005aaa93:
        MOV edi, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005aaa97:
        MOV dword ptr [esp + 0x50], edi
    EvaluateNativeActorBlend_005aaa9b:
        LEA ebx, [edx + edx]
    EvaluateNativeActorBlend_005aaa9e:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005aaaa0:
        SUB ebx, edx
    EvaluateNativeActorBlend_005aaaa2:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005aaaa4:
        MOV edi, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005aaaa8:
        MOV esi, dword ptr [esi + edi]
    EvaluateNativeActorBlend_005aaaab:
        MOV edx, dword ptr [ecx + edx*4]
    EvaluateNativeActorBlend_005aaaae:
        MOV edi, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aaab2:
        FLD dword ptr [esi + ebx*8 + 0x24]
    EvaluateNativeActorBlend_005aaab6:
        SUB edi, edx
    EvaluateNativeActorBlend_005aaab8:
        FLD dword ptr [esi + ebx*8 + 0x28]
    EvaluateNativeActorBlend_005aaabc:
        MOV eax, dword ptr [ecx + eax*4]
    EvaluateNativeActorBlend_005aaabf:
        SUB eax, edx
    EvaluateNativeActorBlend_005aaac1:
        FLD dword ptr [esi + ebx*8 + 0x2c]
    EvaluateNativeActorBlend_005aaac5:
        MOV dword ptr [esp], edi
    EvaluateNativeActorBlend_005aaac8:
        FILD dword ptr [esp]
    EvaluateNativeActorBlend_005aaacb:
        MOV edi, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005aaacf:
        MOV dword ptr [esp + 8], eax
    EvaluateNativeActorBlend_005aaad3:
        FILD dword ptr [esp + 8]
    EvaluateNativeActorBlend_005aaad7:
        FDIVP st(1), st(0)
    EvaluateNativeActorBlend_005aaad9:
        FMUL st(3), st(0)
    EvaluateNativeActorBlend_005aaadb:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005aaadd:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005aaadf:
        FXCH st(3)
    EvaluateNativeActorBlend_005aaae1:
        FADD dword ptr [esi + ebx*8 + 0x18]
    EvaluateNativeActorBlend_005aaae5:
        FXCH st(2)
    EvaluateNativeActorBlend_005aaae7:
        FADD dword ptr [esi + ebx*8 + 0x1c]
    EvaluateNativeActorBlend_005aaaeb:
        FXCH st(2)
    EvaluateNativeActorBlend_005aaaed:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aaaef:
        FXCH st(2)
    EvaluateNativeActorBlend_005aaaf1:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aaaf3:
        FXCH st(1)
    EvaluateNativeActorBlend_005aaaf5:
        FADD dword ptr [esi + ebx*8 + 0x20]
    EvaluateNativeActorBlend_005aaaf9:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aaafb:
        FXCH st(2)
    EvaluateNativeActorBlend_005aaafd:
        FADD dword ptr [esi + ebx*8 + 0xc]
    EvaluateNativeActorBlend_005aab01:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aab03:
        FXCH st(1)
    EvaluateNativeActorBlend_005aab05:
        FADD dword ptr [esi + ebx*8 + 0x10]
    EvaluateNativeActorBlend_005aab09:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aab0b:
        FXCH st(2)
    EvaluateNativeActorBlend_005aab0d:
        FADD dword ptr [esi + ebx*8 + 0x14]
    EvaluateNativeActorBlend_005aab11:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005aab13:
        FADD dword ptr [esi + ebx*8]
    EvaluateNativeActorBlend_005aab16:
        FXCH st(1)
    EvaluateNativeActorBlend_005aab18:
        FADD dword ptr [esi + ebx*8 + 4]
    EvaluateNativeActorBlend_005aab1c:
        FXCH st(2)
    EvaluateNativeActorBlend_005aab1e:
        FADD dword ptr [esi + ebx*8 + 8]
    EvaluateNativeActorBlend_005aab22:
        FXCH st(1)
    EvaluateNativeActorBlend_005aab24:
        FSTP dword ptr [esp + 0xdc]
    EvaluateNativeActorBlend_005aab2b:
        FXCH st(1)
    EvaluateNativeActorBlend_005aab2d:
        FSTP dword ptr [esp + 0xe0]
    EvaluateNativeActorBlend_005aab34:
        FSTP dword ptr [esp + 0xe4]
    EvaluateNativeActorBlend_005aab3b:
        JMP EvaluateNativeActorBlend_005aab8e
    EvaluateNativeActorBlend_005aab3d:
        LEA eax, [ebx + ebx]
    EvaluateNativeActorBlend_005aab40:
        ADD eax, eax
    EvaluateNativeActorBlend_005aab42:
        SUB eax, ebx
    EvaluateNativeActorBlend_005aab44:
        ADD eax, eax
    EvaluateNativeActorBlend_005aab46:
        MOV esi, dword ptr [esi + edx]
    EvaluateNativeActorBlend_005aab49:
        MOV ecx, dword ptr [esi + eax*8 - 0x30]
    EvaluateNativeActorBlend_005aab4d:
        MOV dword ptr [esp + 0xdc], ecx
    EvaluateNativeActorBlend_005aab54:
        MOV ebx, dword ptr [esi + eax*8 - 0x2c]
    EvaluateNativeActorBlend_005aab58:
        MOV dword ptr [esp + 0xe0], ebx
    EvaluateNativeActorBlend_005aab5f:
        MOV eax, dword ptr [esi + eax*8 - 0x28]
    EvaluateNativeActorBlend_005aab63:
        MOV dword ptr [esp + 0xe4], eax
    EvaluateNativeActorBlend_005aab6a:
        JMP EvaluateNativeActorBlend_005aab8e
    EvaluateNativeActorBlend_005aab6c:
        MOV eax, edx
    EvaluateNativeActorBlend_005aab6e:
        MOV ebx, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005aab71:
        MOV edx, dword ptr [ebx]
    EvaluateNativeActorBlend_005aab73:
        MOV dword ptr [esp + 0xdc], edx
    EvaluateNativeActorBlend_005aab7a:
        MOV ecx, dword ptr [ebx + 4]
    EvaluateNativeActorBlend_005aab7d:
        MOV dword ptr [esp + 0xe0], ecx
    EvaluateNativeActorBlend_005aab84:
        MOV esi, dword ptr [ebx + 8]
    EvaluateNativeActorBlend_005aab87:
        MOV dword ptr [esp + 0xe4], esi
    EvaluateNativeActorBlend_005aab8e:
        MOV ebx, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005aab92:
        MOV ecx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005aab96:
        MOV esi, dword ptr [ecx + ebx + 0x74]
    EvaluateNativeActorBlend_005aab9a:
        ADD esi, esi
    EvaluateNativeActorBlend_005aab9c:
        ADD esi, esi
    EvaluateNativeActorBlend_005aab9e:
        LEA edx, [esi + esi]
    EvaluateNativeActorBlend_005aaba1:
        ADD edx, esi
    EvaluateNativeActorBlend_005aaba3:
        MOV esi, dword ptr [esp + 0xdc]
    EvaluateNativeActorBlend_005aabaa:
        MOV eax, dword ptr [esp + 0x3c]
    EvaluateNativeActorBlend_005aabae:
        MOV dword ptr [edx + eax], esi
    EvaluateNativeActorBlend_005aabb1:
        MOV esi, dword ptr [esp + 0xe0]
    EvaluateNativeActorBlend_005aabb8:
        MOV dword ptr [edx + eax + 4], esi
    EvaluateNativeActorBlend_005aabbc:
        MOV esi, dword ptr [esp + 0xe4]
    EvaluateNativeActorBlend_005aabc3:
        MOV dword ptr [edx + eax + 8], esi
    EvaluateNativeActorBlend_005aabc7:
        MOV eax, dword ptr [esp + 0x34]
    EvaluateNativeActorBlend_005aabcb:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005aabcf:
        FADD dword ptr [ecx + ebx + 0x70]
    EvaluateNativeActorBlend_005aabd3:
        FSTP dword ptr [ecx + ebx + 0x70]
    EvaluateNativeActorBlend_005aabd7:
        INC dword ptr [ecx + ebx + 0x74]
    EvaluateNativeActorBlend_005aabdb:
        MOV ecx, dword ptr [eax + 0x30]
    EvaluateNativeActorBlend_005aabde:
        INC edi
    EvaluateNativeActorBlend_005aabdf:
        CMP edi, ecx
    EvaluateNativeActorBlend_005aabe1:
        JL EvaluateNativeActorBlend_005aa997
    EvaluateNativeActorBlend_005aabe7:
        MOV edx, dword ptr [esp + 0x20]
    EvaluateNativeActorBlend_005aabeb:
        MOV ebx, dword ptr [esp + 0x14]
    EvaluateNativeActorBlend_005aabef:
        MOV esi, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005aabf3:
        FLD dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aabf7:
        XOR edi, edi
    EvaluateNativeActorBlend_005aabf9:
        MOV eax, dword ptr [esp + 0x18]
    EvaluateNativeActorBlend_005aabfd:
        MOV ecx, dword ptr [eax + 0x44]
    EvaluateNativeActorBlend_005aac00:
        TEST ecx, ecx
    EvaluateNativeActorBlend_005aac02:
        JLE EvaluateNativeActorBlend_005aae7b
    EvaluateNativeActorBlend_005aac08:
        MOV dword ptr [esp + 0x20], edx
    EvaluateNativeActorBlend_005aac0c:
        MOV dword ptr [esp + 0x14], ebx
    EvaluateNativeActorBlend_005aac10:
        MOV dword ptr [esp + 0x24], esi
    EvaluateNativeActorBlend_005aac14:
        FSTP dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aac18:
        MOV eax, dword ptr [esp + 0x2c]
    EvaluateNativeActorBlend_005aac1c:
        MOV edx, dword ptr [esp + 0x28]
    EvaluateNativeActorBlend_005aac20:
        MOV ebx, dword ptr [eax + edx + 4]
    EvaluateNativeActorBlend_005aac24:
        MOV ebx, dword ptr [ebx + edi*4]
    EvaluateNativeActorBlend_005aac27:
        TEST ebx, ebx
    EvaluateNativeActorBlend_005aac29:
        JL EvaluateNativeActorBlend_005aae62
    EvaluateNativeActorBlend_005aac2f:
        MOV edx, dword ptr [esp + 0x34]
    EvaluateNativeActorBlend_005aac33:
        MOV esi, dword ptr [edx + 0x38]
    EvaluateNativeActorBlend_005aac36:
        FLD dword ptr [esi + edi*4]
    EvaluateNativeActorBlend_005aac39:
        FMUL dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aac3d:
        FST dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005aac41:
        FCOMP qword ptr [actorBlendLiteral_00901690]
    EvaluateNativeActorBlend_005aac47:
        FNSTSW ax
    EvaluateNativeActorBlend_005aac49:
        SAHF
    EvaluateNativeActorBlend_005aac4a:
        JB EvaluateNativeActorBlend_005aae62
    EvaluateNativeActorBlend_005aac50:
        LEA edx, [edi + edi]
    EvaluateNativeActorBlend_005aac53:
        ADD edx, edx
    EvaluateNativeActorBlend_005aac55:
        LEA esi, [edx + edx]
    EvaluateNativeActorBlend_005aac58:
        ADD esi, edx
    EvaluateNativeActorBlend_005aac5a:
        MOV ecx, dword ptr [esp + 0x18]
    EvaluateNativeActorBlend_005aac5e:
        MOV eax, dword ptr [ecx + 0x40]
    EvaluateNativeActorBlend_005aac61:
        MOV dword ptr [esp + 0x44], eax
    EvaluateNativeActorBlend_005aac65:
        LEA edx, [ebx + ebx]
    EvaluateNativeActorBlend_005aac68:
        ADD edx, edx
    EvaluateNativeActorBlend_005aac6a:
        ADD edx, edx
    EvaluateNativeActorBlend_005aac6c:
        LEA eax, [edx + edx]
    EvaluateNativeActorBlend_005aac6f:
        ADD eax, eax
    EvaluateNativeActorBlend_005aac71:
        ADD eax, eax
    EvaluateNativeActorBlend_005aac73:
        ADD eax, eax
    EvaluateNativeActorBlend_005aac75:
        SUB eax, edx
    EvaluateNativeActorBlend_005aac77:
        MOV dword ptr [esp + 0x48], eax
    EvaluateNativeActorBlend_005aac7b:
        MOV edx, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005aac7f:
        MOV edx, dword ptr [edx + 0x44]
    EvaluateNativeActorBlend_005aac82:
        MOV dword ptr [esp + 0x50], edx
    EvaluateNativeActorBlend_005aac86:
        LEA eax, [edx + eax]
    EvaluateNativeActorBlend_005aac89:
        MOV edx, dword ptr [eax + 0x74]
    EvaluateNativeActorBlend_005aac8c:
        MOV dword ptr [esp + 0x54], eax
    EvaluateNativeActorBlend_005aac90:
        CMP edx, 7
    EvaluateNativeActorBlend_005aac93:
        JGE EvaluateNativeActorBlend_005acb91
    EvaluateNativeActorBlend_005aac99:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005aac9d:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005aaca1:
        FSTP dword ptr [eax + edx*4 + 0x54]
    EvaluateNativeActorBlend_005aaca5:
        MOV edx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005aaca9:
        MOV ebx, dword ptr [esi + edx + 8]
    EvaluateNativeActorBlend_005aacad:
        CMP ebx, 1
    EvaluateNativeActorBlend_005aacb0:
        JE EvaluateNativeActorBlend_005acb6a
    EvaluateNativeActorBlend_005aacb6:
        MOV ecx, edx
    EvaluateNativeActorBlend_005aacb8:
        MOV ecx, dword ptr [esi + ecx + 4]
    EvaluateNativeActorBlend_005aacbc:
        MOV eax, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aacc0:
        CMP eax, dword ptr [ecx]
    EvaluateNativeActorBlend_005aacc2:
        JLE EvaluateNativeActorBlend_005aadf0
    EvaluateNativeActorBlend_005aacc8:
        CMP eax, dword ptr [ecx + ebx*4 - 4]
    EvaluateNativeActorBlend_005aaccc:
        JGE EvaluateNativeActorBlend_005aadc1
    EvaluateNativeActorBlend_005aacd2:
        XOR edx, edx
    EvaluateNativeActorBlend_005aacd4:
        LEA eax, [ebx - 1]
    EvaluateNativeActorBlend_005aacd7:
        DEC ebx
    EvaluateNativeActorBlend_005aacd8:
        CMP ebx, 1
    EvaluateNativeActorBlend_005aacdb:
        JLE EvaluateNativeActorBlend_005aad19
    EvaluateNativeActorBlend_005aacdd:
        MOV dword ptr [esp + 0x3c], esi
    EvaluateNativeActorBlend_005aace1:
        MOV esi, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aace5:
        MOV dword ptr [esp + 0x40], edi
    EvaluateNativeActorBlend_005aace9:
        LEA ebx, [eax + edx]
    EvaluateNativeActorBlend_005aacec:
        MOV edi, ebx
    EvaluateNativeActorBlend_005aacee:
        SHR edi, 0x1f
    EvaluateNativeActorBlend_005aacf1:
        ADD ebx, edi
    EvaluateNativeActorBlend_005aacf3:
        SAR ebx, 1
    EvaluateNativeActorBlend_005aacf5:
        MOV edi, dword ptr [ecx + ebx*4]
    EvaluateNativeActorBlend_005aacf8:
        CMP edi, esi
    EvaluateNativeActorBlend_005aacfa:
        JE EvaluateNativeActorBlend_005aca65
    EvaluateNativeActorBlend_005aad00:
        JGE EvaluateNativeActorBlend_005aad06
    EvaluateNativeActorBlend_005aad02:
        MOV edx, ebx
    EvaluateNativeActorBlend_005aad04:
        JMP EvaluateNativeActorBlend_005aad08
    EvaluateNativeActorBlend_005aad06:
        MOV eax, ebx
    EvaluateNativeActorBlend_005aad08:
        MOV ebx, eax
    EvaluateNativeActorBlend_005aad0a:
        SUB ebx, edx
    EvaluateNativeActorBlend_005aad0c:
        CMP ebx, 1
    EvaluateNativeActorBlend_005aad0f:
        JG EvaluateNativeActorBlend_005aace9
    EvaluateNativeActorBlend_005aad11:
        MOV esi, dword ptr [esp + 0x3c]
    EvaluateNativeActorBlend_005aad15:
        MOV edi, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005aad19:
        MOV dword ptr [esp + 0x40], edi
    EvaluateNativeActorBlend_005aad1d:
        LEA ebx, [edx + edx]
    EvaluateNativeActorBlend_005aad20:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005aad22:
        SUB ebx, edx
    EvaluateNativeActorBlend_005aad24:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005aad26:
        MOV edi, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005aad2a:
        MOV esi, dword ptr [esi + edi]
    EvaluateNativeActorBlend_005aad2d:
        MOV edx, dword ptr [ecx + edx*4]
    EvaluateNativeActorBlend_005aad30:
        MOV edi, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aad34:
        FLD dword ptr [esi + ebx*8 + 0x24]
    EvaluateNativeActorBlend_005aad38:
        SUB edi, edx
    EvaluateNativeActorBlend_005aad3a:
        FLD dword ptr [esi + ebx*8 + 0x28]
    EvaluateNativeActorBlend_005aad3e:
        MOV eax, dword ptr [ecx + eax*4]
    EvaluateNativeActorBlend_005aad41:
        SUB eax, edx
    EvaluateNativeActorBlend_005aad43:
        FLD dword ptr [esi + ebx*8 + 0x2c]
    EvaluateNativeActorBlend_005aad47:
        MOV dword ptr [esp + 8], edi
    EvaluateNativeActorBlend_005aad4b:
        FILD dword ptr [esp + 8]
    EvaluateNativeActorBlend_005aad4f:
        MOV edi, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005aad53:
        MOV dword ptr [esp + 8], eax
    EvaluateNativeActorBlend_005aad57:
        FILD dword ptr [esp + 8]
    EvaluateNativeActorBlend_005aad5b:
        FDIVP st(1), st(0)
    EvaluateNativeActorBlend_005aad5d:
        FMUL st(3), st(0)
    EvaluateNativeActorBlend_005aad5f:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005aad61:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005aad63:
        FXCH st(3)
    EvaluateNativeActorBlend_005aad65:
        FADD dword ptr [esi + ebx*8 + 0x18]
    EvaluateNativeActorBlend_005aad69:
        FXCH st(2)
    EvaluateNativeActorBlend_005aad6b:
        FADD dword ptr [esi + ebx*8 + 0x1c]
    EvaluateNativeActorBlend_005aad6f:
        FXCH st(2)
    EvaluateNativeActorBlend_005aad71:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aad73:
        FXCH st(2)
    EvaluateNativeActorBlend_005aad75:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aad77:
        FXCH st(1)
    EvaluateNativeActorBlend_005aad79:
        FADD dword ptr [esi + ebx*8 + 0x20]
    EvaluateNativeActorBlend_005aad7d:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aad7f:
        FXCH st(2)
    EvaluateNativeActorBlend_005aad81:
        FADD dword ptr [esi + ebx*8 + 0xc]
    EvaluateNativeActorBlend_005aad85:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aad87:
        FXCH st(1)
    EvaluateNativeActorBlend_005aad89:
        FADD dword ptr [esi + ebx*8 + 0x10]
    EvaluateNativeActorBlend_005aad8d:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005aad8f:
        FXCH st(2)
    EvaluateNativeActorBlend_005aad91:
        FADD dword ptr [esi + ebx*8 + 0x14]
    EvaluateNativeActorBlend_005aad95:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005aad97:
        FADD dword ptr [esi + ebx*8]
    EvaluateNativeActorBlend_005aad9a:
        FXCH st(1)
    EvaluateNativeActorBlend_005aad9c:
        FADD dword ptr [esi + ebx*8 + 4]
    EvaluateNativeActorBlend_005aada0:
        FXCH st(2)
    EvaluateNativeActorBlend_005aada2:
        FADD dword ptr [esi + ebx*8 + 8]
    EvaluateNativeActorBlend_005aada6:
        FXCH st(1)
    EvaluateNativeActorBlend_005aada8:
        FSTP dword ptr [esp + 0xd0]
    EvaluateNativeActorBlend_005aadaf:
        FXCH st(1)
    EvaluateNativeActorBlend_005aadb1:
        FSTP dword ptr [esp + 0xd4]
    EvaluateNativeActorBlend_005aadb8:
        FSTP dword ptr [esp + 0xd8]
    EvaluateNativeActorBlend_005aadbf:
        JMP EvaluateNativeActorBlend_005aae12
    EvaluateNativeActorBlend_005aadc1:
        LEA eax, [ebx + ebx]
    EvaluateNativeActorBlend_005aadc4:
        ADD eax, eax
    EvaluateNativeActorBlend_005aadc6:
        SUB eax, ebx
    EvaluateNativeActorBlend_005aadc8:
        ADD eax, eax
    EvaluateNativeActorBlend_005aadca:
        MOV esi, dword ptr [esi + edx]
    EvaluateNativeActorBlend_005aadcd:
        MOV ecx, dword ptr [esi + eax*8 - 0x30]
    EvaluateNativeActorBlend_005aadd1:
        MOV dword ptr [esp + 0xd0], ecx
    EvaluateNativeActorBlend_005aadd8:
        MOV ebx, dword ptr [esi + eax*8 - 0x2c]
    EvaluateNativeActorBlend_005aaddc:
        MOV dword ptr [esp + 0xd4], ebx
    EvaluateNativeActorBlend_005aade3:
        MOV eax, dword ptr [esi + eax*8 - 0x28]
    EvaluateNativeActorBlend_005aade7:
        MOV dword ptr [esp + 0xd8], eax
    EvaluateNativeActorBlend_005aadee:
        JMP EvaluateNativeActorBlend_005aae12
    EvaluateNativeActorBlend_005aadf0:
        MOV eax, edx
    EvaluateNativeActorBlend_005aadf2:
        MOV ebx, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005aadf5:
        MOV edx, dword ptr [ebx]
    EvaluateNativeActorBlend_005aadf7:
        MOV dword ptr [esp + 0xd0], edx
    EvaluateNativeActorBlend_005aadfe:
        MOV ecx, dword ptr [ebx + 4]
    EvaluateNativeActorBlend_005aae01:
        MOV dword ptr [esp + 0xd4], ecx
    EvaluateNativeActorBlend_005aae08:
        MOV esi, dword ptr [ebx + 8]
    EvaluateNativeActorBlend_005aae0b:
        MOV dword ptr [esp + 0xd8], esi
    EvaluateNativeActorBlend_005aae12:
        MOV ebx, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005aae16:
        MOV ecx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005aae1a:
        MOV esi, dword ptr [ecx + ebx + 0x74]
    EvaluateNativeActorBlend_005aae1e:
        ADD esi, esi
    EvaluateNativeActorBlend_005aae20:
        ADD esi, esi
    EvaluateNativeActorBlend_005aae22:
        LEA edx, [esi + esi]
    EvaluateNativeActorBlend_005aae25:
        ADD edx, esi
    EvaluateNativeActorBlend_005aae27:
        MOV esi, dword ptr [esp + 0xd0]
    EvaluateNativeActorBlend_005aae2e:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005aae32:
        MOV dword ptr [edx + eax], esi
    EvaluateNativeActorBlend_005aae35:
        MOV esi, dword ptr [esp + 0xd4]
    EvaluateNativeActorBlend_005aae3c:
        MOV dword ptr [edx + eax + 4], esi
    EvaluateNativeActorBlend_005aae40:
        MOV esi, dword ptr [esp + 0xd8]
    EvaluateNativeActorBlend_005aae47:
        MOV dword ptr [edx + eax + 8], esi
    EvaluateNativeActorBlend_005aae4b:
        MOV eax, dword ptr [esp + 0x18]
    EvaluateNativeActorBlend_005aae4f:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005aae53:
        FADD dword ptr [ecx + ebx + 0x70]
    EvaluateNativeActorBlend_005aae57:
        FSTP dword ptr [ecx + ebx + 0x70]
    EvaluateNativeActorBlend_005aae5b:
        INC dword ptr [ecx + ebx + 0x74]
    EvaluateNativeActorBlend_005aae5f:
        MOV ecx, dword ptr [eax + 0x44]
    EvaluateNativeActorBlend_005aae62:
        INC edi
    EvaluateNativeActorBlend_005aae63:
        CMP edi, ecx
    EvaluateNativeActorBlend_005aae65:
        JL EvaluateNativeActorBlend_005aac18
    EvaluateNativeActorBlend_005aae6b:
        MOV edx, dword ptr [esp + 0x20]
    EvaluateNativeActorBlend_005aae6f:
        MOV ebx, dword ptr [esp + 0x14]
    EvaluateNativeActorBlend_005aae73:
        MOV esi, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005aae77:
        FLD dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aae7b:
        XOR edi, edi
    EvaluateNativeActorBlend_005aae7d:
        MOV eax, dword ptr [esp + 0x1c]
    EvaluateNativeActorBlend_005aae81:
        MOV ecx, dword ptr [eax + 0x58]
    EvaluateNativeActorBlend_005aae84:
        TEST ecx, ecx
    EvaluateNativeActorBlend_005aae86:
        JLE EvaluateNativeActorBlend_005acc8c
    EvaluateNativeActorBlend_005aae8c:
        MOV dword ptr [esp + 0x20], edx
    EvaluateNativeActorBlend_005aae90:
        MOV dword ptr [esp + 0x14], ebx
    EvaluateNativeActorBlend_005aae94:
        MOV dword ptr [esp + 0x24], esi
    EvaluateNativeActorBlend_005aae98:
        FSTP dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aae9c:
        MOV edx, dword ptr [esp + 0x28]
    EvaluateNativeActorBlend_005aaea0:
        MOV eax, dword ptr [esp + 0x2c]
    EvaluateNativeActorBlend_005aaea4:
        MOV ebx, dword ptr [eax + edx + 8]
    EvaluateNativeActorBlend_005aaea8:
        MOV ebx, dword ptr [ebx + edi*4]
    EvaluateNativeActorBlend_005aaeab:
        TEST ebx, ebx
    EvaluateNativeActorBlend_005aaead:
        JL EvaluateNativeActorBlend_005abf38
    EvaluateNativeActorBlend_005aaeb3:
        MOV edx, dword ptr [esp + 0x34]
    EvaluateNativeActorBlend_005aaeb7:
        MOV esi, dword ptr [edx + 0x38]
    EvaluateNativeActorBlend_005aaeba:
        FLD dword ptr [esi + edi*4]
    EvaluateNativeActorBlend_005aaebd:
        FMUL dword ptr [esp + 0x38]
    EvaluateNativeActorBlend_005aaec1:
        FST dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005aaec8:
        FCOMP qword ptr [actorBlendLiteral_00901690]
    EvaluateNativeActorBlend_005aaece:
        FNSTSW ax
    EvaluateNativeActorBlend_005aaed0:
        SAHF
    EvaluateNativeActorBlend_005aaed1:
        JB EvaluateNativeActorBlend_005abf38
    EvaluateNativeActorBlend_005aaed7:
        LEA eax, [edi + edi]
    EvaluateNativeActorBlend_005aaeda:
        ADD eax, eax
    EvaluateNativeActorBlend_005aaedc:
        LEA esi, [eax + eax]
    EvaluateNativeActorBlend_005aaedf:
        ADD esi, eax
    EvaluateNativeActorBlend_005aaee1:
        MOV edx, dword ptr [esp + 0x1c]
    EvaluateNativeActorBlend_005aaee5:
        MOV ecx, dword ptr [edx + 0x54]
    EvaluateNativeActorBlend_005aaee8:
        MOV dword ptr [esp + 0x44], ecx
    EvaluateNativeActorBlend_005aaeec:
        LEA eax, [ebx + ebx*8]
    EvaluateNativeActorBlend_005aaeef:
        LEA eax, [ebx + eax*4]
    EvaluateNativeActorBlend_005aaef2:
        MOV dword ptr [esp + 0x48], eax
    EvaluateNativeActorBlend_005aaef6:
        LEA edx, [eax + eax]
    EvaluateNativeActorBlend_005aaef9:
        ADD edx, edx
    EvaluateNativeActorBlend_005aaefb:
        MOV eax, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005aaeff:
        MOV eax, dword ptr [eax + 0x48]
    EvaluateNativeActorBlend_005aaf02:
        ADD edx, eax
    EvaluateNativeActorBlend_005aaf04:
        MOV dword ptr [esp + 0x50], eax
    EvaluateNativeActorBlend_005aaf08:
        MOV dword ptr [esp + 0x54], edx
    EvaluateNativeActorBlend_005aaf0c:
        MOV edx, dword ptr [edx + 0x90]
    EvaluateNativeActorBlend_005aaf12:
        CMP edx, 7
    EvaluateNativeActorBlend_005aaf15:
        JGE EvaluateNativeActorBlend_005acb1a
    EvaluateNativeActorBlend_005aaf1b:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005aaf1f:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005aaf26:
        FSTP dword ptr [eax + edx*4 + 0x70]
    EvaluateNativeActorBlend_005aaf2a:
        MOV edx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005aaf2e:
        MOV eax, dword ptr [esi + edx + 8]
    EvaluateNativeActorBlend_005aaf32:
        CMP eax, 1
    EvaluateNativeActorBlend_005aaf35:
        JE EvaluateNativeActorBlend_005acae8
    EvaluateNativeActorBlend_005aaf3b:
        MOV ebx, edx
    EvaluateNativeActorBlend_005aaf3d:
        MOV ebx, dword ptr [esi + ebx + 4]
    EvaluateNativeActorBlend_005aaf41:
        MOV edx, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aaf45:
        CMP edx, dword ptr [ebx]
    EvaluateNativeActorBlend_005aaf47:
        JLE EvaluateNativeActorBlend_005abea6
    EvaluateNativeActorBlend_005aaf4d:
        CMP edx, dword ptr [ebx + eax*4 - 4]
    EvaluateNativeActorBlend_005aaf51:
        JGE EvaluateNativeActorBlend_005abe6b
    EvaluateNativeActorBlend_005aaf57:
        XOR ecx, ecx
    EvaluateNativeActorBlend_005aaf59:
        LEA edx, [eax - 1]
    EvaluateNativeActorBlend_005aaf5c:
        DEC eax
    EvaluateNativeActorBlend_005aaf5d:
        CMP eax, 1
    EvaluateNativeActorBlend_005aaf60:
        JLE EvaluateNativeActorBlend_005aaf9e
    EvaluateNativeActorBlend_005aaf62:
        MOV dword ptr [esp + 0x3c], esi
    EvaluateNativeActorBlend_005aaf66:
        MOV esi, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005aaf6a:
        MOV dword ptr [esp + 0x40], edi
    EvaluateNativeActorBlend_005aaf6e:
        LEA eax, [edx + ecx]
    EvaluateNativeActorBlend_005aaf71:
        MOV edi, eax
    EvaluateNativeActorBlend_005aaf73:
        SHR edi, 0x1f
    EvaluateNativeActorBlend_005aaf76:
        ADD eax, edi
    EvaluateNativeActorBlend_005aaf78:
        SAR eax, 1
    EvaluateNativeActorBlend_005aaf7a:
        MOV edi, dword ptr [ebx + eax*4]
    EvaluateNativeActorBlend_005aaf7d:
        CMP edi, esi
    EvaluateNativeActorBlend_005aaf7f:
        JE EvaluateNativeActorBlend_005acaa2
    EvaluateNativeActorBlend_005aaf85:
        JGE EvaluateNativeActorBlend_005aaf8b
    EvaluateNativeActorBlend_005aaf87:
        MOV ecx, eax
    EvaluateNativeActorBlend_005aaf89:
        JMP EvaluateNativeActorBlend_005aaf8d
    EvaluateNativeActorBlend_005aaf8b:
        MOV edx, eax
    EvaluateNativeActorBlend_005aaf8d:
        MOV eax, edx
    EvaluateNativeActorBlend_005aaf8f:
        SUB eax, ecx
    EvaluateNativeActorBlend_005aaf91:
        CMP eax, 1
    EvaluateNativeActorBlend_005aaf94:
        JG EvaluateNativeActorBlend_005aaf6e
    EvaluateNativeActorBlend_005aaf96:
        MOV esi, dword ptr [esp + 0x3c]
    EvaluateNativeActorBlend_005aaf9a:
        MOV edi, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005aaf9e:
        MOV eax, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005aafa2:
        MOV esi, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005aafa5:
        LEA eax, [ecx + ecx]
    EvaluateNativeActorBlend_005aafa8:
        ADD eax, eax
    EvaluateNativeActorBlend_005aafaa:
        ADD eax, eax
    EvaluateNativeActorBlend_005aafac:
        MOV ecx, dword ptr [ebx + ecx*4]
    EvaluateNativeActorBlend_005aafaf:
        FLD dword ptr [esi + eax*8 + 0x10]
    EvaluateNativeActorBlend_005aafb3:
        FLD dword ptr [esi + eax*8 + 0x14]
    EvaluateNativeActorBlend_005aafb7:
        FLD dword ptr [esi + eax*8 + 0x18]
    EvaluateNativeActorBlend_005aafbb:
        FLD dword ptr [esi + eax*8 + 0x1c]
    EvaluateNativeActorBlend_005aafbf:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005aafc6:
        FLD dword ptr [esi + eax*8 + 0x20]
    EvaluateNativeActorBlend_005aafca:
        FSTP dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005aafd1:
        FLD dword ptr [esi + eax*8 + 0x24]
    EvaluateNativeActorBlend_005aafd5:
        FSTP dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005aafdc:
        FLD dword ptr [esi + eax*8 + 0x28]
    EvaluateNativeActorBlend_005aafe0:
        FSTP dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005aafe7:
        FLD dword ptr [esi + eax*8 + 0x2c]
    EvaluateNativeActorBlend_005aafeb:
        FSTP dword ptr [esp + 0xb8]
    EvaluateNativeActorBlend_005aaff2:
        FLD dword ptr [esi + eax*8 + 0x30]
    EvaluateNativeActorBlend_005aaff6:
        FSTP dword ptr [esp + 0x84]
    EvaluateNativeActorBlend_005aaffd:
        FLD dword ptr [esi + eax*8 + 0x34]
    EvaluateNativeActorBlend_005ab001:
        FSTP dword ptr [esp + 0x88]
    EvaluateNativeActorBlend_005ab008:
        FLD dword ptr [esi + eax*8 + 0x38]
    EvaluateNativeActorBlend_005ab00c:
        FSTP dword ptr [esp + 0x8c]
    EvaluateNativeActorBlend_005ab013:
        FLD dword ptr [esi + eax*8 + 0x3c]
    EvaluateNativeActorBlend_005ab017:
        FSTP dword ptr [esp + 0x80]
    EvaluateNativeActorBlend_005ab01e:
        LEA eax, [edx + edx]
    EvaluateNativeActorBlend_005ab021:
        ADD eax, eax
    EvaluateNativeActorBlend_005ab023:
        ADD eax, eax
    EvaluateNativeActorBlend_005ab025:
        MOV edx, dword ptr [ebx + edx*4]
    EvaluateNativeActorBlend_005ab028:
        SUB edx, ecx
    EvaluateNativeActorBlend_005ab02a:
        FLD dword ptr [esi + eax*8 + 0x10]
    EvaluateNativeActorBlend_005ab02e:
        FST dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab032:
        FLD dword ptr [esi + eax*8 + 0x14]
    EvaluateNativeActorBlend_005ab036:
        FST dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab03a:
        FLD dword ptr [esi + eax*8 + 0x18]
    EvaluateNativeActorBlend_005ab03e:
        FST dword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab042:
        FLD dword ptr [esi + eax*8 + 0x1c]
    EvaluateNativeActorBlend_005ab046:
        MOV eax, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005ab04a:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab051:
        SUB eax, ecx
    EvaluateNativeActorBlend_005ab053:
        MOV dword ptr [esp + 8], eax
    EvaluateNativeActorBlend_005ab057:
        FILD dword ptr [esp + 8]
    EvaluateNativeActorBlend_005ab05b:
        MOV dword ptr [esp + 8], edx
    EvaluateNativeActorBlend_005ab05f:
        FILD dword ptr [esp + 8]
    EvaluateNativeActorBlend_005ab063:
        FDIVP st(1), st(0)
    EvaluateNativeActorBlend_005ab065:
        FLD st(6)
    EvaluateNativeActorBlend_005ab067:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ab069:
        FSTP dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab070:
        FLD st(4)
    EvaluateNativeActorBlend_005ab072:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab074:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab076:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab078:
        FLD st(2)
    EvaluateNativeActorBlend_005ab07a:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab07c:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab07e:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab085:
        FLD st(0)
    EvaluateNativeActorBlend_005ab087:
        FMUL dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab08e:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab090:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab092:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab096:
        FCOMP dword ptr [actorBlendLiteral_009016c0]
    EvaluateNativeActorBlend_005ab09c:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab09e:
        SAHF
    EvaluateNativeActorBlend_005ab09f:
        FLD dword ptr [esp + 0xb8]
    EvaluateNativeActorBlend_005ab0a6:
        JB EvaluateNativeActorBlend_005ab2f9
    EvaluateNativeActorBlend_005ab0ac:
        FLD dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ab0b2:
        FST dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005ab0b6:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ab0bc:
        FSTP dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab0c0:
        FLD dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ab0c6:
        FSTP dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab0cd:
        FLD dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ab0d3:
        FSTP dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab0d7:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ab0dd:
        FSTP dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab0e1:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab0e8:
        FCOMPP
    EvaluateNativeActorBlend_005ab0ea:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab0ec:
        SAHF
    EvaluateNativeActorBlend_005ab0ed:
        JA EvaluateNativeActorBlend_005ab149
    EvaluateNativeActorBlend_005ab0ef:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab0f1:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab0f8:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab0ff:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab103:
        FMUL dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab10a:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab10e:
        FADD st(1), st(0)
    EvaluateNativeActorBlend_005ab110:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab112:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab114:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab118:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab11f:
        FLD st(0)
    EvaluateNativeActorBlend_005ab121:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ab123:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab127:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab129:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab12b:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab12d:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab12f:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab131:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab133:
        FSUBP st(2), st(0)
    EvaluateNativeActorBlend_005ab135:
        FSTP dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab139:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab140:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab147:
        JMP EvaluateNativeActorBlend_005ab1a5
    EvaluateNativeActorBlend_005ab149:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab14b:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab152:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab159:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab15d:
        FLD st(0)
    EvaluateNativeActorBlend_005ab15f:
        FSUB dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab166:
        FLD st(0)
    EvaluateNativeActorBlend_005ab168:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab16c:
        FMUL dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab173:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab175:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab177:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab17b:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab17d:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab181:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab183:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab185:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab187:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab189:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab18b:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab18d:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab18f:
        FSUBP st(2), st(0)
    EvaluateNativeActorBlend_005ab191:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab193:
        FSTP dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab197:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab19e:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab1a5:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab1a9:
        FSUB st(0), st(6)
    EvaluateNativeActorBlend_005ab1ab:
        FLD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab1af:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab1b1:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab1b3:
        FADDP st(7), st(0)
    EvaluateNativeActorBlend_005ab1b5:
        FLD dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab1b9:
        FSUB st(0), st(6)
    EvaluateNativeActorBlend_005ab1bb:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab1bd:
        FADDP st(6), st(0)
    EvaluateNativeActorBlend_005ab1bf:
        FLD dword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab1c3:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005ab1c5:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab1c7:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab1c9:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab1cb:
        FST qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab1d2:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab1d4:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab1db:
        FSUB st(0), st(3)
    EvaluateNativeActorBlend_005ab1dd:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab1df:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab1e1:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab1e3:
        FLD st(5)
    EvaluateNativeActorBlend_005ab1e5:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab1e7:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab1e9:
        FST qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab1f0:
        FLD st(5)
    EvaluateNativeActorBlend_005ab1f2:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab1f4:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ab1f6:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab1f8:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab1fa:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab1fc:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab1fe:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab202:
        FLD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ab208:
        FST dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab20c:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ab212:
        FST dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab216:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab218:
        FLD dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ab21e:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab220:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab222:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab224:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab226:
        FSTP dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab22a:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab231:
        FLD qword ptr [actorBlendLiteral_00901698]
    EvaluateNativeActorBlend_005ab237:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab239:
        FCOMP st(1)
    EvaluateNativeActorBlend_005ab23b:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab23d:
        SAHF
    EvaluateNativeActorBlend_005ab23e:
        FSTP qword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab242:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab249:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab250:
        JA EvaluateNativeActorBlend_005ab2bd
    EvaluateNativeActorBlend_005ab252:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab254:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab25b:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab262:
        FLD st(0)
    EvaluateNativeActorBlend_005ab264:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab266:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab26a:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab26c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab26e:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab272:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab276:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab27a:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab27c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab27e:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab285:
        FCOMP qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ab28b:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab28d:
        SAHF
    EvaluateNativeActorBlend_005ab28e:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab295:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab297:
        JA EvaluateNativeActorBlend_005ab2bd
    EvaluateNativeActorBlend_005ab299:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab2a0:
        FLD st(0)
    EvaluateNativeActorBlend_005ab2a2:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab2a4:
        FMUL dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab2a8:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab2ac:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab2b0:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab2b4:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab2b6:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab2bd:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab2c4:
        FMUL st(6), st(0)
    EvaluateNativeActorBlend_005ab2c6:
        FMUL st(5), st(0)
    EvaluateNativeActorBlend_005ab2c8:
        FXCH st(6)
    EvaluateNativeActorBlend_005ab2ca:
        FST dword ptr [esp + 0xf8]
    EvaluateNativeActorBlend_005ab2d1:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab2d3:
        FMUL st(0), st(6)
    EvaluateNativeActorBlend_005ab2d5:
        FXCH st(6)
    EvaluateNativeActorBlend_005ab2d7:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab2d9:
        FXCH st(4)
    EvaluateNativeActorBlend_005ab2db:
        FST dword ptr [esp + 0xfc]
    EvaluateNativeActorBlend_005ab2e2:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab2e4:
        FST dword ptr [esp + 0x100]
    EvaluateNativeActorBlend_005ab2eb:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab2ed:
        FST dword ptr [esp + 0x104]
    EvaluateNativeActorBlend_005ab2f4:
        JMP EvaluateNativeActorBlend_005ab579
    EvaluateNativeActorBlend_005ab2f9:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab2fd:
        FCHS
    EvaluateNativeActorBlend_005ab2ff:
        FSTP dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab303:
        FLD dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab307:
        FCHS
    EvaluateNativeActorBlend_005ab309:
        FSTP dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab30d:
        FLD dword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab311:
        FCHS
    EvaluateNativeActorBlend_005ab313:
        FSTP dword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab317:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab31e:
        FCHS
    EvaluateNativeActorBlend_005ab320:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab327:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab32b:
        FCHS
    EvaluateNativeActorBlend_005ab32d:
        FSTP dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab331:
        FLD dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ab337:
        FST dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005ab33b:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ab341:
        FSTP dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab345:
        FLD dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ab34b:
        FSTP dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab352:
        FLD dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ab358:
        FSTP dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab35c:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ab362:
        FSTP dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab366:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab36d:
        FCOMPP
    EvaluateNativeActorBlend_005ab36f:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab371:
        SAHF
    EvaluateNativeActorBlend_005ab372:
        JA EvaluateNativeActorBlend_005ab3ce
    EvaluateNativeActorBlend_005ab374:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab376:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab37d:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab384:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab388:
        FMUL dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab38f:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab393:
        FADD st(1), st(0)
    EvaluateNativeActorBlend_005ab395:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab397:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab399:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab39d:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab3a4:
        FLD st(0)
    EvaluateNativeActorBlend_005ab3a6:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ab3a8:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab3ac:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab3ae:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab3b0:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab3b2:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab3b4:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab3b6:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab3b8:
        FSUBP st(2), st(0)
    EvaluateNativeActorBlend_005ab3ba:
        FSTP dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab3be:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab3c5:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab3cc:
        JMP EvaluateNativeActorBlend_005ab42a
    EvaluateNativeActorBlend_005ab3ce:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab3d0:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab3d7:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab3de:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab3e2:
        FLD st(0)
    EvaluateNativeActorBlend_005ab3e4:
        FSUB dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab3eb:
        FLD st(0)
    EvaluateNativeActorBlend_005ab3ed:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab3f1:
        FMUL dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab3f8:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab3fa:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab3fc:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab400:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab402:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab406:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab408:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab40a:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab40c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab40e:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ab410:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab412:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab414:
        FSUBP st(2), st(0)
    EvaluateNativeActorBlend_005ab416:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab418:
        FSTP dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab41c:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab423:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab42a:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab42e:
        FSUB st(0), st(6)
    EvaluateNativeActorBlend_005ab430:
        FLD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab434:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab436:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab438:
        FADDP st(7), st(0)
    EvaluateNativeActorBlend_005ab43a:
        FLD dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab43e:
        FSUB st(0), st(6)
    EvaluateNativeActorBlend_005ab440:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab442:
        FADDP st(6), st(0)
    EvaluateNativeActorBlend_005ab444:
        FLD dword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab448:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005ab44a:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab44c:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab44e:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab450:
        FST qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab457:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab459:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab460:
        FSUB st(0), st(3)
    EvaluateNativeActorBlend_005ab462:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab464:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab466:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab468:
        FLD st(5)
    EvaluateNativeActorBlend_005ab46a:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab46c:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab46e:
        FST qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab475:
        FLD st(5)
    EvaluateNativeActorBlend_005ab477:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab479:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ab47b:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab47d:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab47f:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab481:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab483:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab487:
        FLD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ab48d:
        FST dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab491:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ab497:
        FST dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab49b:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab49d:
        FLD dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ab4a3:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab4a5:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab4a7:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab4a9:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab4ab:
        FSTP dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab4af:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab4b6:
        FLD qword ptr [actorBlendLiteral_00901698]
    EvaluateNativeActorBlend_005ab4bc:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab4be:
        FCOMP st(1)
    EvaluateNativeActorBlend_005ab4c0:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab4c2:
        SAHF
    EvaluateNativeActorBlend_005ab4c3:
        FSTP qword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab4c7:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab4ce:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab4d5:
        JA EvaluateNativeActorBlend_005ab542
    EvaluateNativeActorBlend_005ab4d7:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab4d9:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab4e0:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab4e7:
        FLD st(0)
    EvaluateNativeActorBlend_005ab4e9:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab4eb:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab4ef:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab4f1:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab4f3:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab4f7:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab4fb:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab4ff:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab501:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab503:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab50a:
        FCOMP qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ab510:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab512:
        SAHF
    EvaluateNativeActorBlend_005ab513:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab51a:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab51c:
        JA EvaluateNativeActorBlend_005ab542
    EvaluateNativeActorBlend_005ab51e:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab525:
        FLD st(0)
    EvaluateNativeActorBlend_005ab527:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab529:
        FMUL dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab52d:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab531:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab535:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab539:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab53b:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab542:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab549:
        FMUL st(6), st(0)
    EvaluateNativeActorBlend_005ab54b:
        FMUL st(5), st(0)
    EvaluateNativeActorBlend_005ab54d:
        FXCH st(6)
    EvaluateNativeActorBlend_005ab54f:
        FST dword ptr [esp + 0xf8]
    EvaluateNativeActorBlend_005ab556:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab558:
        FMUL st(0), st(6)
    EvaluateNativeActorBlend_005ab55a:
        FXCH st(6)
    EvaluateNativeActorBlend_005ab55c:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab55e:
        FXCH st(4)
    EvaluateNativeActorBlend_005ab560:
        FST dword ptr [esp + 0xfc]
    EvaluateNativeActorBlend_005ab567:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab569:
        FST dword ptr [esp + 0x100]
    EvaluateNativeActorBlend_005ab570:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab572:
        FST dword ptr [esp + 0x104]
    EvaluateNativeActorBlend_005ab579:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab580:
        FMUL dword ptr [esp + 0x84]
    EvaluateNativeActorBlend_005ab587:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab58e:
        FMUL dword ptr [esp + 0x88]
    EvaluateNativeActorBlend_005ab595:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab597:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab59e:
        FMUL dword ptr [esp + 0x8c]
    EvaluateNativeActorBlend_005ab5a5:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab5a7:
        FLD st(4)
    EvaluateNativeActorBlend_005ab5a9:
        FMUL dword ptr [esp + 0x80]
    EvaluateNativeActorBlend_005ab5b0:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab5b2:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab5b6:
        FCOMP dword ptr [actorBlendLiteral_009016c0]
    EvaluateNativeActorBlend_005ab5bc:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab5be:
        SAHF
    EvaluateNativeActorBlend_005ab5bf:
        JB EvaluateNativeActorBlend_005ab837
    EvaluateNativeActorBlend_005ab5c5:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab5c9:
        FMUL dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab5d0:
        FSTP dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab5d4:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab5db:
        FCOMP dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005ab5df:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab5e1:
        SAHF
    EvaluateNativeActorBlend_005ab5e2:
        JA EvaluateNativeActorBlend_005ab64e
    EvaluateNativeActorBlend_005ab5e4:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab5e6:
        FSTP qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab5ed:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab5f4:
        FXCH st(3)
    EvaluateNativeActorBlend_005ab5f6:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab5fd:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab601:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab605:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ab607:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab609:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab60d:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab614:
        FLD st(0)
    EvaluateNativeActorBlend_005ab616:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ab618:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab61c:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab61e:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab620:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab622:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ab624:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab626:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab628:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab62a:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab631:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab638:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab63f:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab646:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab648:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab64a:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab64c:
        JMP EvaluateNativeActorBlend_005ab6a1
    EvaluateNativeActorBlend_005ab64e:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab650:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab657:
        FLD st(1)
    EvaluateNativeActorBlend_005ab659:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab65b:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab662:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab666:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab66a:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ab66c:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab66e:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab672:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ab674:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab678:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005ab67a:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005ab67c:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ab67e:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab680:
        FADD st(2), st(0)
    EvaluateNativeActorBlend_005ab682:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab684:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab686:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab688:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ab68a:
        FSUBP st(1), st(0)
    EvaluateNativeActorBlend_005ab68c:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab693:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab69a:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab6a1:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab6a3:
        FSTP qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab6aa:
        FXCH st(4)
    EvaluateNativeActorBlend_005ab6ac:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab6b3:
        FXCH st(3)
    EvaluateNativeActorBlend_005ab6b5:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab6bc:
        FLD dword ptr [esp + 0x84]
    EvaluateNativeActorBlend_005ab6c3:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab6ca:
        FSUB st(1), st(0)
    EvaluateNativeActorBlend_005ab6cc:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab6d3:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ab6d5:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab6d7:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab6d9:
        FST dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab6e0:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab6e2:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab6e9:
        FLD dword ptr [esp + 0x88]
    EvaluateNativeActorBlend_005ab6f0:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ab6f2:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005ab6f4:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab6f6:
        FST dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab6fd:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab6ff:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab706:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab708:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab70a:
        FLD dword ptr [esp + 0x8c]
    EvaluateNativeActorBlend_005ab711:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ab713:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005ab715:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab717:
        FST dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab71e:
        FLD dword ptr [esp + 0x80]
    EvaluateNativeActorBlend_005ab725:
        FSUB st(0), st(4)
    EvaluateNativeActorBlend_005ab727:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ab729:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab72b:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ab72d:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab72f:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab731:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab733:
        FLD st(1)
    EvaluateNativeActorBlend_005ab735:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab737:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab739:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab73d:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab741:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ab743:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab747:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab74b:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab752:
        FCOMP qword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005ab756:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab758:
        SAHF
    EvaluateNativeActorBlend_005ab759:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab760:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab767:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab76e:
        JA EvaluateNativeActorBlend_005ab7db
    EvaluateNativeActorBlend_005ab770:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab772:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab779:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab780:
        FLD st(0)
    EvaluateNativeActorBlend_005ab782:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab784:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab788:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ab78a:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab78c:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab790:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab794:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab798:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ab79a:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab79c:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab7a3:
        FCOMP qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ab7a9:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab7ab:
        SAHF
    EvaluateNativeActorBlend_005ab7ac:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab7b3:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab7b5:
        JA EvaluateNativeActorBlend_005ab7db
    EvaluateNativeActorBlend_005ab7b7:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab7be:
        FLD st(0)
    EvaluateNativeActorBlend_005ab7c0:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab7c2:
        FMUL dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab7c6:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab7ca:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab7ce:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab7d2:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab7d4:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab7db:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab7e2:
        FMUL st(4), st(0)
    EvaluateNativeActorBlend_005ab7e4:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab7eb:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab7ed:
        FST dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab7f4:
        FSTP dword ptr [esp + 0xe8]
    EvaluateNativeActorBlend_005ab7fb:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab802:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ab804:
        FST dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab80b:
        FSTP dword ptr [esp + 0xec]
    EvaluateNativeActorBlend_005ab812:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab819:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab81b:
        FST dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab822:
        FSTP dword ptr [esp + 0xf0]
    EvaluateNativeActorBlend_005ab829:
        FXCH st(3)
    EvaluateNativeActorBlend_005ab82b:
        FST dword ptr [esp + 0xf4]
    EvaluateNativeActorBlend_005ab832:
        JMP EvaluateNativeActorBlend_005abae6
    EvaluateNativeActorBlend_005ab837:
        FLD dword ptr [esp + 0x84]
    EvaluateNativeActorBlend_005ab83e:
        FCHS
    EvaluateNativeActorBlend_005ab840:
        FSTP dword ptr [esp + 0x84]
    EvaluateNativeActorBlend_005ab847:
        FLD dword ptr [esp + 0x88]
    EvaluateNativeActorBlend_005ab84e:
        FCHS
    EvaluateNativeActorBlend_005ab850:
        FSTP dword ptr [esp + 0x88]
    EvaluateNativeActorBlend_005ab857:
        FLD dword ptr [esp + 0x8c]
    EvaluateNativeActorBlend_005ab85e:
        FCHS
    EvaluateNativeActorBlend_005ab860:
        FSTP dword ptr [esp + 0x8c]
    EvaluateNativeActorBlend_005ab867:
        FLD dword ptr [esp + 0x80]
    EvaluateNativeActorBlend_005ab86e:
        FCHS
    EvaluateNativeActorBlend_005ab870:
        FSTP dword ptr [esp + 0x80]
    EvaluateNativeActorBlend_005ab877:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab87b:
        FCHS
    EvaluateNativeActorBlend_005ab87d:
        FMUL dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005ab884:
        FSTP dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab888:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab88f:
        FCOMP dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005ab893:
        FNSTSW ax
    EvaluateNativeActorBlend_005ab895:
        SAHF
    EvaluateNativeActorBlend_005ab896:
        JA EvaluateNativeActorBlend_005ab902
    EvaluateNativeActorBlend_005ab898:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab89a:
        FSTP qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab8a1:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab8a8:
        FXCH st(3)
    EvaluateNativeActorBlend_005ab8aa:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab8b1:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab8b5:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab8b9:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ab8bb:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab8bd:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab8c1:
        FLD dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005ab8c8:
        FLD st(0)
    EvaluateNativeActorBlend_005ab8ca:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ab8cc:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab8d0:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab8d2:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ab8d4:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab8d6:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ab8d8:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab8da:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab8dc:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ab8de:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab8e5:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab8ec:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab8f3:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab8fa:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab8fc:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab8fe:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab900:
        JMP EvaluateNativeActorBlend_005ab955
    EvaluateNativeActorBlend_005ab902:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab904:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab90b:
        FLD st(1)
    EvaluateNativeActorBlend_005ab90d:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab90f:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab916:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005ab91a:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab91e:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ab920:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab922:
        FMUL dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005ab926:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ab928:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005ab92c:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005ab92e:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005ab930:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ab932:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab934:
        FADD st(2), st(0)
    EvaluateNativeActorBlend_005ab936:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab938:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab93a:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab93c:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ab93e:
        FSUBP st(1), st(0)
    EvaluateNativeActorBlend_005ab940:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab947:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab94e:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab955:
        FXCH st(5)
    EvaluateNativeActorBlend_005ab957:
        FSTP qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ab95e:
        FXCH st(4)
    EvaluateNativeActorBlend_005ab960:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ab967:
        FXCH st(3)
    EvaluateNativeActorBlend_005ab969:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ab970:
        FLD dword ptr [esp + 0x84]
    EvaluateNativeActorBlend_005ab977:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab97e:
        FSUB st(1), st(0)
    EvaluateNativeActorBlend_005ab980:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ab987:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ab989:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab98b:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab98d:
        FST dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ab994:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab996:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab99d:
        FLD dword ptr [esp + 0x88]
    EvaluateNativeActorBlend_005ab9a4:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ab9a6:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005ab9a8:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab9aa:
        FST dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ab9b1:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab9b3:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab9ba:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab9bc:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ab9be:
        FLD dword ptr [esp + 0x8c]
    EvaluateNativeActorBlend_005ab9c5:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ab9c7:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005ab9c9:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab9cb:
        FST dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ab9d2:
        FLD dword ptr [esp + 0x80]
    EvaluateNativeActorBlend_005ab9d9:
        FSUB st(0), st(4)
    EvaluateNativeActorBlend_005ab9db:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ab9dd:
        FXCH st(2)
    EvaluateNativeActorBlend_005ab9df:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ab9e1:
        FXCH st(1)
    EvaluateNativeActorBlend_005ab9e3:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab9e5:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab9e7:
        FLD st(1)
    EvaluateNativeActorBlend_005ab9e9:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ab9eb:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ab9ed:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005ab9f1:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005ab9f5:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ab9f7:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005ab9fb:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005ab9ff:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005aba06:
        FCOMP qword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005aba0a:
        FNSTSW ax
    EvaluateNativeActorBlend_005aba0c:
        SAHF
    EvaluateNativeActorBlend_005aba0d:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005aba14:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005aba1b:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005aba22:
        JA EvaluateNativeActorBlend_005aba8f
    EvaluateNativeActorBlend_005aba24:
        FXCH st(2)
    EvaluateNativeActorBlend_005aba26:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005aba2d:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005aba34:
        FLD st(0)
    EvaluateNativeActorBlend_005aba36:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005aba38:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005aba3c:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005aba3e:
        FXCH st(1)
    EvaluateNativeActorBlend_005aba40:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005aba44:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005aba48:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005aba4c:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005aba4e:
        FXCH st(1)
    EvaluateNativeActorBlend_005aba50:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005aba57:
        FCOMP qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005aba5d:
        FNSTSW ax
    EvaluateNativeActorBlend_005aba5f:
        SAHF
    EvaluateNativeActorBlend_005aba60:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005aba67:
        FXCH st(2)
    EvaluateNativeActorBlend_005aba69:
        JA EvaluateNativeActorBlend_005aba8f
    EvaluateNativeActorBlend_005aba6b:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005aba72:
        FLD st(0)
    EvaluateNativeActorBlend_005aba74:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005aba76:
        FMUL dword ptr [esp + 0x58]
    EvaluateNativeActorBlend_005aba7a:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005aba7e:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005aba82:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005aba86:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005aba88:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005aba8f:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005aba96:
        FMUL st(4), st(0)
    EvaluateNativeActorBlend_005aba98:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005aba9f:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abaa1:
        FST dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005abaa8:
        FSTP dword ptr [esp + 0xe8]
    EvaluateNativeActorBlend_005abaaf:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005abab6:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abab8:
        FST dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ababf:
        FSTP dword ptr [esp + 0xec]
    EvaluateNativeActorBlend_005abac6:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abacd:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abacf:
        FST dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abad6:
        FSTP dword ptr [esp + 0xf0]
    EvaluateNativeActorBlend_005abadd:
        FXCH st(3)
    EvaluateNativeActorBlend_005abadf:
        FST dword ptr [esp + 0xf4]
    EvaluateNativeActorBlend_005abae6:
        FXCH st(5)
    EvaluateNativeActorBlend_005abae8:
        FMUL dword ptr [actorBlendLiteral_009016e0]
    EvaluateNativeActorBlend_005abaee:
        FLD st(4)
    EvaluateNativeActorBlend_005abaf0:
        FLD st(4)
    EvaluateNativeActorBlend_005abaf2:
        FXCH st(2)
    EvaluateNativeActorBlend_005abaf4:
        FMUL dword ptr [esp + 0x90]
    EvaluateNativeActorBlend_005abafb:
        FXCH st(1)
    EvaluateNativeActorBlend_005abafd:
        FMUL dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005abb04:
        FXCH st(2)
    EvaluateNativeActorBlend_005abb06:
        FMUL dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005abb0d:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abb0f:
        FLD st(2)
    EvaluateNativeActorBlend_005abb11:
        FMUL dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abb18:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abb1a:
        FLD st(3)
    EvaluateNativeActorBlend_005abb1c:
        FMUL st(0), st(7)
    EvaluateNativeActorBlend_005abb1e:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abb20:
        FXCH st(1)
    EvaluateNativeActorBlend_005abb22:
        FST dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005abb29:
        FCOMP dword ptr [actorBlendLiteral_009016c0]
    EvaluateNativeActorBlend_005abb2f:
        FNSTSW ax
    EvaluateNativeActorBlend_005abb31:
        SAHF
    EvaluateNativeActorBlend_005abb32:
        JB EvaluateNativeActorBlend_005abcb6
    EvaluateNativeActorBlend_005abb38:
        FLD dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abb3f:
        FMUL dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005abb46:
        FSTP dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abb4d:
        FCOM dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005abb51:
        FNSTSW ax
    EvaluateNativeActorBlend_005abb53:
        SAHF
    EvaluateNativeActorBlend_005abb54:
        JA EvaluateNativeActorBlend_005abba1
    EvaluateNativeActorBlend_005abb56:
        FXCH st(1)
    EvaluateNativeActorBlend_005abb58:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abb5f:
        FXCH st(1)
    EvaluateNativeActorBlend_005abb61:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abb68:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005abb6c:
        FLD dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abb73:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abb75:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abb77:
        FLD dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005abb7b:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abb7d:
        FLD st(2)
    EvaluateNativeActorBlend_005abb7f:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abb81:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005abb85:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abb87:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abb89:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abb8b:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abb8d:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abb8f:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abb91:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abb98:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abb9f:
        JMP EvaluateNativeActorBlend_005abbee
    EvaluateNativeActorBlend_005abba1:
        FXCH st(1)
    EvaluateNativeActorBlend_005abba3:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abbaa:
        FXCH st(1)
    EvaluateNativeActorBlend_005abbac:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abbb3:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005abbb7:
        FSUBR st(1), st(0)
    EvaluateNativeActorBlend_005abbb9:
        FLD dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abbc0:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abbc2:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abbc4:
        FLD dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005abbc8:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abbca:
        FLD st(2)
    EvaluateNativeActorBlend_005abbcc:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abbce:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005abbd2:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abbd4:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abbd6:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abbd8:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005abbda:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abbdc:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abbde:
        FSUBRP st(1), st(0)
    EvaluateNativeActorBlend_005abbe0:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abbe7:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abbee:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005abbf5:
        FSUB st(0), st(5)
    EvaluateNativeActorBlend_005abbf7:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005abbf9:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005abbfb:
        FXCH st(1)
    EvaluateNativeActorBlend_005abbfd:
        FSUB st(5), st(0)
    EvaluateNativeActorBlend_005abbff:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005abc06:
        FSUB st(0), st(4)
    EvaluateNativeActorBlend_005abc08:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005abc0a:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005abc0c:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abc13:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005abc15:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005abc17:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abc19:
        FXCH st(5)
    EvaluateNativeActorBlend_005abc1b:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abc1d:
        FXCH st(1)
    EvaluateNativeActorBlend_005abc1f:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005abc21:
        FLD st(2)
    EvaluateNativeActorBlend_005abc23:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abc25:
        FLD st(2)
    EvaluateNativeActorBlend_005abc27:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abc29:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abc2b:
        FLD st(1)
    EvaluateNativeActorBlend_005abc2d:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abc2f:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abc31:
        FLD st(4)
    EvaluateNativeActorBlend_005abc33:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abc35:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abc37:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005abc3b:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abc3d:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005abc41:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005abc45:
        FXCH st(1)
    EvaluateNativeActorBlend_005abc47:
        FCOM qword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005abc4b:
        FNSTSW ax
    EvaluateNativeActorBlend_005abc4d:
        SAHF
    EvaluateNativeActorBlend_005abc4e:
        JA EvaluateNativeActorBlend_005abc87
    EvaluateNativeActorBlend_005abc50:
        FLD st(1)
    EvaluateNativeActorBlend_005abc52:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abc54:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abc56:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005abc5a:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005abc5e:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005abc62:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abc64:
        FCOM qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005abc6a:
        FNSTSW ax
    EvaluateNativeActorBlend_005abc6c:
        SAHF
    EvaluateNativeActorBlend_005abc6d:
        JA EvaluateNativeActorBlend_005abc87
    EvaluateNativeActorBlend_005abc6f:
        FLD st(1)
    EvaluateNativeActorBlend_005abc71:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abc73:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abc75:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005abc79:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abc7b:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005abc7f:
        FLD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005abc83:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abc85:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abc87:
        FSTP st(0)
    EvaluateNativeActorBlend_005abc89:
        FMUL st(3), st(0)
    EvaluateNativeActorBlend_005abc8b:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005abc8d:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005abc8f:
        FXCH st(3)
    EvaluateNativeActorBlend_005abc91:
        FSTP dword ptr [esp + 0x108]
    EvaluateNativeActorBlend_005abc98:
        FXCH st(2)
    EvaluateNativeActorBlend_005abc9a:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005abc9c:
        FSTP dword ptr [esp + 0x10c]
    EvaluateNativeActorBlend_005abca3:
        FSTP dword ptr [esp + 0x110]
    EvaluateNativeActorBlend_005abcaa:
        FSTP dword ptr [esp + 0x114]
    EvaluateNativeActorBlend_005abcb1:
        JMP EvaluateNativeActorBlend_005abed5
    EvaluateNativeActorBlend_005abcb6:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005abcbd:
        FCHS
    EvaluateNativeActorBlend_005abcbf:
        FXCH st(6)
    EvaluateNativeActorBlend_005abcc1:
        FCHS
    EvaluateNativeActorBlend_005abcc3:
        FXCH st(6)
    EvaluateNativeActorBlend_005abcc5:
        FSTP dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005abccc:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005abcd3:
        FCHS
    EvaluateNativeActorBlend_005abcd5:
        FSTP dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005abcdc:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abce3:
        FCHS
    EvaluateNativeActorBlend_005abce5:
        FSTP dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abcec:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005abcf3:
        FCHS
    EvaluateNativeActorBlend_005abcf5:
        FLD dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abcfc:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abcfe:
        FSTP dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abd05:
        FCOM dword ptr [esp + 0x4c]
    EvaluateNativeActorBlend_005abd09:
        FNSTSW ax
    EvaluateNativeActorBlend_005abd0b:
        SAHF
    EvaluateNativeActorBlend_005abd0c:
        JA EvaluateNativeActorBlend_005abd59
    EvaluateNativeActorBlend_005abd0e:
        FXCH st(1)
    EvaluateNativeActorBlend_005abd10:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abd17:
        FXCH st(1)
    EvaluateNativeActorBlend_005abd19:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abd20:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005abd24:
        FLD dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abd2b:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abd2d:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abd2f:
        FLD dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005abd33:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abd35:
        FLD st(2)
    EvaluateNativeActorBlend_005abd37:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abd39:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005abd3d:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abd3f:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abd41:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abd43:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abd45:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abd47:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abd49:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abd50:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abd57:
        JMP EvaluateNativeActorBlend_005abda6
    EvaluateNativeActorBlend_005abd59:
        FXCH st(1)
    EvaluateNativeActorBlend_005abd5b:
        FSTP qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abd62:
        FXCH st(1)
    EvaluateNativeActorBlend_005abd64:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abd6b:
        FLD dword ptr [esp + 0x7c]
    EvaluateNativeActorBlend_005abd6f:
        FSUBR st(1), st(0)
    EvaluateNativeActorBlend_005abd71:
        FLD dword ptr [esp + 0x94]
    EvaluateNativeActorBlend_005abd78:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abd7a:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abd7c:
        FLD dword ptr [esp + 0x78]
    EvaluateNativeActorBlend_005abd80:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abd82:
        FLD st(2)
    EvaluateNativeActorBlend_005abd84:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abd86:
        FLD dword ptr [esp + 0x74]
    EvaluateNativeActorBlend_005abd8a:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abd8c:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005abd8e:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abd90:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005abd92:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abd94:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abd96:
        FSUBRP st(1), st(0)
    EvaluateNativeActorBlend_005abd98:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005abd9f:
        FLD qword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005abda6:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005abdad:
        FSUB st(0), st(5)
    EvaluateNativeActorBlend_005abdaf:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005abdb1:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005abdb3:
        FXCH st(1)
    EvaluateNativeActorBlend_005abdb5:
        FSUB st(5), st(0)
    EvaluateNativeActorBlend_005abdb7:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005abdbe:
        FSUB st(0), st(4)
    EvaluateNativeActorBlend_005abdc0:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005abdc2:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005abdc4:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005abdcb:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005abdcd:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005abdcf:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005abdd1:
        FXCH st(5)
    EvaluateNativeActorBlend_005abdd3:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abdd5:
        FXCH st(1)
    EvaluateNativeActorBlend_005abdd7:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005abdd9:
        FLD st(2)
    EvaluateNativeActorBlend_005abddb:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abddd:
        FLD st(2)
    EvaluateNativeActorBlend_005abddf:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abde1:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abde3:
        FLD st(1)
    EvaluateNativeActorBlend_005abde5:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abde7:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abde9:
        FLD st(4)
    EvaluateNativeActorBlend_005abdeb:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abded:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abdef:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005abdf3:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abdf5:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005abdf9:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005abdfd:
        FXCH st(1)
    EvaluateNativeActorBlend_005abdff:
        FCOM qword ptr [esp + 0x60]
    EvaluateNativeActorBlend_005abe03:
        FNSTSW ax
    EvaluateNativeActorBlend_005abe05:
        SAHF
    EvaluateNativeActorBlend_005abe06:
        JA EvaluateNativeActorBlend_005abe3f
    EvaluateNativeActorBlend_005abe08:
        FLD st(1)
    EvaluateNativeActorBlend_005abe0a:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abe0c:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abe0e:
        FADD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005abe12:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005abe16:
        FADD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005abe1a:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abe1c:
        FCOM qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005abe22:
        FNSTSW ax
    EvaluateNativeActorBlend_005abe24:
        SAHF
    EvaluateNativeActorBlend_005abe25:
        JA EvaluateNativeActorBlend_005abe3f
    EvaluateNativeActorBlend_005abe27:
        FLD st(1)
    EvaluateNativeActorBlend_005abe29:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005abe2b:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005abe2d:
        FLD dword ptr [esp + 0x6c]
    EvaluateNativeActorBlend_005abe31:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005abe33:
        FMUL dword ptr [esp + 0x68]
    EvaluateNativeActorBlend_005abe37:
        FLD dword ptr [esp + 0x70]
    EvaluateNativeActorBlend_005abe3b:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005abe3d:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005abe3f:
        FSTP st(0)
    EvaluateNativeActorBlend_005abe41:
        FMUL st(3), st(0)
    EvaluateNativeActorBlend_005abe43:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005abe45:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005abe47:
        FXCH st(3)
    EvaluateNativeActorBlend_005abe49:
        FSTP dword ptr [esp + 0x108]
    EvaluateNativeActorBlend_005abe50:
        FXCH st(2)
    EvaluateNativeActorBlend_005abe52:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005abe54:
        FSTP dword ptr [esp + 0x10c]
    EvaluateNativeActorBlend_005abe5b:
        FSTP dword ptr [esp + 0x110]
    EvaluateNativeActorBlend_005abe62:
        FSTP dword ptr [esp + 0x114]
    EvaluateNativeActorBlend_005abe69:
        JMP EvaluateNativeActorBlend_005abed5
    EvaluateNativeActorBlend_005abe6b:
        ADD eax, eax
    EvaluateNativeActorBlend_005abe6d:
        ADD eax, eax
    EvaluateNativeActorBlend_005abe6f:
        ADD eax, eax
    EvaluateNativeActorBlend_005abe71:
        MOV edx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005abe75:
        MOV edx, dword ptr [esi + edx]
    EvaluateNativeActorBlend_005abe78:
        MOV ecx, dword ptr [edx + eax*8 - 0x30]
    EvaluateNativeActorBlend_005abe7c:
        MOV dword ptr [esp + 0x108], ecx
    EvaluateNativeActorBlend_005abe83:
        MOV ebx, dword ptr [edx + eax*8 - 0x2c]
    EvaluateNativeActorBlend_005abe87:
        MOV dword ptr [esp + 0x10c], ebx
    EvaluateNativeActorBlend_005abe8e:
        MOV esi, dword ptr [edx + eax*8 - 0x28]
    EvaluateNativeActorBlend_005abe92:
        MOV dword ptr [esp + 0x110], esi
    EvaluateNativeActorBlend_005abe99:
        MOV eax, dword ptr [edx + eax*8 - 0x24]
    EvaluateNativeActorBlend_005abe9d:
        MOV dword ptr [esp + 0x114], eax
    EvaluateNativeActorBlend_005abea4:
        JMP EvaluateNativeActorBlend_005abed5
    EvaluateNativeActorBlend_005abea6:
        MOV eax, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005abeaa:
        MOV esi, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005abead:
        MOV edx, dword ptr [esi + 0x10]
    EvaluateNativeActorBlend_005abeb0:
        MOV dword ptr [esp + 0x108], edx
    EvaluateNativeActorBlend_005abeb7:
        MOV ecx, dword ptr [esi + 0x14]
    EvaluateNativeActorBlend_005abeba:
        MOV dword ptr [esp + 0x10c], ecx
    EvaluateNativeActorBlend_005abec1:
        MOV ebx, dword ptr [esi + 0x18]
    EvaluateNativeActorBlend_005abec4:
        MOV dword ptr [esp + 0x110], ebx
    EvaluateNativeActorBlend_005abecb:
        MOV eax, dword ptr [esi + 0x1c]
    EvaluateNativeActorBlend_005abece:
        MOV dword ptr [esp + 0x114], eax
    EvaluateNativeActorBlend_005abed5:
        MOV ecx, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005abed9:
        MOV ebx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005abedd:
        MOV edx, dword ptr [ecx + ebx*4 + 0x90]
    EvaluateNativeActorBlend_005abee4:
        ADD edx, edx
    EvaluateNativeActorBlend_005abee6:
        MOV esi, dword ptr [esp + 0x108]
    EvaluateNativeActorBlend_005abeed:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005abef1:
        MOV dword ptr [eax + edx*8], esi
    EvaluateNativeActorBlend_005abef4:
        MOV esi, dword ptr [esp + 0x10c]
    EvaluateNativeActorBlend_005abefb:
        MOV dword ptr [eax + edx*8 + 4], esi
    EvaluateNativeActorBlend_005abeff:
        MOV esi, dword ptr [esp + 0x110]
    EvaluateNativeActorBlend_005abf06:
        MOV dword ptr [eax + edx*8 + 8], esi
    EvaluateNativeActorBlend_005abf0a:
        MOV esi, dword ptr [esp + 0x114]
    EvaluateNativeActorBlend_005abf11:
        MOV dword ptr [eax + edx*8 + 0xc], esi
    EvaluateNativeActorBlend_005abf15:
        MOV eax, dword ptr [esp + 0x1c]
    EvaluateNativeActorBlend_005abf19:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005abf20:
        FADD dword ptr [ecx + ebx*4 + 0x8c]
    EvaluateNativeActorBlend_005abf27:
        FSTP dword ptr [ecx + ebx*4 + 0x8c]
    EvaluateNativeActorBlend_005abf2e:
        INC dword ptr [ecx + ebx*4 + 0x90]
    EvaluateNativeActorBlend_005abf35:
        MOV ecx, dword ptr [eax + 0x58]
    EvaluateNativeActorBlend_005abf38:
        INC edi
    EvaluateNativeActorBlend_005abf39:
        CMP edi, ecx
    EvaluateNativeActorBlend_005abf3b:
        JL EvaluateNativeActorBlend_005aae9c
    EvaluateNativeActorBlend_005abf41:
        MOV edx, dword ptr [esp + 0x20]
    EvaluateNativeActorBlend_005abf45:
        MOV ebx, dword ptr [esp + 0x14]
    EvaluateNativeActorBlend_005abf49:
        MOV esi, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005abf4d:
        INC edx
    EvaluateNativeActorBlend_005abf4e:
        CMP edx, ebx
    EvaluateNativeActorBlend_005abf50:
        JL EvaluateNativeActorBlend_005aa911
    EvaluateNativeActorBlend_005abf56:
        MOV edi, dword ptr [esp + 0x10]
    EvaluateNativeActorBlend_005abf5a:
        XOR eax, eax
    EvaluateNativeActorBlend_005abf5c:
        TEST edi, edi
    EvaluateNativeActorBlend_005abf5e:
        JLE EvaluateNativeActorBlend_005ac07e
    EvaluateNativeActorBlend_005abf64:
        LEA edx, [eax + eax]
    EvaluateNativeActorBlend_005abf67:
        ADD edx, edx
    EvaluateNativeActorBlend_005abf69:
        ADD edx, edx
    EvaluateNativeActorBlend_005abf6b:
        LEA ebx, [edx + edx]
    EvaluateNativeActorBlend_005abf6e:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005abf70:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005abf72:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005abf74:
        SUB ebx, edx
    EvaluateNativeActorBlend_005abf76:
        MOV dword ptr [esp + 0x10], edi
    EvaluateNativeActorBlend_005abf7a:
        MOV dword ptr [esp + 0x24], esi
    EvaluateNativeActorBlend_005abf7e:
        MOV ecx, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005abf82:
        MOV ecx, dword ptr [ecx + 0x40]
    EvaluateNativeActorBlend_005abf85:
        LEA edx, [ebx + ecx]
    EvaluateNativeActorBlend_005abf88:
        MOV dword ptr [esp + 0x44], edx
    EvaluateNativeActorBlend_005abf8c:
        MOV edx, dword ptr [edx + 0x74]
    EvaluateNativeActorBlend_005abf8f:
        TEST edx, edx
    EvaluateNativeActorBlend_005abf91:
        JLE EvaluateNativeActorBlend_005abfa2
    EvaluateNativeActorBlend_005abf93:
        MOV edx, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005abf97:
        MOV esi, dword ptr [edx + 0x70]
    EvaluateNativeActorBlend_005abf9a:
        MOV byte ptr [eax + esi], 1
    EvaluateNativeActorBlend_005abf9e:
        MOV edx, dword ptr [ebx + ecx + 0x74]
    EvaluateNativeActorBlend_005abfa2:
        CMP edx, 1
    EvaluateNativeActorBlend_005abfa5:
        JLE EvaluateNativeActorBlend_005ac068
    EvaluateNativeActorBlend_005abfab:
        FLD dword ptr [ebx + ecx + 0x54]
    EvaluateNativeActorBlend_005abfaf:
        MOV esi, 1
    EvaluateNativeActorBlend_005abfb4:
        FLD dword ptr [ebx + ecx]
    EvaluateNativeActorBlend_005abfb7:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005abfb9:
        FLD dword ptr [ebx + ecx + 4]
    EvaluateNativeActorBlend_005abfbd:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005abfbf:
        FLD dword ptr [ebx + ecx + 8]
    EvaluateNativeActorBlend_005abfc3:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005abfc5:
        FLD dword ptr [ebx + ecx + 0x70]
    EvaluateNativeActorBlend_005abfc9:
        FDIV st(2), st(0)
    EvaluateNativeActorBlend_005abfcb:
        FDIV st(1), st(0)
    EvaluateNativeActorBlend_005abfcd:
        FDIV st(3), st(0)
    EvaluateNativeActorBlend_005abfcf:
        MOV dword ptr [esp + 0x48], esi
    EvaluateNativeActorBlend_005abfd3:
        JLE EvaluateNativeActorBlend_005acc6c
    EvaluateNativeActorBlend_005abfd9:
        LEA edi, [esi + esi]
    EvaluateNativeActorBlend_005abfdc:
        ADD edi, edi
    EvaluateNativeActorBlend_005abfde:
        LEA esi, [edi + edi]
    EvaluateNativeActorBlend_005abfe1:
        ADD esi, edi
    EvaluateNativeActorBlend_005abfe3:
        MOV edi, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005abfe7:
        ADD esi, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005abfeb:
        MOV dword ptr [esp + 0x50], esi
    EvaluateNativeActorBlend_005abfef:
        MOV dword ptr [esp + 0x54], eax
    EvaluateNativeActorBlend_005abff3:
        MOV eax, esi
    EvaluateNativeActorBlend_005abff5:
        MOV esi, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005abff9:
        JMP EvaluateNativeActorBlend_005abffd
    EvaluateNativeActorBlend_005abffb:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005abffd:
        FLD dword ptr [esi + edi*4 + 0x54]
    EvaluateNativeActorBlend_005ac001:
        INC edi
    EvaluateNativeActorBlend_005ac002:
        FLD dword ptr [eax]
    EvaluateNativeActorBlend_005ac004:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac006:
        FDIV st(0), st(2)
    EvaluateNativeActorBlend_005ac008:
        FLD dword ptr [eax + 4]
    EvaluateNativeActorBlend_005ac00b:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ac00d:
        FDIV st(0), st(3)
    EvaluateNativeActorBlend_005ac00f:
        FLD dword ptr [eax + 8]
    EvaluateNativeActorBlend_005ac012:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac014:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac016:
        FDIV st(0), st(3)
    EvaluateNativeActorBlend_005ac018:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac01a:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005ac01c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac01e:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac020:
        ADD eax, 0xc
    EvaluateNativeActorBlend_005ac023:
        CMP edi, edx
    EvaluateNativeActorBlend_005ac025:
        JL EvaluateNativeActorBlend_005abffb
    EvaluateNativeActorBlend_005ac027:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac029:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac02b:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005ac02f:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac031:
        FSTP dword ptr [esp + 0x120]
    EvaluateNativeActorBlend_005ac038:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac03a:
        FSTP dword ptr [esp + 0x11c]
    EvaluateNativeActorBlend_005ac041:
        FSTP dword ptr [esp + 0x118]
    EvaluateNativeActorBlend_005ac048:
        MOV edx, dword ptr [esp + 0x118]
    EvaluateNativeActorBlend_005ac04f:
        MOV esi, dword ptr [esp + 0x11c]
    EvaluateNativeActorBlend_005ac056:
        MOV edi, dword ptr [esp + 0x120]
    EvaluateNativeActorBlend_005ac05d:
        MOV dword ptr [ebx + ecx], edx
    EvaluateNativeActorBlend_005ac060:
        MOV dword ptr [ebx + ecx + 4], esi
    EvaluateNativeActorBlend_005ac064:
        MOV dword ptr [ebx + ecx + 8], edi
    EvaluateNativeActorBlend_005ac068:
        ADD ebx, 0x78
    EvaluateNativeActorBlend_005ac06b:
        INC eax
    EvaluateNativeActorBlend_005ac06c:
        MOV edx, dword ptr [esp + 0x10]
    EvaluateNativeActorBlend_005ac070:
        CMP eax, edx
    EvaluateNativeActorBlend_005ac072:
        JL EvaluateNativeActorBlend_005abf7e
    EvaluateNativeActorBlend_005ac078:
        MOV edi, edx
    EvaluateNativeActorBlend_005ac07a:
        MOV esi, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005ac07e:
        XOR eax, eax
    EvaluateNativeActorBlend_005ac080:
        TEST edi, edi
    EvaluateNativeActorBlend_005ac082:
        JLE EvaluateNativeActorBlend_005ac1a2
    EvaluateNativeActorBlend_005ac088:
        LEA edx, [eax + eax]
    EvaluateNativeActorBlend_005ac08b:
        ADD edx, edx
    EvaluateNativeActorBlend_005ac08d:
        ADD edx, edx
    EvaluateNativeActorBlend_005ac08f:
        LEA ebx, [edx + edx]
    EvaluateNativeActorBlend_005ac092:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005ac094:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005ac096:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005ac098:
        SUB ebx, edx
    EvaluateNativeActorBlend_005ac09a:
        MOV dword ptr [esp + 0x10], edi
    EvaluateNativeActorBlend_005ac09e:
        MOV dword ptr [esp + 0x24], esi
    EvaluateNativeActorBlend_005ac0a2:
        MOV ecx, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005ac0a6:
        MOV ecx, dword ptr [ecx + 0x44]
    EvaluateNativeActorBlend_005ac0a9:
        LEA edx, [ebx + ecx]
    EvaluateNativeActorBlend_005ac0ac:
        MOV dword ptr [esp + 0x44], edx
    EvaluateNativeActorBlend_005ac0b0:
        MOV edx, dword ptr [edx + 0x74]
    EvaluateNativeActorBlend_005ac0b3:
        TEST edx, edx
    EvaluateNativeActorBlend_005ac0b5:
        JLE EvaluateNativeActorBlend_005ac0c6
    EvaluateNativeActorBlend_005ac0b7:
        MOV edx, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005ac0bb:
        MOV esi, dword ptr [edx + 0x70]
    EvaluateNativeActorBlend_005ac0be:
        MOV byte ptr [eax + esi], 1
    EvaluateNativeActorBlend_005ac0c2:
        MOV edx, dword ptr [ebx + ecx + 0x74]
    EvaluateNativeActorBlend_005ac0c6:
        CMP edx, 1
    EvaluateNativeActorBlend_005ac0c9:
        JLE EvaluateNativeActorBlend_005ac18c
    EvaluateNativeActorBlend_005ac0cf:
        FLD dword ptr [ebx + ecx + 0x54]
    EvaluateNativeActorBlend_005ac0d3:
        MOV esi, 1
    EvaluateNativeActorBlend_005ac0d8:
        FLD dword ptr [ebx + ecx]
    EvaluateNativeActorBlend_005ac0db:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac0dd:
        FLD dword ptr [ebx + ecx + 4]
    EvaluateNativeActorBlend_005ac0e1:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ac0e3:
        FLD dword ptr [ebx + ecx + 8]
    EvaluateNativeActorBlend_005ac0e7:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac0e9:
        FLD dword ptr [ebx + ecx + 0x70]
    EvaluateNativeActorBlend_005ac0ed:
        FDIV st(2), st(0)
    EvaluateNativeActorBlend_005ac0ef:
        FDIV st(1), st(0)
    EvaluateNativeActorBlend_005ac0f1:
        FDIV st(3), st(0)
    EvaluateNativeActorBlend_005ac0f3:
        MOV dword ptr [esp + 0x48], esi
    EvaluateNativeActorBlend_005ac0f7:
        JLE EvaluateNativeActorBlend_005acc4c
    EvaluateNativeActorBlend_005ac0fd:
        LEA edi, [esi + esi]
    EvaluateNativeActorBlend_005ac100:
        ADD edi, edi
    EvaluateNativeActorBlend_005ac102:
        LEA esi, [edi + edi]
    EvaluateNativeActorBlend_005ac105:
        ADD esi, edi
    EvaluateNativeActorBlend_005ac107:
        MOV edi, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005ac10b:
        ADD esi, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005ac10f:
        MOV dword ptr [esp + 0x50], esi
    EvaluateNativeActorBlend_005ac113:
        MOV dword ptr [esp + 0x54], eax
    EvaluateNativeActorBlend_005ac117:
        MOV eax, esi
    EvaluateNativeActorBlend_005ac119:
        MOV esi, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005ac11d:
        JMP EvaluateNativeActorBlend_005ac121
    EvaluateNativeActorBlend_005ac11f:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac121:
        FLD dword ptr [esi + edi*4 + 0x54]
    EvaluateNativeActorBlend_005ac125:
        INC edi
    EvaluateNativeActorBlend_005ac126:
        FLD dword ptr [eax]
    EvaluateNativeActorBlend_005ac128:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac12a:
        FDIV st(0), st(2)
    EvaluateNativeActorBlend_005ac12c:
        FLD dword ptr [eax + 4]
    EvaluateNativeActorBlend_005ac12f:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ac131:
        FDIV st(0), st(3)
    EvaluateNativeActorBlend_005ac133:
        FLD dword ptr [eax + 8]
    EvaluateNativeActorBlend_005ac136:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac138:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac13a:
        FDIV st(0), st(3)
    EvaluateNativeActorBlend_005ac13c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac13e:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005ac140:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac142:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac144:
        ADD eax, 0xc
    EvaluateNativeActorBlend_005ac147:
        CMP edi, edx
    EvaluateNativeActorBlend_005ac149:
        JL EvaluateNativeActorBlend_005ac11f
    EvaluateNativeActorBlend_005ac14b:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac14d:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac14f:
        MOV eax, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005ac153:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac155:
        FSTP dword ptr [esp + 0x12c]
    EvaluateNativeActorBlend_005ac15c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac15e:
        FSTP dword ptr [esp + 0x128]
    EvaluateNativeActorBlend_005ac165:
        FSTP dword ptr [esp + 0x124]
    EvaluateNativeActorBlend_005ac16c:
        MOV edx, dword ptr [esp + 0x124]
    EvaluateNativeActorBlend_005ac173:
        MOV esi, dword ptr [esp + 0x128]
    EvaluateNativeActorBlend_005ac17a:
        MOV edi, dword ptr [esp + 0x12c]
    EvaluateNativeActorBlend_005ac181:
        MOV dword ptr [ebx + ecx], edx
    EvaluateNativeActorBlend_005ac184:
        MOV dword ptr [ebx + ecx + 4], esi
    EvaluateNativeActorBlend_005ac188:
        MOV dword ptr [ebx + ecx + 8], edi
    EvaluateNativeActorBlend_005ac18c:
        ADD ebx, 0x78
    EvaluateNativeActorBlend_005ac18f:
        INC eax
    EvaluateNativeActorBlend_005ac190:
        MOV edx, dword ptr [esp + 0x10]
    EvaluateNativeActorBlend_005ac194:
        CMP eax, edx
    EvaluateNativeActorBlend_005ac196:
        JL EvaluateNativeActorBlend_005ac0a2
    EvaluateNativeActorBlend_005ac19c:
        MOV edi, edx
    EvaluateNativeActorBlend_005ac19e:
        MOV esi, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005ac1a2:
        XOR edx, edx
    EvaluateNativeActorBlend_005ac1a4:
        TEST edi, edi
    EvaluateNativeActorBlend_005ac1a6:
        JLE EvaluateNativeActorBlend_005aca19
    EvaluateNativeActorBlend_005ac1ac:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac1b2:
        LEA eax, [edx + edx*8]
    EvaluateNativeActorBlend_005ac1b5:
        LEA ebx, [edx + eax*4]
    EvaluateNativeActorBlend_005ac1b8:
        FLD dword ptr [actorBlendLiteral_009016c0]
    EvaluateNativeActorBlend_005ac1be:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005ac1c0:
        ADD ebx, ebx
    EvaluateNativeActorBlend_005ac1c2:
        FLD dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ac1c8:
        FLD dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ac1ce:
        FLD dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac1d4:
        FLD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac1da:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac1e0:
        FLD qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ac1e6:
        MOV dword ptr [esp + 0x10], edi
    EvaluateNativeActorBlend_005ac1ea:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1ec:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1ee:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1f0:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1f2:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1f4:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1f6:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1f8:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac1fa:
        MOV ecx, dword ptr [esi + 0x48]
    EvaluateNativeActorBlend_005ac1fd:
        LEA edi, [ebx + ecx]
    EvaluateNativeActorBlend_005ac200:
        MOV eax, dword ptr [edi + 0x90]
    EvaluateNativeActorBlend_005ac206:
        TEST eax, eax
    EvaluateNativeActorBlend_005ac208:
        JLE EvaluateNativeActorBlend_005ac218
    EvaluateNativeActorBlend_005ac20a:
        MOV eax, dword ptr [esi + 0x70]
    EvaluateNativeActorBlend_005ac20d:
        MOV byte ptr [edx + eax], 1
    EvaluateNativeActorBlend_005ac211:
        MOV eax, dword ptr [ebx + ecx + 0x90]
    EvaluateNativeActorBlend_005ac218:
        CMP eax, 1
    EvaluateNativeActorBlend_005ac21b:
        JLE EvaluateNativeActorBlend_005aca06
    EvaluateNativeActorBlend_005ac221:
        FLD dword ptr [ebx + ecx + 0x74]
    EvaluateNativeActorBlend_005ac225:
        FLD dword ptr [ebx + ecx + 0x70]
    EvaluateNativeActorBlend_005ac229:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ac22b:
        FDIV st(1), st(0)
    EvaluateNativeActorBlend_005ac22d:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ac234:
        FLD dword ptr [ebx + ecx]
    EvaluateNativeActorBlend_005ac237:
        FLD dword ptr [ebx + ecx + 0x10]
    EvaluateNativeActorBlend_005ac23b:
        FLD st(1)
    EvaluateNativeActorBlend_005ac23d:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac23f:
        FLD dword ptr [ebx + ecx + 0x14]
    EvaluateNativeActorBlend_005ac243:
        FST dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac24a:
        FLD dword ptr [ebx + ecx + 0x18]
    EvaluateNativeActorBlend_005ac24e:
        FLD dword ptr [ebx + ecx + 0x1c]
    EvaluateNativeActorBlend_005ac252:
        FLD dword ptr [ebx + ecx + 4]
    EvaluateNativeActorBlend_005ac256:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac258:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac25a:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac25c:
        FLD dword ptr [ebx + ecx + 8]
    EvaluateNativeActorBlend_005ac260:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac262:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac264:
        FLD dword ptr [ebx + ecx + 0xc]
    EvaluateNativeActorBlend_005ac268:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ac26a:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac26c:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac26e:
        FCOM dword ptr [actorBlendLiteral_009016c0]
    EvaluateNativeActorBlend_005ac274:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac276:
        SAHF
    EvaluateNativeActorBlend_005ac277:
        JB EvaluateNativeActorBlend_005ac3ee
    EvaluateNativeActorBlend_005ac27d:
        FSTP st(2)
    EvaluateNativeActorBlend_005ac27f:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac281:
        FMUL dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ac287:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac289:
        FCOM dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ac28f:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac291:
        SAHF
    EvaluateNativeActorBlend_005ac292:
        JA EvaluateNativeActorBlend_005ac2be
    EvaluateNativeActorBlend_005ac294:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac29a:
        FADD st(4), st(0)
    EvaluateNativeActorBlend_005ac29c:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac29e:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac2a0:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac2a6:
        FLD st(1)
    EvaluateNativeActorBlend_005ac2a8:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac2aa:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac2b0:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ac2b2:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ac2b4:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac2b6:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005ac2b8:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac2ba:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac2bc:
        JMP EvaluateNativeActorBlend_005ac2ee
    EvaluateNativeActorBlend_005ac2be:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac2c4:
        FSUBR st(1), st(0)
    EvaluateNativeActorBlend_005ac2c6:
        FADD st(4), st(0)
    EvaluateNativeActorBlend_005ac2c8:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac2ca:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac2cc:
        FLD st(1)
    EvaluateNativeActorBlend_005ac2ce:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac2d0:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac2d6:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ac2d8:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac2de:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ac2e0:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ac2e2:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac2e4:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac2e6:
        FADD st(0), st(5)
    EvaluateNativeActorBlend_005ac2e8:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac2ea:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac2ec:
        FSUBP st(3), st(0)
    EvaluateNativeActorBlend_005ac2ee:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ac2f0:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ac2f2:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac2f4:
        FST dword ptr [esp + 0x130]
    EvaluateNativeActorBlend_005ac2fb:
        FLD dword ptr [ebx + ecx + 0x14]
    EvaluateNativeActorBlend_005ac2ff:
        FSUB dword ptr [ebx + ecx + 4]
    EvaluateNativeActorBlend_005ac303:
        FMUL st(0), st(2)
    EvaluateNativeActorBlend_005ac305:
        FADD dword ptr [ebx + ecx + 4]
    EvaluateNativeActorBlend_005ac309:
        FLD st(0)
    EvaluateNativeActorBlend_005ac30b:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac30d:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac30f:
        FST dword ptr [esp + 0x134]
    EvaluateNativeActorBlend_005ac316:
        FLD dword ptr [ebx + ecx + 0x18]
    EvaluateNativeActorBlend_005ac31a:
        FSUB dword ptr [ebx + ecx + 8]
    EvaluateNativeActorBlend_005ac31e:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac320:
        FADD dword ptr [ebx + ecx + 8]
    EvaluateNativeActorBlend_005ac324:
        FLD st(0)
    EvaluateNativeActorBlend_005ac326:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac328:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac32a:
        FST dword ptr [esp + 0x138]
    EvaluateNativeActorBlend_005ac331:
        FLD dword ptr [ebx + ecx + 0x1c]
    EvaluateNativeActorBlend_005ac335:
        FSUB dword ptr [ebx + ecx + 0xc]
    EvaluateNativeActorBlend_005ac339:
        FMULP st(6), st(0)
    EvaluateNativeActorBlend_005ac33b:
        FLD st(4)
    EvaluateNativeActorBlend_005ac33d:
        FXCH st(6)
    EvaluateNativeActorBlend_005ac33f:
        FADD dword ptr [ebx + ecx + 0xc]
    EvaluateNativeActorBlend_005ac343:
        FXCH st(6)
    EvaluateNativeActorBlend_005ac345:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac347:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac349:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac34b:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac34d:
        FLD st(4)
    EvaluateNativeActorBlend_005ac34f:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac351:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac353:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac359:
        FADD st(0), st(3)
    EvaluateNativeActorBlend_005ac35b:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac361:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac367:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac369:
        FCOM qword ptr [actorBlendLiteral_00901698]
    EvaluateNativeActorBlend_005ac36f:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac371:
        SAHF
    EvaluateNativeActorBlend_005ac372:
        JA EvaluateNativeActorBlend_005ac3b3
    EvaluateNativeActorBlend_005ac374:
        FLD st(3)
    EvaluateNativeActorBlend_005ac376:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac378:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac37a:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac380:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac386:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac38c:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac38e:
        FCOM qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ac394:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac396:
        SAHF
    EvaluateNativeActorBlend_005ac397:
        JA EvaluateNativeActorBlend_005ac3b3
    EvaluateNativeActorBlend_005ac399:
        FLD st(3)
    EvaluateNativeActorBlend_005ac39b:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac39d:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac39f:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac3a5:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac3ab:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac3b1:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac3b3:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac3b5:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac3b7:
        FMUL st(3), st(0)
    EvaluateNativeActorBlend_005ac3b9:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ac3bb:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ac3bd:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac3bf:
        FST dword ptr [esp + 0x130]
    EvaluateNativeActorBlend_005ac3c6:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac3c8:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac3ca:
        FST dword ptr [esp + 0x134]
    EvaluateNativeActorBlend_005ac3d1:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac3d3:
        FST dword ptr [esp + 0x138]
    EvaluateNativeActorBlend_005ac3da:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac3dc:
        FST dword ptr [esp + 0x13c]
    EvaluateNativeActorBlend_005ac3e3:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac3e5:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac3e7:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac3e9:
        JMP EvaluateNativeActorBlend_005ac597
    EvaluateNativeActorBlend_005ac3ee:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac3f0:
        FCHS
    EvaluateNativeActorBlend_005ac3f2:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac3f4:
        FCHS
    EvaluateNativeActorBlend_005ac3f6:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac3f8:
        FCHS
    EvaluateNativeActorBlend_005ac3fa:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac401:
        FCHS
    EvaluateNativeActorBlend_005ac403:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac405:
        FCHS
    EvaluateNativeActorBlend_005ac407:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac409:
        FSTP dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac410:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac412:
        FMUL dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ac418:
        FXCH st(5)
    EvaluateNativeActorBlend_005ac41a:
        FCOM dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ac420:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac422:
        SAHF
    EvaluateNativeActorBlend_005ac423:
        JA EvaluateNativeActorBlend_005ac463
    EvaluateNativeActorBlend_005ac425:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac427:
        FSTP qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ac42e:
        FLD st(3)
    EvaluateNativeActorBlend_005ac430:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac436:
        FADD st(6), st(0)
    EvaluateNativeActorBlend_005ac438:
        FXCH st(6)
    EvaluateNativeActorBlend_005ac43a:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac43c:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac442:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ac444:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac44a:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac44c:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac44e:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac450:
        FXCH st(6)
    EvaluateNativeActorBlend_005ac452:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac454:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005ac456:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac458:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac45a:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ac461:
        JMP EvaluateNativeActorBlend_005ac4a1
    EvaluateNativeActorBlend_005ac463:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac465:
        FSTP qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ac46c:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac472:
        FSUBR st(4), st(0)
    EvaluateNativeActorBlend_005ac474:
        FADD st(5), st(0)
    EvaluateNativeActorBlend_005ac476:
        FXCH st(5)
    EvaluateNativeActorBlend_005ac478:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac47a:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac480:
        FLD st(4)
    EvaluateNativeActorBlend_005ac482:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac484:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac48a:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac48c:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac48e:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac490:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac492:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac494:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac496:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac498:
        FSUBP st(4), st(0)
    EvaluateNativeActorBlend_005ac49a:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ac4a1:
        FSUB st(1), st(0)
    EvaluateNativeActorBlend_005ac4a3:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac4a5:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac4a7:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac4a9:
        FST dword ptr [esp + 0x130]
    EvaluateNativeActorBlend_005ac4b0:
        FLD dword ptr [ebx + ecx + 4]
    EvaluateNativeActorBlend_005ac4b4:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac4bb:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ac4bd:
        FMUL st(0), st(5)
    EvaluateNativeActorBlend_005ac4bf:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac4c1:
        FST dword ptr [esp + 0x134]
    EvaluateNativeActorBlend_005ac4c8:
        FLD dword ptr [ebx + ecx + 8]
    EvaluateNativeActorBlend_005ac4cc:
        FSUB st(4), st(0)
    EvaluateNativeActorBlend_005ac4ce:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac4d0:
        FMUL st(0), st(5)
    EvaluateNativeActorBlend_005ac4d2:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac4d4:
        FLD st(1)
    EvaluateNativeActorBlend_005ac4d6:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac4d8:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac4da:
        FST dword ptr [esp + 0x138]
    EvaluateNativeActorBlend_005ac4e1:
        FLD dword ptr [ebx + ecx + 0xc]
    EvaluateNativeActorBlend_005ac4e5:
        FSUB st(4), st(0)
    EvaluateNativeActorBlend_005ac4e7:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac4e9:
        FMULP st(6), st(0)
    EvaluateNativeActorBlend_005ac4eb:
        FXCH st(5)
    EvaluateNativeActorBlend_005ac4ed:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac4ef:
        FLD st(0)
    EvaluateNativeActorBlend_005ac4f1:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac4f3:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac4f5:
        FLD st(4)
    EvaluateNativeActorBlend_005ac4f7:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac4f9:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac4fb:
        FLD st(2)
    EvaluateNativeActorBlend_005ac4fd:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac4ff:
        FADDP st(4), st(0)
    EvaluateNativeActorBlend_005ac501:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac507:
        FADD st(0), st(4)
    EvaluateNativeActorBlend_005ac509:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac50f:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac515:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac517:
        FCOM qword ptr [actorBlendLiteral_00901698]
    EvaluateNativeActorBlend_005ac51d:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac51f:
        SAHF
    EvaluateNativeActorBlend_005ac520:
        JA EvaluateNativeActorBlend_005ac561
    EvaluateNativeActorBlend_005ac522:
        FLD st(4)
    EvaluateNativeActorBlend_005ac524:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac526:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac528:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac52e:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac534:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac53a:
        FMULP st(5), st(0)
    EvaluateNativeActorBlend_005ac53c:
        FCOM qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ac542:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac544:
        SAHF
    EvaluateNativeActorBlend_005ac545:
        JA EvaluateNativeActorBlend_005ac561
    EvaluateNativeActorBlend_005ac547:
        FLD st(4)
    EvaluateNativeActorBlend_005ac549:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac54b:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac54d:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac553:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac559:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac55f:
        FMULP st(5), st(0)
    EvaluateNativeActorBlend_005ac561:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac563:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac565:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005ac567:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac569:
        FMUL st(0), st(3)
    EvaluateNativeActorBlend_005ac56b:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac56d:
        FMUL st(4), st(0)
    EvaluateNativeActorBlend_005ac56f:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac571:
        FST dword ptr [esp + 0x130]
    EvaluateNativeActorBlend_005ac578:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac57a:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac57c:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac57e:
        FST dword ptr [esp + 0x134]
    EvaluateNativeActorBlend_005ac585:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac587:
        FST dword ptr [esp + 0x138]
    EvaluateNativeActorBlend_005ac58e:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac590:
        FST dword ptr [esp + 0x13c]
    EvaluateNativeActorBlend_005ac597:
        MOV eax, 1
    EvaluateNativeActorBlend_005ac59c:
        MOV dword ptr [esp + 0x50], eax
    EvaluateNativeActorBlend_005ac5a0:
        MOV eax, dword ptr [ebx + ecx + 0x90]
    EvaluateNativeActorBlend_005ac5a7:
        DEC eax
    EvaluateNativeActorBlend_005ac5a8:
        CMP eax, 1
    EvaluateNativeActorBlend_005ac5ab:
        JLE EvaluateNativeActorBlend_005acc93
    EvaluateNativeActorBlend_005ac5b1:
        MOV eax, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005ac5b5:
        LEA eax, [eax + eax]
    EvaluateNativeActorBlend_005ac5b8:
        ADD eax, eax
    EvaluateNativeActorBlend_005ac5ba:
        ADD eax, eax
    EvaluateNativeActorBlend_005ac5bc:
        ADD eax, eax
    EvaluateNativeActorBlend_005ac5be:
        LEA eax, [edi + eax + 0x10]
    EvaluateNativeActorBlend_005ac5c2:
        MOV dword ptr [esp + 0x54], edx
    EvaluateNativeActorBlend_005ac5c6:
        MOV edx, edi
    EvaluateNativeActorBlend_005ac5c8:
        MOV edi, eax
    EvaluateNativeActorBlend_005ac5ca:
        MOV dword ptr [esp + 0x24], esi
    EvaluateNativeActorBlend_005ac5ce:
        MOV esi, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005ac5d2:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac5d4:
        FST qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ac5db:
        FLD dword ptr [edx + esi*4 + 0x74]
    EvaluateNativeActorBlend_005ac5df:
        FLD dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ac5e6:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ac5e8:
        FDIV st(1), st(0)
    EvaluateNativeActorBlend_005ac5ea:
        FSTP dword ptr [esp + 0x98]
    EvaluateNativeActorBlend_005ac5f1:
        FSTP dword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ac5f8:
        FLD dword ptr [edi]
    EvaluateNativeActorBlend_005ac5fa:
        FST dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac601:
        FLD dword ptr [edi + 4]
    EvaluateNativeActorBlend_005ac604:
        FSTP dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ac60b:
        FLD dword ptr [edi + 8]
    EvaluateNativeActorBlend_005ac60e:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac610:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac612:
        FST dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ac619:
        FLD st(4)
    EvaluateNativeActorBlend_005ac61b:
        FLD dword ptr [edi + 0xc]
    EvaluateNativeActorBlend_005ac61e:
        FST dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ac625:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac627:
        FMUL dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ac62e:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac630:
        FLD st(3)
    EvaluateNativeActorBlend_005ac632:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac634:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac636:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ac638:
        FLD st(3)
    EvaluateNativeActorBlend_005ac63a:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac63c:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac63e:
        FCOM dword ptr [actorBlendLiteral_009016c0]
    EvaluateNativeActorBlend_005ac644:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac646:
        SAHF
    EvaluateNativeActorBlend_005ac647:
        FLD dword ptr [esp + 0xc0]
    EvaluateNativeActorBlend_005ac64e:
        FLD qword ptr [esp + 0xc8]
    EvaluateNativeActorBlend_005ac655:
        JB EvaluateNativeActorBlend_005ac7de
    EvaluateNativeActorBlend_005ac65b:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac65d:
        FMUL dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ac663:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac665:
        FCOM dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ac66b:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac66d:
        SAHF
    EvaluateNativeActorBlend_005ac66e:
        JA EvaluateNativeActorBlend_005ac6ac
    EvaluateNativeActorBlend_005ac670:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac672:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac679:
        FLD st(3)
    EvaluateNativeActorBlend_005ac67b:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac681:
        FADD st(2), st(0)
    EvaluateNativeActorBlend_005ac683:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac685:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac687:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac68d:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ac68f:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac695:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac697:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac699:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac69b:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac69d:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac69f:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac6a1:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac6a3:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac6aa:
        JMP EvaluateNativeActorBlend_005ac6e8
    EvaluateNativeActorBlend_005ac6ac:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac6ae:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac6b5:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac6bb:
        FSUBR st(4), st(0)
    EvaluateNativeActorBlend_005ac6bd:
        FADD st(1), st(0)
    EvaluateNativeActorBlend_005ac6bf:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac6c1:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac6c3:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac6c9:
        FLD st(4)
    EvaluateNativeActorBlend_005ac6cb:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac6cd:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac6d3:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac6d5:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac6d7:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac6d9:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ac6db:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac6dd:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac6df:
        FSUBRP st(3), st(0)
    EvaluateNativeActorBlend_005ac6e1:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac6e8:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac6ef:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005ac6f1:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac6f3:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ac6f5:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac6f7:
        FST dword ptr [esp + 0x140]
    EvaluateNativeActorBlend_005ac6fe:
        FLD dword ptr [edi + 4]
    EvaluateNativeActorBlend_005ac701:
        FSUB st(0), st(5)
    EvaluateNativeActorBlend_005ac703:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac705:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005ac707:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac709:
        FST dword ptr [esp + 0x144]
    EvaluateNativeActorBlend_005ac710:
        FLD dword ptr [edi + 8]
    EvaluateNativeActorBlend_005ac713:
        FSUB st(0), st(3)
    EvaluateNativeActorBlend_005ac715:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac717:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac719:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac71b:
        FST dword ptr [esp + 0x148]
    EvaluateNativeActorBlend_005ac722:
        FLD dword ptr [edi + 0xc]
    EvaluateNativeActorBlend_005ac725:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005ac727:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac729:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac72b:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac72d:
        FLD st(3)
    EvaluateNativeActorBlend_005ac72f:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac731:
        FLD st(2)
    EvaluateNativeActorBlend_005ac733:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac735:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac737:
        FLD st(3)
    EvaluateNativeActorBlend_005ac739:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac73b:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac73d:
        FLD st(1)
    EvaluateNativeActorBlend_005ac73f:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac741:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac743:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac749:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ac74b:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac751:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac757:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac759:
        FCOM qword ptr [actorBlendLiteral_00901698]
    EvaluateNativeActorBlend_005ac75f:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac761:
        SAHF
    EvaluateNativeActorBlend_005ac762:
        JA EvaluateNativeActorBlend_005ac7a3
    EvaluateNativeActorBlend_005ac764:
        FLD st(1)
    EvaluateNativeActorBlend_005ac766:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac768:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac76a:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac770:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac776:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac77c:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac77e:
        FCOM qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ac784:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac786:
        SAHF
    EvaluateNativeActorBlend_005ac787:
        JA EvaluateNativeActorBlend_005ac7a3
    EvaluateNativeActorBlend_005ac789:
        FLD st(1)
    EvaluateNativeActorBlend_005ac78b:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac78d:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac78f:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac795:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac79b:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac7a1:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac7a3:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac7a5:
        FMUL st(4), st(0)
    EvaluateNativeActorBlend_005ac7a7:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ac7a9:
        FMUL st(3), st(0)
    EvaluateNativeActorBlend_005ac7ab:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac7ad:
        FST dword ptr [esp + 0x140]
    EvaluateNativeActorBlend_005ac7b4:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac7b6:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac7b8:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac7ba:
        FST dword ptr [esp + 0x144]
    EvaluateNativeActorBlend_005ac7c1:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac7c3:
        FST dword ptr [esp + 0x148]
    EvaluateNativeActorBlend_005ac7ca:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac7cc:
        FST dword ptr [esp + 0x14c]
    EvaluateNativeActorBlend_005ac7d3:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac7d5:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac7d7:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac7d9:
        JMP EvaluateNativeActorBlend_005ac98b
    EvaluateNativeActorBlend_005ac7de:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac7e5:
        FCHS
    EvaluateNativeActorBlend_005ac7e7:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac7e9:
        FCHS
    EvaluateNativeActorBlend_005ac7eb:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac7ed:
        FSTP dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac7f4:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ac7fb:
        FCHS
    EvaluateNativeActorBlend_005ac7fd:
        FSTP dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ac804:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ac80b:
        FCHS
    EvaluateNativeActorBlend_005ac80d:
        FSTP dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ac814:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ac81b:
        FCHS
    EvaluateNativeActorBlend_005ac81d:
        FSTP dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ac824:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac826:
        FMUL dword ptr [actorBlendLiteral_009016c8]
    EvaluateNativeActorBlend_005ac82c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac82e:
        FCOM dword ptr [actorBlendLiteral_009016c4]
    EvaluateNativeActorBlend_005ac834:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac836:
        SAHF
    EvaluateNativeActorBlend_005ac837:
        JA EvaluateNativeActorBlend_005ac875
    EvaluateNativeActorBlend_005ac839:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac83b:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac842:
        FLD st(3)
    EvaluateNativeActorBlend_005ac844:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac84a:
        FADD st(2), st(0)
    EvaluateNativeActorBlend_005ac84c:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac84e:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac850:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac856:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ac858:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac85e:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac860:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac862:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac864:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac866:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac868:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac86a:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac86c:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac873:
        JMP EvaluateNativeActorBlend_005ac8b1
    EvaluateNativeActorBlend_005ac875:
        FXCH st(4)
    EvaluateNativeActorBlend_005ac877:
        FSTP qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac87e:
        FLD dword ptr [actorBlendLiteral_009016bc]
    EvaluateNativeActorBlend_005ac884:
        FSUBR st(4), st(0)
    EvaluateNativeActorBlend_005ac886:
        FADD st(1), st(0)
    EvaluateNativeActorBlend_005ac888:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac88a:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac88c:
        FMUL dword ptr [actorBlendLiteral_009016cc]
    EvaluateNativeActorBlend_005ac892:
        FLD st(4)
    EvaluateNativeActorBlend_005ac894:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac896:
        FLD dword ptr [actorBlendLiteral_009016d0]
    EvaluateNativeActorBlend_005ac89c:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac89e:
        FADD st(0), st(6)
    EvaluateNativeActorBlend_005ac8a0:
        FMULP st(1), st(0)
    EvaluateNativeActorBlend_005ac8a2:
        FADD st(0), st(2)
    EvaluateNativeActorBlend_005ac8a4:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac8a6:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac8a8:
        FSUBRP st(3), st(0)
    EvaluateNativeActorBlend_005ac8aa:
        FLD qword ptr [esp + 0xb0]
    EvaluateNativeActorBlend_005ac8b1:
        FLD dword ptr [esp + 0xa8]
    EvaluateNativeActorBlend_005ac8b8:
        FSUB st(0), st(2)
    EvaluateNativeActorBlend_005ac8ba:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac8bc:
        FADDP st(2), st(0)
    EvaluateNativeActorBlend_005ac8be:
        FLD dword ptr [esp + 0xa4]
    EvaluateNativeActorBlend_005ac8c5:
        FSUB st(0), st(5)
    EvaluateNativeActorBlend_005ac8c7:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac8c9:
        FADDP st(5), st(0)
    EvaluateNativeActorBlend_005ac8cb:
        FLD dword ptr [esp + 0x9c]
    EvaluateNativeActorBlend_005ac8d2:
        FSUB st(0), st(3)
    EvaluateNativeActorBlend_005ac8d4:
        FMUL st(0), st(4)
    EvaluateNativeActorBlend_005ac8d6:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac8d8:
        FLD dword ptr [esp + 0xa0]
    EvaluateNativeActorBlend_005ac8df:
        FSUB st(0), st(1)
    EvaluateNativeActorBlend_005ac8e1:
        FMULP st(4), st(0)
    EvaluateNativeActorBlend_005ac8e3:
        FADDP st(3), st(0)
    EvaluateNativeActorBlend_005ac8e5:
        FLD st(0)
    EvaluateNativeActorBlend_005ac8e7:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac8e9:
        FLD st(4)
    EvaluateNativeActorBlend_005ac8eb:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac8ed:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac8ef:
        FLD st(2)
    EvaluateNativeActorBlend_005ac8f1:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac8f3:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac8f5:
        FLD st(3)
    EvaluateNativeActorBlend_005ac8f7:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac8f9:
        FADDP st(1), st(0)
    EvaluateNativeActorBlend_005ac8fb:
        FLD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac901:
        FADD st(0), st(1)
    EvaluateNativeActorBlend_005ac903:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac909:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac90f:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac911:
        FCOM qword ptr [actorBlendLiteral_00901698]
    EvaluateNativeActorBlend_005ac917:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac919:
        SAHF
    EvaluateNativeActorBlend_005ac91a:
        JA EvaluateNativeActorBlend_005ac95b
    EvaluateNativeActorBlend_005ac91c:
        FLD st(1)
    EvaluateNativeActorBlend_005ac91e:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac920:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac922:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac928:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac92e:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac934:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac936:
        FCOM qword ptr [actorBlendLiteral_009016a0]
    EvaluateNativeActorBlend_005ac93c:
        FNSTSW ax
    EvaluateNativeActorBlend_005ac93e:
        SAHF
    EvaluateNativeActorBlend_005ac93f:
        JA EvaluateNativeActorBlend_005ac95b
    EvaluateNativeActorBlend_005ac941:
        FLD st(1)
    EvaluateNativeActorBlend_005ac943:
        FMUL st(0), st(0)
    EvaluateNativeActorBlend_005ac945:
        FMUL st(0), st(1)
    EvaluateNativeActorBlend_005ac947:
        FADD dword ptr [actorBlendLiteral_009016d8]
    EvaluateNativeActorBlend_005ac94d:
        FMUL dword ptr [actorBlendLiteral_009016dc]
    EvaluateNativeActorBlend_005ac953:
        FADD dword ptr [actorBlendLiteral_009016d4]
    EvaluateNativeActorBlend_005ac959:
        FMULP st(2), st(0)
    EvaluateNativeActorBlend_005ac95b:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac95d:
        FMUL st(1), st(0)
    EvaluateNativeActorBlend_005ac95f:
        FMUL st(4), st(0)
    EvaluateNativeActorBlend_005ac961:
        FMUL st(2), st(0)
    EvaluateNativeActorBlend_005ac963:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac965:
        FST dword ptr [esp + 0x140]
    EvaluateNativeActorBlend_005ac96c:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac96e:
        FMULP st(3), st(0)
    EvaluateNativeActorBlend_005ac970:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac972:
        FST dword ptr [esp + 0x144]
    EvaluateNativeActorBlend_005ac979:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac97b:
        FST dword ptr [esp + 0x148]
    EvaluateNativeActorBlend_005ac982:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac984:
        FST dword ptr [esp + 0x14c]
    EvaluateNativeActorBlend_005ac98b:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac98d:
        FST dword ptr [esp + 0x130]
    EvaluateNativeActorBlend_005ac994:
        ADD edi, 0x10
    EvaluateNativeActorBlend_005ac997:
        INC esi
    EvaluateNativeActorBlend_005ac998:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac99a:
        FST dword ptr [esp + 0x134]
    EvaluateNativeActorBlend_005ac9a1:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac9a3:
        FST dword ptr [esp + 0x138]
    EvaluateNativeActorBlend_005ac9aa:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac9ac:
        FST dword ptr [esp + 0x13c]
    EvaluateNativeActorBlend_005ac9b3:
        MOV eax, dword ptr [ebx + ecx + 0x90]
    EvaluateNativeActorBlend_005ac9ba:
        DEC eax
    EvaluateNativeActorBlend_005ac9bb:
        CMP esi, eax
    EvaluateNativeActorBlend_005ac9bd:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac9bf:
        FXCH st(1)
    EvaluateNativeActorBlend_005ac9c1:
        FXCH st(2)
    EvaluateNativeActorBlend_005ac9c3:
        FXCH st(3)
    EvaluateNativeActorBlend_005ac9c5:
        JL EvaluateNativeActorBlend_005ac5d2
    EvaluateNativeActorBlend_005ac9cb:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac9cd:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac9cf:
        FSTP st(1)
    EvaluateNativeActorBlend_005ac9d1:
        FSTP st(0)
    EvaluateNativeActorBlend_005ac9d3:
        MOV edx, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005ac9d7:
        MOV esi, dword ptr [esp + 0x24]
    EvaluateNativeActorBlend_005ac9db:
        MOV eax, dword ptr [esp + 0x130]
    EvaluateNativeActorBlend_005ac9e2:
        MOV dword ptr [ebx + ecx], eax
    EvaluateNativeActorBlend_005ac9e5:
        MOV edi, dword ptr [esp + 0x134]
    EvaluateNativeActorBlend_005ac9ec:
        MOV dword ptr [ebx + ecx + 4], edi
    EvaluateNativeActorBlend_005ac9f0:
        MOV eax, dword ptr [esp + 0x138]
    EvaluateNativeActorBlend_005ac9f7:
        MOV dword ptr [ebx + ecx + 8], eax
    EvaluateNativeActorBlend_005ac9fb:
        MOV eax, dword ptr [esp + 0x13c]
    EvaluateNativeActorBlend_005aca02:
        MOV dword ptr [ebx + ecx + 0xc], eax
    EvaluateNativeActorBlend_005aca06:
        ADD ebx, 0x94
    EvaluateNativeActorBlend_005aca0c:
        INC edx
    EvaluateNativeActorBlend_005aca0d:
        MOV eax, dword ptr [esp + 0x10]
    EvaluateNativeActorBlend_005aca11:
        CMP edx, eax
    EvaluateNativeActorBlend_005aca13:
        JL EvaluateNativeActorBlend_005ac1fa
    EvaluateNativeActorBlend_005aca19:
        ADD esp, 0x154
    EvaluateNativeActorBlend_005aca1f:
        POP ebx
    EvaluateNativeActorBlend_005aca20:
        POP esi
    EvaluateNativeActorBlend_005aca21:
        POP edi
    EvaluateNativeActorBlend_005aca22:
        MOV esp, ebp
    EvaluateNativeActorBlend_005aca24:
        POP ebp
    EvaluateNativeActorBlend_005aca25:
        RET 8
    EvaluateNativeActorBlend_005aca28:
        MOV esi, dword ptr [esp + 0x54]
    EvaluateNativeActorBlend_005aca2c:
        MOV edi, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005aca30:
        LEA eax, [ebx + ebx]
    EvaluateNativeActorBlend_005aca33:
        ADD eax, eax
    EvaluateNativeActorBlend_005aca35:
        SUB eax, ebx
    EvaluateNativeActorBlend_005aca37:
        ADD eax, eax
    EvaluateNativeActorBlend_005aca39:
        MOV edx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005aca3d:
        MOV esi, dword ptr [esi + edx]
    EvaluateNativeActorBlend_005aca40:
        MOV ecx, dword ptr [esi + eax*8]
    EvaluateNativeActorBlend_005aca43:
        MOV dword ptr [esp + 0xdc], ecx
    EvaluateNativeActorBlend_005aca4a:
        MOV ebx, dword ptr [esi + eax*8 + 4]
    EvaluateNativeActorBlend_005aca4e:
        MOV dword ptr [esp + 0xe0], ebx
    EvaluateNativeActorBlend_005aca55:
        MOV eax, dword ptr [esi + eax*8 + 8]
    EvaluateNativeActorBlend_005aca59:
        MOV dword ptr [esp + 0xe4], eax
    EvaluateNativeActorBlend_005aca60:
        JMP EvaluateNativeActorBlend_005aab8e
    EvaluateNativeActorBlend_005aca65:
        MOV esi, dword ptr [esp + 0x3c]
    EvaluateNativeActorBlend_005aca69:
        MOV edi, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005aca6d:
        LEA eax, [ebx + ebx]
    EvaluateNativeActorBlend_005aca70:
        ADD eax, eax
    EvaluateNativeActorBlend_005aca72:
        SUB eax, ebx
    EvaluateNativeActorBlend_005aca74:
        ADD eax, eax
    EvaluateNativeActorBlend_005aca76:
        MOV edx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005aca7a:
        MOV esi, dword ptr [esi + edx]
    EvaluateNativeActorBlend_005aca7d:
        MOV ecx, dword ptr [esi + eax*8]
    EvaluateNativeActorBlend_005aca80:
        MOV dword ptr [esp + 0xd0], ecx
    EvaluateNativeActorBlend_005aca87:
        MOV ebx, dword ptr [esi + eax*8 + 4]
    EvaluateNativeActorBlend_005aca8b:
        MOV dword ptr [esp + 0xd4], ebx
    EvaluateNativeActorBlend_005aca92:
        MOV eax, dword ptr [esi + eax*8 + 8]
    EvaluateNativeActorBlend_005aca96:
        MOV dword ptr [esp + 0xd8], eax
    EvaluateNativeActorBlend_005aca9d:
        JMP EvaluateNativeActorBlend_005aae12
    EvaluateNativeActorBlend_005acaa2:
        MOV esi, dword ptr [esp + 0x3c]
    EvaluateNativeActorBlend_005acaa6:
        MOV edi, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005acaaa:
        ADD eax, eax
    EvaluateNativeActorBlend_005acaac:
        ADD eax, eax
    EvaluateNativeActorBlend_005acaae:
        ADD eax, eax
    EvaluateNativeActorBlend_005acab0:
        MOV edx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005acab4:
        MOV edx, dword ptr [esi + edx]
    EvaluateNativeActorBlend_005acab7:
        MOV ecx, dword ptr [edx + eax*8 + 0x10]
    EvaluateNativeActorBlend_005acabb:
        MOV dword ptr [esp + 0x108], ecx
    EvaluateNativeActorBlend_005acac2:
        MOV ebx, dword ptr [edx + eax*8 + 0x14]
    EvaluateNativeActorBlend_005acac6:
        MOV dword ptr [esp + 0x10c], ebx
    EvaluateNativeActorBlend_005acacd:
        MOV esi, dword ptr [edx + eax*8 + 0x18]
    EvaluateNativeActorBlend_005acad1:
        MOV dword ptr [esp + 0x110], esi
    EvaluateNativeActorBlend_005acad8:
        MOV eax, dword ptr [edx + eax*8 + 0x1c]
    EvaluateNativeActorBlend_005acadc:
        MOV dword ptr [esp + 0x114], eax
    EvaluateNativeActorBlend_005acae3:
        JMP EvaluateNativeActorBlend_005abed5
    EvaluateNativeActorBlend_005acae8:
        MOV eax, edx
    EvaluateNativeActorBlend_005acaea:
        MOV esi, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005acaed:
        MOV edx, dword ptr [esi + 0x10]
    EvaluateNativeActorBlend_005acaf0:
        MOV dword ptr [esp + 0x108], edx
    EvaluateNativeActorBlend_005acaf7:
        MOV ecx, dword ptr [esi + 0x14]
    EvaluateNativeActorBlend_005acafa:
        MOV dword ptr [esp + 0x10c], ecx
    EvaluateNativeActorBlend_005acb01:
        MOV ebx, dword ptr [esi + 0x18]
    EvaluateNativeActorBlend_005acb04:
        MOV dword ptr [esp + 0x110], ebx
    EvaluateNativeActorBlend_005acb0b:
        MOV eax, dword ptr [esi + 0x1c]
    EvaluateNativeActorBlend_005acb0e:
        MOV dword ptr [esp + 0x114], eax
    EvaluateNativeActorBlend_005acb15:
        JMP EvaluateNativeActorBlend_005abed5
    EvaluateNativeActorBlend_005acb1a:
        MOV ecx, offset actorBlendText_009e2ef8
    EvaluateNativeActorBlend_005acb1f:
        MOV edx, 0x13c
    EvaluateNativeActorBlend_005acb24:
        CALL actorBlendDiagnosticContext
    EvaluateNativeActorBlend_005acb29:
        MOV eax, dword ptr [esp + 0x1c]
    EvaluateNativeActorBlend_005acb2d:
        MOV eax, dword ptr [eax + 0x5c]
    EvaluateNativeActorBlend_005acb30:
        MOV edx, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005acb34:
        MOV ecx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005acb38:
        PUSH dword ptr [edx + ecx*4 + 0x90]
    EvaluateNativeActorBlend_005acb3f:
        PUSH ebx
    EvaluateNativeActorBlend_005acb40:
        PUSH edi
    EvaluateNativeActorBlend_005acb41:
        PUSH dword ptr [eax + edi*4]
    EvaluateNativeActorBlend_005acb44:
        MOV ebx, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005acb48:
        PUSH ebx
    EvaluateNativeActorBlend_005acb49:
        PUSH offset actorBlendText_009e3080
    EvaluateNativeActorBlend_005acb4e:
        CALL actorBlendDiagnostic
    EvaluateNativeActorBlend_005acb53:
        ADD esp, 0x18
    EvaluateNativeActorBlend_005acb56:
        MOV eax, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005acb5a:
        MOV edx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005acb5e:
        MOV edx, dword ptr [eax + edx*4 + 0x90]
    EvaluateNativeActorBlend_005acb65:
        JMP EvaluateNativeActorBlend_005aaf1b
    EvaluateNativeActorBlend_005acb6a:
        MOV eax, edx
    EvaluateNativeActorBlend_005acb6c:
        MOV ebx, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005acb6f:
        MOV edx, dword ptr [ebx]
    EvaluateNativeActorBlend_005acb71:
        MOV dword ptr [esp + 0xd0], edx
    EvaluateNativeActorBlend_005acb78:
        MOV ecx, dword ptr [ebx + 4]
    EvaluateNativeActorBlend_005acb7b:
        MOV dword ptr [esp + 0xd4], ecx
    EvaluateNativeActorBlend_005acb82:
        MOV esi, dword ptr [ebx + 8]
    EvaluateNativeActorBlend_005acb85:
        MOV dword ptr [esp + 0xd8], esi
    EvaluateNativeActorBlend_005acb8c:
        JMP EvaluateNativeActorBlend_005aae12
    EvaluateNativeActorBlend_005acb91:
        MOV ecx, offset actorBlendText_009e2ef8
    EvaluateNativeActorBlend_005acb96:
        MOV edx, 0x124
    EvaluateNativeActorBlend_005acb9b:
        CALL actorBlendDiagnosticContext
    EvaluateNativeActorBlend_005acba0:
        MOV eax, dword ptr [esp + 0x18]
    EvaluateNativeActorBlend_005acba4:
        MOV eax, dword ptr [eax + 0x48]
    EvaluateNativeActorBlend_005acba7:
        MOV ecx, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005acbab:
        MOV edx, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005acbaf:
        PUSH dword ptr [edx + ecx + 0x74]
    EvaluateNativeActorBlend_005acbb3:
        PUSH ebx
    EvaluateNativeActorBlend_005acbb4:
        PUSH edi
    EvaluateNativeActorBlend_005acbb5:
        PUSH dword ptr [eax + edi*4]
    EvaluateNativeActorBlend_005acbb8:
        MOV ebx, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005acbbc:
        PUSH ebx
    EvaluateNativeActorBlend_005acbbd:
        PUSH offset actorBlendText_009e3020
    EvaluateNativeActorBlend_005acbc2:
        CALL actorBlendDiagnostic
    EvaluateNativeActorBlend_005acbc7:
        ADD esp, 0x18
    EvaluateNativeActorBlend_005acbca:
        MOV edx, dword ptr [esp + 0x50]
    EvaluateNativeActorBlend_005acbce:
        MOV eax, dword ptr [esp + 0x48]
    EvaluateNativeActorBlend_005acbd2:
        MOV edx, dword ptr [eax + edx + 0x74]
    EvaluateNativeActorBlend_005acbd6:
        JMP EvaluateNativeActorBlend_005aac99
    EvaluateNativeActorBlend_005acbdb:
        MOV eax, edx
    EvaluateNativeActorBlend_005acbdd:
        MOV ebx, dword ptr [esi + eax]
    EvaluateNativeActorBlend_005acbe0:
        MOV edx, dword ptr [ebx]
    EvaluateNativeActorBlend_005acbe2:
        MOV dword ptr [esp + 0xdc], edx
    EvaluateNativeActorBlend_005acbe9:
        MOV ecx, dword ptr [ebx + 4]
    EvaluateNativeActorBlend_005acbec:
        MOV dword ptr [esp + 0xe0], ecx
    EvaluateNativeActorBlend_005acbf3:
        MOV esi, dword ptr [ebx + 8]
    EvaluateNativeActorBlend_005acbf6:
        MOV dword ptr [esp + 0xe4], esi
    EvaluateNativeActorBlend_005acbfd:
        JMP EvaluateNativeActorBlend_005aab8e
    EvaluateNativeActorBlend_005acc02:
        MOV ecx, offset actorBlendText_009e2ef8
    EvaluateNativeActorBlend_005acc07:
        MOV edx, 0x10c
    EvaluateNativeActorBlend_005acc0c:
        CALL actorBlendDiagnosticContext
    EvaluateNativeActorBlend_005acc11:
        MOV eax, dword ptr [esp + 0x34]
    EvaluateNativeActorBlend_005acc15:
        MOV eax, dword ptr [eax + 0x34]
    EvaluateNativeActorBlend_005acc18:
        MOV ecx, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005acc1c:
        MOV edx, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005acc20:
        PUSH dword ptr [edx + ecx + 0x74]
    EvaluateNativeActorBlend_005acc24:
        PUSH ebx
    EvaluateNativeActorBlend_005acc25:
        PUSH edi
    EvaluateNativeActorBlend_005acc26:
        PUSH dword ptr [eax + edi*4]
    EvaluateNativeActorBlend_005acc29:
        MOV ebx, dword ptr [esp + 0x30]
    EvaluateNativeActorBlend_005acc2d:
        PUSH ebx
    EvaluateNativeActorBlend_005acc2e:
        PUSH offset actorBlendText_009e2fc0
    EvaluateNativeActorBlend_005acc33:
        CALL actorBlendDiagnostic
    EvaluateNativeActorBlend_005acc38:
        ADD esp, 0x18
    EvaluateNativeActorBlend_005acc3b:
        MOV edx, dword ptr [esp + 0x40]
    EvaluateNativeActorBlend_005acc3f:
        MOV eax, dword ptr [esp + 0x44]
    EvaluateNativeActorBlend_005acc43:
        MOV edx, dword ptr [eax + edx + 0x74]
    EvaluateNativeActorBlend_005acc47:
        JMP EvaluateNativeActorBlend_005aaa17
    EvaluateNativeActorBlend_005acc4c:
        FSTP st(0)
    EvaluateNativeActorBlend_005acc4e:
        FXCH st(2)
    EvaluateNativeActorBlend_005acc50:
        FSTP dword ptr [esp + 0x12c]
    EvaluateNativeActorBlend_005acc57:
        FXCH st(1)
    EvaluateNativeActorBlend_005acc59:
        FSTP dword ptr [esp + 0x128]
    EvaluateNativeActorBlend_005acc60:
        FSTP dword ptr [esp + 0x124]
    EvaluateNativeActorBlend_005acc67:
        JMP EvaluateNativeActorBlend_005ac16c
    EvaluateNativeActorBlend_005acc6c:
        FSTP st(0)
    EvaluateNativeActorBlend_005acc6e:
        FXCH st(2)
    EvaluateNativeActorBlend_005acc70:
        FSTP dword ptr [esp + 0x120]
    EvaluateNativeActorBlend_005acc77:
        FXCH st(1)
    EvaluateNativeActorBlend_005acc79:
        FSTP dword ptr [esp + 0x11c]
    EvaluateNativeActorBlend_005acc80:
        FSTP dword ptr [esp + 0x118]
    EvaluateNativeActorBlend_005acc87:
        JMP EvaluateNativeActorBlend_005ac048
    EvaluateNativeActorBlend_005acc8c:
        FSTP st(0)
    EvaluateNativeActorBlend_005acc8e:
        JMP EvaluateNativeActorBlend_005abf4d
    EvaluateNativeActorBlend_005acc93:
        FSTP st(0)
    EvaluateNativeActorBlend_005acc95:
        FSTP st(0)
    EvaluateNativeActorBlend_005acc97:
        FSTP st(1)
    EvaluateNativeActorBlend_005acc99:
        FSTP st(0)
    EvaluateNativeActorBlend_005acc9b:
        JMP EvaluateNativeActorBlend_005ac9db
    }
}
__declspec(naked) std::uint32_t __fastcall WriteNativeActorBlendMatrix(NativeActorBlendOwner*, void*, std::int32_t, NativeScoreTransform*) { //005ad3f8, original complete body
    __asm {
    WriteNativeActorBlendMatrix_005ad3f8:
        PUSH edi
    WriteNativeActorBlendMatrix_005ad3f9:
        PUSH esi
    WriteNativeActorBlendMatrix_005ad3fa:
        PUSH ebp
    WriteNativeActorBlendMatrix_005ad3fb:
        PUSH ebx
    WriteNativeActorBlendMatrix_005ad3fc:
        SUB esp, 0x70
    WriteNativeActorBlendMatrix_005ad3ff:
        MOV ebx, ecx
    WriteNativeActorBlendMatrix_005ad401:
        MOV eax, dword ptr [esp + 0x84]
    WriteNativeActorBlendMatrix_005ad408:
        TEST eax, eax
    WriteNativeActorBlendMatrix_005ad40a:
        JL WriteNativeActorBlendMatrix_005ad41c
    WriteNativeActorBlendMatrix_005ad40c:
        CMP eax, dword ptr [ebx + 0x5c]
    WriteNativeActorBlendMatrix_005ad40f:
        JGE WriteNativeActorBlendMatrix_005ad41c
    WriteNativeActorBlendMatrix_005ad411:
        MOV edx, dword ptr [ebx + 0x70]
    WriteNativeActorBlendMatrix_005ad414:
        MOVZX ebp, byte ptr [eax + edx]
    WriteNativeActorBlendMatrix_005ad418:
        TEST ebp, ebp
    WriteNativeActorBlendMatrix_005ad41a:
        JNE WriteNativeActorBlendMatrix_005ad428
    WriteNativeActorBlendMatrix_005ad41c:
        XOR eax, eax
    WriteNativeActorBlendMatrix_005ad41e:
        ADD esp, 0x70
    WriteNativeActorBlendMatrix_005ad421:
        POP ebx
    WriteNativeActorBlendMatrix_005ad422:
        POP ebp
    WriteNativeActorBlendMatrix_005ad423:
        POP esi
    WriteNativeActorBlendMatrix_005ad424:
        POP edi
    WriteNativeActorBlendMatrix_005ad425:
        RET 8
    WriteNativeActorBlendMatrix_005ad428:
        LEA edx, [eax + eax]
    WriteNativeActorBlendMatrix_005ad42b:
        ADD edx, edx
    WriteNativeActorBlendMatrix_005ad42d:
        ADD edx, edx
    WriteNativeActorBlendMatrix_005ad42f:
        LEA edi, [edx + edx]
    WriteNativeActorBlendMatrix_005ad432:
        ADD edi, edi
    WriteNativeActorBlendMatrix_005ad434:
        ADD edi, edi
    WriteNativeActorBlendMatrix_005ad436:
        ADD edi, edi
    WriteNativeActorBlendMatrix_005ad438:
        SUB edi, edx
    WriteNativeActorBlendMatrix_005ad43a:
        MOV ebp, dword ptr [ebx + 0x40]
    WriteNativeActorBlendMatrix_005ad43d:
        MOV edx, dword ptr [edi + ebp]
    WriteNativeActorBlendMatrix_005ad440:
        MOV ecx, dword ptr [edi + ebp + 4]
    WriteNativeActorBlendMatrix_005ad444:
        MOV ebp, dword ptr [edi + ebp + 8]
    WriteNativeActorBlendMatrix_005ad448:
        MOV dword ptr [esp + 0x40], edx
    WriteNativeActorBlendMatrix_005ad44c:
        MOV esi, dword ptr [ebx + 0x48]
    WriteNativeActorBlendMatrix_005ad44f:
        MOV ebx, dword ptr [ebx + 0x44]
    WriteNativeActorBlendMatrix_005ad452:
        MOV dword ptr [esp + 0x44], ecx
    WriteNativeActorBlendMatrix_005ad456:
        MOV dword ptr [esp + 0x6c], ebp
    WriteNativeActorBlendMatrix_005ad45a:
        MOV dword ptr [esp + 0x48], ebp
    WriteNativeActorBlendMatrix_005ad45e:
        LEA ebp, [eax + eax*8]
    WriteNativeActorBlendMatrix_005ad461:
        LEA ebp, [eax + ebp*4]
    WriteNativeActorBlendMatrix_005ad464:
        MOV eax, dword ptr [esi + ebp*4]
    WriteNativeActorBlendMatrix_005ad467:
        FLD dword ptr [esi + ebp*4]
    WriteNativeActorBlendMatrix_005ad46a:
        MOV dword ptr [esp + 0x50], eax
    WriteNativeActorBlendMatrix_005ad46e:
        MOV eax, dword ptr [esi + ebp*4 + 4]
    WriteNativeActorBlendMatrix_005ad472:
        FLD st(0)
    WriteNativeActorBlendMatrix_005ad474:
        FLD dword ptr [esi + ebp*4 + 4]
    WriteNativeActorBlendMatrix_005ad478:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad47a:
        FMUL st(0), st(0)
    WriteNativeActorBlendMatrix_005ad47c:
        FLD st(2)
    WriteNativeActorBlendMatrix_005ad47e:
        MOV dword ptr [esp + 0x54], eax
    WriteNativeActorBlendMatrix_005ad482:
        MOV eax, dword ptr [esi + ebp*4 + 8]
    WriteNativeActorBlendMatrix_005ad486:
        FMUL st(0), st(2)
    WriteNativeActorBlendMatrix_005ad488:
        FLD dword ptr [esi + ebp*4 + 8]
    WriteNativeActorBlendMatrix_005ad48c:
        FLD st(0)
    WriteNativeActorBlendMatrix_005ad48e:
        MOV dword ptr [esp + 0x58], eax
    WriteNativeActorBlendMatrix_005ad492:
        MOV eax, dword ptr [esi + ebp*4 + 0xc]
    WriteNativeActorBlendMatrix_005ad496:
        FLD dword ptr [esi + ebp*4 + 0xc]
    WriteNativeActorBlendMatrix_005ad49a:
        FLD st(0)
    WriteNativeActorBlendMatrix_005ad49c:
        FMUL st(0), st(0)
    WriteNativeActorBlendMatrix_005ad49e:
        MOV dword ptr [esp + 0x5c], eax
    WriteNativeActorBlendMatrix_005ad4a2:
        MOV eax, dword ptr [edi + ebx]
    WriteNativeActorBlendMatrix_005ad4a5:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad4a7:
        FMUL st(2), st(0)
    WriteNativeActorBlendMatrix_005ad4a9:
        MOV dword ptr [esp + 0x60], eax
    WriteNativeActorBlendMatrix_005ad4ad:
        MOV eax, dword ptr [edi + ebx + 4]
    WriteNativeActorBlendMatrix_005ad4b1:
        FXCH st(2)
    WriteNativeActorBlendMatrix_005ad4b3:
        FSUB st(4), st(0)
    WriteNativeActorBlendMatrix_005ad4b5:
        MOV dword ptr [esp + 0x64], eax
    WriteNativeActorBlendMatrix_005ad4b9:
        MOV eax, dword ptr [edi + ebx + 8]
    WriteNativeActorBlendMatrix_005ad4bd:
        MOV dword ptr [esp + 0x68], eax
    WriteNativeActorBlendMatrix_005ad4c1:
        MOV eax, dword ptr [esp + 0x6c]
    WriteNativeActorBlendMatrix_005ad4c5:
        FXCH st(5)
    WriteNativeActorBlendMatrix_005ad4c7:
        FADD dword ptr [actorBlendLiteral_009016f0]
    WriteNativeActorBlendMatrix_005ad4cd:
        FADD st(0), st(1)
    WriteNativeActorBlendMatrix_005ad4cf:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad4d5:
        FMUL dword ptr [edi + ebx]
    WriteNativeActorBlendMatrix_005ad4d8:
        FSTP dword ptr [esp]
    WriteNativeActorBlendMatrix_005ad4db:
        FLD st(6)
    WriteNativeActorBlendMatrix_005ad4dd:
        FMUL st(0), st(3)
    WriteNativeActorBlendMatrix_005ad4df:
        FXCH st(4)
    WriteNativeActorBlendMatrix_005ad4e1:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad4e7:
        MOV ebp, dword ptr [esp]
    WriteNativeActorBlendMatrix_005ad4ea:
        FMUL dword ptr [edi + ebx + 4]
    WriteNativeActorBlendMatrix_005ad4ee:
        FSTP dword ptr [esp + 0xc]
    WriteNativeActorBlendMatrix_005ad4f2:
        FLD st(5)
    WriteNativeActorBlendMatrix_005ad4f4:
        FMUL st(0), st(2)
    WriteNativeActorBlendMatrix_005ad4f6:
        FADD st(4), st(0)
    WriteNativeActorBlendMatrix_005ad4f8:
        FXCH st(4)
    WriteNativeActorBlendMatrix_005ad4fa:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad500:
        FXCH st(2)
    WriteNativeActorBlendMatrix_005ad502:
        FMUL st(0), st(7)
    WriteNativeActorBlendMatrix_005ad504:
        FXCH st(2)
    WriteNativeActorBlendMatrix_005ad506:
        FMUL dword ptr [edi + ebx + 8]
    WriteNativeActorBlendMatrix_005ad50a:
        FSTP dword ptr [esp + 0x18]
    WriteNativeActorBlendMatrix_005ad50e:
        FLD st(5)
    WriteNativeActorBlendMatrix_005ad510:
        FMUL st(0), st(7)
    WriteNativeActorBlendMatrix_005ad512:
        FADDP st(5), st(0)
    WriteNativeActorBlendMatrix_005ad514:
        FXCH st(4)
    WriteNativeActorBlendMatrix_005ad516:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad51c:
        FLD st(5)
    WriteNativeActorBlendMatrix_005ad51e:
        FMUL st(0), st(0)
    WriteNativeActorBlendMatrix_005ad520:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad522:
        FMUL dword ptr [edi + ebx]
    WriteNativeActorBlendMatrix_005ad525:
        FXCH st(3)
    WriteNativeActorBlendMatrix_005ad527:
        FMUL st(7), st(0)
    WriteNativeActorBlendMatrix_005ad529:
        FXCH st(4)
    WriteNativeActorBlendMatrix_005ad52b:
        FSUBP st(7), st(0)
    WriteNativeActorBlendMatrix_005ad52d:
        FXCH st(2)
    WriteNativeActorBlendMatrix_005ad52f:
        FSTP dword ptr [esp + 4]
    WriteNativeActorBlendMatrix_005ad533:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad535:
        FADD dword ptr [actorBlendLiteral_009016f0]
    WriteNativeActorBlendMatrix_005ad53b:
        FADD st(0), st(3)
    WriteNativeActorBlendMatrix_005ad53d:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad543:
        FMUL dword ptr [edi + ebx + 4]
    WriteNativeActorBlendMatrix_005ad547:
        FSTP dword ptr [esp + 0x10]
    WriteNativeActorBlendMatrix_005ad54b:
        FLD st(3)
    WriteNativeActorBlendMatrix_005ad54d:
        FMUL st(0), st(2)
    WriteNativeActorBlendMatrix_005ad54f:
        FSUB st(0), st(1)
    WriteNativeActorBlendMatrix_005ad551:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad557:
        FXCH st(2)
    WriteNativeActorBlendMatrix_005ad559:
        FMUL st(4), st(0)
    WriteNativeActorBlendMatrix_005ad55b:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad55d:
        FADDP st(4), st(0)
    WriteNativeActorBlendMatrix_005ad55f:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad561:
        FMUL dword ptr [edi + ebx + 8]
    WriteNativeActorBlendMatrix_005ad565:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad567:
        FMUL st(0), st(0)
    WriteNativeActorBlendMatrix_005ad569:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad56b:
        FSTP dword ptr [esp + 0x1c]
    WriteNativeActorBlendMatrix_005ad56f:
        FXCH st(3)
    WriteNativeActorBlendMatrix_005ad571:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad577:
        FMUL dword ptr [edi + ebx]
    WriteNativeActorBlendMatrix_005ad57a:
        FSTP dword ptr [esp + 8]
    WriteNativeActorBlendMatrix_005ad57e:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad580:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad586:
        FMUL dword ptr [edi + ebx + 4]
    WriteNativeActorBlendMatrix_005ad58a:
        FSTP dword ptr [esp + 0x14]
    WriteNativeActorBlendMatrix_005ad58e:
        FXCH st(1)
    WriteNativeActorBlendMatrix_005ad590:
        FADD dword ptr [actorBlendLiteral_009016f0]
    WriteNativeActorBlendMatrix_005ad596:
        FADDP st(1), st(0)
    WriteNativeActorBlendMatrix_005ad598:
        FMUL dword ptr [actorBlendLiteral_009016f4]
    WriteNativeActorBlendMatrix_005ad59e:
        FMUL dword ptr [edi + ebx + 8]
    WriteNativeActorBlendMatrix_005ad5a2:
        MOV ebx, dword ptr [esp + 0x88]
    WriteNativeActorBlendMatrix_005ad5a9:
        FSTP dword ptr [esp + 0x20]
    WriteNativeActorBlendMatrix_005ad5ad:
        MOV dword ptr [esp + 0x24], edx
    WriteNativeActorBlendMatrix_005ad5b1:
        MOV dword ptr [esp + 0x28], ecx
    WriteNativeActorBlendMatrix_005ad5b5:
        MOV dword ptr [esp + 0x2c], eax
    WriteNativeActorBlendMatrix_005ad5b9:
        MOV dword ptr [ebx], ebp
    WriteNativeActorBlendMatrix_005ad5bb:
        MOV ebp, dword ptr [esp + 4]
    WriteNativeActorBlendMatrix_005ad5bf:
        MOV dword ptr [ebx + 4], ebp
    WriteNativeActorBlendMatrix_005ad5c2:
        MOV ebp, dword ptr [esp + 8]
    WriteNativeActorBlendMatrix_005ad5c6:
        MOV dword ptr [ebx + 8], ebp
    WriteNativeActorBlendMatrix_005ad5c9:
        MOV ebp, dword ptr [esp + 0xc]
    WriteNativeActorBlendMatrix_005ad5cd:
        MOV dword ptr [ebx + 0xc], ebp
    WriteNativeActorBlendMatrix_005ad5d0:
        MOV ebp, dword ptr [esp + 0x10]
    WriteNativeActorBlendMatrix_005ad5d4:
        MOV dword ptr [ebx + 0x10], ebp
    WriteNativeActorBlendMatrix_005ad5d7:
        MOV ebp, dword ptr [esp + 0x14]
    WriteNativeActorBlendMatrix_005ad5db:
        MOV dword ptr [ebx + 0x14], ebp
    WriteNativeActorBlendMatrix_005ad5de:
        MOV ebp, dword ptr [esp + 0x18]
    WriteNativeActorBlendMatrix_005ad5e2:
        MOV dword ptr [ebx + 0x18], ebp
    WriteNativeActorBlendMatrix_005ad5e5:
        MOV ebp, dword ptr [esp + 0x1c]
    WriteNativeActorBlendMatrix_005ad5e9:
        MOV dword ptr [ebx + 0x1c], ebp
    WriteNativeActorBlendMatrix_005ad5ec:
        MOV ebp, dword ptr [esp + 0x20]
    WriteNativeActorBlendMatrix_005ad5f0:
        MOV dword ptr [ebx + 0x20], ebp
    WriteNativeActorBlendMatrix_005ad5f3:
        MOV dword ptr [ebx + 0x24], edx
    WriteNativeActorBlendMatrix_005ad5f6:
        MOV dword ptr [ebx + 0x28], ecx
    WriteNativeActorBlendMatrix_005ad5f9:
        MOV dword ptr [ebx + 0x2c], eax
    WriteNativeActorBlendMatrix_005ad5fc:
        MOV eax, 1
    WriteNativeActorBlendMatrix_005ad601:
        ADD esp, 0x70
    WriteNativeActorBlendMatrix_005ad604:
        POP ebx
    WriteNativeActorBlendMatrix_005ad605:
        POP ebp
    WriteNativeActorBlendMatrix_005ad606:
        POP esi
    WriteNativeActorBlendMatrix_005ad607:
        POP edi
    WriteNativeActorBlendMatrix_005ad608:
        RET 8
    }
}
__declspec(naked) void __fastcall ApplyNativeActorPostBlends(NativeActorBlendOwner*, void*, NativeActorAnimationState*, NativeActorGeometryTree*) { //005ad38c, original complete body
    __asm {
    ApplyNativeActorPostBlends_005ad38c:
        SUB esp, 0xc
    ApplyNativeActorPostBlends_005ad38f:
        MOV edx, ecx
    ApplyNativeActorPostBlends_005ad391:
        XOR eax, eax
    ApplyNativeActorPostBlends_005ad393:
        MOV ecx, dword ptr [edx + 0x7c]
    ApplyNativeActorPostBlends_005ad396:
        TEST ecx, ecx
    ApplyNativeActorPostBlends_005ad398:
        JLE ApplyNativeActorPostBlends_005ad3f0
    ApplyNativeActorPostBlends_005ad39a:
        MOV dword ptr [esp + 8], ebx
    ApplyNativeActorPostBlends_005ad39e:
        MOV ebx, eax
    ApplyNativeActorPostBlends_005ad3a0:
        MOV dword ptr [esp + 4], esi
    ApplyNativeActorPostBlends_005ad3a4:
        MOV esi, edx
    ApplyNativeActorPostBlends_005ad3a6:
        MOV dword ptr [esp], edi
    ApplyNativeActorPostBlends_005ad3a9:
        MOV edi, ecx
    ApplyNativeActorPostBlends_005ad3ab:
        MOV eax, dword ptr [esi + 0x88]
    ApplyNativeActorPostBlends_005ad3b1:
        MOV edx, dword ptr [eax + ebx*4]
    ApplyNativeActorPostBlends_005ad3b4:
        FLD dword ptr [eax + ebx*4]
    ApplyNativeActorPostBlends_005ad3b7:
        FCOMP dword ptr [actorBlendLiteral_009016ec]
    ApplyNativeActorPostBlends_005ad3bd:
        FNSTSW ax
    ApplyNativeActorPostBlends_005ad3bf:
        SAHF
    ApplyNativeActorPostBlends_005ad3c0:
        JBE ApplyNativeActorPostBlends_005ad3e0
    ApplyNativeActorPostBlends_005ad3c2:
        MOV eax, dword ptr [esi + 0x80]
    ApplyNativeActorPostBlends_005ad3c8:
        MOV ecx, dword ptr [eax + ebx*4]
    ApplyNativeActorPostBlends_005ad3cb:
        TEST ecx, ecx
    ApplyNativeActorPostBlends_005ad3cd:
        JE ApplyNativeActorPostBlends_005ad3e0
    ApplyNativeActorPostBlends_005ad3cf:
        MOV edi, dword ptr [ecx]
    ApplyNativeActorPostBlends_005ad3d1:
        PUSH dword ptr [esp + 0x14]
    ApplyNativeActorPostBlends_005ad3d5:
        PUSH edx
    ApplyNativeActorPostBlends_005ad3d6:
        PUSH dword ptr [esp + 0x18]
    ApplyNativeActorPostBlends_005ad3da:
        CALL dword ptr [edi + 0x4c]
    ApplyNativeActorPostBlends_005ad3dd:
        MOV edi, dword ptr [esi + 0x7c]
    ApplyNativeActorPostBlends_005ad3e0:
        INC ebx
    ApplyNativeActorPostBlends_005ad3e1:
        CMP ebx, edi
    ApplyNativeActorPostBlends_005ad3e3:
        JL ApplyNativeActorPostBlends_005ad3ab
    ApplyNativeActorPostBlends_005ad3e5:
        MOV ebx, dword ptr [esp + 8]
    ApplyNativeActorPostBlends_005ad3e9:
        MOV esi, dword ptr [esp + 4]
    ApplyNativeActorPostBlends_005ad3ed:
        MOV edi, dword ptr [esp]
    ApplyNativeActorPostBlends_005ad3f0:
        ADD esp, 0xc
    ApplyNativeActorPostBlends_005ad3f3:
        RET 8
    }
}
__declspec(naked) void __fastcall EvaluateNativeActorOriginVelocity(NativeActorBlendOwner*, void*, NativeActorAnimationState*, NativeActorAnimationNode*, std::uint8_t) { //005acca0, original complete body
    __asm {
    EvaluateNativeActorOriginVelocity_005acca0:
        PUSH ebp
    EvaluateNativeActorOriginVelocity_005acca1:
        MOV ebp, esp
    EvaluateNativeActorOriginVelocity_005acca3:
        AND esp, 0xfffffff8
    EvaluateNativeActorOriginVelocity_005acca6:
        PUSH edi
    EvaluateNativeActorOriginVelocity_005acca7:
        PUSH esi
    EvaluateNativeActorOriginVelocity_005acca8:
        PUSH ebx
    EvaluateNativeActorOriginVelocity_005acca9:
        SUB esp, 0x74
    EvaluateNativeActorOriginVelocity_005accac:
        MOV esi, ecx
    EvaluateNativeActorOriginVelocity_005accae:
        MOVZX eax, byte ptr [ebp + 0x10]
    EvaluateNativeActorOriginVelocity_005accb2:
        MOV edi, dword ptr [esi + 4]
    EvaluateNativeActorOriginVelocity_005accb5:
        TEST eax, eax
    EvaluateNativeActorOriginVelocity_005accb7:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005accbd:
        FSTP dword ptr [esp + 0x4c]
    EvaluateNativeActorOriginVelocity_005accc1:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005accc7:
        FSTP dword ptr [esp + 0x48]
    EvaluateNativeActorOriginVelocity_005acccb:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005accd1:
        FSTP dword ptr [esp + 0x44]
    EvaluateNativeActorOriginVelocity_005accd5:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005accdb:
        FSTP dword ptr [esp + 0x28]
    EvaluateNativeActorOriginVelocity_005accdf:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005acce5:
        FSTP dword ptr [esp + 0x30]
    EvaluateNativeActorOriginVelocity_005acce9:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005accef:
        FSTP dword ptr [esp + 0x2c]
    EvaluateNativeActorOriginVelocity_005accf3:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005accf9:
        FSTP dword ptr [esp + 0x3c]
    EvaluateNativeActorOriginVelocity_005accfd:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005acd03:
        FSTP dword ptr [esp + 0x38]
    EvaluateNativeActorOriginVelocity_005acd07:
        JE EvaluateNativeActorOriginVelocity_005acd4d
    EvaluateNativeActorOriginVelocity_005acd09:
        MOV eax, dword ptr [esi + 0x24]
    EvaluateNativeActorOriginVelocity_005acd0c:
        ADD eax, eax
    EvaluateNativeActorOriginVelocity_005acd0e:
        ADD eax, eax
    EvaluateNativeActorOriginVelocity_005acd10:
        PUSH eax
    EvaluateNativeActorOriginVelocity_005acd11:
        PUSH 0
    EvaluateNativeActorOriginVelocity_005acd13:
        PUSH dword ptr [esi + 0x20]
    EvaluateNativeActorOriginVelocity_005acd16:
        CALL actorBlendZero
    EvaluateNativeActorOriginVelocity_005acd1b:
        MOV eax, dword ptr [esi + 0x8c]
    EvaluateNativeActorOriginVelocity_005acd21:
        ADD eax, eax
    EvaluateNativeActorOriginVelocity_005acd23:
        ADD eax, eax
    EvaluateNativeActorOriginVelocity_005acd25:
        PUSH eax
    EvaluateNativeActorOriginVelocity_005acd26:
        PUSH 0
    EvaluateNativeActorOriginVelocity_005acd28:
        PUSH dword ptr [esi + 0x88]
    EvaluateNativeActorOriginVelocity_005acd2e:
        CALL actorBlendZero
    EvaluateNativeActorOriginVelocity_005acd33:
        ADD esp, 0x18
    EvaluateNativeActorOriginVelocity_005acd36:
        MOV eax, dword ptr [ebp + 0xc]
    EvaluateNativeActorOriginVelocity_005acd39:
        MOV eax, dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005acd3b:
        MOV edx, dword ptr [ebp + 8]
    EvaluateNativeActorOriginVelocity_005acd3e:
        PUSH dword ptr [esi + 0x20]
    EvaluateNativeActorOriginVelocity_005acd41:
        MOV ecx, dword ptr [ebp + 0xc]
    EvaluateNativeActorOriginVelocity_005acd44:
        PUSH 0x3f800000
    EvaluateNativeActorOriginVelocity_005acd49:
        PUSH edx
    EvaluateNativeActorOriginVelocity_005acd4a:
        CALL dword ptr [eax + 0x1c]
    EvaluateNativeActorOriginVelocity_005acd4d:
        XOR eax, eax
    EvaluateNativeActorOriginVelocity_005acd4f:
        TEST edi, edi
    EvaluateNativeActorOriginVelocity_005acd51:
        JLE EvaluateNativeActorOriginVelocity_005ad37e
    EvaluateNativeActorOriginVelocity_005acd57:
        MOV ebx, edi
    EvaluateNativeActorOriginVelocity_005acd59:
        MOV edi, eax
    EvaluateNativeActorOriginVelocity_005acd5b:
        MOV edx, dword ptr [esi + 0x20]
    EvaluateNativeActorOriginVelocity_005acd5e:
        FLD dword ptr [edx + edi*4]
    EvaluateNativeActorOriginVelocity_005acd61:
        FST dword ptr [esp + 0x58]
    EvaluateNativeActorOriginVelocity_005acd65:
        INC edi
    EvaluateNativeActorOriginVelocity_005acd66:
        FCOMP qword ptr [actorBlendLiteral_009016a8]
    EvaluateNativeActorOriginVelocity_005acd6c:
        FNSTSW ax
    EvaluateNativeActorOriginVelocity_005acd6e:
        SAHF
    EvaluateNativeActorOriginVelocity_005acd6f:
        JB EvaluateNativeActorOriginVelocity_005ad21e
    EvaluateNativeActorOriginVelocity_005acd75:
        MOV edx, dword ptr [esi + 8]
    EvaluateNativeActorOriginVelocity_005acd78:
        MOV eax, dword ptr [edx + edi*4 - 4]
    EvaluateNativeActorOriginVelocity_005acd7c:
        TEST eax, eax
    EvaluateNativeActorOriginVelocity_005acd7e:
        JE EvaluateNativeActorOriginVelocity_005ad21e
    EvaluateNativeActorOriginVelocity_005acd84:
        CMP dword ptr [eax + 0xc], 0
    EvaluateNativeActorOriginVelocity_005acd88:
        JE EvaluateNativeActorOriginVelocity_005ad21e
    EvaluateNativeActorOriginVelocity_005acd8e:
        MOVZX edx, byte ptr [eax + 0x24]
    EvaluateNativeActorOriginVelocity_005acd92:
        TEST edx, edx
    EvaluateNativeActorOriginVelocity_005acd94:
        JNE EvaluateNativeActorOriginVelocity_005ad21e
    EvaluateNativeActorOriginVelocity_005acd9a:
        MOV edx, dword ptr [eax + 0x18]
    EvaluateNativeActorOriginVelocity_005acd9d:
        CMP dword ptr [eax + 0x20], 0
    EvaluateNativeActorOriginVelocity_005acda1:
        MOV dword ptr [esp + 0x50], edx
    EvaluateNativeActorOriginVelocity_005acda5:
        FLD dword ptr [eax + 0x14]
    EvaluateNativeActorOriginVelocity_005acda8:
        FSTP dword ptr [esp + 0x54]
    EvaluateNativeActorOriginVelocity_005acdac:
        FLD dword ptr [actorBlendLiteral_009016e8]
    EvaluateNativeActorOriginVelocity_005acdb2:
        JL EvaluateNativeActorOriginVelocity_005acdcb
    EvaluateNativeActorOriginVelocity_005acdb4:
        FSTP st(0)
    EvaluateNativeActorOriginVelocity_005acdb6:
        MOV edx, dword ptr [ebp + 8]
    EvaluateNativeActorOriginVelocity_005acdb9:
        MOV edx, dword ptr [edx]
    EvaluateNativeActorOriginVelocity_005acdbb:
        MOV ecx, dword ptr [ebp + 8]
    EvaluateNativeActorOriginVelocity_005acdbe:
        PUSH dword ptr [eax + 0x20]
    EvaluateNativeActorOriginVelocity_005acdc1:
        CALL dword ptr [edx + 8]
    EvaluateNativeActorOriginVelocity_005acdc4:
        MOV edx, dword ptr [esi + 8]
    EvaluateNativeActorOriginVelocity_005acdc7:
        MOV eax, dword ptr [edx + edi*4 - 4]
    EvaluateNativeActorOriginVelocity_005acdcb:
        FLD dword ptr [esp + 0x54]
    EvaluateNativeActorOriginVelocity_005acdcf:
        FMUL st(0), st(1)
    EvaluateNativeActorOriginVelocity_005acdd1:
        MOV edx, dword ptr [eax + 0xc]
    EvaluateNativeActorOriginVelocity_005acdd4:
        FSTP dword ptr [esp + 0x54]
    EvaluateNativeActorOriginVelocity_005acdd8:
        CMP dword ptr [edx + 0x70], 0
    EvaluateNativeActorOriginVelocity_005acddc:
        JLE EvaluateNativeActorOriginVelocity_005acfd6
    EvaluateNativeActorOriginVelocity_005acde2:
        MOV edx, dword ptr [eax + 0xc]
    EvaluateNativeActorOriginVelocity_005acde5:
        MOV ecx, dword ptr [edx + 0x70]
    EvaluateNativeActorOriginVelocity_005acde8:
        CMP ecx, 1
    EvaluateNativeActorOriginVelocity_005acdeb:
        MOV dword ptr [esp + 0x64], edx
    EvaluateNativeActorOriginVelocity_005acdef:
        MOV dword ptr [esp + 0x60], ecx
    EvaluateNativeActorOriginVelocity_005acdf3:
        JE EvaluateNativeActorOriginVelocity_005ad2f5
    EvaluateNativeActorOriginVelocity_005acdf9:
        MOV edx, dword ptr [edx + 0x6c]
    EvaluateNativeActorOriginVelocity_005acdfc:
        MOV ecx, dword ptr [esp + 0x50]
    EvaluateNativeActorOriginVelocity_005ace00:
        MOV dword ptr [esp + 0x5c], edx
    EvaluateNativeActorOriginVelocity_005ace04:
        CMP ecx, dword ptr [edx]
    EvaluateNativeActorOriginVelocity_005ace06:
        JLE EvaluateNativeActorOriginVelocity_005acf78
    EvaluateNativeActorOriginVelocity_005ace0c:
        MOV edx, ecx
    EvaluateNativeActorOriginVelocity_005ace0e:
        MOV ecx, dword ptr [esp + 0x5c]
    EvaluateNativeActorOriginVelocity_005ace12:
        MOV eax, dword ptr [esp + 0x60]
    EvaluateNativeActorOriginVelocity_005ace16:
        CMP edx, dword ptr [ecx + eax*4 - 4]
    EvaluateNativeActorOriginVelocity_005ace1a:
        JGE EvaluateNativeActorOriginVelocity_005acf40
    EvaluateNativeActorOriginVelocity_005ace20:
        XOR edx, edx
    EvaluateNativeActorOriginVelocity_005ace22:
        MOV dword ptr [esp + 0x40], edx
    EvaluateNativeActorOriginVelocity_005ace26:
        MOV edx, eax
    EvaluateNativeActorOriginVelocity_005ace28:
        LEA ecx, [edx - 1]
    EvaluateNativeActorOriginVelocity_005ace2b:
        DEC edx
    EvaluateNativeActorOriginVelocity_005ace2c:
        MOV dword ptr [esp + 0x34], ecx
    EvaluateNativeActorOriginVelocity_005ace30:
        CMP edx, 1
    EvaluateNativeActorOriginVelocity_005ace33:
        JLE EvaluateNativeActorOriginVelocity_005ace8b
    EvaluateNativeActorOriginVelocity_005ace35:
        MOV dword ptr [esp + 0x68], edi
    EvaluateNativeActorOriginVelocity_005ace39:
        MOV edx, ecx
    EvaluateNativeActorOriginVelocity_005ace3b:
        MOV ecx, dword ptr [esp + 0x40]
    EvaluateNativeActorOriginVelocity_005ace3f:
        MOV dword ptr [esp + 0x6c], ebx
    EvaluateNativeActorOriginVelocity_005ace43:
        MOV ebx, dword ptr [esp + 0x5c]
    EvaluateNativeActorOriginVelocity_005ace47:
        MOV dword ptr [esp + 0x70], esi
    EvaluateNativeActorOriginVelocity_005ace4b:
        MOV esi, dword ptr [esp + 0x50]
    EvaluateNativeActorOriginVelocity_005ace4f:
        LEA eax, [edx + ecx]
    EvaluateNativeActorOriginVelocity_005ace52:
        MOV edi, eax
    EvaluateNativeActorOriginVelocity_005ace54:
        SHR edi, 0x1f
    EvaluateNativeActorOriginVelocity_005ace57:
        ADD eax, edi
    EvaluateNativeActorOriginVelocity_005ace59:
        SAR eax, 1
    EvaluateNativeActorOriginVelocity_005ace5b:
        MOV edi, dword ptr [ebx + eax*4]
    EvaluateNativeActorOriginVelocity_005ace5e:
        CMP edi, esi
    EvaluateNativeActorOriginVelocity_005ace60:
        JE EvaluateNativeActorOriginVelocity_005ad2b2
    EvaluateNativeActorOriginVelocity_005ace66:
        JGE EvaluateNativeActorOriginVelocity_005ace6c
    EvaluateNativeActorOriginVelocity_005ace68:
        MOV ecx, eax
    EvaluateNativeActorOriginVelocity_005ace6a:
        JMP EvaluateNativeActorOriginVelocity_005ace6e
    EvaluateNativeActorOriginVelocity_005ace6c:
        MOV edx, eax
    EvaluateNativeActorOriginVelocity_005ace6e:
        MOV eax, edx
    EvaluateNativeActorOriginVelocity_005ace70:
        SUB eax, ecx
    EvaluateNativeActorOriginVelocity_005ace72:
        CMP eax, 1
    EvaluateNativeActorOriginVelocity_005ace75:
        JG EvaluateNativeActorOriginVelocity_005ace4f
    EvaluateNativeActorOriginVelocity_005ace77:
        MOV dword ptr [esp + 0x34], edx
    EvaluateNativeActorOriginVelocity_005ace7b:
        MOV edi, dword ptr [esp + 0x68]
    EvaluateNativeActorOriginVelocity_005ace7f:
        MOV ebx, dword ptr [esp + 0x6c]
    EvaluateNativeActorOriginVelocity_005ace83:
        MOV dword ptr [esp + 0x40], ecx
    EvaluateNativeActorOriginVelocity_005ace87:
        MOV esi, dword ptr [esp + 0x70]
    EvaluateNativeActorOriginVelocity_005ace8b:
        MOV dword ptr [esp + 0x6c], ebx
    EvaluateNativeActorOriginVelocity_005ace8f:
        MOV eax, dword ptr [esp + 0x40]
    EvaluateNativeActorOriginVelocity_005ace93:
        LEA ebx, [eax + eax]
    EvaluateNativeActorOriginVelocity_005ace96:
        MOV dword ptr [esp + 0x68], edi
    EvaluateNativeActorOriginVelocity_005ace9a:
        ADD ebx, ebx
    EvaluateNativeActorOriginVelocity_005ace9c:
        SUB ebx, eax
    EvaluateNativeActorOriginVelocity_005ace9e:
        ADD ebx, ebx
    EvaluateNativeActorOriginVelocity_005acea0:
        MOV edi, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005acea4:
        MOV ecx, dword ptr [edi + 0x68]
    EvaluateNativeActorOriginVelocity_005acea7:
        FLD dword ptr [ecx + ebx*8 + 0x24]
    EvaluateNativeActorOriginVelocity_005aceab:
        MOV edx, dword ptr [esp + 0x5c]
    EvaluateNativeActorOriginVelocity_005aceaf:
        MOV eax, dword ptr [edx + eax*4]
    EvaluateNativeActorOriginVelocity_005aceb2:
        FLD dword ptr [ecx + ebx*8 + 0x28]
    EvaluateNativeActorOriginVelocity_005aceb6:
        MOV edi, dword ptr [esp + 0x50]
    EvaluateNativeActorOriginVelocity_005aceba:
        FLD dword ptr [ecx + ebx*8 + 0x2c]
    EvaluateNativeActorOriginVelocity_005acebe:
        SUB edi, eax
    EvaluateNativeActorOriginVelocity_005acec0:
        MOV dword ptr [esp + 0x18], edi
    EvaluateNativeActorOriginVelocity_005acec4:
        MOV edi, dword ptr [esp + 0x34]
    EvaluateNativeActorOriginVelocity_005acec8:
        MOV edx, dword ptr [edx + edi*4]
    EvaluateNativeActorOriginVelocity_005acecb:
        FILD dword ptr [esp + 0x18]
    EvaluateNativeActorOriginVelocity_005acecf:
        SUB edx, eax
    EvaluateNativeActorOriginVelocity_005aced1:
        MOV edi, dword ptr [esp + 0x68]
    EvaluateNativeActorOriginVelocity_005aced5:
        MOV dword ptr [esp + 0x20], edx
    EvaluateNativeActorOriginVelocity_005aced9:
        FILD dword ptr [esp + 0x20]
    EvaluateNativeActorOriginVelocity_005acedd:
        FDIVP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acedf:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acee1:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005acee3:
        FMUL st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acee5:
        FXCH st(3)
    EvaluateNativeActorOriginVelocity_005acee7:
        FADD dword ptr [ecx + ebx*8 + 0x18]
    EvaluateNativeActorOriginVelocity_005aceeb:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005aceed:
        FADD dword ptr [ecx + ebx*8 + 0x1c]
    EvaluateNativeActorOriginVelocity_005acef1:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acef3:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005acef5:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acef7:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005acef9:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005acefb:
        FADD dword ptr [ecx + ebx*8 + 0x20]
    EvaluateNativeActorOriginVelocity_005aceff:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005acf01:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acf03:
        FADD dword ptr [ecx + ebx*8 + 0xc]
    EvaluateNativeActorOriginVelocity_005acf07:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005acf09:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005acf0b:
        FADD dword ptr [ecx + ebx*8 + 0x10]
    EvaluateNativeActorOriginVelocity_005acf0f:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005acf11:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acf13:
        FADD dword ptr [ecx + ebx*8 + 0x14]
    EvaluateNativeActorOriginVelocity_005acf17:
        FMULP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acf19:
        FADD dword ptr [ecx + ebx*8]
    EvaluateNativeActorOriginVelocity_005acf1c:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005acf1e:
        FADD dword ptr [ecx + ebx*8 + 4]
    EvaluateNativeActorOriginVelocity_005acf22:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acf24:
        FADD dword ptr [ecx + ebx*8 + 8]
    EvaluateNativeActorOriginVelocity_005acf28:
        MOV ebx, dword ptr [esp + 0x6c]
    EvaluateNativeActorOriginVelocity_005acf2c:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005acf2e:
        FST dword ptr [esp + 0xc]
    EvaluateNativeActorOriginVelocity_005acf32:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acf34:
        FST dword ptr [esp + 0x10]
    EvaluateNativeActorOriginVelocity_005acf38:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005acf3a:
        FST dword ptr [esp + 0x14]
    EvaluateNativeActorOriginVelocity_005acf3e:
        JMP EvaluateNativeActorOriginVelocity_005acf9b
    EvaluateNativeActorOriginVelocity_005acf40:
        MOV ecx, eax
    EvaluateNativeActorOriginVelocity_005acf42:
        LEA edx, [ecx + ecx]
    EvaluateNativeActorOriginVelocity_005acf45:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005acf47:
        SUB edx, ecx
    EvaluateNativeActorOriginVelocity_005acf49:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005acf4b:
        MOV ecx, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005acf4f:
        MOV eax, dword ptr [ecx + 0x68]
    EvaluateNativeActorOriginVelocity_005acf52:
        MOV ecx, dword ptr [eax + edx*8 - 0x30]
    EvaluateNativeActorOriginVelocity_005acf56:
        FLD dword ptr [eax + edx*8 - 0x30]
    EvaluateNativeActorOriginVelocity_005acf5a:
        MOV dword ptr [esp + 0xc], ecx
    EvaluateNativeActorOriginVelocity_005acf5e:
        FLD dword ptr [eax + edx*8 - 0x2c]
    EvaluateNativeActorOriginVelocity_005acf62:
        MOV ecx, dword ptr [eax + edx*8 - 0x2c]
    EvaluateNativeActorOriginVelocity_005acf66:
        MOV dword ptr [esp + 0x10], ecx
    EvaluateNativeActorOriginVelocity_005acf6a:
        FLD dword ptr [eax + edx*8 - 0x28]
    EvaluateNativeActorOriginVelocity_005acf6e:
        MOV edx, dword ptr [eax + edx*8 - 0x28]
    EvaluateNativeActorOriginVelocity_005acf72:
        MOV dword ptr [esp + 0x14], edx
    EvaluateNativeActorOriginVelocity_005acf76:
        JMP EvaluateNativeActorOriginVelocity_005acf9b
    EvaluateNativeActorOriginVelocity_005acf78:
        MOV edx, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005acf7c:
        MOV eax, dword ptr [edx + 0x68]
    EvaluateNativeActorOriginVelocity_005acf7f:
        MOV ecx, dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005acf81:
        FLD dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005acf83:
        MOV dword ptr [esp + 0xc], ecx
    EvaluateNativeActorOriginVelocity_005acf87:
        FLD dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005acf8a:
        MOV edx, dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005acf8d:
        MOV dword ptr [esp + 0x10], edx
    EvaluateNativeActorOriginVelocity_005acf91:
        MOV edx, dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005acf94:
        FLD dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005acf97:
        MOV dword ptr [esp + 0x14], edx
    EvaluateNativeActorOriginVelocity_005acf9b:
        FLD dword ptr [esp + 0x54]
    EvaluateNativeActorOriginVelocity_005acf9f:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acfa1:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005acfa3:
        FMULP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acfa5:
        MOV edx, dword ptr [esi + 8]
    EvaluateNativeActorOriginVelocity_005acfa8:
        MOV eax, dword ptr [edx + edi*4 - 4]
    EvaluateNativeActorOriginVelocity_005acfac:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorOriginVelocity_005acfb0:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acfb2:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005acfb4:
        FMULP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acfb6:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorOriginVelocity_005acfba:
        FADDP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acfbc:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acfbe:
        FSTP dword ptr [esp + 0x4c]
    EvaluateNativeActorOriginVelocity_005acfc2:
        FLD dword ptr [esp + 0x48]
    EvaluateNativeActorOriginVelocity_005acfc6:
        FADDP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acfc8:
        FSTP dword ptr [esp + 0x48]
    EvaluateNativeActorOriginVelocity_005acfcc:
        FLD dword ptr [esp + 0x44]
    EvaluateNativeActorOriginVelocity_005acfd0:
        FADDP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acfd2:
        FSTP dword ptr [esp + 0x44]
    EvaluateNativeActorOriginVelocity_005acfd6:
        FLD dword ptr [eax + 0x28]
    EvaluateNativeActorOriginVelocity_005acfd9:
        FMUL st(0), st(1)
    EvaluateNativeActorOriginVelocity_005acfdb:
        MOV edx, dword ptr [eax + 0xc]
    EvaluateNativeActorOriginVelocity_005acfde:
        FLD dword ptr [eax + 0x2c]
    EvaluateNativeActorOriginVelocity_005acfe1:
        FMUL st(0), st(2)
    EvaluateNativeActorOriginVelocity_005acfe3:
        CMP dword ptr [edx + 0x7c], 0
    EvaluateNativeActorOriginVelocity_005acfe7:
        FLD dword ptr [eax + 0x30]
    EvaluateNativeActorOriginVelocity_005acfea:
        FMULP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acfec:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorOriginVelocity_005acff0:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005acff2:
        FMUL st(1), st(0)
    EvaluateNativeActorOriginVelocity_005acff4:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acff6:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorOriginVelocity_005acffa:
        FADDP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005acffc:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005acffe:
        FSTP dword ptr [esp + 0x4c]
    EvaluateNativeActorOriginVelocity_005ad002:
        FLD dword ptr [esp + 0x48]
    EvaluateNativeActorOriginVelocity_005ad006:
        FADDP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad008:
        FSTP dword ptr [esp + 0x48]
    EvaluateNativeActorOriginVelocity_005ad00c:
        FLD dword ptr [esp + 0x44]
    EvaluateNativeActorOriginVelocity_005ad010:
        FADDP st(2), st(0)
    EvaluateNativeActorOriginVelocity_005ad012:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad014:
        FSTP dword ptr [esp + 0x44]
    EvaluateNativeActorOriginVelocity_005ad018:
        FLD dword ptr [esp + 0x3c]
    EvaluateNativeActorOriginVelocity_005ad01c:
        FADDP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad01e:
        FSTP dword ptr [esp + 0x3c]
    EvaluateNativeActorOriginVelocity_005ad022:
        JLE EvaluateNativeActorOriginVelocity_005ad212
    EvaluateNativeActorOriginVelocity_005ad028:
        MOV edx, dword ptr [eax + 0xc]
    EvaluateNativeActorOriginVelocity_005ad02b:
        MOV ecx, dword ptr [edx + 0x7c]
    EvaluateNativeActorOriginVelocity_005ad02e:
        CMP ecx, 1
    EvaluateNativeActorOriginVelocity_005ad031:
        MOV dword ptr [esp + 0x64], edx
    EvaluateNativeActorOriginVelocity_005ad035:
        MOV dword ptr [esp + 0x60], ecx
    EvaluateNativeActorOriginVelocity_005ad039:
        JE EvaluateNativeActorOriginVelocity_005ad35b
    EvaluateNativeActorOriginVelocity_005ad03f:
        MOV edx, dword ptr [edx + 0x78]
    EvaluateNativeActorOriginVelocity_005ad042:
        MOV ecx, dword ptr [esp + 0x50]
    EvaluateNativeActorOriginVelocity_005ad046:
        MOV dword ptr [esp + 0x5c], edx
    EvaluateNativeActorOriginVelocity_005ad04a:
        CMP ecx, dword ptr [edx]
    EvaluateNativeActorOriginVelocity_005ad04c:
        JLE EvaluateNativeActorOriginVelocity_005ad1bc
    EvaluateNativeActorOriginVelocity_005ad052:
        MOV edx, ecx
    EvaluateNativeActorOriginVelocity_005ad054:
        MOV ecx, dword ptr [esp + 0x5c]
    EvaluateNativeActorOriginVelocity_005ad058:
        MOV eax, dword ptr [esp + 0x60]
    EvaluateNativeActorOriginVelocity_005ad05c:
        CMP edx, dword ptr [ecx + eax*4 - 4]
    EvaluateNativeActorOriginVelocity_005ad060:
        JGE EvaluateNativeActorOriginVelocity_005ad185
    EvaluateNativeActorOriginVelocity_005ad066:
        XOR edx, edx
    EvaluateNativeActorOriginVelocity_005ad068:
        MOV dword ptr [esp + 0x40], edx
    EvaluateNativeActorOriginVelocity_005ad06c:
        MOV edx, eax
    EvaluateNativeActorOriginVelocity_005ad06e:
        LEA ecx, [edx - 1]
    EvaluateNativeActorOriginVelocity_005ad071:
        DEC edx
    EvaluateNativeActorOriginVelocity_005ad072:
        MOV dword ptr [esp + 0x34], ecx
    EvaluateNativeActorOriginVelocity_005ad076:
        CMP edx, 1
    EvaluateNativeActorOriginVelocity_005ad079:
        JLE EvaluateNativeActorOriginVelocity_005ad0d1
    EvaluateNativeActorOriginVelocity_005ad07b:
        MOV dword ptr [esp + 0x68], edi
    EvaluateNativeActorOriginVelocity_005ad07f:
        MOV edx, ecx
    EvaluateNativeActorOriginVelocity_005ad081:
        MOV ecx, dword ptr [esp + 0x40]
    EvaluateNativeActorOriginVelocity_005ad085:
        MOV dword ptr [esp + 0x6c], ebx
    EvaluateNativeActorOriginVelocity_005ad089:
        MOV ebx, dword ptr [esp + 0x5c]
    EvaluateNativeActorOriginVelocity_005ad08d:
        MOV dword ptr [esp + 0x70], esi
    EvaluateNativeActorOriginVelocity_005ad091:
        MOV esi, dword ptr [esp + 0x50]
    EvaluateNativeActorOriginVelocity_005ad095:
        LEA eax, [edx + ecx]
    EvaluateNativeActorOriginVelocity_005ad098:
        MOV edi, eax
    EvaluateNativeActorOriginVelocity_005ad09a:
        SHR edi, 0x1f
    EvaluateNativeActorOriginVelocity_005ad09d:
        ADD eax, edi
    EvaluateNativeActorOriginVelocity_005ad09f:
        SAR eax, 1
    EvaluateNativeActorOriginVelocity_005ad0a1:
        MOV edi, dword ptr [ebx + eax*4]
    EvaluateNativeActorOriginVelocity_005ad0a4:
        CMP edi, esi
    EvaluateNativeActorOriginVelocity_005ad0a6:
        JE EvaluateNativeActorOriginVelocity_005ad319
    EvaluateNativeActorOriginVelocity_005ad0ac:
        JGE EvaluateNativeActorOriginVelocity_005ad0b2
    EvaluateNativeActorOriginVelocity_005ad0ae:
        MOV ecx, eax
    EvaluateNativeActorOriginVelocity_005ad0b0:
        JMP EvaluateNativeActorOriginVelocity_005ad0b4
    EvaluateNativeActorOriginVelocity_005ad0b2:
        MOV edx, eax
    EvaluateNativeActorOriginVelocity_005ad0b4:
        MOV eax, edx
    EvaluateNativeActorOriginVelocity_005ad0b6:
        SUB eax, ecx
    EvaluateNativeActorOriginVelocity_005ad0b8:
        CMP eax, 1
    EvaluateNativeActorOriginVelocity_005ad0bb:
        JG EvaluateNativeActorOriginVelocity_005ad095
    EvaluateNativeActorOriginVelocity_005ad0bd:
        MOV dword ptr [esp + 0x34], edx
    EvaluateNativeActorOriginVelocity_005ad0c1:
        MOV edi, dword ptr [esp + 0x68]
    EvaluateNativeActorOriginVelocity_005ad0c5:
        MOV ebx, dword ptr [esp + 0x6c]
    EvaluateNativeActorOriginVelocity_005ad0c9:
        MOV dword ptr [esp + 0x40], ecx
    EvaluateNativeActorOriginVelocity_005ad0cd:
        MOV esi, dword ptr [esp + 0x70]
    EvaluateNativeActorOriginVelocity_005ad0d1:
        MOV dword ptr [esp + 0x6c], ebx
    EvaluateNativeActorOriginVelocity_005ad0d5:
        MOV eax, dword ptr [esp + 0x40]
    EvaluateNativeActorOriginVelocity_005ad0d9:
        LEA ebx, [eax + eax]
    EvaluateNativeActorOriginVelocity_005ad0dc:
        MOV dword ptr [esp + 0x68], edi
    EvaluateNativeActorOriginVelocity_005ad0e0:
        ADD ebx, ebx
    EvaluateNativeActorOriginVelocity_005ad0e2:
        SUB ebx, eax
    EvaluateNativeActorOriginVelocity_005ad0e4:
        ADD ebx, ebx
    EvaluateNativeActorOriginVelocity_005ad0e6:
        MOV edi, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005ad0ea:
        MOV ecx, dword ptr [edi + 0x74]
    EvaluateNativeActorOriginVelocity_005ad0ed:
        FLD dword ptr [ecx + ebx*8 + 0x24]
    EvaluateNativeActorOriginVelocity_005ad0f1:
        MOV edx, dword ptr [esp + 0x5c]
    EvaluateNativeActorOriginVelocity_005ad0f5:
        MOV eax, dword ptr [edx + eax*4]
    EvaluateNativeActorOriginVelocity_005ad0f8:
        FLD dword ptr [ecx + ebx*8 + 0x28]
    EvaluateNativeActorOriginVelocity_005ad0fc:
        MOV edi, dword ptr [esp + 0x50]
    EvaluateNativeActorOriginVelocity_005ad100:
        SUB edi, eax
    EvaluateNativeActorOriginVelocity_005ad102:
        FLD dword ptr [ecx + ebx*8 + 0x2c]
    EvaluateNativeActorOriginVelocity_005ad106:
        MOV dword ptr [esp + 0x20], edi
    EvaluateNativeActorOriginVelocity_005ad10a:
        FILD dword ptr [esp + 0x20]
    EvaluateNativeActorOriginVelocity_005ad10e:
        MOV edi, dword ptr [esp + 0x34]
    EvaluateNativeActorOriginVelocity_005ad112:
        MOV edx, dword ptr [edx + edi*4]
    EvaluateNativeActorOriginVelocity_005ad115:
        SUB edx, eax
    EvaluateNativeActorOriginVelocity_005ad117:
        MOV edi, dword ptr [esp + 0x68]
    EvaluateNativeActorOriginVelocity_005ad11b:
        MOV dword ptr [esp + 0x20], edx
    EvaluateNativeActorOriginVelocity_005ad11f:
        FILD dword ptr [esp + 0x20]
    EvaluateNativeActorOriginVelocity_005ad123:
        FDIVP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad125:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad127:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005ad129:
        FMUL st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad12b:
        FXCH st(3)
    EvaluateNativeActorOriginVelocity_005ad12d:
        FADD dword ptr [ecx + ebx*8 + 0x18]
    EvaluateNativeActorOriginVelocity_005ad131:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad133:
        FADD dword ptr [ecx + ebx*8 + 0x1c]
    EvaluateNativeActorOriginVelocity_005ad137:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad139:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005ad13b:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad13d:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005ad13f:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad141:
        FADD dword ptr [ecx + ebx*8 + 0x20]
    EvaluateNativeActorOriginVelocity_005ad145:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005ad147:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad149:
        FADD dword ptr [ecx + ebx*8 + 0xc]
    EvaluateNativeActorOriginVelocity_005ad14d:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005ad14f:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad151:
        FADD dword ptr [ecx + ebx*8 + 0x10]
    EvaluateNativeActorOriginVelocity_005ad155:
        FMUL st(0), st(3)
    EvaluateNativeActorOriginVelocity_005ad157:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad159:
        FADD dword ptr [ecx + ebx*8 + 0x14]
    EvaluateNativeActorOriginVelocity_005ad15d:
        FMULP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad15f:
        FADD dword ptr [ecx + ebx*8]
    EvaluateNativeActorOriginVelocity_005ad162:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad164:
        FADD dword ptr [ecx + ebx*8 + 4]
    EvaluateNativeActorOriginVelocity_005ad168:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad16a:
        FADD dword ptr [ecx + ebx*8 + 8]
    EvaluateNativeActorOriginVelocity_005ad16e:
        MOV ebx, dword ptr [esp + 0x6c]
    EvaluateNativeActorOriginVelocity_005ad172:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad174:
        FST dword ptr [esp]
    EvaluateNativeActorOriginVelocity_005ad177:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad179:
        FST dword ptr [esp + 4]
    EvaluateNativeActorOriginVelocity_005ad17d:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad17f:
        FST dword ptr [esp + 8]
    EvaluateNativeActorOriginVelocity_005ad183:
        JMP EvaluateNativeActorOriginVelocity_005ad1de
    EvaluateNativeActorOriginVelocity_005ad185:
        MOV ecx, eax
    EvaluateNativeActorOriginVelocity_005ad187:
        LEA edx, [ecx + ecx]
    EvaluateNativeActorOriginVelocity_005ad18a:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005ad18c:
        SUB edx, ecx
    EvaluateNativeActorOriginVelocity_005ad18e:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005ad190:
        MOV ecx, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005ad194:
        MOV eax, dword ptr [ecx + 0x74]
    EvaluateNativeActorOriginVelocity_005ad197:
        MOV ecx, dword ptr [eax + edx*8 - 0x30]
    EvaluateNativeActorOriginVelocity_005ad19b:
        FLD dword ptr [eax + edx*8 - 0x30]
    EvaluateNativeActorOriginVelocity_005ad19f:
        MOV dword ptr [esp], ecx
    EvaluateNativeActorOriginVelocity_005ad1a2:
        FLD dword ptr [eax + edx*8 - 0x2c]
    EvaluateNativeActorOriginVelocity_005ad1a6:
        MOV ecx, dword ptr [eax + edx*8 - 0x2c]
    EvaluateNativeActorOriginVelocity_005ad1aa:
        MOV dword ptr [esp + 4], ecx
    EvaluateNativeActorOriginVelocity_005ad1ae:
        FLD dword ptr [eax + edx*8 - 0x28]
    EvaluateNativeActorOriginVelocity_005ad1b2:
        MOV edx, dword ptr [eax + edx*8 - 0x28]
    EvaluateNativeActorOriginVelocity_005ad1b6:
        MOV dword ptr [esp + 8], edx
    EvaluateNativeActorOriginVelocity_005ad1ba:
        JMP EvaluateNativeActorOriginVelocity_005ad1de
    EvaluateNativeActorOriginVelocity_005ad1bc:
        MOV edx, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005ad1c0:
        MOV eax, dword ptr [edx + 0x74]
    EvaluateNativeActorOriginVelocity_005ad1c3:
        MOV ecx, dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005ad1c5:
        FLD dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005ad1c7:
        MOV dword ptr [esp], ecx
    EvaluateNativeActorOriginVelocity_005ad1ca:
        FLD dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005ad1cd:
        MOV edx, dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005ad1d0:
        MOV dword ptr [esp + 4], edx
    EvaluateNativeActorOriginVelocity_005ad1d4:
        MOV edx, dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005ad1d7:
        FLD dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005ad1da:
        MOV dword ptr [esp + 8], edx
    EvaluateNativeActorOriginVelocity_005ad1de:
        FLD dword ptr [esp + 0x54]
    EvaluateNativeActorOriginVelocity_005ad1e2:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad1e4:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005ad1e6:
        FMULP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad1e8:
        FLD dword ptr [esp + 0x58]
    EvaluateNativeActorOriginVelocity_005ad1ec:
        FMUL st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad1ee:
        FMUL st(2), st(0)
    EvaluateNativeActorOriginVelocity_005ad1f0:
        FMULP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad1f2:
        FLD dword ptr [esp + 0x28]
    EvaluateNativeActorOriginVelocity_005ad1f6:
        FADDP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad1f8:
        FXCH st(2)
    EvaluateNativeActorOriginVelocity_005ad1fa:
        FSTP dword ptr [esp + 0x28]
    EvaluateNativeActorOriginVelocity_005ad1fe:
        FLD dword ptr [esp + 0x30]
    EvaluateNativeActorOriginVelocity_005ad202:
        FADDP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad204:
        FSTP dword ptr [esp + 0x30]
    EvaluateNativeActorOriginVelocity_005ad208:
        FLD dword ptr [esp + 0x2c]
    EvaluateNativeActorOriginVelocity_005ad20c:
        FADDP st(1), st(0)
    EvaluateNativeActorOriginVelocity_005ad20e:
        FSTP dword ptr [esp + 0x2c]
    EvaluateNativeActorOriginVelocity_005ad212:
        FLD dword ptr [esp + 0x38]
    EvaluateNativeActorOriginVelocity_005ad216:
        FADD dword ptr [esp + 0x58]
    EvaluateNativeActorOriginVelocity_005ad21a:
        FSTP dword ptr [esp + 0x38]
    EvaluateNativeActorOriginVelocity_005ad21e:
        CMP edi, ebx
    EvaluateNativeActorOriginVelocity_005ad220:
        JL EvaluateNativeActorOriginVelocity_005acd5b
    EvaluateNativeActorOriginVelocity_005ad226:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005ad22c:
        FLD dword ptr [esp + 0x3c]
    EvaluateNativeActorOriginVelocity_005ad230:
        FCOMP st(1)
    EvaluateNativeActorOriginVelocity_005ad232:
        FNSTSW ax
    EvaluateNativeActorOriginVelocity_005ad234:
        SAHF
    EvaluateNativeActorOriginVelocity_005ad235:
        JBE EvaluateNativeActorOriginVelocity_005ad25a
    EvaluateNativeActorOriginVelocity_005ad237:
        FLD dword ptr [esp + 0x3c]
    EvaluateNativeActorOriginVelocity_005ad23b:
        FLD dword ptr [esp + 0x4c]
    EvaluateNativeActorOriginVelocity_005ad23f:
        FDIV st(0), st(1)
    EvaluateNativeActorOriginVelocity_005ad241:
        FLD dword ptr [esp + 0x48]
    EvaluateNativeActorOriginVelocity_005ad245:
        FDIV st(0), st(2)
    EvaluateNativeActorOriginVelocity_005ad247:
        FLD dword ptr [esp + 0x44]
    EvaluateNativeActorOriginVelocity_005ad24b:
        FDIVRP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad24d:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad24f:
        FSTP dword ptr [esi + 0x28]
    EvaluateNativeActorOriginVelocity_005ad252:
        FSTP dword ptr [esi + 0x2c]
    EvaluateNativeActorOriginVelocity_005ad255:
        FSTP dword ptr [esi + 0x30]
    EvaluateNativeActorOriginVelocity_005ad258:
        JMP EvaluateNativeActorOriginVelocity_005ad263
    EvaluateNativeActorOriginVelocity_005ad25a:
        FST dword ptr [esi + 0x28]
    EvaluateNativeActorOriginVelocity_005ad25d:
        FST dword ptr [esi + 0x2c]
    EvaluateNativeActorOriginVelocity_005ad260:
        FST dword ptr [esi + 0x30]
    EvaluateNativeActorOriginVelocity_005ad263:
        FLD dword ptr [esp + 0x38]
    EvaluateNativeActorOriginVelocity_005ad267:
        FCOMP st(1)
    EvaluateNativeActorOriginVelocity_005ad269:
        FNSTSW ax
    EvaluateNativeActorOriginVelocity_005ad26b:
        SAHF
    EvaluateNativeActorOriginVelocity_005ad26c:
        JBE EvaluateNativeActorOriginVelocity_005ad29d
    EvaluateNativeActorOriginVelocity_005ad26e:
        FSTP st(0)
    EvaluateNativeActorOriginVelocity_005ad270:
        FLD dword ptr [esp + 0x38]
    EvaluateNativeActorOriginVelocity_005ad274:
        FLD dword ptr [esp + 0x28]
    EvaluateNativeActorOriginVelocity_005ad278:
        FDIV st(0), st(1)
    EvaluateNativeActorOriginVelocity_005ad27a:
        FLD dword ptr [esp + 0x30]
    EvaluateNativeActorOriginVelocity_005ad27e:
        FDIV st(0), st(2)
    EvaluateNativeActorOriginVelocity_005ad280:
        FLD dword ptr [esp + 0x2c]
    EvaluateNativeActorOriginVelocity_005ad284:
        FDIVRP st(3), st(0)
    EvaluateNativeActorOriginVelocity_005ad286:
        FXCH st(1)
    EvaluateNativeActorOriginVelocity_005ad288:
        FSTP dword ptr [esi + 0x34]
    EvaluateNativeActorOriginVelocity_005ad28b:
        FSTP dword ptr [esi + 0x38]
    EvaluateNativeActorOriginVelocity_005ad28e:
        FSTP dword ptr [esi + 0x3c]
    EvaluateNativeActorOriginVelocity_005ad291:
        ADD esp, 0x74
    EvaluateNativeActorOriginVelocity_005ad294:
        POP ebx
    EvaluateNativeActorOriginVelocity_005ad295:
        POP esi
    EvaluateNativeActorOriginVelocity_005ad296:
        POP edi
    EvaluateNativeActorOriginVelocity_005ad297:
        MOV esp, ebp
    EvaluateNativeActorOriginVelocity_005ad299:
        POP ebp
    EvaluateNativeActorOriginVelocity_005ad29a:
        RET 0xc
    EvaluateNativeActorOriginVelocity_005ad29d:
        FST dword ptr [esi + 0x34]
    EvaluateNativeActorOriginVelocity_005ad2a0:
        FST dword ptr [esi + 0x38]
    EvaluateNativeActorOriginVelocity_005ad2a3:
        FSTP dword ptr [esi + 0x3c]
    EvaluateNativeActorOriginVelocity_005ad2a6:
        ADD esp, 0x74
    EvaluateNativeActorOriginVelocity_005ad2a9:
        POP ebx
    EvaluateNativeActorOriginVelocity_005ad2aa:
        POP esi
    EvaluateNativeActorOriginVelocity_005ad2ab:
        POP edi
    EvaluateNativeActorOriginVelocity_005ad2ac:
        MOV esp, ebp
    EvaluateNativeActorOriginVelocity_005ad2ae:
        POP ebp
    EvaluateNativeActorOriginVelocity_005ad2af:
        RET 0xc
    EvaluateNativeActorOriginVelocity_005ad2b2:
        MOV edi, dword ptr [esp + 0x68]
    EvaluateNativeActorOriginVelocity_005ad2b6:
        MOV ebx, dword ptr [esp + 0x6c]
    EvaluateNativeActorOriginVelocity_005ad2ba:
        MOV esi, dword ptr [esp + 0x70]
    EvaluateNativeActorOriginVelocity_005ad2be:
        LEA edx, [eax + eax]
    EvaluateNativeActorOriginVelocity_005ad2c1:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005ad2c3:
        SUB edx, eax
    EvaluateNativeActorOriginVelocity_005ad2c5:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005ad2c7:
        MOV ecx, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005ad2cb:
        MOV eax, dword ptr [ecx + 0x68]
    EvaluateNativeActorOriginVelocity_005ad2ce:
        FLD dword ptr [eax + edx*8]
    EvaluateNativeActorOriginVelocity_005ad2d1:
        MOV ecx, dword ptr [eax + edx*8]
    EvaluateNativeActorOriginVelocity_005ad2d4:
        MOV dword ptr [esp + 0xc], ecx
    EvaluateNativeActorOriginVelocity_005ad2d8:
        MOV ecx, dword ptr [eax + edx*8 + 4]
    EvaluateNativeActorOriginVelocity_005ad2dc:
        FLD dword ptr [eax + edx*8 + 4]
    EvaluateNativeActorOriginVelocity_005ad2e0:
        MOV dword ptr [esp + 0x10], ecx
    EvaluateNativeActorOriginVelocity_005ad2e4:
        FLD dword ptr [eax + edx*8 + 8]
    EvaluateNativeActorOriginVelocity_005ad2e8:
        MOV edx, dword ptr [eax + edx*8 + 8]
    EvaluateNativeActorOriginVelocity_005ad2ec:
        MOV dword ptr [esp + 0x14], edx
    EvaluateNativeActorOriginVelocity_005ad2f0:
        JMP EvaluateNativeActorOriginVelocity_005acf9b
    EvaluateNativeActorOriginVelocity_005ad2f5:
        MOV eax, dword ptr [edx + 0x68]
    EvaluateNativeActorOriginVelocity_005ad2f8:
        MOV ecx, dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005ad2fa:
        FLD dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005ad2fc:
        MOV dword ptr [esp + 0xc], ecx
    EvaluateNativeActorOriginVelocity_005ad300:
        FLD dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005ad303:
        MOV edx, dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005ad306:
        MOV dword ptr [esp + 0x10], edx
    EvaluateNativeActorOriginVelocity_005ad30a:
        MOV edx, dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005ad30d:
        FLD dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005ad310:
        MOV dword ptr [esp + 0x14], edx
    EvaluateNativeActorOriginVelocity_005ad314:
        JMP EvaluateNativeActorOriginVelocity_005acf9b
    EvaluateNativeActorOriginVelocity_005ad319:
        MOV edi, dword ptr [esp + 0x68]
    EvaluateNativeActorOriginVelocity_005ad31d:
        MOV ebx, dword ptr [esp + 0x6c]
    EvaluateNativeActorOriginVelocity_005ad321:
        MOV esi, dword ptr [esp + 0x70]
    EvaluateNativeActorOriginVelocity_005ad325:
        LEA edx, [eax + eax]
    EvaluateNativeActorOriginVelocity_005ad328:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005ad32a:
        SUB edx, eax
    EvaluateNativeActorOriginVelocity_005ad32c:
        ADD edx, edx
    EvaluateNativeActorOriginVelocity_005ad32e:
        MOV ecx, dword ptr [esp + 0x64]
    EvaluateNativeActorOriginVelocity_005ad332:
        MOV eax, dword ptr [ecx + 0x74]
    EvaluateNativeActorOriginVelocity_005ad335:
        FLD dword ptr [eax + edx*8]
    EvaluateNativeActorOriginVelocity_005ad338:
        MOV ecx, dword ptr [eax + edx*8]
    EvaluateNativeActorOriginVelocity_005ad33b:
        MOV dword ptr [esp], ecx
    EvaluateNativeActorOriginVelocity_005ad33e:
        MOV ecx, dword ptr [eax + edx*8 + 4]
    EvaluateNativeActorOriginVelocity_005ad342:
        FLD dword ptr [eax + edx*8 + 4]
    EvaluateNativeActorOriginVelocity_005ad346:
        MOV dword ptr [esp + 4], ecx
    EvaluateNativeActorOriginVelocity_005ad34a:
        FLD dword ptr [eax + edx*8 + 8]
    EvaluateNativeActorOriginVelocity_005ad34e:
        MOV edx, dword ptr [eax + edx*8 + 8]
    EvaluateNativeActorOriginVelocity_005ad352:
        MOV dword ptr [esp + 8], edx
    EvaluateNativeActorOriginVelocity_005ad356:
        JMP EvaluateNativeActorOriginVelocity_005ad1de
    EvaluateNativeActorOriginVelocity_005ad35b:
        MOV eax, dword ptr [edx + 0x74]
    EvaluateNativeActorOriginVelocity_005ad35e:
        MOV ecx, dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005ad360:
        FLD dword ptr [eax]
    EvaluateNativeActorOriginVelocity_005ad362:
        MOV dword ptr [esp], ecx
    EvaluateNativeActorOriginVelocity_005ad365:
        FLD dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005ad368:
        MOV edx, dword ptr [eax + 4]
    EvaluateNativeActorOriginVelocity_005ad36b:
        MOV dword ptr [esp + 4], edx
    EvaluateNativeActorOriginVelocity_005ad36f:
        MOV edx, dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005ad372:
        FLD dword ptr [eax + 8]
    EvaluateNativeActorOriginVelocity_005ad375:
        MOV dword ptr [esp + 8], edx
    EvaluateNativeActorOriginVelocity_005ad379:
        JMP EvaluateNativeActorOriginVelocity_005ad1de
    EvaluateNativeActorOriginVelocity_005ad37e:
        FLD dword ptr [actorBlendLiteral_009016e4]
    EvaluateNativeActorOriginVelocity_005ad384:
        JMP EvaluateNativeActorOriginVelocity_005ad25a
    }
}
// END BLEND KERNELS
}
