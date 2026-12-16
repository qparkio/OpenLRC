#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "foundation_ini.h"
#include "foundation_legacy_numeric.h"
#include "foundation_sort.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <string_view>

namespace lrc::foundation {
namespace {
unsigned char Lower(unsigned char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; }
int Compare(const char* a, const char* b) {
    for (;;) {
        const auto x = Lower(static_cast<unsigned char>(*a++));
        const auto y = Lower(static_cast<unsigned char>(*b++));
        if (x != y || !x) return int(x) - int(y);
    }
}
bool Space(unsigned char c) { return c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == 0x1a; }
bool NumericSpace(unsigned char c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
std::int32_t Integer(const char* value) {
    static_assert(sizeof(long) == 4, "Native INI strtol is a signed Win32 long");
    return static_cast<std::int32_t>(std::strtol(value, nullptr, 0));
}
float Real(std::string_view text) {
    std::size_t pos = 0;
    while (pos < text.size() && NumericSpace(static_cast<unsigned char>(text[pos]))) ++pos;
    const auto begin = pos;
    if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
    std::size_t digits = 0;
    while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') { ++pos; ++digits; }
    if (pos < text.size() && text[pos] == '.') {
        ++pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') { ++pos; ++digits; }
    }
    if (!digits) return 0.0f;
    if (pos < text.size() && (text[pos] == 'e' || text[pos] == 'E' || text[pos] == 'd' || text[pos] == 'D')) {
        ++pos;
        if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') ++pos;
    }
    std::string token(text.substr(begin, pos - begin));
    for (char& c : token) if (c == 'd' || c == 'D') c = 'e';
    return detail::LegacyScalarReal(token);
}
template<std::size_t N, class T, class Convert>
bool Components(const char* source, T (&out)[N], Convert convert) {
    std::string_view text(source);
    for (std::size_t i = 0; i < N; ++i) {
        const auto comma = text.find(',');
        const std::string part(text.substr(0, comma));
        out[i] = convert(part.c_str());
        if (i + 1 == N) return true;
        if (comma == std::string_view::npos) return false;
        text.remove_prefix(comma + 1);
    }
    return true;
}
int CompareEntry(void*, const void* key, const void* entry) {
    return Compare(static_cast<const char*>(key), static_cast<const IniEntry*>(entry)->name.c_str());
}
int CompareIndex(void* context, const void* a, const void* b) {
    const auto& entries = *static_cast<const std::vector<IniEntry>*>(context);
    return Compare(entries[*static_cast<const std::uint32_t*>(a)].name.c_str(),
                   entries[*static_cast<const std::uint32_t*>(b)].name.c_str());
}
void Sort(IniSection& section) {
    std::vector<std::uint32_t> order(section.entries.size());
    std::iota(order.begin(), order.end(), 0u);
    SortRecords(order.data(), static_cast<std::int32_t>(order.size()), sizeof(order[0]), CompareIndex, &section.entries);
    std::vector<IniEntry> sorted;
    sorted.reserve(order.size());
    for (auto index : order) sorted.push_back(std::move(section.entries[index]));
    section.entries = std::move(sorted);
}
}

void IniReader::Clear() { sections_.clear(); filename_.clear(); selected_ = -1; includeCount_ = 0; }
bool IniReader::LoadText(const char* text, bool clear) {
    if (clear) Clear();
    if (!text) return false;
    std::int32_t current = -1;
    while (*text) {
        // Native stack buffer is 512 bytes. Bytes past the first 511 on a
        // physical line are consumed but discarded, not parsed as another line.
        const char* start = text;
        while (*text && *text != '\r' && *text != '\n') ++text;
        std::string line(start, std::min<std::size_t>(text - start, 511));
        if (*text) ++text;
        std::size_t first = 0;
        while (first < line.size() && Space(static_cast<unsigned char>(line[first]))) ++first;
        if (first == line.size()) continue;
        const auto lead = line[first];
        if (lead == '#' || lead == '\'' || lead == ';' || lead == '/') continue;
        if (lead == '[') {
            current = -1;
            ++first;
            while (first < line.size() && Space(static_cast<unsigned char>(line[first]))) ++first;
            if (first == line.size()) continue;
            auto end = line.find(']', first);
            if (end == std::string::npos) end = line.size();
            while (end > first && Space(static_cast<unsigned char>(line[end - 1]))) --end;
            const auto name = line.substr(first, end - first);
            for (std::size_t i = 0; i < sections_.size(); ++i)
                if (!Compare(sections_[i].name.c_str(), name.c_str())) { current = static_cast<std::int32_t>(i); break; }
            if (current < 0) {
                current = static_cast<std::int32_t>(sections_.size());
                sections_.push_back({name, {}});
            }
        } else if (current >= 0) {
            // Starts at the SECOND byte. Thus "=a=b" has the key "=a".
            auto end = first + 1;
            while (end < line.size() && line[end] != '=' && !Space(static_cast<unsigned char>(line[end]))) ++end;
            if (end == line.size()) continue;
            std::string name = line.substr(first, end - first);
            auto valueBegin = end + 1;
            while (valueBegin < line.size() && (line[valueBegin] == '=' || Space(static_cast<unsigned char>(line[valueBegin])))) ++valueBegin;
            char quote = 0;
            if (valueBegin < line.size() && (line[valueBegin] == '\'' || line[valueBegin] == '"')) quote = line[valueBegin++];
            auto valueEnd = line.size();
            while (valueEnd > valueBegin && line[valueEnd - 1] != quote && Space(static_cast<unsigned char>(line[valueEnd - 1]))) --valueEnd;
            if (valueEnd > valueBegin && line[valueEnd - 1] == quote) --valueEnd;
            std::string value = line.substr(valueBegin, valueEnd - valueBegin);
            auto& entries = sections_[current].entries;
            if (name == "INCLUDE") {
                // Generated names bypass duplicate lookup, unlike normal keys.
                // Real INCLUDE0 collisions rely on the exact sort permutation.
                name += std::to_string(includeCount_++);
                entries.push_back({std::move(name), std::move(value)});
            } else {
                auto found = std::find_if(entries.begin(), entries.end(), [&](const IniEntry& e) { return !Compare(e.name.c_str(), name.c_str()); });
                if (found == entries.end()) entries.push_back({std::move(name), std::move(value)});
                else found->value = std::move(value);
            }
        }
    }
    for (auto& section : sections_) Sort(section);
    return true;
}
bool IniReader::SelectSection(const char* name) {
    selected_ = -1;
    if (name) for (std::size_t i = 0; i < sections_.size(); ++i)
        if (!Compare(sections_[i].name.c_str(), name)) { selected_ = static_cast<std::int32_t>(i); return true; }
    return false;
}
bool IniReader::LoadTextAndSelect(const char* text, const char* section) {
    return LoadText(text) && SelectSection(section);
}
bool IniReader::LoadFile(const char* name, IniFileReader& files, bool clear) {
    // The native API requires a non-null filename for its first stricmp.
    if (!name) return false;
    if (!Compare(filename_.c_str(), name)) { selected_ = -1; return true; }
    // Copy the path: an INCLUDE entry can be invalidated by the parsing below.
    const std::string path(name);
    if (clear) Clear();
    std::string content;
    if (!files.Read(path.c_str(), content)) return false;
    const bool result = LoadText(content.c_str(), clear);
    filename_ = path;
    return result;
}
bool IniReader::LoadFileAndSelect(const char* name, const char* section, IniFileReader& files) {
    return LoadFile(name, files) && SelectSection(section);
}
void IniReader::LoadIncludes(IniFileReader& files) {
    // Both limits are re-read each iteration. Newly loaded sections/INCLUDEs
    // participate immediately; there is no invented cycle/dedup policy.
    for (std::int32_t i = 0; i < includeCount_; ++i) {
        const auto key = "INCLUDE" + std::to_string(i);
        for (std::size_t section = 0; section < sections_.size(); ++section) {
            const auto* found = Find(sections_[section], key.c_str());
            if (found) { const std::string path = found->value; LoadFile(path.c_str(), files, false); }
        }
    }
}
const IniEntry* IniReader::Find(const IniSection& section, const char* key) {
    return static_cast<const IniEntry*>(FindRecord(key, section.entries.data(),
        static_cast<std::int32_t>(section.entries.size()), sizeof(IniEntry), CompareEntry));
}
const IniEntry* IniReader::Find(const char* key) const {
    return selected_ >= 0 && std::size_t(selected_) < sections_.size() ? Find(sections_[selected_], key) : nullptr;
}
const char* IniReader::GetString(const char* key, const char* fallback) const {
    const auto* entry = Find(key); return entry ? entry->value.c_str() : fallback;
}
bool IniReader::GetBool(const char* key, bool fallback) const {
    const char* value = GetString(key);
    if (!value) return fallback;
    for (const char* yes : {"on", "yes", "true"}) if (!Compare(value, yes)) return true;
    for (const char* no : {"off", "no", "false"}) if (!Compare(value, no)) return false;
    return Integer(value) != 0;
}
std::int32_t IniReader::GetInt(const char* key, std::int32_t fallback) const {
    const char* value = GetString(key); return value ? Integer(value) : fallback;
}
float IniReader::GetReal(const char* key, float fallback) const {
    const char* value = GetString(key); return value ? Real(value) : fallback;
}
IntVector2 IniReader::GetIPoint2(const char* key, IntVector2 fallback) const {
    const char* value = GetString(key); std::int32_t v[2];
    return value && Components(value, v, Integer) ? IntVector2{v[0], v[1]} : fallback;
}
Vector2 IniReader::GetPoint2(const char* key, Vector2 fallback) const {
    const char* value = GetString(key); float v[2];
    return value && Components(value, v, Real) ? Vector2{v[0], v[1]} : fallback;
}
Vector3 IniReader::GetPoint3(const char* key, Vector3 fallback) const {
    const char* value = GetString(key); float v[3];
    return value && Components(value, v, Real) ? Vector3{v[0], v[1], v[2]} : fallback;
}
Vector4 IniReader::GetPoint4(const char* key, Vector4 fallback) const {
    const char* value = GetString(key); float v[4];
    return value && Components(value, v, Real) ? Vector4{v[0], v[1], v[2], v[3]} : fallback;
}
Color32 IniReader::GetColor(const char* key, Color32 fallback) const {
    const char* value = GetString(key);
    if (!value) return fallback;
    int r, g, b, a = 255;
    const int count = std::sscanf(value, " %i , %i , %i , %i", &r, &g, &b, &a);
    if (count != 3 && count != 4) return fallback;
    const auto channel = [](int x) { return static_cast<std::uint8_t>(std::clamp(x, 0, 255)); };
    return {channel(b), channel(g), channel(r), channel(a)};
}
Vector4 IniReader::GetColor4(const char* key, Vector4 fallback) const { return GetPoint4(key, fallback); }
}
