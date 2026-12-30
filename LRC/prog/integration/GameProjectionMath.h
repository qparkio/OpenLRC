#pragma once
#include "include/native_dx9_transforms.h"

namespace lrc::game::projection {
using Matrix = dagor_native::dx9::MatrixTransform;

inline Matrix multiply(const Matrix& left, const Matrix& right) {
    Matrix result;
    for (int r = 0; r < 4; ++r) {
        const auto* row = left.value + 4 * r;
        for (int c = 0; c < 4; ++c) {
            double sum = 0;
            for (int k = 0; k < 4; ++k)
                sum += double(row[k]) * right.value[4 * k + c];
            result.value[4 * r + c] = float(sum);
        }
    }
    return result;
}

// First-row expansion used by the clip-plane path. It retained some
// products between terms and reloaded the others from single precision.
inline double determinant(const Matrix& matrix) {
    const auto* v = matrix.value;
    const double e = v[4], f = v[5], g = v[6], h = v[7];
    const double i = v[8], j = v[9], k = v[10], l = v[11];
    const double m = v[12], n = v[13], o = v[14], p = v[15];
    const double fk = f * k, fl = f * l, hj = h * j, le = l * e, ek = e * k, ej = e * j;
    const double first = fk * p + n * (l * g) + hj * o - n * (k * h) - o * float(fl) - (j * g) * p;
    const double second = ek * p + (l * g) * m + o * (i * h) - (k * h) * m - o * float(le) - (g * i) * p;
    const double third = ej * p + float(fl) * m + (i * h) * n - float(hj) * m - float(le) * n - p * (i * f);
    const double fourth =
        -(i * f) * o + ((-m * (g * j) + ((m * float(fk) + float(ej) * o) + n * (i * g))) - n * float(ek));
    return first * v[0] - second * v[1] + third * v[2] - fourth * v[3];
}

inline double minor3(const Matrix& matrix, int row, int column) {
    double v[9];
    int at = 0;
    for (int r = 0; r < 4; ++r) {
        if (r == row) continue;
        for (int c = 0; c < 4; ++c)
            if (c != column) v[at++] = matrix.value[4 * r + c];
    }
    return v[1] * v[5] * v[6] + v[0] * v[4] * v[8] + v[2] * v[3] * v[7] - v[4] * v[2] * v[6] -
           v[5] * v[0] * v[7] - v[3] * v[1] * v[8];
}

// Plane coefficients are covectors. Divide each signed minor independently,
// preserving the original IEEE results for singular projection matrices.
inline Matrix inverseTranspose(const Matrix& matrix) {
    const auto det = determinant(matrix);
    Matrix result;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            const auto v = minor3(matrix, r, c) / det;
            result.value[r * 4 + c] = float((r + c) & 1 ? -v : v);
        }
    }
    return result;
}

inline dagor_native::dx9::ClipPlane9 transform(const dagor_native::dx9::ClipPlane9& plane,
                                               const Matrix& matrix) {
    const auto component = [&](int c) {
        const auto* v = matrix.value + c;
        return float(double(plane.a) * v[0] + double(plane.b) * v[4] + double(plane.c) * v[8] +
                     double(plane.d) * v[12]);
    };
    return {component(0), component(1), component(2), component(3)};
}
} // namespace lrc::game::projection
