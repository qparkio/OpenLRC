#pragma once

#include "GameActorEngine.h"
#include "GameProcessSceneController.h"
#include "GameProcessCityShaderScene.h"
#include "recovery/streaming.h"
#include <memory>

namespace lrc::game {
class GamePlayerCarServices;
struct NativeStreamingEnvironmentData;
struct NativeStreamingEnvironmentListenerMethods;

//The genuine006A40D8 member layout. In this DATA stage every listener's
//methods pointer remains NULL: these records are never published as a live
//Environment or called through006A5880/006A5824.
struct NativeStreamingEnvironmentListenerData {
    const NativeStreamingEnvironmentListenerMethods* methods;
    NativeStreamingEnvironmentData* environment; //borrowed,+04
};
struct NativeStreamingLodLevelData {
    float loadRadiusSquared,unloadRadiusSquared;
    std::int32_t nameIndex,resourceHandle;
    std::uint8_t transitionFinished;
    std::uint8_t untouched11[3];
};
struct NativeStreamingLodSelectorData {
    NativeStreamingEnvironmentListenerData listener; //+00/+04
    streaming::Position center; //+08
    ScoreNativeTable<NativeStreamingLodLevelData> levels; //+14,capturedScore
    std::int32_t currentLevel; //+24,-1
};
struct NativeStreamingEnvironmentData {
    const NativeProcessSceneController* provider; //+00,borrowed SAME controller
    streaming::Position observer; //+04,Y=0 on movement
    foundation::NameMap32 names; //+10,real DObject/NameMap,not semantic overlay
    ScoreNativeTable<NativeScoreString> exclusions; //+2C,capturedManager2
    ScoreNativeTable<streaming::Region> regions; //+3C,capturedManager2,0x24 rows
    ScoreNativeTable<NativeStreamingEnvironmentListenerData*> listeners; //+4C,capturedScore
};

bool IsStreamingPathExcluded(const NativeStreamingEnvironmentData&, const char*);
float NearestStreamingRegionSquared(const NativeStreamingEnvironmentData&, std::int32_t);

enum class StreamingStartupRequestKind : std::uint32_t {Synchronous,Asynchronous};
struct StreamingStartupRequestData {
    std::int32_t nameIndex;
    StreamingStartupRequestKind kind;
};

//Exact master/entry ENVP payload prefix. The original callback converts both
//flag words to bool and sets far clip through0067E4F0. Here the six original
//words are retained as DATA only; neither World nor camera state is mutated.
struct NativeStreamingEnvpData {
    std::int32_t configuredFog,exponentialFog;
    float fogDensity;
    std::uint32_t fogColor;
    float nearClip,farClip;
};

//Useful006A40D8 configuration DATA, before real provider requests and listener
//activation. NativeEnvironment/World publication is deliberately unavailable.
//Borrow the SAME Foundation, SceneController and genuine00682160 VFS loader;
//all three and the native Actor/NameMap service outlive ClearData().
class GameProcessStreamingEnvironmentData final {
public:
    GameProcessStreamingEnvironmentData(GameProcessFoundation&,
        GameProcessSceneController&,GamePlayerCarServices& configurationFiles);
    ~GameProcessStreamingEnvironmentData();
    GameProcessStreamingEnvironmentData(const GameProcessStreamingEnvironmentData&)=delete;
    GameProcessStreamingEnvironmentData& operator=(const GameProcessStreamingEnvironmentData&)=delete;

    //0042E3E0 reads the filename/alignment in STRM and calls00682160. The
    //existing VFS loader selects the actual external.ctrl first. Embedded BLK
    //bytes are retained as a range, never substituted for the selected file.
    //Success leaves the tagged payload end; failure restores the initial
    //cursor and previous DATA. Pack IDs are borrowed,not AddRef/Unregistered.
    void ReadStrmConfigurationData(resources::ResourcePackInput&,
        const NativeCityDbldBlock&,const char* sceneDirectory,
        const NativeSceneFlareTextureMap& packContext);
    void PrepareConfigurationData(const foundation::DataBlock&,const char* sceneDirectory,
        const NativeSceneFlareTextureMap& packContext);
    //006A40D8 constructs into the actual caller's Manager2 allocation.
    //This variant requires an empty owner and borrows that exact0x5C outer
    //storage. ClearData destroys its members; the caller frees the outer once.
    void PrepareConfigurationAt(NativeStreamingEnvironmentData&,const foundation::DataBlock&,
        const char* sceneDirectory,const NativeSceneFlareTextureMap& packContext);
    bool BorrowsOuterStorage()const noexcept;
    void ReadEnvpData(resources::ResourcePackInput&,const NativeCityDbldBlock&);
    void ClearData();

    bool Prepared()const noexcept;
    const NativeStreamingEnvironmentData& Data()const; //inspection ONLY
    const NativeStreamingLodSelectorData& SelectorData(std::size_t)const;
    std::size_t SelectorCount()const;
    const std::vector<StreamingStartupRequestData>& StartupRequests()const;
    const char* ResourceName(std::int32_t)const; //00698AC8 invalid ID ->NULL
    const char* ConfigurationFilename()const; //empty for already-loaded DATA
    NativeCityDbldBlock EmbeddedConfigurationRange()const; //range only;tag=STRM
    NativeSceneFlareTextureMap BorrowedPackContextData()const;

    //Finite native CPU queries; no provider request/readiness/observer callback
    //is executed. Value uses the current CRT_strlwr policy as006A59C8 does.
    bool Value(const char* resourcePath)const;
    float Scalar(std::int32_t resourceHandle)const; //006A61F0,FLT_MAX default
    void UpdateObserverData(const streaming::Position&); //copy XYZ,forceY=0

    bool EnvpPrepared()const noexcept;
    const NativeStreamingEnvpData& EnvpData()const;

    //An exclusive live runtime borrows this very allocation. Configuration
    //replacement/Clear are rejected while its native callbacks are published.
    //The opaque lease identity owns no provider and creates no second graph.
    NativeStreamingEnvironmentData& AcquireListenerRuntime(const void* owner);
    void ReleaseListenerRuntime(const void* owner) noexcept;
    bool ListenerRuntimeBorrowed() const noexcept;

    //Cold listener allocations follow native Temporary storage. ClearData
    //reclaims LOD level arrays before freeing their listeners;006A56C4's
    //direct listener free omitted that inner destructor and leaked the arrays.
    //This is an explicit host lifetime correction,not resource release. No
    //provider detach is performed because DATA never binds provider context.
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeStreamingEnvironmentListenerData)==8);
static_assert(sizeof(NativeStreamingLodLevelData)==0x14);
static_assert(offsetof(NativeStreamingLodLevelData,transitionFinished)==0x10);
static_assert(sizeof(NativeStreamingLodSelectorData)==0x28);
static_assert(offsetof(NativeStreamingLodSelectorData,levels)==0x14);
static_assert(offsetof(NativeStreamingLodSelectorData,currentLevel)==0x24);
static_assert(sizeof(NativeStreamingEnvironmentData)==0x5C);
static_assert(offsetof(NativeStreamingEnvironmentData,observer)==0x04);
static_assert(offsetof(NativeStreamingEnvironmentData,names)==0x10);
static_assert(offsetof(NativeStreamingEnvironmentData,exclusions)==0x2C);
static_assert(offsetof(NativeStreamingEnvironmentData,regions)==0x3C);
static_assert(offsetof(NativeStreamingEnvironmentData,listeners)==0x4C);
static_assert(sizeof(NativeStreamingEnvpData)==24);
}
