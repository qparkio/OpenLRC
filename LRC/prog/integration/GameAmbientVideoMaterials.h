#pragma once
#include "GameVideoPlayer.h"
#include "game/GameGarageVisualServices.h"
#include "recovery/managed_textures.h"
#include "include/native_shader_names.h"

namespace lrc::game {
struct NativeGameAmbientVideoMaterialState { //0092a530..0092a54f, eight native words
    std::uint8_t enabled;
    std::uint8_t untouched01[3];
    dagor_native::dx9::Texture2DRecord* currentTexture; //+04
    std::int32_t heldTextureId; //+08, initial-1
    std::int32_t shaderTextureSlot; //+0c, initial-1
    NativeGameVideo* video; //+10, common codec interface only
    float elapsed, interval; //+14/+18
    std::uint8_t waiting, playing, suppressed, untouched1f; //+1c..1f
};
struct GameAmbientVideoMaterialState {
    NativeGameAmbientVideoMaterialState& playback; //0092a530
    ScoreNativeTable<NativeGarageShaderMaterial*>& materials; //00930220
};
class GameAmbientVideoMaterialServices {
public:
    GameAmbientVideoMaterialServices(GameAmbientVideoMaterialState state,
        resources::ManagedTextureManager& textures, dagor_native::shaders::ShaderNameRegistry& names) noexcept
        : state(state), textures(textures), names(names) {}
    ~GameAmbientVideoMaterialServices();
    void Activate();
    void Deactivate() noexcept;
    static GameAmbientVideoMaterialServices& Required();
    GameAmbientVideoMaterialState state;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderNameRegistry& names; //same00934548,Find00646b18 does not intern a new name
};
void InitializeGameAmbientVideoMaterials(); //00410104,resources/game/screenvideo.blk
void CollectGameAmbientVideoMaterials(); //004102c8,only shader class"trivial"
void __stdcall AdvanceGameAmbientVideoMaterials(float); //0040fbf8,RET4
void ShutdownGameAmbientVideoMaterials(); //0040fe78
}
static_assert(sizeof(lrc::game::NativeGameAmbientVideoMaterialState) == 0x20);
static_assert(offsetof(lrc::game::NativeGameAmbientVideoMaterialState, video) == 0x10);
static_assert(offsetof(lrc::game::NativeGameAmbientVideoMaterialState, waiting) == 0x1c);
