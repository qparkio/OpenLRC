#pragma once
#include "ScoreReplayServices.h"
#include <cfloat>
#include <cmath>

namespace lrc::game {

// These paths infer the quaternion from the same affine basis. The
// order of float stores matters when several sign choices fit equally well.
enum class OrientationSource { Recorded, Countdown, CameraTarget, Pool, TrackKey };

inline void EncodeReplayPose(NativeReplaySample& sample, NativeScoreTransform pose,
                             OrientationSource source) {
    auto* m = pose.columns;
    sample.position = {m[9], m[10], m[11]};
    const double a = m[0], b = m[4];
    const double det = double(m[1])*m[5]*m[6] + a*b*m[8] + double(m[3])*m[7]*m[2]
        - double(m[2])*b*m[6] - double(m[1])*m[3]*m[8] - double(m[5])*m[7]*a;
    if (!(det >= 0)) {
        m[6] = -m[6];
        m[7] = -m[7];
        m[8] = -m[8];
    }
    const bool target = source == OrientationSource::CameraTarget;
    const double c = m[8];
    const auto halfRoot = [](double n) { return n >= 0 ? float(std::sqrt(n) * .5) : 0.f; };
    const float qx = halfRoot(1 + a - b - c);
    const float qy = halfRoot(1 - a + b - c);
    const float qz = halfRoot(1 - a - b + c);
    const double trace = target ? float(float(1 + a) + b + c) : 1 + a + b + c;
    const double wRoot = trace >= 0 ? std::sqrt(trace) * .5 : 0;
    const float qw = float(wRoot);

    // Score all sixteen sign combinations against the off-diagonal entries.
    // The stored score is single precision, the next candidate is compared
    // before rounding. Keep the original iteration order, including ties.
    const auto square = [](double x) { return x * x; };
    float best = FLT_MAX;
    for (int ix = 0; ix < 2; ++ix) {
        const double x = ix ? -qx : qx;
        for (double y : {qy, -qy}) {
            const float xy01 = float(2*x*y - m[3]), xy10 = float(2*x*y - m[1]);
            for (double z : {qz, -qz}) {
                const double xz = 2*x*z, yz = 2*y*z;
                for (int iw = 0; iw < 2; ++iw) {
                    const double w = iw ? -qw : qw;
                    double error;
                    if (source == OrientationSource::TrackKey) {
                        // Static keys store all four cross-product residuals before testing W.
                        error = square(xy01 - 2*w*z) + square(float(xz - m[6]) + 2*w*y);
                        error += square(xy10 + 2*w*z);
                        error += square(float(yz - m[7]) - 2*w*x);
                        error += square(float(xz - m[2]) - 2*w*y);
                        error += square(float(yz - m[5]) + 2*w*x);
                    } else if (target && !iw) {
                        error = square(xy01 - 2*w*z) + square(xz + float(2*w*y - m[6]));
                        error += float(square(xy10 + 2*w*z));
                        error += square(yz + float(-2*w*x - m[7]));
                        error += square(xz + float(-2*w*y - m[2]));
                        error += square(yz + float(2*w*x - m[5]));
                    } else {
                        // The first X candidate retains one unrounded root.
                        double mixedW = w;
                        if (!ix && !iw && source == OrientationSource::Countdown) mixedW = wRoot;
                        if (!ix && iw && source == OrientationSource::Recorded) mixedW = -wRoot;
                        const float wx = float(2*mixedW*x), wy = float(2*w*y);
                        const double wz = 2*w*z;
                        const auto residual = [=](double product, float component) {
                            if (target) return double(float(product)) - component;
                            return iw ? float(product - component) : product - component;
                        };
                        error = square(xy01 - wz) + square(residual(xz, m[6]) + wy);
                        const double xy = square(xy10 + wz);
                        error += iw ? xy : float(xy);
                        error += square(residual(yz, m[7]) - wx);
                        error += square(xz - m[2] - wy);
                        error += square(yz - m[5] + wx);
                    }
                    if (!(error >= best)) {
                        best = float(error);
                        sample.quaternion[0] = float(x);
                        sample.quaternion[1] = float(y);
                        sample.quaternion[2] = float(z);
                        sample.quaternion[3] = float(w);
                    }
                }
            }
        }
    }
}

} // namespace lrc::game
