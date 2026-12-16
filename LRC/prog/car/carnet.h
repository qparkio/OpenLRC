// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/carnet.h
// Authentic reconstruction from lada.exe (VA: 0x0046a000 - 0x00471000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include <vector>
#include <string>

// Network packet structure for vehicle state transmission
#pragma pack(push, 1)
struct CarNetPacket {
    uint32_t playerId;
    uint32_t sequence;
    Point3   pos;
    Point3   vel;
    Quat     orientation;
    float    steer;
    float    throttle;
    float    brake;
    int8_t   gear;
    uint8_t  flags; // Bit 0: Handbrake, Bit 1: Nitro, Bit 2: InReverse
};
#pragma pack(pop)

// Forward declarations
class Vehicle;

// ============================================================================
// CarNetworkPlayer - Remote Network Synchronized Opponent
// ============================================================================
struct CarNetworkPlayer {
    uint32_t playerId;
    std::string playerName;
    Vehicle* vehicle;
    bool     isLocal;
    Point3   targetPos;
    Point3   targetVel;
    Quat     targetOrientation;
    float    interpAlpha;

    CarNetworkPlayer()
        : playerId(0), vehicle(nullptr), isLocal(false),
          targetPos(0.0f, 0.0f, 0.0f),
          targetVel(0.0f, 0.0f, 0.0f),
          interpAlpha(1.0f)
    {}
};

// ============================================================================
// CarNetwork - Multiplayer Vehicle Synchronization Subsystem
// Reconstructed from LRC/prog/car/carnet.cpp (0x0046a000 - 0x00471000)
// ============================================================================
class CarNetwork {
public:
    CarNetwork();
    virtual ~CarNetwork();

    // Player Registration (0x0046abde)
    virtual void get_all_players(std::vector<CarNetworkPlayer*>& out_players);
    virtual void registerPlayer(uint32_t id, const char* name, Vehicle* veh, bool local);
    virtual void unregisterPlayer(uint32_t id);
    virtual void reset();

    // Packet Dispatch & Ingestion
    virtual bool serializePacket(uint32_t local_player_id, CarNetPacket& out_pkt);
    virtual bool deserializePacket(const CarNetPacket& pkt);

    // Frame Interpolation
    virtual void update(float dt);

    int getPlayerCount() const { return (int)players.size(); }
    CarNetworkPlayer* getPlayer(uint32_t id);

protected:
    std::vector<CarNetworkPlayer> players;
    uint32_t                      nextSequence;
};
