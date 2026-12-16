#pragma once

#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleWheelEffects.h"

namespace lrc::game {

//Actual stride0x12c wheel owned by vehicle+4b4. It is distinct from the
//semantic Vehicle/Wheel facade. Names and transforms are stored inline.
struct NativePhysicalFactoryWheel {
    std::uint32_t field00;
    NativeScoreString name; //+04
    NativeScoreTransform local, configured; //+14/+44
    std::int32_t wheelNode, suspensionNode; //+74/+78
    std::int32_t bodyIndices[5]; //+7c..8c
    std::int32_t segmentIndex, referenceSegment; //+90/+94
    float springPosition, springMinimum, springMaximum; //+98/+9c/+a0
    float fieldsA4[6]; //uninterpreted stored float words+a4..b8
    float springCoefficient, mobility; //+bc/+c0
    float positiveResistance, negativeResistance; //+c4/+c8
    float replayValueCC, fieldD0, replayValueD4; //+cc/+d0/+d4
    float inertia, maximumSpringOffset, maximumAmplitudeSpeed, maximumSpeed;
    float capsuleHalfLength, contact; //+e8/+ec
    NativeScoreVector position, velocity, relativePosition; //+f0/+fc/+108
    std::uint8_t flag114, flag115, flag116, unknown117;
    std::int32_t effectIndex; //+118
    std::uint32_t field11c, field120;
    NativeWheelEffect* effect; //+124
    NativeActorSceneInstance* scene; //+128
};

void LoadPhysicalFactorySegments(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //005602c0,RET04 native document
void LoadPhysicalFactoryWheels(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //00561d24,RET04 native document
void LoadPhysicalFactoryHelperBodyLinks(NativePhysicalFactoryCar*,
    const foundation::DataBlock& segment, const foundation::DataBlock& wheel); //00565840,RET08
std::int32_t __fastcall LoadPhysicalFactoryDamageGroup(VehicleScoreDamage*, void*,
    const foundation::DataBlock*); //00561a9c,groups+04,mesh+5c,RET04
void __fastcall AddPhysicalFactoryElement(NativePhysicalFactoryCar*, void*,
    NativeReplaySegment*, const NativePhysicalSegmentElement*, const NativeScoreString*,
    std::int32_t material, std::int32_t damageGroup); //005640ac,RET14
std::int32_t __fastcall AddPhysicalFactoryBody(NativePhysicalFactoryCar*, void*,
    const NativeScoreString* prefix, const NativeScoreString* suffix,
    const foundation::DataBlock*); //00564460,RET0c
void __fastcall ConfigurePhysicalFactoryWheel(NativePhysicalFactoryCar*, void*,
    NativePhysicalFactoryWheel*, const char*, const foundation::DataBlock*); //00564800,RET0c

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
