#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <windows.h>
#include "GameNetworkDiscovery.h"
#include "integration/GameIniFiles.h"
#include "game/GameTrackStorage.h"
#include "recovery/foundation.h"
#include <stdexcept>
namespace lrc::game {
namespace {
GameNetworkDiscoveryServices* activeDiscovery = nullptr;
void setCriticalContext(void* context, const char* source, std::int32_t line) {
    static_cast<GameFoundationBridge*>(context)->Diagnostics().SetContext(source, line);
}
void criticalFatal(void* context, const char* message) {
    static_cast<GameFoundationBridge*>(context)->Diagnostics().FatalImmediate("%s", message);
}
foundation::CriticalSectionDiagnostics criticalDiagnostics() {
    return {&GameNetworkDiscoveryServices::Required().foundation, setCriticalContext, criticalFatal};
}
void* allocateCritical(void* context, std::uint32_t bytes) {
    auto* memory = static_cast<GameFoundationBridge*>(context)->RequiredManager2Allocator();
    return memory->methods->allocate(memory, bytes);
}
void releaseCritical(void* context, void* memory) { static_cast<GameFoundationBridge*>(context)->ReleaseAnyMemory(memory); }
foundation::FileDescriptorHeap criticalHeap() {
    return {&GameNetworkDiscoveryServices::Required().foundation, allocateCritical, releaseCritical};
}
class DiscoveryLock {
public:
    explicit DiscoveryLock(void** cell) : cell_(cell) {
        if (cell_) foundation::EnterEngineCriticalSection(*cell_,
            GameNetworkDiscoveryServices::Required().synchronization, criticalDiagnostics());
    }
    ~DiscoveryLock() noexcept(false) {
        if (cell_) foundation::LeaveEngineCriticalSection(*cell_,
            GameNetworkDiscoveryServices::Required().synchronization, criticalDiagnostics());
    }
private:
    void** cell_;
};
std::int32_t reserveServers(ScoreNativeTable<NativeFoundNetworkServer>& table,
                          std::int32_t added, const NativeFoundNetworkServer* source) {
    auto at = table.count;
    if (added == 0) return at;
    auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + added);
    if (table.capacity < required) {
        const auto increased = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.capacity) + 8u);
        if (required <= increased) required = increased;
        auto* memory = table.allocator;
        const auto fits = memory->methods->hasCapacity(memory, table.entries, required * 0x2cu);
        const auto bytes = memory->methods->blockSize(memory, table.entries);
        if (fits) {
            table.capacity = bytes / 0x2c;
            table.entries = reinterpret_cast<NativeFoundNetworkServer*>(static_cast<std::uintptr_t>(fits));
            table.count += added;
        } else at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, memory, at, added, 0x2c, source, 8);
    } else table.count = required;
    return at;
}
void releaseServerStrings(ScoreNativeTable<NativeFoundNetworkServer>& table) {
    for (std::int32_t i = 0; i < table.count; ++i) {
        track_storage::Release(table.entries[i].address); track_storage::Release(table.entries[i].name);
    }
    table.count = 0;
}
void readServerString(foundation::MemoryInput& input, NativeScoreString& text) {
    std::uint32_t length; input.Read(&length, 4);
    const auto required = static_cast<std::int32_t>(length + 1u);
    if (text.capacity < required) {
        auto* replacement = static_cast<char*>(text.allocator->methods->reallocate(text.allocator, text.characters, required));
        const auto bytes = text.allocator->methods->blockSize(text.allocator, replacement);
        if (replacement) { text.capacity = bytes; text.count = required; text.characters = replacement; }
    } else text.count = required;
    input.Read(text.characters, static_cast<std::int32_t>(length));
    if (length & 3u) input.SeekRelative(4 - (length & 3u));
    text.characters[length] = 0;
}
DWORD WINAPI discoveryWorker(void*) { //0053df34, original worker never returns
    std::uint32_t buffer[32]{}; //original128-byte seed008fc7a0 is all zero
    auto& service = GameNetworkDiscoveryServices::Required();
    for (;;) {
        std::int32_t received;
        do { received = ::recv(service.socket, reinterpret_cast<char*>(buffer), 0x80, 0); } while (received < 1);
        DiscoveryLock lock(service.lockCell);
        buffer[0] = received;
        if (buffer[2] != 1) continue;
        //Native borrowed stream starts at+0c, retains received-4 as length.
        foundation::MemoryInput input(buffer + 3, received - 4);
        const auto index = reserveServers(service.results, 1, nullptr);
        auto& server = service.results.entries[index];
        track_storage::Initialize(server.name, true); track_storage::Initialize(server.address, true);
        input.Read(&server.numPlayers, 4); input.Read(&server.untouched24, 4);
        readServerString(input, server.name); readServerString(input, server.address);
        if (input.Tell() < input.Length()) input.Read(&server.version, 2); else server.version = 0x100;
    }
}
}
GameNetworkDiscoveryServices::GameNetworkDiscoveryServices(GameFoundationBridge& memory,
    foundation::CriticalSectionPlatform& platform, std::int32_t& users, char (&error)[1024],
    std::uint32_t& udpSocket, void**& critical, ScoreNativeTable<NativeFoundNetworkServer>& servers, void*& worker) noexcept
    : foundation(memory), synchronization(platform), socketUsers(users), socketError(error),
      socket(udpSocket), lockCell(critical), results(servers), thread(worker) {}
GameNetworkDiscoveryServices::~GameNetworkDiscoveryServices() { Deactivate(); }
void GameNetworkDiscoveryServices::Activate() {
    if (activeDiscovery && activeDiscovery != this) throw std::logic_error("Network discovery already composed");
    activeDiscovery = this;
}
void GameNetworkDiscoveryServices::Deactivate() noexcept { if (activeDiscovery == this) activeDiscovery = nullptr; }
GameNetworkDiscoveryServices& GameNetworkDiscoveryServices::Required() {
    if (!activeDiscovery) throw std::logic_error("Network discovery is not composed"); return *activeDiscovery;
}
void* CreateGameNetworkCriticalSection() {
    auto& service = GameNetworkDiscoveryServices::Required();
    return foundation::CreateEngineCriticalSection(criticalHeap(), service.synchronization);
}
void DestroyGameNetworkCriticalSection(void* section) {
    auto& service = GameNetworkDiscoveryServices::Required();
    foundation::DestroyEngineCriticalSection(section, criticalHeap(), service.synchronization);
}
void EnterGameNetworkCriticalSection(void* section) {
    foundation::EnterEngineCriticalSection(section,
        GameNetworkDiscoveryServices::Required().synchronization, criticalDiagnostics());
}
void LeaveGameNetworkCriticalSection(void* section) {
    foundation::LeaveEngineCriticalSection(section,
        GameNetworkDiscoveryServices::Required().synchronization, criticalDiagnostics());
}
const char* FormatGameNetworkSocketError(std::uint32_t error) { //0059c7e0
    auto& buffer = GameNetworkDiscoveryServices::Required().socketError;
    ::FormatMessageA(0x12ff, nullptr, error, 0x400, buffer, 0x400, nullptr); return buffer;
}
std::uint8_t AcquireGameNetworkSockets() { //0059c804
    auto& count = GameNetworkDiscoveryServices::Required().socketUsers;
    if (count > 0) { count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1u); return 1; }
    WSADATA data; const auto error = ::WSAStartup(0x202, &data);
    if (error == 0) { count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1u); return 1; }
    FormatGameNetworkSocketError(error); ::WSACleanup(); return 0;
}
void ReleaseGameNetworkSockets() { //0059c7c8
    auto& count = GameNetworkDiscoveryServices::Required().socketUsers; if (count > 0 && --count == 0) ::WSACleanup();
}
std::uint8_t BeginNetworkServerSearch() { //0054189c
    if (!AcquireGameNetworkSockets()) return 0;
    auto& service = GameNetworkDiscoveryServices::Required();
    foundation::IniReader configuration; GameIniFiles files(service.foundation.Files());
    configuration.LoadFileAndSelect("game.net.cfg", "client", files);
    const auto udpPort = configuration.GetInt("port_udp", 0x69ed);
    const auto listenPort = configuration.GetInt("port_serv_search", static_cast<std::int32_t>(static_cast<std::uint32_t>(udpPort) + 1u));
    sockaddr_in destination;
    destination.sin_family = AF_INET; destination.sin_port = ::htons(static_cast<u_short>(udpPort)); destination.sin_addr.s_addr = INADDR_BROADCAST;
    service.socket = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    const std::uint32_t enabled = 1;
    ::setsockopt(service.socket, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&enabled), 4);
    sockaddr_in local;
    local.sin_family = AF_INET; local.sin_port = ::htons(static_cast<u_short>(listenPort)); local.sin_addr.s_addr = INADDR_ANY;
    if (::bind(service.socket, reinterpret_cast<const sockaddr*>(&local), 16) != SOCKET_ERROR) {
        const std::uint32_t request[]{8, 0xffffff00u, 1, 0};
        ::sendto(service.socket, reinterpret_cast<const char*>(request), 16, 0, reinterpret_cast<const sockaddr*>(&destination), 16);
        auto* memory = service.foundation.TemporaryAllocator();
        auto** cell = static_cast<void**>(memory->methods->allocate(memory, 4));
        if (cell) { try { *cell = foundation::CreateEngineCriticalSection(criticalHeap(), service.synchronization); }
            catch (...) { service.foundation.ReleaseAnyMemory(cell); throw; } }
        service.lockCell = cell;
        service.foundation.SetMemorySynchronization(1);
        service.thread = ::CreateThread(nullptr, 0, discoveryWorker, nullptr, 0, nullptr); return 1;
    }
    ::WSAGetLastError(); FormatGameNetworkSocketError(::WSAGetLastError());
    ReleaseGameNetworkSockets(); ::closesocket(service.socket); return 0;
}
void EndNetworkServerSearch() { //00541ae8
    auto& service = GameNetworkDiscoveryServices::Required();
    if (service.thread) {
        DiscoveryLock lock(service.lockCell);
        ::TerminateThread(service.thread, 0); ::CloseHandle(service.thread); service.thread = nullptr;
        ::closesocket(service.socket); ReleaseGameNetworkSockets(); service.foundation.SetMemorySynchronization(0);
    }
    if (service.lockCell) { //0053df0c(1)
        foundation::DestroyEngineCriticalSection(*service.lockCell, criticalHeap(), service.synchronization);
        *service.lockCell = nullptr; service.foundation.ReleaseAnyMemory(service.lockCell); service.lockCell = nullptr;
    }
}
void CopyFoundNetworkServers(ScoreNativeTable<NativeFoundNetworkServer>& destination) { //00541bb4
    releaseServerStrings(destination);
    auto& service = GameNetworkDiscoveryServices::Required(); DiscoveryLock lock(service.lockCell);
    auto& pending = service.results; const auto count = pending.count; auto* source = pending.entries;
    if (count == 0) return;
    const auto first = reserveServers(destination, count, source);
    if (first >= 0) {
        for (std::int32_t i = 0; i < count; ++i) {
            auto& entry = destination.entries[first + i];
            if (source) {
                track_storage::CopyConstruct(entry.name, source[i].name);
                try { track_storage::CopyConstruct(entry.address, source[i].address); }
                catch (...) { track_storage::Release(entry.name); throw; }
                entry.numPlayers = source[i].numPlayers; entry.untouched24 = source[i].untouched24; entry.version = source[i].version;
            } else { track_storage::Initialize(entry.name, true); track_storage::Initialize(entry.address, true); }
        }
    }
    releaseServerStrings(pending);
}
static_assert(sizeof(SOCKET) == 4, "Original Win32 network ABI");
}
