#pragma once
#include "GameState.h"
#include "car/VehicleScoreDamage.h"
#include <cmath>
#include <cstring>

struct NativeVehicleEffectEntity;
namespace lrc::game {
struct PhysicalShockwaveState {
    NativeVehicleEffectEntity* entity;
    std::int32_t amount;
    float radius, velocity[2], color[4], colorDelta[4], downOffset;
};
static_assert(sizeof(PhysicalShockwaveState) == 0x38 && offsetof(PhysicalShockwaveState, color) == 0x14);

namespace race_events {
inline double particleRandom() {
    raceAnimationRandom = raceAnimationRandom * 0x41c64e6du + 0x3039u;
    return double((raceAnimationRandom >> 16) & 0x7fffu) / 32768;
}
inline std::uint32_t shockColor(const PhysicalShockwaveState& settings, double sample) {
    constexpr unsigned shifts[]{16, 8, 0, 24}; // RGBA components to ARGB
    std::uint32_t result = 0;
    for (int i = 0; i < 4; ++i) {
        const float shifted = float(1.0 + (settings.color[i] + sample * settings.colorDelta[i]));
        std::uint32_t bits;
        std::memcpy(&bits, &shifted, sizeof(bits));
        const auto channel = bits >= 0x40000000u ? 255u : bits <= 0x3f800000u ? 0u : (bits >> 15) & 255u;
        result |= channel << shifts[i];
    }
    return result;
}

inline void shockwave(NativeScoreVehicle* car) {
    auto& settings = raceVinyls.get<PhysicalShockwaveState, 0x384>();
    auto* effect = reinterpret_cast<NativeTrashSource*>(settings.entity);
    if (!car || !effect) return;
    auto* particle = effect->methods->create(effect, 0);
    if (!particle) return;
    NativeScoreTransform pose;
    car->methods->writeTransform(car, &pose);
    auto center = [&](int i) {
        return float(pose.columns[9+i] - double(pose.columns[3+i]) * settings.downOffset);
    };
    const NativeScoreVector origin{center(0), center(1), center(2)};
    for (int i = 0; i < settings.amount; ++i) {
        const double angle = double(6.2831855f) * i / settings.amount;
        const float x = float(std::cos(angle)), z = float(std::sin(angle));
        particle->methods->setInteger(particle, 0x6e777073u, 1);
        const double radius = settings.radius;
        const NativeScoreVector position{float(origin.x + x * radius), origin.y, float(origin.z + z * radius)};
        particle->methods->setVector(particle, 0x20736f70u, &position);
        const double speed = settings.velocity[0] + (1 - 2*particleRandom()) * settings.velocity[1];
        const NativeScoreVector velocity{float(car->velocity.x + x * speed), car->velocity.y,
                                          float(car->velocity.z + z * speed)};
        particle->methods->setVector(particle, 0x206d726eu, &velocity);
        particle->methods->setColor(particle, 0x206c6f63u, shockColor(settings, particleRandom()));
        effect->methods->commit(effect, particle);
    }
}
} // namespace race_events
} // namespace lrc::game
