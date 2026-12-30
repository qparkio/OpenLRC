#pragma once
#include "ScoreReplayServices.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"

namespace lrc::game {
// The replay format uses a polynomial time correction followed by one to
// three reciprocal length refinements. Keep the four components in double
// precision until the matrix is written, including for nearly opposite keys.
struct ReplayPose {
    NativeScoreVector position;
    double q[4];

    explicit ReplayPose(const NativeReplaySample& sample) : position(sample.position) {
        for (int i = 0; i != 4; ++i) q[i] = sample.quaternion[i];
    }

    enum class Basis { Body, Wheel, Camera };
    void blend(const NativeReplaySample& next, double t, Basis basis) {
        using vehicle_math::Vector;
        position = (Vector(position) * (1 - t) + Vector(next.position) * t).store();

        double dot = 0;
        for (int i = 0; i != 4; ++i) dot += q[i] * next.quaternion[i];
        // The body track stores the dot product before time correction.
        // Wheel and camera tracks evaluate it at full precision.
        const double magnitude = std::abs(basis == Basis::Body ? double(float(dot)) : dot);
        const double k = 1 - .8227969f * magnitude;
        const double correction = .5854922f * (k * k);
        const double a = t > .5 ? float(1 - t) : t;
        const double warp = (a * correction) * ((a - 3) + a);
        const double weight = (1 + warp + correction) * a;
        const double u = t > .5 ? 1 - weight : weight;

        double lengthSq = 0;
        for (int i = 0; i != 4; ++i) {
            const double b = dot < 0 ? -next.quaternion[i] : next.quaternion[i];
            q[i] += (b - q[i]) * u;
            lengthSq += q[i] * q[i];
        }
        const auto refine = [](double x) { return 1.0214351f - .5325156f * (x - .959066f); };
        double scale = refine(lengthSq);
        if (lengthSq <= .91521198) scale *= refine((scale * scale) * lengthSq);
        if (lengthSq <= .6521197) scale *= refine((scale * scale) * lengthSq);
        for (auto& component : q) component *= scale;
    }

    NativeScoreTransform matrix() const {
        return QuaternionTransform(position, q[0], q[1], q[2], q[3]);
    }
};
} // namespace lrc::game
