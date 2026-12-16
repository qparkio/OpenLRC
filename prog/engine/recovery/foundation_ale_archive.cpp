#include "foundation_ale_archive.h"
#include "foundation_sort.h"
#include "resource_paths.h"
#include <cstring>
#include <new>

namespace lrc::foundation {
namespace {
std::int32_t Signed(std::uint32_t value) {
    std::int32_t result;std::memcpy(&result,&value,4);return result;
}
std::uint32_t Word(const std::uint8_t* b) {
    return std::uint32_t(b[0]) | std::uint32_t(b[1])<<8 | std::uint32_t(b[2])<<16 | std::uint32_t(b[3])<<24;
}
std::int32_t AppendRecord(RawStorage& records, ContainerAllocator& allocator,
                          std::uint32_t stride, const void* source=nullptr) {
    const auto index=records.count;
    if (index+1 > records.capacity) {
        const auto bytes=static_cast<std::uint32_t>((index+8)/8*8)*stride;
        auto* data=static_cast<std::uint8_t*>(allocator.reallocate(allocator.context,records.data,bytes));
        const auto actual=allocator.getSize(allocator.context,data);
        if (!data) return InsertRecords(records,allocator,index,1,stride,source,8);
        records.data=data;records.capacity=static_cast<std::int32_t>(actual/stride);
    }
    ++records.count;
    if (source) std::memcpy(records.data+std::size_t(index)*stride,source,stride);
    return index;
}
void NormalizeAllocated(StringBuffer& value) {
    if (value.Data() && value.Storage().count>0) {
        const auto normalized=paths::Normalize(value.CStr());
        // This lookup calls the raw in-place normalizer, so count is left at
        // its pre-normalization value. The accessible C string is shortened.
        std::memcpy(value.Data(),normalized.c_str(),normalized.size()+1);
    }
}
}

AleArchive::AleArchive(const char* filename, DiskFileTable& table,
        ContainerAllocator& archiveHeap,AleHandleAllocator handles,
        ContainerAllocator& temporary,FileDescriptorHeap objectDelete,
        FileNameCaseTables& tables,AleWorkspace& workspace)
    : table_(table),archiveHeap_(archiveHeap),handleAllocator_(handles),
      temporaryAllocator_(temporary),delete_(objectDelete),tables_(tables),workspace_(workspace) {
    if (!filename) throw StreamError("native ALE constructor requires a filename");
    const auto* openName=filename[0]=='.' && filename[1]=='/'?filename+2:filename;
    if (table_.synchronized) table_.api.Lock();
    for (std::uint32_t i=0;i<table_.files.size();++i) if (!table_.files[i]) {
        diskSlot_=static_cast<std::int32_t>(i);table_.files[i]=reinterpret_cast<void*>(1);break;
    }
    if (table_.synchronized) table_.api.Unlock();
    if (diskSlot_==-1) return;
    auto*& file=table_.files[diskSlot_];file=table_.api.Open(openName,"rb");
    if (!file) {diskSlot_=-1;return;}
    table_.api.FullPath(path_.data(),filename,228);
    if (table_.api.Read(workspace_.header.data(),12,file)!=12 ||
        std::memcmp(workspace_.header.data(),"ALE\x1b",4)!=0) {CloseDisk();return;}
    const auto offset=Signed(Word(workspace_.header.data()+4));
    if (table_.api.Seek(file,offset,0)==-1) {CloseDisk();return;}
    const auto bytes=Word(workspace_.header.data()+8);
    if (bytes) {
        entries_=static_cast<AleEntry*>(archiveHeap_.allocate(archiveHeap_.context,bytes));
        if (!entries_) {CloseDisk();return;}
    }
    if (table_.api.Read(entries_,bytes,file)!=bytes) {
        // Native leaves +08 dangling after this free. A caller must not invoke
        // Release again with a real deallocator after this malformed-file path.
        archiveHeap_.release(archiveHeap_.context,entries_);CloseDisk();return;
    }
    entryCount_=static_cast<std::int32_t>(bytes/sizeof(AleEntry));directoryOffset_=offset;
    for (std::int32_t i=0;i<entryCount_;++i) {
        if (!std::memchr(entries_[i].name,0,sizeof entries_[i].name))
            throw StreamError("unterminated ALE name would read beyond its record");
        const auto normalized=paths::Normalize(entries_[i].name);
        std::memcpy(entries_[i].name,normalized.c_str(),normalized.size()+1);
    }
    SortRecords(entries_,entryCount_,sizeof(AleEntry),CompareEntries,&tables_);
}
void AleArchive::CloseDisk() {
    if (diskSlot_==-1) return;
    if (table_.synchronized) table_.api.Lock();
    if (auto* file=table_.files[diskSlot_]) {
        table_.api.Close(file);table_.files[diskSlot_]=nullptr;
    }
    if (table_.synchronized) table_.api.Unlock();
    diskSlot_=-1;
}
void AleArchive::Release() {
    CloseDisk();
    if (entries_) {archiveHeap_.release(archiveHeap_.context,entries_);entries_=nullptr;}
    if (tree_) {DeleteDirectory(tree_);tree_=nullptr;}
    if (openFiles_.data) handleAllocator_.storage.release(handleAllocator_.storage.context,openFiles_.data);
    // The native member destructor does not zero the freed Tab words.
}
bool AleArchive::IsReady() const noexcept {return diskSlot_!=-1;}
int AleArchive::CompareEntries(void* c,const void* left,const void* right) {
    const auto& l=*static_cast<const AleEntry*>(left);const auto& r=*static_cast<const AleEntry*>(right);
    const auto order=CompareFileNames(*static_cast<FileNameCaseTables*>(c),l.name,r.name);
    if (order || l.removed==r.removed) return order;
    return l.removed?1:-1;
}
int AleArchive::CompareDirectoryPointers(void* c,const void* l,const void* r) {
    return CompareFileNames(*static_cast<FileNameCaseTables*>(c),
        (*static_cast<AleDirectory* const*>(l))->name,(*static_cast<AleDirectory* const*>(r))->name);
}
int AleArchive::CompareEntryKey(void* c,const void* key,const void* record) {
    const auto& entry=*static_cast<const AleEntry*>(record);
    const auto order=CompareFileNames(*static_cast<FileNameCaseTables*>(c),static_cast<const char*>(key),entry.name);
    return order?order:entry.removed?-1:0;
}
int AleArchive::CompareTreeFileKey(void* c,const void* l,const void* r) {
    return CompareFileNames(*static_cast<FileNameCaseTables*>(c),static_cast<const char*>(l),static_cast<const char*>(r));
}
int AleArchive::CompareDirectoryKey(void* c,const void* key,const void* record) {
    return CompareFileNames(*static_cast<FileNameCaseTables*>(c),static_cast<const char*>(key),
        (*static_cast<AleDirectory* const*>(record))->name);
}
AleDirectory* AleArchive::CreateDirectory(const char* name) {
    auto* memory=archiveHeap_.allocate(archiveHeap_.context,sizeof(AleDirectory));
    if (!memory) return nullptr;
    auto* directory=new(memory) AleDirectory;
    directory->directoryAllocator=&archiveHeap_;directory->fileAllocator=&archiveHeap_;
    if (!name) directory->name[0]=0; // 0079F908, unnamed root
    else {
        const auto length=std::strlen(name);
        if (length>=sizeof directory->name) throw StreamError("native ALE directory name overflow");
        std::memcpy(directory->name,name,length+1);
    }
    return directory;
}
void AleArchive::DeleteDirectory(AleDirectory* directory) {
    for (std::int32_t i=0;i<directory->directories.count;++i)
        if (auto* child=reinterpret_cast<AleDirectory**>(directory->directories.data)[i]) DeleteDirectory(child);
    if (directory->files.data) directory->fileAllocator->release(directory->fileAllocator->context,directory->files.data);
    if (directory->directories.data) directory->directoryAllocator->release(directory->directoryAllocator->context,directory->directories.data);
    delete_.release(delete_.context,directory);
}
bool AleArchive::InsertTreeFile(AleDirectory& directory,char* name,std::int32_t entry) {
    if (auto* slash=std::strchr(name,'\\')) {
        *slash=0;
        auto** children=reinterpret_cast<AleDirectory**>(directory.directories.data);
        for (std::int32_t i=0;i<directory.directories.count;++i) {
            if (CompareFileNames(tables_,children[i]->name,name)==0) {
                *slash='\\';return InsertTreeFile(*children[i],slash+1,entry);
            }
        }
        auto* child=CreateDirectory(name);
        if (!child) return false; // native leaves the separator overwritten
        const auto index=AppendRecord(directory.directories,*directory.directoryAllocator,4,&child);
        if (index<0) {DeleteDirectory(child);return false;}
        *slash='\\';return InsertTreeFile(*child,slash+1,entry);
    }
    const auto index=AppendRecord(directory.files,*directory.fileAllocator,sizeof(AleTreeFile));
    if (index<0) return false;
    auto& file=reinterpret_cast<AleTreeFile*>(directory.files.data)[index];
    const auto length=std::strlen(name);
    if (length>=sizeof file.name) throw StreamError("native ALE tree leaf name overflow");
    std::memcpy(file.name,name,length+1);file.entry=entry;return true;
}
void AleArchive::SortDirectory(AleDirectory& directory) {
    SortRecords(directory.files.data,directory.files.count,sizeof(AleTreeFile),CompareTreeFileKey,&tables_);
    SortRecords(directory.directories.data,directory.directories.count,4,CompareDirectoryPointers,&tables_);
    for (std::int32_t i=0;i<directory.directories.count;++i)
        SortDirectory(*reinterpret_cast<AleDirectory**>(directory.directories.data)[i]);
}
bool AleArchive::BuildDirectoryTree() {
    if (tree_) DeleteDirectory(tree_);
    tree_=CreateDirectory(nullptr);
    if (!tree_) return false;
    for (std::int32_t i=0;i<entryCount_;++i) if (!entries_[i].removed)
        if (!InsertTreeFile(*tree_,entries_[i].name,i)) {
            DeleteDirectory(tree_);return false; // original leaves a dangling tree pointer
        }
    SortDirectory(*tree_);return true;
}
std::int32_t AleArchive::FindEntry(const char* name) {
    StringBuffer query(temporaryAllocator_);if(name)query.Assign(name);NormalizeAllocated(query);
    auto* remaining=const_cast<char*>(query.CStr());
    auto* directory=tree_;
    if (!directory && BuildDirectoryTree()) directory=tree_;
    if (directory) {
        while (auto* slash=std::strchr(remaining,'\\')) {
            *slash=0;
            const auto* match=static_cast<AleDirectory* const*>(FindRecord(remaining,directory->directories.data,
                directory->directories.count,4,CompareDirectoryKey,&tables_));
            *slash='\\';if(!match)return -1;directory=*match;remaining=slash+1;
        }
        const auto* match=static_cast<const AleTreeFile*>(FindRecord(remaining,directory->files.data,
            directory->files.count,sizeof(AleTreeFile),CompareTreeFileKey,&tables_));
        return match?match->entry:-1;
    }
    const auto* match=static_cast<const AleEntry*>(FindRecord(remaining,entries_,entryCount_,sizeof(AleEntry),CompareEntryKey,&tables_));
    return match?static_cast<std::int32_t>(match-entries_):-1;
}
bool AleArchive::Exists(const char* name) {
    StringBuffer query(temporaryAllocator_);if(name)query.Assign(name);NormalizeAllocated(query);
    for (std::int32_t i=0;i<entryCount_;++i)
        if (!entries_[i].removed && CompareFileNames(tables_,query.CStr(),entries_[i].name)==0) return true;
    return false;
}
bool AleArchive::ExistsDirectory(const char* name) {
    StringBuffer query(temporaryAllocator_);if(name)query.Assign(name);NormalizeAllocated(query);
    const auto length=static_cast<std::int32_t>(std::strlen(query.CStr()));
    for (std::int32_t i=0;i<entryCount_;++i) if (!entries_[i].removed)
        if (CompareFileNamePrefix(tables_,query.CStr(),entries_[i].name,length)==0 && entries_[i].name[length]=='\\') return true;
    return false;
}
std::uint32_t AleArchive::Open(const char* name,std::uint32_t flags) {
    if (flags&0x16) return 0xffffffffu;
    const auto entry=FindEntry(name);if(entry==-1)return 0xffffffffu;
    const auto index=AppendRecord(openFiles_,handleAllocator_.storage,sizeof(AleOpenFile));
    if(index==-1)return 0xffffffffu;
    reinterpret_cast<AleOpenFile*>(openFiles_.data)[index]={entry,0};return index;
}
AleOpenFile* AleArchive::ValidFile(std::uint32_t id) const noexcept {
    if (Signed(id)<0 || Signed(id)>=openFiles_.count) return nullptr;
    auto* record=reinterpret_cast<AleOpenFile*>(openFiles_.data)+id;
    return record->entry==-1?nullptr:record;
}
std::int32_t AleArchive::Close(std::uint32_t id) {
    auto* file=ValidFile(id);if(!file)return -1;
    file->entry=-1;
    auto count=openFiles_.count;
    while(count>0 && reinterpret_cast<AleOpenFile*>(openFiles_.data)[count-1].entry==-1)--count;
    if(count<openFiles_.count) {
        openFiles_.count=count;
        handleAllocator_.resizeInPlace(handleAllocator_.storage.context,openFiles_.data,static_cast<std::uint32_t>(count)*8);
        openFiles_.capacity=static_cast<std::int32_t>(handleAllocator_.storage.getSize(handleAllocator_.storage.context,openFiles_.data)/8);
    }
    return 0;
}
std::int32_t AleArchive::Read(std::uint32_t id,void* out,std::int32_t bytes) {
    auto* file=ValidFile(id);if(!file)return -1;
    auto* disk=table_.files[diskSlot_];const auto& entry=entries_[file->entry];
    const auto offset=Signed(std::uint32_t(entry.offset)+std::uint32_t(file->position));
    if(table_.api.Seek(disk,offset,0)==-1)return -1;
    // The original reloads both cursor storage and FILE* after backend calls.
    file=reinterpret_cast<AleOpenFile*>(openFiles_.data)+id;
    const auto remaining=Signed(std::uint32_t(entries_[file->entry].size)-std::uint32_t(file->position));
    const auto requested=bytes<remaining?bytes:remaining;
    disk=table_.files[diskSlot_];
    const auto read=Signed(table_.api.Read(out,static_cast<std::uint32_t>(requested),disk));
    if(read!=-1) {
        file=reinterpret_cast<AleOpenFile*>(openFiles_.data)+id;
        file->position=Signed(std::uint32_t(file->position)+std::uint32_t(read));
    }
    return read;
}
std::int32_t AleArchive::Write(std::uint32_t,const void*,std::int32_t) const noexcept {return -1;}
std::int32_t AleArchive::Seek(std::uint32_t id,std::int32_t offset,std::int32_t origin) {
    auto* file=ValidFile(id);if(!file)return -1;
    if(origin==0)file->position=offset;
    else if(origin==1)file->position=Signed(std::uint32_t(file->position)+std::uint32_t(offset));
    else if(origin==2)file->position=Signed(std::uint32_t(entries_[file->entry].size)+std::uint32_t(offset));
    else return -1;
    // An unsuccessful seek retains the invalid position. It is not rolled back.
    if(file->position<0 || file->position>entries_[file->entry].size)return -1;
    return file->position;
}
std::int32_t AleArchive::Tell(std::uint32_t id) const noexcept {
    const auto* file=ValidFile(id);return file?file->position:-1;
}
std::int32_t AleArchive::GetSize(std::uint32_t id) const noexcept {
    const auto* file=ValidFile(id);return file?entries_[file->entry].size:-1;
}
bool AleArchive::AcceptDirectoryOperation(const char*,std::uint32_t flags) const noexcept {return (flags&0x10)==0;}
}
