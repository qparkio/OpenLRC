#include "foundation_vfs_startup.h"
#include <cstdio>
#include <cstring>

namespace lrc::foundation {
namespace {
constexpr char Source[]="../..\\prog/engine/minicore\\core.cpp";
const char* AdditionalPath(FileSystemStartupConfig& configuration,std::size_t index){
    const auto& path=configuration.additional[index];
    return path.data&&path.byteCount>0?path.data:"";
}
}
void* CrtFileSystemManifestApi::Open(const char* name,const char* mode){return std::fopen(name,mode);}
char* CrtFileSystemManifestApi::ReadLine(char* destination,std::int32_t capacity,void* file){
    return std::fgets(destination,capacity,static_cast<std::FILE*>(file));
}
std::int32_t CrtFileSystemManifestApi::Close(void* file){return std::fclose(static_cast<std::FILE*>(file));}
void InitializeAleFileSystems(FileSystemStartupConfig& configuration,FileSystemStartupContext& context){
    context.registry.MigrateAllocator(context.allocator,context.caseTables,context.characters);
    auto& diagnostics=context.diagnostics;
    if(!MountPhysicalFileSystem(context.registry,configuration.root,0,context.physical)){
        diagnostics.setContext(diagnostics.context,Source,507);
        diagnostics.report(diagnostics.context,FileSystemStartupFailure::RootPath,-1,configuration.root);
    }
    // Count and data are deliberately read again after callbacks, matching
    // native Tab access rather than caching borrowed paths across diagnostics.
    for(std::size_t index=0;index<configuration.additional.size();++index){
        if(!MountPhysicalFileSystem(context.registry,AdditionalPath(configuration,index),0,context.physical)){
            diagnostics.setContext(diagnostics.context,Source,513);
            diagnostics.report(diagnostics.context,FileSystemStartupFailure::AdditionalPath,
                static_cast<std::int32_t>(index),AdditionalPath(configuration,index));
        }
    }
    auto* file=context.manifest.Open("ale.cfg","rt");
    if(!file)return;
    char line[80];
    while(context.manifest.ReadLine(line,sizeof line,file)){
        if(*line){
            const auto length=std::strlen(line);
            if(line[length-1]=='\n')line[length-1]='\0';
        }
        if(*line&&!MountAleFileSystem(context.registry,line,0,context.archives)){
            diagnostics.setContext(diagnostics.context,Source,526);
            diagnostics.report(diagnostics.context,FileSystemStartupFailure::Archive,-1,line);
        }
    }
    context.manifest.Close(file);
}
void ShutdownAleFileSystems(FileSystemRegistry& registry){registry.Clear();}
}
