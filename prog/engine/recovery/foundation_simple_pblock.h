#pragma once
#include "foundation_datablock.h"
#include <optional>

namespace lrc::foundation {
struct SimpleParamBlock32 {
    std::int32_t capacity, count;
    std::uint32_t entries, allocator;
};
struct SimpleParam32 {
    std::uint32_t key;
    std::int32_t type;
    std::uint8_t value[12];
};
static_assert(sizeof(SimpleParamBlock32) == 0x10);
static_assert(sizeof(SimpleParam32) == 0x14);

// Owning semantic recovery, not an overlay of the allocator/pointer ABI.
class SimpleParamBlock {
public:
    struct Entry {
        std::uint32_t key = 0;
        ParamType type = ParamType::None;
        std::array<std::uint8_t, 12> value{};
        std::optional<std::string> text;
    };
    SimpleParamBlock() = default; // native empty state: 006E51D4
    std::size_t Count() const noexcept { return entries_.size(); }
    const std::vector<Entry>& Entries() const noexcept { return entries_; }
    static std::uint32_t Key(const char* name) noexcept; // inline part of 006E5988
    void Clear(); // 006E5924, keeps vector capacity
    void Load(const DataBlock& source); // 006E5988, parameters only
    std::string Dump() const; // 006E5CAC, original diagnostic text and numeric formatting
    void SetStr(std::uint32_t key, const char* value); // 006E57C8 / 006E58F8
    void SetInt(std::uint32_t key, std::int32_t value); // 006E56A4
    void SetReal(std::uint32_t key, float value); // 006E5580
    void SetPoint3(std::uint32_t key, Vector3 value); // 006E5438
    void SetBool(std::uint32_t key, std::uint8_t value); // 006E5310
    void SetColor(std::uint32_t key, Color32 value); // 006E51EC
    // These three native reads match by key, without a type check. Numeric
    // cross-type bit reinterpretation is retained. Native string-address-as-
    // number reads cannot be represented by an owning host string adapter.
    float GetReal(std::uint32_t key, float fallback) const; // 006E5B78
    std::int32_t GetInt(std::uint32_t key, std::int32_t fallback) const; // 006E5BC8
    Color32 GetColor(std::uint32_t key, Color32 fallback) const; // 006E5C18
    const Entry* Find(std::uint32_t key) const noexcept; // shared native search loop
private:
    Entry& GetOrAppend(std::uint32_t key, ParamType type);
    void SetNumeric(std::uint32_t key, ParamType type, const void* value, std::size_t size);
    std::vector<Entry> entries_;
};
}
