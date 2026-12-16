#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#include "GameNetworkNative.h"
#include "core/RecoveredThreadContexts.h"
#include <array>

namespace lrc::game {
using GameNetworkAddressFunction = int (WSAAPI*)(const char*, const char*, const addrinfo*, addrinfo**);
using GameNetworkNameFunction = int (WSAAPI*)(const sockaddr*, int, char*, DWORD, char*, DWORD, int);
using GameNetworkFreeAddressFunction = void (WSAAPI*)(addrinfo*);
struct NativeGameNetworkAddressImports {
    std::uint32_t initialized; //00932cd4
    GameNetworkAddressFunction address; //00932cd8
    GameNetworkNameFunction name; //00932cdc
    GameNetworkFreeAddressFunction release; //00932ce0
};
struct NativeGameNetworkAddressFunction {
    const char* name;
    FARPROC function;
};
using GameNetworkAddressFunctionTable = std::array<NativeGameNetworkAddressFunction, 3>; //0092ae80..97
GameNetworkAddressFunctionTable InitialGameNetworkAddressFunctions() noexcept;
struct NativeNetworkRegistryServer {
    NativeScoreString name, address; //+00/+10
    std::int32_t numPlayers; //+20, server response subtracts one
    std::uint32_t version; //+24
};
struct NativeGameNetworkSocketClient : NativeGameNetworkClient {
    NativeGameNetworkProcessor* processor; //+04, shared8-byte prefix, game/probe owners differ
    void* tcpThread; //+08
    void* udpThread; //+0c
    ScoreNativeTable<NativeScoreString> registry; //+10
    std::uint8_t registryEnabled, untouched21[3]; //+20
    void* socketLock; //+24
    void* sendLock; //+28
    std::uint8_t connected, accepted, untouched2e[2]; //+2c/+2d
    void* udpBuffer; //+30, score allocator
    std::int32_t udpBufferBytes; //+34
    char portText[0x80]; //+38
    char addressText[0x80]; //+b8
    char udpPortText[0x80]; //+138
    std::uint8_t untouched1b8[0x404];
    std::int32_t family, socketType; //+5bc/+5c0
    const char* port; //+5c4
    const char* udpPort; //+5c8
    const char* address; //+5cc
    addrinfo hints; //+5d0, verified32-byte Win32 record
    addrinfo* resolved; //+5f0
    addrinfo* current; //+5f4
    std::uint32_t tcpSocket, udpSocket; //+5f8/+5fc
};
class GameNetworkSocketServices {
public:
    GameNetworkSocketServices(diagnostics::ThreadContextRegistry&, NativeGameNetworkAddressImports&,
        GameNetworkAddressFunctionTable&, char (&resolutionError)[1024], void*& crtHeap) noexcept;
    ~GameNetworkSocketServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNetworkSocketServices& Required();
    diagnostics::ThreadContextRegistry& threads; //existing Engine registry009b6440
    NativeGameNetworkAddressImports& addressImports;
    GameNetworkAddressFunctionTable& addressFunctions;
    char (&resolutionError)[1024]; //existing diagnostic buffer009b9fa0, distinct from00932d00
    void*& crtHeap; //009ba670, borrowed original CRT heap; fallbackaddrinfo usesHeapAlloc/HeapFree
};
const NativeGameNetworkClientMethods& GameNetworkSocketClientMethods() noexcept;
NativeGameNetworkSocketClient* ConstructGameNetworkSocketClient(NativeScoreAllocator*); //0059c3ac/0059954c
void ConfigureGameNetworkSocketClient(NativeGameNetworkSocketClient&, const foundation::DataBlock&); //005982bc
std::uint32_t ConnectGameNetworkSocketClient(NativeGameNetworkSocketClient&, const char*); //00599878
std::uint32_t DisconnectGameNetworkSocketClient(NativeGameNetworkSocketClient&, std::uint8_t fatal); //0059b358
void QueryGameNetworkSocketRegistry(NativeGameNetworkSocketClient&, ScoreNativeTable<NativeNetworkRegistryServer>&); //00598f18
int GetGameNetworkAddressInfo(const char*, const char*, const addrinfo*, addrinfo**); //lazy getaddrinfo owner
int GetGameNetworkNameInfo(const sockaddr*, int, char*, DWORD, char*, DWORD, int); //lazy getnameinfo owner
void FreeGameNetworkAddressInfo(addrinfo*); //lazy freeaddrinfo owner
void* CreateGameNetworkTcpThread(NativeGameNetworkSocketClient&, DWORD&);
void* CreateGameNetworkUdpThread(NativeGameNetworkSocketClient&, DWORD&);
}
static_assert(sizeof(addrinfo) == 0x20);
static_assert(offsetof(lrc::game::NativeGameNetworkSocketClient, registry) == 0x10);
static_assert(offsetof(lrc::game::NativeGameNetworkSocketClient, family) == 0x5bc);
static_assert(offsetof(lrc::game::NativeGameNetworkSocketClient, tcpSocket) == 0x5f8);
static_assert(sizeof(lrc::game::NativeGameNetworkSocketClient) == 0x600);
static_assert(sizeof(lrc::game::NativeNetworkRegistryServer) == 0x28);
static_assert(sizeof(lrc::game::NativeGameNetworkAddressImports) == 0x10);
static_assert(sizeof(lrc::game::NativeGameNetworkAddressFunction) == 8);
