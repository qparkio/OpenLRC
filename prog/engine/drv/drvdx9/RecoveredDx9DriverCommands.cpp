#include "../../include/native_dx9_driver_commands.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool ReallocateTextureList(DriverTextureList& list,std::uint32_t bytes) {
    // Original gets the block size even when reallocation returns null.
    auto& a=list.allocator;
    auto* block=static_cast<unsigned char*>(a.reallocate(a.context,list.storage.data,bytes));
    const auto size=a.getSize(a.context,block);
    if(!block)return false;
    list.storage.capacity=static_cast<std::int32_t>(size/sizeof(void*));
    list.storage.data=block;
    return true;
}
std::uint32_t EnumerateTextures(TextureObjectRuntime& textures,DriverTextureList* list) {
    if(!list)return 0;
    auto& storage=list->storage;
    storage.count=0;
    if(textures.textures.count>0 && textures.textures.count>storage.capacity)
        ReallocateTextureList(*list,static_cast<std::uint32_t>(textures.textures.count)*sizeof(void*));
    for(std::int32_t i=0;i<textures.textures.count;++i) {
        auto* sampler=textures.textures.entries[i];
        if(!sampler)continue;
        auto* resource=sampler->methods->Resource(sampler);
        if(storage.count+1>storage.capacity) {
            const auto capacity=((storage.count+8)/8)*8;
            if(!ReallocateTextureList(*list,static_cast<std::uint32_t>(capacity)*sizeof(void*))) {
                lrc::foundation::InsertRecords(storage,list->allocator,storage.count,1,
                    sizeof(void*),&resource,8);
                continue; // Native ignores failed fallback allocation too.
            }
        }
        reinterpret_cast<TextureResourceRecord**>(storage.data)[storage.count]=resource;
        ++storage.count;
    }
    return static_cast<std::uint32_t>(storage.count);
}
}

void InitializeMipDebugTextures(DriverCommandRuntime& runtime,InitializingDriver& driver) {
    if(runtime.debugTexturesInitialized)return;
    auto* capabilities=driver.methods->GetCapabilities(&driver);
    auto& resources=*runtime.resources;
    auto& blocks=*resources.blocks;
    for(std::int32_t level=11;level>2;--level) {
        const auto size=1<<level;
        // The original stops the entire loop at the first excluded size.
        if(size<static_cast<std::int32_t>(capabilities->minTextureWidth) ||
           size<static_cast<std::int32_t>(capabilities->minTextureHeight))break;
        auto* texture=CreateTextureImage(*resources.textures,*runtime.pixels,
            resources.support->texture2D,reinterpret_cast<void*>(driver.field4),
            nullptr,size,size,0x1f0,level-1);
        blocks.debugTextures[level]=texture;
        auto height=static_cast<std::int32_t>(texture->height);
        for(std::int32_t mip=0;mip<level-1;++mip) {
            void* pixels=nullptr;
            std::int32_t pitch=0;
            const auto* methods=static_cast<const Texture2DAccessMethods*>(texture->methods);
            methods->Lock(texture,&pixels,&pitch,mip); // Result intentionally ignored.
            if(pixels) {
                const auto bits=TextureUploadBitsPerPixel(texture->sampler.format);
                if(height>0) {
                    const auto pixelsPerRow=pitch/static_cast<std::int32_t>(bits/8);
                    for(std::int32_t row=0;row<height;++row) {
                        auto* destination=static_cast<unsigned char*>(pixels)+static_cast<std::ptrdiff_t>(row)*pitch;
                        if(bits==32 || bits==24) {
                            for(std::int32_t x=0;x<pixelsPerRow;++x)
                                std::memcpy(destination+x*4,&runtime.debugPalette[mip],4);
                        } else if(bits==16) {
                            const auto color=static_cast<std::uint16_t>(runtime.debugPalette[mip]);
                            for(std::int32_t x=0;x<pixelsPerRow;++x)
                                std::memcpy(destination+x*2,&color,2);
                        }
                    }
                }
            }
            // Reload the registry entry, as Lock callbacks can replace it.
            auto* current=blocks.debugTextures[level];
            static_cast<const Texture2DAccessMethods*>(current->methods)->Unlock(current);
            height>>=1;
        }
    }
    runtime.debugTexturesInitialized=1;
}

std::uint32_t ExecuteDriverCommand(DriverCommandRuntime& runtime,InitializingDriver& driver,
    std::uint32_t command,void* argument1,void* argument2,void*) {
    auto& resources=*runtime.resources;
    const auto device=[&]() {return reinterpret_cast<QueryDevice9*>(resources.blocks->state->render->device);};
    switch(static_cast<DriverCommand>(command)) {
    case DriverCommand::EnumerateTextures:
        return EnumerateTextures(*resources.textures,static_cast<DriverTextureList*>(argument1));
    case DriverCommand::AvailableTextureMemory: {
        auto* current=device();
        return current->methods->GetAvailableTextureMem(current);
    }
    case DriverCommand::BeginOcclusionQuery: {
        auto** output=static_cast<Query9**>(argument1);
        auto* query=*output;
        if(!query) {
            auto* current=device();
            current->methods->CreateQuery(current,9,&query); // HRESULT ignored.
        }
        if(query)query->methods->Issue(query,2);
        *output=query; // Restores local query even if Issue changed the output.
        return 0;
    }
    case DriverCommand::EndOcclusionQuery: {
        auto* query=static_cast<Query9*>(argument1);
        if(query)query->methods->Issue(query,1);
        return 0;
    }
    case DriverCommand::ReadOcclusionQuery: {
        auto* query=static_cast<Query9*>(argument1);
        if(!query)return 0;
        std::uint32_t value; // Successful COM GetData must initialize this.
        return query->methods->GetData(query,&value,4,argument2?1:0)==0?value:0xffffffffu;
    }
    case DriverCommand::ReleaseOcclusionQuery: {
        auto** output=static_cast<Query9**>(argument1);
        if(*output)(*output)->methods->Release(*output);
        *output=nullptr;
        return 0;
    }
    case DriverCommand::EnableMipDebug:
        driver.textureDebugEnabled=resources.blocks->debugTexturesEnabled=1;
        driver.field8=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(argument1));
        resources.blocks->debugSource=static_cast<TextureResourceRecord*>(argument1);
        InitializeMipDebugTextures(runtime,driver);
        return 0;
    case DriverCommand::DisableMipDebug:
        driver.textureDebugEnabled=resources.blocks->debugTexturesEnabled=0;
        return 0;
    default:return 0;
    }
}
} // namespace dagor_native::dx9
