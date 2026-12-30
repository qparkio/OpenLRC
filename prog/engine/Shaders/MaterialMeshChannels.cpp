#include "MaterialMeshChannels.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
// Original code+4C is a 16-byte channel table. Keep the stable code structure
// unchanged; copy its header into a typed view rather than aliasing its words.
ShaderValueTable<MaterialMeshChannel> Channels(const MaterialElementCode& code) {
    ShaderValueTable<MaterialMeshChannel> result;
    static_assert(sizeof(result) == sizeof(code.unattributed4c));
    std::memcpy(&result, code.unattributed4c, sizeof(result));
    return result;
}
float Real(std::uint32_t word) {
    float value;
    std::memcpy(&value, &word, 4);
    return value;
}
} // namespace
std::int32_t FindMaterialVariantParameter(const ShaderVariantProgram& program, std::uint8_t source,
                                          std::int8_t index) {
    for (std::int32_t i = 0; i < program.parameters.storage.count; ++i) {
        const auto& parameter = program.parameters[i];
        if (static_cast<std::uint8_t>(parameter.source) == source && parameter.index == index) return i;
    }
    return -1;
}
ShaderVariantCode* SelectMaterialVariant(ShaderVariantValueRuntime& runtime, const ShaderNameRegistry& names,
                                         MaterialVariantView material,
                                         const ShaderValueTable<MaterialVariantOverride>* overrides) {
    if (!material.description.shader || !material.variantState) return nullptr;
    auto& program = material.description.shader->variants;
    if (program.parameters.storage.count > material.variantState->bytes.count)
        throw MaterialAllocationFailure();
    for (std::int32_t i = 0; i < program.parameters.storage.count; ++i) {
        const auto& parameter = program.parameters[i];
        float value;
        if (parameter.source == ShaderVariantParameterSource::LocalInterval) {
            const auto& name = parameter.interval->name;
            const auto id =
                FindMaterialShaderName(names, name.storage.data && name.storage.count > 0
                                                  ? reinterpret_cast<const char*>(name.storage.data)
                                                  : "");
            if (id == -1) continue;
            const auto index = FindMaterialStaticVariable(*material.description.shader, id);
            if (index < 0 || index >= material.description.staticValueCount) continue;
            const auto type = material.description.shader->staticVariables[index].type;
            const auto word = material.description.staticValues[index].words[0];
            switch (type) {
            case ShaderGlobalType::Integer:
                value = static_cast<float>(static_cast<std::int32_t>(word));
                break;
            case ShaderGlobalType::Real:
                value = Real(word);
                break;
            case ShaderGlobalType::Texture:
                value = static_cast<std::int32_t>(word) != -1 ? 1.0f : 0.0f;
                break;
            default:
                continue;
            }
        } else if (parameter.source == ShaderVariantParameterSource::Builtin) {
            std::int32_t integer;
            switch (parameter.index) {
            case 5:
                integer = material.description.property90 & 4;
                break;
            case 6:
                integer = material.description.property90 & 8;
                break;
            case 4:
                integer = material.description.option8c;
                break;
            default:
                integer = static_cast<std::int8_t>(NormalizeShaderVariantValue(runtime, program, i, 0.0f));
                break;
            }
            if (integer < 0) continue;
            value = static_cast<float>(integer);
        } else
            continue;
        auto& state = *material.variantState;
        reinterpret_cast<std::uint8_t*>(state.bytes.data)[i] =
            static_cast<std::uint8_t>(NormalizeShaderVariantValue(runtime, *state.owner, i, value));
    }
    if (overrides)
        for (std::int32_t i = 0; i < overrides->storage.count; ++i) {
            const auto& entry = (*overrides)[i];
            auto& state = *material.variantState;
            const auto index = FindMaterialVariantParameter(
                *state.owner, static_cast<std::uint8_t>(entry.source), entry.index);
            if (index >= 0 && index < state.bytes.count)
                reinterpret_cast<std::uint8_t*>(state.bytes.data)[index] = static_cast<std::uint8_t>(
                    NormalizeShaderVariantValue(runtime, *state.owner, index, entry.value));
        }
    return FindShaderVariantCode(program, material.variantState->bytes);
}
bool EnumerateMaterialMeshChannels(ShaderVariantValueRuntime& runtime, const ShaderNameRegistry& names,
                                   MaterialVariantView material, MaterialMeshChannelConsumer& consumer,
                                   const ShaderValueTable<MaterialVariantOverride>* overrides,
                                   std::uint32_t& flags) {
    auto* variant = SelectMaterialVariant(runtime, names, material, overrides);
    if (!variant || variant->codeId < 0 ||
        variant->codeId >= material.description.shader->elementCodes.storage.count ||
        !material.description.shader->elementCodes[variant->codeId])
        return false;
    auto& code = *material.description.shader->elementCodes[variant->codeId];
    flags = code.unattributed8c;
    for (std::int32_t i = 0; i < Channels(code).storage.count; ++i) {
        const auto& channel = Channels(code)[i];
        const auto first = channel.words[0] == 4 ? material.description.option8a : channel.words[0];
        const auto second = channel.words[0] == 4 ? material.description.option8b : channel.words[1];
        consumer.Add(first, second, channel.words[2], channel.words[3], channel.words[4], channel.words[5]);
    }
    return true;
}
bool MatchMaterialMeshChannels(ShaderVariantValueRuntime& runtime, const ShaderNameRegistry& names,
                               MaterialVariantView material,
                               const ShaderValueTable<MaterialVariantOverride>* overrides,
                               const ShaderVertexChannel* supplied, std::int32_t count) {
    auto* variant = SelectMaterialVariant(runtime, names, material, overrides);
    if (!variant || variant->codeId < 0 ||
        variant->codeId >= material.description.shader->elementCodes.storage.count ||
        !material.description.shader->elementCodes[variant->codeId])
        return false;
    const auto channels = Channels(*material.description.shader->elementCodes[variant->codeId]);
    if (channels.storage.count != count) return false;
    for (std::int32_t i = 0; i < count; ++i)
        for (int word = 0; word < 3; ++word)
            if (supplied[i].words[word] != static_cast<std::uint32_t>(channels[i].words[word + 2]))
                return false;
    return true;
}
} // namespace dagor_native::shaders
