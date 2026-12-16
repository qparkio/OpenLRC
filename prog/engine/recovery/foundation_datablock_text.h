#pragma once
#include "foundation_datablock.h"
#include <string_view>

namespace lrc::foundation {

// Boundary for Dagor's file layer, not a replacement for its native ABI. The
// parser supplies the same source-relative path passed to native 0079CB54.
class TextIncludeReader {
public:
    virtual ~TextIncludeReader() = default;
    virtual bool Read(const char* resolvedName, std::string& bytes) = 0;
};

// Native text group 00682C60/00682D38 -> 006832C0 -> 0068434C/00684700/
// 00684A34. Copies input, replaces existing NULs with spaces, parses into a
// fresh DataBlock. Syntax/include failure empties the block and returns false.
// The optional error string exposes the native error category through a host
// adapter; no native exception class or parser object ABI is fabricated.
bool LoadDataBlockText(DataBlock& block, std::string_view bytes,
    const char* sourceName = nullptr, TextIncludeReader* includes = nullptr,
    std::string* error = nullptr);

} // namespace lrc::foundation
