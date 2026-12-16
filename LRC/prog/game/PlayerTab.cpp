#include "PlayerTab.h"
#include "GamePlayer.h"
#include "GamePlayerCar.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include <cstring>

namespace {
void releaseText(NativeScoreString& text) {
    if (text.characters) text.allocator->methods->release(text.allocator, text.characters);
}
void initializePilot(lrc::game::NativePilotDefinition& value) {
    unsigned stage = 0;
    try {
        value.shop = {0, 0, nullptr, lrc_score_host::stringAllocator};
        stage = 1;
        lrc_score_host::assignString(&value.shop, "");
        value.car = {0, 0, nullptr, lrc_score_host::stringAllocator};
        stage = 2;
        lrc_score_host::assignString(&value.car, "");
        value.suffix = {0, 0, nullptr, lrc_score_host::stringAllocator};
        stage = 3;
        if (!value.suffix.allocator) value.suffix.allocator = lrc_score_host::requiredStringAllocator();
    } catch (...) {
        if (stage >= 3) releaseText(value.suffix);
        if (stage >= 2) releaseText(value.car);
        if (stage >= 1) releaseText(value.shop);
        throw;
    }
}
lrc::game::NativePilotDefinition& pilotAt(std::int32_t index) {
    auto& table = lrc::game::pilotDefinitions;
    const auto address = reinterpret_cast<std::uint32_t>(table.entries)
        + static_cast<std::uint32_t>(index) * 0x4cu;
    return *reinterpret_cast<lrc::game::NativePilotDefinition*>(address);
}
std::int32_t appendPilot() {
    auto& table = lrc::game::pilotDefinitions;
    auto index = table.count;
    const auto required = table.count + 1;
    if (required > table.capacity) {
        const auto desired = required > table.capacity + 8 ? required : table.capacity + 8;
        auto* allocator = table.allocator;
        auto* original = table.entries;
        const auto hasCapacity = allocator->methods->hasCapacity(allocator, original, desired * 0x4cu);
        const auto bytes = allocator->methods->blockSize(allocator, original);
        if (!hasCapacity) {
            index = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, 1, 0x4c, nullptr, 8);
        } else {
            // 004ddb35..365 publishes the Boolean low byte as data pointer.
            // Retain this observed native branch for the later family comparison.
            table.capacity = static_cast<std::int32_t>(bytes / 0x4cu);
            table.entries = reinterpret_cast<lrc::game::NativePilotDefinition*>(std::uintptr_t(1));
            index = table.count++;
        }
    } else {
        ++table.count;
    }
    if (index >= 0) initializePilot(pilotAt(index));
    return index;
}
std::uint32_t colorBits(lrc::foundation::Color32 value) {
    std::uint32_t result;
    std::memcpy(&result, &value, 4);
    return result;
}
lrc::foundation::Color32 colorValue(std::uint32_t value) {
    lrc::foundation::Color32 result;
    std::memcpy(&result, &value, 4);
    return result;
}
void writePreference(lrc::game::NativePilotDefinition* definition, std::int32_t channel, float value) {
    // Unknown names keep the native unchecked indexed write (including -1).
    __asm {
        mov edx, definition
        mov ecx, channel
        fld value
        fstp dword ptr [edx+ecx*4+3ch]
    }
}
void appendNullPlayer() {
    using namespace lrc_score_players;
    NativeScorePlayer* item = nullptr;
    if (allPlayers.count + 1 > allPlayers.capacity) {
        const auto requested = ((allPlayers.count + 8) / 8) * 8;
        auto* allocator = allPlayers.allocator;
        auto** storage = static_cast<NativeScorePlayer**>(allocator->methods->reallocate(
            allocator, allPlayers.entries, static_cast<std::uint32_t>(requested) * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, storage);
        if (!storage) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&allPlayers.entries), &allPlayers.capacity,
                &allPlayers.count, allPlayers.allocator, allPlayers.count, 1, 4, &item, 8);
            return;
        }
        allPlayers.capacity = static_cast<std::int32_t>(bytes >> 2);
        allPlayers.entries = storage;
    }
    allPlayers.entries[allPlayers.count++] = item;
}
void constructPlayerAt(std::int32_t index, const char* config) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* player = static_cast<NativeScorePlayer*>(allocator->methods->allocate(allocator, 0xd4));
    if (player) player->initialize(index);
    lrc_score_players::allPlayers.entries[index] = player;
    // Native captures this array address before the INI constructor.
    auto** entries = lrc_score_players::allPlayers.entries;
    lrc::foundation::IniReader reader;
    lrc::game::GameIniFiles files(lrc::game::GameFoundationBridge::Required().Files());
    reader.LoadFile(config, files);
    entries[index]->loadConfig(config, reader);
}
}

namespace lrc::game {
ScoreNativeTable<NativePilotDefinition> pilotDefinitions{};
std::uint32_t defaultPilotGuiColor = 0xffffffffu;
NativeScoreVector playerPlacement{}, playerPlacementAngles{}, garagePlacement{}, garagePlacementAngles{};
NativeScoreVector playerTracksPlacement{},playerAdsPlacement{},playerTracksAngles{},playerAdsAngles{};

namespace {
void readShopPlacement(foundation::IniReader& reader,const char* key,NativeScoreVector& output) {
    const auto position=reader.GetPoint3(key,{0,0,0});
    std::memcpy(&output,&position,12);
}
void readShopAngles(foundation::IniReader& reader,const char* key,NativeScoreVector& output) {
    const auto value=reader.GetPoint3(key,{0,0,0});
    std::memcpy(&output,&value,12); //native publishes the words before applying x87 radians
    const std::uint32_t radians=0x3c8efa35u; //008fbe04
    auto* destination=&output;
    __asm {
        mov edx,destination
        fld dword ptr [edx]
        fld dword ptr [edx+4]
        fld dword ptr [edx+8]
        fld dword ptr [radians]
        fmul st(3),st(0)
        fmul st(2),st(0)
        fxch st(3)
        fstp dword ptr [edx]
        fmulp st(2),st(0)
        fstp dword ptr [edx+4]
        fstp dword ptr [edx+8]
    }
}
}
void __fastcall ConfigurePlayerShopPlacements(foundation::IniReader& reader) { //004dd5e8
    reader.SelectSection("shop_pilot_pos");
    readShopPlacement(reader,"pos",playerPlacement);
    readShopAngles(reader,"ang",playerPlacementAngles);
    readShopPlacement(reader,"pos_tracks",playerTracksPlacement);
    readShopAngles(reader,"ang_tracks",playerTracksAngles);
    readShopPlacement(reader,"pos_ads",playerAdsPlacement);
    readShopAngles(reader,"ang_ads",playerAdsAngles);
    reader.SelectSection("shop_car_pos");
    readShopPlacement(reader,"pos",garagePlacement);
    readShopAngles(reader,"ang",garagePlacementAngles);
}

void LoadPilotDefinitions() {
    foundation::DataBlock root;
    LoadGameDataBlockFile(root, "resources/game/anim_pilots.blk");
    const auto* defaults = root.FindNextBlock(root.FindName("Defaults"), -1);
    defaultPilotGuiColor = 0xffffffffu;
    if (defaults) defaultPilotGuiColor = colorBits(defaults->GetColor("GUI_color", colorValue(defaultPilotGuiColor)));
    for (std::int32_t index = 0; index < pilotDefinitions.count; ++index) {
        auto& record = pilotAt(index);
        releaseText(record.suffix);
        releaseText(record.car);
        releaseText(record.shop);
    }
    pilotDefinitions.release();
    const auto pilotName = root.FindName("Pilot");
    const auto count = root.BlockCount();
    for (std::int32_t child = 0; child < count; ++child) {
        const auto& block = *root.GetBlock(child);
        if (root.FindName(block.BlockName()) != pilotName) continue;
        const auto index = appendPilot();
        lrc_score_host::assignString(&pilotAt(index).shop, block.GetStr("shop", ""));
        lrc_score_host::assignString(&pilotAt(index).car, block.GetStr("car", ""));
        lrc_score_host::assignString(&pilotAt(index).suffix, block.GetStr("suffix", ""));
        pilotAt(index).guiColor = colorBits(block.GetColor("GUI_color", colorValue(defaultPilotGuiColor)));
        if (const auto* xp = block.FindNextBlock(block.FindName("XP"), -1)) {
            pilotAt(index).experience[0] = xp->GetInt("sport", 0);
            pilotAt(index).experience[1] = xp->GetInt("aggressive", 0);
            pilotAt(index).experience[2] = xp->GetInt("extreme", 0);
        }
        pilotAt(index).stylePreference[0] = pilotAt(index).stylePreference[1] =
            pilotAt(index).stylePreference[2] = 0.3333333432674407958984375f;
        if (const auto* prefs = block.FindNextBlock(block.FindName("style_prefs"), -1)) {
            for (std::int32_t parameter = 0; parameter < prefs->ParamCount(); ++parameter) {
                const auto channel = ScoreHolder::channelFromName(prefs->ParamName(parameter));
                writePreference(&pilotAt(index), channel, prefs->GetReal(parameter));
            }
        }
    }
}

std::int32_t PilotDefinitionCount() noexcept { return pilotDefinitions.count; }
const char* __fastcall PilotSuffix(std::int32_t index) {
    const auto& text = pilotDefinitions.entries[index].suffix;
    return text.characters && text.count > 0 ? text.characters : "";
}
std::int32_t __fastcall PilotExperience(std::int32_t index, std::int32_t channel) {
    return pilotDefinitions.entries[index].experience[channel];
}
const char* __fastcall PilotResourceName(std::int32_t index, std::uint8_t shop) {
    const auto& record = pilotAt(index);
    const auto& name = shop ? record.shop : record.car;
    return name.characters && name.count > 0 ? name.characters : "";
}
std::uint32_t* __fastcall PilotGuiColor(std::uint32_t* output, std::int32_t index) {
    *output = index >= 0 && index < PilotDefinitionCount() ? pilotAt(index).guiColor : defaultPilotGuiColor;
    return output;
}
void __fastcall PlayerPlacement(NativeScoreVector* position, NativeScoreVector* angles) {
    std::memcpy(position, &playerPlacement, 12);
    std::memcpy(angles, &playerPlacementAngles, 12);
}
void __fastcall GaragePlacement(NativeScoreVector* position, NativeScoreVector* angles) {
    std::memcpy(position, &garagePlacement, 12);
    std::memcpy(angles, &garagePlacementAngles, 12);
}
}

namespace lrc_score_players {
std::int32_t selectedPlayerIndex = -1;
std::uint8_t playersPrepared = 0;

void BindPlayerTableAllocators(NativeScoreAllocator* players, NativeScoreAllocator* pilots) noexcept {
    allPlayers.allocator = activePlayers.allocator = players;
    lrc::game::pilotDefinitions.allocator = pilots;
}
std::int32_t PlayerCount() noexcept { return allPlayers.count; }
NativeScorePlayer* __fastcall PlayerAt(std::int32_t index) noexcept { return allPlayers.entries[index]; }
void __fastcall SelectPlayer(std::int32_t index) {
    selectedPlayerIndex = index;
    //The literal004dad46 copy stored the object's first word (its vtable)
    //as a player pointer. Network profile loading then wrote into .rdata.
    //Select the owned player and its slot in the existing active registry.
    localPlayer = allPlayers.entries[index];
    localActiveIndex = -1;
    for(auto activeIndex=activePlayers.count-1;activeIndex>=0;--activeIndex)
        if(activePlayers.entries[activeIndex]==localPlayer) {
            localActiveIndex=activeIndex;
            break;
        }
}
std::int32_t SelectedCharacter() noexcept { return localPlayer->characterIndex; }
void __fastcall ChangeSelectedCharacter(std::int32_t index) {
    if (!localPlayer) return;
    localPlayer->releaseActors();
    localPlayer->setCharacter(index);
    localPlayer->setActorsVisible(1);
    auto* holder = localPlayer->score;
    for (std::int32_t channel = 0; channel < 3; ++channel)
        holder->addBaseLevel(channel, lrc::game::pilotDefinitions.entries[index].experience[channel]);
}
void __fastcall BindLiveCar(NativeScorePlayer* player, NativeScoreModifierOwner* car) {
    if (!player || !car) return;
    player->setLiveCar(car);
    car->player = player;
}
bool __fastcall CreatePlayer(std::int32_t index, const char* config) {
    if (index < 0) return false;
    while (allPlayers.count <= index) appendNullPlayer();
    if (allPlayers.entries[index]) return false;
    constructPlayerAt(index, config);
    rebuildActivePlayers();
    return true;
}
bool __fastcall RemovePlayer(std::int32_t index) {
    if (index < 0 || index >= allPlayers.count || !allPlayers.entries[index]) return false;
    allPlayers.entries[index]->releaseCarResources();
    if (auto* player = allPlayers.entries[index]) player->methods->destroy(player, 1);
    allPlayers.entries[index] = nullptr;
    rebuildActivePlayers();
    return true;
}
void ClearPlayers() {
    activePlayers.count = 0;
    for (std::int32_t index = 0; index < allPlayers.count; ++index)
        if (auto* player = allPlayers.entries[index]) player->methods->destroy(player, 1);
    if (allPlayers.entries) allPlayers.allocator->methods->release(allPlayers.allocator, allPlayers.entries);
    allPlayers.entries = nullptr;
    allPlayers.capacity = allPlayers.count = 0;
    localPlayer = nullptr;
    selectedPlayerIndex = localActiveIndex = -1;
    playersPrepared = 0;
}
void PreparePlayers() {
    if (playersPrepared) return;
    lrc::game::ReloadGarageModels();
    ClearPlayers();
    while (allPlayers.count < 1) appendNullPlayer();
    if (!allPlayers.entries[0]) {
        constructPlayerAt(0, "resources/game/local_player.cfg");
        rebuildActivePlayers();
    }
    localPlayer = allPlayers.entries[0];
    selectedPlayerIndex = 0;
    localActiveIndex = -1;
    rebuildActivePlayers();
    playersPrepared = 1;
}
bool __fastcall SavePlayerTableProfile(lrc::foundation::DataBlock* block) {
    if (!playersPrepared || !block) return false;
    if (localPlayer) localPlayer->saveProfile(block, 0);
    return true;
}
bool __fastcall LoadPlayerTableProfile(const lrc::foundation::DataBlock* block) {
    if (!block) return false;
    ClearPlayers();
    if (!block->FindNextBlock(block->FindName("GamePlayer"), -1)) {
        PreparePlayers();
        return true;
    }
    while (allPlayers.count < 1) appendNullPlayer();
    if (!allPlayers.entries[0]) {
        constructPlayerAt(0, "resources/game/local_player.cfg");
        rebuildActivePlayers();
    }
    localPlayer = allPlayers.entries[0];
    selectedPlayerIndex = 0;
    localActiveIndex = -1;
    localPlayer->loadProfile(block, 0);
    rebuildActivePlayers();
    playersPrepared = 1;
    return true;
}
}
