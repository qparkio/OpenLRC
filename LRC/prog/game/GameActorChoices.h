#pragma once

#include "GamePlayerActors.h"
#include "GameParticleMath.h"
#include <cmath>

namespace lrc::game {

using ActorChoices = ScoreNativeTable<NativeActorAnimationChoice>;

inline void NormalizeAnimationChoices(ActorChoices& choices) {
    double total = 0;
    for (int i = 0; i < choices.count; ++i) total += choices.entries[i].probability;
    if (!(total > 0)) return;

    double cumulative = 0;
    for (int i = 0; i < choices.count; ++i) {
        auto& probability = choices.entries[i].probability;
        const float fraction = float(probability / total);
        cumulative += fraction;
        probability = float(cumulative);
    }
    choices.entries[choices.count - 1].probability = 1;
}

// Draws use a 15-bit fraction. Check the reachable intervals on that grid
// once after a rejected draw to avoid spinning on a single reachable node.
template<class Allowed>
int ChooseAnimation(const ActorChoices& choices, std::uint32_t& seed, Allowed allowed,
                    bool replaceNull = false) {
    if (choices.count <= 0) return -1;
    const int last = choices.count - 1;
    auto resolve = [&](int index) {
        return replaceNull && !choices.entries[index].node ? last : index;
    };
    auto hasAlternative = [&] {
        double first = 0;
        for (int i = 0; i <= last && first < 1; ++i) {
            const float limit = choices.entries[i].probability;
            if (first >= limit) continue;
            if (allowed(resolve(i))) return true;
            if (!(limit < 1)) return false;
            first = std::ceil(double(limit) * 32768) / 32768;
        }
        return first < 1 && allowed(last);
    };
    bool retry = false;
    for (;;) {
        const double draw = ParticleRandom(seed);
        int index = 0;
        while (index < last && draw >= choices.entries[index].probability) ++index;
        index = resolve(index);
        if (allowed(index) || (!retry && !hasAlternative())) return index;
        retry = true;
    }
}

} // namespace lrc::game
