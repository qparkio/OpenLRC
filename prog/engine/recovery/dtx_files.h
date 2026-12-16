#pragma once

#include "dtx_loader.h"
#include "foundation_vfs.h"
#include <string>

namespace lrc::textures {

// These are lexical resource-name rules, including the original first-dot
// truncation. They do not use the operating system's extension parser.
std::string CanonicalDdsFilename(const char*); // 0070E06C
std::uint16_t DtxFilenameHexDigit(std::uint8_t) noexcept; // 0070EA3C
bool ReadDtxFilenameMetadata(DtxMetadata&, const char*); // 0070E5E4
std::string ResolveDtxFilename(const char*, foundation::FileSystemRegistry&,
    foundation::ContainerAllocator& temporaryStrings); // 0070D348

enum class DtxFileFailure {Open, Allocation, ShortRead, CreateTexture, HighPrecisionDds, Load};
struct DtxFileRuntime {
    DtxRuntime& textures;
    foundation::FileSystemRegistry& files;
    foundation::ContainerAllocator& strings;
    void* diagnosticContext = nullptr;
    // The HighPrecisionDds case is a warning; the other cases are the native
    // fatal boundary. All original branches continue if this callback returns.
    void (*report)(void*, DtxFileFailure, const char* name,
        std::uint32_t bytes, const char* driverError) = nullptr;
};

// 0070EE50 only resets the texture pointer; options and metadata are retained.
// The driver receives the entire file, without the stream DTX prefix parser.
dx9::TextureResourceRecord* ReadDdsFile(DtxLoadResult&, DtxFileRuntime&, const char*);
void LoadDdsFile(DtxLoadResult&, DtxFileRuntime&, const char*, std::uint32_t flags,
    std::int32_t levels, std::int32_t quality, std::uint8_t fatalOnError); // 0070EE0C
void LoadDtxFile(DtxLoadResult&, DtxFileRuntime&, const char*, std::uint32_t flags,
    std::int32_t levels, std::uint8_t fatalOnError); // 0070EA78

} // namespace lrc::textures
