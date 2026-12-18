#pragma once
#include "RaceFiles.h"
#include "game/ScoreReplayServices.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "car/VehicleScoreDamage.h"

namespace {
struct RaceDeviceState {
    Byte flags[12], reserved[4];
    Byte active, padding[3];
    int received, selected;
};
static_assert(offsetof(RaceDeviceState, selected) == 0x18);
RaceDeviceState& raceDevicesOf(NativeScoreVehicle* car) {
    return *reinterpret_cast<RaceDeviceState*>(reinterpret_cast<Byte*>(car) + 0x5ec);
}

void __fastcall sendRaceDevices(NativeScoreVehicle* car, void*, void* stream) {
    RacePacketOutput output(stream);
    const auto& devices = raceDevicesOf(car);
    std::uint16_t mask = 0;
    for (unsigned i = 0; i < 12; ++i) mask |= (devices.flags[i] & 1u) << i;
    const Byte selected = Byte(devices.selected | (devices.active ? 0x80 : 0));
    // Keep the optional fields together in one write, in wire order.
    int optional[2], count = 0;
    if (mask & 6) optional[count++] = readMember<int>(car, 0x80c);
    if ((devices.flags[9] & 9) == 9) {
        auto* target = readMember<NativeScorePlayer*>(car, 0x830);
        optional[count++] = target ? target->networkId : -1;
    }
    output.Write(&mask, sizeof(mask));
    output.Write(&selected, sizeof(selected));
    output.Write(&car->energy, sizeof(car->energy));
    if (count) output.Write(optional, count * sizeof(int));
}

void __fastcall receiveRaceDevices(NativeScoreVehicle* car, void*, RaceInput* input) {
    std::uint16_t mask;
    Byte selected;
    input->methods->read(input, &mask, sizeof(mask));
    input->methods->read(input, &selected, sizeof(selected));
    auto& devices = raceDevicesOf(car);
    devices.received = selected & 0x7f;
    devices.active = selected >> 7;
    input->methods->read(input, &car->energy, sizeof(car->energy));

    const bool brake = (mask & 0x40) && !(devices.flags[6] & 1);
    const bool acquire = (mask & 0x200) && !(devices.flags[9] & 1);
    for (unsigned i = 0; i < 12; ++i) {
        auto& flags = devices.flags[i];
        const unsigned enabled = (mask >> i) & 1;
        if ((flags & 1) != enabled) flags = Byte((flags & ~1u) | enabled | 2u);
    }
    if (mask & 6) {
        int value;
        input->methods->read(input, &value, sizeof(value));
        writeMember(car, 0x80c, value);
    }
    if (brake && car->contactScaleGate <= 0 && car->wheelCount > 0) {
        car->contactScaleGate = raceControls.get<float, 0xa8>();
        writeMember(car, 0x8ec, car->wheels[0].mobility);
        const float amount = raceControls.get<float, 0xbc>();
        for (int i = 0; i < car->wheelCount; ++i) car->wheels[i].mobility -= amount;
    }
    if (acquire) {
        int id;
        input->methods->read(input, &id, sizeof(id));
        NativeScorePlayer* target = nullptr;
        for (int i = 0; id >= 0 && i < lrc_score_players::getActivePlayerCount(); ++i) {
            auto* candidate = lrc_score_players::getActivePlayer(i);
            if (candidate && candidate->networkId == id) { target = candidate; break; }
        }
        writeMember(car, 0x830, target);
    }
}

std::uint16_t packNodeDamage(float damage) {
    return damage >= 200.f ? 32000 : static_cast<std::uint16_t>(static_cast<std::int64_t>(double(damage) * 160));
}
void __fastcall sendNodeDamage(VehicleScoreDamage* damage, void*, void* stream) {
    RacePacketOutput output(stream);
    for (int i = 0; i < damage->mesh->methods->beginUpdate(damage->mesh); ++i) {
        if (damage->nodeDamage[i] >= 200.f) {
            auto* mesh = damage->mesh;
            using Update = void (__thiscall*)(NativeVehicleDamageMesh*, int);
            reinterpret_cast<Update>(mesh->methods->unknown54[0])(mesh, i);
        }
        const auto value = packNodeDamage(damage->nodeDamage[i]);
        output.Write(&value, sizeof(value));
    }
}
void __fastcall receiveNodeDamage(VehicleScoreDamage* damage, void*, RaceInput* input) {
    bool changed = false;
    for (int i = 0; i < damage->mesh->methods->beginUpdate(damage->mesh); ++i) {
        const auto previous = packNodeDamage(damage->nodeDamage[i]);
        std::uint16_t value;
        input->methods->read(input, &value, sizeof(value));
        damage->nodeDamage[i] = value / 160.f;
        if (value == previous) continue;
        changed = true;
        if (damage->deformEnabled)
            damage->mesh->methods->setNodeDamage(damage->mesh, i, damage->nodeDamage[i]);
    }
    if (!changed) return;
    if (damage->field65) damage->updateField68 = 0;
    damage->totalDamage = 0;
    for (int i = 0; i < damage->mesh->methods->beginUpdate(damage->mesh); ++i)
        damage->totalDamage += damage->nodeDamage[i];
}

// Advance both Verlet positions by the same rigid-body displacement. Fractional
// ticks are discarded by the receiver, including any remainder after rounding.
void __fastcall predictNetworkCar(NativePhysicalObjectStorage* car, void*, float elapsed) {
    const float step = raceTimeScale;
    const auto& bodies = car->bodies;
    if (step <= 0 || !bodies.count) return;
    const auto& v = car->velocity;
    const auto& w = car->angularVelocity;
    const NativeScoreVector travel{v.x * step, v.y * step, v.z * step};
    const NativeScoreVector turn{w.x * step, w.y * step, w.z * step};
    while (elapsed >= step) {
        const float remaining = elapsed - step;
        if (remaining == elapsed) break;
        elapsed = remaining;
        double x = 0, y = 0, z = 0;
        for (int i = 0; i < bodies.count; ++i) {
            const auto& body = bodies.entries[i];
            x += double(body.position.x) * body.weight;
            y += double(body.position.y) * body.weight;
            z += double(body.position.z) * body.weight;
        }
        const float cx = float(x * car->inverseTotalWeight);
        const float cy = float(y * car->inverseTotalWeight);
        const double cz = z * car->inverseTotalWeight;
        for (int i = bodies.count - 1; i >= 0; --i) {
            auto& body = bodies.entries[i];
            const double rx = double(body.position.x) - cx;
            const double ry = double(body.position.y) - cy;
            const double rz = double(body.position.z) - cz;
            const double dx = turn.y * rz - turn.z * ry + travel.x;
            const double dy = turn.z * rx - turn.x * rz + travel.y;
            const double dz = turn.x * ry - turn.y * rx + travel.z;
            for (auto* p : {&body.position, &body.previous}) {
                p->x = float(p->x + dx);
                p->y = float(p->y + dy);
                p->z = float(p->z + dz);
            }
        }
    }
}
}
