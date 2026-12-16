#include "GameActorCacheLifetime.h"
#include "GameFoundationBridge.h"

namespace lrc::game {
namespace {
template<class T> struct CacheReferenceCleanup {
    T*& slot;bool live=true;
    ~CacheReferenceCleanup() noexcept(false){if(live)Clear();}
    void Clear(){live=false;auto* previous=slot;slot=nullptr;
        if(previous)ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(previous));}
};
template<class T> void clearStorage(ScoreNativeTable<T>& table) {
    if(table.entries)table.allocator->methods->release(table.allocator,table.entries);
    table.entries=nullptr;table.count=0;table.capacity=0;
}
}
void ClearNativeActorSceneCache() {
    auto& table=GameActorEngineServices::Required().state.scenes;
    for(std::int32_t i=0;i<table.count;++i) {
        auto* record=table.entries+i;CacheReferenceCleanup<NativeActorReferenceObject> cleanup{record->object};
        if(record->name) {
            auto* allocator=GameFoundationBridge::Required().ScoreAllocator();
            allocator->methods->release(allocator,record->name);record->name=nullptr;
        }
        cleanup.Clear(); //slot cleared before release callback; table reread next iteration
    }
    clearStorage(table);
}
void ClearNativeActorGraphCache() {
    auto& table=GameActorEngineServices::Required().state.graphs;
    for(std::int32_t i=0;i<table.count;++i) {
        auto* record=table.entries+i;CacheReferenceCleanup<NativeActorAnimationGraph> cleanup{record->graph};
        if(record->name) {
            auto* allocator=GameFoundationBridge::Required().ScoreAllocator();
            allocator->methods->release(allocator,record->name);record->name=nullptr;
        }
        if(record->blockName) {
            auto* allocator=GameFoundationBridge::Required().ScoreAllocator();
            allocator->methods->release(allocator,record->blockName);record->blockName=nullptr;
        }
        cleanup.Clear();
    }
    clearStorage(table);
}
}
