#include "MaterialElementHostOwner.h"
#include <new>

namespace dagor_native::shaders {
namespace {

struct HostOwner {
    void* reservation;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
    alignas(ShaderElement) unsigned char storage[sizeof(ShaderElement)];
};

void DeleteOwnedElement(void* context, ShaderElement& element) {
    auto* owner = static_cast<HostOwner*>(context);

    // Original deleting wrapper 00665DE4 calls the destructor before global
    // delete 007A792C. If destruction throws, that delete is not reached.
    element.~ShaderElement();
    owner->globalDelete(owner->deleteContext, owner->reservation);
    delete owner;
}

ShaderElement* ConstructElement(
    MaterialElementHostMemory& memory, MaterialElementRuntime& runtime,
    MaterialElementCode* selectedCode, std::int32_t codeId, ShaderMaterial& material, const void* unused,
    MaterialElementProgress* progress) {
    auto* allocator = memory.permanent;
    void* reservation = allocator->allocate(allocator->context, 0x9c);
    if (!reservation)
        return nullptr;

    // This extra host allocation has no native analogue. Host exhaustion is an
    // adapter exception, never a fabricated failure of the native reservation.
    HostOwner* owner = nullptr;
    try {
        owner = new HostOwner;
    } catch (...) {
        memory.globalDelete(memory.deleteContext, reservation);
        throw;
    }
    owner->reservation = reservation;
    owner->deleteContext = memory.deleteContext;
    owner->globalDelete = memory.globalDelete;

    ShaderElement* element;
    try {
        auto& code = selectedCode ? *selectedCode : *material.description.shader->elementCodes[codeId];
        element = new (owner->storage) ShaderElement(runtime, code, material, unused, progress);
    } catch (...) {
        // Entry 0065286C state-0 unwind 008D05FB calls 00703408, which
        // forwards directly to global delete 007A792C for the reservation.
        memory.globalDelete(memory.deleteContext, reservation);
        delete owner;
        throw;
    }
    element->BindHostDeletion(owner, DeleteOwnedElement);
    return element;
}

} // namespace

ShaderElement* ConstructOwnedMaterialElement(
    MaterialElementHostMemory& memory, MaterialElementRuntime& runtime,
    MaterialElementCode& code, ShaderMaterial& material, const void* unused,
    MaterialElementProgress* progress) {
    return ConstructElement(memory, runtime, &code, 0, material, unused, progress);
}

ShaderElement* ConstructOwnedMaterialElementByCodeId(
    MaterialElementHostMemory& memory, MaterialElementRuntime& runtime,
    std::int32_t codeId, ShaderMaterial& material, const void* unused,
    MaterialElementProgress* progress) {
    return ConstructElement(memory, runtime, nullptr, codeId, material, unused, progress);
}

} // namespace dagor_native::shaders
