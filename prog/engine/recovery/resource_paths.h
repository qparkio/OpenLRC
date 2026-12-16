#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <utility>

namespace lrc::foundation::paths {
// Lexical resource rules from the original executable, not OS path resolution.
// No function reads a directory, resolves a symlink, or changes a file.
bool HasDrivePrefix(const char* path) noexcept; // 00692C90
bool HasSuffix(const char* path, const char* suffix); // 00692CC4, C-locale fold
std::string Normalize(const char* path); // 007A0598, String wrapper 007A0528
std::string MakeFilePath(const char* path); // 0079CC70, adds ./ when no separator remains
std::string WithTrailingSeparator(const char* path); // 007A09B8
std::string Join(const char* directory, const char* filename); // 006928E0
std::string Directory(const char* path); // 00692D20, normalized and ends in '/'
std::string FileStem(const char* path); // 00692E50, no normalization
std::pair<std::string,std::string> Split(const char* path); // 006931B4, delimiter excluded
std::optional<std::size_t> ExtensionOffset(const char* path) noexcept; // 007A0968, dot itself
}
