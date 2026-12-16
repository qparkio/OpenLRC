#pragma once
#include "GameNetworkNative.h"
#include "recovery/foundation_synchronization.h"
namespace lrc::game {
// References to the process cells shared with the socket client and menu.
class GameNetworkDiscoveryServices {
public:
    GameNetworkDiscoveryServices(GameFoundationBridge&, foundation::CriticalSectionPlatform&,
        std::int32_t& socketUsers, char (&socketError)[1024], std::uint32_t& socket,
        void**& lockCell, ScoreNativeTable<NativeFoundNetworkServer>&, void*& thread) noexcept;
    ~GameNetworkDiscoveryServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNetworkDiscoveryServices& Required();
    GameFoundationBridge& foundation;
    foundation::CriticalSectionPlatform& synchronization;
    std::int32_t& socketUsers; //00933100
    char (&socketError)[1024]; //00932d00
    std::uint32_t& socket; //00932878, Win32 SOCKET
    void**& lockCell; //0093287c, owning4-byte cell/24-byte contained critical section
    ScoreNativeTable<NativeFoundNetworkServer>& results; //00932880..0093288f
    void*& thread; //009328a4, Win32 HANDLE
};
std::uint8_t AcquireGameNetworkSockets(); //0059c804
void ReleaseGameNetworkSockets(); //0059c7c8
const char* FormatGameNetworkSocketError(std::uint32_t); //0059c7e0
// These adapters share the same Engine allocation and Win32 synchronization
// owners as discovery, the session processor and the socket client.
void* CreateGameNetworkCriticalSection();
void DestroyGameNetworkCriticalSection(void*);
void EnterGameNetworkCriticalSection(void*);
void LeaveGameNetworkCriticalSection(void*);
}
