#include "GameNetworkNative.h"
#include "GameNetworkPacketOutput.h"
#include "game/GameSavedProfiles.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/ScoreNativeString.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "integration/GameIniFiles.h"
#include "integration/GameLuaStrings.h"
#include "LrcLog.h"
#include "recovery/foundation.h"
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameNetworkServices* activeNetwork = nullptr;
constexpr std::uint32_t packetTag = 0xffffff00u;
void writeWord(GameNetworkPacketOutput& output, std::uint32_t word) { output.Write(&word, 4); }
void beginPacket(GameNetworkPacketOutput& output, std::uint32_t command, std::uint32_t id) {
    writeWord(output, 0); writeWord(output, packetTag);
    writeWord(output, command); writeWord(output, id);
}
void sendPacket(GameNetworkPacketOutput& output) {
    const auto length = output.Length() - 8;
    *reinterpret_cast<std::uint32_t*>(output.Data()) = length;
    auto* transport = GameNetworkServices::Required().session.transport;
    transport->methods->sendPacket(transport, output.Data());
}
void writePaddedString(GameNetworkPacketOutput& output, const char* text, std::uint32_t length) {
    writeWord(output, length); output.Write(text, static_cast<std::int32_t>(length));
    if (length & 3u) { const std::uint32_t zero = 0; output.Write(&zero, 4 - (length & 3u)); }
}
void clearResponse(std::uint32_t*& packet) {
    if (packet) { GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet); packet = nullptr; }
}
//00793d6c is supplied by the existing Engine lifecycle/resource-loading owner.
void awaitResponse(std::uint32_t*& response) {
    for (std::int32_t remaining = 2000; remaining > 0; remaining -= 50) {
        if (response) break;
        foundation::SleepEngineThread(GameNetworkServices::Required().clock, 50);
    }
}
std::uint32_t readWord(foundation::MemoryInput& input) {
    std::uint32_t value; input.Read(&value, 4); return value;
}
void loadProtocolBlock(foundation::DataBlock& block, foundation::MemoryInput& input,
                       const char* operation, std::int32_t line) {
    // Game protocol writers0068647c always send BLK1.1 binary data. This uses
    // the existing Engine codec; a malformed block takes the native verify path.
    try { block.LoadBinary(input); }
    catch (const foundation::StreamError&) {
        auto& diagnostics = GameNetworkServices::Required().foundation.Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/net\\game_client.cpp", line);
        diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
            "../..\\LRC/prog/net\\game_client.cpp", line, operation, "blk.loadFromStream(load)");
    }
}
bool requestPlayerProfile(NativeGameNetworkSession& session, std::int32_t id,
                          foundation::DataBlock& block) { //request portion of0053f31c
    ClearProfileContents(*ProfileHandle(block));
    clearResponse(session.responseProfile);
    const std::uint32_t packet[]{12, packetTag, 0x804, static_cast<std::uint32_t>(session.localId),
        static_cast<std::uint32_t>(id)};
    session.transport->methods->sendPacket(session.transport, packet);
    awaitResponse(session.responseProfile);
    auto* response = session.responseProfile;
    if (!response) return false;
    if (!response[3]) {
        clearResponse(session.responseProfile);
        return false;
    }
    foundation::MemoryInput input(response + 4, static_cast<std::int32_t>(response[0] - 8u));
    loadProtocolBlock(block, input, "AdrenalinGameClientProcessor::getPlayerProfile", 0x10b);
    clearResponse(session.responseProfile);
    return true;
}
void readParticipantName(foundation::MemoryInput& input, NativeScoreString& name) {
    const auto length = readWord(input);
    const auto required = static_cast<std::int32_t>(length + 1u);
    if (name.capacity < required) {
        auto* replacement = static_cast<char*>(name.allocator->methods->reallocate(name.allocator,
            name.characters, required));
        const auto bytes = name.allocator->methods->blockSize(name.allocator, replacement);
        if (replacement) { name.capacity = bytes; name.count = required; name.characters = replacement; }
    } else name.count = required;
    input.Read(name.characters, static_cast<std::int32_t>(length));
    if (length & 3u) input.SeekRelative(4 - (length & 3u));
    name.characters[length] = 0;
}
void appendParticipant(NativeGameNetworkSession& session, const NativeScoreString& name,
                       std::int32_t status, NativeScorePlayer* player) {
    auto& table = session.participants;
    auto at = table.count;
    auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    if (table.capacity >= required) table.count = required;
    else {
        const auto increased = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.capacity) + 8u);
        if (required <= increased) required = increased;
        auto* memory = table.allocator;
        const auto fits = memory->methods->hasCapacity(memory, table.entries, required * 0x18u);
        const auto bytes = memory->methods->blockSize(memory, table.entries);
        if (fits) {
            //0053f826..850 publishes zero-extended AL as the data word.
            table.capacity = bytes / 0x18;
            table.entries = reinterpret_cast<NativeGameNetworkParticipant*>(static_cast<std::uintptr_t>(fits));
            ++table.count;
        } else at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, memory, at, 1, 0x18, nullptr, 8);
    }
    auto& entry = table.entries[at];
    track_storage::Initialize(entry.name, true);
    lrc_score_host::assignString(&entry.name, track_storage::Text(name));
    entry.status = status; entry.player = player;
}
}
GameNetworkServices::GameNetworkServices(GameFoundationBridge& memory, foundation::EngineClock& time,
    NativeGameNetworkSession& native, NativeGameNetworkClient*& connection,
    NativeScoreProfileBlock*& preset, NativeScoreString& address, std::uint8_t& enabled) noexcept
    : foundation(memory), clock(time), session(native), client(connection), storedCarPreset(preset),
      serverAddress(address), enabled(enabled) {}
GameNetworkServices::~GameNetworkServices() { Deactivate(); }
void GameNetworkServices::Activate() {
    if (activeNetwork && activeNetwork != this) throw std::logic_error("Game network already composed");
    activeNetwork = this;
}
void GameNetworkServices::Deactivate() noexcept { if (activeNetwork == this) activeNetwork = nullptr; }
GameNetworkServices& GameNetworkServices::Required() {
    if (!activeNetwork) throw std::logic_error("Game network is not composed");
    return *activeNetwork;
}
bool SavedProfileNetworkActive() { //0053ea18
    auto* client = GameNetworkServices::Required().client;
    return client && client->methods->active(client) != 0;
}
void DisconnectGameNetwork() { //0053ea04
    auto* client = GameNetworkServices::Required().client;
    if (client) client->methods->disconnect(client, 0);
}
void CloseGameNetwork() { //00542c5c
    auto& service = GameNetworkServices::Required();
    if (!service.client) return;
    service.client->methods->setProcessor(service.client, nullptr);
    if (service.client->methods->active(service.client)) service.client->methods->disconnect(service.client, 0);
    service.client->methods->destroy(service.client);
    service.client = nullptr;
}
void BuildNetworkClientConfiguration(foundation::DataBlock& block, const foundation::IniReader& reader) {
    block.SetStr("family", reader.GetString("family", "PF_INET"));
    block.SetStr("socket_type", reader.GetString("socket_type", "TCP"));
    block.SetStr("address", reader.GetString("address", std::getenv("COMPUTERNAME")));
    for (const auto* key : {"port", "port_udp"})
        if (reader.GetString(key, nullptr)) block.SetStr(key, reader.GetString(key, nullptr));
    block.SetInt("max_udp_packet_size", reader.GetInt("max_udp_packet_size", 0x400));
    if (reader.GetString("registry", nullptr)) block.SetStr("registry", reader.GetString("registry", nullptr));
    for (std::int32_t index = 0; index < 16; ++index) {
        GameLuaString key(""); lrc_score_host::formatString(&key.value, 32, "registry_%d", &index);
        if (reader.GetString(key.CStr(), nullptr)) block.SetStr(key.CStr(), reader.GetString(key.CStr(), nullptr));
    }
}
void OpenGameNetwork() { //0053e624
    auto& service = GameNetworkServices::Required();
    service.client = CreateNativeGameNetworkClient();
    service.client->methods->setProcessor(service.client, &service.session);
    service.client->methods->setFlag28(service.client, 0);
    service.session.everyoneReady = 0;
    foundation::IniReader reader;
    GameIniFiles files(service.foundation.Files());
    reader.LoadFile("game.net.cfg", files); reader.SelectSection("client");
    lrc_score_host::assignString(&service.session.computerName,
        reader.GetString("name", std::getenv("COMPUTERNAME")));
    foundation::DataBlock configuration;
    BuildNetworkClientConfiguration(configuration, reader);
    service.client->methods->configure(service.client, ProfileHandle(configuration));
    service.enabled = 0;
    NativeSavedProfileOwner().Select(-1);
}
std::uint8_t ConnectGameNetwork(const char* address) { //0053e804
    return ConnectGameNetworkWithListener(address, nullptr, 2000);
}
std::uint8_t ConnectGameNetworkWithListener(const char* address, NativeGameNetworkListener* listener,
                                      std::int32_t remaining) { //0053e814
    auto& service = GameNetworkServices::Required();
    if (!service.client) return 0;
    if (service.client->methods->active(service.client)) {
        if (std::strcmp(address, track_storage::Text(service.serverAddress)) == 0) return 1;
        service.client->methods->disconnect(service.client, 0);
    }
    service.session.connectionListener = listener;
    lrc_score_host::assignString(&service.serverAddress, address);
    service.client->methods->connect(service.client, address);
    if (service.client->methods->active(service.client)) {
        while (remaining > 0) {
            if (service.session.connectionStatus == 2) return service.client->methods->active(service.client);
            foundation::SleepEngineThread(service.clock, 30); remaining -= 30;
        }
        if (service.client->methods->active(service.client)) service.client->methods->disconnect(service.client, 0);
    }
    return 0;
}
void SaveNetworkProfilePlayer(NativeScorePlayer* player) { //0053ea2c
    if (!SavedProfileNetworkActive()) return;
    auto& session = GameNetworkServices::Required().session;
    foundation::DataBlock block;
    block.SetStr("login", track_storage::Text(session.login));
    block.SetStr("password", track_storage::Text(session.password));
    player->saveProfile(&block, 1);
    SendNetworkPlayerProfile(block);
}
void SendNetworkPlayerProfile(const foundation::DataBlock& block) { //0053eb10
    if (!SavedProfileNetworkActive()) return;
    auto& session = GameNetworkServices::Required().session;
    GameNetworkPacketOutput output(GameFoundationBridge::Required().DefaultAllocator(), 0x1000, 0x10000);
    beginPacket(output, 0x805, session.localId);
    for (const auto* text : {&session.computerName, &session.login})
        writePaddedString(output, text->characters, text->count < 1 ? 0u : text->count - 1u);
    block.SaveBinary(output); sendPacket(output);
}
void SendNetworkRaceParameters(std::int32_t track, std::int32_t heat,
                              const foundation::DataBlock& block) { //005405f8
    if (!SavedProfileNetworkActive()) return;
    GameNetworkPacketOutput output(GameFoundationBridge::Required().DefaultAllocator(), 0x400, 0x400);
    beginPacket(output, 0x815, GameNetworkServices::Required().session.localId);
    writeWord(output, track); writeWord(output, heat);
    block.SaveBinary(output); sendPacket(output);
}
void SetNetworkClientReady(std::uint8_t value) { //0053f194
    if (!SavedProfileNetworkActive()) return;
    auto& session = GameNetworkServices::Required().session;
    const std::uint32_t packet[]{12, packetTag, 0x808, static_cast<std::uint32_t>(session.localId), value};
    session.transport->methods->sendPacket(session.transport, packet);
}
bool NetworkEveryoneReady() { //0053f294, unsigned comparison
    return SavedProfileNetworkActive() && GameNetworkServices::Required().session.everyoneReady >= 1u;
}
std::int32_t NetworkParticipantCount() { //0053f0b8
    return SavedProfileNetworkActive() ? GameNetworkServices::Required().session.participants.count : 0;
}
const char* NetworkParticipantName(std::int32_t index) { //0053f0d8
    if (!SavedProfileNetworkActive()) return "???";
    const auto& session = GameNetworkServices::Required().session;
    if (index == -1) return track_storage::Text(session.login);
    if (index >= 0 && index < session.participants.count)
        return track_storage::Text(session.participants.entries[index].name);
    return "N/A";
}
std::int32_t NetworkParticipantStatus(std::int32_t index) { //0053f158
    if (!SavedProfileNetworkActive()) return 0;
    const auto& participants = GameNetworkServices::Required().session.participants;
    return index >= 0 && index < participants.count ? participants.entries[index].status : 0;
}
std::uint8_t NetworkIsGameOwner() { //0053f270, raw AL
    return SavedProfileNetworkActive() ? GameNetworkServices::Required().session.gameOwner : 0;
}
std::uint8_t SaveNetworkGarageCars(std::int32_t first, std::int32_t second) { //0053f2ec
    if (!SavedProfileNetworkActive()) return 0;
    return SynchronizeNetworkParticipants(GameNetworkServices::Required().session,
        static_cast<std::uint8_t>(first), static_cast<std::uint8_t>(second));
}
std::uint8_t SynchronizeNetworkParticipants(NativeGameNetworkSession& session,
    std::uint8_t loadLocalProfile, std::uint8_t loadRemoteProfiles) { //0053f31c
    clearResponse(session.responsePlayers);
    const std::uint32_t packet[]{8, packetTag, 0x806, static_cast<std::uint32_t>(session.localId)};
    session.transport->methods->sendPacket(session.transport, packet);
    awaitResponse(session.responsePlayers);
    auto* response = session.responsePlayers;
    if (!response) return 0;
    for (std::int32_t i = 0; i < session.participants.count; ++i)
        track_storage::Release(session.participants.entries[i].name);
    session.participants.count = 0;
    {
        foundation::MemoryInput input(response + 3, static_cast<std::int32_t>(response[0] - 4u));
        foundation::DataBlock profile;
        ScoreLocalString name;
        const auto localId = static_cast<std::int32_t>(readWord(input));
        const auto localStatus = static_cast<std::int32_t>(readWord(input));
        readParticipantName(input, name.value);
        lrc_score_players::CreatePlayer(0, "resources/game/local_player.cfg");
        lrc_score_players::SelectPlayer(0);
        if (loadLocalProfile && requestPlayerProfile(session, -1, profile))
            lrc_score_players::getLocalPlayer()->loadProfile(&profile, 1);
        auto* local = lrc_score_players::getLocalPlayer();
        LrcLog("[NETWORK_PLAYERS] Local=%p name(cap=%d count=%d data=%p allocator=%p) incoming=%s\n",
            local,local->name.capacity,local->name.count,local->name.characters,local->name.allocator,name.text());
        lrc_score_host::assignString(&local->name, name.text());
        local->loaderFlag7d = 1; local->networkId = localId; session.localId = localId;
        appendParticipant(session, name.value, localStatus, local);
        std::int32_t playerIndex = 1;
        auto id = static_cast<std::int32_t>(readWord(input));
        while (id != -1) {
            const auto status = static_cast<std::int32_t>(readWord(input));
            readParticipantName(input, name.value);
            lrc_score_players::CreatePlayer(playerIndex, "resources/game/ai_player.cfg");
            if (loadRemoteProfiles && requestPlayerProfile(session, id, profile))
                lrc_score_players::PlayerAt(playerIndex)->loadProfile(&profile, 1);
            auto* player = lrc_score_players::PlayerAt(playerIndex);
            lrc_score_host::assignString(&player->name, name.text());
            player->loaderFlag7d = 1; player->networkId = id;
            appendParticipant(session, name.value, status, player);
            ++playerIndex; id = static_cast<std::int32_t>(readWord(input));
        }
    }
    clearResponse(session.responsePlayers);
    return 1;
}
void SendNetworkChat(const char* message, std::int32_t length) { //00540400
    if (!SavedProfileNetworkActive()) return;
    GameNetworkPacketOutput output(GameFoundationBridge::Required().DefaultAllocator(), 0x400, 0x400);
    beginPacket(output, 0x814, GameNetworkServices::Required().session.localId);
    const auto* name = track_storage::Text(lrc_score_players::getLocalPlayer()->name);
    output.Write(name, static_cast<std::int32_t>(std::strlen(name)));
    output.Write("> ", 2); output.Write(message, length); sendPacket(output);
}
void ChangeNetworkTrack() { //00540570
    if (!SavedProfileNetworkActive()) return;
    NativeTrackCatalog();
    auto& catalog = NativeTrackCatalog();
    auto* track = catalog.getGroup(catalog.selectedGroupIndex);
    const auto index = NativeTrackIndex(catalog, track);
    auto& reloaded = NativeTrackCatalog();
    const auto race = reloaded.getGroup(reloaded.selectedGroupIndex)->selectedRaceIndex;
    const std::uint32_t packet[]{12, packetTag, 0x813, static_cast<std::uint32_t>(index),
        static_cast<std::uint32_t>(race)};
    auto* transport = GameNetworkServices::Required().session.transport;
    transport->methods->sendPacket(transport, packet);
}
std::uint8_t SynchronizeNetworkTrackTable() { //0053ed04
    if (!SavedProfileNetworkActive()) return 0;
    auto& session = GameNetworkServices::Required().session;
    clearResponse(session.responseTrack);
    const std::uint32_t packet[]{8, packetTag, 0x807, 0};
    session.transport->methods->sendPacket(session.transport, packet);
    awaitResponse(session.responseTrack);
    auto* response = session.responseTrack;
    if (!response) return 0;
    foundation::DataBlock definitions;
    foundation::MemoryInput input(response + 5, static_cast<std::int32_t>(response[0] - 12u));
    //0053ed04 ignores the boolean loadFromStream result and keeps the
    //partially decoded block. The Engine codec expresses read failure by throw.
    try { definitions.LoadBinary(input); }
    catch (const foundation::StreamError&) {}
    auto& catalog = NativeTrackCatalog();
    ReplaceNativeTrackCatalog(catalog, definitions, response[3], response[4]);
    for (auto index = catalog.groups.count - 1; index >= 0; --index)
        if (auto* track = catalog.getGroup(index)) track->opened = 1;
    foundation::DataBlock modes;
    try { modes.LoadBinary(input); }
    catch (const foundation::StreamError&) {}
    std::int32_t flatIndex = 0;
    for (std::int32_t trackIndex = 0; trackIndex < catalog.groups.count; ++trackIndex) {
        auto* track = catalog.getGroup(trackIndex);
        for (std::int32_t raceIndex = 0; raceIndex < track->races.count; ++raceIndex) {
            const auto* block = modes.GetBlock(flatIndex);
            modes.NameById(modes.FindName(block->BlockName())); //00680a04 call retained
            const std::int32_t args[]{trackIndex, raceIndex};
            { ScoreLocalString unused; unused.assign(""); unused.format(32, "rm%d_%d", args); }
            LoadNativeRaceSettings(*track->getRace(raceIndex), *modes.GetBlock(flatIndex));
            ++flatIndex;
        }
    }
    clearResponse(session.responseTrack); return 1;
}
void QueryNetworkGames(foundation::DataBlock& block) { //0054080c
    if (!SavedProfileNetworkActive()) return;
    ClearProfileContents(*ProfileHandle(block));
    auto& session = GameNetworkServices::Required().session;
    clearResponse(session.responseGames);
    const std::uint32_t packet[]{8, packetTag, 0x816, 0};
    session.transport->methods->sendPacket(session.transport, packet);
    awaitResponse(session.responseGames);
    if (auto* response = session.responseGames) {
        foundation::MemoryInput input(response + 3, static_cast<std::int32_t>(response[0] - 4u));
        loadProtocolBlock(block, input, "AdrenalinGameClientProcessor::getGamesList", 0x17f);
        LrcLog("[NETWORK] Games list reply decoded: blocks=%d parameters=%d\n",
            block.BlockCount(), block.ParamCount());
        clearResponse(session.responseGames);
    } else {
        LrcLog("[NETWORK] Games list request timed out: status=%d\n", session.connectionStatus);
    }
}
std::int32_t CreateNetworkGame(const char* name) { //005409b0
    if (!SavedProfileNetworkActive()) return -1;
    auto& session = GameNetworkServices::Required().session;
    clearResponse(session.responseCreate);
    GameNetworkPacketOutput output(GameFoundationBridge::Required().DefaultAllocator(), 0x1000, 0x10000);
    beginPacket(output, 0x817, session.localId);
    writePaddedString(output, name, name ? static_cast<std::uint32_t>(std::strlen(name)) : 0);
    sendPacket(output); awaitResponse(session.responseCreate);
    if (!session.responseCreate) return -101;
    const auto result = static_cast<std::int32_t>(session.responseCreate[3]);
    clearResponse(session.responseCreate); return result;
}
void RequestNetworkRaceStart() { //0053f1f0
    if (!SavedProfileNetworkActive()) return;
    auto& session = GameNetworkServices::Required().session;
    const std::uint32_t packet[]{8, 0xffffff00u, 0x809, static_cast<std::uint32_t>(session.localId)};
    session.transport->methods->sendPacket(session.transport, packet);
}
bool NetworkRaceStartReady() { //0053f244
    return SavedProfileNetworkActive() && GameNetworkServices::Required().session.everyoneReady > 1u;
}
void __fastcall SendActiveNetworkDatagram(const void* packet) { //0053f2c0
    if (!SavedProfileNetworkActive()) return;
    auto* transport = GameNetworkServices::Required().session.transport;
    transport->methods->sendDatagram(transport, packet);
}
std::uint8_t JoinNetworkGame(std::int32_t index, const char* password) { //00540bcc
    if (!SavedProfileNetworkActive()) return 0;
    auto& session = GameNetworkServices::Required().session;
    session.gameOwner = 0;
    //00540c20..ca3 assigns the supplied password into the login String+18.
    if (password) lrc_score_host::assignString(&session.login, password);
    clearResponse(session.responseJoin);
    GameNetworkPacketOutput output(GameFoundationBridge::Required().DefaultAllocator(), 0x1000, 0x10000);
    beginPacket(output, 0x818, session.localId); writeWord(output, index);
    writePaddedString(output, password, password ? static_cast<std::uint32_t>(std::strlen(password)) : 0);
    sendPacket(output);
    //Original00540df6 waits on+5c (create response), then consumes+60.
    awaitResponse(session.responseCreate);
    if (!session.responseJoin) return 1;
    const auto result = session.responseJoin[3] != 0;
    if (result) session.localId = session.responseJoin[4];
    clearResponse(session.responseJoin); return static_cast<std::uint8_t>(result);
}
}
