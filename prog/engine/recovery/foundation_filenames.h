#pragma once
#include "foundation_containers.h"
#include <array>

namespace lrc::foundation {

// 007A78F4 imports USER32 CharUpperA/CharLowerA, not the CRT's C-locale
// conversion. Passing a character in the low word is the Win32 API contract.
struct AnsiCharacterApi {
    void* context;
    std::uint32_t (*upper)(void*, std::uint32_t character);
    std::uint32_t (*lower)(void*, std::uint32_t character);
};
AnsiCharacterApi WindowsAnsiCharacterApi() noexcept;

struct FileNameCaseTables {
    std::array<std::uint8_t, 256> upper{}, lower{};
    void Initialize(AnsiCharacterApi); // 007A78F4, upper pass before lower pass
};

// 007A0274 and 007A02A4 return the exact difference of mapped bytes. They
// stop on the original input NUL bytes, not on a zero produced by the table.
std::int32_t CompareFileNames(const FileNameCaseTables&, const char*, const char*);
std::int32_t CompareFileNamePrefix(const FileNameCaseTables&, const char*, const char*,
                                 std::int32_t count);

// The CRT locale is a distinct boundary: 007A02E8 normalizes two Strings and
// invokes original _stricmp007CE5CD. It does NOT use the table above or globbing.
struct CrtCaseComparison {
    void* context;
    std::int32_t (*compare)(void*, const char*, const char*);
};
std::int32_t CompareNamesInCLocale(void*, const char*, const char*) noexcept;
bool EqualNormalizedFileNames(const char*, const char*, ContainerAllocator&,
                             CrtCaseComparison); // 007A02E8
}
