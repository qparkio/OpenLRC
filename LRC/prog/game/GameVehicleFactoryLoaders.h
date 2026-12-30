#pragma once

#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleWheelEffects.h"

namespace lrc::game {

//Actual stride0x12c wheel owned by vehicle+4b4. It is distinct from the
//semantic Vehicle/Wheel facade. Names and transforms are stored inline.
struct NativePhysicalFactoryWheel {
    float stepValue;
    NativeScoreString name; //+04
    NativeScoreTransform local, configured; //+14/+44
    std::int32_t wheelNode, suspensionNode; //+74/+78
    std::int32_t bodyIndices[5]; //+7c..8c
    std::int32_t segmentIndex, referenceSegment; //+90/+94
    float springPosition, springMinimum, springMaximum; //+98/+9c/+a0
    float axleFraction, sideOffset; //+a4/+a8, placement of the fifth point
    float chassisInverseMass, sliderInverseMass; //+ac/+b0, suspension impulse weights
    float chassisLength, sliderLength; //+b4/+b8, fixed point spacing
    float springCoefficient, mobility; //+bc/+c0
    float positiveResistance, negativeResistance; //+c4/+c8
    float replayValueCC, driveImpulse, replayValueD4; //+cc/+d0/+d4
    float inertia, maximumSpringOffset, maximumAmplitudeSpeed, maximumSpeed;
    float capsuleHalfLength, contact; //+e8/+ec
    NativeScoreVector position, velocity, relativePosition; //+f0/+fc/+108
    std::uint8_t steerable, powered, positiveOrientation, unknown117;
    std::int32_t effectIndex; //+118
    float travelDistance, accumulatedDistance; //+11c,+120
    NativeWheelEffect* effect; //+124
    NativeActorSceneInstance* scene; //+128
};

void LoadSimplePhysicalGeometry(NativePhysicalObjectStorage&,
    const foundation::DataBlock& document, const foundation::DataBlock& property);
void LoadPhysicalFactorySegments(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //005602c0,RET04 native document
void LoadPhysicalFactoryWheels(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //00561d24,RET04 native document
void LoadPhysicalFactoryHelperBodyLinks(NativePhysicalFactoryCar*,
    const foundation::DataBlock& segment, const foundation::DataBlock& wheel); //00565840,RET08
}

static_assert(sizeof(lrc::game::NativePhysicalFactoryWheel) == 0x12c);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, name) == 4);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, local) == 0x14);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, configured) == 0x44);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, bodyIndices) == 0x7c);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, segmentIndex) == 0x90);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, mobility) == 0xc0);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, contact) == 0xec);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, effect) == 0x124);
static_assert(offsetof(lrc::game::NativePhysicalFactoryWheel, scene) == 0x128);
