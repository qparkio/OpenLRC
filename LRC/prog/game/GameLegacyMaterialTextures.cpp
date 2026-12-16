#include "GameLegacyMaterialTextures.h"
#include "GameTrackStorage.h"
#include "recovery/resource_paths.h"
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc;
using namespace lrc::game;
GameLegacyMaterialTextureServices* active;
constexpr const char* materialSource = "../..\\prog/engine/core\\mattex.cpp";
struct NativeTextureName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit NativeTextureName(const char* source) { if (source) assign(source); }
    ~NativeTextureName() { track_storage::Release(value); }
    const char* text() const { return track_storage::Text(value); }
    void assign(const char* source) {
        if (!source) source = "";
        const auto bytes = static_cast<std::int32_t>(std::strlen(source)) + 1;
        auto* storage = value.characters;
        if (bytes > value.capacity) {
            auto* allocator = value.allocator;
            storage = static_cast<char*>(allocator->methods->reallocate(allocator, storage, bytes));
            const auto capacity = allocator->methods->blockSize(allocator, storage);
            if (!storage) return;
            value.capacity = capacity;
            value.characters = storage;
        }
        value.count = bytes;
        std::memmove(storage, source, bytes);
    }
    void append(const char* source) {
        const auto added = static_cast<std::int32_t>(std::strlen(source));
        if (!value.count) assign(nullptr);
        if (!value.count) return;
        lrc_score_host::insertArray(reinterpret_cast<void**>(&value.characters),
            &value.capacity, &value.count, value.allocator, value.count-1, added, 1, source, 8);
    }
};
char* persistName(const char* source, NativeScoreAllocator* allocator) {
    if (!source) return nullptr; //007a7e74
    const auto size = static_cast<std::int32_t>(std::strlen(source)) + 1;
    auto* result = static_cast<char*>(allocator->methods->allocate(allocator, size));
    if (result) std::memmove(result, source, size);
    return result;
}
std::int32_t appendName(ScoreNativeTable<char*>& names, char* value) {
    auto at = names.count;
    if (names.capacity < at+1) {
        const auto requested = ((at+8)/8)*8;
        auto* allocator = names.allocator;
        auto* entries = static_cast<char**>(allocator->methods->reallocate(allocator,
            names.entries, requested*4));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (!entries) return lrc_score_host::insertArray(reinterpret_cast<void**>(&names.entries),
            &names.capacity, &names.count, names.allocator, names.count, 1, 4, &value, 8);
        names.capacity = bytes>>2;
        names.entries = entries;
        at = names.count; //reload after both allocator calls
    }
    names.entries[at] = value;
    ++names.count;
    return at;
}
void growCache(ScoreNativeTable<NativeLegacyMaterialTextureEntry>& table, std::int32_t count) {
    if (count > table.capacity) {
        auto* allocator = table.allocator;
        auto* entries = static_cast<NativeLegacyMaterialTextureEntry*>(
            allocator->methods->reallocate(allocator, table.entries, count*0x20));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (!entries) return; //006982c7 retains the old table and still enters the lookup
        table.capacity = bytes>>5;
        table.entries = entries;
    }
    for (auto at = table.count; at < count; ++at) {
        auto* entry = reinterpret_cast<NativeLegacyMaterialTextureEntry*>(
            reinterpret_cast<std::uintptr_t>(table.entries) + static_cast<std::uint32_t>(at)*0x20u);
        if (entry) for (std::int32_t kind = 0; kind != 4; ++kind) {
            entry->animations[kind] = nullptr;
            entry->references[kind] = 0;
        }
    }
    table.count = count;
}
}

namespace lrc::game {
GameLegacyMaterialTextureServices::GameLegacyMaterialTextureServices(
    NativeLegacyMaterialTextureState native, GameFoundationBridge& bridge,
    dagor_native::dx9::RendererImageCodecs& codecs, textures::DtxFileRuntime& fileRuntime,
    dagor_native::dx9::VideoModuleGlobals& videoGlobals,
    std::uint32_t& classification, math::MathErrorProvider& errors) noexcept
    : state(native), foundation(bridge), imageCodecs(codecs), dtx(fileRuntime),
      video(videoGlobals), mathCpuClassification(classification), mathErrors(errors) {}
GameLegacyMaterialTextureServices::~GameLegacyMaterialTextureServices() { Deactivate(); }
void GameLegacyMaterialTextureServices::Activate() {
    if (active && active != this) throw std::logic_error("Legacy material texture services already active");
    active = this;
    BindLegacyMaterialTextureNativeState(state);
    BindLegacyTextureScriptState(*this);
}
void GameLegacyMaterialTextureServices::Deactivate() noexcept { if (active == this) active = nullptr; }
GameLegacyMaterialTextureServices& GameLegacyMaterialTextureServices::Required() {
    if (!active) throw std::logic_error("Legacy material texture services are not active");
    return *active;
}
std::uint16_t LegacyMaterialTextureId(const char* source) {
    NativeTextureName name(source);
    const auto extension = foundation::paths::ExtensionOffset(name.text());
    if (extension) {
        const auto* suffix = name.text() + *extension;
        if (_stricmp(suffix, ".ta") && _stricmp(suffix, ".dds") && _stricmp(suffix, ".dtx")) {
            const auto removed = static_cast<std::int32_t>(std::strlen(suffix));
            const auto remaining = name.value.count - removed;
            const auto at = remaining - 1;
            const auto copied = name.value.count - at - removed;
            if (copied > 0) std::memmove(name.value.characters+at,
                name.value.characters+at+removed, copied);
            name.value.count = remaining;
            name.append(".dds");
            if (!GameLegacyMaterialTextureServices::Required().foundation.Files().Exists(name.text(), 0))
                name.assign(source);
        }
    }
    auto& registry = GameLegacyMaterialTextureServices::Required().state.names;
    for (std::int32_t at = 0; at < registry.count; ++at)
        if (_stricmp(registry.entries[at], name.text()) == 0)
            return static_cast<std::uint16_t>(at);
    //007a7e74 captures009b6a30 directly; no allocator getter or blockSize call.
    auto* persistent = persistName(name.text(), lrc_score_host::scoreAllocator);
    return static_cast<std::uint16_t>(appendName(registry, persistent));
}
const char* LegacyMaterialTextureName(std::uint16_t id) {
    auto& names = GameLegacyMaterialTextureServices::Required().state.names;
    return id != 0xffffu && id < names.count ? names.entries[id] : nullptr;
}
NativeLegacyTextureAnimation* AcquireLegacyMaterialTexture(std::uint16_t id,
    std::int32_t kind, std::uint8_t required) {
    if (id == 0xffffu) return nullptr;
    const auto* name = LegacyMaterialTextureName(id);
    if (!name) return nullptr;
    auto& service = GameLegacyMaterialTextureServices::Required();
    auto& table = service.state.cache;
    if (table.count <= id) growCache(table, id+1);
    if (!table.entries[id].animations[kind]) {
        if (!service.state.driver) {
            service.foundation.Diagnostics().SetContext(materialSource, 0x165);
            service.foundation.Diagnostics().FatalWithShutdown("get_mattex(\"%s\"): Driver3d not initialized", name);
        }
        if (kind == 0 || kind == 1 || kind == 2 || kind == 3) {
            auto* factory = LegacyMaterialTextureFactory(kind);
            auto* animation = LoadLegacyTextureAnimation(name, factory, required);
            table.entries[id].animations[kind] = animation; //reload storage after the loader
        }
    }
    ++table.entries[id].references[kind]; //also increments when loading returnedNULL
    return table.entries[id].animations[kind];
}
dagor_native::dx9::TextureResourceRecord* AcquireLegacyMaterialTexture2D(std::uint16_t id,
    std::int32_t kind, std::uint8_t required) {
    auto* animation = AcquireLegacyMaterialTexture(id, kind, required);
    auto* texture = animation && animation->frames.count ? animation->frames.entries[0] : nullptr;
    return texture && texture->methods->ResourceType(texture) == 0 ? texture : nullptr;
}
void ReleaseLegacyMaterialTexture(std::uint16_t id, std::int32_t kind) {
    auto& table = GameLegacyMaterialTextureServices::Required().state.cache;
    if (id == 0xffffu || id >= table.count) return;
    auto& references = table.entries[id].references[kind];
    --references;
    if (references > 0) return;
    auto* animation = table.entries[id].animations[kind];
    if (animation) {
        DestroyLegacyTextureAnimation(animation, 1);
        table.entries[id].animations[kind] = nullptr;
    }
    table.entries[id].references[kind] = 0;
}
void DestroyLegacyTextureAnimation(NativeLegacyTextureAnimation* self, std::uint32_t flags) {
    if (GameLegacyMaterialTextureServices::Required().state.driver) {
        if (self->frameIndices.entries) self->frameIndices.allocator->methods->release(
            self->frameIndices.allocator, self->frameIndices.entries);
        self->frameIndices.entries = nullptr;
        self->frameIndices.count = self->frameIndices.capacity = 0;
        for (std::int32_t at = 0; at < self->frames.count; ++at) {
            auto* texture = self->frames.entries[at];
            if (texture) texture->methods->Release(texture);
        }
        if (self->frames.entries) self->frames.allocator->methods->release(
            self->frames.allocator, self->frames.entries);
        self->frames.entries = nullptr;
        self->frames.count = self->frames.capacity = 0;
    }
    //The compiler-generated table destructors also run when the driver isNULL;
    //that branch frees array storage without releasing the texture objects.
    if (self->frameIndices.entries) self->frameIndices.allocator->methods->release(
        self->frameIndices.allocator, self->frameIndices.entries);
    if (self->frames.entries) self->frames.allocator->methods->release(self->frames.allocator, self->frames.entries);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
}
