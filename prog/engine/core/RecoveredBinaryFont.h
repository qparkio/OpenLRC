#pragma once
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_file_streams.h"
#include <array>
#include <cstddef>
#include <stdexcept>

namespace lrc::fonts {
using foundation::ContainerAllocator;
using foundation::RawStorage;

// UV rectangle followed by pixel bounds, advance, and atlas number. The last
// field is a DWORD on disk, deliberately narrowed to a WORD by 0076248C.
struct Glyph {
    float u0,v0,u1,v1;
    std::int16_t x0,y0,x1,y1,advance;
    std::uint16_t atlas;
};
static_assert(sizeof(Glyph)==28);

// The native 100-byte record is trivially relocatable. Captured allocators
// belong to the four Tabs and the String, while pixel buffers use the CURRENT
// main allocator at each allocation/release. Metrics are preserved by ctor,
// Clear and destructor; their individual meaning is not guessed here.
struct BinaryFont {
    RawStorage pixels; ContainerAllocator* pixelArrayAllocator;
    RawStorage widths; ContainerAllocator* widthArrayAllocator;
    RawStorage heights; ContainerAllocator* heightArrayAllocator;
    RawStorage glyphs; ContainerAllocator* glyphArrayAllocator;
    RawStorage name; ContainerAllocator* nameAllocator;
    std::array<std::uint32_t,5> metrics;
};
#if INTPTR_MAX==INT32_MAX
static_assert(sizeof(BinaryFont)==100);
static_assert(offsetof(BinaryFont,name)==0x40);
static_assert(offsetof(BinaryFont,metrics)==0x50);
#endif

struct BinaryFontAllocators {
    void* context;
    ContainerAllocator& (*defaultAllocator)(void*); // 007A7E44, called for each Tab
    ContainerAllocator*& currentPixels; // global 009B6A28
    ContainerAllocator*& currentStrings; // global 009B6A34
    ContainerAllocator& (*defaultStrings)(void*); // 007A7E50 when currentStrings is null
};
struct BinaryFontFiles {
    void* context;
    foundation::FileHandle* (*open)(void*,const char*,std::uint32_t flags);
    std::int32_t (*size)(void*,foundation::FileHandle&);
    bool (*close)(void*,foundation::FileHandle*);
};
class BinaryFontUnsafeInput final : public std::runtime_error {
public: using std::runtime_error::runtime_error;
};

void ConstructBinaryFont(BinaryFont&,BinaryFontAllocators&); // 00762E70
void ClearBinaryFont(BinaryFont&,BinaryFontAllocators&);     // 00763224
void DestroyBinaryFont(BinaryFont&,BinaryFontAllocators&);   // 00762FDC
bool LoadBinaryFont(BinaryFont&,BinaryFontAllocators&,BinaryFontFiles,const char*); // 0076248C

// Native LoadBinaryFont does not close a successfully opened descriptor after
// parsing (including its read-exception landing). FileInput borrows it. The
// only close in this body is the negative-size path. This defect is preserved.
// Full MSVC exception unwind, malformed overflowing sizes and native OOM null
// writes are explicit boundaries; UnsafeInput identifies the latter domains.
}
