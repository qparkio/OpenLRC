#include "../../include/native_dx9_adapter.h"
#include "LrcLog.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
std::uint32_t SignedMinimum(std::uint32_t a,std::uint32_t b){return static_cast<std::int32_t>(a)<static_cast<std::int32_t>(b)?a:b;}
unsigned HexDigit(unsigned c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:0;}
std::uint32_t Hex(const char* p,unsigned count){std::uint32_t result=0;for(unsigned i=0;i<count;++i)result=(result<<4)|HexDigit(static_cast<unsigned char>(p[i]));return result;}
bool Failure(AdapterSelectionRuntime& runtime,AdapterFailure failure,Result result,unsigned line){if(runtime.host.report)runtime.host.report(runtime.host.context,failure,result,line);return false;}
}

//007FA8BC. Original starts with memset(output,0,0x88). Signed dimensional
// minimum, zero-stream fallback16 and cumulative PS levels are intentional.
void ConvertAdapterCapabilities(DriverCapabilities& out,const AdapterCaps9& caps,std::uint32_t stencilAvailable) {
    out={};out.pixelCenterXBits=out.pixelCenterYBits=0x3f000000;
    out.depthCompareCaps=caps.depthCompareCaps;out.alphaCompareCaps=caps.alphaCompareCaps;
    out.sourceBlendCaps=caps.sourceBlendCaps;out.destinationBlendCaps=caps.destinationBlendCaps;out.textureOperationCaps=caps.textureOperationCaps;
    out.minTextureWidth=out.minTextureHeight=out.minCubeSize=out.minVolumeSize=1;
    out.maxTextureWidth=caps.maxTextureWidth;out.maxTextureHeight=caps.maxTextureHeight;
    out.maxCubeSize=SignedMinimum(caps.maxTextureWidth,caps.maxTextureHeight);
    out.maxVolumeSize=SignedMinimum(caps.maxTextureHeight,caps.maxVolumeExtent);
    out.maxTextureAspectRatio=caps.maxTextureAspectRatio;out.maxTextureBlendStages=caps.maxTextureBlendStages;
    out.maxSimultaneousTextures=caps.maxSimultaneousTextures;out.maxActiveLights=caps.maxActiveLights;
    out.textureCoordinateCount=caps.fvfCaps&0xffff;
    out.maxStreams=caps.maxStreams?caps.maxStreams:16;out.maxStreamStride=caps.maxStreamStride;
    out.maxVertexShaderConstants=caps.maxVertexShaderConstants;out.vertexShaderVersion=caps.vertexShaderVersion;
    const auto ps=caps.pixelShaderVersion&0xffff;
    out.pixelShaderLevels=ps>=0x200?15:ps>=0x104?7:ps>=0x103?3:ps>=0x101?1:0;
    out.maxPrimitiveCount=caps.maxPrimitiveCount;out.maxVertexIndex=caps.maxVertexIndex;out.numSimultaneousRenderTargets=caps.numSimultaneousRenderTargets;
    auto map=[](std::uint32_t source,std::uint32_t mask,std::uint32_t& target,std::uint32_t bit){if(source&mask)target|=bit;};
    map(caps.deviceCaps,0x10000,out.flags,0x4000000);
    map(caps.vertexProcessingCaps,0x10,out.flags,0x280000);map(caps.vertexProcessingCaps,8,out.flags,0x100000);
    if(stencilAvailable){
        const std::uint32_t source[]={0x80,0x40,0x10,8,0x20,1,4,2};
        for(unsigned i=0;i<8;++i)map(caps.stencilCaps,source[i],out.flags,0x800u<<i);
    }
    map(caps.rasterCaps,0x80,out.flags,0x800000);map(caps.rasterCaps,0x100,out.flags,0x1000000);map(caps.rasterCaps,0x10000,out.flags,0x2000000);
    out.maxPointSizeBits=caps.maxPointSizeBits;
    map(caps.fvfCaps,0x100000,out.flags3,8);map(caps.rasterCaps,0x40000,out.flags3,1);map(caps.rasterCaps,0x100000,out.flags3,2);map(caps.rasterCaps,0x200000,out.flags3,4);
    map(caps.rasterCaps,0x4000000,out.flags,4);map(caps.rasterCaps,0x2000000,out.flags2,0x200);map(caps.rasterCaps,0x8000,out.flags,1);
    map(caps.textureCaps,0x800,out.flags,0x40);map(caps.textureCaps,0x2000,out.flags,0x80);
    if(caps.textureCaps&0x20)out.maxTextureAspectRatio=1;
    map(caps.shadeCaps,0x4000,out.flags,0x10);map(caps.shadeCaps,0x200,out.flags,8);map(caps.textureCaps,0x4000,out.flags,0x20);
    map(caps.textureCaps,0x10000,out.flags2,4);map(caps.textureCaps,0x8000,out.flags2,0x80);map(caps.textureCaps,0x80,out.flags2,2);map(caps.textureCaps,0x100,out.flags2,0x40);
    if(!(caps.textureCaps&2))out.flags2|=0x40;
    map(caps.primitiveMiscCaps,0x400,out.flags,0x400000);map(caps.primitiveMiscCaps,0x80,out.flags2,0x100);map(caps.primitiveMiscCaps,0x20000,out.flags2,0x400);
    map(caps.textureAddressCaps,4,out.flags,0x100);map(caps.textureAddressCaps,2,out.flags,0x200);map(caps.textureAddressCaps,8,out.flags,0x400);map(caps.textureAddressCaps,1,out.flags,0x20000000);
    out.maxUserClipPlanes=caps.maxUserClipPlanes;
    map(caps.textureFilterCaps,0x2000200,out.flags,0x40000000);map(caps.textureFilterCaps,0x4000400,out.flags,0x80000000);map(caps.textureFilterCaps,0x20000,out.flags2,1);
    if(caps.textureFilterCaps&0x4000400)out.maxAnisotropy=caps.maxAnisotropy;
    map(caps.cubeTextureFilterCaps,0x2000200,out.flags3,0x10);map(caps.cubeTextureFilterCaps,0x4000400,out.flags3,0x40);map(caps.cubeTextureFilterCaps,0x20000,out.flags3,0x20);
    if(caps.cubeTextureFilterCaps&0x4000400)out.maxAnisotropy=caps.maxAnisotropy;
    map(caps.volumeTextureFilterCaps,0x2000200,out.flags3,0x80);map(caps.volumeTextureFilterCaps,0x4000400,out.flags3,0x200);map(caps.volumeTextureFilterCaps,0x20000,out.flags3,0x100);
    if(caps.volumeTextureFilterCaps&0x4000400)out.maxAnisotropy=caps.maxAnisotropy;
}

//007E2284. The installation's adapter_guid dialect contains three hyphens,
// not four. Invalid length/separators leave the caller's complete output intact.
bool ParseAdapterGuid(const char* text,AdapterGuid& out) {
    if(!text || std::strlen(text)!=35 || text[8]!='-' || text[13]!='-' || text[18]!='-')return false;
    out.data1=Hex(text,8);out.data2=static_cast<std::uint16_t>(Hex(text+9,4));out.data3=static_cast<std::uint16_t>(Hex(text+14,4));
    for(unsigned i=0;i<8;++i)out.data4[i]=static_cast<std::uint8_t>(Hex(text+19+i*2,2));
    return true;
}

//007E32E8. Actual INI getter and capability conversion compose this path;
// only Direct3D9, Sleep and the original caller's two policy methods are hosts.
bool SelectAdapter(AdapterSelectionRuntime& runtime,AdapterSelectionPolicy* policy,const lrc::foundation::IniReader& configuration) {
    runtime.host.sleep(runtime.host.context,100);
    runtime.policy=policy;runtime.selectedAdapter=-1;
    if(!runtime.deviceType) runtime.deviceType = 1;
    LrcLog("[DX9] SelectAdapter: windowed=%d, deviceType=%u\n", runtime.windowed, runtime.deviceType);
    if(runtime.windowed) {
        auto* api=runtime.api;const auto count=api->methods->GetAdapterCount(api);
        LrcLog("[DX9] Windowed mode scanning %u adapters...\n", count);
        for(std::uint32_t adapter=0;adapter<count;++adapter) {
            AdapterIdentifier9 ident{};
            api=runtime.api;
            auto idRes = api->methods->GetAdapterIdentifier(api, adapter, 0, &ident);
            DisplayMode9 mode{};
            api=runtime.api;
            if(api->methods->GetAdapterDisplayMode(api,adapter,&mode)!=0) {
                LrcLog("[DX9] Adapter %u GetAdapterDisplayMode failed\n", adapter);
                continue;
            }
            LrcLog("[DX9] Windowed adapter %u: '%s', mode %ux%u@%u format=%u\n", adapter, ident.description, mode.width, mode.height, mode.refreshRate, mode.format);
            api=runtime.api;auto result=api->methods->CheckDeviceType(api,adapter,runtime.deviceType,mode.format,mode.format,1);
            if(result!=0) {
                LrcLog("[DX9] Adapter %u CheckDeviceType(devType=%u, fmt=%u) failed with 0x%08X\n", adapter, runtime.deviceType, mode.format, result);
                continue;
            }
            AdapterCaps9 caps{};api=runtime.api;result=api->methods->GetDeviceCaps(api,adapter,runtime.deviceType,&caps);
            if(result!=0) {
                LrcLog("[DX9] Adapter %u GetDeviceCaps(devType=%u) failed with 0x%08X\n", adapter, runtime.deviceType, result);
                continue;
            }
            ConvertAdapterCapabilities(runtime.capabilities,caps,0xffffffff);
            if(runtime.policy && !runtime.policy->methods->Accept(runtime.policy,&runtime.capabilities)) {
                LrcLog("[DX9] Adapter %u policy rejected capabilities\n", adapter);
                continue;
            }
            LrcLog("[DX9] Windowed mode selected adapter %u successfully ('%s')\n", adapter, ident.description);
            runtime.selectedAdapter=static_cast<std::int32_t>(adapter);
            runtime.adapterGuid=ident.deviceIdentifier;
            return true;
        }
        LrcLog("[DX9 FAIL] No suitable adapter found for windowed mode!\n");
        return Failure(runtime,AdapterFailure::WindowedDeviceType,0,0x48);
    }
    if(ParseAdapterGuid(configuration.GetString("adapter_guid",nullptr),runtime.adapterGuid)) {
        auto* api=runtime.api;const auto count=api->methods->GetAdapterCount(api);
        for(std::uint32_t adapter=0;adapter<count;++adapter) {
            AdapterIdentifier9 identifier;api=runtime.api;
            if(api->methods->GetAdapterIdentifier(api,adapter,0,&identifier)!=0 || std::memcmp(&identifier.deviceIdentifier,&runtime.adapterGuid,16))continue;
            AdapterCaps9 caps;api=runtime.api;const auto result=api->methods->GetDeviceCaps(api,adapter,runtime.deviceType,&caps);
            if(result!=0)return Failure(runtime,AdapterFailure::DeviceCapabilities,result,0x62);
            ConvertAdapterCapabilities(runtime.capabilities,caps,0xffffffff);
            if(runtime.policy && !runtime.policy->methods->Accept(runtime.policy,&runtime.capabilities))return Failure(runtime,AdapterFailure::RejectedCapabilities,0,0x65);
            runtime.selectedAdapter=static_cast<std::int32_t>(adapter);return true;
        }
    }
    auto* api=runtime.api;const auto count=api->methods->GetAdapterCount(api);
    LrcLog("[DX9] Fullscreen mode scanning %u adapters...\n", count);
    for(std::uint32_t adapter=0;adapter<count;++adapter) {
        AdapterIdentifier9 ident{};
        api=runtime.api;
        auto idRes = api->methods->GetAdapterIdentifier(api, adapter, 0, &ident);
        DisplayMode9 mode{};
        api=runtime.api;
        auto modeRes = api->methods->GetAdapterDisplayMode(api, adapter, &mode);
        LrcLog("[DX9] Adapter %u: idRes=0x%08X, Desc='%s', Driver='%s', Device='%s', modeRes=0x%08X (%ux%u@%u fmt=%u)\n",
            adapter, idRes, ident.description, ident.driver, ident.deviceName, modeRes, mode.width, mode.height, mode.refreshRate, mode.format);

        AdapterCaps9 caps{};api=runtime.api;
        auto capsRes = api->methods->GetDeviceCaps(api,adapter,runtime.deviceType,&caps);
        if(capsRes!=0) {
            LrcLog("[DX9] Adapter %u GetDeviceCaps(devType=%u) failed with 0x%08X\n", adapter, runtime.deviceType, capsRes);
            for (std::uint32_t dt = 1; dt <= 4; ++dt) {
                if (dt == runtime.deviceType) continue;
                api=runtime.api;
                auto testRes = api->methods->GetDeviceCaps(api, adapter, dt, &caps);
                LrcLog("[DX9] Adapter %u test GetDeviceCaps(devType=%u) result=0x%08X\n", adapter, dt, testRes);
            }
            continue;
        }
        DriverCapabilities candidate;ConvertAdapterCapabilities(candidate,caps,0xffffffff);
        if(runtime.policy && !runtime.policy->methods->Accept(runtime.policy,&candidate)) {
            LrcLog("[DX9] Adapter %u rejected by policy\n", adapter);
            continue;
        }
        if(runtime.selectedAdapter<0 || (runtime.policy && runtime.policy->methods->Compare(runtime.policy,&candidate,&runtime.capabilities)<0)) {
            runtime.capabilities=candidate;runtime.selectedAdapter=static_cast<std::int32_t>(adapter);
            LrcLog("[DX9] Adapter %u selected\n", adapter);
        }
    }
    if(runtime.selectedAdapter<0) {
        LrcLog("[DX9 FAIL] No adapter selected out of %u!\n", count);
        return Failure(runtime,AdapterFailure::NoAdapter,0,0x78);
    }
    AdapterIdentifier9 identifier;api=runtime.api;
    const auto result=api->methods->GetAdapterIdentifier(api,static_cast<std::uint32_t>(runtime.selectedAdapter),0,&identifier);
    if(result!=0)return Failure(runtime,AdapterFailure::AdapterIdentifier,result,0x7b);
    runtime.adapterGuid=identifier.deviceIdentifier;
    LrcLog("[DX9] Adapter %d successfully chosen: %s\n", runtime.selectedAdapter, identifier.description);
    return true;
}
} //namespace dagor_native::dx9
