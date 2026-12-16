#include "foundation_synchronization.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::foundation {
namespace {
constexpr char Source[]="../..\\prog/engine/minicore\\critsec.cpp";
constexpr char NullMessage[]="critical section is NULL!";
}
void Win32CriticalSectionPlatform::Initialize(void* value){
    static_assert(sizeof(CRITICAL_SECTION)==24,"original Win32 critical-section storage");
    ::InitializeCriticalSection(static_cast<CRITICAL_SECTION*>(value));
}
void Win32CriticalSectionPlatform::Delete(void* value){::DeleteCriticalSection(static_cast<CRITICAL_SECTION*>(value));}
void Win32CriticalSectionPlatform::Enter(void* value){::EnterCriticalSection(static_cast<CRITICAL_SECTION*>(value));}
void Win32CriticalSectionPlatform::Leave(void* value){::LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(value));}
void* CreateEngineCriticalSection(FileDescriptorHeap heap,CriticalSectionPlatform& platform){
    auto* value=heap.allocate(heap.context,24);
    platform.Initialize(value); // original does not check allocation failure
    return value;
}
void DestroyEngineCriticalSection(void* value,FileDescriptorHeap heap,CriticalSectionPlatform& platform){
    if(!value)return;
    platform.Delete(value);
    heap.release(heap.context,value);
}
void EnterEngineCriticalSection(void* value,CriticalSectionPlatform& platform,CriticalSectionDiagnostics diagnostic){
    if(!value){diagnostic.setContext(diagnostic.context,Source,26);diagnostic.fatal(diagnostic.context,NullMessage);}
    platform.Enter(value); // a returning fatal callback continues to the OS call
}
void LeaveEngineCriticalSection(void* value,CriticalSectionPlatform& platform,CriticalSectionDiagnostics diagnostic){
    if(!value){diagnostic.setContext(diagnostic.context,Source,33);diagnostic.fatal(diagnostic.context,NullMessage);}
    platform.Leave(value);
}
void SetFileSynchronization(FileSynchronizationState& state,std::uint32_t enabled,
        FileDescriptorHeap objects,FileDescriptorHeap heap,CriticalSectionPlatform& platform){
    static_assert(sizeof(void*)==4,"native synchronization cell is four bytes");
    const auto byte=static_cast<std::uint8_t>(enabled);
    if(byte && !state.lockCell){
        auto* cell=static_cast<void**>(objects.allocate(objects.context,4));
        if(cell)*cell=CreateEngineCriticalSection(heap,platform);
        state.lockCell=cell;
    }
    state.enabled=byte; // even when allocating the cell or critical section failed
}
}
