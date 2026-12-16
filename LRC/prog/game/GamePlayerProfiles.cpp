#include "GamePlayer.h"
#include "GamePlayerCar.h"
#include "GamePlayerActors.h"
#include "ScoreGameplayNative.h"
#include "ScoreGameplayContext.h"
#include "integration/GameFoundationBridge.h"
#include <cstring>

namespace {
using namespace lrc::game;
namespace f = lrc::foundation;

struct LocalDeviceHandle {
    std::int32_t value;
    explicit LocalDeviceHandle(const char* text)
        : value(GamePlayerServices::Required().names->Acquire(text)) {}
    ~LocalDeviceHandle() {
        if (value != -1) GamePlayerServices::Required().names->Release(value);
    }
};

std::int32_t* deviceSlot(NativeScorePlayer& player, std::int32_t index) {
    const auto address = reinterpret_cast<std::uintptr_t>(player.handles) +
        static_cast<std::uint32_t>(index) * 4u;
    return reinterpret_cast<std::int32_t*>(address);
}

// Both004f7088 and the device tail of004f6250 use this inlined Tab growth.
// In particular, slot+1c is queried with the OLD buffer; its Boolean byte is
// published as the new pointer on the true branch. Preserve that instruction
// sequence for the eventual original-family comparison.
void appendDeviceReference(NativeScorePlayer& player, const std::int32_t* value) {
    auto index = player.handleCount;
    const auto required = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(index) + 1u);
    if (player.handleCapacity < required) {
        auto requested = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(player.handleCapacity) + 8u);
        if (required > requested) requested = required;
        auto* allocator = player.handleAllocator;
        auto* oldStorage = player.handles;
        const auto capacityResult = allocator->methods->hasCapacity(
            allocator, oldStorage, static_cast<std::uint32_t>(requested) * 4u);
        const auto bytes = allocator->methods->blockSize(allocator, oldStorage);
        if (capacityResult) {
            index = player.handleCount;
            player.handleCapacity = bytes >> 2;
            player.handles = reinterpret_cast<std::int32_t*>(std::uintptr_t{1});
            player.handleCount = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(player.handleCount) + 1u);
        } else {
            index = lrc_score_host::insertArray(reinterpret_cast<void**>(&player.handles),
                &player.handleCapacity, &player.handleCount, player.handleAllocator,
                player.handleCount, 1, 4, value, 8);
            if (index < 0) return;
        }
    } else {
        player.handleCount = required;
    }
    // Native construction checks the computed slot address, not handles.
    if (auto* destination = deviceSlot(player, index)) {
        *destination = *value;
        GamePlayerServices::Required().names->AddRef(*value);
    }
}

void appendProfileCar(NativeScorePlayer& player, NativeScoreCar* car) {
    const auto at = player.carCount;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    if (player.carCapacity < required) {
        const auto countPlusEight = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 8u);
        const auto requested = (countPlusEight / 8) * 8;
        auto* allocator = player.carAllocator;
        auto* replacement = static_cast<NativeScoreCar**>(allocator->methods->reallocate(
            allocator, player.cars, static_cast<std::uint32_t>(requested) * 4u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&player.cars),
                &player.carCapacity, &player.carCount, player.carAllocator,
                player.carCount, 1, 4, &car, 8);
            return;
        }
        player.carCapacity = bytes >> 2;
        player.cars = replacement;
    }
    // The original reloads count after reallocation and its size callback.
    player.cars[player.carCount] = car;
    player.carCount = static_cast<std::int32_t>(static_cast<std::uint32_t>(player.carCount) + 1u);
}

void replaceNamedProfileCopy(f::DataBlock& destination, NativeScoreProfileBlock* source, const char* name) {
    if (!source) return;
    destination.RemoveBlocks(name);
    AddGameDataBlockCopy(destination, ProfileObject(*source), name);
}

// The native inlined eight-byte device key captures009b6a34 without invoking
// the allocator initialization getter. Keep its initial one-byte allocation
// and failure branch before the formatter call.
struct DeviceKey {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit DeviceKey(std::int32_t index) {
        auto* allocator = value.allocator;
        auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
        const auto bytes = allocator->methods->blockSize(allocator, storage);
        if (storage) {
            value.capacity = bytes;
            value.count = 1;
            value.characters = storage;
            *storage = 0;
            try {
                lrc_score_host::formatString(&value, 8, "_%d", &index);
            } catch (...) {
                if (value.characters) allocator->methods->release(allocator, value.characters);
                throw;
            }
        }
    }
    ~DeviceKey() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
};
}

NativeScoreCar* NativeScorePlayer::findGarageCar(const NativeScoreEquipment* model) const {
    if (!model) return nullptr;
    const auto count = carCount;
    if (count <= 0) return nullptr;
    auto** entries = cars;
    for (std::int32_t index = 0; index < count; ++index)
        if (entries[index]->equipment == model) return entries[index];
    return nullptr;
}

bool NativeScorePlayer::hasGarageModel(const NativeScoreEquipment* model) const {
    return findGarageCar(model) != nullptr;
}

bool NativeScorePlayer::hasDevice(const std::int32_t* handle) const {
    if (liveCar && liveCar->allDevicesAvailable) return true;
    for (std::int32_t index = 0; index < handleCount; ++index) {
        const auto* stored = GamePlayerServices::Required().names->Name(handles[index]);
        const auto* requested = GamePlayerServices::Required().names->Name(*handle);
        if (stored == requested) return true;
    }
    return false;
}

void NativeScorePlayer::addDevice(const char* name) {
    LocalDeviceHandle handle(name);
    if (!hasDevice(&handle.value)) appendDeviceReference(*this, &handle.value);
}

bool NativeScorePlayer::saveProfile(f::DataBlock* root, std::uint32_t) {
    if (!root) return false;
    auto& destination = root->GetOrAddBlock("GamePlayer");
    ClearProfileContents(*ProfileHandle(destination));
    destination.SetInt("money", money);
    destination.SetStr("cfgFilename", configPath.characters && configPath.count > 0 ? configPath.characters : "");
    destination.SetInt("isOut", finished != 0);
    destination.SetInt("credit", credit);
    destination.SetInt("currentPartIndex", currentPartIndex);
    destination.SetInt("currentAnimPilotID", characterIndex);
    destination.SetInt("currentGameStage", currentGameStage);
    destination.SetBool("needGameStageUpdateActions", needGameStageUpdateActions);
    destination.SetBool("haveWonTheGame", haveWonTheGame);
    destination.SetInt("currentCamera", currentCamera);
    destination.SetInt("currentCar", selectedCarIndex);
    for (std::int32_t index = 0; index < carCount; ++index) {
        auto& child = destination.AddBlock("Car");
        if (!SaveCarConfiguration(cars[index], &child)) return false;
    }
    score->saveProfile(ProfileHandle(destination));
    if (lrc_score_players::getLocalPlayer() == this)
        replaceNamedProfileCopy(destination, statistics, "scoreHistory");
    replaceNamedProfileCopy(destination, raceResult, "lastRaceResult");
    replaceNamedProfileCopy(destination, profileBlockB4, "prevRaceVinyls");
    replaceNamedProfileCopy(destination, profileBlockB8, "carPaintHistory");
    return true;
}

bool NativeScorePlayer::loadProfile(const f::DataBlock* root, std::uint32_t) {
    if (!root) return false;
    const auto* source = root->FindNextBlock(root->FindName("GamePlayer"), -1);
    if (!source) return false;
    money = source->GetInt("money", money);
    const auto* previousPath = configPath.characters && configPath.count > 0 ? configPath.characters : "";
    lrc_score_host::assignString(&configPath, source->GetStr("cfgFilename", previousPath));
    finished = source->GetInt("isOut", 0) != 0;
    credit = source->GetInt("credit", credit);
    currentPartIndex = source->GetInt("currentPartIndex", currentPartIndex);
    haveWonTheGame = source->GetBool("haveWonTheGame", haveWonTheGame);
    setCharacter(source->GetInt("currentAnimPilotID", characterIndex));
    currentGameStage = source->GetInt("currentGameStage", currentGameStage);
    needGameStageUpdateActions = source->GetBool("needGameStageUpdateActions", needGameStageUpdateActions);
    currentCamera = source->GetInt("currentCamera", 0);

    //004f6250 destroys the configuration objects directly. The separate
    //004f6e28 resource release is not inserted ahead of this native sequence.
    for (std::int32_t index = 0; index < carCount; ++index)
        if (cars[index]) DestroyGarageCar(cars[index], 1);
    if (cars) carAllocator->methods->release(carAllocator, cars);
    cars = nullptr;
    carCapacity = carCount = 0;
    const auto carName = source->FindName("Car");
    for (std::int32_t index = 0; index < source->BlockCount(); ++index) {
        const auto* child = source->GetBlock(index);
        if (child->FindName(child->BlockName()) != carName) continue;
        auto* model = ModelIndex(child->GetStr("model", ""));
        auto* allocator = lrc_score_host::scoreAllocator;
        auto* storage = static_cast<NativeScoreCar*>(allocator->methods->allocate(allocator, 0x224));
        auto* car = storage ? InitializeGarageCar(storage, model) : nullptr;
        if (!LoadCarConfiguration(car, child, true)) {
            if (car) DestroyGarageCar(car, 1);
            return false;
        }
        appendProfileCar(*this, car);
    }
    selectedCarIndex = -1;
    const auto selection = source->GetInt("currentCar", 0);
    if (selection >= 0 && selection < carCount) {
        // Re-read after the DataBlock call, as the native inline selection does.
        if (selectedCarIndex >= 0 && selectedCarIndex < carCount)
            SetGarageCarEnabled(cars[selectedCarIndex], false, true);
        selectedCarIndex = selection;
        score->importEquipmentLevels(this);
    }
    score->loadProfile(ProfileHandle(*source));

    if (statistics) { DestroyProfileBlock(statistics); statistics = nullptr; }
    const auto* history = source->FindNextBlock(source->FindName("scoreHistory"), -1);
    if (history) statistics = CloneProfileBlock(*history, lrc_score_host::defaultAllocator);
    else resetStatistics();
    if (raceResult) { DestroyProfileBlock(raceResult); raceResult = nullptr; }
    const auto* result = source->FindNextBlock(source->FindName("lastRaceResult"), -1);
    if (result) raceResult = CloneProfileBlock(*result, lrc_score_host::defaultAllocator);
    else resetRaceResult();
    if (profileBlockB4) { DestroyProfileBlock(profileBlockB4); profileBlockB4 = nullptr; }
    const auto* previousVinyls = source->FindNextBlock(source->FindName("prevRaceVinyls"), -1);
    profileBlockB4 = previousVinyls ? CloneProfileBlock(*previousVinyls, lrc_score_host::defaultAllocator)
                                  : CreateProfileBlock(lrc_score_host::defaultAllocator);
    if (profileBlockB8) { DestroyProfileBlock(profileBlockB8); profileBlockB8 = nullptr; }
    const auto* paintHistory = source->FindNextBlock(source->FindName("carPaintHistory"), -1);
    profileBlockB8 = paintHistory ? CloneProfileBlock(*paintHistory, lrc_score_host::defaultAllocator)
                                : CreateProfileBlock(lrc_score_host::defaultAllocator);

    for (std::int32_t index = 0; index < handleCount; ++index)
        if (handles[index] != -1) GamePlayerServices::Required().names->Release(handles[index]);
    handleCount = 0;
    const auto* devices = source->FindNextBlock(source->FindName("adrenalinDevices"), -1);
    if (devices) {
        for (std::int32_t index = 0; index < devices->GetInt("num", 0); ++index) {
            const char* name;
            {
                DeviceKey key(index);
                name = devices->GetStr(key.text(), nullptr);
            } // The key's buffer is released BEFORE GlobalNameMap::Acquire.
            LocalDeviceHandle handle(name);
            appendDeviceReference(*this, &handle.value);
        }
    }
    return true;
}

void NativeScorePlayer::beginRace() {
    finishTime = -1.0f;
    cancelledRace = 0;
    raceStatus = 0;
    penaltyCharge = 0.0f; //same native player field +30
    score->importEquipmentLevels(this);
    score->beginSession();
    auto* owner = liveCar;
    auto* vehicle = owner ? owner->vehicle : nullptr;
    if (!vehicle) return;
    std::memcpy(&vehicle->energy, &vehicle->initialEnergy, 4);
    if (lrc_score_players::getLocalPlayer() != this) {
        vehicle->automaticGearbox = 1;
        return;
    }
    const auto* race = ScoreGameplayContext::Required().races.getCurrentRace();
    if (race && race->manualGearbox) vehicle->automaticGearbox = 0;
    else vehicle->automaticGearbox = NativeUserOptions()->autoGBox;
}
