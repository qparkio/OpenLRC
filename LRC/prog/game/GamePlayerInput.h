#pragma once

#include "GameCarPlayer.h"

namespace lrc::game {

struct NativeGamePlayerInputState {
    std::uint8_t& suspended; //009322e8
    std::uint32_t& pendingWord; //009322ec,cleared even when input byte is unchanged
    NativeScoreModifierOwner*& savedController; //009322f0
};
class GamePlayerInputServices {
public:
    explicit GamePlayerInputServices(NativeGamePlayerInputState) noexcept;
    ~GamePlayerInputServices();
    void Activate();
    void Deactivate() noexcept;
    static GamePlayerInputServices& Required();
    NativeGamePlayerInputState state;
};

void SetGamePlayerInputSuspended(std::uint8_t); //00516b18,original byte preserved
std::uint32_t __fastcall PhysicalVehicleDirectionNegative(NativeScoreVehicle*, void*); //004a20ec
void __fastcall ReversePhysicalVehicleDirection(NativeScoreVehicle*, void*); //00492c00

}
