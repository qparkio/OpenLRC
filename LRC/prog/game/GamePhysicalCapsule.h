#pragma once

#include "ScoreGameplayNative.h"

namespace lrc::game {

// Each segment owns one geometry record and one material record per element.
// Unknown words retain the native constructor/configuration write behavior.
struct NativePhysicalSegmentElement {
    NativeScoreVector first, second, direction; //+00,+0c,+18
    NativeScoreVector firstCopy, secondCopy, displacement; //+24/+30/+3c
    NativeScoreVector normalizedDisplacement, inverseLengthDisplacement; //+48/+54
    float radius, radiusSquared; //+60/+64
    float length, lengthSquared; //+68/+6c
    float localStartPlane, localEndPlane;
    float startPlane, endPlane;
    NativeScoreVector minimum, maximum; //+80/+8c
};
struct NativePhysicalSegmentMaterial {
    std::int32_t material; //+00,-1 replaced by vehicle virtual+b0
    std::uint8_t flags;
    std::uint8_t unknown05[3];
    std::uint32_t contactNode;
};

} // namespace lrc::game

static_assert(sizeof(lrc::game::NativePhysicalSegmentElement) == 0x98);
static_assert(offsetof(lrc::game::NativePhysicalSegmentElement, firstCopy) == 0x24);
static_assert(offsetof(lrc::game::NativePhysicalSegmentElement, normalizedDisplacement) == 0x48);
static_assert(offsetof(lrc::game::NativePhysicalSegmentElement, radius) == 0x60);
static_assert(offsetof(lrc::game::NativePhysicalSegmentElement, minimum) == 0x80);
static_assert(sizeof(lrc::game::NativePhysicalSegmentMaterial) == 0x0c);
