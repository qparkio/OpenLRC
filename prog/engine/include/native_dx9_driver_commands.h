#pragma once
#include "native_dx9_initialization.h"
#include "native_dx9_texture_access.h"
#include "../recovery/foundation_containers.h"

namespace dagor_native::dx9 {
struct Query9;
struct Query9Methods {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(Query9*); // +08
    OpaqueMethod GetDevice,GetType,GetDataSize;
    Result (LRC_DX9_STDCALL* Issue)(Query9*,std::uint32_t); // +18
    Result (LRC_DX9_STDCALL* GetData)(Query9*,void*,std::uint32_t,std::uint32_t); // +1C
};
struct Query9 {const Query9Methods* methods;};
struct QueryDevice9;
struct QueryDevice9Methods {
    OpaqueMethod beforeAvailableMemory[4];
    std::uint32_t (LRC_DX9_STDCALL* GetAvailableTextureMem)(QueryDevice9*); // +10
    OpaqueMethod beforeCreateQuery[113];
    Result (LRC_DX9_STDCALL* CreateQuery)(QueryDevice9*,std::uint32_t,Query9**); // +1D8
};
struct QueryDevice9 {const QueryDevice9Methods* methods;};

enum class DriverCommand : std::uint32_t {
    EnumerateTextures=0,Reserved=1,AvailableTextureMemory=2,BeginOcclusionQuery=3,
    EndOcclusionQuery=4,ReadOcclusionQuery=5,ReleaseOcclusionQuery=6,
    EnableMipDebug=7,DisableMipDebug=8
};
// Host representation of the caller's Tab<BaseTexture*>. The raw storage is
// shared with recovered InsertRecords; allocator callbacks expose the proven
// native +10/+08/+20/+24 slots without pretending to be the native vtable.
struct DriverTextureList {
    lrc::foundation::RawStorage storage;
    lrc::foundation::ContainerAllocator allocator;
};
struct DriverCommandRuntime {
    DeviceLifecycleRuntime* resources=nullptr;
    TexturePixelRuntime* pixels=nullptr;
    std::uint8_t debugTexturesInitialized=0; // 009B800C
    std::uint32_t debugPalette[12]{ // 0092F790, exact original initialized words
        0xff00ff00,0xff80ff00,0xffffff00,0xffff8000,0xffff0000,0xffff0011,
        0xffff0033,0xffff0055,0xffff0077,0xffff00bb,0xffff00ee,0
    };
};

// 007F2CC8: the original requires successful texture allocation, a supported
// storage format, and enough lock storage. In format20 it writes 32-bit words
// for pitch/3 pixels; format8-bit leaves bytes unchanged. No repair is added.
void InitializeMipDebugTextures(DriverCommandRuntime&,InitializingDriver&);
// 007E7BC0. Arguments retain the original command-dependent pointer contract:
// 0 list*, 3/6 Query9**, 4/5 Query9*, 7 TextureResourceRecord*. Command5 uses
// argument2!=null for D3DGETDATA_FLUSH. The fourth native argument is unused.
std::uint32_t ExecuteDriverCommand(DriverCommandRuntime&,InitializingDriver&,
    std::uint32_t command,void* argument1,void* argument2,void* argument3);

#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(Query9Methods,Issue)==0x18 && offsetof(Query9Methods,GetData)==0x1c);
static_assert(offsetof(QueryDevice9Methods,CreateQuery)==0x1d8);
#endif
} // namespace dagor_native::dx9
