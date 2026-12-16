#include "dtx_loader.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace lrc::textures {
namespace {
constexpr std::uint32_t DdsMagic = 0x20534444, Rgbe = 0x45424752;
std::uint32_t Word(const void* data, std::size_t offset) {
    std::uint32_t value; std::memcpy(&value, static_cast<const std::uint8_t*>(data) + offset, 4); return value;
}
std::int32_t Subtract(std::int32_t a, std::uint32_t b) {return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - b);}
const DtxTextureMethods* Methods(dx9::TextureResourceRecord* texture) {return static_cast<const DtxTextureMethods*>(texture->methods);}
void Report(DtxRuntime& r, DtxFailure failure, std::uint32_t detail = 0, const char* error = nullptr) {
    if(r.report) r.report(r.diagnosticContext, failure, detail, error);
}
void* Allocate(DtxRuntime& r, std::uint32_t bytes) {auto& a = r.hdr.temporaryAllocator; return a.allocate(a.context, bytes);}
void Release(DtxRuntime& r, void* memory) {auto& a = r.hdr.temporaryAllocator; a.release(a.context, memory);}
std::int64_t Truncate64(double value) {
    if(!(value >= -9223372036854775808.0 && value < 9223372036854775808.0)) return std::numeric_limits<std::int64_t>::min();
    return static_cast<std::int64_t>(value);
}
// Signed comparisons and wrapping differences reproduce the nearest-power
// check, including nonpositive dimensions. They are not validation guards.
std::int32_t NearestPowerOfTwo(std::int32_t value) {
    std::uint32_t lower = 1;
    for(auto n = value; n > 1;) {n >>= 1; lower *= 2;}
    const auto upper = lower * 2;
    return static_cast<std::int32_t>(static_cast<std::int32_t>(upper - value) <
        static_cast<std::int32_t>(static_cast<std::uint32_t>(value) - lower) ? upper : lower);
}
}
void InitializeDtxMetadata(DtxMetadata& m) {m = {3, 1, 1, 0, 0, 0, 1, 0, 0, 2, 0};}
std::int32_t DtxMipSkip(const DtxMetadata& m, std::int32_t quality, std::int32_t defaultQuality) {
    if(quality == -1) quality = defaultQuality == 1 || defaultQuality == 2 ? defaultQuality : 0;
    const auto skip = quality == 0 ? m.highQualitySkip : quality == 1 ? m.mediumQualitySkip : quality == 2 ? m.lowQualitySkip : 0;
    return std::min(skip, 3);
}
void SetDtxHdrSettings(DtxRuntime& r, hdr::HdrEncoding encoding, float scale, float white, float denominator) {
    r.encoding = encoding; r.toneScale = scale; r.whitePoint = white; r.toneDenominator = denominator;
}
void LoadDtx(DtxLoadResult& out, DtxRuntime& r, DtxInput& input, std::int32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels, std::uint8_t fatal, std::uint8_t software) {
    out.texture = nullptr; InitializeDtxMetadata(out.metadata);
    out.flags = flags; out.levels = levels; out.quality = quality; out.fatalOnError = fatal; out.software = software;
    if(bytes <= 0) input.Read(&bytes, 4);
    const auto start = input.Tell();
    std::uint32_t metadataBytes; input.Read(&metadataBytes, 4);
    if(metadataBytes != DdsMagic) {
        input.Read(&out.metadata, static_cast<std::int32_t>(std::min(metadataBytes, 32u)));
        if(metadataBytes > 32) input.SeekRelative(static_cast<std::int32_t>(metadataBytes - 32));
        bytes = Subtract(Subtract(bytes, metadataBytes), 4);
    } else {
        input.SeekRelative(Subtract(bytes, 36)); input.Read(&out.metadata, 32); input.SeekTo(start);
        bytes = Subtract(bytes, 28); // Original legacy-DDS adjustment is 28, not 32.
    }
    if(!(out.metadata.addressU & 7)) out.metadata.addressU = 1;
    if(!(out.metadata.addressV & 7)) out.metadata.addressV = out.metadata.addressU;
    ReadDtxPayload(out, r, input, bytes, out.quality, out.flags, out.levels, out.fatalOnError, out.software);
}
void ReadDtxPayload(DtxLoadResult& out, DtxRuntime& r, foundation::ByteInput& input, std::int32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels, std::uint8_t fatal, std::uint8_t software) {
    void* data = Allocate(r, static_cast<std::uint32_t>(bytes));
    if(!data) {if(fatal) Report(r, DtxFailure::Allocation, static_cast<std::uint32_t>(bytes)); return;}
    // Native stream exceptions leave this allocation outstanding; this unit
    // preserves that lifetime instead of introducing different unwind behavior.
    input.Read(data, bytes); CreateDtxTexture(out, r, data, bytes, quality, flags, levels, fatal, software); Release(r, data);
}
bool CreateDtxTexture(DtxLoadResult& out, DtxRuntime& r, const void* data, std::int32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels, std::uint8_t fatal, std::uint8_t software) {
    const auto skip = DtxMipSkip(out.metadata, quality, r.defaultQuality);
    if(software) out.texture = LoadSoftwareDds(r, data, flags, levels, skip);
    else if(Word(data, 0x54) != Rgbe || r.encoding == hdr::HdrEncoding::Rgbe)
        out.texture = r.hdr.driver->methods->CreateDds(r.hdr.driver, data, static_cast<std::uint32_t>(bytes), flags, levels, skip);
    else {
        auto* temporary = r.hdr.driver->methods->CreateDds(r.hdr.driver, data, static_cast<std::uint32_t>(bytes), flags, 1, skip);
        // Failed creation and an unexpected resource kind retain out.texture.
        // The original does not release a non-2D temporary in this branch.
        if(temporary && temporary->methods->ResourceType(temporary) == 0) {
            dx9::TextureLevelInfo info; Methods(temporary)->GetLevelInfo(temporary, &info, 0);
            const auto width = static_cast<std::int16_t>(info.width), height = static_cast<std::int16_t>(info.height);
            auto* image = static_cast<hdr::HdrImageHeader*>(Allocate(r, static_cast<std::uint32_t>(width) * height * 12u + 4u));
            image->width = width; image->height = height;
            void* pixels; std::int32_t pitch; Methods(temporary)->Lock(temporary, &pixels, &pitch, 0);
            auto* rgb = reinterpret_cast<float*>(image + 1);
            for(std::uint32_t y = 0; y < static_cast<std::uint32_t>(height); ++y) {
                const auto* row = static_cast<const std::uint8_t*>(pixels) + static_cast<std::int32_t>(y) * pitch;
                for(std::uint32_t x = 0; x < static_cast<std::uint32_t>(width); ++x, rgb += 3) {
                    const auto* p = row + x * 4;
                    const double scale = p[3] ? std::ldexp(1.0, static_cast<int>(p[3]) - 136) : 0;
                    rgb[0] = static_cast<float>(p[2] * scale); rgb[1] = static_cast<float>(p[1] * scale); rgb[2] = static_cast<float>(p[0] * scale);
                }
            }
            Methods(temporary)->Unlock(temporary);
            const float exposureGamma[2] = {1, 1};
            out.texture = hdr::CreateHdrTexture(r.hdr, image, exposureGamma, "dtx", flags, fatal != 0,
                r.encoding, r.toneScale, r.whitePoint, r.toneDenominator);
            temporary->methods->Release(temporary);
        }
    }
    if(!out.texture) {
        r.hdr.driver->methods->LastError(r.hdr.driver);
        if(fatal) Report(r, DtxFailure::CreateTexture, 0, r.hdr.driver->methods->LastError(r.hdr.driver));
        return false;
    }
    Methods(out.texture)->SetAddressU(out.texture, out.metadata.addressU & 7);
    Methods(out.texture)->SetAddressV(out.texture, out.metadata.addressV & 7);
    return true;
}
void CopyDtxBgr(std::uint32_t width, std::uint32_t height, const void* source, std::int32_t sourcePitch, void* output, std::int32_t outputPitch) {
    auto* src = static_cast<const std::uint8_t*>(source); auto* dst = static_cast<std::uint8_t*>(output);
    for(std::uint32_t y = 0; y < height; ++y, src += sourcePitch, dst += outputPitch)
        for(std::uint32_t x = 0; x < width; ++x) {
            dst[x * 4] = src[x * 4]; dst[x * 4 + 1] = src[x * 4 + 1]; dst[x * 4 + 2] = src[x * 4 + 2]; dst[x * 4 + 3] = 128;
        }
}
void ConvertDtxFloatRgba(std::uint32_t width, std::uint32_t height, const void* source, std::int32_t sourcePitch, void* output, std::int32_t outputPitch) {
    auto* src = static_cast<const std::uint8_t*>(source); auto* dst = static_cast<std::uint8_t*>(output);
    for(std::uint32_t y = 0; y < height; ++y, src += sourcePitch, dst += outputPitch)
        for(std::uint32_t x = 0; x < width; ++x) {
            float rgb[3]; std::memcpy(rgb, src + x * 16, 12);
            float maximum = rgb[1] > rgb[0] ? rgb[1] : rgb[0]; maximum = maximum >= rgb[2] ? maximum : rgb[2];
            auto* pixel = dst + x * 4;
            if(!(maximum >= 1.000000023742228e-32f)) {std::memset(pixel, 0, 4); continue;}
            int exponent = 0;
            const double fraction = std::isfinite(maximum) ? std::frexp(maximum, &exponent) : maximum;
            const double scale = fraction * 255.0 / maximum;
            exponent = std::max(-128, std::min(exponent, 127));
            pixel[0] = static_cast<std::uint8_t>(Truncate64(rgb[2] * scale));
            pixel[1] = static_cast<std::uint8_t>(Truncate64(rgb[1] * scale));
            pixel[2] = static_cast<std::uint8_t>(Truncate64(rgb[0] * scale)); pixel[3] = static_cast<std::uint8_t>(exponent + 128);
        }
}
void CopyDtxRows(std::uint32_t, std::uint32_t height, const void* source, std::int32_t sourcePitch, void* output, std::int32_t outputPitch) {
    auto* src = static_cast<const std::uint8_t*>(source); auto* dst = static_cast<std::uint8_t*>(output);
    const auto bytes = std::min(static_cast<std::uint32_t>(sourcePitch), static_cast<std::uint32_t>(outputPitch));
    for(std::uint32_t y = 0; y < height; ++y, src += sourcePitch, dst += outputPitch) std::memcpy(dst, src, bytes);
}
void UnsupportedDtxBlocks(DtxRuntime& r) {Report(r, DtxFailure::UnsupportedDxt);}
dx9::TextureResourceRecord* LoadSoftwareDds(DtxRuntime& r, const void* data, std::uint32_t flags, std::int32_t levels, std::int32_t) {
    const auto fourCc = Word(data, 0x54); const bool compressed = (Word(data, 0x50) & 4) != 0;
    if(compressed && fourCc != 0x74) {
        if(fourCc != 0x31545844 && fourCc != 0x33545844 && fourCc != 0x35545844) Report(r, DtxFailure::UnsupportedFourCc, fourCc);
        return nullptr;
    }
    if(Word(data, 0) != DdsMagic || Word(data, 4) != 124) return nullptr;
    const int encoding = compressed ? 5 : fourCc == Rgbe ? 4 : 0;
    auto count = (Word(data, 8) & 0x20000) ? static_cast<std::int32_t>(Word(data, 0x1c)) : 1;
    count = std::min(count, levels); if(!count) count = 1;
    auto width = static_cast<std::int32_t>(Word(data, 0x10)), height = static_cast<std::int32_t>(Word(data, 0x0c));
    if(NearestPowerOfTwo(width) != width || NearestPowerOfTwo(height) != height) flags |= 0x2000;
    auto* texture = r.hdr.driver->methods->CreateImage(r.hdr.driver, nullptr, width, height, flags, count);
    if(!texture || texture->methods->ResourceType(texture) != 0) return texture;
    dx9::TextureLevelInfo info; Methods(texture)->GetLevelInfo(texture, &info, 0);
    if(static_cast<std::int16_t>(info.width) != width || static_cast<std::int16_t>(info.height) != height) {
        Report(r, DtxFailure::DimensionsChanged); texture->methods->Release(texture); return nullptr;
    }
    auto* source = static_cast<const std::uint8_t*>(data) + 128;
    for(std::int32_t level = 0; level < count; ++level) {
        const auto pitch = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) *
            (compressed ? 16u : Word(data, 0x58) >> 3));
        void* destination = nullptr; std::int32_t destinationPitch = 0;
        if(Methods(texture)->Lock(texture, &destination, &destinationPitch, static_cast<std::uint32_t>(level))) {
            if(encoding == 5) ConvertDtxFloatRgba(width, height, source, pitch, destination, destinationPitch);
            else if(encoding == 4) CopyDtxRows(width, height, source, pitch, destination, destinationPitch);
            else CopyDtxBgr(width, height, source, pitch, destination, destinationPitch);
            Methods(texture)->Unlock(texture);
        }
        source += static_cast<std::int32_t>(static_cast<std::uint32_t>(pitch) * height);
        width >>= 1; height >>= 1; // The original does not clamp the 1x1 tail.
    }
    return texture;
}
}
