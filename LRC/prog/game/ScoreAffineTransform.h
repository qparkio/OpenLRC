#pragma once
#include <array>
#include "ScoreGameplayNative.h"

// Column-major 3x4 transforms. The vehicle, camera and skinning paths add
// the translation after the first product, before rounding to float.
namespace lrc::game {
// Column-major 3x4 affine matrix. Do not assume the basis is orthonormal.
using InverseAxes = std::array<double, 9>;
inline InverseAxes inverseAxes(const NativeScoreTransform& matrix) {
    const auto* m = matrix.columns;
    const double a=m[0], b=m[3], c=m[6], d=m[1], e=m[4], f=m[7], g=m[2], h=m[5], i=m[8];
    const double det = a*e*i + d*h*c + b*f*g - c*(g*e) - b*d*i - h*f*a;
    // These three products and the first four cofactors pass through float
    // storage in the camera and AI math. Keep the same rounding before translation.
    const float dh = float(d*h), bf = float(b*f), ae = float(a*e);
    const double adj[] = {e*i-f*h, f*g-d*i, dh-e*g,
                          c*h-b*i, a*i-c*g, b*g-a*h,
                          bf-c*e, c*d-a*f, ae-b*d};
    InverseAxes inverse;
    for (int j = 0; j < 9; ++j) inverse[j] = adj[j] / det;
    return inverse;
}

inline NativeScoreTransform InverseCameraTransform(const NativeScoreTransform& pose, bool prepare = false) {
    auto axes = inverseAxes(pose);
    NativeScoreTransform view;
    for (int i = 0; i < 9; ++i) view.columns[i] = float(axes[i]);
    for (int i = 0; i < 4; ++i) axes[i] = view.columns[i];
    // The per-frame update reuses the already stored last coefficient.
    if (prepare) axes[8] = view.columns[8];
    const auto* t = pose.columns + 9;
    for (int i = 0; i < 3; ++i)
        view.columns[9+i] = float(-axes[i]*t[0] - axes[i+3]*t[1] - axes[i+6]*t[2]);
    return view;
}

inline NativeScoreTransform QuaternionTransform(NativeScoreVector position,
        double x, double y, double z, double w) {
    return {{float(2*(x*x-.5+w*w)), float(2*(x*y+z*w)), float(2*(x*z-y*w)),
             float(2*(x*y-z*w)), float(2*(y*y-.5+w*w)), float(2*(y*z+x*w)),
             float(2*(x*z+y*w)), float(2*(y*z-x*w)), float(2*(z*z-.5+w*w)),
             position.x, position.y, position.z}};
}

inline NativeScoreVector TransformLocalPoint(const NativeScoreTransform& matrix,
                                              const NativeScoreVector& point) {
    const auto* m = matrix.columns;
    const auto row = [&](int i) {
        return float(double(m[i])*point.x + m[i+9] + double(m[i+3])*point.y + double(m[i+6])*point.z);
    };
    return {row(0), row(1), row(2)};
}
inline NativeScoreTransform ComposeLocalTransform(const NativeScoreTransform& parent,
                                                   const NativeScoreTransform& local) {
    NativeScoreTransform result;
    const auto* m = parent.columns;
    for (int column = 0; column < 12; column += 3) {
        const auto* v = local.columns + column;
        for (int row = 0; row < 3; ++row) {
            double value = double(m[row])*v[0];
            if (column == 9) value += m[row+9];
            value += double(m[row+3])*v[1];
            value += double(m[row+6])*v[2];
            result.columns[column+row] = float(value);
        }
    }
    return result;
}
} // namespace lrc::game
