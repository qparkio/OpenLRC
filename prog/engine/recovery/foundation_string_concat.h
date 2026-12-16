#pragma once
#include "foundation_containers.h"

namespace lrc::foundation {
// 00795CC4, native String operator+. Inputs are counted String storages whose
// counts include NUL (or zero for never-assigned strings). The result inherits
// the FIRST string's allocator; caller owns and must release its storage.
// Embedded NUL bytes are preserved because the operation uses counted lengths.
RawStorage ConcatenateStrings(const RawStorage& first, const RawStorage& second,
                              ContainerAllocator& firstAllocator);
}
