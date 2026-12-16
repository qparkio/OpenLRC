#include "RecoveredLocalization.h"
#include "../recovery/foundation.h"
#include <cstring>
#include <stdexcept>

namespace lrc::localization {
namespace {
unsigned char Lower(unsigned char c) { return c>='A' && c<='Z' ? c+32 : c; }
bool Equal(const char* a,const char* b) {
    while (*a && Lower(static_cast<unsigned char>(*a))==Lower(static_cast<unsigned char>(*b))) { ++a; ++b; }
    return Lower(static_cast<unsigned char>(*a))==Lower(static_cast<unsigned char>(*b));
}
// Native _strnicmp compares only this prefix. The caller deliberately does not
// require the child's name to end here ("a/entry" can match child "alpha").
bool EqualPrefix(const char* a,const char* b,std::size_t count) {
    while (count--) {
        if (Lower(static_cast<unsigned char>(*a))!=Lower(static_cast<unsigned char>(*b))) return false;
        if (!*a) return true;
        ++a; ++b;
    }
    return true;
}
StringFile& File(Catalog& c,std::int32_t index) { return reinterpret_cast<StringFile*>(c.files.data)[index]; }
StringLocation& Location(Catalog& c,StringId id) { return reinterpret_cast<StringLocation*>(c.locations.data)[id]; }
DirectoryEntry& Entry(Directory& d,std::int32_t index) { return reinterpret_cast<DirectoryEntry*>(d.entries.data)[index]; }
Directory*& Child(Directory& d,std::int32_t index) { return reinterpret_cast<Directory**>(d.children.data)[index]; }
bool Valid(const Catalog& c,StringId id) { return id>=0 && id<c.locations.count; }
std::int32_t FindEntry(Directory& directory,const char* name) {
    for (std::int32_t i=0;i<directory.entries.count;++i) if (Equal(name,Entry(directory,i).name)) return Entry(directory,i).id;
    return -1;
}
std::int32_t Append(RawStorage& storage,ContainerAllocator& allocator,std::uint32_t stride,const void* source=nullptr) {
    auto index=storage.count;
    if (index+1>storage.capacity) {
        const auto bytes=std::uint32_t((index+8)/8*8)*stride;
        auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,storage.data,bytes));
        const auto actual=allocator.getSize(allocator.context,next);
        if (!next) return foundation::InsertRecords(storage,allocator,index,1,stride,source,8);
        storage.data=next;
        storage.capacity=static_cast<std::int32_t>(actual/stride);
        index=storage.count;
    }
    if (source) std::memmove(storage.data+std::uint32_t(index)*stride,source,stride);
    storage.count=index+1;
    return index;
}
void RequireIndex(std::int32_t index) {
    if (index<0) throw foundation::StreamError("localization native write before array after allocation failure");
}
char* Duplicate(const char* text,ContainerAllocator& allocator) {
    return foundation::DuplicateString(text,{&allocator,[](void* context,std::size_t bytes)->void* {
        auto& a=*static_cast<ContainerAllocator*>(context);
        return a.allocate(a.context,static_cast<std::uint32_t>(bytes));
    }});
}
void DiagnosticAt(Catalog& catalog,std::int32_t line,Diagnostic kind,const char* name,const char* scope) {
    catalog.callbacks.setDiagnosticContext(catalog.callbacks.context,line);
    catalog.callbacks.fatal(catalog.callbacks.context,kind,name,scope);
}
}

Directory* FindDirectory(Directory& start,const char* path) {
    auto* directory=&start;
    while (*path) {
        auto* end=path;
        while (*end && *end!='/') ++end;
        Directory* next=nullptr;
        for (std::int32_t i=0;i<directory->children.count;++i) {
            auto* candidate=Child(*directory,i);
            const auto length=static_cast<std::size_t>(end-path);
            if (std::strlen(candidate->name)==length && EqualPrefix(path,candidate->name,length)) { next=candidate; break; }
        }
        if (!next) return nullptr;
        directory=next;
        path=*end ? end+1 : end;
    }
    return directory;
}

void PrependDirectoryPath(Directory& start,StringBuffer& text) {
    // All original call sites initialize this String, even for an empty suffix.
    // A failed initialization can lead to an unterminated native write; expose
    // that unsafe domain rather than silently inserting a new terminator.
    if (text.Storage().count==0) throw foundation::StreamError("localization path requires an initialized native String");
    auto* directory=&start;
    do {
        const auto length=std::strlen(directory->name);
        const auto inserted=text.InsertBytes(0,directory->name,static_cast<std::int32_t>(length+1));
        if (inserted<0) {
            if (text.Storage().capacity<static_cast<std::int32_t>(length+1))
                throw foundation::StreamError("localization path write exceeds old allocation after failed insertion");
            std::memcpy(text.Data(),directory->name,length+1);
        }
        text.Data()[length]='/';
        directory=directory->parent;
    } while (directory);
}

void SelectScope(Catalog& catalog,const char* path,bool reportMissing) {
    if (!catalog.root) return;
    if (!path) { catalog.current=catalog.root; return; }
    auto* base=catalog.current ? catalog.current : catalog.root;
    if (*path=='/') base=catalog.root;
    auto* found=FindDirectory(*base,*path=='/' ? path+1 : path);
    if (found) { catalog.current=found; return; }
    if (!reportMissing) return;
    catalog.callbacks.setDiagnosticContext(catalog.callbacks.context,212);
    if (!catalog.current) {
        catalog.callbacks.fatal(catalog.callbacks.context,Diagnostic::MissingScope,path,"<NULL>");
        return;
    }
    StringBuffer fullPath(*catalog.temporary);
    foundation::StringPrintf(fullPath,*catalog.format,256,"");
    PrependDirectoryPath(*catalog.current,fullPath);
    catalog.callbacks.fatal(catalog.callbacks.context,Diagnostic::MissingScope,path,fullPath.CStr());
}

Directory* AllocateDirectory(Catalog& catalog,const char* name,Directory* parent) {
    auto& allocator=*catalog.permanent;
    auto* directory=static_cast<Directory*>(allocator.allocate(allocator.context,sizeof(Directory)));
    if (!directory) return nullptr;
    directory->children={};
    directory->childAllocator=catalog.permanent;
    directory->entries={};
    directory->entryAllocator=catalog.permanent;
    directory->name=Duplicate(name,*catalog.permanent);
    if (!directory->name) DiagnosticAt(catalog,46,Diagnostic::DirectoryNameAllocation,nullptr,nullptr);
    directory->parent=parent;
    return directory;
}

bool AddEntry(Catalog& catalog,Directory& directory,const char* name,std::int32_t file,std::int32_t stringIndex) {
    if (FindEntry(directory,name)>=0) return false;
    const auto token=Append(catalog.locations,*catalog.locationAllocator,8);
    RequireIndex(token);
    Location(catalog,token)={file,stringIndex};
    const auto index=Append(directory.entries,*directory.entryAllocator,8);
    RequireIndex(index);
    Entry(directory,index).id=token;
    Entry(directory,index).name=Duplicate(name,*catalog.permanent);
    if (!Entry(directory,index).name) DiagnosticAt(catalog,103,Diagnostic::EntryNameAllocation,nullptr,nullptr);
    return true;
}

StringId AddTemporaryString(Catalog& catalog,Directory& directory,char* path,const char* fullName) {
    auto* separator=std::strchr(path,'/');
    if (!separator) {
        const auto found=FindEntry(directory,path);
        if (found>=0) return found;
        auto& missing=File(catalog,0);
        const auto stringIndex=Append(missing.strings,*missing.stringAllocator,4);
        RequireIndex(stringIndex);
        auto** strings=reinterpret_cast<char**>(missing.strings.data);
        strings[stringIndex]=nullptr;
        const auto length=std::strlen(fullName);
        auto& allocator=*catalog.permanent;
        strings[stringIndex]=static_cast<char*>(allocator.allocate(allocator.context,static_cast<std::uint32_t>(length+3)));
        if (!strings[stringIndex]) throw foundation::StreamError("localization placeholder write through null allocation");
        std::memcpy(strings[stringIndex]+1,fullName,length+1);
        strings[stringIndex][0]=31;
        strings[stringIndex][length+1]=31;
        strings[stringIndex][length+2]=0;
        const auto token=Append(catalog.locations,*catalog.locationAllocator,8);
        RequireIndex(token);
        Location(catalog,token)={0,stringIndex};
        const auto entry=Append(directory.entries,*directory.entryAllocator,8);
        RequireIndex(entry);
        Entry(directory,entry).id=token;
        Entry(directory,entry).name=Duplicate(path,*catalog.permanent);
        if (!Entry(directory,entry).name) DiagnosticAt(catalog,170,Diagnostic::EntryNameAllocation,nullptr,nullptr);
        return token;
    }
    const auto prefixLength=static_cast<std::size_t>(separator-path);
    std::int32_t child=0;
    while (child<directory.children.count && !EqualPrefix(path,Child(directory,child)->name,prefixLength)) ++child;
    if (child>=directory.children.count) {
        *separator=0;
        auto* created=AllocateDirectory(catalog,path,&directory);
        *separator='/';
        const auto inserted=Append(directory.children,*directory.childAllocator,4,&created);
        RequireIndex(inserted);
    }
    auto* next=Child(directory,child);
    if (!next) throw foundation::StreamError("localization recurses through null directory allocation");
    return AddTemporaryString(catalog,*next,separator+1,fullName);
}

StringToken* Acquire(Catalog& catalog,StringToken& output,char* path,bool createMissing) {
    if (!path || !catalog.root) { output.id=-1; return &output; }
    const bool absolute=*path=='/';
    auto* relative=absolute ? path+1 : path;
    if (!absolute && !catalog.current) catalog.current=catalog.root;
    auto* base=absolute ? catalog.root : catalog.current;
    auto* directory=base;
    auto* slash=std::strrchr(relative,'/');
    const char* name=relative;
    if (slash) {
        *slash=0;
        directory=FindDirectory(*base,relative);
        *slash='/';
        name=slash+1;
    }
    auto token=directory ? FindEntry(*directory,name) : -1;
    if (token<0 && createMissing) {
        if (absolute) token=AddTemporaryString(catalog,*catalog.root,relative,path);
        else {
            StringBuffer fullPath(*catalog.temporary);
            foundation::StringPrintf(fullPath,*catalog.format,256,"%s",path);
            PrependDirectoryPath(*catalog.current,fullPath);
            token=AddTemporaryString(catalog,*catalog.current,path,fullPath.CStr());
        }
    }
    AddReference(catalog,token);
    output.id=token;
    return &output;
}

void AddReference(Catalog& catalog,StringId id) {
    if (!Valid(catalog,id)) return;
    if (File(catalog,Location(catalog,id).file).references==0)
        catalog.callbacks.loadFile(catalog.callbacks.context,catalog,Location(catalog,id).file);
    auto& count=File(catalog,Location(catalog,id).file).references;
    count=static_cast<std::int32_t>(std::uint32_t(count)+1);
}
void Release(Catalog& catalog,StringId id) {
    if (!Valid(catalog,id)) return;
    auto& count=File(catalog,Location(catalog,id).file).references;
    if (count) count=static_cast<std::int32_t>(std::uint32_t(count)-1);
}
const char* Text(Catalog& catalog,const StringToken& token) {
    if (token.id==-1) return "??string_not_found??";
    if (!Valid(catalog,token.id)) DiagnosticAt(catalog,199,Diagnostic::BadStringId,nullptr,nullptr);
    if (!Valid(catalog,token.id)) throw foundation::StreamError("localization invalid ID dereference after resumable diagnostic");
    const auto& location=Location(catalog,token.id);
    return reinterpret_cast<char**>(File(catalog,location.file).strings.data)[location.index];
}

void InitializeArrays(Catalog& catalog,CatalogStartup& startup) {
    auto& first=startup.defaultAllocator(startup.context);
    catalog.files={}; catalog.fileAllocator=&first;
    startup.registerExit(startup.context,ExitOperation::ReleaseFileArray);
    auto& second=startup.defaultAllocator(startup.context);
    catalog.locations={}; catalog.locationAllocator=&second;
    startup.registerExit(startup.context,ExitOperation::ReleaseLocationArray);
    startup.firstModule=nullptr;
    startup.secondModule=nullptr;
}
void ReleaseFileArrayAtExit(Catalog& catalog) {
    if (catalog.files.data) catalog.fileAllocator->release(catalog.fileAllocator->context,catalog.files.data);
}
void ReleaseLocationArrayAtExit(Catalog& catalog) {
    if (catalog.locations.data) catalog.locationAllocator->release(catalog.locationAllocator->context,catalog.locations.data);
}
}
