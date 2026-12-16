#pragma once
#include "GameProcessBinaryDumpData.h"
#include "GameProcessSceneController.h"
#include "recovery/foundation_file_streams.h"
#include "recovery/streaming_resources.h"
#include <memory>
#include <string>

namespace lrc::game {
class GameProcessCityTextures;
class GameApplicationBinaryDumpListener;
struct NativeBinaryDumpPackFactory;
// Explicit native three-slot bridge. This is NOT a cast of TexturePack's or
// ManagedTextureFactory's C++ vtable. The original RegisterName slot is a no-op;
// Create/Release forward to the SAME canonical CityTextures factory.
struct NativeBinaryDumpPackFactoryMethods {
    void (__thiscall* registerName)(NativeBinaryDumpPackFactory*,const char*,std::int32_t);
    resources::RawTexture (__thiscall* createTexture)(NativeBinaryDumpPackFactory*,std::int32_t,std::int32_t);
    void (__thiscall* releaseTexture)(NativeBinaryDumpPackFactory*,resources::RawTexture,std::int32_t,std::int32_t);
};
struct NativeBinaryDumpPackFactory {
    const NativeBinaryDumpPackFactoryMethods* methods;
};
//006A5AF8's observed layout. The ID array and this wrapper are real Manager2
// allocations. +08 points to the above typed bridge, never a semantic overlay.
// The sole CityTextures owns the actual factory/file/aliases. Do NOT raw-call
//006A6094 on this explicit host lease.
struct NativeBinaryDumpRegisteredPack {
    std::int32_t* entries;
    std::int32_t count;
    NativeBinaryDumpPackFactory* factory;
};
struct BinaryDumpInputRange {
    std::string requestedName,openedName;
    std::int32_t offset=0,bytes=0;
    bool archived=false;
};
enum class BinaryDumpInputPolicy { DirectFile,ArchiveThenDirect };
struct NativeBinaryDumpEndBounds {
    float minimum[3],maximum[3]; //006BE93D passes a pointer to all24 bytes
};

// Every scene returned here is a real full0xDC ShaderScene, with genuine
// ctor/read/warmup and cleared progress. Member DATA is never accepted. The
// provider owns its storage and original-order teardown, including the scalar
// flag. SemanticIdentity is an explicit sidecar, not a native-layout cast.
class GameBinaryDumpSceneProvider {
public:
    virtual ~GameBinaryDumpSceneProvider()=default;
    virtual void ValidateBorrowedOwners(GameProcessFoundation&,
        resources::ManagedTextureManager&,resources::ResourceLoadingRuntime&)const=0;
    virtual NativeGameShaderScene* LoadScene(resources::ResourcePackInput&,
        const NativeCityDbldBlock&,dagor_native::shaders::MaterialTextureResolver&,
        bool loadTextures,std::int32_t targetMode,NativeGameMaterialElementProgress*,
        std::uint8_t nativeReadFlag,const char* diagnosticName)=0;
    virtual void RemoveShadows(NativeGameShaderScene&)=0;
    virtual streaming::StreamingScene& SemanticIdentity(NativeGameShaderScene&)=0;
    virtual void DestroyScene(NativeGameShaderScene*,std::uint32_t flags)=0;
    // Membership test must not dereference the argument: Release0 also checks
    // pointers whose storage has already been destroyed by the World registry.
    virtual bool OwnsScene(const NativeGameShaderScene&)const noexcept=0;
};

// Finite typed protocol for006BD3E0, usable by the actual application listener.
// ValidateExtraBlock must require genuine ENVP/FRT/STRM/PVIS/L2D owners when
// that listener handles them. Intentional native ignored tags are explicit
// listener policy; an unsupported required callback must throw before mutation.
class GameBinaryDumpListener {
public:
    virtual ~GameBinaryDumpListener()=default;
    virtual bool HandlesPlacements() const noexcept { return false; }
    virtual void ValidateBorrowedOwners(GameProcessFoundation&,
        resources::ManagedTextureManager&,resources::ResourceLoadingRuntime&)const=0;
    virtual void ValidateExtraBlock(std::int32_t,const NativeCityDbldBlock&)const=0;
    virtual bool FloatingPointTarget()=0;
    virtual std::int32_t TargetMode()=0;
    virtual std::uint32_t EnvironmentValue(const char* name)=0;
    virtual bool Accepts(std::int32_t,std::uint32_t tag)=0;
    virtual std::uint32_t TexturePathPrefix()=0; //original +28; bounded scope requires0
    virtual void PublishSky(std::int32_t,NativeGameShaderScene&)=0;
    virtual void AddScene(std::int32_t,NativeGameShaderScene&,streaming::StreamingScene&)=0;
    virtual bool ExtraBlock(std::int32_t,std::uint32_t,resources::ResourcePackInput&,
        const NativeSceneFlareTextureMap&)=0;
    virtual void Finished(const NativeBinaryDumpEndBounds&)=0;
    // Required exception rollback, including a partially throwing publication.
    // It may destroy the scene via the real registry; OwnsScene then prevents
    // double destruction. It must remove a published sky pointer too.
    virtual void UndoPublication(std::int32_t,NativeGameShaderScene&,bool sky)=0;
};

// Complete World methods are already owned by GameApplicationWorldServices.
// This mandatory contract verifies that their Engine endpoints are composed;
// non-null method pointers alone cannot prove readiness. No all-guard World is
// supplied here. Calls otherwise forward through the existing native table.
class GameBinaryDumpWorldDispatch {
public:
    virtual ~GameBinaryDumpWorldDispatch()=default;
    virtual void ValidateBorrowedOwners(GameProcessFoundation&,
        resources::ManagedTextureManager&,resources::ResourceLoadingRuntime&)const=0;
    virtual void ValidateWorld(NativeGameApplicationWorldIdentity&)const=0;
    virtual void ValidateExtraBlock(NativeGameApplicationWorldIdentity&,
        std::int32_t,const NativeCityDbldBlock&)const=0;
    virtual void UndoPublication(NativeGameApplicationWorldIdentity&,
        std::int32_t,NativeGameShaderScene&,bool sky)=0;
};

//006BC240/.pak route,0x44 storage/tag/reference ownership and006BC0D0 release.
// The named DATA operations below are executable before a full Scene/World
// exists. Backend exposure remains mandatory-provider-gated. Unsupported native
// raw-texture/include/RT/OPLS families fail before loading any scene/callback.
class GameProcessBinaryDumpResources final:public GameSceneControllerBinaryDumpBackend {
public:
    GameProcessBinaryDumpResources(GameProcessFoundation&,
        resources::ManagedTextureManager&,GameProcessCityTextures&,
        resources::ResourceLoadingRuntime&);
    ~GameProcessBinaryDumpResources();
    GameProcessBinaryDumpResources(const GameProcessBinaryDumpResources&)=delete;
    GameProcessBinaryDumpResources& operator=(const GameProcessBinaryDumpResources&)=delete;

    //006BCEBC's direct master-file path. Real TEXP plus CityTextures.LoadPack;
    //no second pack or alias registration. The context is stable until retired.
    const NativeBinaryDumpRegisteredPack& PrepareMasterTextureLease(const char* name);
    bool MasterTextureLeasePrepared()const noexcept;
    NativeSceneFlareTextureMap PackContext()const;
    const NativeBinaryDumpRegisteredPack& PackContextStorage()const;
    // Original archive-first routing. A valid archive missing the requested
    // entry returns nullptr, WITHOUT direct-file fallback. Bad/unavailable
    // archive magic falls back to the direct DBLD filename.
    NativeBinaryDumpMemberData* PrepareEnvelopeData(const char*,const NativeSceneFlareTextureMap&,
        BinaryDumpInputPolicy=BinaryDumpInputPolicy::ArchiveThenDirect);
    const NativeCityDbldEnvelope& EnvelopeData(const NativeBinaryDumpMemberData&)const;
    const BinaryDumpInputRange& InputRangeData(const NativeBinaryDumpMemberData&)const;
    BinaryDumpTextureSource TextureSourceData(const NativeBinaryDumpMemberData&)const;
    NativeSceneFlareTextureMap LocalTextureContextData(const NativeBinaryDumpMemberData&)const;
    dagor_native::shaders::MaterialTextureResolver& TextureResolverData(NativeBinaryDumpMemberData&);
    void ClearEnvelopeData(NativeBinaryDumpMemberData*); //DATA only, no full Release claim
    std::size_t EnvelopeCount()const noexcept;

    // Providers/World dispatcher must be complete and alive until all full
    // dumps are released. Failure preserves the previous binding.
    void BindFullSceneProvider(GameBinaryDumpSceneProvider&,GameBinaryDumpWorldDispatch&);
    GameSceneControllerBinaryDumpBackend& ControllerBackend(); //throws unless validated
    void* LoadWithListener(const char*,GameBinaryDumpListener&,
        const NativeSceneFlareTextureMap&,std::int32_t,NativeProcessSceneLoadingJob*,
        BinaryDumpInputPolicy=BinaryDumpInputPolicy::DirectFile); //006BCEBC vs006BC240
    void ValidateBorrowedOwners(GameProcessFoundation&,GameVideoClockServices&,
        resources::ResourceLoadingRuntime&)const override;
    void* Load(const char*,NativeGameApplicationWorldIdentity*,
        const NativeSceneFlareTextureMap&,std::int32_t,NativeProcessSceneLoadingJob*)override;
    void* LoadSingle(const char*, GameApplicationBinaryDumpListener&,
        std::int32_t, NativeProcessSceneLoadingJob*);
    void* LoadMaster(const char*,NativeGameApplicationWorldIdentity*,
        const NativeSceneFlareTextureMap&,std::int32_t,NativeProcessSceneLoadingJob*); //006BCEBC direct master DBLD
    void Release(void*,std::uint8_t flags)override;
    // Original flags1 destroys skies then ordinary scenes; flags0 requires
    // their real external owners to have already destroyed them. Managed
    // IDs are master-lease borrowers: no per-stream Unregister adaptation.
    // A throwing rollback retains the partial graph until actual external
    // cleanup. A failed UndoPublication never permits scene destruction while
    // still attached; another full load remains prohibited until cleanup.
    // Once ALL borrowers are gone, this calls sole CityTextures.Shutdown
    // exactly once, then releases the captured wrapper/array allocations.
    void ReleaseMasterTextureLease();
    void Shutdown(); //same order; refuses live full scenes, never force-frees
private:
    struct State;
    std::unique_ptr<State> state_;
};

// Typed I/O views for real FRT/PVIS/SceneLoading adapters. They validate this
// owner family instead of treating a semantic C++ vtable as native IGenLoad.
resources::ResourcePackInput& BinaryDumpResourceInput(foundation::ByteInput&);
foundation::FileInput& BinaryDumpFileInput(foundation::ByteInput&);

static_assert(sizeof(NativeBinaryDumpPackFactoryMethods)==0x0c);
static_assert(sizeof(NativeBinaryDumpRegisteredPack)==0x0c);
static_assert(offsetof(NativeBinaryDumpRegisteredPack,factory)==8);
static_assert(sizeof(NativeBinaryDumpEndBounds)==24);
}
