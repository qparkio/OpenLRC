#pragma once

#include "GameActorEngine.h"

// Actual A2D owner005b6550/005b86e0, not an overlay on the semantic
// dagor animation resource. Key data and names are borrowed from backingData;
// masked owners retain source and allocate only their descriptor arrays.
struct NativeActorVectorKey { float coefficients[12]; }; //native stride0x30
struct NativeActorQuaternionKey { float coefficients[16]; }; //native stride0x40
struct NativeActorScalarKey { float coefficients[4]; }; //V200 stride0x10
struct NativeActorAnimationTrack {
    union {
        void* raw;
        NativeActorVectorKey* vectors;
        NativeActorQuaternionKey* quaternions;
        NativeActorScalarKey* scalars;
    } keys; //+00
    std::int32_t* ticks; //+04
    std::int32_t count; //+08
};
struct NativeActorAnimationChannel {
    NativeActorAnimationTrack* tracks; //+00
    std::int32_t count; //+04
    const char** names; //+08
    float* weights; //+0c
    std::uint32_t semantic; //+10
};
struct NativeActorAnimationLabel { char* name; std::int32_t tick; };
struct NativeActorAnimationResource {
    NativeActorReferenceObject reference; //+00, table009e37c0
    NativeActorAnimationChannel* vectorChannels; //+0c
    std::int32_t vectorChannelCount; //+10
    NativeActorAnimationChannel* quaternionChannels; //+14
    std::int32_t quaternionChannelCount; //+18
    NativeActorAnimationChannel* scalarChannels; //+1c
    std::int32_t scalarChannelCount; //+20
    NativeActorAnimationLabel* labels; //+24
    std::int32_t labelCount; //+28
    NativeActorAnimationChannel position; //+2c
    NativeActorAnimationChannel scale; //+40
    NativeActorAnimationChannel rotation; //+54
    NativeActorAnimationTrack linearVelocity; //+68
    NativeActorAnimationTrack angularVelocity; //+74
    void* backingData; //+80, owner only when source==NULL
    NativeActorAnimationResource* source; //+84, owned Ptr
};
struct NativeActorAnimationCacheRecord { char* filename; NativeActorAnimationResource* resource; };

namespace lrc::game {

class GameActorResourceServices {
public:
    explicit GameActorResourceServices(ScoreNativeTable<NativeActorAnimationCacheRecord>&);
    ~GameActorResourceServices();
    void Activate();
    void Deactivate() noexcept;
    static GameActorResourceServices& Required();
    ScoreNativeTable<NativeActorAnimationCacheRecord>& animations; //canonical009332e0..ec
};

NativeActorAnimationResource* ConstructNativeActorAnimationResource(NativeActorAnimationResource*); //005b6550
void DestroyNativeActorAnimationResource(NativeActorAnimationResource*, std::uint32_t flags); //005b5c24/44
std::uint8_t LoadNativeActorAnimationResource(NativeActorAnimationResource&,
    foundation::FileInput&, NativeScoreAllocator*); //005b6644, actual stream owner
void ClearNativeActorAnimationCommonChannels(NativeActorAnimationResource&); //005b5fec
void SelectNativeActorAnimationCommonChannels(NativeActorAnimationResource&, NativeScoreAllocator*); //005b7374
NativeActorAnimationChannel* FindNativeActorAnimationChannel(NativeActorAnimationChannel*,
    std::int32_t count, std::uint32_t semantic); //inlined reverse search
NativeActorAnimationTrack* FindNativeActorAnimationTrack(NativeActorAnimationChannel*, const char*); //reverse, stricmp
std::int32_t FindNativeActorAnimationLabel(NativeActorAnimationResource&, const char*,
    std::uint8_t required); //005b61a8, forward search, missing=-1 after diagnostic
NativeActorAnimationResource* ConstructMaskedNativeActorAnimationResource(
    NativeActorAnimationResource*, NativeActorAnimationResource*, const foundation::NameMap32&,
    NativeScoreAllocator*); //005b86e0, actual thiscall constructor has3 stack parameters
NativeActorAnimationResource* __fastcall LoadNativeActorAnimation(const char*); //005b6274, owned reference
NativeActorAnimationResource* __fastcall LoadMaskedNativeActorAnimation(const char*,
    const foundation::NameMap32*); //005b6224, owned reference
NativeActorAnimationResource* __cdecl CreateMaskedNativeActorAnimation(
    NativeActorAnimationResource*, const foundation::NameMap32*); //allocation/ctor adapter; caller adds reference
void ClearNativeActorAnimationCache(); //005b90c8, explicit native lifecycle

}

static_assert(sizeof(NativeActorVectorKey) == 0x30);
static_assert(sizeof(NativeActorQuaternionKey) == 0x40);
static_assert(sizeof(NativeActorScalarKey) == 0x10);
static_assert(sizeof(NativeActorAnimationTrack) == 0x0c);
static_assert(sizeof(NativeActorAnimationChannel) == 0x14);
static_assert(sizeof(NativeActorAnimationLabel) == 8);
static_assert(sizeof(NativeActorAnimationResource) == 0x88);
static_assert(offsetof(NativeActorAnimationResource, position) == 0x2c);
static_assert(offsetof(NativeActorAnimationResource, rotation) == 0x54);
static_assert(offsetof(NativeActorAnimationResource, source) == 0x84);
static_assert(sizeof(NativeActorAnimationCacheRecord) == 8);
