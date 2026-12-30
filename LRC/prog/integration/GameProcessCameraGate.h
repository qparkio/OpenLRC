#pragma once
#include "GameCameraSelection.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
struct NativeCameraGateBacking;

//The genuine13-slot00A00A98 interface. This is DIFFERENT from the common
//GameExtendedSceneMethods family: +04 takes one stack word, for example.
//Unclassified forwarding words retain their exact native ABI; their gameplay
//meaning is deliberately not guessed. Empty +08 returns0, empty +2C returns1.
struct NativeCameraGateMethods {
    void (__thiscall* destroy)(NativeCameraGateBacking*,std::uint32_t); //006DFCC4,RET4
    void (__thiscall* forward04)(NativeCameraGateBacking*,std::uint32_t); //006E0DF8,RET4
    NativeReplayCameraController* (__thiscall* controller)(NativeCameraGateBacking*); //006E0D44
    void (__thiscall* unused0C)(NativeCameraGateBacking*); //00453994,actual RET0
    void (__thiscall* start)(NativeCameraGateBacking*); //006E0D54
    void (__thiscall* stop)(NativeCameraGateBacking*); //006E0D64
    void (__thiscall* forward18)(NativeCameraGateBacking*,std::uint32_t); //006E0D74,RET4
    void (__thiscall* forward1C)(NativeCameraGateBacking*, NativeScoreTransform* inverse, NativeScoreTransform* world); //006E0D88,RET8
    void (__thiscall* forward20)(NativeCameraGateBacking*,std::uint32_t); //006E0DA0,RET4
    void (__thiscall* unused24)(NativeCameraGateBacking*,std::uint32_t); //004010C4,actual RET4
    void (__thiscall* unused28)(NativeCameraGateBacking*,std::uint32_t); //004010C4,actual RET4
    std::uint32_t (__thiscall* forward2C)(NativeCameraGateBacking*,std::uint32_t); //006E0DB4,RET4
    void (__thiscall* forward30)(NativeCameraGateBacking*); //006E0DD0
};
struct NativeCameraGateBacking {
    const NativeCameraGateMethods* methods;
    std::uint32_t field04;
    std::int32_t field08;
    std::uint8_t enabled0C,enabled0D,untouched0E[2];
    std::uint32_t field10,field14;
    ScoreNativeTable<void*> eventRecords; //+18,captured009B6A34,NOT a second input owner
    ScoreNativeTable<NativeReplaySceneGroup*> groupRecords; //+28,getter007A7E44=Score/M3
    std::int32_t selected; //+38
    NativeReplaySceneStage* current; //+3C
};

void __fastcall ClearCameraGroups(NativeCameraGateBacking*);

//Canonical static00931420 lifetime, captured native Tabs, genuine owned stage
//groups and the EXISTING CameraSelection services. No camera stage/controller
//is synthesized. PhysicalScene and VehicleRuntime must borrow this same gate.
//The forwarding methods preserve each original empty-stage result.
class GameProcessCameraGate final {
public:
    explicit GameProcessCameraGate(GameProcessFoundation&);
    ~GameProcessCameraGate();
    GameProcessCameraGate(const GameProcessCameraGate&)=delete;
    GameProcessCameraGate& operator=(const GameProcessCameraGate&)=delete;
    void Activate();
    bool Active() const noexcept;
    static GameProcessCameraGate& Required();
    NativeReplaySceneGate& Native(); //exact native prefix,never semantic C++vtable
    NativeCameraGateBacking& Backing();
    GameCameraSelectionServices& Selection();
    NativeReplaySceneGroup* CreateGroup(std::uint32_t select); //006E00C4,low byte
    //Transfers one genuinely complete13-slot stage's existing owned lifetime.
    //The original release+0C must destroy that stage. No AddRef is invented.
    //null is the original no-insertion branch. Duplicate owning pointers reject.
    void AddStage(NativeReplaySceneGroup&,NativeReplaySceneStage*,std::uint32_t select); //006E02AC
    void Select(std::int32_t group,std::uint32_t stageMask); //existing006E053C
    NativeReplaySceneStage* Current(); //existing006E0BC4 updates the real+3C cell
    void Validate() const;
    void Clear(); //006E0064,each genuine group/stage then captured Tab
    void Shutdown(); //Clear before004A97F8-equivalent raw member destruction
    //Canonical static backing cannot be scalar-deleted. Native caller contract
    //requires Clear first and flags0 for this sole static instance.
    void DestroyStaticMembers(NativeCameraGateBacking*,std::uint32_t flags);
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
static_assert(sizeof(lrc::game::NativeCameraGateMethods)==0x34);
static_assert(sizeof(lrc::game::NativeCameraGateBacking)==0x40);
static_assert(sizeof(lrc::game::NativeCameraGateBacking)==sizeof(lrc::game::NativeReplaySceneGate));
static_assert(offsetof(lrc::game::NativeCameraGateBacking,eventRecords)==0x18);
static_assert(offsetof(lrc::game::NativeCameraGateBacking,groupRecords)==0x28);
static_assert(offsetof(lrc::game::NativeCameraGateBacking,selected)==0x38);
static_assert(offsetof(lrc::game::NativeCameraGateBacking,current)==0x3C);
