#pragma once
#include "ScoreGameplayContext.h"

namespace lrc::game {
struct NativeResetNetworkSession;
struct NativeResetNetworkSessionMethods {
    std::uintptr_t unknown00[8];
    bool (__thiscall* active)(NativeResetNetworkSession*); // +20, 0053ea18
};
struct NativeResetNetworkSession { const NativeResetNetworkSessionMethods* methods; };

struct NativeVehicleResetPacket {
    std::int32_t payloadSize; // 0x0c
    std::uint32_t flags;      // 0xffffff00
    std::uint32_t kind;       // 0x080e
    std::int32_t targetId;
    std::int32_t attackerId;
};
struct NativeResetNetworkSender;
struct NativeResetNetworkSenderMethods {
    std::uintptr_t unknown00[6];
    void (__thiscall* send)(NativeResetNetworkSender*, const NativeVehicleResetPacket*); // +18
};
struct NativeResetNetworkSender { const NativeResetNetworkSenderMethods* methods; };

// Required references to the actual game's mutable globals, not copies of a
// synthetic connection state. Null session is the original offline branch.
struct NativeVehicleResetState {
    NativeResetNetworkSession*& session; // 00932890
    NativeResetNetworkSender*& sender;   // 009327e4
    std::uint32_t& connectionState;      // 00932820, 0053f244
    float& resetTimer;                   // 00931720
    float& resetTimerLimit;              // 00931724
};

class ScoreVehicleResetServices final : public ScoreCollisionServices {
public:
    ScoreVehicleResetServices(NativeVehicleResetState state, ScoreTelemetryServices& telemetry) noexcept
        : state_(state), telemetry_(telemetry) {}
    bool NetworkActive() const override; // 0053ea18
    bool RecordingNetworkActive() const; // 0053f244
    void ResetVehicle(NativeScoreVehicle*, NativeScoreVehicle*) override; // 004a8e6c
    void NetworkReset(std::int32_t targetId, std::int32_t attackerId) override; // 0054039c
    void ApplyNetworkReset(std::int32_t targetId, std::int32_t attackerId); // 00543d14
private:
    NativeVehicleResetState state_;
    ScoreTelemetryServices& telemetry_;
};
}

static_assert(sizeof(lrc::game::NativeVehicleResetPacket) == 0x14);
static_assert(offsetof(lrc::game::NativeResetNetworkSessionMethods, active) == 0x20);
static_assert(offsetof(lrc::game::NativeResetNetworkSenderMethods, send) == 0x18);
