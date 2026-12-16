#pragma once
#include "game/ScoreNativeStorage.h"
#include "game/GameCubemap.h"
#include "game/LadaGameMode.h"
#include "integration/GameGarageTextureCapture.h"
#include "integration/GameShaderMeshBridge.h"
#include "game/GameGaussianServices.h"
#include "integration/GameIniFiles.h"
#include "memory/MathCpuDispatch.h"
#include "recovery/foundation_lifecycle.h"
#include "recovery/managed_textures.h"
#include "include/native_shader_names.h"

namespace lrc::game {
struct NativeGameWaterRenderer;
struct NativePostFXPoint2 { float x,y; };
struct NativePostFXColor { float r,g,b,a; };
struct NativePostFXMaterial;
struct NativePostFXMaterialMethods {
    std::uintptr_t unknown00[13];
    std::uint32_t (__thiscall* setInteger)(NativePostFXMaterial*,std::int32_t,std::int32_t); //+34
    std::uintptr_t unused38;
    std::uint32_t (__thiscall* setVector)(NativePostFXMaterial*,std::int32_t,const NativePostFXColor*); //+3c
    std::uint32_t (__thiscall* setTexture)(NativePostFXMaterial*,std::int32_t,std::int32_t); //+40
};
struct NativePostFXMaterial { const NativePostFXMaterialMethods* methods; };
// Actual PostFX2Renderer allocation, 00428034. The constructor writes only
// methods, material, texture IDs and texture pointers; no value initialization.
struct NativeGamePostFXRenderer {
    const std::uintptr_t* methods;
    const std::uintptr_t* singletonMethods;
    std::int32_t variables[7]; //+08..20
    NativeScoreVector velocity; //+24
    float dt,motionCoefficient,planeZ; //+30/+34/+38
    NativePostFXPoint2 blurTime,blurSide; //+3c/+44
    float nitroCoefficient,nitroPlaneZ; //+4c/+50
    NativePostFXPoint2 nitroBlurTime,nitroBlurSide; //+54/+5c
    float maxBlurVelocity; //+64
    NativePostFXColor blendedColor,targetColor,regenerationColor; //+68/+78/+88
    float colorBlend; //+98
    dagor_native::dx9::Texture2DRecord* textures[4]; //+9c..a8
    std::int32_t textureIds[5]; //+ac..bc, final ID is the blur mask
    std::int32_t blurWidth,blurHeight; //+c0/+c4
    NativeGameShaderMesh* mesh; //+c8
    NativePostFXMaterial* material; //+cc, borrowed native material0xc4 prefix
    std::int32_t width,height; //+d0/+d4, sign-extended native texture dimensions
};
struct NativePostFXRenderModule {
    NativeGameRenderModule module; //0093073c
    NativeScoreVector previousCamera; //+14,00427a5c
};
using NativePostFXGaussian = NativeGameGaussianKernel; //same original0x1c owners
using NativePostFXTarget = ::NativeLadaGameMode; //same00931ec0; +04 is Current()
struct NativeGamePostFXState {
    NativeGamePostFXRenderer*& owner; //00930724
    std::uint8_t& initialized; //00930728
    NativeScoreString& filename; //0093072c
    NativePostFXRenderModule& module; //0093073c
    NativePostFXGaussian (&gaussian)[3]; //0093075c/778/794
    ScoreNativeTable<NativePostFXPoint2>& horizontalOffsets; //009307b0
    ScoreNativeTable<NativePostFXColor>& horizontalWeights; //009307c0
    ScoreNativeTable<NativePostFXPoint2>& verticalOffsets; //009307d0
    ScoreNativeTable<NativePostFXColor>& verticalWeights; //009307e0
    std::uint32_t (&tags)[33]; //009307f0..870
    std::uint32_t& instances; //00930874
    NativeGameCamera& camera; //009799c0, shared camera owner
    NativeGameHdrTextureOwner*& hdr; //00934dd4, shared HDR owner
    NativeGameWaterRenderer*& water; //00934e4c, same native0xd8 water owner
    NativePostFXTarget*& target; //00931ec0, shared render target owner
    std::uint8_t& restorePipeline; //009a1214
    std::uint8_t& reloadHdr; //009a1254
    NativeGamePostFXRenderer*& activeRenderer; //009a14a8
    NativeGameRenderModules& renderModules; //009a1488, same as scene and garage
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
    NativeGameMeshColorTransform& meshColorTransform; //00934788, same original identity callback
};
class GamePostFXServices {
public:
    GamePostFXServices(NativeGamePostFXState,GameFoundationBridge&,GameIniFiles&,
        resources::ManagedTextureManager&,dagor_native::shaders::ShaderNameRegistry&,
        math::MathDispatchProvider&,
        foundation::LifecycleExitRegistration) noexcept;
    ~GamePostFXServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePostFXServices& Required();
    NativeGamePostFXState state;
    GameFoundationBridge& foundation;
    GameIniFiles& files;
    resources::ManagedTextureManager& textures;
    dagor_native::shaders::ShaderNameRegistry& names;
    math::MathDispatchProvider& math;
    foundation::LifecycleExitRegistration exits;
};
void InitializeGamePostFXStatics(); //0042883c,captured allocators and CRT exits
NativeGamePostFXRenderer* RequiredGamePostFXRenderer(); //00428034
void __fastcall InitializeGamePostFX(foundation::IniReader&); //0042a128
void ReleaseGamePostFX(); //00427ca8
void ResetGamePostFX(); //00427f98,reload original filename after release
void __fastcall ActGamePostFX(NativePostFXRenderModule*,void*,std::int32_t elapsedMs); //00427a5c,RET04
void __fastcall RenderGamePostFX(NativeGamePostFXRenderer*,void*,std::uint32_t); //00428140,RET04
void __fastcall BuildGamePostFXGaussianSamples(ScoreNativeTable<NativePostFXPoint2>*,
    ScoreNativeTable<NativePostFXColor>*,std::int32_t count,float range,float radius,
    const NativePostFXPoint2* axis); //0042a23c,RET10
}
static_assert(sizeof(lrc::game::NativeGamePostFXRenderer)==0xd8);
static_assert(offsetof(lrc::game::NativeGamePostFXRenderer,textures)==0x9c);
static_assert(offsetof(lrc::game::NativeGamePostFXRenderer,mesh)==0xc8);
static_assert(offsetof(lrc::game::NativeGamePostFXRenderer,material)==0xcc);
static_assert(sizeof(lrc::game::NativePostFXRenderModule)==0x20);
static_assert(sizeof(lrc::game::NativePostFXGaussian)==0x1c);
