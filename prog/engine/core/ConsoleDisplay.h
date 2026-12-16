#pragma once
#include "../recovery/foundation_string_format.h"
#include <array>
#include <cstdint>

namespace lrc::console {
// Semantic host interface for original console renderer slot +0C. This is not
// the native renderer's full vtable, nor a claim that its buffer is recovered.
class ConsoleDisplayTarget {
public:
    virtual ~ConsoleDisplayTarget()=default;
    virtual void AppendText(const char*)=0;
};
struct ConsoleDisplayState {
    ConsoleDisplayTarget* active=nullptr; // 00979960
    std::array<char,4096> formattingBuffer{}; // 00978860..0097985F
};
struct ConsoleFormatApi {
    void* context;
    std::int32_t (*vformat)(void*,char*,std::uint32_t capacity,
        const char* format,const unsigned char* arguments); // CRT 007C0493
};
// CRT composition adapter; the CRT implementation is not an engine claim.
ConsoleFormatApi CrtConsoleFormatting();
void WriteConsoleText(ConsoleDisplayState&,const char*); // 0067C0F0
void VPrintConsole(ConsoleDisplayState&,ConsoleFormatApi,const char*,
    foundation::FormatArguments32); // body of 0067C9CC
void PrintConsole(ConsoleDisplayState&,ConsoleFormatApi,const char*,...); // x86 varargs entry
}
