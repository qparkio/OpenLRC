#include "GameLegacyMaterialTextures.h"
#include "GameTrackStorage.h"
#include "integration/GameDataBlockFiles.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_dx9_texture_dispatch.h"
#include "include/native_hdr_decoder.h"
#include "recovery/foundation_file_streams.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>

namespace {
using namespace lrc;
using namespace lrc::game;
namespace dx9 = dagor_native::dx9;
namespace hdr = dagor_native::textures;
using lrc_score_host::defaultAllocator;
using Texture = dx9::TextureResourceRecord;
using GrayImage = dx9::Image8Header;
using ColorImage = dx9::Image32Header;
using Factory = NativeLegacyTextureFactory;
constexpr char materialFile[] = "../../\\prog/engine/core\\mattex.cpp";
constexpr char animationFile[] = "../../\\prog/engine/core\\animtex.cpp";

GameLegacyMaterialTextureServices& services() {
    return GameLegacyMaterialTextureServices::Required();
}
dx9::InitializingDriver* driver() {
    return services().state.driver;
}
const char* driverError() {
    return dx9::Methods(*driver()).GetDriverDiagnostic(driver());
}
template <class... Args> void fatal(const char* file, int line, const char* message, Args... args) {
    auto& diagnostics = services().foundation.Diagnostics();
    diagnostics.SetContext(file, line);
    diagnostics.FatalWithShutdown(message, args...);
}
struct ImageRelease {
    NativeScoreAllocator* memory;
    void operator()(void* p) const { memory->methods->release(memory, p); }
};
template <class T> using Image = std::unique_ptr<T, ImageRelease>;
struct ReleaseTexture {
    void operator()(Texture* texture) const { texture->methods->Release(texture); }
};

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
// The decoder's output allocator is captured in its native argument. Temporary
// buffers in the DTX/HDR helpers instead reload the canonical009b6a28 word.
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
    resources::SetResourceLoadingSource(services().dtx.textures.loading, path, line); // 0068e1c4,owner0092d174
}
dx9::Image32Header* __fastcall textureLoadColorImage(const char* name, NativeScoreAllocator* captured) {
    auto allocator = textureAllocator(captured);
    auto readers = services().imageCodecs.Readers();
    return dx9::LoadRendererImage(readers, name, allocator);
}
dx9::Image8Header* __fastcall textureLoadTgaGray(const char* name, NativeScoreAllocator* captured) {
    auto allocator = textureAllocator(captured);
    return dx9::LoadTgaGrayFile(services().imageCodecs.tga, name, allocator);
}
dx9::Image8Header* __fastcall textureLoadJpegGray(const char* name, NativeScoreAllocator* captured) {
    auto allocator = textureAllocator(captured);
    return dx9::LoadJpegGrayFile(services().imageCodecs.jpeg, name, allocator);
}
textures::DtxFileRuntime& textureFileRuntime() {
    auto& owner = services();
    auto& runtime = owner.dtx;
    runtime.textures.hdr.driver = reinterpret_cast<hdr::HdrDriver3d*>(owner.state.driver);
    runtime.textures.defaultQuality = owner.video.textureQualityLevel;
    runtime.textures.hdr.temporaryAllocator = textureTemporaryAllocator();
    return runtime;
}

GrayImage* textureLoadGrayImage(const char* name, NativeScoreAllocator* allocator) {
    const auto length = std::strlen(name);
    if (length > 4) {
        const auto* suffix = name + length - 4;
        if (!_stricmp(suffix, ".tga")) return textureLoadTgaGray(name, allocator);
        if (!_stricmp(suffix, ".jpg")) return textureLoadJpegGray(name, allocator);
    }
    const std::string base(name);
    if (auto* image = textureLoadTgaGray((base + ".tga").c_str(), allocator)) return image;
    return textureLoadJpegGray((base + ".jpg").c_str(), allocator);
}

// The area filter measures each source pixel in 256 units. Partial border
// pixels and full inner pixels contribute to the same integer sum.
struct Span {
    int begin, end;
    Span(int sample, int input, int output) {
        const auto step = std::int64_t(input) * 256;
        begin = static_cast<int>(step * sample / output);
        end = static_cast<int>(step * (sample + 1) / output);
    }
    int weight(int pixel) const { return std::min(end, (pixel + 1) * 256) - std::max(begin, pixel * 256); }
};
bool resizeGray(Image<GrayImage>& source, int width, int height) {
    const int w = source->width, h = source->height;
    if (w <= 0 || h <= 0 || width <= 0 || height <= 0 || width > INT16_MAX || height > INT16_MAX)
        return false;
    if (w == width && h == height) return true;
    auto* a = source.get_deleter().memory;
    Image<GrayImage> image(
        static_cast<GrayImage*>(a->methods->allocate(a, sizeof(GrayImage) + width * height)), {a});
    if (!image) return false;
    image->width = static_cast<std::int16_t>(width);
    image->height = static_cast<std::int16_t>(height);
    const auto* pixels = reinterpret_cast<const std::uint8_t*>(source.get() + 1);
    auto* out = reinterpret_cast<std::uint8_t*>(image.get() + 1);
    for (int y = 0; y < height; ++y) {
        const Span rows(y, h, height);
        for (int x = 0; x < width; ++x) {
            const Span columns(x, w, width);
            std::uint64_t total = 0;
            const auto area = std::int64_t(rows.end - rows.begin) * (columns.end - columns.begin);
            if (!area) return false;
            for (int j = rows.begin / 256; j * 256 < rows.end; ++j) {
                unsigned row = 0;
                for (int i = columns.begin / 256; i * 256 < columns.end; ++i)
                    row += pixels[j * w + i] * columns.weight(i);
                total += std::uint64_t(row) * rows.weight(j);
            }
            *out++ = static_cast<std::uint8_t>(total / area);
        }
    }
    source = std::move(image);
    return true;
}

struct ShortRead {};
struct RadianceFile : hdr::HdrInput {
    foundation::FileHandle* file;
    static void __fastcall read(hdr::HdrInput* input, void*, void* dst, std::uint32_t count) {
        auto* file = static_cast<RadianceFile*>(input)->file;
        if (foundation::ReadFile(*file, dst, count) != static_cast<int>(count)) throw ShortRead{};
    }
    explicit RadianceFile(foundation::FileHandle* f) : file(f) {
        static const hdr::HdrInputMethods ops{nullptr,
                                              reinterpret_cast<decltype(hdr::HdrInputMethods::Read)>(&read)};
        methods = &ops;
    }
    ~RadianceFile() { services().foundation.Files().Close(file); }
};

// The file variant reads the header through VFS line operations. Pixel
// decoding is the same RGBE scanline format as in the packed stream reader.
hdr::HdrImageHeader* loadRadiance(const char* path, float (&exposureGamma)[2]) {
    auto* file = services().foundation.Files().Open(path, 1);
    if (!file) return nullptr;
    RadianceFile input(file);
    char line[129]{};
    bool format = false;
    float gamma = 1, exposure = 1, parsed = 0;
    for (;;) {
        if (!foundation::ReadFileLine(line, 128, *file)) return nullptr;
        if (!line[0] || line[0] == '\n') break;
        if (!std::strcmp(line, "FORMAT=32-bit_rle_rgbe\n"))
            format = true;
        else if (std::sscanf(line, "GAMMA=%g", &parsed) == 1)
            gamma = parsed;
        else if (std::sscanf(line, "EXPOSURE=%g", &parsed) == 1)
            exposure = parsed;
    }
    int h = 0, w = 0;
    if (!format || !foundation::ReadFileLine(line, 128, *file) ||
        std::sscanf(line, "-Y %d +X %d", &h, &w) != 2 || h <= 0 || w <= 0 || h > INT16_MAX || w > INT16_MAX ||
        std::int64_t(w) * h > (INT32_MAX - 4) / 12)
        return nullptr;
    auto* a = defaultAllocator;
    using Header = hdr::HdrImageHeader;
    Image<Header> image(static_cast<Header*>(a->methods->allocate(a, sizeof(Header) + w * h * 12)), {a});
    if (!image) return nullptr;
    image->width = static_cast<std::int16_t>(w);
    image->height = static_cast<std::int16_t>(h);
    try {
        if (hdr::ReadRadiancePixels(input, reinterpret_cast<float*>(image.get() + 1), w, h,
                                    textureTemporaryAllocator()) < 0)
            return nullptr;
    } catch (const ShortRead&) {
        return nullptr;
    }
    exposureGamma[0] = exposure;
    exposureGamma[1] = gamma;
    return image.release();
}

template <bool inverse>
Texture* __fastcall loadHalf(Factory*, void*, const char* name, std::uint8_t required) {
    auto* memory = defaultAllocator;
    Image<ColorImage> image(textureLoadColorImage(name, memory), {memory});
    if (!image) {
        if (required) fatal(materialFile, inverse ? 0xef : 0xdf, "Error loading texture \"%s\"", name);
        return nullptr;
    }
    auto* pixels = reinterpret_cast<std::uint32_t*>(image.get() + 1);
    if (image->width <= 0 || image->height <= 0) return nullptr;
    for (int i = 0; i < image->width * image->height; ++i) {
        const auto value = inverse ? ~pixels[i] : pixels[i];
        pixels[i] = (value >> 1) & 0x7f7f7f7fu;
    }
    auto* result = dx9::Methods(*driver()).CreateTextureImage(driver(), image.get(), 0, 0, 0, 0);
    if (!result && required)
        fatal(materialFile, inverse ? 0xf8 : 0xe4, "Error creating texture \"%s\":\n%s", name, driverError());
    return result;
}

void makeGradients(const GrayImage& image, std::uint8_t* output, float scale) {
    const auto* pixels = reinterpret_cast<const std::uint8_t*>(&image + 1);
    const int w = image.width, h = image.height;
    for (int y = 0; y < h; ++y) {
        const auto* row = pixels + y * w;
        const auto* above = pixels + (y ? y - 1 : h - 1) * w;
        for (int x = 0; x < w; ++x) {
            const int dx = row[x] - row[x ? x - 1 : w - 1];
            const int dy = row[x] - above[x];
            *output++ = static_cast<std::uint8_t>(std::lrintf(dx * scale));
            *output++ = static_cast<std::uint8_t>(std::lrintf(dy * scale));
        }
    }
}

Texture* __fastcall textureLoadBump(Factory* factory, void*, const char* name, std::uint8_t required) {
    auto* a = defaultAllocator;
    Image<GrayImage> image(textureLoadGrayImage(name, a), {a});
    if (!image) {
        if (required) fatal(materialFile, 0xad, "Can't load texture %s", name);
        return nullptr;
    }
    std::unique_ptr<Texture, ReleaseTexture> texture(
        dx9::Methods(*driver()).CreateTextureImage(driver(), nullptr, image->width, image->height, 0x423, 0));
    if (!texture) {
        if (required) fatal(materialFile, 0xb2, "Driver3d error:\n%s", driverError());
        return nullptr;
    }
    auto* t = texture.get();
    const auto* methods = static_cast<const dx9::CompleteTexture2DMethods*>(t->methods);
    methods->SetFilter(t, 2);
    methods->SetMipFilter(t, 3);
    dx9::TextureLevelInfo info{};
    if (!methods->GetLevelInfo(t, &info, 0)) {
        fatal(materialFile, 0xb8, "Driver3d error:\n%s", driverError());
        return nullptr;
    }
    const auto fail = [required](int line, const char* expression) -> Texture* {
        if (required)
            fatal(materialFile, line, "verify failed in %s:%i,%s() :\n\"%s\"\n", materialFile, line,
                  "LoadWrappedBumpTexCB::load_texture", expression);
        return nullptr;
    };
    if (!resizeGray(image, info.width, info.height)) return fail(0xbb, "0");
    const bool paired = static_cast<NativeLegacyBumpTextureFactory*>(factory)->pairedGradient != 0;
    Image<std::uint8_t> pairs(
        static_cast<std::uint8_t*>(a->methods->allocate(a, 2 * info.width * info.height)), {a});
    if (!pairs) return fail(paired ? 0xc1 : 0xcf, "bm");
    const auto levels = paired ? methods->MipCount(t) : 1u;
    float strength = 1;
    for (unsigned level = 0; level < levels; ++level) {
        makeGradients(*image, pairs.get(), strength * 0.5f);
        methods->UploadPair(t, pairs.get(), image->width * 2, level, paired ? 0 : 1);
        if (level + 1 < levels) {
            if (!resizeGray(image, std::max(1, image->width / 2), std::max(1, image->height / 2)))
                return fail(0xca, "resize_teximg8(im,w,h,tmpmem,tmpmem)");
            strength *= 0.85f;
        }
    }
    return texture.release();
}

int scaledSize(int value, int shift) {
    return std::max(1, value >> std::clamp(shift, 0, 30));
}

Texture* loadColor(NativeLegacyDdsTextureFactory& options, const char* name, const char* mask,
                   bool required) {
    if (!driver()) {
        if (required)
            fatal(animationFile, mask ? 0x142 : 0x1a3, "create_tex(\"%s\"): Driver3d not initialized", name);
        return nullptr;
    }
    textureLoadingSource(animationFile, mask ? 0x146 : 0x1a7);
    auto* a = defaultAllocator;
    Image<ColorImage> image(textureLoadColorImage(name, a), {a});
    if (!image || image->width <= 0 || image->height <= 0) {
        if (required) fatal(animationFile, mask ? 0x14a : 0x1aa, "Error loading texture \"%s\"", name);
        return nullptr;
    }
    const int levelX = std::max(0, static_cast<int>(options.field04));
    const int levelY = std::max(0, static_cast<int>(options.field08));
    const int width = scaledSize(image->width, levelX);
    const int height = scaledSize(image->height, levelY);
    auto flags = options.flags;
    if (mask) {
        flags |= 0xc0;
        Image<GrayImage> alpha(textureLoadGrayImage(mask, a), {a});
        if (alpha) {
            if (alpha->width != image->width || alpha->height != image->height) {
                fatal(animationFile, 0x15a,
                      "Jpeg and alpha mask sizes do not match: %s size = %d x %d, %s size = %d x %d", name,
                      image->width, image->height, mask, alpha->width, alpha->height);
                return nullptr;
            }
            auto* colors = reinterpret_cast<std::uint8_t*>(image.get() + 1);
            const auto* samples = reinterpret_cast<const std::uint8_t*>(alpha.get() + 1);
            for (int i = 0; i < image->width * image->height; ++i)
                colors[i * 4 + 3] = samples[i];
        }
    } else {
        options.field04 = levelX;
        options.field08 = levelY;
    }
    auto* texture = dx9::Methods(*driver()).CreateTextureImage(driver(), image.get(), width, height, flags,
                                                               options.field10);
    if (!texture && required)
        fatal(animationFile, mask ? 0x168 : 0x1b5, "Error creating texture \"%s\":\n%s", name, driverError());
    return texture;
}

Texture* __fastcall textureLoadDds(Factory* factory, void*, const char* path, std::uint8_t required) {
    auto& options = *static_cast<NativeLegacyDdsTextureFactory*>(factory);
    auto backend = textureStringBackend(lrc_score_host::stringAllocator);
    auto& files = services().foundation.Files();
    const auto filename = textures::ResolveDtxFilename(path ? path : "", files, backend);
    const auto* name = filename.c_str();
    const auto* ext = GameFileExtension(name);
    textures::DtxLoadResult result{};
    const auto dds = [&](const std::string& file, int levels) {
        const auto quality = static_cast<int>(options.field04 + options.field08) / 2;
        textures::LoadDdsFile(result, textureFileRuntime(), file.c_str(), options.flags, levels, quality,
                              required);
        return result.texture;
    };
    const auto dtx = [&](const char* file) {
        textures::LoadDtxFile(result, textureFileRuntime(), file, options.flags, options.field10, required);
        return result.texture;
    };
    if (!ext) {
        const auto direct = filename + ".dds";
        if (files.Exists(direct.c_str(), 0)) return dds(direct, options.field10);
        const auto packed = filename + ".dtx";
        if (files.Exists(packed.c_str(), 0)) return dtx(packed.c_str());
    } else {
        textureLoadingSource(animationFile, 0x17a);
        if (!_stricmp(ext, ".dds") || !_stricmp(ext, ".dtx")) return dtx(name);
        textureLoadingSource(animationFile, 0x17f);
        const auto prefix = filename.substr(0, ext - name);
        if (!_stricmp(ext, ".dds<mip0>")) return dds(prefix + ".dds", 1);
        if (!std::strncmp(ext, ".jpg<alpha=", 11)) {
            const auto slash = prefix.find_last_of("/\\:");
            auto mask = prefix.substr(0, slash == std::string::npos ? 0 : slash) + "/";
            const auto length = std::strlen(ext);
            if (length > 12) mask.append(ext + 11, length - 12);
            return loadColor(options, prefix.c_str(), mask.c_str(), required != 0);
        }
        if (!_stricmp(ext, ".hdr")) {
            float parameters[2]{1, 1};
            auto* image = loadRadiance(name, parameters);
            if (!image) {
                if (required) fatal(animationFile, 0xdc, "Can't load hdr image \"%s\"", name);
                return nullptr;
            }
            return hdr::CreateHdrTexture(textureFileRuntime().textures.hdr, image, parameters, name,
                                         options.flags, required != 0, hdr::HdrEncoding::Rgbe, 1, 1, 1);
        }
        const auto direct = prefix + ".dds";
        textureLoadingSource(animationFile, 0x194);
        if (files.Exists(direct.c_str(), 0)) return dds(direct, options.field10);
    }
    return loadColor(options, name, nullptr, required != 0);
}

const NativeLegacyTextureFactoryMethods textureHalfMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&loadHalf<false>)};
const NativeLegacyTextureFactoryMethods textureInverseHalfMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&loadHalf<true>)};
const NativeLegacyTextureFactoryMethods textureBumpMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&textureLoadBump)};
const NativeLegacyTextureFactoryMethods textureDdsMethods{
    reinterpret_cast<decltype(NativeLegacyTextureFactoryMethods::load)>(&textureLoadDds)};
} // namespace

namespace lrc::game {
const NativeLegacyTextureFactoryMethods& LegacyDdsTextureFactoryMethods() noexcept {
    return textureDdsMethods;
}
std::int32_t __fastcall AppendLegacyTextureBytes(NativeScoreString* text, void*, const char* bytes,
                                                 int count) {
    if (!text->count) {
        if (text->capacity < 1) {
            auto* a = text->allocator;
            auto* p = static_cast<char*>(a->methods->reallocate(a, text->characters, 1));
            if (!p) return -1;
            text->characters = p;
            text->capacity = a->methods->blockSize(a, p);
        }
        text->characters[0] = 0;
        text->count = 1;
    }
    if (count <= 0) return text->count - 1;
    if (count > INT32_MAX - text->count) return -1;
    const auto at =
        lrc_score_host::insertArray(reinterpret_cast<void**>(&text->characters), &text->capacity,
                                    &text->count, text->allocator, text->count - 1, count, 1, bytes, 8);
    if (!bytes && at >= 0) std::memset(text->characters + at, ' ', count);
    return at;
}
NativeLegacyTextureFactory* LegacyMaterialTextureFactory(std::int32_t kind) {
    auto& state = services().state;
    NativeLegacyTextureFactory** owner;
    std::uint32_t bytes;
    const NativeLegacyTextureFactoryMethods* methods;
    switch (kind) {
    case 0:
        owner = &state.factory0;
        bytes = 0x14;
        methods = &textureDdsMethods;
        break;
    case 1:
        owner = &state.factory1;
        bytes = 0x0c;
        methods = &textureHalfMethods;
        break;
    case 2:
        owner = &state.factory2;
        bytes = 0x0c;
        methods = &textureInverseHalfMethods;
        break;
    case 3:
        owner = &state.factory3;
        bytes = 0x10;
        methods = &textureBumpMethods;
        break;
    default:
        return nullptr;
    }
    if (*owner) return *owner;
    auto* allocator = lrc_score_host::manager2Allocator; // Direct009b6a2c,not initialization getter.
    auto* self = static_cast<NativeLegacyTextureFactory*>(allocator->methods->allocate(allocator, bytes));
    if (self) {
        self->field04 = self->field08 = 0;
        self->methods = methods;
        if (kind == 0) {
            auto* dds = static_cast<NativeLegacyDdsTextureFactory*>(self);
            dds->flags = 0xc0;
            dds->field10 = 0;
        } else if (kind == 3) {
            static_cast<NativeLegacyBumpTextureFactory*>(self)->pairedGradient = 1;
        }
    }
    *owner = self;
    return self;
}
} // namespace lrc::game
