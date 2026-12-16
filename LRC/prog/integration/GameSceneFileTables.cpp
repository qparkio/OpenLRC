#include "GameSceneFileServices.h"
#include "recovery/foundation_sort.h"
#include <cstring>

namespace lrc::game {
namespace {
const NativeGameSectorTreeMethods sectorTreeMethods{
    reinterpret_cast<void (__thiscall*)(NativeGameSectorTree*,std::uint32_t)>(
        &GameSectorTreeDeletingDestructor),
    reinterpret_cast<NativeGameSceneRows* (__thiscall*)(NativeGameSectorTree*,NativeGameSectorNode*)>(
        &GameSectorNodeSceneRows)
};

using SceneRowsCompare=std::int32_t (__fastcall*)(const void*,const void*);

// 00754470: MOV EAX,[ECX+4]; SUB EAX,[EDX+4]; RET.
// Unsigned subtraction preserves the native wraparound; copy the result bits
// into the signed return value without widening or signed overflow.
std::int32_t __fastcall compareSceneRows(const void* first,const void* second) {
    const auto difference=static_cast<const NativeGameSceneRow*>(first)->fileWord
        -static_cast<const NativeGameSceneRow*>(second)->fileWord;
    std::int32_t result;
    std::memcpy(&result,&difference,sizeof(result));
    return result;
}

int compareSceneRowsForFoundation(void* context,const void* first,const void* second) {
    return reinterpret_cast<SceneRowsCompare>(context)(first,second);
}
}

const NativeGameSectorTreeMethods& GameSectorTreeMethods() noexcept {
    return sectorTreeMethods;
}

NativeGameSectorTree* __fastcall InitializeGameSectorTree(NativeGameSectorTree* tree) {
    // 006d72d4..006d7305. Each Tab captures the current native allocator;
    // the final write is root+04. There is no Tree field at+28.
    tree->methods=&GameSectorTreeMethods();
    auto* nameAllocator=lrc_score_host::scoreAllocator;
    tree->nameIds.entries=nullptr;
    tree->nameIds.count=0;
    tree->nameIds.capacity=0;
    tree->nameIds.allocator=nameAllocator;
    auto* rowAllocator=lrc_score_host::scoreAllocator;
    tree->sceneRows.entries=nullptr;
    tree->sceneRows.count=0;
    tree->sceneRows.capacity=0;
    tree->sceneRows.allocator=rowAllocator;
    tree->root=nullptr;
    return tree;
}

NativeGameSceneRows* __fastcall GameSectorNodeSceneRows(NativeGameSectorTree* tree,void*,
    NativeGameSectorNode* node) {
    // 006d740c..006d742e. Node+94 selects a table; it is not a row search key.
    if(!node)return nullptr;
    const auto index=node->sceneRowsIndex;
    if(index<0 || index>=tree->sceneRows.count)return nullptr;
    return tree->sceneRows.entries[index];
}

void __fastcall SortGameSceneRows(NativeGameSceneRows* rows) {
    // 007549bc..007549d0. Preserve 00795360's partition and equal-row order
    // through the existing Engine adapter and the native ECX/EDX comparator.
    foundation::SortRecords(rows->entries,rows->count,sizeof(NativeGameSceneRow),
        compareSceneRowsForFoundation,reinterpret_cast<void*>(&compareSceneRows));
}
}
