#pragma once

#include "GameParticleMath.h"
#include "GamePhysicalVector.h"
#include "ScoreNativeStorage.h"
#include "NumericConversion.h"
#include <new>
#include <limits>

namespace lrc::game::particle {
using vehicle_math::Vector;

// Both effects keep live indices stable. Reuse an expired entry first,
// then grow the backing table in blocks of a hundred.
template<class T>
T& acquire(ScoreNativeTable<T>& table, ScoreNativeTable<int>& unused) {
    if (unused.count > 0) return table.entries[unused.entries[--unused.count]];
    if (table.count == table.capacity) {
        const auto limit = (std::numeric_limits<std::uint32_t>::max)() / sizeof(T);
        if (unsigned(table.count) > limit - 100) throw std::bad_alloc();
        const auto size = (table.count + 100) * sizeof(T);
        auto* heap = table.allocator;
        if (heap->methods->hasCapacity(heap, table.entries, size) &&
                heap->methods->blockSize(heap, table.entries) >= size) {
            table.capacity = int(heap->methods->blockSize(heap, table.entries) / sizeof(T));
        } else {
            const int index = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, heap, table.count, 1, sizeof(T), nullptr, 100);
            if (index < 0) throw std::bad_alloc();
            return table.entries[index];
        }
    }
    return table.entries[table.count++];
}

inline int accumulate(double amount, float& remainder) {
    const double total = amount + remainder;
    const int count = total >= 1 ? TruncateToInt(total) : 0;
    remainder = float(total - count);
    return count;
}

inline double signedRandom(std::uint32_t& seed) {
    return 2 * ParticleRandom(seed) - 1;
}

inline double sample(std::uint32_t& seed, const float (&values)[2]) {
    return values[0] - signedRandom(seed) * values[1];
}

inline Vector direction(std::uint32_t& seed) {
    const Vector v{signedRandom(seed), signedRandom(seed), signedRandom(seed)};
    return v.unit();
}

inline void move(NativeScoreVector& position, NativeScoreVector& velocity,
                 double dt, double gravity, double viscosity) {
    const Vector v = velocity;
    position = (Vector(position) + v * dt).store();
    auto result = v * (1 - viscosity * dt);
    result.y -= gravity * dt;
    velocity = result.store();
}
} // namespace lrc::game::particle
