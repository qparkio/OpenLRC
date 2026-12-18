#pragma once
#include "game/GameCarPlayer.h"

namespace {
struct TrafficDriveCommand {
    int mode;
    float steering;
    NativeScoreVector target;
    float throttle, brake;
    std::uint8_t handbrake;
    std::uint8_t padding[3];
    NativeScoreTransform transform;
    NativeScoreVector velocity;
    float firstParameter, secondParameter;
};
static_assert(offsetof(TrafficDriveCommand, transform) == 0x20);
static_assert(sizeof(TrafficDriveCommand) == 0x64);
struct TrafficCarController {
    NativeGameCarPlayer player;
    TrafficDriveCommand command;
    ScoreNativeTable<NativeScoreVector> previousPositions, previousVelocities;
    std::uint8_t active;
    std::uint8_t reserved155[3];
    float elapsed;
};
static_assert(offsetof(TrafficCarController, command) == 0xd0);
static_assert(offsetof(TrafficCarController, active) == 0x154 && sizeof(TrafficCarController) == 0x15c);
struct TrafficCarView {
    void* methods;
    TrafficCarController* controller;
    NativeScoreVehicle* vehicle;
    std::uint8_t flag;
    std::uint8_t reserved0d[3];
    int id;
};
static_assert(sizeof(TrafficCarView) == 0x14);
struct TrafficModelView {
    void* methods;
    NativeScoreVehicle* vehicle;
    int type;
};
} // namespace
