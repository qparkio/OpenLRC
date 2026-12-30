#pragma once
#include "game/GamePhysicalVector.h"
#include "game/ScoreAffineTransform.h"
#include "include/native_dx9_transforms.h"
#include "include/native_dx9_driver_dispatch.h"
#include <optional>
#include "recovery/foundation.h"

namespace lrc::game::scene_view {
// The driver stores four rows with a stride of four. The scene uses
// the three axes of the inverse view and the perspective origin.
inline foundation::PerspectiveFrustum fromView(const dagor_native::dx9::MatrixTransform& view) {
    NativeScoreTransform affine;
    for (int i = 0; i < 12; ++i) affine.columns[i] = view.value[i+i/3];
    const auto inverse = InverseCameraTransform(affine);
    const auto column = [&](int i) {
        const auto* v = inverse.columns + 3*i;
        return foundation::Vector3{v[0], v[1], v[2]};
    };
    return {{column(0), column(1), column(2)}, column(3)};
}

inline std::optional<foundation::PerspectiveFrustum> currentFrustum(dagor_native::dx9::InitializingDriver& driver) {
    const auto& methods = dagor_native::dx9::Methods(driver);
    dagor_native::dx9::MatrixTransform view;
    methods.GetMatrixTransform(&driver, 2, &view);
    auto frustum = fromView(view);
    float x, y;
    if (!methods.GetPerspective(&driver, &x, &y, &frustum.nearDistance, &frustum.farDistance))
        return std::nullopt;
    frustum.halfWidth = frustum.nearDistance / x;
    frustum.halfHeight = frustum.nearDistance / y;
    return frustum;
}

// The right and top tests use single-precision bounds from the previous
// projection. Keep those stores explicit for spheres on a clip plane.
inline bool sphereVisible(vehicle_math::Vector center, double radius, const float* matrix, const float* scale) {
    const double z = matrix[2] * center.x + matrix[14] +
                     matrix[6] * center.y + matrix[10] * center.z;
    const double rz = radius * scale[2];
    if (!(z + rz > 0)) return false;
    const double w = matrix[3] * center.x + matrix[7] * center.y +
                     matrix[11] * center.z + matrix[15];
    const double rw = radius * scale[3];
    if (!(w - rw >= z - rz)) return false;
    const double limit = double(float(w)) + float(rw);
    const double x = matrix[0] * center.x + matrix[4] * center.y +
                     matrix[8] * center.z + matrix[12];
    const double rx = radius * scale[0];
    if (!(x + rx > -limit) || double(float(x)) - float(rx) > limit) return false;
    const double y = matrix[1] * center.x + matrix[5] * center.y +
                     matrix[9] * center.z + matrix[13];
    const double ry = radius * scale[1];
    return y + ry > -float(limit) && !(y - ry > float(limit));
}
} // namespace lrc::game::scene_view
