#pragma once
#include "GameShaderMaterialSource.h"
#include "Shaders/MaterialDescription.h"
#include "recovery/managed_textures.h"

namespace lrc::game {
class GameMaterialDescriptionServices {
public:
    GameMaterialDescriptionServices(GameFoundationBridge& foundation,
        resources::ManagedTextureManager& textures,
        dagor_native::shaders::MaterialClassRegistry& classes) noexcept
        : foundation(foundation), textures(textures), classes(classes) {}
    ~GameMaterialDescriptionServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMaterialDescriptionServices& Required();
    GameFoundationBridge& foundation;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::MaterialClassRegistry& classes;
};
// This serialized0x9c structure has the verified original layout. It does
// not carry the larger semantic ShaderMaterial or its DObject base.
void __fastcall ConstructGameMaterialDescription(
    dagor_native::shaders::MaterialDescription*, void*,
    dagor_native::shaders::MaterialShaderClass*, NativeGameMaterialSource*,
    std::uint8_t textureOption); //00652ad8,RET0c
dagor_native::shaders::MaterialShaderClass* __fastcall FindGameMaterialShaderClass(
    const char*); //00671f04
}
