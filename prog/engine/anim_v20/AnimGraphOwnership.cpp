#include "../include/anim_v20/AnimGraphOwnership.h"

namespace dagor::animation::lifecycle {
namespace {

class OwnerTabAdapter final : public SequenceStorage {
public:
    explicit OwnerTabAdapter(NativeTabStorage<lrc::foundation::DObject*>& tab)
        : tab_(tab) {}

    std::int32_t count() const override {
        return tab_.count;
    }
    void clearAndReleaseNode(std::int32_t index) override {
        auto* owner = tab_.data[index];
        tab_.data[index] = nullptr;
        if (owner != nullptr) {
            owner->Release();
        }
    }
    void releaseItemArray() override {
        if (tab_.data != nullptr) {
            tab_.allocator->release(tab_.allocator->context, tab_.data);
        }
    }
    void releaseSequenceObject() override {} // Only flags zero is used here.
private:
    NativeTabStorage<lrc::foundation::DObject*>& tab_;
};

void releaseOwners(NativeTabStorage<lrc::foundation::DObject*>& tab) {
    OwnerTabAdapter adapter(tab);
    destroySequence(adapter, 0);
}

template<class T>
void releaseArray(NativeTabStorage<T>& tab) {
    if (tab.data != nullptr) {
        tab.allocator->release(tab.allocator->context, tab.data);
    }
}

template<class T>
void clearDescriptor(NativeTabStorage<T>& tab) {
    tab.data = nullptr;
    tab.count = 0;
    tab.capacity = 0;
}

void releaseRecords(NativeTabStorage<NativeGraphRecordBuffer>& tab, GraphOwnershipHost& host) {
    for (std::int32_t index = 0; index < tab.count; ++index) {
        // This iteration keeps its record pointer through the heap callback.
        auto* record = &tab.data[index];
        if (record->allocation != nullptr) {
            host.releaseGlobalHeap(host.context, record->allocation);
        }
        record->allocation = nullptr;
        record->word04 = 0;
        record->word08 = 0;
    }
    releaseArray(tab);
}

void releaseTemporary(void*& allocation, std::uint32_t& size, GraphOwnershipHost& host) {
    if (allocation != nullptr) {
        auto* allocator = host.currentTemporaryAllocator;
        allocator->release(allocator->context, allocation);
    }
    allocation = nullptr;
    size = 0;
}

} // namespace

void DestroyNativeGraphContext(NativeGraphContextStorage& context, GraphOwnershipHost& host) {
    if (context.allocation40 != nullptr) {
        host.releaseGlobalHeap(host.context, context.allocation40);
    }
    if (context.allocation44 != nullptr) {
        host.releaseGlobalHeap(host.context, context.allocation44);
    }
    if (context.allocation48 != nullptr) {
        host.releaseGlobalHeap(host.context, context.allocation48);
    }
    context.allocation40 = nullptr;
    context.allocation44 = nullptr;
    context.allocation48 = nullptr;

    lrc::foundation::ClearNativeNameMap(context.names4c, host.nameMaps);
    releaseOwners(context.owners00);
    clearDescriptor(context.owners00);
    releaseRecords(context.records10, host);
    clearDescriptor(context.records10);
    releaseTemporary(context.allocation20, context.allocation20Size, host);
    releaseTemporary(context.allocation88, context.allocation88Size, host);
    releaseOwners(context.owners78);
    releaseArray(context.array68);
    lrc::foundation::DestroyNativeNameMap(context.names4c, host.nameMaps);
    releaseTemporary(context.allocation20, context.allocation20Size, host);
    releaseRecords(context.records10, host);
    releaseOwners(context.owners00);
}

void DestroyNativeGraph(NativeGraphStorage& graph, GraphOwnershipHost& host) {
    graph.object.vtable = 0x009e2dac;
    lrc::foundation::DestroyNativeNameMap(graph.nodeNames, host.nameMaps);
    releaseOwners(graph.nodes);
    lrc::foundation::DestroyNativeNameMap(graph.tagNames, host.nameMaps);
    releaseArray(graph.parameterTypes);
    lrc::foundation::DestroyNativeNameMap(graph.parameterNames, host.nameMaps);
    auto* root = graph.root;
    graph.root = nullptr;
    if (root != nullptr) {
        root->Release();
    }
    DestroyNativeGraphContext(graph.context, host);
    host.destroyGraphDObjectBase(host.context, graph);
}

void DeleteNativeGraph(NativeGraphStorage& graph, std::uint32_t flags, GraphOwnershipHost& host) {
    DestroyNativeGraph(graph, host);
    if ((flags & 1u) != 0) {
        host.releaseGlobalHeap(host.context, &graph);
    }
}

void DeleteNativeNameMap(lrc::foundation::NativeNameMapStorage& map, std::uint32_t flags,
                         lrc::foundation::NameMapLifetimeHost& host) {
    lrc::foundation::DestroyNativeNameMap(map, host);
    if ((flags & 1u) != 0) {
        host.releaseObjectStorage(host.context, &map);
    }
}

void DestroyGraphNameMap(lrc::foundation::NativeNameMapStorage& map,
                         lrc::foundation::NameMapLifetimeHost& host) {
    lrc::foundation::DestroyNativeNameMap(map, host);
}

} // namespace dagor::animation::lifecycle

