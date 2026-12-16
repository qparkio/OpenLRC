#include "GameLegacyMaterialTextures.h"
#include "GameTrackStorage.h"
#include "GameVehicleNativeException.h"
#include "integration/GameDataBlockFiles.h"
#include "recovery/foundation_file_streams.h"
#include "memory/MathCpuDispatch.h"
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace {
using namespace lrc;
using namespace lrc::game;
namespace dx9 = dagor_native::dx9;
namespace hdr = dagor_native::textures;
#include "GameLegacyTextureConstants.inc"

dx9::BufferAllocator textureAllocator(NativeScoreAllocator* native) noexcept {
    return {native,
        [](void* p, std::uint32_t bytes) -> void* {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            return a->methods->allocate(a, bytes);
        },
        [](void* p, void* block) -> std::uint32_t {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            return a->methods->blockSize(a, block);
        },
        [](void* p, void* block, std::uint32_t bytes) -> void* {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            return a->methods->reallocate(a, block, bytes);
        },
        [](void* p, void* block) {
            auto* a = static_cast<NativeScoreAllocator*>(p);
            a->methods->release(a, block);
        }};
}
//The decoder's output allocator is captured in its native argument. Temporary
//buffers in the DTX/HDR helpers instead reload the canonical009b6a28 word.
dx9::BufferAllocator textureTemporaryAllocator() noexcept {
    return {&lrc_score_host::defaultAllocator,
        [](void* p, std::uint32_t bytes) -> void* {
            auto* a = *static_cast<NativeScoreAllocator**>(p);
            return a->methods->allocate(a, bytes);
        },
        [](void* p, void* block) -> std::uint32_t {
            auto* a = *static_cast<NativeScoreAllocator**>(p);
            return a->methods->blockSize(a, block);
        },
        [](void* p, void* block, std::uint32_t bytes) -> void* {
            auto* a = *static_cast<NativeScoreAllocator**>(p);
            return a->methods->reallocate(a, block, bytes);
        },
        [](void* p, void* block) {
            auto* a = *static_cast<NativeScoreAllocator**>(p);
            a->methods->release(a, block);
        }};
}
foundation::ContainerAllocator textureStringBackend(NativeScoreAllocator* native) noexcept {
    const auto buffer = textureAllocator(native);
    return {buffer.context, buffer.allocate, buffer.getSize, buffer.reallocate, buffer.release};
}
void __fastcall textureLoadingSource(const char* path, std::int32_t line) {
    resources::SetResourceLoadingSource(GameLegacyMaterialTextureServices::Required().dtx.textures.loading,
        path, line); //0068e1c4,owner0092d174
}
void __fastcall textureDiagnosticContext(const char* path, std::int32_t line) {
    GameLegacyMaterialTextureServices::Required().foundation.Diagnostics().SetContext(path, line);
}
void __cdecl textureDiagnosticFatal(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    try {
        GameLegacyMaterialTextureServices::Required().foundation.Diagnostics().VFatal(1, format,
            reinterpret_cast<const unsigned char*>(arguments));
    } catch (...) { va_end(arguments); throw; }
    va_end(arguments);
}
void* __cdecl textureCopyBytes(void* destination, const void* source, std::uint32_t count) {
    return std::memmove(destination, source, count);
}
std::int32_t __cdecl textureComparePrefix(const char* left, const char* right, std::uint32_t count) {
    return std::strncmp(left, right, count);
}
std::int32_t __cdecl textureCompareCaseInsensitive(const char* left, const char* right) {
    return _stricmp(left, right);
}
std::int32_t __cdecl textureIsSpace(std::int32_t value) { return std::isspace(value); }
std::int32_t __cdecl textureScanText(const char* input, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const auto result = std::vsscanf(input, format, arguments);
    va_end(arguments);
    return result; //007becb6 is the native CRT sscanf boundary.
}
double __cdecl textureLdexp(double value, std::int32_t exponent) {
    auto& services = GameLegacyMaterialTextureServices::Required();
    auto backend = math::SelectMathBackend(services.mathCpuClassification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(services.mathCpuClassification);
        backend = math::SelectMathBackend(services.mathCpuClassification);
    }
    std::uint64_t words;
    std::memcpy(&words, &value, sizeof words);
    words = backend == math::MathBackend::Simd
        ? math::LdexpSimd(words, exponent, services.mathErrors)
        : math::LdexpBaseline(words, exponent, services.mathErrors);
    std::memcpy(&value, &words, sizeof value);
    return value; //007abef8,original liveST0 ABI
}
NativeScoreAllocator* __fastcall textureStringAllocator() { return lrc_score_host::requiredStringAllocator(); }
const char* __fastcall textureFileExtension(const char* path) { return GameFileExtension(path); }
std::uint8_t __fastcall textureFileExists(const char* path, std::int32_t flags) {
    return GameLegacyMaterialTextureServices::Required().foundation.Files().Exists(path, flags);
}
NativeScoreFile* __fastcall textureFileOpen(const char* path, std::int32_t flags) {
    return reinterpret_cast<NativeScoreFile*>(
        GameLegacyMaterialTextureServices::Required().foundation.Files().Open(path, flags));
}
std::int32_t __fastcall textureFileClose(NativeScoreFile* file) {
    return GameLegacyMaterialTextureServices::Required().foundation.Files().Close(
        reinterpret_cast<foundation::FileHandle*>(file)) ? 1 : 0;
}
std::int32_t __fastcall textureFileRead(NativeScoreFile* file, void* destination, std::int32_t bytes) {
    return foundation::ReadFile(*reinterpret_cast<foundation::FileHandle*>(file), destination, bytes);
}
char* __fastcall textureFileReadLine(char* destination, std::int32_t limit, NativeScoreFile* file) {
    return foundation::ReadFileLine(destination, limit, *reinterpret_cast<foundation::FileHandle*>(file));
}
std::int32_t __fastcall textureInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at, std::int32_t added,
    std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator, at, added, stride, source, growth);
}
std::int32_t __fastcall textureAppendString(NativeScoreString* text, void*, const char* suffix) {
    return lrc_score_host::appendString(text, suffix);
}
NativeScoreString* __fastcall textureResolveFilename(NativeScoreString* result,
    const NativeScoreString* name) {
    //Existing Engine source implements the actual filename/VFS policy. Only
    //this native String result belongs to this bridge, with its source allocator.
    auto backend = textureStringBackend(name->allocator);
    const auto resolved = textures::ResolveDtxFilename(track_storage::Text(*name),
        GameLegacyMaterialTextureServices::Required().foundation.Files(), backend);
    if (resolved == track_storage::Text(*name)) {
        track_storage::CopyConstruct(*result, *name);
    } else {
        const NativeScoreString borrowed{0, static_cast<std::int32_t>(resolved.size())+1,
            const_cast<char*>(resolved.c_str()), name->allocator};
        track_storage::CopyConstruct(*result, borrowed);
    }
    return result;
}
dx9::Image32Header* __fastcall textureLoadColorImage(const char* name, NativeScoreAllocator* captured) {
    auto allocator = textureAllocator(captured);
    auto readers = GameLegacyMaterialTextureServices::Required().imageCodecs.Readers();
    return dx9::LoadRendererImage(readers, name, allocator);
}
dx9::Image8Header* __fastcall textureLoadTgaGray(const char* name, NativeScoreAllocator* captured) {
    auto allocator = textureAllocator(captured);
    return dx9::LoadTgaGrayFile(GameLegacyMaterialTextureServices::Required().imageCodecs.tga, name, allocator);
}
dx9::Image8Header* __fastcall textureLoadJpegGray(const char* name, NativeScoreAllocator* captured) {
    auto allocator = textureAllocator(captured);
    return dx9::LoadJpegGrayFile(GameLegacyMaterialTextureServices::Required().imageCodecs.jpeg, name, allocator);
}
textures::DtxFileRuntime& textureFileRuntime() {
    auto& services = GameLegacyMaterialTextureServices::Required();
    auto& runtime = services.dtx;
    runtime.textures.hdr.driver = reinterpret_cast<hdr::HdrDriver3d*>(services.state.driver);
    runtime.textures.defaultQuality = services.video.textureQualityLevel;
    runtime.textures.hdr.temporaryAllocator = textureTemporaryAllocator();
    return runtime;
}
textures::DtxLoadResult* __fastcall textureLoadDdsFile(textures::DtxLoadResult* out, void*,
    const char* name, std::uint32_t flags, std::int32_t levels, std::int32_t quality, std::uint8_t required) {
    textures::LoadDdsFile(*out, textureFileRuntime(), name, flags, levels, quality, required);
    return out;
}
textures::DtxLoadResult* __fastcall textureLoadDtxFile(textures::DtxLoadResult* out, void*,
    const char* name, std::uint32_t flags, std::int32_t levels, std::uint8_t required) {
    textures::LoadDtxFile(*out, textureFileRuntime(), name, flags, levels, required);
    return out;
}
dx9::Texture2DRecord* __fastcall textureCreateHdr(hdr::HdrImageHeader* image, const float* exposureGamma,
    const char* name, std::uint32_t flags, std::uint32_t required, hdr::HdrEncoding encoding,
    float toneScale, float whitePoint, float toneDenominator) {
    return hdr::CreateHdrTexture(textureFileRuntime().textures.hdr, image, exposureGamma, name,
        flags, required != 0, encoding, toneScale, whitePoint, toneDenominator);
}
void __fastcall textureUnwindRawTable(const NativeScoreString* text) {
    if (text->characters) text->allocator->methods->release(text->allocator, text->characters);
    //Native00402470/0044301c do not clear any of the four fields.
}
#include "GameLegacyTextureFactoryUnwindActions.inc"
}

#include "GameLegacyTextureFactoryUnwindInfo.inc"

namespace {
__declspec(naked) std::int32_t __fastcall textureAppendBytes(NativeScoreString*, void*, const char*, std::int32_t) {
    __asm {
#include "GameLegacyTexture00795968.inc"
    }
}
__declspec(naked) void __fastcall textureSplitPath(const char*, NativeScoreString*, NativeScoreString*) {
    __asm {
#include "GameLegacyTexture006931b4.inc"
    }
}
__declspec(naked) dx9::Image8Header* __fastcall textureLoadGrayImage(const char*, NativeScoreAllocator*) {
    __asm {
#include "GameLegacyTexture006997d8.inc"
    }
}
__declspec(naked) std::uint8_t __fastcall textureResizeGray(dx9::Image8Header**, std::int32_t,
    std::int32_t, NativeScoreAllocator*) {
    __asm {
#include "GameLegacyTexture007a491c.inc"
    }
}
__declspec(naked) std::uint8_t __fastcall textureResizeGrayAndRelease(dx9::Image8Header**, std::int32_t,
    std::int32_t, NativeScoreAllocator*, NativeScoreAllocator*) {
    __asm {
#include "GameLegacyTexture007a48d0.inc"
    }
}
__declspec(naked) std::int32_t __fastcall textureReadHdrPixels(NativeScoreFile*, float*, std::int32_t, std::int32_t) {
    __asm {
#include "GameLegacyTexture0071f8f4.inc"
    }
}
__declspec(naked) hdr::HdrImageHeader* __fastcall textureLoadHdrFile(const char*, NativeScoreAllocator*, float*) {
    __asm {
#include "GameLegacyTexture0071f5ec.inc"
    }
}
__declspec(naked) hdr::HdrImageHeader* __fastcall textureLoadHdrImage(const char*, NativeScoreAllocator*, float*) {
    __asm {
#include "GameLegacyTexture006998e8.inc"
    }
}
__declspec(naked) dx9::TextureResourceRecord* __fastcall textureLoadHalf(
    NativeLegacyTextureFactory*, void*, const char*, std::uint8_t) {
    __asm {
#include "GameLegacyTexture00697a4c.inc"
    }
}
__declspec(naked) dx9::TextureResourceRecord* __fastcall textureLoadInverseHalf(
    NativeLegacyTextureFactory*, void*, const char*, std::uint8_t) {
    __asm {
#include "GameLegacyTexture00697b28.inc"
    }
}
__declspec(naked) dx9::TextureResourceRecord* __fastcall textureLoadBump(
    NativeLegacyTextureFactory*, void*, const char*, std::uint8_t) {
    __asm {
#include "GameLegacyTexture006973f4.inc"
    }
}
__declspec(naked) dx9::TextureResourceRecord* __fastcall textureLoadDds(
    NativeLegacyTextureFactory*, void*, const char*, std::uint8_t) {
    __asm {
#include "GameLegacyTexture0071382c.inc"
    }
}
void __fastcall textureFactoryNoOperation(NativeLegacyTextureFactory*, void*) {} //004010c4 plainRET
const auto textureNoOperation = reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::noOperation04)>(
    &textureFactoryNoOperation);
const NativeLegacyTextureFactoryMethods textureHalfMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&textureLoadHalf),
    textureNoOperation,textureNoOperation,textureNoOperation,textureNoOperation};
const NativeLegacyTextureFactoryMethods textureInverseHalfMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&textureLoadInverseHalf),
    textureNoOperation,textureNoOperation,textureNoOperation,textureNoOperation};
const NativeLegacyTextureFactoryMethods textureBumpMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&textureLoadBump),
    textureNoOperation,textureNoOperation,textureNoOperation,textureNoOperation};
const NativeLegacyTextureFactoryMethods textureDdsMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&textureLoadDds),
    textureNoOperation,textureNoOperation,textureNoOperation,textureNoOperation};
}

namespace lrc::game {
const NativeLegacyTextureFactoryMethods& LegacyDdsTextureFactoryMethods() noexcept {
    return textureDdsMethods;
}
NativeScoreString* __fastcall ResolveLegacyTextureFilename(NativeScoreString* out,
    const NativeScoreString* source) {
    return textureResolveFilename(out, source);
}
__declspec(naked) std::int32_t __fastcall AppendLegacyTextureBytes(NativeScoreString*,
    void*, const char*, std::int32_t) {
    __asm JMP textureAppendBytes
}
void BindLegacyMaterialTextureNativeState(NativeLegacyMaterialTextureState& state) noexcept {
    textureGlobal009b560c = &state.driver;
    textureGlobal009b6a28 = &lrc_score_host::defaultAllocator;
    textureGlobal009b6a34 = &lrc_score_host::stringAllocator;
    textureGlobal009b64f0 = &state.grayScratch[0];
    textureGlobal009b64f4 = &state.grayScratch[1];
    textureGlobal009b64f8 = &state.grayScratch[2];
    textureGlobal009b64fc = &state.grayScratch[3];
    textureGlobal009b6500 = &state.grayScratch[4];
    textureGlobal009b6504 = &state.grayScratch[5];
    textureGlobal009b6508 = &state.grayScratch[6];
    textureGlobal009b650c = &state.grayScratch[7];
    textureGlobal009b6510 = &state.grayScratch[8];
    textureGlobal009b6514 = &state.grayScratch[9];
    textureGlobal009b6518 = &state.grayScratch[10];
    textureGlobal009b651c = &state.grayScratch[11];
}
NativeLegacyTextureFactory* LegacyMaterialTextureFactory(std::int32_t kind) {
    auto& state = GameLegacyMaterialTextureServices::Required().state;
    NativeLegacyTextureFactory** owner;
    std::uint32_t bytes;
    const NativeLegacyTextureFactoryMethods* methods;
    switch (kind) {
    case 0: owner=&state.factory0; bytes=0x14; methods=&textureDdsMethods; break;
    case 1: owner=&state.factory1; bytes=0x0c; methods=&textureHalfMethods; break;
    case 2: owner=&state.factory2; bytes=0x0c; methods=&textureInverseHalfMethods; break;
    case 3: owner=&state.factory3; bytes=0x10; methods=&textureBumpMethods; break;
    default: return nullptr;
    }
    if (*owner) return *owner;
    auto* allocator = lrc_score_host::manager2Allocator; //Direct009b6a2c,not initialization getter.
    auto* self = static_cast<NativeLegacyTextureFactory*>(allocator->methods->allocate(allocator, bytes));
    if (self) {
        self->field04=self->field08=0;
        self->methods=methods;
        if (kind==0) {
            auto* dds=static_cast<NativeLegacyDdsTextureFactory*>(self);
            dds->flags=0xc0;
            dds->field10=0;
        } else if (kind==3) {
            static_cast<NativeLegacyBumpTextureFactory*>(self)->pairedGradient=1;
        }
    }
    *owner=self;
    return self;
}
}
#include "GameLegacyTextureFactories.lifted_thunks.inc"
