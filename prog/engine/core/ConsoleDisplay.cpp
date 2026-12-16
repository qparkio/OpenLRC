#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ConsoleDisplay.h"
#include <cstdarg>
#include <cstdio>
#include <stdexcept>

namespace lrc::console {
namespace {
std::int32_t CrtVFormat(void*,char* destination,std::uint32_t capacity,
        const char* format,const unsigned char* arguments){
#if defined(_MSC_VER) && defined(_M_IX86)
    return _vsnprintf(destination,capacity,format,
        reinterpret_cast<char*>(const_cast<unsigned char*>(arguments)));
#else
    (void)destination;(void)capacity;(void)format;(void)arguments;
    throw std::runtime_error("console CRT formatting requires a Win32 va_list adapter");
#endif
}
}
ConsoleFormatApi CrtConsoleFormatting(){return {nullptr,CrtVFormat};}
void WriteConsoleText(ConsoleDisplayState& state,const char* text){
    if(state.active)state.active->AppendText(text);
}
void VPrintConsole(ConsoleDisplayState& state,ConsoleFormatApi formatter,
        const char* format,foundation::FormatArguments32 arguments){
    state.formattingBuffer[4095]=0;
    formatter.vformat(formatter.context,state.formattingBuffer.data(),4095,format,arguments.next);
    WriteConsoleText(state,state.formattingBuffer.data());
}
void PrintConsole(ConsoleDisplayState& state,ConsoleFormatApi formatter,const char* format,...){
#if defined(_MSC_VER) && defined(_M_IX86)
    va_list arguments;va_start(arguments,format);
    VPrintConsole(state,formatter,format,{reinterpret_cast<const unsigned char*>(arguments)});
    va_end(arguments);
#else
    (void)state;(void)formatter;(void)format;
    throw std::runtime_error("console variadic entry requires an x86 argument adapter");
#endif
}
}
