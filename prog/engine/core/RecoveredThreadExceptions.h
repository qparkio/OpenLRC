#pragma once
#include "RecoveredThreadContexts.h"
#include "../recovery/foundation_diagnostics.h"

namespace lrc::diagnostics {
// The native translator throws an owning String, not an integer SEH code.
// This sixteen-byte host type retains String's storage and captured allocator.
class ThreadException {
public:
    ThreadException(foundation::ContainerAllocator&, const char*);
    ~ThreadException();
    ThreadException(const ThreadException&) = delete;
    ThreadException& operator=(const ThreadException&) = delete;
    const foundation::RawStorage& Storage() const {return storage_;}
private:
    foundation::RawStorage storage_{};
    foundation::ContainerAllocator* allocator_;
};
static_assert(sizeof(ThreadException) == 16);
class ExceptionDialogPlatform {
public:
    virtual ~ExceptionDialogPlatform() = default;
    virtual void ShowException(const char*) = 0;
};
class Win32ExceptionDialogPlatform final : public ExceptionDialogPlatform {
public:
    void ShowException(const char*) override;
};
struct ThreadExceptionRuntime {
    foundation::DiagnosticState& diagnostics;
    foundation::DiagnosticCallbacks& callbacks;
    foundation::DiagnosticPlatform& platform;
    ExceptionDialogPlatform& dialogs;
    foundation::ContainerAllocator*& strings;
    void*& auxiliaryLog; // 00907AE0
    void* extraContext = nullptr;
    void (*appendExtra)(void*, char* destination) = nullptr; // 009B5600
};
void FlushAuxiliaryExceptionLog(ThreadExceptionRuntime&); // 007A347C
void TranslateThreadException(ThreadExceptionRuntime&, const char* name, std::uint32_t code, _EXCEPTION_POINTERS*); // 007A36AC
void ReportThreadException(ThreadExceptionRuntime&, const foundation::RawStorage& message, std::uint32_t terminate); // 007A3CCC
// Pass this adapter to Win32ThreadTranslators to use the recovered formatter.
void TranslateThreadExceptionCallback(void*, const char*, std::uint32_t, _EXCEPTION_POINTERS*);
} // namespace lrc::diagnostics
