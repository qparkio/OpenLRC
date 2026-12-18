#pragma once
#include <type_traits>
#include "integration/GameProcessModelSceneRenderer.h"
#include "RaceSceneModels.h"
#include "RaceShaderParameters.h"

namespace {
namespace race_models {
using Instance = NativeActorSceneInstance;

template<class Source>
void setLighting(const Source& light) {
    std::uint32_t harmonics[9][4], direction[4];
    if constexpr (std::is_same_v<Source, NativeActorSceneInstanceNode>)
        lrc::game::ReadNativeModelSceneLighting(light, harmonics, direction);
    else
        lrc::game::ReadNativeModelLighting(light, harmonics, direction);
    const auto& ids = raceScene.get<std::int32_t[9], 0x30>();
    for (int i = 0; i < 9; ++i) setRaceShaderVector(ids[i], harmonics[i]);
    setRaceShaderVector(raceScene.get<int, 0x54>(), direction);
}

void setWorld(const NativeScoreTransform& world) {
    dagor_native::shaders::ShaderAffineMatrix matrix;
    std::memcpy(&matrix, world.columns, sizeof matrix);
    setRaceWorldTransform(&matrix);
}

void renderGroup(NativeGarageSceneLod& group, Instance* instance, bool first, bool second) {
    for (int i = 0; i < group.nodes.count; ++i) {
        auto& entry = group.nodes.entries[i];
        if (entry.excluded || !entry.node) continue;
        auto* geometry = reinterpret_cast<mesh::Passes<mesh::Geometry>*>(entry.node->mesh);
        if (!geometry) throw std::runtime_error("Vehicle scene node has no mesh");
        if (first) renderFirstPass(geometry);
        if (second) renderSecondPass(geometry);
    }
    for (int i = 0; i < group.secondaryNodes.count; ++i) {
        auto& entry = group.secondaryNodes.entries[i];
        if (entry.excluded || !entry.node) continue;
        auto* morph = reinterpret_cast<mesh::DynamicMesh*>(entry.node->mesh);
        if (!morph) throw std::runtime_error("Vehicle scene node has no morph mesh");
        updateDynamicParameters(morph, nullptr, instance);
        if (first) renderDynamicFirst(morph);
        if (second) renderDynamicSecond(morph);
    }
}

void renderSkins(Scene& scene, Instance* instance, bool first, bool second) {
    using Skin = lrc::game::NativeSkinnedShaderMesh;
    using Prepare = void (__thiscall*)(Skin*, Instance*);
    using Draw = void (__thiscall*)(Skin*);
    for (int i = 0; i < scene.auxiliary.count; ++i) {
        auto* node = reinterpret_cast<lrc::game::NativeCarModelSkinnedNode*>(scene.auxiliary.entries[i]);
        if (!node || !node->mesh) continue;
        auto* skin = node->mesh;
        guiMethod<Prepare>(skin, 0x14)(skin, instance);
        setLighting(*instance->methods->presentation(instance));
        if (first) guiMethod<Draw>(skin, 0xc)(skin);
        if (second) guiMethod<Draw>(skin, 0x10)(skin);
    }
}

// 0068a290 and 0068a7e8. Transparent instances run both passes during
// the second submission. Bounds activate once per instance submission.
template<bool Second>
void __fastcall submitScene(Scene* scene, void*, Instance* instance, float opacity) {
    const bool transparent = !(opacity >= 1);
    if (!Second && transparent) return;
    auto setOpacity = [&] { setRaceShaderReal(raceScene.get<int, 0x2c>(), nullptr, opacity); };
    setOpacity();
    bool active = false;
    for (int i = 0; i < scene->groups.count; ++i) {
        auto& group = scene->groups.entries[i];
        const auto id = group.transformIndex;
        if (!instance->nodes || id < 0 || id >= instance->nodeCount)
            throw std::runtime_error("Invalid vehicle scene transform index");
        const auto& world = *instance->methods->localMatrix(instance, id);
        if (!Second && !active) active = lrc::game::BeginModelSceneBounds(group, *instance, world);

        const auto& node = instance->nodes[id];
        if (instance->methods->nodeMatrix(instance, id) != &node.world)
            throw std::runtime_error("Vehicle scene lighting belongs to another node");
        setLighting(node);
        setWorld(world);
        if (Second && transparent && !active)
            active = lrc::game::BeginModelSceneBounds(group, *instance, world);
        renderGroup(group, instance, !Second || transparent, Second);
    }
    if (!Second) setOpacity();
    setWorld(raceWorldTransform.get<NativeScoreTransform, 0xe8>());
    renderSkins(*scene, instance, !Second || transparent, Second);
    if (active) instance->methods->flag08(instance, 1);
}
} // namespace race_models
} // namespace
