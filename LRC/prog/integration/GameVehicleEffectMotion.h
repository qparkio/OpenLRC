#pragma once

#include "GameProcessVehicleEffectParticles.h"
#include "GameProcessVehicleEffectCurves.h"
#include "GameNativeInverseMath.h"
#include "game/GameParticlePool.h"
#include <cmath>
#include <type_traits>

namespace lrc::game::vehicle_particles {
using vehicle_math::Vector;

inline Vector randomVector(std::uint32_t& seed) {
    return {particle::signedRandom(seed), particle::signedRandom(seed), particle::signedRandom(seed)};
}

template<class P, class System>
void startSpin(P& p, const System& system, std::uint32_t& seed) {
    constexpr float fullTurn = 6.283185307179586f;
    p.angle = float(ParticleRandom(seed) * fullTurn);
    p.spin = NextGameRandom(seed) & 1 ? -system.rotationSpeed : system.rotationSpeed;
    p.alpha = std::uint8_t(p.sprite.color >> 24);
}

template<class P, class System>
void startDust(P& p, System& system, Vector normal, std::uint32_t& seed) {
    // The emitter consumes the three position jitter samples even when
    // spawning exactly at the contact point. All effects share this stream.
    for (int i = 0; i < 3; ++i) NextGameRandom(seed);
    p.velocity = (randomVector(seed) * system.randomSpeed + normal * system.normalVelocity).store();
    startSpin(p, system, seed);
}

inline void startSpray(SplashParticle& p, Vector normal, std::uint32_t& seed) {
    const auto& system = *p.system;
    const auto v = randomVector(seed) * system.randomSpeed + normal * system.normalVelocity;
    const auto jitter = randomVector(seed);
    const auto spread = Vector{normal.x * jitter.x, normal.y * jitter.y, normal.z * jitter.z} * system.normalSpread;
    p.spray = (Vector{v.x, float(v.y), float(v.z)} + spread).store();
    startSpin(p, system, seed);
}

inline float evaluate(NativeVehicleEffectCurve* curve, float age) {
    return curve->methods->evaluate(curve, age);
}

template<class P, class System>
void updateShape(P& p, const System& system, double remaining) {
    const auto age = float(1 - remaining / system.maximumLife);
    p.sprite.size = evaluate(system.sizeCurve, age);
    const auto alpha = TruncateToInt(double(evaluate(system.alphaCurve, age)) * p.alpha);
    p.sprite.color = (p.sprite.color & 0x00ffffffu) | (std::uint32_t(alpha) << 24);
}

struct Step {
    double dt, drag, rotationDrag, fall;
};

inline Vector accelerate(Vector velocity, const Step& step) {
    auto result = velocity * (1 - step.drag);
    result.y -= step.fall;
    return result;
}

template<class P>
void integrate(P& p, NativeScoreVector& point, const Step& step) {
    p.angle = float(p.angle + p.spin * step.dt);
    p.spin = float(p.spin * (1 - step.rotationDrag));
    const auto velocity = accelerate(p.velocity, step);
    p.velocity = velocity.store();
    point = (Vector(point) + velocity * step.dt).store();
}

inline void advanceParticle(DustParticle& p, const NativeVehicleEffectDust& system, double dt, double life) {
    // These coefficients are cached at single precision for the entire dust cloud.
    const Step step{dt, float(system.viscosity * dt), float(system.rotationViscosity * dt), float(system.gravity * dt)};
    integrate(p, p.sprite.position, step);
    updateShape(p, system, life);
}

template<class P, class System>
void advanceParticle(P& p, const System&, double dt, double life) {
    const auto& system = *p.system;
    const Step step{dt, system.viscosity * dt, system.rotationViscosity * dt, system.gravity * dt};
    if constexpr (std::is_same_v<P, SplashParticle>)
        p.spray = accelerate(p.spray, step).store();
    integrate(p, p.center, step);
    updateShape(p, system, life);
    p.sprite.position = p.center;
    p.sprite.position.y = float(p.center.y + p.sprite.size * .5);
}

inline void advanceParticle(TrashParticle& p, const NativeVehicleEffectTrash&, double dt, double) {
    particle::move(p.sprite.position, p.velocity, dt, p.gravity, p.viscosity);
    const auto& q = p.sprite.rotation;
    const Vector w = p.angularVelocity;
    // Integrate q' = q * (omega, 0) / 2, then renormalize.
    const auto dx = float(q.w * w.x - q.z * w.y + q.y * w.z);
    const auto dy = float(q.z * w.x + q.w * w.y - q.x * w.z);
    const auto dz = q.x * w.y - q.y * w.x + q.w * w.z;
    const auto dw = -q.x * w.x - q.y * w.y - q.z * w.z;
    const double x = q.x + dx * .5 * dt, y = q.y + dy * .5 * dt;
    const double z = q.z + dz * .5 * dt, scalar = q.w + dw * .5 * dt;
    const auto length = std::sqrt(x*x + y*y + z*z + scalar*scalar);
    p.sprite.rotation = length ? Orientation{float(x/length), float(y/length), float(z/length), float(scalar/length)}
                               : Orientation{};
    p.angularVelocity = (w * (1 - dt * p.angularViscosity)).store();
}

// Align a billboard's vertical axis with the camera, retaining its own spin.
struct Billboard {
    float x, z, w;

    explicit Billboard(const NativeScoreTransform& camera) {
        const auto* forward = camera.columns + 6;
        const double halfAngle = -.5 * NativeGameAcosFloat(forward[1]);
        const auto axis = Vector{-forward[2], 0, forward[0]}.unit().store();
        const auto sine = std::sin(halfAngle);
        x = float(axis.x * sine);
        z = float(axis.z * sine);
        w = float(std::cos(halfAngle));
    }

    Orientation rotate(float angle) const {
        const auto c = std::cos(angle * .5), s = std::sin(angle * .5);
        // Preserve the zero components when the camera is exactly vertical.
        if (x == 0 && z == 0) return {0, float(w*s), 0, float(w*c)};
        return {float(x*c - z*s), float(w*s), float(z*c + x*s), float(w*c)};
    }
};
} // namespace lrc::game::vehicle_particles
