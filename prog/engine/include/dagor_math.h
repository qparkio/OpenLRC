// ============================================================================
// Dagor Engine 2.0 (Gaijin Entertainment / Lada Racing Club)
// 3D Math Library Header: Vectors, Matrices, Quaternions, Bounding Volumes
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "../recovery/foundation_datablock.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

// Forward declarations
struct Point2;
struct Point3;
struct Point4;
struct Matrix3;
struct TMatrix;
struct Matrix4;
struct Quat;
struct BBox3;
struct BSphere3;
struct Plane3;

// ============================================================================
// Point2 - 2D Vector
// ============================================================================
struct Point2 {
    float x, y;

    Point2() : x(0.0f), y(0.0f) {}
    Point2(float _x, float _y) : x(_x), y(_y) {}

    Point2 operator+(const Point2& b) const { return Point2(x + b.x, y + b.y); }
    Point2 operator-(const Point2& b) const { return Point2(x - b.x, y - b.y); }
    Point2 operator*(float s) const { return Point2(x * s, y * s); }
    Point2 operator/(float s) const { float inv = 1.0f / s; return Point2(x * inv, y * inv); }
    Point2& operator+=(const Point2& b) { x += b.x; y += b.y; return *this; }
    Point2& operator-=(const Point2& b) { x -= b.x; y -= b.y; return *this; }
    Point2& operator*=(float s) { x *= s; y *= s; return *this; }

    float lengthSq() const { return x * x + y * y; }
    float length() const { return std::sqrt(lengthSq()); }
    void normalize() {
        float l = length();
        if (l > 1e-6f) { float inv = 1.0f / l; x *= inv; y *= inv; }
    }
};

// ============================================================================
// Point3 - 3D Vector
// ============================================================================
struct Point3 {
    float x, y, z;

    Point3() : x(0.0f), y(0.0f), z(0.0f) {}
    Point3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Point3 operator+(const Point3& b) const { return Point3(x + b.x, y + b.y, z + b.z); }
    Point3 operator-(const Point3& b) const { return Point3(x - b.x, y - b.y, z - b.z); }
    Point3 operator-() const { return Point3(-x, -y, -z); }
    Point3 operator*(float s) const { return Point3(x * s, y * s, z * s); }
    Point3 operator/(float s) const { float inv = 1.0f / s; return Point3(x * inv, y * inv, z * inv); }
    Point3& operator+=(const Point3& b) { x += b.x; y += b.y; z += b.z; return *this; }
    Point3& operator-=(const Point3& b) { x -= b.x; y -= b.y; z -= b.z; return *this; }
    Point3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }

    float lengthSq() const { return x * x + y * y + z * z; }
    float length() const { return std::sqrt(lengthSq()); }
    void normalize() {
        float l = length();
        if (l > 1e-6f) { float inv = 1.0f / l; x *= inv; y *= inv; z *= inv; }
    }

    static float dot(const Point3& a, const Point3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    static Point3 cross(const Point3& a, const Point3& b) {
        return Point3(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        );
    }

    static Point3 lerp(const Point3& a, const Point3& b, float t) {
        return a + (b - a) * t;
    }
};

inline Point3 operator*(float s, const Point3& v) { return v * s; }

// ============================================================================
// Point4 - 4D Vector / Homogeneous Coordinates
// ============================================================================
struct Point4 {
    float x, y, z, w;

    Point4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    Point4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    Point4(const Point3& p, float _w) : x(p.x), y(p.y), z(p.z), w(_w) {}

    Point4 operator+(const Point4& b) const { return Point4(x + b.x, y + b.y, z + b.z, w + b.w); }
    Point4 operator-(const Point4& b) const { return Point4(x - b.x, y - b.y, z - b.z, w - b.w); }
    Point4 operator*(float s) const { return Point4(x * s, y * s, z * s, w * s); }
};

// ============================================================================
// Color3 & Color4
// ============================================================================
struct Color3 {
    float r, g, b;
    Color3() : r(0.0f), g(0.0f), b(0.0f) {}
    Color3(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {}
};

struct Color4 {
    float r, g, b, a;
    Color4() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}
    Color4(float _r, float _g, float _b, float _a = 1.0f) : r(_r), g(_g), b(_b), a(_a) {}
    Color4(E3DCOLOR c) {
        a = ((c >> 24) & 0xFF) / 255.0f;
        r = ((c >> 16) & 0xFF) / 255.0f;
        g = ((c >> 8) & 0xFF) / 255.0f;
        b = (c & 0xFF) / 255.0f;
    }
    E3DCOLOR toE3DCOLOR() const {
        return E3DCOLOR_ARGB(
            (uint8_t)(std::clamp(a, 0.0f, 1.0f) * 255.0f),
            (uint8_t)(std::clamp(r, 0.0f, 1.0f) * 255.0f),
            (uint8_t)(std::clamp(g, 0.0f, 1.0f) * 255.0f),
            (uint8_t)(std::clamp(b, 0.0f, 1.0f) * 255.0f)
        );
    }
};

// ============================================================================
// Matrix3 - 3x3 Rotation / Orientation Matrix
// ============================================================================
struct Matrix3 {
    float m[3][3];

    Matrix3();
    static Matrix3 IDENT;

    void identity();
    Matrix3 operator*(const Matrix3& b) const;
    Point3 operator*(const Point3& v) const;
    Matrix3 transpose() const;
    float det() const;
    bool inverse(Matrix3& out) const;

    static Matrix3 rotateX(float rad);
    static Matrix3 rotateY(float rad);
    static Matrix3 rotateZ(float rad);
};

// ============================================================================
// TMatrix - 4x3 Affine Transformation Matrix (3 rows rotation, 1 row pos)
// In Dagor Engine: m[0..2] are axis vectors (X, Y, Z), m[3] is position.
// ============================================================================
struct TMatrix {
    Point3 m[4]; // m[0]=right, m[1]=up, m[2]=forward/dir, m[3]=pos

    TMatrix();
    using FoundationMatrix = lrc::foundation::AffineMatrix;
    explicit TMatrix(const FoundationMatrix& value) noexcept;
    FoundationMatrix toFoundation() const noexcept;
    static TMatrix IDENT;
    static TMatrix ZERO;

    void identity();
    Point3 getcol(int c) const;
    void setcol(int c, const Point3& col);

    Point3 operator*(const Point3& p) const; // Transform point (includes translation)
    Point3 rotate(const Point3& v) const;    // Transform vector (rotation only)
    TMatrix operator*(const TMatrix& b) const;
    bool inverse(TMatrix& out) const;

    static TMatrix translation(const Point3& pos);
    static TMatrix rotationX(float rad);
    static TMatrix rotationY(float rad);
    static TMatrix rotationZ(float rad);
    static TMatrix scaling(const Point3& scale);
};

// ============================================================================
// Matrix4 - 4x4 Projection & View-Projection Matrix
// ============================================================================
struct Matrix4 {
    float m[4][4];

    Matrix4();
    static Matrix4 IDENT;
    void identity();
    Matrix4 operator*(const Matrix4& b) const;
    Point4 operator*(const Point4& v) const;

    static Matrix4 perspectiveFovLH(float fovY, float aspect, float zn, float zf);
    static Matrix4 orthoLH(float w, float h, float zn, float zf);
    static Matrix4 lookAtLH(const Point3& eye, const Point3& at, const Point3& up);
};

// ============================================================================
// Quat - Quaternion (Orientation & Interpolation)
// ============================================================================
struct Quat {
    float x, y, z, w;

    Quat() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    Quat(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

    static Quat IDENT;

    void identity() { x = y = z = 0.0f; w = 1.0f; }
    void normalize();
    Matrix3 toMatrix3() const;
    TMatrix toTMatrix() const;
    Quat operator*(const Quat& q) const;
    static Quat slerp(const Quat& a, const Quat& b, float t);
    static Quat fromAxisAngle(const Point3& axis, float angleRad);
};

// ============================================================================
// BBox3 - Axis-Aligned Bounding Box
// ============================================================================
struct BBox3 {
    Point3 bmin;
    Point3 bmax;

    BBox3() { setEmpty(); }
    BBox3(const Point3& _min, const Point3& _max) : bmin(_min), bmax(_max) {}

    void setEmpty() {
        bmin = Point3(1e30f, 1e30f, 1e30f);
        bmax = Point3(-1e30f, -1e30f, -1e30f);
    }

    bool isEmpty() const {
        return bmin.x > bmax.x || bmin.y > bmax.y || bmin.z > bmax.z;
    }

    void addPoint(const Point3& p) {
        bmin.x = (std::min)(bmin.x, p.x);
        bmin.y = (std::min)(bmin.y, p.y);
        bmin.z = (std::min)(bmin.z, p.z);
        bmax.x = (std::max)(bmax.x, p.x);
        bmax.y = (std::max)(bmax.y, p.y);
        bmax.z = (std::max)(bmax.z, p.z);
    }

    void addBox(const BBox3& box) {
        if (!box.isEmpty()) {
            addPoint(box.bmin);
            addPoint(box.bmax);
        }
    }

    Point3 center() const { return (bmin + bmax) * 0.5f; }
    Point3 size() const { return bmax - bmin; }

    bool contains(const Point3& p) const {
        return (p.x >= bmin.x && p.x <= bmax.x &&
                p.y >= bmin.y && p.y <= bmax.y &&
                p.z >= bmin.z && p.z <= bmax.z);
    }

    bool intersects(const BBox3& b) const {
        return !(b.bmax.x < bmin.x || b.bmin.x > bmax.x ||
                 b.bmax.y < bmin.y || b.bmin.y > bmax.y ||
                 b.bmax.z < bmin.z || b.bmin.z > bmax.z);
    }
};

// ============================================================================
// BSphere3 - Bounding Sphere
// ============================================================================
struct BSphere3 {
    Point3 c;
    float r;

    BSphere3() : c(Point3(0, 0, 0)), r(0.0f) {}
    BSphere3(const Point3& _c, float _r) : c(_c), r(_r) {}

    bool contains(const Point3& p) const {
        return (p - c).lengthSq() <= (r * r);
    }

    bool intersects(const BSphere3& s) const {
        float distSq = (s.c - c).lengthSq();
        float radiusSum = r + s.r;
        return distSq <= (radiusSum * radiusSum);
    }
};

// ============================================================================
// Plane3 - 3D Plane Equation: dot(n, p) + d = 0
// ============================================================================
struct Plane3 {
    Point3 n; // normal
    float d;  // distance from origin

    Plane3() : n(Point3(0, 1, 0)), d(0.0f) {}
    Plane3(const Point3& _n, float _d) : n(_n), d(_d) {}
    Plane3(const Point3& p0, const Point3& p1, const Point3& p2) {
        Point3 e1 = p1 - p0;
        Point3 e2 = p2 - p0;
        n = Point3::cross(e1, e2);
        n.normalize();
        d = -Point3::dot(n, p0);
    }

    float distanceTo(const Point3& p) const {
        return Point3::dot(n, p) + d;
    }
};
