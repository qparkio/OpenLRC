#pragma once
#include "game/GamePlayer.h"

namespace lrc::game {
struct NativeGameDynamicActorEntry { //00407271, native stride8
    NativeGamePlayerActor* actor;
    std::uint8_t enabled;
    std::uint8_t untouched05[3];
};
struct GameDynamicActorState {
    ScoreNativeTable<NativeGameDynamicActorEntry>& actors; //009301a4
    NativeGameDynamicActorEntry*& finishActor; //009301b4, record pointer
    float& elapsed; //009301b8
};
class GameDynamicActorServices {
public:
    explicit GameDynamicActorServices(GameDynamicActorState state) noexcept : state(state) {}
    ~GameDynamicActorServices();
    void Activate();
    void Deactivate() noexcept;
    static GameDynamicActorServices& Required();
    GameDynamicActorState state;
};
void InitializeCheckpointActors(); //004075b4
void ClearCheckpointActors(); // 00407158
void __stdcall AdvanceGameDynamicScene(float); //004071f8,RET4
void __fastcall PrepareGameDynamicScene(std::int32_t); //00407350,ECX milliseconds
void DrawGameDynamicSceneOpaque(); //004073b4
void DrawGameDynamicSceneTransparent(); //0040742c
}
static_assert(sizeof(lrc::game::NativeGameDynamicActorEntry) == 8);
static_assert(offsetof(lrc::game::NativeGameDynamicActorEntry, enabled) == 4);
