#include "GamePlayerActors.h"
#include "GameVehicleSceneServices.h"
#include "PlayerTab.h"
#include "car/VehicleDriver.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameActorEngine.h"
#include <cstring>
#include <stdexcept>

namespace {
using lrc::game::GameFoundationBridge;
lrc::game::GamePlayerActorServices* activeActors = nullptr;
std::uint32_t* actorAnimationRandomWord = nullptr; //borrowed canonical0092d8f4, installed on Activate

void assignString(NativeScoreString& target, const char* text) {
    // Inline native String assignment. In these bodies a null source differs
    // from a never-assigned local String, and blockSize runs on realloc(NULL).
    std::int32_t needed = 1;
    if (text) needed = static_cast<std::int32_t>(std::strlen(text)) + 1;
    char* destination;
    if (needed <= target.capacity) {
        target.count = needed;
        destination = target.characters;
    } else {
        auto* allocator = target.allocator;
        destination = static_cast<char*>(allocator->methods->reallocate(allocator, target.characters, needed));
        const auto capacity = allocator->methods->blockSize(allocator, destination);
        if (!destination) return;
        target.count = needed;
        target.capacity = static_cast<std::int32_t>(capacity);
        target.characters = destination;
    }
    if (text) std::memcpy(destination, text, needed);
    else *destination = 0;
}
struct ActorResourceName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit ActorResourceName(const char* text) {
        //004f57cc/59f8 skip assignment entirely for null, leaving count0.
        if (text) assignString(value, text);
    }
    ~ActorResourceName() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
};
void initializeEmptyString(NativeScoreString& value) {
    value = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!value.allocator) value.allocator = lrc_score_host::requiredStringAllocator();
}

void initializeAnimationSet(NativeActorAnimationSet& value) {
    initializeEmptyString(value.name);
    value.sequence = nullptr;
    value.choices.initialize(GameFoundationBridge::Required().RequiredScoreAllocator()); //007a7e44
    value.current = value.transition = nullptr;
    value.selected = -1;
    value.repeats = 0;
    value.randomize = 1; // remaining3 bytes are not initialized by native ctor
}
void destroyAnimationSet(NativeActorAnimationSet& value) {
    if (value.choices.entries)
        value.choices.allocator->methods->release(value.choices.allocator, value.choices.entries);
    if (value.name.characters)
        value.name.allocator->methods->release(value.name.allocator, value.name.characters);
}
void resizeAnimationSets(NativeGameActorStorage& actor, std::int32_t needed) {
    auto& table = actor.sets;
    if (table.capacity < needed) {
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeActorAnimationSet*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(needed) * 0x38u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) return; // caller continues loading old storage, as004254e4 does
        table.capacity = static_cast<std::int32_t>(bytes / 0x38u);
        table.entries = replacement;
    }
    const auto oldCount = table.count;
    if (oldCount < needed) {
        for (std::int32_t at = oldCount; at < needed; ++at)
            initializeAnimationSet(table.entries[at]);
    } else {
        for (std::int32_t at = needed; at < table.count; ++at)
            destroyAnimationSet(table.entries[at]);
    }
    table.count = needed;
}
void appendAnimationChoice(NativeActorAnimationSet& value, NativeActorAnimationChoice choice) {
    auto& table = value.choices;
    const auto count = table.count;
    if (table.capacity < count + 1) {
        const auto requested = ((count + 8) / 8) * 8;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeActorAnimationChoice*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(requested) * 0x0cu));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, 1, 0x0c, &choice, 8);
            return;
        }
        table.capacity = static_cast<std::int32_t>(bytes / 0x0cu);
        table.entries = replacement;
    }
    table.entries[table.count] = choice;
    ++table.count; // fresh count after allocator callbacks
}
const double actorProbabilityZero = 0.0; //008f9880, actual 8 zero bytes
const float actorProbabilityScale = 1.0f / 32768.0f; //008f98a4, raw38000000
void normalizeAnimationChoices(NativeActorAnimationSet* value) {
    //00426060..004263bf. Both sum and cumulative sum stay on the x87 stack;
    //individual normalized probabilities round only at their native FSTP.
    __asm {
        mov ebx, value
        fld qword ptr [actorProbabilityZero]
        fld qword ptr [actorProbabilityZero]
        mov esi, [ebx + 0x18]
        test esi, esi
        jle emptyChoices
        mov ecx, [ebx + 0x1c]
        xor eax, eax
        xor edi, edi
    sumChoices:
        fadd dword ptr [ecx + edi + 4]
        add edi, 0x0c
        inc eax
        cmp eax, esi
        jl sumChoices
        fcom st(1)
        fnstsw ax
        sahf
        jbe emptyChoices
        xor eax, eax
        xor edi, edi
    divideChoices:
        mov ecx, [ebx + 0x1c]
        fld dword ptr [ecx + edi + 4]
        fdiv st(0), st(1)
        fstp dword ptr [ecx + edi + 4]
        add edi, 0x0c
        inc eax
        mov esi, [ebx + 0x18]
        cmp eax, esi
        jl divideChoices
        fstp st(0)
        xor eax, eax
        xor edi, edi
        test esi, esi
        jle accumulatedChoices
    accumulateChoices:
        mov ecx, [ebx + 0x1c]
        fadd dword ptr [ecx + edi + 4]
        fst dword ptr [ecx + edi + 4]
        add edi, 0x0c
        inc eax
        mov esi, [ebx + 0x18]
        cmp eax, esi
        jl accumulateChoices
    accumulatedChoices:
        fstp st(0)
        mov ecx, [ebx + 0x1c]
        imul esi, 0x0c
        mov dword ptr [ecx + esi - 8], 0x3f800000
        jmp choicesDone
    emptyChoices:
        fstp st(0)
        fstp st(0)
    choicesDone:
    }
}
struct ActorRandomChoice { NativeActorAnimationNode* node; std::int32_t index; };
ActorRandomChoice randomAnimationChoice(NativeActorAnimationSet* value, std::uint32_t* randomState) {
    const auto count = value->choices.count;
    auto* entries = value->choices.entries;
    const auto repeats = value->repeats;
    auto* previous = value->current;
    NativeActorAnimationNode* chosen = nullptr;
    std::int32_t selected = -1;
    std::int32_t randomWord;
    //00425b8b..00425c82. The scale remains live between rejected draws. The
    //FCOM/JC comparison also accepts unordered weights, as native x87 does.
    __asm {
        mov edi, randomState
        mov ecx, [edi]
        fld dword ptr [actorProbabilityScale]
    drawAnimation:
        imul ecx, ecx, 0x41c64e6d
        add ecx, 0x3039
        mov edi, randomState
        mov [edi], ecx
        mov eax, ecx
        shr eax, 0x10
        and eax, 0x7fff
        mov randomWord, eax
        fild randomWord
        fmul st(0), st(1)
        mov edx, entries
        xor esi, esi
        xor edi, edi
        mov chosen, 0
        mov selected, -1
        cmp count, 0
        jle randomFallback
    scanAnimation:
        fcom dword ptr [edx + edi + 4]
        fnstsw ax
        sahf
        jc acceptAnimation
        inc esi
        add edi, 0x0c
        cmp esi, count
        jl scanAnimation
        jmp randomFallback
    acceptAnimation:
        mov eax, [edx + edi]
        mov chosen, eax
        mov selected, esi
        test eax, eax
        jz randomFallback
        fstp st(0)
        jmp testAnimationRepeat
    randomFallback:
        fstp st(0)
        mov esi, count
        dec esi
        mov selected, esi
        imul edi, esi, 0x0c
        mov eax, [edx + edi]
        mov chosen, eax
    testAnimationRepeat:
        mov eax, repeats
        cmp eax, [edx + edi + 8]
        jl randomAccepted
        mov eax, previous
        cmp eax, chosen
        je drawAnimation
    randomAccepted:
        fstp st(0)
    }
    return {chosen, selected};
}
NativeActorAnimationNode* graphAnimationNode(NativeActorAnimationGraph& graph, const char* name) {
    const auto at = lrc::game::FindNativeGameName(graph.animationNames, name);
    return at == -1 ? nullptr : graph.animationNodes.entries[at];
}
const char* graphAnimationName(NativeActorAnimationGraph& graph, std::int32_t at) {
    if (at < 0 || at >= graph.animationNames.count) return nullptr;
    const auto* names = reinterpret_cast<const char* const*>(static_cast<std::uintptr_t>(graph.animationNames.names));
    return names[at];
}
bool showBlock(const lrc::foundation::DataBlock& block) {
    const auto* name = block.BlockName();
    return name && std::strcmp(name, "show") == 0;
}

NativeGameActorStorage* actorStorage(NativeGamePlayerActor* actor) {
    return reinterpret_cast<NativeGameActorStorage*>(actor); // actual derived native prefix
}
// BEGIN LRC CHARACTER SOURCE KERNELS
const std::uint32_t actorLrcLiteral_008f9888 = 0x38000000u;
std::int32_t __fastcall actorFifoCountSlot(NativeActorAnimationNode*, void*, NativeActorAnimationState*);
void __fastcall actorEnqueueAnimationSlot(NativeActorAnimationNode* node, void*, NativeActorAnimationState* state,
    NativeActorAnimationNode* animation, float overlap, float remaining, std::uint8_t enqueue) { //005a5c04 RET14
    lrc::game::EnqueueActorAnimation(node, state, animation, overlap, remaining, enqueue);
}
__declspec(naked) NativeActorBoundsResult* __fastcall actorBoundsSlot(NativeGamePlayerActor*, void*, NativeActorBoundsResult*) { //00424ee0
    __asm {
    actorBoundsSlot_00424ee0:
        PUSH ebx
    actorBoundsSlot_00424ee1:
        MOV ebx, dword ptr [esp + 8]
    actorBoundsSlot_00424ee5:
        MOV ecx, dword ptr [ecx + 8]
    actorBoundsSlot_00424ee8:
        MOV eax, dword ptr [ecx]
    actorBoundsSlot_00424eea:
        PUSH ebx
    actorBoundsSlot_00424eeb:
        CALL dword ptr [eax]
    actorBoundsSlot_00424eed:
        MOV eax, ebx
    actorBoundsSlot_00424eef:
        POP ebx
    actorBoundsSlot_00424ef0:
        RET 4
    }
}
__declspec(naked) std::uint32_t __fastcall actorCullingStatusSlot(NativeGamePlayerActor*, void*) { //00424fe0
    __asm {
    actorCullingStatusSlot_00424fe0:
        MOV ecx, dword ptr [ecx + 8]
    actorCullingStatusSlot_00424fe3:
        MOV eax, dword ptr [ecx]
    actorCullingStatusSlot_00424fe5:
        CALL dword ptr [eax + 4]
    actorCullingStatusSlot_00424fe8:
        RET
    }
}
__declspec(naked) void __fastcall actorGetPresentationSlot(NativeGamePlayerActor*, void*, NativeActorPresentationData*) { //00424fd0
    __asm {
    actorGetPresentationSlot_00424fd0:
        MOV ecx, dword ptr [ecx + 8]
    actorGetPresentationSlot_00424fd3:
        MOV eax, dword ptr [ecx]
    actorGetPresentationSlot_00424fd5:
        PUSH dword ptr [esp + 4]
    actorGetPresentationSlot_00424fd9:
        CALL dword ptr [eax + 8]
    actorGetPresentationSlot_00424fdc:
        RET 4
    }
}
__declspec(naked) void __fastcall actorSubmitSlot(NativeGamePlayerActor*, void*, std::uint32_t) { //00425478
    __asm {
    actorSubmitSlot_00425478:
        MOV ecx, dword ptr [ecx + 8]
    actorSubmitSlot_0042547b:
        MOV eax, dword ptr [ecx]
    actorSubmitSlot_0042547d:
        PUSH dword ptr [esp + 4]
    actorSubmitSlot_00425481:
        CALL dword ptr [eax + 0xc]
    actorSubmitSlot_00425484:
        RET 4
    }
}
__declspec(naked) std::uint32_t __fastcall actorHasReferencesSlot(NativeGamePlayerActor*, void*) { //00424e30
    __asm {
    actorHasReferencesSlot_00424e30:
        CMP dword ptr [ecx + 4], 0
    actorHasReferencesSlot_00424e34:
        MOV eax, 0
    actorHasReferencesSlot_00424e39:
        SETNE al
    actorHasReferencesSlot_00424e3c:
        RET
    }
}
__declspec(naked) std::int32_t __fastcall actorSetReferencesSlot(NativeGamePlayerActor*, void*, std::int32_t) { //00772858
    __asm {
    actorSetReferencesSlot_00772858:
        MOV eax, dword ptr [esp + 4]
    actorSetReferencesSlot_0077285c:
        MOV dword ptr [ecx + 4], eax
    actorSetReferencesSlot_0077285f:
        RET 4
    }
}
__declspec(naked) void __fastcall actorReleaseSlot(NativeGamePlayerActor*, void*) { //00424e40
    __asm {
    actorReleaseSlot_00424e40:
        TEST ecx, ecx
    actorReleaseSlot_00424e42:
        JE actorReleaseSlot_00424e4e
    actorReleaseSlot_00424e44:
        MOV eax, dword ptr [ecx]
    actorReleaseSlot_00424e46:
        PUSH 1
    actorReleaseSlot_00424e48:
        CALL dword ptr [eax + 0xb4]
    actorReleaseSlot_00424e4e:
        RET
    }
}
__declspec(naked) void __fastcall actorBasisSlot(NativeGamePlayerActor*, void*, const NativeScoreVector*, const NativeScoreVector*, const NativeScoreVector*) { //00424e70
    __asm {
    actorBasisSlot_00424e70:
        MOV ecx, dword ptr [ecx + 8]
    actorBasisSlot_00424e73:
        MOV eax, dword ptr [ecx]
    actorBasisSlot_00424e75:
        PUSH dword ptr [esp + 0xc]
    actorBasisSlot_00424e79:
        PUSH dword ptr [esp + 0xc]
    actorBasisSlot_00424e7d:
        PUSH dword ptr [esp + 0xc]
    actorBasisSlot_00424e81:
        CALL dword ptr [eax + 0x1c]
    actorBasisSlot_00424e84:
        RET 0xc
    }
}
__declspec(naked) void __fastcall actorTransformSlot(NativeGamePlayerActor*, void*, const NativeScoreTransform*) { //00424e60
    __asm {
    actorTransformSlot_00424e60:
        MOV ecx, dword ptr [ecx + 8]
    actorTransformSlot_00424e63:
        MOV eax, dword ptr [ecx]
    actorTransformSlot_00424e65:
        PUSH dword ptr [esp + 4]
    actorTransformSlot_00424e69:
        CALL dword ptr [eax + 0x20]
    actorTransformSlot_00424e6c:
        RET 4
    }
}
__declspec(naked) void __fastcall actorPositionSlot(NativeGamePlayerActor*, void*, const NativeScoreVector*) { //00424e88
    __asm {
    actorPositionSlot_00424e88:
        MOV ecx, dword ptr [ecx + 8]
    actorPositionSlot_00424e8b:
        MOV eax, dword ptr [ecx]
    actorPositionSlot_00424e8d:
        PUSH dword ptr [esp + 4]
    actorPositionSlot_00424e91:
        CALL dword ptr [eax + 0x24]
    actorPositionSlot_00424e94:
        RET 4
    }
}
__declspec(naked) void __fastcall actorAnglesSlot(NativeGamePlayerActor*, void*, float, float, float) { //00424e98
    __asm {
    actorAnglesSlot_00424e98:
        MOV ecx, dword ptr [ecx + 8]
    actorAnglesSlot_00424e9b:
        MOV eax, dword ptr [ecx]
    actorAnglesSlot_00424e9d:
        PUSH dword ptr [esp + 0xc]
    actorAnglesSlot_00424ea1:
        PUSH dword ptr [esp + 0xc]
    actorAnglesSlot_00424ea5:
        PUSH dword ptr [esp + 0xc]
    actorAnglesSlot_00424ea9:
        CALL dword ptr [eax + 0x28]
    actorAnglesSlot_00424eac:
        RET 0xc
    }
}
__declspec(naked) void __fastcall actorGetTransformSlot(NativeGamePlayerActor*, void*, NativeScoreTransform*) { //00424e50
    __asm {
    actorGetTransformSlot_00424e50:
        MOV ecx, dword ptr [ecx + 8]
    actorGetTransformSlot_00424e53:
        MOV eax, dword ptr [ecx]
    actorGetTransformSlot_00424e55:
        PUSH dword ptr [esp + 4]
    actorGetTransformSlot_00424e59:
        CALL dword ptr [eax + 0x2c]
    actorGetTransformSlot_00424e5c:
        RET 4
    }
}
__declspec(naked) NativeScoreVector* __fastcall actorEvaluatePositionSlot(NativeGamePlayerActor*, void*, NativeScoreVector*, std::uint8_t) { //00424eb0
    __asm {
    actorEvaluatePositionSlot_00424eb0:
        PUSH ebx
    actorEvaluatePositionSlot_00424eb1:
        MOV ebx, dword ptr [esp + 8]
    actorEvaluatePositionSlot_00424eb5:
        MOVZX eax, byte ptr [esp + 0xc]
    actorEvaluatePositionSlot_00424eba:
        MOV ecx, dword ptr [ecx + 8]
    actorEvaluatePositionSlot_00424ebd:
        MOV edx, dword ptr [ecx]
    actorEvaluatePositionSlot_00424ebf:
        PUSH eax
    actorEvaluatePositionSlot_00424ec0:
        PUSH ebx
    actorEvaluatePositionSlot_00424ec1:
        CALL dword ptr [edx + 0x30]
    actorEvaluatePositionSlot_00424ec4:
        MOV eax, ebx
    actorEvaluatePositionSlot_00424ec6:
        POP ebx
    actorEvaluatePositionSlot_00424ec7:
        RET 8
    }
}
__declspec(naked) void __fastcall actorGetPositionSlot(NativeGamePlayerActor*, void*, NativeScoreVector*) { //00424ecc
    __asm {
    actorGetPositionSlot_00424ecc:
        PUSH ebx
    actorGetPositionSlot_00424ecd:
        MOV ebx, dword ptr [esp + 8]
    actorGetPositionSlot_00424ed1:
        MOV ecx, dword ptr [ecx + 8]
    actorGetPositionSlot_00424ed4:
        MOV eax, dword ptr [ecx]
    actorGetPositionSlot_00424ed6:
        PUSH ebx
    actorGetPositionSlot_00424ed7:
        CALL dword ptr [eax + 0x34]
    actorGetPositionSlot_00424eda:
        MOV eax, ebx
    actorGetPositionSlot_00424edc:
        POP ebx
    actorGetPositionSlot_00424edd:
        RET 4
    }
}
__declspec(naked) void __fastcall actorVisibleSlot(NativeGamePlayerActor*, void*, std::uint8_t) { //00424fac
    __asm {
    actorVisibleSlot_00424fac:
        MOVZX eax, byte ptr [esp + 4]
    actorVisibleSlot_00424fb1:
        MOV ecx, dword ptr [ecx + 8]
    actorVisibleSlot_00424fb4:
        MOV edx, dword ptr [ecx]
    actorVisibleSlot_00424fb6:
        PUSH eax
    actorVisibleSlot_00424fb7:
        CALL dword ptr [edx + 0x38]
    actorVisibleSlot_00424fba:
        RET 4
    }
}
__declspec(naked) void __fastcall actorPresentationSlot(NativeGamePlayerActor*, void*, const NativeActorPresentationData*) { //00424fc0
    __asm {
    actorPresentationSlot_00424fc0:
        MOV ecx, dword ptr [ecx + 8]
    actorPresentationSlot_00424fc3:
        MOV eax, dword ptr [ecx]
    actorPresentationSlot_00424fc5:
        PUSH dword ptr [esp + 4]
    actorPresentationSlot_00424fc9:
        CALL dword ptr [eax + 0x3c]
    actorPresentationSlot_00424fcc:
        RET 4
    }
}
__declspec(naked) NativeActorGeometryNode* __fastcall actorFindGeometryNodeSlot(NativeGamePlayerActor*, void*, const char*, std::uint8_t) { //00424fec
    __asm {
    actorFindGeometryNodeSlot_00424fec:
        MOVZX eax, byte ptr [esp + 8]
    actorFindGeometryNodeSlot_00424ff1:
        MOV ecx, dword ptr [ecx + 8]
    actorFindGeometryNodeSlot_00424ff4:
        MOV edx, dword ptr [ecx]
    actorFindGeometryNodeSlot_00424ff6:
        PUSH eax
    actorFindGeometryNodeSlot_00424ff7:
        PUSH dword ptr [esp + 8]
    actorFindGeometryNodeSlot_00424ffb:
        CALL dword ptr [edx + 0x44]
    actorFindGeometryNodeSlot_00424ffe:
        RET 8
    }
}
__declspec(naked) NativeActorGeometryTree* __fastcall actorTreeSlot(NativeGamePlayerActor*, void*) { //00424ef4
    __asm {
    actorTreeSlot_00424ef4:
        MOV ecx, dword ptr [ecx + 8]
    actorTreeSlot_00424ef7:
        MOV eax, dword ptr [ecx]
    actorTreeSlot_00424ef9:
        CALL dword ptr [eax + 0x48]
    actorTreeSlot_00424efc:
        RET
    }
}
__declspec(naked) NativeActorAnimationGraph* __fastcall actorGraphSlot(NativeGamePlayerActor*, void*) { //00425004
    __asm {
    actorGraphSlot_00425004:
        MOV ecx, dword ptr [ecx + 8]
    actorGraphSlot_00425007:
        MOV eax, dword ptr [ecx]
    actorGraphSlot_00425009:
        CALL dword ptr [eax + 0x4c]
    actorGraphSlot_0042500c:
        RET
    }
}
__declspec(naked) NativeActorAnimationState* __fastcall actorStateSlot(NativeGamePlayerActor*, void*) { //00425010
    __asm {
    actorStateSlot_00425010:
        MOV ecx, dword ptr [ecx + 8]
    actorStateSlot_00425013:
        MOV eax, dword ptr [ecx]
    actorStateSlot_00425015:
        CALL dword ptr [eax + 0x50]
    actorStateSlot_00425018:
        RET
    }
}
__declspec(naked) NativeActorAnimationDirector* __fastcall actorDirectorSlot(NativeGamePlayerActor*, void*) { //004254a8
    __asm {
    actorDirectorSlot_004254a8:
        MOV ecx, dword ptr [ecx + 8]
    actorDirectorSlot_004254ab:
        MOV eax, dword ptr [ecx]
    actorDirectorSlot_004254ad:
        CALL dword ptr [eax + 0x54]
    actorDirectorSlot_004254b0:
        RET
    }
}
__declspec(naked) void __fastcall actorAdvanceSlot(NativeGamePlayerActor*, void*, float) { //0042501c
    __asm {
    actorAdvanceSlot_0042501c:
        PUSH edi
    actorAdvanceSlot_0042501d:
        PUSH ebp
    actorAdvanceSlot_0042501e:
        SUB esp, 0x24
    actorAdvanceSlot_00425021:
        MOV ebp, ecx
    actorAdvanceSlot_00425023:
        MOV ecx, dword ptr [ebp + 8]
    actorAdvanceSlot_00425026:
        MOV eax, dword ptr [ecx]
    actorAdvanceSlot_00425028:
        PUSH dword ptr [esp + 0x30]
    actorAdvanceSlot_0042502c:
        CALL dword ptr [eax + 0x58]
    actorAdvanceSlot_0042502f:
        CMP dword ptr [ebp + 0x3c], 0
    actorAdvanceSlot_00425033:
        JG actorAdvanceSlot_0042503d
    actorAdvanceSlot_00425035:
        ADD esp, 0x24
    actorAdvanceSlot_00425038:
        POP ebp
    actorAdvanceSlot_00425039:
        POP edi
    actorAdvanceSlot_0042503a:
        RET 4
    actorAdvanceSlot_0042503d:
        MOV eax, dword ptr [ebp + 0x48]
    actorAdvanceSlot_00425040:
        MOV ecx, dword ptr [eax + 0x10]
    actorAdvanceSlot_00425043:
        PUSH dword ptr [ebp + 0x34]
    actorAdvanceSlot_00425046:
        CALL actorFifoCountSlot
    actorAdvanceSlot_0042504b:
        CMP eax, 2
    actorAdvanceSlot_0042504e:
        JGE actorAdvanceSlot_004251e6
    actorAdvanceSlot_00425054:
        MOV eax, dword ptr [ebp + 0x48]
    actorAdvanceSlot_00425057:
        MOV ebp, dword ptr [ebp + 0x34]
    actorAdvanceSlot_0042505a:
        MOV dword ptr [esp + 0xc], eax
    actorAdvanceSlot_0042505e:
        MOV dword ptr [esp + 8], ebp
    actorAdvanceSlot_00425062:
        MOV ebp, dword ptr [eax + 0x18]
    actorAdvanceSlot_00425065:
        TEST ebp, ebp
    actorAdvanceSlot_00425067:
        JE actorAdvanceSlot_004251e6
    actorAdvanceSlot_0042506d:
        CMP ebp, 1
    actorAdvanceSlot_00425070:
        JE actorAdvanceSlot_00425232
    actorAdvanceSlot_00425076:
        MOVZX edx, byte ptr [eax + 0x34]
    actorAdvanceSlot_0042507a:
        TEST edx, edx
    actorAdvanceSlot_0042507c:
        JNE actorAdvanceSlot_004250fb
    actorAdvanceSlot_0042507e:
        MOV eax, dword ptr [eax + 0x2c]
    actorAdvanceSlot_00425081:
        INC eax
    actorAdvanceSlot_00425082:
        TEST eax, eax
    actorAdvanceSlot_00425084:
        JL actorAdvanceSlot_00425092
    actorAdvanceSlot_00425086:
        MOV edx, dword ptr [esp + 0xc]
    actorAdvanceSlot_0042508a:
        CMP eax, dword ptr [edx + 0x18]
    actorAdvanceSlot_0042508d:
        MOV dword ptr [edx + 0x2c], eax
    actorAdvanceSlot_00425090:
        JL actorAdvanceSlot_0042509d
    actorAdvanceSlot_00425092:
        MOV eax, dword ptr [esp + 0xc]
    actorAdvanceSlot_00425096:
        MOV dword ptr [eax + 0x2c], 0
    actorAdvanceSlot_0042509d:
        MOV ecx, dword ptr [esp + 0xc]
    actorAdvanceSlot_004250a1:
        MOV ebp, dword ptr [ecx + 0x2c]
    actorAdvanceSlot_004250a4:
        ADD ebp, ebp
    actorAdvanceSlot_004250a6:
        ADD ebp, ebp
    actorAdvanceSlot_004250a8:
        LEA eax, [ebp + ebp]
    actorAdvanceSlot_004250ac:
        ADD eax, ebp
    actorAdvanceSlot_004250ae:
        MOV edx, dword ptr [ecx + 0x1c]
    actorAdvanceSlot_004250b1:
        MOV ebp, dword ptr [eax + edx]
    actorAdvanceSlot_004250b4:
        MOV eax, dword ptr [ecx + 0x28]
    actorAdvanceSlot_004250b7:
        TEST eax, eax
    actorAdvanceSlot_004250b9:
        JE actorAdvanceSlot_004250d4
    actorAdvanceSlot_004250bb:
        PUSH 1
    actorAdvanceSlot_004250bd:
        PUSH 0
    actorAdvanceSlot_004250bf:
        PUSH 0x3cf5c28f
    actorAdvanceSlot_004250c4:
        PUSH eax
    actorAdvanceSlot_004250c5:
        MOV eax, dword ptr [esp + 0x18]
    actorAdvanceSlot_004250c9:
        PUSH eax
    actorAdvanceSlot_004250ca:
        MOV edx, ecx
    actorAdvanceSlot_004250cc:
        MOV ecx, dword ptr [edx + 0x10]
    actorAdvanceSlot_004250cf:
        CALL actorEnqueueAnimationSlot
    actorAdvanceSlot_004250d4:
        PUSH 1
    actorAdvanceSlot_004250d6:
        PUSH 0
    actorAdvanceSlot_004250d8:
        PUSH 0x3cf5c28f
    actorAdvanceSlot_004250dd:
        PUSH ebp
    actorAdvanceSlot_004250de:
        MOV eax, dword ptr [esp + 0x18]
    actorAdvanceSlot_004250e2:
        PUSH eax
    actorAdvanceSlot_004250e3:
        MOV edx, dword ptr [esp + 0x20]
    actorAdvanceSlot_004250e7:
        MOV ecx, dword ptr [edx + 0x10]
    actorAdvanceSlot_004250ea:
        CALL actorEnqueueAnimationSlot
    actorAdvanceSlot_004250ef:
        MOV eax, dword ptr [esp + 0xc]
    actorAdvanceSlot_004250f3:
        MOV dword ptr [eax + 0x24], ebp
    actorAdvanceSlot_004250f6:
        JMP actorAdvanceSlot_004251e6
    actorAdvanceSlot_004250fb:
        PUSH eax
        MOV eax, dword ptr [actorAnimationRandomWord]
        MOV edi, dword ptr [eax]
        POP eax
    actorAdvanceSlot_00425101:
        MOV edx, eax
    actorAdvanceSlot_00425103:
        MOV ecx, dword ptr [edx + 0x1c]
    actorAdvanceSlot_00425106:
        FLD dword ptr [actorLrcLiteral_008f9888]
    actorAdvanceSlot_0042510c:
        MOV eax, dword ptr [edx + 0x30]
    actorAdvanceSlot_0042510f:
        MOV edx, dword ptr [edx + 0x24]
    actorAdvanceSlot_00425112:
        MOV dword ptr [esp + 0x1c], edx
    actorAdvanceSlot_00425116:
        MOV dword ptr [esp + 0x20], eax
    actorAdvanceSlot_0042511a:
        MOV dword ptr [esp + 0x14], ebx
    actorAdvanceSlot_0042511e:
        MOV eax, edi
    actorAdvanceSlot_00425120:
        MOV dword ptr [esp + 0x18], esi
    actorAdvanceSlot_00425124:
        IMUL eax, eax, 0x41c64e6d
    actorAdvanceSlot_0042512a:
        ADD eax, 0x3039
    actorAdvanceSlot_0042512f:
        MOV edx, eax
    actorAdvanceSlot_00425131:
        PUSH edx
        MOV edx, dword ptr [actorAnimationRandomWord]
        MOV dword ptr [edx], eax
        POP edx
    actorAdvanceSlot_00425136:
        SHR edx, 0x10
    actorAdvanceSlot_00425139:
        AND edx, 0x7fff
    actorAdvanceSlot_0042513f:
        MOV dword ptr [esp], edx
    actorAdvanceSlot_00425142:
        XOR edi, edi
    actorAdvanceSlot_00425144:
        MOV edx, 0xffffffff
    actorAdvanceSlot_00425149:
        FILD dword ptr [esp]
    actorAdvanceSlot_0042514c:
        FMUL st(0), st(1)
    actorAdvanceSlot_0042514e:
        XOR esi, esi
    actorAdvanceSlot_00425150:
        TEST ebp, ebp
    actorAdvanceSlot_00425152:
        JLE actorAdvanceSlot_00425278
    actorAdvanceSlot_00425158:
        MOV dword ptr [esp + 0x10], eax
    actorAdvanceSlot_0042515c:
        LEA eax, [esi + esi]
    actorAdvanceSlot_0042515f:
        ADD eax, eax
    actorAdvanceSlot_00425161:
        LEA ebx, [eax + eax]
    actorAdvanceSlot_00425164:
        ADD ebx, eax
    actorAdvanceSlot_00425166:
        FCOM dword ptr [ebx + ecx + 4]
    actorAdvanceSlot_0042516a:
        FNSTSW ax
    actorAdvanceSlot_0042516c:
        SAHF
    actorAdvanceSlot_0042516d:
        JB actorAdvanceSlot_00425222
    actorAdvanceSlot_00425173:
        INC esi
    actorAdvanceSlot_00425174:
        CMP esi, ebp
    actorAdvanceSlot_00425176:
        JL actorAdvanceSlot_0042515c
    actorAdvanceSlot_00425178:
        FSTP st(0)
    actorAdvanceSlot_0042517a:
        MOV eax, dword ptr [esp + 0x10]
    actorAdvanceSlot_0042517e:
        TEST edi, edi
    actorAdvanceSlot_00425180:
        JE actorAdvanceSlot_0042520c
    actorAdvanceSlot_00425186:
        LEA esi, [edx + edx]
    actorAdvanceSlot_00425189:
        ADD esi, esi
    actorAdvanceSlot_0042518b:
        LEA ebx, [esi + esi]
    actorAdvanceSlot_0042518e:
        ADD ebx, esi
    actorAdvanceSlot_00425190:
        MOV esi, dword ptr [esp + 0x20]
    actorAdvanceSlot_00425194:
        CMP esi, dword ptr [ebx + ecx + 8]
    actorAdvanceSlot_00425198:
        JL actorAdvanceSlot_004251f8
    actorAdvanceSlot_0042519a:
        MOV ebx, dword ptr [esp + 0x1c]
    actorAdvanceSlot_0042519e:
        CMP ebx, edi
    actorAdvanceSlot_004251a0:
        JE actorAdvanceSlot_00425124
    actorAdvanceSlot_004251a2:
        FSTP st(0)
    actorAdvanceSlot_004251a4:
        MOV ebp, edx
    actorAdvanceSlot_004251a6:
        MOV edx, ebx
    actorAdvanceSlot_004251a8:
        MOV eax, esi
    actorAdvanceSlot_004251aa:
        MOV ebx, dword ptr [esp + 0x14]
    actorAdvanceSlot_004251ae:
        MOV esi, dword ptr [esp + 0x18]
    actorAdvanceSlot_004251b2:
        CMP edx, edi
    actorAdvanceSlot_004251b4:
        JE actorAdvanceSlot_004251ee
    actorAdvanceSlot_004251b6:
        MOV eax, dword ptr [esp + 0xc]
    actorAdvanceSlot_004251ba:
        MOV dword ptr [eax + 0x30], 0
    actorAdvanceSlot_004251c1:
        PUSH 1
    actorAdvanceSlot_004251c3:
        PUSH 0
    actorAdvanceSlot_004251c5:
        PUSH 0x3cf5c28f
    actorAdvanceSlot_004251ca:
        PUSH edi
    actorAdvanceSlot_004251cb:
        MOV eax, dword ptr [esp + 0x18]
    actorAdvanceSlot_004251cf:
        PUSH eax
    actorAdvanceSlot_004251d0:
        MOV eax, dword ptr [esp + 0x20]
    actorAdvanceSlot_004251d4:
        MOV ecx, dword ptr [eax + 0x10]
    actorAdvanceSlot_004251d7:
        CALL actorEnqueueAnimationSlot
    actorAdvanceSlot_004251dc:
        MOV eax, dword ptr [esp + 0xc]
    actorAdvanceSlot_004251e0:
        MOV dword ptr [eax + 0x24], edi
    actorAdvanceSlot_004251e3:
        MOV dword ptr [eax + 0x2c], ebp
    actorAdvanceSlot_004251e6:
        ADD esp, 0x24
    actorAdvanceSlot_004251e9:
        POP ebp
    actorAdvanceSlot_004251ea:
        POP edi
    actorAdvanceSlot_004251eb:
        RET 4
    actorAdvanceSlot_004251ee:
        INC eax
    actorAdvanceSlot_004251ef:
        MOV ecx, dword ptr [esp + 0xc]
    actorAdvanceSlot_004251f3:
        MOV dword ptr [ecx + 0x30], eax
    actorAdvanceSlot_004251f6:
        JMP actorAdvanceSlot_004251c1
    actorAdvanceSlot_004251f8:
        FSTP st(0)
    actorAdvanceSlot_004251fa:
        MOV ebp, edx
    actorAdvanceSlot_004251fc:
        MOV edx, dword ptr [esp + 0x1c]
    actorAdvanceSlot_00425200:
        MOV eax, esi
    actorAdvanceSlot_00425202:
        MOV ebx, dword ptr [esp + 0x14]
    actorAdvanceSlot_00425206:
        MOV esi, dword ptr [esp + 0x18]
    actorAdvanceSlot_0042520a:
        JMP actorAdvanceSlot_004251b2
    actorAdvanceSlot_0042520c:
        LEA edx, [ebp - 1]
    actorAdvanceSlot_0042520f:
        LEA esi, [ebp + ebp - 2]
    actorAdvanceSlot_00425213:
        ADD esi, esi
    actorAdvanceSlot_00425215:
        LEA ebx, [esi + esi]
    actorAdvanceSlot_00425218:
        ADD ebx, esi
    actorAdvanceSlot_0042521a:
        MOV edi, dword ptr [ebx + ecx]
    actorAdvanceSlot_0042521d:
        JMP actorAdvanceSlot_00425190
    actorAdvanceSlot_00425222:
        FSTP st(0)
    actorAdvanceSlot_00425224:
        MOV eax, dword ptr [esp + 0x10]
    actorAdvanceSlot_00425228:
        MOV edx, esi
    actorAdvanceSlot_0042522a:
        MOV edi, dword ptr [ebx + ecx]
    actorAdvanceSlot_0042522d:
        JMP actorAdvanceSlot_0042517e
    actorAdvanceSlot_00425232:
        MOV eax, dword ptr [eax + 0x28]
    actorAdvanceSlot_00425235:
        TEST eax, eax
    actorAdvanceSlot_00425237:
        JE actorAdvanceSlot_00425254
    actorAdvanceSlot_00425239:
        PUSH 1
    actorAdvanceSlot_0042523b:
        PUSH 0
    actorAdvanceSlot_0042523d:
        PUSH 0x3cf5c28f
    actorAdvanceSlot_00425242:
        PUSH eax
    actorAdvanceSlot_00425243:
        MOV eax, dword ptr [esp + 0x18]
    actorAdvanceSlot_00425247:
        PUSH eax
    actorAdvanceSlot_00425248:
        MOV edx, dword ptr [esp + 0x20]
    actorAdvanceSlot_0042524c:
        MOV ecx, dword ptr [edx + 0x10]
    actorAdvanceSlot_0042524f:
        CALL actorEnqueueAnimationSlot
    actorAdvanceSlot_00425254:
        MOV ebp, dword ptr [esp + 0xc]
    actorAdvanceSlot_00425258:
        MOV eax, dword ptr [ebp + 0x1c]
    actorAdvanceSlot_0042525b:
        MOV ecx, dword ptr [ebp + 0x10]
    actorAdvanceSlot_0042525e:
        PUSH 1
    actorAdvanceSlot_00425260:
        PUSH 0
    actorAdvanceSlot_00425262:
        PUSH 0x3cf5c28f
    actorAdvanceSlot_00425267:
        PUSH dword ptr [eax]
    actorAdvanceSlot_00425269:
        MOV edx, dword ptr [esp + 0x18]
    actorAdvanceSlot_0042526d:
        PUSH edx
    actorAdvanceSlot_0042526e:
        CALL actorEnqueueAnimationSlot
    actorAdvanceSlot_00425273:
        JMP actorAdvanceSlot_004251e6
    actorAdvanceSlot_00425278:
        FSTP st(0)
    actorAdvanceSlot_0042527a:
        JMP actorAdvanceSlot_0042520c
    }
}
__declspec(naked) void __fastcall actorInvalidateSlot(NativeGamePlayerActor*, void*) { //004278c8
    __asm {
    actorInvalidateSlot_004278c8:
        MOV ecx, dword ptr [ecx + 8]
    actorInvalidateSlot_004278cb:
        MOV eax, dword ptr [ecx]
    actorInvalidateSlot_004278cd:
        CALL dword ptr [eax + 0x5c]
    actorInvalidateSlot_004278d0:
        RET
    }
}
__declspec(naked) void __fastcall actorSynchronizeSlot(NativeGamePlayerActor*, void*) { //00425290
    __asm {
    actorSynchronizeSlot_00425290:
        MOV ecx, dword ptr [ecx + 8]
    actorSynchronizeSlot_00425293:
        MOV eax, dword ptr [ecx]
    actorSynchronizeSlot_00425295:
        CALL dword ptr [eax + 0x60]
    actorSynchronizeSlot_00425298:
        RET
    }
}
__declspec(naked) void __fastcall actorCullSlot(NativeGamePlayerActor*, void*, std::uint8_t) { //0042527c
    __asm {
    actorCullSlot_0042527c:
        MOVZX eax, byte ptr [esp + 4]
    actorCullSlot_00425281:
        MOV ecx, dword ptr [ecx + 8]
    actorCullSlot_00425284:
        MOV edx, dword ptr [ecx]
    actorCullSlot_00425286:
        PUSH eax
    actorCullSlot_00425287:
        CALL dword ptr [edx + 0x64]
    actorCullSlot_0042528a:
        RET 4
    }
}
__declspec(naked) void __fastcall actorPrepareSlot(NativeGamePlayerActor*, void*, std::uint32_t) { //0042529c
    __asm {
    actorPrepareSlot_0042529c:
        PUSH ebp
    actorPrepareSlot_0042529d:
        SUB esp, 0x9c
    actorPrepareSlot_004252a3:
        MOV ebp, ecx
    actorPrepareSlot_004252a5:
        MOV ecx, dword ptr [ebp + 8]
    actorPrepareSlot_004252a8:
        MOV eax, dword ptr [ecx]
    actorPrepareSlot_004252aa:
        PUSH dword ptr [esp + 0xa4]
    actorPrepareSlot_004252b1:
        CALL dword ptr [eax + 0x68]
    actorPrepareSlot_004252b4:
        MOVZX eax, byte ptr [ebp + 0x32]
    actorPrepareSlot_004252b8:
        TEST eax, eax
    actorPrepareSlot_004252ba:
        JE actorPrepareSlot_0042546e
    actorPrepareSlot_004252c0:
        MOVZX eax, byte ptr [ebp + 0x31]
    actorPrepareSlot_004252c4:
        TEST eax, eax
    actorPrepareSlot_004252c6:
        JE actorPrepareSlot_00425392
    actorPrepareSlot_004252cc:
        XOR eax, eax
    actorPrepareSlot_004252ce:
        MOV dword ptr [esp], eax
    actorPrepareSlot_004252d1:
        MOV dword ptr [esp + 4], eax
    actorPrepareSlot_004252d5:
        MOV dword ptr [esp + 8], eax
    actorPrepareSlot_004252d9:
        MOV dword ptr [esp + 0xc], eax
    actorPrepareSlot_004252dd:
        MOV dword ptr [esp + 0x10], eax
    actorPrepareSlot_004252e1:
        MOV dword ptr [esp + 0x14], eax
    actorPrepareSlot_004252e5:
        MOV dword ptr [esp + 0x18], eax
    actorPrepareSlot_004252e9:
        MOV dword ptr [esp + 0x1c], eax
    actorPrepareSlot_004252ed:
        MOV dword ptr [esp + 0x20], eax
    actorPrepareSlot_004252f1:
        MOV dword ptr [esp + 0x24], eax
    actorPrepareSlot_004252f5:
        MOV dword ptr [esp + 0x28], eax
    actorPrepareSlot_004252f9:
        MOV dword ptr [esp + 0x2c], eax
    actorPrepareSlot_004252fd:
        MOV dword ptr [esp + 0x30], eax
    actorPrepareSlot_00425301:
        MOV dword ptr [esp + 0x34], eax
    actorPrepareSlot_00425305:
        MOV dword ptr [esp + 0x38], eax
    actorPrepareSlot_00425309:
        MOV dword ptr [esp + 0x3c], eax
    actorPrepareSlot_0042530d:
        MOV dword ptr [esp + 0x40], eax
    actorPrepareSlot_00425311:
        MOV dword ptr [esp + 0x44], eax
    actorPrepareSlot_00425315:
        MOV dword ptr [esp + 0x48], eax
    actorPrepareSlot_00425319:
        MOV dword ptr [esp + 0x4c], eax
    actorPrepareSlot_0042531d:
        MOV dword ptr [esp + 0x50], eax
    actorPrepareSlot_00425321:
        MOV dword ptr [esp + 0x54], eax
    actorPrepareSlot_00425325:
        MOV dword ptr [esp + 0x58], eax
    actorPrepareSlot_00425329:
        MOV dword ptr [esp + 0x5c], eax
    actorPrepareSlot_0042532d:
        MOV dword ptr [esp + 0x60], eax
    actorPrepareSlot_00425331:
        MOV dword ptr [esp + 0x64], eax
    actorPrepareSlot_00425335:
        MOV dword ptr [esp + 0x68], eax
    actorPrepareSlot_00425339:
        MOV eax, 0x3f800000
    actorPrepareSlot_0042533e:
        MOV edx, 0x3f000000
    actorPrepareSlot_00425343:
        MOV dword ptr [esp + 0x78], eax
    actorPrepareSlot_00425347:
        MOV dword ptr [esp + 0x7c], eax
    actorPrepareSlot_0042534b:
        MOV dword ptr [esp + 0x80], eax
    actorPrepareSlot_00425352:
        MOV dword ptr [esp], 0x3f800000
    actorPrepareSlot_00425359:
        MOV dword ptr [esp + 4], 0x3f800000
    actorPrepareSlot_00425361:
        MOV dword ptr [esp + 8], 0x3f800000
    actorPrepareSlot_00425369:
        MOV dword ptr [esp + 0x6c], edx
    actorPrepareSlot_0042536d:
        MOV dword ptr [esp + 0x70], edx
    actorPrepareSlot_00425371:
        MOV dword ptr [esp + 0x74], edx
    actorPrepareSlot_00425375:
        MOV dword ptr [esp + 0xc], 0x3f000000
    actorPrepareSlot_0042537d:
        MOV dword ptr [esp + 0x10], 0x3f000000
    actorPrepareSlot_00425385:
        MOV dword ptr [esp + 0x14], 0x3f000000
    actorPrepareSlot_0042538d:
        JMP actorPrepareSlot_00425462
    actorPrepareSlot_00425392:
        XOR eax, eax
    actorPrepareSlot_00425394:
        MOV dword ptr [esp], eax
    actorPrepareSlot_00425397:
        MOV dword ptr [esp + 4], eax
    actorPrepareSlot_0042539b:
        MOV dword ptr [esp + 8], eax
    actorPrepareSlot_0042539f:
        MOV dword ptr [esp + 0xc], eax
    actorPrepareSlot_004253a3:
        MOV dword ptr [esp + 0x10], eax
    actorPrepareSlot_004253a7:
        MOV dword ptr [esp + 0x14], eax
    actorPrepareSlot_004253ab:
        MOV dword ptr [esp + 0x18], eax
    actorPrepareSlot_004253af:
        MOV dword ptr [esp + 0x1c], eax
    actorPrepareSlot_004253b3:
        MOV dword ptr [esp + 0x20], eax
    actorPrepareSlot_004253b7:
        MOV dword ptr [esp + 0x24], eax
    actorPrepareSlot_004253bb:
        MOV dword ptr [esp + 0x28], eax
    actorPrepareSlot_004253bf:
        MOV dword ptr [esp + 0x2c], eax
    actorPrepareSlot_004253c3:
        MOV dword ptr [esp + 0x30], eax
    actorPrepareSlot_004253c7:
        MOV dword ptr [esp + 0x34], eax
    actorPrepareSlot_004253cb:
        MOV dword ptr [esp + 0x38], eax
    actorPrepareSlot_004253cf:
        MOV dword ptr [esp + 0x3c], eax
    actorPrepareSlot_004253d3:
        MOV dword ptr [esp + 0x40], eax
    actorPrepareSlot_004253d7:
        MOV dword ptr [esp + 0x44], eax
    actorPrepareSlot_004253db:
        MOV dword ptr [esp + 0x48], eax
    actorPrepareSlot_004253df:
        MOV dword ptr [esp + 0x4c], eax
    actorPrepareSlot_004253e3:
        MOV dword ptr [esp + 0x50], eax
    actorPrepareSlot_004253e7:
        MOV dword ptr [esp + 0x54], eax
    actorPrepareSlot_004253eb:
        MOV dword ptr [esp + 0x58], eax
    actorPrepareSlot_004253ef:
        MOV dword ptr [esp + 0x5c], eax
    actorPrepareSlot_004253f3:
        MOV dword ptr [esp + 0x60], eax
    actorPrepareSlot_004253f7:
        MOV dword ptr [esp + 0x64], eax
    actorPrepareSlot_004253fb:
        MOV dword ptr [esp + 0x68], eax
    actorPrepareSlot_004253ff:
        MOV eax, 0x3f0ccccd
    actorPrepareSlot_00425404:
        MOV edx, 0x3e800000
    actorPrepareSlot_00425409:
        MOV dword ptr [esp + 0x90], eax
    actorPrepareSlot_00425410:
        MOV dword ptr [esp + 0x94], eax
    actorPrepareSlot_00425417:
        MOV dword ptr [esp + 0x98], eax
    actorPrepareSlot_0042541e:
        MOV dword ptr [esp], 0x3f0ccccd
    actorPrepareSlot_00425425:
        MOV dword ptr [esp + 4], 0x3f0ccccd
    actorPrepareSlot_0042542d:
        MOV dword ptr [esp + 8], 0x3f0ccccd
    actorPrepareSlot_00425435:
        MOV dword ptr [esp + 0x84], edx
    actorPrepareSlot_0042543c:
        MOV dword ptr [esp + 0x88], edx
    actorPrepareSlot_00425443:
        MOV dword ptr [esp + 0x8c], edx
    actorPrepareSlot_0042544a:
        MOV dword ptr [esp + 0xc], 0x3e800000
    actorPrepareSlot_00425452:
        MOV dword ptr [esp + 0x10], 0x3e800000
    actorPrepareSlot_0042545a:
        MOV dword ptr [esp + 0x14], 0x3e800000
    actorPrepareSlot_00425462:
        MOV ecx, dword ptr [ebp + 8]
    actorPrepareSlot_00425465:
        MOV edx, dword ptr [ecx]
    actorPrepareSlot_00425467:
        LEA eax, [esp]
    actorPrepareSlot_0042546a:
        PUSH eax
    actorPrepareSlot_0042546b:
        CALL dword ptr [edx + 0x3c]
    actorPrepareSlot_0042546e:
        ADD esp, 0x9c
    actorPrepareSlot_00425474:
        POP ebp
    actorPrepareSlot_00425475:
        RET 4
    }
}
__declspec(naked) void __fastcall actorRenderSlot(NativeGamePlayerActor*, void*, std::uint32_t) { //00425498
    __asm {
    actorRenderSlot_00425498:
        MOV ecx, dword ptr [ecx + 8]
    actorRenderSlot_0042549b:
        MOV eax, dword ptr [ecx]
    actorRenderSlot_0042549d:
        PUSH dword ptr [esp + 4]
    actorRenderSlot_004254a1:
        CALL dword ptr [eax + 0x6c]
    actorRenderSlot_004254a4:
        RET 4
    }
}
__declspec(naked) void __fastcall actorSecondaryRenderSlot(NativeGamePlayerActor*, void*, std::uint32_t) { //00425488
    __asm {
    actorSecondaryRenderSlot_00425488:
        MOV ecx, dword ptr [ecx + 8]
    actorSecondaryRenderSlot_0042548b:
        MOV eax, dword ptr [ecx]
    actorSecondaryRenderSlot_0042548d:
        PUSH dword ptr [esp + 4]
    actorSecondaryRenderSlot_00425491:
        CALL dword ptr [eax + 0x70]
    actorSecondaryRenderSlot_00425494:
        RET 4
    }
}
__declspec(naked) std::uint32_t __fastcall actorBuildSlot(NativeGamePlayerActor*, void*, float, float, float, NativeActorSceneResource*, const NativeActorGeometryTree*, NativeActorAnimationGraph*, std::uint8_t) { //00424f00
    __asm {
    actorBuildSlot_00424f00:
        MOVZX eax, byte ptr [esp + 0x1c]
    actorBuildSlot_00424f05:
        MOV ecx, dword ptr [ecx + 8]
    actorBuildSlot_00424f08:
        MOV edx, dword ptr [ecx]
    actorBuildSlot_00424f0a:
        PUSH eax
    actorBuildSlot_00424f0b:
        PUSH dword ptr [esp + 0x1c]
    actorBuildSlot_00424f0f:
        PUSH dword ptr [esp + 0x1c]
    actorBuildSlot_00424f13:
        PUSH dword ptr [esp + 0x1c]
    actorBuildSlot_00424f17:
        PUSH dword ptr [esp + 0x1c]
    actorBuildSlot_00424f1b:
        PUSH dword ptr [esp + 0x1c]
    actorBuildSlot_00424f1f:
        PUSH dword ptr [esp + 0x1c]
    actorBuildSlot_00424f23:
        CALL dword ptr [edx + 0x74]
    actorBuildSlot_00424f26:
        RET 0x1c
    }
}
__declspec(naked) std::uint32_t __fastcall actorAnimationsSlot(NativeGamePlayerActor*, void*, const char*) { //00424f2c
    __asm {
    actorAnimationsSlot_00424f2c:
        MOV ecx, dword ptr [ecx + 8]
    actorAnimationsSlot_00424f2f:
        MOV eax, dword ptr [ecx]
    actorAnimationsSlot_00424f31:
        PUSH dword ptr [esp + 4]
    actorAnimationsSlot_00424f35:
        CALL dword ptr [eax + 0x7c]
    actorAnimationsSlot_00424f38:
        RET 4
    }
}
__declspec(naked) void __fastcall actorAddEventHandlerSlot(NativeGamePlayerActor*, void*, std::int32_t, const NativeActorEngineChannelMethods**) { //00424f3c
    __asm {
    actorAddEventHandlerSlot_00424f3c:
        MOV ecx, dword ptr [ecx + 8]
    actorAddEventHandlerSlot_00424f3f:
        MOV eax, dword ptr [ecx]
    actorAddEventHandlerSlot_00424f41:
        PUSH dword ptr [esp + 8]
    actorAddEventHandlerSlot_00424f45:
        PUSH dword ptr [esp + 8]
    actorAddEventHandlerSlot_00424f49:
        CALL dword ptr [eax + 0x80]
    actorAddEventHandlerSlot_00424f4f:
        RET 8
    }
}
__declspec(naked) void __fastcall actorRemoveEventHandlerSlot(NativeGamePlayerActor*, void*, std::int32_t, const NativeActorEngineChannelMethods**) { //00424f54
    __asm {
    actorRemoveEventHandlerSlot_00424f54:
        MOV ecx, dword ptr [ecx + 8]
    actorRemoveEventHandlerSlot_00424f57:
        MOV eax, dword ptr [ecx]
    actorRemoveEventHandlerSlot_00424f59:
        PUSH dword ptr [esp + 8]
    actorRemoveEventHandlerSlot_00424f5d:
        PUSH dword ptr [esp + 8]
    actorRemoveEventHandlerSlot_00424f61:
        CALL dword ptr [eax + 0x84]
    actorRemoveEventHandlerSlot_00424f67:
        RET 8
    }
}
__declspec(naked) void __fastcall actorBeforeBlendSlot(NativeGamePlayerActor*, void*, NativeActorBeforeBlend*, void*) { //004254b4
    __asm {
    actorBeforeBlendSlot_004254b4:
        MOV ecx, dword ptr [ecx + 8]
    actorBeforeBlendSlot_004254b7:
        MOV eax, dword ptr [ecx]
    actorBeforeBlendSlot_004254b9:
        PUSH dword ptr [esp + 8]
    actorBeforeBlendSlot_004254bd:
        PUSH dword ptr [esp + 8]
    actorBeforeBlendSlot_004254c1:
        CALL dword ptr [eax + 0x88]
    actorBeforeBlendSlot_004254c7:
        RET 8
    }
}
__declspec(naked) void __fastcall actorOriginTargetsSlot(NativeGamePlayerActor*, void*, NativeScoreVector*, NativeScoreVector*) { //004254cc
    __asm {
    actorOriginTargetsSlot_004254cc:
        MOV ecx, dword ptr [ecx + 8]
    actorOriginTargetsSlot_004254cf:
        MOV eax, dword ptr [ecx]
    actorOriginTargetsSlot_004254d1:
        PUSH dword ptr [esp + 8]
    actorOriginTargetsSlot_004254d5:
        PUSH dword ptr [esp + 8]
    actorOriginTargetsSlot_004254d9:
        CALL dword ptr [eax + 0x8c]
    actorOriginTargetsSlot_004254df:
        RET 8
    }
}
__declspec(naked) NativeGamePlayerActor* __fastcall actorCloneSlot(NativeGamePlayerActor*, void*, std::uint8_t) { //0048fda8
    __asm {
    actorCloneSlot_0048fda8:
        XOR eax, eax
    actorCloneSlot_0048fdaa:
        RET 4
    }
}
__declspec(naked) void __fastcall actorResetAnimationSlot(NativeGamePlayerActor*, void*) { //00453994
    __asm {
    actorResetAnimationSlot_00453994:
        RET
    }
}
__declspec(naked) void __fastcall actorDistancesSlot(NativeGamePlayerActor*, void*, float, float) { //0042643c
    __asm {
    actorDistancesSlot_0042643c:
        MOV ecx, dword ptr [ecx + 8]
    actorDistancesSlot_0042643f:
        MOV eax, dword ptr [ecx]
    actorDistancesSlot_00426441:
        PUSH dword ptr [esp + 8]
    actorDistancesSlot_00426445:
        PUSH dword ptr [esp + 8]
    actorDistancesSlot_00426449:
        CALL dword ptr [eax + 0x98]
    actorDistancesSlot_0042644f:
        RET 8
    }
}
__declspec(naked) NativeActorSceneResource* __fastcall actorSceneResourceSlot(NativeGamePlayerActor*, void*) { //00426454
    __asm {
    actorSceneResourceSlot_00426454:
        MOV ecx, dword ptr [ecx + 8]
    actorSceneResourceSlot_00426457:
        MOV eax, dword ptr [ecx]
    actorSceneResourceSlot_00426459:
        CALL dword ptr [eax + 0x9c]
    actorSceneResourceSlot_0042645f:
        RET
    }
}
__declspec(naked) std::uint32_t __fastcall actorSetSceneResourceSlot(NativeGamePlayerActor*, void*, NativeActorSceneResource*, std::uint8_t) { //00426460
    __asm {
    actorSetSceneResourceSlot_00426460:
        MOVZX eax, byte ptr [esp + 8]
    actorSetSceneResourceSlot_00426465:
        MOV ecx, dword ptr [ecx + 8]
    actorSetSceneResourceSlot_00426468:
        MOV edx, dword ptr [ecx]
    actorSetSceneResourceSlot_0042646a:
        PUSH eax
    actorSetSceneResourceSlot_0042646b:
        PUSH dword ptr [esp + 8]
    actorSetSceneResourceSlot_0042646f:
        CALL dword ptr [edx + 0xa0]
    actorSetSceneResourceSlot_00426475:
        RET 8
    }
}
__declspec(naked) NativeActorGeometryController* __fastcall actorControllerSlot(NativeGamePlayerActor*, void*) { //00424f6c
    __asm {
    actorControllerSlot_00424f6c:
        MOV ecx, dword ptr [ecx + 8]
    actorControllerSlot_00424f6f:
        MOV eax, dword ptr [ecx]
    actorControllerSlot_00424f71:
        CALL dword ptr [eax + 0xa4]
    actorControllerSlot_00424f77:
        RET
    }
}
__declspec(naked) void __fastcall actorSetControllerSlot(NativeGamePlayerActor*, void*, NativeActorGeometryController*) { //00424f78
    __asm {
    actorSetControllerSlot_00424f78:
        MOV ecx, dword ptr [ecx + 8]
    actorSetControllerSlot_00424f7b:
        MOV eax, dword ptr [ecx]
    actorSetControllerSlot_00424f7d:
        PUSH dword ptr [esp + 4]
    actorSetControllerSlot_00424f81:
        CALL dword ptr [eax + 0xa8]
    actorSetControllerSlot_00424f87:
        RET 4
    }
}
__declspec(naked) NativeActorDestructionObserver* __fastcall actorObserverSlot(NativeGamePlayerActor*, void*) { //00424f8c
    __asm {
    actorObserverSlot_00424f8c:
        MOV ecx, dword ptr [ecx + 8]
    actorObserverSlot_00424f8f:
        MOV eax, dword ptr [ecx]
    actorObserverSlot_00424f91:
        CALL dword ptr [eax + 0xac]
    actorObserverSlot_00424f97:
        RET
    }
}
__declspec(naked) void __fastcall actorSetObserverSlot(NativeGamePlayerActor*, void*, NativeActorDestructionObserver*) { //00424f98
    __asm {
    actorSetObserverSlot_00424f98:
        MOV ecx, dword ptr [ecx + 8]
    actorSetObserverSlot_00424f9b:
        MOV eax, dword ptr [ecx]
    actorSetObserverSlot_00424f9d:
        PUSH dword ptr [esp + 4]
    actorSetObserverSlot_00424fa1:
        CALL dword ptr [eax + 0xb0]
    actorSetObserverSlot_00424fa7:
        RET 4
    }
}
__declspec(naked) std::int32_t __fastcall actorFifoCountSlot(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { //005a5f78
    __asm {
    actorFifoCountSlot_005a5f78:
        MOV edx, dword ptr [esp + 4]
    actorFifoCountSlot_005a5f7c:
        MOV eax, dword ptr [edx]
    actorFifoCountSlot_005a5f7e:
        PUSH dword ptr [ecx + 0xc]
    actorFifoCountSlot_005a5f81:
        MOV ecx, edx
    actorFifoCountSlot_005a5f83:
        CALL dword ptr [eax + 0x34]
    actorFifoCountSlot_005a5f86:
        MOV eax, dword ptr [eax + 4]
    actorFifoCountSlot_005a5f89:
        RET 4
    }
}
// END LRC CHARACTER SOURCE KERNELS
std::uint32_t __fastcall actorAnimationSlot(NativeGamePlayerActor* actor, void*, const char* name) {
    return lrc::game::SelectGameActorAnimation(actorStorage(actor), name);
}
std::uint32_t __fastcall actorLoadSlot(NativeGamePlayerActor* actor, void*, const char* path,
    std::uint32_t extraPath, std::uint8_t createInstance) {
    return lrc::game::LoadGameActor(actorStorage(actor), path, extraPath, createInstance);
}
void __fastcall actorDestroySlot(NativeGamePlayerActor* actor, void*, std::uint32_t flags) {
    lrc::game::DestroyGameActor(actorStorage(actor), flags);
}
}

namespace lrc::game {
NativePlayerUserOptions* playerUserOptions = nullptr; // BSS00930244, owner assigns it
NativePlayerUserOptions* NativeUserOptions() noexcept { return playerUserOptions; }
NativePlayerUserOptions* PeekUserOptions() noexcept { return playerUserOptions; }

GamePlayerActorServices::GamePlayerActorServices(ScoreContactServices& state,
    ScoreNativeTable<NativeGamePlayerActor*>& actors,
    std::uint32_t& animationRandom, std::uint32_t& continuousLeafClassId) noexcept
    : state(state), actors(actors), actorMethods{},
      animationRandom(animationRandom), continuousLeafClassId(continuousLeafClassId) {
    BindGameActorMethods(actorMethods);
}
GamePlayerActorServices::~GamePlayerActorServices() { Deactivate(); }
void GamePlayerActorServices::Activate() {
    if (activeActors && activeActors != this)
        throw std::logic_error("Only one LRC actor registry can be active");
    activeActors = this;
    actorAnimationRandomWord = &animationRandom;
}
void GamePlayerActorServices::Deactivate() noexcept {
    if (activeActors == this) activeActors = nullptr;
}
GamePlayerActorServices& GamePlayerActorServices::Required() {
    if (!activeActors) throw std::logic_error("LRC actor services have not been activated");
    return *activeActors;
}
NativeGamePlayerActor* GamePlayerActorServices::Create(const char* resource) {
    //00427034. Allocation failure retains the native subsequent null-vtable
    //dereference; it is not silently changed into a successful empty character.
    auto* allocation = lrc_score_host::scoreAllocator;
    auto* value = static_cast<NativeGameActorStorage*>(allocation->methods->allocate(allocation, 0x4c));
    if (value) {
        value->references = 0;
        value->actor.methods = &actorMethods;
        value->character = nullptr;
        value->registration = -1;
        initializeEmptyString(value->className);
        unsigned stage = 1;
        try {
            initializeEmptyString(value->groupName);
            stage = 2;
            value->state = nullptr;
            value->sets.initialize(GameFoundationBridge::Required().RequiredScoreAllocator()); //007a7e44
            stage = 3;
            value->currentSet = nullptr;
            value->character = CreateGameEngineCharacter(); //005a35d4, actual temporaryAllocator allocation0x118
            value->dynamic = 0;
        } catch (...) {
            if (stage >= 3 && value->sets.entries)
                value->sets.allocator->methods->release(value->sets.allocator, value->sets.entries);
            if (stage >= 2 && value->groupName.characters)
                value->groupName.allocator->methods->release(value->groupName.allocator, value->groupName.characters);
            if (value->className.characters)
                value->className.allocator->methods->release(value->className.allocator, value->className.characters);
            throw; // original ctor unwind releases members, not this allocation here
        }
    }
    auto* actor = value ? &value->actor : nullptr;
    if (!(actor->methods->load(actor, resource, 0, 1) & 0xffu)) {
        actor->methods->release(actor);
        return nullptr;
    }
    if (actor) {
        std::int32_t at = 0;
        auto count = actors.count;
        for (; at < count; ++at) if (!actors.entries[at]) break;
        if (at >= count) {
            // Preserve the reallocator/blockSize/fallback insert order and its
            //fresh count reads after allocator callbacks (native004271b7).
            const auto needed = count + 1;
            if (needed <= actors.capacity) {
                actors.count = needed;
                at = count;
            } else {
                const auto requested = ((count + 8) / 8) * 8;
                auto* memory = actors.allocator;
                auto* replacement = static_cast<NativeGamePlayerActor**>(memory->methods->reallocate(
                    memory, actors.entries, static_cast<std::uint32_t>(requested) * 4u));
                const auto bytes = memory->methods->blockSize(memory, replacement);
                if (replacement) {
                    actors.capacity = static_cast<std::int32_t>(bytes >> 2);
                    actors.entries = replacement;
                    at = actors.count;
                    actors.count = at + 1;
                } else {
                    at = lrc_score_host::insertArray(reinterpret_cast<void**>(&actors.entries),
                        &actors.capacity, &actors.count, actors.allocator, actors.count, 1, 4, nullptr, 8);
                }
            }
            if (at < 0) {
                auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
                diagnostics.SetContext("../..\\LRC/prog\\AnimChar.cpp", 0x18a);
                diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
                    "../..\\LRC/prog\\AnimChar.cpp", 0x18a, "addChar", "i>=0");
            }
            actors.entries[at] = nullptr;
        }
        actors.entries[at] = actor;
        value->registration = at;
    }
    return actor;
}
void GamePlayerActorServices::Rename(NativeGamePlayerActor* actor, const char* group) {
    //00426c10 does not stop after a match. Null entries compare equal to a null
    //incoming actor before its dereference; do not add a null-source bypass.
    auto count = actors.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* current = actors.entries[at];
        if (current != actor) continue;
        auto* storage = reinterpret_cast<NativeGameActorStorage*>(current);
        assignString(storage->groupName, group);
        count = actors.count; // matching paths reload it even on realloc failure
    }
}
void SetSpectatorGroupVisibility(const char* name, std::uint32_t value) { //00426d34
    auto& actors = GamePlayerActorServices::Required().actors;
    auto count = actors.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* actor = actors.entries[at];
        if (!actor) continue; //null entries retain the preceding captured count
        const auto equal = _stricmp(ActorStringText(actorStorage(actor)->groupName), name) == 0;
        if (equal) {
            actorStorage(actors.entries[at])->visible = static_cast<std::uint8_t>(value);
            auto* character = &actorStorage(actors.entries[at])->character->actor;
            character->methods->setVisible(character, static_cast<std::uint8_t>(value));
        }
        count = actors.count; //both comparison outcomes reload the live registry count
    }
}
void SetSpectatorMovementFilter(const char* name) { //00426db4
    auto& actors = GamePlayerActorServices::Required().actors;
    auto count = actors.count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* actor = actors.entries[at];
        if (!actor || !actorStorage(actor)->dynamic) continue;
        if (name) {
            const auto equal = _stricmp(ActorStringText(actorStorage(actor)->className), name) == 0;
            actorStorage(actors.entries[at])->moving = equal ? 1 : 0;
        } else {
            actorStorage(actor)->moving = 0;
            actor = actors.entries[at];
            NativeScoreVector position;
            actor->methods->getPosition(actor, &position);
            NativeVehicleSceneLightOutput lighting;
            QueryVehicleSceneLighting(&position, &lighting); //same real scene lighting owner as vehicles
            NativeActorPresentationData presentation;
            std::memcpy(presentation.words, lighting.values, sizeof(presentation)); //explicit borrowed-layout bridge
            actor = actors.entries[at];
            actor->methods->setPresentation(actor, &presentation);
        }
        count = actors.count;
    }
}
std::int32_t FindActorGraphParameter(NativeActorAnimationGraph* graph, const char* name) {
    return FindNativeGameName(graph->parameters, name);
}
std::int32_t FindNativeGameName(const foundation::NameMap32& map, const char* name) {
    if (!name) return -1;
    const auto count = map.count;
    if (count <= 0) return -1;
    auto** names = reinterpret_cast<const char**>(static_cast<std::uintptr_t>(map.names));
    for (std::int32_t at = 0; at < count; ++at)
        if (std::strcmp(names[at], name) == 0) return at;
    return -1;
}
// Original 00698C88 uses ECX for the NameMap and pops one stack argument.
// The semantic two-argument cdecl lookup cannot be called directly by lifted code.
extern "C" std::int32_t __fastcall lrcHost_00698c88(
    const foundation::NameMap32* map, void*, const char* name) {
    return FindNativeGameName(*map, name);
}
void BindGameActorMethods(NativeGamePlayerActorMethods& methods) {
    methods.bounds = reinterpret_cast<decltype(methods.bounds)>(&actorBoundsSlot);
    methods.cullingStatus = reinterpret_cast<decltype(methods.cullingStatus)>(&actorCullingStatusSlot);
    methods.getPresentation = reinterpret_cast<decltype(methods.getPresentation)>(&actorGetPresentationSlot);
    methods.submit = reinterpret_cast<decltype(methods.submit)>(&actorSubmitSlot);
    methods.hasReferences = reinterpret_cast<decltype(methods.hasReferences)>(&actorHasReferencesSlot);
    methods.setReferences = reinterpret_cast<decltype(methods.setReferences)>(&actorSetReferencesSlot);
    methods.release = reinterpret_cast<decltype(methods.release)>(&actorReleaseSlot);
    methods.setBasis = reinterpret_cast<decltype(methods.setBasis)>(&actorBasisSlot);
    methods.setTransform = reinterpret_cast<decltype(methods.setTransform)>(&actorTransformSlot);
    methods.setPosition = reinterpret_cast<decltype(methods.setPosition)>(&actorPositionSlot);
    methods.setAngles = reinterpret_cast<decltype(methods.setAngles)>(&actorAnglesSlot);
    methods.getTransform = reinterpret_cast<decltype(methods.getTransform)>(&actorGetTransformSlot);
    methods.evaluatePosition = reinterpret_cast<decltype(methods.evaluatePosition)>(&actorEvaluatePositionSlot);
    methods.getPosition = reinterpret_cast<decltype(methods.getPosition)>(&actorGetPositionSlot);
    methods.setVisible = reinterpret_cast<decltype(methods.setVisible)>(&actorVisibleSlot);
    methods.setPresentation = reinterpret_cast<decltype(methods.setPresentation)>(&actorPresentationSlot);
    methods.findGeometryNode = reinterpret_cast<decltype(methods.findGeometryNode)>(&actorFindGeometryNodeSlot);
    methods.geometryTree = reinterpret_cast<decltype(methods.geometryTree)>(&actorTreeSlot);
    methods.animationGraph = reinterpret_cast<decltype(methods.animationGraph)>(&actorGraphSlot);
    methods.animationState = reinterpret_cast<decltype(methods.animationState)>(&actorStateSlot);
    methods.animationDirector = reinterpret_cast<decltype(methods.animationDirector)>(&actorDirectorSlot);
    methods.advance = reinterpret_cast<decltype(methods.advance)>(&actorAdvanceSlot);
    methods.invalidate = reinterpret_cast<decltype(methods.invalidate)>(&actorInvalidateSlot);
    methods.synchronize = reinterpret_cast<decltype(methods.synchronize)>(&actorSynchronizeSlot);
    methods.cull = reinterpret_cast<decltype(methods.cull)>(&actorCullSlot);
    methods.prepare = reinterpret_cast<decltype(methods.prepare)>(&actorPrepareSlot);
    methods.render = reinterpret_cast<decltype(methods.render)>(&actorRenderSlot);
    methods.secondaryRender = reinterpret_cast<decltype(methods.secondaryRender)>(&actorSecondaryRenderSlot);
    methods.buildCharacter = reinterpret_cast<decltype(methods.buildCharacter)>(&actorBuildSlot);
    methods.loadAnimations = reinterpret_cast<decltype(methods.loadAnimations)>(&actorAnimationsSlot);
    methods.addEventHandler = reinterpret_cast<decltype(methods.addEventHandler)>(&actorAddEventHandlerSlot);
    methods.removeEventHandler = reinterpret_cast<decltype(methods.removeEventHandler)>(&actorRemoveEventHandlerSlot);
    methods.setBeforeBlend = reinterpret_cast<decltype(methods.setBeforeBlend)>(&actorBeforeBlendSlot);
    methods.originTargets = reinterpret_cast<decltype(methods.originTargets)>(&actorOriginTargetsSlot);
    methods.clone = reinterpret_cast<decltype(methods.clone)>(&actorCloneSlot);
    methods.resetAnimation = reinterpret_cast<decltype(methods.resetAnimation)>(&actorResetAnimationSlot);
    methods.distances = reinterpret_cast<decltype(methods.distances)>(&actorDistancesSlot);
    methods.sceneResource = reinterpret_cast<decltype(methods.sceneResource)>(&actorSceneResourceSlot);
    methods.setSceneResource = reinterpret_cast<decltype(methods.setSceneResource)>(&actorSetSceneResourceSlot);
    methods.geometryController = reinterpret_cast<decltype(methods.geometryController)>(&actorControllerSlot);
    methods.setGeometryController = reinterpret_cast<decltype(methods.setGeometryController)>(&actorSetControllerSlot);
    methods.observer = reinterpret_cast<decltype(methods.observer)>(&actorObserverSlot);
    methods.setObserver = reinterpret_cast<decltype(methods.setObserver)>(&actorSetObserverSlot);
    methods.setAnimation = reinterpret_cast<decltype(methods.setAnimation)>(&actorAnimationSlot);
    methods.load = reinterpret_cast<decltype(methods.load)>(&actorLoadSlot);
    methods.destroy = reinterpret_cast<decltype(methods.destroy)>(&actorDestroySlot);
}
void __fastcall DestroyGameActor(NativeGameActorStorage* value, std::uint32_t flags) {
    //00424acc, including actual registry release and member destruction. Tab
    //and String descriptors retain their words after free, just as the EXE.
    auto& services = GamePlayerActorServices::Required();
    value->actor.methods = &services.actorMethods;
    const auto registered = value->registration;
    if (registered != -1 && services.actors.entries[registered] == &value->actor)
        services.actors.entries[registered] = nullptr;
    if (value->character) {
        auto* character = &value->character->actor;
        character->methods->release(character);
        value->character = nullptr;
    }
    value->registration = -1;
    for (std::int32_t at = 0; at < value->sets.count; ++at)
        destroyAnimationSet(value->sets.entries[at]);
    if (value->sets.entries) value->sets.allocator->methods->release(value->sets.allocator, value->sets.entries);
    if (value->groupName.characters)
        value->groupName.allocator->methods->release(value->groupName.allocator, value->groupName.characters);
    if (value->className.characters)
        value->className.allocator->methods->release(value->className.allocator, value->className.characters);
    value->actor.methods = &BaseGameActorMethods();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
std::uint32_t __fastcall SelectGameActorAnimation(NativeGameActorStorage* value, const char* name) {
    //004263c4 searches backward. SetAnimation selects a set, without enqueue
    //or replaying its first node immediately; the update owner handles that.
    if (!value->currentSet) return 0;
    for (std::int32_t at = value->sets.count - 1; at >= 0; --at) {
        if (_stricmp(name, ActorStringText(value->sets.entries[at].name)) == 0) {
            value->currentSet = value->sets.entries + at;
            return 1;
        }
    }
    return 0;
}
void LoadGameActorAnimationSet(NativeActorAnimationSet& value, const char* resource,
    NativeActorAnimationGraph& graph, const foundation::DataBlock& block) {
    //00425ed4. The first stack argument is carried by the native caller but
    //not read by this body. In particular, reload APPENDS existing choices.
    (void)resource;
    AssignActorString(value.name, block.GetStr("name", "")); //009bd4a4
    value.sequence = graphAnimationNode(graph, block.GetStr("states", "fifo")); //009bfa84
    value.randomize = block.GetBool("random", 1);
    if (block.GetStr("transition", nullptr)) {
        auto* node = graphAnimationNode(graph, block.GetStr("transition", nullptr));
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        if (!node) {
            diagnostics.SetContext("../..\\LRC/prog\\AnimChar.cpp", 0x10b);
            diagnostics.FatalImmediate("cannot find transition anim <%s>", block.GetStr("transition", nullptr));
        }
        if (!node->methods->reference.isClass(reinterpret_cast<NativeActorReferenceObject*>(node),
                                             GamePlayerActorServices::Required().continuousLeafClassId)) {
            diagnostics.SetContext("../..\\LRC/prog\\AnimChar.cpp", 0x10d);
            diagnostics.FatalImmediate("transition anim is not ContinuousLeaf");
        }
        value.transition = node; // absent transition parameter retains old+28
    }
    const auto* weights = block.FindNextBlock(block.FindName("weight"), -1);
    if (weights) {
        for (std::int32_t at = 0; at < weights->ParamCount(); ++at) {
            if (weights->GetParamType(at) != foundation::ParamType::Real) continue;
            auto* node = graphAnimationNode(graph, weights->ParamName(at));
            if (!node) continue;
            appendAnimationChoice(value, {node, weights->GetReal(at), 1});
        }
        normalizeAnimationChoices(&value);
        value.current = nullptr;
        value.selected = -1;
        value.repeats = 0;
    }
    const auto* maximum = block.FindNextBlock(block.FindName("maxrepeat"), -1);
    if (maximum) {
        for (std::int32_t at = 0; at < value.choices.count; ++at) {
            const auto* key = static_cast<const char*>(nullptr);
            auto* node = value.choices.entries[at].node;
            for (std::int32_t graphAt = graph.animationNodes.count - 1; graphAt >= 0; --graphAt) {
                if (node != graph.animationNodes.entries[graphAt]) continue;
                key = graphAnimationName(graph, graphAt); //00698ac8 on graph+d4
                break;
            }
            const auto limit = maximum->GetInt(key, value.choices.entries[at].maximumRepeats);
            value.choices.entries[at].maximumRepeats = limit;
        }
    }
}
std::uint32_t __fastcall LoadGameActor(NativeGameActorStorage* value, const char* resource,
    std::uint32_t extraPath, std::uint8_t createInstance) {
    auto* character = &value->character->actor;
    if (!(character->methods->load(character, resource, extraPath, createInstance) & 0xffu)) return 0;
    character = &value->character->actor;
    value->state = character->methods->animationState(character);
    foundation::DataBlock document;
    LoadActorDataBlock(document, resource); //00682000, return value ignored
    document.FindNextBlock(document.FindName("show"), -1); // native unused lookup retained
    character = &value->character->actor;
    auto* graph = character->methods->animationGraph(character);
    const auto showName = document.FindName("show");
    std::int32_t needed = 0;
    for (std::int32_t at = 0; at < document.BlockCount(); ++at)
        if (showBlock(*document.GetBlock(at))) ++needed;
    if (needed <= 0) {
        value->currentSet = nullptr; // do not clear/free old sets on zero-show reload
    } else {
        resizeAnimationSets(*value, needed);
        std::int32_t showAt = 0;
        for (std::int32_t at = 0; at < document.BlockCount(); ++at) {
            const auto* block = document.GetBlock(at);
            if (!showBlock(*block)) continue;
            LoadGameActorAnimationSet(value->sets.entries[showAt++], resource, *graph, *document.GetBlock(at));
        }
        auto* set = value->sets.entries;
        auto* state = value->state;
        value->currentSet = set;
        const auto count = set->choices.count;
        if (count != 0) {
            if (count == 1) {
                if (set->transition) EnqueueActorAnimation(set->sequence, state, set->transition, 0.03f, 0.0f, 1);
                EnqueueActorAnimation(set->sequence, state, set->choices.entries[0].node, 0.03f, 0.0f, 1);
            } else if (!set->randomize) {
                const auto next = set->selected + 1;
                set->selected = next < 0 || next >= set->choices.count ? 0 : next;
                auto* node = set->choices.entries[set->selected].node;
                if (set->transition) EnqueueActorAnimation(set->sequence, state, set->transition, 0.03f, 0.0f, 1);
                EnqueueActorAnimation(set->sequence, state, node, 0.03f, 0.0f, 1);
                set->current = node;
            } else {
                const auto previous = set->current;
                const auto repeats = set->repeats;
                const auto selected = randomAnimationChoice(set, &GamePlayerActorServices::Required().animationRandom);
                set->repeats = selected.node == previous ? repeats + 1 : 0;
                EnqueueActorAnimation(set->sequence, state, selected.node, 0.03f, 0.0f, 1);
                set->current = selected.node;
                set->selected = selected.index;
            }
        }
    }
    (void)showName; // native ID match uses the shared DataBlock name pool
    value->visible = 1;
    AssignActorString(value->className, document.GetStr("name", ""));
    AssignActorString(value->groupName, document.GetStr("groupName", ""));
    value->moving = 0;
    return 1;
}
}

void NativeScorePlayer::setActorsVisible(std::uint8_t visible) {
    auto& state = lrc::game::GamePlayerActorServices::Required().state;
    if (state.CurrentState() == 2) return;
    if (state.CurrentState() == 1) {
        auto* actor = actorC0;
        if (!actor && visible && liveCar && liveCar->vehicle) {
            createDriver();
            actor = actorC0;
        }
        if (actor) actor->methods->setVisible(actor, visible);
        return;
    }
    auto* actor = actorBC;
    if (!actor && visible) {
        NativeScoreVector position, angles;
        lrc::game::PlayerPlacement(&position, &angles);
        createShopActor(&position, &angles);
        actor = actorBC;
    }
    if (actor) actor->methods->setVisible(actor, visible);
}
void NativeScorePlayer::createDriver() {
    //004f57cc releases the actor before detaching the physical driver.
    if (actorC0) actorC0->methods->release(actorC0);
    actorC0 = nullptr;
    if (liveCar && liveCar->vehicle) lrc::car::SetVehicleDriver(liveCar->vehicle, nullptr);
    ActorResourceName resource(lrc::game::PilotResourceName(characterIndex, 0));
    if (resource.value.count <= 0 || resource.value.count == 1) return;
    actorC0 = lrc::game::GamePlayerActorServices::Required().Create(resource.text());
    if (!actorC0) return;
    if (liveCar && liveCar->vehicle) lrc::car::SetVehicleDriver(liveCar->vehicle, actorC0);
}
void NativeScorePlayer::createShopActor(const NativeScoreVector* position, const NativeScoreVector* angles) {
    //004f59f8 calls Rename even if Create returns null. Keep its real registry
    //semantics and the subsequent actor test in their native order.
    if (actorBC) actorBC->methods->release(actorBC);
    actorBC = nullptr;
    ActorResourceName resource(lrc::game::PilotResourceName(characterIndex, 1));
    if (resource.value.count <= 0 || resource.value.count == 1) return;
    auto& services = lrc::game::GamePlayerActorServices::Required();
    actorBC = services.Create(resource.text());
    services.Rename(actorBC, "cur_pilot"); //009d0998
    auto* actor = actorBC;
    if (!actor) return;
    actor->methods->setPosition(actor, position);
    actor = actorBC; //004f5b75: callback may change association
    actor->methods->setAngles(actor, angles->x, angles->y, angles->z);
}
std::uint32_t NativeScorePlayer::setActorAnimation(std::int32_t animation) {
    //004f6e64 queries state once. State2 can animate the shop actor; only1
    //bypasses it. Invalid IDs use the real Engine diagnostic owner.
    if (lrc::game::GamePlayerActorServices::Required().state.CurrentState() == 1) return 0;
    auto* actor = actorBC;
    if (!actor) return 0;
    if (animation == 0) return actor->methods->setAnimation(actor, "normal"); //009c3d80
    if (animation == 1) return actor->methods->setAnimation(actor, "posing"); //009d0abc
    auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/game\\GamePlayer.cpp", 0x198);
    diagnostics.FatalImmediate("incorrect setid=%d", animation);
    return 0;
}
void NativeScorePlayer::setShopActorPlacement(const NativeScoreVector* position, const NativeScoreVector* angles) {
    //004f6ed4 includes its own expanded lazy-create/visibility branch. Keep
    //all state queries, including possible state changes during callbacks.
    auto& state = lrc::game::GamePlayerActorServices::Required().state;
    if (state.CurrentState() == 2) return;
    if (state.CurrentState() == 1) return;
    auto* actor = actorBC;
    if (!actor) {
        if (state.CurrentState() != 2) {
            if (state.CurrentState() != 1) {
                actor = actorBC;
                if (!actor) {
                    NativeScoreVector defaultPosition, defaultAngles;
                    lrc::game::PlayerPlacement(&defaultPosition, &defaultAngles);
                    createShopActor(&defaultPosition, &defaultAngles);
                    actor = actorBC;
                }
                if (actor) actor->methods->setVisible(actor, 1);
            } else {
                auto* driver = actorC0;
                if (!driver && liveCar && liveCar->vehicle) {
                    createDriver();
                    driver = actorC0;
                }
                if (driver) driver->methods->setVisible(driver, 1);
            }
        }
        actor = actorBC;
    }
    if (!actor) return;
    actor->methods->setPosition(actor, position);
    actor = actorBC;
    actor->methods->setAngles(actor, angles->x, angles->y, angles->z);
}
