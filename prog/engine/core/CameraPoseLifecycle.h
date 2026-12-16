#pragma once

#include "CameraPoseController.h"
#include <cstddef>
#include <cstdint>

namespace lrc::core {

struct CameraPoseReader {
    void* context;
    // Native reader virtual +04; the byte-count word is passed unchanged.
    void (*read)(void* context, void* destination, std::uint32_t bytes);
};

struct CameraPoseAuxiliaryStorage {
    std::int32_t capacity;
    std::int32_t count;
    unsigned char* data;
    lrc::foundation::ContainerAllocator* allocator;
};

// Native allocation size is 0x3C. Names for unobserved fields deliberately
// describe their offsets; constructor preservation is part of its contract.
struct CameraPoseState {
    std::uint32_t dispatchToken;
    std::uint32_t field04;
    CameraPoseKey* keys;
    std::int32_t count;
    std::uint32_t flags;
    std::uint8_t nearestSegment;
    std::uint8_t field15;
    std::uint16_t preserved16;
    std::uint32_t resetValue18;
    std::uint32_t preserved1C;
    CameraPoseAuxiliaryStorage auxiliary;
    std::uint8_t field30;
    unsigned char preserved31[11];
};
static_assert(sizeof(CameraPoseState) == 0x3C);
static_assert(offsetof(CameraPoseState, keys) == 0x08);
static_assert(offsetof(CameraPoseState, auxiliary) == 0x20);

// 006F0488's separate 0x18-byte owner container. Its +10 pointer receives
// the newly constructed CameraPoseState at caller 006EE56B.
struct CameraPoseCollection {
    std::int32_t capacity;
    std::int32_t count;
    unsigned char* records;
    lrc::foundation::ContainerAllocator* allocator;
    CameraPoseState* controller;
    std::uint8_t field14;
    unsigned char preserved15[3];
};
static_assert(sizeof(CameraPoseCollection) == 0x18);

// 006F04A4 / 006E8DB4. Initialization releases no existing storage.
CameraPoseState* InitializeCameraPoseState(CameraPoseState&,
    lrc::foundation::ContainerAllocator& auxiliaryAllocator);
void ResetCameraPoseState(CameraPoseState&);
CameraPoseCollection* InitializeCameraPoseCollection(CameraPoseCollection&,
    lrc::foundation::ContainerAllocator& recordAllocator);

// 006F0460 / 006F0474: require reader to supply the complete four bytes.
std::uint32_t ReadCameraWord(CameraPoseReader&);
lrc::gui::text_arithmetic::Extended ReadCameraFloat(CameraPoseReader&);

// 006F04D8 forwards to global009B6A38 allocator virtual +10.
void* AllocateCameraStorage(lrc::foundation::ContainerAllocator& keyAllocator,
    std::uint32_t bytes);

// 006F04E8 reads count, allocates count*52 (32-bit modular arithmetic), reads
// key bytes then flags, clears field15. It replaces keys without freeing the
// previous block. Null allocation is passed through to the reader unchanged.
void LoadCameraPoseKeys(CameraPoseState&, CameraPoseReader&,
    lrc::foundation::ContainerAllocator& keyAllocator);

// Ordinary composition with the canonical evaluator; no duplicate algorithm
// or independent original-entry claim belongs to this view adapter.
CameraPoseController BorrowCameraPoseController(const CameraPoseState&);

} // namespace lrc::core
