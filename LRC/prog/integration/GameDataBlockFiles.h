#pragma once
#include "recovery/foundation_datablock.h"
#include "recovery/foundation_vfs.h"

namespace lrc::game {
// File adapters for the existing semantic Engine DataBlock. No native
// DataBlock prefix is cast onto that C++ owner.
const char* GameFileExtension(const char*) noexcept; //007a0968, includes '.'
void WriteGameDataBlockText(const foundation::DataBlock&, foundation::ByteOutput&,
                           std::int32_t depth); //006858a4
bool SaveGameDataBlockText(const foundation::DataBlock&, const char*); //006857a4
bool SaveGameDataBlockBinary(const foundation::DataBlock&, const char*); //006862e4
}
