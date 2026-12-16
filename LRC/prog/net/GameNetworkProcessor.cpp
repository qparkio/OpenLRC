#include "GameNetworkProcessor.h"
#include "GameNetworkDiscovery.h"
#include "game/GameTrackStorage.h"
#include "game/TrackInfo.h"
#include "game/LadaGameMode.h"
#include "game/GameModeRoutines.h"
#include "game/ScoreVehicleResetServices.h"
#include "integration/GameDeferredActions.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "recovery/foundation.h"
#include <cstring>
#include <intrin.h>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNetworkProcessorServices* activeProcessor = nullptr;
class MessageLock {
public:
    explicit MessageLock(void** cell) : cell_(cell) {
        if (cell_) EnterGameNetworkCriticalSection(*cell_);
    }
    ~MessageLock() noexcept(false) { if (cell_) LeaveGameNetworkCriticalSection(*cell_); }
private:
    void** cell_;
};
std::uint32_t* copyPacket(const std::uint32_t* packet) {
    auto* memory = GameNetworkServices::Required().foundation.DefaultAllocator();
    auto* copy = static_cast<std::uint32_t*>(memory->methods->allocate(memory, packet[0] + 8u));
    copy[0] = packet[0]; copy[1] = packet[1];
    std::memcpy(copy + 2, packet + 2, packet[0]);
    return copy;
}
void appendMessage(NativeGameNetworkSession& session, std::uint32_t* packet) {
    auto& table = session.messages;
    const auto count = table.count;
    const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1u);
    if (table.capacity >= next) { table.entries[count] = packet; table.count = next; return; }
    const auto requested = (static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 8u) / 8) * 8;
    auto* memory = table.allocator;
    auto* replacement = static_cast<std::uint32_t**>(memory->methods->reallocate(memory,
        table.entries, static_cast<std::uint32_t>(requested) * 4u));
    const auto bytes = memory->methods->blockSize(memory, replacement);
    if (replacement) {
        table.capacity = bytes >> 2; table.entries = replacement;
        table.entries[table.count++] = packet;
    } else lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
        &table.capacity, &table.count, memory, table.count, 1, 4, &packet, 8);
}
void enqueueRing(NativeGameNetworkPacketRing& ring, std::uint32_t* packet) {
    const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(ring.count) + 1u);
    if ((ring.flags & 1u) || next >= ring.capacity) return;
    ring.packets[ring.writeIndex] = packet;
    ring.writeIndex = static_cast<std::int32_t>(static_cast<std::uint32_t>(ring.writeIndex) + 1u);
    if (ring.writeIndex >= ring.capacity) ring.writeIndex = 0;
    foundation::AtomicFetchIncrement(ring.count);
    // On overflow the original producer retains the newly allocated packet;
    // its ownership is not silently changed to a discard/free policy here.
}
void __fastcall baseNoOperation(NativeGameNetworkProcessor*, void*) {} //00453994, actual RET
void __fastcall releasePacket(NativeGameNetworkProcessor*, void*, std::uint32_t* packet,
                             std::uint8_t keep) { //0059c20c, RET8
    if (!keep) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
}
void __fastcall connected(NativeGameNetworkProcessor* object, void*) { //0053d360
    auto* self = static_cast<NativeGameNetworkSession*>(object);
    self->connectionStatus = 1; self->everyoneReady = 0;
}
void clearResponse(std::uint32_t*& response) {
    if (response) { GameNetworkServices::Required().foundation.ReleaseAnyMemory(response); response = nullptr; }
}
void __fastcall disconnected(NativeGameNetworkProcessor* object, void*) { //0053d370
    auto* self = static_cast<NativeGameNetworkSession*>(object);
    if (self->connectionStatus == 2) {
        MessageLock lock(&self->messageLock);
        appendMessage(*self, reinterpret_cast<std::uint32_t*>(1));
    }
    if (auto* listener = self->connectionListener) listener->methods->release(listener, 1);
    self->connectionListener = nullptr; self->connectionStatus = 0;
    clearResponse(self->responseProfile); clearResponse(self->responseTrack);
    clearResponse(self->responseParameters); clearResponse(self->responsePlayers);
    clearResponse(self->responseGames); clearResponse(self->responseCreate);
    clearResponse(self->responseJoin); self->everyoneReady = 0;
}
const char* __fastcall computerName(NativeGameNetworkProcessor* object, void*) { //0053d34c
    auto* self = static_cast<NativeGameNetworkSession*>(object);
    return track_storage::Text(self->computerName);
}
void __fastcall processControl(NativeGameNetworkProcessor* object, void*,
                              const std::uint32_t* packet) { //0053d570, RET4
    auto* self = static_cast<NativeGameNetworkSession*>(object);
    switch (packet[2]) {
    case 0x801:
        if (auto* listener = self->connectionListener) listener->methods->release(listener, 2);
        self->connectionListener = nullptr; self->connectionStatus = 0;
        reinterpret_cast<NativeGameNetworkClient*>(self->transport)->methods->disconnect(
            reinterpret_cast<NativeGameNetworkClient*>(self->transport), 0);
        return;
    case 0x800: {
        const auto length = self->computerName.count < 1 ? 0u : self->computerName.count - 1u;
        const auto padded = (length + 4u) & 0xfffffffcu;
        auto* memory = GameNetworkServices::Required().foundation.DefaultAllocator();
        auto* response = static_cast<std::uint32_t*>(memory->methods->allocate(memory, padded + 0x14u));
        response[0] = padded + 0x0cu; response[1] = 0xffffff01u;
        response[2] = packet[2]; response[3] = 0x01010204u;
        response[4] = self->computerName.count < 1 ? 0u : self->computerName.count - 1u;
        std::strcpy(reinterpret_cast<char*>(response + 5), track_storage::Text(self->computerName));
        self->transport->methods->sendPacket(self->transport, response);
        GameNetworkServices::Required().foundation.ReleaseAnyMemory(response);
        return;
    }
    case 0x802: self->localId = static_cast<std::int32_t>(packet[3]); self->connectionStatus = 2; return;
    case 0x80a: self->everyoneReady = 2; return;
    case 0x80b: self->everyoneReady = 1; return;
    case 0x80d: {
        const auto timestamp = ReadGameNetworkEpochMilliseconds();
        auto* copy = copyPacket(packet); copy[1] = timestamp;
        enqueueRing(GameNetworkProcessorServices::Required().syncMessages, copy); return;
    }
    case 0x80f: {
        const std::uint32_t response[]{16, 0xffffff01u, 0x80f,
            static_cast<std::uint32_t>(self->localId), packet[4], 0xaaaa5555u};
        self->transport->methods->sendDatagram(self->transport, response);
        self->transport->methods->sendDatagram(self->transport, response);
        self->transport->methods->sendDatagram(self->transport, response); return;
    }
    case 0x811: enqueueRing(GameNetworkProcessorServices::Required().finishedMessages, copyPacket(packet)); return;
    case 0x812: self->everyoneReady = 4; return;
    case 0x813: case 0x814: case 0x815: case 0x819: {
        MessageLock lock(&self->messageLock);
        appendMessage(*self, copyPacket(packet)); return;
    }
    case 0x81a: {
        MessageLock lock(&self->messageLock);
        appendMessage(*self, reinterpret_cast<std::uint32_t*>(2)); return;
    }
    }
}
void __fastcall processResponse(NativeGameNetworkProcessor* object, void*,
                               const std::uint32_t* packet) { //0053db74, RET4
    auto* self = static_cast<NativeGameNetworkSession*>(object);
    std::uint32_t** target;
    switch (packet[2]) {
    case 0x804: target = &self->responseProfile; break;
    case 0x807: target = &self->responseTrack; break;
    case 0x803: target = &self->responseParameters; break;
    case 0x806: target = &self->responsePlayers; break;
    case 0x816: target = &self->responseGames; break;
    case 0x817: target = &self->responseCreate; break;
    case 0x818: target = &self->responseJoin; break;
    case 0x80e:
        GameNetworkProcessorServices::Required().vehicleReset.ApplyNetworkReset(
            static_cast<std::int32_t>(packet[3]), static_cast<std::int32_t>(packet[4])); return;
    default: return;
    }
    if (!*target) *target = copyPacket(packet);
}
void __fastcall processDatagram(NativeGameNetworkProcessor* object, void*,
                               const std::uint32_t* packet) { //0053ddbc, RET4
    auto* self = static_cast<NativeGameNetworkSession*>(object);
    if (packet[2] == 0x80d) {
        const auto timestamp = ReadGameNetworkEpochMilliseconds();
        auto* copy = copyPacket(packet); copy[1] = timestamp;
        enqueueRing(GameNetworkProcessorServices::Required().syncMessages, copy);
    } else if (packet[2] == 0x810) {
        const std::uint32_t response[]{16, 0xffffff01u, 0x810, packet[3], packet[4], packet[5]};
        self->transport->methods->sendDatagram(self->transport, response);
    }
}
const NativeGameNetworkProcessorMethods processorMethods{ //009d82b0, ten slots
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::base00)>(&baseNoOperation),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::initialize)>(&baseNoOperation),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::shutdown)>(&baseNoOperation),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::releasePacket)>(&releasePacket),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::processControl)>(&processControl),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::processResponse)>(&processResponse),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::processDatagram)>(&processDatagram),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::connected)>(&connected),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::disconnected)>(&disconnected),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::computerName)>(&computerName)};
void __fastcall executeDisconnect(NativeDeferredAction*, void*) { //0053decc
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->current(mode) == 1) {
        NativeTrackCatalog().selectedGroupIndex = -1;
        mode = GameModeServices::Required().state.mode;
        mode->methods->transition(mode, 0);
    } else {
        StopGameMenuVisual(1); InvokeGameMenuFunction("onDisconnect");
    }
}
void releaseSessionExit(void*) { ReleaseGameNetworkSessionStorage(); }
void releaseAddressExit(void*) { track_storage::Release(GameNetworkServices::Required().serverAddress); }
void releaseDiscoveryExit(void*) { //00542a98
    auto& table = GameNetworkDiscoveryServices::Required().results;
    for (std::int32_t index = 0; index < table.count; ++index) {
        track_storage::Release(table.entries[index].address);
        track_storage::Release(table.entries[index].name);
    }
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void releaseRing(NativeGameNetworkPacketRing& ring) {
    ring.capacity = 0; ring.writeIndex = 0; ring.readIndex = 0; ring.count = 0;
    if (ring.packets) GameNetworkServices::Required().foundation.ReleaseAnyMemory(ring.packets);
    ring.packets = nullptr;
}
void releaseSyncExit(void*) { releaseRing(GameNetworkProcessorServices::Required().syncMessages); } //00542b9c
void releaseFinishedExit(void*) { releaseRing(GameNetworkProcessorServices::Required().finishedMessages); } //00542bcc
void releaseWordsExit(void*) { //00542bfc, only the replica-record backing allocation
    auto& table = GameNetworkProcessorServices::Required().replicas;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void initializeRing(NativeGameNetworkPacketRing& ring, const char* name, std::int32_t capacity) {
    auto* memory = GameNetworkServices::Required().foundation.RequiredScoreAllocator();
    ring.name = name;
    ring.packets = static_cast<std::uint32_t**>(memory->methods->allocate(memory,
        static_cast<std::uint32_t>(capacity) * 4u));
    std::memset(ring.packets, 0, static_cast<std::uint32_t>(capacity) * 4u);
    ring.capacity = capacity; ring.writeIndex = ring.readIndex = ring.count = 0; ring.flags = 0;
}
}
GameNetworkProcessorServices::GameNetworkProcessorServices(NativeGameNetworkPacketRing& sync,
    NativeGameNetworkPacketRing& finished, NativeGameNetworkCipherState& crypto,
    ScoreNativeTable<NativeGameNetworkReplicaRecord>& replicas, std::uint64_t& epoch,
    std::uint32_t& frequency, ScoreVehicleResetServices& reset,
    foundation::LifecycleExitRegistration registration) noexcept
    : syncMessages(sync), finishedMessages(finished), cipher(crypto), replicas(replicas),
      epochCycles(epoch), cyclesPerMillisecond(frequency), vehicleReset(reset), exits(registration) {}
GameNetworkProcessorServices::~GameNetworkProcessorServices() { Deactivate(); }
void GameNetworkProcessorServices::Activate() {
    if (activeProcessor && activeProcessor != this) throw std::logic_error("Network processor already composed");
    if (!exits.add) throw std::logic_error("Network processor exit registration is required");
    activeProcessor = this;
}
void GameNetworkProcessorServices::Deactivate() noexcept { if (activeProcessor == this) activeProcessor = nullptr; }
GameNetworkProcessorServices& GameNetworkProcessorServices::Required() {
    if (!activeProcessor) throw std::logic_error("Network processor is not composed"); return *activeProcessor;
}
const NativeGameNetworkProcessorMethods& GameNetworkProcessorMethods() noexcept { return processorMethods; }
void DestroyGameNetworkPacketRing(NativeGameNetworkPacketRing& ring, std::uint32_t flags) {
    releaseRing(ring);
    if (flags & 1u) GameNetworkServices::Required().foundation.ReleaseAnyMemory(&ring);
}
std::uint32_t ReadGameNetworkEpochMilliseconds() { //0053db30 -> existing native _aulldiv
    auto& service = GameNetworkProcessorServices::Required();
    return static_cast<std::uint32_t>((__rdtsc() - service.epochCycles) / service.cyclesPerMillisecond);
}
void ReleaseGameNetworkSessionStorage() { //00542890: release stored arrays/Strings only
    auto& session = GameNetworkServices::Required().session;
    for (std::int32_t index = 0; index < session.participants.count; ++index)
        track_storage::Release(session.participants.entries[index].name);
    if (session.participants.entries)
        session.participants.allocator->methods->release(session.participants.allocator, session.participants.entries);
    if (session.messages.entries) session.messages.allocator->methods->release(session.messages.allocator, session.messages.entries);
    DestroyGameNetworkCriticalSection(session.messageLock); session.messageLock = nullptr;
    track_storage::Release(session.password); track_storage::Release(session.login); track_storage::Release(session.computerName);
}
void InitializeGameNetworkGlobals() { //00542240, no invented one-time guard
    auto& owner = GameNetworkProcessorServices::Required();
    auto& service = GameNetworkServices::Required();
    owner.cipher = {0, 1, {0xd89b17a4u, 0x37db46e3u, 0x20cb50aeu,
        0x7ae6fd70u, 0xc03e9cc2u, 0x44594e50u}};
    auto& session = service.session;
    session.methods = &processorMethods;
    unsigned constructed = 0;
    try {
        track_storage::Initialize(session.computerName, true); constructed = 1;
        track_storage::Initialize(session.login, true); constructed = 2;
        track_storage::Initialize(session.password, true); constructed = 3;
        session.connectionListener = nullptr; session.connectionStatus = 0; session.everyoneReady = 0;
        session.responseProfile = session.responseTrack = session.responseParameters = nullptr;
        session.responsePlayers = session.responseGames = session.responseCreate = session.responseJoin = nullptr;
        session.messageLock = CreateGameNetworkCriticalSection(); constructed = 4;
        session.messages = {0, 0, nullptr, service.foundation.RequiredScoreAllocator()}; constructed = 5;
        session.participants = {0, 0, nullptr, service.foundation.RequiredScoreAllocator()};
        session.gameOwner = 0;
    } catch (...) {
        if (constructed >= 5 && session.messages.entries)
            session.messages.allocator->methods->release(session.messages.allocator, session.messages.entries);
        if (constructed >= 4) { DestroyGameNetworkCriticalSection(session.messageLock); session.messageLock = nullptr; }
        if (constructed >= 3) track_storage::Release(session.password);
        if (constructed >= 2) track_storage::Release(session.login);
        if (constructed >= 1) track_storage::Release(session.computerName);
        throw;
    }
    owner.exits.add(owner.exits.context, releaseSessionExit, &owner);
    track_storage::Initialize(service.serverAddress, true);
    owner.exits.add(owner.exits.context, releaseAddressExit, &owner);
    GameNetworkDiscoveryServices::Required().results = {0, 0, nullptr, service.foundation.RequiredDefaultAllocator()};
    owner.exits.add(owner.exits.context, releaseDiscoveryExit, &owner);
    initializeRing(owner.syncMessages, "AdrenalinNet syncMsg", 0x200);
    owner.exits.add(owner.exits.context, releaseSyncExit, &owner);
    initializeRing(owner.finishedMessages, "AdrenalinNet finishedMsg", 0x40);
    owner.exits.add(owner.exits.context, releaseFinishedExit, &owner);
    owner.replicas = {0, 0, nullptr, service.foundation.RequiredScoreAllocator()};
    owner.exits.add(owner.exits.context, releaseWordsExit, &owner);
}
// Used by the menu-thread packet consumer; the socket producer itself queues
// sentinel1 and does not invoke scene/menu operations on its worker thread.
NativeDeferredAction* CreateNetworkDisconnectDeferredAction() {
    static const NativeDeferredActionMethods methods{GameDeferredActionBaseMethods().destroy,
        reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeDisconnect)};
    return CreateSimpleDeferredAction(methods);
}
}
