#include "GameNetworkSocket.h"
#include "GameNetworkDiscovery.h"
#include "game/GameTrackStorage.h"
#include "recovery/foundation.h"
#include <cstring>

namespace lrc::game {
namespace {
constexpr const char* socketSource = "../..\\prog/engine/drv/sockets\\ns_client.cpp";
void initializeString(NativeScoreString& text) {
    text = {0, 0, nullptr, GameNetworkServices::Required().foundation.StringAllocator()};
    if (!text.allocator) text.allocator = GameNetworkServices::Required().foundation.RequiredStringAllocator();
}
void resizeRegistryToOne(ScoreNativeTable<NativeScoreString>& table) {
    if (table.capacity < 1) {
        auto* memory = table.allocator;
        auto* replacement = static_cast<NativeScoreString*>(memory->methods->reallocate(memory, table.entries, 16));
        const auto bytes = memory->methods->blockSize(memory, replacement);
        if (!replacement) return;
        table.capacity = bytes >> 4; table.entries = replacement;
    }
    if (table.count < 1) {
        for (auto index = table.count; index < 1; ++index)
            if (auto* entry = table.entries + index) initializeString(*entry);
    } else {
        for (std::int32_t index = 1; index < table.count; ++index) track_storage::Release(table.entries[index]);
    }
    table.count = 1;
}
template<class T> std::int32_t appendUninitialized(ScoreNativeTable<T>& table, std::int32_t quantum) {
    auto at = table.count;
    const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    if (table.capacity >= next) { table.count = next; return at; }
    const auto requested = next <= table.capacity + quantum ? table.capacity + quantum : next;
    auto* memory = table.allocator;
    auto* previous = table.entries;
    const auto fits = memory->methods->hasCapacity(memory, previous, requested * sizeof(T));
    const auto bytes = memory->methods->blockSize(memory, previous);
    if (fits) {
        at = table.count; table.capacity = bytes / sizeof(T);
        table.entries = reinterpret_cast<T*>(static_cast<std::uintptr_t>(fits)); table.count = at + 1;
        return at;
    }
    return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
        &table.capacity, &table.count, memory, at, 1, sizeof(T), nullptr, quantum);
}
void assignRegistryPattern(NativeScoreString& destination, const char* registry) {
    auto& bridge = GameNetworkServices::Required().foundation;
    foundation::StringBuffer formatted(bridge.StringBackend());
    formatted.Assign(nullptr);
    foundation::StringPrintf(formatted, bridge.FormatWorkspace(), 0x104, "%s/*", registry);
    lrc_score_host::assignString(&destination, formatted.CStr());
}
struct RegistryProbe : NativeGameNetworkProcessor {
    std::uint8_t ready, untouched09[3]; //+08
    NativeNetworkRegistryServer* output; //+0c, borrowed for synchronous query
};
static_assert(sizeof(RegistryProbe) == 0x10);
void __fastcall probeNoOperation(NativeGameNetworkProcessor*, void*) {} //00453994
void __fastcall probeInitialize(NativeGameNetworkProcessor* object, void*) { //0059c204
    static_cast<RegistryProbe*>(object)->ready = 0;
}
void __fastcall probeIgnorePacket(NativeGameNetworkProcessor*, void*, const std::uint32_t*) {} //004010c4,RET4
void __fastcall probeReleasePacket(NativeGameNetworkProcessor*, void*, std::uint32_t* packet, std::uint8_t keep) { //0059c20c
    if (!keep) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
}
const char* __fastcall probeComputerName(NativeGameNetworkProcessor*, void*) { return "Server Enumerator"; } //0059c1fc
void __fastcall probeResponse(NativeGameNetworkProcessor* object, void*, const std::uint32_t* packet) { //0059c224
    auto& probe = *static_cast<RegistryProbe*>(object);
    if (packet[2] != 1) return;
    if (probe.output) {
        foundation::MemoryInput input(packet + 3, static_cast<std::int32_t>(packet[0] - 4u));
        std::int32_t players; input.Read(&players, 4); probe.output->numPlayers = players - 1;
        input.Read(&probe.output->version, 4);
        std::uint32_t length; input.Read(&length, 4);
        auto& name = probe.output->name;
        const auto required = static_cast<std::int32_t>(length + 1u);
        char* characters = name.characters;
        if (name.capacity < required) {
            auto* replacement = static_cast<char*>(name.allocator->methods->reallocate(name.allocator, name.characters, required));
            const auto bytes = name.allocator->methods->blockSize(name.allocator, replacement);
            if (replacement) { name.count = required; name.capacity = bytes; name.characters = replacement; characters = replacement; }
        } else name.count = required;
        input.Read(characters, static_cast<std::int32_t>(length));
        if (length & 3u) input.SeekRelative(4 - (length & 3u));
        name.characters[length] = 0;
    }
    probe.ready = 1;
}
const NativeGameNetworkProcessorMethods probeMethods{ //009e04f4
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::base00)>(&probeNoOperation),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::initialize)>(&probeInitialize),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::shutdown)>(&probeInitialize),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::releasePacket)>(&probeReleasePacket),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::processControl)>(&probeIgnorePacket),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::processResponse)>(&probeResponse),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::processDatagram)>(&probeIgnorePacket),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::connected)>(&probeNoOperation),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::disconnected)>(&probeNoOperation),
    reinterpret_cast<decltype(NativeGameNetworkProcessorMethods::computerName)>(&probeComputerName)};
bool probeRegistryServer(const char* host, const char* port, std::int32_t family,
                         std::int32_t socketType, NativeNetworkRegistryServer& output) { //0059954c
    auto* client = ConstructGameNetworkSocketClient(GameNetworkServices::Required().foundation.DefaultAllocator());
    RegistryProbe probe;
    probe.methods = &probeMethods; probe.output = &output;
    client->family = family; client->socketType = socketType;
    client->port = client->portText; std::strcpy(client->portText, port);
    client->methods->setProcessor(client, &probe);
    client->methods->connect(client, host);
    if (!client->methods->active(client)) {
        client->methods->setProcessor(client, nullptr); client->methods->destroy(client); return false;
    }
    const std::uint32_t packet[]{8, 0xffffff00u, 1, 0};
    client->methods->sendPacket(client, packet);
    std::int32_t remaining = 80;
    do {
        if (probe.ready) break;
        ::Sleep(20); --remaining;
    } while (remaining);
    client->methods->disconnect(client, 0);
    client->methods->setProcessor(client, nullptr);
    lrc_score_host::assignString(&output.address, host);
    client->methods->destroy(client); return remaining > 0;
}
}
void ConfigureGameNetworkSocketClient(NativeGameNetworkSocketClient& self, const foundation::DataBlock& block) { //005982bc
    auto& bridge = GameNetworkServices::Required().foundation;
    auto* value = block.GetStr("family", "PF_INET");
    if (!_stricmp(value, "PF_INET")) self.family = PF_INET;
    else if (!_stricmp(value, "PF_INET6")) self.family = PF_INET6;
    else if (!_stricmp(value, "PF_UNSPEC")) self.family = PF_UNSPEC;
    else { bridge.Diagnostics().SetContext(socketSource, 0x6a); bridge.Diagnostics().FatalImmediate("family=%s", value); }
    value = block.GetStr("socket_type", "TCP");
    if (!_stricmp(value, "TCP")) self.socketType = SOCK_STREAM;
    else if (!_stricmp(value, "UDP")) self.socketType = SOCK_DGRAM;
    else { bridge.Diagnostics().SetContext(socketSource, 0x72); bridge.Diagnostics().FatalImmediate("socket_type=%s", value); }
    if ((value = block.GetStr("address", self.address))) {
        if (!_stricmp(value, "local_host")) self.address = nullptr;
        else { std::strcpy(self.addressText, value); self.address = self.addressText; }
    }
    if ((value = block.GetStr("port", self.port))) { std::strcpy(self.portText, value); self.port = self.portText; }
    if ((value = block.GetStr("port_udp", self.udpPort))) { std::strcpy(self.udpPortText, value); self.udpPort = self.udpPortText; }
    const auto requested = block.GetInt("max_udp_packet_size", 0x400);
    self.udpBufferBytes = requested < 0 ? 0 : requested;
    auto* memory = bridge.ScoreAllocator();
    self.udpBuffer = memory->methods->allocate(memory, self.udpBufferBytes);
    if (!self.registryEnabled) return;
    resizeRegistryToOne(self.registry);
    assignRegistryPattern(self.registry.entries[0], block.GetStr("registry", ""));
    for (std::int32_t index = 0; index < 16; ++index) {
        foundation::StringBuffer key(bridge.StringBackend()); key.Assign(nullptr);
        foundation::StringPrintf(key, bridge.FormatWorkspace(), 0x20, "registry_%d", index);
        value = block.GetStr(key.CStr(), nullptr);
        if (!value) continue;
        const auto at = appendUninitialized(self.registry, 8);
        if (at >= 0) if (auto* entry = self.registry.entries + at) initializeString(*entry);
        assignRegistryPattern(self.registry.entries[self.registry.count - 1], value);
    }
}
void QueryGameNetworkSocketRegistry(NativeGameNetworkSocketClient& self,
    ScoreNativeTable<NativeNetworkRegistryServer>& output) { //00598f18
    for (std::int32_t index = 0; index < output.count; ++index) {
        track_storage::Release(output.entries[index].address); track_storage::Release(output.entries[index].name);
    }
    output.count = 0;
    for (std::int32_t index = 0; index < self.registry.count; ++index) {
        WIN32_FIND_DATAA data;
        const auto search = ::FindFirstFileA(track_storage::Text(self.registry.entries[index]), &data);
        if (search == INVALID_HANDLE_VALUE) { FormatGameNetworkSocketError(::GetLastError()); continue; }
        do {
            if (data.dwFileAttributes & 0x5516u) continue;
            bool duplicate = false;
            for (std::int32_t found = 0; found < output.count; ++found)
                if (!_stricmp(track_storage::Text(output.entries[found].address), data.cFileName)) { duplicate = true; break; }
            if (duplicate) continue;
            const auto at = appendUninitialized(output, 16);
            if (at >= 0) {
                if (auto* entry = output.entries + at) {
                    initializeString(entry->name);
                    try { initializeString(entry->address); }
                    catch (...) { track_storage::Release(entry->name); throw; }
                }
            }
            if (!probeRegistryServer(data.cFileName, self.port, self.family, self.socketType, output.entries[at])) {
                track_storage::Release(output.entries[at].address); track_storage::Release(output.entries[at].name);
                const auto following = output.count - at - 1;
                if (following > 0) std::memmove(output.entries + at, output.entries + at + 1, following * 0x28u);
                --output.count;
            }
        } while (::FindNextFileA(search, &data));
        ::FindClose(search);
    }
}
}
