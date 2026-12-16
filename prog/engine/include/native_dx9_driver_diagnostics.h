#pragma once
#include "native_dx9_driver_lifetime.h"

namespace dagor_native::dx9 {
// CRT calls are external dependencies. Arguments use the original Win32
// four-byte-aligned va_list representation, not a native engine object.
struct DriverDiagnosticFormatters {
    void* context=nullptr;
    int (*vformat)(void*,char*,std::uint32_t,const char*,const unsigned char*)=nullptr; //007C0493 _vsnprintf
    int (*appendCode)(void*,char*,std::uint32_t,Result)=nullptr; //007BECEA _snprintf
};
const DriverDiagnosticFormatters& CrtDriverDiagnosticFormatters();

void VFormatDriverDiagnostic(DriverDiagnosticState&,const DriverDiagnosticFormatters&,
    const char* format,const unsigned char* arguments); //007E16FC
void FormatDriverDiagnostic(DriverDiagnosticState&,const DriverDiagnosticFormatters&,
    const char* format,...); //007E16EC
// The native code scans the formatted text for NUL before appending. Its
// caller must therefore ensure that the first formatting stage terminates.
// The appended suffix can itself fill the buffer without a terminating NUL.
void FormatDriverResult(DriverDiagnosticState&,const DriverDiagnosticFormatters&,
    Result result,const char* format,...); //007E16A4
} //namespace dagor_native::dx9
