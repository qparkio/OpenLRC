#pragma once
#include "GamePhysicalSceneEnvironment.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameEditorEnvironmentRuntime;
struct NativeEditorEnvironmentRuntimeBindings;

//The five zero BSS cells are shared by the physical-camera leaves, the genuine
//editor constructor and its teardown. They are not another CameraSelection.
struct NativeEditorEnvironmentDefaults {
    float horizontalAngle; //009a1ec0
    float verticalAngle; //009a1ec4
    NativeScoreVector position; //009a1ec8/cc/d0
};

//The sole five-word defaults/controller cell owner. The explicit DATA APIs
//prepare an unpublished0xe8 record and8-byte callback. ComposeRuntime adds
//the complete ordinary006f8958 lifecycle and genuine7/2-slot interfaces;
//only Runtime.Initialize publishes them to009a1ed4/SetGameVideoFramePainter.
//Keep this owner alive through Foundation.RunProcessExits: the canonical
//accelerator Tabs retain their original registered CRT finalizers.
class GameProcessEditorEnvironment final {
public:
    static constexpr std::uint32_t OriginalControllerTable=0x00a01b24;
    static constexpr std::uint32_t OriginalRenderCallbackTable=0x00a01b1c;
    explicit GameProcessEditorEnvironment(GameProcessFoundation&);
    ~GameProcessEditorEnvironment();
    GameProcessEditorEnvironment(const GameProcessEditorEnvironment&)=delete;
    GameProcessEditorEnvironment& operator=(const GameProcessEditorEnvironment&)=delete;
    void ActivateBindings(); //sole cells only; no editor.cfg/land.cfg load or GPU
    void ComposeRuntime(NativeEditorEnvironmentRuntimeBindings);
    GameEditorEnvironmentRuntime& Runtime();
    static GameProcessEditorEnvironment& Required();
    void Shutdown(); //full runtime Release first; then unpublished DATA/aux storage
    NativePhysicalSceneEnvironmentState CameraState(); //borrow these sole cells
    NativeEditorEnvironmentDefaults& Defaults();
    GameProcessFoundation& Foundation() noexcept;
    NativeGameEditorEnvironment* PrepareControllerData();
    //The supplied allocation must be genuine manager2-owned0xe8 native POD
    //storage. Successful initialization transfers storage ownership to this
    //owner; release it only with DestroyPreparedControllerData. This permits
    //testing ctor-preserved bytes without clearing the allocation.
    void InitializeControllerData(NativeGameEditorEnvironment&);
    void DestroyPreparedControllerData(NativeGameEditorEnvironment*);
    //006f1994 body and006f1974 scalar split. Native flags0 retires callback
    //and persists defaults without freeing the0xe8 allocation; flags1 frees.
    void DestroyNativeController(NativeGameEditorEnvironment*,std::uint32_t flags);
    bool OwnsPreparedController(const NativeGameEditorEnvironment*) const noexcept;
    std::uint32_t PreparedControllerCount() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
    std::unique_ptr<GameEditorEnvironmentRuntime> runtime_;
};
}
static_assert(sizeof(lrc::game::NativeEditorEnvironmentDefaults)==0x14);
