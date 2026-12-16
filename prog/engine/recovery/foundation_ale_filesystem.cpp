#include "foundation_ale_filesystem.h"

namespace lrc::foundation {
AleFileSystem::AleFileSystem(const char* name,AleFileSystemContext& context,void* storage)
    :context_(context),nativeStorage_(storage),
     archive_(name,context.files,context.archiveHeap,context.handles,context.strings,
              context.objects,context.caseTables,context.archiveWorkspace) {}
void AleFileSystem::Destroy(){Delete(1);}
void AleFileSystem::Delete(std::uint32_t flags){
    archive_.Release();
    if(flags&1){
        context_.objects.release(context_.objects.context,nativeStorage_);
        delete this; // releases only the host semantic context, not native data again
    }
}
bool AleFileSystem::IsReady(){return archive_.IsReady();}
std::uint32_t AleFileSystem::Open(const char* name,std::uint32_t flags){return archive_.Open(name,flags);}
std::int32_t AleFileSystem::Close(std::uint32_t id){return archive_.Close(id);}
std::int32_t AleFileSystem::Read(std::uint32_t id,void* out,std::int32_t bytes){return archive_.Read(id,out,bytes);}
std::int32_t AleFileSystem::Write(std::uint32_t id,const void* source,std::int32_t bytes){return archive_.Write(id,source,bytes);}
std::int32_t AleFileSystem::Seek(std::uint32_t id,std::int32_t offset,std::int32_t origin){return archive_.Seek(id,offset,origin);}
std::int32_t AleFileSystem::Tell(std::uint32_t id){return archive_.Tell(id);}
std::int32_t AleFileSystem::GetSize(std::uint32_t id){return archive_.GetSize(id);}
AleSearch AleFileSystem::Search() noexcept {
    return {archive_.Entries(),archive_.EntryCount(),context_.caseTables,context_.archiveHeap,
            context_.searches,context_.searchWorkspace};
}
std::int32_t AleFileSystem::FindFirst(const char* pattern,std::uint32_t flags,FileSearch& result){return Search().Begin(pattern,flags,&result);}
std::int32_t AleFileSystem::FindNext(FileSearch& result){return Search().Next(result);}
std::int32_t AleFileSystem::FindClose(FileSearch& result){return Search().End(&result);}
void AleFileSystem::GetPhysicalPath(const char* path,StringBuffer& output){FormatPhysicalName(path,output);}
bool AleFileSystem::FormatPhysicalName(const char* path,StringBuffer& output){
    if(!archive_.IsReady())return false;
    StringPrintf(output,context_.formatWorkspace,256,"%s|%s",archive_.ArchivePath(),path);
    return true; // native ignores the formatter's negative/OOM return
}
bool AleFileSystem::Exists(const char* path){return archive_.Exists(path);}
bool AleFileSystem::ExistsPath(const char* path){return archive_.ExistsDirectory(path);}
bool AleFileSystem::IsArchive(){return true;}
bool AleFileSystem::RenameFile(const char*,const char*,std::uint32_t) const noexcept{return false;}
bool AleFileSystem::RemoveFile(const char*,std::uint32_t) noexcept{return false;}
bool AleFileSystem::CreateDirectories(const char* path,std::uint32_t flags) const noexcept{return archive_.AcceptDirectoryOperation(path,flags);}
bool AleFileSystem::DeleteDirectory(const char* path,std::uint32_t flags) const noexcept{return archive_.AcceptDirectoryOperation(path,flags);}
AleFileSystem* MountAleFileSystem(FileSystemRegistry& registry,const char* filename,
                                std::int32_t priority,AleFileSystemContext& context){
    auto* storage=context.objects.allocate(context.objects.context,0x10c);
    if(!storage)return nullptr;
    auto* filesystem=new AleFileSystem(filename,context,storage);
    if(!filesystem->IsReady()){filesystem->Delete(1);return nullptr;}
    return static_cast<AleFileSystem*>(registry.Register(filesystem,priority));
}
}
