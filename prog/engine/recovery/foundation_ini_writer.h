#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace lrc::foundation {
// Typed file boundary. Flags are the original registry values: 1 reads and
// 0x16 creates/truncates for writing. Individual short writes are observable.
class IniWriterFiles {
public:
    using Handle = std::uintptr_t;
    virtual ~IniWriterFiles() = default;
    virtual Handle Open(const char* path, std::uint32_t flags) = 0;
    virtual std::uint32_t Length(Handle) = 0;
    virtual std::uint32_t Read(Handle, void*, std::uint32_t) = 0;
    virtual std::uint32_t Write(Handle, const void*, std::uint32_t) = 0;
    virtual void Close(Handle) = 0;
};
struct IniWriterComment { std::string text; std::int32_t line; };
struct IniWriterEntry { std::string name, value; std::int32_t line; };
struct IniWriterSection {
    std::string name;
    std::vector<IniWriterEntry> entries;
    std::vector<IniWriterComment> comments;
    std::int32_t order = -1, lineCount = 2;
};

// Semantic owning model of the native 44-byte writer. It preserves text,
// ordering, file calls and lifecycle behavior; STL allocation and cleanup of
// native leaked comment strings are explicit host ownership boundaries.
class IniWriter {
public:
    explicit IniWriter(IniWriterFiles& files) : files_(files) {} // 00799D20
    ~IniWriter();                                              // 00799D58
    IniWriter(const IniWriter&) = delete;
    IniWriter& operator=(const IniWriter&) = delete;
    bool Open(const char* filename);                           // 0079A474
    bool Close(bool save);                                    // 0079B268
    bool Save();                                             // 00799E64
    bool WriteSection(IniWriterFiles::Handle, std::int32_t);    // 00799FBC
    bool SelectSection(const char* name);                     // 0079B30C
    void SetString(const char* key, const char* value, std::int32_t line = -1); // 0079B4D8
    void SetBool(const char* key, std::int32_t value);          // 0079B630
    void SetInt(const char* key, std::int32_t value);           // 0079B788
    void Destroy();

    const std::vector<IniWriterSection>& Sections() const noexcept { return sections_; }
    const std::vector<IniWriterComment>& HeaderComments() const noexcept { return comments_; }
    const std::string& Filename() const noexcept { return filename_; }
    bool IsOpen() const noexcept { return open_; }
    std::int32_t SelectedSection() const noexcept { return selected_; }
    std::int32_t HeaderLineCount() const noexcept { return headerLines_; }
private:
    void Parse(const char* text);
    void Set(const char* key, const char* value, std::int32_t line);
    void Write(IniWriterFiles::Handle, const std::string&);
    void WriteEntry(IniWriterFiles::Handle, const IniWriterEntry&);
    IniWriterFiles& files_;
    std::vector<IniWriterSection> sections_;
    std::vector<IniWriterComment> comments_;
    std::string filename_;
    bool open_ = false;
    std::int32_t selected_ = -1, headerLines_ = 0;
};
}
