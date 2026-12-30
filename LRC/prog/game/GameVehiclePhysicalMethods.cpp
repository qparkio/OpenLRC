#include "GameVehiclePhysicalSolver.h"
#include "GameVehiclePhysicalLoader.h"
#include "GameVehicleFactoryParameters.h"
#include "GameVehiclePhysicalDisplay.h"
#include "GameVehiclePhysicalDamage.h"
#include "GameVehicleFactoryEffects.h"
#include "GameVehicleFlareRenderer.h"
#include "GameVehiclePhysicalUpdate.h"
#include "GameVehiclePhysicalImpact.h"
#include "GameVehiclePhysicalAudio.h"
#include "GameVehiclePhysicalFrame.h"
#include "GameVehiclePhysicalInertia.h"
#include "GameVehiclePhysicalStep.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameVehiclePhysicalCallbacks.h"
#include "GameVehiclePhysicalMethods.h"
#include "GameVehiclePhysicalNativeEntries.h"
#include "GameVehiclePhysicsControls.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleSceneServices.h"

namespace lrc::game::physical_native {
// The same callbacks are shared by several native method tables. Keep
// their individual argument counts, including the optional event slots.
extern "C" void __stdcall lrcPhysicalIgnoreTwo(std::uint32_t, std::uint32_t) {}
extern "C" void __stdcall lrcPhysicalIgnoreThree(std::uint32_t, std::uint32_t, std::uint32_t) {}
extern "C" void __stdcall lrcPhysicalIgnoreOne(std::uint32_t) {}
extern "C" void __cdecl lrcPhysicalIgnoreEvent() {}

extern "C" NativeScoreVector* __fastcall lrcPhysicalVelocity(
    NativeScoreVehicle* vehicle, void*, NativeScoreVector* output) {
    *output = vehicle->velocity;
    return output;
}

extern "C" NativeScoreVector* __fastcall lrcPhysicalAngularVelocity(
    NativePhysicalObjectStorage* object, void*, NativeScoreVector* output) {
    *output = object->angularVelocity;
    return output;
}

extern "C" NativeScoreModifierOwner* __fastcall lrcPhysicalSetOwner(
    NativeScoreVehicle* vehicle, void*, NativeScoreModifierOwner* owner) {
    vehicle->collisionOwner = owner;
    return owner;
}

extern "C" std::int32_t* __stdcall lrcPhysicalNoMaterial(
    std::uint32_t, std::uint32_t, std::int32_t* material) {
    *material = -1;
    return material;
}

extern "C" int __fastcall lrcPhysicalHasSetup(NativePhysicalObjectStorage* object) {
    return object->enabled04 && object->setup;
}

extern "C" int __stdcall lrcPhysicalVehicleCommand(std::uint32_t code) {
    return code == 0x10000000;
}

extern "C" NativeVehicleImpactEffects* __fastcall lrcPhysicalImpactEffects(NativePhysicalCarStorage* car) {
    return car->effects;
}

extern "C" int __stdcall lrcPhysicalCarCommand(std::uint32_t code) {
    return code == 0x10000000 || code == 0x10000001;
}

extern "C" int __stdcall lrcPhysicalRejectOne(std::uint32_t) { return 0; }
extern "C" int __stdcall lrcPhysicalRejectThree(std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }
extern "C" int __stdcall lrcPhysicalRejectTwo(std::uint32_t, std::uint32_t) { return 0; }
extern "C" int __cdecl lrcPhysicalTrue() { return 1; }
extern "C" int __cdecl lrcPhysicalFalse() { return 0; }
}

namespace {
using namespace lrc::game;
using NativePhysicalMethodEntry = void (__cdecl*)();
//Native table009c7d60, exactly45 words.
const NativePhysicalMethodEntry physicalTable009c7d60[45] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&WritePhysicalTransform), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalVelocity), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalAngularVelocity), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalSetOwner), //+0c,native004720a8
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalObject), //+10,native00471aa8
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalObjectSounds), //+14,native004773ec
    reinterpret_cast<NativePhysicalMethodEntry>(&PredictPhysicalMotion), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreEvent), //+1c,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalPose), //+20,native004782f0
    reinterpret_cast<NativePhysicalMethodEntry>(&PreparePhysicalSegments), //+24,native0047876c
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalContacts), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreEvent), //+2c,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&RespondToGround), //+30,native00483118
    reinterpret_cast<NativePhysicalMethodEntry>(&RespondToObject), //+34,native00483710
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalRejectThree), //+38,native00492ed0
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalConstraints), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreThree), //+40,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreThree), //+44,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalNoMaterial), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalTransform), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreEvent), //+50,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalObjectTransforms), //+54,native004844fc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreOne), //+58,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalObject), //+5c,native0048511c
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalObjectSecondary), //+60,native00485150
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreOne), //+64,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalDamage), //+68,native0048635c
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplySegmentDamage), //+6c,native004863a8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+70,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+74,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalRejectOne), //+78,native0048fda8
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalHasSetup), //+80,native00487bc4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreEvent), //+84,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalTrue), //+90,native00525288
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObject), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&AddPhysicalScenePart), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalNode), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&LinkPhysicalPoints), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalRejectTwo), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObjectIni), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&FinishPhysicalObject), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&ObjectSegmentMaterial), //+b0,native00489d3c
};
static_assert(sizeof(physicalTable009c7d60) == 0xb4);
//Native table009c9460, exactly48 words.
const NativePhysicalMethodEntry physicalTable009c9460[48] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&WritePhysicalTransform), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalVelocity), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalAngularVelocity), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalSetOwner), //+0c,native004720a8
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalVehicle), //+10,native0048e0c4
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleSounds), //+14,native0048f218
    reinterpret_cast<NativePhysicalMethodEntry>(&PredictPhysicalMotion), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&BeginPhysicalVehicleStep), //+1c,native004a3b34
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalPose), //+20,native004782f0
    reinterpret_cast<NativePhysicalMethodEntry>(&PreparePhysicalWheels), //+24,native0049dc94
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalContacts), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&AdvancePhysicalTransmission), //+2c,native0049f710
    reinterpret_cast<NativePhysicalMethodEntry>(&CarAgainstGround), //+30,native0049dd58
    reinterpret_cast<NativePhysicalMethodEntry>(&CarAgainstObject), //+34,native0049ea98
    reinterpret_cast<NativePhysicalMethodEntry>(&ResolvePhysicalWheelContact), //+38,native0049f564
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalConstraints), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreThree), //+40,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreThree), //+44,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalNoMaterial), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalTransform), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&PositionPhysicalSteeringWheel), //+50,native004a0c2c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleTransforms), //+54,native004a7868
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalWheelPose), //+58,native004a0efc
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalObject), //+5c,native0048511c
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalObjectSecondary), //+60,native00485150
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreOne), //+64,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalDamage), //+68,native0048635c
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplySegmentDamage), //+6c,native004863a8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+70,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+74,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalVehicleCommand), //+78,native0048f1f8
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalHasSetup), //+80,native00487bc4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreEvent), //+84,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+90,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObject), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&AddPhysicalScenePart), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalNode), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&LinkPhysicalPoints), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalRejectTwo), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObjectIni), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&FinishPhysicalObject), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalSegmentMaterial), //+b0,native004a210c
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalWheelIndexByName), //+b4,native0049dc14
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalVehicleWheelState), //+b8,native0049feb0
    reinterpret_cast<NativePhysicalMethodEntry>(&IntegrateWheelSpeed), //+bc,native00467284
};
static_assert(sizeof(physicalTable009c9460) == 0xc0);
//Native table009c9520, exactly51 words.
const NativePhysicalMethodEntry physicalTable009c9520[51] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&WritePhysicalTransform), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalVelocity), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalAngularVelocity), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&SetPhysicalOwner), //+0c,native004a3970
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalCar), //+10,native0048e0e4
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleSounds), //+14,native0048f210
    reinterpret_cast<NativePhysicalMethodEntry>(&PredictPhysicalMotion), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&StartPhysicalCarStep), //+1c,native004a39f8
    reinterpret_cast<NativePhysicalMethodEntry>(&FinishPhysicalCarStep), //+20,native004a65a8
    reinterpret_cast<NativePhysicalMethodEntry>(&PreparePhysicalWheels), //+24,native0049dc94
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalContacts), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&AdvancePhysicalTransmission), //+2c,native0049f710
    reinterpret_cast<NativePhysicalMethodEntry>(&CarAgainstGround), //+30,native0049dd58
    reinterpret_cast<NativePhysicalMethodEntry>(&CarAgainstObject), //+34,native0049ea98
    reinterpret_cast<NativePhysicalMethodEntry>(&ResolvePhysicalWheelContact), //+38,native0049f564
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalConstraints), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalMaterialContact), //+40,native004a8214
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalCarContact), //+44,native004a828c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalNoMaterial), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalTransform), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&PositionPhysicalSteeringWheel), //+50,native004a0c2c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleScene), //+54,native004a73f0
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalWheelPose), //+58,native004a0efc
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalVehicle), //+5c,native0049dae4
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalCarSecondary), //+60,native004a81bc
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalProjector), //+64,native004a39ac
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalDamage), //+68,native004a82ac
    reinterpret_cast<NativePhysicalMethodEntry>(&DamagePhysicalCarSegment), //+6c,native004a82b8
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalResetRequested), //+70,native004a8ba4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalImpactEffects), //+74,native0048fd6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalCarCommand), //+78,native0048fd74
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalCarVisible), //+80,native004a8c88
    reinterpret_cast<NativePhysicalMethodEntry>(&DetachPhysicalCar), //+84,native004a24e0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+90,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObject), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&AddPhysicalScenePart), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalNode), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&LinkPhysicalPoints), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalRejectTwo), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObjectIni), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&FinishPhysicalObject), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalSegmentMaterial), //+b0,native004a210c
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalWheelIndexByName), //+b4,native0049dc14
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalVehicleWheelState), //+b8,native0049feb0
    reinterpret_cast<NativePhysicalMethodEntry>(&IntegrateWheelSpeed), //+bc,native00467284
    reinterpret_cast<NativePhysicalMethodEntry>(&EngineSpeedToRpm), //+c0,native004a240c
    reinterpret_cast<NativePhysicalMethodEntry>(&EngineSpeedToRadians), //+c4,native004a244c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalCarAdrenalin), //+c8,native004a6e44
};
static_assert(sizeof(physicalTable009c9520) == 0xcc);
//Native table009dc400, exactly51 words.
const NativePhysicalMethodEntry physicalTable009dc400[51] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&WritePhysicalTransform), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalVelocity), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalAngularVelocity), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&SetPhysicalOwner), //+0c,native004a3970
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalFactoryCar), //+10,native0054b9bc
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleSounds), //+14,native0048f210
    reinterpret_cast<NativePhysicalMethodEntry>(&PredictPhysicalMotion), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&StartPhysicalCarStep), //+1c,native004a39f8
    reinterpret_cast<NativePhysicalMethodEntry>(&FinishPhysicalCarStep), //+20,native004a65a8
    reinterpret_cast<NativePhysicalMethodEntry>(&PreparePhysicalWheels), //+24,native0049dc94
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalContacts), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&AdvancePhysicalTransmission), //+2c,native0049f710
    reinterpret_cast<NativePhysicalMethodEntry>(&CarAgainstGround), //+30,native0049dd58
    reinterpret_cast<NativePhysicalMethodEntry>(&CarAgainstObject), //+34,native0049ea98
    reinterpret_cast<NativePhysicalMethodEntry>(&ResolvePhysicalWheelContact), //+38,native0049f564
    reinterpret_cast<NativePhysicalMethodEntry>(&SolvePhysicalConstraints), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalMaterialContact), //+40,native004a8214
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalCarContact), //+44,native004a828c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalNoMaterial), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalTransform), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&PositionPhysicalSteeringWheel), //+50,native004a0c2c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleScene), //+54,native004a73f0
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalWheelPose), //+58,native004a0efc
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalVehicle), //+5c,native0049dae4
    reinterpret_cast<NativePhysicalMethodEntry>(&SubmitPhysicalCarSecondary), //+60,native004a81bc
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalProjector), //+64,native004a39ac
    reinterpret_cast<NativePhysicalMethodEntry>(&ApplyPhysicalDamage), //+68,native004a82ac
    reinterpret_cast<NativePhysicalMethodEntry>(&DamagePhysicalCarSegment), //+6c,native004a82b8
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalResetRequested), //+70,native004a8ba4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalImpactEffects), //+74,native0048fd6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalCarCommand), //+78,native0048fd74
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalCarVisible), //+80,native004a8c88
    reinterpret_cast<NativePhysicalMethodEntry>(&DetachPhysicalCar), //+84,native004a24e0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalFalse), //+90,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObject), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&AddPhysicalScenePart), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalNode), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&LinkPhysicalPoints), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalRejectTwo), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalObjectIni), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&FinishPhysicalObject), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalSegmentMaterial), //+b0,native004a210c
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalWheelIndexByName), //+b4,native0049dc14
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalVehicleWheelState), //+b8,native0049feb0
    reinterpret_cast<NativePhysicalMethodEntry>(&IntegrateWheelSpeed), //+bc,native00467284
    reinterpret_cast<NativePhysicalMethodEntry>(&EngineSpeedToRpm), //+c0,native004a240c
    reinterpret_cast<NativePhysicalMethodEntry>(&EngineSpeedToRadians), //+c4,native004a244c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalCarAdrenalin), //+c8,native004a6e44
};
static_assert(sizeof(physicalTable009dc400) == 0xcc);
//Native table009c6b88, exactly4 words.
const NativePhysicalMethodEntry physicalTable009c6b88[4] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyFactoryVehicleEffects), //+00,native00461034
    reinterpret_cast<NativePhysicalMethodEntry>(&AttachPhysicalEffectNode), //+04,native00462b44
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreOne), //+08,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalEffects), //+0c,native00465fdc
};
static_assert(sizeof(physicalTable009c6b88) == 0x10);
//Native table009dc6a0, exactly4 words.
const NativePhysicalMethodEntry physicalTable009dc6a0[4] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyFactoryVehicleEffects), //+00,native0054badc
    reinterpret_cast<NativePhysicalMethodEntry>(&AttachPhysicalEffectNode), //+04,native00462b44
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::lrcPhysicalIgnoreOne), //+08,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&LoadPhysicalEffects), //+0c,native00465fdc
};
static_assert(sizeof(physicalTable009dc6a0) == 0x10);
}

namespace lrc::game {
const NativeScoreVehicleMethods& PhysicalObjectMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009c7d60);
}
const NativeScoreVehicleMethods& PhysicalVehicleBaseMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009c9460);
}
const NativeScoreVehicleMethods& PhysicalCarMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009c9520);
}
const NativeScoreVehicleMethods& PhysicalFactoryCarMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009dc400);
}
const NativeVehicleImpactEffectsMethods& PhysicalAttachedEffectMethods() {
    return *reinterpret_cast<const NativeVehicleImpactEffectsMethods*>(physicalTable009c6b88);
}
const NativeVehicleImpactEffectsMethods& PhysicalFactoryEffectMethods() {
    return *reinterpret_cast<const NativeVehicleImpactEffectsMethods*>(physicalTable009dc6a0);
}
const NativePhysicalCompleteCarMethods& CompletePhysicalCarMethods() {
    return *reinterpret_cast<const NativePhysicalCompleteCarMethods*>(physicalTable009c9520);
}
const NativePhysicalCompleteCarMethods& CompletePhysicalFactoryCarMethods() {
    return *reinterpret_cast<const NativePhysicalCompleteCarMethods*>(physicalTable009dc400);
}
const NativePhysicalCarDispatch& PhysicalCarConstructionDispatch() {
    static const NativePhysicalCarDispatch dispatch = {
        PhysicalObjectMethods(), PhysicalVehicleBaseMethods(), PhysicalCarMethods(),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalPrimaryBaseMethods()),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalSecondaryBaseMethods()),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalPrimaryCarMethods()),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalSecondaryCarMethods()),
        PhysicalAttachedEffectMethods(),
    };
    return dispatch;
}
}
