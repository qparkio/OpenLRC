#include "GameActorLeaves.h"
#include "GameActorGraph.h"
#include "GameFoundationBridge.h"
#include <cstring>

extern "C" int __cdecl _purecall();

namespace {
using namespace lrc::game;
namespace foundation = lrc::foundation;
constexpr char graphSource[] = "../..\\prog/engine/anim_v20\\anim_graph.cpp"; //009e2ef8
constexpr char blendSource[] = "../..\\prog/engine/anim_v20\\anim_blend_ctrl.cpp"; //009e1f30
constexpr char objectName[] = "DObject"; //009f8ddc
constexpr char leafName[] = "AnimBlendNodeLeaf"; //009e1ed0
constexpr float leafZero = 0.0f;
constexpr float leafOne = 1.0f;
constexpr double leafEndCorrection = -1.5; //009015b0 and009015b8
constexpr double minimumAnimationSeconds = 0.0001; //009015a0
constexpr double minimumSynchronizationRate = 0.00001; //009015a8
constexpr float degreesPi = 3.1415927410125732421875f; //00901728/38
constexpr float degreesHalfTurn = 180.0f; //0090172c/3c

template<class T> NativeActorReferenceObject* reference(T* value) noexcept {
    return reinterpret_cast<NativeActorReferenceObject*>(value);
}
std::int32_t addWord(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t subtractWord(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
struct LocalString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit LocalString(bool ensureAllocator = false) {
        if (ensureAllocator && !value.allocator)
            value.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
    }
    ~LocalString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    LocalString(const LocalString&) = delete;
};
void concatenateStrings(NativeScoreString& result, const NativeScoreString& first,
                        const NativeScoreString& second) {
    //00795cc4, captured allocator and copy before insertion at the terminator.
    result.capacity = result.count = 0;
    result.characters = nullptr;
    result.allocator = first.allocator;
    if (first.count) {
        auto* storage = static_cast<char*>(result.allocator->methods->allocate(
            result.allocator, static_cast<std::uint32_t>(first.count)));
        const auto bytes = result.allocator->methods->blockSize(result.allocator, storage);
        result.characters = storage;
        if (storage) {
            result.count = first.count;
            result.capacity = static_cast<std::int32_t>(bytes);
            std::memcpy(storage, first.characters, static_cast<std::uint32_t>(first.count));
        }
    }
    if (!result.count) {
        AssignActorString(result, nullptr);
        if (!result.count) return;
    }
    lrc_score_host::insertArray(reinterpret_cast<void**>(&result.characters), &result.capacity,
        &result.count, result.allocator, result.count - 1,
        second.count > 0 ? second.count - 1 : 0, 1, second.characters, 8);
}
void formatLabelString(NativeScoreString& result, const char* format, const char* key) {
    auto* allocator = result.allocator;
    auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
    const auto bytes = allocator->methods->blockSize(allocator, storage); //also NULL
    if (!storage) return;
    result.capacity = static_cast<std::int32_t>(bytes);
    result.count = 1;
    result.characters = storage;
    *storage = 0;
    const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(key));
    lrc_score_host::formatString(&result, 0x80, format, &argument);
}
void readRangeLabels(LocalString& first, LocalString& last,
                     const foundation::DataBlock& block, const char* key) {
    if (key) {
        LocalString defaultFirst;
        formatLabelString(defaultFirst.value, "%s_start", key);
        LocalString defaultLast; //capture009b6a34 after formatting the first string
        formatLabelString(defaultLast.value, "%s_end", key);
        AssignActorString(first.value, block.GetStr("key_start", ActorStringText(defaultFirst.value)));
        AssignActorString(last.value, block.GetStr("key_end", ActorStringText(defaultLast.value)));
    } else {
        AssignActorString(first.value, block.GetStr("key_start", "_undefined_"));
        AssignActorString(last.value, block.GetStr("key_end", "_undefined_"));
    }
}
void readTimer(LocalString& timer, const foundation::DataBlock& block, const char* name,
               bool ownByDefault) {
    if (!block.GetBool("own_timer", ownByDefault)) {
        AssignActorString(timer.value, block.GetStr("timer", "::GlobalTime"));
        return;
    }
    LocalString first;
    if (name) AssignActorString(first.value, name); //NULL leaves the native count0 string
    LocalString suffix;
    AssignActorString(suffix.value, "::timer"); //009e33ec
    LocalString result;
    concatenateStrings(result.value, first.value, suffix.value);
    AssignActorString(timer.value, ActorStringText(result.value));
}

void __fastcall destroyLeaf(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    DestroyNativeActorBlendLeaf(reinterpret_cast<NativeActorBlendLeaf*>(object), flags);
}
void __fastcall destroyAbstractLeaf(NativeActorReferenceObject* object, void*, std::uint32_t flags) {
    DestroyNativeActorLinearController(object, flags); //actual shared005a3b68
}
void __fastcall clearLeaf(NativeActorReferenceObject* object, void*) {
    ClearNativeActorLeafResource(*reinterpret_cast<NativeActorBlendLeaf*>(object));
}
void __fastcall nodeTrace(NativeActorReferenceObject* node, void*) { node->flags |= 1u; }
void __fastcall nodeUntrace(NativeActorReferenceObject* node, void*) { node->flags &= ~1u; }
const char* __fastcall nodeName(NativeActorReferenceObject*, void*) { return objectName; }
const char* __fastcall leafKind(NativeActorReferenceObject*, void*) { return leafName; }
std::uint8_t __fastcall leafClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.leaf || id == c.blendNode; //005a49fc
}
std::uint8_t __fastcall continuousClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.continuous || id == c.leaf || id == c.blendNode; //005a4c4c
}
std::uint8_t __fastcall singleClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.single || id == c.leaf || id == c.blendNode; //005a4ca0
}
std::uint8_t __fastcall stillClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.still || id == c.leaf || id == c.blendNode; //005a4d00
}
std::uint8_t __fastcall parametricClass(NativeActorReferenceObject*, void*, std::uint32_t id) {
    auto& c = GameActorGraphServices::Required().classes;
    return id == c.parametric || id == c.leaf || id == c.blendNode; //005a4d60
}
std::uint32_t __fastcall nodeQuery(NativeActorAnimationNode*, void*, std::uint32_t) { return 0; }
void __fastcall nodeInitialize(NativeActorAnimationNode*, void*, NativeActorAnimationState*) {}
std::uint8_t __fastcall nodeContains(NativeActorAnimationNode* a, void*, NativeActorAnimationState*,
                                   NativeActorAnimationNode* b) { return a == b; }
float __fastcall nodeDuration(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 1.0f; }
float __fastcall timedDuration(NativeActorAnimationNode* node, void*, NativeActorAnimationState*) {
    return reinterpret_cast<NativeActorTimedLeaf*>(node)->seconds; //005a4c44
}
float __fastcall nodeZero(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { return 0.0f; }
float __fastcall phaseZero(NativeActorReferenceObject*, void*) { return 0.0f; }
void __fastcall nodeTime(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) {}
float __fastcall nodeSync(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float time) { return time; }
void __fastcall nodeResume(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::uint8_t) {}
std::uint8_t __fastcall nodeTag(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::int32_t) { return 0; }

// Runtime entries below retain native x87 stack values, control-word changes,
// signed IDIV and field reloads across virtual callbacks. Their instruction
// bodies are transcribed from the original PE; no original image is called.
void __fastcall timedReset(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float);
void __fastcall continuousEvaluate(NativeActorAnimationNode*, void*, NativeActorAnimationState*,
                                  float, NativeActorBlendContext*);

__declspec(naked) void __fastcall timedResume(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::uint8_t) { //005a84b4
    __asm {
        PUSH EDI
        PUSH ESI
        MOV EDI,ECX
        MOV ESI,dword ptr [ESP + 0xc]
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        PUSH 0x1
        PUSH 0x0
        PUSH dword ptr [EDI + 0x44]
        CALL dword ptr [EAX]
        MOVZX EAX,byte ptr [ESP + 0x10]
        TEST EAX,EAX
        JZ leaf_005a84b4_005a84f7
        MOVZX EAX,byte ptr [EDI + 0x5d]
        TEST EAX,EAX
        JZ leaf_005a84b4_005a84f7
        MOV EDX,dword ptr [ESI]
        ADD ESP,-0x8
        MOV EAX,dword ptr [EDI + 0x44]
        MOV dword ptr [ESP],EAX
        MOV ECX,ESI
        FLD dword ptr leafZero
        FADD dword ptr [EDI + 0x58]
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EDX + 0xc]
    leaf_005a84b4_005a84f7:
        POP ESI
        POP EDI
        RET 0x8
    }
}


__declspec(naked) float __fastcall timedTimeToSync(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) { //005a84fc
    __asm {
        PUSH EDI
        PUSH ESI
        SUB ESP,0x20
        MOV ESI,ECX
        MOV ECX,dword ptr [ESP + 0x2c]
        FLD dword ptr leafZero
        FCOM dword ptr [ESI + 0x50]
        FNSTSW AX
        SAHF
        JZ leaf_005a84fc_005a85a4
        FSTP st(0)
        MOV EAX,dword ptr [ECX]
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EAX + 0x8]
        FADD dword ptr [ESP + 0x30]
        MOV EDI,dword ptr [ESI + 0x4c]
        FLD dword ptr [ESI + 0x50]
        FMUL st(1), st(0)
        FXCH
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [ESP + 0x10]
        FLDCW word ptr [ESP]
        MOV EAX,dword ptr [ESP + 0x10]
        CDQ
        IDIV EDI
        MOV ECX,EDX
        ADD ECX,dword ptr [ESI + 0x48]
        FLD dword ptr [ESI + 0x58]
        FMUL st(0), st(1)
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [ESP + 0x10]
        FLDCW word ptr [ESP]
        MOV EAX,dword ptr [ESP + 0x10]
        CDQ
        IDIV EDI
        ADD EDX,dword ptr [ESI + 0x48]
        CMP ECX,EDX
        JG leaf_005a84fc_005a858a
        SUB EDX,ECX
        JMP leaf_005a84fc_005a858e
    leaf_005a84fc_005a858a:
        SUB EDI,ECX
        ADD EDX,EDI
    leaf_005a84fc_005a858e:
        MOV dword ptr [ESP + 0x18],EDX
        FILD dword ptr [ESP + 0x18]
        FDIVRP st(1), st(0)
        FADD dword ptr [ESP + 0x30]
        ADD ESP,0x20
        POP ESI
        POP EDI
        RET 0x8
    leaf_005a84fc_005a85a4:
        ADD ESP,0x20
        POP ESI
        POP EDI
        RET 0x8
    }
}


__declspec(naked) void __fastcall timedInitialize(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { //005a85ac
    __asm {
        PUSH EDI
        PUSH EBX
        MOV EDI,ECX
        MOV EBX,dword ptr [ESP + 0xc]
        MOV EAX,dword ptr [EDI + 0x20]
        TEST EAX,EAX
        JLE leaf_005a85ac_005a85da
        MOV EDX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH EAX
        PUSH dword ptr [EDI + 0x44]
        CALL dword ptr [EDX + 0x14]
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x3f800000
        PUSH dword ptr [EDI + 0x20]
        CALL dword ptr [EAX + 0xc]
        POP EBX
        POP EDI
        RET 0x4
    leaf_005a85ac_005a85da:
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x0
        PUSH dword ptr [EDI + 0x44]
        CALL dword ptr [EAX + 0x14]
        POP EBX
        POP EDI
        RET 0x4
    }
}


__declspec(naked) void __fastcall timedSetNormalized(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) { //005a85ec
    __asm {
        MOV EDX,dword ptr [ECX + 0x44]
        CMP EDX,-0x1
        JZ leaf_005a85ec_005a861d
        MOV EAX,dword ptr [ECX + 0x1c]
        CMP EAX,-0x1
        JZ leaf_005a85ec_005a861d
        FILD dword ptr [ECX + 0x4c]
        MOV EAX,dword ptr [ESP + 0x4]
        MOV EAX,dword ptr [EAX]
        FMUL dword ptr [ESP + 0x8]
        ADD ESP,-0x8
        MOV dword ptr [ESP],EDX
        FDIV dword ptr [ECX + 0x50]
        FSTP dword ptr [ESP + 0x4]
        MOV ECX,dword ptr [ESP + 0xc]
        CALL dword ptr [EAX + 0xc]
    leaf_005a85ec_005a861d:
        RET 0x8
    }
}


__declspec(naked) float __fastcall timedNormalized(NativeActorAnimationNode*, void*, NativeActorAnimationState*) { //005a8620
    __asm {
        PUSH ESI
        SUB ESP,0x20
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 0x44]
        CMP EAX,-0x1
        JZ leaf_005a8620_005a8680
        MOV EDX,dword ptr [ESI + 0x1c]
        CMP EDX,-0x1
        JZ leaf_005a8620_005a8680
        MOV EDX,dword ptr [ESP + 0x28]
        MOV EDX,dword ptr [EDX]
        PUSH EAX
        MOV ECX,dword ptr [ESP + 0x2c]
        CALL dword ptr [EDX + 0x8]
        MOV ECX,dword ptr [ESI + 0x4c]
        FMUL dword ptr [ESI + 0x50]
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [ESP + 0x10]
        FLDCW word ptr [ESP]
        MOV EAX,dword ptr [ESP + 0x10]
        CDQ
        IDIV ECX
        MOV dword ptr [ESP + 0x18],EDX
        FILD dword ptr [ESP + 0x18]
        FILD dword ptr [ESI + 0x4c]
        FDIVP st(1), st(0)
        ADD ESP,0x20
        POP ESI
        RET 0x4
    leaf_005a8620_005a8680:
        FLD dword ptr leafZero
        ADD ESP,0x20
        POP ESI
        RET 0x4
    }
}


__declspec(naked) float __fastcall timedPhase(NativeActorReferenceObject*, void*) { //005a8690
    __asm {
        SUB ESP,0x8
        MOV EAX,dword ptr [ECX + 0x18]
        SUB EAX,dword ptr [ECX + 0x48]
        MOV dword ptr [ESP],EAX
        FILD dword ptr [ESP]
        FILD dword ptr [ECX + 0x4c]
        FDIVP st(1), st(0)
        ADD ESP,0x8
        RET
    }
}


__declspec(naked) std::uint8_t __fastcall timedHasTag(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::int32_t) { //005a86a8
    __asm {
        PUSH EDI
        PUSH ESI
        PUSH EBP
        PUSH EBX
        SUB ESP,0x18
        MOV EBX,ECX
        MOV ESI,dword ptr [EBX + 0x44]
        CMP ESI,-0x1
        JZ leaf_005a86a8_005a8739
        MOV EAX,dword ptr [EBX + 0x1c]
        CMP EAX,-0x1
        JZ leaf_005a86a8_005a8739
        MOV EAX,dword ptr [ESP + 0x30]
        TEST EAX,EAX
        JL leaf_005a86a8_005a8739
        XOR EBP,EBP
        MOV EAX,dword ptr [EBX + 0x38]
        TEST EAX,EAX
        JLE leaf_005a86a8_005a86f8
        MOV ECX,dword ptr [EBX + 0x3c]
        LEA EDI,[EBP + EBP*0x1]
        ADD EDI,EDI
        LEA EDX,[EDI + EDI*0x1]
        ADD EDX,EDI
        MOV EDI,dword ptr [ESP + 0x30]
    leaf_005a86a8_005a86e8:
        CMP EDI,dword ptr [EDX + ECX*0x1 + 0x8]
        JZ leaf_005a86a8_005a8751
        ADD EDX,0xc
        INC EBP
        CMP EBP,EAX
        JL leaf_005a86a8_005a86e8
        XOR EDX,EDX
    leaf_005a86a8_005a86f8:
        CMP EBP,EAX
        JGE leaf_005a86a8_005a8745
        MOV EBX,dword ptr [EBX + 0x3c]
        LEA ESI,[EBP + EBP*0x1]
        ADD ESI,ESI
        LEA ECX,[ESI + ESI*0x1]
        ADD ECX,ESI
        ADD ECX,EBX
        MOV EDI,dword ptr [ESP + 0x30]
        CMP EDI,dword ptr [ECX + 0x8]
        JNZ leaf_005a86a8_005a8739
        MOV EDI,dword ptr [ESP + 0x30]
    leaf_005a86a8_005a8719:
        CMP EDX,dword ptr [ECX]
        JL leaf_005a86a8_005a8722
        CMP EDX,dword ptr [ECX + 0x4]
        JLE leaf_005a86a8_005a8794
    leaf_005a86a8_005a8722:
        INC EBP
        CMP EBP,EAX
        JGE leaf_005a86a8_005a8745
        LEA ESI,[EBP + EBP*0x1]
        ADD ESI,ESI
        LEA ECX,[ESI + ESI*0x1]
        ADD ECX,ESI
        ADD ECX,EBX
        CMP EDI,dword ptr [ECX + 0x8]
        JZ leaf_005a86a8_005a8719
    leaf_005a86a8_005a8739:
        XOR EAX,EAX
        ADD ESP,0x18
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x8
    leaf_005a86a8_005a8745:
        XOR EAX,EAX
        ADD ESP,0x18
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x8
    leaf_005a86a8_005a8751:
        MOV EAX,dword ptr [ESP + 0x2c]
        MOV EDX,dword ptr [EAX]
        PUSH ESI
        MOV ECX,dword ptr [ESP + 0x30]
        CALL dword ptr [EDX + 0x8]
        FLD dword ptr [EBX + 0x50]
        FMULP st(1), st(0)
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [ESP + 0x10]
        FLDCW word ptr [ESP]
        MOV ESI,dword ptr [EBX + 0x4c]
        MOV EAX,dword ptr [ESP + 0x10]
        CDQ
        IDIV ESI
        MOV EAX,dword ptr [EBX + 0x38]
        ADD EDX,dword ptr [EBX + 0x48]
        JMP leaf_005a86a8_005a86f8
    leaf_005a86a8_005a8794:
        MOV EAX,0x1
        ADD ESP,0x18
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x8
    }
}


__declspec(naked) void __fastcall singleEvaluate(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float, NativeActorBlendContext*) { //005a8a20
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0xfffffff8
        PUSH ESI
        PUSH EBX
        SUB ESP,0x8
        MOV ESI,ECX
        MOV EBX,dword ptr [EBP + 0x8]
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EAX + 0x8]
        FSTP dword ptr [ESP]
        FLD dword ptr [ESI + 0x50]
        FABS
        FDIVR qword ptr leafEndCorrection
        FADD dword ptr [ESI + 0x54]
        FLD dword ptr [ESP]
        FCOMPP
        FNSTSW AX
        SAHF
        JBE leaf_005a8a20_005a8abb
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x1
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EAX + 0x4]
        TEST EAX,EAX
        JNZ leaf_005a8a20_005a8abb
        MOV EDX,dword ptr [EBX]
        MOV EAX,0x1
        MOV ECX,EBX
        PUSH EAX
        PUSH EAX
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EDX]
        FLD dword ptr [ESI + 0x50]
        FABS
        MOV EDX,dword ptr [EBX]
        ADD ESP,-0x8
        MOV EAX,dword ptr [ESI + 0x44]
        MOV ECX,EBX
        MOV dword ptr [ESP],EAX
        FDIVR qword ptr leafEndCorrection
        FADD dword ptr [ESI + 0x54]
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EDX + 0xc]
        MOV EDX,dword ptr [EBX]
        XOR EAX,EAX
        MOV ECX,EBX
        PUSH EAX
        PUSH EAX
        PUSH ESI
        PUSH 0x100000
        CALL dword ptr [EDX + 0x38]
        TEST EAX,EAX
        JZ leaf_005a8a20_005a8abb
        CMP EAX,0x1
        JZ leaf_005a8a20_005a8b17
        CMP EAX,0x2
        JZ leaf_005a8a20_005a8ae3
        CMP EAX,0x3
        JZ leaf_005a8a20_005a8ad4
    leaf_005a8a20_005a8abb:
        PUSH dword ptr [EBP + 0x10]
        MOV ECX,ESI
        PUSH dword ptr [EBP + 0xc]
        PUSH EBX
        CALL continuousEvaluate
        ADD ESP,0x8
        POP EBX
        POP ESI
        MOV ESP,EBP
        POP EBP
        RET 0xc
    leaf_005a8a20_005a8ad4:
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x1
        PUSH 0x0
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EAX]
        JMP leaf_005a8a20_005a8abb
    leaf_005a8a20_005a8ae3:
        FLD dword ptr [ESI + 0x50]
        FABS
        MOV EDX,dword ptr [EBX]
        ADD ESP,-0x8
        MOV EAX,dword ptr [ESI + 0x44]
        MOV ECX,EBX
        MOV dword ptr [ESP],EAX
        FDIVR qword ptr leafEndCorrection
        FADD dword ptr [ESI + 0x54]
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EDX + 0xc]
        MOV EDX,dword ptr [EBX]
        MOV EAX,0x1
        MOV ECX,EBX
        PUSH EAX
        PUSH EAX
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EDX]
        JMP leaf_005a8a20_005a8abb
    leaf_005a8a20_005a8b17:
        MOV EDX,dword ptr [EBX]
        ADD ESP,-0x8
        MOV EAX,dword ptr [ESI + 0x44]
        MOV dword ptr [ESP],EAX
        MOV ECX,EBX
        FLD dword ptr [ESP + 0x8]
        FSUB dword ptr [ESI + 0x54]
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EDX + 0xc]
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x1
        PUSH 0x0
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EAX]
        JMP leaf_005a8a20_005a8abb
    }
}


__declspec(naked) void __fastcall continuousEvaluate(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float, NativeActorBlendContext*) { //005a8b44
    __asm {
        PUSH ESI
        PUSH EBX
        SUB ESP,0x1c
        MOV ESI,ECX
        MOV EBX,dword ptr [ESP + 0x28]
        MOV EDX,dword ptr [ESI + 0x44]
        CMP EDX,-0x1
        JZ leaf_005a8b44_005a8c1e
        MOV EAX,dword ptr [ESI + 0x1c]
        CMP EAX,-0x1
        JZ leaf_005a8b44_005a8c1e
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH EDX
        CALL dword ptr [EAX + 0x8]
        FSTP dword ptr [ESP + 0x18]
        MOVZX EAX,byte ptr [ESI + 0x5c]
        TEST EAX,EAX
        JNZ leaf_005a8b44_005a8b80
        FLD dword ptr [ESI + 0x50]
        JMP leaf_005a8b44_005a8be5
    leaf_005a8b44_005a8b80:
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x1
        PUSH dword ptr [ESI + 0x44]
        CALL dword ptr [EAX + 0x4]
        TEST EAX,EAX
        JNZ leaf_005a8b44_005a8be2
        FLD dword ptr [ESI + 0x50]
        FLD st(0)
        FABS
        FDIVR qword ptr leafEndCorrection
        FADD dword ptr [ESI + 0x54]
        FLD dword ptr [ESP + 0x18]
        FCOMPP
        FNSTSW AX
        SAHF
        JBE leaf_005a8b44_005a8be5
        FSTP st(0)
        MOV EDX,dword ptr [EBX]
        XOR EAX,EAX
        MOV ECX,EBX
        PUSH EAX
        PUSH EAX
        PUSH ESI
        PUSH 0x100001
        CALL dword ptr [EDX + 0x38]
        FLD dword ptr [ESP + 0x18]
        MOV EDX,dword ptr [EBX]
        MOV EAX,dword ptr [ESI + 0x44]
        FSUB dword ptr [ESI + 0x54]
        MOV ECX,EBX
        FST dword ptr [ESP + 0x18]
        ADD ESP,-0x8
        MOV dword ptr [ESP],EAX
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EDX + 0xc]
        FLD dword ptr [ESI + 0x50]
        JMP leaf_005a8b44_005a8be5
    leaf_005a8b44_005a8be2:
        FLD dword ptr [ESI + 0x50]
    leaf_005a8b44_005a8be5:
        FLD dword ptr [ESP + 0x18]
        FMULP st(1), st(0)
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [ESP + 0x10]
        FLDCW word ptr [ESP]
        MOV EBX,dword ptr [ESI + 0x4c]
        MOV EAX,dword ptr [ESP + 0x10]
        CDQ
        IDIV EBX
        MOVZX EAX,byte ptr [ESI + 0x25]
        ADD EDX,dword ptr [ESI + 0x48]
        TEST EAX,EAX
        MOV dword ptr [ESI + 0x18],EDX
        JZ leaf_005a8b44_005a8c26
    leaf_005a8b44_005a8c1e:
        ADD ESP,0x1c
        POP EBX
        POP ESI
        RET 0xc
    leaf_005a8b44_005a8c26:
        MOV ECX,dword ptr [ESI + 0x1c]
        MOV EAX,dword ptr [ESP + 0x30]
        MOV EDX,dword ptr [ESP + 0x30]
        FLD dword ptr [EAX + ECX*0x4]
        FADD dword ptr [ESP + 0x2c]
        FSTP dword ptr [EDX + ECX*0x4]
        ADD ESP,0x1c
        POP EBX
        POP ESI
        RET 0xc
    }
}


__declspec(naked) void __fastcall singleReset(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) { //005a8c44
    __asm {
        PUSH ESI
        PUSH EBX
        MOV EBX,ECX
        MOV ESI,dword ptr [ESP + 0xc]
        MOV ECX,EBX
        PUSH dword ptr [ESP + 0x10]
        PUSH ESI
        CALL timedReset
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        PUSH 0x1
        PUSH 0x0
        PUSH dword ptr [EBX + 0x44]
        CALL dword ptr [EAX]
        POP EBX
        POP ESI
        RET 0x8
    }
}


__declspec(naked) void __fastcall timedReset(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float) { //005a8c6c
    __asm {
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0x8]
        MOV EAX,dword ptr [EBP]
        ADD ESP,-0x8
        MOV EDX,dword ptr [ECX + 0x44]
        MOV dword ptr [ESP],EDX
        FLD dword ptr [ECX + 0x58]
        FADD dword ptr [ESP + 0x14]
        MOV ECX,EBP
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EAX + 0xc]
        POP EBP
        RET 0x8
    }
}


__declspec(naked) void __fastcall singleResume(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::uint8_t) { //005a8c94
    __asm {
        PUSH EDI
        PUSH EBX
        MOV EDI,ECX
        MOV EBX,dword ptr [ESP + 0xc]
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x1
        PUSH 0x0
        PUSH dword ptr [EDI + 0x44]
        CALL dword ptr [EAX]
        MOVZX EAX,byte ptr [ESP + 0x10]
        TEST EAX,EAX
        JZ leaf_005a8c94_005a8ccf
        MOV EDX,dword ptr [EBX]
        ADD ESP,-0x8
        MOV EAX,dword ptr [EDI + 0x44]
        MOV dword ptr [ESP],EAX
        MOV ECX,EBX
        FLD dword ptr leafZero
        FADD dword ptr [EDI + 0x58]
        FSTP dword ptr [ESP + 0x4]
        CALL dword ptr [EDX + 0xc]
    leaf_005a8c94_005a8ccf:
        POP EBX
        POP EDI
        RET 0x8
    }
}


__declspec(naked) void __fastcall stillEvaluate(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float, NativeActorBlendContext*) { //005a8de4
    __asm {
        MOV EAX,dword ptr [ESP + 0xc]
        MOV EDX,dword ptr [ECX + 0x1c]
        CMP EDX,-0x1
        JZ leaf_005a8de4_005a8dfd
        FLD dword ptr [EAX + EDX*0x4]
        FADD dword ptr [ESP + 0x8]
        FSTP dword ptr [EAX + EDX*0x4]
        RET 0xc
    leaf_005a8de4_005a8dfd:
        RET 0xc
    }
}


__declspec(naked) void __fastcall parametricEvaluate(NativeActorAnimationNode*, void*, NativeActorAnimationState*, float, NativeActorBlendContext*) { //005a8f34
    __asm {
        PUSH EBX
        SUB ESP,0xc
        MOV EBX,ECX
        MOV EAX,dword ptr [EBX + 0x44]
        CMP EAX,-0x1
        JZ leaf_005a8f34_005a8ffc
        MOV EDX,dword ptr [EBX + 0x1c]
        CMP EDX,-0x1
        JZ leaf_005a8f34_005a8ffc
        MOV EDX,dword ptr [ESP + 0x14]
        MOV EDX,dword ptr [EDX]
        PUSH EAX
        MOV ECX,dword ptr [ESP + 0x18]
        CALL dword ptr [EDX + 0x8]
        FLD dword ptr [EBX + 0x58]
        FMULP st(1), st(0)
        MOVZX EAX,byte ptr [EBX + 0x60]
        FADD dword ptr [EBX + 0x5c]
        TEST EAX,EAX
        FSUB dword ptr [EBX + 0x50]
        FDIV dword ptr [EBX + 0x54]
        JZ leaf_005a8f34_005a8f9a
        FLD st(0)
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        AND EAX,0xfffff3ff
        OR EAX,0x400
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FRNDINT
        FLDCW word ptr [ESP]
        FSUBP st(1), st(0)
        JMP leaf_005a8f34_005a8fc0
    leaf_005a8f34_005a8f9a:
        FLD dword ptr leafZero
        FCOM
        FNSTSW AX
        SAHF
        JBE leaf_005a8f34_005a8fab
        FSTP st(1)
        JMP leaf_005a8f34_005a8fc0
    leaf_005a8f34_005a8fab:
        FSTP st(0)
        FLD dword ptr leafOne
        FCOM
        FNSTSW AX
        SAHF
        FXCH
        JC leaf_005a8f34_005a8fbe
        FST st(1)
    leaf_005a8f34_005a8fbe:
        FSTP st(0)
    leaf_005a8f34_005a8fc0:
        FILD dword ptr [EBX + 0x48]
        MOV EDX,dword ptr [EBX + 0x1c]
        FILD dword ptr [EBX + 0x4c]
        FMULP st(2), st(0)
        FADDP st(1), st(0)
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [EBX + 0x18]
        FLDCW word ptr [ESP]
        MOV EAX,dword ptr [ESP + 0x1c]
        FLD dword ptr [EAX + EDX*0x4]
        FADD dword ptr [ESP + 0x18]
        FSTP dword ptr [EAX + EDX*0x4]
        ADD ESP,0xc
        POP EBX
        RET 0xc
    leaf_005a8f34_005a8ffc:
        ADD ESP,0xc
        POP EBX
        RET 0xc
    }
}


__declspec(naked) std::uint8_t __fastcall parametricHasTag(NativeActorAnimationNode*, void*, NativeActorAnimationState*, std::int32_t) { //005a9004
    __asm {
        PUSH EDI
        PUSH ESI
        PUSH EBP
        PUSH EBX
        SUB ESP,0x18
        MOV EBX,ECX
        MOV EDI,dword ptr [EBX + 0x44]
        CMP EDI,-0x1
        JZ leaf_005a9004_005a909d
        MOV EAX,dword ptr [EBX + 0x1c]
        CMP EAX,-0x1
        JZ leaf_005a9004_005a909d
        MOV EAX,dword ptr [ESP + 0x30]
        TEST EAX,EAX
        JL leaf_005a9004_005a909d
        XOR EBP,EBP
        MOV EAX,dword ptr [EBX + 0x38]
        TEST EAX,EAX
        JLE leaf_005a9004_005a9058
        MOV ECX,dword ptr [EBX + 0x3c]
        LEA ESI,[EBP + EBP*0x1]
        ADD ESI,ESI
        LEA EDX,[ESI + ESI*0x1]
        ADD EDX,ESI
        MOV ESI,dword ptr [ESP + 0x30]
    leaf_005a9004_005a9048:
        CMP ESI,dword ptr [EDX + ECX*0x1 + 0x8]
        JZ leaf_005a9004_005a90b5
        ADD EDX,0xc
        INC EBP
        CMP EBP,EAX
        JL leaf_005a9004_005a9048
        XOR ESI,ESI
    leaf_005a9004_005a9058:
        CMP EBP,EAX
        JGE leaf_005a9004_005a90a9
        MOV ECX,dword ptr [EBX + 0x3c]
        LEA EBX,[EBP + EBP*0x1]
        ADD EBX,EBX
        LEA EDX,[EBX + EBX*0x1]
        ADD EDX,EBX
        ADD EDX,ECX
        MOV EDI,dword ptr [ESP + 0x30]
        CMP EDI,dword ptr [EDX + 0x8]
        JNZ leaf_005a9004_005a909d
        MOV EDI,dword ptr [ESP + 0x30]
    leaf_005a9004_005a9079:
        CMP ESI,dword ptr [EDX]
        JL leaf_005a9004_005a9086
        CMP ESI,dword ptr [EDX + 0x4]
        JLE leaf_005a9004_005a9124
    leaf_005a9004_005a9086:
        INC EBP
        CMP EBP,EAX
        JGE leaf_005a9004_005a90a9
        LEA EBX,[EBP + EBP*0x1]
        ADD EBX,EBX
        LEA EDX,[EBX + EBX*0x1]
        ADD EDX,EBX
        ADD EDX,ECX
        CMP EDI,dword ptr [EDX + 0x8]
        JZ leaf_005a9004_005a9079
    leaf_005a9004_005a909d:
        XOR EAX,EAX
        ADD ESP,0x18
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x8
    leaf_005a9004_005a90a9:
        XOR EAX,EAX
        ADD ESP,0x18
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x8
    leaf_005a9004_005a90b5:
        MOV EAX,dword ptr [ESP + 0x2c]
        MOV EDX,dword ptr [EAX]
        PUSH EDI
        MOV ECX,dword ptr [ESP + 0x30]
        CALL dword ptr [EDX + 0x8]
        FLD dword ptr [EBX + 0x50]
        FSUBP st(1), st(0)
        FLD dword ptr leafZero
        FCOM
        FNSTSW AX
        SAHF
        FLD dword ptr [EBX + 0x54]
        JBE leaf_005a9004_005a90de
        FSTP st(2)
        FXCH
        JMP leaf_005a9004_005a90ef
    leaf_005a9004_005a90de:
        FSTP st(1)
        FCOM
        FNSTSW AX
        SAHF
        FLD st(0)
        FXCH st(2)
        JC leaf_005a9004_005a90ed
        FST st(2)
    leaf_005a9004_005a90ed:
        FSTP st(0)
    leaf_005a9004_005a90ef:
        FILD dword ptr [EBX + 0x48]
        FXCH
        FDIVP st(2), st(0)
        FILD dword ptr [EBX + 0x4c]
        FMULP st(2), st(0)
        FADDP st(1), st(0)
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP + 0x8],EAX
        FLDCW word ptr [ESP + 0x8]
        FISTP dword ptr [ESP + 0x10]
        FLDCW word ptr [ESP]
        MOV ESI,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [EBX + 0x38]
        JMP leaf_005a9004_005a9058
    leaf_005a9004_005a9124:
        MOV EAX,0x1
        ADD ESP,0x18
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x8
    }
}

NativeActorAnimationLeafMethods baseLeafMethods() {
    NativeActorAnimationLeafMethods m{};
    m.node.reference = {
        reinterpret_cast<decltype(NativeActorReferenceMethods::destroy)>(&destroyAbstractLeaf),
        {reinterpret_cast<std::uintptr_t>(&clearLeaf), reinterpret_cast<std::uintptr_t>(&nodeTrace),
         reinterpret_cast<std::uintptr_t>(&nodeUntrace)},
        reinterpret_cast<decltype(NativeActorReferenceMethods::isClass)>(&leafClass),
        reinterpret_cast<decltype(NativeActorReferenceMethods::className)>(&nodeName)
    };
    m.node.query18 = reinterpret_cast<decltype(m.node.query18)>(&nodeQuery);
    m.node.evaluate = reinterpret_cast<decltype(m.node.evaluate)>(&_purecall);
    m.node.initialize = reinterpret_cast<decltype(m.node.initialize)>(&_purecall);
    m.node.contains = reinterpret_cast<decltype(m.node.contains)>(&nodeContains);
    m.node.duration = reinterpret_cast<decltype(m.node.duration)>(&nodeDuration);
    m.node.setNormalizedTime = reinterpret_cast<decltype(m.node.setNormalizedTime)>(&nodeTime);
    m.node.normalizedTime = reinterpret_cast<decltype(m.node.normalizedTime)>(&nodeZero);
    m.node.resetTime = reinterpret_cast<decltype(m.node.resetTime)>(&nodeTime);
    m.node.timeToSync = reinterpret_cast<decltype(m.node.timeToSync)>(&nodeSync);
    m.node.resume = reinterpret_cast<decltype(m.node.resume)>(&nodeResume);
    m.node.hasTag = reinterpret_cast<decltype(m.node.hasTag)>(&nodeTag);
    m.leafKind = reinterpret_cast<decltype(m.leafKind)>(&leafKind);
    m.currentPhase = reinterpret_cast<decltype(m.currentPhase)>(&phaseZero);
    return m;
}
NativeActorAnimationLeafMethods timedLeafMethods(bool single) {
    auto m = baseLeafMethods();
    m.node.reference.destroy = reinterpret_cast<decltype(m.node.reference.destroy)>(&destroyLeaf);
    m.node.reference.isClass = reinterpret_cast<decltype(m.node.reference.isClass)>(single ? &singleClass : &continuousClass);
    m.node.evaluate = reinterpret_cast<decltype(m.node.evaluate)>(single ? &singleEvaluate : &continuousEvaluate);
    m.node.initialize = reinterpret_cast<decltype(m.node.initialize)>(&timedInitialize);
    m.node.duration = reinterpret_cast<decltype(m.node.duration)>(&timedDuration);
    m.node.setNormalizedTime = reinterpret_cast<decltype(m.node.setNormalizedTime)>(&timedSetNormalized);
    m.node.normalizedTime = reinterpret_cast<decltype(m.node.normalizedTime)>(&timedNormalized);
    m.node.resetTime = reinterpret_cast<decltype(m.node.resetTime)>(single ? &singleReset : &timedReset);
    m.node.timeToSync = reinterpret_cast<decltype(m.node.timeToSync)>(&timedTimeToSync);
    m.node.resume = reinterpret_cast<decltype(m.node.resume)>(single ? &singleResume : &timedResume);
    m.node.hasTag = reinterpret_cast<decltype(m.node.hasTag)>(&timedHasTag);
    m.currentPhase = reinterpret_cast<decltype(m.currentPhase)>(&timedPhase);
    return m;
}
NativeActorAnimationLeafMethods untimedLeafMethods(bool parametric) {
    auto m = baseLeafMethods();
    m.node.reference.destroy = reinterpret_cast<decltype(m.node.reference.destroy)>(&destroyLeaf);
    m.node.reference.isClass = reinterpret_cast<decltype(m.node.reference.isClass)>(parametric ? &parametricClass : &stillClass);
    m.node.evaluate = reinterpret_cast<decltype(m.node.evaluate)>(parametric ? &parametricEvaluate : &stillEvaluate);
    m.node.initialize = reinterpret_cast<decltype(m.node.initialize)>(&nodeInitialize);
    m.node.duration = reinterpret_cast<decltype(m.node.duration)>(&nodeZero);
    if (parametric) m.node.hasTag = reinterpret_cast<decltype(m.node.hasTag)>(&parametricHasTag);
    return m;
}
const NativeActorAnimationLeafMethods abstractLeafMethods = baseLeafMethods(); //009e1920
const NativeActorAnimationLeafMethods continuousMethods = timedLeafMethods(false); //009e1d40
const NativeActorAnimationLeafMethods singleMethods = timedLeafMethods(true); //009e1da0
const NativeActorAnimationLeafMethods stillMethods = untimedLeafMethods(false); //009e1e00
const NativeActorAnimationLeafMethods parametricMethods = untimedLeafMethods(true); //009e1e60

void constructLeaf(NativeActorBlendLeaf& leaf, NativeActorAnimationGraph& graph,
                   NativeActorAnimationResource* resource, std::int32_t initialTick) {
    ConstructActorReference(*reference(&leaf)); //00687ed4 registers the native object
    //The intermediate baseBlend table009e18c0 is replaced by009e1920 before
    //any resource AddRef callback; both contain the same DObject prefix.
    leaf.node.methods = &abstractLeafMethods.node;
    leaf.resource = resource;
    if (resource) AddActorReference(reference(resource));
    leaf.graph = &graph; //assigned only after the preceding AddRef
    leaf.playbackRate = 0.0f;
    leaf.currentTick = initialTick;
    leaf.timeScaleParameter = -1;
    leaf.disableOriginVelocity = leaf.additive = 0;
    leaf.addedMovement.x = leaf.addedMovement.y = leaf.addedMovement.z = 0.0f;
    leaf.tags.initialize(lrc_score_host::scoreAllocator);
    leaf.weightSlot = RegisterNativeActorLeafContext(*leaf.graph, &leaf);
}
void setTimeScale(NativeActorBlendLeaf& leaf, const char* name) {
    leaf.timeScaleParameter = name ? AddActorGraphParameter(*leaf.graph, name, 1) : -1; //005a4db4
}
float angleRadians(float angle) {
    float value;
    __asm {
        fld angle
        fmul degreesPi
        fdiv degreesHalfTurn
        fstp value
    }
    return value;
}
void commonMovement(float distance, float horizontal, float vertical, NativeScoreVector* out) {
    //005b3cd4..3cfb, retain the original FSINCOS stack choreography.
    __asm {
        fld distance
        fld horizontal
        fsincos
        fld vertical
        fsincos
        fmul st(0), st(2)
        fmulp st(3), st(0)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(3)
        fmulp st(2), st(0)
        mov eax, out
        fstp dword ptr [eax]
        fxch st(1)
        fstp dword ptr [eax+4]
        fstp dword ptr [eax+8]
    }
}
void timedMovement(float distance, float horizontal, float vertical, float seconds,
                   NativeScoreVector* out) {
    //005b48fa..4930 differs from the common/static movement path.
    __asm {
        fld distance
        fld horizontal
        fsincos
        fld vertical
        fsincos
        fmul st(0), st(2)
        fmulp st(3), st(0)
        fxch st(3)
        fdiv seconds
        fmul st(0), st(1)
        fmul st(0), st(3)
        fmulp st(2), st(0)
        mov eax, out
        fstp dword ptr [eax]
        fxch st(1)
        fstp dword ptr [eax+4]
        fstp dword ptr [eax+8]
    }
}
std::int32_t relativeTick(std::int32_t first, std::int32_t last, float alpha) {
    std::uint16_t originalControl, truncatedControl;
    std::int32_t result;
    __asm {
        fld alpha
        fild last
        fmul st(0), st(1)
        fild first
        fxch st(2)
        fsubr leafOne
        fmulp st(2), st(0)
        faddp st(1), st(0)
        fnstcw originalControl
        mov ax, originalControl
        or ax, 0xc00
        mov truncatedControl, ax
        fldcw truncatedControl
        fistp result
        fldcw originalControl
    }
    return result;
}
struct ActorSortSpan {
    std::uint8_t* bytes;
    std::uint32_t stride;
    NativeActorSortCompare compare;
    std::uint8_t* At(std::int32_t index) const { return bytes + static_cast<std::uint32_t>(index) * stride; }
};
void swapActorSortBytes(ActorSortSpan* records, std::int32_t a, std::int32_t b) {
    if (a == b) return;
    auto* first = records->At(a);
    auto* last = records->At(b);
    for (std::uint32_t i = 0; i < records->stride; ++i) {
        const auto value = first[i]; first[i] = last[i]; last[i] = value;
    }
}

void shortSortActorRecords(ActorSortSpan* records, std::int32_t lo, std::int32_t hi) {
    //007c01a0: the maximum record is exchanged with hi, including equal keys.
    while (hi > lo) {
        auto maximum = lo;
        for (auto at = lo + 1; at <= hi; ++at)
            if (records->compare(records->At(at), records->At(maximum)) > 0) maximum = at;
        swapActorSortBytes(records, maximum, hi);
        --hi;
    }
}
void sortActorRecords(ActorSortSpan* records, std::uint32_t count) {
    //007c0210's old CRT qsort. EngineSortRecords00795360 and current CRT
    //qsort use other partitions and must not replace this equal-key order.
    if (count < 2) return;
    std::int32_t lows[30], highs[30], depth = 0;
    std::int32_t lo = 0, hi = static_cast<std::int32_t>(count - 1);
restart:
    while (static_cast<std::uint32_t>(hi - lo + 1) > 8u) {
        auto pivot = lo + ((hi - lo + 1) >> 1);
        if (records->compare(records->At(lo), records->At(pivot)) > 0) swapActorSortBytes(records, lo, pivot);
        if (records->compare(records->At(lo), records->At(hi)) > 0) swapActorSortBytes(records, lo, hi);
        if (records->compare(records->At(pivot), records->At(hi)) > 0) swapActorSortBytes(records, pivot, hi);
        auto left = lo, right = hi;
partition:
        if (left < pivot) {
            do {
                ++left;
                if (left >= pivot) goto scanAfterPivot;
            } while (records->compare(records->At(left), records->At(pivot)) <= 0);
            if (left >= pivot) goto scanAfterPivot;
        } else {
scanAfterPivot:
            do {
                ++left;
                if (left > hi) break;
            } while (records->compare(records->At(left), records->At(pivot)) <= 0);
        }
        do {
            --right;
            if (right <= pivot) break;
        } while (records->compare(records->At(right), records->At(pivot)) > 0);
        if (left <= right) {
            swapActorSortBytes(records, left, right);
            if (pivot == right) pivot = left;
            goto partition;
        }
        ++right;
        if (pivot < right) {
            do {
                --right;
                if (right <= pivot) goto scanBeforePivot;
            } while (records->compare(records->At(right), records->At(pivot)) == 0);
            if (right <= pivot) goto scanBeforePivot;
        } else {
scanBeforePivot:
            do {
                --right;
                if (right <= lo) break;
            } while (records->compare(records->At(right), records->At(pivot)) == 0);
        }
        if (right - lo >= hi - left) {
            if (lo < right) { lows[depth] = lo; highs[depth++] = right; }
            lo = left;
            if (hi <= left) goto pop;
        } else {
            if (left < hi) { lows[depth] = left; highs[depth++] = hi; }
            hi = right;
            if (right <= lo) goto pop;
        }
    }
    shortSortActorRecords(records, lo, hi);
pop:
    if (--depth < 0) return;
    lo = lows[depth]; hi = highs[depth];
    goto restart;
}
std::int32_t __cdecl compareTags(const void* a, const void* b) {
    return subtractWord(static_cast<const NativeActorLeafTag*>(a)->tag,
                        static_cast<const NativeActorLeafTag*>(b)->tag); //005a507c, wrapping SUB
}
void sortTags(NativeActorLeafTag* records, std::uint32_t count) {
    SortNativeActorRecords(records, count, sizeof(NativeActorLeafTag), &compareTags);
}

} //namespace

namespace lrc::game {
void SortNativeActorRecords(void* entries, std::uint32_t count, std::uint32_t stride,
                            NativeActorSortCompare compare) {
    ActorSortSpan span{static_cast<std::uint8_t*>(entries), stride, compare};
    sortActorRecords(&span, count);
}

std::int32_t RegisterNativeActorLeafContext(NativeActorAnimationGraph& graph, NativeActorBlendLeaf* leaf) {
    auto& table = graph.contextOwners;
    *reinterpret_cast<std::uint8_t*>(&graph.contextFlag) = 0; //005aa25b writes only the low byte
    const auto capturedCount = table.count;
    auto* capturedEntries = table.entries;
    auto at = 0;
    for (; at < capturedCount; ++at) if (!capturedEntries[at]) break;
    auto* value = reference(leaf);
    if (at < capturedCount) {
        if (value) AddActorReference(value); //temporary Ptr
        auto* old = capturedEntries[at]; //captured table, read AFTER temporary AddRef
        capturedEntries[at] = value;
        if (value) AddActorReference(value); //stored Ptr
        if (old) ReleaseActorReference(old);
        if (value) ReleaseActorReference(value);
        return at;
    }
    const auto needed = addWord(capturedCount, 1);
    if (needed > table.capacity) {
        const auto requested = (addWord(needed, 15) / 16) * 16;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeActorReferenceObject**>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(requested) * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement); //also NULL
        if (!replacement) {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 4, &value, 16);
            if (at >= 0 && table.entries[at]) AddActorReference(table.entries[at]);
            return at;
        }
        table.capacity = static_cast<std::int32_t>(bytes >> 2);
        table.entries = replacement;
        at = table.count; //live count after allocator callbacks
    } else at = capturedCount;
    table.entries[at] = value;
    ++table.count;
    if (at >= 0 && table.entries[at]) AddActorReference(table.entries[at]);
    return at;
}
void RemoveNativeActorLeafContext(NativeActorAnimationGraph& graph, std::int32_t id,
                                  NativeActorBlendLeaf* leaf) {
    auto& table = graph.contextOwners;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    if (id < 0 || id >= table.count) {
        diagnostics.SetContext(graphSource, 0xba);
        diagnostics.FatalImmediate("invalid id=%d, n=%p (bnl.count=%d)", id, leaf, table.count);
        return; //native return if the diagnostic callback returns
    }
    auto* entries = table.entries;
    auto* old = entries[id];
    if (old && old != reference(leaf)) {
        diagnostics.SetContext(graphSource, 0xbe);
        diagnostics.FatalImmediate("invalid id=%d, n=%p (bnl[%d]=%p)", id, leaf, id, table.entries[id]);
        return;
    }
    entries[id] = nullptr; //clear BEFORE Release; contextFlag is not changed here
    if (old) ReleaseActorReference(old);
}
void ClearNativeActorLeafResource(NativeActorBlendLeaf& leaf) {
    if (!leaf.resource) return; //005a478c
    auto* old = leaf.resource;
    leaf.resource = nullptr;
    ReleaseActorReference(reference(old));
}
void DestroyNativeActorBlendLeaf(NativeActorBlendLeaf* leaf, std::uint32_t flags) {
    leaf->node.methods = &abstractLeafMethods.node; //005a46e2 before callbacks
    ClearNativeActorLeafResource(*leaf);
    if (leaf->weightSlot != -1) {
        RemoveNativeActorLeafContext(*leaf->graph, leaf->weightSlot, leaf);
        leaf->weightSlot = -1; //after RemoveContext
    }
    if (leaf->tags.entries) leaf->tags.allocator->methods->release(leaf->tags.allocator, leaf->tags.entries);
    auto* old = leaf->resource; //a tags free callback can have repopulated this field
    leaf->resource = nullptr;
    if (old) ReleaseActorReference(reference(old));
    DestroyActorReference(*reference(leaf));
    if (flags & 1u) lrc_score_host::releaseAnyMemory(leaf);
}
NativeActorTimedLeaf* ConstructNativeActorContinuousLeaf(NativeActorTimedLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, const char* timer) {
    constructLeaf(value->leaf, graph, resource, 0); //005a88f8
    value->leaf.node.methods = &continuousMethods.node;
    value->parameter = AddActorGraphParameter(graph, timer, 3);
    value->firstTick = 0; value->tickSpan = 1;
    value->rate = value->synchronizationTime = value->seconds = 0.0f;
    value->endNotification = value->rewindOnResume = 0;
    return value;
}
NativeActorTimedLeaf* ConstructNativeActorSingleLeaf(NativeActorTimedLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, const char* timer) {
    ConstructNativeActorContinuousLeaf(value, graph, resource, timer);
    value->leaf.node.methods = &singleMethods.node; //005a88d0, only after full continuous ctor
    return value;
}
NativeActorBlendLeaf* ConstructNativeActorStillLeaf(NativeActorBlendLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, std::int32_t tick) {
    constructLeaf(*value, graph, resource, tick); //005a8cf8 registers with abstract table
    value->node.methods = &stillMethods.node; //005a8cd4 wrapper installs derived table last
    return value;
}
NativeActorParametricLeaf* ConstructNativeActorParametricLeaf(NativeActorParametricLeaf* value,
    NativeActorAnimationGraph& graph, NativeActorAnimationResource* resource, const char* parameter) {
    constructLeaf(value->leaf, graph, resource, 0); //005a8e00
    value->leaf.node.methods = &parametricMethods.node;
    value->looping = 0; //before parameter registration
    value->parameter = AddActorGraphParameter(graph, parameter, 1);
    value->multiplier = 1.0f; value->offset = 0.0f;
    value->parameterStart = 0.0f; value->parameterSpan = 1.0f;
    value->firstTick = 0; value->tickSpan = 1;
    return value;
}

void SetNativeActorTimedLeafRange(NativeActorTimedLeaf& leaf, std::int32_t first,
                                 std::int32_t last, float seconds) {
    //005a87e4: JC includes NaN, and the native diagnostic uses shutdown1.
    if (!(seconds >= minimumAnimationSeconds)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(blendSource, 0xc4);
        diagnostics.FatalWithShutdown("incorrect anim time=%.5f", static_cast<double>(seconds));
    }
    leaf.seconds = seconds;
    leaf.firstTick = first;
    const auto difference = subtractWord(last, first);
    leaf.tickSpan = addWord(difference, difference > 0 ? 1 : -1);
    auto* value = &leaf;
    __asm {
        mov eax, value
        fild dword ptr [eax+0x4c]
        fdiv seconds
        fst dword ptr [eax+0x50]
        mov edx, first
        mov dword ptr [eax+0x18], edx
        fstp dword ptr [eax+0x14]
    }
}
void SetNativeActorTimedLeafRange(NativeActorTimedLeaf& leaf, const char* first,
                                 const char* last, float seconds) {
    if (!leaf.leaf.resource) return; //005a87a4
    const auto start = FindNativeActorAnimationLabel(*leaf.leaf.resource, first, 1);
    const auto end = FindNativeActorAnimationLabel(*leaf.leaf.resource, last, 1); //live resource after callback
    SetNativeActorTimedLeafRange(leaf, start, end, seconds);
}
void SetNativeActorTimedLeafSync(NativeActorTimedLeaf& leaf, const char* name) {
    if (!leaf.leaf.resource) return; //005a8860
    const auto tick = FindNativeActorAnimationLabel(*leaf.leaf.resource, name, 1);
    auto* value = &leaf;
    __asm {
        mov esi, value
        fld dword ptr [esi+0x50]
        fld st(0)
        fabs
        fcomp minimumSynchronizationRate
        fnstsw ax
        sahf
        jnc sync_nonzero
        fstp st(0)
        mov dword ptr [esi+0x58], 0
        jmp sync_done
sync_nonzero:
        mov eax, tick
        sub eax, dword ptr [esi+0x48]
        push eax
        fild dword ptr [esp]
        add esp, 4
        fdivrp st(1), st(0)
        fstp dword ptr [esi+0x58]
sync_done:
    }
}
void SetNativeActorParametricLeafRange(NativeActorParametricLeaf& leaf, std::int32_t first,
    std::int32_t last, float parameterStart, float parameterEnd) {
    leaf.firstTick = first; //005a9178
    const auto difference = subtractWord(last, first);
    leaf.tickSpan = addWord(difference, difference > 0 ? 1 : -1);
    leaf.parameterStart = parameterStart;
    auto* value = &leaf;
    __asm {
        fld parameterStart
        fld parameterEnd
        fsubrp st(1), st(0)
        mov eax, value
        fstp dword ptr [eax+0x54]
    }
}
void SetNativeActorParametricLeafRange(NativeActorParametricLeaf& leaf, const char* first,
    const char* last, float parameterStart, float parameterEnd) {
    if (!leaf.leaf.resource) return; //005a9134
    const auto start = FindNativeActorAnimationLabel(*leaf.leaf.resource, first, 1);
    const auto end = FindNativeActorAnimationLabel(*leaf.leaf.resource, last, 1);
    SetNativeActorParametricLeafRange(leaf, start, end, parameterStart, parameterEnd);
}
void SetNativeActorLeafTags(NativeActorBlendLeaf& leaf, const foundation::DataBlock* block) {
    //005a4ddc, free then reset (the release callback sees the old table).
    if (leaf.tags.entries) leaf.tags.allocator->methods->release(leaf.tags.allocator, leaf.tags.entries);
    leaf.tags.entries = nullptr;
    leaf.tags.count = leaf.tags.capacity = 0;
    if (!block) return;
    std::int32_t namedCount = 0;
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* child = block->GetBlock(at);
        if (!child) continue;
        const auto* name = child->BlockName();
        if (!name) continue;
        AddNativeGameName(leaf.graph->nodeNames, name);
        ++namedCount; //even when AddName returns-1
    }
    if (leaf.tags.capacity < namedCount) {
        auto* allocator = leaf.tags.allocator;
        auto* entries = static_cast<NativeActorLeafTag*>(allocator->methods->reallocate(
            allocator, leaf.tags.entries, static_cast<std::uint32_t>(namedCount) * 12u));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (entries) {
            leaf.tags.count = namedCount;
            leaf.tags.capacity = static_cast<std::int32_t>(bytes / 12u);
            leaf.tags.entries = entries;
        }
    } else leaf.tags.count = namedCount;
    std::int32_t filled = 0;
    for (std::int32_t at = 0; at < block->BlockCount(); ++at) {
        const auto* child = block->GetBlock(at); //second pass has no null-child guard in native
        const auto* name = child->BlockName();
        const auto* firstName = child->GetStr("start", nullptr);
        const auto* lastName = child->GetStr("end", nullptr);
        if (!name || !firstName || !lastName) continue;
        const auto tag = FindNativeGameName(leaf.graph->nodeNames, name);
        if (tag == -1) continue;
        leaf.tags.entries[filled].tag = tag; //before either required label lookup
        const auto first = FindNativeActorAnimationLabel(*leaf.resource, firstName, 1);
        const auto last = FindNativeActorAnimationLabel(*leaf.resource, lastName, 1);
        const auto relativeFirst = child->GetReal("relative_start", 0.0f);
        auto* targetFirst = leaf.tags.entries + filled; //reload after the getter
        targetFirst->first = relativeTick(first, last, relativeFirst);
        const auto relativeLast = child->GetReal("relative_end", 1.0f);
        auto* targetLast = leaf.tags.entries + filled;
        targetLast->last = relativeTick(first, last, relativeLast);
        ++filled;
    }
    //The original count is namedCount rather than filled. Skipped child rows
    //remain uninitialized, and old CRT qsort includes them. Do not zero them.
    sortTags(leaf.tags.entries, static_cast<std::uint32_t>(leaf.tags.count));
}
void ConfigureNativeActorLeafMovement(NativeActorBlendLeaf& leaf,
                                      const foundation::DataBlock& block) {
    leaf.disableOriginVelocity = block.GetBool("disable_origin_vel", 0); //005b3c40
    const auto horizontal = angleRadians(block.GetReal("addMoveDirH", 0.0f));
    const auto vertical = angleRadians(block.GetReal("addMoveDirV", 0.0f));
    const auto distance = block.GetReal("addMoveDist", 0.0f);
    std::uint8_t skip;
    __asm {
        fld distance
        fcomp leafZero
        fnstsw ax
        sahf
        setz skip //zero OR unordered: JZ005b3d19
    }
    if (skip) return;
    NativeScoreVector movement;
    commonMovement(distance, horizontal, vertical, &movement);
    std::memcpy(&leaf.addedMovement, &movement, sizeof(movement)); //005a5064 raw float words
}
void ConfigureNativeActorTimedLeaf(NativeActorTimedLeaf& leaf,
                                   const foundation::DataBlock& block) {
    leaf.leaf.disableOriginVelocity = block.GetBool("disable_origin_vel", 0); //005b4378
    const auto* name = block.GetStr("name", nullptr);
    const auto* key = block.GetStr("key", name);
    LocalString first(true);
    LocalString last(true);
    readRangeLabels(first, last, block, key);
    const auto start = block.GetInt("start", -1);
    const auto end = block.GetInt("end", -1);
    const auto seconds = block.GetReal("time", 1.0f); //captured float32 before callbacks
    if (start < 0 || end < 0) {
        SetNativeActorTimedLeafRange(leaf, ActorStringText(first.value), ActorStringText(last.value), seconds);
        SetNativeActorTimedLeafSync(leaf, block.GetStr("sync_time", ActorStringText(first.value)));
    } else SetNativeActorTimedLeafRange(leaf, start, end, seconds);
    const auto labelsId = block.FindName("labels");
    SetNativeActorLeafTags(leaf.leaf, block.FindNextBlock(labelsId, -1)); //-1 also matches unnamed children
    leaf.leaf.additive = block.GetBool("additive", 0);
    if (seconds > 0.0f) { //005b4881 JBE, NaN skips this branch
        const auto horizontal = angleRadians(block.GetReal("addMoveDirH", 0.0f));
        const auto vertical = angleRadians(block.GetReal("addMoveDirV", 0.0f));
        const auto distance = block.GetReal("addMoveDist", 0.0f);
        NativeScoreVector movement;
        timedMovement(distance, horizontal, vertical, seconds, &movement);
        std::memcpy(&leaf.leaf.addedMovement, &movement, sizeof(movement));
    }
}
void CreateNativeActorStillLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                               NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b3d24
    const auto* key = block.GetStr("key", name);
    auto tick = block.GetInt("start", -1);
    if (tick < 0) tick = FindNativeActorAnimationLabel(*resource, key, 1); //native resource has no null guard
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorBlendLeaf*>(memory->methods->allocate(memory, 0x44));
    if (leaf) ConstructNativeActorStillLeaf(leaf, graph, resource, tick);
    ConfigureNativeActorLeafMovement(*leaf, block); //native OOM path also dereferences NULL
    if (name) RegisterNativeActorGraphNode(graph, &leaf->node, name);
}
void CreateNativeActorSingleLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                                NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b3e3c
    LocalString timer(true);
    readTimer(timer, block, name, true);
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorTimedLeaf*>(memory->methods->allocate(memory, 0x60));
    if (leaf) ConstructNativeActorSingleLeaf(leaf, graph, resource, ActorStringText(timer.value));
    ConfigureNativeActorTimedLeaf(*leaf, block);
    if (name) RegisterNativeActorGraphNode(graph, &leaf->leaf.node, name);
}
void CreateNativeActorContinuousLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                                    NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b4dc4
    LocalString timer(true);
    readTimer(timer, block, name, false);
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorTimedLeaf*>(memory->methods->allocate(memory, 0x60));
    if (leaf) ConstructNativeActorContinuousLeaf(leaf, graph, resource, ActorStringText(timer.value));
    ConfigureNativeActorTimedLeaf(*leaf, block);
    leaf->endNotification = block.GetBool("eoa_irq", 0); //005a88b8
    leaf->rewindOnResume = block.GetBool("rewind", 1); //005a88c4
    setTimeScale(leaf->leaf, block.GetStr("timeScaleParam", nullptr));
    if (name) RegisterNativeActorGraphNode(graph, &leaf->leaf.node, name);
}
void CreateNativeActorParametricLeaf(NativeActorAnimationGraph& graph, const foundation::DataBlock& block,
                                    NativeActorAnimationResource* resource) {
    const auto* name = block.GetStr("name", nullptr); //005b3240
    const auto* key = block.GetStr("key", name);
    const auto* parameter = block.GetStr("varname", nullptr);
    if (!parameter) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(graphSource, 0x364);
        diagnostics.FatalImmediate("not found 'varname' param");
        return;
    }
    auto* memory = lrc_score_host::temporaryAllocator;
    auto* leaf = static_cast<NativeActorParametricLeaf*>(memory->methods->allocate(memory, 0x64));
    if (leaf) ConstructNativeActorParametricLeaf(leaf, graph, resource, parameter);
    LocalString first(true);
    LocalString last(true);
    readRangeLabels(first, last, block, key);
    const auto parameterStart = block.GetReal("p_start", 0.0f);
    const auto parameterEnd = block.GetReal("p_end", 1.0f);
    SetNativeActorParametricLeafRange(*leaf, ActorStringText(first.value), ActorStringText(last.value),
                                    parameterStart, parameterEnd);
    leaf->looping = block.GetBool("looping", 0); //005a91c0
    ConfigureNativeActorLeafMovement(leaf->leaf, block);
    const auto multiplier = block.GetReal("mulk", 1.0f);
    const auto offset = block.GetReal("addk", 0.0f);
    leaf->multiplier = multiplier; leaf->offset = offset; //005a91ac stores raw float32 words
    if (name) RegisterNativeActorGraphNode(graph, &leaf->leaf.node, name);
}
} //namespace lrc::game
