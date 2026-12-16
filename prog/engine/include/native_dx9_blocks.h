#pragma once
#include "native_dx9_state.h"

#if defined(_MSC_VER)
#define LRC_DX9_THISCALL __thiscall
#else
#define LRC_DX9_THISCALL __attribute__((thiscall))
#endif

namespace dagor_native::dx9 {
struct StateBlock9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(StateBlock9*);
    OpaqueMethod GetDevice,Capture;
    Result (LRC_DX9_STDCALL* Apply)(StateBlock9*);
};
struct StateBlock9 {const StateBlock9VTable* methods;};
struct Guid {std::uint32_t a;std::uint16_t b,c;std::uint8_t d[8];};
struct SurfaceDescription9 {
    std::uint32_t format,type,usage,pool,multisampleType,multisampleQuality,width,height;
};
struct BaseTexture9VTable {
    Result (LRC_DX9_STDCALL* QueryInterface)(BaseTexture9*,const Guid*,Texture9**);
};
struct BaseTexture9 {const BaseTexture9VTable* methods;};
struct LockedRectangle9 {std::int32_t pitch;void* bits;};
struct Texture9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(Texture9*);
    OpaqueMethod beforePreLoad[6];
    void (LRC_DX9_STDCALL* PreLoad)(Texture9*);
    OpaqueMethod GetType,SetLOD,GetLOD;
    std::uint32_t (LRC_DX9_STDCALL* GetLevelCount)(Texture9*);
    OpaqueMethod SetAutoGenFilterType,GetAutoGenFilterType,GenerateMipSubLevels;
    Result (LRC_DX9_STDCALL* GetLevelDescription)(Texture9*,std::uint32_t level,SurfaceDescription9*);
    Result (LRC_DX9_STDCALL* GetSurfaceLevel)(Texture9*,std::uint32_t level,Surface9**);
    Result (LRC_DX9_STDCALL* LockRect)(Texture9*,std::uint32_t level,LockedRectangle9*,const void* rect,std::uint32_t flags);
    Result (LRC_DX9_STDCALL* UnlockRect)(Texture9*,std::uint32_t level);
    Result (LRC_DX9_STDCALL* AddDirtyRect)(Texture9*,const void* rect);
};
struct Texture9 {const Texture9VTable* methods;};
struct Surface9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(Surface9*);
    OpaqueMethod beforeGetDescription[9];
    Result (LRC_DX9_STDCALL* GetDescription)(Surface9*,SurfaceDescription9*);
    Result (LRC_DX9_STDCALL* LockRect)(Surface9*,LockedRectangle9*,const void* rectangle,std::uint32_t flags);
    Result (LRC_DX9_STDCALL* UnlockRect)(Surface9*);
};
struct Surface9 {const Surface9VTable* methods;};

// Original texture prefix. Named fields are proved by the native binding,
// construction, reset and release methods; this is not all of BaseTexture.
struct TextureResourceRecord;
struct TextureResourceMethods {
    void (LRC_DX9_THISCALL* Delete)(TextureResourceRecord*,std::uint32_t flags);
    void (LRC_DX9_THISCALL* Release)(TextureResourceRecord*);
    std::uint32_t (LRC_DX9_THISCALL* ResourceType)(TextureResourceRecord*);
};
struct VolumeSamplerInfo {std::uint8_t untouched[0x40];std::uint8_t addressW;};
struct TextureSamplerRecord;
struct TextureSamplerMethods {
    void (LRC_DX9_THISCALL* Delete)(TextureSamplerRecord*,std::uint32_t flags);
    TextureResourceRecord* (LRC_DX9_THISCALL* Resource)(TextureSamplerRecord*);
    TextureResourceRecord* (LRC_DX9_THISCALL* AsTexture2D)(TextureSamplerRecord*);
    TextureResourceRecord* (LRC_DX9_THISCALL* AsCubeTexture)(TextureSamplerRecord*);
    VolumeSamplerInfo* (LRC_DX9_THISCALL* VolumeInfo)(TextureSamplerRecord*);
    void (LRC_DX9_THISCALL* ReleaseForReset)(TextureSamplerRecord*);
    bool (LRC_DX9_THISCALL* RestoreAfterReset)(TextureSamplerRecord*);
    void (LRC_DX9_THISCALL* Release)(TextureSamplerRecord*);
};
struct TextureSamplerRecord {
    const TextureSamplerMethods* methods; // original secondary interface +00
    BaseTexture9* resource;               // +04
    std::uint32_t flags;                  // +08, Dagor flags (root+0C)
    std::int32_t registryIndex;           // +0C, shared texture registry
    std::uint32_t format;                 // +10, D3DFORMAT
    std::uint32_t borderColor;            // +14
    float mipLodBias;                     // +18, compared using original x87 semantics
    std::uint8_t maxAnisotropy,addressU,addressV,filterMode; // +1C..1F
    std::uint8_t mipFilterMode,untouched21;                // +20/21
    std::uint16_t mipCount;                               // +22
    std::uint16_t textureKind,maxMipLevel;                 // +24/26
};
struct TextureResourceRecord {
    const TextureResourceMethods* methods; // +00, native virtual type query +08
    TextureSamplerRecord sampler;         // +04, resource at total +08
    void* owner;                          // +2C
    Texture9* texture;                     // +30, type0 IDirect3DTexture9
    Surface9* lockedSurface;               // +34, type0 lock helper
    std::uint16_t width,height;            // +38/+3A, used only for type0 textures
};
struct RenderCaches {
    std::uint32_t borderColor[16]{};    // 9B7640: SetSamplerState(...,4,...)
    std::uint32_t mipLodBiasBits[16]{}; // 9B7680: SetSamplerState(...,8,...)
    std::uint32_t maxAnisotropy[16]{};  // 9B76C0: SetSamplerState(...,10,...)
    std::uint32_t maxMipLevel[16]{};    // 9B7700: SetSamplerState(...,9,...)
    TextureResourceRecord* boundTextures[16]{}; // 9B7940, original input even with debug replacement
    std::uint8_t minFilter[16]{},magFilter[16]{},mipFilter[16]{}; // 9B7E24/34/44
    std::uint8_t addressU[16]{},addressV[16]{},addressW[16]{};    // 9B7E54/64/74
    std::uint8_t stageColorEnabled[8]{};  // 9B7FA0: COLOROP != DISABLE
    std::uint32_t textureCoordinateIndex[8]{}; // 9B7FA8: stage state11
    std::uint32_t textureTransformFlags[8]{};  // 9B7FC8: stage state24
};
struct StateBlockRecord {
    StateBlock9* resource; // Original record stride 0x14; only +0 is used here.
    std::uint32_t untouched[4];
};
template<class Entry> struct StateRegistry {
    std::int32_t capacity=0,count=0;
    Entry* entries=nullptr;
    BufferAllocator allocator;
};
struct StateBlockRuntime {
    RenderStateContext* state=nullptr;
    RenderCaches* caches=nullptr;
    StateRegistry<StateBlockRecord> blocks; // 9B7F2C..38
    StateRegistry<std::int32_t> freeHandles;// 9B7F3C..48
    std::uint8_t recording=0;              // 9B7F68
    std::uint8_t debugTexturesEnabled=0;   // original Driver+0C
    TextureResourceRecord* debugSource=nullptr; // original Driver+08; null=all
    TextureResourceRecord* debugTextures[12]{}; // relocated 9B83FC; Apply uses indices2..10
};
enum class StateRegistryFinalizer {EnabledLights,StateBlocks,FreeStateBlockHandles};
// Host adapter for the native allocator factory 007A7E44 and atexit 007BE280.
// The host registers these three finalizers for its runtime context explicitly.
struct StateRegistryInitialization {
    void* context=nullptr;
    BufferAllocator (*getAllocator)(void*)=nullptr;
    void (*registerFinalizer)(void*,StateRegistryFinalizer)=nullptr;
};
void ResetRenderStateCache(RenderStateContext&,RenderCaches&); // 007E2064
bool IsStateBlockMissing(StateBlockRuntime&,std::int32_t); // 007E3740
bool BeginStateBlock(StateBlockRuntime&); // 007E3788
// Native unconditionally writes the inserted handle. Like the original, this
// entrypoint requires successful registry allocation; OOM may write entry[-1].
std::int32_t EndStateBlock(StateBlockRuntime&); // 007E37F8
bool ApplyStateBlock(StateBlockRuntime&,std::int32_t); // 007E3984
void ReleaseStateBlock(StateBlockRuntime&,std::int32_t); // 007E3BD8
void ReleaseStateBlocksForReset(StateBlockRuntime&); // 007E5E38
void ClearStateBlockRegistries(StateBlockRuntime&); // 007E5E90
void InitializeStateRegistries(StateBlockRuntime&,const StateRegistryInitialization&); // 007E5F28
void FinalizeEnabledLights(RenderStateContext&); // 007E5FA4
void FinalizeStateBlocks(StateBlockRuntime&); // 007E5FBC
void FinalizeFreeStateBlockHandles(StateBlockRuntime&); // 007E5FD4

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(StateBlockRecord)==0x14,"native state-block record stride");
static_assert(offsetof(StateBlock9VTable,Apply)==0x14,"native COM Apply slot");
static_assert(offsetof(Texture9VTable,GetLevelDescription)==0x44,"native COM texture slot");
static_assert(offsetof(TextureResourceRecord,sampler)+offsetof(TextureSamplerRecord,resource)==8,"native texture prefix");
static_assert(sizeof(TextureSamplerRecord)==0x28,"native secondary sampler prefix");
static_assert(offsetof(TextureResourceRecord,width)==0x38,"native 2D texture width");
#endif
static_assert(sizeof(SurfaceDescription9)==32 && sizeof(Guid)==16,"native COM records");
} // namespace dagor_native::dx9
