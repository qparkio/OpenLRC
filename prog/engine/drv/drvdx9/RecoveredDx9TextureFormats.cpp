#include "../../include/native_dx9_texture_formats.h"
#include "../../include/native_dx9_texture_pixels.h"
#include <cstring>

namespace dagor_native::dx9 {
TextureFormatPriorities::TextureFormatPriorities():color{
    {29,26,25,21,52,51,0},{26,29,25,21,51,52,0},{21,26,25,29,51,52,0},
    {26,29,25,21,52,51,0},{26,25,29,21,52,51,0},{21,26,25,29,51,52,0},
    {25,26,29,21,52,51,0},{25,26,29,21,52,51,0},{21,25,26,29,51,52,0},
    {27,23,24,25,30,26,29,20,22,21,50,52,51,0},
    {23,24,25,30,26,27,29,20,22,21,50,52,51,0},
    {22,21,20,23,24,25,30,26,27,29,50,51,52,0}},
    luminance{
    {52,51,29,26,25,21,0},{51,52,26,29,25,21,0},{51,52,21,26,25,29,0},
    {52,51,26,29,25,21,0},{52,51,26,25,29,21,0},{51,52,21,26,25,29,0},
    {52,51,25,26,29,21,0},{52,51,25,26,29,21,0},{51,52,21,25,26,29,0},
    {50,52,51,27,23,24,25,30,26,29,20,22,21,0},
    {50,52,51,23,24,25,30,26,27,29,20,22,21,0},
    {50,51,52,22,21,20,23,24,25,30,26,27,29,0}},
    vectors{{60,64,62,61,0},{60,64,62,61,0},{64,60,62,61,0},
    {61,62,0},{61,62,0},{62,61,0},{61,62,0},{61,62,0},{62,61,0}} {}

//007F22E8. Only use2 requires depth matching. Other nonzero values mean a
// render-target format check; volume textures reject all nonzero uses.
std::uint32_t SelectTextureFormat(TextureFormatRuntime& runtime,std::uint32_t resourceType,
    const std::uint32_t* candidates,std::uint32_t use) {
    if(resourceType==4 && use)return 0;
    auto& support=*runtime.support;
    for(;*candidates;++candidates) {
        auto* api=support.api;
        if(api->methods->CheckDeviceFormat(api,support.adapter,support.deviceType,support.adapterFormat,use?1:0,resourceType,*candidates)!=0)continue;
        if(use==2) {
            // Read the candidate and shared depth fields after the format COM
            // callback, as the native loop does. Storage-class arithmetic is
            // identical to the already recovered007F18F0 switch.
            if(runtime.matchDepthBitCount && TextureUploadBitsPerPixel(*candidates)!=runtime.depthBits)continue;
            api=support.api;
            if(api->methods->CheckDepthStencilMatch(api,support.adapter,support.deviceType,support.adapterFormat,*candidates,runtime.depthFormat)!=0)continue;
        }
        return *candidates;
    }
    return 0;
}

//007F2440. The write order matters if the COM host inspects or changes the
// table. The native leaves11 entries untouched and has a repeated final write;
// no blanket initialization or repair of those entries is added here.
void InitializeTextureFormatTable(TextureFormatRuntime& runtime,std::uint32_t resourceType,TextureFormatTables& table) {
    auto& support=*runtime.support;auto* api=support.api;
    table.palette=api->methods->CheckDeviceFormat(api,support.adapter,support.deviceType,support.adapterFormat,0,resourceType,41)==0?41:0;
    auto& p=*runtime.priorities;
    for(unsigned i=0;i<12;++i)table.color[3-i/3][0][i%3]=SelectTextureFormat(runtime,resourceType,p.color[i],0);
    for(unsigned i=0;i<12;++i)table.color[3-i/3][2][i%3]=SelectTextureFormat(runtime,resourceType,p.color[i],1);
    for(unsigned i=0;i<12;++i)table.color[3-i/3][3][i%3]=SelectTextureFormat(runtime,resourceType,p.color[i],2);
    for(unsigned i=0;i<12;++i)table.color[3-i/3][1][i%3]=SelectTextureFormat(runtime,resourceType,p.luminance[i],0);
    for(unsigned i=0;i<9;++i)table.additional[i/3][0][i%3]=SelectTextureFormat(runtime,resourceType,p.vectors[i],0);
    auto format=SelectTextureFormat(runtime,resourceType,p.tail,0);
    table.additional[0][1][2]=format;table.additional[0][1][1]=format;table.additional[0][1][0]=format;
    format=SelectTextureFormat(runtime,resourceType,p.tail+1,0);
    table.additional[1][1][2]=format;table.additional[1][1][1]=format;table.additional[1][1][0]=format;
    format=SelectTextureFormat(runtime,resourceType,p.tail+2,0);
    //Native007F2C8F/95/9B writesFC,F8,118: preserves this apparent old defect.
    table.additional[1][1][2]=format;table.additional[1][1][1]=format;table.additional[2][1][0]=format;
}
bool InitializeTextureFormats(TextureFormatRuntime& runtime) {
    InitializeTextureFormatTable(runtime,3,runtime.support->texture2D);
    InitializeTextureFormatTable(runtime,5,runtime.support->cube);
    InitializeTextureFormatTable(runtime,4,runtime.support->volume);
    return true;
}
} //namespace dagor_native::dx9
