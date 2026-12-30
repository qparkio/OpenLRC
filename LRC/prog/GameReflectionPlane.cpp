#include "reftex.h"
#include "game/GamePhysicalVector.h"
#include <cmath>

namespace lrc::game {
// Jacobi diagonalization for a symmetric 3x3 covariance matrix. Only the
// upper triangle is used as scratch. Each output column is an eigenvector.
int SolveGameReflectionJacobi(float* const* matrix, float* values, float* const* vectors) {
    float base[3], shift[3]{};
    for (int i = 0; i < 3; ++i) {
        base[i] = values[i] = matrix[i][i];
        for (int j = 0; j < 3; ++j)
            vectors[i][j] = i == j ? 1.f : 0.f;
    }
    int rotations = 0;
    for (int sweep = 0; sweep < 50; ++sweep) {
        double sum = 0;
        for (int row = 1; row >= 0; --row)
            for (int col = 2; col > row; --col)
                sum += std::abs(matrix[row][col]);
        if (sum == 0) break;
        const double threshold = sweep < 3 ? sum * 0.2 / 9 : 0;
        for (int p = 0; p < 2; ++p) {
            for (int q = p + 1; q < 3; ++q) {
                const double a = matrix[p][q];
                const double size = std::abs(a);
                const double tiny = size * 1.e12;
                if (sweep >= 3 && std::abs(values[p]) > tiny && std::abs(values[q]) > tiny) {
                    matrix[p][q] = 0;
                    continue;
                }
                if (size <= threshold) continue;
                const double theta = (double(values[q]) - values[p]) * 0.5 / a;
                const double t = (theta < 0 ? -1.0 : 1.0) / (std::abs(theta) + std::sqrt(1 + theta * theta));
                const double cosine = 1 / std::sqrt(1 + t * t);
                const double sine = t * cosine;
                const double tau = sine / (1 + cosine);
                const double delta = t * a;
                shift[p] = float(shift[p] - delta);
                shift[q] = float(shift[q] + delta);
                values[p] = float(values[p] - delta);
                values[q] = float(values[q] + delta);
                matrix[p][q] = 0;
                const auto rotate = [=](float& x, float& y) {
                    const double u = x, v = y;
                    x = float(u - sine * (v + tau * u));
                    y = float(v + sine * (u - tau * v));
                };
                for (int i = 0; i < p; ++i)
                    rotate(matrix[i][p], matrix[i][q]);
                for (int i = p + 1; i < q; ++i)
                    rotate(matrix[p][i], matrix[i][q]);
                for (int i = q + 1; i < 3; ++i)
                    rotate(matrix[p][i], matrix[q][i]);
                for (int i = 0; i < 3; ++i)
                    rotate(vectors[i][p], vectors[i][q]);
                ++rotations;
            }
        }
        for (int i = 0; i < 3; ++i) {
            base[i] += shift[i];
            values[i] = base[i];
            shift[i] = 0;
        }
    }
    return rotations;
}
std::uint32_t __fastcall FitGameReflectionPlane(ScoreNativeTable<NativeScoreVector>* points,
                                                NativeScoreVector* normal, NativeScoreVector* center) {
    if (points->count < 3) return 0;
    using vehicle_math::Vector;
    Vector sum;
    for (int i = points->count - 1; i >= 0; --i)
        sum = sum + points->entries[i];
    *center = (sum / points->count).store();

    // Preserve the accumulation order and the two single-precision sums
    // used for the last column. A near-flat road is sensitive to rounding.
    double xx = 0, xy = 0, xz = 0, yy = 0;
    float yz = 0, zz = 0;
    for (int i = points->count - 1; i >= 0; --i) {
        const auto d = Vector(points->entries[i]) - *center;
        xx += d.x * d.x;
        xy += d.x * d.y;
        xz += d.x * d.z;
        yy += d.y * d.y;
        yz = float(yz + d.y * d.z);
        zz = float(zz + d.z * d.z);
    }
    float matrix[3][3]{{float(xx), float(xy), float(xz)}, {float(xy), float(yy), yz}, {float(xz), yz, zz}};
    float vectors[3][3], values[3];
    float* a[]{matrix[0], matrix[1], matrix[2]};
    float* v[]{vectors[0], vectors[1], vectors[2]};
    SolveGameReflectionJacobi(a, values, v);
    int column = values[1] < values[0] ? 1 : 0;
    if (values[2] < values[column]) column = 2;
    *normal = {vectors[0][column], vectors[1][column], vectors[2][column]};
    return 1;
}
} // namespace lrc::game
