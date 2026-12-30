#pragma once
#include "GamePortalVisibility.h"
#include "GameProcessFoundation.h"
#include "GameRenderBatch.h"
#include "game/GameCubemap.h"
#include "recovery/managed_textures.h"

namespace lrc::game {
// Fourth argument of original binary-dump ExtraBlock435580. It maps the
// serialized indices to the existing managed texture IDs; it is not a size.
struct NativeSceneFlareTextureMap {
    const std::int32_t* entries;
    std::int32_t count;
};
struct NativeGameSceneFlare {
    NativeScoreVector direction; //+00
    NativeScoreVector position; //+0c
    float inverseFadeTime; //+18
    float nearSize; //+1c
    float farSize; //+20
    float maximumDistance; //+24
    float fadeDistance; //+28
    float positionOffset; //+2c
    float minimumAngleCosine; //+30
    float maximumAngleCosine; //+34
    float blinkPeriod; //+38
    float blinkMultiplier; //+3c
    float blinkBias; //+40
    std::uint8_t randomBlink; //+44, stream reads one byte
    std::uint8_t untouched45[3];
    std::uint32_t color; //+48
    std::int32_t textureId; //+4c
    std::uint32_t nameIndex; //+50
    resources::RawTexture texture; //+54, same ManagedTextureManager
    NativeGamePortalVisibilityTag* visibility; //+58, owned allocation8
};
struct NativeGameSceneFlares {
    ScoreNativeTable<NativeGameSceneFlare> records; //+00, captured score allocator
    ScoreNativeTable<NativeScoreString> names; //+10, captured required default allocator
    float time; //+20, signed FILD of the original clock word
    dagor_native::dx9::VertexBufferRecord* vertices; //+24
    dagor_native::dx9::IndexBufferRecord* indices; //+28
};
struct NativeGameSceneFlareState {
    NativeGameSceneFlares*& primary; //009a1534
    NativeGameSceneFlares*& secondary; //009a1538
    NativeGameCamera& camera; //009799c0, same view/inverse matrix as reflections
    dagor_native::dx9::MatrixTransform& world; //009786e0
    dagor_native::dx9::InitializingDriver*& driver; //009b560c, same process video driver
    std::uint32_t& fogPipeline; //00979a30, same GameRenderBatchState cell
    std::uint8_t& swapRedBlue; //009b5610, same driver/debugdrawing color mode
};
class GameSceneFlareServices {
public:
    GameSceneFlareServices(NativeGameSceneFlareState,GameProcessFoundation&,
        resources::ManagedTextureManager&,GamePortalVisibilityServices&) noexcept;
    ~GameSceneFlareServices();
    void Activate();
    void Deactivate() noexcept;
    static GameSceneFlareServices& Required();
    NativeGameSceneFlareState state;
    GameProcessFoundation& process;
    resources::ManagedTextureManager& textures;
    GamePortalVisibilityServices& visibility;
};
std::uint32_t __fastcall LoadNativeGameSceneFlares(NativeCameraInput*,
    const NativeSceneFlareTextureMap*); //006a1fd4,ECX/EDX,RET0
std::uint32_t LoadGameSceneFlares(foundation::ByteInput&,const NativeSceneFlareTextureMap&);
void __fastcall ConfigureGameSceneFlares(const foundation::IniSection*); //006a1544,RET0
void __fastcall RebuildGameSceneFlareBuffers(NativeGameSceneFlares*); //006a0688,RET0
void __fastcall DestroyGameSceneFlares(NativeGameSceneFlares*,void*,std::uint32_t); //0069fb1c,RET04
void ClearGameSceneFlares(); //006a088c, both original owners
void DrawGameSceneFlares(); //0069fcd0, primary owner009a1534
void DrawGameReflectionFlares(); //006a31f8, secondary owner009a1538
}
static_assert(sizeof(lrc::game::NativeSceneFlareTextureMap)==8);
static_assert(sizeof(lrc::game::NativeGameSceneFlare)==0x5c);
static_assert(offsetof(lrc::game::NativeGameSceneFlare,color)==0x48);
static_assert(offsetof(lrc::game::NativeGameSceneFlare,textureId)==0x4c);
static_assert(offsetof(lrc::game::NativeGameSceneFlare,texture)==0x54);
static_assert(offsetof(lrc::game::NativeGameSceneFlare,visibility)==0x58);
static_assert(sizeof(lrc::game::NativeGameSceneFlares)==0x2c);
static_assert(offsetof(lrc::game::NativeGameSceneFlares,names)==0x10);
static_assert(offsetof(lrc::game::NativeGameSceneFlares,time)==0x20);
static_assert(offsetof(lrc::game::NativeGameSceneFlares,vertices)==0x24);
