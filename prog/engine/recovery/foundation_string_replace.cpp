#include "foundation_string_replace.h"

namespace lrc::foundation {
StringBuffer& ReplaceAll(StringBuffer& text, const StringBuffer& search,
        const StringBuffer& replacement, ContainerAllocator& allocator) {
    StringBuffer result(allocator);
    const char* segment = text.CStr();
    const char* cursor = segment;
    const char* pattern = search.CStr();
    const auto appendSegment = [&](const char* begin, std::int32_t count) {
        // This intermediate owning string, including its allocation failure,
        // is present in native code. Its destructor runs before replacement.
        StringBuffer part(allocator);
        part.AppendBytes(begin, count);
        result.AppendBytes(part.CStr(), part.Length());
    };
    while (*cursor) {
        if (!*pattern) {
            appendSegment(segment, static_cast<std::int32_t>(cursor - segment) - search.Length());
            result.AppendBytes(replacement.CStr(), replacement.Length());
            segment = cursor;
            pattern = search.CStr();
        } else if (*cursor == *pattern) ++pattern;
        else pattern = search.CStr();
        // Deliberately unconditional: the match-completion branch also skips
        // comparison of this byte, so adjacent occurrences can remain intact.
        ++cursor;
    }
    if (!*pattern) {
        appendSegment(segment, static_cast<std::int32_t>(cursor - segment) - search.Length());
        result.AppendBytes(replacement.CStr(), replacement.Length());
    } else appendSegment(segment, static_cast<std::int32_t>(cursor - segment));
    // Native final assignment uses strlen, even if counted replacement bytes
    // contained NUL. Partial temporary-allocation failures are not transactional.
    text.Assign(result.CStr());
    return text;
}
}
