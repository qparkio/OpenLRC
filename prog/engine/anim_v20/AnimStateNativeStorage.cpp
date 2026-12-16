#include "../include/anim_v20/AnimStateNativeStorage.h"

namespace dagor::animation::lifecycle {
namespace {

template<class T> void releaseArray(NativeTabStorage<T>& tab) {
    if (tab.data != nullptr) {
        tab.allocator->release(tab.allocator->context, tab.data);
    }
}

class SequenceAdapter final : public SequenceStorage {
public:
    SequenceAdapter(NativeSequenceStorage& storage, SequenceObjectAllocator& heap)
        : storage_(storage), heap_(heap) {}

    std::int32_t count() const override { return storage_.count; }

    void clearAndReleaseNode(std::int32_t index) override {
        auto* node = storage_.data[index].node;
        storage_.data[index].node = nullptr;
        if (node != nullptr) {
            node->Release();
        }
    }

    void releaseItemArray() override { releaseArray(storage_); }
    void releaseSequenceObject() override {
        heap_.release(heap_.context, &storage_);
    }

private:
    NativeSequenceStorage& storage_;
    SequenceObjectAllocator& heap_;
};

class StateAdapter final : public StateStorage {
public:
    StateAdapter(NativeStateStorage& storage, SequenceObjectAllocator& heap)
        : storage_(storage), heap_(heap) {}

    std::int32_t cellCount() const override { return storage_.cells.count; }
    bool isSequence(std::int32_t index) const override {
        return storage_.base.borrowedTypes->data[index] == 8;
    }
    bool hasSequence(std::int32_t index) const override {
        return storage_.cells.data[index].sequence != nullptr;
    }
    void deleteSequence(std::int32_t index) override {
        destroyNativeSequence(*storage_.cells.data[index].sequence, 1, heap_);
    }

    void releaseAndClearCellArray() override {
        lifecycle::releaseArray(storage_.cells);
        storage_.cells.data = nullptr;
        storage_.cells.count = 0;
        storage_.cells.capacity = 0;
    }

    void releaseArray(std::uint32_t offset) override {
        switch (offset) {
        case 0x44: lifecycle::releaseArray(storage_.array44); break;
        case 0x34: lifecycle::releaseArray(storage_.array34); break;
        case 0x24: lifecycle::releaseArray(storage_.array24); break;
        case 0x14: lifecycle::releaseArray(storage_.cells); break;
        }
    }

private:
    NativeStateStorage& storage_;
    SequenceObjectAllocator& heap_;
};

} // namespace

void bindNativeBase(NativeBaseBinding& binding, void* borrowedGraph) {
    auto* graph = static_cast<unsigned char*>(borrowedGraph);
    binding.dispatchToken = 0x009e39c0;
    binding.borrowedGraph = borrowedGraph;
    binding.borrowedNames = reinterpret_cast<lrc::foundation::NameMap32*>(graph + 0xa8);
    binding.borrowedTypes = reinterpret_cast<NativeTabStorage<std::int32_t>*>(graph + 0xc4);
    binding.borrowedEventHandler = nullptr;
}

void destroyNativeSequence(NativeSequenceStorage& storage, std::uint32_t deletingFlags,
                           SequenceObjectAllocator& heap) {
    SequenceAdapter adapter(storage, heap);
    destroySequence(adapter, deletingFlags);
}

void destroyNativeState(NativeStateStorage& storage, SequenceObjectAllocator& heap) {
    storage.base.dispatchToken = 0x009e3a20;
    StateAdapter adapter(storage, heap);
    destroyState(adapter);
}

} // namespace dagor::animation::lifecycle
