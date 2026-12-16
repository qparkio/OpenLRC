#include "foundation_ini_writer.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::foundation {
namespace {
bool Space(unsigned char c) { return c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == 0x1a; }
unsigned char Lower(unsigned char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; }
int Compare(const char* a, const char* b) {
    for (;;) {
        const auto x = Lower(static_cast<unsigned char>(*a++));
        const auto y = Lower(static_cast<unsigned char>(*b++));
        if (x != y || !x) return int(x) - int(y);
    }
}
std::string ReadLine(const char*& text) {
    // Unlike a generic line reader, a leading LF is skipped before reading
    // the next line, while a leading CR returns an empty line. This also
    // causes consecutive LF bytes to collapse in the original parser.
    if (*text == '\r') { ++text; return {}; }
    std::string line;
    std::size_t offset = 1, remaining = 512;
    if (*text != '\n') { line += *text; remaining = 511; }
    while (--remaining && text[offset]) {
        const char c = text[offset++];
        if (c == '\r' || c == '\n') break;
        line += c;
    }
    if (!remaining) while (text[offset]) {
        const char c = text[offset++];
        if (c == '\r' || c == '\n') break;
    }
    text += offset;
    return line;
}
}

IniWriter::~IniWriter() { Destroy(); }
void IniWriter::Destroy() {
    if (open_) Close(true);
    // The native destructor frees the comment array but leaks its strings;
    // the semantic owning model releases them instead of reproducing a leak.
    comments_.clear();
    sections_.clear();
}
bool IniWriter::Open(const char* name) {
    if (!name) throw std::invalid_argument("INI writer requires a filename");
    const std::string path(name);
    if (open_) Close(true);
    const auto file = files_.Open(path.c_str(), 1);
    if (!file) {
        const auto created = files_.Open(path.c_str(), 0x16);
        if (!created) return false;
        files_.Close(created);
        filename_ = path; open_ = true;
        return true;
    }
    const auto length = files_.Length(file);
    std::string bytes(length, '\0');
    const auto actual = files_.Read(file, bytes.data(), length);
    files_.Close(file);
    if (actual != length) return false;
    filename_ = path; open_ = true;
    Parse(bytes.c_str());
    return true;
}
bool IniWriter::Close(bool save) {
    if (!open_) return false;
    const bool result = !save || Save();
    filename_.clear(); open_ = false;
    sections_.clear(); selected_ = -1;
    // 0079B268 intentionally retains header comments and header line count.
    return result;
}
bool IniWriter::SelectSection(const char* name) {
    if (!name) throw std::invalid_argument("INI writer requires a section name");
    const auto found = std::lower_bound(sections_.begin(), sections_.end(), name,
        [](const IniWriterSection& s, const char* key) { return Compare(s.name.c_str(), key) < 0; });
    selected_ = static_cast<std::int32_t>(found - sections_.begin());
    if (found == sections_.end() || Compare(found->name.c_str(), name)) {
        IniWriterSection s; s.name = name;
        sections_.insert(found, std::move(s));
    }
    return true;
}
void IniWriter::Set(const char* key, const char* value, std::int32_t line) {
    if (selected_ < 0) return;
    if (!key) throw std::invalid_argument("INI writer requires a key");
    auto& entries = sections_[selected_].entries;
    const auto found = std::lower_bound(entries.begin(), entries.end(), key,
        [](const IniWriterEntry& e, const char* k) { return Compare(e.name.c_str(), k) < 0; });
    if (found != entries.end() && !Compare(found->name.c_str(), key)) found->value = value ? value : "";
    else entries.insert(found, {key, value ? value : "", line});
}
void IniWriter::SetString(const char* key, const char* value, std::int32_t line) { Set(key, value, line); }
void IniWriter::SetBool(const char* key, std::int32_t value) { Set(key, value ? "on" : "off", -1); }
void IniWriter::SetInt(const char* key, std::int32_t value) { Set(key, std::to_string(value).c_str(), -1); }
void IniWriter::Parse(const char* text) {
    std::int32_t lineIndex = -1, sectionOrder = 0;
    while (*text) {
        const auto line = ReadLine(text);
        ++lineIndex;
        std::size_t first = 0;
        while (first < line.size() && Space(static_cast<unsigned char>(line[first]))) ++first;
        if (first == line.size()) continue;
        const char lead = line[first];
        if (lead == '#' || lead == '\'' || lead == ';' || lead == '/') {
            auto& comments = selected_ < 0 ? comments_ : sections_[selected_].comments;
            comments.push_back({line.substr(first), lineIndex});
            continue;
        }
        if (lead == '[') {
            ++first;
            while (first < line.size() && Space(static_cast<unsigned char>(line[first]))) ++first;
            if (first == line.size()) continue;
            const auto bracket = line.find(']', first);
            auto end = bracket == std::string::npos ? line.size() : bracket;
            while (end > first && Space(static_cast<unsigned char>(line[end - 1]))) --end;
            if (selected_ < 0) headerLines_ = lineIndex;
            else sections_[selected_].lineCount = lineIndex;
            const auto name = line.substr(first, end - first);
            SelectSection(name.c_str());
            lineIndex = 0;
            auto& section = sections_[selected_];
            section.order = sectionOrder++;
            if (bracket != std::string::npos) {
                const auto tail = line.substr(bracket + 1);
                if (std::any_of(tail.begin(), tail.end(), [](char c) { return !Space(static_cast<unsigned char>(c)); }))
                    section.comments.push_back({tail, 0});
            }
        } else {
            auto end = first + 1;
            while (end < line.size() && line[end] != '=' && !Space(static_cast<unsigned char>(line[end]))) ++end;
            if (end == line.size()) continue;
            const auto name = line.substr(first, end - first);
            auto begin = end + 1;
            while (begin < line.size() && (line[begin] == '=' || Space(static_cast<unsigned char>(line[begin])))) ++begin;
            char quote = 0;
            if (begin < line.size() && (line[begin] == '\'' || line[begin] == '"')) quote = line[begin++];
            auto valueEnd = line.size();
            while (valueEnd > begin && line[valueEnd - 1] != quote && Space(static_cast<unsigned char>(line[valueEnd - 1]))) --valueEnd;
            if (valueEnd > begin && line[valueEnd - 1] == quote) --valueEnd;
            const auto value = line.substr(begin, valueEnd - begin);
            Set(name.c_str(), value.c_str(), lineIndex);
        }
    }
}
void IniWriter::Write(IniWriterFiles::Handle file, const std::string& bytes) {
    // The native writer deliberately ignores each returned write count.
    files_.Write(file, bytes.data(), static_cast<std::uint32_t>(bytes.size()));
}
void IniWriter::WriteEntry(IniWriterFiles::Handle file, const IniWriterEntry& entry) {
    Write(file, entry.name); Write(file, "=");
    const bool quote = std::any_of(entry.value.begin(), entry.value.end(), [](char c) { return Space(static_cast<unsigned char>(c)); });
    if (quote) Write(file, "\"");
    Write(file, entry.value);
    if (quote) Write(file, "\"");
    Write(file, "\r\n");
}
bool IniWriter::WriteSection(IniWriterFiles::Handle file, std::int32_t index) {
    const auto& section = sections_.at(index);
    Write(file, "["); Write(file, section.name); Write(file, "]");
    auto lastLine = section.lineCount - 1;
    for (const auto& c : section.comments) lastLine = std::max(lastLine, c.line);
    for (const auto& e : section.entries) lastLine = std::max(lastLine, e.line);
    bool headerEnded = false;
    for (std::int32_t line = 0; line <= lastLine; ++line) {
        bool written = false;
        for (const auto& c : section.comments) if (c.line == line) {
            Write(file, c.text); Write(file, "\r\n"); written = true; headerEnded = true;
        }
        for (const auto& e : section.entries) if (e.line == line) {
            if (!headerEnded) { Write(file, "\r\n"); headerEnded = true; }
            WriteEntry(file, e); written = true;
        }
        if (!written) { Write(file, "\r\n"); headerEnded = true; }
    }
    bool added = false;
    for (const auto& e : section.entries) if (e.line < 0) { WriteEntry(file, e); added = true; }
    if (added) Write(file, "\r\n");
    return true;
}
bool IniWriter::Save() {
    if (!open_) return false;
    const auto file = files_.Open(filename_.c_str(), 0x16);
    if (!file) return false;
    auto lastLine = headerLines_ - 1;
    for (const auto& c : comments_) lastLine = std::max(lastLine, c.line);
    for (std::int32_t line = 0; line <= lastLine; ++line) {
        for (const auto& c : comments_) if (c.line == line) Write(file, c.text);
        Write(file, "\r\n");
    }
    std::int32_t lastSection = -1;
    for (const auto& s : sections_) lastSection = std::max(lastSection, s.order);
    for (std::int32_t order = 0; order <= lastSection; ++order)
        for (std::size_t i = 0; i < sections_.size(); ++i)
            if (sections_[i].order == order) WriteSection(file, static_cast<std::int32_t>(i));
    for (std::size_t i = 0; i < sections_.size(); ++i) if (sections_[i].order < 0) {
        Write(file, "\r\n"); WriteSection(file, static_cast<std::int32_t>(i));
    }
    files_.Close(file);
    return true;
}
}
