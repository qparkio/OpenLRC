#pragma once

#include "scoreholder.h"

// Partial native types needed by scoreholder. Their unknown bytes and slots
// deliberately have no guessed gameplay/engine meaning. These views are not
// aliases for the current STL-based GamePlayer/DataBlock/IMemAlloc facades.
struct NativeScoreAllocator;
struct NativeScoreFile;
struct NativeScoreModifierOwner;
struct NativeGamePlayerActor;
struct NativeScoreVector;
struct NativeScoreEquipment;
struct NativeScoreCar;
struct lua_State;
namespace lrc::foundation { class IniReader; class DataBlock; }

struct NativeScoreAllocatorVTable {
    std::uintptr_t unknown00;
    std::uintptr_t unknown04;
    std::uint32_t (__thiscall* blockSize)(NativeScoreAllocator*, const void*); // +08
    std::uintptr_t unknown0c;
    void* (__thiscall* allocate)(NativeScoreAllocator*, std::uint32_t);        // +10
    std::uintptr_t unknown14;
    void (__thiscall* shrink)(NativeScoreAllocator*, void*, std::uint32_t);     // +18, Global007a7c64
    bool (__thiscall* hasCapacity)(NativeScoreAllocator*, void*, std::uint32_t); // +1c, 007a8814
    void* (__thiscall* reallocate)(NativeScoreAllocator*, void*, std::uint32_t); // +20
    void (__thiscall* release)(NativeScoreAllocator*, void*);                 // +24
};

struct NativeScoreAllocator {
    const NativeScoreAllocatorVTable* methods;
};

struct NativeScoreString {
    std::int32_t capacity;
    std::int32_t count; // includes the terminating NUL
    char* characters;
    NativeScoreAllocator* allocator;
};

struct NativeScorePlayerMethods {
    void (__thiscall* destroy)(NativeScorePlayer*, std::uint32_t); // +00, 004f48e4
};

struct NativeScorePlayer {
    const NativeScorePlayerMethods* methods; // +00, one-slot table009d08a0
    std::int32_t progressRank;        // +04, 004de2dc mode2
    std::int32_t rankingField;        // +08, compared by 00468368
    std::int32_t pendingScoreRank;    // +0c, 004de2dc mode1/5/6/7
    std::int32_t channelRank[3];      // +10/+14/+18, compared by 004dc8c0/cc/d8
    std::int32_t totalScoreRank;      // +1c, 004de2dc mode0
    std::int32_t counterRank;         // +20, 004de2dc mode3
    float finishTime;                // +24, 004dc968
    std::uint8_t unknown28;
    std::uint8_t cancelledRace;       // +29, 004f7438
    std::uint8_t unknown2a[2];
    std::int32_t raceStatus;          // +2c, seven status names; damage sets5
    float penaltyCharge;            //+30,004eb040 subtracts and clears this pending fine
    std::int32_t currentGameStage;   // +34, profile integer
    std::uint8_t needGameStageUpdateActions; // +38
    std::uint8_t haveWonTheGame;      // +39
    std::uint8_t unknown3a[2];
    float nitroEnergy;               // +3c
    float nitroIncreaseRate;         // +40, nitroTimeIncRate
    float nitroField44;              // +44
    float energyLimit;                // +48, 004d0901
    std::int32_t handleCapacity;     // +4c
    std::int32_t handleCount;        // +50
    std::int32_t* handles;           // +54, owned global-name references
    NativeScoreAllocator* handleAllocator; // +58
    std::int32_t currentCamera;      // +5c, global-name handle
    std::int32_t networkId;           // +60, 0054039c call in 004d5588
    NativeScoreString name;           // +64, count+68/characters+6c in 004d3162
    std::int32_t money;              // +74, 004f7674
    std::int32_t credit;             // +78
    std::uint8_t finished;            // +7c, profile isOut; primary comparison in 004dc968
    std::uint8_t loaderFlag7d;        // +7d, 00509fec sets1 for loaded replay cars
    std::uint8_t unknown7e[2];
    NativeScoreString configPath;    // +80..8f, native config String
    ScoreHolder* score;               // +90, dereferenced by 004d2148
    NativeScoreModifierOwner* liveCar; // +94, dereferenced by 00468368
    std::int32_t selectedCarIndex;   // +98
    std::int32_t carCapacity;        // +9c
    std::int32_t carCount;           // +a0
    NativeScoreCar** cars;          // +a4
    NativeScoreAllocator* carAllocator; // +a8
    NativeScoreProfileBlock* raceResult; // +ac
    NativeScoreProfileBlock* statistics; // +b0
    NativeScoreProfileBlock* profileBlockB4; // +b4
    NativeScoreProfileBlock* profileBlockB8; // +b8
    NativeGamePlayerActor* actorBC;  // +bc
    NativeGamePlayerActor* actorC0;  // +c0, physical driver
    std::int32_t registryIndex;     // +c4, constructor input
    std::int32_t currentPartIndex;   // +c8
    std::uint32_t unknowncc;
    std::int32_t characterIndex;    // +d0, 004f4fb8

    NativeScoreCar* getSelectedCar() const; // 004f5c18, partial GamePlayer access
    NativeScorePlayer* initialize(std::int32_t index); // 004f4be0
    void destroy(std::uint32_t flags); // 004f48e4 + 004f4904
    void setCharacter(std::int32_t index); // 004f4fb8
    void resetStatistics(); // 004f51b4
    void resetRaceResult(); // 004f72c8
    void loadConfig(const char*, lrc::foundation::IniReader&); // 004f7674, RET8
    void writeRaceResult(std::int32_t racePlace, std::int32_t ratingPlace); // 004f7438
    void releaseActors(); // 004f4b44
    bool isLocal() const noexcept; // 004f55c0
    void pushScoreDetails(struct lua_State*); // 004f55d4
    void pushRaceSummary(struct lua_State*); // 004f7554
    void setLiveCar(NativeScoreModifierOwner*); // 004f5504
    void setActorsVisible(std::uint8_t); // 004f5710
    void releaseCarResources(); // 004f6e28, actors and every garage resource
    bool hasGarageModel(const NativeScoreEquipment*) const; // 004f5f08
    NativeScoreCar* findGarageCar(const NativeScoreEquipment*) const; // 004f5f50
    bool hasDevice(const std::int32_t* handle) const; // 004f6fe8
    void addDevice(const char* name); // 004f7088
    bool saveProfile(lrc::foundation::DataBlock*, std::uint32_t unused); // 004f5f8c, RET8
    bool loadProfile(const lrc::foundation::DataBlock*, std::uint32_t unused); // 004f6250, RET8
    void beginRace(); // 004f73a0
    void createDriver(); // 004f57cc
    void createShopActor(const NativeScoreVector*, const NativeScoreVector*); // 004f59f8
    std::uint32_t setActorAnimation(std::int32_t); // 004f6e64
    void setShopActorPlacement(const NativeScoreVector*, const NativeScoreVector*); // 004f6ed4
};

static_assert(sizeof(NativeScorePlayer) == 0xd4);
static_assert(offsetof(NativeScorePlayer, configPath) == 0x80);
static_assert(offsetof(NativeScorePlayer, raceStatus) == 0x2c);
static_assert(offsetof(NativeScorePlayer, statistics) == 0xb0);
static_assert(offsetof(NativeScorePlayer, registryIndex) == 0xc4);

struct NativeScorePlayerTable {
    std::int32_t capacity;
    std::int32_t count;
    NativeScorePlayer** entries;
    NativeScoreAllocator* allocator;
};

// DataBlock itself stays opaque: the five observed methods are exposed as
// typed thiscall pointers for binding by the real Engine recovery. No synthetic
// DataBlock layout, parser or missing-service fallback is used here.
struct NativeScoreProfileApi {
    NativeScoreProfileBlock* (__thiscall* getOrAddBlock)(
        NativeScoreProfileBlock*, const char*);                             // 00686cb0
    std::int32_t (__thiscall* getNameId)(
        const NativeScoreProfileBlock*, const char*);                       // 00686d04
    const NativeScoreProfileBlock* (__thiscall* findBlock)(
        const NativeScoreProfileBlock*, std::int32_t, std::int32_t);         // 00686c78
    float (__thiscall* getReal)(
        const NativeScoreProfileBlock*, const char*, float);                // 00687524
    void (__thiscall* setReal)(
        NativeScoreProfileBlock*, const char*, float);                      // 00687c18
};

namespace lrc_score_host {
// Required bindings, with their original addresses. The Engine host supplies
// these; keeping them external prevents silently using guessed implementations.
extern NativeScoreAllocator* defaultAllocator;  // pointer at 009b6a28
extern NativeScoreAllocator* manager2Allocator; // pointer at 009b6a2c
extern NativeScoreAllocator* scoreAllocator;    // pointer at 009b6a30
extern NativeScoreAllocator* stringAllocator;   // pointer at 009b6a34
extern NativeScoreAllocator* temporaryAllocator;// pointer at 009b6a38
extern const NativeScoreProfileApi profileApi;
extern void (__thiscall* formatString)(NativeScoreString*, std::int32_t,
                                      const char*, const std::int32_t*);   // 00795b54
extern std::int32_t (__thiscall* appendString)(NativeScoreString*, const char*); // 00795a68
extern void (__thiscall* assignString)(NativeScoreString*, const char*); // 006b814c

NativeScoreFile* __fastcall openFile(const char* path, std::int32_t flags);  // 0079cb54
std::int32_t __fastcall fileSize(NativeScoreFile* file);                    // 0079d02c
void __fastcall readFile(NativeScoreFile* file, void* destination,
                         std::int32_t byteCount);                          // 0079cf68
std::int32_t __fastcall closeFile(NativeScoreFile* file);                   // 0079cf40
void __fastcall releaseAnyMemory(void* storage);                          // 007a792c
NativeScoreAllocator* requiredStringAllocator(); // 007a7e50, initialization getter
NativeScoreAllocator* requiredScoreAllocator(); // 007a7e44, existing bridge getter

// Generic native Tab insertion used only after realloc returns null.
// ECX=entries, EDX=capacity; the remaining arguments are on the stack.
std::int32_t __fastcall insertArray(
    void** entries, std::int32_t* capacity, std::int32_t* count,
    NativeScoreAllocator* allocator, std::int32_t at, std::int32_t added,
    std::int32_t itemBytes, const void* items, std::int32_t growth);         // 00796d70
}

namespace lrc_score_players {
// Native game globals; ownership/registration is supplied by the game host.
extern NativeScorePlayerTable& allPlayers;    // 00931d0c..00931d1b
extern NativeScorePlayerTable& activePlayers; // 00931d1c..00931d2b
extern NativeScorePlayer*& localPlayer;       // 00931d2c
extern std::int32_t& localActiveIndex;        // 0092aa08, initially -1
extern const char*& scoreTablePath;           // 0092aa0c

void rebuildActivePlayers();                                      // 004de924
NativeScorePlayer* __fastcall getActivePlayer(std::int32_t index);  // 004deaa0
std::int32_t getLocalActiveIndex();                                // 004deaac
std::int32_t getActivePlayerCount();                               // 004deab4
NativeScorePlayer* getLocalPlayer();                               // 004dad78
}

static_assert(sizeof(NativeScoreAllocator) == 4);
static_assert(offsetof(NativeScoreAllocatorVTable, blockSize) == 0x08);
static_assert(offsetof(NativeScoreAllocatorVTable, allocate) == 0x10);
static_assert(offsetof(NativeScoreAllocatorVTable, shrink) == 0x18);
static_assert(offsetof(NativeScoreAllocatorVTable, reallocate) == 0x20);
static_assert(offsetof(NativeScoreAllocatorVTable, hasCapacity) == 0x1c);
static_assert(offsetof(NativeScoreAllocatorVTable, release) == 0x24);
static_assert(sizeof(NativeScoreString) == 16);
static_assert(offsetof(NativeScorePlayer, rankingField) == 0x08);
static_assert(offsetof(NativeScorePlayer, score) == 0x90);
static_assert(offsetof(NativeScorePlayer, name) == 0x64);
static_assert(offsetof(NativeScorePlayer, networkId) == 0x60);
static_assert(offsetof(NativeScorePlayer, liveCar) == 0x94);
static_assert(offsetof(NativeScorePlayer, selectedCarIndex) == 0x98);
static_assert(offsetof(NativeScorePlayer, carCount) == 0xa0);
static_assert(offsetof(NativeScorePlayer, cars) == 0xa4);
static_assert(sizeof(NativeScorePlayerTable) == 16);
