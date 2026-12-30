#pragma once

#include "ScoreGameplayNative.h"
#include "GamePlayer.h"
#include "UserPrefs.h"
#include "ScoreContactEvents.h"
#include "recovery/foundation.h"

// These are borrowed native Engine prefixes, not overlays on the semantic
// AnimGraph/AnimationState/AnimChar2 facades. Their real owners supply the slots.
struct NativeActorReferenceObject;
// Single allocation, three adjacent ranges of node indices.
struct NativeActorGraphBuffer {
    int* positions;
    int* scales;
    int* rotations;
};
static_assert(sizeof(NativeActorGraphBuffer) == 12);
struct NativeActorAnimationGraph {
    const void* methods; // +00, native DObject/AnimGraph table
    std::int32_t references; // +04
    std::uint32_t flags; // +08
    ScoreNativeTable<NativeActorReferenceObject*> contextOwners; // +0c, context+00
    ScoreNativeTable<NativeActorGraphBuffer> contextRecords; // +1c, context+10
    void* contextAllocation; // +2c, context+20
    std::int32_t contextAllocationSize; // +30
    NativeScoreVector linearVelocity; // +34
    NativeScoreVector angularVelocity; // +40
    void* contextHeap40; // +4c, context+40
    void* contextHeap44; // +50
    void* contextHeap48; // +54
    lrc::foundation::NameMap32 contextNames; // +58, context+4c
    ScoreNativeTable<std::uint8_t> contextIndices; // +74, context+68, actual one-byte flags
    ScoreNativeTable<struct NativeActorPostBlendNode*> postBlendNodes; // +84, context+78
    float* postBlendWeights; // +94, context+88
    std::int32_t postBlendWeightCount; // +98
    std::uint8_t contextFlag; // +9c
    std::uint8_t contextPadding[3];
    struct NativeActorAnimationNode* root; // +a0
    std::int32_t globalTimeParameter; // +a4
    lrc::foundation::NameMap32 parameters; // 005adc40 -> 00698c88
    ScoreNativeTable<std::int32_t> parameterTypes; // +c4
    lrc::foundation::NameMap32 animationNames; // +d4, observed00425ed4
    ScoreNativeTable<struct NativeActorAnimationNode*> animationNodes; // +f0
    lrc::foundation::NameMap32 nodeNames; // +100, distinct native name table
};
struct NativeActorAnimationDirector;
struct NativeActorAnimationState;
struct NativeActorEngineChannelMethods;
struct NativeActorAnimationDirectorMethods {
    void (__thiscall* destroy)(NativeActorAnimationDirector*); // +00, DLL deleting owner
    NativeActorAnimationDirector* (__thiscall* clone)(NativeActorAnimationDirector*, NativeActorAnimationState*); //+04,005baa3c RET4
    std::int32_t (__thiscall* findState)(NativeActorAnimationDirector*, const char*); //+08
    std::int32_t (__thiscall* findNode)(NativeActorAnimationDirector*, const char*); // +0c
    std::uintptr_t unknown10[4];
    void (__thiscall* setEventHandler)(NativeActorAnimationDirector*, const NativeActorEngineChannelMethods**); // +20
    void (__thiscall* enable)(NativeActorAnimationDirector*, std::uint8_t); // +24
    void (__thiscall* setState)(NativeActorAnimationDirector*, std::int32_t); //+28
    void (__thiscall* activate)(NativeActorAnimationDirector*, std::int32_t); // +2c
    void (__thiscall* deactivate)(NativeActorAnimationDirector*, std::int32_t); // +30
    std::uintptr_t unknown34[8];
    void (__thiscall* originVelocity)(NativeActorAnimationDirector*, NativeScoreVector*); //+54, RET4
    std::uintptr_t unknown58[3];
    std::uint8_t (__thiscall* initialize)(NativeActorAnimationDirector*, NativeActorAnimationGraph*,
                                        NativeActorAnimationState*); // +64
    void (__thiscall* update)(NativeActorAnimationDirector*); //+68, RET0
    void (__thiscall* event)(NativeActorAnimationDirector*, std::int32_t,
                            struct NativeActorAnimationNode*); // +6c, character channel event>=0x100000
};
struct NativeActorAnimationDirector { const NativeActorAnimationDirectorMethods* methods; };
struct NativeActorAnimationState;
struct NativeActorAnimationNode;
struct NativeActorEngineCharacter;
struct NativeActorEngineChannelMethods;

struct NativeActorAnimationChoice {
    NativeActorAnimationNode* node; // +00, borrowed graph node
    float probability;             // +04
    std::int32_t maximumRepeats;    // +08
};
struct NativeActorAnimationSet {
    NativeScoreString name;         // +00
    NativeActorAnimationNode* sequence; // +10, actual FIFO/sequence controller
    ScoreNativeTable<NativeActorAnimationChoice> choices; // +14
    NativeActorAnimationNode* current; // +24
    NativeActorAnimationNode* transition; // +28
    std::int32_t selected;          // +2c
    std::int32_t repeats;           // +30
    std::uint8_t randomize;         // +34
    std::uint8_t unknown35[3];
};

// Actual AnimChar allocation made by00427034; fields not written by its
// constructor remain uninitialized until the native resource owner writes them.
struct NativeGameActorStorage {
    NativeGamePlayerActor actor;       // +00, native methods009bf8e0
    std::int32_t references;           // +04
    NativeActorEngineCharacter* character; // +08, 005a35d4 allocation0x118
    std::int32_t registration;         // +0c
    NativeScoreString className;       // +10
    NativeScoreString groupName;       // +20
    std::uint8_t visible;              // +30,00426d34
    std::uint8_t moving;               // +31,00426db4
    std::uint8_t dynamic;              // +32,00426db4
    std::uint8_t unknown33;
    NativeActorAnimationState* state;  // +34, Engine character virtual+50
    ScoreNativeTable<NativeActorAnimationSet> sets; // +38
    NativeActorAnimationSet* currentSet; // +48
};

using NativePlayerUserOptions = NativeUserPreferences;

namespace lrc::game {

// Canonical global pointer00930244. UserPrefs construction/destruction owns
// its actual allocation; both native readers use this same pointer.
extern NativePlayerUserOptions* playerUserOptions;
NativePlayerUserOptions* NativeUserOptions() noexcept; // 00410824, MOV/RET
NativePlayerUserOptions* PeekUserOptions() noexcept; // direct00930244 read

// Concrete factory/registry owner, sharing the source Engine character owner
// and the canonical actors/random/class storage observed in the executable.
class GamePlayerActorServices {
public:
    GamePlayerActorServices(ScoreContactServices&, ScoreNativeTable<NativeGamePlayerActor*>&,
                            std::uint32_t& animationRandom,
                            std::uint32_t& continuousLeafClassId) noexcept;
    ~GamePlayerActorServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePlayerActorServices& Required();
    NativeGamePlayerActor* Create(const char*); // complete00427034 factory and registration
    void Rename(NativeGamePlayerActor*, const char*); // complete00426c10, all matching records
    ScoreContactServices& state;
    ScoreNativeTable<NativeGamePlayerActor*>& actors; // actual009306a8..b7
    NativeGamePlayerActorMethods actorMethods; //complete source table009bf8e0
    std::uint32_t& animationRandom; // actual shared LCG0092d8f4
    std::uint32_t& continuousLeafClassId; // mutable class ID009306b8
};

// Native graph+0xa8 NameMap prefix. Reads its actual captured pointer/count;
// no reinterpretation of the current STL NameMap/AnimGraph is performed.
std::int32_t FindActorGraphParameter(NativeActorAnimationGraph*, const char*); // 005adc40/00698c88
std::int32_t FindNativeGameName(const foundation::NameMap32&, const char*); // captured00698c88 lookup

// AnimChar bodies use the same native object/allocator ownership.
void __fastcall DestroyGameActor(NativeGameActorStorage*, std::uint32_t flags); //00424acc
std::uint32_t __fastcall LoadGameActor(NativeGameActorStorage*, const char*, std::uint32_t,
                                     std::uint8_t); //004254e4
std::uint32_t __fastcall SelectGameActorAnimation(NativeGameActorStorage*, const char*); //004263c4
void LoadGameActorAnimationSet(NativeActorAnimationSet&, const char*, NativeActorAnimationGraph&,
                             const foundation::DataBlock&); //00425ed4, RET0c
void BindGameActorMethods(NativeGamePlayerActorMethods&); //all47 native slots
void SetSpectatorGroupVisibility(const char*, std::uint32_t); //00426d34
void SetSpectatorMovementFilter(const char*); //00426db4

}

static_assert(sizeof(NativeActorAnimationChoice) == 0x0c);
static_assert(sizeof(NativeActorAnimationSet) == 0x38);
static_assert(offsetof(NativeActorAnimationSet, choices) == 0x14);
static_assert(offsetof(NativeActorAnimationSet, randomize) == 0x34);
static_assert(sizeof(NativeGameActorStorage) == 0x4c);
static_assert(offsetof(NativeGameActorStorage, character) == 0x08);
static_assert(offsetof(NativeGameActorStorage, className) == 0x10);
static_assert(offsetof(NativeGameActorStorage, groupName) == 0x20);
static_assert(offsetof(NativeGameActorStorage, state) == 0x34);
static_assert(offsetof(NativeGameActorStorage, sets) == 0x38);
static_assert(offsetof(NativeGameActorStorage, currentSet) == 0x48);
static_assert(offsetof(NativePlayerUserOptions, autoGBox) == 0x04);
static_assert(offsetof(NativeActorAnimationGraph, parameters) == 0xa8);
static_assert(offsetof(NativeActorAnimationGraph, postBlendNodes) == 0x84);
static_assert(offsetof(NativeActorAnimationGraph, animationNames) == 0xd4);
static_assert(offsetof(NativeActorAnimationGraph, animationNodes) == 0xf0);
static_assert(sizeof(NativeActorAnimationGraph) == 0x11c);
static_assert(offsetof(NativeActorAnimationDirectorMethods, findNode) == 0x0c);
static_assert(offsetof(NativeActorAnimationDirectorMethods, activate) == 0x2c);
static_assert(offsetof(NativeActorAnimationDirectorMethods, deactivate) == 0x30);
