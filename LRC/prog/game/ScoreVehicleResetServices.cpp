#include "ScoreVehicleResetServices.h"
#include "ScorePlayerRanking.h"
#include <cstring>

namespace lrc::game {
namespace {
NativeScoreVehicle* currentVehicle(NativeScorePlayer* player) { // 004f5584
    return player->liveCar ? player->liveCar->vehicle : nullptr;
}

void initializeResetRates(NativeScoreVehicle* vehicle) {
    vehicle->resetValue = 0.0f;
    for (float& rate : vehicle->resetRates) rate = 0.2f;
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
    target->gameOwner->durability = 0.0f;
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
