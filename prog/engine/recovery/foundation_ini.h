#pragma once
#include "foundation_datablock.h"

namespace lrc::foundation {

// File-system adapter, not the native Dagor open/read ABI. Read succeeds only
// for a complete file; short reads and open failures return false.
class IniFileReader {
public:
    virtual ~IniFileReader() = default;
    virtual bool Read(const char* name, std::string& bytes) = 0;
};

struct IniEntry { std::string name, value; };
struct IniSection { std::string name; std::vector<IniEntry> entries; };

// Owning semantic recovery of 00797BD8..00799D1F. Names and lookup use the
// original initial C-locale ASCII case folding. Native storage/allocator
// failure and its reusable global empty-section object are host boundaries.
class IniReader {
public:
    IniReader() = default;
    void Clear();                                      // 007984DC
    bool LoadText(const char* text, bool clear = true); // 00798720
    bool SelectSection(const char* name);              // 007990A8
    bool LoadTextAndSelect(const char* text, const char* section); // 00799114
    bool LoadFile(const char* name, IniFileReader& files, bool clear = true); // 00798168
    bool LoadFileAndSelect(const char* name, const char* section, IniFileReader& files); // 00797D20
    void LoadIncludes(IniFileReader& files);            // 00797F8C

    const char* GetString(const char* key, const char* fallback = nullptr) const; // 007991B4/00799358
    bool GetBool(const char* key, bool fallback) const; // 00799384/0079939C
    std::int32_t GetInt(const char* key, std::int32_t fallback) const; // 00799490/007994A8
    float GetReal(const char* key, float fallback) const; // 007994E0/007994F8; float consumer
    IntVector2 GetIPoint2(const char* key, IntVector2 fallback) const; // 0079952C/0079954C
    Vector2 GetPoint2(const char* key, Vector2 fallback) const; // 0079997C/0079999C
    Vector3 GetPoint3(const char* key, Vector3 fallback) const; // 00799C80/00797328
    Vector4 GetPoint4(const char* key, Vector4 fallback) const; // 00799D00/00797620
    Color32 GetColor(const char* key, Color32 fallback) const; // 00799834
    Vector4 GetColor4(const char* key, Vector4 fallback) const; // 00799CA0: direct Point4 alias, no scaling

    const std::vector<IniSection>& Sections() const noexcept { return sections_; }
    std::int32_t SelectedSection() const noexcept { return selected_; }
    std::int32_t IncludeCount() const noexcept { return includeCount_; }
    const std::string& Filename() const noexcept { return filename_; }
private:
    static const IniEntry* Find(const IniSection& section, const char* key);
    const IniEntry* Find(const char* key) const;
    std::vector<IniSection> sections_;
    std::string filename_;
    std::int32_t selected_ = -1, includeCount_ = 0;
};
}
