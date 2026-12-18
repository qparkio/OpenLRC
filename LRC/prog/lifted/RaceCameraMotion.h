#pragma once
#include "integration/GameNativeNoise.h"
#include "game/ScoreGameplayNative.h"
#include "game/ScoreNativeStorage.h"
#include "game/GameVehicleFactoryGeometry.h"
#include "game/GameVehicleGroundTrace.h"
#include <cmath>
#include <cstring>

namespace {
namespace race_view {
using Vector = NativeScoreVector;
using Transform = NativeScoreTransform;
struct Camera {
    void** methods;
    Byte reserved[0xc];
    Word mode;
    Byte reserved14[0x14];
    NativeScoreVehicleController* target;
    Transform transform;
    Byte reserved5c[0x30];
    Byte dirty;
};
static_assert(offsetof(Camera, target) == 0x28 && offsetof(Camera, dirty) == 0x8c);

void __fastcall setTransform(Camera* self, void*, const Transform* value) {
    self->transform = *value;
    self->dirty = 0;
}
void __fastcall moveOffset(void* self, void*, const Vector* delta) {
    auto current = readMember<Vector>(self, 0x94);
    current.x += delta->x;
    current.y += delta->y;
    current.z += delta->z;
    writeMember(self, 0x94, current);
}
void __fastcall setOffset(void* self, void*, const Vector* value) {
    writeMember(self, 0x94, *value);
}
void __fastcall attach(Camera* self, void*, NativeScoreVehicleController* controller) {
    self->target = controller;
    using Notify = void (__thiscall*)(Camera*);
    reinterpret_cast<Notify>(self->methods[4])(self);
}
void __fastcall refreshMode(Camera* self) {
    if (!self->target) return;
    auto* car = reinterpret_cast<NativeScoreVehicle*>(
        reinterpret_cast<Byte*>(self->target) - offsetof(NativeScoreVehicle, controller));
    auto* owner = readMember<void*>(car, 0x230);
    auto* model = owner ? readMember<void*>(owner, 0xc) : nullptr;
    if (model && readMember<void*>(model, 0x28))
        applyVehicleParameterMode(car, nullptr, self->mode == 0 || self->mode == 0x8000);
}
void deleteCamera(Camera* self) {
    reinterpret_cast<void (__thiscall*)(Camera*, unsigned)>(self->methods[0])(self, 1);
}
template<unsigned Offset>
void __fastcall closeCamera(Camera* self) {
    if (auto* reference = readMember<void*>(self, Offset)) {
        releaseObject(reference);
        writeMember(self, Offset, Word{0});
    }
    deleteCamera(self);
}
void __fastcall closeOwnedCamera(Camera* self);
void __fastcall releasePlayer(void* self, void*, unsigned flags) {
    writeMember(self, 0, lrcVt_009d11b0);
    auto& count = racePlayers.get<Word, 0x22c>();
    if (count) --count;
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
} // namespace race_view

using ViewBuffer = ScoreNativeTable<Byte>;
void __fastcall freeViewBuffer(ViewBuffer* self) {
    if (!self) return;
    self->release();
    lrc_score_host::releaseAnyMemory(self);
}
void __fastcall race_view::closeOwnedCamera(Camera* self) {
    if (!readMember<Word>(self, 0x94)) return;
    freeViewBuffer(readMember<ViewBuffer*>(self, 0x98));
    writeMember(self, 0x94, Word{0});
    deleteCamera(self);
}

// 004675c8. Clip the line of sight first. Each subsequent sphere contact
// moves the eye along that same line so that the camera keeps its aim.
void __fastcall traceCameraGround(const NativeScoreVector* eye, const NativeScoreVector* target, float radius) {
    auto& meshes = raceVideo.get<NativeVehicleGroundMeshes, 0x450>();
    auto result = *eye;
    const auto anchor = *target;
    const NativeScoreVector ray{eye->x-anchor.x, eye->y-anchor.y, eye->z-anchor.z};
    float fraction = 1;
    const bool hit = (lrc::game::TraceGroundRay(&meshes, nullptr, &anchor, &ray, &fraction) & 0xff) != 0;
    const double x = ray.x, y = ray.y, z = ray.z;
    const double length = std::sqrt(x*x+y*y+z*z);
    const double dx = length ? x/length : 0;
    const double dy = length ? y/length : 0;
    const double dz = length ? z/length : 0;
    const NativeScoreVector axis{float(dx), float(dy), float(dz)};
    if (hit) {
        const double pull = double(fraction)-1;
        const double margin = .5*radius;
        result = {float(float(eye->x + x*pull) - dx*margin),
                  float(float(eye->y + y*pull) - axis.y*margin),
                  float(float(eye->z + z*pull) - dz*margin)};
    }
    // A point capsule uses the same nonzero minimum squared length as a sweep.
    lrc::game::NativePhysicalSegmentElement sphere{};
    sphere.radius = radius;
    sphere.radiusSquared = radius*radius;
    sphere.lengthSquared = 1.e-10f;
    sphere.length = std::sqrt(sphere.lengthSquared);
    for (int attempt = 0; attempt < 30; ++attempt) {
        sphere.firstCopy = sphere.secondCopy = result;
        sphere.minimum = {result.x-radius, result.y-radius, result.z-radius};
        sphere.maximum = {result.x+radius, result.y+radius, result.z+radius};
        NativeScoreVector onSphere{}, onGround{};
        const NativeScoreVector unrestricted{};
        float separation = 1;
        if (!(lrc::game::TraceGroundElements(&meshes, nullptr, &sphere, &onSphere, &onGround,
                                               &separation, &unrestricted) & 0xff)) break;
        const double shift = (double(onGround.x)-onSphere.x)*axis.x
                           + (double(onGround.y)-onSphere.y)*axis.y
                           + (double(onGround.z)-onSphere.z)*axis.z;
        result = {float(result.x+axis.x*shift), float(result.y+axis.y*shift), float(result.z+axis.z*shift)};
    }
    raceFactories.get<NativeScoreVector, 0xac>() = result;
    raceFactories.get<NativeScoreVector, 0xb8>() = anchor;
}
void __fastcall copyCameraResult(NativeScoreVector* position) {
    *position = raceFactories.get<NativeScoreVector, 0xac>();
}
template<unsigned Offset>
void resolveCameraPosition(void* self, NativeScoreVector* position, const NativeScoreVector* target) {
    traceCameraGround(position, target, readMember<float>(self, Offset));
    copyCameraResult(position);
}
void __fastcall traceChaseCamera(void* self, void*, NativeScoreVector* position, const NativeScoreVector* target) {
    resolveCameraPosition<0xc0>(self, position, target);
}
void __fastcall traceMountedCamera(void* self, void*, NativeScoreVector* position, const NativeScoreVector* target) {
    resolveCameraPosition<0x98>(self, position, target);
}
float sampleCameraNoise(float sample) {
    float sum = 0.0f, weight = 1.0f;
    for (int octave = 0; octave < 3; ++octave) {
        sum += weight * lrc::game::NativeGameNoise1D(sample);
        sample *= 2.0f;
        weight *= 0.5f;
    }
    return sum;
}
float __cdecl cameraNoise() {
    return sampleCameraNoise(raceEffects.get<float, 0x174>() + raceEffects.get<float, 0x184>());
}

// Use separate phases for eye and target, but the same vertical camera axis.
void __fastcall applyCameraShake(const NativeScoreTransform* transform, NativeScoreVector* eye,
    NativeScoreVector* target, float eyeScale, float targetScale) {
    const float time = raceEffects.get<float, 0x174>();
    const double eyeOffset = double(sampleCameraNoise(time + raceEffects.get<float, 0x178>())) * eyeScale;
    const double targetOffset = double(sampleCameraNoise(time + raceEffects.get<float, 0x180>())) * targetScale;
    auto shift = [&](NativeScoreVector& point, double distance) {
        point.x = static_cast<float>(point.x + transform->columns[3] * distance);
        point.y = static_cast<float>(point.y + transform->columns[4] * distance);
        point.z = static_cast<float>(point.z + transform->columns[5] * distance);
    };
    shift(*eye, eyeOffset);
    shift(*target, targetOffset);
}
void __stdcall advanceCameraNoise(float dt) {
    auto& time = raceEffects.get<float, 0x174>();
    const double next = double(time) + dt;
    time = next > 1.0e6 ? 0.0f : static_cast<float>(next);
}

// Reproduce the two single-precision differences and the x87 sign tests.
float __stdcall limitAnalogValue(float input, float low, float high) {
    const float above = input - low;
    const float below = static_cast<float>(double(low) + (std::signbit(above) ? 0.f : above) - high);
    return high + (std::signbit(below) ? below : 0.f);
}
void __fastcall setCameraTranslation(void* self, void*, const NativeScoreVector* position) {
    writeMember(self, 0x50, *position);
}
void __fastcall getCameraTranslation(const void* self, void*, NativeScoreVector* output) {
    *output = readMember<NativeScoreVector>(self, 0x50);
}
} // namespace
