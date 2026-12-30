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

// The stored points are floats. Promotion compares the unrounded total,
// including the current award and any previously committed points.
std::int32_t levelAtTotal(const ScoreLevelTable& table, double total)
{
    std::int32_t level = 0;
    while (level + 1 < table.count && total >= table.entries[level + 1].threshold)
        ++level;
    return level;
}

void promote(ScoreHolder& holder, std::int32_t channel, double total)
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
    if (levels.count <= 0 || !levels.entries) return 0;
    if (level < 0) level = 0;
    if (level >= levels.count) level = levels.count - 1;
    return levels.entries[level].coefficient;
}

double ScoreHolder::scaledScore(std::int32_t channel, float raw) const
{
    return double(getLevelCoefficient(channel)) * raw * scale;
}

void ScoreHolder::addScore(std::int32_t channel, float rawScore)
{
    if (suspended || !active) return;
    const double points = scaledScore(channel, rawScore) + pending[channel];
    pending[channel] = float(points);
    promote(*this, channel, points + saved[channel]);
}

void ScoreHolder::addSessionScore(float value)
{
    if (active) sessionScore += value;
}

void ScoreHolder::finishSession()
{
    for (int channel = 0; channel != 3; ++channel) {
        saved[channel] += pending[channel];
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
    if (!(coefficient >= 0)) {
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
        if (!(pending[channel] >= incoming)) {
            std::memcpy(&pending[channel], &source->pending[channel], sizeof(float));
            promote(*this, channel, double(incoming) + saved[channel]);
        }
    }
    // Copied even when all incoming channel values are older.
    std::memcpy(&sessionScore, &source->sessionScore, sizeof(sessionScore));
}
