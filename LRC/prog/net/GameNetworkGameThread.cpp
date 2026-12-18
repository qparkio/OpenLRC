#include "GameNetworkGameThread.h"
#include "GameNetworkDiscovery.h"
#include "integration/GameRaceModuleState.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "game/LadaGameMode.h"
#include "game/ScoreGameplayContext.h"
#include "game/ScoreNativeString.h"
#include "game/GameTrackStorage.h"
#include "integration/GameDeferredActions.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "integration/GameLuaDataBlock.h"
#include "integration/GameGuiSounds.h"
#include "integration/GameApplicationStartup.h"
#include "gui/GameMenuController.h"
#include "recovery/foundation.h"
#include "LrcLog.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
void InitializeGameNetworkFrameModules() { race_modules::initNetwork(); }
namespace {
GameNetworkGameThreadServices* activeGameThread = nullptr;
class GameMessageLock {
public:
    explicit GameMessageLock(void** cell) : cell_(cell) { if (cell_) EnterGameNetworkCriticalSection(*cell_); }
    ~GameMessageLock() noexcept(false) { if (cell_) LeaveGameNetworkCriticalSection(*cell_); }
private:
    void** cell_;
};
void processTrackChange(const std::uint32_t* packet) {
    auto& catalog = NativeTrackCatalog();
    auto* group = catalog.getGroup(catalog.selectedGroupIndex);
    if (NativeTrackIndex(catalog, group) == static_cast<std::int32_t>(packet[3]) &&
        (!group || group->selectedRaceIndex == static_cast<std::int32_t>(packet[4]))) return;
    catalog.selectedGroupIndex = static_cast<std::int32_t>(packet[3]); //005a7b38 literal selected-index store
    if (catalog.getGroup(catalog.selectedGroupIndex))
        catalog.getGroup(catalog.selectedGroupIndex)->selectedRaceIndex = static_cast<std::int32_t>(packet[4]);
    InvokeGameMenuFunction("onNetTrackChanged");
}
void processChat(const std::uint32_t* packet) {
    auto* lua = GetMenuLua();
    if (!lua) return;
    auto& foundation = GameNetworkServices::Required().foundation;
    auto* memory = foundation.TemporaryAllocator();
    auto* text = static_cast<char*>(memory->methods->allocate(memory, packet[0] - 7u));
    std::memcpy(text, packet + 4, packet[0] - 8u); text[packet[0] - 8u] = 0;
    lua_pushlstring(lua, "addChatMessage", 14); lua_gettable(lua, LUA_GLOBALSINDEX);
    //00613184 is lua_type, and the original branch tests zero (LUA_TNIL).
    if (!lua_type(lua, -1)) {
        lua_settop(lua, -2);
        ScoreGameplayContext::Required().AddDebugText(text, nullptr, nullptr, 0xffc80000u);
    } else { lua_pushstring(lua, text); lua_call(lua, 1, 0); }
    LrcLog("[NETWORK_CHAT] Message delivered to current GUI: %s\n",text);
    foundation.ReleaseAnyMemory(text);
    auto& sound = GameGuiSoundServices::Required();
    auto& state = GameNetworkGameThreadServices::Required();
    const auto id = sound.names->Acquire(state.chatTone ? "NavFwdClick" : "NavBackClick");
    PlayGameGuiSound(id); state.chatTone = state.chatTone == 0;
}
void processRaceParameters(const std::uint32_t* packet) {
    foundation::MemoryInput input(packet + 4, static_cast<std::int32_t>(packet[0] - 8u));
    std::int32_t track, race; input.Read(&track, 4); input.Read(&race, 4);
    auto& catalog = NativeTrackCatalog();
    foundation::DataBlock block; //existing semantic DataBlock proxy owns its storage
    //Native00682960's Boolean result is ignored here. The existing codec's
    //StreamError adapter represents that false result, leaving partial values.
    try { block.LoadBinary(input); } catch (const foundation::StreamError&) {}
    LoadNativeRaceSettings(*catalog.getGroup(track)->getRace(race), block);
    auto* current = catalog.getCurrentRace();
    if (current != catalog.getGroup(track)->getRace(race)) return;
    auto* lua = GetMenuLua();
    if (!lua) return;
    lua_pushlstring(lua, "tracks", 6); lua_gettable(lua, LUA_GLOBALSINDEX);
    if (!lua_type(lua, -1)) { lua_settop(lua, -2); return; }
    lua_pushlstring(lua, "onNetRaceSetup", 14); lua_gettable(lua, -2);
    if (!lua_type(lua, -1)) { lua_settop(lua, -2); return; }
    PushDataBlockTable(lua, block); lua_call(lua, 1, 0);
}
void processPlayerOut(const std::uint32_t* packet) {
    const auto id = static_cast<std::int32_t>(packet[3]);
    auto& session = GameNetworkServices::Required().session;
    auto& localization = GameTrackCatalogServices::Required().localization;
    for (std::int32_t index = 0; index < lrc_score_players::PlayerCount(); ++index) {
        auto* player = lrc_score_players::PlayerAt(index);
        if (!player || player->networkId != id) continue;
        session.gameOwner = 0;
        if (player->liveCar) player->liveCar->resetRequested = 1;
        const auto* format = localization.Lookup("mp_playerOut");
        if (!format || !*format) format = "%s (out)";
        auto* name = track_storage::Text(player->name);
        {
            ScoreLocalString changedName;
            const std::int32_t arguments[]{reinterpret_cast<std::int32_t>(name)};
            changedName.format(static_cast<std::int32_t>(std::strlen(name) + 1 + std::strlen(format)), format, arguments);
            lrc_score_host::assignString(&player->name, changedName.text());
        }
        for (std::int32_t participant = 0; participant < session.participants.count; ++participant) {
            if (session.participants.entries[participant].player != player) continue;
            ScoreLocalString message;
            const std::int32_t arguments[]{reinterpret_cast<std::int32_t>(track_storage::Text(session.participants.entries[participant].name))};
            message.format(0x80, localization.Lookup("playerDisconnected"), arguments);
            ShowGameMenuMessage(1, message.text()); break;
        }
        break;
    }
}
std::uint32_t* popPacketRing(NativeGameNetworkPacketRing& ring) {
    if ((ring.flags & 2u) || !ring.count) return nullptr;
    auto* packet = ring.packets[ring.readIndex];
    ++ring.readIndex; if (ring.readIndex >= ring.capacity) ring.readIndex = 0;
    foundation::AtomicFetchDecrement(ring.count); return packet;
}
}
GameNetworkGameThreadServices::GameNetworkGameThreadServices(std::uint8_t& tone, std::uint32_t& state,
    std::uint32_t& identifier,
    NativeGameRenderModule& incoming, NativeGameRenderModule& outgoing, NativeGameRenderModules& render) noexcept
    : chatTone(tone), raceState(state), gameId(identifier), incomingModule(incoming), outgoingModule(outgoing), modules(render) {}
GameNetworkGameThreadServices::~GameNetworkGameThreadServices() { Deactivate(); }
void GameNetworkGameThreadServices::Activate() {
    if (activeGameThread && activeGameThread != this) throw std::logic_error("Network game-thread owner already composed"); activeGameThread = this;
}
void GameNetworkGameThreadServices::Deactivate() noexcept { if (activeGameThread == this) activeGameThread = nullptr; }
GameNetworkGameThreadServices& GameNetworkGameThreadServices::Required() {
    if (!activeGameThread) throw std::logic_error("Network game-thread owner is not composed"); return *activeGameThread;
}
void ProcessGameNetworkMessages() { //00540eb0,697instructions
    auto& session = GameNetworkServices::Required().session;
    GameMessageLock lock(&session.messageLock);
    for (std::int32_t index = 0; index < session.messages.count; ++index) {
        auto* packet = session.messages.entries[index];
        if (packet == reinterpret_cast<std::uint32_t*>(1))
            GameDeferredActionServices::Required().Enqueue(CreateNetworkDisconnectDeferredAction());
        else if (packet == reinterpret_cast<std::uint32_t*>(2)) {
            session.gameOwner = 1;
            auto* mode = GameModeServices::Required().state.mode;
            if (mode->methods->current(mode) == 3) InvokeGameMenuFunction("onSetGameMaster");
        } else {
            if (SavedProfileNetworkActive()) switch (packet[2]) {
                case 0x813: processTrackChange(packet); break;
                case 0x814: processChat(packet); break;
                case 0x815: processRaceParameters(packet); break;
                case 0x819: processPlayerOut(packet); break;
            }
            //Lua/audio callbacks can grow the queue; the original reloads this
            //live entry after dispatch before freeing it.
            GameNetworkServices::Required().foundation.ReleaseAnyMemory(session.messages.entries[index]);
        }
    }
    auto& table = session.messages;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    table.entries = nullptr; table.count = table.capacity = 0;
}
void GameNetworkLeaveRace() { //005440e0,93instructions
    auto& state = GameNetworkGameThreadServices::Required(); state.raceState = 0;
    auto& owner = GameNetworkProcessorServices::Required();
    const auto syncFlags = owner.syncMessages.flags; owner.syncMessages.flags &= ~3u;
    while (auto* packet = popPacketRing(owner.syncMessages)) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
    const auto finishedFlags = owner.finishedMessages.flags;
    owner.finishedMessages.flags &= ~3u; owner.syncMessages.flags = syncFlags;
    while (auto* packet = popPacketRing(owner.finishedMessages)) GameNetworkServices::Required().foundation.ReleaseAnyMemory(packet);
    owner.finishedMessages.flags = finishedFlags;
    for (std::int32_t index = 0; index < owner.replicas.count; ++index)
        if (auto* replica = owner.replicas.entries[index].replica) DestroyGameNetworkPacketRing(*replica, 1);
    owner.replicas.count = 0;
    RemoveGameRenderModule(state.modules, &state.incomingModule);
    RemoveGameRenderModule(state.modules, &state.outgoingModule);
}
std::uint32_t GameNetworkRaceFinished() { //005440cc
    return GameNetworkGameThreadServices::Required().raceState == 4u ? 1u : 0u;
}
void FinishGameNetworkRace() { //0054074c
    auto& network = GameNetworkServices::Required();
    if (!network.client || !network.client->methods->active(network.client)) return;
    if (network.session.connectionStatus != 2) return;
    const std::uint32_t packet[]{12u, 0xffffff00u, 0x811u,
        static_cast<std::uint32_t>(network.session.localId),
        GameNetworkGameThreadServices::Required().gameId};
    auto* transport = network.session.transport;
    transport->methods->sendPacket(transport, packet);
    LoadGameMenu("resources/gui/scripts/shop/net.gui");
    // The original re-reads the client and connection status after each menu
    // and application callback. Those callbacks can disconnect the session.
    while (network.client && network.client->methods->active(network.client)) {
        if (network.session.connectionStatus == 4) break;
        GameApplicationStartupServices::Required().engine.WorkCycle();
    }
    network.session.connectionStatus = 0;
    ClearGameMenu();
}
}
