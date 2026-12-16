#include "GameNetworkSocket.h"
#include "GameNetworkDiscovery.h"
#include "GameNetworkPacketOutput.h"
#include "game/GameTrackStorage.h"
#include "recovery/foundation.h"
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNetworkSocketServices* activeSockets = nullptr;
class SocketLock {
public:
    explicit SocketLock(void** cell) : cell_(cell) { if (cell_) EnterGameNetworkCriticalSection(*cell_); }
    ~SocketLock() noexcept(false) { if (cell_) LeaveGameNetworkCriticalSection(*cell_); }
private:
    void** cell_;
};
class ThreadRegistration {
public:
    explicit ThreadRegistration(const char* name)
        : slot_(GameNetworkSocketServices::Required().threads.Register(name)) {}
    ~ThreadRegistration() { GameNetworkSocketServices::Required().threads.Unregister(slot_); }
private:
    std::int32_t slot_;
};
NativeGameNetworkSocketClient& socketClient(NativeGameNetworkClient* client) {
    return *static_cast<NativeGameNetworkSocketClient*>(client);
}
void closeSockets(NativeGameNetworkSocketClient& self) {
    SocketLock lock(&self.socketLock);
    if (self.tcpSocket) { ::closesocket(self.tcpSocket); self.tcpSocket = 0; }
    if (self.udpSocket) { ::closesocket(self.udpSocket); self.udpSocket = 0; }
}
void setProcessor(NativeGameNetworkSocketClient& self, NativeGameNetworkProcessor* processor) { //00598284
    if (self.processor) {
        self.processor->methods->shutdown(self.processor);
        self.processor->transport = nullptr;
    }
    self.processor = processor;
    if (processor) {
        processor->transport = reinterpret_cast<NativeGameNetworkTransport*>(&self);
        self.processor->methods->initialize(self.processor);
    }
}
void destroySocketClient(NativeGameNetworkSocketClient& self, std::uint8_t flags) { //00598144
    self.methods = &GameNetworkSocketClientMethods();
    volatile auto observedConnected = self.connected; (void)observedConnected;
    DestroyGameNetworkCriticalSection(self.sendLock); self.sendLock = nullptr;
    DestroyGameNetworkCriticalSection(self.socketLock); self.socketLock = nullptr;
    for (std::int32_t index = 0; index < self.registry.count; ++index)
        track_storage::Release(self.registry.entries[index]);
    if (self.registry.entries) self.registry.allocator->methods->release(self.registry.allocator, self.registry.entries);
    if (flags & 1) GameNetworkServices::Required().foundation.ReleaseAnyMemory(&self);
}
void __fastcall destroyAdapter(NativeGameNetworkClient* self, void*) { //00598268, RET0
    self->methods->setProcessor(self, nullptr);
    if (self) destroySocketClient(socketClient(self), 1);
}
void __fastcall setProcessorAdapter(NativeGameNetworkClient* self, void*, NativeGameNetworkProcessor* processor) {
    setProcessor(socketClient(self), processor);
}
void __fastcall configureAdapter(NativeGameNetworkClient* self, void*, NativeScoreProfileBlock* configuration) {
    ConfigureGameNetworkSocketClient(socketClient(self), ProfileObject(*configuration));
}
void __fastcall registryAdapter(NativeGameNetworkClient* self, void*, ScoreNativeTable<NativeNetworkRegistryServer>* output) {
    QueryGameNetworkSocketRegistry(socketClient(self), *output);
}
std::uint32_t __fastcall connectAdapter(NativeGameNetworkClient* self, void*, const char* address) {
    return ConnectGameNetworkSocketClient(socketClient(self), address);
}
std::uint32_t __fastcall disconnectAdapter(NativeGameNetworkClient* self, void*, std::uint8_t fatal) {
    return DisconnectGameNetworkSocketClient(socketClient(self), fatal);
}
std::int32_t __fastcall sendPacketAdapter(NativeGameNetworkClient* base, void*, const void* source) { //0059b674
    auto& self = socketClient(base);
    auto* bytes = static_cast<const char*>(source);
    auto remaining = static_cast<std::int32_t>(*static_cast<const std::uint32_t*>(source) + 8u);
    if (!self.tcpSocket) {
        if (self.connected) base->methods->disconnect(base, 0);
        return -1;
    }
    SocketLock lock(&self.sendLock);
    std::int32_t sent = 0;
    auto chunk = remaining < 0x8001 ? remaining : 0x8000;
    do {
        if (remaining < 1) break;
        const auto count = ::send(self.tcpSocket, bytes, chunk, 0);
        if (count == SOCKET_ERROR) {
            ::WSAGetLastError(); FormatGameNetworkSocketError(::WSAGetLastError());
            closeSockets(self); return -1;
        }
        remaining -= count; sent += count; bytes += count;
        if (remaining < chunk) chunk = remaining;
    } while (self.connected);
    return sent;
}
std::int32_t __fastcall sendDatagramAdapter(NativeGameNetworkClient* base, void*, const void* source) { //0059b828
    auto& self = socketClient(base);
    const auto bytes = static_cast<std::int32_t>(*static_cast<const std::uint32_t*>(source) + 8u);
    return ::send(self.udpSocket, static_cast<const char*>(source), bytes, 0);
}
std::uint8_t __fastcall activeAdapter(NativeGameNetworkClient* base, void*) { return socketClient(base).connected; } //0059b65c
std::uint8_t __fastcall acceptedAdapter(NativeGameNetworkClient* base, void*) { //0059b664
    auto& self = socketClient(base); return self.connected ? self.accepted : 0;
}
void __fastcall flagAdapter(NativeGameNetworkClient* base, void*, std::uint32_t value) { //0059825c
    socketClient(base).registryEnabled = static_cast<std::uint8_t>(value);
}
const NativeGameNetworkClientMethods methods{ //009e04c8
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::destroy)>(&destroyAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::setProcessor)>(&setProcessorAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::configure)>(&configureAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::queryRegistry)>(&registryAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::connect)>(&connectAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::disconnect)>(&disconnectAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::sendPacket)>(&sendPacketAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::sendDatagram)>(&sendDatagramAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::active)>(&activeAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::accepted)>(&acceptedAdapter),
    reinterpret_cast<decltype(NativeGameNetworkClientMethods::setFlag28)>(&flagAdapter)};
std::int32_t receiveRegion(NativeGameNetworkSocketClient& self, void* destination, std::int32_t bytes) {
    auto socket = self.tcpSocket;
    if (!socket) return -1;
    auto* output = static_cast<char*>(destination);
    std::int32_t total = 0;
    while (bytes > 0) {
        const auto received = ::recv(socket, output, bytes < 0x8001 ? bytes : 0x8000, 0);
        if (received == SOCKET_ERROR) {
            if (self.connected) { ::WSAGetLastError(); FormatGameNetworkSocketError(::WSAGetLastError()); }
            closeSockets(self); return -1;
        }
        if (!received) { closeSockets(self); return 0; }
        bytes -= received; total += received; output += received;
        if (!self.connected || bytes < 1) break;
        socket = self.tcpSocket;
    }
    return total;
}
void writeComputerNameHandshake(NativeGameNetworkSocketClient& self) {
    GameNetworkVirtualPacketOutput output(0x1000, 0x10000, 0x400000, 1);
    const std::uint32_t header[]{0, 0xffffff00u}; output.Write(header, 8);
    const std::uint32_t command = 2; output.Write(&command, 4);
    const auto* name = std::getenv("COMPUTERNAME");
    if (!name) { const std::uint32_t zero = 0; output.Write(&zero, 4); }
    else {
        const auto length = static_cast<std::uint32_t>(std::strlen(name));
        output.Write(&length, 4); output.Write(name, static_cast<std::int32_t>(length));
        if (length & 3u) { const std::uint32_t zero = 0; output.Write(&zero, 4 - (length & 3u)); }
    }
    *reinterpret_cast<std::uint32_t*>(output.Data()) = output.Length() - 8;
    self.methods->sendPacket(&self, output.Data());
}
DWORD WINAPI tcpWorker(void* object) { //0059b844, RET4
    auto& self = *static_cast<NativeGameNetworkSocketClient*>(object);
    ThreadRegistration registration("client tcp");
    if (self.processor) self.processor->methods->connected(self.processor);
    writeComputerNameHandshake(self);
    std::uint32_t header[2];
    if (self.connected && receiveRegion(self, header, 8) > 0) {
        std::uint32_t localPacket[514];
        while (self.connected) {
            std::uint32_t* packet;
            if (header[0] < 0x800u) packet = localPacket;
            else {
                auto* memory = GameNetworkServices::Required().foundation.ScoreAllocator();
                packet = static_cast<std::uint32_t*>(memory->methods->allocate(memory, header[0] + 8u));
            }
            packet[0] = header[0]; packet[1] = header[1];
            if (header[0] && (receiveRegion(self, packet + 2, static_cast<std::int32_t>(header[0])) < 1 || !self.connected))
                break;
            if (header[1] == 0xffffff00u) {
                if (self.processor) self.processor->methods->processControl(self.processor, packet);
                if (header[0] >= 0x800u) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
            } else if (header[1] == 0xffffff01u) {
                const auto command = packet[2];
                if (command < 3u) {
                    if (command == 1u) {
                        if (self.processor) self.processor->methods->processResponse(self.processor, packet);
                    } else if (command == 2u) self.accepted = packet[3] != 0;
                } else if (self.processor) self.processor->methods->processResponse(self.processor, packet);
                if (header[0] >= 0x800u) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
            } else if (!self.processor) {
                if (header[0] >= 0x800u) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
            } else self.processor->methods->releasePacket(self.processor, packet, header[0] < 0x800u);
            if (!self.connected || receiveRegion(self, header, 8) < 1) break;
        }
    }
    self.connected = 0;
    if (self.processor) self.processor->methods->disconnected(self.processor);
    return 0;
}
DWORD WINAPI udpWorker(void* object) { //0059c098, RET4
    auto& self = *static_cast<NativeGameNetworkSocketClient*>(object);
    ThreadRegistration registration("client udp");
    if (self.connected && self.udpSocket) {
        auto socket = self.udpSocket;
        for (;;) {
            const auto received = ::recv(socket, static_cast<char*>(self.udpBuffer), self.udpBufferBytes, 0);
            if (received == SOCKET_ERROR) {
                ::WSAGetLastError(); FormatGameNetworkSocketError(::WSAGetLastError());
                ::closesocket(self.udpSocket); break;
            }
            if (!received) { ::closesocket(self.udpSocket); break; }
            auto* packet = static_cast<std::uint32_t*>(self.udpBuffer);
            if (packet[0] + 8u == static_cast<std::uint32_t>(received) && self.processor)
                self.processor->methods->processDatagram(self.processor, packet);
            if (!self.connected || !(socket = self.udpSocket)) break;
        }
    }
    return 0;
}
bool awaitThreads(NativeGameNetworkSocketClient& self, std::int32_t remaining) {
    if (!self.tcpThread && !self.udpThread) return true;
    DWORD code;
    if (::GetExitCodeThread(self.tcpThread, &code)) {
        while (code == STILL_ACTIVE) {
            ::Sleep(100); remaining -= 100;
            if (!::GetExitCodeThread(self.tcpThread, &code) || remaining < 1) break;
        }
    }
    if (self.udpThread && ::GetExitCodeThread(self.udpThread, &code) && remaining > 0) {
        while (code == STILL_ACTIVE) {
            ::Sleep(100); remaining -= 100;
            if (!::GetExitCodeThread(self.udpThread, &code) || remaining < 1) break;
        }
    }
    return remaining > 0;
}
}
GameNetworkSocketServices::GameNetworkSocketServices(diagnostics::ThreadContextRegistry& contexts,
    NativeGameNetworkAddressImports& imports, GameNetworkAddressFunctionTable& functions,
    char (&error)[1024], void*& heap) noexcept
    : threads(contexts), addressImports(imports), addressFunctions(functions), resolutionError(error), crtHeap(heap) {}
GameNetworkSocketServices::~GameNetworkSocketServices() { Deactivate(); }
void GameNetworkSocketServices::Activate() {
    if (activeSockets && activeSockets != this) throw std::logic_error("Network socket owner already composed"); activeSockets = this;
}
void GameNetworkSocketServices::Deactivate() noexcept { if (activeSockets == this) activeSockets = nullptr; }
GameNetworkSocketServices& GameNetworkSocketServices::Required() {
    if (!activeSockets) throw std::logic_error("Network socket owner is not composed"); return *activeSockets;
}
const NativeGameNetworkClientMethods& GameNetworkSocketClientMethods() noexcept { return methods; }
NativeGameNetworkSocketClient* ConstructGameNetworkSocketClient(NativeScoreAllocator* allocator) {
    auto* self = static_cast<NativeGameNetworkSocketClient*>(allocator->methods->allocate(allocator, 0x600));
    if (!self) return nullptr;
    unsigned constructed = 0;
    try {
        self->methods = &methods; self->processor = nullptr; self->tcpThread = self->udpThread = nullptr;
        self->registry = {0, 0, nullptr, GameNetworkServices::Required().foundation.RequiredStringAllocator()}; constructed = 1;
        self->socketLock = CreateGameNetworkCriticalSection(); constructed = 2;
        self->sendLock = CreateGameNetworkCriticalSection(); constructed = 3;
        self->connected = self->accepted = 0; self->udpBuffer = nullptr; self->udpBufferBytes = 0;
        self->family = PF_INET; self->socketType = SOCK_STREAM;
        self->port = "5001"; self->udpPort = self->address = nullptr;
        if (self->registry.capacity < self->registry.count + 16) {
            auto* memory = self->registry.allocator;
            auto* replacement = static_cast<NativeScoreString*>(memory->methods->reallocate(memory,
                self->registry.entries, self->registry.count * 16u + 0x100u));
            const auto bytes = memory->methods->blockSize(memory, replacement);
            if (replacement) { self->registry.capacity = bytes >> 4; self->registry.entries = replacement; }
        }
        self->tcpSocket = self->udpSocket = 0; self->registryEnabled = 1;
        return self;
    } catch (...) {
        if (constructed >= 3) DestroyGameNetworkCriticalSection(self->sendLock);
        if (constructed >= 2) DestroyGameNetworkCriticalSection(self->socketLock);
        if (constructed >= 1 && self->registry.entries)
            self->registry.allocator->methods->release(self->registry.allocator, self->registry.entries);
        GameNetworkServices::Required().foundation.ReleaseAnyMemory(self); throw;
    }
}
NativeGameNetworkClient* CreateNativeGameNetworkClient() { //0059c3ac, Score allocator009b6a30
    return ConstructGameNetworkSocketClient(GameNetworkServices::Required().foundation.ScoreAllocator());
}
std::uint32_t DisconnectGameNetworkSocketClient(NativeGameNetworkSocketClient& self, std::uint8_t fatal) {
    self.connected = 0;
    if (self.tcpSocket) { ::shutdown(self.tcpSocket, SD_SEND); self.tcpSocket = 0; }
    if (self.udpSocket) { ::shutdown(self.udpSocket, SD_SEND); self.udpSocket = 0; }
    //0059b358 clears both socket words before the closeSockets condition;
    // that observed branch does not invent a later CloseHandle/closesocket.
    if (self.tcpSocket) closeSockets(self);
    if (!awaitThreads(self, 500) && !awaitThreads(self, 3500)) {
        if (!fatal) return 0;
        auto& diagnostics = GameNetworkServices::Required().foundation.Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/drv/sockets\\ns_client.cpp", 0x19a);
        diagnostics.FatalWithShutdown("can't wait for client termination for more than %d ms", 4000);
    }
    if (self.udpBuffer) {
        auto* memory = GameNetworkServices::Required().foundation.ScoreAllocator();
        memory->methods->release(memory, self.udpBuffer); self.udpBuffer = nullptr; self.udpBufferBytes = 0;
    }
    ReleaseGameNetworkSockets(); return 1;
}
//00599878 calls these exact worker entry points with a0x40000 stack reserve.
void* CreateGameNetworkTcpThread(NativeGameNetworkSocketClient& self, DWORD& id) {
    return ::CreateThread(nullptr, 0x40000, tcpWorker, &self, 0, &id);
}
void* CreateGameNetworkUdpThread(NativeGameNetworkSocketClient& self, DWORD& id) {
    return ::CreateThread(nullptr, 0x40000, udpWorker, &self, 0, &id);
}
}
