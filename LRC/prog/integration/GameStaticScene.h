#pragma once
#include "GameApplicationSceneLoading.h"

namespace lrc::game {
struct StaticSceneOptions {
    bool skipMaterials = false;
    // The game registers texture names in the legacy texture cache. Offline
    // readers can keep the indices local to this file.
    std::uint16_t (*textureId)(const char*) = nullptr;
};

// The returned DAG root owns every borrowed node, mesh, material and key table.
NativeGameSectorNode* ReadStaticScene(foundation::ByteInput&, std::int32_t size,
                                      StaticSceneOptions options = {});
void ReleaseStaticScene(NativeGameSectorNode*) noexcept;
void ReplaceStaticScene(NativeGameSectorTree&, NativeGameSectorNode* root) noexcept;
const char* StaticSceneKeyLabel(const NativeGameSectorNode* root, int id) noexcept;
const char* StaticSceneTextureName(const NativeGameSectorNode* root, int index) noexcept;
// Absolute time in DAG ticks. Re-evaluates descendants, including static children.
void SampleStaticScene(NativeGameSectorNode* root, std::int32_t time);
}
