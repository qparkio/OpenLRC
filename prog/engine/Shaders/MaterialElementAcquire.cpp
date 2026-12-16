#include "MaterialElementAcquire.h"

namespace dagor_native::shaders {
namespace {

class TemporaryElementOwner {
public:
    explicit TemporaryElementOwner(lrc::foundation::DObject* value) : value_(value) {
        if (value_)
            value_->AddRef();
    }

    ~TemporaryElementOwner() noexcept(false) {
        Reset();
    }

    void Reset() {
        auto* released = value_;
        value_ = nullptr;
        if (released)
            released->Release();
    }

private:
    lrc::foundation::DObject* value_;
};

} // namespace

lrc::foundation::DObject* AcquireMaterialElement(
    MaterialElementAcquireRuntime& runtime, ShaderMaterial& material,
    const ShaderValueTable<MaterialVariantOverride>* overrides, const void* unused,
    MaterialElementProgress* progress) {
    auto* variant = SelectMaterialVariant(runtime.variants, runtime.names, material, overrides);
    if (!variant || variant->codeId < 0)
        return nullptr;

    const auto codeId = variant->codeId;
    auto** capturedSlots = reinterpret_cast<lrc::foundation::DObject**>(material.elements.storage.data);
    if (capturedSlots[codeId])
        return capturedSlots[codeId];

    auto* created = ConstructOwnedMaterialElementByCodeId(
        runtime.memory, runtime.elements, codeId, material, unused, progress);
    TemporaryElementOwner temporary(created);

    auto* previous = capturedSlots[codeId];
    capturedSlots[codeId] = created;
    if (created)
        created->AddRef();
    if (previous)
        previous->Release();

    temporary.Reset();
    return material.elements[codeId];
}

} // namespace dagor_native::shaders
