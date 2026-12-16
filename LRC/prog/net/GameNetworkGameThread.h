#pragma once
#include "GameNetworkProcessor.h"
#include "integration/GameGarageTextureCapture.h"

namespace lrc::game {
class GameNetworkGameThreadServices {
public:
    GameNetworkGameThreadServices(std::uint8_t& chatTone, std::uint32_t& raceState,
        std::uint32_t& gameId,
        NativeGameRenderModule& incomingModule, NativeGameRenderModule& outgoingModule,
        NativeGameRenderModules&) noexcept;
    ~GameNetworkGameThreadServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNetworkGameThreadServices& Required();
    std::uint8_t& chatTone; //00932920
    std::uint32_t& raceState; //00932950, DWORD compared with4 by005440cc
    std::uint32_t& gameId; //00932904, same session identifier used by0054074c
    NativeGameRenderModule& incomingModule; //00932928
    NativeGameRenderModule& outgoingModule; //0093295c
    NativeGameRenderModules& modules; //same existing Engine registry009a1488
};
void ProcessGameNetworkMessages(); //00540eb0, game/main-thread consumer
void InitializeGameNetworkFrameModules(); //00544244, module vtables/priorities/cipher state
std::uint32_t GameNetworkRaceFinished(); //005440cc, EAX is0/1
void FinishGameNetworkRace(); //0054074c, command0811 and shared WorkCycle wait
void GameNetworkLeaveRace(); //005440e0
}
