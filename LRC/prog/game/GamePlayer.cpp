#include "GamePlayer.h"
#include "GamePlayerCar.h"
#include "ScoreGameplayNative.h"
#include "ScoreNativeString.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/GameLuaDataBlock.h"
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc::game;
GamePlayerServices* activePlayerServices = nullptr;

void __fastcall destroyPlayerThunk(NativeScorePlayer* player, void*, std::uint32_t flags) {
    player->destroy(flags);
}
const NativeScorePlayerMethods playerMethods{
    reinterpret_cast<decltype(NativeScorePlayerMethods::destroy)>(&destroyPlayerThunk)
};

void releaseStringStorage(NativeScoreString& value) {
    if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
}
void initializeStringStorage(NativeScoreString& value) {
    value = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!value.allocator) value.allocator = lrc_score_host::requiredStringAllocator();
}
void initializeRanks(NativeScorePlayer& player) {
    player.progressRank = player.rankingField = player.pendingScoreRank = 1;
    player.channelRank[0] = player.channelRank[1] = player.channelRank[2] = 1;
    player.totalScoreRank = 1;
}
void storeIntegerAsFloat(float* destination, std::int32_t value) {
    __asm {
        fild value
        mov ecx, destination
        fstp dword ptr [ecx]
    }
}
float storedChannelSum(const float* channels) {
    float result;
    __asm {
        mov ecx, channels
        fld dword ptr [ecx]
        fadd dword ptr [ecx+4]
        fadd dword ptr [ecx+8]
        fstp result
    }
    return result;
}
lrc::foundation::Vector3 scoreLevels(NativeScorePlayer& player, ScoreLevelType type) {
    lrc::foundation::Vector3 result;
    float* entries = &result.x;
    for (std::int32_t channel = 0; channel < 3; ++channel)
        storeIntegerAsFloat(entries + channel, player.score->getLevel(channel, type));
    return result;
}
void releaseActor(NativeGamePlayerActor* actor) {
    if (actor) actor->methods->release(actor); // 00426a8c
}
}

namespace lrc::game {
const char* playerModeNames[11]{
    "normal", "deathmatch", "maxspeed", "maxtricks", "maxrating", "survival",
    "single_trick", "checkpoints", "drag", "drive_test", "free_ride"
};
const char* playerStatusNames[7]{
    "notFinished", "finished", "cancelled", "busted", "timeout", "carDestroyed", "driverDead"
};

const char* __fastcall PlayerModeName(std::int32_t index) {
    return index >= 0 && index < 11 ? playerModeNames[index] : "";
}
GamePlayerServices::~GamePlayerServices() { Deactivate(); }
void GamePlayerServices::Activate() {
    if (activePlayerServices && activePlayerServices != this)
        throw std::logic_error("Only one LRC player service context can be active");
    activePlayerServices = this;
}
void GamePlayerServices::Deactivate() noexcept {
    if (activePlayerServices == this) activePlayerServices = nullptr;
}
GamePlayerServices& GamePlayerServices::Required() {
    if (!activePlayerServices) throw std::logic_error("LRC player services have not been activated");
    return *activePlayerServices;
}
}

NativeScorePlayer* NativeScorePlayer::initialize(std::int32_t index) {
    // 004f4be0. Preserve words that the native constructor never writes.
    methods = &playerMethods;
    nitroEnergy = nitroIncreaseRate = 0.5f;
    nitroField44 = 1.0f;
    energyLimit = 10.0f;
    handleCapacity = handleCount = 0;
    handles = nullptr;
    handleAllocator = lrc_score_host::scoreAllocator;
    unsigned memberStage = 1;
    try {
        initializeStringStorage(name);
        memberStage = 2;
        money = 0;
        credit = 0;
        finished = loaderFlag7d = 0;
        configPath = {0, 0, nullptr, lrc_score_host::stringAllocator};
        memberStage = 3;
        lrc_score_host::assignString(&configPath, "");
        liveCar = nullptr;
        selectedCarIndex = -1;
        carCapacity = carCount = 0;
        cars = nullptr;
        carAllocator = lrc_score_host::scoreAllocator;
        memberStage = 4;
        raceResult = statistics = nullptr;
        actorBC = actorC0 = nullptr;
        registryIndex = index;
        currentPartIndex = 0;
        characterIndex = 0;
        setCharacter(index);

        auto* allocator = lrc_score_host::scoreAllocator;
        auto* holder = static_cast<ScoreHolder*>(allocator->methods->allocate(allocator, 0x58));
        score = holder ? holder->initialize() : nullptr;
        resetStatistics();
        resetRaceResult();
        profileBlockB4 = CreateProfileBlock(lrc_score_host::defaultAllocator);
        profileBlockB8 = CreateProfileBlock(lrc_score_host::defaultAllocator);
        initializeRanks(*this);
        finishTime = -1.0f;
        cancelledRace = 0;

        lrc::foundation::IniReader reader;
        GameIniFiles files(GameFoundationBridge::Required().Files());
        reader.LoadFile("resources/game/game_params.cfg", files);
        reader.SelectSection("lada");
        nitroEnergy = 0.0f;
        const double increase = ScoreIniReal(reader, "nitroTimeIncRate", 0.0f);
        __asm {
            fld increase
            mov ecx, this
            fstp dword ptr [ecx+40h]
        }
        nitroField44 = energyLimit = 0.0f;
        currentGameStage = 0;
        needGameStageUpdateActions = haveWonTheGame = 0;
        currentCamera = 0;
        networkId = -1;
        return this;
    } catch (...) {
        // The native EH map owns the three member buffers and handle Tab.
        // Heap pointers stored by the body are not additional RAII members.
        if (memberStage >= 4 && cars) carAllocator->methods->release(carAllocator, cars);
        if (memberStage >= 3) releaseStringStorage(configPath);
        if (memberStage >= 2) releaseStringStorage(name);
        if (handles) handleAllocator->methods->release(handleAllocator, handles);
        throw;
    }
}

void NativeScorePlayer::setCharacter(std::int32_t index) {
    characterIndex = index;
    ScoreLocalString key;
    const auto argument = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
    key.format(64, "/adrenalin/character%d/name", &argument);
    lrc_score_host::assignString(&name, GamePlayerServices::Required().localization.Lookup(key.text()));
}

void NativeScorePlayer::resetStatistics() {
    if (statistics) {
        DestroyProfileBlock(statistics);
        statistics = nullptr;
    }
    statistics = CreateProfileBlock(lrc_score_host::defaultAllocator);
    for (std::int32_t mode = 0; mode < 11; ++mode) {
        ScoreLocalString key;
        key.assign(PlayerModeName(mode));
        auto& root = ProfileObject(*statistics);
        auto* child = const_cast<lrc::foundation::DataBlock*>(root.FindNextBlock(root.FindName(key.text()), -1));
        if (!child) child = &root.GetOrAddBlock(key.text());
        child->SetReal("prev1", child->GetReal("prev1", 0.0f));
        child->SetReal("prev2", child->GetReal("prev2", 0.0f));
        child->SetReal("prev3", child->GetReal("prev3", 0.0f));
        child->SetReal("Average", child->GetReal("Average", 0.0f));
    }
}

void NativeScorePlayer::resetRaceResult() {
    if (raceResult) {
        DestroyProfileBlock(raceResult);
        raceResult = nullptr;
    }
    raceResult = CreateProfileBlock(lrc_score_host::defaultAllocator);
    auto& result = ProfileObject(*raceResult);
    result.SetInt("racePlace", 1);
    result.SetInt("ratingPlace", 1);
}

void NativeScorePlayer::releaseActors() {
    releaseActor(actorC0);
    actorC0 = nullptr;
    if (liveCar && liveCar->vehicle) {
        // The null argument branch of004a8d40 stores9d8 then calls004a8184,
        // which immediately returns for a null driver.
        liveCar->vehicle->driver = nullptr;
    }
    releaseActor(actorBC);
    actorBC = nullptr;
}

void NativeScorePlayer::destroy(std::uint32_t flags) {
    methods = &playerMethods;
    releaseCarResources();
    for (std::int32_t at = 0; at < carCount; ++at)
        if (cars[at]) DestroyGarageCar(cars[at], 1);
    if (cars) carAllocator->methods->release(carAllocator, cars);
    cars = nullptr;
    carCapacity = carCount = 0;
    if (statistics) { DestroyProfileBlock(statistics); statistics = nullptr; }
    if (raceResult) { DestroyProfileBlock(raceResult); raceResult = nullptr; }
    if (profileBlockB4) { DestroyProfileBlock(profileBlockB4); profileBlockB4 = nullptr; }
    if (profileBlockB8) { DestroyProfileBlock(profileBlockB8); profileBlockB8 = nullptr; }
    if (score) {
        auto* allocator = static_cast<NativeScoreAllocator*>(score->levels.allocator);
        if (score->levels.entries) allocator->methods->release(allocator, score->levels.entries);
        lrc_score_host::releaseAnyMemory(score);
    }
    if (cars) carAllocator->methods->release(carAllocator, cars);
    releaseStringStorage(configPath);
    releaseStringStorage(name);
    for (std::int32_t at = 0; at < handleCount; ++at)
        if (handles[at] != -1) GamePlayerServices::Required().names->Release(handles[at]);
    if (handles) handleAllocator->methods->release(handleAllocator, handles);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(this);
}

void NativeScorePlayer::releaseCarResources() {
    releaseActors();
    for (std::int32_t at = 0; at < carCount; ++at) ReleaseGarageCarResource(cars[at]);
}

void NativeScorePlayer::loadConfig(const char* path, lrc::foundation::IniReader& reader) {
    // 004f7674 does not copy the path. It reallocates this String even if its
    // capacity is already sufficient, and publishes a null result unchanged.
    auto length = static_cast<std::int32_t>(static_cast<std::uint32_t>(configPath.count) - 1u);
    if (length < 0) return;
    if (path) length = static_cast<std::int32_t>(std::strlen(path));
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(length) + 1u);
    auto* allocator = configPath.allocator;
    auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, configPath.characters, count));
    const auto capacity = allocator->methods->blockSize(allocator, storage);
    configPath.count = count;
    configPath.capacity = static_cast<std::int32_t>(capacity);
    configPath.characters = storage;
    reader.SelectSection("game");
    money = reader.GetInt("money", money);
    initializeRanks(*this);
}

bool NativeScorePlayer::isLocal() const noexcept { return this == lrc_score_players::localPlayer; }

void NativeScorePlayer::writeRaceResult(std::int32_t racePlace, std::int32_t ratingPlace) {
    auto* destination = raceResult; // native captures before any setter callback
    ClearProfileContents(*destination);
    auto& result = ProfileObject(*destination);
    result.SetInt("racePlace", racePlace);
    result.SetInt("ratingPlace", ratingPlace);
    result.SetBool("cancelledRace", cancelledRace);
    result.SetStr("status", playerStatusNames[raceStatus]);
    result.SetReal("totalScore", storedChannelSum(score->pending));
    lrc::foundation::Vector3 channels;
    for (std::int32_t channel = 0; channel < 3; ++channel)
        (&channels.x)[channel] = score->getPendingScore(channel);
    result.SetPoint3("raceScore", channels);
    result.SetPoint3("raceLevel", scoreLevels(*this, ScoreLevelType::Pending));
    result.SetPoint3("totalLevel", scoreLevels(*this, ScoreLevelType::Total));
}

void NativeScorePlayer::pushScoreDetails(lua_State* state) {
    lrc::foundation::DataBlock result;
    lrc::foundation::Vector3 channels;
    for (std::int32_t channel = 0; channel < 3; ++channel)
        (&channels.x)[channel] = score->getSavedScore(channel);
    result.SetPoint3("baseScore", channels);
    result.SetPoint3("baseLevel", scoreLevels(*this, ScoreLevelType::Base));
    result.SetPoint3("extraLevel", scoreLevels(*this, ScoreLevelType::Equipment));
    result.SetReal("totalScore", storedChannelSum(score->saved));
    result.SetInt("ratingPlace", totalScoreRank);
    PushDataBlockTable(state, result);
}

void NativeScorePlayer::pushRaceSummary(lua_State* state) {
    lrc::foundation::DataBlock result;
    result.SetPoint3("raceScore", ProfileObject(*raceResult).GetPoint3("raceScore", {}));
    result.SetReal("totalScore", ProfileObject(*raceResult).GetReal("totalScore", 0.0f));
    result.SetPoint3("raceLevel", ProfileObject(*raceResult).GetPoint3("raceLevel", {}));
    result.SetInt("racePlace", ProfileObject(*raceResult).GetInt("racePlace", 1));
    PushDataBlockTable(state, result);
}
