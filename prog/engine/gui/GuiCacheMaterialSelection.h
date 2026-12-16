#pragma once
#include "GuiCachePools.h"

namespace dagor_native::shaders {
class ShaderMaterial;
}

namespace lrc::gui {

struct GuiCacheMaterialSelectionState {
    dagor_native::shaders::ShaderMaterial*& material;
    GuiCachePools pools;
    foundation::RawStorage& batches;
    std::int32_t& blendId;
    std::int32_t& textureId;
    std::int32_t& enabledId;
};

// Native String result owner from virtual +84; not a host std::string ABI.
struct GuiMaterialDescription {
    foundation::RawStorage text;
    foundation::ContainerAllocator* allocator = nullptr;
};

// Explicit virtual/render providers, not native/host vtable equivalence.
// Providers may mutate borrowed globals; lifetimes and spans must stay valid.
// Nonvirtual AddRef/Release call the actual semantic DObject implementations.
struct GuiCacheMaterialSelectionBindings {
    void* context;
    void (*setInt)(void*, dagor_native::shaders::ShaderMaterial*,
        std::int32_t, std::int32_t); // +34
    void (*setTexture)(void*, dagor_native::shaders::ShaderMaterial*,
        std::int32_t, std::int32_t); // +40
    void (*flush)(void*, GuiCachedGeometry*); // 0064E148
    bool (*matchChannels)(void*, dagor_native::shaders::ShaderMaterial*,
        const void*, const dagor_native::shaders::ShaderVertexChannel*,
        std::int32_t); // +60
    dagor_native::shaders::ShaderElement* (*acquireElement)(void*,
        dagor_native::shaders::ShaderMaterial*, const void*,
        const void*, const void*); // +5C
    void (*describe)(void*, dagor_native::shaders::ShaderMaterial*,
        GuiMaterialDescription&); // +84
    void (*diagnostic)(void*, std::uint32_t, std::int32_t); // 0079455C
    void (*fatal)(void*, std::uint32_t, const char*); // 0079429C, may return
    void (*setElement)(void*, GuiCachedGeometry*,
        dagor_native::shaders::ShaderElement*); // 0064E0AC
};

// 00612078, full 601-byte entry. Changed requested material must be nonnull:
// native unconditionally dereferences current's vtable after transferring refs.
// Valid spans/lifetimes are required. Local reference/description owner cleanup
// follows the recovered EH map; native exception transport remains unverified.
void SelectGuiCacheMaterial(GuiCacheMaterialSelectionState,
    const GuiCacheMaterialSelectionBindings&,
    dagor_native::shaders::ShaderMaterial* requested);

} // namespace lrc::gui
