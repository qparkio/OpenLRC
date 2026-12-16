// ============================================================================
// Dagor Engine 2.0 (Gaijin Entertainment / Lada Racing Club)
// 3D Math Implementation: Matrix3, TMatrix, Matrix4, Quat
// ============================================================================

#include "include/dagor_math.h"
#include "recovery/foundation_datablock.h"
#include <cstring>
#include <cmath>
#include <type_traits>

static_assert(std::is_standard_layout_v<TMatrix>);
static_assert(sizeof(Point3) == 3 * sizeof(float));
static_assert(sizeof(TMatrix) == 48 && offsetof(TMatrix, m) == 0);
static_assert(sizeof(TMatrix) == sizeof(TMatrix::FoundationMatrix));

// ============================================================================
// Matrix3 Implementation
// ============================================================================
Matrix3 Matrix3::IDENT = Matrix3();

Matrix3::Matrix3() {
    identity();
}

void Matrix3::identity() {
    std::memset(m, 0, sizeof(m));
    m[0][0] = m[1][1] = m[2][2] = 1.0f;
}

Matrix3 Matrix3::operator*(const Matrix3& b) const {
    Matrix3 res;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            res.m[r][c] = m[r][0] * b.m[0][c] +
                          m[r][1] * b.m[1][c] +
                          m[r][2] * b.m[2][c];
        }
    }
    return res;
}

Point3 Matrix3::operator*(const Point3& v) const {
    return Point3(
        m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
        m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
        m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z
    );
}

Matrix3 Matrix3::transpose() const {
    Matrix3 res;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            res.m[r][c] = m[c][r];
        }
    }
    return res;
}

float Matrix3::det() const {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
           m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
           m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

bool Matrix3::inverse(Matrix3& out) const {
    float d = det();
    if (std::abs(d) < 1e-7f) {
        return false;
    }
    float invDet = 1.0f / d;
    out.m[0][0] = (m[1][1] * m[2][2] - m[1][2] * m[2][1]) * invDet;
    out.m[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * invDet;
    out.m[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * invDet;

    out.m[1][0] = (m[1][2] * m[2][0] - m[1][0] * m[2][2]) * invDet;
    out.m[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * invDet;
    out.m[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * invDet;

    out.m[2][0] = (m[1][0] * m[2][1] - m[1][1] * m[2][0]) * invDet;
    out.m[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * invDet;
    out.m[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * invDet;
    return true;
}

Matrix3 Matrix3::rotateX(float rad) {
    Matrix3 res;
    float c = std::cos(rad), s = std::sin(rad);
    res.m[1][1] = c;  res.m[1][2] = -s;
    res.m[2][1] = s;  res.m[2][2] = c;
    return res;
}

Matrix3 Matrix3::rotateY(float rad) {
    Matrix3 res;
    float c = std::cos(rad), s = std::sin(rad);
    res.m[0][0] = c;  res.m[0][2] = s;
    res.m[2][0] = -s; res.m[2][2] = c;
    return res;
}

Matrix3 Matrix3::rotateZ(float rad) {
    Matrix3 res;
    float c = std::cos(rad), s = std::sin(rad);
    res.m[0][0] = c;  res.m[0][1] = -s;
    res.m[1][0] = s;  res.m[1][1] = c;
    return res;
}

// ============================================================================
// TMatrix Implementation (Dagor 4x3 Affine Transform)
// ============================================================================
TMatrix TMatrix::IDENT = TMatrix();
TMatrix TMatrix::ZERO = []{
    TMatrix z;
    z.m[0] = Point3(0,0,0);
    z.m[1] = Point3(0,0,0);
    z.m[2] = Point3(0,0,0);
    z.m[3] = Point3(0,0,0);
    return z;
}();

TMatrix::TMatrix() {
    identity();
}

TMatrix::TMatrix(const FoundationMatrix& value) noexcept {
    for (int column = 0; column < 4; ++column) {
        m[column] = Point3(value.m[column * 3], value.m[column * 3 + 1],
                           value.m[column * 3 + 2]);
    }
}

TMatrix::FoundationMatrix TMatrix::toFoundation() const noexcept {
    FoundationMatrix value{};
    for (int column = 0; column < 4; ++column) {
        value.m[column * 3] = m[column].x;
        value.m[column * 3 + 1] = m[column].y;
        value.m[column * 3 + 2] = m[column].z;
    }
    return value;
}

void TMatrix::identity() {
    *this = TMatrix(lrc::foundation::IdentityAffineMatrix());
}

Point3 TMatrix::getcol(int c) const {
    if (c >= 0 && c < 4) return m[c];
    return Point3(0, 0, 0);
}

void TMatrix::setcol(int c, const Point3& col) {
    if (c >= 0 && c < 4) m[c] = col;
}

Point3 TMatrix::operator*(const Point3& p) const {
    return Point3(
        m[0].x * p.x + m[1].x * p.y + m[2].x * p.z + m[3].x,
        m[0].y * p.x + m[1].y * p.y + m[2].y * p.z + m[3].y,
        m[0].z * p.x + m[1].z * p.y + m[2].z * p.z + m[3].z
    );
}

Point3 TMatrix::rotate(const Point3& v) const {
    return Point3(
        m[0].x * v.x + m[1].x * v.y + m[2].x * v.z,
        m[0].y * v.x + m[1].y * v.y + m[2].y * v.z,
        m[0].z * v.x + m[1].z * v.y + m[2].z * v.z
    );
}

TMatrix TMatrix::operator*(const TMatrix& b) const {
    TMatrix res;
    res.m[0] = rotate(b.m[0]);
    res.m[1] = rotate(b.m[1]);
    res.m[2] = rotate(b.m[2]);
    res.m[3] = (*this) * b.m[3];
    return res;
}

bool TMatrix::inverse(TMatrix& out) const {
    Matrix3 rot;
    rot.m[0][0] = m[0].x; rot.m[0][1] = m[1].x; rot.m[0][2] = m[2].x;
    rot.m[1][0] = m[0].y; rot.m[1][1] = m[1].y; rot.m[1][2] = m[2].y;
    rot.m[2][0] = m[0].z; rot.m[2][1] = m[1].z; rot.m[2][2] = m[2].z;

    Matrix3 invRot;
    if (!rot.inverse(invRot)) {
        return false;
    }

    out.m[0] = Point3(invRot.m[0][0], invRot.m[1][0], invRot.m[2][0]);
    out.m[1] = Point3(invRot.m[0][1], invRot.m[1][1], invRot.m[2][1]);
    out.m[2] = Point3(invRot.m[0][2], invRot.m[1][2], invRot.m[2][2]);
    out.m[3] = -(out.rotate(m[3]));
    return true;
}

TMatrix TMatrix::translation(const Point3& pos) {
    TMatrix res;
    res.m[3] = pos;
    return res;
}

TMatrix TMatrix::rotationX(float rad) {
    TMatrix res;
    float c = std::cos(rad), s = std::sin(rad);
    res.m[1] = Point3(0.0f, c, s);
    res.m[2] = Point3(0.0f, -s, c);
    return res;
}

TMatrix TMatrix::rotationY(float rad) {
    TMatrix res;
    float c = std::cos(rad), s = std::sin(rad);
    res.m[0] = Point3(c, 0.0f, -s);
    res.m[2] = Point3(s, 0.0f, c);
    return res;
}

TMatrix TMatrix::rotationZ(float rad) {
    TMatrix res;
    float c = std::cos(rad), s = std::sin(rad);
    res.m[0] = Point3(c, s, 0.0f);
    res.m[1] = Point3(-s, c, 0.0f);
    return res;
}

TMatrix TMatrix::scaling(const Point3& scale) {
    TMatrix res;
    res.m[0] = Point3(scale.x, 0.0f, 0.0f);
    res.m[1] = Point3(0.0f, scale.y, 0.0f);
    res.m[2] = Point3(0.0f, 0.0f, scale.z);
    return res;
}

// ============================================================================
// Matrix4 Implementation
// ============================================================================
Matrix4 Matrix4::IDENT = Matrix4();

Matrix4::Matrix4() {
    identity();
}

void Matrix4::identity() {
    std::memset(m, 0, sizeof(m));
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
}

Matrix4 Matrix4::operator*(const Matrix4& b) const {
    Matrix4 res;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            res.m[r][c] = m[r][0] * b.m[0][c] +
                          m[r][1] * b.m[1][c] +
                          m[r][2] * b.m[2][c] +
                          m[r][3] * b.m[3][c];
        }
    }
    return res;
}

Point4 Matrix4::operator*(const Point4& v) const {
    return Point4(
        m[0][0]*v.x + m[0][1]*v.y + m[0][2]*v.z + m[0][3]*v.w,
        m[1][0]*v.x + m[1][1]*v.y + m[1][2]*v.z + m[1][3]*v.w,
        m[2][0]*v.x + m[2][1]*v.y + m[2][2]*v.z + m[2][3]*v.w,
        m[3][0]*v.x + m[3][1]*v.y + m[3][2]*v.z + m[3][3]*v.w
    );
}

Matrix4 Matrix4::perspectiveFovLH(float fovY, float aspect, float zn, float zf) {
    Matrix4 res;
    std::memset(res.m, 0, sizeof(res.m));
    float yScale = 1.0f / std::tan(fovY * 0.5f);
    float xScale = yScale / aspect;
    res.m[0][0] = xScale;
    res.m[1][1] = yScale;
    res.m[2][2] = zf / (zf - zn);
    res.m[2][3] = 1.0f;
    res.m[3][2] = -zn * zf / (zf - zn);
    res.m[3][3] = 0.0f;
    return res;
}

Matrix4 Matrix4::orthoLH(float w, float h, float zn, float zf) {
    Matrix4 res;
    std::memset(res.m, 0, sizeof(res.m));
    res.m[0][0] = 2.0f / w;
    res.m[1][1] = 2.0f / h;
    res.m[2][2] = 1.0f / (zf - zn);
    res.m[3][2] = -zn / (zf - zn);
    res.m[3][3] = 1.0f;
    return res;
}

Matrix4 Matrix4::lookAtLH(const Point3& eye, const Point3& at, const Point3& up) {
    Point3 zaxis = at - eye;
    zaxis.normalize();
    Point3 xaxis = Point3::cross(up, zaxis);
    xaxis.normalize();
    Point3 yaxis = Point3::cross(zaxis, xaxis);

    Matrix4 res;
    res.m[0][0] = xaxis.x; res.m[0][1] = yaxis.x; res.m[0][2] = zaxis.x; res.m[0][3] = 0.0f;
    res.m[1][0] = xaxis.y; res.m[1][1] = yaxis.y; res.m[1][2] = zaxis.y; res.m[1][3] = 0.0f;
    res.m[2][0] = xaxis.z; res.m[2][1] = yaxis.z; res.m[2][2] = zaxis.z; res.m[2][3] = 0.0f;
    res.m[3][0] = -Point3::dot(xaxis, eye);
    res.m[3][1] = -Point3::dot(yaxis, eye);
    res.m[3][2] = -Point3::dot(zaxis, eye);
    res.m[3][3] = 1.0f;
    return res;
}

// ============================================================================
// Quat Implementation
// ============================================================================
Quat Quat::IDENT = Quat(0.0f, 0.0f, 0.0f, 1.0f);

void Quat::normalize() {
    float magSq = x*x + y*y + z*z + w*w;
    if (magSq > 1e-6f) {
        float inv = 1.0f / std::sqrt(magSq);
        x *= inv; y *= inv; z *= inv; w *= inv;
    }
}

Matrix3 Quat::toMatrix3() const {
    Matrix3 res;
    float xx = x * x, yy = y * y, zz = z * z;
    float xy = x * y, xz = x * z, yz = y * z;
    float wx = w * x, wy = w * y, wz = w * z;

    res.m[0][0] = 1.0f - 2.0f * (yy + zz);
    res.m[0][1] = 2.0f * (xy - wz);
    res.m[0][2] = 2.0f * (xz + wy);

    res.m[1][0] = 2.0f * (xy + wz);
    res.m[1][1] = 1.0f - 2.0f * (xx + zz);
    res.m[1][2] = 2.0f * (yz - wx);

    res.m[2][0] = 2.0f * (xz - wy);
    res.m[2][1] = 2.0f * (yz + wx);
    res.m[2][2] = 1.0f - 2.0f * (xx + yy);
    return res;
}

TMatrix Quat::toTMatrix() const {
    Matrix3 m3 = toMatrix3();
    TMatrix res;
    res.m[0] = Point3(m3.m[0][0], m3.m[1][0], m3.m[2][0]);
    res.m[1] = Point3(m3.m[0][1], m3.m[1][1], m3.m[2][1]);
    res.m[2] = Point3(m3.m[0][2], m3.m[1][2], m3.m[2][2]);
    res.m[3] = Point3(0.0f, 0.0f, 0.0f);
    return res;
}

Quat Quat::operator*(const Quat& q) const {
    return Quat(
        w * q.x + x * q.w + y * q.z - z * q.y,
        w * q.y - x * q.z + y * q.w + z * q.x,
        w * q.z + x * q.y - y * q.x + z * q.w,
        w * q.w - x * q.x - y * q.y - z * q.z
    );
}

Quat Quat::slerp(const Quat& a, const Quat& b, float t) {
    float cosHalfTheta = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    Quat end = b;
    if (cosHalfTheta < 0.0f) {
        end = Quat(-b.x, -b.y, -b.z, -b.w);
        cosHalfTheta = -cosHalfTheta;
    }

    if (std::abs(cosHalfTheta) >= 1.0f) {
        return a;
    }

    float halfTheta = std::acos(cosHalfTheta);
    float sinHalfTheta = std::sqrt(1.0f - cosHalfTheta * cosHalfTheta);

    if (std::abs(sinHalfTheta) < 0.001f) {
        return Quat(
            a.x * 0.5f + end.x * 0.5f,
            a.y * 0.5f + end.y * 0.5f,
            a.z * 0.5f + end.z * 0.5f,
            a.w * 0.5f + end.w * 0.5f
        );
    }

    float ratioA = std::sin((1.0f - t) * halfTheta) / sinHalfTheta;
    float ratioB = std::sin(t * halfTheta) / sinHalfTheta;

    return Quat(
        a.x * ratioA + end.x * ratioB,
        a.y * ratioA + end.y * ratioB,
        a.z * ratioA + end.z * ratioB,
        a.w * ratioA + end.w * ratioB
    );
}

Quat Quat::fromAxisAngle(const Point3& axis, float angleRad) {
    float halfAngle = angleRad * 0.5f;
    float s = std::sin(halfAngle);
    Point3 normAxis = axis;
    normAxis.normalize();
    return Quat(normAxis.x * s, normAxis.y * s, normAxis.z * s, std::cos(halfAngle));
}
