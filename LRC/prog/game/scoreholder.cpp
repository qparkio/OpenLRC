#include "scoreholder.h"

#include <cstring>

namespace {
constexpr char sourceFile[] = "../..\\LRC/prog/game\\scoreholder.cpp";

// Native integer instructions wrap. Preserve their 32-bit bit patterns
// without introducing undefined signed C++ overflow.
std::int32_t add32(std::int32_t a, std::int32_t b)
{
    const auto bits = static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b);
    std::int32_t value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::int32_t subtract32(std::int32_t a, std::int32_t b)
{
    const auto bits = static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b);
    std::int32_t value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// MSVC long double is 64 bits. This private 80-bit value preserves the native
// live x87 total after a float store to pending. Rounding that total early
// changes promotion at exact thresholds. It is not a public ABI type.
struct ExtendedScore { unsigned char bytes[10]; };

float roundedSum(float a, float b)
{
    float result;
    __asm {
        fld a
        fadd b
        fstp result
    }
    return result;
}

bool belowOrUnordered(float a, float b)
{
    unsigned char below;
    __asm {
        fld b
        fld a
        fcomp st(1)
        fnstsw ax
        sahf
        setb below
        fstp st(0)
    }
    return below != 0;
}

ExtendedScore extendSum(float a, float b)
{
    ExtendedScore total;
    __asm {
        fld a
        fadd b
        fstp tbyte ptr total
    }
    return total;
}

ExtendedScore increasePending(ScoreHolder* holder, std::int32_t channel, float raw)
{
    float* pending = &holder->pending[channel];
    const float saved = holder->saved[channel];
    ExtendedScore total;
    __asm {
        push raw
        push channel
        mov ecx, holder
        call ScoreHolder::scaledScore
        mov eax, pending
        fld dword ptr [eax]
        faddp st(1), st(0)
        fst dword ptr [eax]
        fld saved
        faddp st(1), st(0)
        fstp tbyte ptr total
    }
    return total;
}

std::int32_t levelAtTotal(const ScoreLevelTable& table, const ExtendedScore& total)
{
    std::int32_t level = 0;
    while (level != table.count - 1) {
        const float* threshold = &table.entries[level + 1].threshold;
        const ExtendedScore* value = &total;
        unsigned char below;
        __asm {
            mov eax, value
            fld tbyte ptr [eax]
            mov edx, threshold
            fcomp dword ptr [edx]
            fnstsw ax
            sahf
            setb below
        }
        // Native JB also exits on unordered values. Equality promotes.
        if (below) break;
        ++level;
    }
    return level;
}

void promote(ScoreHolder& holder, std::int32_t channel, const ExtendedScore& total)
{
    const auto attained = levelAtTotal(holder.levels, total);
    const auto existing = add32(holder.baseLevels[channel], holder.pendingLevels[channel]);
    const auto gained = subtract32(attained, existing);
    if (gained > 0)
        holder.pendingLevels[channel] = add32(holder.pendingLevels[channel], gained);
}
} // namespace

void ScoreHolder::reset()
{
    for (int channel = 0; channel != 3; ++channel) {
        pending[channel] = 0.0f;
        saved[channel] = 0.0f;
        baseLevels[channel] = 0;
        equipmentLevels[channel] = 0;
        pendingLevels[channel] = 0;
    }
    scale = 1.0f;
    // Native reset preserves sessionScore, flags and table.
}

float ScoreHolder::getSessionScore() const { return sessionScore; }
float ScoreHolder::getSavedScore(std::int32_t channel) const { return saved[channel]; }

std::int32_t ScoreHolder::getLevel(std::int32_t channel, ScoreLevelType type) const
{
    switch (type) {
    case ScoreLevelType::Base: return baseLevels[channel];
    case ScoreLevelType::Equipment: return equipmentLevels[channel];
    case ScoreLevelType::Pending: return pendingLevels[channel];
    case ScoreLevelType::Total:
        return add32(add32(baseLevels[channel], equipmentLevels[channel]), pendingLevels[channel]);
    }
    lrc_score_host::setDiagnosticLocation(sourceFile, 0x44);
    lrc_score_host::reportDiagnostic("invalid level type");
    return 0;
}

float ScoreHolder::getLevelCoefficient(std::int32_t channel) const
{
    auto level = add32(add32(baseLevels[channel], equipmentLevels[channel]), pendingLevels[channel]);
    if (level >= levels.count) level = levels.count - 1;
    return levels.entries[level].coefficient;
}

__declspec(naked) float ScoreHolder::scaledScore(std::int32_t channel, float raw) const
{
    // The native float ABI returns the live extended value in ST0. A C++ local
    // float adds an observable store/rounding boundary. Keep this small typed
    // member's arithmetic and return convention explicit, with EBX preserved.
    __asm {
        push ebx
        mov ebx, ecx
        push dword ptr [esp + 8]
        call ScoreHolder::getLevelCoefficient
        fmul dword ptr [esp + 0xc]
        fmul dword ptr [ebx]ScoreHolder.scale
        pop ebx
        ret 8
    }
}

void ScoreHolder::addScore(std::int32_t channel, float rawScore)
{
    if (suspended || !active) return;
    // Preserve the original preliminary call and discard its live ST0 result.
    // scaledScore then queries the coefficient again in the same call order.
    ScoreHolder* holder = this;
    __asm {
        push channel
        mov ecx, holder
        call ScoreHolder::getLevelCoefficient
        fstp st(0)
    }
    const auto total = increasePending(this, channel, rawScore);
    promote(*this, channel, total);
}

void ScoreHolder::addSessionScore(float value)
{
    if (active) sessionScore = roundedSum(sessionScore, value);
}

void ScoreHolder::finishSession()
{
    for (int channel = 0; channel != 3; ++channel) {
        saved[channel] = roundedSum(saved[channel], pending[channel]);
        pending[channel] = 0.0f;
        auto level = add32(baseLevels[channel], pendingLevels[channel]);
        if (level >= levels.count) level = levels.count - 1;
        baseLevels[channel] = level;
        pendingLevels[channel] = 0;
    }
    sessionScore = 0.0f;
    active = 0;
}

void ScoreHolder::addBaseLevel(std::int32_t channel, std::int32_t n)
{
    baseLevels[channel] = add32(baseLevels[channel], n);
}

void ScoreHolder::setScale(float coefficient)
{
    if (belowOrUnordered(coefficient, 0.0f)) {
        lrc_score_host::setDiagnosticLocation(sourceFile, 0xd8);
        lrc_score_host::reportDiagnostic("Score scale coefficient must be > 0");
    }
    // Diagnostics do not prevent the write. Zero is accepted.
    scale = coefficient;
}

void ScoreHolder::getSnapshot(ScoreSnapshot* destination) const
{
    std::memcpy(destination->pending, pending, sizeof(pending));
    std::memcpy(&destination->sessionScore, &sessionScore, sizeof(sessionScore));
}

void ScoreHolder::mergeSnapshot(const ScoreSnapshot* source)
{
    for (int channel = 0; channel != 3; ++channel) {
        const float incoming = source->pending[channel];
        if (belowOrUnordered(pending[channel], incoming)) {
            std::memcpy(&pending[channel], &source->pending[channel], sizeof(float));
            promote(*this, channel, extendSum(incoming, saved[channel]));
        }
    }
    // Copied even when all incoming channel values are older.
    std::memcpy(&sessionScore, &source->sessionScore, sizeof(sessionScore));
}
