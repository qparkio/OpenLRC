#pragma once

#include "GameVehiclePhysicalImpact.h"
#include "GamePhysicalCapsule.h"
#include "GamePhysicalVector.h"

namespace lrc::game::contact {
using vehicle_math::Vector;
using Object = NativePhysicalObjectStorage;
using Material = NativePhysicalSegmentMaterial;
using Point = NativeScoreVector;
using Matrix = NativeScoreTransform;

struct Contact {
    Point first, second, normal;
    Material* own = nullptr;
    Material* other = nullptr;
};

struct ContactState {
    Point center, previous, momentum;
    Matrix inertia{}, inverse;
    float inverseMass;

    Vector motionAt(Point p) const {
        const auto spin = vehicle_math::rotate(inverse, momentum);
        const Vector velocity = (Vector(center) - previous).store();
        return spin.cross(Vector(p) - center) + velocity;
    }
};

// R is the skew matrix of the contact lever arm. Each body contributes
// -R * inverseInertia * R to the inverse effective mass at the contact.
struct ContactMass {
    double values[9]{};
    Matrix matrix{}, inverse{};

    explicit ContactMass(double inverseMass) {
        values[0] = values[4] = values[8] = float(inverseMass);
    }

    void add(Vector offset, const Matrix& inertia, bool keepPrecision) {
        const Vector arm = offset.store();
        const Vector lever = keepPrecision ? offset : arm;
        Vector rows[] = {{0, -lever.z, lever.y}, {lever.z, 0, -arm.x}, {-arm.y, arm.x, 0}};
        for (auto& row : rows) {
            row = Vector{row.dot(vehicle_math::axis(inertia, 0)),
                         row.dot(vehicle_math::axis(inertia, 1)),
                         row.dot(vehicle_math::axis(inertia, 2))}.store();
        }
        for (int i = 0; i < 3; ++i) {
            const Vector product = rows[i].cross(arm);
            values[i] -= i < 2 ? float(product.x) : product.x;
            values[i+3] -= i < 2 ? float(product.y) : product.y;
            values[i+6] -= i < 2 ? float(product.z) : product.z;
        }
    }

    void store() {
        for (int i = 0; i < 9; ++i) matrix.columns[i] = float(values[i]);
    }

    void invert() {
        store();
        // Keep the live products until the determinant and first column
        // have been evaluated. The remaining cofactors use stored floats.
        const auto* m = matrix.columns;
        const double a=m[0], b=m[3], c=m[6], d=m[1], e=m[4], f=m[7], g=m[2], h=m[5], i=m[8];
        const double ae = values[0]*values[4];
        const double dh = values[1]*values[5];
        const double bf = values[3]*values[7];
        const double det = values[8]*ae + dh*c + bf*g - c*(g*values[4])
                         - values[3]*values[1]*i - h*f*a;
        const double adj[] = {values[4]*i-f*h, f*g-values[1]*i, float(dh)-values[4]*g,
                              c*h-b*i, a*i-c*g, b*g-a*h,
                              float(bf)-c*e, c*d-a*f, float(ae)-b*d};
        for (int k = 0; k < 9; ++k) inverse.columns[k] = float(adj[k] / det);
    }

    ContactMass(const ContactState& a, const Contact& hit) : ContactMass(a.inverseMass) {
        add(Vector(hit.first) - a.center, a.inverse, true);
        invert();
    }

    ContactMass(const ContactState& a, const ContactState& b, const Contact& hit, bool fromCell)
        : ContactMass(double(a.inverseMass) + b.inverseMass) {
        add(Vector(hit.first) - a.center, a.inverse, true);
        for (auto& value : values) value = float(value);
        // Both levers use the first body's tensor in the original pair solver.
        // Each body's own tensor is used again when applying its rotation.
        add(Vector(hit.second) - b.center, a.inverse, fromCell);
        invert();
    }

    PhysicalContactFrames frames(const ContactState& body) const {
        return {{&body.center, &body.previous, &body.momentum, body.inertia.columns,
                 body.inverse.columns, matrix.columns}};
    }

    Point separate(const Contact& hit) const {
        const auto gap = Vector(hit.second) - hit.first;
        auto correction = vehicle_math::rotate(inverse, gap.store()).store();
        correction.x = float(vehicle_math::rotate(inverse, gap).x);
        return correction;
    }
};

// Both the live solver and replay call the same virtual handlers. Replay
// retains their effects but does not apply the returned impulse a second time.
inline Point respondToGround(Object& obj, int index, float dt, const Contact& hit,
        const ContactState& state, const ContactMass& mass, Point relative, int ground, int material) {
    Point impulse;
    using Respond = Point* (__thiscall*)(Object*, Point*, int, float, const Point*, const Point*,
        const Point*, PhysicalContactFrames, const float*, Point*, int, int);
    const auto respond = reinterpret_cast<Respond>(obj.methods->unknown24[3]);
    respond(&obj, &impulse, index, dt, &hit.first, &hit.second, &hit.normal,
            mass.frames(state), mass.inverse.columns, &relative, ground, material);
    return impulse;
}

inline Point respondToPair(Object& obj, int index, Object& other, int otherIndex, float dt,
        const Contact& hit, const ContactState& a, const ContactMass& mass, Point relative) {
    Point impulse;
    using Respond = Point* (__thiscall*)(Object*, Point*, int, Object*, int, float, const Point*,
        const Point*, const Point*, PhysicalContactFrames, const float*, Point*, int, int);
    const auto respond = reinterpret_cast<Respond>(obj.methods->unknown24[4]);
    respond(&obj, &impulse, index, &other, otherIndex, dt, &hit.first, &hit.second, &hit.normal,
        mass.frames(a), mass.inverse.columns, &relative, hit.other->material, hit.own->material);
    return impulse;
}

inline bool wheelContact(Object& obj, int wheelIndex, const Point* from, Point* to) {
    using Wheel = std::uint8_t (__thiscall*)(Object*, int, const Point*, Point*);
    return reinterpret_cast<Wheel>(obj.methods->unknown24[5])(&obj, wheelIndex, from, to) != 0;
}
} // namespace lrc::game::contact
