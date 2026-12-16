#include "GuiCacheMaterialSelection.h"
#include "../Shaders/MaterialElement.h"

namespace lrc::gui {
namespace {

// Activated only after the initial AddRef completed. Native EH states 0/3
// clear these local slots before calling the nonvirtual Release helper.
template<class Object>
class TemporaryReference {
public:
    explicit TemporaryReference(Object* object) : object_(object) {}

    ~TemporaryReference() noexcept(false) {
        ClearAndRelease();
    }

    TemporaryReference(const TemporaryReference&) = delete;
    TemporaryReference& operator=(const TemporaryReference&) = delete;

    void ClearAndRelease() {
        auto* releasing = object_;
        object_ = nullptr;
        if (releasing) {
            releasing->Release();
        }
    }

private:
    Object* object_;
};

// The native description owner becomes active only after virtual +84 returns.
// Disarming precedes allocator free, so a throwing free cannot run it twice.
class DescriptionOwner {
public:
    explicit DescriptionOwner(GuiMaterialDescription& description)
        : description_(description) {}

    ~DescriptionOwner() noexcept(false) {
        ReleaseStorage();
    }

    DescriptionOwner(const DescriptionOwner&) = delete;
    DescriptionOwner& operator=(const DescriptionOwner&) = delete;

    void ReleaseStorage() {
        if (!active_) {
            return;
        }
        active_ = false;
        if (description_.text.data) {
            description_.allocator->release(description_.allocator->context,
                description_.text.data);
        }
    }

private:
    GuiMaterialDescription& description_;
    bool active_ = true;
};

} // namespace

void SelectGuiCacheMaterial(GuiCacheMaterialSelectionState state,
    const GuiCacheMaterialSelectionBindings& bindings,
    dagor_native::shaders::ShaderMaterial* requested) {
    if (state.material == requested) {
        return;
    }

    if (state.material && state.batches.count != 0) {
        for (std::int32_t index = 0; index < state.batches.count; ++index) {
            // This base is captured once; fields and material are reread.
            auto* batch = reinterpret_cast<GuiBatch*>(state.batches.data) + index;
            bindings.setInt(bindings.context, state.material,
                state.blendId, batch->key.blendMode);
            bindings.setTexture(bindings.context, state.material,
                state.textureId, batch->key.textureIndex);
            bindings.setInt(bindings.context, state.material,
                state.enabledId, batch->key.textureIndex != -1);
            bindings.flush(bindings.context, batch->geometry);
        }
        ResetGuiCacheUsage(state.batches, state.pools);
    }

    auto* temporary = requested;
    if (temporary) {
        temporary->AddRef();
    }
    TemporaryReference materialTemporary(temporary);
    auto* oldMaterial = state.material;
    state.material = temporary;
    if (temporary) {
        temporary->AddRef();
    }
    if (oldMaterial) {
        oldMaterial->Release();
    }
    materialTemporary.ClearAndRelease();

    if (!bindings.matchChannels(bindings.context, state.material, nullptr,
        reinterpret_cast<const dagor_native::shaders::ShaderVertexChannel*>(
            state.pools.channels.data), state.pools.channels.count)) {
        bindings.diagnostic(bindings.context, 0x009ee5b8, 169);
        GuiMaterialDescription description;
        // The cold path uses the original argument rather than current.
        bindings.describe(bindings.context, requested, description);
        DescriptionOwner descriptionOwner(description);
        const char* text = description.text.data && description.text.count > 0
            ? reinterpret_cast<const char*>(description.text.data) : "";
        bindings.fatal(bindings.context, 0x009ee5e4, text);
        descriptionOwner.ReleaseStorage();
    }

    auto* nextElement = bindings.acquireElement(bindings.context,
        state.material, nullptr, nullptr, nullptr);
    if (nextElement) {
        nextElement->AddRef();
    }
    TemporaryReference elementTemporary(nextElement);
    auto* oldElement = state.pools.element;
    state.pools.element = nextElement;
    if (nextElement) {
        nextElement->AddRef();
    }
    if (oldElement) {
        oldElement->Release();
    }
    elementTemporary.ClearAndRelease();

    for (std::int32_t index = 0;
        index < state.pools.geometry.pointers.count; ++index) {
        auto* geometry = reinterpret_cast<GuiCachedGeometry**>(
            state.pools.geometry.pointers.data)[index];
        bindings.setElement(bindings.context, geometry, state.pools.element);
    }
}

} // namespace lrc::gui
