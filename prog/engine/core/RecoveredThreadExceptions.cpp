#define _CRT_SECURE_NO_WARNINGS
#include "RecoveredThreadExceptions.h"
#include "../recovery/foundation.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdio>

namespace lrc::diagnostics {
ThreadException::ThreadException(foundation::ContainerAllocator& allocator, const char* text) : allocator_(&allocator) {
    foundation::AssignStringStorage(storage_, allocator, text);
}
ThreadException::~ThreadException() {if (storage_.data) allocator_->release(allocator_->context, storage_.data);}
void Win32ExceptionDialogPlatform::ShowException(const char* text) {::MessageBoxA(nullptr, text, "Exception", MB_ICONHAND);}
void FlushAuxiliaryExceptionLog(ThreadExceptionRuntime& runtime) {
    if (runtime.auxiliaryLog) runtime.platform.Flush(runtime.auxiliaryLog);
}
namespace {
bool IsTranslatedCode(std::uint32_t code) {
    return code == 0x80000002u || (code >= 0xc0000005u && code <= 0xc0000006u) || code == 0xc0000008u ||
        code == 0xc000001du || (code >= 0xc0000025u && code <= 0xc0000026u) ||
        (code >= 0xc000008cu && code <= 0xc000008eu) ||
        (code >= 0xc0000090u && code <= 0xc0000096u) || code == 0xc00000fdu;
}
const char* ExceptionDescription(std::uint32_t code) {
    switch (code) {
    case 0xc0000005u: return "access violation";
    case 0x80000002u: return "misaligned data access";
    case 0xc000008cu: return "out of bounds access";
    case 0xc000008eu: return "floating point /0";
    case 0xc0000090u: return "floating point error";
    case 0xc0000091u: return "floating point overflow";
    case 0xc0000092u: return "floating point stack over/underflow";
    case 0xc0000093u: return "floating point underflow";
    case 0xc0000094u: return "integer /0";
    case 0xc0000095u: return "integer overflow";
    case 0xc0000096u: return "priv instruction";
    case 0xc0000006u: return "page is inaccessible";
    case 0xc000001du: return "illegal opcode";
    case 0xc0000025u: return "attempt to continue after noncontinuable exception";
    case 0xc00000fdu: return "stack overflow";
    case 0xc0000026u: return "invalid disposition";
    case 0xc0000008u: return "invalid handle";
    default: return nullptr;
    }
}
class ExceptionText {
public:
    template<class... Arguments> void Append(const char* format, Arguments... arguments) {
        const auto count = std::snprintf(buffer_.data() + length_, buffer_.size() - length_, format, arguments...);
        if (count < 0 || static_cast<std::size_t>(count) >= buffer_.size() - length_)
            throw foundation::StreamError("native exception message would overflow its stack buffer");
        length_ += static_cast<std::size_t>(count);
    }
    char* Tail() {return buffer_.data() + length_;}
    const char* Text() const {return buffer_.data();}
private:
    std::array<char, 0x2100> buffer_{};
    std::size_t length_ = 0;
};
}
void TranslateThreadException(ThreadExceptionRuntime& runtime, const char* name, std::uint32_t code, _EXCEPTION_POINTERS* pointers) {
    if (!IsTranslatedCode(code)) return;
    if (!pointers || !pointers->ExceptionRecord || !pointers->ContextRecord)
        throw foundation::StreamError("native exception translation requires valid exception and x86 context records");
    auto* record = pointers->ExceptionRecord;
    auto* context = pointers->ContextRecord;
    static_assert(offsetof(CONTEXT, Eax) == 0xb0 && offsetof(CONTEXT, SegSs) == 0xc8);
    foundation::EngineDiagnostics(runtime.diagnostics, runtime.platform, runtime.callbacks).FlushLog();
    FlushAuxiliaryExceptionLog(runtime);
    ExceptionText text;
    text.Append("In thread <%s>\nException %X at %08X", name ? name : "n/a",
        static_cast<unsigned>(record->ExceptionCode), static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(record->ExceptionAddress)));
    // Selection uses the argument code, but text uses ExceptionRecord::code.
    if (auto* description = ExceptionDescription(record->ExceptionCode)) text.Append(": %s\n", description);
    else text.Append("\n");
    if (record->ExceptionCode == 0xc0000005u)
        text.Append("  attempt to %s memory at %08X\n", record->ExceptionInformation[0] ? "write to" : "read",
            static_cast<unsigned>(record->ExceptionInformation[1]));
    text.Append("  CS:%8X IP:%8X SS:%8X SP:%8X flags:%08X\n", context->SegCs, context->Eip, context->SegSs, context->Esp, context->EFlags);
    text.Append("  AX:%8X BX:%8X CX:%8X DX:%8X SI:%8X DI:%8X\n", context->Eax, context->Ebx, context->Ecx, context->Edx, context->Esi, context->Edi);
    text.Append("  BP:%8X DS:%8X ES:%8X FS:%8X GS:%8X\n", context->Ebp, context->SegDs, context->SegEs, context->SegFs, context->SegGs);
    if (runtime.appendExtra) runtime.appendExtra(runtime.extraContext, text.Tail());
    // The callback may have changed the global string allocator.
    throw ThreadException(*runtime.strings, text.Text());
}
void ReportThreadException(ThreadExceptionRuntime& runtime, const foundation::RawStorage& message, std::uint32_t terminate) {
    const char* text = message.data && message.count > 0 ? reinterpret_cast<const char*>(message.data) : "";
    if (auto* file = runtime.platform.Open("except", "wt")) {
        runtime.platform.PutText(file, text); runtime.platform.Close(file);
    }
    if (auto* file = runtime.platform.Open("except_thread", "wt")) {
        runtime.platform.PutText(file, text); runtime.platform.Close(file);
    }
    if (static_cast<std::uint8_t>(terminate)) {
        if (runtime.callbacks.beforeFatal) runtime.callbacks.beforeFatal(runtime.callbacks.context);
        foundation::EngineDiagnostics(runtime.diagnostics, runtime.platform, runtime.callbacks).FlushLog();
        if (!runtime.diagnostics.hideDialog) runtime.dialogs.ShowException(text);
        runtime.platform.ExitProcess(2);
    }
}
void TranslateThreadExceptionCallback(void* context, const char* name, std::uint32_t code, _EXCEPTION_POINTERS* pointers) {
    TranslateThreadException(*static_cast<ThreadExceptionRuntime*>(context), name, code, pointers);
}
} // namespace lrc::diagnostics
