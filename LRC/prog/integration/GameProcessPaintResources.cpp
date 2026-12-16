#include "GameProcessPaintResources.h"
#include "GameProcessFoundation.h"
#include "GameProcessActorEngine.h"
#include "GameProcessVideo.h"
#include "GameStartupSettings.h"
#include "GameActorEngine.h"
#include "game/ScoreNativeString.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_dxt_encoder.h"
#include "recovery/managed_textures.h"
#include <cstring>
#include <cstdio>
#include <limits>
#include <new>
#include <unordered_map>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
constexpr std::uint32_t diffuseClass = 0xcaacad1bu, maskClass = 0x0e2ec768u;
constexpr const char* sourceFile = "../..\\LRC/prog\\PaintableTexture.cpp";

struct PaintDefinition;
struct PaintDefinitionMethods {
    std::uint8_t (__thiscall* read)(PaintDefinition*, foundation::ByteInput*);
    void (__thiscall* destroy)(PaintDefinition*, std::uint32_t);
};
struct PaintDefinition {
    const PaintDefinitionMethods* methods;
    std::int32_t canonicalId;
    std::uint32_t instances;
    NativeScoreProfileBlock* block;
    NativeActorReferenceObject* object;
};
struct PaintInstance;
struct PaintInstanceMethods {
    void (__thiscall* initialize)(PaintInstance*, const std::int32_t*, std::int32_t);
    void (__thiscall* destroy)(PaintInstance*, std::uint32_t);
    NativeActorReferenceObject* (__thiscall* resource)(PaintInstance*);
};
struct PaintInstance {
    const PaintInstanceMethods* methods;
    std::int32_t resourceId, canonicalId;
    PaintDefinition* definition;
    std::uint32_t references;
};
static_assert(sizeof(PaintDefinition) == 0x14 && sizeof(PaintInstance) == 0x14);
static_assert(offsetof(PaintDefinition, object) == 0x10);
static_assert(sizeof(NativeGaragePaintableTexture) == 0x40);
static_assert(sizeof(NativeGaragePaintPart) == 0x2c);
static_assert(sizeof(NativeGarageImage16) == sizeof(dx::Image32Header));

template<class T> NativeActorReferenceObject* reference(T* p) noexcept {
    // These are genuine allocated native prefixes, never a semantic DObject.
    return reinterpret_cast<NativeActorReferenceObject*>(p);
}
const char* text(const NativeScoreString& s) noexcept {
    return s.characters && s.count > 0 ? s.characters : "";
}
void* allocate(NativeScoreAllocator& memory, std::uint32_t bytes) {
    auto* result = memory.methods->allocate(&memory, bytes);
    if (!result) throw std::bad_alloc();
    return result;
}
template<class T> void append(ScoreNativeTable<T>& table, T value) {
    // Actual native grow8, with an explicit host OOM boundary instead of the
    // original null-realloc continuation writing through insufficient storage.
    if (table.count < 0 || table.count == std::numeric_limits<std::int32_t>::max())
        throw resources::ResourceError("Paint native table count is invalid");
    if (table.capacity < table.count + 1) {
        const auto n = (std::uint32_t(table.count) + 8u) / 8u * 8u;
        if (n > std::numeric_limits<std::uint32_t>::max() / sizeof(T)) throw std::bad_alloc();
        auto* replacement = static_cast<T*>(table.allocator->methods->reallocate(
            table.allocator, table.entries, n * sizeof(T)));
        if (!replacement) throw std::bad_alloc();
        table.entries = replacement;
        table.capacity = table.allocator->methods->blockSize(table.allocator, replacement) / sizeof(T);
        if (table.capacity < table.count + 1) throw resources::ResourceError("Paint allocator returned a short native table");
    }
    table.entries[table.count++] = value;
}
struct OwnedBuffer {
    NativeScoreAllocator* memory;
    void* data;
    ~OwnedBuffer() { if (data) memory->methods->release(memory, data); }
};
std::uint32_t pixelBytes(const NativeGarageImage16& image) {
    // Shipped records have positive signed16 dimensions. Malformed dimensions
    // fail before native size arithmetic can allocate an undersized image.
    if (image.width <= 0 || image.height <= 0)
        throw resources::ResourceError("PaintDiffuse requires positive signed16 dimensions");
    return std::uint32_t(image.width) * std::uint32_t(image.height) * 4u;
}
std::uint32_t* pixels(NativeGarageImage16* image) {
    return reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(image) + 4);
}
void downsample(const NativeGarageImage16& source, NativeGarageImage16& output) {
    //0041f340 truncates each quarter channel before adding four contributions.
    output.width = source.width / 2; output.height = source.height / 2;
    const auto* data = pixels(const_cast<NativeGarageImage16*>(&source));
    auto* result = pixels(&output);
    for (std::int32_t y = 0; y < output.height; ++y)
        for (std::int32_t x = 0; x < output.width; ++x) {
            const auto at = source.width * y * 2 + x * 2;
            const std::uint32_t samples[4] = {data[at], data[at + 1],
                data[at + source.width], data[at + source.width + 1]};
            std::uint32_t packed = 0;
            for (std::uint32_t shift = 0; shift < 32; shift += 8) {
                std::uint32_t channel = 0;
                for (auto sample : samples) channel += ((sample >> shift) & 255u) >> 2;
                packed |= channel << shift;
            }
            *result++ = packed;
        }
}

// Actual0041fd90/00420054 state. Finalize differs from Tint: it skips an entire
// zero run in one iterator call and returns its original stride1+skipped. Keep
// the native bit position/stride order, including the original leading-zero
// placement; do not replace it with a different per-pixel coverage algorithm.
struct MaskCursor {
    foundation::MemoryInput input;
    std::uint16_t run = 3;
    std::int32_t consumed = 0, position = 0;
    explicit MaskCursor(const NativeGaragePaintPart& mask) : input(mask.mask, mask.maskBytes) {}
    bool Next(std::int32_t count, std::uint8_t& opacity, std::int32_t& stride) {
        stride = 1;
        while (position < count) {
            if ((run & 3u) == 3u || consumed >= (run >> 2)) {
                input.Read(&run, 2); consumed = 0;
                if ((run >> 2) == 0 || (run & 3u) == 3u)
                    throw resources::ResourceError("PaintMask has an invalid or non-progressing compressed run");
            }
            const auto kind = run & 3u;
            if (kind == 1 || kind == 2) {
                if (kind == 1) opacity = 255;
                else input.Read(&opacity, 1);
                ++consumed; ++position;
                return true;
            }
            const auto skipped = (run >> 2) - consumed;
            position += skipped; stride += skipped; consumed = run >> 2;
        }
        return false;
    }
};
}

struct GameProcessPaintResources::State {
    enum class Kind { Diffuse, Mask };
    static State* active;
    GameProcessFoundation& foundation;
    resources::GameResources& resources;
    GameProcessActorEngine& actors;
    GameProcessVideo& video;
    resources::ManagedTextureManager& textures;
    dagor_native::textures::DxtEncoderRuntime& dxt;
    NativeGarageVisualState garage;
    NativeScoreAllocator& score;
    NativeScoreAllocator& temporary;
    NativeScoreAllocator& defaults;
    NativeActorReferenceMethods diffuseMethods, maskMethods;
    std::unordered_map<const void*, Kind> objects;
    std::int32_t liveDiffuse = 0, liveMasks = 0; //009305e0, masks host inventory
    std::uint32_t textureSequence = 0; //009305b8
    std::uint8_t carDxt = 1; //actual PE0092a600 initializer
    bool stopped = false;

    struct Factory final : resources::GameResourceFactory {
        State& owner;
        bool diffuse;
        ScoreNativeTable<PaintDefinition*> data;
        ScoreNativeTable<PaintInstance*> instances;
        bool registered = false;
        Factory(State& state, bool isDiffuse) : owner(state), diffuse(isDiffuse) {
            data.initialize(&owner.score); instances.initialize(&owner.score);
        }
        ~Factory() { data.release(); instances.release(); }
        std::uint32_t ClassId() override { return diffuse ? diffuseClass : maskClass; }
        const char* ClassName() override { return diffuse ? "PaintDiffuse" : "PaintMask"; }
        PaintDefinition* FindData(std::int32_t id) const {
            for (std::int32_t i = 0; i < data.count; ++i)
                if (data.entries[i]->canonicalId == id) return data.entries[i];
            return nullptr;
        }
        PaintInstance* FindId(std::int32_t id) const {
            for (std::int32_t i = 0; i < instances.count; ++i)
                if (instances.entries[i]->resourceId == id) return instances.entries[i];
            return nullptr;
        }
        PaintInstance* FindHandle(resources::ResourceHandle handle) const {
            for (std::int32_t i = 0; i < instances.count; ++i)
                if (reinterpret_cast<resources::ResourceHandle>(instances.entries[i]->definition->object) == handle)
                    return instances.entries[i];
            return nullptr;
        }
        resources::ResourceHandle Acquire(std::int32_t id) override {
            owner.RequireRunning();
            if (diffuse) owner.RequireGraphics();
            if (!FindId(id)) owner.resources.EnsureLoaded(id);
            auto* entry = FindId(id);
            if (!entry) return 0;
            const auto handle = reinterpret_cast<resources::ResourceHandle>(entry->methods->resource(entry));
            AddReference(handle); //00551e1c increments first matching alias instance
            return reinterpret_cast<resources::ResourceHandle>(entry->methods->resource(entry));
        }
        void AddReference(resources::ResourceHandle handle) override {
            if (auto* entry = FindHandle(handle)) ++entry->references;
        }
        void Drop(PaintInstance* entry) {
            if (!entry) return;
            if (entry->references) --entry->references;
            else (void)owner.resources.ResourceName(entry->resourceId); //native diagnostic
        }
        void Release(resources::ResourceHandle h) override { Drop(FindHandle(h)); }
        void ReleaseId(std::int32_t id) override { Drop(FindId(id)); }
        void FreeUnused() override {
            for (auto at = instances.count; at > 0;) {
                auto* instance = instances.entries[--at];
                if (instance->references) continue;
                auto* definition = instance->definition;
                if (--definition->instances == 0) {
                    for (std::int32_t d = 0; d < data.count; ++d) if (data.entries[d] == definition) {
                        definition->methods->destroy(definition, 1); data.erase(d); break;
                    }
                }
                instance->methods->destroy(instance, 1); instances.erase(at);
            }
        }
        void ReadResourceData(std::int32_t id, resources::ResourcePackInput& input) override {
            owner.RequireRunning();
            if (FindData(id)) return;
            if (diffuse) { owner.RequireGraphics(); owner.RequireMode(); }
            auto* definition = static_cast<PaintDefinition*>(allocate(owner.temporary, 0x14));
            *definition = {diffuse ? &diffuseDefinitionMethods : &maskDefinitionMethods, id, 0, nullptr, nullptr};
            try {
                definition->methods->read(definition, &input);
                std::uint32_t footer; input.Read(&footer, 4);
                if (footer != ClassId())
                    throw resources::ResourceError(std::string("Invalid ") + ClassName() + " class footer: " + owner.resources.ResourceName(id));
                append(data, definition);
            } catch (...) { definition->methods->destroy(definition, 1); throw; }
        }
        void CreateResource(std::int32_t id, std::int32_t canonical,
            const std::int32_t* references, std::int32_t referenceCount) override {
            owner.RequireRunning();
            if (FindId(id)) return;
            if (diffuse) owner.RequireGraphics();
            auto* definition = FindData(canonical);
            if (!definition) { (void)owner.resources.ResourceName(canonical); return; }
            auto* instance = static_cast<PaintInstance*>(allocate(owner.temporary, 0x14));
            *instance = {&instanceMethods, id, canonical, definition, 0};
            try {
                instance->methods->initialize(instance, references, referenceCount); //genuine0070310c RET8
                append(instances, instance);
            } catch (...) { instance->methods->destroy(instance, 1); throw; }
            ++definition->instances;
        }
        void Shutdown() {
            for (std::int32_t i = 0; i < instances.count; ++i)
                instances.entries[i]->methods->destroy(instances.entries[i], 1);
            instances.count = 0;
            for (std::int32_t i = 0; i < data.count; ++i)
                data.entries[i]->methods->destroy(data.entries[i], 1);
            data.count = 0;
            //This explicit host teardown precedes the allocator/native process
            //exits. Surviving visual Ptr objects do not borrow these arrays.
            instances.release(); data.release();
        }
    } diffuseFactory, maskFactory;

    static const PaintDefinitionMethods diffuseDefinitionMethods, maskDefinitionMethods;
    static const PaintInstanceMethods instanceMethods;

    State(GameProcessFoundation& f, resources::GameResources& r, GameProcessActorEngine& a,
        GameProcessVideo& v, resources::ManagedTextureManager& t,
        dagor_native::textures::DxtEncoderRuntime& encoder, NativeGarageVisualState g)
        : foundation(f), resources(r), actors(a), video(v), textures(t), dxt(encoder), garage(g),
          score(*f.Bridge().RequiredScoreAllocator()), temporary(*f.Bridge().TemporaryAllocator()),
          defaults(*f.Bridge().RequiredDefaultAllocator()),
          diffuseMethods(ActorReferenceMethods()), maskMethods(ActorReferenceMethods()),
          diffuseFactory(*this, true), maskFactory(*this, false) {
        if (active) throw std::logic_error("Another native paint resource owner is active");
        diffuseMethods.destroy = reinterpret_cast<decltype(diffuseMethods.destroy)>(&DestroyDiffuse);
        maskMethods.destroy = reinterpret_cast<decltype(maskMethods.destroy)>(&DestroyMask);
        active = this;
    }
    ~State() {
        // A surviving native Ptr would otherwise call a dead host context.
        // This is a lifecycle violation, not permission to silently leak it.
        if (!objects.empty()) std::terminate();
        if (active == this) active = nullptr;
    }
    void RequireRunning() const {
        if (stopped) throw resources::ResourceError("Native paint resource owner was shut down");
        if (&GameActorEngineServices::Required() != &actors.Services())
            throw resources::ResourceError("Paint requires the canonical active ActorEngine owner");
        (void)actors.Objects(); //fail before object allocation after native exits
    }
    void RequireMode() const {
        if (!garage.mode || !garage.mode->methods || !garage.mode->methods->mode)
            throw resources::ResourceError("PaintDiffuse requires the canonical native game mode");
    }
    void RequireGraphics() const {
        auto* driver = video.Driver().current;
        if (!driver || driver->methods != reinterpret_cast<const dx::InitializingDriverMethods*>(&dx::RecoveredDriverMethods()))
            throw resources::ResourceError("PaintDiffuse requires the genuine active DX9 driver+48/+4c");
        if (!dx::Methods(*driver).GetDriverDevice(driver))
            throw resources::ResourceError("PaintDiffuse native DX9 device is unavailable");
        if (!dxt.temporaryAllocator.allocate || !dxt.temporaryAllocator.release || !dxt.sampleClock || !dxt.report)
            throw resources::ResourceError("PaintDiffuse requires the canonical native DXT encoder runtime");
    }
    void Validate(const void* object, Kind kind) const {
        auto found = objects.find(object);
        if (!object || found == objects.end() || found->second != kind)
            throw resources::ResourceError("Borrowed paint pointer is not owned by this native paint class");
        const auto* prefix = reinterpret_cast<const NativeActorReferenceObject*>(object);
        if (prefix->methods != (kind == Kind::Diffuse ? &diffuseMethods : &maskMethods) ||
            !prefix->methods->isClass(const_cast<NativeActorReferenceObject*>(prefix), actors.ObjectClass()))
            throw resources::ResourceError("Borrowed paint pointer has an invalid native DObject class/vtable");
    }
    static State& Owner(const void* p, Kind kind) {
        if (!active) throw resources::ResourceError("Native paint object owner is unavailable");
        active->Validate(p, kind); return *active;
    }
    NativeGaragePaintPart* PrepareMask(foundation::ByteInput& input) {
        RequireRunning();
        auto* result = static_cast<NativeGaragePaintPart*>(allocate(temporary, 0x2c));
        bool registered = false;
        try {
            ConstructActorReference(*reference(result)); registered = true;
            reference(result)->methods = &maskMethods;
            result->name = {0, 0, nullptr, foundation.Bridge().RequiredStringAllocator()};
            result->mask = nullptr; result->maskBytes = result->width = result->height = 0;
            objects.emplace(result, Kind::Mask); ++liveMasks;
            input.Read(&result->maskBytes, 4);
            if (result->maskBytes < 0) throw resources::ResourceError("PaintMask byte count is negative");
            if (result->maskBytes) result->mask = static_cast<const std::uint8_t*>(allocate(score, result->maskBytes));
            input.Read(&result->width, 4); input.Read(&result->height, 4);
            if (result->maskBytes) input.Read(const_cast<std::uint8_t*>(result->mask), result->maskBytes);
            return result;
        } catch (...) {
            if (objects.find(result) != objects.end()) DestroyMask(reference(result), nullptr, 1);
            else { if (registered) DestroyActorReference(*reference(result)); lrc_score_host::releaseAnyMemory(result); }
            throw;
        }
    }
    NativeGaragePaintableTexture* PrepareDiffuse(foundation::ByteInput& input, bool eligible) {
        RequireRunning();
        auto* result = static_cast<NativeGaragePaintableTexture*>(allocate(temporary, 0x40));
        bool registered = false;
        try {
            ConstructActorReference(*reference(result)); registered = true;
            reference(result)->methods = &diffuseMethods;
            result->partCapacity = result->partCount = 0; result->parts = nullptr; result->partAllocator = &score;
            result->original = result->working = nullptr; result->texture = nullptr; result->textureId = -1;
            result->pixelMask = {0, 0, nullptr, &defaults}; result->compressed = 0; result->resetWorking = 1;
            objects.emplace(result, Kind::Diffuse);
            const auto previous = liveDiffuse++;
            if (!previous) { //only first live ctor reads current settings
                garage.lowTextureQuality = 0;
                foundation::IniReader settings;
                LoadSettingsSection(settings, foundation.IniFiles(), "graphics");
                if (eligible) garage.lowTextureQuality = ReadLowCarTexture(settings);
                carDxt = ReadCarDxt(settings, carDxt != 0);
            }
            result->compressed = carDxt && eligible;
            NativeGarageImage16 image; input.Read(&image, 4);
            const auto bytes = pixelBytes(image);
            result->original = static_cast<NativeGarageImage16*>(allocate(score, bytes + 4));
            *result->original = image; input.Read(pixels(result->original), bytes);
            result->working = static_cast<NativeGarageImage16*>(allocate(score, bytes + 8));
            //Native0041f133 copies pixelBytes+8 from a pixelBytes+4 allocation.
            //Preserve that copy if its allocator supplies enough backing bytes;
            //otherwise copy all defined header/pixels and leave spare4 untouched.
            const auto backing = score.methods->blockSize(&score, result->original);
            std::memcpy(result->working, result->original, backing >= bytes + 8 ? bytes + 8 : bytes + 4);
            const auto power2 = [](std::int32_t x) { return x >= 1 && (x & (x - 1)) == 0; };
            if (result->compressed && (!power2(image.width) || !power2(image.height))) result->compressed = 0;
            return result;
        } catch (...) {
            if (objects.find(result) != objects.end()) DestroyDiffuse(reference(result), nullptr, 1);
            else { if (registered) DestroyActorReference(*reference(result)); lrc_score_host::releaseAnyMemory(result); }
            throw;
        }
    }
    NativeGaragePaintableTexture* CloneData(const NativeGaragePaintableTexture& source) {
        RequireRunning(); Validate(&source, Kind::Diffuse);
        if (source.partCount < 0 || source.partCapacity < source.partCount ||
            !source.partAllocator || (source.partCount && !source.parts))
            throw resources::ResourceError("PaintDiffuse copy has an invalid native parts table");
        if (source.original && (!source.working ||
            source.original->width != source.working->width || source.original->height != source.working->height))
            throw resources::ResourceError("PaintDiffuse copy requires the actual matching working image");
        auto* result = static_cast<NativeGaragePaintableTexture*>(allocate(temporary, 0x40));
        bool registered = false;
        try {
            ConstructActorReference(*reference(result)); registered = true;
            reference(result)->methods = &diffuseMethods;
            //0041F63A captures the source Tab allocator. It does not choose a
            //new Score allocator for the copied parts. The BitArray instead
            //captures the canonical default allocator at0041F6FA.
            result->partCapacity = result->partCount = 0;
            result->parts = nullptr; result->partAllocator = source.partAllocator;
            result->original = result->working = nullptr; result->texture = nullptr; result->textureId = -1;
            result->pixelMask = {0, 0, nullptr, &defaults};
            result->compressed = source.compressed; result->resetWorking = 0;
            objects.emplace(result, Kind::Diffuse); ++liveDiffuse;
            //Unlike0041EF1C, this constructor never reloads graphics settings.
            if (source.partCount) {
                const auto bytes = std::uint64_t(source.partCount) * sizeof(*source.parts);
                if (bytes > std::numeric_limits<std::uint32_t>::max()) throw std::bad_alloc();
                result->parts = static_cast<NativeGaragePaintPart**>(allocate(*result->partAllocator, std::uint32_t(bytes)));
                result->partCapacity = result->partAllocator->methods->blockSize(result->partAllocator, result->parts) / 4;
                if (result->partCapacity < source.partCount)
                    throw resources::ResourceError("PaintDiffuse copy allocator returned a short parts table");
                std::memcpy(result->parts, source.parts, std::uint32_t(bytes));
                for (std::int32_t i = 0; i < source.partCount; ++i) {
                    if (auto* part = result->parts[i]) {
                        Validate(part, Kind::Mask); AddActorReference(reference(part));
                    }
                    //Only retained entries are visible to partial cleanup.
                    ++result->partCount;
                }
            }
            if (source.original) {
                const auto bytes = pixelBytes(*source.original);
                result->original = static_cast<NativeGarageImage16*>(allocate(score, bytes + 8));
                result->working = static_cast<NativeGarageImage16*>(allocate(score, bytes + 8));
                //0041F76A/0041F78C copy header+pixels+4 spare bytes from both
                //images. Preserve all backing bytes supplied by the native
                //allocator, without reading beyond a shorter original block.
                const auto originalBacking = score.methods->blockSize(&score, source.original);
                const auto workingBacking = score.methods->blockSize(&score, source.working);
                if (originalBacking < bytes + 4 || workingBacking < bytes + 4)
                    throw resources::ResourceError("PaintDiffuse copy has a short native image allocation");
                std::memcpy(result->original, source.original, originalBacking >= bytes + 8 ? bytes + 8 : bytes + 4);
                std::memcpy(result->working, source.working, workingBacking >= bytes + 8 ? bytes + 8 : bytes + 4);
                const auto power2 = [](std::int32_t x) { return x >= 1 && (x & (x - 1)) == 0; };
                if (result->compressed && (!power2(result->original->width) || !power2(result->original->height)))
                    result->compressed = 0;
            } else if (result->compressed) {
                throw resources::ResourceError("Compressed PaintDiffuse copy has no original image");
            }
            //0041F7F9 is the next original operation. PixelMask remains empty
            //until Complete has produced the new actual native GPU texture.
            return result;
        } catch (...) {
            if (objects.find(result) != objects.end()) DestroyDiffuse(reference(result), nullptr, 1);
            else { if (registered) DestroyActorReference(*reference(result)); lrc_score_host::releaseAnyMemory(result); }
            throw;
        }
    }
    void CopyCloneBitmap(NativeGaragePaintableTexture& result, const NativeGaragePaintableTexture& source) {
        const auto& from = source.pixelMask; auto& to = result.pixelMask;
        if (from.bitCount < 0 || from.bitCount > std::numeric_limits<std::int32_t>::max() - 31)
            throw resources::ResourceError("PaintDiffuse copy has an invalid native pixel-mask bit count");
        const auto words = std::uint32_t(from.bitCount + 31) >> 5;
        if (words && (!from.words || from.wordCapacity < std::int32_t(words)))
            throw resources::ResourceError("PaintDiffuse copy has a short native pixel-mask table");
        if (words) {
            to.words = static_cast<std::uint32_t*>(allocate(*to.allocator, words * 4));
            to.wordCapacity = to.allocator->methods->blockSize(to.allocator, to.words) / 4;
            if (to.wordCapacity < std::int32_t(words))
                throw resources::ResourceError("PaintDiffuse copy allocator returned a short pixel-mask table");
            std::memcpy(to.words, from.words, words * 4);
        }
        to.bitCount = from.bitCount;
    }
    void UploadClone(NativeGaragePaintableTexture& result) {
        //0041F8C4, using the same captured DXT/default/GPU owners as Complete.
        //Temporary buffers stay owned even if a native diagnostic throws.
        auto* source = result.working;
        if (!source) return;
        OwnedBuffer half{&defaults, nullptr}, dds{&defaults, nullptr};
        if (garage.lowTextureQuality) {
            const auto width = source->width / 2, height = source->height / 2;
            half.data = allocate(defaults, std::uint32_t(width) * std::uint32_t(height) * 4u + 8u);
            source = static_cast<NativeGarageImage16*>(half.data); downsample(*result.working, *source);
        }
        std::uint32_t uploaded;
        if (result.compressed) {
            std::uint32_t bytes = 0;
            dds.data = dagor_native::textures::CompressDxtDds(dxt,
                dagor_native::textures::DxtCompression::Dxt3, pixels(source), source->width * 4,
                source->width, source->height, 0, &bytes, dagor_native::textures::DxtQuality::FarthestPair);
            if (!dds.data) throw std::bad_alloc();
            uploaded = result.texture->methods->updateCompressed(result.texture, dds.data, bytes,
                static_cast<const std::uint32_t*>(dds.data)[7], 0);
        } else uploaded = result.texture->methods->update(result.texture, pixels(source), source->width * 4, 0, 1);
        //The original ignores this return. Do not expose a successful host
        //clone after a proven native upload failure; destroy its partial.
        if (!uploaded) throw resources::ResourceError(std::string(sourceFile) + ":PaintDiffuse clone native texture upload failed");
    }
    NativeGaragePaintableTexture* Clone(const NativeGaragePaintableTexture& source) {
        RequireRunning(); Validate(&source, Kind::Diffuse); RequireGraphics();
        auto* result = CloneData(source);
        try {
            Complete(*result); CopyCloneBitmap(*result, source); UploadClone(*result);
            return result;
        } catch (...) { DestroyDiffuse(reference(result), nullptr, 1); throw; }
    }
    void Complete(NativeGaragePaintableTexture& result) {
        RequireRunning(); RequireGraphics(); Validate(&result, Kind::Diffuse);
        if (result.texture || result.textureId != -1)
            throw resources::ResourceError("PaintDiffuse texture initialization was requested twice");
        if (!result.original) throw resources::ResourceError("PaintDiffuse has no original image data");
        auto* source = result.original;
        OwnedBuffer half{&defaults, nullptr}, dds{&defaults, nullptr};
        if (garage.lowTextureQuality) {
            if (source->width < 2 || source->height < 2)
                throw resources::ResourceError("Low-quality PaintDiffuse requires at least2x2 image data");
            const auto width = source->width / 2, height = source->height / 2;
            half.data = allocate(defaults, std::uint32_t(width) * std::uint32_t(height) * 4u + 8u);
            source = static_cast<NativeGarageImage16*>(half.data);
            downsample(*result.original, *source);
        }
        auto* driver = video.Driver().current;
        dx::TextureResourceRecord* texture;
        if (result.compressed) {
            if (source->width < 4 || source->height < 4)
                throw resources::ResourceError("Native DXT paint backing for sub4 dimensions is unavailable");
            std::uint32_t bytes = 0;
            dds.data = dagor_native::textures::CompressDxtDds(dxt,
                dagor_native::textures::DxtCompression::Dxt3, pixels(source), source->width * 4,
                source->width, source->height, 0, &bytes, dagor_native::textures::DxtQuality::FarthestPair);
            if (!dds.data) throw std::bad_alloc();
            texture = dx::Methods(*driver).CreateTextureDds(driver, dds.data, bytes, 0xf0,
                static_cast<const std::uint32_t*>(dds.data)[7], 0);
        } else texture = dx::Methods(*driver).CreateTextureImage(driver,
            reinterpret_cast<dx::Image32Header*>(source), source->width, source->height, 0x40f0, 0);
        if (!texture) throw resources::ResourceError(std::string(sourceFile) + ":215: Error creating native paint texture");
        result.texture = reinterpret_cast<NativeGarageTexture*>(texture);
        char name[40]; std::snprintf(name, sizeof name, "dynpaint_tex%08d", static_cast<std::int32_t>(textureSequence));
        ++textureSequence;
        //0068dfcc sourceFile line234, true manager registration of the actual
        //native graphics object; no managed name/ID is synthesized.
        result.textureId = resources::RegisterManagedTexture(textures, name,
            reinterpret_cast<resources::RawTexture>(texture));
    }
    static void __fastcall DestroyMask(NativeActorReferenceObject* prefix, void*, std::uint32_t flags) {
        auto& owner = Owner(prefix, Kind::Mask);
        auto* result = reinterpret_cast<NativeGaragePaintPart*>(prefix);
        if (result->mask) owner.score.methods->release(&owner.score, const_cast<std::uint8_t*>(result->mask));
        result->mask = nullptr;
        if (result->name.characters) result->name.allocator->methods->release(result->name.allocator, result->name.characters);
        DestroyActorReference(*prefix);
        owner.objects.erase(result); --owner.liveMasks;
        if (flags & 1u) lrc_score_host::releaseAnyMemory(result);
    }
    static void __fastcall DestroyDiffuse(NativeActorReferenceObject* prefix, void*, std::uint32_t flags) {
        auto& owner = Owner(prefix, Kind::Diffuse);
        auto* result = reinterpret_cast<NativeGaragePaintableTexture*>(prefix);
        ResetGaragePaintableTexture(result); //0041eba4 actual image/parts/bitmap cleanup
        resources::UnregisterManagedTexture(owner.textures, result->textureId); //0068e124 sourceFile244
        result->textureId = -1;
        if (result->texture) {
            auto* texture = reinterpret_cast<dx::TextureResourceRecord*>(result->texture);
            texture->methods->Release(texture); //00699b94 ->native resource+04
            result->texture = nullptr;
        }
        --owner.liveDiffuse;
        if (result->pixelMask.words) result->pixelMask.allocator->methods->release(result->pixelMask.allocator, result->pixelMask.words);
        if (result->parts) result->partAllocator->methods->release(result->partAllocator, result->parts);
        DestroyActorReference(*prefix);
        owner.objects.erase(result);
        if (flags & 1u) lrc_score_host::releaseAnyMemory(result);
    }
    static std::uint8_t __fastcall ReadDiffuse(PaintDefinition* definition, void*, foundation::ByteInput* input) {
        auto& owner = *active; owner.RequireGraphics(); owner.RequireMode();
        auto* value = owner.PrepareDiffuse(*input, owner.garage.mode->methods->mode(owner.garage.mode) == 1);
        try { owner.Complete(*value); }
        catch (...) { DestroyDiffuse(reference(value), nullptr, 1); throw; }
        AddActorReference(reference(value));
        auto* old = definition->object; definition->object = reference(value);
        AddActorReference(definition->object);
        if (old) ReleaseActorReference(old);
        ReleaseActorReference(reference(value));
        return 1;
    }
    static std::uint8_t __fastcall ReadMask(PaintDefinition* definition, void*, foundation::ByteInput* input) {
        auto* value = active->PrepareMask(*input);
        AddActorReference(reference(value));
        auto* old = definition->object; definition->object = reference(value);
        AddActorReference(definition->object);
        if (old) ReleaseActorReference(old);
        ReleaseActorReference(reference(value));
        return 1;
    }
    static void __fastcall DestroyDefinition(PaintDefinition* self, void*, std::uint32_t flags) {
        auto* object = self->object; self->object = nullptr;
        if (object) ReleaseActorReference(object); //0055d1ac/0055d24c
        if (self->block) { DestroyProfileBlock(self->block); self->block = nullptr; }
        if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
    }
    static void __fastcall InitializeInstance(PaintInstance*, void*, const std::int32_t*, std::int32_t) {
        //0070310c is literally RET8. No pack reference is consumed by this type.
    }
    static void __fastcall DestroyInstance(PaintInstance*, void*, std::uint32_t flags);
    static NativeActorReferenceObject* __fastcall GetResource(PaintInstance* self, void*) {
        return self->definition->object; //0055c5f8
    }
};

GameProcessPaintResources::State* GameProcessPaintResources::State::active = nullptr;
const PaintDefinitionMethods GameProcessPaintResources::State::diffuseDefinitionMethods{
    reinterpret_cast<decltype(PaintDefinitionMethods::read)>(&ReadDiffuse),
    reinterpret_cast<decltype(PaintDefinitionMethods::destroy)>(&DestroyDefinition)};
const PaintDefinitionMethods GameProcessPaintResources::State::maskDefinitionMethods{
    reinterpret_cast<decltype(PaintDefinitionMethods::read)>(&ReadMask),
    reinterpret_cast<decltype(PaintDefinitionMethods::destroy)>(&DestroyDefinition)};
const PaintInstanceMethods GameProcessPaintResources::State::instanceMethods{
    reinterpret_cast<decltype(PaintInstanceMethods::initialize)>(&InitializeInstance),
    reinterpret_cast<decltype(PaintInstanceMethods::destroy)>(&DestroyInstance),
    reinterpret_cast<decltype(PaintInstanceMethods::resource)>(&GetResource)};
void __fastcall GameProcessPaintResources::State::DestroyInstance(PaintInstance* self, void*, std::uint32_t flags) {
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self); //00546008
}

GameProcessPaintResources::GameProcessPaintResources(GameProcessFoundation& foundation,
    resources::GameResources& resources, GameProcessActorEngine& actors, GameProcessVideo& video,
    resources::ManagedTextureManager& textures, dagor_native::textures::DxtEncoderRuntime& dxt,
    NativeGarageVisualState garage)
    : state_(std::make_unique<State>(foundation, resources, actors, video, textures, dxt, garage)) {}
GameProcessPaintResources::~GameProcessPaintResources() { Shutdown(); }
void GameProcessPaintResources::Register() {
    state_->RequireRunning(); state_->RequireGraphics();
    RegisterDiffuse(); RegisterMask();
}
void GameProcessPaintResources::RegisterMask() {
    state_->RequireRunning();
    if (!state_->maskFactory.registered) {
        state_->resources.RegisterFactory(&state_->maskFactory); state_->maskFactory.registered = true;
    }
}
void GameProcessPaintResources::RegisterDiffuse() {
    state_->RequireRunning(); state_->RequireGraphics();
    if (!state_->diffuseFactory.registered) {
        state_->resources.RegisterFactory(&state_->diffuseFactory); state_->diffuseFactory.registered = true;
    }
}
resources::GameResourceFactory& GameProcessPaintResources::DiffuseFactory() noexcept { return state_->diffuseFactory; }
resources::GameResourceFactory& GameProcessPaintResources::MaskFactory() noexcept { return state_->maskFactory; }
NativeGaragePaintableTexture* GameProcessPaintResources::ViewDiffuse(resources::ResourceHandle handle) const {
    auto* instance = state_->diffuseFactory.FindHandle(handle);
    if (!instance) throw resources::ResourceError("Handle is not a genuine acquired PaintDiffuse resource");
    auto* result = reinterpret_cast<NativeGaragePaintableTexture*>(instance->definition->object);
    ValidateBorrowedDiffuse(result); return result;
}
NativeGaragePaintPart* GameProcessPaintResources::ViewMask(resources::ResourceHandle handle) const {
    auto* instance = state_->maskFactory.FindHandle(handle);
    if (!instance) throw resources::ResourceError("Handle is not a genuine acquired PaintMask resource");
    auto* result = reinterpret_cast<NativeGaragePaintPart*>(instance->definition->object);
    ValidateBorrowedMask(result); return result;
}
void GameProcessPaintResources::ValidateBorrowedDiffuse(const NativeGaragePaintableTexture* pointer) const { state_->Validate(pointer, State::Kind::Diffuse); }
void GameProcessPaintResources::ValidateBorrowedMask(const NativeGaragePaintPart* pointer) const { state_->Validate(pointer, State::Kind::Mask); }
NativeGaragePaintableTexture* GameProcessPaintResources::PrepareDiffuseData(foundation::ByteInput& input, bool eligible) { return state_->PrepareDiffuse(input, eligible); }
NativeGaragePaintPart* GameProcessPaintResources::PrepareMaskData(foundation::ByteInput& input) { return state_->PrepareMask(input); }
void GameProcessPaintResources::CompleteDiffuseTexture(NativeGaragePaintableTexture& value) { state_->Complete(value); }
NativeGaragePaintableTexture* GameProcessPaintResources::CloneDiffuse(const NativeGaragePaintableTexture& source) { return state_->Clone(source); }
NativeGaragePaintableTexture* GameProcessPaintResources::PrepareCloneDiffuseData(const NativeGaragePaintableTexture& source) { return state_->CloneData(source); }
void GameProcessPaintResources::DestroyPrepared(NativeGaragePaintableTexture* value) {
    if (!value) return;
    ValidateBorrowedDiffuse(value);
    if (reference(value)->references) throw resources::ResourceError("DestroyPrepared cannot delete a referenced PaintDiffuse");
    reference(value)->methods->destroy(reference(value), 1);
}
void GameProcessPaintResources::DestroyPrepared(NativeGaragePaintPart* value) {
    if (!value) return;
    ValidateBorrowedMask(value);
    if (reference(value)->references) throw resources::ResourceError("DestroyPrepared cannot delete a referenced PaintMask");
    reference(value)->methods->destroy(reference(value), 1);
}
void GameProcessPaintResources::AddPart(NativeGaragePaintableTexture& diffuse,
    const NativeScoreString& name, NativeGaragePaintPart* mask) {
    state_->Validate(&diffuse, State::Kind::Diffuse);
    if (!mask) return; //original first guard
    state_->Validate(mask, State::Kind::Mask);
    for (std::int32_t i = 0; i < diffuse.partCount; ++i)
        if (std::strcmp(text(diffuse.parts[i]->name), text(name)) == 0) return;
    lrc_score_host::assignString(&mask->name, text(name)); //strlen+1, captured allocator
    auto& table = *reinterpret_cast<ScoreNativeTable<NativeGaragePaintPart*>*>(&diffuse.partCapacity);
    append(table, mask);
    AddActorReference(reference(mask)); //only after successful native append
}
void GameProcessPaintResources::Finalize(NativeGaragePaintableTexture& diffuse) {
    state_->Validate(&diffuse, State::Kind::Diffuse);
    if (!diffuse.original || !diffuse.working)
        throw resources::ResourceError("PaintDiffuse Finalize requires the actual original/working image data");
    const auto count = pixelBytes(*diffuse.working) / 4;
    auto& bits = diffuse.pixelMask;
    if (std::uint32_t(bits.wordCapacity) * 32u < count) {
        auto* replacement = static_cast<std::uint32_t*>(bits.allocator->methods->reallocate(
            bits.allocator, bits.words, ((count + 31u) >> 5) * 4u));
        if (!replacement) throw std::bad_alloc();
        bits.words = replacement;
        bits.wordCapacity = bits.allocator->methods->blockSize(bits.allocator, replacement) / 4;
        if (std::uint32_t(bits.wordCapacity) * 32u < count) throw resources::ResourceError("Paint pixel bitmap allocation is too short");
    }
    bits.bitCount = count;
    std::memset(bits.words, 0, ((count + 31u) >> 5) * 4u); //0042034a..58
    const auto total = static_cast<std::int32_t>(pixelBytes(*diffuse.original) / 4);
    for (std::int32_t i = 0; i < diffuse.partCount; ++i) {
        auto* part = diffuse.parts[i];
        state_->Validate(part, State::Kind::Mask);
        if (!part->mask || (_stricmp(text(part->name), "body") && _stricmp(text(part->name), "roof"))) continue;
        MaskCursor cursor(*part);
        std::int32_t at = 0, stride;
        std::uint8_t opacity = 0;
        while (cursor.Next(total, opacity, stride)) {
            if (at < 0 || std::uint32_t(at) >= count)
                throw resources::ResourceError("Native paint mask iterator exceeds its pixel bitmap");
            if (opacity > 20) bits.words[at >> 5] |= 1u << (at & 31);
            at += stride;
        }
    }
}
void GameProcessPaintResources::FreeUnused() { state_->diffuseFactory.FreeUnused(); state_->maskFactory.FreeUnused(); }
void GameProcessPaintResources::Shutdown() {
    if (!state_ || state_->stopped) return;
    state_->diffuseFactory.Shutdown(); state_->maskFactory.Shutdown(); state_->stopped = true;
}
std::int32_t GameProcessPaintResources::LiveDiffuse() const noexcept { return state_->liveDiffuse; }
std::uint32_t GameProcessPaintResources::TextureSequence() const noexcept { return state_->textureSequence; }
std::int32_t GameProcessPaintResources::LiveMasks() const noexcept { return state_->liveMasks; }
}
