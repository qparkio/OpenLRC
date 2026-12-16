#include "GameNetworkSocket.h"
#include "GameNetworkDiscovery.h"
#include "LrcLog.h"
#include <cstring>

namespace lrc::game {
namespace {
class ConnectionLock {
public:
    explicit ConnectionLock(void** cell) : cell_(cell) { if (cell_) EnterGameNetworkCriticalSection(*cell_); }
    ~ConnectionLock() noexcept(false) { if (cell_) LeaveGameNetworkCriticalSection(*cell_); }
private:
    void** cell_;
};
void socketErrorTwice() { ::WSAGetLastError(); FormatGameNetworkSocketError(::WSAGetLastError()); }
void closeConnectionSockets(NativeGameNetworkSocketClient& self) {
    ConnectionLock lock(&self.socketLock);
    if (self.tcpSocket) { ::closesocket(self.tcpSocket); self.tcpSocket = 0; }
    if (self.udpSocket) { ::closesocket(self.udpSocket); self.udpSocket = 0; }
}
void numericEndpointName(const sockaddr* address, int bytes) {
    char host[0x404];
    const auto error = GetGameNetworkNameInfo(address, bytes, host, 0x401, nullptr, 0, 2);
    ::WSASetLastError(error);
    if (error) std::strcpy(host, "<unknown>");
}
bool connectAddressList(NativeGameNetworkSocketClient& self, std::uint32_t& socket) {
    self.current = self.resolved;
    while (self.current) {
        auto* address = self.current;
        socket = ::socket(address->ai_family, address->ai_socktype, address->ai_protocol);
        if (socket == INVALID_SOCKET) socketErrorTwice();
        else {
            int error;
            { ConnectionLock lock(&self.socketLock); error = ::connect(socket, self.current->ai_addr, self.current->ai_addrlen); }
            if (error != SOCKET_ERROR) return true;
            ::WSAGetLastError();
            numericEndpointName(self.current->ai_addr, self.current->ai_addrlen);
            FormatGameNetworkSocketError(::WSAGetLastError());
            closeConnectionSockets(self);
        }
        self.current = self.current->ai_next;
    }
    return false;
}
void describeSocket(std::uint32_t socket, bool peer) {
    sockaddr address[8]; int bytes = 0x80;
    const auto result = peer ? ::getpeername(socket, address, &bytes) : ::getsockname(socket, address, &bytes);
    if (result == SOCKET_ERROR) socketErrorTwice();
    else {
        numericEndpointName(address, bytes);
        volatile auto port = ::htons(reinterpret_cast<const sockaddr_in*>(address)->sin_port); (void)port;
    }
}
bool resolveSocketAddress(NativeGameNetworkSocketClient& self, const char* port, std::int32_t type) {
    std::memset(&self.hints, 0, 0x20); self.hints.ai_family = self.family; self.hints.ai_socktype = type;
    const auto error = GetGameNetworkAddressInfo(self.address, port, &self.hints, &self.resolved);
    ::WSASetLastError(error);
    if (!error) return true;
    ::FormatMessageA(0x12ff, nullptr, error, 0x400, GameNetworkSocketServices::Required().resolutionError, 0x400, nullptr);
    ReleaseGameNetworkSockets(); return false;
}
}
std::uint32_t ConnectGameNetworkSocketClient(NativeGameNetworkSocketClient& self, const char* address) { //00599878
    self.connected = 0;
    if (std::strlen(address) > 0x7f) return 0;
    if (!_stricmp(address, "local_host")) self.address = nullptr;
    else {
        std::strcpy(self.addressText, address); self.address = self.addressText;
        //LAN discovery may advertise host:port. Winsock getaddrinfo takes
        //the hostname and TCP service separately; keep configured UDP ports.
        auto* separator=std::strchr(self.addressText, ':');
        if(separator && !std::strchr(separator+1, ':')) {
            if(separator==self.addressText || !separator[1])return 0;
            std::strcpy(self.portText, separator+1);
            self.port=self.portText;
            *separator=0;
        }
    }
    LrcLog("[NETWORK_SOCKET] Connecting host=%s tcpPort=%s\n",
        self.address?self.address:"local_host",self.port?self.port:"");
    if (!AcquireGameNetworkSockets()) return 0;
    if (!resolveSocketAddress(self, self.port, self.socketType)) return 0;
    if (!connectAddressList(self, self.tcpSocket)) { ReleaseGameNetworkSockets(); return 0; }
    describeSocket(self.tcpSocket, true); FreeGameNetworkAddressInfo(self.resolved); describeSocket(self.tcpSocket, false);
    if (self.udpPort) {
        if (!resolveSocketAddress(self, self.udpPort, SOCK_DGRAM)) return 0;
        if (!connectAddressList(self, self.udpSocket)) { ReleaseGameNetworkSockets(); return 0; }
        describeSocket(self.udpSocket, true); FreeGameNetworkAddressInfo(self.resolved); describeSocket(self.udpSocket, false);
    }
    self.connected = 1; GameNetworkServices::Required().foundation.SetMemorySynchronization(1);
    DWORD id;
    self.tcpThread = CreateGameNetworkTcpThread(self, id);
    if (!self.tcpThread) { self.connected = 0; return 0; }
    if (self.udpPort) {
        self.udpThread = CreateGameNetworkUdpThread(self, id);
        if (!self.udpThread) { self.connected = 0; return 0; }
    }
    return 1;
}
}
