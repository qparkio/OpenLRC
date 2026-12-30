#pragma once
#include "integration/GameShaderMeshBridge.h"

namespace lrc::game::effect {
// Shared geometry for full-screen post-processing. Each built mesh keeps
// its own shader and buffer references beyond the lifetime of the quad.
class ScreenQuad {
    NativeGameMeshPacking geometry{};

  public:
    enum class Layout { Hdr, MotionBlur };
    explicit ScreenQuad(Layout layout = Layout::Hdr);
    ~ScreenQuad();
    ScreenQuad(const ScreenQuad&) = delete;
    ScreenQuad& operator=(const ScreenQuad&) = delete;
    NativeGameShaderMesh* build(NativeGameShaderMaterial*, const char* label);
};
NativeGameShaderMaterial* createMaterial(const char* shaderClass);
void destroyMesh(NativeGameShaderMesh*);
void drawMesh(NativeGameShaderMesh*);
} // namespace lrc::game::effect
