#include "MaterialObject.h"
#include <cstring>

namespace dagor_native::shaders {
    namespace {
        struct StateDispatch {
            ShaderVariantProgramRuntime *previous;
            explicit StateDispatch(ShaderVariantProgramRuntime &current)
                : previous(ActivateShaderVariantStateDispatch(&current)) {
            }
            ~StateDispatch() {
                ActivateShaderVariantStateDispatch(previous);
            }
        };
    } // namespace
    void CopyMaterialDescription(MaterialDescription& description, const MaterialDescription& source,
                                 lrc::foundation::ContainerAllocator& allocator) {
        description.shader = source.shader;
        description.parameterWords = source.parameterWords;
        description.textures = source.textures;
        description.textureOptions = source.textureOptions;
        description.descriptorFlags = source.descriptorFlags;
        description.option8a = source.option8a;
        description.option8b = source.option8b;
        description.option8c = source.option8c;
        description.property90 = source.property90;
        const auto count = source.staticValueCount;
        if (count < 0 || static_cast<std::uint32_t>(count) > 0x07ffffffu)
            throw MaterialAllocationFailure();
        description.staticValues = nullptr;
        description.staticValueCount = count;
        if (count > 0) {
            if (!source.staticValues) throw MaterialAllocationFailure();
            description.staticValues = static_cast<MaterialStaticValue *>(
                allocator.allocate(allocator.context, static_cast<std::uint32_t>(count) * 16));
            if (!description.staticValues)
                throw MaterialAllocationFailure();
            std::memcpy(description.staticValues, source.staticValues,
                        static_cast<std::uint32_t>(count) * 16);
        }
    }
    ShaderMaterial::ShaderMaterial(MaterialObjectRuntime &runtime,
                                   const MaterialDescription &source)
        : DObject(runtime.objects), runtime_(runtime) {
        description.staticValues = nullptr;
        description.staticValueCount = 0;
        elements.storage = {};
        elements.allocator = runtime.materials.arrays;
        propertyB8 = 0;
        cachedElementIndex = -1;
        variantState = nullptr;
        try {
            CopyMaterialDescription(description, source, *runtime.materials.arrays);
            if (!description.shader)
                throw std::invalid_argument("material requires a shader class");
            const auto slots = description.shader->elementCodes.storage.count;
            constexpr auto pointerBytes =
                static_cast<std::uint32_t>(sizeof(lrc::foundation::DObject *));
            if (slots < 0 || static_cast<std::uint32_t>(slots) > 0x7fffffffu / pointerBytes)
                throw MaterialAllocationFailure();
            if (slots > 0) {
                auto &allocator = *elements.allocator;
                auto *data = static_cast<unsigned char *>(allocator.reallocate(
                    allocator.context, nullptr, static_cast<std::uint32_t>(slots) * pointerBytes));
                const auto actual = allocator.getSize(allocator.context, data);
                // Native slot allocation failure retains the empty owner table.
                if (data) {
                    elements.storage = {static_cast<std::int32_t>(actual / pointerBytes), slots,
                                        data};
                    std::memset(data, 0, static_cast<std::uint32_t>(slots) * pointerBytes);
                }
            }
            auto *state = CreateShaderVariantState(runtime.variants, description.shader->variants,
                                                   1, runtime.materials.arrays);
            // A provider may re-enter through allocation and replace the old state.
            if (variantState && variantState != state) {
                StateDispatch dispatch(runtime.variants);
                variantState->methods->Delete(variantState, 1);
            }
            variantState = state;
        } catch (...) {
            ReleaseOwnedFields();
            throw;
        }
    }
    void ShaderMaterial::ReleaseOwnedFields() {
        if (variantState) {
            StateDispatch dispatch(runtime_.variants);
            variantState->methods->Delete(variantState, 1);
            variantState = nullptr; // after the virtual call, as in the original
        }
        for (std::int32_t i = 0; i < elements.storage.count; ++i) {
            auto *old = elements[i];
            elements[i] = nullptr;
            if (old)
                old->Release(); // the callback observes the already-empty slot
        }
        if (elements.storage.data)
            elements.allocator->release(elements.allocator->context, elements.storage.data);
        DestroyMaterialDescription(runtime_.materials, description);
    }
    ShaderMaterial::~ShaderMaterial() noexcept(false) {
        ReleaseOwnedFields();
    }
    const char *ShaderMaterial::ClassName() const {
        return "ShaderMaterial";
    }
} // namespace dagor_native::shaders
