#pragma once
#include "GameSceneShadowServices.h"
#include "GameProcessFoundation.h"
#include "include/native_dx9_buffer_dispatch.h"

namespace lrc::game::shadows {
namespace dx9 = dagor_native::dx9;
namespace sh = dagor_native::shaders;
using Caster = NativePhysicalSecondaryController;
using Group = NativeGameSceneShadowGroup;
using Bounds = NativePhysicalControllerBounds;
using Box = NativeScoreBoundingBox;
using Scene = NativeGameShaderScene;
using Tree = NativeGameSceneShadowTree;
using Source = NativeGameSceneShadowSourceGeometry;
using Geometry = NativeGameSceneShadowGeometry;
using Cache = NativeGameSceneShadowGeometryCache;
using Renderer = NativeGameSceneShadowRenderer;
inline GameSceneShadowServices& host() {
    return GameSceneShadowServices::Required();
}
inline constexpr const char* sourcePath = "../..\\prog/engine/Shaders\\Shadows.cpp";
void checkDriver(bool success, int line);
void clearGroups(ScoreNativeTable<Group*>& groups);
void eraseCache(ScoreNativeTable<Cache*>& caches, int index);
void renew(Cache& cache);
Cache* buildCache(Scene& scene, const Box& bounds);
} // namespace lrc::game::shadows
