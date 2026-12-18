#include "IniParser.h"

#include <algorithm>
#include <cerrno>
#include <windows.h>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <utility>

namespace launcher {
namespace {

bool Space(char c) {
    return c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == '\0' || c == '\x1a';
}
int Compare(const std::string& left, const char* right) {
    return _stricmp(left.c_str(), right);
}

// 00401030: 512-byte buffer, retaining 511 characters. A leading CR produces
// an empty line; a leading LF is consumed together with the following line.
// Overlong lines are truncated and their remainder is consumed, not reparsed.
bool NextLine(const char*& cursor, std::string& line) {
    line.clear();
    if (*cursor == '\0') return false;
    if (*cursor == '\r') { ++cursor; return true; }
    char buffer[512];
    buffer[0] = *cursor;
    int used = *cursor == '\n' ? 0 : 1;
    int remaining = *cursor == '\n' ? 511 : 510;
    int consumed = 1;
    for (;;) {
        const char c = cursor[consumed];
        buffer[used] = c;
        if (c == '\0') break;
        ++consumed;
        if (c == '\r' || c == '\n') break;
        ++used;
        if (--remaining == 0) break;
    }
    buffer[used] = '\0';
    if (remaining == 0) {
        for (char c = cursor[consumed]; c != '\0'; c = cursor[consumed]) {
            ++consumed;
            if (c == '\r' || c == '\n') break;
        }
    }
    cursor += consumed;
    line.assign(buffer);
    return true;
}

enum class LineKind { Ignored, Comment, Section, InvalidSection, Entry };
struct ParsedLine {
    LineKind kind = LineKind::Ignored;
    std::string key, value, headerComment;
};

ParsedLine Decode(const std::string& line) {
    ParsedLine result;
    std::size_t begin = 0;
    while (begin < line.size() && Space(line[begin])) ++begin;
    if (begin == line.size()) return result;
    const char first = line[begin];
    if (first == '#' || first == '\'' || first == ';' || first == '/') {
        result.kind = LineKind::Comment;
        return result;
    }
    if (first == '[') {
        result.kind = LineKind::InvalidSection;
        ++begin;
        while (begin < line.size() && Space(line[begin])) ++begin;
        if (begin == line.size()) return result;
        const auto closing = line.find(']', begin);
        // 00402139..0040217b / 00402769..004027df: when ']' is missing,
        // strlen produces the terminating NUL pointer before the same trim.
        std::size_t end = closing == std::string::npos ? line.size() : closing;
        while (end > begin && Space(line[end - 1])) --end;
        result.kind = LineKind::Section;
        result.key.assign(line, begin, end - begin);
        if (closing != std::string::npos) {
            auto comment = closing + 1;
            while (comment < line.size() && Space(line[comment])) ++comment;
            if (comment < line.size()) result.headerComment.assign(line, closing + 1);
        }
        return result;
    }
    // Native key scanning starts at the second character.
    auto separator = begin + 1;
    while (separator < line.size() && !Space(line[separator]) && line[separator] != '=')
        ++separator;
    if (separator == line.size()) return result;
    result.kind = LineKind::Entry;
    result.key.assign(line, begin, separator - begin);
    auto valueBegin = separator + 1;
    while (valueBegin < line.size() && (Space(line[valueBegin]) || line[valueBegin] == '='))
        ++valueBegin;
    char quote = '\0';
    if (valueBegin < line.size() && (line[valueBegin] == '\'' || line[valueBegin] == '"'))
        quote = line[valueBegin++];
    auto valueEnd = line.size();
    while (valueEnd > valueBegin && Space(line[valueEnd - 1]) && line[valueEnd - 1] != quote)
        --valueEnd;
    if (valueEnd > valueBegin && line[valueEnd - 1] == quote) --valueEnd;
    result.value.assign(line, valueBegin, valueEnd - valueBegin);
    return result;
}

using File = std::unique_ptr<std::FILE, decltype(&std::fclose)>;
bool ReadFile(std::FILE* file, std::string& content) {
    const auto start = std::ftell(file);
    if (start < 0 || std::fseek(file, 0, SEEK_END) != 0) return false;
    const auto size = std::ftell(file);
    if (size < 0 || std::fseek(file, start, SEEK_SET) != 0) return false;
    content.resize(static_cast<std::size_t>(size));
    return std::fread(content.data(), 1, content.size(), file) == content.size();
}
auto FindEntry(std::vector<IniEntry>& entries, const char* key) {
    return std::lower_bound(entries.begin(), entries.end(), key,
        [](const IniEntry& entry, const char* name) { return Compare(entry.key, name) < 0; });
}
auto FindEntry(const std::vector<IniEntry>& entries, const char* key) {
    return std::lower_bound(entries.begin(), entries.end(), key,
        [](const IniEntry& entry, const char* name) { return Compare(entry.key, name) < 0; });
}
void Write(std::FILE* file, const char* value) {
    std::fwrite(value, 1, std::strlen(value), file);
}
void WriteEntry(std::FILE* file, const IniEntry& entry) {
    Write(file, entry.key.c_str());
    Write(file, "=");
    const bool quote = std::any_of(entry.value.begin(), entry.value.end(), Space);
    if (quote) Write(file, "\"");
    Write(file, entry.value.c_str());
    if (quote) Write(file, "\"");
    Write(file, "\r\n");
}

} // namespace

void IniReader::Clear() {
    selected_ = -1;
    sections_.clear();
    cachedFilename_.clear();
}
bool IniReader::Load(const char* filename) {
    selected_ = -1;
    if (_stricmp(cachedFilename_.c_str(), filename) == 0) return true;
    Clear();
    File file(std::fopen(filename, "rb"), &std::fclose);
    if (!file) return false;
    std::string text;
    if (!ReadFile(file.get(), text)) return false;
    file.reset();
    const bool result = Parse(text.c_str());
    cachedFilename_ = filename;
    return result;
}
bool IniReader::Parse(const char* text) {
    Clear();
    if (!text) return false;
    int active = -1;
    std::string line;
    while (NextLine(text, line)) {
        auto parsed = Decode(line);
        if (parsed.kind == LineKind::InvalidSection) active = -1;
        if (parsed.kind == LineKind::Section) {
            active = -1;
            for (std::size_t i = 0; i < sections_.size(); ++i)
                if (Compare(sections_[i].name, parsed.key.c_str()) == 0) {
                    active = static_cast<int>(i);
                    break;
                }
            if (active < 0) {
                active = static_cast<int>(sections_.size());
                sections_.push_back(IniSection{});
                sections_.back().name = std::move(parsed.key);
            }
        } else if (parsed.kind == LineKind::Entry && active >= 0) {
            auto& entries = sections_[active].entries;
            auto entry = std::find_if(entries.begin(), entries.end(), [&](const IniEntry& candidate) {
                return Compare(candidate.key, parsed.key.c_str()) == 0;
            });
            if (entry == entries.end()) entries.push_back({std::move(parsed.key), std::move(parsed.value), -1});
            else entry->value = std::move(parsed.value);
        }
    }
    for (auto& section : sections_)
        std::sort(section.entries.begin(), section.entries.end(), [](const IniEntry& a, const IniEntry& b) {
            return Compare(a.key, b.key.c_str()) < 0;
        });
    return true;
}
bool IniReader::SelectSection(const char* section) {
    selected_ = -1;
    if (!section) return false; // 00401450 accepts a null section name.
    for (std::size_t i = 0; i < sections_.size(); ++i)
        if (Compare(sections_[i].name, section) == 0) {
            selected_ = static_cast<int>(i);
            return true;
        }
    return false;
}
const char* IniReader::GetString(const char* key, const char* fallback) const {
    if (selected_ < 0) return fallback;
    const auto& entries = sections_[selected_].entries;
    const auto entry = FindEntry(entries, key);
    return entry != entries.end() && Compare(entry->key, key) == 0 ? entry->value.c_str() : fallback;
}
bool IniReader::GetBool(const char* key, bool fallback) const {
    const char* value = GetString(key, nullptr);
    if (!value) return fallback;
    if (_stricmp(value, "on") == 0 || _stricmp(value, "yes") == 0 || _stricmp(value, "true") == 0) return true;
    if (_stricmp(value, "off") == 0 || _stricmp(value, "no") == 0 || _stricmp(value, "false") == 0) return false;
    return std::strtol(value, nullptr, 0) != 0; // 00401370, native CRT boundary.
}
int IniReader::GetInt(const char* key, int fallback) const {
    const char* value = GetString(key, nullptr);
    return value ? static_cast<int>(std::strtol(value, nullptr, 0)) : fallback; // 00401f10.
}

bool IniDocument::Open(const char* filename) {
    if (open_) Close(false);
    File file(std::fopen(filename, "rb"), &std::fclose);
    if (!file) {
        if (errno != ENOENT) return false;
        filename_ = filename;
        open_ = true;
        return true;
    }
    std::string text;
    if (!ReadFile(file.get(), text)) return false;
    file.reset();
    filename_ = filename;
    open_ = true;
    Parse(text.c_str());
    return true;
}
bool IniDocument::SelectSection(const char* section) {
    auto found = std::lower_bound(sections_.begin(), sections_.end(), section,
        [](const IniSection& candidate, const char* name) { return Compare(candidate.name, name) < 0; });
    const auto index = static_cast<int>(found - sections_.begin());
    if (found == sections_.end() || Compare(found->name, section) != 0) {
        IniSection added;
        added.name = section;
        sections_.insert(found, std::move(added));
    }
    selected_ = index;
    return true;
}
bool IniDocument::SetString(const char* key, const char* value, int sourceLine) {
    if (selected_ < 0) return false;
    auto& entries = sections_[selected_].entries;
    const auto entry = FindEntry(entries, key);
    if (entry != entries.end() && Compare(entry->key, key) == 0)
        entry->value = value ? value : ""; // Retain first spelling and source line.
    else entries.insert(entry, {key, value ? value : "", sourceLine});
    return true;
}
bool IniDocument::SetBool(const char* key, bool value) { return SetString(key, value ? "on" : "off"); }
bool IniDocument::SetInt(const char* key, int value) { return SetString(key, std::to_string(value).c_str()); }
void IniDocument::Parse(const char* text) {
    int lineNumber = -1, sectionOrder = 0;
    std::string line;
    while (NextLine(text, line)) {
        ++lineNumber;
        const auto parsed = Decode(line);
        if (parsed.kind == LineKind::Comment) {
            auto& comments = selected_ < 0 ? rootComments_ : sections_[selected_].comments;
            comments.push_back({line, lineNumber});
        } else if (parsed.kind == LineKind::Section) {
            if (selected_ < 0) rootLineCount_ = lineNumber;
            else sections_[selected_].lineCount = lineNumber;
            SelectSection(parsed.key.c_str());
            lineNumber = 0;
            sections_[selected_].sourceOrder = sectionOrder++;
            if (!parsed.headerComment.empty()) sections_[selected_].comments.push_back({parsed.headerComment, 0});
        } else if (parsed.kind == LineKind::Entry) {
            SetString(parsed.key.c_str(), parsed.value.c_str(), lineNumber);
        }
    }
}
void IniDocument::SaveSection(std::FILE* file, const IniSection& section) {
    Write(file, "["); Write(file, section.name.c_str()); Write(file, "]");
    int lastLine = section.lineCount - 1;
    for (const auto& comment : section.comments) lastLine = (std::max)(lastLine, comment.sourceLine);
    for (const auto& entry : section.entries) lastLine = (std::max)(lastLine, entry.sourceLine);
    bool newline = false;
    for (int line = 0; line <= lastLine; ++line) {
        bool written = false;
        for (const auto& comment : section.comments) {
            if (comment.sourceLine != line) continue;
            Write(file, comment.text.c_str()); Write(file, "\r\n");
            written = newline = true;
        }
        for (const auto& entry : section.entries) {
            if (entry.sourceLine != line) continue;
            if (!newline) { Write(file, "\r\n"); newline = true; }
            WriteEntry(file, entry);
            written = true;
        }
        if (!written) { Write(file, "\r\n"); newline = true; }
    }
    bool appended = false;
    for (const auto& entry : section.entries)
        if (entry.sourceLine < 0) { WriteEntry(file, entry); appended = true; }
    if (appended) Write(file, "\r\n");
}
bool IniDocument::Save() const {
    if (!open_) return false;
    // Create a sibling file. A failed write must leave the previous settings intact.
    char temporary[MAX_PATH];
    if (!GetTempFileNameA(".", "lrc", 0, temporary)) return false;
    File file(std::fopen(temporary, "wb"), &std::fclose);
    if (!file) {
        DeleteFileA(temporary);
        return false;
    }
    int lastLine = rootLineCount_ - 1;
    for (const auto& comment : rootComments_) lastLine = (std::max)(lastLine, comment.sourceLine);
    for (int line = 0; line <= lastLine; ++line) {
        for (const auto& comment : rootComments_)
            if (comment.sourceLine == line) Write(file.get(), comment.text.c_str());
        Write(file.get(), "\r\n");
    }
    int lastOrder = -1;
    for (const auto& section : sections_) lastOrder = (std::max)(lastOrder, section.sourceOrder);
    for (int order = 0; order <= lastOrder; ++order)
        for (const auto& section : sections_)
            if (section.sourceOrder == order) SaveSection(file.get(), section);
    for (const auto& section : sections_)
        if (section.sourceOrder < 0) { Write(file.get(), "\r\n"); SaveSection(file.get(), section); }
    const bool written = !std::ferror(file.get());
    const bool closed = std::fclose(file.release()) == 0;
    if (written && closed && MoveFileExA(temporary, filename_.c_str(),
                                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    DeleteFileA(temporary);
    return false;
}
bool IniDocument::Close(bool save) {
    if (!open_) return false;
    const bool result = !save || Save();
    filename_.clear(); open_ = false;
    sections_.clear(); selected_ = -1;
    rootComments_.clear();
    rootLineCount_ = 0;
    return result;
}

} // namespace launcher
