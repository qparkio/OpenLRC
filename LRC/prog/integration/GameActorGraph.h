#pragma once

#include "GameActorEngine.h"
#include "GameActorResources.h"
#include "GameActorLeaves.h"

struct NativeActorGraphNodeMask {
    lrc::foundation::NameMap32 nodes; // +00, graph NameMap table009e2d90
    NativeScoreString name; // +1c
    NativeActorAnimationResource* cached; // +2c, owned
};
struct NativeActorGraphWeightedNode { NativeActorAnimationNode* node; float weight; };
struct NativeActorGraphInlineFifo {
    NativeActorAnimationNode* current;
    NativeActorAnimationNode* next;
    NativeActorAnimationNode* queued;
    float duration;
    float queuedDuration;
    std::int32_t mode;
    float blendStart;
};
struct NativeActorHubWeight {
    float value;
    std::uint8_t enabled;
    std::uint8_t preserved05[3]; //copied stack padding, not initialized by005a6d84
};
struct NativeActorHubController {
    NativeActorAnimationNode node;
    ScoreNativeTable<NativeActorAnimationNode*> children; //+0c
    std::int32_t parameter; //+1c, type7 or-1
    ScoreNativeTable<NativeActorHubWeight> defaults; //+20
};
struct NativeActorTransitionController {
    NativeActorAnimationNode node;
    NativeActorAnimationNode* children[2]; //+0c/+10
    float duration; //+14
    float morph; //+18
    std::int32_t parameter; //+1c, type3
};
struct NativeActorBitSwitchController {
    NativeActorAnimationNode node;
    NativeActorAnimationNode* children[2]; //+0c/+10
    NativeActorAnimationNode* fifo; //+14, owned FIFO3
    float durations[2]; //+18/+1c, constructor leaves these words untouched
    std::int32_t parameter; //+20, type2
    std::uint32_t mask; //+24
    std::uint32_t expected; //+28
};
struct NativeActorKeyedChild { NativeActorAnimationNode* node; float key; };
struct NativeActorKeyedController {
    NativeActorAnimationNode node;
    ScoreNativeTable<NativeActorKeyedChild> children; //+0c
    std::int32_t parameter; //+1c, type1
};
struct NativeActorLinearChild { NativeActorAnimationNode* node; float minimum, maximum; };
struct NativeActorLinearController {
    NativeActorAnimationNode node;
    ScoreNativeTable<NativeActorLinearChild> children; //+0c
    std::int32_t parameter; //+1c, type1
};
struct NativeActorRandomChild {
    NativeActorAnimationNode* node;
    float cumulativeProbability;
    std::int32_t maximumRepeats;
};
struct NativeActorRandomController {
    NativeActorAnimationNode node;
    ScoreNativeTable<NativeActorRandomChild> children; //+0c
    std::int32_t selectedParameter; //+1c, type2
    std::int32_t repeatsParameter; //+20, type2, "repcnt_%s"
};
struct NativeActorDirectSyncInterface;
struct NativeActorDirectSyncMethods {
    void (__thiscall* bind)(NativeActorDirectSyncInterface*, NativeGamePlayerActor*,
                           NativeActorAnimationState*); //005a7510, RET8
    void (__thiscall* clear)(NativeActorDirectSyncInterface*, NativeGamePlayerActor*,
                            NativeActorAnimationState*); //005a766c, RET8
    void (__thiscall* synchronize)(NativeActorDirectSyncInterface*,
                                  NativeActorAnimationState*); //005a76b4, RET4
};
struct NativeActorDirectSyncInterface { const NativeActorDirectSyncMethods* methods; };
struct NativeActorDirectSyncConfiguration { float offset, scale, minimum, maximum; };
struct NativeActorDirectSyncController {
    NativeActorAnimationNode node;
    NativeActorDirectSyncInterface synchronization; //+0c, separate native table009e1bc0
    ScoreNativeTable<NativeActorAnimationNode*> children; //+10
    ScoreNativeTable<NativeScoreString> linkedNames; //+20, owns each string
    ScoreNativeTable<NativeActorDirectSyncConfiguration> configuration; //+30
    std::int32_t parameter; //+40, type7
};
struct NativeActorDirectSyncEntry { std::int32_t sourceIndex; float weight; };
struct NativeActorDirectSyncState {
    std::uint32_t totalBytes; //+00, 005a7634 stores count*8+8
    NativeActorAnimationGraph* graph; //+04, borrowed provider graph
    //NativeActorDirectSyncEntry payload[count] starts at+08
};

namespace lrc::game {

struct NativeActorGraphClassIds {
    std::uint32_t& blendNode; //00933200, Sequence/FIFO base
    std::uint32_t& sequence; //0093320c
    std::uint32_t& fifo; //00933210; translator alias00933340 remains a distinct global
    std::uint32_t& nullBase; //00933270, different native hierarchy
    std::uint32_t& nullNode; //00933278
    std::uint32_t& linear; //00933208
    std::uint32_t& random; //00933214
    std::uint32_t& hub; //00933218
    std::uint32_t& directSync; //0093321c
    std::uint32_t& transition; //00933220
    std::uint32_t& bitSwitch; //00933224
    std::uint32_t& keyed; //00933228
    std::uint32_t& fifoFactoryAlias; //0093327c, separate copied global used by BIS factory
    std::uint32_t& leaf; //00933204
    std::uint32_t& continuous; //0093322c
    std::uint32_t& single; //00933230
    std::uint32_t& still; //00933234
    std::uint32_t& parametric; //00933238
    std::uint32_t& postBlendBase; //009333a4, separate copied class global
    std::uint32_t& postBlend; //009333a8
    std::uint32_t& align; //009333ac
    std::uint32_t& rotate; //009333b0
};

class GameActorGraphServices {
public:
    GameActorGraphServices(NativeActorGraphClassIds,
                           std::uint32_t& animationRandom); //same canonical0092d8f4 as ActorServices
    ~GameActorGraphServices();
    void Activate();
    void Deactivate() noexcept;
    static GameActorGraphServices& Required();
    NativeActorGraphClassIds classes;
    std::uint32_t& animationRandom;
};

std::uint8_t __fastcall LoadNativeActorGraph(NativeActorAnimationGraph*,
    const foundation::DataBlock*, const char* directory,
    const ScoreNativeTable<NativeActorAnimationResource*>* external); //005ade98, RET8
void __fastcall CreateNativeActorGraphController(NativeActorAnimationGraph*,
    const foundation::DataBlock*); //005af68c
void CreateNativeActorGraphLeaf(NativeActorAnimationGraph&, const foundation::DataBlock&,
                               NativeActorAnimationResource*);
std::int32_t RegisterNativeActorGraphNode(NativeActorAnimationGraph&, NativeActorAnimationNode*,
                                        const char*); //005afb9c, animationNames+d4
void SetNativeActorGraphRoot(NativeActorAnimationGraph&, NativeActorAnimationNode*); //005b5348
NativeActorAnimationNode* FindNativeActorGraphNode(NativeActorAnimationGraph&, const char*);
void CreateNativeActorNullController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005afa44
void CreateNativeActorSequenceController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b313c
void CreateNativeActorFifoController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b3038
void CreateNativeActorHubController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b16ec
void CreateNativeActorTransitionController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b0820
void CreateNativeActorBitSwitchController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005afe9c
void CreateNativeActorKeyedController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b222c
void CreateNativeActorLinearController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b2920
void CreateNativeActorRandomController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b1b74
void CreateNativeActorDirectSyncController(NativeActorAnimationGraph&, const foundation::DataBlock&); //005b0f18
//The abstract leaf table009e1920 shares this deleting entry005a3b68 with Linear.
void DestroyNativeActorLinearController(NativeActorReferenceObject*, std::uint32_t);

}

static_assert(sizeof(NativeActorGraphNodeMask) == 0x30);
static_assert(sizeof(NativeActorGraphInlineFifo) == 0x1c);
static_assert(sizeof(NativeActorGraphWeightedNode) == 8);
static_assert(sizeof(NativeActorHubWeight) == 8);
static_assert(sizeof(NativeActorHubController) == 0x30);
static_assert(offsetof(NativeActorHubController, parameter) == 0x1c);
static_assert(sizeof(NativeActorTransitionController) == 0x20);
static_assert(sizeof(NativeActorBitSwitchController) == 0x2c);
static_assert(offsetof(NativeActorBitSwitchController, parameter) == 0x20);
static_assert(sizeof(NativeActorKeyedController) == 0x20);
static_assert(sizeof(NativeActorLinearChild) == 0x0c);
static_assert(sizeof(NativeActorLinearController) == 0x20);
static_assert(sizeof(NativeActorRandomChild) == 0x0c);
static_assert(sizeof(NativeActorRandomController) == 0x24);
static_assert(sizeof(NativeActorDirectSyncController) == 0x44);
static_assert(offsetof(NativeActorDirectSyncController, synchronization) == 0x0c);
static_assert(offsetof(NativeActorDirectSyncController, parameter) == 0x40);
static_assert(sizeof(NativeActorDirectSyncConfiguration) == 0x10);
static_assert(sizeof(NativeActorDirectSyncState) == 8);
static_assert(sizeof(NativeActorDirectSyncEntry) == 8);
static_assert(offsetof(NativeActorAnimationLeafMethods, currentPhase) == 0x48);
