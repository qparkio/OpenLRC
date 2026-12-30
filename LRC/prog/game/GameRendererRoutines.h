#pragma once
#include "ScoreGameplayNative.h"

namespace dagor_native::dx9 { struct Texture2DRecord; }

namespace lrc::game {
struct NativeGameShaderMaterial;
struct NativeGameShaderMesh;
struct NativeGameRenderModules;
struct NativeGameWaterRenderer;
struct NativeGameHdrTextureOwner {
    float brightPassThreshold,bloomMultiplier;
    float adaptationTimes[4];
    float luminosityCenter,adaptationMax,adaptationMin,adaptationMultiplier,scaledLuminosityMax;
    std::int32_t bloomScale;
    float tonemappingOffset,bloomSourceMax;
    std::uint8_t debug;
    std::uint8_t floatingPoint; //00657188 reads this actual owner field
    std::uint8_t resourcesCreated,bloom;
    std::int32_t width,height;
    std::uint32_t lastAdaptationMs;
    float averageLuminosity;
    std::int32_t sourceName, sourceSizeName, opaqueName, multiplierName, inverseLuminanceName;
    std::int32_t filterNames[16];
    std::uint8_t historyReady, measured[4], paddinga5[3];
    std::int32_t historyIndex;
    std::int32_t thresholdName, bloomName;
    std::int32_t shader; //+b4, shader name ID for00653b4c
    std::int32_t tonemappingName, bloomSourceName;
    std::int32_t currentAdaptation;
    std::uint8_t useAdaptation;
    std::uint8_t fieldc5; //00571f5c reads the same canonical HDR owner
    std::uint8_t fieldc6; //0042e644 background suppression, same HDR owner
    std::uint8_t paddingc7;
    dagor_native::dx9::Texture2DRecord* textures[27]; //+c8..130
    std::int32_t textureIds[27]; //+134..19c
    NativeGameShaderMaterial* materials[6]; //+1a0..1b4, native references
    NativeGameShaderMesh* meshes[6]; //+1b8..1cc, native mesh lifetime
};
// Required native render calls. Their Engine adapters must use the existing
// Engine owners; the game does not install dummy rendering callbacks.
void DrawGameBackground(); //0042e6dc
void __fastcall DrawGameWorld(std::int32_t vertexThreshold); //004357bc, ECX threshold
void DrawGameRoadGeometry(); //0046158c
void EngineRenderCall0069fcd0();
void EngineBeginRenderCall0064d138();
void EngineEndRenderCall0064d7ec();
std::uint32_t EngineHdrTextureFlags00657188(const NativeGameHdrTextureOwner*);
void __fastcall DrawGameHdrDiagnostics(NativeGameHdrTextureOwner*); //006586d4
void EngineDrawDebugSphere0067eb70(float x, float y, float z, float radius, std::uint32_t color);
NativeScoreVector* __fastcall ReplayVehicleRoadPosition(NativeScoreVector*, NativeScoreVehicle*,
    std::int32_t); //00509bbc,RET04
}
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, floatingPoint) == 0x39);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, filterNames) == 0x60);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, historyReady) == 0xa0);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, historyIndex) == 0xa8);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, shader) == 0xb4);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, fieldc5) == 0xc5);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, fieldc6) == 0xc6);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, textures) == 0xc8);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, textureIds) == 0x134);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, materials) == 0x1a0);
static_assert(offsetof(lrc::game::NativeGameHdrTextureOwner, meshes) == 0x1b8);
static_assert(sizeof(lrc::game::NativeGameHdrTextureOwner) == 0x1d0);
