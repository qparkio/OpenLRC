#pragma once

// Typed semantic recovery of DataBlock. The original 32-bit layout is recorded
// below; this owning C++ class is deliberately not presented as that ABI.
#include "foundation.h"
#include <memory>

namespace lrc::foundation {

struct DataBlock32 {
    std::uint32_t names;                    // +00: shared, reference-counted NameMap
    std::int32_t blockName;                 // +04: ID in names
    std::int32_t childCapacity, childCount; // +08, +0c
    std::uint32_t children, childAllocator; // +10, +14
    std::int32_t paramCapacity, paramCount; // +18, +1c
    std::uint32_t params, paramAllocator;   // +20, +24
    std::uint8_t parserFlags;               // +28: inherited by child constructor
    std::uint8_t reserved[3];
    std::uint32_t parserContext;            // +2c: inherited, not interpreted here
};
struct DataBlockParam32 {
    std::int32_t name;         // +00
    std::uint8_t value[48];    // +04: string pointer or typed scalar/vector/matrix
    std::int32_t type;         // +34
};
static_assert(sizeof(DataBlock32) == 0x30);
static_assert(sizeof(DataBlockParam32) == 0x38);
static_assert(offsetof(DataBlock32, params) == 0x20);

enum class ParamType : std::uint8_t {
    None = 0, String = 1, Int = 2, Real = 3, Point2 = 4, Point3 = 5,
    Point4 = 6, IPoint2 = 7, IPoint3 = 8, Bool = 9, Color = 10, Matrix = 11
};
struct Vector2 { float x, y; };
struct Vector4 { float x, y, z, w; };
struct IntVector2 { std::int32_t x, y; };
struct IntVector3 { std::int32_t x, y, z; };
struct Color32 { std::uint8_t b, g, r, a; }; // native BGRA byte layout
struct AffineMatrix { float m[12]; };
static_assert(sizeof(Color32) == 4);
static_assert(sizeof(AffineMatrix) == 48);
AffineMatrix IdentityAffineMatrix() noexcept;

class DataBlock {
public:
    DataBlock(); // host ownership adapter; native allocator/refcount ABI is separate
    ~DataBlock() = default;
    DataBlock(const DataBlock&) = delete;
    DataBlock& operator=(const DataBlock&) = delete;

    std::int32_t BlockCount() const noexcept;
    const DataBlock* GetBlock(std::int32_t index) const noexcept; // 00686C5C
    DataBlock* GetBlock(std::int32_t index) noexcept;
    const char* BlockName() const noexcept;
    const char* NameById(std::int32_t id) const noexcept; // 00680A04
    std::int32_t FindName(const char* name) const; // 00686D04
    const DataBlock* FindNextBlock(std::int32_t nameId, std::int32_t after = -1) const; // 00686C78
    const DataBlock* GetBlockByName(const char* name) const;
    DataBlock* GetBlockByName(const char* name);
    DataBlock& AddBlock(const char* name); // 00680A1C, child constructor 00680AC8
    DataBlock& GetOrAddBlock(const char* name); // 00686CB0
    void SetBlockName(const char* name); // 00680B7C
    bool RemoveBlocks(const char* name); // 00686D20: removes ALL matches
    void Reset(); // 00684E80: fresh name pool, empty contents, root name -1

    void CopyParametersFrom(const DataBlock* source);
    std::int32_t ParamCount() const noexcept;
    ParamType GetParamType(std::int32_t index) const noexcept; // 00686F54
    const char* ParamName(std::int32_t index) const noexcept;
    std::int32_t FindNextParam(std::int32_t nameId, std::int32_t after = -1) const; // 00686F7C
    std::int32_t FindParam(const char* name) const;

    // Every lookup is strict. The FIRST matching name determines the result;
    // a wrong type uses the fallback, even if a later duplicate has the type.
    const char* GetStr(std::int32_t index) const noexcept; // 00686FC4
    std::uint8_t GetBool(std::int32_t index) const noexcept; // 00686FF4
    std::int32_t GetInt(std::int32_t index) const noexcept; // 00687028
    float GetReal(std::int32_t index) const noexcept; // 00687058
    Vector2 GetPoint2(std::int32_t index) const noexcept; // 00687098
    Vector3 GetPoint3(std::int32_t index) const noexcept; // 006870F0
    Vector4 GetPoint4(std::int32_t index) const noexcept; // 00687154
    IntVector2 GetIPoint2(std::int32_t index) const noexcept; // 006871C4
    IntVector3 GetIPoint3(std::int32_t index) const noexcept; // composed adapter
    Color32 GetColor(std::int32_t index) const noexcept; // 0068721C
    AffineMatrix GetMatrix(std::int32_t index) const noexcept; // 00687278

    const char* GetStr(const char* name, const char* fallback = nullptr) const; // 006873E0
    std::uint8_t GetBool(const char* name, std::uint8_t fallback = 0) const; // 0068744C
    std::int32_t GetInt(const char* name, std::int32_t fallback = 0) const; // 006874B8
    float GetReal(const char* name, float fallback = 0) const; // 00687524
    Vector2 GetPoint2(const char* name, Vector2 fallback = {}) const; // 00687598
    Vector3 GetPoint3(const char* name, Vector3 fallback = {}) const; // 0068763C
    Vector4 GetPoint4(const char* name, Vector4 fallback = {}) const; // 006876FC
    IntVector2 GetIPoint2(const char* name, IntVector2 fallback = {}) const; // composed adapter
    IntVector3 GetIPoint3(const char* name, IntVector3 fallback = {}) const; // 006877CC
    Color32 GetColor(const char* name, Color32 fallback = {}) const; // 0068788C
    AffineMatrix GetMatrix(const char* name, const AffineMatrix& fallback) const; // 00687918

    // Add always appends, preserving duplicate names and insertion order.
    std::int32_t AddStr(const char* name, const char* value); // 00681EB0
    std::int32_t AddInt(const char* name, std::int32_t value); // 00681D94
    std::int32_t AddReal(const char* name, float value); // 00681C78
    std::int32_t AddPoint2(const char* name, Vector2 value); // 00681B54
    std::int32_t AddPoint3(const char* name, Vector3 value); // 00681A1C
    std::int32_t AddPoint4(const char* name, Vector4 value); // 006818DC
    std::int32_t AddIPoint2(const char* name, IntVector2 value); // 006817B8
    std::int32_t AddIPoint3(const char* name, IntVector3 value); // 00681680
    std::int32_t AddBool(const char* name, std::uint8_t value); // 0068155C
    std::int32_t AddColor(const char* name, Color32 value); // 00681440
    std::int32_t AddMatrix(const char* name, const AffineMatrix& value); // 006812CC

    // Set changes the first match only when its type agrees; otherwise it
    // appends. It does NOT replace an existing parameter of another type.
    std::int32_t SetStr(const char* name, const char* value); // 00687A7C
    void SetBool(const char* name, std::uint8_t value); // 00687B18
    void SetInt(const char* name, std::int32_t value); // 00687B98
    void SetReal(const char* name, float value); // 00687C18
    std::int32_t SetPoint3(const char* name, Vector3 value); // 00687C98
    void SetColor(const char* name, Color32 value); // 00687D28
    bool RemoveParams(const char* name); // 00687DA4: removes ALL matches

    // Native BLK 1.1: "blk ", "\0" "1.1", little-endian total byte size;
    // shared key NameMap, deduplicated value NameMap, then recursive block.
    // Color occupies four u32 RGBA words on disk, four BGRA bytes in memory.
    void SaveBinary(ByteOutput& stream) const; // 0068647C + 0068664C + 006866D8
    void LoadBinaryBody(ByteInput& stream); // 00685054 + 006850F0; after 12-byte header
    // Binary-only header/validation adapter. Text parsing is a separate group.
    void LoadBinary(ByteInput& stream);

private:
    // Host facade access only: reuse Set for missing legacy setters, and keep
    // legacy remove-first/reset-contents behavior without changing native APIs.
    friend struct LegacyDataBlockAccess;
    struct Param {
        std::int32_t name;
        ParamType type;
        std::array<std::uint8_t, 48> value{};
        std::string text;
        bool nullString = false;
    };
    explicit DataBlock(std::shared_ptr<NameMap> names);
    const Param* Typed(std::int32_t index, ParamType type) const noexcept;
    std::int32_t Append(const char* name, ParamType type, const void* value, std::size_t bytes);
    std::int32_t Set(const char* name, ParamType type, const void* value, std::size_t bytes);
    void CollectStrings(NameMap& strings) const; // 0068664C
    void WriteTree(ByteOutput& stream, const NameMap& strings) const; // 006866D8
    void ReadTree(ByteInput& stream, const NameMap& strings); // 006850F0
    std::shared_ptr<NameMap> names_;
    std::int32_t name_ = -1;
    std::vector<std::unique_ptr<DataBlock>> children_;
    std::vector<Param> params_;
};

} // namespace lrc::foundation
