#pragma once

// Readable semantic recovery from the SHA-256 pinned LRC executable.
// See FOUNDATION_AUDIT.md. This is not a replacement native vtable/ABI.
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>
#include <array>

namespace lrc::foundation {

// Verified x86 layouts. Pointer values are addresses, not host pointers.
struct VirtualRegion32 {
    std::uint32_t base;       // +00
    std::uint32_t reserved;   // +04: requested bytes, not OS page rounding
    std::uint32_t committed;  // +08: last successful requested commit size
};
struct NameMap32 {
    std::uint32_t vtable;
    std::uint32_t inherited[2]; // Unrecovered base class; no invented semantics.
    std::int32_t capacity;      // +0c
    std::int32_t count;         // +10
    std::uint32_t names;        // +14: char**
    std::uint32_t allocator;    // +18: allocator for pointer array
};
struct MemoryInput32 {
    std::uint32_t vtable;
    std::uint32_t blockCapacity, blockCount, blocks, blockAllocator;
    std::uint32_t data;       // +14
    std::int32_t length;      // +18
    std::int32_t position;    // +1c
};
static_assert(sizeof(VirtualRegion32) == 12);
static_assert(offsetof(NameMap32, names) == 0x14);
static_assert(offsetof(MemoryInput32, position) == 0x1c);

struct AllocationProvider {
    void* context;
    void* (*allocate)(void* context, std::size_t bytes);
};
// 007A7E74. Allocation provider adapts native IMemAlloc::alloc at vtable +10.
char* DuplicateString(const char* text, AllocationProvider allocator);
// 007A33E8 / 007A33F4. Return the value before the operation, with 32-bit wrap.
std::int32_t AtomicFetchIncrement(std::int32_t& value);
std::int32_t AtomicFetchDecrement(std::int32_t& value);

// The native 12-byte lazy virtual region, with direct Win32 backing.
// 007A8884 initializes, 007A8894/007A889C release, 007A88C0 commits,
// 007A8918 reserves. Copying is forbidden because ownership is singular.
class VirtualRegion {
public:
    VirtualRegion() noexcept;
    ~VirtualRegion();
    VirtualRegion(const VirtualRegion&) = delete;
    VirtualRegion& operator=(const VirtualRegion&) = delete;
    void* Reserve(std::uint32_t bytes);
    bool Commit(std::uint32_t bytes);
    void Release() noexcept;
    void* Base() const noexcept { return base_; }
    std::uint32_t Reserved() const noexcept { return reserved_; }
    std::uint32_t Committed() const noexcept { return committed_; }
private:
    void* base_;
    std::uint32_t reserved_;
    std::uint32_t committed_;
};

// Stream boundary adapters: native IGenLoad::read and IGenSave::write are slot
// +04 and transfer exactly the requested size or throw. Their full vtables are
// deliberately not declared from a guessed interface.
class ByteInput {
public:
    virtual ~ByteInput() = default;
    virtual void Read(void* destination, std::int32_t bytes) = 0;
};
class ByteOutput {
public:
    virtual ~ByteOutput() = default;
    virtual void Write(const void* source, std::int32_t bytes) = 0;
};
class StreamError : public std::runtime_error {
public:
    explicit StreamError(const char* operation) : std::runtime_error(operation) {}
};

// 007A2AEC..007A2C34. This class is a borrowed memory view; native ownership/
// allocation methods 007A29AC/007A2A48 are recovered in foundation_owned_streams.h.
// Error bridge throws StreamError instead of the original MSVC exception type.
class MemoryInput final : public ByteInput {
public:
    MemoryInput(const void* data, std::int32_t length);
    void Read(void* destination, std::int32_t bytes) override; // 007A2AEC
    std::int32_t TryRead(void* destination, std::int32_t bytes); // 007A2B5C
    std::int32_t Tell() const; // 007A2BA8
    void SeekTo(std::int32_t position); // 007A2BEC
    void SeekRelative(std::int32_t delta); // 007A2C34
    std::int32_t Length() const noexcept { return length_; }
    std::int32_t BeginBlock(); // 007A1DD8: reads signed length, returns length
    std::uint32_t BeginTaggedBlock(); // 007A1EE4: length includes four-byte tag
    void EndBlock(); // 007A2000: seek to saved end, then pop
    std::int32_t BlockLength() const; // 007A20A0
    std::int32_t BlockRemaining() const; // 007A20E8; can be negative
    std::size_t BlockDepth() const noexcept { return blocks_.size(); }
private:
    struct Block { std::int32_t start, length; };
    const std::uint8_t* data_;
    std::int32_t length_;
    std::int32_t position_;
    std::vector<Block> blocks_;
};

// MemGeneralSaveCB, vtable 00A0FB70. Allocation is a host vector adapter; byte
// contents, growth rounding, cursor, length and block patching follow native.
// A save stream's +10 method seeks FROM END; it is not input's relative seek.
class MemoryOutput final : public ByteOutput {
public:
    MemoryOutput(std::int32_t initialCapacity, std::int32_t growthQuantum);
    void Write(const void* source, std::int32_t bytes) override; // 007A2674
    std::int32_t Tell() const; // 007A26D0
    void SeekTo(std::int32_t position); // 007A26F4
    void SeekFromEnd(std::int32_t offset); // 007A2720: offset must be <= 0
    std::int32_t Length() const noexcept { return length_; } // 007A2754
    std::int32_t Capacity() const noexcept { return static_cast<std::int32_t>(data_.size()); }
    const std::uint8_t* Data() const noexcept { return data_.data(); }
    void BeginBlock(); // 007A1B8C: writes zero length placeholder
    void BeginTaggedBlock(std::uint32_t tag); // 007A1C4C
    void EndBlock(); // 007A1D28: backpatches payload length, restores cursor
    std::size_t BlockDepth() const noexcept { return blocks_.size(); }
private:
    void Resize(std::int32_t bytes); // 007A25E0
    std::vector<std::uint8_t> data_;
    std::vector<std::int32_t> blocks_;
    std::int32_t length_ = 0, position_ = 0, growthQuantum_;
};

// Native NameMap's logical contents and binary format. Host vector/string
// storage replaces allocation plumbing, not lookup/order/serialization rules.
class NameMap {
public:
    NameMap() = default; // 00698A50, excluding unrecovered inherited base
    void Clear() noexcept; // 00698A7C; destructor 00698988 releases the same names
    std::int32_t Count() const noexcept;
    const char* Name(std::int32_t id) const noexcept; // 00698AC8
    std::int32_t Find(const char* name) const; // 00698C88
    std::int32_t Add(const char* name); // 00698CF0
    std::int32_t AddCaseInsensitive(const char* name); // 00698E50
    void Save(ByteOutput& stream) const; // 00698AE4
    void Load(ByteInput& stream); // 00698B98
private:
    std::int32_t Append(const char* name);
    std::vector<std::string> names_;
};

struct Matrix4x4 {
    float m[4][4]; // native linear sequence of sixteen floats, 64 bytes
};
struct Plane {
    float x, y, z, d;
};
static_assert(sizeof(Matrix4x4) == 64);
// 00679A50; native arguments are rows of a 3x3 determinant on the stack.
double Determinant3x3(const float* nine);
// 006796F8. Input/output aliasing is supported.
Matrix4x4 Adjugate4x4(const Matrix4x4& matrix);
// 00679AA0. Native stores the first three cofactors to float before summing.
double Determinant4x4(const Matrix4x4& matrix);
// 00679678. Includes native float determinant rounding and division behavior;
// singular matrices produce infinities/NaNs. There is no invented epsilon guard.
Matrix4x4 Inverse4x4(const Matrix4x4& matrix);
// 00679BCC. Row-vector convention; no normalization of supplied plane.
Matrix4x4 PlaneReflection4x4(const Plane& plane);

struct Vector3 { float x, y, z; };
struct Box3 { Vector3 minimum, maximum; };
struct BoxAxes { Vector3 axis[3]; };
struct PerspectiveFrustum {
    Vector3 axis[3];  // +00/+0c/+18: camera right/up/forward in world space
    Vector3 origin;   // +24
    float halfWidth, halfHeight, nearDistance, farDistance; // +30..+3c
};
static_assert(sizeof(PerspectiveFrustum) == 0x40);
// 00679C7C: ECX=box, EDX=box axes, stack argument=frustum. The midpoint of
// min/max is the world-space box center; half differences give local extents.
// Axes must be orthonormal; 0<near<far and positive half sizes are the native
// geometric domain. All 26 separating-axis families are retained, no epsilon.
bool FrustumIntersectsBox(const Box3& box, const BoxAxes& axes, const PerspectiveFrustum& frustum);

// 0067AE9C initializes the approximate-sqrt mantissa table and the fixed-seed
// noise state. 0067B044 reseeds the 512 gradients/permutation; 006795F8 samples.
// Native stores only x/y from normalized THREE-dimensional random gradients.
// The table dimensions and default seed come directly from native instructions.
class MathTables {
public:
    static constexpr std::uint32_t DefaultSeed = 0x42c5ffb1;
    explicit MathTables(std::uint32_t seed = DefaultSeed);
    void Reseed(std::uint32_t seed); // 0067B044, sqrt table already initialized
    // Camera effects use the same generator on their own state views.
    using Mantissas = std::array<std::uint32_t, 65536>;
    using PermutationTable = std::array<std::uint32_t, 1024>;
    using GradientTable = std::array<std::array<float, 2>, 512>;
    static void BuildNoise(std::uint32_t seed, const Mantissas& roots,
                           PermutationTable& permutation, GradientTable& gradients);
    double Sample1D(float x) const; // 006795F8, floor cell, period 512
    const std::array<std::uint32_t, 65536>& SqrtMantissas() const { return sqrtMantissas_; }
    const std::array<std::uint32_t, 1024>& Permutation() const { return permutation_; }
    const std::array<std::array<float, 2>, 512>& Gradients() const { return gradients_; }
    const std::array<float, 12>& IdentityAffine() const { return identityAffine_; }
    const std::array<float, 12>& ZeroAffine() const { return zeroAffine_; }
    const Matrix4x4& Identity4() const { return identity4_; }
    const Matrix4x4& Zero4() const { return zero4_; }
private:
    std::array<std::uint32_t, 65536> sqrtMantissas_;
    std::array<std::uint32_t, 1024> permutation_;
    std::array<std::array<float, 2>, 512> gradients_;
    std::array<float, 12> identityAffine_{};
    std::array<float, 12> zeroAffine_{};
    Matrix4x4 identity4_{};
    Matrix4x4 zero4_{};
};

float ApproximateSqrt(float value, const MathTables::Mantissas& roots);

} // namespace lrc::foundation
