#include "ScoreVehicleResetServices.h"
#include "ScorePlayerRanking.h"
#include <cstring>

namespace lrc::game {
namespace {
NativeScoreVehicle* currentVehicle(NativeScorePlayer* player) { // 004f5584
    return player->liveCar ? player->liveCar->vehicle : nullptr;
}

void initializeResetRates(NativeScoreVehicle* vehicle) {
    // 008fb140=0, 008fb144=0x3e4ccccd. The earlier native self-comparison
    // of that immutable zero takes JZ; its +7c branch cannot be reached.
    const std::uint32_t bits = 0x3e4ccccdu;
    float damping;
    std::memcpy(&damping, &bits, sizeof(damping));
    __asm {
        mov ecx, vehicle
        fldz
        fldz
        fstp dword ptr [ecx + 2bch]
        fld damping
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(1)
        jnc rates_selected
        fst st(1)
    rates_selected:
        fxch st(1)
        fst dword ptr [ecx + 2c0h]
        fst dword ptr [ecx + 2c4h]
        fst dword ptr [ecx + 2c8h]
        fst dword ptr [ecx + 2cch]
        fst dword ptr [ecx + 2d0h]
        fst dword ptr [ecx + 2d4h]
        fst dword ptr [ecx + 2d8h]
        fstp dword ptr [ecx + 2dch]
        fstp st(0)
    }
}
}

bool ScoreVehicleResetServices::NetworkActive() const {
    auto* session = state_.session;
    return session ? session->methods->active(session) : false;
}

bool ScoreVehicleResetServices::RecordingNetworkActive() const {
    auto* session = state_.session;
    return session && session->methods->active(session) && state_.connectionState >= 2;
}

void ScoreVehicleResetServices::ResetVehicle(NativeScoreVehicle* target, NativeScoreVehicle* attacker) {
    if (target->resetting) return;
    lrc_score_players::getLocalPlayer(); // original observable call, result unused
    target->resetAttacker = attacker;
    target->resetting = 1;
    std::memcpy(&target->resetTimer, &state_.resetTimer, sizeof(float));
    std::memcpy(&target->resetTimerLimit, &state_.resetTimerLimit, sizeof(float));
    if (target->gameOwner) target->gameOwner->resetRequested = 1;
    initializeResetRates(target);
    if (auto* sink = target->resetEventSink) sink->methods->emit(sink, 2, 0);
    // The native tail requires a game owner even though the flag store above
    // is guarded. Do not turn this contract into an offline-success fallback.
    target->gameOwner->resetElapsed = 0.0f;
    if (telemetry_.RecordingEnabled()) {
        const std::int32_t payload[2]{0, telemetry_.VehicleIndex(target)};
        telemetry_.Emit(0x6c707865u, payload, sizeof(payload)); // "expl"
    }
    lrc_score_players::RefreshRanking(2);
    lrc_score_players::RefreshRanking(4);
}

void ScoreVehicleResetServices::NetworkReset(std::int32_t targetId, std::int32_t attackerId) {
    auto* session = state_.session;
    if (!session || !session->methods->active(session)) return;
    const NativeVehicleResetPacket packet{0x0c, 0xffffff00u, 0x080eu, targetId, attackerId};
    auto* sender = state_.sender;
    sender->methods->send(sender, &packet);
    ApplyNetworkReset(targetId, attackerId);
}

void ScoreVehicleResetServices::ApplyNetworkReset(std::int32_t targetId, std::int32_t attackerId) {
    NativeScorePlayer* targetPlayer = nullptr;
    NativeScorePlayer* attackerPlayer = nullptr;
    std::int32_t index = 0;
    if (lrc_score_players::getActivePlayerCount() <= 0) return;
    do {
        auto* player = lrc_score_players::getActivePlayer(index);
        if (player->networkId == targetId) targetPlayer = player;
        else if (player->networkId == attackerId) attackerPlayer = player;
        ++index;
        if (index >= lrc_score_players::getActivePlayerCount()) {
            if (!targetPlayer) return;
            break;
        }
    } while (!targetPlayer || !attackerPlayer);
    if (!currentVehicle(targetPlayer)) return;
    // The target accessor is called again in the original after the test.
    auto* target = currentVehicle(targetPlayer);
    auto* attacker = attackerPlayer ? currentVehicle(attackerPlayer) : nullptr;
    ResetVehicle(target, attacker);
}
}
