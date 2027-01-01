#include "GameGarageVisualServices.h"
#include "GameGarageRasterizer.h"
#include "GamePlayerActors.h"
#include "ScoreNativeString.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameActorEngine.h"
#include "Shaders/MaterialElement.h"
#include "include/native_dxt_encoder.h"
#include "recovery/managed_textures.h"
#include <algorithm>
#include "integration/LrcLog.h"
#include <cstring>
#include <intrin.h>
#include <stdexcept>

namespace lrc::game {
namespace {

GameGarageVisualServices* activeVisuals = nullptr;
constexpr const char* vinylPartNames[5] = {"left", "right", "top", "front", "back"};
constexpr const char* paintedPartNames[5] = {"Body", "Bumper", "Spoiler", "Roof", "Interior"};
constexpr const char* paintShaderNames[3] = {"min_reflect", "max_reflect", "specular_color"};

const char* text(const NativeScoreString& value) noexcept {
    return value.characters && value.count > 0 ? value.characters : "";
}
template<class T> void releaseArray(ScoreNativeTable<T>& table) {
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
struct CollectedNames {
    ScoreNativeTable<NativeScoreString> value;
    CollectedNames() { value.initialize(lrc_score_host::defaultAllocator); }
    ~CollectedNames() {
        // The native caller destroys these strings in forward table order.
        for (std::int32_t index = 0; index < value.count; ++index) {
            auto& name = value.entries[index];
            if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
        }
        releaseArray(value);
    }
};
struct CopiedName {
    NativeScoreString value;
    explicit CopiedName(const NativeScoreString& source)
        : value{0, 0, nullptr, source.allocator} {
        // 004f9254 and0049a82e use count as allocation size, capture the
        // source's allocator, and keep an empty local on allocation failure.
        auto* allocator = value.allocator;
        char* copy = nullptr;
        std::int32_t capacity = 0;
        if (source.count) {
            copy = static_cast<char*>(allocator->methods->allocate(allocator, source.count));
            capacity = allocator->methods->blockSize(allocator, copy);
            if (!copy) return;
        }
        value = {capacity, source.count, copy, allocator};
        if (source.count) std::memcpy(copy, source.characters, source.count);
    }
    ~CopiedName() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
};
struct CapturedString {
    NativeScoreString value;
    CapturedString() : value{0, 0, nullptr, lrc_score_host::stringAllocator} {}
    explicit CapturedString(const char* source) : CapturedString() {
        lrc_score_host::assignString(&value, source);
    }
    CapturedString(const NativeScoreString& first, const NativeScoreString& suffix)
        : value{0, 0, nullptr, first.allocator} {
        // 00795cc4 captures the first String's allocator and copies its count,
        // including bytes after an earlier inserted NUL.
        if (first.count) {
            auto* copy = static_cast<char*>(value.allocator->methods->allocate(value.allocator, first.count));
            const auto bytes = value.allocator->methods->blockSize(value.allocator, copy);
            value.characters = copy;
            if (copy) {
                value.capacity = bytes;
                value.count = first.count;
                std::memcpy(copy, first.characters, first.count);
            }
        }
        if (!value.count) {
            if (value.capacity < 1) {
                auto* copy = static_cast<char*>(value.allocator->methods->reallocate(value.allocator, value.characters, 1));
                const auto bytes = value.allocator->methods->blockSize(value.allocator, copy);
                if (!copy) return;
                value.characters = copy;
                value.capacity = bytes;
            }
            value.count = 1;
            value.characters[0] = 0;
        }
        const auto added = suffix.count < 1 ? 0 : suffix.count - 1;
        lrc_score_host::insertArray(reinterpret_cast<void**>(&value.characters), &value.capacity,
            &value.count, value.allocator, value.count - 1, added, 1, suffix.characters, 8);
    }
    ~CapturedString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    CapturedString(const CapturedString&) = delete;
    CapturedString& operator=(const CapturedString&) = delete;
};
void lowerCaseCount(NativeScoreString& value) {
    // 00795e14 uses count-1, not strlen. Enumerate writes a NUL over the
    // extension first and deliberately retains the original String count.
    auto* cursor = value.characters && value.count > 0 ? value.characters : const_cast<char*>("");
    for (std::int32_t remaining = value.count < 1 ? 0 : value.count - 1; remaining > 0; --remaining, ++cursor)
        if (*cursor >= 'A' && *cursor <= 'Z') *cursor = static_cast<char>(*cursor + 0x20);
}
// The vinyl registry uses direct +20 reallocation. Its native body reloads
// count after both allocator callbacks before writing the new four-byte word.
template<class T> void appendVinylWord(ScoreNativeTable<T>& table, T value) {
    static_assert(sizeof(T) == 4);
    const auto oldCount = table.count;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(oldCount) + 1u);
    if (table.capacity < required) {
        const auto rounded = static_cast<std::int32_t>(static_cast<std::uint32_t>(oldCount) + 8u) / 8 * 8;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<T*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(rounded) * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 4, &value, 8);
            return;
        }
        table.capacity = bytes >> 2;
        table.entries = replacement;
        replacement[table.count] = value;
    } else table.entries[oldCount] = value;
    table.count = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
}
struct SceneReference {
    GameGarageVisualServices& owner;
    NativeGarageSceneResource* value;
    SceneReference(GameGarageVisualServices& service, NativeGarageSceneResource* object)
        : owner(service), value(object) { if (value) owner.AddReference(*value); }
    ~SceneReference() noexcept(false) { if (value) owner.ReleaseReference(*value); }
};

struct PaintMaskReader;
struct PaintMaskMethods {
    void (__thiscall* destroy)(PaintMaskReader*, std::uint32_t);
    void (__thiscall* read)(PaintMaskReader*, void*, std::int32_t);
    std::int32_t (__thiscall* tryRead)(PaintMaskReader*, void*, std::int32_t);
    std::int32_t (__thiscall* tell)(PaintMaskReader*);
    void (__thiscall* seekTo)(PaintMaskReader*, std::int32_t);
    void (__thiscall* seekRelative)(PaintMaskReader*, std::int32_t);
};
// Actual0x2c private reader allocation, with borrowed mask bytes. The stream
// operations below compose the already recovered Engine MemoryInput methods;
// this is not an overlay on that semantic host class.
struct PaintMaskReader {
    const PaintMaskMethods* methods;
    ScoreNativeTable<std::uint32_t> blocks;
    const std::uint8_t* data;
    std::int32_t length, position;
    std::int32_t consumed;
    std::uint16_t run;
    std::uint16_t unknown26;
    std::uint32_t field28;
};
static_assert(sizeof(PaintMaskReader) == 0x2c);
static_assert(offsetof(PaintMaskReader, data) == 0x14);
static_assert(offsetof(PaintMaskReader, consumed) == 0x20);
static_assert(offsetof(PaintMaskReader, run) == 0x24);

foundation::MemoryInput maskInput(PaintMaskReader& reader) {
    foundation::MemoryInput input(reader.data, reader.length);
    input.SeekTo(reader.position);
    return input;
}
void __fastcall destroyMask(PaintMaskReader* reader, void*, std::uint32_t flags) {
    reader->data = nullptr; // 0041e7f5 prevents the base from freeing borrowed bytes.
    releaseArray(reader->blocks);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(reader);
}
void __fastcall readMask(PaintMaskReader* reader, void*, void* output, std::int32_t bytes) {
    auto input = maskInput(*reader);
    input.Read(output, bytes);
    reader->position = input.Tell();
}
std::int32_t __fastcall tryReadMask(PaintMaskReader* reader, void*, void* output, std::int32_t bytes) {
    auto input = maskInput(*reader);
    const auto copied = input.TryRead(output, bytes);
    reader->position = input.Tell();
    return copied;
}
std::int32_t __fastcall tellMask(PaintMaskReader* reader, void*) {
    return maskInput(*reader).Tell();
}
void __fastcall seekMask(PaintMaskReader* reader, void*, std::int32_t position) {
    auto input = maskInput(*reader);
    input.SeekTo(position);
    reader->position = input.Tell();
}
void __fastcall seekRelativeMask(PaintMaskReader* reader, void*, std::int32_t delta) {
    auto input = maskInput(*reader);
    input.SeekRelative(delta);
    reader->position = input.Tell();
}
const PaintMaskMethods maskMethods {
    reinterpret_cast<decltype(PaintMaskMethods::destroy)>(&destroyMask),
    reinterpret_cast<decltype(PaintMaskMethods::read)>(&readMask),
    reinterpret_cast<decltype(PaintMaskMethods::tryRead)>(&tryReadMask),
    reinterpret_cast<decltype(PaintMaskMethods::tell)>(&tellMask),
    reinterpret_cast<decltype(PaintMaskMethods::seekTo)>(&seekMask),
    reinterpret_cast<decltype(PaintMaskMethods::seekRelative)>(&seekRelativeMask),
};
PaintMaskReader* createMask(const NativeGaragePaintPart& part) {
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* reader = static_cast<PaintMaskReader*>(allocator->methods->allocate(allocator, 0x2c));
    if (!reader) return nullptr;
    reader->methods = &maskMethods;
    reader->blocks.initialize(lrc_score_host::defaultAllocator);
    reader->data = part.mask;
    reader->length = part.maskBytes;
    reader->position = 0;
    reader->methods->seekTo(reader, 0);
    // 0041fd90 writes only low16 of this field; unknown26 remains untouched.
    reader->run = 3;
    reader->consumed = 0;
    reader->field28 = 0;
    return reader;
}
struct ScopedMask {
    PaintMaskReader* value;
    ~ScopedMask() { if (value) value->methods->destroy(value, 1); }
};

std::uint8_t tinted(std::uint8_t original, std::uint32_t tint, std::uint32_t opacity) {
    const auto sum = original + tint * opacity / 255u;
    return static_cast<std::uint8_t>(sum < 256u ? sum : 255u);
}
NativeGarageImage16* createImage(std::int32_t width, std::int32_t height) {
    auto* allocator = lrc_score_host::defaultAllocator;
    const auto bytes = static_cast<std::uint32_t>(width) * static_cast<std::uint32_t>(height) * 4u + 8u;
    auto* image = static_cast<NativeGarageImage16*>(allocator->methods->allocate(allocator, bytes));
    // 0041f314 does not test the allocation result.
    image->width = static_cast<std::int16_t>(width);
    image->height = static_cast<std::int16_t>(height);
    return image;
}
std::uint32_t* imagePixels(NativeGarageImage16* image) {
    return reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(image) + 4);
}
const std::uint32_t* imagePixels(const NativeGarageImage16* image) {
    return reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(image) + 4);
}
void downsample(const NativeGarageImage16& source, NativeGarageImage16& output) {
    // 0041f340 truncates each individual channel before adding the four
    // quarter contributions; sum/4 has different low-bit results.
    const volatile auto begin = __rdtsc();
    std::int32_t x = 0, y = 0;
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(source.width)
        * static_cast<std::uint32_t>(source.height)) / 4;
    for (std::int32_t at = 0; at < count; ++at) {
        const auto* pixels = imagePixels(&source);
        const std::uint32_t samples[4] = {
            pixels[source.width * y * 2 + x * 2],
            pixels[source.width * y * 2 + x * 2 + 1],
            pixels[source.width * (y * 2 + 1) + x * 2],
            pixels[source.width * (y * 2 + 1) + x * 2 + 1],
        };
        std::uint32_t packed = 0;
        for (std::uint32_t shift = 0; shift < 32; shift += 8) {
            std::uint32_t channel = 0;
            for (auto sample : samples) channel += ((sample >> shift) & 255u) >> 2;
            packed |= channel << shift;
        }
        imagePixels(&output)[at] = packed;
        if (++x >= source.width / 2) { x = 0; ++y; }
    }
    output.width = source.width / 2;
    output.height = source.height / 2;
    const volatile auto end = __rdtsc();
    (void)begin; (void)end;
}

void readVinylDefinition(NativeGarageVinylDefinition& value, const foundation::DataBlock& block) {
    const auto position = block.GetPoint3("position", {value.position.x, value.position.y, value.position.z});
    value.position = {position.x, position.y, position.z};
    const auto normal = block.GetPoint3("normal", {value.normal.x, value.normal.y, value.normal.z});
    value.normal = {normal.x, normal.y, normal.z};
    const auto size = block.GetPoint2("size", {value.size[0], value.size[1]});
    value.size[0] = size.x; value.size[1] = size.y;
    value.angle = block.GetReal("angle", value.angle);
    value.usePaintColor = block.GetBool("paint", value.usePaintColor);
}
void initializeVinylDefinition(NativeGarageVinylDefinition& value) {
    value.position = {0.0f, 0.0f, 0.0f};
    value.normal = {0.0f, 0.0f, 0.0f};
    value.size[0] = value.size[1] = 1.0f;
    value.angle = 0.0f;
    value.usePaintColor = 0;
}
void destroyVinylRecord(NativeGarageVinylRecord* value, std::uint32_t flags,
    resources::ManagedTextureManager& textures) {
    // 004397b0 releases exactly variant0, then marks the ID unregistered in
    // this owner. The String and allocation are destroyed afterwards.
    if (value->textureId != -1) {
        resources::ReleaseManagedTexture(textures, value->textureId, 0);
        value->textureId = -1;
    }
    if (value->name.characters)
        value->name.allocator->methods->release(value->name.allocator, value->name.characters);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}

} // namespace

GameGarageVisualServices::GameGarageVisualServices(NativeGarageVisualState globals,
    GameFoundationBridge& foundation, dagor_native::shaders::ShaderNameRegistry& shaders,
    dagor_native::textures::DxtEncoderRuntime& encoder, resources::ManagedTextureManager& textures) noexcept
    : state(globals), foundation_(foundation), shaderNames_(shaders), encoder_(encoder), textures_(textures) {}
GameGarageVisualServices::~GameGarageVisualServices() { Deactivate(); }
void GameGarageVisualServices::Activate() {
    if (activeVisuals && activeVisuals != this) throw std::logic_error("another garage visual owner is active");
    BindGarageRasterizerState(state.decalMaskInitialized, state.decalMask);
    activeVisuals = this;
}
void GameGarageVisualServices::Deactivate() noexcept { if (activeVisuals == this) activeVisuals = nullptr; }
GameGarageVisualServices& GameGarageVisualServices::Required() {
    if (!activeVisuals) {
        LrcLog("[WARN] GameGarageVisualServices::Required() activeVisuals is null - initializing default!\n");
        static NativeGaragePalette* s_palette = nullptr;
        static NativeGarageVinylRegistry* s_vinyls = nullptr;
        static NativeGarageModeOwner* s_mode = nullptr;
        static std::uint8_t s_lowQuality = 0;
        static const char* s_vinylDir = "resources/cars/vinyls";
        static const char* s_vinylCfg = "resources/cars/vinyls/vinyls.blk";
        static std::uint32_t s_maskInit = 0;
        static NativeGarageBitMask s_mask{};

        NativeGarageVisualState vState{
            s_palette, s_vinyls, s_mode, s_lowQuality,
            s_vinylDir, s_vinylCfg, s_maskInit, s_mask
        };
        static dagor_native::shaders::ShaderNameRegistry s_shaderNames{};
        static dagor_native::textures::DxtEncoderRuntime s_encoder{};
        struct DummyTextureServices : public resources::ManagedTextureServices {
            resources::ManagedTextureFactory* DefaultFactory() override { return nullptr; }
            resources::ManagedTextureFactory* EmbmFactory() override { return nullptr; }
            const char* TextureName(std::uint32_t) override { return ""; }
        };
        static DummyTextureServices s_dummyTexServices;
        static resources::ManagedTextureManager s_dummyTexMgr(s_dummyTexServices);

        static GameGarageVisualServices s_defaultVisuals(
            vState,
            GameFoundationBridge::Required(),
            s_shaderNames,
            s_encoder,
            s_dummyTexMgr
        );
        s_defaultVisuals.Activate();
    }
    return *activeVisuals;
}

void ClearGarageMaterialOverrides(NativeScoreVehicle* vehicle) {
    auto* visual = reinterpret_cast<NativeGarageVehicleVisual*>(vehicle);
    auto* controller = visual->setup->resource->controller;
    controller->methods->clearOverrides(controller);
}
void GameGarageVisualServices::AddReference(NativeGarageSceneResource& object) {
    if (object.referenceTracing & 1u) object.methods->className(&object);
    object.references = static_cast<std::int32_t>(static_cast<std::uint32_t>(object.references) + 1u);
}
void GameGarageVisualServices::ReleaseReference(NativeGarageSceneResource& object) {
    if (object.references == 0) {
        const auto* name = object.methods->className(&object);
        foundation_.Diagnostics().SetContext("../..\\prog/engine/core\\dobject.cpp", 0x6b);
        foundation_.Diagnostics().FatalWithShutdown("ref_count already 0 %s %X", name, &object);
    }
    if (object.referenceTracing & 1u) object.methods->className(&object);
    object.references = static_cast<std::int32_t>(static_cast<std::uint32_t>(object.references) - 1u);
    if (object.references <= 0) {
        if (object.referenceTracing & 1u) object.methods->className(&object);
        object.methods->destroy(&object, 1);
    }
}
NativeGarageSceneNode* GameGarageVisualServices::FindNode(NativeGarageSceneResource& resource, std::int32_t id) {
    if (id < 0) return nullptr;
    for (std::int32_t lod = 0; lod < resource.lods.count; ++lod) {
        auto& nodes = resource.lods.entries[lod].nodes;
        for (std::int32_t node = 0; node < nodes.count; ++node)
            if (nodes.entries[node].nameId == id) return nodes.entries[node].node;
    }
    return nullptr;
}
NativeGarageSceneResource* GameGarageVisualServices::SelectLod(NativeGarageVisualResource& resource, float distance) {
    for (std::int32_t index = 0; index < resource.lodCount; ++index)
        if (distance <= resource.lods[index].maximumDistance) return resource.lods[index].resource;
    return nullptr;
}
void GameGarageVisualServices::CollectNodes(NativeGarageSceneResource& resource,
    ScoreNativeTable<NativeGarageSceneNode*>& output, ScoreNativeTable<std::int32_t>& indices, bool filtered) {
    for (std::int32_t lod = 0; lod < resource.lods.count; ++lod) {
        for (std::int32_t node = 0; node < resource.lods.entries[lod].nodes.count; ++node) {
            const auto& entry = resource.lods.entries[lod].nodes.entries[node];
            if (filtered && entry.excluded) continue;
            if (!entry.node) continue;
            output.append(entry.node);
            // Reload after the first allocator call, as in0068b010.
            indices.append(resource.lods.entries[lod].transformIndex);
        }
    }
}

void GameGarageVisualServices::Tint(NativeGaragePaintableTexture& texture,
    const NativeScoreString& name, std::uint32_t color) {
    ScopedMask reader{nullptr};
    for (std::int32_t index = 0; index < texture.partCount; ++index) {
        auto* part = texture.parts[index];
        if (std::strcmp(text(name), text(part->name)) != 0 || !part->mask) continue;
        if (texture.working->width != part->width || texture.working->height != part->height) return;
        reader.value = createMask(*part);
        break;
    }
    if (!reader.value) return;
    auto* mask = reader.value;
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(texture.working->width)
        * static_cast<std::uint32_t>(texture.working->height));
    auto* destination = reinterpret_cast<std::uint8_t*>(imagePixels(texture.working));
    const auto* original = reinterpret_cast<const std::uint8_t*>(imagePixels(texture.original));
    for (std::int32_t index = 0; index < count; ++index, destination += 4, original += 4) {
        if (texture.resetWorking) std::memcpy(destination, original, 4);
        auto kind = mask->run & 3u;
        if (kind == 3u || mask->consumed >= static_cast<std::int32_t>(mask->run >> 2)) {
            mask->methods->read(mask, &mask->run, 2);
            mask->consumed = 0;
            kind = mask->run & 3u;
        }
        std::uint8_t opacity;
        if (kind == 0) opacity = 0;
        else if (kind == 1) opacity = 255;
        else mask->methods->read(mask, &opacity, 1);
        mask->consumed = static_cast<std::int32_t>(static_cast<std::uint32_t>(mask->consumed) + 1u);
        if (opacity > 20) {
            destination[0] = tinted(original[0], color & 255u, opacity);
            destination[1] = tinted(original[1], (color >> 8) & 255u, opacity);
            destination[2] = tinted(original[2], (color >> 16) & 255u, opacity);
            destination[3] = original[3];
        }
    }
    // Native deletes the reader before changing this flag.
    reader.value->methods->destroy(reader.value, 1);
    reader.value = nullptr;
    texture.resetWorking = 0;
}
void GameGarageVisualServices::Upload(NativeGaragePaintableTexture& texture) {
    auto* image = texture.working;
    NativeGarageImage16* half = nullptr;
    if (image && state.lowTextureQuality) {
        half = createImage(image->width / 2, image->height / 2);
        downsample(*image, *half);
        image = half;
    }
    if (image) {
        if (!texture.compressed) texture.texture->methods->update(texture.texture, imagePixels(image), image->width * 4, 0, 1);
        else {
            std::uint32_t bytes;
            auto* dds = dagor_native::textures::CompressDxtDds(encoder_,
                dagor_native::textures::DxtCompression::Dxt3, imagePixels(image), image->width * 4,
                image->width, image->height, 0, &bytes, dagor_native::textures::DxtQuality::FarthestPair);
            texture.texture->methods->updateCompressed(texture.texture, dds, bytes, dds[7], 0);
            auto* allocator = lrc_score_host::defaultAllocator;
            allocator->methods->release(allocator, dds);
        }
    }
    if (half) {
        auto* allocator = lrc_score_host::defaultAllocator;
        allocator->methods->release(allocator, half);
    }
}
// 0041F99C receives the native paint texture in ECX, then name/color on the
// stack. Reuse the recovered mask reader rather than a semantic FileInput cast.
extern "C" void __fastcall lrcGarageTint(NativeGaragePaintableTexture* texture,
    void*, const NativeScoreString* name, std::uint32_t color) {
    GameGarageVisualServices::Required().Tint(*texture, *name, color);
}
void GameGarageVisualServices::SetNodeColor(NativeGarageVisualResource& resource, int nodeId,
                                           int parameter, const NativeGarageColor4& color) {
    for (int lod = 0; lod < resource.lodCount; ++lod) {
        SceneReference borrowed(*this, resource.lods[lod].resource);
        if (!borrowed.value) continue;
        auto* node = FindNode(*borrowed.value, nodeId);
        if (!node || !node->mesh) continue;
        auto& parts = node->mesh->opaque;
        for (int index = 0; index < parts.count; ++index) {
            if (auto* material = parts.entries[index].material)
                material->methods->setColor(material, parameter, &color);
        }
    }
}

bool GameGarageVisualServices::SetResourceColor(NativeGarageVisualResource& resource,
                                              const char* parameter, const NativeGarageColor4& color) {
    if (!resource.names) return false;
    const auto id = dagor_native::shaders::FindMaterialShaderName(shaderNames_, parameter);
    if (id < 0) return false;
    for (int node = 0; node < resource.names->count; ++node)
        SetNodeColor(resource, node, id, color);
    return true;
}

void GameGarageVisualServices::ApplyTrafficReflection(NativeGarageVisualResource& resource) {
    if (!resource.names) return;
    constexpr NativeGarageColor4 colors[] = {{.1f, .1f, .1f, 1}, {.5f, .5f, .5f, 1}};
    for (int parameter = 0; parameter < 2; ++parameter) {
        const auto id = dagor_native::shaders::FindMaterialShaderName(shaderNames_, paintShaderNames[parameter]);
        if (id == -1) break;
        for (int node = 0; node < resource.names->count; ++node)
            SetNodeColor(resource, node, id, colors[parameter]);
    }
}

void GameGarageVisualServices::PaintResource(NativeGarageVisualResource& resource,
    const NativeScoreString& part, const NativeGaragePaintPreset& preset) {
    if (!resource.controller) return;
    CollectedNames names;
    resource.controller->methods->collectPartNames(resource.controller, &part, &names.value);
    Tint(*resource.paint, part, preset.packedColor);
    Upload(*resource.paint);
    const NativeGarageColor4* values[3] = {&preset.minimumReflect, &preset.maximumReflect, &preset.specularColor};
    for (std::int32_t parameter = 0; parameter < 3; ++parameter) {
        const auto id = dagor_native::shaders::FindMaterialShaderName(shaderNames_, paintShaderNames[parameter]);
        if (id == -1) continue;
        for (std::int32_t name = 0; name < names.value.count; ++name) {
            CopiedName copy(names.value.entries[name]);
            const auto nodeId = FindNativeGameName(*resource.names, text(copy.value));
            if (nodeId < 0) continue;
            SetNodeColor(resource, nodeId, id, *values[parameter]);
        }
    }
}
void GameGarageVisualServices::ApplyPaint(NativeScoreCar& car,
    std::int32_t part, std::int32_t group, std::int32_t color) {
    auto* vehicle = car.equipment->resource.vehicle;
    if (!vehicle) vehicle = car.resource.vehicle ? car.resource.vehicle : car.equipment->resource.vehicle;
    const auto preset = state.palette->groups.entries[group]->colors->entries[color]; // copy13 words before callbacks
    ScoreLocalString partName;
    if (part >= 0 && part < 5) partName.assign(paintedPartNames[part]);
    auto* visual = reinterpret_cast<NativeGarageVehicleVisual*>(vehicle);
    PaintResource(*visual->setup->resource, partName.value, preset);
    PaintResource(*visual->additionalResource, partName.value, preset); // actual0049a748 tail
}

NativeGarageVinylRecord* GameGarageVisualServices::FindVinyl(NativeGarageVinylRegistry& registry,
    const NativeScoreString& name) {
    for (std::int32_t index = 0; index < registry.records.count; ++index)
        if (_stricmp(text(registry.records.entries[index]->name), text(name)) == 0)
            return registry.records.entries[index];
    return nullptr;
}
void GameGarageVisualServices::DestroyVinylRegistry(NativeGarageVinylRegistry& registry, std::uint32_t flags) {
    LrcLog("[VINYL_REGISTRY_RELEASE] registry=%p records=%d\n", &registry, registry.records.count);
    auto count = registry.records.count;
    auto* entries = registry.records.entries;
    for (std::int32_t index = 0; index < count; ++index)
        if (auto* record = entries[index]) {
            if (record->textureId != -1)
                LrcLog("[VINYL_REGISTRY_RELEASE] id=%d refs=%d name=%s\n", record->textureId,
                    textures_.ReferenceCount(record->textureId), text(record->name));
            destroyVinylRecord(record, 1, textures_);
            count = registry.records.count;
            entries = registry.records.entries;
        }
    if (entries) registry.records.allocator->methods->release(registry.records.allocator, entries);
    registry.records.entries = nullptr;
    registry.records.capacity = registry.records.count = 0;
    entries = nullptr;
    if (registry.colors.entries) {
        registry.colors.allocator->methods->release(registry.colors.allocator, registry.colors.entries);
        entries = registry.records.entries;
    }
    if (entries) registry.records.allocator->methods->release(registry.records.allocator, entries);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(&registry);
}
NativeGarageVinylRegistry* GameGarageVisualServices::VinylRegistry() {
    if (state.vinyls) return state.vinyls;
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* registry = static_cast<NativeGarageVinylRegistry*>(allocator->methods->allocate(allocator, 0x20));
    if (registry) {
        registry->records.initialize(lrc_score_host::scoreAllocator);
        registry->colors.initialize(lrc_score_host::scoreAllocator);
    }
    state.vinyls = registry;
    // The original calls Load even after a null allocation; no fabricated fallback.
    const auto loaded = LoadVinylRegistry(registry);
    auto* result = state.vinyls;
    if (!loaded && result) {
        DestroyVinylRegistry(*result, 1);
        result = nullptr;
    }
    state.vinyls = result;
    return result;
}
bool GameGarageVisualServices::LoadVinylRegistry(NativeGarageVinylRegistry* pointer) {
    foundation::DataBlock block;
    if (!LoadGameDataBlockFile(block, state.vinylConfiguration)) return false;
    auto& registry = *pointer;
    NativeGarageVinylDefinition defaults[5];
    for (auto& definition : defaults) initializeVinylDefinition(definition);
    if (auto* defaultBlock = block.GetBlockByName("Default"))
        for (std::int32_t part = 0; part < 5; ++part)
            if (auto* child = defaultBlock->GetBlockByName(vinylPartNames[part])) readVinylDefinition(defaults[part], *child);
    EnumerateVinyls(registry, defaults);
    for (std::int32_t index = 0; index < block.BlockCount(); ++index) {
        auto* vinyl = block.GetBlock(index);
        if (_stricmp(vinyl->BlockName(), "Vinyl") != 0) continue;
        NativeGarageVinylRecord* record;
        {
            CapturedString name(vinyl->GetStr("name", ""));
            record = FindVinyl(registry, name.value);
        }
        if (!record) continue;
        const auto icon = vinyl->GetPoint4("iconTexCoord", {record->iconTexCoord.x, record->iconTexCoord.y,
            record->iconTexCoord.z, record->iconTexCoord.w});
        record->iconTexCoord = {icon.x, icon.y, icon.z, icon.w};
        for (std::int32_t part = 0; part < 5; ++part)
            if (auto* child = vinyl->GetBlockByName(vinylPartNames[part])) readVinylDefinition(record->parts[part], *child);
    }
    if (auto* colors = block.GetBlockByName("Colors"))
        for (std::int32_t index = 0; index < colors->ParamCount(); ++index) {
            const auto color = colors->GetColor(index);
            std::uint32_t packed;
            std::memcpy(&packed, &color, 4);
            appendVinylWord(registry.colors, packed);
        }
    return true;
}

void GameGarageVisualServices::EnumerateVinyls(NativeGarageVinylRegistry& registry,
    const NativeGarageVinylDefinition (&defaults)[5]) {
    for (std::int32_t pass = 0; pass < 2; ++pass) {
        CapturedString directory(pass == 0 ? "black_n_white" : "colored");
        foundation::FileSearch search;
        bool found, searched = false;
        {
            CapturedString root(state.vinylDirectory);
            CapturedString slash("/");
            CapturedString rootSlash(root.value, slash.value);
            CapturedString directoryPath(rootSlash.value, directory.value);
            CapturedString patternSuffix("/*.tga");
            CapturedString pattern(directoryPath.value, patternSuffix.value);
            if (pattern.value.characters && pattern.value.count > 0) {
                found = foundation_.Files().FindFirst(text(pattern.value), 0x10, &search);
                searched = true;
            }
        }
        if (!searched) continue;
        while (found) {
            CapturedString name;
            {
                CapturedString slash("/");
                CapturedString prefix(directory.value, slash.value);
                // Native+f4, not FileSearch.pattern: the backend's returned
                // filename starts four bytes into backendData.
                CapturedString file(reinterpret_cast<const char*>(search.backendData.data() + 4));
                CapturedString combined(prefix.value, file.value);
                // The output is moved at the header level: ownership stays
                // with the captured String allocator.
                name.value = combined.value;
                combined.value.characters = nullptr;
            }
            {
                const auto length = name.value.count > 0 ? name.value.count - 1 : 0;
                name.value.characters[length - 4] = 0;
                lowerCaseCount(name.value);
                if (!FindVinyl(registry, name.value)) {
                    auto* allocator = lrc_score_host::temporaryAllocator;
                    auto* record = static_cast<NativeGarageVinylRecord*>(allocator->methods->allocate(allocator, 0xec));
                    if (record) {
                        record->name = {0, 0, nullptr, lrc_score_host::stringAllocator
                            ? lrc_score_host::stringAllocator : lrc_score_host::requiredStringAllocator()};
                        for (auto& definition : record->parts) initializeVinylDefinition(definition);
                        record->textureId = -1;
                        record->iconTexCoord = {0.0f, 0.0f, 1.0f, 1.0f};
                    }
                    appendVinylWord(registry.records, record);
                    // Original code dereferences the appended pointer even
                    // when allocation failed; there is no empty record substitute.
                    lrc_score_host::assignString(&record->name, text(name.value));
                    for (std::int32_t part = 0; part < 5; ++part) {
                        std::memcpy(&record->parts[part], &defaults[part], 0x28);
                        record->parts[part].usePaintColor = pass == 0;
                    }
                }
            }
            if (name.value.characters) name.value.allocator->methods->release(name.value.allocator, name.value.characters);
            name.value.characters = nullptr;
            found = foundation_.Files().FindNext(search);
        }
        foundation_.Files().FindClose(search);
    }
}

std::int32_t GameGarageVisualServices::VinylTexture(NativeGarageVinylRecord& record) {
    if (record.textureId != -1) return record.textureId;
    {
        CapturedString root(state.vinylDirectory);
        CapturedString slash("/");
        CapturedString rootSlash(root.value, slash.value);
        CapturedString path(rootSlash.value, record.name);
        CapturedString extension(".tga");
        CapturedString filename(path.value, extension.value);
        record.textureId = resources::RegisterManagedTextureName(textures_, text(filename.value));
    }
    resources::AcquireManagedTexture(textures_, record.textureId, 0);
    return record.textureId;
}
void GameGarageVisualServices::UnloadVinylTextures(NativeGarageVinylRegistry& registry) {
    auto count = registry.records.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* record = registry.records.entries[index];
        if (record->textureId != -1) {
            LrcLog("[VINYL_CATALOG_UNLOAD] id=%d refs=%d\n", record->textureId,
                textures_.ReferenceCount(record->textureId));
            resources::ReleaseManagedTexture(textures_, record->textureId, 0);
            record->textureId = -1;
            count = registry.records.count;
        }
    }
}

bool GameGarageVisualServices::ApplyVinyls(NativeGarageVinylHolder& holder) {
    if (!VinylRegistry()) return false;
    auto* vehicle = holder.car->equipment->resource.vehicle;
    if (!vehicle) vehicle = holder.car->resource.vehicle ? holder.car->resource.vehicle : holder.car->equipment->resource.vehicle;
    auto* visual = reinterpret_cast<NativeGarageVehicleVisual*>(vehicle);
    auto* setup = visual->setup;
    auto* scene = SelectLod(*setup->resource, 0.0f);
    auto* paint = setup->resource->paint;
    if (!paint) return false;
    if (state.mode->methods->mode(state.mode) != 1) Upload(*paint);
    for (std::int32_t part = 0; part < 5; ++part) {
        for (std::int32_t index = 0; index < holder.parts[part].count; ++index) {
            ScoreLocalString name;
            std::uint32_t color;
            // 0045f7b8 accepts index<count without a nonnegative guard. The
            // loop supplies nonnegative indices and reloads count each turn.
            if (index < holder.parts[part].count) {
                auto* vinyl = holder.parts[part].entries[index];
                name.assign(text(vinyl->name));
                color = vinyl->color;
            } else {
                name.assign("");
                color = 0;
            }
            auto* registry = VinylRegistry();
            auto* record = FindVinyl(*registry, name.value);
            if (!record) continue;
            if (!record->parts[part].usePaintColor) color = 0xffffffffu;
            const auto texture = VinylTexture(*record);
            ProjectVinyl(*vehicle, *setup, scene, *paint, record->parts[part], color, texture);
        }
    }
    if (state.mode->methods->mode(state.mode) == 1) Upload(*paint);
    return true;
}

void ResetGaragePaintableTexture(NativeGaragePaintableTexture* texture) {
    if (texture->original) {
        lrc_score_host::releaseAnyMemory(texture->original); //007a792c
        texture->original = nullptr;
    }
    if (texture->working) {
        lrc_score_host::releaseAnyMemory(texture->working);
        texture->working = nullptr;
    }
    auto& mask = texture->pixelMask;
    if (mask.words) mask.allocator->methods->release(mask.allocator, mask.words);
    const auto oldCount = texture->partCount;
    mask.words = nullptr;
    mask.bitCount = mask.wordCapacity = 0;
    if (oldCount > 0) {
        for (std::int32_t index = 0; index < texture->partCount; ++index) {
            auto* old = texture->parts[index];
            texture->parts[index] = nullptr;
            if (old) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(old));
        }
    }
    if (texture->partCapacity < 0) {
        auto* allocator = texture->partAllocator;
        auto* replacement = static_cast<NativeGaragePaintPart**>(
            allocator->methods->reallocate(allocator, texture->parts, 0));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        //0041eba4 retains the old table words when zero-sized reallocation fails.
        if (!replacement) return;
        texture->partCount = 0;
        texture->partCapacity = static_cast<std::int32_t>(bytes >> 2);
        texture->parts = replacement;
    } else {
        texture->partCount = 0;
    }
    if (oldCount < 0) {
        //The observed signed-count branch clears the region preceding entries;
        //preserve its 32-bit address/length arithmetic rather than normalizing it.
        const auto offset = static_cast<std::uint32_t>(oldCount) * 4u;
        const auto address = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(texture->parts)) + offset;
        std::memset(reinterpret_cast<void*>(address), 0, 0u - offset);
    }
}

} // namespace lrc::game
