#pragma once
#include "game/GameGarageVisualServices.h"

struct NativeActorSceneRenderOwner;

namespace lrc::game {
struct NativeGameSceneShadowRenderer;
struct NativeGameSceneShadowGroup;
struct NativeGameSceneShadowGeometryCache;
struct NativeGameSceneShadowTree;
//Borrowed ShaderScene/SceneObject prefixes read by004102c8 and0043954c.
//These belong to the real loader's scene payload. The semantic Engine
//StreamingScene(bool) is never reinterpreted as either native record.
struct NativeGameShaderSceneObject {
    NativeGarageMesh* mesh; //+00,mesh's first Tab supplies32-byte material records
    std::uint8_t unknown04[0x40];
    NativeActorSceneRenderOwner* renderer; //+44,00660b3c
    std::uint8_t unknown48[4];
};
struct NativeGameShaderScene {
    const void* methods; //+00
    ScoreNativeTable<NativeGameShaderSceneObject> objects; //+04,count+08
    ScoreNativeTable<void*> lightmaps; //+14,count+18
    std::uint8_t unknown24[0x18];
    NativeGameSceneShadowRenderer* shadowRenderer; //+3c, shared native renderer
    ScoreNativeTable<NativeGameSceneShadowGroup*> shadowGroups; //+40
    std::uint8_t unknown50[0x10];
    ScoreNativeTable<NativeGameSceneShadowGeometryCache*> shadowGeometry; //+60
    std::uint8_t unknown70[4];
    NativeGameSceneShadowTree* shadowTree; //+74, bounds and four children
    std::int32_t shadowTreeDepth; //+78, leaves when depth==1
};
}
static_assert(sizeof(lrc::game::NativeGameShaderSceneObject)==0x4c);
static_assert(offsetof(lrc::game::NativeGameShaderSceneObject,renderer)==0x44);
static_assert(offsetof(lrc::game::NativeGameShaderScene,objects)==4);
static_assert(offsetof(lrc::game::NativeGameShaderScene,lightmaps)==0x14);
static_assert(offsetof(lrc::game::NativeGameShaderScene,shadowRenderer)==0x3c);
static_assert(offsetof(lrc::game::NativeGameShaderScene,shadowGroups)==0x40);
static_assert(offsetof(lrc::game::NativeGameShaderScene,shadowGeometry)==0x60);
static_assert(offsetof(lrc::game::NativeGameShaderScene,shadowTree)==0x74);
static_assert(offsetof(lrc::game::NativeGameShaderScene,shadowTreeDepth)==0x78);
