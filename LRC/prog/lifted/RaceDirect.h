#pragma once
#include "RaceAnimated.h"
#include "game/ScoreAffineTransform.h"

namespace {
namespace camera_state {
using Rotation = lrc::foundation::Vector4;
double rotationDot(const Rotation& a, const Rotation& b) {
    return double(a.x)*b.x + double(a.y)*b.y + double(a.z)*b.z + double(a.w)*b.w;
}
Rotation combineRotations(const Rotation& a, const Rotation& b, double u, double v) {
    return {float(a.x*u+b.x*v),float(a.y*u+b.y*v),float(a.z*u+b.z*v),float(a.w*u+b.w*v)};
}

// The animation exporter uses a polynomial time correction and a short
// inverse-root refinement. Exact SLERP here would change the authored motion.
Rotation blendKeys(const Rotation& a, const Rotation& b, double t) {
    const double dot = rotationDot(a,b);
    const double k = 1 - .8227969f*std::abs(dot);
    const double correction = k*k*.5854922f;
    const auto warp = [&](double u) { return u*(1 + correction + correction*u*(2*u-3)); };
    const double weight = t > .5 ? 1 - warp(1-t) : warp(t);
    const auto result = combineRotations(a, b, 1-weight, dot < 0 ? -weight : weight);
    const double n = rotationDot(result, result);
    const auto refine = [](double x) { return 1.0214351f - .5325156f*(x-.959066f); };
    double factor = refine(n);
    if (n <= .91521198) factor *= refine(n*factor*factor);
    if (n <= .6521197) factor *= refine(n*factor*factor);
    return combineRotations(result, {}, factor, 0);
}
Rotation sampleOrientation(const Track& track, int tick) {
    const auto [i, fraction] = findSample(track, tick);
    const auto* keys = track.keys.quaternions;
    auto read = [](const float* p) { return Rotation{p[0],p[1],p[2],p[3]}; };
    const auto* key = keys[i].coefficients;
    const auto start = read(key+4);
    if (!fraction) return start;
    const float t = float(fraction);
    const auto ends = blendKeys(start, read(keys[i+1].coefficients+4), t);
    const auto handles = blendKeys(read(key+8), read(key+12), t);
    return blendKeys(ends, handles, 2*t*(1-t));
}

Transform pose(const Rotation& q, const Vector& eye) {
    return lrc::game::QuaternionTransform(eye, q.x, q.y, q.z, q.w);
}

Rotation basisRotation(const Transform& basis) {
    const auto* m = basis.columns;
    const double det = double(m[0])*m[4]*m[8] + double(m[1])*m[5]*m[6] + double(m[2])*m[3]*m[7]
                     - double(m[6])*m[4]*m[2] - double(m[7])*m[5]*m[0] - double(m[8])*m[3]*m[1];
    const double flip = det < 0 ? -1 : 1;
    const auto part = [](double value) { return float(std::sqrt((std::max)(value,0.0))*.5); };
    const double a = m[0], b = m[4], c = m[8]*flip;
    const float x = part(1+a-b-c), y = part(1-a+b-c), z = part(1-a-b+c), w = part(1+a+b+c);
    // Retain the sign convention for nearly singular and reflected car axes.
    double best = (std::numeric_limits<float>::max)();
    Rotation result{};
    for (float i : {x,-x}) for (float j : {y,-y})
        for (float k : {z,-z}) for (float s : {w,-w}) {
            const Rotation q{i,j,k,s};
            const auto candidate = pose(q,{});
            double error = 0;
            for (int n : {1,2,3,5,6,7}) {
                const double delta = candidate.columns[n]-m[n]*(n>=6 ? flip : 1);
                error += delta*delta;
            }
            if (error < best) { best = error; result = q; }
        }
    return result;
}
Rotation product(const Rotation& a, const Rotation& b) {
    const double x = a.x, y = a.y, z = a.z, w = a.w;
    return {float(x*b.w + y*b.z - z*b.y + w*b.x),float(-x*b.z + y*b.w + z*b.x + w*b.y),
            float(x*b.y - y*b.x + z*b.w + w*b.z),float(w*b.w - x*b.x - y*b.y - z*b.z)};
}
Rotation localOrientation(const Transform& basis, const Rotation& key) {
    const float halfTurn = 1.5707964f;
    Rotation reverse{0,std::sin(halfTurn),0,std::cos(halfTurn)};
    return product(product(reverse, basisRotation(basis)), key);
}
Rotation smoothOrientation(const Rotation& previous, const Rotation& next) {
    const float dot = float(rotationDot(previous, next));
    double u = .95f, v = .05f;
    if (std::abs(dot) < .9999f) {
        const float arc = std::acos(dot);
        const float angle = dot < 0 ? 3.1415927f - arc : arc;
        const double divisor = std::sin(angle);
        u = std::sin(.95f*angle)/divisor;
        v = std::sin(.05f*angle)/divisor;
    }
    const auto q = combineRotations(previous, next, dot < 0 ? -u : u, v);
    const double length = std::sqrt(rotationDot(q,q));
    return length > 0 ? combineRotations(q, {}, 1/length, 0) : Rotation{};
}

void __fastcall resetDirect(Direct* camera) {
    auto& follow = camera->follow;
    auto& state = follow.state;
    const auto& tracks = camera->tracks;
    if (!state.target || !hasTicks(tracks.camera) || !hasTicks(tracks.secondary)) return;
    resetFollow(&follow);
    state.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    const Vector offset = initialOffset(*tracks.camera);
    const auto key = sampleOrientation(*tracks.secondary, 0);
    Vector eye = offset;
    if (!camera->boundToWorld) followOffset(camera, nullptr, &eye, &offset, &basis);
    std::memcpy(state.transform.columns + 9, &eye, sizeof(eye));
    camera->rotation = camera->boundToWorld ? key : localOrientation(basis,key);
    setPerspective(camera->scale);
    camera->time = 0;
}
void __fastcall advanceDirect(Direct* camera, void*, float dt) {
    auto& follow = camera->follow;
    auto& state = follow.state;
    const auto& tracks = camera->tracks;
    if (!state.target || !hasTicks(tracks.camera) || !hasTicks(tracks.secondary)) return;
    advanceTime(camera->time, camera->duration, camera->loop != 0, dt);
    Transform basis;
    state.target->methods->writeTransform(state.target,&basis);
    const double phase = camera->duration > 0 ? double(camera->time)/camera->duration : 0;
    const auto offset = sampleOffset(*tracks.camera, int(phase*camera->cameraEnd));
    const auto key = sampleOrientation(*tracks.secondary, int(phase*camera->secondaryEnd));
    Vector eye = offset;
    if (camera->boundToWorld) camera->rotation = key;
    else {
        const auto rotation = localOrientation(basis,key);
        camera->rotation = smoothOrientation(camera->rotation,rotation);
        Vector desired;
        followOffset(camera,nullptr,&desired,&offset,&basis);
        const auto previous = cameraPosition(state);
        if (distanceSquared(desired,previous) > 10000) eye = desired;
        else {
            followSpring(&follow,nullptr,&eye,&previous,&desired,dt);
            avoidChaseVehicles(&follow,nullptr,&eye,&desired);
            traceChaseCamera(&follow,nullptr,&eye,&desired);
        }
    }
    state.transform = pose(camera->rotation,eye);
    state.inverse = lrc::game::InverseCameraTransform(state.transform);
}
} // namespace camera_state
} // namespace
