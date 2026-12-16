#include "../../include/native_dx9_blocks.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Report(StateBlockRuntime& r,RenderFailure failure,Result result=0) {
    const auto& diagnostics=r.state->render->diagnostics;
    if(diagnostics.report)diagnostics.report(diagnostics.context,failure,result);
    return false;
}
template<class Entry> std::int32_t Append(StateRegistry<Entry>& list,const Entry* source) {
    if(list.count+1>list.capacity) {
        const std::uint32_t requested=((list.count+512)/512)*512*sizeof(Entry);
        auto& allocator=list.allocator;
        auto* replacement=static_cast<Entry*>(allocator.reallocate(allocator.context,list.entries,requested));
        std::uint32_t actual=allocator.getSize(allocator.context,replacement);
        if(!replacement) {
            // Original 00796D70 fallback, for append-one and growth512. It
            // allocates fresh storage, copies existing entries, and frees old.
            replacement=static_cast<Entry*>(allocator.allocate(allocator.context,requested));
            actual=allocator.getSize(allocator.context,replacement);
            if(!replacement)return -1;
            if(list.count)std::memcpy(replacement,list.entries,list.count*sizeof(Entry));
            if(source)std::memcpy(replacement+list.count,source,sizeof(Entry));
            if(list.entries)allocator.release(allocator.context,list.entries);
            list.entries=replacement;list.capacity=actual/sizeof(Entry);
            return list.count++;
        }
        list.entries=replacement;list.capacity=actual/sizeof(Entry);
    }
    const auto index=list.count;
    if(source)std::memcpy(list.entries+index,source,sizeof(Entry));
    ++list.count;return index;
}
constexpr Guid Texture9Interface{0x85c31227,0x3de5,0x4f00,{0x9b,0x3a,0xf1,0x1a,0xc3,0x8c,0x18,0xb5}};
}
void ResetRenderStateCache(RenderStateContext& s,RenderCaches& c) {
    for(unsigned i=0;i<16;++i) {
        c.mipLodBiasBits[i]=0;c.maxAnisotropy[i]=1;c.maxMipLevel[i]=0;
        c.addressW[i]=0xff;c.addressV[i]=0xff;c.addressU[i]=0xff;
        c.mipFilter[i]=0xff;c.minFilter[i]=0xff;c.magFilter[i]=0xff;
        c.borderColor[i]=0xdeafbabe;c.boundTextures[i]=nullptr;
    }
    for(unsigned i=0;i<8;++i) {
        c.stageColorEnabled[i]=0;c.textureCoordinateIndex[i]=i;c.textureTransformFlags[i]=0;
    }
    s.lighting=1;s.clipping=1;s.normalizeNormals=0;s.cullMode=3;s.fogPipeline=0xff;
}
bool IsStateBlockMissing(StateBlockRuntime& r,std::int32_t handle) {
    if(handle<0 || handle>=r.blocks.count) {
        Report(r,RenderFailure::InvalidStateBlockIsLost);return true;
    }
    return r.blocks.entries[handle].resource==nullptr;
}
bool BeginStateBlock(StateBlockRuntime& r) {
    if(r.recording)return Report(r,RenderFailure::NestedStateBlock);
    auto* device=r.state->render->device;
    const auto result=device->methods->BeginStateBlock(device);
    if(result!=0)return Report(r,RenderFailure::BeginStateBlock,result);
    r.recording=1;return true;
}
std::int32_t EndStateBlock(StateBlockRuntime& r) {
    r.recording=0;StateBlock9* resource=nullptr;
    auto* device=r.state->render->device;
    const auto result=device->methods->EndStateBlock(device,&resource);
    const auto handle=r.freeHandles.count ? r.freeHandles.entries[--r.freeHandles.count] : Append(r.blocks,static_cast<StateBlockRecord*>(nullptr));
    // Preserve the stock allocation-failure behavior, not an invented rollback.
    r.blocks.entries[handle].resource=resource;
    if(result==0)return handle;
    Report(r,RenderFailure::EndStateBlock,result);return -1;
}
bool ApplyStateBlock(StateBlockRuntime& r,std::int32_t handle) {
    if(handle<0 || handle>=r.blocks.count)return Report(r,RenderFailure::InvalidStateBlockApply);
    auto* block=r.blocks.entries[handle].resource;
    if(!block)return Report(r,RenderFailure::MissingStateBlockApply);
    const auto result=block->methods->Apply(block);
    if(result!=0)return Report(r,RenderFailure::ApplyStateBlock,result);
    ResetRenderStateCache(*r.state,*r.caches);
    if(!r.debugTexturesEnabled)return true;
    auto* device=r.state->render->device;
    for(std::uint32_t stage=0;stage<8;++stage) {
        BaseTexture9* bound=nullptr;
        if(device->methods->GetTexture(device,stage,&bound)!=0 || !bound)continue;
        if(auto* source=r.debugSource) {
            const auto type=source->methods->ResourceType(source);
            // The native call reloads Driver+08 after this virtual callback.
            if(r.debugSource && (type>2 || bound!=source->sampler.resource))continue;
        }
        Texture9* texture=nullptr;
        if(bound->methods->QueryInterface(bound,&Texture9Interface,&texture)!=0)continue;
        SurfaceDescription9 description{};
        texture->methods->GetLevelDescription(texture,0,&description); // HRESULT ignored
        auto size=static_cast<std::int32_t>(description.width>description.height ? description.width : description.height);
        int level=-1;
        while(size>0) {size>>=1;++level;}
        if(level<=1 || level>=11)continue;
        auto* replacement=r.debugTextures[level];
        if(!replacement)continue;
        const auto type=replacement->methods->ResourceType(replacement);
        // Original assumes debug textures have native texture types 0/1/2.
        // Unsupported replacement types dereference a null adjusted interface.
        auto* adjusted=type<=2 ? replacement : nullptr;
        device->methods->SetTexture(device,stage,adjusted->sampler.resource); // HRESULT ignored
        // Original does not Release the GetTexture/QueryInterface references.
    }
    return true;
}
void ReleaseStateBlock(StateBlockRuntime& r,std::int32_t handle) {
    if(handle<0 || handle>=r.blocks.count)return;
    auto* resource=r.blocks.entries[handle].resource;if(!resource)return;
    resource->methods->Release(resource);r.blocks.entries[handle].resource=nullptr;
    Append(r.freeHandles,&handle); // Original ignores failed free-handle insertion.
}
void ReleaseStateBlocksForReset(StateBlockRuntime& r) {
    for(std::int32_t i=0;i<r.blocks.count;++i)if(auto* resource=r.blocks.entries[i].resource) {
        resource->methods->Release(resource);r.blocks.entries[i].resource=nullptr;
    }
}
void ClearStateBlockRegistries(StateBlockRuntime& r) {
    for(std::int32_t i=0;i<r.blocks.count;++i)if(auto* resource=r.blocks.entries[i].resource)
        resource->methods->Release(resource);
    if(r.blocks.entries)r.blocks.allocator.release(r.blocks.allocator.context,r.blocks.entries);
    r.blocks.entries=nullptr;r.blocks.count=0;r.blocks.capacity=0;
    if(r.freeHandles.entries)r.freeHandles.allocator.release(r.freeHandles.allocator.context,r.freeHandles.entries);
    r.freeHandles.entries=nullptr;r.freeHandles.count=0;r.freeHandles.capacity=0;
}
void InitializeStateRegistries(StateBlockRuntime& r,const StateRegistryInitialization& host) {
    auto allocator=host.getAllocator(host.context);
    r.state->enabledLights=nullptr;r.state->lightCount=0;r.state->lightCapacity=0;r.state->lightAllocator=allocator;
    host.registerFinalizer(host.context,StateRegistryFinalizer::EnabledLights);
    allocator=host.getAllocator(host.context);
    r.blocks.entries=nullptr;r.blocks.count=0;r.blocks.capacity=0;r.blocks.allocator=allocator;
    host.registerFinalizer(host.context,StateRegistryFinalizer::StateBlocks);
    allocator=host.getAllocator(host.context);
    r.freeHandles.entries=nullptr;r.freeHandles.count=0;r.freeHandles.capacity=0;r.freeHandles.allocator=allocator;
    host.registerFinalizer(host.context,StateRegistryFinalizer::FreeStateBlockHandles);
}
void FinalizeEnabledLights(RenderStateContext& s) {
    if(s.enabledLights)s.lightAllocator.release(s.lightAllocator.context,s.enabledLights);
}
void FinalizeStateBlocks(StateBlockRuntime& r) {
    if(r.blocks.entries)r.blocks.allocator.release(r.blocks.allocator.context,r.blocks.entries);
}
void FinalizeFreeStateBlockHandles(StateBlockRuntime& r) {
    if(r.freeHandles.entries)r.freeHandles.allocator.release(r.freeHandles.allocator.context,r.freeHandles.entries);
}
} // namespace dagor_native::dx9
