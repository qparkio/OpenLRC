#pragma once
#include "GameProcessPhysicalControls.h"
#include "GamePhysicalSceneEnvironment.h"

namespace lrc::game {
class GameProcessFoundation;

//Observed input interface used by00490f4c at+88..98. Its destroy takes no
//flags and pops no stack bytes; it is not an ActorReference destructor.
struct NativePhysicalSceneInputObject;
struct NativePhysicalSceneInputMethods {
    void (__thiscall* destroy)(NativePhysicalSceneInputObject*); //+00,RET0
};
struct NativePhysicalSceneInputObject { const NativePhysicalSceneInputMethods* methods; };

//The six original ABI contracts. Only deactivation is implemented by this
//finite owner. These aliases do NOT publish009c97e0 or imply that the other
//five bodies, the complete scene, HUD or the World dispatch are available.
using PhysicalSceneActivation0048FE68=void (__thiscall*)(NativePhysicalSceneStorage*);
using PhysicalSceneDeactivation00490F4C=void (__thiscall*)(NativePhysicalSceneStorage*);
using PhysicalSceneShortcut00492ED8=std::uint8_t (__thiscall*)(NativePhysicalSceneStorage*,const std::int32_t*);
using PhysicalSceneBeginFrame00491630=void (__thiscall*)(NativePhysicalSceneStorage*,std::uint32_t,std::uint32_t);
using PhysicalSceneRender004910F8=void (__thiscall*)(NativePhysicalSceneStorage*);
using PhysicalSceneCamera00493FAC=std::uint32_t (__thiscall*)(NativePhysicalSceneStorage*,NativeScoreTransform*);

//Borrow the canonical0x178 backing and input registry. The third/fourth
//arguments must come from the existing sole shortcut and environment owners.
//Constructing or binding this adapter performs no scene activation and never
//sets initialized/Ready. In particular menu shutdown must not call
//DeactivateScene on a scene that has not actually been activated.
class GameProcessPhysicalSceneCallbacks final {
public:
    GameProcessPhysicalSceneCallbacks(GameProcessFoundation&,GameProcessPhysicalControls&,
        input::GuiShortcutRuntime&,NativePhysicalSceneEnvironmentState) noexcept;
    ~GameProcessPhysicalSceneCallbacks();
    GameProcessPhysicalSceneCallbacks(const GameProcessPhysicalSceneCallbacks&)=delete;
    GameProcessPhysicalSceneCallbacks& operator=(const GameProcessPhysicalSceneCallbacks&)=delete;
    void ActivateBindings(); //cell binding only; no method table/scene registration
    void DeactivateBindings() noexcept; //unbind only; never auto-deactivate an unactivated scene
    static GameProcessPhysicalSceneCallbacks& Required();
    void DeactivateScene(); //complete00490f4c,only after genuine scene activation
    NativePhysicalSceneStorage& SceneStorage() noexcept;
private:
    void CheckBindings() const;
    void CheckDeactivation() const;
    friend void __fastcall DeactivatePhysicalScene00490F4C(NativePhysicalSceneStorage*,void*);
    friend void __stdcall SetPhysicalSceneEnvironmentAngles006F48C4(float,float);
    friend void __stdcall SetPhysicalSceneEnvironmentPosition006F48E0(float,float,float);
    GameProcessFoundation& foundation_;
    GameProcessPhysicalControls& controls_;
    input::GuiShortcutRuntime& shortcuts_;
    NativePhysicalSceneEnvironmentState environment_;
};

//Native00490f4c is ECX/RET0. The unusedEDX argument only provides a legal
//free-function MSVC spelling for that exact thiscall entry ABI.
void __fastcall DeactivatePhysicalScene00490F4C(NativePhysicalSceneStorage*,void* unusedEDX);
void __stdcall SetPhysicalSceneEnvironmentAngles006F48C4(float horizontal,float vertical); //RET8
void __stdcall SetPhysicalSceneEnvironmentPosition006F48E0(float x,float y,float z); //RET0c,inverse rebuild
}
static_assert(sizeof(lrc::game::NativePhysicalSceneInputObject)==4);
static_assert(sizeof(lrc::game::NativePhysicalSceneInputMethods)==4);
