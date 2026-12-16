#pragma once
#include "game/ScoreNativeStorage.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameNetworkSession;
struct NativeGameNetworkProcessor;
struct NativeGameNetworkClient;
struct NativeNetworkRegistryServer;
struct NativeGameNetworkListener;
struct NativeGameNetworkListenerMethods {
    void (__thiscall* release)(NativeGameNetworkListener*, std::uint32_t); //+00,0053d370/0053d570
};
struct NativeGameNetworkListener { const NativeGameNetworkListenerMethods* methods; };
struct NativeGameNetworkClientMethods {
    void (__thiscall* destroy)(NativeGameNetworkClient*); //+00, no deleting-destructor flag
    void (__thiscall* setProcessor)(NativeGameNetworkClient*, NativeGameNetworkProcessor*); //+04
    void (__thiscall* configure)(NativeGameNetworkClient*, NativeScoreProfileBlock*); //+08
    void (__thiscall* queryRegistry)(NativeGameNetworkClient*, ScoreNativeTable<NativeNetworkRegistryServer>*); //+0c
    std::uint32_t (__thiscall* connect)(NativeGameNetworkClient*, const char*); //+10
    std::uint32_t (__thiscall* disconnect)(NativeGameNetworkClient*, std::uint8_t); //+14
    std::int32_t (__thiscall* sendPacket)(NativeGameNetworkClient*, const void*); //+18
    std::int32_t (__thiscall* sendDatagram)(NativeGameNetworkClient*, const void*); //+1c
    std::uint8_t (__thiscall* active)(NativeGameNetworkClient*); //+20, raw AL
    std::uint8_t (__thiscall* accepted)(NativeGameNetworkClient*); //+24
    void (__thiscall* setFlag28)(NativeGameNetworkClient*, std::uint32_t); //+28
};
struct NativeGameNetworkClient { const NativeGameNetworkClientMethods* methods; };
struct NativeGameNetworkTransport;
struct NativeGameNetworkTransportMethods {
    std::uintptr_t unknown00[6];
    void (__thiscall* sendPacket)(NativeGameNetworkTransport*, const void*); //+18, RET4
    void (__thiscall* sendDatagram)(NativeGameNetworkTransport*, const void*); //+1c, RET4
};
struct NativeGameNetworkTransport { const NativeGameNetworkTransportMethods* methods; };
struct NativeGameNetworkParticipant {
    NativeScoreString name; //+00
    std::int32_t status; //+10
    NativeScorePlayer* player; //+14, borrowed player registry entry
};
struct NativeGameNetworkProcessorMethods {
    void (__thiscall* base00)(NativeGameNetworkProcessor*); //00453994, RET0
    void (__thiscall* initialize)(NativeGameNetworkProcessor*); //00453994
    void (__thiscall* shutdown)(NativeGameNetworkProcessor*); //00453994
    void (__thiscall* releasePacket)(NativeGameNetworkProcessor*, std::uint32_t*, std::uint8_t); //0059c20c,RET8
    void (__thiscall* processControl)(NativeGameNetworkProcessor*, const std::uint32_t*); //0053d570,RET4
    void (__thiscall* processResponse)(NativeGameNetworkProcessor*, const std::uint32_t*); //0053db74,RET4
    void (__thiscall* processDatagram)(NativeGameNetworkProcessor*, const std::uint32_t*); //0053ddbc,RET4
    void (__thiscall* connected)(NativeGameNetworkProcessor*); //0053d360
    void (__thiscall* disconnected)(NativeGameNetworkProcessor*); //0053d370
    const char* (__thiscall* computerName)(NativeGameNetworkProcessor*); //0053d34c
};
struct NativeGameNetworkProcessor {
    const NativeGameNetworkProcessorMethods* methods;
    NativeGameNetworkTransport* transport; //+04, borrowed socket-client prefix
};
// Verified processor prefix at009327e0. Response words are owned packet
// allocations; they are unrelated to the semantic Engine DataBlock layout.
struct NativeGameNetworkSession : NativeGameNetworkProcessor {
    NativeScoreString computerName; //+08
    NativeScoreString login; //+18
    NativeScoreString password; //+28
    NativeGameNetworkListener* connectionListener; //+38,0053e814, released by0053d370
    std::int32_t connectionStatus; //+3c, state2 completes handshake
    std::uint32_t everyoneReady; //+40
    std::int32_t localId; //+44
    std::uint32_t* responseProfile; //+48
    std::uint32_t* responseTrack; //+4c
    std::uint32_t* responseParameters; //+50, command0803
    std::uint32_t* responsePlayers; //+54
    std::uint32_t* responseGames; //+58
    std::uint32_t* responseCreate; //+5c
    std::uint32_t* responseJoin; //+60
    void* messageLock; //+64,00542240 creates existing Engine critical section
    ScoreNativeTable<std::uint32_t*> messages; //+68..77, owned packet pointers or sentinel1/2
    std::uint8_t gameOwner, untouched79[3]; //+78
    ScoreNativeTable<NativeGameNetworkParticipant> participants; //+7c..8b
};
class GameNetworkServices {
public:
    GameNetworkServices(GameFoundationBridge&, foundation::EngineClock&,
        NativeGameNetworkSession&, NativeGameNetworkClient*&,
        NativeScoreProfileBlock*& storedCarPreset, NativeScoreString& serverAddress,
        std::uint8_t& enabled) noexcept;
    ~GameNetworkServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNetworkServices& Required();
    GameFoundationBridge& foundation;
    foundation::EngineClock& clock;
    NativeGameNetworkSession& session;
    NativeGameNetworkClient*& client; //00932890, same client as saved profiles
    NativeScoreProfileBlock*& storedCarPreset; //009324fc
    NativeScoreString& serverAddress; //00932894..009328a3
    std::uint8_t& enabled; //00932958,00543d0c
};

void OpenGameNetwork(); //0053e624
std::uint8_t ConnectGameNetwork(const char*); //0053e804
std::uint8_t ConnectGameNetworkWithListener(const char*, NativeGameNetworkListener*, std::int32_t timeout); //0053e814
NativeGameNetworkClient* CreateNativeGameNetworkClient(); //required socket owner0059c3ac
void BuildNetworkClientConfiguration(foundation::DataBlock&, const foundation::IniReader&); //0059c508
void CloseGameNetwork(); //00542c5c
void DisconnectGameNetwork(); //0053ea04
bool SavedProfileNetworkActive(); //0053ea18
void SaveNetworkProfilePlayer(NativeScorePlayer*); //0053ea2c
void SendNetworkPlayerProfile(const foundation::DataBlock&); //0053eb10
std::uint8_t SaveNetworkGarageCars(std::int32_t, std::int32_t); //0053f2ec
std::uint8_t SynchronizeNetworkParticipants(NativeGameNetworkSession&,
    std::uint8_t loadLocalProfile, std::uint8_t loadRemoteProfiles); //0053f31c, RET8
void SetNetworkClientReady(std::uint8_t); //0053f194
bool NetworkEveryoneReady(); //0053f294
void RequestNetworkRaceStart(); //0053f1f0, command0809
bool NetworkRaceStartReady(); //0053f244, active && unsigned ready>=2
void __fastcall SendActiveNetworkDatagram(const void*); //0053f2c0, ECXpacket
std::int32_t NetworkParticipantCount(); //0053f0b8
const char* NetworkParticipantName(std::int32_t); //0053f0d8
std::int32_t NetworkParticipantStatus(std::int32_t); //0053f158
std::uint8_t NetworkIsGameOwner(); //0053f270
void SendNetworkChat(const char*, std::int32_t); //00540400, ECX/EDX
void ChangeNetworkTrack(); //00540570
std::uint8_t SynchronizeNetworkTrackTable(); //0053ed04
void SendNetworkRaceParameters(std::int32_t, std::int32_t, const foundation::DataBlock&); //005405f8
void QueryNetworkGames(foundation::DataBlock&); //0054080c
std::int32_t CreateNetworkGame(const char*); //005409b0
std::uint8_t JoinNetworkGame(std::int32_t, const char*); //00540bcc
std::uint8_t BeginNetworkServerSearch(); //0054189c
void EndNetworkServerSearch(); //00541ae8
struct NativeFoundNetworkServer {
    NativeScoreString name; //+00
    NativeScoreString address; //+10
    std::int32_t numPlayers; //+20
    std::uint32_t untouched24;
    std::uint16_t version; //+28, high byte major / low byte minor
    std::uint16_t untouched2a;
};
void CopyFoundNetworkServers(ScoreNativeTable<NativeFoundNetworkServer>&); //00541bb4
}
static_assert(sizeof(lrc::game::NativeGameNetworkClientMethods) == 0x2c);
static_assert(sizeof(lrc::game::NativeGameNetworkProcessorMethods) == 0x28);
static_assert(sizeof(lrc::game::NativeGameNetworkProcessor) == 8);
static_assert(sizeof(lrc::game::NativeGameNetworkParticipant) == 0x18);
static_assert(offsetof(lrc::game::NativeGameNetworkSession, localId) == 0x44);
static_assert(offsetof(lrc::game::NativeGameNetworkSession, participants) == 0x7c);
static_assert(offsetof(lrc::game::NativeGameNetworkSession, messages) == 0x68);
static_assert(sizeof(lrc::game::NativeGameNetworkSession) == 0x8c);
static_assert(sizeof(lrc::game::NativeFoundNetworkServer) == 0x2c);
