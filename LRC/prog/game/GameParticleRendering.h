#pragma once

#include "integration/GameNativeShaderBuffer.h"
#include "integration/GameShaderMaterialSource.h"
#include "Shaders/MaterialElement.h"
#include "recovery/foundation_lifecycle.h"
#include <new>
#include <stdexcept>
#include <string>
#include <utility>
#include <type_traits>

namespace lrc::game::particle {
using Channel = dagor_native::shaders::ShaderVertexChannel;

template<class T>
inline void release(T*& resource) {
    if (auto* object = std::exchange(resource, nullptr)) {
        if constexpr (std::is_same_v<T, NativeGameShaderMaterial>) ReleaseGameShaderMaterial(object);
        else if constexpr (std::is_same_v<T, NativeGameShaderElement>) ReleaseGameShaderElement(object);
        else DestroyNativeShaderBuffer(object, 1);
    }
}

template<class T>
inline void registerSlot(const foundation::LifecycleExitRegistration& exits, T*& slot) {
    slot = nullptr;
    exits.add(exits.context, [](void* value) { release(*static_cast<T**>(value)); }, &slot);
}

template<class T>
inline void registerTable(const foundation::LifecycleExitRegistration& exits,
                          ScoreNativeTable<T>& table, NativeScoreAllocator* heap) {
    table.initialize(heap);
    exits.add(exits.context, [](void* value) { static_cast<ScoreNativeTable<T>*>(value)->release(); }, &table);
}

// Reuse the material description when a pass needs more than one shader.
class MaterialSource {
    NativeGameMaterialSource* source;
public:
    MaterialSource() {
        auto* heap = lrc_score_host::requiredScoreAllocator();
        auto* memory = static_cast<NativeGameMaterialSource*>(
            heap->methods->allocate(heap, sizeof(NativeGameMaterialSource)));
        if (!memory) throw std::bad_alloc();
        try {
            source = ConstructGameMaterialSource(memory);
        } catch (...) {
            lrc_score_host::releaseAnyMemory(memory);
            throw;
        }
    }
    MaterialSource(const MaterialSource&) = delete;
    MaterialSource& operator=(const MaterialSource&) = delete;
    ~MaterialSource() { ReleaseGameMaterialSource(source); }
    void create(NativeGameShaderMaterial*& output, const char* name) {
        SetGameMaterialShaderClass(source, nullptr, name);
        auto* material = CreateGameShaderMaterial(source, 0);
        if (!material) throw std::runtime_error(std::string("Missing particle shader ") + name);
        AddGameShaderMaterialReference(material);
        release(output);
        output = material;
    }
};

inline void createElement(NativeGameShaderElement*& output, NativeGameShaderMaterial* material,
                          Channel (&channels)[3]) {
    if (!(MatchGameShaderMaterialChannels(material, nullptr, nullptr, channels, 3) & 0xff))
        throw std::runtime_error("Invalid channels for particle shader");
    auto* element = AcquireGameShaderMaterialElement(material, nullptr, nullptr, nullptr, nullptr);
    if (!element) throw std::runtime_error("Missing particle shader element");
    AddGameShaderElementReference(element);
    release(output);
    output = element;
}

inline void createBuffer(NativeGameShaderBuffer*& output, NativeGameShaderElement* element,
                         Channel (&channels)[3], int vertices, int faces) {
    auto* heap = lrc_score_host::temporaryAllocator;
    if (!heap) throw std::bad_alloc();
    auto* memory = heap->methods->allocate(heap, sizeof(NativeGameShaderBuffer));
    if (!memory) throw std::bad_alloc();
    auto* buffer = new (memory) NativeGameShaderBuffer{};
    try {
        ConstructNativeShaderBuffer(buffer, channels, 3, vertices, faces);
        SetNativeShaderBufferElement(buffer, element);
    } catch (...) {
        DestroyNativeShaderBuffer(buffer, 1);
        throw;
    }
    release(output);
    output = buffer;
}

inline void setTexture(resources::ManagedTextureManager& textures, NativeGameShaderMaterial* material,
                       int variable, int& id, const char* name) {
    id = resources::RegisterManagedTextureName(textures, name);
    if (material) SetGameShaderMaterialTexture(material, nullptr, variable, id);
}
} // namespace lrc::game::particle
