#include "ScoreRotationModifiers.h"
#include "ScoreModifierNames.h"
#include "ScoreGameplayContext.h"
#include <cmath>
#include <cstring>

namespace {

std::int32_t __fastcall extremeChannel(const ScoreModifier*, void*) { return 2; } // 00803f64
void __fastcall destroySimple(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
const char* __fastcall skidName(const ScoreModifier*, void*) { return lrc_score_names::skid; } // 004d2bf4
const char* __fastcall policeName(const ScoreModifier*, void*) { return lrc_score_names::policeturn; } // 004d2bfc
const char* __fastcall overturnName(const ScoreModifier*, void*) { return lrc_score_names::overturn; } // 004d2c04
void __fastcall resetSkid(ScoreModifier* self, void*) { reinterpret_cast<ScoreSkidModifier*>(self)->reset(); }
void __fastcall resetPolice(ScoreModifier* self, void*) { reinterpret_cast<ScorePoliceTurnModifier*>(self)->reset(); }
void __fastcall resetOverturn(ScoreModifier* self, void*) { reinterpret_cast<ScoreOverturnModifier*>(self)->reset(); }
float __fastcall calculateSkid(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScoreSkidModifier*>(self)->calculate(dt, performance);
}
float __fastcall calculatePolice(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScorePoliceTurnModifier*>(self)->calculate(dt, performance);
}
float __fastcall calculateOverturn(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScoreOverturnModifier*>(self)->calculate(dt, performance);
}
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* scores, float* performance) {
    self->calculateDefaultChannels(dt, scores, performance);
}

const ScoreModifierMethods skidMethods{ // 009cce10
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&extremeChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&skidName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetSkid),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculateSkid),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
const ScoreModifierMethods policeMethods{ // 009cce28
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&extremeChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&policeName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetPolice),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculatePolice),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
const ScoreModifierMethods overturnMethods{ // 009cce40
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&extremeChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&overturnName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetOverturn),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculateOverturn),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}
std::int32_t sumInteger32(std::int32_t first, std::int32_t second) {
    const auto bits = static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(second);
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

bool above(float first, float second) {
    unsigned char result;
    __asm {
        fld first
        fcomp second
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}
bool belowOrUnordered(float first, float second) {
    unsigned char result;
    __asm {
        fld first
        fcomp second
        fnstsw ax
        sahf
        setb result
    }
    return result != 0;
}
bool productAbove(float first, float second, float threshold) {
    unsigned char result;
    __asm {
        fld first
        fmul second
        fcomp threshold
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}
float sum32(float first, float second) {
    float result;
    __asm {
        fld first
        fadd second
        fstp result
    }
    return result;
}

// 004d3da5..004d3dfe. Bound selection has explicit unordered branches and
// permits reversed bounds; replacing it with std::clamp changes the contract.
void clampSkidTimer(ScoreSkidTimer* timer) {
    __asm {
        mov esi, timer
        mov ecx, esi
        lea edx, [esi + 4]
        fld dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fcom st(1)
        fnstsw ax
        sahf
        jbe clampMinimumUpper
        mov edi, ecx
        jmp clampMinimumSelected
    clampMinimumUpper:
        mov edi, edx
    clampMinimumSelected:
        fld dword ptr [esi + 0x10]
        fcom dword ptr [edi]
        fnstsw ax
        sahf
        jae clampCheckMaximum
        fstp st(0)
        fcompp
        fnstsw ax
        sahf
        ja clampStoreMinimum
        mov ecx, edx
    clampStoreMinimum:
        mov eax, dword ptr [ecx]
        mov dword ptr [esi + 0x10], eax
        jmp clampFinished
    clampCheckMaximum:
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        jbe clampMaximumUpper
        mov edi, ecx
        jmp clampMaximumSelected
    clampMaximumUpper:
        mov edi, edx
    clampMaximumSelected:
        fxch st(2)
        fcomp dword ptr [edi]
        fnstsw ax
        sahf
        ja clampStoreMaximum
        fstp st(1)
        fstp st(0)
        jmp clampFinished
    clampStoreMaximum:
        fcompp
        fnstsw ax
        sahf
        jb clampMaximumLower
        mov ecx, edx
    clampMaximumLower:
        mov eax, dword ptr [ecx]
        mov dword ptr [esi + 0x10], eax
    clampFinished:
    }
}

void fallSkidTimer(ScoreSkidTimer* timer, float dt) {
    // 004d3b2c..004d3b46: equal or unordered dt skips both update and clamp.
    unsigned char update;
    __asm {
        fld dt
        fldz
        fcompp
        fnstsw ax
        sahf
        setnz update
    }
    if (!update) return;
    __asm {
        mov edx, timer
        fld dt
        fchs
        fmul dword ptr [edx + 0x0c]
        fadd dword ptr [edx + 0x10]
        fstp dword ptr [edx + 0x10]
    }
    clampSkidTimer(timer);
}

bool sampleDue(float* countdown, float dt) {
    // Compare the still-live difference after FST, not the stored float.
    unsigned char positive;
    __asm {
        mov edx, countdown
        fld dword ptr [edx]
        fsub dt
        fst dword ptr [edx]
        fldz
        fxch st(1)
        fcompp
        fnstsw ax
        sahf
        seta positive
    }
    return !positive;
}

void sampleRingLength(ScoreSkidModifier* self) {
    // 004d3997..004d3a7a. The sum stays live across every edge while FST
    // publishes each partial sum. CDQ/XOR/SUB/AND preserves signed %4.
    const std::int32_t segments = self->positionCount - 1;
    __asm {
        mov ebx, self
        mov dword ptr [ebx + 0xa8], 0
        fldz
        cmp segments, 0
        jle ringLengthFinished
        xor esi, esi
    ringLengthLoop:
        mov eax, dword ptr [ebx + 0xa4]
        add eax, esi
        cdq
        xor eax, edx
        sub eax, edx
        and eax, 3
        xor eax, edx
        sub eax, edx
        lea eax, [eax + eax * 2]
        lea edi, [ebx + eax * 4 + 0x70]
        mov eax, dword ptr [ebx + 0xa4]
        add eax, esi
        inc eax
        cdq
        xor eax, edx
        sub eax, edx
        and eax, 3
        xor eax, edx
        sub eax, edx
        lea eax, [eax + eax * 2]
        lea edx, [ebx + eax * 4 + 0x70]
        fld dword ptr [edx]
        fld dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fxch st(2)
        fsub dword ptr [edi]
        fxch st(1)
        fsub dword ptr [edi + 4]
        fxch st(1)
        fmul st(0), st(0)
        fxch st(1)
        fmul st(0), st(0)
        fxch st(2)
        fsub dword ptr [edi + 8]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        faddp st(1), st(0)
        fst dword ptr [ebx + 0xa8]
        inc esi
        cmp esi, segments
        jl ringLengthLoop
    ringLengthFinished:
        fstp st(0)
    }
}

bool speedAtLeast(const ScoreModifier* self, float minimum) {
    unsigned char eligible;
    __asm {
        mov ecx, self
        call lrc::game::ModifierSpeed
        fcomp minimum
        fnstsw ax
        sahf
        setae eligible
    }
    return eligible != 0;
}

// 004d3bb8..004d3caf. worldLow remains live beneath the timer clamp, and the
// clamp's low-bound branch compares lower against upper in this growing path.
// The duration is stored with FST before the half-second crossing comparison.
bool growSkid(ScoreSkidTimer* timer, float dt, float* duration, float skidLength,
              float worldLow, float worldHigh, float* lengthFactor) {
    constexpr float one = 1.0f;  // 008fbb0c
    constexpr float half = 0.5f; // 008fbb10
    unsigned char crossed = 0;
    __asm {
        mov esi, timer
        lea edi, [esi + 4]
        fld worldLow
        fld dt
        fldz
        fxch st(1)
        fcompp
        fnstsw ax
        sahf
        je growDuration
        fld dword ptr [esi + 8]
        fmul dt
        fadd dword ptr [esi + 0x10]
        fstp dword ptr [esi + 0x10]
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fcom st(1)
        fnstsw ax
        sahf
        jbe growMinimumUpper
        mov edx, esi
        jmp growMinimumSelected
    growMinimumUpper:
        mov edx, edi
    growMinimumSelected:
        fld dword ptr [esi + 0x10]
        fcom dword ptr [edx]
        fnstsw ax
        sahf
        jae growCheckMaximum
        fstp st(3)
        fstp st(2)
        fcompp
        fnstsw ax
        sahf
        jb growStoreMinimum
        mov esi, edi
    growStoreMinimum:
        mov eax, dword ptr [esi]
        mov edx, timer
        mov dword ptr [edx + 0x10], eax
        fld worldLow
        jmp growDuration
    growCheckMaximum:
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        jbe growMaximumUpper
        mov edx, esi
        jmp growMaximumSelected
    growMaximumUpper:
        mov edx, edi
    growMaximumSelected:
        fxch st(2)
        fcomp dword ptr [edx]
        fnstsw ax
        sahf
        jbe growRetainValue
        fstp st(2)
        fcompp
        fnstsw ax
        sahf
        ja growStoreMaximum
        mov esi, edi
    growStoreMaximum:
        mov eax, dword ptr [esi]
        mov edx, timer
        mov dword ptr [edx + 0x10], eax
        fld worldLow
        jmp growDuration
    growRetainValue:
        fstp st(1)
        fstp st(0)
    growDuration:
        mov edx, duration
        fld dword ptr [edx]
        fadd dt
        fst dword ptr [edx]
        fld skidLength
        fsubrp st(2), st(0)
        fxch st(1)
        fdiv worldHigh
        fld one
        fcom st(1)
        fnstsw ax
        sahf
        jae growFactorReady
        fst st(1)
    growFactorReady:
        fstp st(0)
        mov edx, lengthFactor
        fstp dword ptr [edx]
        fld half
        fcom st(1)
        fnstsw ax
        sahf
        jae growNoCrossing
        fxch st(1)
        fsub dt
        fcompp
        fnstsw ax
        sahf
        ja growFinished
        mov crossed, 1
        jmp growFinished
    growNoCrossing:
        fstp st(0)
        fstp st(0)
    growFinished:
    }
    return crossed != 0;
}

float skidGain(const ScoreModifier* self, float dt, float factor, float multiplier,
               float coefficient, float performanceCoefficient, float* integrated,
               float* accumulated, float* performance) {
    float result;
    __asm {
        push self
        call lrc::game::ModifierSkidValue
        add esp, 4
        fmul dt
        mov edx, integrated
        fadd dword ptr [edx]
        fstp dword ptr [edx]
        mov ecx, self
        call lrc::game::ModifierSpeed
        fld multiplier
        fmulp st(1), st(0)
        fmul dt
        fmul factor
        fld performanceCoefficient
        fmul st(0), st(1)
        mov edx, performance
        fstp dword ptr [edx]
        fld coefficient
        fmulp st(1), st(0)
        fst result
        mov edx, accumulated
        fld dword ptr [edx]
        faddp st(1), st(0)
        fstp dword ptr [edx]
    }
    return result;
}

float velocityMagnitude(const NativeScoreVector* velocity) {
    float result;
    __asm {
        mov edx, velocity
        fld dword ptr [edx]
        fmul st(0), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fstp result
    }
    return result;
}

// 004d4000..004d40ee. Only normalized X is rounded before the dot product;
// normalized Y/Z remain live. The raw movement/forward values then remain on
// the same x87 stack for the signed start-speed comparison. Forward Z has its
// own original FSTP, including the native handling of exceptional float input.
bool policeMovement(ScorePoliceTurnModifier* self, const NativeScoreVector* velocity,
                    const NativeScoreVector* forward, float minimum, float* alignment) {
    float forwardZ;
    float normalizedX;
    float dot;
    unsigned char eligible = 1;
    __asm {
        mov ebx, self
        mov edx, forward
        mov ecx, velocity
        fld dword ptr [edx]
        fld dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fstp forwardZ
        fld dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fld st(1)
        fmul st(0), st(0)
        fld dword ptr [ecx + 8]
        fld st(2)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fld st(0)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fldz
        fcom st(1)
        fnstsw ax
        sahf
        fstp st(0)
        je alignmentZeroLength
        fld st(3)
        fdiv st(0), st(1)
        fld st(3)
        fxch st(1)
        fstp normalizedX
        fdiv st(0), st(1)
        fxch st(1)
        fdivr st(0), st(2)
        jmp alignmentDot
    alignmentZeroLength:
        fstp st(0)
        mov normalizedX, 0
        fldz
        fldz
    alignmentDot:
        fld normalizedX
        fmul st(0), st(7)
        fxch st(2)
        fmul st(0), st(6)
        faddp st(2), st(0)
        movzx edi, byte ptr [ebx + 0x48]
        fmul forwardZ
        faddp st(1), st(0)
        fstp dot
        test edi, edi
        jne movementStartSpeed
        fld dot
        fldz
        fxch st(1)
        fcompp
        fnstsw ax
        sahf
        jbe movementReverse
        mov dword ptr [ebx + 0x58], 0x3f800000
        jmp movementStartSpeed
    movementReverse:
        mov dword ptr [ebx + 0x58], 0xbf800000
    movementStartSpeed:
        test edi, edi
        jne movementDispose
        fxch st(2)
        fmul st(0), st(4)
        fxch st(1)
        fmul st(0), st(3)
        fadd st(1), st(0)
        fxch st(2)
        fmul forwardZ
        fadd st(1), st(0)
        fxch st(1)
        fmul dword ptr [ebx + 0x58]
        fcom minimum
        fnstsw ax
        sahf
        fxch st(2)
        fxch st(1)
        jae movementDispose
        mov eligible, 0
        fstp st(0)
        fstp st(0)
        fstp st(0)
        fstp st(0)
        fstp st(0)
        jmp movementFinished
    movementDispose:
        fstp st(4)
        fstp st(2)
        fstp st(0)
        fstp st(0)
        fstp st(0)
    movementFinished:
    }
    std::memcpy(alignment, &dot, sizeof(dot));
    return eligible != 0;
}

float policeUpAlignment(const NativeScoreTransform* transform) {
    float result;
    __asm {
        mov edx, transform
        fld dword ptr [edx + 0x0c]
        fld dword ptr [edx + 0x14]
        fldz
        fmul st(2), st(0)
        fmulp st(1), st(0)
        fxch st(1)
        fadd dword ptr [edx + 0x10]
        faddp st(1), st(0)
        fstp result
    }
    return result;
}

bool belowDoubleOrUnordered(float first, double second) {
    unsigned char result;
    __asm {
        fld first
        fcomp second
        fnstsw ax
        sahf
        setb result
    }
    return result != 0;
}
bool policeCompleted(float alignment, float sign, float cosine) {
    unsigned char result;
    __asm {
        fld alignment
        fmul sign
        fld cosine
        fchs
        fcompp
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}

// The native cos call (007abd90) takes a double and stores its return as
// double. Calling the linked CRT through its address prevents constant folding.
double policeUpCosine() {
    volatile double argument = 0.78539818525314331; // bytes at 008fbaa8
    double (__cdecl* volatile cosine)(double) = static_cast<double (__cdecl*)(double)>(&std::cos);
    return cosine(argument);
}

// Scratch offsets match 004d4513..004d4688 so every original FST and operand
// direction in the inverse 3x3 transform can be retained. This is an inverse,
// including its determinant division, rather than a transpose assumption.
struct InverseScratch {
    NativeScoreVector result;           // +00
    NativeScoreTransform transform;     // +0c
    NativeScoreVector angularVelocity;  // +3c
    float unknown48[3];
    float product54;
    float unknown58;
    float product5c;
    float product60;
    float cofactor64;
    float cofactor68;
    float cofactor6c;
};
static_assert(sizeof(InverseScratch) == 0x70);
static_assert(offsetof(InverseScratch, transform) == 0x0c);
static_assert(offsetof(InverseScratch, angularVelocity) == 0x3c);
static_assert(offsetof(InverseScratch, product54) == 0x54);
static_assert(offsetof(InverseScratch, product5c) == 0x5c);
static_assert(offsetof(InverseScratch, cofactor6c) == 0x6c);

void inverseAngularVelocity(const NativeScoreTransform& transform,
                            const NativeScoreVector& angularVelocity, NativeScoreVector& result) {
    InverseScratch scratch;
    std::memcpy(&scratch.transform, &transform, sizeof(transform));
    std::memcpy(&scratch.angularVelocity, &angularVelocity, sizeof(angularVelocity));
    __asm {
        lea edx, scratch
        fld dword ptr [edx + 0x1c] // 004d4513
        fld dword ptr [edx + 0xc] // 004d451b
        fmul st(0), st(1) // 004d451f
        fst dword ptr [edx + 0x54] // 004d4521
        fld dword ptr [edx + 0x10] // 004d4525
        fld st(0) // 004d4529
        fmul dword ptr [edx + 0x20] // 004d452b
        fst dword ptr [edx + 0x5c] // 004d452f
        fld dword ptr [edx + 0x18] // 004d4533
        fld st(0) // 004d4537
        fmul dword ptr [edx + 0x28] // 004d4539
        fst dword ptr [edx + 0x60] // 004d453d
        fld dword ptr [edx + 0x2c] // 004d4541
        fmulp st(5), st(0) // 004d4545
        fld dword ptr [edx + 0x24] // 004d4547
        fld st(0) // 004d454b
        fmulp st(4), st(0) // 004d454d
        fxch st(3) // 004d454f
        faddp st(5), st(0) // 004d4551
        fld dword ptr [edx + 0x14] // 004d4553
        fld st(0) // 004d4557
        fmulp st(2), st(0) // 004d4559
        fxch st(1) // 004d455b
        faddp st(5), st(0) // 004d455d
        fmul st(0), st(5) // 004d455f
        fmulp st(2), st(0) // 004d4561
        fxch st(1) // 004d4563
        fsubp st(3), st(0) // 004d4565
        fld st(1) // 004d4567
        fmulp st(1), st(0) // 004d4569
        fld st(3) // 004d456b
        fld dword ptr [edx + 0x2c] // 004d456d
        fmul st(2), st(0) // 004d4571
        fxch st(2) // 004d4573
        fsubp st(4), st(0) // 004d4575
        fld dword ptr [edx + 0x20] // 004d4577
        fld st(0) // 004d457b
        fxch st(2) // 004d457d
        fmul st(0), st(3) // 004d457f
        fld dword ptr [edx + 0x28] // 004d4581
        fmul st(3), st(0) // 004d4585
        fxch st(5) // 004d4587
        fchs // 004d4589
        fxch st(3) // 004d458b
        fmul dword ptr [edx + 0xc] // 004d458d
        fsubp st(6), st(0) // 004d4591
        fld st(4) // 004d4593
        fmul st(0), st(2) // 004d4595
        fsubp st(1), st(0) // 004d4597
        fdiv st(0), st(5) // 004d4599
        fstp dword ptr [edx + 0x64] // 004d459b
        fxch st(1) // 004d459f
        fmul st(0), st(2) // 004d45a1
        fld dword ptr [edx + 0x14] // 004d45a3
        fmul st(4), st(0) // 004d45a7
        fxch st(4) // 004d45a9
        faddp st(1), st(0) // 004d45ab
        fdiv st(0), st(4) // 004d45ad
        fxch st(3) // 004d45af
        fmul st(5), st(0) // 004d45b1
        fxch st(3) // 004d45b3
        fstp dword ptr [edx + 0x68] // 004d45b5
        fld dword ptr [edx + 0x5c] // 004d45b9
        fsubrp st(5), st(0) // 004d45bd
        fxch st(3) // 004d45bf
        fdiv st(4), st(0) // 004d45c1
        fxch st(4) // 004d45c3
        fstp dword ptr [edx + 0x5c] // 004d45c5
        fld dword ptr [edx + 0x18] // 004d45c9
        fld st(0) // 004d45cd
        fchs // 004d45cf
        fmul st(0), st(2) // 004d45d1
        fld dword ptr [edx + 0x24] // 004d45d3
        fld st(0) // 004d45d7
        fmul st(0), st(6) // 004d45d9
        faddp st(2), st(0) // 004d45db
        fxch st(1) // 004d45dd
        fdiv st(0), st(6) // 004d45df
        fld st(1) // 004d45e1
        fxch st(1) // 004d45e3
        fstp dword ptr [edx + 0x6c] // 004d45e5
        fmul st(0), st(4) // 004d45e9
        fxch st(2) // 004d45eb
        fmul st(4), st(0) // 004d45ed
        fld dword ptr [edx + 0xc] // 004d45ef
        fmul st(4), st(0) // 004d45f3
        fxch st(3) // 004d45f5
        fsubp st(4), st(0) // 004d45f7
        fxch st(3) // 004d45f9
        fdiv st(0), st(6) // 004d45fb
        fxch st(2) // 004d45fd
        fchs // 004d45ff
        fmul st(5), st(0) // 004d4601
        fxch st(4) // 004d4603
        faddp st(5), st(0) // 004d4605
        fxch st(4) // 004d4607
        fdiv st(0), st(5) // 004d4609
        fld dword ptr [edx + 0x1c] // 004d460b
        fmul st(0), st(5) // 004d460f
        fld dword ptr [edx + 0x60] // 004d4611
        fsubrp st(1), st(0) // 004d4615
        fdiv st(0), st(6) // 004d4617
        fxch st(4) // 004d4619
        fmul dword ptr [edx + 0x28] // 004d461b
        fld dword ptr [edx + 0x10] // 004d461f
        fmul st(6), st(0) // 004d4623
        fxch st(6) // 004d4625
        faddp st(1), st(0) // 004d4627
        fdiv st(0), st(6) // 004d4629
        fxch st(5) // 004d462b
        fmulp st(3), st(0) // 004d462d
        fld dword ptr [edx + 0x54] // 004d462f
        fsubrp st(3), st(0) // 004d4633
        fxch st(5) // 004d4635
        fdivp st(2), st(0) // 004d4637
        fxch st(2) // 004d4639
        fmul dword ptr [edx + 0x44] // 004d463b
        fld dword ptr [edx + 0x6c] // 004d463f
        fmul dword ptr [edx + 0x40] // 004d4643
        faddp st(1), st(0) // 004d4647
        fld dword ptr [edx + 0x64] // 004d4649
        fmul dword ptr [edx + 0x3c] // 004d464d
        faddp st(1), st(0) // 004d4651
        fstp dword ptr [edx] // 004d4653
        fxch st(2) // 004d4656
        fmul dword ptr [edx + 0x44] // 004d4658
        fxch st(1) // 004d465c
        fmul dword ptr [edx + 0x40] // 004d465e
        faddp st(1), st(0) // 004d4662
        fld dword ptr [edx + 0x68] // 004d4664
        fmul dword ptr [edx + 0x3c] // 004d4668
        faddp st(1), st(0) // 004d466c
        fstp dword ptr [edx + 4] // 004d466e
        fmul dword ptr [edx + 0x44] // 004d4672
        fxch st(1) // 004d4676
        fmul dword ptr [edx + 0x40] // 004d4678
        faddp st(1), st(0) // 004d467c
        fld dword ptr [edx + 0x5c] // 004d467e
        fmul dword ptr [edx + 0x3c] // 004d4682
        faddp st(1), st(0) // 004d4686
        fstp dword ptr [edx + 8] // 004d4688
    }
    std::memcpy(&result, &scratch.result, sizeof(result));
}

bool smallAngularVelocity(float velocity) {
    constexpr float threshold = 0.10000000149011612f; // 008fbb34
    unsigned char small;
    __asm {
        fld velocity
        fabs
        fcomp threshold
        fnstsw ax
        sahf
        setb small
    }
    return small != 0;
}

bool updateOverturnAngle(float* angle, std::int32_t* count, float angularVelocity,
                         float dt, bool damp, float fullTurnThreshold) {
    constexpr float scale = 0.10000000149011612f; // 008fbb34
    constexpr float clearThreshold = 0.034906584769487381f; // 008fbb38
    constexpr float twoPi = 6.2831854820251465f; // 008fbb3c
    constexpr float negativeTwoPi = -6.2831854820251465f; // 008fbb40
    unsigned char crossed = 0;
    __asm {
        mov edx, angle
        cmp damp, 0
        je overturnAccumulate
        fld scale
        fmul dword ptr [edx]
        fst dword ptr [edx]
        fld st(0)
        fabs
        fcom clearThreshold
        fnstsw ax
        sahf
        jae overturnCheckThreshold
        mov ecx, count
        mov dword ptr [ecx], 0
        jmp overturnCheckThreshold
    overturnAccumulate:
        fld angularVelocity
        fmul dt
        fadd dword ptr [edx]
        fld st(0)
        fabs
        fxch st(1)
        fst dword ptr [edx]
        fxch st(1)
    overturnCheckThreshold:
        fld twoPi
        fld fullTurnThreshold
        fsubr st(0), st(1)
        fcomp st(2)
        fxch st(1)
        fstp st(0)
        fnstsw ax
        sahf
        jae overturnNotCrossed
        fldz
        fcom st(2)
        fnstsw ax
        sahf
        jae overturnNonpositive
        fstp st(0)
        fstp st(0)
        fadd negativeTwoPi
        fstp dword ptr [edx]
        jmp overturnCrossed
    overturnNonpositive:
        fcomp st(2)
        fnstsw ax
        sahf
        jbe overturnDiscardForCrossing
        faddp st(1), st(0)
        fstp dword ptr [edx]
        jmp overturnCrossed
    overturnDiscardForCrossing:
        fstp st(1)
        fstp st(0)
    overturnCrossed:
        mov crossed, 1
        jmp overturnUpdateFinished
    overturnNotCrossed:
        fstp st(1)
        fstp st(0)
    overturnUpdateFinished:
    }
    return crossed != 0;
}

void overturnGain(std::int32_t count, float coefficient, float performanceCoefficient,
                  float* frameScore, float* accumulated, float* performance) {
    // 004d479a..004d47cc: sqrt(count) remains live for both coefficients, and
    // accumulatedScore receives the live gain after the frame-score float store.
    __asm {
        fild count
        fsqrt
        fld coefficient
        fmul st(0), st(1)
        mov edx, frameScore
        fld dword ptr [edx]
        fadd st(0), st(1)
        fstp dword ptr [edx]
        mov edx, accumulated
        fld dword ptr [edx]
        faddp st(1), st(0)
        fstp dword ptr [edx]
        fld performanceCoefficient
        fmulp st(1), st(0)
        mov edx, performance
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}

bool __fastcall skidHud(std::int32_t event, ScoreHudRecord* record) { // 004d3e04
    auto* self = static_cast<ScoreSkidModifier*>(record->context);
    if (event == 0) { self->hudActive = 0; return true; }
    if (event != 1 || !above(self->skidDuration, 0.5f)) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    record->score = lrc::game::ModifierDisplayScore(self->base, 2, self->accumulatedScore,
                                                  game.races, game.parameters);
    return true;
}

bool __fastcall overturnHud(std::int32_t event, ScoreHudRecord* record) { // 004d48d8
    auto* context = static_cast<ScoreOverturnHudContext*>(record->context);
    auto* self = context->modifier;
    const auto axis = context->axis;
    if (event == 0) {
        self->hudActive[axis] = 0;
        self->accumulatedScore[axis] = 0.0f;
        return true;
    }
    if (event != 1) return true;
    if (!self->turnCount[axis]) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    record->score = lrc::game::ModifierDisplayScore(self->base, 2, self->accumulatedScore[axis],
                                                  game.races, game.parameters);
    record->count = context->modifier->turnCount[context->axis];
    return true;
}

} // namespace

void ScoreSkidModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&skidMethods, owner);
    auto& game = lrc::game::ScoreGameplayContext::Required();
    timer.lower = 0.0f;
    timer.upper = game.parameters.skid.time_maxlimit;
    timer.grow = 1.0f;
    timer.fall = game.parameters.skid.time_fallspeed;
    timer.value = 0.0f;
    integratedSkid = 0.0f;
    skidDuration = 0.0f;
    hudActive = 0;
    accumulatedScore = 0.0f;
    positionCount = positionHead = 0;
    sampleCountdown = sampledLength = 0.0f;
    // The inline points and unknown padding receive no constructor stores.
    base.hudTrickId = game.scripts.ResolveHudTrickId("skid");
    game.SelectSpecialRace(base);
    game.InitializeToken(base, "skid");
}

void ScoreSkidModifier::reset() {
    integratedSkid = 0.0f;
    skidDuration = 0.0f;
    timer.value = 0.0f;
    clampSkidTimer(&timer);
}

float ScoreSkidModifier::calculate(float dt, float* performance) {
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& p = game.parameters.skid;
    if (sampleDue(&sampleCountdown, dt)) {
        NativeScoreVector position;
        lrc::game::ModifierVehiclePosition(base.owner->vehicle, &position);
        sampleRingLength(this); // Length is computed before appending position.
        const auto index = sumInteger32(positionHead, positionCount) % 4;
        std::memcpy(&positions[index], &position, sizeof(position));
        if (positionCount < 4) increment32(positionCount);
        else increment32(positionHead);
        sampleCountdown = p.point_take_rate;
    }
    if (!lrc::game::ModifierIsSkidding(base, game.parameters) || game.Suppressed(base) ||
        !speedAtLeast(&base, p.min_speed) || belowOrUnordered(sampledLength, p.world_dist_low)) {
        fallSkidTimer(&timer, dt);
        integratedSkid = skidDuration = accumulatedScore = 0.0f;
        return 0.0f;
    }
    float lengthFactor;
    if (growSkid(&timer, dt, &skidDuration, sampledLength, p.world_dist_low,
                 p.world_dist_high, &lengthFactor)) {
        increment32(base.countField);
        game.RecordTrick(base, 6);
        if (lrc::game::ModifierIsLocal(base) && !hudActive && above(accumulatedScore, 1.0f)) {
            game.ShowTrick(base, 2, accumulatedScore, -1, &skidHud, this);
            hudActive = 1;
        }
    }
    const float score = skidGain(&base, dt, lengthFactor, p.nativeMultiplier, p.C, p.C_perf,
                                  &integratedSkid, &accumulatedScore, performance);
    lrc::game::ModifierIsLocal(base); // 004d3d6f, result is unused.
    return score;
}

void ScorePoliceTurnModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&policeMethods, owner);
    active = 0;
    // capturedForward, directionSign, airborneDuration and padding are not
    // assigned by 004d3e48; their first assignments belong to calculation.
    auto& game = lrc::game::ScoreGameplayContext::Required();
    base.hudTrickId = game.scripts.ResolveHudTrickId("policeturn");
    game.SelectSpecialRace(base);
    game.InitializeToken(base, "policeturn");
}

void ScorePoliceTurnModifier::reset() { active = 0; }

void ScorePoliceTurnModifier::onDamage(float damage) {
    const auto maximum = lrc::game::ScoreGameplayContext::Required().parameters.policeturn.max_allowed_damage;
    if (above(damage, maximum)) active = 0;
}

float ScorePoliceTurnModifier::calculate(float dt, float* performance) {
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& p = game.parameters.policeturn;
    // 004f5584 follows the player's liveCar+08, not an equipped-car index.
    auto* liveCar = base.owner->player->liveCar;
    auto* vehicle = liveCar ? liveCar->vehicle : nullptr;
    NativeScoreVector velocity;
    vehicle->methods->writeVelocity(vehicle, &velocity);
    const float speed = velocityMagnitude(&velocity);
    NativeScoreTransform transform;
    vehicle->methods->writeTransform(vehicle, &transform);
    NativeScoreVector forward;
    std::memcpy(&forward, transform.columns + 6, sizeof(forward));
    float alignment;
    if (!policeMovement(this, &velocity, &forward, p.min_start_speed, &alignment)) return 0.0f;
    // This is the byte actually read at 004d40f4. Its wider vehicle meaning
    // is not inferred; the native owner/vehicle view supplies the storage.
    const auto startFlag = reinterpret_cast<const std::uint8_t*>(base.owner->vehicle)[0x4d8];
    if (!active && productAbove(directionSign, alignment, 0.89999997615814209f) && startFlag) {
        if (!game.Suppressed(base)) {
            active = 1;
            std::memcpy(&capturedForward, &forward, sizeof(forward));
            airborneDuration = 0.0f;
        }
    }
    const double cosine = policeUpCosine(); // Called even if no attempt starts.
    const float upAlignment = policeUpAlignment(&transform);
    if (active && lrc::game::ModifierAirborne(base)) airborneDuration = sum32(airborneDuration, dt);
    if (active && (belowOrUnordered(speed, p.min_speed) ||
        belowDoubleOrUnordered(upAlignment, cosine) || above(airborneDuration, p.max_fly_time))) active = 0;
    if (!active || !policeCompleted(alignment, directionSign, game.parameters.policeTurnCosine)) return 0.0f;
    increment32(base.countField);
    game.RecordTrick(base, 7);
    const float score = above(directionSign, 0.0f) ? p.C_score : p.C_back_score;
    if (lrc::game::ModifierIsLocal(base)) game.ShowTrick(base, 2, score);
    active = 0;
    *performance = above(directionSign, 0.0f) ? p.C_perf : p.C_back_perf;
    return score;
}

void ScoreOverturnModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&overturnMethods, owner);
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        angle[axis] = 0.0f;
        turnCount[axis] = 0;
        hudActive[axis] = 0;
        hudContext[axis].axis = axis;
        hudContext[axis].modifier = this;
    }
    auto& game = lrc::game::ScoreGameplayContext::Required();
    axisHudId[0] = game.scripts.ResolveHudTrickId("overturn_x"); // 009cd268
    axisHudId[1] = game.scripts.ResolveHudTrickId("overturn_y"); // 009cd274
    axisHudId[2] = game.scripts.ResolveHudTrickId("overturn_z"); // 009cd280
    for (auto& score : accumulatedScore) score = 0.0f;
    game.SelectSpecialRace(base);
    game.InitializeToken(base, "overturn2");
}

void ScoreOverturnModifier::reset() {
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        angle[axis] = 0.0f;
        turnCount[axis] = 0;
    }
}

float ScoreOverturnModifier::calculate(float dt, float* performance) {
    float score = 0.0f;
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    auto* vehicle = base.owner->vehicle;
    NativeScoreVector angularVelocity;
    vehicle->methods->writeAngularVelocity(vehicle, &angularVelocity);
    NativeScoreTransform transform;
    vehicle->methods->writeTransform(vehicle, &transform);
    NativeScoreVector localAngularVelocity;
    inverseAngularVelocity(transform, angularVelocity, localAngularVelocity);
    float components[3];
    std::memcpy(components, &localAngularVelocity, sizeof(components));
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        const bool damp = smallAngularVelocity(components[axis]) ||
                           (axis == 1 && !lrc::game::ModifierAirborne(base));
        if (!updateOverturnAngle(&angle[axis], &turnCount[axis], components[axis], dt, damp,
                                  game.parameters.overturn2.full_turn_tr)) continue;
        if (game.Suppressed(base)) continue; // Wrapping precedes suppression.
        increment32(turnCount[axis]);
        increment32(base.countField);
        overturnGain(turnCount[axis], game.parameters.overturn2.C_turnover[axis],
                       game.parameters.overturn2.C_perf[axis], &score,
                       &accumulatedScore[axis], performance);
        if (lrc::game::ModifierIsLocal(base) && turnCount[axis] == 1 && !hudActive[axis]) {
            const float shown = lrc::game::ModifierDisplayScore(base, 2, accumulatedScore[axis],
                                                               game.races, game.parameters);
            game.hud.append(game.scripts, axisHudId[axis], shown, turnCount[axis],
                            &overturnHud, &hudContext[axis]);
            hudActive[axis] = 1;
        }
        lrc::game::ModifierIsLocal(base); // 004d47ea, result is unused.
        if (turnCount[axis] == 1) game.RecordTrick(base, 9 + axis);
    }
    return score;
}

ScoreModifier* CreateSkidModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreSkidModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreSkidModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
ScoreModifier* CreatePoliceTurnModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScorePoliceTurnModifier*>(allocator->methods->allocate(allocator, sizeof(ScorePoliceTurnModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
ScoreModifier* CreateOverturnModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreOverturnModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreOverturnModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
