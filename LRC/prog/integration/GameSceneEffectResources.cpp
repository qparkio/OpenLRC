#include "GameEffectPlugins.h"
#include "GameProcessSceneLoadingEngine.h"
#include "GameProcessActorEngine.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessTextureResources.h"
#include "GameNativeShaderBuffer.h"
#include "GameShaderMaterialSource.h"
#include "GameFoundationBridge.h"
#include "Shaders/MaterialElement.h"
#include <array>
#include <new>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
namespace sh = dagor_native::shaders;
using Channel = physics::CollisionFxChannel;

std::vector<sh::ShaderVertexChannel> convertChannels(const Channel* input, int count) {
    if (!input || count <= 0) throw std::invalid_argument("Missing collision FX channels");
    std::vector<sh::ShaderVertexChannel> output(count);
    for (int n = 0; n < count; ++n) {
        const auto& c = input[n];
        output[n] = {{c.stream | (std::uint32_t(c.type) << 16), c.usage, c.index}};
    }
    return output;
}

struct ShaderSlot {
    NativeGameShaderMaterial* material = nullptr;
    NativeGameShaderElement* element = nullptr;
    void release() {
        if (element) ReleaseGameShaderElement(element);
        element = nullptr;
        if (material) ReleaseGameShaderMaterial(material);
        material = nullptr;
    }
};
}

struct GameSceneEffectResources::Impl final : physics::CollisionFxRenderHost {
    GameProcessTextureResources& textures;
    GameProcessActorEngine& actors;
    GameProcessCarModelVisual& models;
    GameProcessShaderLibrary& library;
    resources::GameResources& owner;
    resources::DefaultResourceFactories factories;
    physics::CollisionFxInterface effects;
    std::array<ShaderSlot, 3> slots{};

    Impl(resources::GameResources& resources, GameProcessTextureResources& t,
         GameProcessActorEngine& a, GameProcessCarModelVisual& m, GameProcessShaderLibrary& shaders)
        : textures(t), actors(a), models(m), library(shaders),
          owner(resources), factories(resources, t.Factory()), effects(*this) {}

    physics::CollisionFxBuffer CreateBuffer(const Channel* input, int count, int vertices, int faces) override {
        const auto channels = convertChannels(input, count);
        auto* allocator = GameFoundationBridge::Required().RequiredScoreAllocator();
        auto* memory = allocator->methods->allocate(allocator, sizeof(NativeGameShaderBuffer));
        if (!memory) throw std::bad_alloc();
        auto* buffer = new (memory) NativeGameShaderBuffer{};
        try {
            ConstructNativeShaderBuffer(buffer, channels.data(), count, vertices, faces);
            if (!buffer->vertices || !buffer->vertices->resource || !buffer->indices || !buffer->indices->resource)
                throw std::runtime_error("Cannot create collision effect buffers");
        } catch (...) {
            DestroyNativeShaderBuffer(buffer, 1);
            throw;
        }
        return reinterpret_cast<std::uintptr_t>(buffer);
    }
    void DestroyBuffer(physics::CollisionFxBuffer handle) override {
        DestroyNativeShaderBuffer(reinterpret_cast<NativeGameShaderBuffer*>(handle), 1);
    }
    int FindShaderVariable(const char* name) override {
        return sh::FindMaterialShaderName(library.Names(), name);
    }
    void PrepareShader(int index, const char* name, const Channel* input, int count, const char*) override {
        auto& slot = slots.at(index);
        const auto channels = convertChannels(input, count);
        auto* allocator = GameFoundationBridge::Required().RequiredDefaultAllocator();
        auto* memory = allocator->methods->allocate(allocator, sizeof(NativeGameMaterialSource));
        if (!memory) throw std::bad_alloc();
        struct Source {
            NativeGameMaterialSource* value;
            ~Source() { ReleaseGameMaterialSource(value); }
        } source{ConstructGameMaterialSource(static_cast<NativeGameMaterialSource*>(memory))};
        SetGameMaterialShaderClass(source.value, nullptr, name);
        auto* material = CreateGameShaderMaterial(source.value, 0);
        if (!material) throw std::runtime_error(std::string("Missing shader ") + name);
        AddGameShaderMaterialReference(material);
        slot.release();
        slot.material = material;
        if (!(MatchGameShaderMaterialChannels(material, nullptr, nullptr, channels.data(), count) & 0xffu))
            throw std::runtime_error(std::string("Incompatible channels for ") + name);
        auto* element = AcquireGameShaderMaterialElement(material, nullptr, nullptr, nullptr, nullptr);
        if (!element) throw std::runtime_error(std::string("Missing shader element ") + name);
        AddGameShaderElementReference(element);
        slot.element = element;
    }
    void ReleaseShader(int index) override { slots.at(index).release(); }
};

GameSceneEffectResources::GameSceneEffectResources(resources::GameResources& resources,
    GameProcessTextureResources& textures, GameProcessActorEngine& actors,
    GameProcessCarModelVisual& models, GameProcessShaderLibrary& library)
    : impl_(std::make_unique<Impl>(resources, textures, actors, models, library)),
      plugins_(std::make_unique<GameEffectPlugins>(*this)) {}
GameSceneEffectResources::~GameSceneEffectResources() = default;

GameEffectPlugins& GameSceneEffectResources::Plugins() noexcept { return *plugins_; }
resources::GameResources& GameSceneEffectResources::Resources() noexcept { return impl_->owner; }
void GameSceneEffectResources::SelectShader(int index) {
    auto* buffer = reinterpret_cast<NativeGameShaderBuffer*>(impl_->effects.Buffer());
    if (buffer) SetNativeShaderBufferElement(buffer, impl_->slots.at(index).element);
}
void GameSceneEffectResources::SetTexture(int index, int textureId) {
    auto* material = impl_->slots.at(index).material;
    if (material) SetGameShaderMaterialTexture(material, nullptr, impl_->effects.TextureVariable(), textureId);
}
void GameSceneEffectResources::Shutdown() {
    plugins_->Clear();
    impl_->effects.Shutdown();
}
void GameSceneEffectResources::RegisterBuiltinEffects() {
    impl_->actors.RegisterSceneResourceFactories(impl_->models, impl_->textures);
}
resources::DefaultResourceFactories& GameSceneEffectResources::Factories() noexcept {
    return impl_->factories;
}
physics::CollisionFxInterface& GameSceneEffectResources::CollisionEffects() noexcept {
    return impl_->effects;
}
}
