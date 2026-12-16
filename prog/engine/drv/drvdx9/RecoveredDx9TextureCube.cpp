#include "../../include/native_dx9_texture_cube.h"
#include "RecoveredDx9TextureInternal.h"
#include <algorithm>
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Error(CubeTextureDiagnostics d,CubeTextureFailure kind,Result result=0) {if(d.report)d.report(d.context,kind,result);return false;}
// Exact immutable 0092F640 table. First match wins, including repeated masks.
constexpr std::uint32_t DdsFormats[14][6]={
    {24,0,0xff0000,0xff00,0xff,20},{32,0xff000000,0xff0000,0xff00,0xff,21},
    {32,0,0xff0000,0xff00,0xff,22},{16,0,0xf800,0x7e0,0x1f,23},
    {16,0x8000,0x7c00,0x3e0,0x1f,25},{16,0,0x7c00,0x3e0,0x1f,24},
    {16,0xf000,0xf00,0xf0,0xf,26},{8,0,0xe0,0x1c,3,27},{8,0xff,0,0,0,28},
    {16,0xff00,0xe0,0x1c,3,29},{16,0,0xf00,0xf0,0xf,30},
    {32,0xff000000,0xff0000,0xff00,0xff,32},{32,0,0xff0000,0xff00,0xff,33},{16,0,0xff,0xff00,0,60}
};
const std::uint32_t* MatchDdsFormat(const std::uint32_t* header) {
    for(const auto& row:DdsFormats)if(header[22]==row[0] && header[26]==row[1] &&
        header[23]==row[2] && header[24]==row[3] && header[25]==row[4])return row;
    return nullptr;
}
std::uint32_t LevelBytes(std::int32_t edge,bool compressed,std::uint32_t storageClass) {
    const auto blocks=std::max(static_cast<std::uint32_t>(edge>>2),1u);
    return compressed ? (blocks*blocks)<<(storageClass&31) : blocks*blocks*16*storageClass;
}
CubeTexture9* Texture(CubeTextureRecord& t) {return reinterpret_cast<CubeTexture9*>(t.texture);}
Device9* Device(TextureObjectRuntime& r) {return r.shared->blocks->state->render->device;}
void Initialize(CubeTextureRecord& t,CubeTextureFactoryRuntime& runtime,void* owner,std::uint32_t flags) {
    auto& r=*runtime.objects;t.methods=runtime.methods;t.sampler.methods=runtime.samplerMethods;
    auto& s=t.sampler;s.textureKind=1;s.flags=flags;s.resource=nullptr;s.registryIndex=-1;s.format=0;s.borderColor=0;
    s.filterMode=s.mipFilterMode=0;std::memcpy(&s.mipLodBias,&r.defaultMipLodBiasBits,4);s.maxMipLevel=0;
    s.maxAnisotropy=1;s.addressU=s.addressV=3;t.owner=owner;t.texture=nullptr;t.storageClass=1;
}
CubeTextureRecord* Delete(CubeTextureRecord& t) {
    // Scalar delete, not Release: the native factory's failure path can leave
    // a COM resource and the registry entry alive, exactly as the2D factory.
    t.methods->Delete(reinterpret_cast<TextureResourceRecord*>(&t),1);return nullptr;
}
bool Register(CubeTextureRecord& t,TextureObjectRuntime& r,std::int32_t edge,CubeTextureDiagnostics d) {
    t.sampler.resource=reinterpret_cast<BaseTexture9*>(t.texture);
    t.sampler.mipCount=static_cast<std::uint16_t>(Texture(t)->methods->GetLevelCount(Texture(t)));
    t.edge=static_cast<std::uint32_t>(edge);
    const auto index=texture_detail::RegisterTexture(r,&t.sampler);
    if(index<0)return Error(d,CubeTextureFailure::RegistryAllocation);
    t.sampler.registryIndex=index;return true;
}
}
bool UploadCubeTextureDds(CubeTextureRecord& t,const void* data,std::uint32_t bytes,
    std::int32_t levels,std::int32_t skippedLevels,CubeTextureDiagnostics d) {
    if(!data)return Error(d,CubeTextureFailure::NullDds);
    if(bytes<128)return Error(d,CubeTextureFailure::InvalidDds);
    const auto* header=static_cast<const std::uint32_t*>(data);
    if(header[0]!=0x20534444)return Error(d,CubeTextureFailure::InvalidDds);
    auto edge=static_cast<std::int32_t>(header[4]);if(header[4]!=header[3])return Error(d,CubeTextureFailure::NonSquare);
    std::int32_t fileLevels=1;
    if(header[2]&0x20000) {fileLevels=static_cast<std::int32_t>(header[7]);if(fileLevels<=0)return Error(d,CubeTextureFailure::InvalidMipCount);}
    if(t.sampler.format!=header[21]) {
        const auto* row=MatchDdsFormat(header);
        if(!row)return Error(d,CubeTextureFailure::UnsupportedDdsFormat);
        if(t.sampler.format!=row[5])return Error(d,CubeTextureFailure::ShapeOrFormatMismatch);
    }
    for(std::int32_t i=0;i<skippedLevels;++i)edge=std::max(edge>>1,1);
    if(static_cast<std::uint32_t>(edge)!=t.edge)return Error(d,CubeTextureFailure::ShapeOrFormatMismatch);
    const auto available=bytes-128;if(static_cast<std::int32_t>(available)<=0)return Error(d,CubeTextureFailure::InsufficientBytes);
    auto* source=static_cast<const std::uint8_t*>(data)+128;
    for(std::uint32_t face=0;face<6;++face) {
        if(!(header[28]&(0x400u<<face)))continue;
        edge=static_cast<std::int32_t>(header[4]);
        for(std::int32_t i=0;i<skippedLevels;++i) {source+=LevelBytes(edge,header[21]==t.sampler.format,t.storageClass);edge=std::max(edge>>1,1);}
        for(std::int32_t level=0;level<levels;++level) {
            const auto size=LevelBytes(edge,header[21]==t.sampler.format,t.storageClass);
            if(available<size)return Error(d,CubeTextureFailure::InsufficientBytes);
            LockedRectangle9 locked;auto* texture=Texture(t);
            const auto result=texture->methods->LockRect(texture,face,level,&locked,nullptr,0);
            if(result!=0)return Error(d,CubeTextureFailure::LockRectangle,result);
            std::memmove(locked.bits,source,size);texture=Texture(t);texture->methods->UnlockRect(texture,face,level);
            source+=size;edge=std::max(edge>>1,1);
        }
        const auto first=static_cast<std::int32_t>(static_cast<std::uint32_t>(levels)+static_cast<std::uint32_t>(skippedLevels));
        for(auto i=first;i<fileLevels;++i) {source+=LevelBytes(edge,header[21]==t.sampler.format,t.storageClass);edge=std::max(edge>>1,1);}
    }
    return true;
}
CubeTextureRecord* CreateCubeTextureDds(CubeTextureFactoryRuntime& runtime,void* owner,
    const void* data,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skippedLevels) {
    const auto d=runtime.diagnostics;auto& r=*runtime.objects;
    if(!data) {Error(d,CubeTextureFailure::NullDds);return nullptr;}
    if(bytes<128) {Error(d,CubeTextureFailure::InvalidDds);return nullptr;}
    const auto* header=static_cast<const std::uint32_t*>(data);
    if(header[0]!=0x20534444) {Error(d,CubeTextureFailure::InvalidDds);return nullptr;}
    if(!(header[28]&0x200)) {Error(d,CubeTextureFailure::NotCube);return nullptr;}
    auto edge=static_cast<std::int32_t>(header[4]);if(header[4]!=header[3]) {Error(d,CubeTextureFailure::NonSquare);return nullptr;}
    std::int32_t fileLevels=1;
    if(header[2]&0x20000) {fileLevels=static_cast<std::int32_t>(header[7]);if(fileLevels<=0) {Error(d,CubeTextureFailure::InvalidMipCount);return nullptr;}}
    if(skippedLevels>=fileLevels)skippedLevels=fileLevels-1;
    for(auto remaining=skippedLevels;remaining>0;--remaining) {
        if((header[20]&4) && (header[21]&0xffffff)==0x545844 && edge==4) {skippedLevels-=remaining;break;}
        edge=std::max(edge>>1,1);
    }
    auto* t=static_cast<CubeTextureRecord*>(r.objectAllocator.allocate(r.objectAllocator.context,sizeof(CubeTextureRecord)));
    if(!t) {Error(d,CubeTextureFailure::ObjectAllocation);return nullptr;}
    Initialize(*t,runtime,owner,flags);
    const bool target=(flags&15)==6,clamp=target && r.clampRenderTargets && (flags&0x1000);
    if(clamp)edge=std::min(edge,std::min(r.backbufferWidth,r.backbufferHeight));
    if(flags&0x2000) {
        if(!(r.shared->blocks->state->caps7564&0x40)) {Error(d,CubeTextureFailure::NonPowerOfTwoUnsupported);return Delete(*t);}
        levels=1;edge=std::min(r.limits.maximumCubeSize,std::max(r.limits.minimumCubeSize,edge));
    }
    if(clamp) {while(edge>r.backbufferWidth)edge>>=1;while(edge>r.backbufferHeight)edge>>=1;}
    if(!levels)levels=fileLevels;
    levels=std::min(levels,static_cast<std::int32_t>(static_cast<std::uint32_t>(fileLevels)-static_cast<std::uint32_t>(skippedLevels)));
    if(header[20]&4) {t->sampler.format=header[21];t->storageClass=header[21]==0x31545844 ? 3 : 4;}
    else if(header[20]&0x40) {
        const auto* row=MatchDdsFormat(header);if(!row) {Error(d,CubeTextureFailure::UnsupportedDdsFormat);return Delete(*t);}
        t->sampler.format=row[5];t->storageClass=row[0]>>3;
    } else {Error(d,CubeTextureFailure::InvalidDdsFlags);return Delete(*t);}
    if(r.shared->blocks->state->capability7f80==1)levels=1;
    auto* device=Device(r);const auto result=device->methods->CreateCubeTexture(device,edge,levels,target ? 1 : 0,
        t->sampler.format,target ? 0 : 1,reinterpret_cast<CubeTexture9**>(&t->texture),nullptr);
    // 007E9046 uses JNE, unlike the2D DDS creator's nonnegative HRESULT test.
    if(result!=0) {Error(d,CubeTextureFailure::CreateDdsCube,result);return Delete(*t);}
    if(!Register(*t,r,edge,d))return Delete(*t);
    if(!UploadCubeTextureDds(*t,data,bytes,levels,skippedLevels,d))return Delete(*t);
    return t;
}
CubeTextureRecord* CreateCubeTexture(CubeTextureFactoryRuntime& runtime,const TextureFormatTables& formats,
    void* owner,std::int32_t edge,std::uint32_t flags,std::int32_t levels) {
    auto& r=*runtime.objects;const auto d=runtime.diagnostics;
    auto* t=static_cast<CubeTextureRecord*>(r.objectAllocator.allocate(r.objectAllocator.context,sizeof(CubeTextureRecord)));
    if(!t) {Error(d,CubeTextureFailure::ObjectAllocation);return nullptr;}
    Initialize(*t,runtime,owner,flags);
    const bool target=(flags&15)==6,clamp=target && (flags&0x1000);
    if(clamp)edge=std::min(edge,std::min(r.backbufferWidth,r.backbufferHeight));
    FitCubeTextureSize(r.limits,edge);
    if(clamp) {while(edge>r.backbufferWidth)edge>>=1;while(edge>r.backbufferHeight)edge>>=1;}
    const auto format=CubeTextureFormat(flags,formats);
    if(!format) {Error(d,CubeTextureFailure::UnsupportedBlankFormat);return Delete(*t);}
    t->sampler.format=format;
    if(r.shared->blocks->state->capability7f80==1)levels=1;
    auto* device=Device(r);const auto result=device->methods->CreateCubeTexture(device,edge,levels,target ? 1 : 0,
        format,target ? 0 : 1,reinterpret_cast<CubeTexture9**>(&t->texture),nullptr);
    if(result!=0) {Error(d,CubeTextureFailure::CreateBlankCube,result);return Delete(*t);}
    if(!Register(*t,r,edge,d))return Delete(*t);
    return t;
}
} // namespace dagor_native::dx9
