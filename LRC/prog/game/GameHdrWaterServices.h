#pragma once
#include "GameRendererRoutines.h"
#include "integration/GameProcessFoundation.h"
#include "recovery/dtx_loader.h"

namespace lrc::game {
struct NativeGameWaterPoint2 { float x,y; };
struct NativeGameWaterRenderer {
    NativeScoreString waveTexture;
    NativeGameWaterPoint2 layerSizes[4],layerSpeeds[4];
    float color[3];
    std::uint8_t refraction,padding5d[3];
    float bigSphereRadius,bigSphereVisibility,smallSphereRadius,smallSphereVisibility;
    std::uint8_t linearSmallToBig,padding71[3];
    dagor_native::dx9::Texture2DRecord* reflection;
    std::int32_t reflectionId;
    dagor_native::dx9::Texture2DRecord* refractionTexture;
    std::int32_t refractionId,waveTextureId;
    std::int32_t textureNames[3],waveScaleNames[4],colorName,minimumReflectionName;
    float minimumReflection;
    std::int32_t reflectionWaveName;
    float reflectionWaveAmplitude;
    std::int32_t specularWaveName;
    float specularWaveAmplitude;
    std::uint8_t suppressed,active,alternate,paddingc3;
    NativeGameShaderMaterial* material;
    float surfaceHeight; //+c8:00658bb4 uses FLD, reflection plane height
    void* occlusionQuery; //+cc:driver commands3/4/5/6
    std::uint8_t queryPending,paddingd1[3];
    std::int32_t queryResult; //+d4:constructor-1, driver command5 result
};
//These are the sole original HDR shader scalar/scratch cells. Texture encoding
//and tone mapping remain in the existing DtxRuntime used by texture loading.
struct NativeGameHdrWaterState {
    float& maxEmission; //0092b5ec, initial1e10
    float (&adaptationValues)[4]; //0092b658..64, initial1
    float (&measuredValues)[4]; //0092b668..74, initial1
    char* diagnosticText; //00934980, borrowed process scratch
};
class GameHdrWaterServices {
public:
    GameHdrWaterServices(NativeGameHdrWaterState state,GameProcessFoundation& process,
        textures::DtxRuntime& textureSettings) noexcept
        :state(state),process(process),textureSettings(textureSettings) {}
    ~GameHdrWaterServices();
    void Activate();
    void Deactivate() noexcept;
    static GameHdrWaterServices& Required();
    NativeGameHdrWaterState state;
    GameProcessFoundation& process;
    textures::DtxRuntime& textureSettings;
};
NativeGameHdrTextureOwner* __fastcall ConstructGameHdr(NativeGameHdrTextureOwner*,void*,
    NativeScoreProfileBlock*,const std::uint8_t* forceEnabled); //00654914,RET08
void __fastcall DestroyGameHdr(NativeGameHdrTextureOwner*); //00654d04
void __fastcall DrawGameHdr(NativeGameHdrTextureOwner*,void*,NativeGameRenderModules*,
    dagor_native::dx9::Texture2DRecord* destination); //00655468,RET08
void __fastcall ResizeGameHdr(NativeGameHdrTextureOwner*,void*,std::int32_t,std::int32_t); //006588b0,RET08
void __fastcall CreateGameHdrResources(NativeGameHdrTextureOwner*); //0065569c
std::uint32_t __fastcall GameHdrTextureFlags(NativeGameHdrTextureOwner*); //0065719c
void __fastcall BeginGameHdrTextures(NativeGameHdrTextureOwner*); //006571b8
void __fastcall ComposeGameHdr(NativeGameHdrTextureOwner*,void*,
    dagor_native::dx9::Texture2DRecord* destination,std::int32_t x,std::int32_t y,
    std::int32_t width,std::int32_t height,float minimumZ,float maximumZ); //006571f8,RET1c
void __fastcall DrawGameHdrDiagnostics(NativeGameHdrTextureOwner*); //006586d4
NativeGameWaterRenderer* __fastcall ConstructGameWater(NativeGameWaterRenderer*,void*,
    NativeScoreProfileBlock*); //0065998c,RET04
void __fastcall DestroyGameWater(NativeGameWaterRenderer*); //00659864
void __fastcall CreateGameWaterTargets(NativeGameWaterRenderer*,void*,std::uint32_t hdrFlags); //006595b8,RET04
void __fastcall DrawGameWater(NativeGameWaterRenderer*,void*,NativeGameRenderModules*); //00658bb4,RET04
void __fastcall ReadGameWaterSpheres(NativeGameWaterRenderer*,void*,float*,float*,float*,float*,
    std::uint8_t*); //006589e0,RET14
void __fastcall BindGameWaterMaterial(NativeGameWaterRenderer*,void*,NativeGameShaderMaterial*); //00658a14,RET04
void __fastcall PrepareGameWater(NativeGameWaterRenderer*); //006594d8
void __fastcall BeginGameWater(NativeGameWaterRenderer*,void*,std::uint32_t unused,float surfaceHeight); //00659520,RET08
void __fastcall EndGameWater(NativeGameWaterRenderer*); //00659584
}
static_assert(sizeof(lrc::game::NativeGameWaterRenderer)==0xd8);
static_assert(offsetof(lrc::game::NativeGameWaterRenderer,layerSizes)==0x10);
static_assert(offsetof(lrc::game::NativeGameWaterRenderer,reflection)==0x74);
static_assert(offsetof(lrc::game::NativeGameWaterRenderer,material)==0xc4);
static_assert(offsetof(lrc::game::NativeGameWaterRenderer,surfaceHeight)==0xc8);
static_assert(offsetof(lrc::game::NativeGameWaterRenderer,occlusionQuery)==0xcc);
static_assert(offsetof(lrc::game::NativeGameWaterRenderer,queryPending)==0xd0);
