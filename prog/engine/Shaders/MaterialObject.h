#pragma once
#include "../recovery/foundation_dobject.h"
#include "MaterialDescription.h"

namespace dagor_native::shaders {
    // Initialize a fresh descriptor and own a separate copy of the static values.
    void CopyMaterialDescription(MaterialDescription&, const MaterialDescription&,
                                 lrc::foundation::ContainerAllocator&);
    struct MaterialObjectRuntime {
        lrc::foundation::DObjectRegistry &objects;
        MaterialLoadRuntime &materials;
        ShaderVariantProgramRuntime &variants;
    };

    // Semantic DObject integration, not a replacement native vtable. The original
    // object is 0xC4 bytes: DObject +00, description +0C, element owners +A8,
    // propertyB8 +B8, cachedElementIndex +BC, variant state +C0. The host DObject
    // keeps its explicit registry reference and therefore has a different ABI.
    class ShaderMaterial final : public lrc::foundation::DObject {
      public:
        ShaderMaterial(MaterialObjectRuntime &, const MaterialDescription &); // 00650EF4
        ~ShaderMaterial() noexcept(false) override; // 00650238 ownership + DObject destruction
        const char *ClassName() const override;     // 0065060C

        MaterialDescription description;
        ShaderPointerTable<lrc::foundation::DObject> elements;
        std::uint32_t propertyB8;
        std::int32_t cachedElementIndex;
        ShaderVariantState *variantState;

      private:
        void ReleaseOwnedFields();
        MaterialObjectRuntime &runtime_;
    };
} // namespace dagor_native::shaders
