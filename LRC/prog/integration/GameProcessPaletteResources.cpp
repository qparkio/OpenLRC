#include "GameProcessPaletteResources.h"
#include "GameProcessFoundation.h"
#include "game/GameGarageVisualServices.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <limits>
#include <new>
#include <vector>

namespace lrc::game {
namespace {
constexpr std::uint32_t paletteClassId = 0xe4471768u; // 0055c500
static_assert(sizeof(NativeGaragePaintPreset) == 0x34);
static_assert(sizeof(ScoreNativeTable<NativeGaragePaintPreset>) == 0x10);

std::uint32_t packedColor(foundation::Color32 color) noexcept {
    return std::uint32_t(color.b) | (std::uint32_t(color.g) << 8) |
        (std::uint32_t(color.r) << 16) | (std::uint32_t(color.a) << 24);
}
NativeGarageColor4 floatColor(foundation::Color32 color) noexcept {
    // 0055c329..0055c473: each BGRA byte becomes RGBA/255, including alpha.
    return {color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.a / 255.0f};
}

struct PaletteData {
    std::int32_t canonicalId;
    std::uint32_t instances = 0; // native class-data +08, not acquisition count
    foundation::DataBlock block;
    explicit PaletteData(std::int32_t id) : canonicalId(id) {}
};
struct PaletteInstance {
    std::int32_t resourceId;
    PaletteData* data;
    std::uint32_t references = 0; // native instance +10
    ScoreNativeTable<NativeGaragePaintPreset> colors;
    PaletteInstance(std::int32_t id, PaletteData& source, NativeScoreAllocator& allocator)
        : resourceId(id), data(&source) { colors.initialize(&allocator); }
    ~PaletteInstance() { colors.release(); } // 0055d73c
    resources::ResourceHandle Handle() noexcept { return reinterpret_cast<resources::ResourceHandle>(&colors); }
};

void createPalette(PaletteInstance& instance) { // 0055c094; references are unused
    const auto& source = instance.data->block;
    auto& colors = instance.colors;
    const auto count = source.BlockCount(); // original root childCount +0c
    if (count < 0 || std::uint32_t(count) >
        std::numeric_limits<std::uint32_t>::max() / sizeof(NativeGaragePaintPreset))
        throw resources::ResourceError("CarPaint palette size overflows its native table");
    if (count > colors.capacity) {
        // The native palette resizes to count*34, using the allocator captured
        // in its Tab, and derives capacity from the actual returned block size.
        const auto bytes = std::uint32_t(count) * sizeof(NativeGaragePaintPreset);
        auto* replacement = static_cast<NativeGaragePaintPreset*>(colors.allocator->methods->reallocate(
            colors.allocator, colors.entries, bytes));
        if (!replacement) throw std::bad_alloc();
        colors.entries = replacement;
        colors.capacity = colors.allocator->methods->blockSize(colors.allocator, replacement) /
            sizeof(NativeGaragePaintPreset);
        if (colors.capacity < count)
            throw resources::ResourceError("CarPaint allocator returned an undersized native table");
    }
    colors.count = count;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto* paint = source.GetBlock(index); // 00686c5c, insertion order
        if (!paint) throw resources::ResourceError("CarPaint palette contains a missing paint block");
        auto& preset = colors.entries[index];
        // Native 0055c2a2 passes opaque black; the three material getters pass
        // transparent black. These are the original defaults for absent keys.
        preset.packedColor = packedColor(paint->GetColor("color", {0, 0, 0, 255}));
        const auto* material = paint->GetBlockByName("material"); // first match
        preset.minimumReflect = floatColor(material ? material->GetColor("min_reflect", {}) : foundation::Color32{});
        preset.maximumReflect = floatColor(material ? material->GetColor("max_reflect", {}) : foundation::Color32{});
        preset.specularColor = floatColor(material ? material->GetColor("specular_color", {}) : foundation::Color32{});
    }
}
}

struct GameProcessPaletteResources::State final : resources::GameResourceFactory {
    resources::GameResources& resources;
    NativeScoreAllocator& allocator;
    std::vector<std::unique_ptr<PaletteData>> data;
    std::vector<std::unique_ptr<PaletteInstance>> instances;

    State(resources::GameResources& owner, NativeScoreAllocator& memory)
        : resources(owner), allocator(memory) {
        if (!memory.methods || !memory.methods->reallocate || !memory.methods->blockSize || !memory.methods->release)
            throw std::logic_error("CarPaint native score allocator is not composed");
    }
    std::uint32_t ClassId() override { return paletteClassId; }
    const char* ClassName() override { return "CarPaint"; } // 0055c508, 009dc814
    PaletteData* FindData(std::int32_t id) {
        for (const auto& entry : data) if (entry->canonicalId == id) return entry.get();
        return nullptr;
    }
    PaletteInstance* FindId(std::int32_t id) {
        for (const auto& entry : instances) if (entry->resourceId == id) return entry.get();
        return nullptr;
    }
    PaletteInstance* FindHandle(resources::ResourceHandle handle) {
        for (const auto& entry : instances) if (entry->Handle() == handle) return entry.get();
        return nullptr;
    }
    resources::ResourceHandle Acquire(std::int32_t id) override { // 0054ed08
        if (!FindId(id)) resources.EnsureLoaded(id);
        auto* entry = FindId(id);
        if (!entry) return 0;
        ++entry->references; // 00551e1c, native unsigned wrap
        return entry->Handle();
    }
    void AddReference(resources::ResourceHandle handle) override { // 00551e1c
        if (auto* entry = FindHandle(handle)) ++entry->references;
    }
    void Drop(PaletteInstance* entry) {
        if (!entry) return;
        if (entry->references) --entry->references;
        else (void)resources.ResourceName(entry->resourceId); // native diagnostic
    }
    void Release(resources::ResourceHandle handle) override { Drop(FindHandle(handle)); } // 0054fb24
    void ReleaseId(std::int32_t id) override { Drop(FindId(id)); } // 0054f9a8
    void FreeUnused() override { // 0054fca8, shared class data released at zero
        for (auto remaining = instances.size(); remaining; --remaining) {
            const auto index = remaining - 1;
            auto& instance = *instances[index];
            if (instance.references) continue;
            auto* source = instance.data;
            if (--source->instances == 0) {
                const auto found = std::find_if(data.begin(), data.end(),
                    [source](const auto& entry) { return entry.get() == source; });
                if (found != data.end()) data.erase(found);
            }
            instances.erase(instances.begin() + index);
        }
    }
    void ReadResourceData(std::int32_t id, resources::ResourcePackInput& input) override { // 0054ff64
        if (FindData(id)) return;
        auto source = std::make_unique<PaletteData>(id);
        // 005460a4 -> 00682960. Shipped Paints.grp uses BLK 1.1; its existing
        // recovered decoder consumes the declared block and leaves the footer.
        // Invalid input propagates a real error, never a synthetic empty palette.
        source->block.LoadBinary(input);
        std::uint32_t footer;
        input.Read(&footer, sizeof footer); // 00550124..00550130
        if (footer != paletteClassId)
            throw resources::ResourceError("Invalid CarPaint resource " + resources.ResourceName(id) + " class footer");
        data.push_back(std::move(source));
    }
    void CreateResource(std::int32_t id, std::int32_t canonicalId,
        const std::int32_t*, std::int32_t) override { // 00550198 -> 0055c094
        if (FindId(id)) return;
        auto* source = FindData(canonicalId);
        if (!source) {
            (void)resources.ResourceName(canonicalId); // original returns absent
            return;
        }
        auto instance = std::make_unique<PaletteInstance>(id, *source, allocator);
        createPalette(*instance);
        instances.push_back(std::move(instance));
        ++source->instances;
    }
    void Shutdown() noexcept {
        // Forced factory teardown, after every borrowed garage view is gone.
        instances.clear();
        data.clear();
    }
};

GameProcessPaletteResources::GameProcessPaletteResources(resources::GameResources& resources,
    NativeScoreAllocator& allocator) : state_(std::make_unique<State>(resources, allocator)) {}
GameProcessPaletteResources::~GameProcessPaletteResources() { Shutdown(); }
void GameProcessPaletteResources::Register() { state_->resources.RegisterFactory(state_.get()); }
resources::GameResourceFactory& GameProcessPaletteResources::Factory() noexcept { return *state_; }
void GameProcessPaletteResources::FreeUnused() { state_->FreeUnused(); }
void GameProcessPaletteResources::Shutdown() noexcept { if (state_) state_->Shutdown(); }
}
