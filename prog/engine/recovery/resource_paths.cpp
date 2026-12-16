#include "resource_paths.h"
#include <cstring>
#include <stdexcept>

namespace lrc::foundation::paths {
namespace {
bool Space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
bool Separator(char c) { return c == '/' || c == '\\'; }
unsigned char Lower(unsigned char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; }
}
bool HasDrivePrefix(const char* path) noexcept {
    if (!path || !*path) return false;
    const auto first = Lower(static_cast<unsigned char>(*path));
    return first >= 'a' && first <= 'z' && path[1] == ':';
}
bool HasSuffix(const char* path, const char* suffix) {
    if (!path || !suffix) throw std::invalid_argument("Path suffix comparison requires two strings");
    const auto pathLength = std::strlen(path), suffixLength = std::strlen(suffix);
    if (suffixLength > pathLength) return false;
    path += pathLength - suffixLength;
    while (*suffix) if (Lower(static_cast<unsigned char>(*path++)) != Lower(static_cast<unsigned char>(*suffix++))) return false;
    return true;
}
std::string Normalize(const char* path) {
    std::string result = path ? path : "";
    // Trimming and removal of the first complete quote pair repeat until
    // neither changes the string. Unmatched quotes are retained.
    for (;;) {
        const auto oldSize = result.size();
        std::size_t first = 0;
        while (first < result.size() && Space(result[first])) ++first;
        result.erase(0, first);
        while (!result.empty() && Space(result.back())) result.pop_back();
        const auto quote = result.find('"');
        const auto closing = quote == std::string::npos ? quote : result.find('"', quote + 1);
        if (closing != std::string::npos) { result.erase(closing, 1); result.erase(quote, 1); }
        if (oldSize == result.size()) break;
    }
    // The native loop deliberately starts at one: a leading backslash survives.
    for (std::size_t i = 1; i < result.size(); ++i) if (result[i] == '\\') result[i] = '/';
    for (std::size_t i = 1; i < result.size();)
        if (result[i] == '/' && result[i - 1] == '/') result.erase(i, 1); else ++i;
    if (!result.empty() && result[0] == '.' && (result.size() == 1 || result[1] != '.'))
        result.erase(0, result.size() > 1 && result[1] == '/' ? 2 : 1);
    for (std::size_t i = 1; i < result.size();) {
        if (result[i] == '.' && (result[i - 1] == '/' || result[i - 1] == ':') &&
            (i + 1 == result.size() || result[i + 1] == '/'))
            result.erase(i, i + 1 == result.size() ? 1 : 2);
        else ++i;
    }
    // Collapse a preceding component and /.., preserving leading parent
    // components. A drive colon, unlike a backslash, stops the backward scan.
    for (std::size_t i = 2; i < result.size(); ++i) {
        if (result[i - 2] != '/' || result[i - 1] != '.' || result[i] != '.' ||
            (i + 1 < result.size() && result[i + 1] != '/')) continue;
        std::size_t start = i - 2;
        while (start > 0 && result[start - 1] != '/' && result[start - 1] != ':') --start;
        if (start >= i - 2) continue;
        const auto componentLength = i - 2 - start;
        if (componentLength == 2 && result[start] == '.' && result[start + 1] == '.') continue;
        const auto count = i + 1 - start + (i + 1 < result.size() ? 1 : 0);
        result.erase(start, count);
        i = start; // native resumes at the next index, not at the beginning
    }
    return result;
}
std::string WithTrailingSeparator(const char* path) {
    std::string result = path ? path : "";
    if (!result.empty() && !Separator(result.back())) result += '/';
    return result;
}
std::string MakeFilePath(const char* path) {
    if (!path || !*path) return {};
    auto result = Normalize(path);
    if (result.find_first_of("/\\") == std::string::npos) result.insert(0, "./");
    return result;
}
std::string Join(const char* directory, const char* filename) {
    // The native null-filename branch dereferences null. Keep that invalid
    // input explicit rather than performing an OS operation or hiding it.
    if (!filename) throw std::invalid_argument("Resource filename must not be null");
    if (!*filename) return WithTrailingSeparator(directory);
    if (!HasDrivePrefix(filename) && directory && *directory) {
        std::string combined = directory;
        // The original format is "%s\\%s". This differs from appending '/'
        // when normalization trims the entire directory before the separator.
        if (!Separator(combined.back())) combined += '\\';
        combined += filename;
        return MakeFilePath(combined.c_str());
    }
    return MakeFilePath(filename);
}
std::string Directory(const char* path) {
    auto result = Normalize(path);
    const auto slash = result.find_last_of('/');
    if (slash == std::string::npos) return {};
    result.resize(slash + 1); return result;
}
std::optional<std::size_t> ExtensionOffset(const char* path) noexcept {
    if (!path) return std::nullopt;
    for (auto i = std::strlen(path); i > 0;) {
        --i;
        if (path[i] == '.') return i;
        if (Separator(path[i]) || path[i] == ':') return std::nullopt;
    }
    return std::nullopt;
}
std::string FileStem(const char* path) {
    if (!path) return {};
    const char* filename = path;
    for (const char* cursor = path; *cursor; ++cursor) if (Separator(*cursor)) filename = cursor + 1;
    const auto extension = ExtensionOffset(filename);
    return extension ? std::string(filename, *extension) : std::string(filename);
}
std::pair<std::string,std::string> Split(const char* path) {
    std::string value = path ? path : "";
    const auto split = value.find_last_of("/\\:");
    if (split == std::string::npos) return {{}, value};
    return {value.substr(0, split), value.substr(split + 1)};
}
}
