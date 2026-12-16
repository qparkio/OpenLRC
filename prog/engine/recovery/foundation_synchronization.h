#pragma once
#include "foundation_vfs.h"

namespace lrc::foundation {
class CriticalSectionPlatform {
public:
    virtual ~CriticalSectionPlatform()=default;
    virtual void Initialize(void*)=0;
    virtual void Delete(void*)=0;
    virtual void Enter(void*)=0;
    virtual void Leave(void*)=0;
};
class Win32CriticalSectionPlatform final:public CriticalSectionPlatform {
public:
    void Initialize(void*) override;
    void Delete(void*) override;
    void Enter(void*) override;
    void Leave(void*) override;
};
struct CriticalSectionDiagnostics {
    void* context;
    void (*setContext)(void*,const char* source,std::int32_t line);
    void (*fatal)(void*,const char* message);
};
void* CreateEngineCriticalSection(FileDescriptorHeap defaultHeap,CriticalSectionPlatform&); // 007A335C
void DestroyEngineCriticalSection(void*,FileDescriptorHeap globalDelete,CriticalSectionPlatform&); // 007A3378
void EnterEngineCriticalSection(void*,CriticalSectionPlatform&,CriticalSectionDiagnostics); // 007A3390
void LeaveEngineCriticalSection(void*,CriticalSectionPlatform&,CriticalSectionDiagnostics); // 007A33BC

// Native9B6020 points to a separately allocated four-byte cell containing the
// critical-section pointer. Native9B6034 retains the actual low enabled byte.
struct FileSynchronizationState {
    void** lockCell=nullptr;
    std::uint8_t enabled=0;
};
void SetFileSynchronization(FileSynchronizationState&,std::uint32_t enabled,
    FileDescriptorHeap objectHeap,FileDescriptorHeap defaultHeap,CriticalSectionPlatform&); // 0079BFF4
}
