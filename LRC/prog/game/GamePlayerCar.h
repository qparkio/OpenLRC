#pragma once

#include "ScoreNativeStorage.h"
#include <cstddef>
#include <cstdint>

struct NativeScoreVehicle;
struct NativeScoreCar;
struct NativeScoreEquipment;
namespace lrc::foundation { class DataBlock; }
namespace lrc::resources { class GameResources; }

struct NativeScoreVehicleTransientState {
    std::uint8_t unknown00[8];
    std::uint8_t field08;
    std::uint8_t field09;
};

struct NativeGarageUpgradeResource;
struct NativeGarageUpgradeResourceMethods {
    std::uintptr_t unknown00[19];
    std::int32_t (__thiscall* upgradeCount)(NativeGarageUpgradeResource*); // +4c
    std::uintptr_t unknown50;
    NativeScoreString* (__thiscall* upgradeName)(NativeGarageUpgradeResource*, std::int32_t); //+54
    std::int32_t (__thiscall* upgradeLevelCount)(NativeGarageUpgradeResource*, std::int32_t); //+58
    std::uintptr_t unknown5c[2];
    std::int32_t (__thiscall* upgradePrice)(NativeGarageUpgradeResource*, std::int32_t, std::int32_t); //+64
    std::uintptr_t unknown68[2];
    std::int32_t (__thiscall* upgradeType)(NativeGarageUpgradeResource*, std::int32_t); //+70
    std::int32_t (__thiscall* upgradeLevel)(NativeGarageUpgradeResource*, std::int32_t, std::int32_t); //+74
    NativeScoreString* (__thiscall* writeUpgradeName)(NativeGarageUpgradeResource*,
        NativeScoreString*, std::int32_t, std::int32_t); //+78, RET0c
};
struct NativeGarageUpgradeResource {
    const NativeGarageUpgradeResourceMethods* methods;
};

// Eight-byte resource owner at model+44 and garage-car+1c8.
// The model is borrowed; the vehicle is released by 004f9d94.
struct NativeGarageCarResource {
    NativeScoreEquipment* model;
    NativeScoreVehicle* vehicle;
};

// CarModel, allocated as 0x60 bytes by 004fc0f4. Its equipment levels are
// read by ScoreHolder; it is also the object returned by ModelIndex.
struct NativeScoreEquipment {
    std::int32_t defaultColors[3];      // +00/+04/+08
    NativeGarageUpgradeResource* tunerResources[3]; // +0c/+10/+14
    NativeScoreString modelName;        // +18, lookup at 004fa61c
    NativeScoreString bodyName;         // +28
    std::uint8_t cabrio;                // +38
    std::uint8_t unknown39[3];
    std::int32_t price;                 // +3c
    std::uint8_t enabledInShop;         // +40
    std::uint8_t unknown41[3];
    NativeGarageCarResource resource;   // +44
    NativeScoreVehicle* placementVehicle; // +4c, borrowed scene placement
    std::uint32_t unknown50;            // ctor writes zero
    std::int32_t levels[3];             // +54/+58/+5c
};

struct NativeGarageGear {
    float ratio;
    float minimumRpm;
    float maximumRpm;
};
struct NativeGarageDynamicData {
    float velocity;                    // +00, vel / float32(3.6)
    float acceleration;                // +04, acc
    float control;                     // +08, ctrl
    float mass;                        // +0c, mass
};

struct NativeGarageUpgrade {
    std::int32_t resourceIndex;         // +00, 0..2
    std::int32_t upgradeIndex;          // +04
    std::int32_t level;                 // +08
    std::int32_t ownedLevel;            // +0c
    ScoreNativeTable<std::int32_t> owned; // +10
};
using NativeGarageUpgrades = ScoreNativeTable<NativeGarageUpgrade>;

struct NativeGarageVinyl {
    NativeScoreString name;
    std::uint32_t color;                // +10, E3DCOLOR
};
struct NativeGarageVinylHolder {
    NativeScoreCar* car;                // +00, borrowed owner
    ScoreNativeTable<NativeGarageVinyl*> parts[5]; // +04
};

// Garage configuration 004f894c, allocated as 0x224 bytes. This is distinct
// from live GamePlayerCar/NativeScoreModifierOwner used by scoring.
// The constructor does not initialize its gearbox prefix or opaque fields.
struct NativeScoreCar {
    std::uint8_t unknown00[0x0c];
    NativeGarageGear gears[32];          // +0c..18b, no native range clamp
    std::int32_t gearCount;              // +18c
    std::uint8_t unknown190[0x14];
    std::uint8_t haveCustomGearBox;       // +1a4
    std::uint8_t unknown1a5[3];
    NativeGarageDynamicData dynamicData; // +1a8
    std::uint8_t haveDynamicData;         // +1b8
    std::uint8_t unknown1b9[3];
    NativeGarageUpgrades* upgrades;      // +1bc, owned 0x10-byte Tab
    NativeScoreProfileBlock* colors;     // +1c0, owned DataBlock
    NativeScoreEquipment* equipment;     // +1c4, borrowed CarModel
    NativeGarageCarResource resource;    // +1c8
    NativeGarageVinylHolder vinyls;       // +1d0
};

struct NativeGarageCarClass {
    NativeScoreEquipment* raceModel;
    ScoreNativeTable<NativeScoreEquipment*> civilianModels; // +04
    std::uint32_t unknown14;
};
struct NativeGarageModelRegistryMethods;
struct NativeGarageModelRegistry {
    const NativeGarageModelRegistryMethods* methods;
    ScoreNativeTable<NativeGarageCarClass> classes; // +04
    ScoreNativeTable<NativeScoreEquipment*> models; // +14, owns model objects
    ScoreNativeTable<NativeScoreEquipment*> modelOrder; // +24, borrowed
    ScoreNativeTable<std::int32_t> newGameOrder; // +34, indices into modelOrder
    ScoreNativeTable<std::int32_t> newGameAiOrder; // +44
};
struct NativeGarageModelRegistryMethods {
    void (__thiscall* destroy)(NativeGarageModelRegistry*, std::uint32_t); // 009d11b4
};

namespace lrc::game {

class GameFoundationBridge;
class ScoreReplayServices;

struct NativeGarageSpatialBranch { void* children[8]; };
struct NativeGarageSpatialRoot {
    NativeGarageSpatialBranch branch;
    std::int32_t coordinates[3]; // +20/+24/+28
};
struct NativeGarageVehicleRecord {
    NativeScoreVehicle* vehicle;
    std::uint32_t unknown04;
};
// Discontiguous real world and garage globals, supplied by their owner. The
// registeredVehicles reference is also ReplayState::vehicles (0093130c).
struct NativeGarageState {
    NativeGarageModelRegistry*& models; // 00931f08
    std::int32_t& registryInstances;    // 00931f2c
    NativeScoreProfileBlock*& emptyBlock; // 009a10e8
    ScoreNativeTable<NativeGarageSpatialRoot*>& spatialRoots; // 00931228
    std::int32_t& spatialDepth;          // 00931238
    std::int32_t& spatialSpan;           // 0093123c
    ScoreNativeTable<NativeScoreVehicle*>& activeVehicles; // 00931240
    ScoreNativeTable<NativeScoreVehicle*>& sparseVehicles; // 00931250
    ScoreNativeTable<NativeScoreVehicle*>& allVehicles;    // 00931260
    ScoreNativeTable<NativeGarageVehicleRecord>& vehicleRecords; // 00931290
    ScoreNativeTable<NativeScoreVehicle*>& registeredVehicles;   // 0093130c
};

class GamePlayerCarServices {
    friend class GameProcessCarPhysicalPreparation; //native004870a4 lifetime for0xa20 BaseStorage only
public:
    GamePlayerCarServices(NativeGarageState, GameFoundationBridge&,
                         ScoreReplayServices&, resources::GameResources&) noexcept;
    ~GamePlayerCarServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePlayerCarServices& Required();

    NativeGarageModelRegistry* ModelRegistry(); // 004fc0bc / 004f8144
    void LoadModels(NativeGarageModelRegistry&); // 004fc0f4
    void ClearModels();                         // 004f7ce0
    void DestroyRegistry(NativeGarageModelRegistry&, std::uint32_t flags); // 004f792c
    void DestroyRegistryBase(NativeGarageModelRegistry&, std::uint32_t flags); // 004f7b80
    NativeScoreEquipment* FindModel(const char*); // 004fa61c
    bool LoadBlock(foundation::DataBlock&, const char*); // 00682160
    foundation::DataBlock& EmptyBlock();         // 009a10e8 + 00684e80
    NativeScoreProfileBlock*& EmptyBlockStorage() noexcept; //009a10e8,borrow without reset
    void ReleaseResource(NativeGarageCarResource&); // 004f9d94
    void RegisterSleepingVehicle(NativeScoreVehicle*);
    void RegisterActiveVehicle(NativeScoreVehicle*); // 0048664c, active branch
    void RegisterConstructedVehicle(NativeScoreVehicle*); // 00486fd8, allVehicles plus flag0x100
    void RemoveConstructedVehicleStorage(NativeScoreVehicle*); //004870a4 first loop, partial-ctor cleanup

    void DetachVehicle(NativeScoreVehicle*);     // 00487150
    void RemoveVehicle(NativeScoreVehicle*);     // 004870a4
    void RemoveSpatialVehicle(NativeScoreVehicle*); // 00473d80

private:
    void InitializeModel(NativeScoreEquipment&, const foundation::DataBlock&); // 004fbafc
    void DestroyModel(NativeScoreEquipment&, std::uint32_t); // 004f7c04 / 004f7c24

    NativeGarageState state_;
    GameFoundationBridge& foundation_;
    ScoreReplayServices& descriptionLoader_;
    resources::GameResources& resources_;
};

NativeScoreEquipment* ModelIndex(const char*); // 004fa61c, returns a pointer
NativeScoreEquipment* ModelAt(std::int32_t); //004f7e54,modelOrder bounds lookup
void ReleaseGarageModel(NativeScoreEquipment*); //004f88a0
NativeScoreCar* InitializeGarageCar(NativeScoreCar*, NativeScoreEquipment*); // 004f894c
void DestroyGarageCar(NativeScoreCar*, std::uint32_t flags); // 004f48c4 / 004f9cb4
void ReleaseGarageCarResource(NativeScoreCar*); // 004fba9c / 004f9d94
void AddGarageCar(NativeScorePlayer*, NativeScoreEquipment*, bool select); // 004f5d18
bool LoadCarConfiguration(NativeScoreCar*, const foundation::DataBlock*, bool loadModel); // 004fa304
void LoadGarageCustomGearbox(NativeScoreCar*, const foundation::DataBlock&); //004fa6ac
bool SaveCarConfiguration(NativeScoreCar*, foundation::DataBlock*); // 004f9dd8
void ReloadGarageModels(); // 004fce18
void ClearGaragePlacedVehicles(); // 004f7e08, releases model.resource and clears borrowed placement
// Retain a successfully prepared replacement until the selection is committed.
void ClearGaragePlacedVehiclesExcept(NativeScoreEquipment* keep);
void ApplyGarageCarAppearance(NativeScoreCar*, bool); // 004fb0e4, five stored colors and vinyls
void SetGarageCarColor(NativeScoreCar*, std::int32_t part, std::int32_t group,
    std::int32_t color, bool apply); //004f8c94
bool LoadGameDataBlockFile(foundation::DataBlock&, const char*); // 00682160
void SetGarageCarEnabled(NativeScoreCar*, bool enabled, bool instantiate); // 004fb144
void SetGarageModelEnabled(NativeScoreEquipment*, std::uint8_t enabled,
    std::uint8_t instantiate); //004fb204,model+44 resource; enabled byte is retained
void SetGarageResourceEnabled(NativeGarageCarResource*, std::uint8_t); //004fba14
void ApplyGarageUpgrades(NativeGarageUpgrades*, NativeScoreVehicle*); //00503600
void RandomizeGarageUpgrades(NativeGarageUpgrades&, NativeScoreEquipment&, float); //005039a4
void RestoreActiveGarageUpgrades(NativeGarageUpgrades*); //005035c4,+08 to+0c for every record
void GetGarageCarStoredColor(NativeScoreCar*, std::int32_t part,
    std::int32_t* group, std::int32_t* color); //004fae20
void RemoveGarageModelFromShop(NativeScoreEquipment*); //004f7e84,modelOrder removal
void SelectGarageCar(NativeScorePlayer*, std::int32_t, bool); // 004f5c94
void SelectGarageCarModel(NativeScorePlayer*, NativeScoreEquipment*, bool); //004f5c48
void PushGarageCarPaintPreset(NativeScoreCar*); //004fab10
bool ApplyRandomGarageCarPaintPreset(NativeScoreCar*); //004fabf0
void SetActiveGarageUpgrade(NativeGarageUpgrades*, std::int32_t resourceIndex,
    std::int32_t upgradeIndex, std::int32_t level); //00503708, writes+0c
void SetCurrentGarageUpgrade(NativeGarageUpgrades*, std::int32_t resourceIndex,
    std::int32_t upgradeIndex, std::int32_t level); //0050374c, writes+08 and owned list
std::int32_t CurrentUpgradeLevel(const NativeGarageUpgrades*, std::int32_t resourceIndex,
    std::int32_t upgradeIndex); //005038fc,first matching+08 or zero
std::int32_t IsUpgradeLevelOwned(const NativeGarageUpgrades*, std::int32_t resourceIndex,
    std::int32_t upgradeIndex, std::int32_t level); //0050393c,native EAX zero/one

}

static_assert(sizeof(NativeGarageCarResource) == 8);
static_assert(sizeof(NativeScoreEquipment) == 0x60);
static_assert(offsetof(NativeScoreEquipment, modelName) == 0x18);
static_assert(offsetof(NativeScoreEquipment, bodyName) == 0x28);
static_assert(offsetof(NativeScoreEquipment, resource) == 0x44);
static_assert(offsetof(NativeScoreEquipment, levels) == 0x54);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradeCount) == 0x4c);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradeName) == 0x54);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradeLevelCount) == 0x58);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradePrice) == 0x64);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradeType) == 0x70);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, upgradeLevel) == 0x74);
static_assert(offsetof(NativeGarageUpgradeResourceMethods, writeUpgradeName) == 0x78);
static_assert(sizeof(NativeGarageGear) == 0x0c);
static_assert(sizeof(NativeGarageDynamicData) == 0x10);
static_assert(sizeof(NativeGarageUpgrade) == 0x20);
static_assert(offsetof(NativeGarageUpgrade, owned) == 0x10);
static_assert(sizeof(NativeGarageVinyl) == 0x14);
static_assert(sizeof(NativeGarageVinylHolder) == 0x54);
static_assert(sizeof(NativeScoreCar) == 0x224);
static_assert(offsetof(NativeScoreCar, gears) == 0x0c);
static_assert(offsetof(NativeScoreCar, gearCount) == 0x18c);
static_assert(offsetof(NativeScoreCar, haveCustomGearBox) == 0x1a4);
static_assert(offsetof(NativeScoreCar, dynamicData) == 0x1a8);
static_assert(offsetof(NativeScoreCar, haveDynamicData) == 0x1b8);
static_assert(offsetof(NativeScoreCar, upgrades) == 0x1bc);
static_assert(offsetof(NativeScoreCar, colors) == 0x1c0);
static_assert(offsetof(NativeScoreCar, equipment) == 0x1c4);
static_assert(offsetof(NativeScoreCar, resource) == 0x1c8);
static_assert(offsetof(NativeScoreCar, vinyls) == 0x1d0);
static_assert(sizeof(NativeGarageCarClass) == 0x18);
static_assert(sizeof(NativeGarageModelRegistry) == 0x54);
static_assert(offsetof(NativeGarageModelRegistry, models) == 0x14);
static_assert(offsetof(NativeGarageModelRegistry, newGameAiOrder) == 0x44);
