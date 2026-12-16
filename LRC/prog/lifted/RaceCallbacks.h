#pragma once
// Race callbacks used by the Win32 method tables. The unused second argument
// places the first explicit thiscall argument on the stack (MSVC x86).
#include "game/ScoreReplayServices.h"
#include "game/GameCarPlayer.h"
#include "integration/GameDynamicActors.h"
#include "integration/GameApplicationSceneCalls.h"
#include "integration/GameApplicationScene.h"
#include "integration/GameSceneDiagnostics.h"
#include "game/GamePlayerCar.h"
#include "game/GameAIBehavior.h"
#include "game/GameSavedProfiles.h"
#include "game/GamePlayerActors.h"
#include "game/GamePlayerInput.h"
#include "integration/GameDebugDrawing.h"
#include "gui/GameMinimapVisual.h"
#include "net/GameNetworkNative.h"
#include "UserPrefs.h"
#include "game/GameGroundRegistryServices.h"
#include "integration/GameApplicationWorld.h"
#include "integration/GameProcessStreamingEnvironmentData.h"
#include "integration/GamePortalVisibility.h"
#include "game/GameVehicleObjectSounds.h"
#include "game/GameVehiclePhysicsWorld.h"
#include <intrin.h>

extern "C" void* lrcVt_00a21ee4[14];
using lrc::game::AdvanceGameDynamicScene;
using lrc::game::PrepareGameDynamicScene;
using lrc::game::DrawGameDynamicSceneOpaque;
using lrc::game::DrawGameDynamicSceneTransparent;
using lrc::game::DrawGameStreamingRegions;
using lrc::game::PrepareSceneActors;
using lrc::game::AdvanceSceneActors;
using lrc::game::DrawSceneActorsOpaque;
using lrc::game::DrawSceneActorsTransparent;

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using Writer = lrc::game::NativeReplayWriter;

// Packed engine objects whose full type is private to another subsystem.
// Only copy the specified member, even for unaligned texture and GUI data.
template<class T>
T readMember(const void* object, std::size_t offset) {
    T result;
    std::memcpy(&result, static_cast<const Byte*>(object) + offset, sizeof result);
    return result;
}
template<class T>
void writeMember(void* object, std::size_t offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}


// Class and property names share the same stable string storage as the registry.

// 004145d0
const char* __fastcall nameOfpause_helper(const void*) {
    return raceText_pause_helper;
}


// 0041b398
const char* __fastcall nameOfDynamicRenderableSceneLodsResource(const void*) {
    return raceText_DynamicRenderableSceneLodsResource;
}


// 0041b410
const char* __fastcall nameOfDynPaintResource(const void*) {
    return raceText_DynPaintResource;
}


// 0042e63c
const char* __fastcall nameOfenvironment(const void*) {
    return raceText_environment;
}


// 0042e948
const char* __fastcall nameOfadrenalin_scene(const void*) {
    return raceText_adrenalin_scene;
}


// 00444814
const char* __fastcall nameOfStandardRaceRoot(const void*) {
    return raceText_StandardRaceRoot;
}


// 0044481c
const char* __fastcall nameOfBlocking(const void*) {
    return raceText_Blocking;
}


// 00444824
const char* __fastcall nameOfRaceAttack(const void*) {
    return raceText_RaceAttack;
}


// 0044482c
const char* __fastcall nameOfNormalDrive(const void*) {
    return raceText_NormalDrive;
}


// 00444834
const char* __fastcall nameOfAirAutoAdjust(const void*) {
    return raceText_AirAutoAdjust;
}


// 0044483c
const char* __fastcall nameOfSpringboardJump(const void*) {
    return raceText_SpringboardJump;
}


// 00444844
const char* __fastcall nameOfTurboSkidAlign(const void*) {
    return raceText_TurboSkidAlign;
}


// 00445af4
const char* __fastcall nameOfDriftDrive(const void*) {
    return raceText_DriftDrive;
}


// 00445f40
const char* __fastcall nameOfDriftRaceRoot(const void*) {
    return raceText_DriftRaceRoot;
}


// 00447770
const char* __fastcall nameOfTwoWheelTrick(const void*) {
    return raceText_TwoWheelTrick;
}


// 00448578
const char* __fastcall nameOfDMRoot(const void*) {
    return raceText_DMRoot;
}


// 00448588
const char* __fastcall nameOfDMEvade(const void*) {
    return raceText_DMEvade;
}


// 00448590
const char* __fastcall nameOfDMGatherSpeed(const void*) {
    return raceText_DMGatherSpeed;
}


// 00448598
const char* __fastcall nameOfDMAttackRoot(const void*) {
    return raceText_DMAttackRoot;
}


// 004485a0
const char* __fastcall nameOfDMPush(const void*) {
    return raceText_DMPush;
}


// 004485a8
const char* __fastcall nameOfDMAdrAttack(const void*) {
    return raceText_DMAdrAttack;
}


// 004485b0
const char* __fastcall nameOfDMAdrShockWave(const void*) {
    return raceText_DMAdrShockWave;
}


// 00450e38
const char* __fastcall nameOfMaxTricksRoot(const void*) {
    return raceText_MaxTricksRoot;
}


// 00467e4c
const char* __fastcall nameOflocal(const void*) {
    return raceText_local;
}


// 0046af3c
const char* __fastcall nameOfcarai(const void*) {
    return raceText_carai;
}


// 0048fe60
const char* __fastcall nameOfadrenalin2(const void*) {
    return raceText_adrenalin2;
}


// 0051228c
const char* __fastcall nameOfend_race(const void*) {
    return raceText_end_race;
}


// 00519058
const char* __fastcall nameOfGuiVisual(const void*) {
    return raceText_GuiVisual;
}


// 00521fd8
const char* __fastcall nameOfEventHandlerNode(const void*) {
    return raceText_EventHandlerNode;
}


// 00542d3c
const char* __fastcall nameOfnet_client(const void*) {
    return raceText_net_client;
}


// 005434e0
const char* __fastcall nameOfclient_last(const void*) {
    return raceText_client_last;
}


// 005a9b88
const char* __fastcall nameOfNameMap(const void*) {
    return raceText_NameMap;
}


// 005a9b90
const char* __fastcall nameOfAnimationGraph(const void*) {
    return raceText_AnimationGraph;
}


// 005b61a0
const char* __fastcall nameOfAnimData(const void*) {
    return raceText_AnimData;
}


// 005c9e1c
const char* __fastcall nameOfEventHandlerHub(const void*) {
    return raceText_EventHandlerHub;
}


// 005d3598
const char* __fastcall nameOfPropertiesAccess(const void*) {
    return raceText_PropertiesAccess;
}


// 005d3bd4
const char* __fastcall nameOfGuiNode(const void*) {
    return raceText_GuiNode;
}


// 005ec598
const char* __fastcall nameOfGuiVisualList(const void*) {
    return raceText_GuiVisualList;
}


// 00600470
const char* __fastcall nameOfGuiButton(const void*) {
    return raceText_GuiButton;
}


// 0060ae40
const char* __fastcall nameOfGuiNodeList(const void*) {
    return raceText_GuiNodeList;
}


// 00688220
const char* __fastcall nameOfDObject(const void*) {
    return raceText_DObject;
}


// 0068897c
const char* __fastcall nameOfNameMapCI(const void*) {
    return raceText_NameMapCI;
}


// 00688984
const char* __fastcall nameOfDynamicRenderableSceneResource(const void*) {
    return raceText_DynamicRenderableSceneResource;
}


// 007067a4
const char* __fastcall nameOfempty(const void*, void*, int) {
    return raceText_empty;
}


// 0080150c
const char* __fastcall nameOfCutSceneMovingPointActor(const void*) {
    return raceText_CutSceneMovingPointActor;
}


// 00804194
const char* __fastcall nameOfCutSceneMovingPointAction(const void*) {
    return raceText_CutSceneMovingPointAction;
}


// 00807314
const char* __fastcall nameOfCutScenePoint(const void*) {
    return raceText_CutScenePoint;
}


// 0080774a
const char* __fastcall nameOfselected(const void*, void*, int) {
    return raceText_selected;
}


// 00807752
const char* __fastcall nameOfpos(const void*, void*, int) {
    return raceText_pos;
}


// 0080775a
const char* __fastcall nameOfangleFlag(const void*, void*, int) {
    return raceText_angleFlag;
}


// 00807762
const char* __fastcall nameOfoutTangentLength(const void*, void*, int) {
    return raceText_outTangentLength;
}


// 0080776a
const char* __fastcall nameOfinTangentLength(const void*, void*, int) {
    return raceText_inTangentLength;
}


// 00807772
const char* __fastcall nameOfoutOrientEulerAngles(const void*, void*, int) {
    return raceText_outOrientEulerAngles;
}


// 0080777a
const char* __fastcall nameOfinOrientEulerAngles(const void*, void*, int) {
    return raceText_inOrientEulerAngles;
}


// 00807782
const char* __fastcall nameOfname_2(const void*, void*, int) {
    return raceText_name_2;
}


// 0083d8c8
const char* __fastcall nameOfGuiTilerVisual(const void*) {
    return raceText_GuiTilerVisual;
}


// 00883a64
const char* __fastcall nameOfGuiPropEdit(const void*) {
    return raceText_GuiPropEdit;
}


// 0088a26c
const char* __fastcall nameOfGuiTextureTextVisual(const void*) {
    return raceText_GuiTextureTextVisual;
}


// 0088e144
const char* __fastcall nameOfGuiMorphingVisual(const void*) {
    return raceText_GuiMorphingVisual;
}


// 008930bc
const char* __fastcall nameOfShaderMeshResource(const void*) {
    return raceText_ShaderMeshResource;
}


// 008930f8
const char* __fastcall nameOfShaderSkinnedMeshResource(const void*) {
    return raceText_ShaderSkinnedMeshResource;
}


// 00893134
const char* __fastcall nameOfShaderMorphMeshResource(const void*) {
    return raceText_ShaderMorphMeshResource;
}


// Fixed return values in the property, movement and scene tables.

// 00402b24
float __fastcall noAcceleration(const void*) {
    return raceF_0_0;
}


// 00444968
float __fastcall standardDriveWeight(const void*) {
    return raceFactor_1_0f;
}


// 00445ca8
float __fastcall driftDriveWeight(const void*) {
    return raceFactor_1_0f;
}


// 00446908
float __fastcall trickWeight(const void*) {
    return raceFactor_1_0f;
}


// 004486cc
float __fastcall arenaDriveWeight(const void*) {
    return raceFactor_1_0f;
}


// 00449aa8
float __fastcall shortDecisionInterval(const void*) {
    return raceFactor_0_1f;
}


// 00706770
float __fastcall emptyTrackTime(const void*, void*, int) {
    return raceF_0_0;
}


// 0042e3b0
int __fastcall acceptSceneEvent(const void*, void*, Word, Word) {
    return 1;
}


// 0048fda0
int __fastcall acceptSceneRequest(const void*, void*, Word) {
    return 1;
}


// 005df0ac
int __fastcall propertyCountSeven(const void*) {
    return 7;
}


// 005df22c
int __fastcall propertyCountTen(const void*) {
    return 10;
}


// 005fd3fc
int __fastcall propertyCountTwentySeven(const void*) {
    return 27;
}


// 00602c48
int __fastcall propertyCountTwelve(const void*) {
    return 12;
}


// 00806a84
int __fastcall pointPropertyType(const void*, void*, Word) {
    return 7;
}


// 00806bbc
int __fastcall pointPropertyCount(const void*) {
    return 3;
}


// 00808e9c
int __fastcall keyPropertyCount(const void*) {
    return 5;
}


// 0080a8cc
int __fastcall curvePropertyCount(const void*) {
    return 6;
}


// 0088c984
int __fastcall morphPropertyCount(const void*) {
    return 11;
}


// 0048f1f0
int __fastcall declineSceneRequest(const void*, void*, Word, Word, Word, Word, Word) {
    return 0;
}


// Replay, input and process state.

// 007382ec
Byte* __fastcall replayWriterData(const Writer* writer) {
    return writer->data;
}


// 0077c2bc
int __fastcall replayWriterLength(const Writer* writer) {
    return writer->length;
}


// 0050d9dc
NativeScoreVehicle* __fastcall replayVehicleAt(int index) {
    return raceVehiclePhysics.get<NativeScoreVehicle**, 0x14>()[index];
}


// 0051707c
Word __fastcall readInputMode() {
    return raceInput.get<Byte, 8>();
}


// 00517084
Word __fastcall isGameInputEnabled() {
    return raceInputEnabled;
}


// 005cde38
void* __fastcall dialogSettings() {
    return raceDialogs.bytes + 0x980;
}


// 005cde48
float __fastcall dialogScale() {
    return raceDialogs.get<float, 0x984>();
}


// 00664f94
Word __fastcall currentRenderContext() {
    return raceDialogs.get<Word, 0x1ed0>();
}


// 006c5558
float __fastcall moduleFrameTime() {
    return raceRenderModules.get<float, 0x2c>();
}


// 0049d56c
void __fastcall bindEffectOwner(void* owner) {
    raceEffects.get<void*, 0xf8>() = owner;
}


// 00708300
void __fastcall setStripMinimum(int minimum) {
    raceStripMinSize = minimum;
}


// 00708308
void __fastcall setStripStitching(Byte enabled) {
    raceStripStitch = enabled;
}


// 0050bd44
void __fastcall advanceFrameCounter(Word* counter) {
    ++*counter;
}


// 00664c4c
void __fastcall accumulateRenderTime(int delta) {
    raceDialogs.get<std::uint64_t, 0x1ea0>() += delta;
}


// 005c0ee4
void __fastcall setDialogPair(const Word* values) {
    raceDialogs.get<Word, 0x2dc>() = values[0];
    raceDialogs.get<Word, 0x2e0>() = values[1];
}


// 007a33e8
long __fastcall addReference(volatile long* counter) {
    return _InterlockedExchangeAdd(counter, 1);
}


// 007a33f4
long __fastcall dropReference(volatile long* counter) {
    return _InterlockedExchangeAdd(counter, -1);
}


// 007a8814
Word __fastcall hasAllocationCapacity(void*, void*, void* address, Word bytes) {
    return raceAllocationSize(address) >= bytes;
}


// Editor state and property access.

// 00801504
void* __fastcall movingPointActorClass() {
    return raceEditor.bytes + 0x6374;
}


// 0080418c
void* __fastcall movingPointActionClass() {
    return raceEditor.bytes + 0x6370;
}


// 0080730c
void* __fastcall cutScenePointClass() {
    return raceEditor.bytes + 0x636c;
}


// 004010c8
float __fastcall carRoadParameter(const void* self) {
    return readMember<float>(self, 0x88);
}


// 004b5880
float __fastcall vehicleCoefficient(const void* self) {
    return readMember<float>(self, 0x114);
}


// 006c5554
float __fastcall moduleTime(const void* self) {
    return readMember<float>(self, 4);
}


// 0080161c
float __fastcall readActorTime(const void* self) {
    return readMember<float>(self, 0x28);
}


// 00803fe4
float __fastcall readStartValue(const void* self) {
    return readMember<float>(self, 0x48);
}


// 00803fe8
float __fastcall readEndValue(const void* self) {
    return readMember<float>(self, 0x4c);
}


// 0046ac7c
Word __fastcall readControlFlag(const void* self) {
    return readMember<Byte>(self, 6);
}


// 00803fec
Word __fastcall readFirstFlag(const void* self) {
    return readMember<Byte>(self, 0x50);
}


// 00803ff4
Word __fastcall readSecondFlag(const void* self) {
    return readMember<Byte>(self, 0x51);
}


// 005022f4
Word __fastcall readResourceHandle(const void* self) {
    return readMember<Word>(self, 0x10);
}


// 005942d0
Word __fastcall carRoadIndex(const void* self) {
    return readMember<Word>(self, 0x84);
}


// 005e9354
Word __fastcall readGuiState(const void* self) {
    return readMember<Word>(self, 0x1c);
}


// 0089e054
Word __fastcall readResourceProperty(const void* self, void*, Word) {
    return readMember<Word>(self, 8);
}


// 004c50d0
Word __fastcall setEffectParameter(void* self, void*, Word value) {
    writeMember(self, 0x28, value);
    return value;
}


// 005447e4
Word __fastcall setClientParameter(void* self, void*, Word value) {
    writeMember(self, 8, value);
    return value;
}


// 0088dfb0
Word __fastcall setVisualParameter(void* self, void*, Word value) {
    writeMember(self, 0xec, value);
    return value;
}


// 00803f6c
Word __fastcall setSecondFlag(void* self, void*, Byte value) {
    writeMember(self, 0x51, value);
    return value;
}


// 0088f8b8
void __fastcall clearSelectionFlag(void* self, void*, Word) {
    writeMember<Byte>(self, 0x1d4, 0);
}


// 005eef14
Word __fastcall setSelectionFlag(void* self, void*, Byte enabled) {
    writeMember(self, 0x1d6, enabled);
    writeMember<int>(self, 0x200, -1);
    return enabled;
}


// 00801bd4
Word __fastcall matchesPointId(const void* self, void*, Word id) {
    return readMember<Word>(self, 0x14) == id;
}


// 00806a7c
Word __fastcall pointChannelCount(const void* self) {
    return readMember<Word>(readMember<const void*>(self, 0x10), 4);
}


// 00510b18
float __fastcall readKeyTime(const void* self, void*, int index) {
    return readMember<const float*>(self, 0x28)[index * 2];
}


// 0076d678
Word* __fastcall elementSlot(const void* self, void*, int index) {
    return readMember<Word*>(self, 4) + index;
}


// 006539c8
Byte* __fastcall renderRecordAt(int index) {
    return raceDialogs.get<Byte*, 0x1838>() + 40 * index;
}


// 00401db4
Word __fastcall controllerAt(const void* self, void*, int index) {
    return readMember<const Word*>(self, 0xc)[index];
}


// 004024cc
float __fastcall controllerSpeed(const void* self) {
    return readMember<float>(readMember<const void*>(self, 8), 0x55c);
}


// 00401f60
Word __fastcall setControllerEnabled(void* self, void*, Byte enabled) {
    writeMember<Byte>(self, 0xc, !enabled);
    return enabled;
}


// 00401f78
Word __fastcall isControllerEnabled(const void* self) {
    return !readMember<Byte>(self, 0xc);
}


// 0040219c
Word __fastcall vehicleFlag800Clear(const void* self) {
    return (readMember<Word>(readMember<const void*>(self, 8), 0x250) & 0x800) == 0;
}


// 0040279c
Word __fastcall vehicleFlag10000Clear(const void* self) {
    return (readMember<Word>(readMember<const void*>(self, 8), 0x250) & 0x10000) == 0;
}


// 00402338
Word __fastcall setActorFlag(const void* self, void*, Byte value) {
    writeMember(readMember<void*>(self, 4), 0xec, value);
    return value;
}


// 00402b78
Word __fastcall setControllerState(void* self, void*, Byte mode, Word data) {
    writeMember(self, 0xc, mode);
    writeMember(self, 0x10, data);
    return mode;
}


// Script block access. Always go through the same DataBlock as the owning script.

// 00406d2c
int __fastcall block_findName(const RaceBlockView* view, void*, const char* name) {
    return view->block->FindName(name);
}


// 00406d44
int __fastcall block_paramType(const RaceBlockView* view, void*, int index) {
    return static_cast<int>(view->block->GetParamType(index));
}


// 00406edc
const char* __fastcall block_stringAt(const RaceBlockView* view, void*, int index) {
    return view->block->GetStr(index);
}


// 00406f00
Byte __fastcall block_boolAt(const RaceBlockView* view, void*, int index) {
    return view->block->GetBool(index);
}


// 00406f10
int __fastcall block_integerAt(const RaceBlockView* view, void*, int index) {
    return view->block->GetInt(index);
}


// 00406f20
float __fastcall block_realAt(const RaceBlockView* view, void*, int index) {
    return view->block->GetReal(index);
}


// 00406eec
const char* __fastcall block_GetStr(const RaceBlockView* view, void*, const char* name, const char* fallback) {
    return view->block->GetStr(name, fallback);
}


// 00406fa8
Byte __fastcall block_GetBool(const RaceBlockView* view, void*, const char* name, Byte fallback) {
    return view->block->GetBool(name, fallback);
}


// 00406fc0
int __fastcall block_GetInt(const RaceBlockView* view, void*, const char* name, int fallback) {
    return view->block->GetInt(name, fallback);
}


// 00406ff0
float __fastcall block_GetReal(const RaceBlockView* view, void*, const char* name, float fallback) {
    return view->block->GetReal(name, fallback);
}


// FMOD calls are resolved once by BindRaceAudio in GameState.cpp.

// 0059c8ae
int __stdcall audioMasterGroup(void* system, void** group) {
    return reinterpret_cast<decltype(&audioMasterGroup)>(raceFmodgetMasterChannelGroup)(system, group);
}


// 0059c8b4
int __stdcall audioGroupVolume(void* group, float volume) {
    return reinterpret_cast<decltype(&audioGroupVolume)>(raceFmodsetVolume)(group, volume);
}


// 0059c86c
int __stdcall audioPlay(void* system, int channel, void* sound, bool paused, void** result) {
    return reinterpret_cast<decltype(&audioPlay)>(raceFmodPlaySound)(system, channel, sound, paused, result);
}


// 0059c872
int __stdcall audioPriority(void* channel, int priority) {
    return reinterpret_cast<decltype(&audioPriority)>(raceFmodSetPriority)(channel, priority);
}


// 0059c87e
int __stdcall audioChannelVolume(void* channel, float volume) {
    return reinterpret_cast<decltype(&audioChannelVolume)>(raceFmodSetChannelVolume)(channel, volume);
}


// Scene lifecycle. Use the same owners as the normal application render pipeline.

using lrc::game::GameApplicationSceneServices;
using lrc::game::AdvanceGameAmbientVideoMaterials;

// 0042ec00
void __fastcall prepareRaceFrame(lrc::game::NativeAdrenalinSceneElement* scene, void*, int time) {
    GameApplicationSceneServices::Required().BeforeRender(*scene, time);
}


// 0042eee4
void __fastcall sceneRenderOpaque(void*) {
    GameApplicationSceneServices::Required().RenderOpaque();
}


// 0042f114
void __fastcall sceneRenderTransparent(void*) {
    GameApplicationSceneServices::Required().RenderTransparent();
}


// 0042e950
void __fastcall sceneAct(void*) {
    GameApplicationSceneServices::Required().Act();
}


// 0042e644
void __fastcall sceneRenderBackground(void*) {
    GameApplicationSceneServices::Required().RenderBackground();
}


// 005098f4
Word __fastcall commandLineReplayActive() {
    return lrc::game::PlaybackSceneActive();
}


using lrc::game::ClearCheckpointActors;

// DataBlock vector, color and matrix return values.

// 00406f30
lrc::foundation::Vector2* __fastcall block_GetPoint2At(const RaceBlockView* view, void*, lrc::foundation::Vector2* out, int index) {
    *out = view->block->GetPoint2(index);
    return out;
}


// 00406f48
lrc::foundation::Vector3* __fastcall block_GetPoint3At(const RaceBlockView* view, void*, lrc::foundation::Vector3* out, int index) {
    *out = view->block->GetPoint3(index);
    return out;
}


// 00406f60
lrc::foundation::Vector4* __fastcall block_GetPoint4At(const RaceBlockView* view, void*, lrc::foundation::Vector4* out, int index) {
    *out = view->block->GetPoint4(index);
    return out;
}


// 00406f78
lrc::foundation::Color32* __fastcall block_GetColorAt(const RaceBlockView* view, void*, lrc::foundation::Color32* out, int index) {
    *out = view->block->GetColor(index);
    return out;
}


// 00406f90
lrc::foundation::AffineMatrix* __fastcall block_GetMatrixAt(const RaceBlockView* view, void*, lrc::foundation::AffineMatrix* out, int index) {
    *out = view->block->GetMatrix(index);
    return out;
}


// 00406fd4
lrc::foundation::Color32* __fastcall block_GetColor(const RaceBlockView* view, void*, lrc::foundation::Color32* out, const char* name, lrc::foundation::Color32 fallback) {
    *out = view->block->GetColor(name, fallback);
    return out;
}


// 00407004
lrc::foundation::Vector2* __fastcall block_GetPoint2(const RaceBlockView* view, void*, lrc::foundation::Vector2* out, const char* name, const lrc::foundation::Vector2* fallback) {
    *out = view->block->GetPoint2(name, *fallback);
    return out;
}


// 00407020
lrc::foundation::Vector3* __fastcall block_GetPoint3(const RaceBlockView* view, void*, lrc::foundation::Vector3* out, const char* name, const lrc::foundation::Vector3* fallback) {
    *out = view->block->GetPoint3(name, *fallback);
    return out;
}


// 0040703c
lrc::foundation::Vector4* __fastcall block_GetPoint4(const RaceBlockView* view, void*, lrc::foundation::Vector4* out, const char* name, const lrc::foundation::Vector4* fallback) {
    *out = view->block->GetPoint4(name, *fallback);
    return out;
}


// 00407058
lrc::foundation::AffineMatrix* __fastcall block_GetMatrix(const RaceBlockView* view, void*, lrc::foundation::AffineMatrix* out, const char* name, const lrc::foundation::AffineMatrix* fallback) {
    *out = view->block->GetMatrix(name, *fallback);
    return out;
}


using Block = lrc::foundation::DataBlock;
struct ScriptBlock {
    RaceBlockView view;
    bool ownsBlock;
    ScoreNativeTable<ScriptBlock*> children;
};
static_assert(sizeof(ScriptBlock) == 0x1c && offsetof(ScriptBlock, children) == 0xc);

ScriptBlock* createScriptBlock(const Block* block, bool owns) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* memory = heap->methods->allocate(heap, sizeof(ScriptBlock));
    if (!memory) return nullptr;
    auto* wrapper = new (memory) ScriptBlock{{lrcVt_009bc780, block}, owns, {}};
    wrapper->children.initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    return wrapper;
}


// 00406d00
void __fastcall destroyScriptData(Block* data, void*, Word flags) {
    data->~Block();
    if (flags & 1) lrc_score_host::releaseAnyMemory(data);
}


// 00406c40
void __fastcall destroyScriptBlock(ScriptBlock* self, void*, Word flags) {
    self->view.methods = lrcVt_009bc780;
    for (int index = 0; index < self->children.count; ++index) {
        if (auto* child = self->children.entries[index]) destroyScriptBlock(child, nullptr, 1);
    }
    if (self->ownsBlock && self->view.block)
        destroyScriptData(const_cast<Block*>(self->view.block), nullptr, 1);
    self->children.release();
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}


// 00406d20
void __fastcall releaseScriptBlock(ScriptBlock* self) {
    if (self) destroyScriptBlock(self, nullptr, 1);
}


// 00406d9c
ScriptBlock* __fastcall scriptChildAt(const RaceBlockView* view, void*, int index) {
    if (index < 0 || index >= view->block->BlockCount()) return nullptr;
    return createScriptBlock(view->block->GetBlock(index), false);
}


// 00406e7c
ScriptBlock* __fastcall scriptChildByName(const RaceBlockView* view, void*, const char* name) {
    const Block* child = view->block->GetBlockByName(name);
    return child ? createScriptBlock(child, false) : nullptr;
}


// 00407074
ScriptBlock* __fastcall loadScriptBlock(const char* filename) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4428>();
    void* memory = heap->methods->allocate(heap, sizeof(Block));
    if (!memory) return nullptr;
    Block* block = nullptr;
    try {
        block = new (memory) Block;
        lrc::game::LoadGameDataBlockFile(*block, filename);
        if (auto* wrapper = createScriptBlock(block, true)) return wrapper;
    } catch (...) {
        if (block) block->~Block();
        heap->methods->release(heap, memory);
        throw;
    }
    destroyScriptData(block, nullptr, 1);
    return nullptr;
}


// 00402f74
ScriptBlock* __fastcall scriptBlockFromFile(void*, void*, const char* filename) {
    return loadScriptBlock(filename);
}


// Sorting callbacks return the native wrapping 32-bit difference.

// 0041bb80
Word __fastcall compareKeys(const Word* left, const Word* right) {
    return *left - *right;
}


// 004db3c4
Word __fastcall compareNetworkId(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*right)->networkId) - static_cast<Word>((*left)->networkId);
}


// 004dc884
Word __fastcall compareTotalScoreRank(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->totalScoreRank) - static_cast<Word>((*right)->totalScoreRank);
}


// 004dc890
Word __fastcall comparePendingScoreRank(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->pendingScoreRank) - static_cast<Word>((*right)->pendingScoreRank);
}


// 004dc89c
Word __fastcall compareProgressRank(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->progressRank) - static_cast<Word>((*right)->progressRank);
}


// 004dc8a8
Word __fastcall compareCounterRank(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->counterRank) - static_cast<Word>((*right)->counterRank);
}


// 004dc8b4
Word __fastcall compareRankingField(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->rankingField) - static_cast<Word>((*right)->rankingField);
}


// 004dc8c0
Word __fastcall compareChannelRank0(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->channelRank[0]) - static_cast<Word>((*right)->channelRank[0]);
}


// 004dc8cc
Word __fastcall compareChannelRank1(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->channelRank[1]) - static_cast<Word>((*right)->channelRank[1]);
}


// 004dc8d8
Word __fastcall compareChannelRank2(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    return static_cast<Word>((*left)->channelRank[2]) - static_cast<Word>((*right)->channelRank[2]);
}


// 004dc8e4
int __fastcall compareTotalScore(const NativeScorePlayer* const* left, const NativeScorePlayer* const* right) {
    const auto score = [](const NativeScorePlayer* player) {
        const auto& s = *player->score;
        return (double(s.saved[0]) + s.saved[1] + s.saved[2]) +
               (double(s.pending[0]) + s.pending[1] + s.pending[2]);
    };
    const auto delta = score(*left) - score(*right);
    return delta < 0 ? 1 : (delta == 0 ? 0 : -1);
}


// Small value types and callback state.

// 0048f1e4
int* __fastcall initializeInvalidId(int* id) {
    *id = -1;
    return id;
}


// 00899a74
Word* __fastcall initializeReference(Word* value) {
    *value = 0;
    return value;
}


// 004c9788
Word* __fastcall initializePair(Word* pair, void*, Word first, Word second) {
    pair[0] = first;
    pair[1] = second;
    return pair;
}


// 004c98e8
Word* __fastcall initializeHandle(Word* self, void*, Word handle) {
    *self = handle;
    return self;
}


// 004f8c24
Word* __fastcall clearPair(Word* pair) {
    pair[0] = pair[1] = 0;
    return pair;
}


// 006fa38c
void __fastcall clearTriple(Word* values) {
    std::fill_n(values, 3, 0u);
}


// 00763854
Word* __fastcall initializeTriple(Word* self) {
    std::fill_n(self + 1, 3, 0u);
    return self;
}


// 007a8884
Word* __fastcall initializeEmptyBuffer(Word* self) {
    std::fill_n(self, 3, 0u);
    return self;
}


// 0070677c
NativeScoreVector* __fastcall emptyVector(void*, void*, NativeScoreVector* out, Word) {
    *out = {};
    return out;
}


// 007682b8
Word* __fastcall copyResourceId(const Word* self, void*, Word* out) {
    *out = self[1];
    return out;
}


// 004538e0
void __fastcall clearIndexedFlag(Byte* flags, void*, int index) {
    flags[index] = 0;
}


// 004538ec
Word __fastcall isFlagClear(const Byte* flags, void*, int index) {
    return !flags[index];
}


// 004611f0
Word* __fastcall defaultEffectClass(void*, void*, Word* id) {
    id[0] = 0;
    id[1] = 1;
    return id;
}


// 006c4f7c
Word* __fastcall clipMeshClass(void*, void*, Word* id) {
    id[0] = 0xd74110a2u;
    id[1] = 0x8c36b6aau;
    return id;
}


// 004682e4
Word __fastcall isCarPlayerClass(void*, void*, Word id) {
    return id == 0x5a845c54u;
}


// 00447b70
void __fastcall resetTrickTimer(void* self, void*, Word) {
    writeMember<Word>(self, 0x20, 0);
    writeMember<Word>(self, 0x24, 0);
}


// 00448ef0
Word __fastcall resetArenaState(void* self) {
    const Word initial = readMember<Word>(self, 0x20);
    writeMember(self, 0x24, initial);
    writeMember<Byte>(self, 0x28, 0);
    return initial;
}


// 00449a9c
void __fastcall resetSteering(void* self) {
    writeMember<float>(self, 0x2c, 0);
    writeMember<float>(self, 0x30, 0);
}


// 00449ab0
void __fastcall selectFullWeight(void* self, void*, Word, Word, Word) {
    writeMember<float>(self, 0x2c, 1.0f);
}


// 0044e684
void __fastcall resetBehavior(void* self) {
    writeMember<Word>(self, 0x20, 0);
}


// 0044e894
void __fastcall enableBehavior(void* self) {
    writeMember<Byte>(self, 0x20, 1);
}


// 00893170
void __fastcall initializeShaderFactory(void*** self) {
    *self = lrcVt_00a21ee4;
}


// 00899a28
Byte* __fastcall resourcePayload(Byte* self) {
    return self + 0x34;
}


// 00899a3c
int __fastcall setPrimaryMesh(void* self, void*, int id) {
    writeMember<int>(self, 68, id);
    writeMember<int>(self, 72, -1);
    return id;
}


// 00899a50
int __fastcall setSecondaryMesh(void* self, void*, int id) {
    writeMember<int>(self, 68, -1);
    writeMember<int>(self, 72, id);
    return id;
}


// 0089dfc0
int __fastcall setResourceIndex(void* self, void*, int id) {
    writeMember<int>(self, 4, id);
    writeMember<int>(self, 8, -1);
    return id;
}


using lrc::game::AddTrafficLine;
using lrc::game::AddSceneLine;

// Car players share allocation, scoring and road state with the native player registry.

// 004680bc
NativeGameCarPlayer* __fastcall createCarPlayer(NativeGameCarPlayer* self, void*, NativeScoreVehicle* car,
    NativeScorePlayer* player, Word playerClass) {
    return lrc::game::ConstructGameCarPlayer(self, car, player, playerClass);
}


// 00467cc0
void __fastcall clearCarPlayer(NativeGameCarPlayer* self) {
    lrc::game::DestroyGameCarPlayer(self, 0);
}


// 00467dec
void __fastcall deleteCarPlayer(NativeGameCarPlayer* self, void*, Word flags) {
    lrc::game::DestroyGameCarPlayer(self, flags);
}


// 0046850c
void __fastcall copyCarProgress(NativeScoreModifierOwner* target, void*, const NativeScoreModifierOwner* source) {
    lrc::game::CopyGameCarPlayerProgress(target, source);
}


// 0046a01c
Word __fastcall startPlayerScore(NativeGameCarPlayer* self) {
    return lrc::game::InitializeCarPlayerScore(self);
}


// 0046a104
Word __fastcall startCarPlayer(NativeGameCarPlayer* self) {
    return lrc::game::InitializeGameCarPlayer(self);
}


// 0046a0c0
void __fastcall deactivateCarPlayer(NativeGameCarPlayer* self) {
    lrc::game::DeactivateGameCarPlayer(self);
}


// 00469d6c
void __fastcall finishCarPlayer(NativeGameCarPlayer* self) {
    lrc::game::FinishGameCarPlayer(self);
}


// Replay recording and index management

using lrc::game::ScoreReplayServices;
using lrc::game::NativeReplayStorage;

// 0050b07c
void __stdcall recordReplayFrame(float dt) {
    ScoreReplayServices::Required().CaptureFrame(dt);
}


// 0050a57c
void __fastcall beginReplayRecording(NativeReplayStorage* storage) {
    ScoreReplayServices::Required().BeginRecording(*storage);
}


// 0050bc84
void __fastcall indexReplayFrame(NativeReplayStorage* storage, void*, float time) {
    ScoreReplayServices::Required().AppendFrameIndex(*storage, time);
}


// 00504fa8
void __fastcall clearReplayStorage(NativeReplayStorage* storage) {
    storage->clear();
}


// AI player lifecycle and driving decisions

// 00451314
NativeAIPlayer* __fastcall constructOpponent(NativeAIPlayer* self, void*, NativeScoreVehicle* car,
    NativeScorePlayer* player, const char* configuration) {
    return lrc::game::ConstructAIPlayer(self, car, player, configuration);
}


// 00450bfc
void __fastcall deleteOpponent(NativeAIPlayer* self, void*, Word flags) {
    lrc::game::DestroyAIPlayer(self, flags);
}


// 00450c1c
void __fastcall clearOpponent(NativeAIPlayer* self) {
    lrc::game::DestroyAIPlayer(self, 0);
}


// 00453160
Word __fastcall initializeOpponent(NativeAIPlayer* self) {
    return lrc::game::InitializeAIPlayer(self);
}


using lrc::game::AcquireAISharedState;

using lrc::game::ReleaseAISharedState;

using lrc::game::ResetAIPathTracking;

using lrc::game::ConstructAIPathTracking;

using lrc::game::ResetAIHandbrakeSamples;

using lrc::game::AdvanceAIBehaviorTimers;

using lrc::game::AdvanceAIDriveBack;

using lrc::game::AdvanceAISelectBlocking;

using lrc::game::AdvanceAISelectAttack;

using lrc::game::AdvanceAIAdjustToHuman;

// 0044f180
NativeAIHandbrakeTurn* __fastcall constructHandbrake(NativeAIHandbrakeTurn* self) {
    lrc::game::ConstructAIHandbrakeTurn(self);
    return self;
}


// 0044f20c
void __fastcall clearHandbrake(NativeAIHandbrakeTurn* self) {
    lrc::game::DestroyAIHandbrakeTurn(self, 0);
}


// 004509d8
void __fastcall configureHandbrakeTurn(NativeAIHandbrakeTurn* self, void*, NativeAIPlayer* player,
    const lrc::foundation::DataBlock* settings) {
    lrc::game::LoadAIHandbrakeTurn(self, player, *settings);
}


// 0045097c
void __fastcall configureDriveBack(NativeAIDriveBack* self, void*, NativeAIPlayer* player,
    const lrc::foundation::DataBlock* settings) {
    lrc::game::LoadAIDriveBack(self, player, *settings);
}


// 00450924
void __fastcall configureSelectBlocking(NativeAISelectBlocking* self, void*, NativeAIPlayer* player,
    const lrc::foundation::DataBlock* settings) {
    lrc::game::LoadAISelectBlocking(self, player, *settings);
}


// 004508cc
void __fastcall configureSelectAttack(NativeAISelectAttack* self, void*, NativeAIPlayer* player,
    const lrc::foundation::DataBlock* settings) {
    lrc::game::LoadAISelectAttack(self, player, *settings);
}


// 004505f8
void __fastcall configureWaitForHuman(NativeAIWaitForHuman* self, void*, NativeAIPlayer* player,
    const lrc::foundation::DataBlock* settings) {
    lrc::game::LoadAIWaitForHuman(self, player, *settings);
}


// 00450380
void __fastcall configureAdjustToHuman(NativeAIAdjustToHuman* self, void*, NativeAIPlayer* player,
    const lrc::foundation::DataBlock* settings, int mode) {
    lrc::game::LoadAIAdjustToHuman(self, player, *settings, mode);
}


using lrc::game::AdvanceAIWaitForHuman;

using lrc::game::AdvanceAIHandbrakeTurn;

// Path and spline evaluation

// 0043d314
float __fastcall segmentCurvature(NativeScorePath* path, void*, int hint, float distance) {
    return path->curvature(hint, distance);
}


// 00456c8c
NativeScoreRoad* __fastcall findRoad(const NativeScoreRoadRegistry* roads, void*, int id) {
    return roads->getRoad(id);
}


// 00458324
NativeScoreSpline* __fastcall findRoadSpline(const NativeScoreRoadRegistry* roads, void*, int id) {
    return roads->findSpline(id);
}


// 00458e04
NativeScoreSpline* __fastcall firstRoadSpline(const NativeScoreRoad* road) {
    return road->splines.count ? road->splines.entries[0] : nullptr;
}


// 0045672c
void __fastcall writeRoadTangent(const NativeScoreRoadRegistry* roads, void*, NativeScoreVector* output,
    float parameter, int roadId) {
    roads->WriteTangent(output, parameter, roadId);
}


// Garage cars, parts and the shared vehicle registry

// 004f48c4
void __fastcall deleteGarageCar(NativeScoreCar* car, void*, Word flags) {
    lrc::game::DestroyGarageCar(car, flags);
}


// 004f9cb4
void __fastcall clearGarageCar(NativeScoreCar* car) {
    lrc::game::DestroyGarageCar(car, 0);
}


// 004f5c94
void __fastcall selectGarageCar(NativeScorePlayer* player, void*, int index, Byte enable) {
    lrc::game::SelectGarageCar(player, index, enable != 0);
}


// 004f5d18
void __fastcall addGarageCar(NativeScorePlayer* player, void*, NativeScoreEquipment* model, Byte select) {
    lrc::game::AddGarageCar(player, model, select != 0);
}


// 004f894c
NativeScoreCar* __fastcall initializeGarageCar(NativeScoreCar* car, void*, NativeScoreEquipment* model) {
    return lrc::game::InitializeGarageCar(car, model);
}


// 004f8c94
void __fastcall paintGarageCar(NativeScoreCar* car, void*, int part, int group, int color, Byte apply) {
    lrc::game::SetGarageCarColor(car, part, group, color, apply != 0);
}


// 004fae20
void __fastcall readGarageCarColor(NativeScoreCar* car, void*, int part, int* group, int* color) {
    lrc::game::GetGarageCarStoredColor(car, part, group, color);
}


// 004fb0e4
void __fastcall applyGarageAppearance(NativeScoreCar* car, void*, Byte apply) {
    lrc::game::ApplyGarageCarAppearance(car, apply != 0);
}


// 004fb144
void __fastcall enableGarageCar(NativeScoreCar* car, void*, Byte enabled, Byte instantiate) {
    lrc::game::SetGarageCarEnabled(car, enabled != 0, instantiate != 0);
}


// 004fb204
void __fastcall enableGarageModel(NativeScoreEquipment* model, void*, Byte enabled, Byte instantiate) {
    lrc::game::SetGarageModelEnabled(model, enabled, instantiate);
}


// 004fba14
void __fastcall enableGarageResource(NativeGarageCarResource* resource, void*, Byte enabled) {
    lrc::game::SetGarageResourceEnabled(resource, enabled);
}


// 004fba9c
void __fastcall releaseGarageCar(NativeScoreCar* car) {
    lrc::game::ReleaseGarageCarResource(car);
}


// 004f9d94
void __fastcall releaseGarageResource(NativeGarageCarResource* resource) {
    lrc::game::GamePlayerCarServices::Required().ReleaseResource(*resource);
}


// 004fa61c
NativeScoreEquipment* __fastcall lookupGarageModel(const char* name) {
    return lrc::game::ModelIndex(name);
}


// 00503600
void __fastcall applyGarageUpgrades(NativeGarageUpgrades* parts, void*, NativeScoreVehicle* vehicle) {
    lrc::game::ApplyGarageUpgrades(parts, vehicle);
}


// 00486fd8
void __fastcall registerVehicle(NativeScoreVehicle* car) {
    lrc::game::GamePlayerCarServices::Required().RegisterConstructedVehicle(car);
}


// 004870a4
void __fastcall removeVehicle(NativeScoreVehicle* car) {
    lrc::game::GamePlayerCarServices::Required().RemoveVehicle(car);
}


// 00487150
void __fastcall detachVehicle(NativeScoreVehicle* car) {
    lrc::game::GamePlayerCarServices::Required().DetachVehicle(car);
}


// 00473d80
void __fastcall removeSpatialVehicle(NativeScoreVehicle* car) {
    lrc::game::GamePlayerCarServices::Required().RemoveSpatialVehicle(car);
}


// Save profiles. Use the menu service for lazy initialization and exit registration.

using lrc::game::NativeSavedProfileRecord;
using lrc::game::NativeSavedProfiles;

// 00501720
NativeSavedProfiles* __fastcall savedProfiles() {
    return &lrc::game::NativeSavedProfileOwner();
}


// 00437ea4
lrc::game::NativeSavedProfileSession* __fastcall savedSession() {
    return &lrc::game::NativeSavedSession();
}


// 00500d94
void __fastcall clearSavedRecord(NativeSavedProfileRecord* record) {
    record->Destroy(0);
}


// 00501608
void __fastcall deleteSavedRecord(NativeSavedProfileRecord* record, void*, Word flags) {
    record->Destroy(flags);
}


// 00500e48
Word __fastcall loadSavedRecord(NativeSavedProfileRecord* record) {
    return record->Load();
}


// 00500fe4
Word __fastcall saveRecord(NativeSavedProfileRecord* record) {
    return record->Save();
}


// 005010b4
void __fastcall resetSavedRecord(NativeSavedProfileRecord* record) {
    record->Reset();
}


// 00501634
void __fastcall destroyProfiles(NativeSavedProfiles* profiles) {
    profiles->Destroy();
}


// 005016c8
void __fastcall clearProfiles(NativeSavedProfiles* profiles) {
    profiles->Clear();
}


// 00501750
void __fastcall initializeProfiles(NativeSavedProfiles* profiles) {
    profiles->Initialize();
}


// 00501860
Word __fastcall reloadProfiles(NativeSavedProfiles* profiles, void*, const char* path) {
    return profiles->Reload(path);
}


// 00502718
Word __fastcall selectProfile(NativeSavedProfiles* profiles, void*, int index) {
    return profiles->Select(index);
}


// 00502910
Word __fastcall saveProfile(NativeSavedProfiles* profiles, void*, Byte networkOnly) {
    return profiles->Save(networkOnly);
}


// 0053ea2c
void __fastcall saveNetworkPlayer(NativeScorePlayer* player) {
    lrc::game::SaveNetworkProfilePlayer(player);
}


// This lookup is also used by the managed texture registry.

// 005026ec
void* __fastcall pointerEntryAt(const ScoreNativeTable<void*>* table, void*, int index) {
    return index >= 0 && index < table->count ? table->entries[index] : nullptr;
}


// Script menu events return the number of Lua values produced.

// 0052c1e0
int __cdecl openNetworkMenu() {
    lrc::game::OpenGameNetwork();
    return 0;
}


// 0052c1e8
int __cdecl closeNetworkMenu() {
    lrc::game::CloseGameNetwork();
    return 0;
}


// 0052c344
int __cdecl refreshTrackTable() {
    lrc::game::SynchronizeNetworkTrackTable();
    return 0;
}


// 0052caa8
int __cdecl stopServerSearch() {
    lrc::game::EndNetworkServerSearch();
    return 0;
}


// 0052c334
int __cdecl changeNetworkTrack() {
    lrc::game::ChangeNetworkTrack();
    lrc::game::SynchronizeNetworkTrackTable();
    return 0;
}


// Traffic callbacks and platform services

// 00402f94
void __stdcall drawTrafficPolyline(int count, const NativeScoreVector* points, Word color) {
    lrc::game::EngineDrawDebugPolyline0067f820(points, count, color);
}


// 00404258
float __stdcall trafficMinimapScale(NativeScoreVector* point) {
    return lrc::game::GameMinimapPositionScale(point);
}


// 00404270
int __fastcall trafficDifficulty() {
    return lrc::game::NativeUserOptions()->difficulty;
}


// 0040232c
Word __fastcall trafficIsReversing(const void* wrapper) {
    return lrc::game::PhysicalVehicleDirectionNegative(readMember<NativeScoreVehicle*>(wrapper, 8), nullptr);
}


// 00793d6c
Word __fastcall alertableSleep(Word milliseconds) {
    using SleepFunction = unsigned long (__stdcall*)(unsigned long, int);
    return reinterpret_cast<SleepFunction>(raceWinSleepEx)(milliseconds, 1);
}


// 007971e0
int __fastcall compareNameEntry(const char* key, const char* const* entry) {
    return ::_stricmp(key, *entry);
}


// Traffic actors and debug drawing

using lrc::game::AdvanceTrafficPedestrian;

using lrc::game::AdvanceMovingTrafficActor;

using lrc::game::PrepareGameSceneResources;

using lrc::game::DrawGameSceneResourcesOpaque;

using lrc::game::DrawGameSceneResourcesTransparent;

using lrc::game::SetSceneLineTransform;

// Native world, scene and ground registries

using lrc::game::GameGroundRegistryServices;
using lrc::game::GameFoundationBridge;
using lrc::game::NativeGameShaderScene;
using lrc::game::NativeStreamingEnvironmentData;

struct WorldSceneSlots {
    ScoreNativeTable<NativeGameShaderScene*> scenes;
    ScoreNativeTable<int> ids;
};

// The Win32 callbacks receive the original inline registry. The streaming
// host has its own scene handles and a different representation.
struct WorldStorage {
    void* methods;
    WorldSceneSlots registry;
    Byte clip[0x18];
    NativeGameShaderScene* sky;
    Byte reserved40[0x10];
    NativeStreamingEnvironmentData* environment;
    Byte reserved54[0xc];
    NativeVehicleGroundRegistry ground;
    lrc::game::NativeGamePortalComplex* visibility;
};
static_assert(offsetof(WorldStorage, registry) == 4);
static_assert(offsetof(WorldStorage, sky) == 0x3c);
static_assert(offsetof(WorldStorage, environment) == 0x50);
static_assert(offsetof(WorldStorage, ground) == 0x60);
static_assert(offsetof(WorldStorage, visibility) == 0x84);


// 0042df98
void __fastcall destroyWorldShaderScene(NativeGameShaderScene* scene, void*, Word flags) {
    using DestroyMembers = void (__thiscall*)(NativeGameShaderScene*);
    reinterpret_cast<DestroyMembers>(&lrcFn_0065cc0c)(scene);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(scene);
}


// 006a6554
int __fastcall insertWorldScene(WorldSceneSlots* slots, void*, NativeGameShaderScene* scene, int id) {
    auto& scenes = slots->scenes;
    auto& ids = slots->ids;
    int index = 0;
    while (index < scenes.count && scenes.entries[index]) ++index;
    if (index == scenes.count) {
        if (scenes.append(nullptr) < 0) throw std::bad_alloc();
        try {
            if (ids.append(id) < 0) throw std::bad_alloc();
        } catch (...) {
            --scenes.count;
            throw;
        }
    } else {
        ids.entries[index] = id;
    }
    scenes.entries[index] = scene;
    return index;
}


// 006a66e0
void __fastcall eraseWorldScene(WorldSceneSlots* slots, void*, int id) {
    auto& scenes = slots->scenes;
    auto& ids = slots->ids;
    for (int index = 0; index < scenes.count; ++index) {
        auto* scene = scenes.entries[index];
        if (!scene || ids.entries[index] != id) continue;
        scenes.entries[index] = nullptr;
        ids.entries[index] = -1;
        destroyWorldShaderScene(scene, nullptr, 1);
        while (scenes.count && !scenes.entries[scenes.count - 1]) {
            --scenes.count;
            --ids.count;
        }
        return;
    }
}


// 006a67dc
void __fastcall clearWorldSceneSlots(WorldSceneSlots* slots) {
    auto& scenes = slots->scenes;
    for (int i = scenes.count; i > 0; --i) {
        if (auto* scene = scenes.entries[i - 1])
            destroyWorldShaderScene(scene, nullptr, 1);
    }
    scenes.count = slots->ids.count = 0;
}


// 0042e3b8
void __fastcall assignWorldSky(WorldStorage* world, void*, int id, NativeGameShaderScene* scene) {
    if (id == -1) world->sky = scene;
}


// 0042e3cc
int __fastcall registerWorldScene(WorldStorage* world, void*, int id, NativeGameShaderScene* scene) {
    return insertWorldScene(&world->registry, nullptr, scene, id);
}


// 0043771c
void __fastcall removeWorldScene(WorldStorage* world, void*, int id) {
    eraseWorldScene(&world->registry, nullptr, id);
}


// 004376f4
void __fastcall clearWorldScenes(WorldStorage* world) {
    clearWorldSceneSlots(&world->registry);
}


// 004354e0
Word __fastcall hasFloatingPointTarget(const void*) {
    const auto* hdr = raceDialogs.get<Byte*, 0x1cd4>();
    return hdr && hdr[0x39] != 0;
}


// 00435500
Word __fastcall worldTargetMode(const void* world) {
    return hasFloatingPointTarget(world) ? 1u : 3u;
}


// 006a59c8
Word __fastcall isExcludedWorldPath(const NativeStreamingEnvironmentData* env, void*, const char* path) {
    return lrc::game::IsStreamingPathExcluded(*env, path);
}


// 006a61f0
float __fastcall nearestWorldRegionSquared(const NativeStreamingEnvironmentData* env, void*, int handle) {
    return lrc::game::NearestStreamingRegionSquared(*env, handle);
}


// 0042e398
Word __fastcall testWorldPath(const WorldStorage* world, void*, const char* path) {
    return world->environment && isExcludedWorldPath(world->environment, nullptr, path);
}


// 00437700
float __fastcall worldRegionDistanceSquared(const WorldStorage* world, void*, int handle) {
    return world->environment ? nearestWorldRegionSquared(world->environment, nullptr, handle) : 0.f;
}


// 00753ee0
void __fastcall releaseGroundMesh(NativeVehicleGroundMeshEntry* entry) {
    GameGroundRegistryServices::ReleaseMesh(*entry, GameFoundationBridge::Required());
}


// 006d49dc
void __fastcall clearGroundMeshes(NativeVehicleGroundRegistry* ground) {
    GameGroundRegistryServices::ClearMeshes(*ground, GameFoundationBridge::Required());
}


// 006d4a90
void __fastcall removeGroundMesh(NativeVehicleGroundRegistry* ground, void*, int id) {
    GameGroundRegistryServices::RemoveMesh(*ground, GameFoundationBridge::Required(), id);
}


// 006d3b2c
int __fastcall acquireGroundMeshSlot(NativeVehicleGroundRegistry* ground) {
    return GameGroundRegistryServices::AcquireSlot(*ground);
}


// 006d4c98
int __fastcall loadGroundMesh(NativeVehicleGroundRegistry* ground, void*, void* stream, int id) {
    const int index = acquireGroundMeshSlot(ground);
    using ReadMesh = void (__thiscall*)(NativeVehicleGroundMeshEntry*, void*);
    reinterpret_cast<ReadMesh>(&lrcFn_00753c7c)(&ground->meshes.entries[index], stream);
    if (!ground->meshes.entries[index].mesh) return -1;
    ground->revision = static_cast<int>(static_cast<Word>(ground->revision) + 1u);
    ground->resourceIds.entries[index] = id;
    return index;
}


// 00439608
void __fastcall removeWorldSceneAndGround(WorldStorage* world, void*, int id) {
    removeWorldScene(world, nullptr, id);
    removeGroundMesh(&world->ground, nullptr, id);
}


// 004395d4
void __fastcall clearWorldGeometry(WorldStorage* world) {
    clearWorldScenes(world);
    clearGroundMeshes(&world->ground);
    if (auto* visibility = world->visibility) {
        visibility->methods->destroy(visibility);
        world->visibility = nullptr;
    }
    lrc::game::ClearGameLighting2D();
}


// GameTraffic vehicle and pedestrian callbacks

struct TrafficDriveCommand {
    int mode;
    float steering;
    NativeScoreVector target;
    float throttle, brake;
    Byte handbrake;
    Byte padding[3];
    NativeScoreTransform transform;
    NativeScoreVector velocity;
    float firstParameter, secondParameter;
};
static_assert(offsetof(TrafficDriveCommand, transform) == 0x20);
static_assert(sizeof(TrafficDriveCommand) == 0x64);
struct TrafficCarController {
    Byte state[0xd0];
    TrafficDriveCommand command;
};
struct TrafficCarView {
    void* methods;
    TrafficCarController* controller;
    NativeScoreVehicle* vehicle;
};
struct TrafficModelView {
    void* methods;
    NativeScoreVehicle* vehicle;
    int type;
};

void copyTrafficSegment(const NativeScoreVehicle* vehicle, void* output) {
    // The engine and DLL exchange a 152-byte slice, not the complete segment.
    static_assert(sizeof(lrc::game::NativeReplaySegment) == 0x1a8);
    const auto& segment = vehicle->segments[vehicle->replayParameter];
    std::memcpy(output, reinterpret_cast<const Byte*>(&segment) + 0x100, 0x98);
}


// 00401f98
void __fastcall trafficModelBounds(const TrafficModelView* self, void*, NativeScoreBoundingBox* out) {
    auto* vehicle = self->vehicle;
    *out = *vehicle->methods->segmentBounds(vehicle);
}


// 00402004
void __fastcall trafficModelPhysics(const TrafficModelView* self, void*, void* out) {
    copyTrafficSegment(self->vehicle, out);
}


// 0040204c
void __fastcall trafficModelTransform(const TrafficModelView* self, void*, NativeScoreTransform* out) {
    self->vehicle->methods->writeTransform(self->vehicle, out);
}


// 0040205c
void __fastcall trafficModelPosition(const TrafficModelView* self, void*, NativeScoreVector* out) {
    *out = self->vehicle->position;
}


// 00401fd0
void __fastcall trafficModelVelocity(const TrafficModelView* self, void*, NativeScoreVector* out) {
    *out = self->vehicle->velocity;
}


// 00402bb0
void __fastcall trafficCarBounds(const TrafficCarView* self, void*, NativeScoreBoundingBox* out) {
    auto* vehicle = self->vehicle;
    *out = *vehicle->methods->segmentBounds(vehicle);
}


// 00402be8
void __fastcall trafficCarPhysics(const TrafficCarView* self, void*, void* out) {
    copyTrafficSegment(self->vehicle, out);
}


// 00402c30
void __fastcall trafficCarTransform(const TrafficCarView* self, void*, NativeScoreTransform* out) {
    self->vehicle->methods->writeTransform(self->vehicle, out);
}


// 00402c40
void __fastcall trafficCarPosition(const TrafficCarView* self, void*, NativeScoreVector* out) {
    *out = self->vehicle->position;
}


// 00402c64
void __fastcall trafficCarVelocity(const TrafficCarView* self, void*, NativeScoreVector* out) {
    *out = self->vehicle->velocity;
}


// 00401ff4
TrafficModelView* __fastcall queryTrafficModel(TrafficModelView* self, void*, int type) {
    return type == self->type ? self : nullptr;
}


// 00402ba0
TrafficCarView* __fastcall queryTrafficCar(TrafficCarView* self, void*, int type) {
    return type == 1 ? self : nullptr;
}


// 004021b4
void __fastcall queueTrafficPose(TrafficCarView* self, void*, const NativeScoreTransform* pose,
    const NativeScoreVector* velocity, float steering, float first, float second) {
    auto& command = self->controller->command;
    command.mode = 3;
    command.transform = *pose;
    command.velocity = *velocity;
    command.steering = steering;
    command.firstParameter = first;
    command.secondParameter = second;
}


// 00402280
void __fastcall driveTrafficToPoint(TrafficCarView* self, void*, const NativeScoreVector* target, float throttle, float brake) {
    auto& command = self->controller->command;
    command.mode = 1;
    command.target = *target;
    command.throttle = throttle;
    command.brake = brake;
}


// 004022d0
void __fastcall steerTrafficCar(TrafficCarView* self, void*, float steering, float throttle, float brake) {
    auto& command = self->controller->command;
    command.mode = 2;
    command.steering = steering;
    command.throttle = throttle;
    command.brake = brake;
}


// 00402150
void __fastcall enableTrafficSimulation(TrafficCarView* self, void*, Byte enabled) {
    if (enabled) {
        self->vehicle->methods->activate(self->vehicle);
        self->vehicle->flags250 &= ~0x800u;
    } else {
        lrc::game::RecomputePhysicalVehicle(self->vehicle);
        self->vehicle->flags250 |= 0x800u;
    }
}


// 00402308
void __fastcall setTrafficReverse(TrafficCarView* self, void*, Byte reverse) {
    if (trafficIsReversing(self) != reverse)
        lrc::game::ReversePhysicalVehicleDirection(self->vehicle, nullptr);
}


// 00402c88
void __fastcall trafficCameraTransform(const void*, void*, NativeScoreTransform* output) {
    *output = raceCamera.get<NativeScoreTransform, 0x3c>();
}


// 00402cfc
Byte __fastcall trafficGroundTrace(const void*, void*, const NativeScoreVector* from, const NativeScoreVector* direction, float length) {
    return lrc::game::TracePhysicalGroundDistance(from, direction, length);
}


using lrc::game::SetVehicleAlarm;

// 00402b8c
void __fastcall trafficAlarm(TrafficCarView* self, void*, Byte enabled) {
    SetVehicleAlarm(self->vehicle, nullptr, enabled);
}


// 00516b18
void __fastcall suspendPlayerInput(Byte state) {
    lrc::game::SetGamePlayerInputSuspended(state);
}


// 0048fd94
void __fastcall restorePlayerInputState(const void* saved) {
    suspendPlayerInput(readMember<Byte>(saved, 4));
}


} // namespace
