#pragma once
#include "ScoreNativeStorage.h"
#include "integration/GameFoundationBridge.h"
#include "include/native_dx9_blocks.h"
#include "include/native_dx9_initialization.h"
#include "include/renderer_image_codecs.h"
#include "include/native_video_module.h"
#include "recovery/dtx_files.h"
#include "memory/MathExponentAndRemainder.h"

namespace lrc::game {
struct NativeLegacyTextureAnimation {
    ScoreNativeTable<dagor_native::dx9::TextureResourceRecord*> frames; //+00
    ScoreNativeTable<std::int32_t> frameIndices; //+10,00713150 stores the loaded-texture index
    float framesPerSecond; //+20,constructor25
};
struct NativeLegacyMaterialTextureEntry {
    NativeLegacyTextureAnimation* animations[4]; //+00..0c
    std::int32_t references[4]; //+10..1c
};
struct NativeLegacyTextureFactory;
struct NativeLegacyTextureFactoryMethods {
    dagor_native::dx9::TextureResourceRecord* (__thiscall* load)(
        NativeLegacyTextureFactory*, const char*, std::uint8_t); //+00,RET08
    void (__thiscall* noOperation04)(NativeLegacyTextureFactory*); //004010c4,RET00
    void (__thiscall* noOperation08)(NativeLegacyTextureFactory*);
    void (__thiscall* noOperation0c)(NativeLegacyTextureFactory*);
    void (__thiscall* noOperation10)(NativeLegacyTextureFactory*);
};
struct NativeLegacyTextureFactory {
    const NativeLegacyTextureFactoryMethods* methods;
    std::uint32_t field04, field08; //copied from009b24c0/009b24c4 by00710194
};
struct NativeLegacyDdsTextureFactory : NativeLegacyTextureFactory {
    std::uint32_t flags, field10; //+0c/+10,00713808
};
struct NativeLegacyBumpTextureFactory : NativeLegacyTextureFactory {
    std::uint8_t pairedGradient; //+0c,constructor1;006973f4
    std::uint8_t unknown0d[3];
};
struct NativeLegacyMaterialTextureState {
    dagor_native::dx9::InitializingDriver*& driver; //same009b560c as the other renderer owners
    ScoreNativeTable<char*>& names; //009a2088..2094
    ScoreNativeTable<NativeLegacyMaterialTextureEntry>& cache; //009a14d0..14dc
    NativeLegacyTextureFactory*& factory3; //009a14e0
    NativeLegacyTextureFactory*& factory2; //009a14e4
    NativeLegacyTextureFactory*& factory1; //009a14e8
    NativeLegacyTextureFactory*& factory0; //009a14ec
    std::uint32_t& factoryField04; //009b24c0
    std::uint32_t& factoryField08; //009b24c4
    NativeScoreAllocator*& parserAllocator; //009b2f4c,00770e14 falls back to default28
    std::uint32_t (&grayScratch)[12]; //009b64f0..009b651c,007a491c mutable scratch
};
class GameLegacyMaterialTextureServices {
public:
    GameLegacyMaterialTextureServices(NativeLegacyMaterialTextureState, GameFoundationBridge&,
        dagor_native::dx9::RendererImageCodecs&, textures::DtxFileRuntime&,
        dagor_native::dx9::VideoModuleGlobals&, std::uint32_t& mathCpuClassification,
        math::MathErrorProvider&) noexcept;
    ~GameLegacyMaterialTextureServices();
    void Activate();
    void Deactivate() noexcept;
    static GameLegacyMaterialTextureServices& Required();
    NativeLegacyMaterialTextureState state;
    GameFoundationBridge& foundation;
    dagor_native::dx9::RendererImageCodecs& imageCodecs;
    textures::DtxFileRuntime& dtx;
    dagor_native::dx9::VideoModuleGlobals& video; //canonical anisotropy0092d178/textureQuality009a11e8
    std::uint32_t& mathCpuClassification; //canonical009b7508,007abef8 lazy dispatcher
    math::MathErrorProvider& mathErrors;
};
//Composition binding of the single canonical global words used by the source
//kernels. This helper is not an original game/Engine entrypoint.
void BindLegacyMaterialTextureNativeState(NativeLegacyMaterialTextureState&) noexcept;
void BindLegacyTextureScriptState(GameLegacyMaterialTextureServices&) noexcept;
const NativeLegacyTextureFactoryMethods& LegacyDdsTextureFactoryMethods() noexcept;
NativeScoreString* __fastcall ResolveLegacyTextureFilename(NativeScoreString*, const NativeScoreString*);
std::int32_t __fastcall AppendLegacyTextureBytes(NativeScoreString*, void*, const char*, std::int32_t);
std::uint16_t LegacyMaterialTextureId(const char*); //006f9d34
const char* LegacyMaterialTextureName(std::uint16_t); //006fa164
NativeLegacyTextureAnimation* AcquireLegacyMaterialTexture(std::uint16_t, std::int32_t kind,
    std::uint8_t fatalOnFailure); //00697e94,kind bounds are the native caller's contract
dagor_native::dx9::TextureResourceRecord* AcquireLegacyMaterialTexture2D(std::uint16_t,
    std::int32_t kind, std::uint8_t fatalOnFailure); //00697e58,type0 frame0 only
void ReleaseLegacyMaterialTexture(std::uint16_t, std::int32_t kind); //00698780
NativeLegacyTextureAnimation* LoadLegacyTextureAnimation(const char*, NativeLegacyTextureFactory*,
    std::uint8_t); //00710194
NativeLegacyTextureFactory* LegacyMaterialTextureFactory(std::int32_t kind); //00697e94 lazy owners
void DestroyLegacyTextureAnimation(NativeLegacyTextureAnimation*, std::uint32_t flags); //00697084
}
static_assert(sizeof(lrc::game::NativeLegacyTextureAnimation) == 0x24);
static_assert(offsetof(lrc::game::NativeLegacyTextureAnimation, frameIndices) == 0x10);
static_assert(sizeof(lrc::game::NativeLegacyMaterialTextureEntry) == 0x20);
static_assert(sizeof(lrc::game::NativeLegacyTextureFactory) == 0x0c);
static_assert(sizeof(lrc::game::NativeLegacyDdsTextureFactory) == 0x14);
static_assert(sizeof(lrc::game::NativeLegacyBumpTextureFactory) == 0x10);
static_assert(sizeof(lrc::game::NativeLegacyTextureFactoryMethods) == 0x14);
