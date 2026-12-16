#pragma once

#include "GameSceneFlareServices.h"
#include "GameVideoClock.h"
#include "recovery/resource_loading.h"
#include "recovery/streaming_config.h"
#include <memory>

namespace lrc::game {
struct NativeGameApplicationWorldIdentity;
struct NativeProcessSceneController;
struct NativeProcessSceneLoadingJob;

struct NativeProcessSceneControllerMethods {
    void (__thiscall* destroy)(NativeProcessSceneController*); //006d2864,RET0
    void (__thiscall* bindWorld)(NativeProcessSceneController*,NativeGameApplicationWorldIdentity*); //006d2870,RET4
    void (__thiscall* update)(NativeProcessSceneController*); //006d287c
    std::int32_t (__thiscall* requestSynchronous)(NativeProcessSceneController*,const char*); //006d3638,RET4
    std::int32_t (__thiscall* requestAsynchronous)(NativeProcessSceneController*,const char*); //006d31d4,RET4
    void (__thiscall* releaseName)(NativeProcessSceneController*,const char*); //006d2fc4,RET4
    void (__thiscall* clear)(NativeProcessSceneController*); //006d2e54
    std::uint32_t (__thiscall* requested)(NativeProcessSceneController*,std::int32_t); //006d2e1c,RET4
    std::uint32_t (__thiscall* ready)(NativeProcessSceneController*,std::int32_t); //006d2df4,RET4
    void (__thiscall* setContext)(NativeProcessSceneController*,const NativeSceneFlareTextureMap*); //006d2c08,RET4
    NativeSceneFlareTextureMap* (__thiscall* context)(NativeProcessSceneController*); //006934bc,RET0
};
struct NativeProcessSceneControllerEntry {
    NativeScoreString name; //captured string allocator,+00..0f
    void* binaryDump; //+10,actual006bc240 result; never a semantic ShaderScene
};
struct NativeProcessSceneLoadingJobMethods {
    std::int32_t (__thiscall* source)(NativeProcessSceneLoadingJob*,const char*,std::int32_t); //006d2810,RET8
    void (__thiscall* wait)(NativeProcessSceneLoadingJob*,std::int32_t); //006d2840,RET4
};
struct NativeProcessSceneLoadingJob {
    const NativeProcessSceneLoadingJobMethods* methods; //009ff2b0
    std::uint32_t untouched04;
    std::uint64_t referenceTicks; //+08,RDTSC
    std::int32_t debtMicroseconds; //+10
    void* fiber; //+14,CreateFiberEx(8192,1048576,FLOAT_SWITCH=1,...)
    void* mainFiber; //+18,borrowed canonical009a1ae8
    NativeProcessSceneController* controller; //+1c,borrowed
    std::int32_t resourceId; //+20,-1 only after task completion
    std::uint32_t untouched24; //native ctor never initializes this word
};
struct NativeProcessSceneController {
    const NativeProcessSceneControllerMethods* methods; //NULL in cold DATA mode
    ScoreNativeTable<NativeProcessSceneControllerEntry> records; //+04,current required Score
    ScoreNativeTable<std::int32_t> queue; //+14,current required Default
    NativeSceneFlareTextureMap textures; //+24/+28,borrowed ID array+count
    NativeGameApplicationWorldIdentity* world; //+2c,borrowed
    NativeProcessSceneLoadingJob* job; //+30,owned temporary allocation
};

//A future real DBLD owner MUST implement this complete boundary using its
//actual006bc240/006bc0d0 bodies and live ShaderScene/resource dependencies.
//No success-emulating implementation is supplied by this component. The
//backend and borrowed World/texture IDs must outlive Clear/Shutdown. Load
//must unwind its own partial DBLD/OS borrowers when it throws.
class GameSceneControllerBinaryDumpBackend {
public:
    virtual ~GameSceneControllerBinaryDumpBackend()=default;
    virtual void ValidateBorrowedOwners(GameProcessFoundation&,GameVideoClockServices&,
        resources::ResourceLoadingRuntime&) const=0;
    virtual void* Load(const char* name,NativeGameApplicationWorldIdentity*,
        const NativeSceneFlareTextureMap&,std::int32_t resourceId,
        NativeProcessSceneLoadingJob* progress)=0; //ECX/EDX +3stack words,RET0C
    virtual void Release(void* dump,std::uint8_t flags)=0; //ECX/DL,RET0
};

//Native0x34 storage plus the actual queue/fiber scheduling infrastructure.
//Cold operations create no DBLD, scene, GPU object or complete provider.
//All11 native callbacks and the semantic ConfiguredController provider become
//available ONLY after an obligatory real backend validates its owners.
class GameProcessSceneController final {
public:
    GameProcessSceneController(GameProcessFoundation&,GameVideoClockServices&,
        resources::ResourceLoadingRuntime&);
    ~GameProcessSceneController();
    GameProcessSceneController(const GameProcessSceneController&)=delete;
    GameProcessSceneController& operator=(const GameProcessSceneController&)=delete;
    void PrepareColdStorage(); //006d2c8c ctor DATA; methods remains null
    void BindWorld(NativeGameApplicationWorldIdentity*); //exact pointer assignment
    void BindResourceContext(const NativeSceneFlareTextureMap&); //copies TWO words
    std::int32_t EnqueueAsync(const char*); //006d31d4; original _stricmp policy
    bool IsRequested(std::int32_t) const; //valid dump OR name.count>1
    bool IsReady(std::int32_t) const; //valid dump only
    const NativeProcessSceneController& ColdData() const; //inspection only

    //Creates the original Win32 fiber and enters its initial suspension
    //BEFORE any DBLD Load. No backend is needed for this finite cold stage.
    //A false result reports genuine ConvertThreadToFiber/CreateFiberEx failure.
    //An existing job is left at its current suspension. Update never advances
    //an incomplete cold instance to Load.
    bool PrepareFirstJobSuspension();
    bool JobLoadStarted() const noexcept;

    void CompleteWithBackend(GameSceneControllerBinaryDumpBackend&);
    bool BackendBound() const noexcept;
    NativeProcessSceneController& Native(); //throws unless ALL callbacks bound
    streaming::ConfigurationProvider& Provider(); //typed adapter,not ABI overlay
    void Update(); //006d287c,full backend required even for an empty queue
    std::int32_t RequestSynchronous(const char*); //006d3638
    void ReleaseByName(const char*); //006d2fc4
    void Clear(); //retains captured Tab capacity/context/World
    void Shutdown(); //job before records,then Tabs and Manager2 allocation
private:
    struct State;
    std::unique_ptr<State> state_;
};

//Direct DATA endpoints retain the original ECX/stack placement. They do NOT
//publish an incomplete native table. Pointers must refer to this owner family.
void __fastcall BindSceneControllerWorldData(NativeProcessSceneController*,void*,NativeGameApplicationWorldIdentity*);
void __fastcall BindSceneControllerContextData(NativeProcessSceneController*,void*,const NativeSceneFlareTextureMap*);
std::uint32_t __fastcall SceneControllerRequestedData(NativeProcessSceneController*,void*,std::int32_t);
std::uint32_t __fastcall SceneControllerReadyData(NativeProcessSceneController*,void*,std::int32_t);
NativeSceneFlareTextureMap* __fastcall SceneControllerContextData(NativeProcessSceneController*,void*);
std::int32_t __fastcall EnqueueSceneControllerData(NativeProcessSceneController*,void*,const char*);

static_assert(sizeof(NativeProcessSceneControllerMethods)==0x2c);
static_assert(offsetof(NativeProcessSceneControllerMethods,context)==0x28);
static_assert(sizeof(NativeProcessSceneControllerEntry)==0x14);
static_assert(sizeof(NativeProcessSceneController)==0x34);
static_assert(offsetof(NativeProcessSceneController,records)==0x04);
static_assert(offsetof(NativeProcessSceneController,queue)==0x14);
static_assert(offsetof(NativeProcessSceneController,textures)==0x24);
static_assert(offsetof(NativeProcessSceneController,world)==0x2c);
static_assert(offsetof(NativeProcessSceneController,job)==0x30);
static_assert(sizeof(NativeProcessSceneLoadingJobMethods)==8);
static_assert(sizeof(NativeProcessSceneLoadingJob)==0x28);
static_assert(offsetof(NativeProcessSceneLoadingJob,referenceTicks)==8);
static_assert(offsetof(NativeProcessSceneLoadingJob,resourceId)==0x20);
}
