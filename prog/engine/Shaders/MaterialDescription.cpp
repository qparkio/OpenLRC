#include "MaterialDescription.h"
#include <cstring>
#include <limits>

namespace dagor_native::shaders {
    namespace {
        constexpr const char *materialSource = "../..\\prog/engine/Shaders\\ScriptSMat.cpp";
        constexpr const char *classSource = "../..\\prog/engine/Shaders\\script.cpp";
        const char *Text(const ShaderGlobalText &value) {
            return value.storage.data && value.storage.count > 0
                       ? reinterpret_cast<const char *>(value.storage.data)
                       : "";
        }
        MaterialShaderClass *FindExact(MaterialClassRegistry &r, const char *name) {
            if (!name || !*name)
                return nullptr;
            for (std::int32_t i = 0; i < r.classes.storage.count; ++i) {
                auto *candidate = r.classes[i];
                if (candidate && std::strcmp(Text(candidate->name), name) == 0)
                    return candidate;
            }
            return nullptr;
        }
        std::uint32_t ClampMaterialWord(std::uint32_t word) {
            // Native x87 FCOM/FSTP retains NaNs (quieting signalling payloads), signed
            // zero and negative values. Only ordered values above 1e10 are replaced.
            constexpr std::uint32_t upperWord = 0x501502f9;
            if ((word & 0x7f800000u) == 0x7f800000u && (word & 0x007fffffu))
                return word | 0x00400000u;
            float value, upper;
            std::memcpy(&value, &word, 4);
            std::memcpy(&upper, &upperWord, 4);
            return value > upper ? upperWord : word;
        }
        struct TemporaryName {
            lrc::foundation::ContainerAllocator &allocator;
            void *data = nullptr;
            ~TemporaryName() {
                if (data)
                    allocator.release(allocator.context, data);
            }
        };
    } // namespace
    void MaterialEngineDiagnostics::SetContext(const char *source, std::int32_t line) {
        value_.SetContext(source, line);
    }
    void MaterialEngineDiagnostics::MissingDefault(const char *name) {
        value_.FatalWithShutdown("get_shader_class: default shader '%s' not found!\n", name);
    }
    void MaterialEngineDiagnostics::StaticCountMismatch(const char *loading, const char *shader,
                                                        std::int32_t first, std::int32_t second) {
        value_.FatalWithShutdown("loading %s\nillegal count of static variables: in sclass(%s) %d "
                                 "but loaded %d (shaders changed?)",
                                 loading, shader, first, second);
    }
    MaterialShaderClass *FindMaterialShaderClass(MaterialClassRegistry &r, const char *name) {
        if (auto *found = FindExact(r, name))
            return found;
        if (auto *found = FindExact(r, Text(r.defaultClass)))
            return found;
        r.diagnostics.SetContext(classSource, 0x15c);
        // Reload after SetContext: a returning provider may replace the default.
        r.diagnostics.MissingDefault(Text(r.defaultClass));
        return nullptr;
    }
    bool LoadMaterialDescription(MaterialLoadRuntime &r, MaterialDescription &result,
                                 MaterialInput &input, MaterialTextureResolver &textures) {
        auto *stringAllocator = r.strings;
        if (!stringAllocator) {
            if (!r.fallbackStrings)
                throw std::invalid_argument("material string allocator provider is missing");
            stringAllocator = r.fallbackStrings(r.fallbackContext);
        }
        if (!stringAllocator)
            throw MaterialAllocationFailure();
        TemporaryName name{*stringAllocator};
        std::uint32_t length = 0;
        input.Read(&length, 1);
        name.data = stringAllocator->reallocate(stringAllocator->context, nullptr, length + 1);
        stringAllocator->getSize(stringAllocator->context, name.data);
        if (!name.data)
            throw MaterialAllocationFailure();
        input.Read(name.data, static_cast<std::int32_t>(length));
        static_cast<char *>(name.data)[length] = 0;
        result.shader = FindMaterialShaderClass(r.classes, static_cast<const char *>(name.data));
        if (!result.shader)
            return false;
        input.Read(result.parameterWords.data(), 0x44);
        for (int i = 12; i < 16; ++i)
            result.parameterWords[i] = ClampMaterialWord(result.parameterWords[i]);
        for (auto &texture : result.textures) {
            std::int32_t serialized;
            input.Read(&serialized, 4);
            texture = textures.Resolve(serialized);
        }
        input.Read(result.textureOptions.data(), 0x20);
        input.Read(&result.descriptorFlags, 2);
        input.Read(&result.option8a, 1);
        input.Read(&result.option8b, 1);
        input.Read(&result.option8c, 1);
        input.Read(&result.property90, 4);
        std::int32_t count;
        input.Read(&count, 4);
        if (count != result.shader->staticVariables.storage.count) {
            r.classes.diagnostics.SetContext(materialSource, 0x1cb);
            // The original pushes the serialized count before the class count,
            // despite the human wording of its diagnostic format string.
            r.classes.diagnostics.StaticCountMismatch(r.loadingName, Text(result.shader->name),
                                                      count,
                                                      result.shader->staticVariables.storage.count);
            throw MaterialLoadError(input.Position());
        }
        if (result.staticValues)
            r.arrays->release(r.arrays->context, result.staticValues);
        result.staticValues = nullptr;
        result.staticValueCount = count;
        if (count < 0 || static_cast<std::uint32_t>(count) > 0x07ffffffu)
            throw MaterialAllocationFailure();
        if (count > 0)
            result.staticValues = static_cast<MaterialStaticValue *>(
                r.arrays->allocate(r.arrays->context, static_cast<std::uint32_t>(count) * 16));
        if (count) {
            if (!result.staticValues)
                throw MaterialAllocationFailure();
            input.Read(result.staticValues, count * 16);
        }
        return true;
    }
    bool EqualMaterialDescriptions(const MaterialDescription &a, const MaterialDescription &b) {
        if (a.shader != b.shader)
            return false;
        if (std::memcmp(a.parameterWords.data(), b.parameterWords.data(), 0x44) != 0)
            return false;
        if (std::memcmp(a.textures.data(), b.textures.data(), 0x20) != 0)
            return false;
        if (std::memcmp(a.textureOptions.data(), b.textureOptions.data(), 0x20) != 0)
            return false;
        if (a.descriptorFlags != b.descriptorFlags || a.option8a != b.option8a ||
            a.option8b != b.option8b || a.option8c != b.option8c || a.property90 != b.property90)
            return false;
        const auto bytes = std::uint32_t(a.staticValueCount) * 16u;
        if (bytes != std::uint32_t(b.staticValueCount) * 16u)
            return false;
        if (!bytes)
            return true;
        if (!a.staticValues || !b.staticValues)
            throw MaterialAllocationFailure();
        return std::memcmp(a.staticValues, b.staticValues, bytes) == 0;
    }
    void DestroyMaterialDescription(MaterialLoadRuntime &r, MaterialDescription &description) {
        if (description.staticValues)
            r.arrays->release(r.arrays->context, description.staticValues);
        description.staticValues = nullptr;
        description.staticValueCount = 0;
    }
} // namespace dagor_native::shaders
