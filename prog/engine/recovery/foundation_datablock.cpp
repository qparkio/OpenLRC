#include "foundation_datablock.h"
#include <algorithm>
#include <cstring>
#include <limits>

namespace lrc::foundation {
namespace {
template<class T> T ReadValue(const std::uint8_t* bytes, T fallback = {}) noexcept {
    if (bytes) std::memcpy(&fallback, bytes, sizeof(T));
    return fallback;
}
void WriteWord(ByteOutput& stream, std::uint32_t value) {
    const std::uint8_t bytes[] = {static_cast<std::uint8_t>(value),
        static_cast<std::uint8_t>(value >> 8), static_cast<std::uint8_t>(value >> 16),
        static_cast<std::uint8_t>(value >> 24)};
    stream.Write(bytes, 4);
}
std::uint32_t ReadWord(ByteInput& stream) {
    std::uint8_t bytes[4];
    stream.Read(bytes, 4);
    return std::uint32_t(bytes[0]) | (std::uint32_t(bytes[1]) << 8) |
        (std::uint32_t(bytes[2]) << 16) | (std::uint32_t(bytes[3]) << 24);
}
std::int32_t ReadCount(ByteInput& stream) {
    const auto count = ReadWord(stream);
    // Valid native counts are signed. Reject malformed negative counts instead
    // of constructing invalid Tab state or accepting a truncated document.
    if (count > std::uint32_t(INT32_MAX)) throw StreamError("negative BLK count");
    return static_cast<std::int32_t>(count);
}
constexpr std::int32_t ValueBytes(ParamType type) {
    switch (type) {
    case ParamType::Int: case ParamType::Real: case ParamType::Color: return 4;
    case ParamType::Point2: case ParamType::IPoint2: return 8;
    case ParamType::Point3: case ParamType::IPoint3: return 12;
    case ParamType::Point4: return 16;
    case ParamType::Bool: return 1;
    case ParamType::Matrix: return 48;
    default: return 0;
    }
}
class CountedInput final : public ByteInput {
public:
    explicit CountedInput(ByteInput& stream) : stream_(stream) {}
    void Read(void* destination, std::int32_t bytes) override {
        stream_.Read(destination, bytes);
        count += static_cast<std::uint32_t>(bytes);
    }
    std::uint64_t count = 0;
private:
    ByteInput& stream_;
};
} // namespace

AffineMatrix IdentityAffineMatrix() noexcept {
    return {{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0}};
}
DataBlock::DataBlock() : names_(std::make_shared<NameMap>()) {}
DataBlock::DataBlock(std::shared_ptr<NameMap> names) : names_(std::move(names)) {}
std::int32_t DataBlock::BlockCount() const noexcept { return static_cast<std::int32_t>(children_.size()); }
const DataBlock* DataBlock::GetBlock(std::int32_t index) const noexcept {
    return index >= 0 && index < BlockCount() ? children_[index].get() : nullptr;
}
DataBlock* DataBlock::GetBlock(std::int32_t index) noexcept {
    return const_cast<DataBlock*>(static_cast<const DataBlock*>(this)->GetBlock(index));
}
const char* DataBlock::BlockName() const noexcept { return NameById(name_); }
const char* DataBlock::NameById(std::int32_t id) const noexcept { return names_ ? names_->Name(id) : nullptr; }
std::int32_t DataBlock::FindName(const char* name) const { return names_ ? names_->Find(name) : -1; }
const DataBlock* DataBlock::FindNextBlock(std::int32_t nameId, std::int32_t after) const {
    if (after < -1) throw std::out_of_range("DataBlock child search starts before -1");
    if (after >= BlockCount()) return nullptr;
    for (auto i = after + 1; i < BlockCount(); ++i)
        if (children_[i] && children_[i]->name_ == nameId) return children_[i].get();
    return nullptr;
}
const DataBlock* DataBlock::GetBlockByName(const char* name) const { return FindNextBlock(FindName(name)); }
DataBlock* DataBlock::GetBlockByName(const char* name) {
    return const_cast<DataBlock*>(static_cast<const DataBlock*>(this)->GetBlockByName(name));
}
DataBlock& DataBlock::AddBlock(const char* name) {
    auto child = std::unique_ptr<DataBlock>(new DataBlock(names_));
    child->SetBlockName(name);
    children_.push_back(std::move(child));
    return *children_.back();
}
DataBlock& DataBlock::GetOrAddBlock(const char* name) {
    if (auto block = GetBlockByName(name)) return *block;
    return AddBlock(name);
}
void DataBlock::SetBlockName(const char* name) { name_ = names_->Add(name); }
bool DataBlock::RemoveBlocks(const char* name) {
    const auto id = FindName(name);
    if (id < 0) return false;
    const auto oldSize = children_.size();
    children_.erase(std::remove_if(children_.begin(), children_.end(), [id](const auto& child) {
        return child && child->name_ == id;
    }), children_.end());
    return children_.size() != oldSize;
}
void DataBlock::CopyParametersFrom(const DataBlock* source) {
    if (source == this) return;
    // Preserve child blocks and parameter order, including duplicate names.
    // String values belong to Param. Name IDs belong to the destination pool.
    if (!source) { params_.clear(); return; }
    auto next = source->params_;
    if (names_ != source->names_) {
        for (auto& param : next)
            param.name = names_->Add(source->NameById(param.name));
    }
    params_.swap(next);
}

void DataBlock::Reset() {
    name_ = -1;
    names_ = std::make_shared<NameMap>();
    params_.clear();
    children_.clear();
}
std::int32_t DataBlock::ParamCount() const noexcept { return static_cast<std::int32_t>(params_.size()); }
ParamType DataBlock::GetParamType(std::int32_t index) const noexcept {
    return index >= 0 && index < ParamCount() ? params_[index].type : ParamType::None;
}
const char* DataBlock::ParamName(std::int32_t index) const noexcept {
    return index >= 0 && index < ParamCount() ? NameById(params_[index].name) : nullptr;
}
std::int32_t DataBlock::FindNextParam(std::int32_t nameId, std::int32_t after) const {
    if (after < -1) throw std::out_of_range("DataBlock parameter search starts before -1");
    if (after >= ParamCount()) return -1;
    for (auto i = after + 1; i < ParamCount(); ++i) if (params_[i].name == nameId) return i;
    return -1;
}
std::int32_t DataBlock::FindParam(const char* name) const { return FindNextParam(FindName(name)); }
const DataBlock::Param* DataBlock::Typed(std::int32_t index, ParamType type) const noexcept {
    return index >= 0 && index < ParamCount() && params_[index].type == type ? &params_[index] : nullptr;
}

const char* DataBlock::GetStr(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::String);
    return p && !p->nullString ? p->text.c_str() : nullptr;
}
std::uint8_t DataBlock::GetBool(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Bool); return p ? p->value[0] : 0;
}
std::int32_t DataBlock::GetInt(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Int); return ReadValue<std::int32_t>(p ? p->value.data() : nullptr);
}
float DataBlock::GetReal(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Real); return ReadValue<float>(p ? p->value.data() : nullptr);
}
Vector2 DataBlock::GetPoint2(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Point2); return ReadValue<Vector2>(p ? p->value.data() : nullptr);
}
Vector3 DataBlock::GetPoint3(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Point3); return ReadValue<Vector3>(p ? p->value.data() : nullptr);
}
Vector4 DataBlock::GetPoint4(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Point4); return ReadValue<Vector4>(p ? p->value.data() : nullptr);
}
IntVector2 DataBlock::GetIPoint2(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::IPoint2); return ReadValue<IntVector2>(p ? p->value.data() : nullptr);
}
IntVector3 DataBlock::GetIPoint3(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::IPoint3); return ReadValue<IntVector3>(p ? p->value.data() : nullptr);
}
Color32 DataBlock::GetColor(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Color); return ReadValue<Color32>(p ? p->value.data() : nullptr);
}
AffineMatrix DataBlock::GetMatrix(std::int32_t index) const noexcept {
    const auto p = Typed(index, ParamType::Matrix);
    return ReadValue<AffineMatrix>(p ? p->value.data() : nullptr, IdentityAffineMatrix());
}

const char* DataBlock::GetStr(const char* name, const char* fallback) const {
    const auto p = Typed(FindParam(name), ParamType::String);
    return p ? (p->nullString ? nullptr : p->text.c_str()) : fallback;
}
std::uint8_t DataBlock::GetBool(const char* name, std::uint8_t fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Bool); return p ? p->value[0] : fallback;
}
std::int32_t DataBlock::GetInt(const char* name, std::int32_t fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Int); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
float DataBlock::GetReal(const char* name, float fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Real); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
Vector2 DataBlock::GetPoint2(const char* name, Vector2 fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Point2); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
Vector3 DataBlock::GetPoint3(const char* name, Vector3 fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Point3); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
Vector4 DataBlock::GetPoint4(const char* name, Vector4 fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Point4); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
IntVector2 DataBlock::GetIPoint2(const char* name, IntVector2 fallback) const {
    const auto p = Typed(FindParam(name), ParamType::IPoint2); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
IntVector3 DataBlock::GetIPoint3(const char* name, IntVector3 fallback) const {
    const auto p = Typed(FindParam(name), ParamType::IPoint3); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
Color32 DataBlock::GetColor(const char* name, Color32 fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Color); return ReadValue(p ? p->value.data() : nullptr, fallback);
}
AffineMatrix DataBlock::GetMatrix(const char* name, const AffineMatrix& fallback) const {
    const auto p = Typed(FindParam(name), ParamType::Matrix); return ReadValue(p ? p->value.data() : nullptr, fallback);
}

std::int32_t DataBlock::Append(const char* name, ParamType type, const void* value, std::size_t bytes) {
    if (params_.size() == std::size_t(INT32_MAX)) throw std::length_error("DataBlock parameters");
    if (params_.size() == params_.capacity()) params_.reserve(params_.size() + 20);
    Param p;
    p.name = names_->Add(name);
    p.type = type;
    if (bytes) std::memcpy(p.value.data(), value, bytes);
    params_.push_back(std::move(p));
    return ParamCount() - 1;
}
std::int32_t DataBlock::AddStr(const char* name, const char* value) {
    // Copy first: value may point into this DataBlock's existing parameter.
    const bool isNull = value == nullptr;
    std::string copied = isNull ? std::string() : value;
    const auto index = Append(name, ParamType::String, nullptr, 0);
    params_[index].text = std::move(copied);
    params_[index].nullString = isNull;
    return index;
}
std::int32_t DataBlock::AddInt(const char* name, std::int32_t value) { return Append(name, ParamType::Int, &value, sizeof(value)); }
std::int32_t DataBlock::AddReal(const char* name, float value) { return Append(name, ParamType::Real, &value, sizeof(value)); }
std::int32_t DataBlock::AddPoint2(const char* name, Vector2 value) { return Append(name, ParamType::Point2, &value, sizeof(value)); }
std::int32_t DataBlock::AddPoint3(const char* name, Vector3 value) { return Append(name, ParamType::Point3, &value, sizeof(value)); }
std::int32_t DataBlock::AddPoint4(const char* name, Vector4 value) { return Append(name, ParamType::Point4, &value, sizeof(value)); }
std::int32_t DataBlock::AddIPoint2(const char* name, IntVector2 value) { return Append(name, ParamType::IPoint2, &value, sizeof(value)); }
std::int32_t DataBlock::AddIPoint3(const char* name, IntVector3 value) { return Append(name, ParamType::IPoint3, &value, sizeof(value)); }
std::int32_t DataBlock::AddBool(const char* name, std::uint8_t value) { return Append(name, ParamType::Bool, &value, sizeof(value)); }
std::int32_t DataBlock::AddColor(const char* name, Color32 value) { return Append(name, ParamType::Color, &value, sizeof(value)); }
std::int32_t DataBlock::AddMatrix(const char* name, const AffineMatrix& value) { return Append(name, ParamType::Matrix, &value, sizeof(value)); }

std::int32_t DataBlock::Set(const char* name, ParamType type, const void* value, std::size_t bytes) {
    const auto index = FindParam(name);
    if (Typed(index, type)) {
        std::memcpy(params_[index].value.data(), value, bytes);
        return index;
    }
    return Append(name, type, value, bytes);
}
std::int32_t DataBlock::SetStr(const char* name, const char* value) {
    const auto index = FindParam(name);
    if (Typed(index, ParamType::String)) {
        params_[index].nullString = value == nullptr;
        params_[index].text = value ? value : "";
        return index;
    }
    return AddStr(name, value);
}
void DataBlock::SetBool(const char* name, std::uint8_t value) { Set(name, ParamType::Bool, &value, sizeof(value)); }
void DataBlock::SetInt(const char* name, std::int32_t value) { Set(name, ParamType::Int, &value, sizeof(value)); }
void DataBlock::SetReal(const char* name, float value) { Set(name, ParamType::Real, &value, sizeof(value)); }
std::int32_t DataBlock::SetPoint3(const char* name, Vector3 value) { return Set(name, ParamType::Point3, &value, sizeof(value)); }
void DataBlock::SetColor(const char* name, Color32 value) { Set(name, ParamType::Color, &value, sizeof(value)); }
bool DataBlock::RemoveParams(const char* name) {
    const auto id = FindName(name);
    if (id < 0) return false;
    const auto oldSize = params_.size();
    params_.erase(std::remove_if(params_.begin(), params_.end(), [id](const Param& p) {
        return p.name == id;
    }), params_.end());
    return params_.size() != oldSize;
}

void DataBlock::CollectStrings(NameMap& strings) const {
    for (const auto& p : params_)
        if (p.type == ParamType::String) strings.Add(p.nullString ? nullptr : p.text.c_str());
    for (const auto& child : children_) if (child) child->CollectStrings(strings);
}
void DataBlock::WriteTree(ByteOutput& stream, const NameMap& strings) const {
    WriteWord(stream, static_cast<std::uint32_t>(ParamCount()));
    for (const auto& p : params_) {
        WriteWord(stream, static_cast<std::uint32_t>(p.name));
        const auto type = static_cast<std::uint8_t>(p.type);
        stream.Write(&type, 1);
        if (p.type == ParamType::String) {
            WriteWord(stream, static_cast<std::uint32_t>(strings.Find(p.nullString ? nullptr : p.text.c_str())));
        } else if (p.type == ParamType::Color) {
            const auto color = ReadValue<Color32>(p.value.data());
            WriteWord(stream, color.r); WriteWord(stream, color.g);
            WriteWord(stream, color.b); WriteWord(stream, color.a);
        } else {
            stream.Write(p.value.data(), ValueBytes(p.type));
        }
    }
    WriteWord(stream, static_cast<std::uint32_t>(BlockCount()));
    for (const auto& child : children_) if (child) {
        WriteWord(stream, static_cast<std::uint32_t>(child->name_));
        child->WriteTree(stream, strings);
    }
}
void DataBlock::SaveBinary(ByteOutput& stream) const {
    // Native writes placeholders then backpatches through save slots +08/+0c.
    // A private seekable buffer adapts that requirement to an exact ByteOutput;
    // the complete on-disk byte sequence and table order remain unchanged.
    MemoryOutput buffered(0, 4096);
    NameMap strings;
    CollectStrings(strings);
    names_->Save(buffered);
    strings.Save(buffered);
    WriteTree(buffered, strings);
    WriteWord(stream, 0x206b6c62);
    WriteWord(stream, 0x312e3100);
    WriteWord(stream, static_cast<std::uint32_t>(buffered.Length()) + 12);
    stream.Write(buffered.Data(), buffered.Length());
}
void DataBlock::ReadTree(ByteInput& stream, const NameMap& strings) {
    const auto count = ReadCount(stream);
    for (std::int32_t i = 0; i < count; ++i) {
        const auto nameId = static_cast<std::int32_t>(ReadWord(stream));
        const char* name = NameById(nameId);
        std::uint8_t byteType;
        stream.Read(&byteType, 1);
        const auto type = static_cast<ParamType>(byteType);
        if (type == ParamType::String) {
            const auto stringId = static_cast<std::int32_t>(ReadWord(stream));
            AddStr(name, strings.Name(stringId));
        } else if (type == ParamType::Color) {
            Color32 color;
            color.r = static_cast<std::uint8_t>(ReadWord(stream));
            color.g = static_cast<std::uint8_t>(ReadWord(stream));
            color.b = static_cast<std::uint8_t>(ReadWord(stream));
            color.a = static_cast<std::uint8_t>(ReadWord(stream));
            AddColor(name, color);
        } else {
            const auto bytes = ValueBytes(type);
            if (bytes == 0) throw StreamError("unsupported BLK parameter type");
            std::uint8_t value[48];
            stream.Read(value, bytes);
            Append(name, type, value, static_cast<std::size_t>(bytes));
        }
    }
    const auto childCount = ReadCount(stream);
    for (std::int32_t i = 0; i < childCount; ++i) {
        const auto nameId = static_cast<std::int32_t>(ReadWord(stream));
        auto& child = AddBlock(NameById(nameId));
        child.ReadTree(stream, strings);
    }
}
void DataBlock::LoadBinaryBody(ByteInput& stream) {
    names_->Load(stream);
    NameMap strings;
    strings.Load(stream);
    ReadTree(stream, strings);
}
void DataBlock::LoadBinary(ByteInput& stream) {
    Reset();
    if (ReadWord(stream) != 0x206b6c62 || ReadWord(stream) != 0x312e3100)
        throw StreamError("BLK 1.1 signature required");
    const auto declared = ReadWord(stream);
    if (declared < 28) throw StreamError("BLK 1.1 length too small");
    CountedInput counted(stream);
    LoadBinaryBody(counted);
    if (counted.count + 12 != declared) throw StreamError("BLK 1.1 length mismatch");
}

} // namespace lrc::foundation
