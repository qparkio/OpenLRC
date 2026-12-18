#pragma once
#include "scoreholder_native.h"
#include <cstring>

namespace lrc::game {
inline void AssignNativeName(NativeScoreString& dst, const char* src) {
    if (!src) src = "";
    const int count = static_cast<int>(std::strlen(src)) + 1;
    if (count > dst.capacity) {
        auto* heap = dst.allocator;
        auto* data = static_cast<char*>(heap->methods->reallocate(heap, dst.characters, count));
        if (!data) return;
        dst.capacity = heap->methods->blockSize(heap, data);
        dst.characters = data;
    }
    dst.count = count;
    std::memmove(dst.characters, src, count);
}
} // namespace lrc::game
