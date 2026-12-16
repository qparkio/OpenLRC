#include "foundation_string_concat.h"
#include <cstring>

namespace lrc::foundation {
RawStorage ConcatenateStrings(const RawStorage& first, const RawStorage& second,
                              ContainerAllocator& allocator) {
    RawStorage result;
    if (first.count) {
        result.data = static_cast<unsigned char*>(allocator.allocate(allocator.context, first.count));
        const auto size = allocator.getSize(allocator.context, result.data);
        if (result.data) {
            result.count = first.count;
            result.capacity = static_cast<std::int32_t>(size);
            std::memmove(result.data, first.data, first.count);
        }
    }
    if (!result.count) {
        // Failed first copy falls through to an empty-string initialization,
        // so a subsequent successful allocation can yield just the second.
        auto* data = static_cast<unsigned char*>(allocator.reallocate(allocator.context, result.data, 1));
        const auto size = allocator.getSize(allocator.context, data);
        if (!data) return result;
        result.data = data;
        result.capacity = static_cast<std::int32_t>(size);
        result.count = 1;
        result.data[0] = 0;
    }
    InsertRecords(result, allocator, result.count - 1,
        second.count > 0 ? second.count - 1 : 0, 1, second.data, 8);
    return result;
}
}
