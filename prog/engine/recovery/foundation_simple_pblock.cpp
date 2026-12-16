#include "foundation_simple_pblock.h"
#include "foundation_legacy_numeric.h"
#include <cstring>
#include <stdexcept>

namespace lrc::foundation {
std::uint32_t SimpleParamBlock::Key(const char* name) noexcept {
    std::uint32_t key = 0x20202020;
    if (name) for (unsigned i = 0; i < 4 && name[i]; ++i)
        key = (key & ~(0xffu << (i * 8))) |
            (std::uint32_t(static_cast<std::uint8_t>(name[i])) << (i * 8));
    return key;
}
const SimpleParamBlock::Entry* SimpleParamBlock::Find(std::uint32_t key) const noexcept {
    for (const auto& entry : entries_) if (entry.key == key) return &entry;
    return nullptr;
}
SimpleParamBlock::Entry& SimpleParamBlock::GetOrAppend(std::uint32_t key, ParamType type) {
    for (auto& entry : entries_) if (entry.key == key) return entry;
    entries_.push_back({});
    auto& entry = entries_.back();
    entry.key = key;
    entry.type = type;
    return entry;
}
void SimpleParamBlock::SetNumeric(std::uint32_t key, ParamType type, const void* value, std::size_t size) {
    auto& entry = GetOrAppend(key, type);
    if (entry.type == ParamType::String)
        throw std::domain_error("SimplePBlock numeric overwrite would corrupt a native string pointer");
    // Existing entries keep their original tag. Bool overwrites only the low
    // byte; scalar setters overwrite four, Point3 twelve. This differs from
    // DataBlock's strict Set rules and is deliberate native behavior.
    std::memcpy(entry.value.data(), value, size);
}
void SimpleParamBlock::SetStr(std::uint32_t key, const char* value) {
    auto& entry = GetOrAppend(key, ParamType::String);
    if (entry.type != ParamType::String)
        throw std::domain_error("SimplePBlock string overwrite would free a native numeric payload as a pointer");
    if (value) entry.text = value;
    else entry.text.reset();
}
void SimpleParamBlock::SetInt(std::uint32_t key, std::int32_t value) { SetNumeric(key, ParamType::Int, &value, 4); }
void SimpleParamBlock::SetReal(std::uint32_t key, float value) { SetNumeric(key, ParamType::Real, &value, 4); }
void SimpleParamBlock::SetPoint3(std::uint32_t key, Vector3 value) { SetNumeric(key, ParamType::Point3, &value, 12); }
void SimpleParamBlock::SetBool(std::uint32_t key, std::uint8_t value) { SetNumeric(key, ParamType::Bool, &value, 1); }
void SimpleParamBlock::SetColor(std::uint32_t key, Color32 value) { SetNumeric(key, ParamType::Color, &value, 4); }
void SimpleParamBlock::Clear() { entries_.clear(); }

void SimpleParamBlock::Load(const DataBlock& source) {
    Clear();
    for (std::int32_t i = 0; i < source.ParamCount(); ++i) {
        const auto key = Key(source.ParamName(i));
        switch (source.GetParamType(i)) {
        case ParamType::String: SetStr(key, source.GetStr(i)); break;
        case ParamType::Int: SetInt(key, source.GetInt(i)); break;
        case ParamType::Real: SetReal(key, source.GetReal(i)); break;
        case ParamType::Point3: SetPoint3(key, source.GetPoint3(i)); break;
        case ParamType::Bool: SetBool(key, source.GetBool(i)); break;
        case ParamType::Color: SetColor(key, source.GetColor(i)); break;
        default: // original 006E5AC1 debug context -> 00794288 fatal
            throw std::domain_error("DataBlock type is not supported by SimplePBlock");
        }
    }
}
namespace {
template<class T> T Read(const SimpleParamBlock::Entry* entry, T fallback) {
    if (!entry) return fallback;
    if (entry->type == ParamType::String)
        throw std::domain_error("Native string pointer identity is outside the SimplePBlock host adapter");
    T value;
    std::memcpy(&value, entry->value.data(), sizeof(value));
    return value;
}
}
float SimpleParamBlock::GetReal(std::uint32_t key, float fallback) const { return Read(Find(key), fallback); }
std::int32_t SimpleParamBlock::GetInt(std::uint32_t key, std::int32_t fallback) const { return Read(Find(key), fallback); }
Color32 SimpleParamBlock::GetColor(std::uint32_t key, Color32 fallback) const { return Read(Find(key), fallback); }
std::string SimpleParamBlock::Dump() const {
    std::string result = "count=" + std::to_string(entries_.size());
    for (std::size_t index = 0; index < entries_.size(); ++index) {
        const auto& entry = entries_[index];
        result += ' ';
        for (unsigned byte = 0; byte < 4; ++byte)
            result += static_cast<char>(entry.key >> (byte * 8));
        result += '(' + std::to_string(index) + "):";
        switch (entry.type) {
        case ParamType::String: result += "s="; result += entry.text ? *entry.text : "(null)"; break;
        case ParamType::Int: result += "i=" + std::to_string(Read(&entry, std::int32_t{})); break;
        case ParamType::Real: result += "r=" + detail::LegacyFixedFour(Read(&entry, float{})); break;
        case ParamType::Point3: {
            const auto point = Read(&entry, Vector3{});
            result += "p=(" + detail::LegacyFixedFour(point.x) + ' ' + detail::LegacyFixedFour(point.y)
                + ' ' + detail::LegacyFixedFour(point.z) + ')';
            break;
        }
        case ParamType::Bool: result += entry.value[0] ? "b=true" : "b=false"; break;
        case ParamType::Color: {
            // Native payload is B,G,R,A in memory; output is R G B A.
            result += "c=(" + std::to_string(entry.value[2]) + ' ' + std::to_string(entry.value[1])
                + ' ' + std::to_string(entry.value[0]) + ' ' + std::to_string(entry.value[3]) + ')';
            break;
        }
        default: result += "?#???"; break;
        }
    }
    return result;
}
}
