#pragma once
#include "native_dx9.h"
namespace dagor_native::dx9 {
// Relocated globals used by the original fixed-function state entrypoints.
// This is an explicit context, not a guessed binary Driver3d structure.
struct RenderStateContext {
    RenderContext* render=nullptr;
    std::uint32_t caps7564=0,caps75dc=0; // original Dagor capability words, not D3DCAPS9
    std::uint32_t multisampleType=0;    // 9B7F04
    std::uint32_t pointScaleA=0,pointScaleB=0,pointScaleC=0; // 92F230/9B7F6C/9B7F70
    std::uint32_t pointSize=0,pointSizeMin=0,pointSizeMax=0;  // 92F234/238/23C
    std::uint32_t cullMode=1;           // 9B7EB0, requested mode before flip
    std::uint8_t flipCull=0;            // 9B7EB4
    std::uint8_t lighting=0,normalizeNormals=0,clipping=0; // 9B7F5C/60/64
    std::uint8_t fogPipeline=0,fogMode=0; // 9B7F8C/90
    std::uint32_t clipPlaneMask=0;      // 9B7E90
    ClipPlane9* clipPlanes=nullptr;     // relocated 9B7740, caller-valid indices
    std::int32_t lightCapacity=0,lightCount=0; // 9B7F4C/50
    std::uint32_t* enabledLights=nullptr;     // 9B7F54
    BufferAllocator lightAllocator;          // 9B7F58
    std::uint32_t caps7560=0,caps75e4=0; // Dagor flags and maximum point-size bits
    std::uint8_t capability7f74=0,capability7f78=0,capability7f7c=0;
    std::uint8_t capability7f80=0,capability7f84=0,capability7f88=0;
};
bool SetPointSprites(RenderStateContext&,std::uint32_t); // 007E3CFC
bool SetPointScale(RenderStateContext&,std::uint32_t aBits,std::uint32_t bBits,std::uint32_t cBits); // 007E3D48
bool EnablePointScale(RenderStateContext&,std::uint32_t); // 007E3E70
bool SetPointSize(RenderStateContext&,std::uint32_t floatBits); // 007E3EBC
bool SetPointSizeMin(RenderStateContext&,std::uint32_t floatBits); // 007E3F10
bool SetPointSizeMax(RenderStateContext&,std::uint32_t floatBits); // 007E3F64
bool SetMultisampleAntialias(RenderStateContext&,std::uint32_t); // 007E3FB8
std::uint32_t GetMultisampleAntialias(RenderStateContext&); // 007E4014
bool SetFogColor(RenderStateContext&,std::uint32_t); // 007E450C
bool SetFogMode(RenderStateContext&,std::uint32_t); // 007E4554
bool SetFogRange(RenderStateContext&,std::uint32_t startBits,std::uint32_t endBits); // 007E45F4
bool SetFogDensity(RenderStateContext&,std::uint32_t floatBits); // 007E4678
bool EnableRangeFog(RenderStateContext&,std::uint32_t); // 007E46C0
bool EnableAlphaBlend(RenderStateContext&,std::uint32_t); // 007E4708
bool SetAlphaBlend(RenderStateContext&,std::uint32_t source,std::uint32_t destination); // 007E4750
bool EnableSeparateAlphaBlend(RenderStateContext&,std::uint8_t); // 007E4814
bool SetSeparateAlphaBlend(RenderStateContext&,std::uint32_t source,std::uint32_t destination); // 007E4864
bool EnableAlphaTest(RenderStateContext&,std::uint32_t); // 007E4930
bool SetAlphaTest(RenderStateContext&,std::uint32_t function,std::uint32_t reference); // 007E4978
bool SetAlphaFunction(RenderStateContext&,std::uint32_t); // 007E4A3C
bool SetCullMode(RenderStateContext&,std::uint32_t); // 007E4A84
bool SetCullFlipped(RenderStateContext&,std::uint32_t); // 007E4AF8
bool ToggleCullFlipped(RenderStateContext&); // 007E4B38
std::uint8_t GetCullFlipped(const RenderStateContext&); // 007E4B6C
bool EnableDepth(RenderStateContext&,std::uint32_t); // 007E4B74
bool EnableDepthWrite(RenderStateContext&,std::uint32_t); // 007E4BDC
bool SetDepthFunction(RenderStateContext&,std::uint32_t); // 007E4C24
bool SetDepthBias(RenderStateContext&,std::uint32_t floatBits); // 007E4C6C
bool SetSlopeDepthBias(RenderStateContext&,std::uint32_t floatBits); // 007E4CB8
bool EnableStencil(RenderStateContext&,std::uint32_t); // 007E4D14
bool SetStencilTestMask(RenderStateContext&,std::uint32_t function,std::uint32_t reference,std::uint32_t mask); // 007E4D5C
bool SetStencilTest(RenderStateContext&,std::uint32_t function,std::uint32_t reference); // 007E4E60
bool SetStencilWriteMask(RenderStateContext&,std::uint32_t); // 007E4F24
bool SetStencilOperations(RenderStateContext&,std::uint32_t fail,std::uint32_t zfail,std::uint32_t pass); // 007E5FEC
bool EnableSpecular(RenderStateContext&,std::uint32_t); // 007E5688
bool EnableLighting(RenderStateContext&,std::uint32_t); // 007E56D0
bool EnableClipping(RenderStateContext&,std::uint32_t); // 007E5730
bool SetAmbientLight(RenderStateContext&,std::uint32_t); // 007E5790
bool SetClipPlaneMask(RenderStateContext&,std::uint32_t); // 007E5BFC
bool EnableNormalizeNormals(RenderStateContext&,std::uint32_t); // 007E5C50
bool SetWireframe(RenderStateContext&,std::uint32_t); // 007E5CB0
bool SetColorWriteMask(RenderStateContext&,std::uint32_t); // 007E5D08
bool SetLight(RenderStateContext&,std::uint32_t index,const Light9*); // 007E57DC
bool GetLight(RenderStateContext&,std::uint32_t index,Light9*); // 007E5828
bool EnableLight(RenderStateContext&,std::uint32_t index,std::int32_t enabled); // 007E5898
bool GetLightEnabled(RenderStateContext&,std::uint32_t index,std::int32_t*); // 007E5A2C
std::int32_t CopyEnabledLights(const RenderStateContext&,std::uint32_t* output,
    std::int32_t capacity); // 007E5A78
bool SetMaterial(RenderStateContext&,const Material9*); // 007E5AC8
bool SetClipPlane(RenderStateContext&,std::uint32_t index,const ClipPlane9*); // 007E5B10
bool GetClipPlane(RenderStateContext&,std::uint32_t index,ClipPlane9*); // 007E5BA4
bool GetGammaRamp(RenderStateContext&,std::uint16_t* red,std::uint16_t* green,std::uint16_t* blue); // 007E5D54
bool SetGammaRamp(RenderStateContext&,const std::uint16_t* red,const std::uint16_t* green,const std::uint16_t* blue); // 007E5DC4
bool SetFogPipeline(RenderStateContext&,std::uint32_t); // 007E403C: 0=off,1=vertex,2=table
bool SetVertexColorMaterialSource(RenderStateContext&,std::uint32_t); // 007E4F6C
void InitializeStateCapabilities(RenderStateContext&); // 007E60B4
} // namespace dagor_native::dx9
