#pragma once
#include "native_dx9.h"
#include "../recovery/foundation_ini.h"

namespace dagor_native::dx9 {
// D3DCAPS9 wire layout; names follow the original D3D9 interface. Floating
// fields are retained as bits because this path only copies them.
struct ShaderCaps20 {std::uint32_t caps,dynamicFlowDepth,temporaryRegisters,staticFlowDepth;};
struct PixelShaderCaps20 {std::uint32_t caps,dynamicFlowDepth,temporaryRegisters,staticFlowDepth,instructionSlots;};
struct AdapterCaps9 {
    std::uint32_t deviceType,adapterOrdinal,caps,caps2,caps3,presentationIntervals,cursorCaps,deviceCaps;
    std::uint32_t primitiveMiscCaps,rasterCaps,depthCompareCaps,sourceBlendCaps,destinationBlendCaps,alphaCompareCaps;
    std::uint32_t shadeCaps,textureCaps,textureFilterCaps,cubeTextureFilterCaps,volumeTextureFilterCaps,textureAddressCaps,volumeTextureAddressCaps,lineCaps;
    std::uint32_t maxTextureWidth,maxTextureHeight,maxVolumeExtent,maxTextureRepeat,maxTextureAspectRatio,maxAnisotropy;
    std::uint32_t maxVertexWBits,guardBandLeftBits,guardBandTopBits,guardBandRightBits,guardBandBottomBits,extentsAdjustBits;
    std::uint32_t stencilCaps,fvfCaps,textureOperationCaps,maxTextureBlendStages,maxSimultaneousTextures,vertexProcessingCaps;
    std::uint32_t maxActiveLights,maxUserClipPlanes,maxVertexBlendMatrices,maxVertexBlendMatrixIndex,maxPointSizeBits;
    std::uint32_t maxPrimitiveCount,maxVertexIndex,maxStreams,maxStreamStride,vertexShaderVersion,maxVertexShaderConstants,pixelShaderVersion,pixelShader1xMaxValueBits;
    std::uint32_t deviceCaps2,maxNpatchTessellationLevelBits,reserved5,masterAdapterOrdinal,adapterOrdinalInGroup,numberOfAdaptersInGroup,declTypes,numSimultaneousRenderTargets,stretchRectFilterCaps;
    ShaderCaps20 vertexShader20;PixelShaderCaps20 pixelShader20;
    std::uint32_t vertexTextureFilterCaps,maxVertexShaderInstructionsExecuted,maxPixelShaderInstructionsExecuted,maxVertexShader30InstructionSlots,maxPixelShader30InstructionSlots;
};
static_assert(sizeof(AdapterCaps9)==0x130 && offsetof(AdapterCaps9,maxStreams)==0xbc);
static_assert(offsetof(AdapterCaps9,numSimultaneousRenderTargets)==0xf0);

// Exact 0088-byte engine capability record, original global009B7560. Flag
// words have a distinct Dagor encoding; they are not D3DCAPS9 bitmasks.
struct DriverCapabilities {
    std::uint32_t flags,flags2,depthCompareCaps,alphaCompareCaps,sourceBlendCaps,destinationBlendCaps,textureOperationCaps;
    std::uint32_t minTextureWidth,minTextureHeight,maxTextureWidth,maxTextureHeight,minCubeSize,maxCubeSize,minVolumeSize,maxVolumeSize,maxTextureAspectRatio;
    std::uint32_t textureCoordinateCount,maxTextureBlendStages,maxSimultaneousTextures,maxActiveLights,maxUserClipPlanes,maxStreams,maxStreamStride,maxVertexShaderConstants,vertexShaderVersion;
    std::uint32_t maxPrimitiveCount,maxVertexIndex,pixelCenterXBits,pixelCenterYBits,pixelShaderLevels,numSimultaneousRenderTargets,flags3,maxAnisotropy,maxPointSizeBits;
};
static_assert(sizeof(DriverCapabilities)==0x88 && offsetof(DriverCapabilities,flags3)==0x7c);
void ConvertAdapterCapabilities(DriverCapabilities&,const AdapterCaps9&,std::uint32_t stencilAvailable); //007FA8BC

struct AdapterGuid {std::uint32_t data1;std::uint16_t data2,data3;std::uint8_t data4[8];};
static_assert(sizeof(AdapterGuid)==16);
// Original accepts exactly35 chars, separators8/13/18, and substitutes zero
// for non-hex digits. This is deliberately not a standard GUID parser.
bool ParseAdapterGuid(const char*,AdapterGuid&); //007E2284, fastcallECX/EDX
struct DisplayMode9 {std::uint32_t width,height,refreshRate,format;};
struct alignas(8) AdapterIdentifier9 {
    char driver[512],description[512],deviceName[32];
    std::uint32_t driverVersionLow,driverVersionHigh,vendorId,deviceId,subsystemId,revision;
    AdapterGuid deviceIdentifier;std::uint32_t whqlLevel;
};
static_assert(offsetof(AdapterIdentifier9,deviceIdentifier)==0x438 && sizeof(AdapterIdentifier9)==0x450);
struct AdapterApi9;
struct AdapterApi9Methods {
    OpaqueMethod beforeAdapterCount[4];
    std::uint32_t (LRC_DX9_STDCALL* GetAdapterCount)(AdapterApi9*); //+10
    Result (LRC_DX9_STDCALL* GetAdapterIdentifier)(AdapterApi9*,std::uint32_t,std::uint32_t flags,AdapterIdentifier9*); //+14
    OpaqueMethod beforeDisplayMode[2];
    Result (LRC_DX9_STDCALL* GetAdapterDisplayMode)(AdapterApi9*,std::uint32_t,DisplayMode9*); //+20
    Result (LRC_DX9_STDCALL* CheckDeviceType)(AdapterApi9*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::int32_t); //+24
    OpaqueMethod beforeGetDeviceCaps[4];
    Result (LRC_DX9_STDCALL* GetDeviceCaps)(AdapterApi9*,std::uint32_t,std::uint32_t,AdapterCaps9*); //+38
};
struct AdapterApi9 {const AdapterApi9Methods* methods;};
#if defined(_MSC_VER)
#define LRC_ADAPTER_THISCALL __thiscall
#else
#define LRC_ADAPTER_THISCALL __attribute__((thiscall))
#endif
struct AdapterSelectionPolicy;
struct AdapterSelectionMethods {
    std::uint32_t (LRC_ADAPTER_THISCALL* Accept)(AdapterSelectionPolicy*,DriverCapabilities*);
    std::int32_t (LRC_ADAPTER_THISCALL* Compare)(AdapterSelectionPolicy*,DriverCapabilities* candidate,DriverCapabilities* selected);
};
struct AdapterSelectionPolicy {const AdapterSelectionMethods* methods;};
enum class AdapterFailure:std::uint32_t {DisplayMode,WindowedDeviceType,DeviceCapabilities,RejectedCapabilities,NoAdapter,AdapterIdentifier};
struct AdapterSelectionHost {
    void* context=nullptr;
    void (*sleep)(void*,std::uint32_t milliseconds)=nullptr; //required native Sleep boundary
    void (*report)(void*,AdapterFailure,Result,std::uint32_t sourceLine)=nullptr;
};
struct AdapterSelectionRuntime {
    AdapterApi9* api=nullptr; //009B7DC4; reloaded across callbacks
    std::uint8_t windowed=0; //009B7D94
    std::uint32_t deviceType=1; //0092F204
    std::int32_t selectedAdapter=-1; //0092F200
    DriverCapabilities capabilities{};
    AdapterGuid adapterGuid{}; //009B7EE4
    AdapterSelectionPolicy* policy=nullptr; //009B7EE0
    AdapterSelectionHost host;
};
bool SelectAdapter(AdapterSelectionRuntime&,AdapterSelectionPolicy*,const lrc::foundation::IniReader& configuration); //007E32E8
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(AdapterApi9Methods,GetDeviceCaps)==0x38);
#endif
} //namespace dagor_native::dx9
