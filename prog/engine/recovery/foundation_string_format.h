#pragma once
#include "foundation_containers.h"
#include "foundation_legacy_decimal.h"
#include <array>
#include <cstdint>

namespace lrc::foundation {
struct FormatSink {
    void* context;
    std::int32_t (*write)(void*,const char*,std::int32_t);
    std::int32_t (*repeat)(void*,unsigned char,std::int32_t);
};
// Explicit Win32 va_list view: each argument begins on a four-byte boundary.
// This does not pretend that a portable C++ vector is the native va_list ABI.
struct FormatArguments32 {
    const unsigned char* next;
    std::uint32_t Word();
    std::uint64_t Wide();
};
struct FormatWorkspace {
    // Native formatting shares 009B6980; the host capacity is deliberately
    // explicit. Original writes into neighboring globals are an unsafe domain.
    std::array<char,1024> number{};
    detail::LegacyDecimalDigits decimal;
};
std::int32_t FormatTo(FormatSink,const char* format,FormatArguments32,FormatWorkspace&); // 007A62F4

class StringFormatOutput {
public:
    StringFormatOutput(StringBuffer& text,std::int32_t position) noexcept
        : text_(text),start_(position),position_(position) {}
    std::int32_t Write(const char*,std::int32_t); // 00794774
    std::int32_t Repeat(unsigned char,std::int32_t); // 00794804
    FormatSink Sink() noexcept;
    std::int32_t Position() const noexcept {return position_;}
    std::int32_t Inserted() const noexcept {return inserted_;}
private:
    void RollBack();
    StringBuffer& text_;
    std::int32_t start_,position_,inserted_=0;
};
std::int32_t VStringPrintf(StringBuffer&,FormatWorkspace&,int initialSize,const char*,FormatArguments32); // 00795B54
std::int32_t VStringInsertPrintf(StringBuffer&,FormatWorkspace&,std::int32_t position,int initialSize,const char*,FormatArguments32); // 00795BE0
std::int32_t VStringAppendPrintf(StringBuffer&,FormatWorkspace&,int initialSize,const char*,FormatArguments32); // 00795C78
std::int32_t StringPrintf(StringBuffer&,FormatWorkspace&,int initialSize,const char*,...); // 00795B3C argument wrapper
std::int32_t StringAppendPrintf(StringBuffer&,FormatWorkspace&,int initialSize,const char*,...); // 00795C9C argument wrapper
}
