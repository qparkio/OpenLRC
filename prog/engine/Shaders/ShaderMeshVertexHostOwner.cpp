#include "ShaderMeshVertexHostOwner.h"
#include <new>

namespace dagor_native::shaders {
namespace {

struct HostOwner {
    void* reservation;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
    alignas(GlobalVertexDataSrc) unsigned char storage[sizeof(GlobalVertexDataSrc)];
};

void DeleteOwnedVertexData(void* context, GlobalVertexDataSrc& object) {
    auto* owner = static_cast<HostOwner*>(context);
    object.~GlobalVertexDataSrc();
    owner->globalDelete(owner->deleteContext, owner->reservation);
    delete owner;
}

} // namespace

GlobalVertexDataSrc* ConstructOwnedShaderMeshVertexData(
    ShaderMeshVertexHostMemory& memory, ShaderVertexDataRuntime& runtime,
    const ShaderValueTable<ShaderVertexChannel>& channels) {
    auto* allocator = memory.temporary;
    void* reservation = allocator->allocate(allocator->context, 0x5c);
    if (!reservation)
        return nullptr;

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

    GlobalVertexDataSrc* object;
    try {
        // Original inline construction captures these after reservation and
        // before its DObject constructor/registry callback.
        const auto* records = reinterpret_cast<const ShaderVertexChannel*>(channels.storage.data);
        const auto count = channels.storage.count;
        object = new (owner->storage) GlobalVertexDataSrc(runtime, records, count);
    } catch (...) {
        memory.globalDelete(memory.deleteContext, reservation);
        delete owner;
        throw;
    }
    object->BindHostDeletion(owner, DeleteOwnedVertexData);
    return object;
}

} // namespace dagor_native::shaders
