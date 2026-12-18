#pragma once
#include "RaceNetworkPackets.h"
#include "game/GameNativeMemoryWriter.h"
#include "game/GameVehiclePhysicsWorld.h"
#include "game/GameCarPlayer.h"
#include "game/PlayerTab.h"
#include "game/scoreholder.h"
#include "net/GameNetworkNative.h"
#include "integration/GameGarageTextureCapture.h"
#include <memory>

namespace {
namespace network_race {
struct Packet {
    int length; // payload bytes following the first two words
    Word marker, command;
    int playerId, reserved, tick;
};
struct Snapshot {
    std::int16_t controls[4], rates[4];
    Byte flags, padding[3];
    float torqueBoost;
    NativeScoreVector velocity, angularVelocity;
    float wheels[4];
    ScoreSnapshot score;
    float resetElapsed;
    int knockouts;
    float raceScore;
};
static_assert(sizeof(Packet) == 0x18 && sizeof(Snapshot) == 0x5c && offsetof(Snapshot, score) == 0x40);
struct Queue {
    const char* name;
    int capacity;
    Word flags;
    Packet** packets;
    volatile long count;
    int writeIndex, readIndex;

    bool push(Packet* packet) {
        if ((flags & 1) || count + 1 >= capacity) return false;
        packets[writeIndex] = packet;
        if (++writeIndex >= capacity) writeIndex = 0;
        addReference(&count);
        return true;
    }
    Packet* front() const {
        return !(flags & 2) && count > 0 ? packets[readIndex] : nullptr;
    }
    Packet* pop() {
        auto* packet = front();
        if (!packet) return nullptr;
        if (++readIndex >= capacity) readIndex = 0;
        dropReference(&count);
        return packet;
    }
    void drain() {
        while (auto* packet = pop()) lrc_score_host::releaseAnyMemory(packet);
    }
};
struct Participant {
    NativeScorePlayer* player;
    NativeScoreVehicle* car;
    Queue* pending;
};
struct Module {
    lrc::game::NativeGameRenderModule render;
    int lag[5], phase, countdown;
    Byte forceSend, padding[3];
};
static_assert(sizeof(Queue) == 0x1c && sizeof(Participant) == 12 && offsetof(Module, phase) == 0x28);
auto& participants() { return raceNetwork.get<ScoreNativeTable<Participant>, 0x98>(); }
auto& clockTick() { return raceNetwork.get<int, 0x94>(); }
auto& localCar() { return raceNetworkState.get<NativeScoreVehicle*>(); }
auto& localPlayer() { return raceNetworkState.get<NativeScorePlayer*, 4>(); }

void initialize(Participant& entry, NativeScorePlayer* player) {
    entry.player = player;
    entry.car = player ? lrc::game::PhysicalPlayerVehicle(player) : nullptr;
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    auto* storage = heap->methods->allocate(heap, sizeof(Queue));
    if (!storage) throw std::bad_alloc();
    constexpr int capacity = 32;
    auto* packets = static_cast<Packet**>(heap->methods->allocate(heap, capacity * sizeof(Packet*)));
    if (!packets) {
        heap->methods->release(heap, storage);
        throw std::bad_alloc();
    }
    std::fill_n(packets, capacity, nullptr);
    entry.pending = new (storage) Queue{raceText_AdrenalinNet_pending, capacity, 0, packets, 0, 0, 0};
}

std::int16_t packControl(float value) {
    return static_cast<std::int16_t>(static_cast<int>(double(value) * 32767));
}
float unpackControl(std::int16_t value) { return static_cast<float>(value / 32767.0); }

Snapshot capture(NativeScorePlayer& player, NativeScoreVehicle& car) {
    Snapshot state{};
    const auto& physics = reinterpret_cast<const NativePhysicalVehicleStorage&>(car);
    state.controls[0] = packControl(physics.turning.field2a8);
    state.controls[1] = packControl(physics.resetValue);
    state.controls[2] = packControl(physics.turning.field2b8);
    state.controls[3] = packControl(physics.turning.field2b0);
    state.flags = (physics.field300 ? 1 : 0) | ((car.flags250 & 1) << 1);
    state.torqueBoost = physics.torqueBoost;
    state.velocity = car.velocity;
    state.angularVelocity = physics.base.angularVelocity;
    for (int i = 0; i < 4; ++i) {
        state.rates[i] = packControl(physics.resetRates[i]);
        state.wheels[i] = car.wheels[i].replayValueD4;
    }
    player.score->getSnapshot(&state.score);
    if (auto* live = player.liveCar) {
        state.resetElapsed = live->resetElapsed;
        state.knockouts = live->knockoutCount;
        state.raceScore = live->raceModeScore;
    }
    return state;
}
void apply(NativeScorePlayer& player, NativeScoreVehicle& car, const Snapshot& state) {
    auto& physics = reinterpret_cast<NativePhysicalVehicleStorage&>(car);
    physics.turning.field2a8 = unpackControl(state.controls[0]);
    physics.resetValue = unpackControl(state.controls[1]);
    physics.turning.field2b8 = unpackControl(state.controls[2]);
    physics.turning.field2b0 = unpackControl(state.controls[3]);
    physics.field300 = state.flags & 1;
    physics.torqueBoost = state.torqueBoost;
    car.velocity = state.velocity;
    physics.base.angularVelocity = state.angularVelocity;
    for (int i = 0; i < 4; ++i) {
        physics.resetRates[i] = unpackControl(state.rates[i]);
        car.wheels[i].replayValueD4 = state.wheels[i];
    }
    if (state.flags & 2) lrc::game::RecomputePhysicalVehicle(&car);
    else car.methods->activate(&car);
    player.score->mergeSnapshot(&state.score);
    if (auto* live = player.liveCar) {
        live->resetElapsed = state.resetElapsed;
        live->knockoutCount = state.knockouts;
        live->raceModeScore = state.raceScore;
    }
}

void transmit() {
    auto* player = localPlayer();
    auto* car = localCar();
    if (!player || !lrc::game::PhysicalPlayerVehicle(player) || !car || car->wheelCount < 4) return;
    auto& interval = raceNetwork.get<int, 0xb4>();
    auto& module = raceNetwork.get<Module, 0xb8>();
    if (++interval < 5 && !module.forceSend) return;
    interval = 0;
    module.forceSend = 0;

    lrc::game::NativeGeneralSaveWriter writer{};
    lrc::game::ConstructGeneralSaveWriter(&writer, nullptr, raceEditor.get<NativeScoreAllocator*, 0x4428>(),
        0x4000, 0x4000);
    struct Cleanup {
        lrc::game::NativeGeneralSaveWriter* writer;
        ~Cleanup() { lrc::game::DestroyGeneralSaveWriter(writer); }
    } cleanup{&writer};
    lrc::game::GameGeneralSaveOutput stream(writer);
    const Packet header{0, 0xffffff00u, 0x80c, raceSelection, 0, clockTick()};
    const auto state = capture(*player, *car);
    stream.Write(&header, sizeof(header));
    stream.Write(&state, sizeof(state));
    for (int i = car->bodyCount - 1; i >= 0; --i)
        stream.Write(&car->bodies[i].position, 2 * sizeof(NativeScoreVector));
    sendNodeDamage(car->scoreDamage, nullptr, &writer);
    sendRaceDevices(car, nullptr, &writer);
    const int size = lrc::game::GeneralSaveWriterLength(&writer) - 8;
    std::memcpy(writer.data, &size, sizeof(size));
    lrc::game::SendActiveNetworkDatagram(writer.data);
}

// Check the complete variable-size payload before changing the remote car.
bool completeSnapshot(const Packet& packet, NativeScoreVehicle& car) {
    constexpr int prefix = sizeof(Packet) - 8;
    if (packet.length < prefix + int(sizeof(Snapshot)) || car.wheelCount < 4 || !car.wheels ||
        car.bodyCount < 0 || (car.bodyCount && !car.bodies)) return false;
    auto* damage = car.scoreDamage;
    if (!damage || !damage->mesh) return false;
    const auto nodes = damage->mesh->methods->beginUpdate(damage->mesh);
    if (nodes < 0 || (nodes && !damage->nodeDamage)) return false;
    const std::int64_t offset = prefix + sizeof(Snapshot) +
        std::int64_t(car.bodyCount) * 2 * sizeof(NativeScoreVector) + std::int64_t(nodes) * sizeof(std::uint16_t);
    constexpr int devices = sizeof(std::uint16_t) + sizeof(Byte) + sizeof(float);
    if (offset + devices > packet.length) return false;
    std::uint16_t mask;
    std::memcpy(&mask, reinterpret_cast<const Byte*>(&packet) + 8 + offset, sizeof(mask));
    const bool target = (mask & 0x200) && !(raceDevicesOf(&car).flags[9] & 1);
    const int extra = int(bool(mask & 6)) + int(target);
    return offset + devices + extra * sizeof(int) <= packet.length;
}

void receive(Participant& entry, Packet* packet) {
    std::unique_ptr<Packet, decltype(&lrc_score_host::releaseAnyMemory)> owner(packet, lrc_score_host::releaseAnyMemory);
    auto* car = entry.car;
    if (!car || !entry.player || !lrc::game::PhysicalPlayerVehicle(entry.player)) return;
    const auto lag = static_cast<std::int64_t>(clockTick()) - packet->tick;
    if (lag < 0) {
        auto& pending = *entry.pending;
        if (lag < -10) {
            clockTick() = static_cast<int>(Word(packet->tick) + 1);
            const auto flags = pending.flags;
            pending.flags &= ~3u;
            pending.drain();
            pending.flags = flags;
        } else if (pending.push(packet)) owner.release();
        return;
    }
    // Packet::length includes the four words between the prefix and snapshot.
    constexpr int prefix = sizeof(Packet) - 8;
    if (!completeSnapshot(*packet, *car)) return;
    RaceMemoryInput reader{};
    initRaceMemoryInput(&reader, nullptr, nullptr, 0);
    reader.input.methods = reinterpret_cast<const RaceInputMethods*>(lrcVt_009bf120);
    reader.data = reinterpret_cast<Byte*>(packet + 1);
    reader.length = packet->length - prefix;
    struct Close {
        RaceMemoryInput& reader;
        ~Close() {
            reader.data = nullptr; // The packet owns the borrowed bytes.
            closeRaceMemoryInput(&reader);
        }
    } close{reader};
    Snapshot state;
    readRaceMemory(&reader, nullptr, &state, sizeof(state));
    apply(*entry.player, *car, state);
    for (int i = car->bodyCount - 1; i >= 0; --i)
        readRaceMemory(&reader, nullptr, &car->bodies[i].position, 2 * sizeof(NativeScoreVector));
    receiveNodeDamage(car->scoreDamage, nullptr, &reader.input);
    receiveRaceDevices(car, nullptr, &reader.input);
    if (lag > 0)
        predictNetworkCar(reinterpret_cast<NativePhysicalObjectStorage*>(car), nullptr, float(lag * raceTimeScale));
}

// The first pass consumes at most one deferred packet per car. Newly arrived
// packets are then dispatched in FIFO order, followed by the discard queue.
void processIncoming() {
    auto& players = participants();
    for (int i = 0; i < players.count; ++i) {
        auto& entry = players.entries[i];
        auto* packet = entry.pending->front();
        if (packet && Word(packet->tick) <= Word(clockTick()))
            receive(entry, entry.pending->pop());
    }
    auto& incoming = raceNetwork.get<Queue, 0x5c>();
    while (auto* packet = incoming.pop()) {
        int i = 0;
        for (; i < players.count; ++i) {
            auto& entry = players.entries[i];
            if (entry.player && entry.player->networkId == packet->playerId) {
                receive(entry, packet);
                break;
            }
        }
        if (i == players.count) lrc_score_host::releaseAnyMemory(packet);
    }
    raceNetwork.get<Queue, 0x78>().drain();
}

void __fastcall advance(Module* module) {
    if (module->phase == 4) {
        processIncoming();
        ++clockTick();
    }
    if (module->phase == 2) {
        if (module->countdown > 1) { --module->countdown; return; }
        lrc::game::RequestNetworkRaceStart();
        module->phase = 3;
    }
    if (module->phase == 3 && networkRaceActive()) {
        module->phase = 4;
        clockTick() = 0;
    }
}
void __fastcall exchange(void*) {
    if (raceNetwork.get<Module, 0xb8>().phase != 4) return;
    transmit();
    processIncoming();
}
} // namespace network_race
}

void BeginNetworkRaceSession() {
    using namespace network_race;
    auto& modules = raceRenderModules.get<lrc::game::NativeGameRenderModules, 8>();
    auto& module = raceNetwork.get<Module, 0xb8>();
    registerRaceModule(&modules, nullptr, &module.render);
    registerRaceModule(&modules, nullptr, &raceNetwork.get<lrc::game::NativeGameRenderModule, 0xec>());
    std::fill_n(module.lag, 5, -1);
    resetNetworkClock();
    module.phase = 0;
    localPlayer() = lrc_score_players::getLocalPlayer();
    localCar() = localPlayer() ? lrc::game::PhysicalPlayerVehicle(localPlayer()) : nullptr;
    if (!localPlayer()) return;
    raceSelection = localPlayer()->networkId;
    auto& players = participants();
    const int count = lrc_score_players::PlayerCount();
    if (count > players.capacity) {
        auto* heap = players.allocator;
        auto* data = heap->methods->reallocate(heap, players.entries, count * sizeof(Participant));
        if (!data) throw std::bad_alloc();
        players.entries = static_cast<Participant*>(data);
        players.capacity = heap->methods->blockSize(heap, data) / sizeof(Participant);
    }
    players.count = count;
    for (int i = 0; i < count; ++i) {
        auto* player = lrc_score_players::PlayerAt(i);
        initialize(players.entries[i], player);
        if (player && player != localPlayer()) player->score->suspended = 1;
    }
    module.phase = 2;
    module.countdown = 20;
}
