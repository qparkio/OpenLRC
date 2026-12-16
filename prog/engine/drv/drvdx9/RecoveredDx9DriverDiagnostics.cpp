#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS // stock bounded CRT semantics, including absent NUL on truncation
#endif
#include "../../include/native_dx9_driver_diagnostics.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace dagor_native::dx9 {
namespace {
int CrtVFormat(void*,char* output,std::uint32_t capacity,const char* format,const unsigned char* arguments) {
    static_assert(sizeof(void*)==4,"original Win32 va_list ABI");
    return _vsnprintf(output,capacity,format,reinterpret_cast<char*>(const_cast<unsigned char*>(arguments)));
}
int CrtAppendCode(void*,char* output,std::uint32_t capacity,Result result) {
    return _snprintf(output,capacity,"\n(Code %08X)",static_cast<std::uint32_t>(result));
}
}
const DriverDiagnosticFormatters& CrtDriverDiagnosticFormatters() {
    static const DriverDiagnosticFormatters formatters{nullptr,CrtVFormat,CrtAppendCode};return formatters;
}

//007E16FC: both the return value and truncation are deliberately ignored.
void VFormatDriverDiagnostic(DriverDiagnosticState& state,const DriverDiagnosticFormatters& formatters,
    const char* format,const unsigned char* arguments) {
    formatters.vformat(formatters.context,state.text,1024,format,arguments);
}

//007E16EC: the original cdecl wrapper forwards the first variadic word in EDX.
void FormatDriverDiagnostic(DriverDiagnosticState& state,const DriverDiagnosticFormatters& formatters,
    const char* format,...) {
    std::va_list arguments;va_start(arguments,format);
    VFormatDriverDiagnostic(state,formatters,format,reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}

//007E16A4: append to the global buffer as it exists after the CRT callback.
void FormatDriverResult(DriverDiagnosticState& state,const DriverDiagnosticFormatters& formatters,
    Result result,const char* format,...) {
    std::va_list arguments;va_start(arguments,format);
    VFormatDriverDiagnostic(state,formatters,format,reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
    const auto length=static_cast<std::uint32_t>(std::strlen(state.text));
    formatters.appendCode(formatters.context,state.text+length,1024-length,result);
}
} //namespace dagor_native::dx9
