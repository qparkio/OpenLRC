#pragma once

#include <cstdio>
#include <string>
#include <vector>

namespace launcher {

// Owning C++ representations, not overlays on the original malloc-based ABI.
// Grammar: 00401030/00401ff0/00402530. Allocation failures remain a CRT boundary.
struct IniEntry { std::string key, value; int sourceLine = -1; };
struct IniComment { std::string text; int sourceLine; };
struct IniSection {
    std::string name;
    std::vector<IniEntry> entries; // Sorted by case-insensitive key.
    std::vector<IniComment> comments;
    int sourceOrder = -1;
    int lineCount = 2; // 00401200.
};

class IniReader final {
public:
    bool Load(const char* filename); // 00402a20.
    bool Parse(const char* text); // 00401ff0.
    bool SelectSection(const char* section); // 00401450.
    const char* GetString(const char* key, const char* fallback) const; // 00401eb0.
    bool GetBool(const char* key, bool fallback) const; // 00401ef0.
    int GetInt(const char* key, int fallback) const; // 00401f10.
    void Clear(); // 00401df0.
private:
    std::vector<IniSection> sections_;
    int selected_ = -1;
    std::string cachedFilename_;
};

class IniDocument final {
public:
    IniDocument() = default; // 004014b0.
    ~IniDocument() = default;
    IniDocument(const IniDocument&) = delete;
    IniDocument& operator=(const IniDocument&) = delete;
    bool Open(const char* filename); // 00402530.
    bool SelectSection(const char* section); // 00401a70, creates if missing.
    bool SetString(const char* key, const char* value, int sourceLine = -1); // 00401b90.
    bool SetBool(const char* key, bool value); // 00401cc0.
    bool SetInt(const char* key, int value); // 00401cf0.
    bool Save() const;
    bool Close(bool save); // 00401f50.
private:
    void Parse(const char* text);
    static void SaveSection(std::FILE* file, const IniSection& section); // 004014e0.
    std::vector<IniSection> sections_; // Sorted by case-insensitive section name.
    std::vector<IniComment> rootComments_;
    int rootLineCount_ = 0;
    std::string filename_;
    bool open_ = false;
    int selected_ = -1;
};

} // namespace launcher
