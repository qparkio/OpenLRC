#pragma once
#include "GamePhysicalSceneEnvironment.h"

namespace lrc::game {
class GameProcessEditorEnvironment;

//The actual ECX/EDX,RET0 getter leaves. A null canonical controller returns
//zero words; the saved default angles/position are not consulted by either
//getter. There is no controller dispatch or second009A1ED4 storage here.
void __fastcall ReadPhysicalSceneEnvironmentAngles006F7C48(float* horizontal,float* vertical);
NativeScoreVector* __fastcall ReadPhysicalSceneEnvironmentPosition006F4748(NativeScoreVector* output);

//Binds the leaves to the existing EditorEnvironment owner's sole cell. Binding
//does not initialize/publish a controller, render callback, FramePainter, or
//PhysicalScene method table. The owner must outlive these borrowed bindings.
class GameProcessPhysicalSceneEnvironmentReads final {
public:
    explicit GameProcessPhysicalSceneEnvironmentReads(GameProcessEditorEnvironment&) noexcept;
    ~GameProcessPhysicalSceneEnvironmentReads();
    GameProcessPhysicalSceneEnvironmentReads(const GameProcessPhysicalSceneEnvironmentReads&)=delete;
    GameProcessPhysicalSceneEnvironmentReads& operator=(const GameProcessPhysicalSceneEnvironmentReads&)=delete;
    void ActivateBindings();
    void DeactivateBindings() noexcept;
    static GameProcessPhysicalSceneEnvironmentReads& Required();
    void ReadAngles(float& horizontal,float& vertical);
    NativeScoreVector& ReadPosition(NativeScoreVector& output);
private:
    void CheckBinding() const;
    friend void __fastcall ReadPhysicalSceneEnvironmentAngles006F7C48(float*,float*);
    friend NativeScoreVector* __fastcall ReadPhysicalSceneEnvironmentPosition006F4748(NativeScoreVector*);
    GameProcessEditorEnvironment& owner_;
    NativeGameEditorEnvironment** controllerCell_=nullptr;
};
}
