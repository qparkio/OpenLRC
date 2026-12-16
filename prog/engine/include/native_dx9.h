#pragma once

// Recovered x86 Direct3D9 boundary, not the unverified dagor_driver facade.
// Only slots used by the recovered routines are named. Unrecovered COM slots
// stay opaque; this header does not claim a complete original Driver3d class.
#include <cstddef>
#include <cstdint>

#if defined(_MSC_VER)
#define LRC_DX9_STDCALL __stdcall
#else
#define LRC_DX9_STDCALL __attribute__((stdcall))
#endif

namespace dagor_native::dx9 {
using Result = std::int32_t;
using OpaqueMethod = void (LRC_DX9_STDCALL*)();
struct Direct3D9;
struct Device9;
struct CubeTexture9;
struct VolumeTexture9;
struct Buffer9;
struct SwapChain9;
struct StateBlock9;
struct BaseTexture9;
struct Texture9;
struct Surface9;
struct Viewport9 {std::uint32_t x,y,width,height;float minDepth,maxDepth;};
struct Color4 {float r,g,b,a;};
struct Vector3 {float x,y,z;};
struct Material9 {Color4 diffuse,ambient,specular,emissive;float power;};
struct Light9 {std::uint32_t type;Color4 diffuse,specular,ambient;Vector3 position,direction;
    float range,falloff,attenuation0,attenuation1,attenuation2,theta,phi;};
struct GammaRamp9 {std::uint16_t red[256],green[256],blue[256];};
struct ClipPlane9 {float a,b,c,d;};

struct Direct3D9VTable {
    OpaqueMethod beforeCheckDeviceType[9];
    Result (LRC_DX9_STDCALL* CheckDeviceType)(Direct3D9*,std::uint32_t adapter,
        std::uint32_t deviceType,std::uint32_t adapterFormat,
        std::uint32_t backbufferFormat,std::int32_t windowed);
    Result (LRC_DX9_STDCALL* CheckDeviceFormat)(Direct3D9*,std::uint32_t adapter,
        std::uint32_t deviceType,std::uint32_t adapterFormat,std::uint32_t usage,
        std::uint32_t resourceType,std::uint32_t format);
    OpaqueMethod CheckDeviceMultiSampleType;
    Result (LRC_DX9_STDCALL* CheckDepthStencilMatch)(Direct3D9*,std::uint32_t adapter,
        std::uint32_t deviceType,std::uint32_t adapterFormat,std::uint32_t renderTargetFormat,
        std::uint32_t depthStencilFormat); //+30
};
struct Direct3D9 { const Direct3D9VTable* methods; };

struct Device9VTable {
    OpaqueMethod beforeTestCooperativeLevel[3];
    Result (LRC_DX9_STDCALL* TestCooperativeLevel)(Device9*);
    std::uint32_t (LRC_DX9_STDCALL* GetAvailableTextureMem)(Device9*);
    Result (LRC_DX9_STDCALL* EvictManagedResources)(Device9*);
    OpaqueMethod beforeGetSwapChain[8];
    Result (LRC_DX9_STDCALL* GetSwapChain)(Device9*,std::uint32_t index,SwapChain9**);
    OpaqueMethod beforeSetGammaRamp[6];
    void (LRC_DX9_STDCALL* SetGammaRamp)(Device9*,std::uint32_t swapChain,
        std::uint32_t flags,const GammaRamp9*);
    void (LRC_DX9_STDCALL* GetGammaRamp)(Device9*,std::uint32_t swapChain,GammaRamp9*);
    Result (LRC_DX9_STDCALL* CreateTexture)(Device9*,std::uint32_t width,
        std::uint32_t height,std::uint32_t levels,std::uint32_t usage,
        std::uint32_t format,std::uint32_t pool,Texture9** output,void** sharedHandle);
    Result (LRC_DX9_STDCALL* CreateVolumeTexture)(Device9*,std::uint32_t width,std::uint32_t height,
        std::uint32_t depth,std::uint32_t levels,std::uint32_t usage,std::uint32_t format,
        std::uint32_t pool,VolumeTexture9**,void* sharedHandle);
    Result (LRC_DX9_STDCALL* CreateCubeTexture)(Device9*,std::uint32_t edge,std::uint32_t levels,
        std::uint32_t usage,std::uint32_t format,std::uint32_t pool,CubeTexture9**,void* sharedHandle);
    Result (LRC_DX9_STDCALL* CreateVertexBuffer)(Device9*,std::uint32_t length,
        std::uint32_t usage,std::uint32_t fvf,std::uint32_t pool,
        Buffer9** output,void** sharedHandle);
    Result (LRC_DX9_STDCALL* CreateIndexBuffer)(Device9*,std::uint32_t length,
        std::uint32_t usage,std::uint32_t format,std::uint32_t pool,
        Buffer9** output,void** sharedHandle);
    OpaqueMethod beforeGetRenderTargetData[4];
    Result (LRC_DX9_STDCALL* GetRenderTargetData)(Device9*,Surface9* source,Surface9* destination);
    OpaqueMethod GetFrontBufferData;
    Result (LRC_DX9_STDCALL* StretchRect)(Device9*,Surface9* source,const void* sourceRect,
        Surface9* destination,const void* destinationRect,std::uint32_t filter);
    OpaqueMethod ColorFill;
    Result (LRC_DX9_STDCALL* CreateOffscreenPlainSurface)(Device9*,std::uint32_t width,
        std::uint32_t height,std::uint32_t format,std::uint32_t pool,Surface9**,void** sharedHandle);
    OpaqueMethod beforeBeginScene[4];
    Result (LRC_DX9_STDCALL* BeginScene)(Device9*);
    Result (LRC_DX9_STDCALL* EndScene)(Device9*);
    Result (LRC_DX9_STDCALL* Clear)(Device9*,std::uint32_t count,const void* rects,
        std::uint32_t flags,std::uint32_t color,float depth,std::uint32_t stencil);
    OpaqueMethod beforeSetViewport[3];
    Result (LRC_DX9_STDCALL* SetViewport)(Device9*,const Viewport9*);
    Result (LRC_DX9_STDCALL* GetViewport)(Device9*,Viewport9*);
    Result (LRC_DX9_STDCALL* SetMaterial)(Device9*,const Material9*);
    OpaqueMethod GetMaterial;
    Result (LRC_DX9_STDCALL* SetLight)(Device9*,std::uint32_t,const Light9*);
    Result (LRC_DX9_STDCALL* GetLight)(Device9*,std::uint32_t,Light9*);
    Result (LRC_DX9_STDCALL* LightEnable)(Device9*,std::uint32_t,std::int32_t);
    Result (LRC_DX9_STDCALL* GetLightEnable)(Device9*,std::uint32_t,std::int32_t*);
    Result (LRC_DX9_STDCALL* SetClipPlane)(Device9*,std::uint32_t,const ClipPlane9*);
    OpaqueMethod GetClipPlane;
    Result (LRC_DX9_STDCALL* SetRenderState)(Device9*,std::uint32_t state,std::uint32_t value);
    Result (LRC_DX9_STDCALL* GetRenderState)(Device9*,std::uint32_t state,std::uint32_t* value);
    OpaqueMethod CreateStateBlock;
    Result (LRC_DX9_STDCALL* BeginStateBlock)(Device9*);
    Result (LRC_DX9_STDCALL* EndStateBlock)(Device9*,StateBlock9**);
    OpaqueMethod beforeGetTexture[2];
    Result (LRC_DX9_STDCALL* GetTexture)(Device9*,std::uint32_t stage,BaseTexture9**);
    Result (LRC_DX9_STDCALL* SetTexture)(Device9*,std::uint32_t stage,BaseTexture9*);
    OpaqueMethod GetTextureStageState;
    Result (LRC_DX9_STDCALL* SetTextureStageState)(Device9*,std::uint32_t stage,std::uint32_t type,std::uint32_t value);
    OpaqueMethod GetSamplerState;
    Result (LRC_DX9_STDCALL* SetSamplerState)(Device9*,std::uint32_t stage,std::uint32_t type,std::uint32_t value);
    Result (LRC_DX9_STDCALL* ValidateDevice)(Device9*,std::uint32_t* passes);
    Result (LRC_DX9_STDCALL* SetPaletteEntries)(Device9*,std::uint32_t index,const std::uint32_t* entries);
    OpaqueMethod GetPaletteEntries;
    Result (LRC_DX9_STDCALL* SetCurrentTexturePalette)(Device9*,std::uint32_t index);
    OpaqueMethod beforeDrawPrimitive[7];
    Result (LRC_DX9_STDCALL* DrawPrimitive)(Device9*,std::uint32_t type,
        std::uint32_t startVertex,std::uint32_t primitiveCount);
    Result (LRC_DX9_STDCALL* DrawIndexedPrimitive)(Device9*,std::uint32_t type,
        std::int32_t baseVertex,std::uint32_t minVertex,std::uint32_t numVertices,
        std::uint32_t startIndex,std::uint32_t primitiveCount);
    Result (LRC_DX9_STDCALL* DrawPrimitiveUP)(Device9*,std::uint32_t type,
        std::uint32_t primitiveCount,const void* vertices,std::uint32_t stride);
    Result (LRC_DX9_STDCALL* DrawIndexedPrimitiveUP)(Device9*,std::uint32_t type,
        std::uint32_t minVertex,std::uint32_t numVertices,std::uint32_t primitiveCount,
        const void* indices,std::uint32_t format,const void* vertices,std::uint32_t stride);
    OpaqueMethod beforeSetStreamSource[15];
    Result (LRC_DX9_STDCALL* SetStreamSource)(Device9*,std::uint32_t stream,
        Buffer9*,std::uint32_t offset,std::uint32_t stride);
    OpaqueMethod beforeSetIndices[3];
    Result (LRC_DX9_STDCALL* SetIndices)(Device9*,Buffer9*);
};
struct Device9 { const Device9VTable* methods; };
struct SwapChain9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(SwapChain9*);
    Result (LRC_DX9_STDCALL* Present)(SwapChain9*,const void* sourceRect,
        const void* destinationRect,void* destinationWindow,const void* dirtyRegion,
        std::uint32_t flags);
};
struct SwapChain9 {const SwapChain9VTable* methods;};

// IDirect3DVertexBuffer9 and IDirect3DIndexBuffer9 use the same Lock/Unlock
// slots: original calls [vtable+2C] and [vtable+30], stdcall with explicit this.
struct Buffer9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(Buffer9*);
    OpaqueMethod beforePreLoad[6];
    void (LRC_DX9_STDCALL* PreLoad)(Buffer9*);
    OpaqueMethod GetType;
    Result (LRC_DX9_STDCALL* Lock)(Buffer9*,std::uint32_t offset,
        std::uint32_t size,void** output,std::uint32_t flags);
    Result (LRC_DX9_STDCALL* Unlock)(Buffer9*);
};
struct Buffer9 { const Buffer9VTable* methods; };

// The exact recovered 32-bit record prefix. Fields not used by this slice
// retain offset names, rather than guessing their ownership/lock semantics.
struct BufferRecord {
    const void* vtableIdentity; // original A120E4 vertex / A120B0 index
    void* owner;               // +04 constructor argument
    Buffer9* resource;         // +08
    Buffer9* alternate;        // +0C, flag20 requests a second D3D resource
    void* backup;              // +10, copied during reset restoration
    std::uint32_t dirtyOffset; // +14, union of nested CPU lock ranges
    std::uint32_t dirtySize;   // +18
    std::uint32_t lockCount;   // +1C
    std::int32_t registryIndex;// +20, -1 before registry insertion
    std::uint32_t flags;       // +24, Dagor flags, not raw D3DUSAGE
};
struct VertexBufferRecord : BufferRecord {
    std::uint32_t fvf;         // +28
    std::uint32_t sizeBytes;   // +2C
    std::uint8_t valid;        // +30
    std::uint8_t restore;      // +31
    std::uint8_t dirty;        // +32, any outstanding lock was writable
};
struct IndexBufferRecord : BufferRecord {
    std::uint32_t sizeBytes;   // +28
    std::uint8_t valid;        // +2C
    std::uint8_t restore;      // +2D
    std::uint8_t dirty;        // +2E
};

// Relocated counterparts of the native 9B8020..9B814F support tables.
// Each inner array is selected by precision bits10/20/30 (default: index2).
struct TextureFormatTables {
    std::uint32_t palette; // D3DFMT_P8(41), proved by007F2440
    std::uint32_t color[4][4][3];
    // Modes3..5 include V8U8/L6V5U5/X8L8V8U8/V16U16 candidates and mutable
    // tail lists; naming the entire family "compressed" was unsupported.
    std::uint32_t additional[3][3][3];
};

enum class BufferFailure { CreateVertex,LockVertex,UnlockVertex,
    CreateIndex,LockIndex,UnlockIndex,OffsetOutOfRange,EmptyRange,
    RangeOutOfBounds,RequiresLock32,RequiresLock16,IndexNotLoaded,
    NotLocked,IndexMissingAfterLock,OutOfMemoryVertex,OutOfMemoryIndex,
    OutOfMemoryBackup,OutOfMemoryRegistry,CreateIndex16,CreateIndex32 };
using ErrorReporter = void (*)(void*,BufferFailure,Result);
struct ErrorSink { ErrorReporter report=nullptr; void* context=nullptr; };

std::uint32_t VertexProcessingBehavior(std::int32_t mode); // 007E2550
std::uint32_t DisplayColorBits(std::uint32_t format);       // 007E25C8
void PreferAlphaBackbuffer(Direct3D9*,std::uint32_t adapter,
    std::uint32_t deviceType,std::uint8_t windowed,std::uint32_t& format); // 007E256C
std::uint32_t TextureFormat(std::uint32_t flags,const TextureFormatTables&); // 007E7ECC
std::uint32_t BufferUsage(std::uint32_t flags); // 007F83F6 / 007F8B3A

// Initializes only fields written by the original constructors. Native does
// not initialize flags/FVF here. The caller supplies the relocated vtable.
void InitializeVertexBuffer(VertexBufferRecord&,void* owner,const void* vtable); // 007F90E4
void InitializeIndexBuffer(IndexBufferRecord&,void* owner,const void* vtable);   // 007F9604
bool RestoreVertexBuffer(VertexBufferRecord&,Device9&,ErrorSink={}); // 007F83D8
bool RestoreIndexBuffer(IndexBufferRecord&,Device9&,ErrorSink={});   // 007F8B1C
bool LockVertexBuffer(VertexBufferRecord&,std::uint32_t offset,std::uint32_t size,
    void** output,std::uint32_t flags,ErrorSink={}); // 007F8094
bool LockIndexBuffer16(IndexBufferRecord&,std::uint32_t offset,std::uint32_t size,
    void** output,std::uint32_t flags,ErrorSink={}); // 007F8588
bool LockIndexBuffer32(IndexBufferRecord&,std::uint32_t offset,std::uint32_t size,
    void** output,std::uint32_t flags,ErrorSink={}); // 007F8774
bool UnlockVertexBuffer(VertexBufferRecord&,ErrorSink={}); // 007F8208
bool UnlockIndexBuffer(IndexBufferRecord&,ErrorSink={});   // 007F8960

struct BufferBindings {
    Buffer9* streams[16]{};      // original 9B84A0
    std::uint32_t strides[16]{}; // original 9B84E0
    Buffer9* indices=nullptr;    // original 9B8540
    std::uint32_t stream0Stride=0; // original 9B8544
    std::int32_t baseVertexIndex=0; // original 9B7F98
};
void SwapVertexBuffer(VertexBufferRecord&,Device9&,BufferBindings&); // 007F8334
void SwapIndexBuffer(IndexBufferRecord&,Device9&,BufferBindings&);   // 007F8AB0
bool EnableVertexBuffer(VertexBufferRecord&,Device9&,ErrorSink={});  // 007F83A4
bool EnableIndexBuffer(IndexBufferRecord&,Device9&,ErrorSink={});    // 007F8AE8
bool DropVertexGpuCopy(VertexBufferRecord&); // 007F8524
bool DropIndexGpuCopy(IndexBufferRecord&);   // 007F8C64
bool IsVertexBufferEnabled(const VertexBufferRecord&); // 007F8568
bool IsIndexBufferEnabled(const IndexBufferRecord&);   // 007F8CA8
void PreLoadBuffer(BufferRecord&); // 007F8578

// Explicit host adapters, NOT a replacement declaration of native IMemAlloc.
// Calls in 007F8CB8/007F9120 prove thiscall slots +10 allocate, +08 getSize,
// +20 reallocate and +24 release. The object delete router at 007A792C is a
// different boundary from allocator->release(backup), so it stays separate.
struct BufferAllocator {
    void* context=nullptr;
    void* (*allocate)(void*,std::uint32_t)=nullptr;
    std::uint32_t (*getSize)(void*,void*)=nullptr;
    void* (*reallocate)(void*,void*,std::uint32_t)=nullptr;
    void (*release)(void*,void*)=nullptr;
};
template<class Buffer> struct BufferRegistry {
    std::int32_t capacity=0;
    std::int32_t count=0;
    Buffer** entries=nullptr;
    BufferAllocator allocator;
};
struct BufferRuntime {
    Device9* device=nullptr;                    // native 9B7DC8
    bool hardwareVertexProcessing=false;        // native 9B7DA0
    BufferAllocator objectAllocator;            // native 9B6A30
    void (*deleteObject)(void*,void*)=nullptr;   // native 007A792C
    void* deleteContext=nullptr;
    BufferRegistry<VertexBufferRecord> vertices;// native 9B8520..9B852C
    BufferRegistry<IndexBufferRecord> indices;  // native 9B8530..9B853C
    BufferBindings bindings;
    const void* vertexVtable=nullptr;            // relocated A120E4
    const void* indexVtable=nullptr;             // relocated A120B0
    const void* baseVtable=nullptr;              // relocated A111A0
    ErrorSink errors;
};
VertexBufferRecord* CreateVertexBuffer(BufferRuntime&,void* driver,
    std::uint32_t fvf,std::uint32_t size,std::uint32_t flags); // 007F8CB8
IndexBufferRecord* CreateIndexBuffer(BufferRuntime&,void* driver,
    std::uint32_t size,std::uint32_t flags); // 007F9120
void DestroyVertexBuffer(VertexBufferRecord&,BufferRuntime&); // 007F7F30
void DestroyIndexBuffer(IndexBufferRecord&,BufferRuntime&); // 007F7FF4
void DestroyBufferBase(BufferRecord&,const void* baseVtable); // 007F7FCC
void DeleteVertexBuffer(VertexBufferRecord&,std::uint32_t flags,BufferRuntime&); // 007F7F10
void DeleteIndexBuffer(IndexBufferRecord&,std::uint32_t flags,BufferRuntime&); // 007F7FD4
void ReleaseAllBuffers(BufferRuntime&); // 007F9640
void ReleaseBuffersForReset(BufferRuntime&); // 007F9740
bool RestoreAllBuffers(BufferRuntime&); // 007F9830
std::uint32_t VertexBufferSize(const VertexBufferRecord&); // 007F8090
std::uint32_t IndexBufferSize(const IndexBufferRecord&); // 0077C2C0
std::uint32_t IndexBufferFlags(const IndexBufferRecord&); // 0077C2BC
std::uint32_t VertexBufferResourceType(); // 00806BBC
std::uint32_t IndexBufferResourceType(); // 0080A784

enum class RenderFailure {SetViewport,GetViewport,Clear,DeviceLost,BeginScene,
    EndScene,GetSwapChain,NullVertexBuffer,SetVertexSource,NullIndexBuffer,
    SetIndices,Draw,DrawIndexed,DrawUP,DrawIndexedUP,SetRenderState,SetColorWrite,
    SetLight,GetLight,NullLightOutput,LightEnable,GetLightEnable,SetMaterial,
    SetClipPlane,NullClipPlaneOutput,InvalidMaterialSource,VertexFogUnavailable,
    TableFogUnavailable,InvalidStateBlockIsLost,NestedStateBlock,BeginStateBlock,
    EndStateBlock,InvalidStateBlockApply,MissingStateBlockApply,ApplyStateBlock,
    SetTexture,SetTextureStageState,SetPaletteEntries,InvalidPalette,
    SetCurrentTexturePalette,PaletteOutOfMemory};
struct RenderDiagnostics {
    void* context=nullptr;
    void (*report)(void*,RenderFailure,Result)=nullptr; // 007E16A4 / 007E16EC
    void (*assertion)(void*,RenderFailure)=nullptr;     // 0079429C
};
struct RenderContext {
    Device9* device=nullptr;
    BufferBindings* bindings=nullptr;
    bool depthStencilAvailable=false; // native 9B7DD0 != null
    std::uint32_t clearMask=0;         // native 92F134
    RenderDiagnostics diagnostics;
};
bool SetViewport(RenderContext&,const Viewport9&); // 007E7164
bool GetViewport(RenderContext&,Viewport9&); // 007E71E0
bool ClearViewport(RenderContext&,std::uint32_t flags,std::uint32_t color,
    float depth,std::uint32_t stencil); // 007E7268
bool IsDeviceLost(RenderContext&,std::int32_t* mayReset); // 007E7544
bool BeginScene(RenderContext&); // 007E7580
bool EndScene(RenderContext&); // 007E75EC
bool Present(RenderContext&,bool waitForCompletion); // 007E7658
bool SetVertexSource(RenderContext&,std::uint32_t stream,
    const VertexBufferRecord*,std::uint32_t stride); // 007E7728
bool SetIndices(RenderContext&,const IndexBufferRecord*,std::int32_t baseVertex); // 007E77E0
bool Draw(RenderContext&,std::uint32_t type,std::uint32_t startVertex,
    std::uint32_t primitiveCount); // 007E787C
bool DrawIndexed(RenderContext&,std::uint32_t type,std::uint32_t minVertex,
    std::uint32_t numVertices,std::uint32_t startIndex,std::uint32_t primitiveCount); // 007E78CC
bool DrawUP(RenderContext&,std::uint32_t type,std::uint32_t primitiveCount,
    const void* vertices,std::uint32_t stride); // 007E7928
bool DrawIndexedUP(RenderContext&,std::uint32_t type,std::uint32_t minVertex,
    std::uint32_t numVertices,std::uint32_t primitiveCount,const void* indices,
    const void* vertices,std::uint32_t stride); // 007E797C

static_assert(sizeof(TextureFormatTables)==0x130,"native texture table extent");
static_assert(sizeof(Material9)==68 && sizeof(Light9)==104,"native D3D9 data records");
static_assert(sizeof(GammaRamp9)==1536 && sizeof(ClipPlane9)==16,"native D3D9 data records");
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(Direct3D9VTable,CheckDeviceType)==0x24,"native D3D9 slot");
static_assert(offsetof(Direct3D9VTable,CheckDeviceFormat)==0x28,"native D3D9 slot");
static_assert(offsetof(Device9VTable,CreateTexture)==0x5c,"native D3D9 slot");
static_assert(offsetof(Device9VTable,CreateVertexBuffer)==0x68,"native D3D9 slot");
static_assert(offsetof(Device9VTable,CreateIndexBuffer)==0x6c,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetStreamSource)==0x190,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetIndices)==0x1a0,"native D3D9 slot");
static_assert(offsetof(Device9VTable,GetSwapChain)==0x38,"native D3D9 slot");
static_assert(offsetof(Device9VTable,BeginScene)==0xa4,"native D3D9 slot");
static_assert(offsetof(Device9VTable,Clear)==0xac,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetViewport)==0xbc,"native D3D9 slot");
static_assert(offsetof(Device9VTable,DrawPrimitive)==0x144,"native D3D9 slot");
static_assert(offsetof(Device9VTable,DrawIndexedPrimitiveUP)==0x150,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetRenderState)==0xe4,"native D3D9 slot");
static_assert(offsetof(Device9VTable,BeginStateBlock)==0xf0,"native D3D9 slot");
static_assert(offsetof(Device9VTable,EndStateBlock)==0xf4,"native D3D9 slot");
static_assert(offsetof(Device9VTable,GetTexture)==0x100,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetTexture)==0x104,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetTextureStageState)==0x10c,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetSamplerState)==0x114,"native D3D9 slot");
static_assert(offsetof(Device9VTable,ValidateDevice)==0x118,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetPaletteEntries)==0x11c,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetCurrentTexturePalette)==0x124,"native D3D9 slot");
static_assert(offsetof(Device9VTable,StretchRect)==0x88,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetGammaRamp)==0x54,"native D3D9 slot");
static_assert(offsetof(Device9VTable,SetLight)==0xcc,"native D3D9 slot");
static_assert(offsetof(Buffer9VTable,Lock)==0x2c,"native buffer slot");
static_assert(offsetof(Buffer9VTable,Unlock)==0x30,"native buffer slot");
static_assert(sizeof(BufferRecord)==0x28,"native common buffer layout");
static_assert(sizeof(VertexBufferRecord)==0x34,"native vertex record layout");
static_assert(sizeof(IndexBufferRecord)==0x30,"native index record layout");
#endif
} // namespace dagor_native::dx9
