#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "foundation_filenames.h"
#include "resource_paths.h"
#include <Windows.h>

namespace lrc::foundation {
namespace {
std::uint32_t UpperCharacter(void*, std::uint32_t value) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        CharUpperA(reinterpret_cast<char*>(static_cast<std::uintptr_t>(value)))));
}
std::uint32_t LowerCharacter(void*, std::uint32_t value) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        CharLowerA(reinterpret_cast<char*>(static_cast<std::uintptr_t>(value)))));
}
void NormalizeTemporary(StringBuffer& value) {
    if (value.Length() > 0) {
        const auto normalized = paths::Normalize(value.CStr());
        // The native in-place normalization never increases the allocation.
        value.Assign(normalized.c_str());
    }
}
}

AnsiCharacterApi WindowsAnsiCharacterApi() noexcept {
    return {nullptr, UpperCharacter, LowerCharacter};
}
void FileNameCaseTables::Initialize(AnsiCharacterApi api) {
    for (std::uint32_t c = 0; c != 256; ++c)
        upper[c] = static_cast<std::uint8_t>(api.upper(api.context, c));
    for (std::uint32_t c = 0; c != 256; ++c)
        lower[c] = static_cast<std::uint8_t>(api.lower(api.context, c));
}
std::int32_t CompareFileNames(const FileNameCaseTables& tables, const char* left,
                            const char* right) {
    for (;;) {
        const auto l = static_cast<std::uint8_t>(*left++);
        const auto r = static_cast<std::uint8_t>(*right++);
        const auto difference = std::int32_t(tables.upper[l]) - tables.upper[r];
        if (difference || !l || !r) return difference;
    }
}
std::int32_t CompareFileNamePrefix(const FileNameCaseTables& tables, const char* left,
                                  const char* right, std::int32_t count) {
    while (count > 0) {
        const auto l = static_cast<std::uint8_t>(*left++);
        const auto r = static_cast<std::uint8_t>(*right++);
        const auto difference = std::int32_t(tables.upper[l]) - tables.upper[r];
        if (difference || !l || !r) return difference;
        --count;
    }
    return 0;
}
std::int32_t CompareNamesInCLocale(void*, const char* left, const char* right) noexcept {
    for (;;) {
        auto l = static_cast<std::uint8_t>(*left++), r = static_cast<std::uint8_t>(*right++);
        if (l >= 'A' && l <= 'Z') l += 'a' - 'A';
        if (r >= 'A' && r <= 'Z') r += 'a' - 'A';
        const auto difference = std::int32_t(l) - r;
        if (difference || !l || !r) return difference;
    }
}
bool EqualNormalizedFileNames(const char* left, const char* right,
        ContainerAllocator& allocator, CrtCaseComparison comparison) {
    if (!left || !right) return left == right;
    StringBuffer first(allocator), second(allocator);
    first.Assign(left);
    second.Assign(right);
    NormalizeTemporary(first);
    NormalizeTemporary(second);
    return comparison.compare(comparison.context, first.CStr(), second.CStr()) == 0;
}
}
