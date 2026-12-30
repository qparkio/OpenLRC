#include "ShaderMeshTangentBasis.h"
#include "ShaderMeshTangentArithmetic.h"

namespace dagor_native::shaders {
namespace {
using tangent_detail::Vector;
using tangent_detail::Store;

// Negate before the multiply. Moving the sign to the product changes
// cancellation and can flip handedness under directed rounding.
inline double opposite(double x) {
    volatile double negative = -x;
    return negative;
}
inline tangent_detail::Extended opposite(tangent_detail::Extended x) { return -x; }

template<class Real>
void basis(const ShaderMeshPoint3& normal, const ShaderMeshPoint3& p0, const ShaderMeshPoint3& p1,
           const ShaderMeshPoint3& p2, const ShaderMeshTexCoord& uv0, const ShaderMeshTexCoord& uv1,
           const ShaderMeshTexCoord& uv2, ShaderMeshPoint3& tangent, ShaderMeshPoint3& bitangent) {
    const Vector<Real> a{Real(p1.x) - p0.x, Real(p1.y) - p0.y, Real(p1.z) - p0.z};
    const Vector<Real> b{Real(p2.x) - p0.x, Real(p2.y) - p0.y, Real(p2.z) - p0.z};
    const Real duA = Store(Real(uv1.u) - uv0.u), duB = Store(Real(uv2.u) - uv0.u);
    const Real dvA = Real(uv1.v) - uv0.v, dvB = Real(uv2.v) - uv0.v;

    // Preserve the single-precision writes before each normalization and
    // the unrounded bitangent used to determine the orientation of the basis.
    tangent = Vector<Real>{a.x * dvB - b.x * dvA, a.y * dvB - b.y * dvA, a.z * dvB - b.z * dvA}.store();
    bitangent = Vector<Real>{b.x * duA - Store(a.x) * duB, Store(b.y) * duA - Store(a.y) * duB,
                             b.z * duA - Store(a.z) * duB}.store();
    tangent = Vector<Real>{tangent.x, tangent.y, tangent.z}.normalized().store();
    const auto unit = Vector<Real>{bitangent.x, bitangent.y, bitangent.z}.normalized();
    bitangent = unit.store();

    const auto x = tangent.y * unit.z + opposite(unit.y) * tangent.z;
    const auto y = unit.x * tangent.z + opposite(unit.z) * tangent.x;
    const auto z = unit.y * tangent.x + opposite(unit.x) * tangent.y;
    if (tangent_detail::NegativeOrUnordered(x * normal.x + y * normal.y + z * normal.z)) {
        tangent = {-tangent.x, -tangent.y, -tangent.z};
        bitangent = {-bitangent.x, -bitangent.y, -bitangent.z};
    }
}
} // namespace

void ComputeShaderMeshTangentBasis(const ShaderMeshPoint3& normal, const ShaderMeshPoint3& p0,
    const ShaderMeshPoint3& p1, const ShaderMeshPoint3& p2, const ShaderMeshTexCoord& uv0,
    const ShaderMeshTexCoord& uv1, const ShaderMeshTexCoord& uv2, ShaderMeshPoint3& tangent,
    ShaderMeshPoint3& bitangent) {
    const auto compute = tangent_detail::extendedPrecision() ? basis<tangent_detail::Extended> : basis<double>;
    compute(normal, p0, p1, p2, uv0, uv1, uv2, tangent, bitangent);
}
} // namespace dagor_native::shaders
