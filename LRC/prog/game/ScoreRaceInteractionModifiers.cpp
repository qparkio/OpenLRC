#include "ScoreRaceInteractionModifiers.h"
#include "ScoreModifierNames.h"
#include "ScoreGameplayContext.h"
#include "ScoreRoadGeometry.h"
#include <cstring>

namespace {

std::int32_t __fastcall sportChannel(const ScoreModifier*, void*) { return 0; } // 007ef7e8
// 004d2c2c/004d2c40 load native class-name pointers at 008fbc84/008fbc88;
// the PE initial pointers name these two literals at 009cc5cc/009cc5c0.
const char* __fastcall overtakeName(const ScoreModifier*, void*) { return lrc_score_names::overtake; }
const char* __fastcall blockingName(const ScoreModifier*, void*) { return lrc_score_names::blocking; }
void __fastcall destroyOvertake(ScoreModifier* self, void*, std::uint32_t flags) {
    reinterpret_cast<ScoreOvertakeModifier*>(self)->destroy(flags);
}
void __fastcall destroyBlocking(ScoreModifier* self, void*, std::uint32_t flags) {
    reinterpret_cast<ScoreBlockingModifier*>(self)->destroy(flags);
}
void __fastcall resetOvertake(ScoreModifier* self, void*) { reinterpret_cast<ScoreOvertakeModifier*>(self)->reset(); }
void __fastcall resetBlocking(ScoreModifier* self, void*) { reinterpret_cast<ScoreBlockingModifier*>(self)->reset(); }
// 004d2c34/004d2c48 load zero at 008fbab4/008fbab8 and RET8 without
// assigning performance.
float __fastcall singleZero(ScoreModifier*, void*, float, float*) { return 0.0f; }
void __fastcall calculateOvertake(ScoreModifier* self, void*, float dt, float* scores, float* performance) {
    reinterpret_cast<ScoreOvertakeModifier*>(self)->calculate(dt, scores, performance);
}
void __fastcall calculateBlocking(ScoreModifier* self, void*, float dt, float* scores, float* performance) {
    reinterpret_cast<ScoreBlockingModifier*>(self)->calculate(dt, scores, performance);
}

const ScoreModifierMethods overtakeMethods{ // 009cceb8
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&sportChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroyOvertake),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&overtakeName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetOvertake),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&singleZero),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&calculateOvertake),
};
const ScoreModifierMethods blockingMethods{ // 009cced0
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&sportChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroyBlocking),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&blockingName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetBlocking),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&singleZero),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&calculateBlocking),
};

void adjustInteger32(std::int32_t& value, std::uint32_t delta) {
    const auto bits = static_cast<std::uint32_t>(value) + delta;
    std::memcpy(&value, &bits, sizeof(value));
}
float storedRead32(const float* value) {
    float result;
    __asm {
        mov edx, value
        fld dword ptr [edx]
        fstp result
    }
    return result;
}
float negate32(float value) {
    float result;
    __asm {
        fld value
        fchs
        fstp result
    }
    return result;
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
float accumulatedImpact32(float first, float impulse) {
    float result;
    // 004d65b8..004d65c2 has two FLDs before FADDP, unlike timer additions.
    __asm {
        fld first
        fld impulse
        faddp st(1), st(0)
        fstp result
    }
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
bool atLeast(float first, float second) {
    unsigned char result;
    __asm {
        fld first
        fcomp second
        fnstsw ax
        sahf
        setae result
    }
    return result != 0;
}

// 004f5584: native GamePlayer::physicalVehicle follows liveCar+08, and
// deliberately returns null when liveCar is absent. Callers own the contract.
NativeScoreVehicle* physicalVehicle(NativeScorePlayer* player) {
    auto* car = player->liveCar;
    return car ? car->vehicle : nullptr;
}

struct TemporaryNativeString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    ~TemporaryNativeString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
};
const char* playerName(const NativeScorePlayer* player) noexcept {
    return player->name.characters && player->name.count > 0 ? player->name.characters : "";
}
std::int32_t pointerArgument(const void* value) noexcept {
    const auto bits = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}
double promote32(float value) {
    double result;
    __asm {
        fld value
        fstp result
    }
    return result;
}

void initializeChannelToken(std::uintptr_t& token, const char* name, unsigned char channel) {
    TemporaryNativeString text;
    const std::int32_t arguments[2]{pointerArgument(name), channel};
    lrc_score_host::formatString(&text.value, 64, "trick@%s_%c", arguments); // 009cd440
    token = reinterpret_cast<std::uintptr_t>(text.text());
    // 004d64da..64e7 releases the temporary after assignment to +74/+78/+7c.
    // No ownership/interning contract is inferred for the stored token.
}

struct OvertakeProgress {
    float previousDistance;
    float currentDistance;
    std::int32_t lapCount;
};
static_assert(sizeof(OvertakeProgress) == 0x0c);

// 004d66aa..004d6736 and cold branch008ad880. The current difference is
// FST-rounded for the next iteration, but its live value drives each loop
// comparison. The half-length threshold stays live across all wrap iterations.
bool overtakeProgress(const float* opponentProgress, float selfProgress,
                      float previousOpponent, float previousSelf,
                      float pathLength, float negativeLength, float minimum,
                      OvertakeProgress* output, float* rawOpponent) {
    constexpr float half = 0.5f; // 008fbb9c
    unsigned char usable = 1;
    __asm {
        mov edx, output
        mov dword ptr [edx + 8], 0
        mov ecx, opponentProgress
        fld dword ptr [ecx]
        mov eax, dword ptr [ecx]
        mov ecx, rawOpponent
        mov dword ptr [ecx], eax
        fld previousOpponent
        fsub previousSelf
        fstp dword ptr [edx]
        fld selfProgress
        fsubr st(0), st(1)
        fst dword ptr [edx + 4]
        fld half
        fmul negativeLength
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jae overtakeWrapped
    overtakeWrapLoop:
        fld pathLength
        fld dword ptr [edx + 4]
        fadd st(0), st(1)
        fcom st(2)
        fnstsw ax
        fstp dword ptr [edx + 4]
        fld dword ptr [edx]
        faddp st(1), st(0)
        fstp dword ptr [edx]
        inc dword ptr [edx + 8]
        sahf
        jb overtakeWrapLoop
    overtakeWrapped:
        fstp st(0)
        fld minimum
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jb overtakeProgressTooLow
        fld selfProgress
        fcomp st(1)
        fnstsw ax
        sahf
        jae overtakeProgressReady
    overtakeProgressTooLow:
        mov usable, 0
    overtakeProgressReady:
        fstp st(0)
    }
    return usable != 0;
}

float squaredDistance(const NativeScoreVector* first, const NativeScoreVector* second) {
    // 004d6780..004d67a0: neither the deltas nor partial squares are rounded.
    float result;
    __asm {
        mov edx, first
        mov ecx, second
        fld dword ptr [edx]
        fsub dword ptr [ecx]
        fld dword ptr [edx + 4]
        fxch st(1)
        fmul st(0), st(0)
        fxch st(1)
        fsub dword ptr [ecx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fsub dword ptr [ecx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fstp result
    }
    return result;
}
bool squaredDistanceAbove(float squared, float maximum) {
    unsigned char result;
    __asm {
        fld maximum
        fmul st(0), st(0)
        fld squared
        fcompp
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}

void logOvertakeFailure(lrc::game::ScoreGameplayContext& game, const ScoreModifier& base,
                        const ScoreOvertakeOpponent& opponent, float currentDistance,
                        float squared) {
    TemporaryNativeString text;
    const auto name = pointerArgument(playerName(opponent.player));
    lrc_score_host::formatString(&text.value, 64, "# Ovrtk: failed to pass %s", &name); // 009cd524
    const auto& p = game.parameters.overtake2;
    if (above(currentDistance, p.starting_distance))
        lrc_score_host::appendString(&text.value, ", curDistance > startingDistance"); // 009cd540
    if (belowOrUnordered(negate32(currentDistance), p.lead_distance) &&
        squaredDistanceAbove(squared, p.max_overtake_distance))
        lrc_score_host::appendString(&text.value, ", distance"); // 009cd564
    if (game.Suppressed(base))
        lrc_score_host::appendString(&text.value, ", dontGiveRating"); // 009cd570
    game.AddDebugText(text.text(), nullptr, nullptr); // 005c06ac, white
}

#pragma pack(push, 4)
struct OvertakeDebugArguments {
    std::int32_t name;
    double duration;
    double distance;
};
#pragma pack(pop)
static_assert(sizeof(OvertakeDebugArguments) == 0x14);

void formatOvertakeCompletion(const ScoreOvertakeOpponent& opponent, float leadDistance) {
    TemporaryNativeString text;
    const OvertakeDebugArguments arguments{pointerArgument(playerName(opponent.player)),
        promote32(opponent.leadDuration), promote32(leadDistance)};
    lrc_score_host::formatString(&text.value, 128,
        "# Overtaken %s: lead time = %.02f, lead distance = %.02f", // 009cd584
        reinterpret_cast<const std::int32_t*>(&arguments));
    // 004d6a56..004d6bb3 only formats/frees this String. There is no log call.
}

void logOvertakeStart(lrc::game::ScoreGameplayContext& game, const ScoreOvertakeOpponent& opponent) {
    TemporaryNativeString text;
    const auto name = pointerArgument(playerName(opponent.player));
    lrc_score_host::formatString(&text.value, 64, "# Started overtaking %s", &name); // 009cd5c0
    game.AddDebugText(text.text(), nullptr, nullptr);
}
void logOvertakeRestart(lrc::game::ScoreGameplayContext& game, const ScoreOvertakeOpponent& opponent) {
    TemporaryNativeString text;
    const auto name = pointerArgument(playerName(opponent.player));
    lrc_score_host::formatString(&text.value, 128,
        "# Overtake: WARNING! %s is already passed", &name); // 009cd5d8
    game.AddDebugText(text.text(), nullptr, nullptr);
}

float overtakeGain(std::int32_t laps, float lapCoefficient, float coefficient,
                    float lapPerformance, float performanceCoefficient,
                    float* channel, float* performance) {
    // 004d6c0f..004d6c44: the channel addition consumes the live gain after
    // its FST float copy, while HUD subsequently receives that stored float.
    float result;
    __asm {
        fild laps
        fld lapCoefficient
        fmul st(0), st(1)
        fadd coefficient
        fst result
        mov edx, channel
        fld dword ptr [edx]
        faddp st(1), st(0)
        fstp dword ptr [edx]
        fld lapPerformance
        fmulp st(1), st(0)
        fadd performanceCoefficient
        mov edx, performance
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
    return result;
}

void negateTangent(const NativeScoreVector* input, NativeScoreVector* output) {
    __asm {
        mov ecx, input
        mov edx, output
        fld dword ptr [ecx]
        fchs
        fld dword ptr [ecx + 4]
        fchs
        fld dword ptr [ecx + 8]
        fchs
        fstp dword ptr [edx + 8]
        fstp dword ptr [edx + 4]
        fstp dword ptr [edx]
    }
}

bool blockingProgressInRange(const float* opponentProgress, float selfProgress,
                             float back, float forward, float* comparedOpponent,
                             float* rawOpponent) {
    // 004d757f..004d75b8. Difference comparisons consume the live FSUBRP.
    unsigned char inside = 0;
    __asm {
        mov edx, comparedOpponent
        mov ecx, opponentProgress
        fld dword ptr [ecx]
        mov eax, dword ptr [ecx]
        mov ecx, rawOpponent
        mov dword ptr [ecx], eax
        fst dword ptr [edx]
        fld selfProgress
        fsubrp st(1), st(0)
        fcom back
        fnstsw ax
        sahf
        ja blockingOutsideProgress
        fcom forward
        fnstsw ax
        sahf
        jb blockingOutsideProgress
        mov inside, 1
    blockingOutsideProgress:
        fstp st(0)
    }
    return inside != 0;
}

// Scratch storage preserves the actual original stack offsets. Perpendicular
// projection uses the native cross/normalization sequence and stored length;
// it must not be reduced to a planar distance approximation.
struct BlockingSeparationScratch {
    NativeScoreVector tangent;          // +00, not read by this math fragment
    NativeScoreVector selfPosition;     // +0c
    NativeScoreVector opponentPosition; // +18
    std::uint32_t unknown24;
    float negativeY;                    // +28
    float negativeX;                    // +2c
    float negativeZ;                    // +30
    float crossStored;                  // +34
    float length;                       // +38
    std::uint32_t unknown3c[4];
    float deltaZ;                       // +4c
};
static_assert(sizeof(BlockingSeparationScratch) == 0x50);
static_assert(offsetof(BlockingSeparationScratch, negativeY) == 0x28);
static_assert(offsetof(BlockingSeparationScratch, deltaZ) == 0x4c);

bool blockingSeparation(const NativeScoreVector& selfPosition,
                         const NativeScoreVector& opponentPosition,
                         const NativeScoreVector& negativeTangent, float maximum) {
    BlockingSeparationScratch scratch;
    std::memcpy(&scratch.selfPosition, &selfPosition, sizeof(selfPosition));
    std::memcpy(&scratch.opponentPosition, &opponentPosition, sizeof(opponentPosition));
    std::memcpy(&scratch.negativeX, &negativeTangent.x, sizeof(float));
    std::memcpy(&scratch.negativeY, &negativeTangent.y, sizeof(float));
    std::memcpy(&scratch.negativeZ, &negativeTangent.z, sizeof(float));
    unsigned char inside;
    __asm {
        lea edx, scratch
        fld dword ptr [edx + 0x18]
        fsub dword ptr [edx + 0x0c]
        fld dword ptr [edx + 0x1c]
        fsub dword ptr [edx + 0x10]
        fld dword ptr [edx + 0x20]
        fsub dword ptr [edx + 0x14]
        fstp dword ptr [edx + 0x4c]
        fldz // 008fbba8
        fld dword ptr [edx + 0x28]
        fmul st(0), st(1)
        fld dword ptr [edx + 0x30]
        fld st(0)
        fsubr st(0), st(2)
        fst dword ptr [edx + 0x34]
        fxch st(1)
        fmul st(0), st(3)
        fld dword ptr [edx + 0x2c]
        fld st(0)
        fmul st(0), st(5)
        faddp st(2), st(0)
        fsubrp st(3), st(0)
        fxch st(1)
        fmul st(0), st(0)
        fld st(1)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld st(2)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fcom st(3)
        fnstsw ax
        fstp dword ptr [edx + 0x38]
        sahf
        fld dword ptr [edx + 0x4c]
        je blockingZeroNormal
        fstp st(3)
        fld dword ptr [edx + 0x34]
        fld dword ptr [edx + 0x38]
        fdiv st(1), st(0)
        fdiv st(2), st(0)
        fdivp st(3), st(0)
        jmp blockingProjection
    blockingZeroNormal:
        fstp st(1)
        fstp st(1)
        fldz
        fldz
        fxch st(2)
        fxch st(3)
    blockingProjection:
        fmulp st(5), st(0)
        fmulp st(3), st(0)
        fxch st(2)
        faddp st(3), st(0)
        fmulp st(1), st(0)
        faddp st(1), st(0)
        fabs
        fcomp maximum
        fnstsw ax
        sahf
        setb inside // Native JC includes unordered, unlike C's ordinary <.
    }
    return inside != 0;
}

bool previousBeforeBack(float previous, float self, float back) {
    unsigned char result;
    __asm {
        fld back
        fsubr self
        fcomp previous
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}
bool opponentBehindBack(float opponent, float self, float back) {
    unsigned char result;
    __asm {
        fld back
        fsubr self
        fld opponent
        fcompp
        fnstsw ax
        sahf
        setb result
    }
    return result != 0;
}

} // namespace

void ScoreOvertakeModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&overtakeMethods, owner);
    opponents.initialize(lrc_score_host::scoreAllocator);
    const auto initialPlayers = lrc_score_players::getActivePlayerCount();
    auto added = initialPlayers;
    adjustInteger32(added, 0xffffffffu);
    opponents.appendUninitialized(added);
    std::int32_t at = 0;
    // Overtake rereads active count at each iteration; Blocking uses its initial count.
    for (std::int32_t index = 0; index < lrc_score_players::getActivePlayerCount(); ++index) {
        auto* player = lrc_score_players::getActivePlayer(index);
        if (player == base.owner->player) continue;
        auto& record = opponents.entries[at++];
        record.player = player;
        record.active = 0;
        record.leadDuration = 0.0f;
        record.previousProgress = 0.0f;
        record.airborneDuration = 0.0f;
        record.accumulatedImpact = 0.0f;
        // +18 aggressiveImpact and padding have no constructor stores.
    }
    previousSelfProgress = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    hudId[0] = game.scripts.ResolveHudTrickId("overtake_s"); // 009cd3ec
    hudId[1] = game.scripts.ResolveHudTrickId("overtake_a"); // 009cd3f8
    hudId[2] = game.scripts.ResolveHudTrickId("overtake_e"); // 009cd404
    multiHudId[0] = game.scripts.ResolveHudTrickId("ovtk_multi_s"); // 009cd410
    multiHudId[1] = game.scripts.ResolveHudTrickId("ovtk_multi_a"); // 009cd420
    multiHudId[2] = game.scripts.ResolveHudTrickId("ovtk_multi_e"); // 009cd430
    game.InitializeToken(base, "overtake2");
    constexpr unsigned char channels[3]{'s', 'a', 'e'};
    for (std::int32_t channel = 0; channel < 3; ++channel)
        initializeChannelToken(channelTrickToken[channel], "overtake2", channels[channel]);
}

void ScoreOvertakeModifier::destroy(std::uint32_t flags) {
    // 004d2a4c..004d2a6a frees only table storage. Borrowed keys/token pointers
    // receive no destructor call, and this body does not zero the table words.
    if (opponents.entries) opponents.allocator->methods->release(opponents.allocator, opponents.entries);
    base.destroyBase(flags);
}
void ScoreOvertakeModifier::reset() {
    for (std::int32_t index = 0; index < opponents.count; ++index) {
        auto& record = opponents.entries[index];
        record.active = 0;
        record.accumulatedImpact = 0.0f;
        record.aggressiveImpact = 0;
    }
}
void ScoreOvertakeModifier::onImpact(NativeScoreVehicle* target, float impulse) {
    for (std::int32_t index = 0; index < opponents.count; ++index) {
        auto& record = opponents.entries[index];
        if (physicalVehicle(record.player) != target) continue;
        const auto threshold = lrc::game::ScoreGameplayContext::Required().parameters.overtake2.nativeAggressiveImpulseThreshold;
        if (above(impulse, threshold)) record.aggressiveImpact = 1;
        record.accumulatedImpact = accumulatedImpact32(record.accumulatedImpact, impulse);
        return;
    }
}

void ScoreOvertakeModifier::calculate(float dt, float scores[3], float* performance) {
    scores[0] = 0.0f;
    scores[1] = 0.0f;
    scores[2] = 0.0f;
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (game.races.currentRaceMode() == 1) return;
    float selfRaw;
    std::memcpy(&selfRaw, &base.owner->progress94, sizeof(selfRaw));
    const float selfProgress = storedRead32(&base.owner->progress94);
    const float trackLength = base.owner->path ? storedRead32(&base.owner->path->length) : game.roads.TrackLength(-1);
    if (opponents.count > 0) {
        const float negativeLength = negate32(trackLength);
        const auto& p = game.parameters.overtake2;
        const float* coefficients[3]{&p.C_sport, &p.C_agressive, &p.C_extreme};
        const float* performanceCoefficients[3]{&p.C_perf_sport, &p.C_perf_agressive, &p.C_perf_extreme};
        for (std::int32_t index = 0; index < opponents.count; ++index) {
            auto& record = opponents.entries[index];
            auto* liveCar = record.player->liveCar;
            if (!liveCar) continue;
            float opponentRaw;
            OvertakeProgress progress;
            if (!overtakeProgress(&liveCar->progress94, selfProgress, record.previousProgress,
                                   previousSelfProgress, trackLength, negativeLength,
                                   p.min_road_pos, &progress, &opponentRaw)) {
                std::memcpy(&record.previousProgress, &opponentRaw, sizeof(opponentRaw));
                continue;
            }
            if (record.active) {
                NativeScoreVector selfPosition, opponentPosition;
                lrc::game::ModifierVehiclePosition(physicalVehicle(base.owner->player), &selfPosition);
                lrc::game::ModifierVehiclePosition(physicalVehicle(record.player), &opponentPosition);
                const float separationSquared = squaredDistance(&selfPosition, &opponentPosition);
                float leadDistance;
                bool failed = above(progress.currentDistance, p.starting_distance);
                if (!failed) {
                    leadDistance = negate32(progress.currentDistance);
                    failed = belowOrUnordered(leadDistance, p.lead_distance) &&
                             squaredDistanceAbove(separationSquared, p.max_overtake_distance);
                    if (!failed) failed = game.Suppressed(base);
                }
                if (failed) {
                    record.active = 0;
                    const bool debug = p.debug;
                    record.aggressiveImpact = 0;
                    record.accumulatedImpact = 0.0f;
                    if (debug && lrc::game::ModifierIsLocal(base))
                        logOvertakeFailure(game, base, record, progress.currentDistance, separationSquared);
                } else {
                    record.leadDuration = sum32(record.leadDuration, dt);
                    if (lrc::game::ModifierAirborne(base)) record.airborneDuration = sum32(record.airborneDuration, dt);
                    if (above(record.leadDuration, p.lead_time) && atLeast(leadDistance, p.lead_distance)) {
                        if (p.debug && lrc::game::ModifierIsLocal(base)) formatOvertakeCompletion(record, leadDistance);
                        std::int32_t style = above(record.airborneDuration, p.fly_time_extreme_style) ? 2 : 0;
                        if (record.aggressiveImpact || above(record.accumulatedImpact, p.nativeAccumulatedAggressiveImpulseThreshold)) style = 1;
                        const float gain = overtakeGain(progress.lapCount, p.C_lap, *coefficients[style],
                                                         p.C_perf_lap, *performanceCoefficients[style],
                                                         scores + style, performance);
                        game.RecordTrick(base, 13 + style);
                        if (lrc::game::ModifierIsLocal(base)) {
                            const float displayed = lrc::game::ModifierDisplayScore(base, style, gain, game.races, game.parameters);
                            const auto id = progress.lapCount ? multiHudId[style] : hudId[style];
                            game.hud.append(game.scripts, id, displayed, progress.lapCount ? progress.lapCount : -1, nullptr, nullptr);
                        }
                        record.active = 0;
                        record.aggressiveImpact = 0;
                        record.accumulatedImpact = 0.0f;
                        adjustInteger32(base.countField, 1u);
                    }
                }
            }
            if (atLeast(progress.previousDistance, p.starting_distance) &&
                belowOrUnordered(progress.currentDistance, p.starting_distance)) {
                if (p.debug && lrc::game::ModifierIsLocal(base)) logOvertakeStart(game, record);
                if (p.debug && lrc::game::ModifierIsLocal(base) && record.active) logOvertakeRestart(game, record);
                record.active = 1;
                record.leadDuration = 0.0f;
                record.airborneDuration = 0.0f;
                record.accumulatedImpact = 0.0f;
                record.aggressiveImpact = 0;
            }
            std::memcpy(&record.previousProgress, &opponentRaw, sizeof(opponentRaw));
        }
    }
    std::memcpy(&previousSelfProgress, &selfRaw, sizeof(selfRaw));
}

void ScoreBlockingModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&blockingMethods, owner);
    opponents.initialize(lrc_score_host::scoreAllocator);
    const auto initialPlayers = lrc_score_players::getActivePlayerCount();
    auto added = initialPlayers;
    adjustInteger32(added, 0xffffffffu);
    opponents.appendUninitialized(added);
    std::int32_t at = 0;
    for (std::int32_t index = 0; index < initialPlayers; ++index) {
        auto* player = lrc_score_players::getActivePlayer(index);
        if (player == base.owner->player) continue;
        auto& record = opponents.entries[at++];
        record.player = player;
        record.active = 0;
        record.duration = 0.0f;
        std::memcpy(&record.previousProgress, &base.owner->progress94, sizeof(float));
        // +10 aggressive and all padding have no constructor stores.
    }
    activeAttemptCount = 0;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    hudId[0] = game.scripts.ResolveHudTrickId("blocking_s"); // 009cd604
    hudId[1] = game.scripts.ResolveHudTrickId("blocking_a"); // 009cd610
    game.InitializeToken(base, "blocking");
}
void ScoreBlockingModifier::destroy(std::uint32_t flags) {
    if (opponents.entries) opponents.allocator->methods->release(opponents.allocator, opponents.entries);
    base.destroyBase(flags);
}
void ScoreBlockingModifier::reset() {
    for (std::int32_t index = 0; index < opponents.count; ++index) {
        opponents.entries[index].active = 0;
        opponents.entries[index].aggressive = 0;
    }
}
void ScoreBlockingModifier::onImpact(NativeScoreVehicle* target, float impulse) {
    const auto threshold = lrc::game::ScoreGameplayContext::Required().parameters.blocking.min_agressive_impulse;
    if (belowOrUnordered(impulse, threshold)) return; // Ordered >= is accepted.
    for (std::int32_t index = 0; index < opponents.count; ++index) {
        auto& record = opponents.entries[index];
        if (physicalVehicle(record.player) == target) {
            record.aggressive = 1;
            return;
        }
    }
}

void ScoreBlockingModifier::calculate(float dt, float scores[3], float* performance) {
    scores[0] = 0.0f;
    scores[1] = 0.0f;
    scores[2] = 0.0f;
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (game.races.currentRaceMode() == 1) return;
    const float selfProgress = storedRead32(&base.owner->progress94);
    auto& roads = game.roads; // Original singleton retrieval precedes the owner slots.
    const float parameter = base.owner->methods->roadParameter(base.owner); // +34, FSTPfloat
    const auto roadId = base.owner->methods->roadId(base.owner);           // +30
    NativeScoreVector tangent;
    roads.WriteTangent(&tangent, parameter, roadId); // 0045672c
    NativeScoreVector negativeTangent;
    negateTangent(&tangent, &negativeTangent);
    const auto& p = game.parameters.blocking;
    for (std::int32_t index = 0; index < opponents.count; ++index) {
        auto& record = opponents.entries[index];
        auto* liveCar = record.player->liveCar;
        if (!liveCar) continue;
        float opponentRaw;
        float comparedOpponent;
        bool inZone = blockingProgressInRange(&liveCar->progress94, selfProgress, p.distance_back,
                                               p.distance_fwd, &comparedOpponent, &opponentRaw);
        if (inZone) {
            NativeScoreVector opponentPosition, selfPosition;
            lrc::game::ModifierVehiclePosition(physicalVehicle(record.player), &opponentPosition);
            lrc::game::ModifierVehiclePosition(physicalVehicle(base.owner->player), &selfPosition);
            inZone = blockingSeparation(selfPosition, opponentPosition, negativeTangent, p.xrange);
        }
        const bool wasActive = record.active != 0;
        if (wasActive) record.duration = sum32(record.duration, dt);
        if (wasActive && !inZone) {
            if (above(record.duration, p.time) && opponentBehindBack(comparedOpponent, selfProgress, p.distance_back)) {
                const std::int32_t style = record.aggressive ? 1 : 0;
                const float gain = style ? p.C_agressive : p.C_sport;
                scores[style] = sum32(gain, scores[style]);
                if (lrc::game::ModifierIsLocal(base)) {
                    const float raw = style ? p.C_agressive : p.C_sport; // Native rereads coefficient for HUD.
                    const float displayed = lrc::game::ModifierDisplayScore(base, style, raw, game.races, game.parameters);
                    game.hud.append(game.scripts, hudId[style], displayed, -1, nullptr, nullptr);
                }
                game.RecordTrick(base, 12);
                *performance = sum32(p.C_perf, *performance);
                adjustInteger32(base.countField, 1u);
            }
            record.active = 0;
            adjustInteger32(activeAttemptCount, 0xffffffffu);
        } else if (!wasActive && inZone && previousBeforeBack(record.previousProgress, selfProgress, p.distance_back)) {
            record.active = 1;
            record.aggressive = 0;
            record.duration = 0.0f;
            adjustInteger32(activeAttemptCount, 1u);
        }
        std::memcpy(&record.previousProgress, &opponentRaw, sizeof(opponentRaw));
    }
}

ScoreModifier* CreateOvertakeModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreOvertakeModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreOvertakeModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
ScoreModifier* CreateBlockingModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreBlockingModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreBlockingModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
