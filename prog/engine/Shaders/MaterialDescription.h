#pragma once
#include "../include/native_shader_variant_state.h"
#include <array>

namespace dagor_native::shaders {
    struct MaterialElementCode;
    struct MaterialStaticVariable;
    // Observed fields used by the material readers. Class loading and the pointed
    // code/variable records remain separate work; their layout is not guessed.
    struct MaterialShaderClass {
        ShaderVariantProgram variants;                            // +00..37
        ShaderPointerTable<MaterialElementCode> elementCodes;     // +38
        ShaderValueTable<MaterialStaticVariable> staticVariables; // +48
        ShaderGlobalText name;                                    // +58
    };
    struct MaterialStaticValue {
        std::array<std::uint32_t, 4> words;
    };
    struct MaterialDescription {
        MaterialShaderClass *shader;                  // +00, borrowed
        std::array<std::uint32_t, 17> parameterWords; // +04..47, serialized words
        std::array<std::int32_t, 8> textures;         // +48..67, resolved handles
        std::array<std::uint32_t, 8> textureOptions;  // +68..87
        std::uint16_t descriptorFlags;                // +88
        std::uint8_t option8a, option8b, option8c;    // three distinct byte fields
        std::uint8_t untouchedPadding[3];             // +8d..8f, never serialized
        std::uint32_t property90;                     // +90; meaning not yet proved
        MaterialStaticValue *staticValues;            // +94, owned in current array allocator
        std::int32_t staticValueCount;                // +98
    };

    class MaterialDiagnostics {
      public:
        virtual ~MaterialDiagnostics() = default;
        virtual void SetContext(const char *, std::int32_t) = 0;
        virtual void MissingDefault(const char *) = 0;
        virtual void StaticCountMismatch(const char *loading, const char *shader,
                                         std::int32_t firstCount, std::int32_t secondCount) = 0;
    };
    class MaterialEngineDiagnostics final : public MaterialDiagnostics {
      public:
        explicit MaterialEngineDiagnostics(lrc::foundation::EngineDiagnostics &value)
            : value_(value) {
        }
        void SetContext(const char *, std::int32_t) override;
        void MissingDefault(const char *) override;
        void StaticCountMismatch(const char *, const char *, std::int32_t, std::int32_t) override;

      private:
        lrc::foundation::EngineDiagnostics &value_;
    };
    struct MaterialClassRegistry {
        ShaderPointerTable<MaterialShaderClass> &classes; // relocated 009351C8
        ShaderGlobalText &defaultClass;                   // relocated 00934954, getter0065490C
        MaterialDiagnostics &diagnostics;
    };
    class MaterialTextureResolver {
      public:
        virtual ~MaterialTextureResolver() = default;
        virtual std::int32_t Resolve(std::int32_t serialized) = 0; // supplied object slot+00
    };
    class MaterialInput : public lrc::foundation::ByteInput {
      public:
        virtual std::int32_t Position() = 0; // native stream slot+0C, used by load exception
    };
    struct MaterialLoadRuntime {
        MaterialClassRegistry &classes;
        lrc::foundation::ContainerAllocator *&arrays;  // current009B6A30, not a captured owner
        lrc::foundation::ContainerAllocator *&strings; // current009B6A34
        void *fallbackContext;
        lrc::foundation::ContainerAllocator *(*fallbackStrings)(void *); // 007A7E50
        const char *&loadingName; // relocated00934FD0, getter00664F94
    };
    class MaterialAllocationFailure final : public std::runtime_error {
      public:
        MaterialAllocationFailure()
            : std::runtime_error(
                  "native material reader reaches invalid storage after allocation failure") {
        }
    };
    class MaterialLoadError final : public lrc::foundation::StreamError {
      public:
        explicit MaterialLoadError(std::int32_t position)
            : StreamError("material static-variable count mismatch"), position(position) {
        }
        const std::int32_t position;
        static constexpr std::int32_t sourceLine = 0x1cd;
    };
    MaterialShaderClass *FindMaterialShaderClass(MaterialClassRegistry &, const char *); // 00671F04
    bool LoadMaterialDescription(MaterialLoadRuntime &, MaterialDescription &, MaterialInput &,
                                 MaterialTextureResolver &); // 006514A4
    bool EqualMaterialDescriptions(const MaterialDescription &,
                                   const MaterialDescription &);                   // 006518A4
    void DestroyMaterialDescription(MaterialLoadRuntime &, MaterialDescription &); // 00650410

#if UINTPTR_MAX == 0xffffffffu
    static_assert(sizeof(MaterialShaderClass) == 0x68 &&
                  offsetof(MaterialShaderClass, name) == 0x58);
    static_assert(offsetof(MaterialShaderClass, elementCodes) == 0x38 &&
                  offsetof(MaterialShaderClass, staticVariables) == 0x48);
    static_assert(sizeof(MaterialDescription) == 0x9c &&
                  offsetof(MaterialDescription, staticValues) == 0x94);
    static_assert(offsetof(MaterialDescription, textures) == 0x48 &&
                  offsetof(MaterialDescription, descriptorFlags) == 0x88);
#endif
} // namespace dagor_native::shaders
