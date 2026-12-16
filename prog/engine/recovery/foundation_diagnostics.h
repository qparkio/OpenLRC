#pragma once
#include "foundation_containers.h"
#include <array>
#include <cstdint>

namespace lrc::foundation {
// These globals are discontiguous in the executable. References allow the
// context Tab to be the actual CoreStartupState::diagnosticContexts storage.
struct DiagnosticState {
    RawStorage& contexts;
    ContainerAllocator*& contextAllocator;
    ContainerAllocator*& strings;
    std::int32_t maximumContexts=16; // 0092D8E4
    const char* source="<unknown>"; // 0092D8E8, borrowed
    std::int32_t line=0; // 009B55E4
    std::uint8_t hideDialog=0; // 009B55F0
    void* logFile=nullptr; // 009B6414, CRT FILE*
    const char* logFilename=".debug"; // 0092D93C, borrowed
    std::uint32_t logSetting=1; // 0092D938; setter, no inferred meaning
    std::array<char,4096> message{}; // 009B3320
    char trailingText[1]{}; // only byte 009B4420 is read/written by this group
};
struct DiagnosticCallbacks {
    void* context;
    void (*shutdownCore)(void*); // composed ShutdownCoreModules, 00794238
    void (*beforeFatal)(void*)=nullptr; // 009B55F8
    std::uint32_t (*fatalDecision)(void*,const char*)=nullptr; // 009B5608, low byte
    void (*extraFile)(void*,void*)=nullptr; // 009B55FC, borrowed FILE*
};

// CRT and OS calls are explicit dependencies, not invented engine functions.
// Variadic arguments are the original x86 four-byte-aligned va_list view.
class DiagnosticPlatform {
public:
    virtual ~DiagnosticPlatform()=default;
    virtual int FormatPrefix(char*,const char* source,std::int32_t line)=0; // sprintf
    virtual int FormatText(char*,std::uint32_t,const char* format,const char* text)=0; // _snprintf
    virtual int VFormat(char*,std::uint32_t,const char*,const unsigned char* arguments)=0; // _vsnprintf
    virtual int CompareFileNames(const char*,const char*)=0; // _stricmp
    virtual void* Open(const char*,const char* mode)=0;
    virtual int Close(void*)=0;
    virtual int Flush(void*)=0;
    virtual int Unlink(const char*)=0;
    virtual int Remove(const char*)=0;
    virtual int Rename(const char*,const char*)=0;
    virtual void Write(void*,const char*,std::uint32_t size,std::uint32_t count)=0;
    virtual void PutText(void*,const char*)=0;
    virtual void PrintContext(void*,const char*)=0; // fprintf("%s\n",text)
    virtual void FatalDialog(const char* message)=0; // MessageBoxA(NULL,...,"FATAL ERROR",0x10)
    virtual void ExitProcess(std::int32_t)=0;
};
class CrtDiagnosticPlatform:public DiagnosticPlatform {
public:
    int FormatPrefix(char*,const char*,std::int32_t)override;
    int FormatText(char*,std::uint32_t,const char*,const char*)override;
    int VFormat(char*,std::uint32_t,const char*,const unsigned char*)override;
    int CompareFileNames(const char*,const char*)override;
    void* Open(const char*,const char*)override;
    int Close(void*)override;
    int Flush(void*)override;
    int Unlink(const char*)override;
    int Remove(const char*)override;
    int Rename(const char*,const char*)override;
    void Write(void*,const char*,std::uint32_t,std::uint32_t)override;
    void PutText(void*,const char*)override;
    void PrintContext(void*,const char*)override;
    void FatalDialog(const char*)override;
    void ExitProcess(std::int32_t)override;
};
class EngineDiagnostics {
public:
    EngineDiagnostics(DiagnosticState& state,DiagnosticPlatform& platform,DiagnosticCallbacks callbacks)
        :state_(state),platform_(platform),callbacks_(callbacks){}
    void SetContext(const char* source,std::int32_t line); // 0079455C
    void PushContext(const char*); // 00794464
    void PopContext(); // 007943F0
    void AppendContexts(char* destination,std::uint32_t capacity); // 007942B0
    void PrintContexts(void* file); // 00794398
    void FlushLog(); // 007A3400
    void SetLogFilename(const char*); // 007A3414
    void SetLogSetting(std::uint32_t); // 007A3474
    void Exit(std::int32_t); // 00794574
    void VFatal(std::uint32_t shutdown,const char*,const unsigned char* arguments); // 00794598
    void FatalImmediate(const char*,...); // 00794288, shutdown flag 0
    void FatalWithShutdown(const char*,...); // 0079429C, shutdown flag 1
private:
    DiagnosticState& state_;
    DiagnosticPlatform& platform_;
    DiagnosticCallbacks callbacks_;
};
}
