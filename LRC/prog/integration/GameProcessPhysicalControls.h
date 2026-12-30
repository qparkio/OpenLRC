#pragma once
#include "GameJoystickProfiles.h"
#include "game/ScoreGameplayNative.h"
#include "core/GuiShortcutCreation.h"
#include "recovery/foundation_datablock.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessPhysics;
struct NativeNewGamePreviewObject;
struct NativeNewGamePreviewPosition;

//The two native Tab headers embedded in00931460. Element identity/stride is
//not asserted by this finite storage/lifetime slice; both native destructors
//release raw storage through the captured009b6a30 allocator without iterating
//elements. Future genuine consumers must establish their own typed views.
struct NativePhysicalSceneOwnedTab {
    std::int32_t capacity,count;
    void* entries;
    NativeScoreAllocator* allocator;
};

//Original static PhysicalScene backing00931460..009315d7. CRT004a94ec
//contains its inline ctor004a969a..004a97c4; exit004a9910 destroys35
//ClassIds and the two captured Tabs. The already composed input fields live
//INSIDE this one backing object, not in a second scene/control copy.
//field00 starts as the original table identity. Race composition replaces it
//with the relocated14-slot method table before native scene dispatch.
//Storage lifetime belongs to GameProcessPhysicalControls, not this address.
struct NativePhysicalSceneStorage {
    std::uint32_t originalTableToken; //+00,009c97e0; destroyed009c93d8
    NativeNewGamePreviewObject* cameraCatalog; //+04,004b5878 borrowed catalog
    NativeNewGamePreviewPosition* cameraPosition; //+08,006f1594 producer
    NativeScoreTransform cameraTransform; //+0c,BSS0; activation constructs identity
    NativeJoystickDevice* joystick; //+3c borrowed during activation
    NativeJoystickParameters joystickParameters; //+40
    NativePhysicalForceEffect* inputObjects[5]; //+88 spring, reserved, three periodic effects
    std::uint32_t field9c,fieldsA0[3];
    NativePhysicalSceneOwnedTab firstOwnedTable; //+ac,allocator+b8
    NativePhysicalSceneOwnedTab secondOwnedTable; //+bc,allocator+c8
    input::GuiShortcutSet* vehicleShortcuts; //+cc,0093152c
    std::int32_t vehicleClasses[35]; //+d0..158,00931530..009315b8
    std::uint32_t field15c;
    std::uint8_t flag315c0,untouched161[3]; //+160,CRT0
    std::uint32_t fields164[2];
    std::uint8_t flag315cc,initialized,flag315ce,flag315cf; //+16c..16f,1/0/0/0
    void* sceneContext; //+170,009315d0,same canonical physical/runtime cell
    void* field174; //+174,activation release+0c interface remains unclassified

    template<class ReleaseName>
    void releaseOwnedData(ReleaseName releaseName) {
        for (auto index = sizeof(vehicleClasses) / sizeof(vehicleClasses[0]); index > 0; --index) {
            auto& id = vehicleClasses[index - 1];
            if (id != -1) releaseName(id);
            id = -1;
        }
        for (auto* table : {&secondOwnedTable, &firstOwnedTable}) {
            if (table->entries) table->allocator->methods->release(table->allocator, table->entries);
            table->entries = nullptr;
            table->count = table->capacity = 0;
        }
    }
};

//004a9cc8 fills all eighty float cells of the real devices configuration.
//Offset0 is nitro_cost/adrenalinCost009315e0, not a separate control owner.
struct NativePhysicalDeviceParameters { float values[80]; };
struct NativePhysicalControlBindingsState {
    input::GuiShortcutSet*& vehicleShortcuts; //0093152c
    std::int32_t (&vehicleClasses)[35]; //00931530..009315b8, original ClassId array
    std::uint8_t& initialized; //009315cd, set only after real scene registration+cfg
    std::uint8_t& flag315cf;
    void*& sceneContext; //009315d0, same future physical/runtime scene cell
    NativePhysicalDeviceParameters& deviceParameters; //009315e0..0093171c
    input::GuiShortcutSet*& replayShortcuts; //009320c4, created but NOT enabled by005120dc
    std::int32_t (&replayClasses)[6]; //009320c8..dc
    std::uint8_t& replayInitialized; //009320e0
    float (&nitroValues)[5]; //0092a784..0092a794
    NativeScoreVehicle*& currentVehicle; //00931818, one canonical process cell
};

//The callbacks are the original scene/HUD consumers. No successful default
//is supplied; RegisterPhysicalScene must register the genuine00931460 scene.
//Merely creating input names/configuration does not satisfy this dependency.
class GamePhysicalControlSceneServices {
public:
    virtual ~GamePhysicalControlSceneServices()=default;
    virtual void RegisterPhysicalScene()=0; //006d21d4,canonical scene00931460
    virtual std::uint8_t HudEnabled() const=0; //0092a674
    virtual std::int32_t GameMode() const=0; //00931ec0,virtual+04
    virtual void SelectHudVehicle(NativeScoreVehicle*)=0; //0051fbb8
    virtual void LoadHudMenu()=0; //00521a44
};

input::GuiShortcutCreationBindings GamePhysicsShortcutCreationBindings(GameProcessFoundation&);
//007a792c for native shortcut objects; runtime's context is GameProcessFoundation*.
void DeleteGamePhysicsShortcutSet(void*,input::GuiShortcutSet*);

class GameProcessPhysicalControls final {
public:
    GameProcessPhysicalControls(GameProcessFoundation&,GameProcessPhysics&,
        input::GuiShortcutCreationContext&,foundation::GlobalNameMap** expectedInputNames=nullptr);
    ~GameProcessPhysicalControls();
    GameProcessPhysicalControls(const GameProcessPhysicalControls&)=delete;
    GameProcessPhysicalControls& operator=(const GameProcessPhysicalControls&)=delete;
    void Activate(); //publishes canonical storage; acquires no input/render object
    void Shutdown(); //after native scene callbacks, before shortcut names/physics/heap
    static GameProcessPhysicalControls& Required();
    NativePhysicalControlBindingsState State() noexcept;
    //Borrowed canonical data only. Never pass this backing to a scene registry
    //or native virtual call until the genuine14-slot methods are bound.
    NativePhysicalSceneStorage& SceneStorage() noexcept;
    bool SceneStorageAlive() const noexcept;
    NativeScoreVehicle*& CurrentVehicle() noexcept;
    void BindSceneServices(GamePhysicalControlSceneServices&) noexcept;
    bool SceneInitializationAvailable() const noexcept;
    void Initialize(std::uint8_t enabled); //004aa820; fails before mutation if scene/HUD unbound
    void AcquireVehicleBindings(); //genuine35 IDs+vehicle shortcut prefix; never sets initialized
    void InitializeReplayBindings(); //complete005120dc,six IDs and disabled replay set
    void ReleaseReplayShortcutSet();
    void ReleaseReplayClassIds();
    bool LoadDeviceConfiguration(); //actual resources/game/devices.blk,004a9cc8
    void LoadDeviceConfiguration(const foundation::DataBlock&);
    void LoadNitroConfiguration(); //004aaea9..004aaf91,sole lazy Factory carcommon/nitro section
private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
static_assert(sizeof(lrc::game::NativePhysicalDeviceParameters)==0x140);
static_assert(sizeof(lrc::game::NativePhysicalSceneOwnedTab)==0x10);
static_assert(sizeof(lrc::game::NativePhysicalSceneStorage)==0x178);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,cameraCatalog)==0x04);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,cameraTransform)==0x0c);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,joystick)==0x3c);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,inputObjects)==0x88);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,firstOwnedTable)==0xac);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,secondOwnedTable)==0xbc);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,vehicleShortcuts)==0xcc);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,vehicleClasses)==0xd0);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,flag315c0)==0x160);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,flag315cc)==0x16c);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,initialized)==0x16d);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,flag315cf)==0x16f);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,sceneContext)==0x170);
static_assert(offsetof(lrc::game::NativePhysicalSceneStorage,field174)==0x174);
