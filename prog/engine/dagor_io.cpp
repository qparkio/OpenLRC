// ============================================================================
// Dagor Engine 2.0 (Gaijin Entertainment / Lada Racing Club)
// I/O & DataBlock (.blk) Implementation: File Streams & Hierarchical Properties
// ============================================================================

#include "include/dagor_io.h"
#include "recovery/foundation_datablock_text.h"
#include <sstream>
#include <limits>
#include <locale>

// ============================================================================
// FullFileLoad Implementation
// ============================================================================
FullFileLoad::FullFileLoad(const char* filename) : fp(nullptr), fileLen(0) {
    if (filename) {
        fp = std::fopen(filename, "rb");
        if (fp) {
            std::fseek(fp, 0, SEEK_END);
            fileLen = (int)std::ftell(fp);
            std::fseek(fp, 0, SEEK_SET);
        }
    }
}

FullFileLoad::~FullFileLoad() {
    if (fp) {
        std::fclose(fp);
        fp = nullptr;
    }
}

int FullFileLoad::read(void* ptr, int size) {
    if (!fp || size <= 0) return 0;
    return (int)std::fread(ptr, 1, size, fp);
}

int FullFileLoad::seekrel(int offset) {
    if (!fp) return -1;
    return std::fseek(fp, offset, SEEK_CUR);
}

int FullFileLoad::seekto(int pos) {
    if (!fp) return -1;
    return std::fseek(fp, pos, SEEK_SET);
}

int FullFileLoad::tell() {
    if (!fp) return 0;
    return (int)std::ftell(fp);
}

int FullFileLoad::length() {
    return fileLen;
}

bool FullFileLoad::eof() {
    if (!fp) return true;
    return std::feof(fp) != 0 || tell() >= fileLen;
}

// ============================================================================
// FullFileSave Implementation
// ============================================================================
FullFileSave::FullFileSave(const char* filename) : fp(nullptr) {
    if (filename) {
        fp = std::fopen(filename, "wb");
    }
}

FullFileSave::~FullFileSave() {
    if (fp) {
        std::fclose(fp);
        fp = nullptr;
    }
}

int FullFileSave::write(const void* ptr, int size) {
    if (!fp || size <= 0) return 0;
    return (int)std::fwrite(ptr, 1, size, fp);
}

int FullFileSave::seekrel(int offset) {
    if (!fp) return -1;
    return std::fseek(fp, offset, SEEK_CUR);
}

int FullFileSave::seekto(int pos) {
    if (!fp) return -1;
    return std::fseek(fp, pos, SEEK_SET);
}

int FullFileSave::tell() {
    if (!fp) return 0;
    return (int)std::ftell(fp);
}

// ============================================================================
// MemoryLoadCB Implementation
// ============================================================================
MemoryLoadCB::MemoryLoadCB(const void* mem, int size)
    : buffer((const uint8_t*)mem), bufferSize(size), curPos(0) {}

int MemoryLoadCB::read(void* ptr, int size) {
    if (!buffer || curPos >= bufferSize || size <= 0) return 0;
    int toRead = (std::min)(size, bufferSize - curPos);
    std::memcpy(ptr, buffer + curPos, toRead);
    curPos += toRead;
    return toRead;
}

int MemoryLoadCB::seekrel(int offset) {
    int newPos = curPos + offset;
    if (newPos < 0) newPos = 0;
    if (newPos > bufferSize) newPos = bufferSize;
    curPos = newPos;
    return 0;
}

int MemoryLoadCB::seekto(int pos) {
    if (pos < 0) pos = 0;
    if (pos > bufferSize) pos = bufferSize;
    curPos = pos;
    return 0;
}

int MemoryLoadCB::tell() {
    return curPos;
}

int MemoryLoadCB::length() {
    return bufferSize;
}

bool MemoryLoadCB::eof() {
    return curPos >= bufferSize;
}

// ============================================================================
// DataBlock Implementation
// ============================================================================
// Only this host adapter can reach the few owner operations absent from the
// public semantic API. Native Foundation methods and their policies stay intact.
namespace lrc::foundation {
struct LegacyDataBlockAccess {
    static void ResetContents(DataBlock& block) {
        block.params_.clear();
        block.children_.clear();
    }
    static bool RemoveFirstBlock(DataBlock& block, const char* name) {
        const auto id = block.FindName(name);
        if (id < 0) return false;
        for (auto at = block.children_.begin(); at != block.children_.end(); ++at) {
            if ((*at)->name_ == id) {
                block.children_.erase(at);
                return true;
            }
        }
        return false;
    }
    static void SetPoint2(DataBlock& block, const char* name, Vector2 value) {
        block.Set(name, ParamType::Point2, &value, sizeof(value));
    }
    static void SetPoint4(DataBlock& block, const char* name, Vector4 value) {
        block.Set(name, ParamType::Point4, &value, sizeof(value));
    }
    static void SetMatrix(DataBlock& block, const char* name, const AffineMatrix& value) {
        block.Set(name, ParamType::Matrix, &value, sizeof(value));
    }
};
} // namespace lrc::foundation

namespace {
namespace foundation = lrc::foundation;
using FoundationAccess = foundation::LegacyDataBlockAccess;

foundation::Vector2 ToFoundation(const Point2& value) { return {value.x, value.y}; }
foundation::Vector3 ToFoundation(const Point3& value) { return {value.x, value.y, value.z}; }
foundation::Vector4 ToFoundation(const Point4& value) { return {value.x, value.y, value.z, value.w}; }
Point2 ToLegacy(foundation::Vector2 value) { return {value.x, value.y}; }
Point3 ToLegacy(foundation::Vector3 value) { return {value.x, value.y, value.z}; }
Point4 ToLegacy(foundation::Vector4 value) { return {value.x, value.y, value.z, value.w}; }
foundation::Color32 ToFoundation(E3DCOLOR value) {
    return {static_cast<std::uint8_t>(value), static_cast<std::uint8_t>(value >> 8),
            static_cast<std::uint8_t>(value >> 16), static_cast<std::uint8_t>(value >> 24)};
}
E3DCOLOR ToLegacy(foundation::Color32 value) {
    return static_cast<E3DCOLOR>(value.b) | (static_cast<E3DCOLOR>(value.g) << 8) |
           (static_cast<E3DCOLOR>(value.r) << 16) | (static_cast<E3DCOLOR>(value.a) << 24);
}

bool ReadRemaining(IGenLoad& stream, std::string& bytes) {
    const int length = stream.length();
    const int position = stream.tell();
    if (position < 0 || length < position) return false;
    const int remaining = length - position;
    bytes.resize(static_cast<std::size_t>(remaining));
    int read = 0;
    while (read < remaining) {
        const int count = stream.read(bytes.data() + read, remaining - read);
        if (count <= 0 || count > remaining - read) return false;
        read += count;
    }
    return true;
}
class CrtTextIncludes final : public foundation::TextIncludeReader {
public:
    bool Read(const char* resolvedName, std::string& bytes) override {
        FullFileLoad stream(resolvedName);
        return stream.isOpen() && ReadRemaining(stream, bytes);
    }
};

void WriteQuoted(std::ostream& out, const char* text) {
    out << '"';
    for (; text && *text; ++text) {
        switch (*text) {
        case '~': out << "~~"; break;
        case '"': out << "~\""; break;
        case '\r': out << "~r"; break;
        case '\n': out << "~n"; break;
        case '\t': out << "~t"; break;
        default: out << *text; break;
        }
    }
    out << '"';
}
bool WriteBlockText(const foundation::DataBlock& block, std::ostream& out, int depth) {
    const std::string indent(static_cast<std::size_t>(depth) * 2, ' ');
    for (int i = 0; i < block.ParamCount(); ++i) {
        const char* name = block.ParamName(i);
        if (!name) return false;
        out << indent << name;
        switch (block.GetParamType(i)) {
        case foundation::ParamType::String:
            out << ":t="; WriteQuoted(out, block.GetStr(i)); break;
        case foundation::ParamType::Int: out << ":i=" << block.GetInt(i); break;
        case foundation::ParamType::Real: out << ":r=" << block.GetReal(i); break;
        case foundation::ParamType::Bool: out << ":b=" << (block.GetBool(i) ? "yes" : "no"); break;
        case foundation::ParamType::Point2: {
            const auto p = block.GetPoint2(i); out << ":p2=" << p.x << ", " << p.y; break;
        }
        case foundation::ParamType::Point3: {
            const auto p = block.GetPoint3(i); out << ":p3=" << p.x << ", " << p.y << ", " << p.z; break;
        }
        case foundation::ParamType::Point4: {
            const auto p = block.GetPoint4(i);
            out << ":p4=" << p.x << ", " << p.y << ", " << p.z << ", " << p.w; break;
        }
        case foundation::ParamType::IPoint2: {
            const auto p = block.GetIPoint2(i); out << ":ip2=" << p.x << ", " << p.y; break;
        }
        case foundation::ParamType::IPoint3: {
            const auto p = block.GetIPoint3(i); out << ":ip3=" << p.x << ", " << p.y << ", " << p.z; break;
        }
        case foundation::ParamType::Color: {
            const auto p = block.GetColor(i);
            out << ":c=" << static_cast<int>(p.r) << ", " << static_cast<int>(p.g) << ", "
                << static_cast<int>(p.b) << ", " << static_cast<int>(p.a); break;
        }
        case foundation::ParamType::Matrix: {
            const auto p = block.GetMatrix(i);
            out << ":m=[";
            for (int column = 0; column < 4; ++column) {
                if (column) out << ' ';
                out << '[' << p.m[column * 3] << ", " << p.m[column * 3 + 1]
                    << ", " << p.m[column * 3 + 2] << ']';
            }
            out << ']'; break;
        }
        default: return false;
        }
        out << '\n';
    }
    for (int i = 0; i < block.BlockCount(); ++i) {
        const auto child = block.GetBlock(i);
        if (!child || !child->BlockName() || depth == INT32_MAX) return false;
        out << indent << child->BlockName() << " {\n";
        if (!WriteBlockText(*child, out, depth + 1)) return false;
        out << indent << "}\n";
    }
    return static_cast<bool>(out);
}
} // namespace

DataBlock::DataBlock() : DataBlock("root") {}
DataBlock::DataBlock(const char* name)
    : ownedBlock_(std::make_unique<FoundationBlock>()), block_(ownedBlock_.get()) {
    block_->SetBlockName(name ? name : "root");
}
DataBlock::DataBlock(FoundationBlock& block) : block_(&block) {}
DataBlock::~DataBlock() = default;

const char* DataBlock::getName() const {
    const auto name = block_->BlockName();
    return name ? name : "";
}
void DataBlock::setName(const char* name) { block_->SetBlockName(name ? name : ""); }
void DataBlock::invalidateViews() {
    params_.clear();
    subBlocks_.clear();
}
DataBlock::FoundationBlock& DataBlock::foundationBlock() {
    invalidateViews();
    return *block_;
}
void DataBlock::reset() {
    invalidateViews();
    FoundationAccess::ResetContents(*block_);
}
DataBlock* DataBlock::wrapChild(FoundationBlock* child) const {
    if (!child) return nullptr;
    for (const auto& view : subBlocks_) {
        if (view->block_ == child) return view.get();
    }
    auto view = std::make_unique<DataBlock>(*child);
    auto result = view.get();
    subBlocks_.push_back(std::move(view));
    return result;
}
DataBlock* DataBlock::getBlock(int index) { return wrapChild(block_->GetBlock(index)); }
const DataBlock* DataBlock::getBlock(int index) const { return wrapChild(block_->GetBlock(index)); }
DataBlock* DataBlock::getBlockByName(const char* name) {
    return name ? wrapChild(block_->GetBlockByName(name)) : nullptr;
}
const DataBlock* DataBlock::getBlockByName(const char* name) const {
    return name ? wrapChild(block_->GetBlockByName(name)) : nullptr;
}
DataBlock* DataBlock::addBlock(const char* name) { return wrapChild(&block_->AddBlock(name ? name : "root")); }
bool DataBlock::removeBlock(const char* name) {
    if (!name) return false;
    const std::string copiedName(name);
    auto child = block_->GetBlockByName(copiedName.c_str());
    if (!child) return false;
    subBlocks_.erase(std::remove_if(subBlocks_.begin(), subBlocks_.end(), [child](const auto& view) {
        return view->block_ == child;
    }), subBlocks_.end());
    return FoundationAccess::RemoveFirstBlock(*block_, copiedName.c_str());
}
int DataBlock::findParam(const char* name) const { return name ? block_->FindParam(name) : -1; }

const DataBlock::Param* DataBlock::getParam(int index) const {
    if (index < 0 || index >= paramCount()) return nullptr;
    params_.resize(static_cast<std::size_t>(paramCount()));
    auto& value = params_[index];
    value = Param();
    const char* name = block_->ParamName(index);
    value.name = name ? name : "";
    // Legacy IDs 7/8/9 mean matrix/bool/color; Foundation IDs 7/8 are IPoint.
    // Map every tag explicitly rather than casting incompatible enums.
    switch (block_->GetParamType(index)) {
    case foundation::ParamType::String: {
        value.type = TYPE_STRING;
        const char* text = block_->GetStr(index);
        value.strVal = text ? text : ""; break;
    }
    case foundation::ParamType::Int: value.type = TYPE_INT; value.intVal = block_->GetInt(index); break;
    case foundation::ParamType::Real: value.type = TYPE_REAL; value.realVal = block_->GetReal(index); break;
    case foundation::ParamType::Bool: value.type = TYPE_BOOL; value.boolVal = block_->GetBool(index) != 0; break;
    case foundation::ParamType::Point2: value.type = TYPE_POINT2; value.pt2Val = ToLegacy(block_->GetPoint2(index)); break;
    case foundation::ParamType::Point3: value.type = TYPE_POINT3; value.pt3Val = ToLegacy(block_->GetPoint3(index)); break;
    case foundation::ParamType::Point4: value.type = TYPE_POINT4; value.pt4Val = ToLegacy(block_->GetPoint4(index)); break;
    case foundation::ParamType::IPoint2: value.type = TYPE_IPOINT2; value.intPt2Val = block_->GetIPoint2(index); break;
    case foundation::ParamType::IPoint3: value.type = TYPE_IPOINT3; value.intPt3Val = block_->GetIPoint3(index); break;
    case foundation::ParamType::Color: value.type = TYPE_E3DCOLOR; value.colorVal = ToLegacy(block_->GetColor(index)); break;
    case foundation::ParamType::Matrix: value.type = TYPE_MATRIX; value.matVal = TMatrix(block_->GetMatrix(index)); break;
    default: break;
    }
    return &value;
}

const char* DataBlock::getStr(const char* name, const char* def) const {
    return name ? block_->GetStr(name, def) : def;
}
int DataBlock::getInt(const char* name, int def) const { return name ? block_->GetInt(name, def) : def; }
float DataBlock::getReal(const char* name, float def) const { return name ? block_->GetReal(name, def) : def; }
bool DataBlock::getBool(const char* name, bool def) const {
    return name ? block_->GetBool(name, static_cast<std::uint8_t>(def)) != 0 : def;
}
Point2 DataBlock::getPoint2(const char* name, const Point2& def) const {
    return name ? ToLegacy(block_->GetPoint2(name, ToFoundation(def))) : def;
}
Point3 DataBlock::getPoint3(const char* name, const Point3& def) const {
    return name ? ToLegacy(block_->GetPoint3(name, ToFoundation(def))) : def;
}
Point4 DataBlock::getPoint4(const char* name, const Point4& def) const {
    return name ? ToLegacy(block_->GetPoint4(name, ToFoundation(def))) : def;
}
TMatrix DataBlock::getMatrix(const char* name, const TMatrix& def) const {
    return name ? TMatrix(block_->GetMatrix(name, def.toFoundation())) : def;
}
E3DCOLOR DataBlock::getE3dcolor(const char* name, E3DCOLOR def) const {
    return name ? ToLegacy(block_->GetColor(name, ToFoundation(def))) : def;
}

void DataBlock::setStr(const char* name, const char* val) {
    if (!name) return;
    block_->SetStr(name, val ? val : "");
    params_.clear();
}
void DataBlock::setInt(const char* name, int val) {
    if (!name) return;
    block_->SetInt(name, val);
    params_.clear();
}
void DataBlock::setReal(const char* name, float val) {
    if (!name) return;
    block_->SetReal(name, val);
    params_.clear();
}
void DataBlock::setBool(const char* name, bool val) {
    if (!name) return;
    block_->SetBool(name, static_cast<std::uint8_t>(val));
    params_.clear();
}
void DataBlock::setPoint2(const char* name, const Point2& val) {
    if (!name) return;
    FoundationAccess::SetPoint2(*block_, name, ToFoundation(val));
    params_.clear();
}
void DataBlock::setPoint3(const char* name, const Point3& val) {
    if (!name) return;
    block_->SetPoint3(name, ToFoundation(val));
    params_.clear();
}
void DataBlock::setPoint4(const char* name, const Point4& val) {
    if (!name) return;
    FoundationAccess::SetPoint4(*block_, name, ToFoundation(val));
    params_.clear();
}
void DataBlock::setMatrix(const char* name, const TMatrix& val) {
    if (!name) return;
    FoundationAccess::SetMatrix(*block_, name, val.toFoundation());
    params_.clear();
}
void DataBlock::setE3dcolor(const char* name, E3DCOLOR val) {
    if (!name) return;
    block_->SetColor(name, ToFoundation(val));
    params_.clear();
}

bool DataBlock::loadBytes(const char* bytes, int length, const char* sourceName) {
    if (!bytes || length < 0) return false;
    // Input and source may point into this facade's parameter snapshots or
    // backend strings. Keep them alive before clearing either representation.
    const std::string inputBytes(bytes, static_cast<std::size_t>(length));
    const std::string source(sourceName ? sourceName : "");
    const std::string name(getName());
    invalidateViews();
    bool loaded = false;
    try {
        if (length >= 8 && std::memcmp(inputBytes.data(), "blk \0" "1.1", 8) == 0) {
            foundation::MemoryInput input(inputBytes.data(), length);
            block_->LoadBinary(input);
            loaded = true;
        } else {
            CrtTextIncludes includes;
            loaded = foundation::LoadDataBlockText(*block_,
                inputBytes, sourceName ? source.c_str() : nullptr, &includes);
        }
    } catch (const foundation::StreamError&) {
        block_->Reset();
    }
    // Root text blocks have no name in the semantic parser. Retain the legacy
    // root name, while named binary roots and every child's name come from BLK.
    if (!block_->BlockName()) block_->SetBlockName(name.c_str());
    return loaded;
}
bool DataBlock::loadFromText(const char* text, int len) {
    if (!text) return false;
    if (len < 0) {
        const auto length = std::strlen(text);
        if (length > static_cast<std::size_t>(INT32_MAX)) return false;
        len = static_cast<int>(length);
    }
    return loadBytes(text, len, nullptr);
}
bool DataBlock::load(const char* filename) {
    FullFileLoad stream(filename);
    std::string bytes;
    return stream.isOpen() && ReadRemaining(stream, bytes) &&
           loadBytes(bytes.data(), static_cast<int>(bytes.size()), filename);
}
bool DataBlock::load(IGenLoad& stream) {
    std::string bytes;
    return ReadRemaining(stream, bytes) && loadBytes(bytes.data(), static_cast<int>(bytes.size()), nullptr);
}
bool DataBlock::saveToText(std::string& out, int indentLevel) const {
    if (indentLevel < 0) return false;
    std::ostringstream text;
    text.imbue(std::locale::classic());
    text.precision(std::numeric_limits<float>::max_digits10);
    if (!WriteBlockText(*block_, text, indentLevel)) return false;
    out += text.str();
    return true;
}
bool DataBlock::save(const char* filename) const {
    FullFileSave stream(filename);
    return stream.isOpen() && save(stream);
}
bool DataBlock::save(IGenSave& stream) const {
    std::string text;
    if (!saveToText(text) || text.size() > static_cast<std::size_t>(INT32_MAX)) return false;
    const auto length = static_cast<int>(text.size());
    return stream.write(text.data(), length) == length;
}
