// ============================================================================
// LRC Engine - Network Client Subsystem
// Original File: LRC/prog/net/game_client.h
// Virtual Address Range: 0x0053E9F0 - 0x00543150
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "dagor_types.h"
#include "dagor_math.h"

// ----------------------------------------------------------------------------
// Network Player Profile Record
// ----------------------------------------------------------------------------
struct NetPlayerProfile {
    std::string login;
    std::string password;
    std::string name;
    int         id;
    int         carId;
    int         money;
    int         reputation;
    int         rating;
    int         ping;
    bool        isReady;
    bool        isMaster;

    NetPlayerProfile()
        : id(0)
        , carId(0)
        , money(1000)
        , reputation(0)
        , rating(1000)
        , ping(0)
        , isReady(false)
        , isMaster(false)
    {}
};

// ----------------------------------------------------------------------------
// Network Session / Game Info Record
// ----------------------------------------------------------------------------
struct NetGameInfo {
    std::string name;
    std::string hostAddress;
    std::string trackName;
    int         port;
    int         curPlayers;
    int         maxPlayers;
    int         gameMode;
    int         ping;
    bool        isPasswordProtected;

    NetGameInfo()
        : port(2048)
        , curPlayers(1)
        , maxPlayers(8)
        , gameMode(0)
        , ping(0)
        , isPasswordProtected(false)
    {}
};

// ----------------------------------------------------------------------------
// Network Packet Headers & Commands
// ----------------------------------------------------------------------------
enum NetMsgType {
    NET_MSG_PING            = 1,
    NET_MSG_PONG            = 2,
    NET_MSG_LOGIN           = 10,
    NET_MSG_LOGIN_RESP      = 11,
    NET_MSG_GAMES_LIST      = 20,
    NET_MSG_JOIN_GAME       = 21,
    NET_MSG_LEAVE_GAME      = 22,
    NET_MSG_CHAT            = 30,
    NET_MSG_RACE_SETUP      = 40,
    NET_MSG_TRACK_CHANGED   = 41,
    NET_MSG_SYNC            = 50,
    NET_MSG_FINISHED        = 60,
    NET_MSG_PLAYER_DISCONN  = 70
};

// ----------------------------------------------------------------------------
// AdrenalinGameClientProcessor Interface & Implementation
// VA: 0x005400F8 - 0x00541BB4
// ----------------------------------------------------------------------------
class AdrenalinGameClientProcessor {
public:
    AdrenalinGameClientProcessor();
    virtual ~AdrenalinGameClientProcessor();

    virtual bool getPlayerProfile(const char* name, NetPlayerProfile& outProfile);
    virtual bool getGamesList(std::vector<NetGameInfo>& outList);
    virtual void onSetGameMaster(bool isMaster);
    virtual void onNetTrackChanged(const char* trackName);
    virtual void onNetRaceSetup();
    virtual void addChatMessage(const char* sender, const char* msg);
    virtual void playerDisconnected(int playerId);
    virtual void mp_playerOut(int playerId, const char* playerName);
};

// ----------------------------------------------------------------------------
// AdrenalinNetClient - Network Client Manager
// VA: 0x00542C14 - 0x00543141 (VTable: 0x009D85E0)
// ----------------------------------------------------------------------------
class AdrenalinNetClient {
public:
    bool                         m_connected;
    bool                         m_isMaster;
    int                          m_udpPort;
    int                          m_searchPort;
    std::string                  m_serverAddr;
    std::string                  m_curTrack;
    NetPlayerProfile             m_localProfile;
    std::vector<NetPlayerProfile> m_remotePlayers;
    std::vector<NetGameInfo>     m_availableGames;
    AdrenalinGameClientProcessor* m_processor;

    AdrenalinNetClient();
    virtual ~AdrenalinNetClient();

    virtual bool init(const char* cfgPath = "game.net.cfg");
    virtual void shutdown();
    virtual void update(float dt);
    virtual bool connectToServer(const char* addr, int port, const char* login, const char* pass);
    virtual void disconnect();
    virtual void sendChatMessage(const char* text);
    virtual void sendSyncMsg(const void* data, size_t size);
    virtual void sendFinishedMsg(int finishPlace, float raceTime);
    virtual bool processConsoleCommand(const char* cmd);

    bool isConnected() const { return m_connected; }
    bool isGameMaster() const { return m_isMaster; }
};

// ----------------------------------------------------------------------------
// Net Subsystem Global API
// ----------------------------------------------------------------------------
bool net_client_init(const char* cfgPath = "game.net.cfg");
void net_client_shutdown();
void net_client_update(float dt);
AdrenalinNetClient* get_net_client();
