#pragma once
#include "foundation.h"
#include "resource_loading.h"
#include "../include/native_hdr_texture.h"
#include "../include/native_dx9_texture_access.h"

namespace lrc::textures {
namespace dx9 = dagor_native::dx9;
namespace hdr = dagor_native::textures;

// The file has a fixed 32-byte metadata prefix (or a trailing metadata block
// for the legacy DDS form). Names are assigned only to fields used by the
// recovered consumer; the remaining words retain their exact byte layout.
struct DtxMetadata {
    std::uint32_t version, addressU, addressV;
    std::uint16_t highQualitySkip, reserved0E;
    std::uint32_t reserved10;
    std::uint16_t mediumQualitySkip, reserved16;
    std::uint32_t reserved18;
    std::uint16_t lowQualitySkip, reserved1E;
};
void InitializeDtxMetadata(DtxMetadata&); // 0070EDD0
std::int32_t DtxMipSkip(const DtxMetadata&, std::int32_t quality,
    std::int32_t defaultQuality); // 0070CF30

class DtxInput : public foundation::ByteInput {
public:
    virtual std::int32_t Tell() const = 0;
    virtual void SeekTo(std::int32_t) = 0;
    virtual void SeekRelative(std::int32_t) = 0;
};
// Exact original methods used by this loader. The unneeded slots remain opaque.
struct DtxTextureMethods : dx9::TextureResourceMethods {
    dx9::OpaqueMethod beforeAddress[4]; // +0C..18
    bool (LRC_DX9_THISCALL* SetAddressU)(dx9::TextureResourceRecord*, std::uint32_t);
    bool (LRC_DX9_THISCALL* SetAddressV)(dx9::TextureResourceRecord*, std::uint32_t);
    dx9::OpaqueMethod beforeUpload[8]; // +24..40
    bool (LRC_DX9_THISCALL* UploadPixels)(dx9::TextureResourceRecord*, const void*,
        std::int32_t, std::int32_t, std::uint32_t); // +44
    dx9::OpaqueMethod beforeLock[4]; // +48..54
    bool (LRC_DX9_THISCALL* Lock)(dx9::TextureResourceRecord*, void**, std::int32_t*, std::uint32_t);
    std::int32_t (LRC_DX9_THISCALL* Unlock)(dx9::TextureResourceRecord*);
    dx9::OpaqueMethod beforeInfo[3]; // +60..68
    bool (LRC_DX9_THISCALL* GetLevelInfo)(dx9::TextureResourceRecord*, dx9::TextureLevelInfo*, std::uint32_t);
};
struct DtxLoadResult {
    dx9::TextureResourceRecord* texture;
    DtxMetadata metadata;
    std::uint32_t flags;
    std::int32_t levels, quality;
    std::uint8_t fatalOnError, software;
    std::uint8_t untouched32[2];
};
enum class DtxFailure {Allocation, CreateTexture, UnsupportedFourCc, DimensionsChanged, UnsupportedDxt, AsyncRead};
struct DtxRuntime {
    hdr::HdrTextureRuntime hdr;
    resources::ResourceLoadingRuntime loading;
    std::int32_t defaultQuality = 0; // original 009A11F8
    hdr::HdrEncoding encoding = hdr::HdrEncoding::Rgbe; // 009A2384
    float toneScale = 1, whitePoint = 1, toneDenominator = 1;
    void* diagnosticContext = nullptr;
    // Fatal/diagnostic bridge; the original continues if this call returns.
    void (*report)(void*, DtxFailure, std::uint32_t detail, const char* driverError) = nullptr;
};
void SetDtxHdrSettings(DtxRuntime&, hdr::HdrEncoding, float, float, float); // 0070CA44
void LoadDtx(DtxLoadResult&, DtxRuntime&, DtxInput&, std::int32_t dataSize,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels,
    std::uint8_t fatalOnError, std::uint8_t software); // 0070CA6C
void ReadDtxPayload(DtxLoadResult&, DtxRuntime&, foundation::ByteInput&, std::int32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels,
    std::uint8_t fatalOnError, std::uint8_t software); // 0070CBA0
bool CreateDtxTexture(DtxLoadResult&, DtxRuntime&, const void*, std::int32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels,
    std::uint8_t fatalOnError, std::uint8_t software); // 0070CC2C
// 0070CF84 ignores both the byte-count register and skip-level argument. The
// caller must supply a complete readable DDS payload, as in the original.
dx9::TextureResourceRecord* LoadSoftwareDds(DtxRuntime&, const void* dds,
    std::uint32_t flags, std::int32_t levels, std::int32_t skip);
void CopyDtxBgr(std::uint32_t width, std::uint32_t height, const void*, std::int32_t,
    void*, std::int32_t); // 0070C17C: BGRA bytes with exponent forced to 128
void ConvertDtxFloatRgba(std::uint32_t width, std::uint32_t height, const void*, std::int32_t,
    void*, std::int32_t); // 0070C840: four source floats, RGBE output
void CopyDtxRows(std::uint32_t width, std::uint32_t height, const void*, std::int32_t,
    void*, std::int32_t); // 0070C9E8: min(sourcePitch,destinationPitch), unsigned
void UnsupportedDtxBlocks(DtxRuntime&); // 0070C820

static_assert(sizeof(DtxMetadata) == 32 && offsetof(DtxMetadata, lowQualitySkip) == 0x1c);
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(DtxLoadResult) == 52 && offsetof(DtxLoadResult, fatalOnError) == 0x30);
static_assert(offsetof(DtxTextureMethods, SetAddressU) == 0x1c && offsetof(DtxTextureMethods, Lock) == 0x58);
static_assert(offsetof(DtxTextureMethods, GetLevelInfo) == 0x6c);
#endif
}
