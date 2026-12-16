#pragma once

#include "recovery/game_resource_factories.h"
#include "recovery/dtx_loader.h"
#include <memory>

namespace dagor_native::textures { struct DxtEncoderRuntime; }
namespace lrc::resources { class ManagedTextureManager; class ManagedTextureFactory; }
namespace lrc::game {
class GameProcessFoundation;
class GameProcessVideo;

// Composition of the recovered006BF36C Texture factory and0070CA6C DTX
// loader with the process's actual DX9 dispatch and managed texture registry.
// Resource handles are signed managed texture IDs in the original32-bit word,
// including FFFFFFFF. They are never DObject pointers or COM texture pointers.
class GameProcessTextureResources final {
public:
    GameProcessTextureResources(GameProcessFoundation&, resources::GameResources&,
        GameProcessVideo&, resources::ManagedTextureManager&,
        dagor_native::textures::DxtEncoderRuntime&, resources::ResourceLoadingRuntime&);
    ~GameProcessTextureResources();
    GameProcessTextureResources(const GameProcessTextureResources&) = delete;
    GameProcessTextureResources& operator=(const GameProcessTextureResources&) = delete;
    void Register(); //006BF36C; requires the genuine initialized device
    resources::TextureResourceFactory& Factory() noexcept;
    resources::ManagedTextureFactory& PlaceholderFactory() noexcept; //009A2280
    //The legacy filename factories borrow this same DTX/HDR decoder and its
    //loading/quality settings. This accessor does not initialize a device.
    textures::DtxRuntime& DecodingRuntime() noexcept;
    std::int32_t AcquireId(std::int32_t resourceId); //006BEE98, no additional ref
    void FreeUnused(); //006BEF0C, original manager refs govern lifetime
    void Shutdown(); //after all material/scene borrowers; before movie registry
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
