#include "GameMaterialDescriptionBindings.h"
#include "GameShaderMaterialBridge.h"
#include "recovery/foundation_ini.h"
#include "game/scoreholder_native.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
namespace shaders = dagor_native::shaders;
using Description = shaders::MaterialDescription;
using Value = shaders::MaterialStaticValue;
using lrc_score_host::scoreAllocator;
GameMaterialDescriptionServices* activeMaterialDescriptions;

void releaseParameters(Description& desc) {
    if (desc.staticValues) scoreAllocator->methods->release(scoreAllocator, desc.staticValues);
    desc.staticValues = nullptr;
    desc.staticValueCount = 0;
}
struct TemporaryMaterial {
    Description description{};
    ~TemporaryMaterial() { releaseParameters(description); }
};

template <class T> T readValue(const Value& value) {
    static_assert(sizeof(T) <= sizeof(Value));
    T decoded;
    std::memcpy(&decoded, value.words.data(), sizeof(decoded));
    return decoded;
}
template <class T> void writeValue(Value& value, const T& decoded) {
    static_assert(sizeof(T) <= sizeof(Value));
    std::memcpy(value.words.data(), &decoded, sizeof(decoded));
}

void loadParameters(Description& desc, const foundation::IniReader& ini) {
    const auto& variables = desc.shader->staticVariables;
    const auto count = variables.storage.count;
    releaseParameters(desc);
    if (!count) return;
    if (count < 0 || unsigned(count) > UINT32_MAX / sizeof(Value)) throw shaders::MaterialAllocationFailure();
    desc.staticValues =
        static_cast<Value*>(scoreAllocator->methods->allocate(scoreAllocator, count * sizeof(Value)));
    if (!desc.staticValues) throw shaders::MaterialAllocationFailure();
    desc.staticValueCount = count;
    for (int i = 0; i < count; ++i) {
        const auto& variable = variables[i];
        if (variable.dynamic) continue;
        auto& value = desc.staticValues[i];
        value = {};
        const auto& text = variable.name.storage;
        const auto* key = text.count && text.data ? reinterpret_cast<const char*>(text.data) : "";
        const auto& fallback = variable.defaultValue;
        switch (variable.type) {
        case shaders::ShaderGlobalType::Integer:
            writeValue(value, ini.GetInt(key, readValue<int>(fallback)));
            break;
        case shaders::ShaderGlobalType::Real:
            writeValue(value, ini.GetReal(key, readValue<float>(fallback)));
            break;
        case shaders::ShaderGlobalType::Vector:
            writeValue(value, ini.GetColor4(key, readValue<foundation::Vector4>(fallback)));
            break;
        case shaders::ShaderGlobalType::Texture:
            value.words[0] = fallback.words[0];
            break;
        }
    }
}
} // namespace
GameMaterialDescriptionServices::~GameMaterialDescriptionServices() {
    Deactivate();
}
void GameMaterialDescriptionServices::Activate() {
    if (activeMaterialDescriptions && activeMaterialDescriptions != this)
        throw std::logic_error("Another material-description owner is active");
    activeMaterialDescriptions = this;
}
void GameMaterialDescriptionServices::Deactivate() noexcept {
    if (activeMaterialDescriptions == this) activeMaterialDescriptions = nullptr;
}
GameMaterialDescriptionServices& GameMaterialDescriptionServices::Required() {
    if (!activeMaterialDescriptions)
        throw std::logic_error("Canonical material-description owners are required");
    return *activeMaterialDescriptions;
}

void __fastcall ConstructGameMaterialDescription(Description* desc, void*,
                                                 shaders::MaterialShaderClass* shader,
                                                 NativeGameMaterialSource* source,
                                                 std::uint8_t textureOption) {
    auto& owner = GameMaterialDescriptionServices::Required();
    desc->shader = shader;
    desc->descriptorFlags = 0xffff;
    desc->option8a = 3;
    desc->option8b = 0;
    for (int i = 0; i < 8; ++i) {
        const auto token = std::uint16_t(source->methods->textureToken(source, i));
        desc->textures[i] = resources::RegisterManagedTextureToken(owner.textures, token, textureOption != 0);
        const float option = source->methods->textureOption(source, i);
        std::memcpy(&desc->textureOptions[i], &option, sizeof(option));
    }
    if (source->methods->sourceType(source) == 3) {
        std::copy_n(source->parameterWords, desc->parameterWords.size(), desc->parameterWords.begin());
    } else {
        desc->parameterWords.fill(0);
        std::fill_n(desc->parameterWords.begin(), 12, 0x3f800000u);
    }

    std::string script = "[q]\r\n";
    if (source->script) script += source->script;
    foundation::IniReader ini;
    ini.LoadTextAndSelect(script.c_str(), "q");
    const auto* mode = ini.GetString("lighting", "");
    desc->option8c = !std::strcmp(mode, "lightmap") ? 1 : !std::strcmp(mode, "vltmap") ? 2 : 0;
    loadParameters(*desc, ini);
    desc->property90 = desc->option8c;
    if (source->sourceFlags & 0x20) desc->property90 |= 4;
    if (ini.GetBool("real_two_sided", false)) desc->property90 |= 8;
}

shaders::MaterialShaderClass* __fastcall FindGameMaterialShaderClass(const char* name) {
    return shaders::FindMaterialShaderClass(GameMaterialDescriptionServices::Required().classes, name);
}
NativeGameShaderMaterial* __fastcall CreateGameShaderMaterial(NativeGameMaterialSource* source,
                                                              std::uint8_t option) {
    if (!source) return nullptr;
    auto* shader = FindGameMaterialShaderClass(source->methods->shaderClass(source));
    if (!shader) return nullptr;
    TemporaryMaterial temp;
    ConstructGameMaterialDescription(&temp.description, nullptr, shader, source, option);
    auto* storage = scoreAllocator->methods->allocate(scoreAllocator, sizeof(NativeGameShaderMaterial));
    if (!storage) return nullptr;
    try {
        return ConstructGameShaderMaterialAt(storage, nullptr, &temp.description);
    } catch (...) {
        GameMaterialDescriptionServices::Required().foundation.ReleaseAnyMemory(storage);
        throw;
    }
}
} // namespace lrc::game
