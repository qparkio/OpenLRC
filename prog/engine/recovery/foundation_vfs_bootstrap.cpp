#include "foundation_vfs_bootstrap.h"
#include <cstring>

namespace lrc::foundation {
bool FileSystemRegistry::RemoveFile(const char* name,std::uint32_t flags){
    if(*name=='/' || *name=='\\')++name;
    for(std::int32_t i=0;i<entries_.count;++i)
        if(auto* filesystem=At(i))if(filesystem->RemoveFile(name,flags))return true;
    return false;
}
void FileSystemRegistry::MigrateAllocator(ContainerAllocator& replacement,
        FileNameCaseTables& tables,AnsiCharacterApi characters){
    if(&replacement!=allocator_){
        if(!entries_.data)allocator_=&replacement;
        else{
            auto* data=static_cast<std::uint8_t*>(replacement.allocate(replacement.context,static_cast<std::uint32_t>(entries_.count)*4));
            const auto bytes=replacement.getSize(replacement.context,data);
            if(data){
                std::memcpy(data,entries_.data,static_cast<std::uint32_t>(entries_.count)*4);
                if(entries_.data)allocator_->release(allocator_->context,entries_.data);
                allocator_=&replacement;entries_.data=data;entries_.capacity=static_cast<std::int32_t>(bytes>>2);
            }
        }
    }
    tables.Initialize(characters); // unconditional, including same allocator/OOM
}
void FileSystemRegistry::ReleaseArrayOnly(){
    if(entries_.data)allocator_->release(allocator_->context,entries_.data);
    // Original process-exit callback does not clear the stored words and does
    // not invoke filesystem deleting methods. It is not an ordinary Clear.
}
void FileSystemRegistry::ResetStartupStorage(ContainerAllocator& allocator) noexcept {
    entries_={};allocator_=&allocator;
}
void InitializeFileSystemGlobals(FileSystemRegistry& registry,FileSynchronizationState& synchronization,
        ContainerAllocator& defaultAllocator,ProcessExitRegistration callbacks){
    synchronization.lockCell=nullptr; // enabled byte is untouched
    registry.ResetStartupStorage(defaultAllocator);
    callbacks.add(callbacks.context,[](void* value){static_cast<FileSystemRegistry*>(value)->ReleaseArrayOnly();},&registry);
}
std::int32_t GetFileDescriptor(FileHandle* handle,DiskFileTable& table){
    if(!handle)return -1;
    if(handle->id>=table.files.size())throw StreamError("native CRT descriptor lookup indexes outside its FILE table");
    auto* file=table.files[handle->id];return file?table.api.Descriptor(file):-1;
}
MountedPhysicalFileSystem::MountedPhysicalFileSystem(const char* path,PhysicalMountContext& context,void* storage)
    :PhysicalFileSystem(path,context.files,context.strings,context.searches,context.searchWorkspace),
     objectHeap_(context.objects),nativeStorage_(storage) {}
void MountedPhysicalFileSystem::Destroy(){Delete(1);}
void MountedPhysicalFileSystem::Delete(std::uint32_t flags){
    // Native ordinary base destructor 0079BF14 only replaces the vtable. It
    // neither closes FILE slots nor owns other data. Post-destruction virtual
    // calls lie outside both the native and C++ object-lifetime contract.
    if(flags&1){objectHeap_.release(objectHeap_.context,nativeStorage_);delete this;}
}
MountedPhysicalFileSystem* MountPhysicalFileSystem(FileSystemRegistry& registry,const char* path,
        std::int32_t priority,PhysicalMountContext& context){
    auto* storage=context.objects.allocate(context.objects.context,0x84);
    auto* filesystem=storage?new MountedPhysicalFileSystem(path,context,storage):nullptr;
    return static_cast<MountedPhysicalFileSystem*>(registry.Register(filesystem,priority));
}
}
