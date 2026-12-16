#include "GameIniFiles.h"
#include "recovery/foundation_file_streams.h"
#include "recovery/foundation_legacy_numeric.h"
#include "LrcLog.h"
#include <cstdio>
#include <algorithm>
#include <string_view>

namespace lrc::game {
foundation::IniWriterFiles::Handle GameIniFiles::Open(const char* name,std::uint32_t flags) {
    return reinterpret_cast<Handle>(files_.Open(name,flags));
}
std::uint32_t GameIniFiles::Length(Handle handle) {
    return static_cast<std::uint32_t>(files_.GetSize(*reinterpret_cast<foundation::FileHandle*>(handle)));
}
std::uint32_t GameIniFiles::Read(Handle handle,void* target,std::uint32_t bytes) {
    return static_cast<std::uint32_t>(foundation::ReadFile(*reinterpret_cast<foundation::FileHandle*>(handle),
        target,static_cast<std::int32_t>(bytes)));
}
std::uint32_t GameIniFiles::Write(Handle handle,const void* source,std::uint32_t bytes) {
    return static_cast<std::uint32_t>(foundation::WriteFile(*reinterpret_cast<foundation::FileHandle*>(handle),
        source,static_cast<std::int32_t>(bytes)));
}
void GameIniFiles::Close(Handle handle) { files_.Close(reinterpret_cast<foundation::FileHandle*>(handle)); }
bool GameIniFiles::Read(const char* name, std::string& bytes) {
    auto* handle = files_.Open(name, 1);
    if (!handle) {
        FILE* f = std::fopen(name, "rb");
        if (f) {
            std::fseek(f, 0, SEEK_END);
            long sz = std::ftell(f);
            std::fseek(f, 0, SEEK_SET);
            if (sz > 0) {
                bytes.resize(sz);
                std::fread(bytes.data(), 1, sz, f);
                std::fclose(f);
                LrcLog("[INI_READ] Fallback direct fopen loaded %ld bytes from '%s'\n", sz, name);
                return true;
            }
            std::fclose(f);
        }
        LrcLog("[INI_READ] Failed to find '%s' via VFS or direct fopen\n", name);
        return false;
    }
    try {
        const auto size = files_.GetSize(*handle);
        if (size < 0) {
            files_.Close(handle);
            return false;
        }
        std::string content(static_cast<std::size_t>(size), '\0');
        const auto read = foundation::ReadFile(*handle, content.data(), size);
        files_.Close(handle);
        handle = nullptr;
        if (read != size) return false;
        bytes = std::move(content);
        return true;
    } catch (...) {
        if (handle) files_.Close(handle);
        throw;
    }
}

double ScoreIniReal(const foundation::IniReader& reader, const char* key, float fallback) {
    const auto* value = reader.GetString(key);
    if (!value) return fallback;
    std::string_view text(value);
    std::size_t pos = 0;
    while (pos < text.size() && (text[pos] == ' ' || (text[pos] >= '\t' && text[pos] <= '\r')))
        ++pos;
    const auto begin = pos;
    if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
    std::size_t digits = 0;
    while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') { ++pos; ++digits; }
    if (pos < text.size() && text[pos] == '.') {
        ++pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') { ++pos; ++digits; }
    }
    if (!digits) return 0.0;
    if (pos < text.size() && (text[pos] == 'e' || text[pos] == 'E' || text[pos] == 'd' || text[pos] == 'D')) {
        ++pos;
        if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') ++pos;
    }
    std::string token(text.substr(begin, pos - begin));
    for (auto& c : token) if (c == 'd' || c == 'D') c = 'e';
    return foundation::detail::LegacyScalarDouble(token);
}
}
