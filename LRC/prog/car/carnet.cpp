// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/carnet.cpp
// Authentic reconstruction from lada.exe (VA: 0x0046a000 - 0x00471000)
// Assert string: ../../LRC/prog/car\carnet.cpp
// ============================================================================

#include "carnet.h"
#include "vehicle.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

CarNetwork::CarNetwork()
    : nextSequence(0)
{
}

CarNetwork::~CarNetwork()
{
    reset();
}

void CarNetwork::reset()
{
    players.clear();
    nextSequence = 0;
}

// 0x0046abde: CarNetwork::get_all_players
void CarNetwork::get_all_players(std::vector<CarNetworkPlayer*>& out_players)
{
    out_players.clear();
    out_players.reserve(players.size());

    #ifdef _DEBUG
    printf("CarNetwork::get_all_players\n");
    #endif

    for (size_t i = 0; i < players.size(); ++i) {
        out_players.push_back(&players[i]);
    }
}

void CarNetwork::registerPlayer(uint32_t id, const char* name, Vehicle* veh, bool local)
{
    for (size_t i = 0; i < players.size(); ++i) {
        if (players[i].playerId == id) {
            players[i].vehicle = veh;
            players[i].isLocal = local;
            return;
        }
    }

    CarNetworkPlayer p;
    p.playerId = id;
    p.playerName = name ? name : "Racer";
    p.vehicle = veh;
    p.isLocal = local;
    p.interpAlpha = 1.0f;

    players.push_back(p);
}

void CarNetwork::unregisterPlayer(uint32_t id)
{
    for (auto it = players.begin(); it != players.end(); ++it) {
        if (it->playerId == id) {
            players.erase(it);
            break;
        }
    }
}

CarNetworkPlayer* CarNetwork::getPlayer(uint32_t id)
{
    for (size_t i = 0; i < players.size(); ++i) {
        if (players[i].playerId == id) {
            return &players[i];
        }
    }
    return nullptr;
}

bool CarNetwork::serializePacket(uint32_t local_player_id, CarNetPacket& out_pkt)
{
    CarNetworkPlayer* p = getPlayer(local_player_id);
    if (!p || !p->vehicle) return false;

    Vehicle* v = p->vehicle;
    out_pkt.playerId = local_player_id;
    out_pkt.sequence = nextSequence++;
    out_pkt.pos = v->getPosition();
    out_pkt.vel = v->getVelocity();
    out_pkt.orientation = Quat();
    out_pkt.steer = v->getSteer();
    out_pkt.throttle = v->getThrottle();
    out_pkt.brake = v->getBrake();
    out_pkt.gear = (int8_t)v->getCurrentGear();
    out_pkt.flags = 0;
    if (v->getThrottle() > 0.9f) out_pkt.flags |= (1 << 1); // nitro

    return true;
}

bool CarNetwork::deserializePacket(const CarNetPacket& pkt)
{
    CarNetworkPlayer* p = getPlayer(pkt.playerId);
    if (!p || p->isLocal) return false;

    p->targetPos = pkt.pos;
    p->targetVel = pkt.vel;
    p->targetOrientation = pkt.orientation;
    p->interpAlpha = 0.0f;

    if (p->vehicle) {
        p->vehicle->setThrottle(pkt.throttle);
        p->vehicle->setBrake(pkt.brake);
        p->vehicle->setSteer(pkt.steer);
        p->vehicle->shiftGear(pkt.gear);
    }

    return true;
}

void CarNetwork::update(float dt)
{
    if (dt <= 0.0f) return;

    for (size_t i = 0; i < players.size(); ++i) {
        CarNetworkPlayer& p = players[i];
        if (p.isLocal || !p.vehicle) continue;

        // Dead reckoning / Hermite interpolation
        if (p.interpAlpha < 1.0f) {
            p.interpAlpha = std::min(1.0f, p.interpAlpha + dt * 10.0f);
            Point3 curPos = p.vehicle->getPosition();
            Point3 newPos = curPos + (p.targetPos - curPos) * p.interpAlpha;

            TMatrix tm = p.vehicle->getTransform();
            tm.m[3] = newPos;
            p.vehicle->setTransform(tm);
            p.vehicle->setVelocity(p.targetVel);
        }
    }
}
