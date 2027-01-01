#include "GameLensFlares.h"
#include "GameSceneFlareServices.h"
#include <array>
#include <memory>
#include <utility>

namespace lrc::game::lens {
namespace {
struct Samples {
    std::array<float, 4> history{};
    std::vector<Vector> points;
    std::vector<Sprite> images;
};

void releaseQueries(Driver* driver, Flare* entries, int count) {
    if (!driver || !entries) return;
    for (int i = 0; i < count; ++i) {
        auto& flare = entries[i];
        if (flare.query)
            dx::Methods(*driver).ExecuteDriverCommand(driver, 6, &flare.query, nullptr, nullptr);
        flare.pending = 0;
    }
}

// One owner per FLAR list. Batch is also the renderer passed to the existing
// additional-geometry pass. Never publish a half-filled scene to the renderer.
struct Resources final : Batch {
    resources::ManagedTextureManager& textures;
    Driver*& currentDriver;
    Definitions definitions;
    std::vector<Flare> entries;
    std::vector<Light> lights;
    std::vector<Samples> storage;
    std::vector<int> acquired;

    Resources(Definitions data, resources::ManagedTextureManager& manager, Driver*& driver)
        : Batch{}, textures(manager), currentDriver(driver), definitions(std::move(data)),
          entries(definitions.size()), lights(entries.size()), storage(entries.size()) {}
    ~Resources() {
        releaseQueries(currentDriver, entries.data(), static_cast<int>(entries.size()));
        if (mapped && vertices) buffers().Unlock(vertices);
        if (vertices) dx::ReleaseBufferResource(vertices);
        if (indices) dx::ReleaseBufferResource(indices);
        for (auto id : acquired) resources::ReleaseManagedTexture(textures, id, 0);
    }
    void bindImage(Sprite& sprite, const Image& spec) {
        auto id = spec.textureId;
        if (!spec.textureName.empty())
            id = resources::RegisterManagedTextureName(textures, spec.textureName.c_str());
        if (id < 0) throw std::runtime_error("Cannot register lens flare texture");
        const auto texture = resources::AcquireManagedTexture(textures, id, 0);
        if (!texture) throw std::runtime_error("Cannot acquire lens flare texture");
        acquired.push_back(id); // all slots reserved before the first acquire
        sprite.texture = reinterpret_cast<dx::TextureResourceRecord*>(texture);
        sprite.reserved = id;
        sprite.color = spec.color;
        sprite.distance = spec.offset;
        sprite.radius = spec.scale;
        sprite.quad[0].v = 1;
        sprite.quad[1].u = sprite.quad[1].v = 1;
        sprite.quad[2].u = 1;
    }
    void create() {
        auto* driver = currentDriver;
        if (!driver) throw std::logic_error("Lens flares require an active driver");
        for (const auto& def : definitions) capacity += 1 + static_cast<int>(def.reflections.size());
        acquired.reserve(capacity);
        for (std::size_t i = 0; i < entries.size(); ++i) {
            const auto& def = definitions[i];
            auto& data = storage[i];
            auto& light = lights[i];
            auto& flare = entries[i];
            flare.light = &light;
            light.definition = &def;
            light.position = def.position;
            light.visibility = def.visibility;
            light.radius = def.radius;
            light.strength = def.brightness;
            light.gain = def.gain;
            light.rings = def.rings;
            light.segments = def.segments;
            data.points.resize(def.rings * def.segments);
            light.sampleArea = light.pointCapacity = static_cast<int>(data.points.size());
            light.points = data.points.data();
            light.samples = data.history.data();
            light.capacity = static_cast<int>(data.history.size());
            bindImage(light.sprite, def.source);
            data.images.resize(def.reflections.size());
            for (std::size_t j = 0; j < data.images.size(); ++j)
                bindImage(data.images[j], def.reflections[j]);
            flare.count = flare.capacity = static_cast<int>(data.images.size());
            flare.sprites = data.images.data();
        }
        format = 0x142;
        declaration = -1;
        limit = capacity * 4;
        const auto& api = dx::Methods(*driver);
        vertices = api.CreateVertexBuffer(driver, format, limit * sizeof(Vertex), 0x60);
        if (!vertices) throw std::runtime_error("Cannot create lens flare vertex buffer");
        indices = api.CreateIndexBuffer(driver, capacity * 6 * sizeof(std::uint16_t), 0);
        if (!indices) throw std::runtime_error("Cannot create lens flare index buffer");
        const auto& methods = *static_cast<const dx::IndexBufferMethods*>(indices->vtableIdentity);
        void* memory = nullptr;
        if (!methods.Lock16(indices, 0, 0, &memory, 4) || !memory)
            throw std::runtime_error("Cannot populate lens flare index buffer");
        auto* out = static_cast<std::uint16_t*>(memory);
        for (int i = 0; i < capacity; ++i)
            for (int corner : {0, 1, 2, 0, 2, 3}) *out++ = std::uint16_t(i * 4 + corner);
        if (!methods.Unlock(indices)) throw std::runtime_error("Cannot unlock lens flare index buffer");
    }
};
}

void ReleaseQueries() {
    releaseQueries(raceEditor.get<Driver*, 0x300c>(), raceRenderModules.get<Flare*, 0xf0>(),
                   raceRenderModules.get<int, 0xec>());
}

void ReleaseResources(std::int32_t& count, void*& renderer) {
    auto* batch = static_cast<Batch*>(std::exchange(renderer, nullptr));
    count = 0;
    raceRenderModules.get<int, 0xe8>() = 0;
    raceRenderModules.get<Flare*, 0xf0>() = nullptr;
    delete static_cast<Resources*>(batch);
}
void ReplaceResources(Definitions data, std::int32_t& count, void*& renderer) {
    if (data.empty()) {
        ReleaseResources(count, renderer);
        return;
    }
    auto& host = GameSceneFlareServices::Required();
    auto next = std::make_unique<Resources>(std::move(data), host.textures, host.state.driver);
    next->create();
    ReleaseResources(count, renderer);
    raceRenderModules.get<Flare*, 0xf0>() = next->entries.data();
    raceRenderModules.get<int, 0xe8>() = count = static_cast<int>(next->entries.size());
    renderer = static_cast<Batch*>(next.release());
}
}
