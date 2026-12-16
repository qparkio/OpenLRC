#include "RecoveredLocalizationFiles.h"
#include "../recovery/foundation.h"
#include <cstring>
#include <new>

namespace lrc::localization {
namespace {
[[noreturn]] void Unsafe(const char* message){throw foundation::StreamError(message);}
ContainerAllocator& Required(ContainerAllocator* p){if(!p)Unsafe("native localization null allocator boundary");return *p;}
StringFile& File(Catalog& c,std::int32_t i){if(i<0||i>=c.files.count)Unsafe("native localization invalid file index");return reinterpret_cast<StringFile*>(c.files.data)[i];}
unsigned char Lower(unsigned char c){return c>='A'&&c<='Z'?c+32:c;}
bool Equal(const char* a,const char* b){while(*a&&Lower(*a)==Lower(*b)){++a;++b;}return Lower(*a)==Lower(*b);}
std::int32_t Append(RawStorage& s,ContainerAllocator& a,std::uint32_t stride,const void* source=nullptr){
    const auto index=s.count;
    if(index+1>s.capacity){
        auto* next=static_cast<unsigned char*>(a.reallocate(a.context,s.data,std::uint32_t((index+8)/8*8)*stride));
        const auto bytes=a.getSize(a.context,next);
        if(!next)return foundation::InsertRecords(s,a,index,1,stride,source,8);
        s.data=next;s.capacity=std::int32_t(bytes/stride);
    }
    if(source)std::memcpy(s.data+std::uint32_t(index)*stride,source,stride);
    s.count=index+1;return index;
}
char* Duplicate(const char* text,ContainerAllocator& a){
    return foundation::DuplicateString(text,{&a,[](void* p,std::size_t n)->void*{auto& a=*static_cast<ContainerAllocator*>(p);return a.allocate(a.context,std::uint32_t(n));}});
}
void Report(CatalogFileDiagnostics d,std::int32_t line,FileDiagnostic kind,const char* name){d.sourceContext(d.context,line);d.fatal(d.context,kind,name);}
const char* Token(const parsing::ParserRecord& p){return p.token.data&&p.token.count>0?reinterpret_cast<const char*>(p.token.data):"";}
// The native parsers copy their token even where ParseCatalogText never uses
// its value. Keep the exact alloc/getSize/copy/free sequence and OOM fallback.
struct CopiedToken {
    ContainerAllocator& allocator;RawStorage storage;
    explicit CopiedToken(parsing::ParserRecord& p):allocator(Required(p.tokenAllocator)){
        if(!p.token.count)return;
        auto* next=static_cast<unsigned char*>(allocator.allocate(allocator.context,std::uint32_t(p.token.count)));
        const auto bytes=allocator.getSize(allocator.context,next);
        if(next){storage={std::int32_t(bytes),p.token.count,next};std::memcpy(next,p.token.data,std::uint32_t(p.token.count));}
    }
    ~CopiedToken(){if(storage.data)allocator.release(allocator.context,storage.data);}
    const char* Text()const{return storage.data&&storage.count>0?reinterpret_cast<const char*>(storage.data):"";}
};
void FreeText(Catalog& c,StringFile& file){
    for(std::int32_t i=0;i<file.strings.count;++i){auto* text=reinterpret_cast<char**>(file.strings.data)[i];if(text){auto& a=Required(c.permanent);a.release(a.context,text);}}
    if(file.strings.data){auto& a=Required(file.stringAllocator);a.release(a.context,file.strings.data);}
    file.strings={};
}
parsing::ParserRecord* ReadParser(parsing::ParserContext& pc,CatalogFileIo files,
        CatalogFileDiagnostics diagnostics,const char* filename,bool registration){
    auto* handle=files.open(files.context,filename,1);
    if(!handle)Report(diagnostics,registration?356:341,FileDiagnostic::OpenFailed,filename);
    auto& a=Required(pc.main);
    auto* parser=static_cast<parsing::ParserRecord*>(a.allocate(a.context,76));
    if(parser){
        // Placement default initialization preserves untouched arithmetic words,
        // while establishing the C++ object lifetime in the native allocation.
        new(parser) parsing::ParserRecord;
        parsing::ConstructParser(*parser,pc);parser->nativeType=0xA004E0;
    }else{
        files.close(files.context,handle);Report(diagnostics,registration?358:343,FileDiagnostic::ParserAllocation,nullptr);
        Unsafe("native localization null parser virtual call after allocation diagnostic");
    }
    if(!parsing::InsertFile(*parser,pc,parsing::TranslatedStringDialect(),files.input,handle,filename)){
        files.close(files.context,handle);parsing::DeleteTranslatedStringParser(*parser,pc,1);
        Report(diagnostics,registration?360:345,FileDiagnostic::ReadFailed,filename);
        Unsafe("native localization use-after-free after read diagnostic resumes");
    }
    files.close(files.context,handle);return parser;
}
}

void ParseCatalogNames(Catalog& c,parsing::ParserRecord& p,parsing::ParserContext& pc,std::int32_t file){
    const auto& dialect=parsing::TranslatedStringDialect();auto* directory=c.root;
    std::int32_t count=0;bool previousString=false;
    while(parsing::NextToken(p,pc,dialect)!=1){
        if(p.tokenType==2){
            if(p.tokenDetail!=1)dialect.error(p,pc,dialect,"} expected");
            if(!directory)Unsafe("native localization missing current directory");
            if(!directory->parent)dialect.error(p,pc,dialect,"unmatched }");
            directory=directory->parent;previousString=false;continue;
        }
        if(p.tokenType==3){if(!previousString)dialect.error(p,pc,dialect,"group/string name expected");continue;}
        CopiedToken name(p);parsing::NextToken(p,pc,dialect);
        if(p.tokenType==3){
            if(!directory)Unsafe("native localization null directory AddEntry");
            const auto index=count++;
            if(!AddEntry(c,*directory,name.Text(),file,index))dialect.error(p,pc,dialect,"string already defined");
            previousString=true;
        }else if(p.tokenType==2&&p.tokenDetail==0){
            if(!directory)Unsafe("native localization null directory child lookup");
            Directory* child=nullptr;
            for(std::int32_t i=0;i<directory->children.count;++i){
                auto* candidate=reinterpret_cast<Directory**>(directory->children.data)[i];
                if(!candidate)Unsafe("native localization null child name access");
                if(Equal(name.Text(),candidate->name)){child=candidate;break;}
            }
            if(!child){
                child=AllocateDirectory(c,name.Text(),directory);
                // Unlike AddTemporaryString, ParseNames ignores append failure
                // and continues with its newly allocated, now unlisted child.
                Append(directory->children,Required(directory->childAllocator),4,&child);
            }
            directory=child;previousString=false;
        }else dialect.error(p,pc,dialect,"{ expected");
    }
    File(c,file).declaredStrings=count;
}

void ParseCatalogText(Catalog& c,parsing::ParserRecord& p,parsing::ParserContext& pc,
        StringFile& file,CatalogFileDiagnostics diagnostics){
    FreeText(c,file);if(!file.declaredStrings)return;
    auto count=file.declaredStrings;
    if(count<=0)file.strings.count=count;
    else{
        auto& a=Required(file.stringAllocator);
        auto* next=static_cast<unsigned char*>(a.reallocate(a.context,nullptr,std::uint32_t(count)*4));
        const auto bytes=a.getSize(a.context,next);
        if(next)file.strings={std::int32_t(bytes/4),count,next};
        else count=file.strings.count;
    }
    if(count>0)std::memset(file.strings.data,0,std::uint32_t(count)*4);
    const auto& dialect=parsing::TranslatedStringDialect();std::int32_t index=0;bool previousString=false;
    while(parsing::NextToken(p,pc,dialect)!=1){
        if(p.tokenType==2){if(p.tokenDetail!=1)dialect.error(p,pc,dialect,"} expected");previousString=false;continue;}
        if(p.tokenType==3){
            if(!previousString)dialect.error(p,pc,dialect,"group/string name expected");
            const auto at=index-1;
            if(at<0||at>=file.strings.count||p.token.count<=1)continue;
            auto** strings=reinterpret_cast<char**>(file.strings.data);auto* old=strings[at];
            const auto oldBytes=old?std::strlen(old):0;
            auto& a=Required(c.permanent);
            auto* combined=static_cast<char*>(a.allocate(a.context,std::uint32_t(oldBytes)+std::uint32_t(p.token.count)));
            if(!combined)Unsafe("native localization concatenation null write after allocation failure");
            if(oldBytes)std::memcpy(combined,old,oldBytes);
            std::memcpy(combined+oldBytes,p.token.data,std::uint32_t(p.token.count));
            auto& current=Required(c.permanent);current.release(current.context,reinterpret_cast<char**>(file.strings.data)[at]);
            reinterpret_cast<char**>(file.strings.data)[at]=combined;continue;
        }
        CopiedToken name(p);parsing::NextToken(p,pc,dialect);
        if(p.tokenType==3){
            if(index>=file.strings.count)return;
            auto* text=Duplicate(Token(p),Required(c.permanent));reinterpret_cast<char**>(file.strings.data)[index++]=text;
            if(!text)Report(diagnostics,330,FileDiagnostic::StringAllocation,nullptr);
            previousString=true;
        }else if(p.tokenType==2&&p.tokenDetail==0)previousString=false;
        else dialect.error(p,pc,dialect,"{ expected");
    }
}
void RegisterStringFile(Catalog& c,parsing::ParserContext& pc,CatalogFileIo files,
        CatalogFileDiagnostics diagnostics,const char* filename){
    for(std::int32_t i=0;i<c.files.count;++i){const auto* name=File(c,i).filename;if(name&&Equal(name,filename))return;}
    auto* parser=ReadParser(pc,files,diagnostics,filename,true);
    const auto index=Append(c.files,Required(c.fileAllocator),28);
    if(index<0)Unsafe("native localization StringFile write before array");
    auto& file=File(c,index);
    if(filename){file.filename=Duplicate(filename,Required(c.permanent));if(!file.filename)Report(diagnostics,78,FileDiagnostic::FilenameAllocation,nullptr);}
    else file.filename=nullptr;
    file.references=file.declaredStrings=0;file.strings={};file.stringAllocator=c.permanent;
    ParseCatalogNames(c,*parser,pc,index);parsing::DeleteTranslatedStringParser(*parser,pc,1);
}
void ReloadStringFile(Catalog& c,parsing::ParserContext& pc,CatalogFileIo files,
        CatalogFileDiagnostics diagnostics,std::int32_t index){
    if(!File(c,index).filename)return;
    auto* parser=ReadParser(pc,files,diagnostics,File(c,index).filename,false);
    ParseCatalogText(c,*parser,pc,File(c,index),diagnostics);parsing::DeleteTranslatedStringParser(*parser,pc,1);
}
void DeleteDirectory(Catalog& c,parsing::ParserContext& pc,Directory& d,std::uint32_t flags){
    auto& names=Required(c.permanent);names.release(names.context,d.name);
    for(std::int32_t i=0;i<d.children.count;++i){auto* child=reinterpret_cast<Directory**>(d.children.data)[i];if(child)DeleteDirectory(c,pc,*child,1);}
    for(std::int32_t i=0;i<d.entries.count;++i){auto* name=reinterpret_cast<DirectoryEntry*>(d.entries.data)[i].name;if(name){auto& a=Required(c.permanent);a.release(a.context,name);}}
    if(d.entries.data){auto& a=Required(d.entryAllocator);a.release(a.context,d.entries.data);}
    if(d.children.data){auto& a=Required(d.childAllocator);a.release(a.context,d.children.data);}
    if(flags&1){if(!pc.globalRelease)Unsafe("native localization directory deletion requires global free");pc.globalRelease(pc.context,&d);}
}

void InitializeCatalog(Catalog& catalog,parsing::ParserContext& parserContext,
        CatalogFileIo files,CatalogSearchIo search,CatalogFileDiagnostics diagnostics,
        const char* directoryPrefix){
    // This inserts at zero even if called on a populated catalog; it does not
    // clear old records or renumber their locations. The caller owns shutdown.
    const auto index=foundation::InsertRecords(catalog.files,Required(catalog.fileAllocator),
        0,1,sizeof(StringFile),nullptr,8);
    if(index<0)Unsafe("native localization initial StringFile write before array");
    auto& file=File(catalog,index);
    file.filename=nullptr;file.references=file.declaredStrings=0;
    file.strings={};file.stringAllocator=catalog.permanent;
    catalog.root=AllocateDirectory(catalog,"",nullptr);

    // Both native path arrays contain 256 bytes. Preserve their concatenation
    // and supplied prefix (there is no automatic separator), while exposing
    // the original overflowing domain rather than writing outside the stack.
    char pattern[256],filename[256];
    const auto prefixBytes=std::strlen(directoryPrefix);
    if(prefixBytes+6>sizeof(pattern))Unsafe("native localization search pattern stack overflow boundary");
    std::memcpy(pattern,directoryPrefix,prefixBytes);
    std::memcpy(pattern+prefixBytes,"*.str",6);
    foundation::FileSearch record;
    if(!search.first(search.context,pattern,0,record))return;
    do{
        // The registry places the returned filename at FileSearch+0xF4.
        const auto* found=reinterpret_cast<const char*>(record.backendData.data()+4);
        const auto nameBytes=std::strlen(found);
        if(prefixBytes+nameBytes+1>sizeof(filename))Unsafe("native localization filename stack overflow boundary");
        std::memcpy(filename,directoryPrefix,prefixBytes);
        std::memcpy(filename+prefixBytes,found,nameBytes+1);
        RegisterStringFile(catalog,parserContext,files,diagnostics,filename);
    }while(search.next(search.context,record));
    search.close(search.context,record);
}

void ShutdownCatalog(Catalog& catalog,parsing::ParserContext& parserContext,
        CatalogLanguageModule& module,CatalogModuleApi api){
    if(catalog.root){
        DeleteDirectory(catalog,parserContext,*catalog.root,1);
        catalog.current=nullptr;catalog.root=nullptr;
    }
    for(std::int32_t i=0;i<catalog.files.count;++i){
        auto& file=File(catalog,i);
        FreeText(catalog,file);
        if(file.filename){
            auto& allocator=Required(catalog.permanent);
            allocator.release(allocator.context,file.filename);
            file.filename=nullptr;
        }
    }
    if(catalog.files.data){
        auto& allocator=Required(catalog.fileAllocator);
        allocator.release(allocator.context,catalog.files.data);
    }
    catalog.files={};
    if(catalog.locations.data){
        auto& allocator=Required(catalog.locationAllocator);
        allocator.release(allocator.context,catalog.locations.data);
    }
    catalog.locations={};
    if(module.handle){
        api.freeLibrary(api.context,module.handle);
        module.handle=nullptr;module.firstExport=module.secondExport=0;
    }
}

void ShutdownCatalogModule(Catalog& catalog,parsing::ParserContext& parserContext,
        CatalogLanguageModule& module,CatalogModuleApi api){
    ShutdownCatalog(catalog,parserContext,module,api);
}
}
