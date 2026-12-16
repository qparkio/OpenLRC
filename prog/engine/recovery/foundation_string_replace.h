#pragma once
#include "foundation_containers.h"
namespace lrc::foundation {
// 0079609C. The original scanner skips the byte immediately after a completed
// match and does not reconsider mismatching bytes as new pattern starts. These
// observable quirks are preserved; this is not std::string's find/replace loop.
// Temporary String storage uses the explicitly supplied native-global adapter.
StringBuffer& ReplaceAll(StringBuffer& text, const StringBuffer& search,
    const StringBuffer& replacement, ContainerAllocator& temporaryAllocator);
}
