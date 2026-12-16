// ============================================================================
// LRC Engine - Network Client Subsystem Implementation
// Original File: LRC\prog\net\game_client.cpp
// Virtual Address Range: 0x0053E9F0 - 0x00543150
// ============================================================================

#include "game_client.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

// Global Network Client instance (VA: 0x00932890)
static AdrenalinNetClient* g_netClient = nullptr;

// ============================================================================
// AdrenalinGameClientProcessor Implementation
// ============================================================================

AdrenalinGameClientProcessor::AdrenalinGameClientProcessor()
{
}

AdrenalinGameClientProcessor::~AdrenalinGameClientProcessor()
{
}

bool AdrenalinGameClientProcessor::getPlayerProfile(const char* name, NetPlayerProfile& outProfile)
{
    if (!name || name[0] == '\0') {
        return false;
    }

    outProfile.name = name;
    outProfile.login = name;
    outProfile.carId = 0;
    outProfile.money = 5000;
    outProfile.reputation = 100;
    outProfile.rating = 1000;
    outProfile.isReady = false;

    // Load local player defaults from configuration file
    FILE* fp = fopen("resources/game/local_player.cfg", "rt");
    if (fp) {
        char line[256];
        while (fgets(line, sizeof(line), fp)) {
            char key[64], val[64];
            if (sscanf(line, "%63[^=]=%63s", key, val) == 2) {
                if (_stricmp(key, "car") == 0) {
                    outProfile.carId = atoi(val);
                } else if (_stricmp(key, "money") == 0) {
                    outProfile.money = atoi(val);
                }
            }
        }
        fclose(fp);
    }
    return true;
}

bool AdrenalinGameClientProcessor::getGamesList(std::vector<NetGameInfo>& outList)
{
    outList.clear();

    // Default LAN broadcast discovery dummy or local game
    NetGameInfo info;
    info.name = "LRC Server";
    info.hostAddress = "127.0.0.1";
    info.trackName = "resources/game/tracks/moscow_center.blk";
    info.port = 2048;
    info.curPlayers = 1;
    info.maxPlayers = 8;
    info.gameMode = 0;
    info.ping = 15;
    info.isPasswordProtected = false;
    outList.push_back(info);

    return true;
}

void AdrenalinGameClientProcessor::onSetGameMaster(bool isMaster)
{
    if (g_netClient) {
        g_netClient->m_isMaster = isMaster;
    }
}

void AdrenalinGameClientProcessor::onNetTrackChanged(const char* trackName)
{
    if (g_netClient && trackName) {
        g_netClient->m_curTrack = trackName;
    }
}

void AdrenalinGameClientProcessor::onNetRaceSetup()
{
    // Synchronize race start parameters among all clients
}

void AdrenalinGameClientProcessor::addChatMessage(const char* sender, const char* msg)
{
    if (!sender || !msg) return;
    printf("[NET CHAT] %s: %s\n", sender, msg);
}

void AdrenalinGameClientProcessor::playerDisconnected(int playerId)
{
    if (!g_netClient) return;

    for (size_t i = 0; i < g_netClient->m_remotePlayers.size(); ++i) {
        if (g_netClient->m_remotePlayers[i].id == playerId) {
            mp_playerOut(playerId, g_netClient->m_remotePlayers[i].name.c_str());
            g_netClient->m_remotePlayers.erase(g_netClient->m_remotePlayers.begin() + i);
            break;
        }
    }
}

void AdrenalinGameClientProcessor::mp_playerOut(int playerId, const char* playerName)
{
    (void)playerId;
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "%s (out)", playerName ? playerName : "Player");
    printf("[NET] %s\n", buffer);
}

// ============================================================================
// AdrenalinNetClient Implementation
// ============================================================================

AdrenalinNetClient::AdrenalinNetClient()
    : m_connected(false)
    , m_isMaster(false)
    , m_udpPort(2048)
    , m_searchPort(2049)
    , m_serverAddr("127.0.0.1")
    , m_curTrack("resources/game/tracks/default.blk")
    , m_processor(nullptr)
{
    m_processor = new AdrenalinGameClientProcessor();
}

AdrenalinNetClient::~AdrenalinNetClient()
{
    shutdown();
    if (m_processor) {
        delete m_processor;
        m_processor = nullptr;
    }
}

bool AdrenalinNetClient::init(const char* cfgPath)
{
    if (!cfgPath) {
        cfgPath = "game.net.cfg";
    }

    FILE* fp = fopen(cfgPath, "rt");
    if (fp) {
        char line[256];
        while (fgets(line, sizeof(line), fp)) {
            char key[64], val[64];
            if (sscanf(line, "%63[^=]=%63s", key, val) == 2) {
                if (_stricmp(key, "port_udp") == 0) {
                    m_udpPort = atoi(val);
                } else if (_stricmp(key, "port_serv_search") == 0) {
                    m_searchPort = atoi(val);
                }
            }
        }
        fclose(fp);
    }
    return true;
}

void AdrenalinNetClient::shutdown()
{
    disconnect();
    m_remotePlayers.clear();
    m_availableGames.clear();
}

void AdrenalinNetClient::update(float dt)
{
    (void)dt;
    if (!m_connected) return;

    // Pump network receive queue and heartbeat
}

bool AdrenalinNetClient::connectToServer(const char* addr, int port, const char* login, const char* pass)
{
    if (!addr || !login) return false;

    m_serverAddr = addr;
    m_udpPort = port > 0 ? port : m_udpPort;
    m_localProfile.login = login;
    m_localProfile.password = pass ? pass : "";

    if (m_processor) {
        m_processor->getPlayerProfile(login, m_localProfile);
    }

    m_connected = true;
    return true;
}

void AdrenalinNetClient::disconnect()
{
    if (m_connected) {
        m_connected = false;
        m_isMaster = false;
    }
}

void AdrenalinNetClient::sendChatMessage(const char* text)
{
    if (!m_connected || !text) return;
    if (m_processor) {
        m_processor->addChatMessage(m_localProfile.name.c_str(), text);
    }
}

void AdrenalinNetClient::sendSyncMsg(const void* data, size_t size)
{
    (void)data;
    (void)size;
    if (!m_connected) return;
    // Dispatched: "AdrenalinNet syncMsg"
}

void AdrenalinNetClient::sendFinishedMsg(int finishPlace, float raceTime)
{
    (void)finishPlace;
    (void)raceTime;
    if (!m_connected) return;
    // Dispatched: "AdrenalinNet finishedMsg"
}

bool AdrenalinNetClient::processConsoleCommand(const char* cmd)
{
    if (!cmd) return false;

    if (strncmp(cmd, "net_connect", 11) == 0) {
        char addr[128] = "127.0.0.1";
        int port = 2048;
        sscanf(cmd + 11, "%127s %d", addr, &port);
        return connectToServer(addr, port, "Player", "");
    } else if (strcmp(cmd, "net_disconnect") == 0) {
        disconnect();
        return true;
    }
    return false;
}

// ============================================================================
// Net Subsystem Global API
// ============================================================================

bool net_client_init(const char* cfgPath)
{
    if (!g_netClient) {
        g_netClient = new AdrenalinNetClient();
    }
    return g_netClient->init(cfgPath);
}

void net_client_shutdown()
{
    if (g_netClient) {
        delete g_netClient;
        g_netClient = nullptr;
    }
}

void net_client_update(float dt)
{
    if (g_netClient) {
        g_netClient->update(dt);
    }
}

AdrenalinNetClient* get_net_client()
{
    return g_netClient;
}
