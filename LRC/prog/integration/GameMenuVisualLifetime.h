#pragma once
#include "game/ScoreReplayServices.h"
struct lua_State;
namespace lrc::game {
void OpenGameMenuVisual(const char* filename, void (*initializer)(lua_State*));
struct NativeMenuVisualObject;
struct NativeMenuVisualObjectMethods {
    void (__thiscall* destroy)(NativeMenuVisualObject*, std::uint32_t);
};
struct NativeMenuVisualObject { const NativeMenuVisualObjectMethods* methods; };
// These cells belong to the visual-menu owner, not controller009323c0.
// Startup supplies the same references used by the native producers.
struct NativeMenuVisualLifetimeState {
    lua_State*& lua; //00932334
    NativeReplaySceneActivation*& returnScene; //00932338
    NativeMenuVisualObject*& object; //0093233c, deleting virtual+00
    std::uint32_t& audioEnabled; //00932340
};
class GameMenuVisualLifetimeServices {
public:
    explicit GameMenuVisualLifetimeServices(NativeMenuVisualLifetimeState state) noexcept : state(state) {}
    ~GameMenuVisualLifetimeServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMenuVisualLifetimeServices& Required();
    NativeMenuVisualLifetimeState state;
};
void StopGameMenuVisual(std::uint8_t immediate); //005180fc
void InitializeGameMenuVisualFiles(); //00518cc4
void ReleaseGameMenuVisualResources();
}
