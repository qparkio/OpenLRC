#include "foundation_diagnostics.h"
#include "foundation.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <io.h>

namespace lrc::foundation {
int CrtDiagnosticPlatform::FormatPrefix(char* out,const char* source,std::int32_t line){return std::sprintf(out,"%s,%d:\n    ",source,line);}
int CrtDiagnosticPlatform::FormatText(char* out,std::uint32_t count,const char* format,const char* text){return _snprintf(out,count,format,text);}
int CrtDiagnosticPlatform::VFormat(char* out,std::uint32_t count,const char* format,const unsigned char* arguments){
    static_assert(sizeof(void*)==4,"this adapter consumes the Win32 va_list ABI");
    return _vsnprintf(out,count,format,reinterpret_cast<char*>(const_cast<unsigned char*>(arguments)));
}
int CrtDiagnosticPlatform::CompareFileNames(const char* a,const char* b){return _stricmp(a,b);}
void* CrtDiagnosticPlatform::Open(const char* path,const char* mode){return std::fopen(path,mode);}
int CrtDiagnosticPlatform::Close(void* file){return std::fclose(static_cast<std::FILE*>(file));}
int CrtDiagnosticPlatform::Flush(void* file){return std::fflush(static_cast<std::FILE*>(file));}
int CrtDiagnosticPlatform::Unlink(const char* path){return _unlink(path);}
int CrtDiagnosticPlatform::Remove(const char* path){return std::remove(path);}
int CrtDiagnosticPlatform::Rename(const char* oldPath,const char* newPath){return std::rename(oldPath,newPath);}
void CrtDiagnosticPlatform::Write(void* file,const char* data,std::uint32_t size,std::uint32_t count){std::fwrite(data,size,count,static_cast<std::FILE*>(file));}
void CrtDiagnosticPlatform::PutText(void* file,const char* value){std::fputs(value,static_cast<std::FILE*>(file));}
void CrtDiagnosticPlatform::PrintContext(void* file,const char* value){std::fprintf(static_cast<std::FILE*>(file),"%s\n",value);}
void CrtDiagnosticPlatform::FatalDialog(const char* value){MessageBoxA(nullptr,value,"FATAL ERROR",MB_ICONHAND);}
void CrtDiagnosticPlatform::ExitProcess(std::int32_t code){::ExitProcess(static_cast<UINT>(code));}

void EngineDiagnostics::SetContext(const char* source,std::int32_t line){if(source&&line>=0){state_.source=source;state_.line=line;}}
void EngineDiagnostics::PushContext(const char* text){
    auto& contexts=state_.contexts;
    if(contexts.count>=state_.maximumContexts)return;
    auto* copy=DuplicateString(text,{state_.strings,[](void* p,std::size_t n){auto& a=*static_cast<ContainerAllocator*>(p);return a.allocate(a.context,static_cast<std::uint32_t>(n));}});
    if(contexts.count+1>contexts.capacity){
        auto& allocator=*state_.contextAllocator;
        const auto bytes=static_cast<std::uint32_t>((contexts.count+8)/8*8)*4;
        auto* replacement=static_cast<unsigned char*>(allocator.reallocate(allocator.context,contexts.data,bytes));
        const auto actual=allocator.getSize(allocator.context,replacement);
        if(!replacement){
            // The original does not release copy when the fallback also fails.
            InsertRecords(contexts,allocator,contexts.count,1,4,&copy,8);return;
        }
        contexts.capacity=static_cast<std::int32_t>(actual>>2);contexts.data=replacement;
    }
    reinterpret_cast<char**>(contexts.data)[contexts.count++]=copy;
}
void EngineDiagnostics::PopContext(){
    auto& contexts=state_.contexts;const auto index=contexts.count-1;if(index<0)return;
    auto* value=reinterpret_cast<char**>(contexts.data)[index];auto& strings=*state_.strings;
    strings.release(strings.context,value);
    // Native re-reads count/data after allocator callbacks, then erases the
    // originally selected index. A reentrant append is therefore shifted down.
    const auto remaining=contexts.count-index-1;
    if(remaining>0)std::memmove(contexts.data+index*4,contexts.data+(index+1)*4,static_cast<std::uint32_t>(remaining)*4);
    --contexts.count;
}
void EngineDiagnostics::AppendContexts(char* destination,std::uint32_t capacity){
    if(!state_.contexts.count)return;
    const auto append=[&](const char* format,const char* text){const auto length=static_cast<std::uint32_t>(std::strlen(destination));platform_.FormatText(destination+length,capacity-length,format,text);};
    append("\n",nullptr);
    for(std::int32_t i=0;i<state_.contexts.count;++i)append("%s\n",reinterpret_cast<char**>(state_.contexts.data)[i]);
    append("\n",nullptr);
}
void EngineDiagnostics::PrintContexts(void* file){
    if(!state_.contexts.count)return;
    platform_.PutText(file,"---fatal context---\n");
    for(std::int32_t i=0;i<state_.contexts.count;++i)platform_.PrintContext(file,reinterpret_cast<char**>(state_.contexts.data)[i]);
    platform_.PutText(file,"~~~~~~~~~~~~~~~~~~~\n");
}
void EngineDiagnostics::FlushLog(){if(state_.logFile)platform_.Flush(state_.logFile);}
void EngineDiagnostics::SetLogFilename(const char* filename){
    if(state_.logFile){
        platform_.Close(state_.logFile);state_.logFile=nullptr;
        if(platform_.CompareFileNames(state_.logFilename,filename))platform_.Unlink(filename);
        platform_.Rename(state_.logFilename,filename);state_.logFile=platform_.Open(filename,"at");
    }
    state_.logFilename=filename;
}
void EngineDiagnostics::SetLogSetting(std::uint32_t value){state_.logSetting=value;}
void EngineDiagnostics::Exit(std::int32_t code){
    if(code!=-1)callbacks_.shutdownCore(callbacks_.context);
    platform_.Remove("running");platform_.ExitProcess(code);
}
void EngineDiagnostics::VFatal(std::uint32_t shutdown,const char* format,const unsigned char* arguments){
    FlushLog();if(callbacks_.beforeFatal)callbacks_.beforeFatal(callbacks_.context);
    auto* message=state_.message.data();platform_.FormatPrefix(message,state_.source,state_.line);
    if(std::strlen(message)>300)std::strcpy(message,"?: ");
    auto length=static_cast<std::uint32_t>(std::strlen(message));platform_.VFormat(message+length,4096-length,format,arguments);
    length=static_cast<std::uint32_t>(std::strlen(message));AppendContexts(message+length,4096-length);
    const auto decision=callbacks_.fatalDecision?callbacks_.fatalDecision(callbacks_.context,message):1;
    auto* file=platform_.Open("fatalerr","wt");
    if(file){
        platform_.Write(file,message,static_cast<std::uint32_t>(std::strlen(message)),1);PrintContexts(file);
        if(callbacks_.extraFile)callbacks_.extraFile(callbacks_.context,file);
    }
    state_.trailingText[0]=0;
    if(file){platform_.PutText(file,state_.trailingText);platform_.Close(file);}
    if(static_cast<std::uint8_t>(decision)){
        shutdown=static_cast<std::uint8_t>(shutdown);
        if(shutdown)callbacks_.shutdownCore(callbacks_.context);
        if(!state_.hideDialog)platform_.FatalDialog(message);
        Exit(shutdown?1:-1); // shutdown=true deliberately calls shutdown again
    }
}
void EngineDiagnostics::FatalImmediate(const char* format,...){std::va_list args;va_start(args,format);VFatal(0,format,reinterpret_cast<const unsigned char*>(args));va_end(args);}
void EngineDiagnostics::FatalWithShutdown(const char* format,...){std::va_list args;va_start(args,format);VFatal(1,format,reinterpret_cast<const unsigned char*>(args));va_end(args);}
}
