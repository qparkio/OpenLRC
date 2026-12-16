#include "../include/native_shader_state.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
bool Valid(const ShaderStateRuntime& r,std::int32_t index) {return index>=0 && index<r.blocks.count;}
void Report(ShaderStateRuntime& r,ShaderStateFailure failure,bool success) {
    const char* error=r.driver->methods->LastError(r.driver);
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,failure,success,error);
}
std::int32_t AppendBlock(dx9::StateRegistry<ShaderStateBlockRecord>& table) {
    if(table.count+1>table.capacity) {
        const auto requested=static_cast<std::uint32_t>(((table.count+100)/100)*100)*sizeof(ShaderStateBlockRecord);
        auto& a=table.allocator;
        auto* replacement=static_cast<ShaderStateBlockRecord*>(a.reallocate(a.context,table.entries,requested));
        auto actual=a.getSize(a.context,replacement);
        if(!replacement) {
            //00677C0E calls original796D70 append-one/growth100 fallback.
            replacement=static_cast<ShaderStateBlockRecord*>(a.allocate(a.context,requested));
            actual=a.getSize(a.context,replacement);
            if(!replacement)return -1; // caller preserves original unchecked index
            if(table.count)std::memcpy(replacement,table.entries,table.count*sizeof(ShaderStateBlockRecord));
            if(table.entries)a.release(a.context,table.entries);
        }
        table.entries=replacement;table.capacity=actual/sizeof(ShaderStateBlockRecord);
    }
    return table.count++;
}
void ClearPrograms(ShaderStateRuntime& r,bool vertex) {
    auto& table=vertex ? r.vertexPrograms : r.pixelPrograms;
    for(std::int32_t i=0;i<table.count;++i) {
        const auto handle=table.entries[i].handle;
        if(handle!=-1) {
            if(vertex)r.driver->methods->ReleaseVertexProgram(r.driver,handle);
            else r.driver->methods->ReleasePixelProgram(r.driver,handle);
        }
    }
    for(std::int32_t i=0;i<table.count;++i) {
        // Native reloads registry pointers after every external call. Keep no
        // reference to an entry over a callback that can relocate the table.
        auto* data=table.entries[i].data;auto* allocator=table.entries[i].allocator;
        if(data)allocator->methods->Release(allocator,data);
    }
    if(table.entries)table.allocator.release(table.allocator.context,table.entries);
    table.entries=nullptr;table.count=0;table.capacity=0;
}
}
std::int32_t CurrentPixelShaderProfile(const ShaderStateRuntime& r) {return r.pixelShaderProfile;}
const char* PixelShaderProfileName(std::int32_t profile) {
    switch(profile) {case 0:return "ffp";case 1:return "1.1";case 2:return "1.3";case 3:return "1.4";case 4:return "2.0";default:return nullptr;}
}
std::int32_t GetVertexProgram(ShaderStateRuntime& r,std::int32_t index,bool suppressDiagnostic) {
    if(index<0 || index>=r.vertexPrograms.count)return -1;
    const auto cached=r.vertexPrograms.entries[index].handle;if(cached!=-1)return cached;
    const auto& entry=r.vertexPrograms.entries[index];
    const auto handle=r.driver->methods->CreateVertexProgram(r.driver,entry.data,entry.count);
    r.vertexPrograms.entries[index].handle=handle;
    if(!suppressDiagnostic) {
        // The native branch reports whenever EDX is zero, even after a
        // successful create. Its first formatting argument is handle!=-1.
        const auto* captured=r.vertexPrograms.entries;
        const char* error=r.driver->methods->LastError(r.driver);
        const bool success=captured[index].handle!=-1;
        if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,ShaderStateFailure::VertexProgramDiagnostic,success,error);
        return r.vertexPrograms.entries[index].handle;
    }
    return handle;
}
std::int32_t GetPixelProgram(ShaderStateRuntime& r,std::int32_t index,bool suppressDiagnostic) {
    if(index<0 || index>=r.pixelPrograms.count)return -1;
    const auto cached=r.pixelPrograms.entries[index].handle;if(cached!=-1)return cached;
    std::int32_t requiredProfile;std::memcpy(&requiredProfile,static_cast<const std::uint8_t*>(r.pixelPrograms.entries[index].data)+4,4);
    if(requiredProfile>CurrentPixelShaderProfile(r)) {(void)PixelShaderProfileName(requiredProfile);return -1;}
    const auto& entry=r.pixelPrograms.entries[index];
    const auto handle=r.driver->methods->CreatePixelProgram(r.driver,entry.data,entry.count);
    r.pixelPrograms.entries[index].handle=handle;
    if(!suppressDiagnostic) {
        const auto* captured=r.pixelPrograms.entries;
        const char* error=r.driver->methods->LastError(r.driver);
        const bool success=captured[index].handle!=-1;
        if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,ShaderStateFailure::PixelProgramDiagnostic,success,error);
        return r.pixelPrograms.entries[index].handle;
    }
    return handle;
}
void RebuildShaderStateBlock(ShaderStateRuntime& r,std::int32_t index) {
    if(!Valid(r,index))return;
    const auto* script=r.blocks.entries[index].script;
    if(static_cast<std::uint8_t>(r.driver->methods->BeginStateBlock(r.driver))==0)
        Report(r,ShaderStateFailure::BeginStateBlock,false);
    if(script->vertexProgram>=0) {
        // The caller captures the driver before the lazy creator call.
        auto* driver=r.driver;const auto handle=GetVertexProgram(r,script->vertexProgram,true);
        driver->methods->BindVertexProgram(driver,handle);
    }
    if(script->pixelProgram>=0) {
        auto* driver=r.driver;const auto handle=GetPixelProgram(r,script->pixelProgram,true);
        driver->methods->BindPixelProgram(driver,handle);
    }
    r.executeScript(r.executorContext,r.blocks.entries[index].context,script+1,0,0);
    const auto handle=r.driver->methods->EndStateBlock(r.driver);
    r.blocks.entries[index].handle=handle;r.blocks.entries[index].recorded=1;
}
void InvalidateRecordedShaderStateBlocks(ShaderStateRuntime& r) {
    for(std::int32_t index=0;index<r.blocks.count;++index) {
        const auto handle=r.blocks.entries[index].handle;
        if(handle!=-1 && r.blocks.entries[index].recorded) {
            r.driver->methods->ReleaseStateBlock(r.driver,handle);
            r.blocks.entries[index].handle=-1;r.blocks.entries[index].recorded=0;
            RebuildShaderStateBlock(r,index);
        }
    }
}
std::int32_t RegisterShaderStateBlock(ShaderStateRuntime& r,const ShaderStateScript* script,void* context,const void*) {
    std::int32_t index=0;while(index<r.blocks.count && r.blocks.entries[index].handle!=-1)++index;
    if(index>=r.blocks.count)index=AppendBlock(r.blocks);
    r.blocks.entries[index].handle=-7;r.blocks.entries[index].script=script;
    r.blocks.entries[index].context=context;r.blocks.entries[index].recorded=0;return index;
}
void ReleaseShaderStateBlock(ShaderStateRuntime& r,std::int32_t index) {
    if(!Valid(r,index))return;
    r.driver->methods->ReleaseStateBlock(r.driver,r.blocks.entries[index].handle);
    r.blocks.entries[index].handle=-1; // native leaves recorded unchanged
}
void RefreshShaderStateBlock(ShaderStateRuntime& r,std::int32_t index) {
    if(!Valid(r,index) || !r.blocks.entries[index].recorded)return;
    r.driver->methods->ReleaseStateBlock(r.driver,r.blocks.entries[index].handle);
    r.blocks.entries[index].handle=-1;r.blocks.entries[index].recorded=0;RebuildShaderStateBlock(r,index);
}
std::int32_t GetShaderStateBlock(ShaderStateRuntime& r,std::int32_t index) {
    if(!Valid(r,index))return -1;
    if(!r.blocks.entries[index].recorded)RebuildShaderStateBlock(r,index);
    return r.blocks.entries[index].handle;
}
void ClearShaderStateRegistries(ShaderStateRuntime& r) {
    if(!r.driver)return;
    for(std::int32_t i=0;i<r.blocks.count;++i) {
        const auto handle=r.blocks.entries[i].handle;
        if(handle!=-1)r.driver->methods->ReleaseStateBlock(r.driver,handle);
    }
    if(r.blocks.entries)r.blocks.allocator.release(r.blocks.allocator.context,r.blocks.entries);
    r.blocks.entries=nullptr;r.blocks.count=0;r.blocks.capacity=0;
    ClearPrograms(r,true);ClearPrograms(r,false);
}
void ClearPixelProgramRegistry(ShaderStateRuntime& r) {ClearPrograms(r,false);}
void ClearVertexProgramRegistry(ShaderStateRuntime& r) {ClearPrograms(r,true);}
void InitializeShaderStateRegistry(ShaderStateRuntime& r,const ShaderStateInitialization& host) {
    r.auxiliaryState0=0;r.auxiliaryState1=1;const auto a=host.getAllocator(host.context);
    r.blocks.entries=nullptr;r.blocks.count=0;r.blocks.capacity=0;r.blocks.allocator=a;
    host.registerFinalizer(host.context,&r);
}
void FinalizeShaderStateRegistry(ShaderStateRuntime& r) {
    if(r.blocks.entries)r.blocks.allocator.release(r.blocks.allocator.context,r.blocks.entries);
}
void ConnectTextureShaderInvalidation(dx9::TextureAccessRuntime& texture,ShaderStateRuntime& shader) {
    texture.invalidationContext=&shader;
    texture.invalidateTextureStateBlocks=[](void* context) {InvalidateRecordedShaderStateBlocks(*static_cast<ShaderStateRuntime*>(context));};
}
} // namespace dagor_native::shaders
