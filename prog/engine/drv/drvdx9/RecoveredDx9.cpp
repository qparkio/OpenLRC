#include "../../include/native_dx9.h"
#include <cstring>
#include <type_traits>

namespace dagor_native::dx9 {
std::uint32_t VertexProcessingBehavior(std::int32_t mode) {
    // Original input is ECX, not a pointer. D3DCREATE_{HARDWARE,MIXED,
    // SOFTWARE}_VERTEXPROCESSING. Values outside1/2 select software.
    return mode==2 ? 0x40u : mode==1 ? 0x80u : 0x20u;
}

std::uint32_t DisplayColorBits(std::uint32_t format) {
    // These are the original color precision choices, not storage bits/pixel:
    // X8R8G8B8=>24, A1R5G5B5=>15, A4R4G4B4=>12.
    switch(format) {
    case 20: case 22: return 24;
    case 21: return 32;
    case 23: return 16;
    case 24: case 25: return 15;
    case 26: case 30: return 12;
    case 27: case 29: return 8;
    default: return 0;
    }
}

void PreferAlphaBackbuffer(Direct3D9* api,std::uint32_t adapter,
    std::uint32_t deviceType,std::uint8_t windowed,std::uint32_t& format) {
    std::uint32_t candidate;
    switch(format) {
    case 22: candidate=21; break;
    case 24: candidate=25; break;
    case 30: candidate=26; break;
    default: return;
    }
    // 007E25BD uses JL: any nonnegative HRESULT accepts the format.
    if(api->methods->CheckDeviceType(api,adapter,deviceType,format,candidate,windowed)>=0)
        format=candidate;
}

std::uint32_t TextureFormat(std::uint32_t flags,const TextureFormatTables& tables) {
    const std::uint32_t explicitFormat=flags&0xff000000u;
    if(explicitFormat) {
        switch(explicitFormat) {
        case 0x01000000: return 35;
        case 0x02000000: return 31;
        case 0x03000000: return 36;
        case 0x04000000: return 113;
        case 0x05000000: return 116;
        case 0x06000000: return 34;
        case 0x07000000: return 112;
        case 0x08000000: return 115;
        case 0x09000000: return 111;
        case 0x0a000000: return 114;
        default: return 0;
        }
    }
    const unsigned group=(flags&0xc0u)>>6;
    const unsigned additionalGroup=group<2 ? 0 : group-1;
    const unsigned precision=(flags&0x30u)==0x10 ? 0 : (flags&0x30u)==0x20 ? 1 : 2;
    switch(flags&0xfu) {
    case 0: return tables.color[group][0][precision];
    case 1: return tables.color[group][1][precision];
    case 2: return tables.palette;
    case 3: return tables.additional[additionalGroup][0][precision];
    case 4: return tables.additional[additionalGroup][1][precision];
    case 5: return tables.additional[additionalGroup][2][precision];
    case 6: return tables.color[group][(flags&0x1000u) ? 3 : 2][precision];
    default: return 0;
    }
}

std::uint32_t BufferUsage(std::uint32_t flags) {
    std::uint32_t usage=(flags&1u) ? 0x20u : 0;
    if(!(flags&2u)) usage|=8u;
    if(flags&0x80u) usage|=0x40u;
    else if(flags&0x20u) usage|=0x200u;
    return usage;
}

namespace {
void InitializeCommon(BufferRecord& buffer,void* owner,const void* vtable) {
    buffer.vtableIdentity=vtable;
    buffer.owner=owner;
    buffer.resource=nullptr;
    buffer.alternate=nullptr;
    buffer.backup=nullptr;
    buffer.dirtyOffset=buffer.dirtySize=buffer.lockCount=0;
    buffer.registryIndex=-1;
}
void Report(ErrorSink sink,BufferFailure failure,Result result) {
    if(sink.report) sink.report(sink.context,failure,result);
}
bool UploadBackup(BufferRecord& buffer,std::uint32_t size,ErrorSink errors,
    BufferFailure lockFailure,BufferFailure unlockFailure) {
    if(!buffer.backup) return true;
    void* destination=nullptr;
    Result result=buffer.resource->methods->Lock(buffer.resource,0,size,&destination,0x800);
    // Original requires D3D_OK exactly here, unlike CheckDeviceType above.
    if(result!=0) { Report(errors,lockFailure,result); return false; }
    std::memcpy(destination,buffer.backup,size);
    result=buffer.resource->methods->Unlock(buffer.resource);
    if(result!=0) { Report(errors,unlockFailure,result); return false; }
    return true;
}
}

void InitializeVertexBuffer(VertexBufferRecord& buffer,void* owner,const void* vtable) {
    InitializeCommon(buffer,owner,vtable);
    buffer.sizeBytes=0;
    buffer.valid=0;
    buffer.restore=1;
    buffer.dirty=0;
}
void InitializeIndexBuffer(IndexBufferRecord& buffer,void* owner,const void* vtable) {
    InitializeCommon(buffer,owner,vtable);
    buffer.sizeBytes=0;
    buffer.valid=0;
    buffer.restore=1;
    buffer.dirty=0;
}

namespace {
template<class Buffer,class GetDevice>bool RestoreGpuBuffer(Buffer& buffer,GetDevice getDevice,ErrorSink errors) {
    if(!buffer.valid) return false;
    if(!buffer.restore) return true;
    constexpr bool vertex=std::is_same_v<Buffer,VertexBufferRecord>;
    const std::uint32_t usage=BufferUsage(buffer.flags);
    auto* device=getDevice();Result result;
    if constexpr(vertex)result=device->methods->CreateVertexBuffer(device,buffer.sizeBytes,usage,buffer.fvf,0,&buffer.resource,nullptr);
    else result=device->methods->CreateIndexBuffer(device,buffer.sizeBytes,usage,101,0,&buffer.resource,nullptr);
    // 007F843E tests the output pointer, not the returned HRESULT.
    if(!buffer.resource) {Report(errors,vertex?BufferFailure::CreateVertex:BufferFailure::CreateIndex,result);return false;}
    if(buffer.flags&0x20u) {
        // Original reset restoration inlines this sequence and reloads009B7DC8
        // between creations (007F9901/007F9A5A), including callback changes.
        device=getDevice();
        if constexpr(vertex)device->methods->CreateVertexBuffer(device,buffer.sizeBytes,usage,buffer.fvf,0,&buffer.alternate,nullptr);
        else device->methods->CreateIndexBuffer(device,buffer.sizeBytes,usage,101,0,&buffer.alternate,nullptr);
    }
    // Stock ignores the second Create result and copies only the primary.
    return UploadBackup(buffer,buffer.sizeBytes,errors,
        vertex?BufferFailure::LockVertex:BufferFailure::LockIndex,
        vertex?BufferFailure::UnlockVertex:BufferFailure::UnlockIndex);
}
}
bool RestoreVertexBuffer(VertexBufferRecord& buffer,Device9& device,ErrorSink errors) {
    return RestoreGpuBuffer(buffer,[&]{return &device;},errors);
}

bool RestoreIndexBuffer(IndexBufferRecord& buffer,Device9& device,ErrorSink errors) {
    return RestoreGpuBuffer(buffer,[&]{return &device;},errors);
}

namespace {
std::uint32_t LockFlags(std::uint32_t flags) {
    return ((flags&2u) ? 0x10u : 0u) | ((flags&8u) ? 0x800u : 0u) |
        ((flags&0x10u) ? 0x2000u : 0u) | ((flags&0x20u) ? 0x1000u : 0u);
}
bool Lock(BufferRecord& buffer,std::uint32_t bufferSize,std::uint8_t& dirty,
    std::uint32_t offset,std::uint32_t size,void** output,std::uint32_t flags,
    int indexMode,ErrorSink errors) {
    if(buffer.backup) {
        if(offset>=bufferSize) { Report(errors,BufferFailure::OffsetOutOfRange,0); return false; }
        if(size==0) {
            size=bufferSize-offset;
            if(size==0) { Report(errors,BufferFailure::EmptyRange,0); return false; }
        }
        const std::uint32_t end=offset+size;
        if(end>bufferSize) { Report(errors,BufferFailure::RangeOutOfBounds,0); return false; }
        // Stock compares the WHOLE stored flags word with zero here, despite
        // its diagnostic saying VBCF_INDEX32. Preserve the observed predicate.
        if((indexMode==16 && buffer.flags!=0) || (indexMode==32 && buffer.flags==0)) {
            Report(errors,indexMode==16 ? BufferFailure::RequiresLock32 : BufferFailure::RequiresLock16,0);
            *output=nullptr;return false;
        }
        if(buffer.dirtySize) {
            const std::uint32_t oldEnd=buffer.dirtyOffset+buffer.dirtySize;
            const std::uint32_t begin=offset<buffer.dirtyOffset ? offset : buffer.dirtyOffset;
            buffer.dirtyOffset=begin;
            buffer.dirtySize=(end>oldEnd ? end : oldEnd)-begin;
        } else { buffer.dirtyOffset=offset;buffer.dirtySize=size; }
        *output=static_cast<unsigned char*>(buffer.backup)+offset;
        dirty=(dirty!=0 || (flags&2u)==0) ? 1 : 0;
        ++buffer.lockCount;
        return true;
    }
    if(indexMode && !buffer.resource) { Report(errors,BufferFailure::IndexNotLoaded,0); return false; }
    const Result result=buffer.resource->methods->Lock(buffer.resource,offset,size,output,LockFlags(flags));
    if(result!=0) { Report(errors,indexMode ? BufferFailure::LockIndex : BufferFailure::LockVertex,result); return false; }
    return true;
}
bool Unlock(BufferRecord& buffer,std::uint8_t& dirty,bool index,ErrorSink errors) {
    if(buffer.backup) {
        if(!buffer.lockCount && !buffer.dirtySize) { Report(errors,BufferFailure::NotLocked,0); return false; }
        --buffer.lockCount;
        if(buffer.lockCount || !buffer.resource) return true;
        if(dirty) {
            void* destination=nullptr;
            Result result=buffer.resource->methods->Lock(buffer.resource,buffer.dirtyOffset,
                buffer.dirtySize,&destination,0x800);
            if(result!=0) { Report(errors,index ? BufferFailure::LockIndex : BufferFailure::LockVertex,result); return false; }
            std::memcpy(destination,static_cast<unsigned char*>(buffer.backup)+buffer.dirtyOffset,buffer.dirtySize);
            result=buffer.resource->methods->Unlock(buffer.resource);
            if(result!=0) { Report(errors,index ? BufferFailure::UnlockIndex : BufferFailure::UnlockVertex,result); return false; }
        }
        buffer.dirtySize=0;dirty=0;
        if(index && !buffer.resource) { Report(errors,BufferFailure::IndexMissingAfterLock,0); return false; }
        return true;
    }
    const Result result=buffer.resource->methods->Unlock(buffer.resource);
    if(result!=0) { Report(errors,index ? BufferFailure::UnlockIndex : BufferFailure::UnlockVertex,result); return false; }
    return true;
}
template<class Buffer> bool Drop(Buffer& buffer) {
    if(buffer.backup) {
        if(buffer.resource) {buffer.resource->methods->Release(buffer.resource);buffer.resource=nullptr;}
        if(buffer.alternate) {buffer.alternate->methods->Release(buffer.alternate);buffer.alternate=nullptr;}
        buffer.restore=0;
    }
    return true;
}
}
bool LockVertexBuffer(VertexBufferRecord& buffer,std::uint32_t offset,std::uint32_t size,
    void** output,std::uint32_t flags,ErrorSink errors) {
    return Lock(buffer,buffer.sizeBytes,buffer.dirty,offset,size,output,flags,0,errors);
}
bool LockIndexBuffer16(IndexBufferRecord& buffer,std::uint32_t offset,std::uint32_t size,
    void** output,std::uint32_t flags,ErrorSink errors) {
    return Lock(buffer,buffer.sizeBytes,buffer.dirty,offset,size,output,flags,16,errors);
}
bool LockIndexBuffer32(IndexBufferRecord& buffer,std::uint32_t offset,std::uint32_t size,
    void** output,std::uint32_t flags,ErrorSink errors) {
    return Lock(buffer,buffer.sizeBytes,buffer.dirty,offset,size,output,flags,32,errors);
}
bool UnlockVertexBuffer(VertexBufferRecord& buffer,ErrorSink errors) {return Unlock(buffer,buffer.dirty,false,errors);}
bool UnlockIndexBuffer(IndexBufferRecord& buffer,ErrorSink errors) {return Unlock(buffer,buffer.dirty,true,errors);}
namespace {
template<class GetDevice>void SwapVertex(VertexBufferRecord& buffer,GetDevice getDevice,BufferBindings& bound) {
    if(!buffer.alternate) return;
    Buffer9* previous=buffer.resource;buffer.resource=buffer.alternate;buffer.alternate=previous;
    for(unsigned stream=0;stream<16;++stream) if(bound.streams[stream]==buffer.alternate) {
        bound.streams[stream]=buffer.resource;
        auto* device=getDevice();device->methods->SetStreamSource(device,stream,buffer.resource,0,bound.strides[stream]);
    }
}
template<class Buffer,class GetDevice>bool Enable(Buffer& buffer,GetDevice getDevice,ErrorSink errors) {
    if(buffer.restore)return true;
    buffer.restore=1;
    if(buffer.resource || RestoreGpuBuffer(buffer,getDevice,errors))return true;
    buffer.restore=0;return false;
}
}
void SwapVertexBuffer(VertexBufferRecord& buffer,Device9& device,BufferBindings& bound) {
    SwapVertex(buffer,[&]{return &device;},bound);
}
void SwapVertexBuffer(VertexBufferRecord& buffer,BufferRuntime& runtime) {
    SwapVertex(buffer,[&]{return runtime.device;},runtime.bindings);
}
void SwapIndexBuffer(IndexBufferRecord& buffer,Device9& device,BufferBindings& bound) {
    if(!buffer.alternate) return;
    Buffer9* previous=buffer.resource;buffer.resource=buffer.alternate;buffer.alternate=previous;
    if(previous==bound.indices) {
        device.methods->SetIndices(&device,buffer.resource);
        bound.indices=buffer.resource;
    }
}
void SwapIndexBuffer(IndexBufferRecord& buffer,BufferRuntime& runtime) {
    SwapIndexBuffer(buffer,*runtime.device,runtime.bindings);
}
bool EnableVertexBuffer(VertexBufferRecord& buffer,Device9& device,ErrorSink errors) {
    return Enable(buffer,[&]{return &device;},errors);
}
bool EnableIndexBuffer(IndexBufferRecord& buffer,Device9& device,ErrorSink errors) {
    return Enable(buffer,[&]{return &device;},errors);
}
bool EnableVertexBuffer(VertexBufferRecord& buffer,BufferRuntime& runtime) {return Enable(buffer,[&]{return runtime.device;},runtime.errors);}
bool EnableIndexBuffer(IndexBufferRecord& buffer,BufferRuntime& runtime) {return Enable(buffer,[&]{return runtime.device;},runtime.errors);}
bool DropVertexGpuCopy(VertexBufferRecord& buffer) {return Drop(buffer);}
bool DropIndexGpuCopy(IndexBufferRecord& buffer) {return Drop(buffer);}
bool IsVertexBufferEnabled(const VertexBufferRecord& buffer) {return buffer.restore!=0;}
bool IsIndexBufferEnabled(const IndexBufferRecord& buffer) {return buffer.restore!=0;}
void PreLoadBuffer(BufferRecord& buffer) {
    if(buffer.resource) buffer.resource->methods->PreLoad(buffer.resource);
}
namespace {
template<class Buffer> std::int32_t RegisterBuffer(BufferRegistry<Buffer>& registry,Buffer* buffer) {
    for(std::int32_t i=0;i<registry.count;++i) if(!registry.entries[i]) {
        registry.entries[i]=buffer;
        return i;
    }
    const std::int32_t index=registry.count;
    if(index+1>registry.capacity) {
        const std::uint32_t bytes=static_cast<std::uint32_t>(((index+8)/8)*8*sizeof(Buffer*));
        auto& allocator=registry.allocator;
        auto** replacement=static_cast<Buffer**>(allocator.reallocate(allocator.context,registry.entries,bytes));
        // Stock calls getSize even when realloc returns null.
        std::uint32_t actualSize=allocator.getSize(allocator.context,replacement);
        if(!replacement) {
            // Specialization of Tab insertion fallback 00796D70: append one
            // pointer, element size4, growth step8. The full generic insertion
            // API belongs to the foundation recovery, not this buffer module.
            replacement=static_cast<Buffer**>(allocator.allocate(allocator.context,bytes));
            actualSize=allocator.getSize(allocator.context,replacement);
            if(!replacement) return -1;
            if(index) std::memcpy(replacement,registry.entries,index*sizeof(Buffer*));
            replacement[index]=buffer;
            if(registry.entries) allocator.release(allocator.context,registry.entries);
            registry.entries=replacement;
            registry.capacity=static_cast<std::int32_t>(actualSize/sizeof(Buffer*));
            ++registry.count;
            return index;
        }
        registry.entries=replacement;
        registry.capacity=static_cast<std::int32_t>(actualSize/sizeof(Buffer*));
    }
    registry.entries[index]=buffer;
    ++registry.count;
    return index;
}
struct InitialBufferParameters {std::uint32_t usage,pool;};
InitialBufferParameters InitialParameters(std::uint32_t flags,bool hardware) {
    InitialBufferParameters p{(flags&1u) ? 0x20u : 0u,1};
    if(!(flags&2u)) p.usage|=8;
    if(flags&0x80u) p.usage|=0x40;
    if(flags&4u) p.pool=2;
    else if(flags&0x20u) {p.pool=0;p.usage|=0x200;}
    else if(flags&0x40u) p.pool=0;
    if(!hardware) {p.usage=(p.usage|0x10u)&~8u;p.pool=2;}
    return p;
}
template<class Buffer> void Destroy(Buffer& buffer,BufferRuntime& runtime,
    BufferRegistry<Buffer>& registry,const void* vtable) {
    buffer.vtableIdentity=vtable;
    if(buffer.backup)
        runtime.objectAllocator.release(runtime.objectAllocator.context,buffer.backup);
    if(buffer.alternate) buffer.alternate->methods->Release(buffer.alternate);
    if(buffer.resource) buffer.resource->methods->Release(buffer.resource);
    if(buffer.registryIndex>=0) registry.entries[buffer.registryIndex]=nullptr;
    // Destructors leave data pointers and registryIndex unchanged. In
    // particular, this is not the state transition performed by DropGpuCopy.
    DestroyBufferBase(buffer,runtime.baseVtable);
}
template<class Buffer> void ResetCopies(BufferRegistry<Buffer>& registry) {
    for(std::int32_t i=registry.count-1;i>=0;--i) {
        Buffer* buffer=registry.entries[i];
        if(!buffer || !buffer->valid) continue;
        if(buffer->resource) {
            buffer->resource->methods->Release(buffer->resource);buffer->resource=nullptr;
        }
        if(buffer->alternate) {
            buffer->alternate->methods->Release(buffer->alternate);buffer->alternate=nullptr;
        }
    }
}
}

VertexBufferRecord* CreateVertexBuffer(BufferRuntime& runtime,void* driver,
    std::uint32_t fvf,std::uint32_t size,std::uint32_t flags) {
    auto p=InitialParameters(flags,runtime.hardwareVertexProcessing);
    auto* buffer=static_cast<VertexBufferRecord*>(runtime.objectAllocator.allocate(
        runtime.objectAllocator.context,sizeof(VertexBufferRecord)));
    if(!buffer) {Report(runtime.errors,BufferFailure::OutOfMemoryVertex,0);return nullptr;}
    InitializeVertexBuffer(*buffer,static_cast<unsigned char*>(driver)+4,runtime.vertexVtable);
    if(p.pool==1) {
        buffer->backup=runtime.objectAllocator.allocate(runtime.objectAllocator.context,size);
        if(!buffer->backup) {
            Report(runtime.errors,BufferFailure::OutOfMemoryBackup,0);
            DeleteVertexBuffer(*buffer,1,runtime);return nullptr;
        }
        p.pool=0;
    }
    if(p.pool==0) buffer->valid=1;
    buffer->registryIndex=RegisterBuffer(runtime.vertices,buffer);
    if(buffer->registryIndex<0) {
        Report(runtime.errors,BufferFailure::OutOfMemoryRegistry,0);
        DeleteVertexBuffer(*buffer,1,runtime);return nullptr;
    }
    if((flags&0x100u) && p.pool==0) buffer->restore=0;
    else {
        const Result result=runtime.device->methods->CreateVertexBuffer(runtime.device,
            size,p.usage,fvf,p.pool,&buffer->resource,nullptr);
        if(!buffer->resource) {
            DeleteVertexBuffer(*buffer,1,runtime);
            runtime.device->methods->GetAvailableTextureMem(runtime.device);
            Report(runtime.errors,BufferFailure::CreateVertex,result);return nullptr;
        }
        if(flags&0x20u) runtime.device->methods->CreateVertexBuffer(runtime.device,
            size,p.usage,fvf,p.pool,&buffer->alternate,nullptr);
        buffer->restore=1;
    }
    buffer->flags=flags;buffer->sizeBytes=size;buffer->fvf=fvf;
    return buffer;
}
IndexBufferRecord* CreateIndexBuffer(BufferRuntime& runtime,void* driver,
    std::uint32_t size,std::uint32_t flags) {
    auto p=InitialParameters(flags,runtime.hardwareVertexProcessing);
    auto* buffer=static_cast<IndexBufferRecord*>(runtime.objectAllocator.allocate(
        runtime.objectAllocator.context,sizeof(IndexBufferRecord)));
    if(!buffer) {Report(runtime.errors,BufferFailure::OutOfMemoryIndex,0);return nullptr;}
    InitializeIndexBuffer(*buffer,static_cast<unsigned char*>(driver)+4,runtime.indexVtable);
    if(p.pool==1) {
        buffer->backup=runtime.objectAllocator.allocate(runtime.objectAllocator.context,size);
        if(!buffer->backup) {
            Report(runtime.errors,BufferFailure::OutOfMemoryBackup,0);
            DeleteIndexBuffer(*buffer,1,runtime);return nullptr;
        }
        p.pool=0;
    }
    if(p.pool==0) buffer->valid=1;
    if((flags&0x100u) && p.pool==0) buffer->restore=0;
    else {
        const std::uint32_t format=(flags&0x200u) ? 102 : 101;
        const Result result=runtime.device->methods->CreateIndexBuffer(runtime.device,
            size,p.usage,format,p.pool,&buffer->resource,nullptr);
        // Initial index creation checks HRESULT as well as the pointer. The
        // vertex path and both reset-restoration paths test only the pointer.
        if(result<0 || !buffer->resource) {
            DeleteIndexBuffer(*buffer,1,runtime);
            Report(runtime.errors,(flags&0x200u) ? BufferFailure::CreateIndex32 : BufferFailure::CreateIndex16,result);
            return nullptr;
        }
        if(flags&0x20u) runtime.device->methods->CreateIndexBuffer(runtime.device,
            size,p.usage,format,p.pool,&buffer->alternate,nullptr);
        buffer->restore=1;
    }
    buffer->flags=flags;buffer->sizeBytes=size;
    // Original registers index buffers AFTER successful resource creation.
    buffer->registryIndex=RegisterBuffer(runtime.indices,buffer);
    if(buffer->registryIndex<0) {
        Report(runtime.errors,BufferFailure::OutOfMemoryRegistry,0);
        DeleteIndexBuffer(*buffer,1,runtime);return nullptr;
    }
    return buffer;
}
void DestroyVertexBuffer(VertexBufferRecord& buffer,BufferRuntime& runtime) {
    Destroy(buffer,runtime,runtime.vertices,runtime.vertexVtable);
}
void DestroyIndexBuffer(IndexBufferRecord& buffer,BufferRuntime& runtime) {
    Destroy(buffer,runtime,runtime.indices,runtime.indexVtable);
}
void DestroyBufferBase(BufferRecord& buffer,const void* baseVtable) {buffer.vtableIdentity=baseVtable;}
void DeleteVertexBuffer(VertexBufferRecord& buffer,std::uint32_t flags,BufferRuntime& runtime) {
    DestroyVertexBuffer(buffer,runtime);
    if(flags&1u) runtime.deleteObject(runtime.deleteContext,&buffer);
}
void DeleteIndexBuffer(IndexBufferRecord& buffer,std::uint32_t flags,BufferRuntime& runtime) {
    DestroyIndexBuffer(buffer,runtime);
    if(flags&1u) runtime.deleteObject(runtime.deleteContext,&buffer);
}
void ReleaseAllBuffers(BufferRuntime& runtime) {
    if(runtime.device) {
        for(unsigned i=0;i<16;++i) {
            runtime.device->methods->SetStreamSource(runtime.device,i,nullptr,0,0);
            runtime.bindings.streams[i]=nullptr;
        }
        runtime.device->methods->SetIndices(runtime.device,nullptr);
        runtime.bindings.indices=nullptr;
    }
    for(std::int32_t i=runtime.vertices.count-1;i>=0;--i)
        if(runtime.vertices.entries[i]) DeleteVertexBuffer(*runtime.vertices.entries[i],1,runtime);
    if(runtime.vertices.entries)
        runtime.vertices.allocator.release(runtime.vertices.allocator.context,runtime.vertices.entries);
    runtime.vertices.entries=nullptr;runtime.vertices.count=runtime.vertices.capacity=0;
    for(std::int32_t i=runtime.indices.count-1;i>=0;--i)
        if(runtime.indices.entries[i]) DeleteIndexBuffer(*runtime.indices.entries[i],1,runtime);
    if(runtime.indices.entries)
        runtime.indices.allocator.release(runtime.indices.allocator.context,runtime.indices.entries);
    runtime.indices.entries=nullptr;runtime.indices.count=runtime.indices.capacity=0;
}
void ReleaseBuffersForReset(BufferRuntime& runtime) {
    for(unsigned i=0;i<16;++i) if(runtime.bindings.streams[i]) {
        runtime.device->methods->SetStreamSource(runtime.device,i,nullptr,0,0);
        runtime.bindings.streams[i]=nullptr;
    }
    runtime.device->methods->SetIndices(runtime.device,nullptr);
    runtime.bindings.indices=nullptr;
    ResetCopies(runtime.vertices);ResetCopies(runtime.indices);
}
bool RestoreAllBuffers(BufferRuntime& runtime) {
    for(std::int32_t i=0;i<runtime.vertices.count;++i) {
        auto* buffer=runtime.vertices.entries[i];
        if(buffer && !buffer->resource && !RestoreGpuBuffer(*buffer,[&]{return runtime.device;},runtime.errors)) return false;
    }
    for(std::int32_t i=0;i<runtime.indices.count;++i) {
        auto* buffer=runtime.indices.entries[i];
        if(buffer && !buffer->resource && !RestoreGpuBuffer(*buffer,[&]{return runtime.device;},runtime.errors)) return false;
    }
    return true;
}
std::uint32_t VertexBufferSize(const VertexBufferRecord& buffer) {return buffer.sizeBytes;}
std::uint32_t IndexBufferSize(const IndexBufferRecord& buffer) {return buffer.sizeBytes;}
std::uint32_t IndexBufferFlags(const IndexBufferRecord& buffer) {return buffer.flags;}
std::uint32_t VertexBufferResourceType() {return 3;}
std::uint32_t IndexBufferResourceType() {return 4;}

namespace {
bool RenderResult(RenderContext& context,RenderFailure failure,Result result) {
    if(result==0) return true;
    if(context.diagnostics.report)
        context.diagnostics.report(context.diagnostics.context,failure,result);
    return false;
}
bool RenderFailureWithoutResult(RenderContext& context,RenderFailure failure,bool assertion=false) {
    if(assertion && context.diagnostics.assertion)
        context.diagnostics.assertion(context.diagnostics.context,failure);
    if(context.diagnostics.report)
        context.diagnostics.report(context.diagnostics.context,failure,0);
    return false;
}
}
bool SetViewport(RenderContext& context,const Viewport9& viewport) {
    return RenderResult(context,RenderFailure::SetViewport,
        context.device->methods->SetViewport(context.device,&viewport));
}
bool GetViewport(RenderContext& context,Viewport9& viewport) {
    Viewport9 temporary;
    const Result result=context.device->methods->GetViewport(context.device,&temporary);
    if(!RenderResult(context,RenderFailure::GetViewport,result)) return false;
    viewport=temporary;return true;
}
bool ClearViewport(RenderContext& context,std::uint32_t flags,std::uint32_t color,
    float depth,std::uint32_t stencil) {
    // With no depth surface, stock removes Z/STENCIL directly. It only
    // intersects clearMask in the branch where a depth surface exists.
    flags=context.depthStencilAvailable ? (flags&context.clearMask) : (flags&~6u);
    if(!flags) return true;
    return RenderResult(context,RenderFailure::Clear,
        context.device->methods->Clear(context.device,0,nullptr,flags,color,depth,stencil));
}
bool IsDeviceLost(RenderContext& context,std::int32_t* mayReset) {
    const Result result=context.device->methods->TestCooperativeLevel(context.device);
    if(result==0) return false; // Original leaves mayReset untouched on D3D_OK.
    if(mayReset) *mayReset=static_cast<std::uint32_t>(result)==0x88760869u ? 1 : 0;
    return true;
}
bool BeginScene(RenderContext& context) {
    if(context.device->methods->TestCooperativeLevel(context.device)!=0)
        return RenderFailureWithoutResult(context,RenderFailure::DeviceLost);
    return RenderResult(context,RenderFailure::BeginScene,
        context.device->methods->BeginScene(context.device));
}
bool EndScene(RenderContext& context) {
    if(context.device->methods->TestCooperativeLevel(context.device)!=0)
        return RenderFailureWithoutResult(context,RenderFailure::DeviceLost);
    return RenderResult(context,RenderFailure::EndScene,
        context.device->methods->EndScene(context.device));
}
bool Present(RenderContext& context,bool waitForCompletion) {
    if(context.device->methods->TestCooperativeLevel(context.device)!=0) {
        if(waitForCompletion) return true;
        return RenderFailureWithoutResult(context,RenderFailure::DeviceLost);
    }
    SwapChain9* chain=nullptr;
    const Result obtained=context.device->methods->GetSwapChain(context.device,0,&chain);
    if(obtained<0 || !chain) {
        // A null output with D3D_OK is still reported by the original.
        if(context.diagnostics.report)
            context.diagnostics.report(context.diagnostics.context,RenderFailure::GetSwapChain,obtained);
        return false;
    }
    const Result result=chain->methods->Present(chain,nullptr,nullptr,nullptr,nullptr,
        waitForCompletion ? 0u : 1u);
    chain->methods->Release(chain);
    // This is the observed original rule, not a generic SUCCEEDED(hr) check.
    return static_cast<std::uint32_t>(result)!=0x8876021cu &&
        static_cast<std::uint32_t>(result)!=0x88760868u;
}
bool SetVertexSource(RenderContext& context,std::uint32_t stream,
    const VertexBufferRecord* buffer,std::uint32_t stride) {
    if(!buffer) return RenderFailureWithoutResult(context,RenderFailure::NullVertexBuffer,true);
    Buffer9* resource=buffer->resource;
    const Result result=context.device->methods->SetStreamSource(context.device,stream,resource,0,stride);
    if(!RenderResult(context,RenderFailure::SetVertexSource,result)) return false;
    context.bindings->streams[stream]=resource;context.bindings->strides[stream]=stride;
    if(stream==0)context.bindings->stream0Stride=stride;
    return true;
}
bool SetIndices(RenderContext& context,const IndexBufferRecord* buffer,std::int32_t baseVertex) {
    if(!buffer) return RenderFailureWithoutResult(context,RenderFailure::NullIndexBuffer,true);
    Buffer9* resource=buffer->resource;
    const Result result=context.device->methods->SetIndices(context.device,resource);
    if(!RenderResult(context,RenderFailure::SetIndices,result)) return false;
    context.bindings->indices=resource;context.bindings->baseVertexIndex=baseVertex;
    return true;
}
bool Draw(RenderContext& context,std::uint32_t type,std::uint32_t startVertex,std::uint32_t primitiveCount) {
    return RenderResult(context,RenderFailure::Draw,
        context.device->methods->DrawPrimitive(context.device,type,startVertex,primitiveCount));
}
bool DrawIndexed(RenderContext& context,std::uint32_t type,std::uint32_t minVertex,
    std::uint32_t numVertices,std::uint32_t startIndex,std::uint32_t primitiveCount) {
    return RenderResult(context,RenderFailure::DrawIndexed,
        context.device->methods->DrawIndexedPrimitive(context.device,type,
            context.bindings->baseVertexIndex,minVertex,numVertices,startIndex,primitiveCount));
}
bool DrawUP(RenderContext& context,std::uint32_t type,std::uint32_t primitiveCount,const void* vertices,std::uint32_t stride) {
    return RenderResult(context,RenderFailure::DrawUP,
        context.device->methods->DrawPrimitiveUP(context.device,type,primitiveCount,vertices,stride));
}
bool DrawIndexedUP(RenderContext& context,std::uint32_t type,std::uint32_t minVertex,
    std::uint32_t numVertices,std::uint32_t primitiveCount,const void* indices,
    const void* vertices,std::uint32_t stride) {
    return RenderResult(context,RenderFailure::DrawIndexedUP,
        context.device->methods->DrawIndexedPrimitiveUP(context.device,type,minVertex,
            numVertices,primitiveCount,indices,101,vertices,stride));
}
} // namespace dagor_native::dx9
