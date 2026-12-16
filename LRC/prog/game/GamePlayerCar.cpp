#include "GamePlayerCar.h"
#include "ScoreGameplayNative.h"
#include "ScoreNativeString.h"
#include "ScoreReplayServices.h"
#include "GameGarageVisualServices.h"
#include "GameVehicleFactory.h"
#include "car/VehicleScoreDamage.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameDataBlockFiles.h"
#include "integration/GameState.h"
#include "recovery/game_resources.h"
#include "recovery/foundation_datablock_text.h"
#include "integration/LrcLog.h"
#include <cstdio>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {

GamePlayerCarServices* activeGarage = nullptr;
constexpr char garageSource[] = "../..\\LRC/prog/game\\GamePlayerCar.cpp";

std::int32_t increment(std::int32_t value) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 1u);
}

template<class T> void releaseArrayOnly(ScoreNativeTable<T>& table) {
    // 004f7ba8 and the native member destructors leave the stored words intact.
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}

void initializeString(NativeScoreString& value) {
    value = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (!value.allocator) value.allocator = lrc_score_host::requiredStringAllocator();
}
void releaseString(NativeScoreString& value) {
    if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
}
const char* stringText(const NativeScoreString& value) noexcept {
    return value.characters && value.count > 0 ? value.characters : "";
}

struct GarageFormattedString {
    NativeScoreString value;
    GarageFormattedString(std::int32_t maximum, const char* format,
                          const std::int32_t* arguments)
        : value{0, 0, nullptr, lrc_score_host::stringAllocator} {
        // These local String constructors use the already bound global34;
        // unlike the persistent model strings, they do not call its getter.
        auto* allocator = value.allocator;
        auto* replacement = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (replacement) {
            value.capacity = static_cast<std::int32_t>(bytes);
            value.count = 1;
            value.characters = replacement;
            *replacement = '\0';
            lrc_score_host::formatString(&value, maximum, format, arguments);
        }
    }
    ~GarageFormattedString() { releaseString(value); }
    const char* text() const noexcept { return stringText(value); }
    GarageFormattedString(const GarageFormattedString&) = delete;
    GarageFormattedString& operator=(const GarageFormattedString&) = delete;
};

__declspec(naked) float __cdecl garageVelocity(float) {
    // 004cd502: the float32 literal is divided in ST0, before the field store.
    __asm {
        fld dword ptr [esp + 4]
        push 040666666h
        fdiv dword ptr [esp]
        add esp, 4
        ret
    }
}
__declspec(naked) std::int32_t __cdecl garageTruncate(float) {
    // 004fa70d..722: preserve CW, set RC=truncate, FISTP, restore CW. This also
    // preserves the native integer-indefinite result for NaN/overflow.
    __asm {
        sub esp, 12
        fnstcw word ptr [esp]
        movzx eax, word ptr [esp]
        or eax, 0c00h
        mov word ptr [esp + 2], ax
        fld dword ptr [esp + 16]
        fldcw word ptr [esp + 2]
        fistp dword ptr [esp + 4]
        fldcw word ptr [esp]
        mov eax, dword ptr [esp + 4]
        add esp, 12
        ret
    }
}

void loadDynamicData(NativeGarageDynamicData& data, const foundation::DataBlock& block) {
    data.velocity = garageVelocity(block.GetReal("vel", 0.0f));
    data.acceleration = block.GetReal("acc", 0.0f);
    data.control = block.GetReal("ctrl", 0.0f);
    data.mass = block.GetReal("mass", 0.0f);
}
void loadGearBox(NativeScoreCar& car, const foundation::DataBlock& block) {
    car.haveCustomGearBox = block.GetBool("haveCustomGearBox", 0);
    if (!car.haveCustomGearBox) return;
    car.gearCount = garageTruncate(block.GetReal("numGears", 0.0f));
    for (std::int32_t index = 0; index < car.gearCount; index = increment(index)) {
        const auto argument = increment(index);
        auto* gear = reinterpret_cast<NativeGarageGear*>(reinterpret_cast<std::uint8_t*>(&car)
            + 0x0c + static_cast<std::uint32_t>(index) * 12u);
        { GarageFormattedString key(16, "minRpm%d", &argument); gear->minimumRpm = block.GetReal(key.text(), 0.0f); }
        { GarageFormattedString key(16, "maxRpm%d", &argument); gear->maximumRpm = block.GetReal(key.text(), 0.0f); }
        { GarageFormattedString key(16, "k%d", &argument); gear->ratio = block.GetReal(key.text(), 0.0f); }
    }
}

__declspec(naked) float __cdecl garageVelocityForSave(float) {
    __asm {
        fld dword ptr [esp + 4]
        push 040666666h
        fmul dword ptr [esp]
        add esp, 4
        ret
    }
}
__declspec(naked) float __cdecl garageIntegerForSave(std::int32_t) {
    __asm {
        fild dword ptr [esp + 4]
        sub esp, 4
        fstp dword ptr [esp]
        fld dword ptr [esp]
        add esp, 4
        ret
    }
}
void saveGearBox(const NativeScoreCar& car, foundation::DataBlock& block) {
    block.SetBool("haveCustomGearBox", car.haveCustomGearBox);
    if (!car.haveCustomGearBox) return;
    block.SetReal("numGears", garageIntegerForSave(car.gearCount));
    for (std::int32_t index = 0; index < car.gearCount; index = increment(index)) {
        const auto argument = increment(index);
        auto* gear = reinterpret_cast<const NativeGarageGear*>(reinterpret_cast<const std::uint8_t*>(&car)
            + 0x0c + static_cast<std::uint32_t>(index) * 12u);
        { GarageFormattedString key(16, "minRpm%d", &argument); block.SetReal(key.text(), gear->minimumRpm); }
        { GarageFormattedString key(16, "maxRpm%d", &argument); block.SetReal(key.text(), gear->maximumRpm); }
        { GarageFormattedString key(16, "k%d", &argument); block.SetReal(key.text(), gear->ratio); }
    }
}
void saveUpgrades(const NativeGarageUpgrades& table, foundation::DataBlock& block) {
    ClearProfileContents(*ProfileHandle(block));
    for (std::int32_t index = 0; index < table.count; ++index) {
        const auto& record = table.entries[index];
        auto& part = block.AddBlock("part");
        part.SetInt("tuner", record.resourceIndex);
        part.SetInt("part", record.upgradeIndex);
        part.SetInt("cur", record.level); // save+08; apply uses ownedLevel+0c
        for (std::int32_t owned = 0; owned < record.owned.count; ++owned)
            part.AddInt("owned", record.owned.entries[owned]);
    }
}
void saveVinyls(const NativeGarageVinylHolder& holder, foundation::DataBlock& block) {
    for (std::int32_t part = 0; part < 5; ++part) {
        foundation::DataBlock* destination;
        { GarageFormattedString key(16, "part%d", &part); destination = &block.GetOrAddBlock(key.text()); }
        const auto& table = holder.parts[part];
        for (std::int32_t slot = 0; slot < table.count; ++slot) {
            foundation::DataBlock* child;
            { GarageFormattedString key(16, "slot%d", &slot); child = &destination->GetOrAddBlock(key.text()); }
            const auto& vinyl = *table.entries[slot];
            child->SetStr("name", stringText(vinyl.name));
            foundation::Color32 color;
            std::memcpy(&color, &vinyl.color, 4);
            child->SetColor("color", color);
        }
    }
}

std::int32_t appendUpgrade(NativeGarageUpgrades& table) {
    // The host allocator's +1c slot returns bool, never a relocated buffer.
    // Keep its pointer owner intact and reject failed growth before indexing.
    const auto index = table.appendUninitialized(1);
    if (index < 0) throw std::bad_alloc();
    table.entries[index].owned.initialize(lrc_score_host::scoreAllocator);
    return index;
}
void initializeUpgrades(NativeGarageUpgrades& table, NativeScoreEquipment* model) {
    table.initialize(lrc_score_host::scoreAllocator);
    for (std::int32_t resourceIndex = 0; resourceIndex < 3; ++resourceIndex) {
        // Native 00502f79 dereferences the model even when it is null.
        auto* resource = model->tunerResources[resourceIndex];
        if (!resource) continue;
        for (std::int32_t upgradeIndex = 0;
             upgradeIndex < resource->methods->upgradeCount(resource); ++upgradeIndex) {
            const auto index = appendUpgrade(table);
            auto& record = table.entries[index];
            record.resourceIndex = resourceIndex;
            record.upgradeIndex = upgradeIndex;
            if (record.owned.append(0) < 0) throw std::bad_alloc();
            record.level = record.ownedLevel = 0;
        }
    }
}
void deleteUpgrades(NativeGarageUpgrades* table, std::uint32_t flags) {
    for (std::int32_t index = 0; index < table->count; ++index)
        releaseArrayOnly(table->entries[index].owned);
    releaseArrayOnly(*table);
    if (flags & 1) lrc_score_host::releaseAnyMemory(table);
}
void loadUpgrades(NativeGarageUpgrades& table, const foundation::DataBlock* block) {
    for (std::int32_t index = 0; index < table.count; ++index)
        releaseArrayOnly(table.entries[index].owned);
    table.release();
    if (!block) return;
    for (std::int32_t index = 0; index < block->BlockCount(); ++index) {
        const auto& part = *block->GetBlock(index);
        if (!part.BlockName() || std::strcmp(part.BlockName(), "part")) continue;
        const auto added = appendUpgrade(table);
        auto& record = table.entries[added];
        record.resourceIndex = part.GetInt("tuner", -1);
        record.upgradeIndex = part.GetInt("part", -1);
        record.level = record.ownedLevel = part.GetInt("cur", -1);
        for (std::int32_t parameter = 0; parameter < part.ParamCount(); ++parameter) {
            const auto* name = part.ParamName(parameter);
            if (name && !std::strcmp(name, "owned")) record.owned.append(part.GetInt(parameter));
        }
    }
}

void deleteVinyl(NativeGarageVinyl* vinyl, std::uint32_t flags) {
    releaseString(vinyl->name);
    if (flags & 1) lrc_score_host::releaseAnyMemory(vinyl);
}
void clearVinyls(NativeGarageVinylHolder& holder) {
    for (std::int32_t part = 0; part < 5; ++part) {
        auto& table = holder.parts[part];
        for (std::int32_t slot = 0; slot < table.count; ++slot)
            if (table.entries[slot]) deleteVinyl(table.entries[slot], 1);
        table.release();
    }
}
void loadVinylPart(ScoreNativeTable<NativeGarageVinyl*>& table, const foundation::DataBlock& block) {
    for (std::int32_t index = 0; index < block.BlockCount(); ++index) {
        const foundation::DataBlock* slot;
        { GarageFormattedString key(16, "slot%d", &index); slot = block.GetBlockByName(key.text()); }
        auto* allocator = lrc_score_host::temporaryAllocator;
        auto* vinyl = static_cast<NativeGarageVinyl*>(allocator->methods->allocate(allocator, 0x14));
        if (vinyl) {
            try { initializeString(vinyl->name); vinyl->color = 0; }
            catch (...) { lrc_score_host::releaseAnyMemory(vinyl); throw; }
        }
        table.append(vinyl); // insertion precedes the configuration reads
        if (slot) {
            lrc_score_host::assignString(&vinyl->name, slot->GetStr("name", ""));
            const auto color = slot->GetColor("color", {});
            std::memcpy(&vinyl->color, &color, 4);
        }
    }
}
void loadVinyls(NativeGarageVinylHolder& holder, const foundation::DataBlock* block) {
    clearVinyls(holder);
    if (!block) return;
    for (std::int32_t part = 0; part < 5; ++part) {
        const foundation::DataBlock* child;
        { GarageFormattedString key(16, "part%d", &part); child = block->GetBlockByName(key.text()); }
        if (child) loadVinylPart(holder.parts[part], *child);
    }
}

// Paint/instantiation are the remaining real owner graph below; constructors
// use the same native function with apply=false, which only stores the keys.
void applyGaragePaint(NativeScoreCar& car, std::int32_t part, std::int32_t group, std::int32_t color) {
    GameGarageVisualServices::Required().ApplyPaint(car, part, group, color);
}
void applyGarageUpgrades(NativeGarageUpgrades& table, NativeScoreVehicle* vehicle) {
    // 00503600 loads all three owner pointers before checking Tab.count.
    auto* properties = reinterpret_cast<NativeVehicleDamageProperties*>(vehicle);
    NativeVehicleDamageParameterSource* sources[3] = {
        properties->setup->resource->source,
        properties->parameterSource,
        properties->additionalResource->source,
    };
    for (std::int32_t index = 0; index < table.count; ++index) {
        const auto& upgrade = table.entries[index];
        auto* source = sources[upgrade.resourceIndex];
        source->methods->selectUpgrade(source, upgrade.upgradeIndex, upgrade.ownedLevel, 0);
    }
    car::ApplyVehicleDamageProperties(vehicle);
}
void applyGarageVinyls(NativeGarageVinylHolder& holder) {
    GameGarageVisualServices::Required().ApplyVinyls(holder);
}
NativeScoreVehicle* instantiateGarageModel(NativeScoreEquipment& model, std::int32_t placement, bool enabled) {
    return GameVehicleFactory::Required().InstantiateModel(model, placement, enabled);
}
void clearGarageMaterialOverrides(NativeScoreVehicle* vehicle) {
    ClearGarageMaterialOverrides(vehicle);
}

void setGarageColor(NativeScoreCar& car, std::int32_t part,
                    std::int32_t group, std::int32_t color, bool apply) {
    const auto argument = increment(part);
    { GarageFormattedString key(16, "group_%d", &argument); ProfileObject(*car.colors).SetInt(key.text(), group); }
    { GarageFormattedString key(16, "color_%d", &argument); ProfileObject(*car.colors).SetInt(key.text(), color); }
    if (apply) applyGaragePaint(car, part, group, color);
}
void getGarageColor(NativeScoreCar& car, std::int32_t part,
                    std::int32_t& group, std::int32_t& color) {
    const auto argument = increment(part);
    { GarageFormattedString key(16, "group_%d", &argument); group = ProfileObject(*car.colors).GetInt(key.text(), 0); }
    { GarageFormattedString key(16, "color_%d", &argument); color = ProfileObject(*car.colors).GetInt(key.text(), 0); }
}
void setModelEnabled(NativeScoreEquipment& model, bool enabled, bool instantiate) {
    if (enabled && instantiate && !model.resource.vehicle)
        model.resource.vehicle = instantiateGarageModel(model, -1, true);
    if (model.resource.vehicle) {
        auto& controller = model.resource.vehicle->controller;
        controller.methods->setEnabled(&controller, static_cast<std::uint8_t>(enabled));
    }
}

void __fastcall destroyRegistryThunk(NativeGarageModelRegistry* registry, void*, std::uint32_t flags) {
    GamePlayerCarServices::Required().DestroyRegistry(*registry, flags);
}
void __fastcall destroyRegistryBaseThunk(NativeGarageModelRegistry* registry, void*, std::uint32_t flags) {
    // Singleton base destructor004f7b80: it does not destroy the derived Tabs.
    GamePlayerCarServices::Required().DestroyRegistryBase(*registry, flags);
}
const NativeGarageModelRegistryMethods registryMethods{
    reinterpret_cast<decltype(NativeGarageModelRegistryMethods::destroy)>(&destroyRegistryThunk)};
const NativeGarageModelRegistryMethods registryBaseMethods{
    reinterpret_cast<decltype(NativeGarageModelRegistryMethods::destroy)>(&destroyRegistryBaseThunk)};

std::uint32_t branchIndex(std::uint32_t x, std::uint32_t y, std::uint32_t z,
                          std::uint32_t bit) noexcept {
    return ((x & bit) != 0) + 2u * ((y & bit) != 0) + 4u * ((z & bit) != 0);
}
ScoreNativeTable<NativeScoreVehicle*>* spatialLeaf(NativeGarageSpatialBranch* branch,
    std::uint32_t x, std::uint32_t y, std::uint32_t z, std::int32_t bit) {
    // 0047418c begins by SAR bit,1; its caller deliberately passes the root.
    while (true) {
        bit >>= 1;
        if (bit == 1) return static_cast<ScoreNativeTable<NativeScoreVehicle*>*>(
            branch->children[branchIndex(x, y, z, 1)]);
        branch = static_cast<NativeGarageSpatialBranch*>(branch->children[
            branchIndex(x, y, z, static_cast<std::uint32_t>(bit))]);
        if (!branch) return nullptr;
    }
}

struct GarageFileLease {
    foundation::FileSystemRegistry& files;
    foundation::FileHandle* handle;
    ~GarageFileLease() { if (handle) files.Close(handle); }
};

} // namespace

GamePlayerCarServices::GamePlayerCarServices(NativeGarageState state, GameFoundationBridge& foundation,
    ScoreReplayServices& descriptionLoader, resources::GameResources& resources) noexcept
    : state_(state), foundation_(foundation), descriptionLoader_(descriptionLoader), resources_(resources) {}
GamePlayerCarServices::~GamePlayerCarServices() { Deactivate(); }
void GamePlayerCarServices::Activate() {
    if (activeGarage && activeGarage != this)
        throw std::logic_error("A different native garage owner is active");
    activeGarage = this;
}
void GamePlayerCarServices::Deactivate() noexcept { if (activeGarage == this) activeGarage = nullptr; }
GamePlayerCarServices& GamePlayerCarServices::Required() {
    if (!activeGarage) {
        LrcLog("[WARN] GamePlayerCarServices::Required() activeGarage is null - initializing default!\n");
        static NativeGarageModelRegistry* s_defModels = nullptr;
        static std::int32_t s_defInstances = 0;
        static NativeScoreProfileBlock* s_defEmptyBlock = nullptr;
        static ScoreNativeTable<NativeGarageSpatialRoot*> s_defSpatialRoots{};
        static std::int32_t s_defDepth = 0;
        static std::int32_t s_defSpan = 0;
        static ScoreNativeTable<NativeScoreVehicle*> s_defActiveVehicles{};
        static ScoreNativeTable<NativeScoreVehicle*> s_defSparseVehicles{};
        static ScoreNativeTable<NativeScoreVehicle*> s_defAllVehicles{};
        static ScoreNativeTable<NativeGarageVehicleRecord> s_defVehicleRecords{};
        static ScoreNativeTable<NativeScoreVehicle*> s_defRegisteredVehicles{};

        NativeGarageState s_defState{
            s_defModels, s_defInstances, s_defEmptyBlock,
            s_defSpatialRoots, s_defDepth, s_defSpan,
            s_defActiveVehicles, s_defSparseVehicles, s_defAllVehicles,
            s_defVehicleRecords, s_defRegisteredVehicles
        };
        static resources::GameResources s_defResources;
        static GamePlayerCarServices s_defaultGarage(
            s_defState,
            GameFoundationBridge::Required(),
            ScoreReplayServices::Required(),
            s_defResources
        );
        s_defaultGarage.Activate();
    }
    return *activeGarage;
}

NativeGarageModelRegistry* GamePlayerCarServices::ModelRegistry() {
    if (!state_.models) {
        auto* allocator = foundation_.ScoreAllocator();
        auto* registry = static_cast<NativeGarageModelRegistry*>(allocator->methods->allocate(allocator, 0x54));
        if (registry) {
            registry->methods = &registryBaseMethods;
            if (state_.registryInstances) {
                foundation_.Diagnostics().SetContext("../../prog/engine/Singleton.h", 0x2e);
                foundation_.Diagnostics().FatalWithShutdown("must be only one instance of this class!");
            }
            state_.registryInstances = increment(state_.registryInstances);
            registry->methods = &registryMethods;
            registry->classes.initialize(foundation_.ScoreAllocator());
            registry->models.initialize(foundation_.ScoreAllocator());
            registry->modelOrder.initialize(foundation_.ScoreAllocator());
            registry->newGameOrder.initialize(foundation_.ScoreAllocator());
            registry->newGameAiOrder.initialize(foundation_.ScoreAllocator());
        }
        state_.models = registry;
    }
    return state_.models;
}
void GamePlayerCarServices::DestroyRegistryBase(NativeGarageModelRegistry& registry, std::uint32_t flags) {
    registry.methods = &registryBaseMethods;
    if (state_.registryInstances) --state_.registryInstances;
    if (flags & 1) lrc_score_host::releaseAnyMemory(&registry);
}
void GamePlayerCarServices::DestroyRegistry(NativeGarageModelRegistry& registry, std::uint32_t flags) {
    registry.methods = &registryMethods;
    releaseArrayOnly(registry.newGameAiOrder);
    releaseArrayOnly(registry.newGameOrder);
    releaseArrayOnly(registry.modelOrder);
    releaseArrayOnly(registry.models); // native destructor does not delete models
    for (std::int32_t index = 0; index < registry.classes.count; ++index)
        releaseArrayOnly(registry.classes.entries[index].civilianModels);
    releaseArrayOnly(registry.classes);
    DestroyRegistryBase(registry, flags);
}
NativeScoreEquipment* GamePlayerCarServices::FindModel(const char* name) {
    auto* registry = ModelRegistry(); // getter is called even for a null/empty name
    if (!name || !*name) return nullptr;
    for (std::int32_t index = 0; index < registry->models.count; ++index) {
        auto* model = registry->models.entries[index];
        if (!std::strcmp(stringText(model->modelName), name)) return model;
    }
    return nullptr;
}
foundation::DataBlock& GamePlayerCarServices::EmptyBlock() {
    if (!state_.emptyBlock) state_.emptyBlock = CreateProfileBlock(foundation_.Manager2Allocator());
    auto& block = ProfileObject(*state_.emptyBlock);
    block.Reset();
    return block;
}
NativeScoreProfileBlock*& GamePlayerCarServices::EmptyBlockStorage() noexcept {
    return state_.emptyBlock;
}
void GamePlayerCarServices::InitializeModel(NativeScoreEquipment& model, const foundation::DataBlock& block) {
    initializeString(model.modelName);
    try { initializeString(model.bodyName); }
    catch (...) { releaseString(model.modelName); throw; }
    model.enabledInShop = 0;
    model.resource = {&model, nullptr};
    model.placementVehicle = nullptr;
    model.unknown50 = 0;
    try {
        lrc_score_host::assignString(&model.modelName, block.GetStr("name", nullptr));
        lrc_score_host::assignString(&model.bodyName, block.GetStr("body", nullptr));
        if (model.modelName.count <= 1) {
            foundation_.Diagnostics().SetContext(garageSource, 0x199);
            foundation_.Diagnostics().FatalWithShutdown("no car name for CarModel in carlist.blk!");
        }
        if (!*stringText(model.bodyName)) {
            foundation_.Diagnostics().SetContext(garageSource, 0x19c);
            foundation_.Diagnostics().FatalWithShutdown("not found body name for car [%s]", stringText(model.modelName));
        }
        model.cabrio = block.GetBool("cabrio", 0);
        model.price = block.GetInt("cost", 0);
        model.levels[0] = model.levels[1] = model.levels[2] = 0;
        model.levels[0] = block.GetInt("sport", model.levels[0]);
        model.levels[1] = block.GetInt("aggresive", model.levels[1]);
        model.levels[2] = block.GetInt("extreme", model.levels[2]);
        const auto colors = block.GetIPoint3("defColor", {});
        model.defaultColors[0] = colors.x; model.defaultColors[1] = colors.y; model.defaultColors[2] = colors.z;
        auto& empty = EmptyBlock(); // reset occurs even when a tuners child exists
        const auto* tuners = block.GetBlockByName("tuners");
        if (!tuners) tuners = &empty;
        //004fbe29 indexes original0092aafc: body, engine, wheel.
        constexpr const char* keys[3] = {"body", "engine", "wheel"};
        for (std::int32_t index = 0; index < 3; ++index) {
            const auto* name = tuners->GetStr(keys[index], nullptr);
            if (!name) model.tunerResources[index] = nullptr;
            else {
                resources_.EnsureLoaded(name);
                model.tunerResources[index] = reinterpret_cast<NativeGarageUpgradeResource*>(resources_.Acquire(name, true));
            }
        }
    } catch (...) {
        ReleaseResource(model.resource);
        releaseString(model.bodyName); releaseString(model.modelName);
        throw;
    }
}
void GamePlayerCarServices::DestroyModel(NativeScoreEquipment& model, std::uint32_t flags) {
    ReleaseResource(model.resource);
    releaseString(model.bodyName);
    releaseString(model.modelName);
    if (flags & 1) lrc_score_host::releaseAnyMemory(&model);
}
void GamePlayerCarServices::ClearModels() {
    auto* registry = ModelRegistry();
    ModelRegistry(); // second native getter004f7d09
    for (std::int32_t index = 0; index < registry->models.count; ++index) {
        auto* model = registry->models.entries[index];
        ReleaseResource(model->resource);
        model->placementVehicle = nullptr;
    }
    for (std::int32_t index = 0; index < registry->models.count; ++index)
        if (registry->models.entries[index]) DestroyModel(*registry->models.entries[index], 1);
    registry->models.release();
    for (std::int32_t index = 0; index < registry->classes.count; ++index)
        releaseArrayOnly(registry->classes.entries[index].civilianModels);
    registry->classes.count = 0;
}

void GamePlayerCarServices::LoadModels(NativeGarageModelRegistry& registry) {
    for (std::int32_t index = 0; index < registry.models.count; ++index)
        if (registry.models.entries[index]) DestroyModel(*registry.models.entries[index], 1);
    registry.models.release();
    registry.modelOrder.count = registry.newGameOrder.count = registry.newGameAiOrder.count = 0;
    foundation::DataBlock configuration;
    LoadBlock(configuration, "resources/cars/carlist.blk");
    const auto children = configuration.BlockCount();
    for (std::int32_t index = 0; index < children; ++index) {
        const auto& child = *configuration.GetBlock(index);
        if (!child.BlockName() || std::strcmp(child.BlockName(), "CarModel")) continue;
        auto* allocator = foundation_.ScoreAllocator();
        auto* model = static_cast<NativeScoreEquipment*>(allocator->methods->allocate(allocator, 0x60));
        if (model) {
            try { InitializeModel(*model, child); }
            catch (...) { lrc_score_host::releaseAnyMemory(model); throw; }
        }
        registry.models.append(model);
    }
    if (const auto* order = configuration.GetBlockByName("ModelOrder")) {
        for (std::int32_t index = 0; index < order->ParamCount(); ++index) {
            const auto* name = order->ParamName(index);
            if (name && !std::strcmp(name, "car")) registry.modelOrder.append(FindModel(order->GetStr(index)));
        }
    }
    if (const auto* order = configuration.GetBlockByName("ModelOrderNewGame")) {
        // Native004fc439 uses the modelOrder count as the parameter bound.
        const auto bound = registry.modelOrder.count;
        for (std::int32_t parameter = 0; parameter < bound; ++parameter) {
            const auto* name = order->ParamName(parameter);
            if (!name || std::strcmp(name, "car")) continue;
            const auto models = registry.modelOrder.count;
            for (std::int32_t index = 0; index < models; ++index) {
                if (FindModel(order->GetStr(parameter)) == registry.modelOrder.entries[index]) {
                    registry.newGameOrder.append(index); break;
                }
            }
        }
    }
    if (const auto* order = configuration.GetBlockByName("ModelOrderNewGameAI")) {
        for (std::int32_t parameter = order->ParamCount() - 1; parameter >= 0; --parameter) {
            const auto* name = order->ParamName(parameter);
            if (!name || std::strcmp(name, "car")) continue;
            for (std::int32_t index = registry.modelOrder.count - 1; index >= 0; --index) {
                if (FindModel(order->GetStr(parameter)) == registry.modelOrder.entries[index]) {
                    registry.newGameAiOrder.append(index); break;
                }
            }
        }
    }
    const auto& classes = *configuration.GetBlockByName("CarClasses"); // required native child
    for (std::int32_t index = 0; index < registry.classes.count; ++index)
        releaseArrayOnly(registry.classes.entries[index].civilianModels);
    registry.classes.count = 0;
    const auto classCount = classes.BlockCount();
    bool resized = true;
    if (registry.classes.capacity < classCount) {
        auto* allocator = registry.classes.allocator;
        auto* replacement = static_cast<NativeGarageCarClass*>(allocator->methods->reallocate(
            allocator, registry.classes.entries, static_cast<std::uint32_t>(classCount) * 24u));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (replacement) {
            registry.classes.capacity = bytes / 24u;
            registry.classes.entries = replacement;
        } else resized = false;
    }
    if (resized) {
        for (std::int32_t index = 0; index < classCount; ++index)
            registry.classes.entries[index].civilianModels.initialize(lrc_score_host::scoreAllocator);
        registry.classes.count = classCount;
    }
    // As in004fc8bd, failed resize does not suppress the following writes.
    for (std::int32_t index = 0; index < classes.BlockCount(); ++index) {
        const auto& child = *classes.GetBlock(index);
        auto& record = registry.classes.entries[index];
        const auto* race = child.GetStr("race", nullptr);
        record.raceModel = race ? FindModel(race) : nullptr;
        for (std::int32_t parameter = 0; parameter < child.ParamCount(); ++parameter) {
            const auto* name = child.ParamName(parameter);
            if (name && !std::strcmp(name, "civilian")) record.civilianModels.append(FindModel(child.GetStr(parameter)));
        }
    }
}

bool GamePlayerCarServices::LoadBlock(foundation::DataBlock& block, const char* path) {
    block.Reset();
    if (!path || !*path) return false;
    ScoreLocalString name(lrc_score_host::stringAllocator);
    name.assign(path);
    auto& files = foundation_.Files();
    if (!files.Exists(name.text(), 0)) {
        lrc_score_host::appendString(&name.value, ".blk");
        if (!files.Exists(name.text(), 0)) {
            const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(path));
            { GarageFormattedString candidate(0x200, "%s.bin", &argument); name.assign(candidate.text()); }
            if (!files.Exists(name.text(), 0)) {
                { GarageFormattedString candidate(0x200, "%s.blk.bin", &argument); name.assign(candidate.text()); }
                if (!files.Exists(name.text(), 0)) return false;
            }
        }
    }
    // Native constructs the stream before df_open, then assigns its handle.
    // The semantic FileInput has no SetHandle: borrow a descriptor view whose
    // words are assigned after Open, and retain the real descriptor for Close.
    foundation::FileHandle descriptor{nullptr, 0};
    foundation::FileInput stream(&descriptor);
    GarageFileLease lease{files, files.Open(name.text(), 0x11)};
    if (!lease.handle) {
        FILE* f = std::fopen(name.text(), "rb");
        if (!f) {
            char tmp[512];
            std::snprintf(tmp, sizeof(tmp), "%s.blk", name.text());
            f = std::fopen(tmp, "rb");
        }
        if (f) {
            std::fseek(f, 0, SEEK_END);
            long sz = std::ftell(f);
            std::fseek(f, 0, SEEK_SET);
            if (sz > 0) {
                std::vector<char> buf(sz);
                std::fread(buf.data(), 1, sz, f);
                std::fclose(f);
                return foundation::LoadDataBlockText(block,
                    std::string_view(buf.data(), buf.size()), name.text());
            }
            std::fclose(f);
        }
        return false;
    }
    descriptor = *lease.handle;
    if (files.GetSize(*lease.handle) < 0) return false;
    return descriptionLoader_.LoadDescription(block, stream, name.text());
}

void GamePlayerCarServices::ReleaseResource(NativeGarageCarResource& resource) {
    if (!resource.vehicle) return;
    auto& controller = resource.vehicle->controller;
    controller.methods->setEnabled(&controller, 0);
    DetachVehicle(resource.vehicle);
    RemoveVehicle(resource.vehicle);
    if (resource.vehicle) {
        resource.vehicle->methods->destroy(resource.vehicle, 1);
        resource.vehicle = nullptr;
    }
}
void GamePlayerCarServices::RegisterConstructedVehicle(NativeScoreVehicle* vehicle) {
    if (state_.allVehicles.append(vehicle) < 0) throw std::bad_alloc();
    vehicle->flags250 |= 0x100u;
}
void GamePlayerCarServices::RegisterActiveVehicle(NativeScoreVehicle* vehicle) {
    const auto index = state_.registeredVehicles.append(vehicle);
    if (index < 0) {
        LrcLog("[GARAGE_ALLOC] Physical vehicle registry insertion failed\n");
        throw std::bad_alloc();
    }
    try {
        if (state_.activeVehicles.append(vehicle) < 0) throw std::bad_alloc();
    } catch (...) {
        state_.registeredVehicles.erase(index);
        throw;
    }
    vehicle->flags250 &= 0xfffffffcu;
    // The native loop moves preexisting flag0x800 objects to the end, retaining
    // their order. Its bounds are recomputed from the live table after calls.
    for (auto at = state_.activeVehicles.count - 2; at >= 0; --at) {
        auto* previous = state_.activeVehicles.entries[at];
        if (previous->flags250 & 0x800u) {
            state_.activeVehicles.erase(at);
            state_.activeVehicles.append(previous);
        }
    }
}
void GamePlayerCarServices::DetachVehicle(NativeScoreVehicle* vehicle) {
    bool active = false;
    for (std::int32_t index = state_.activeVehicles.count - 1; index >= 0; --index) {
        if (state_.activeVehicles.entries[index] == vehicle) {
            state_.activeVehicles.erase(index); active = true; break;
        }
    }
    if (!active) RemoveSpatialVehicle(vehicle);
    for (std::int32_t index = 0; index < state_.registeredVehicles.count; ++index) {
        if (state_.registeredVehicles.entries[index] == vehicle) {
            state_.registeredVehicles.erase(index); break;
        }
    }
    for (std::int32_t index = 0; index < state_.sparseVehicles.count; ++index) {
        if (state_.sparseVehicles.entries[index] == vehicle) {
            state_.sparseVehicles.entries[index] = nullptr; break;
        }
    }
    for (std::int32_t index = 0; index < state_.vehicleRecords.count; ++index) {
        if (state_.vehicleRecords.entries[index].vehicle == vehicle) {
            state_.vehicleRecords.entries[index].vehicle = nullptr; return;
        }
    }
}
void GamePlayerCarServices::RemoveConstructedVehicleStorage(NativeScoreVehicle* vehicle) {
    for (std::int32_t index = state_.allVehicles.count - 1; index >= 0; --index) {
        if (state_.allVehicles.entries[index] == vehicle) { state_.allVehicles.erase(index); break; }
    }
}
void GamePlayerCarServices::RemoveVehicle(NativeScoreVehicle* vehicle) {
    RemoveConstructedVehicleStorage(vehicle);
    if (vehicle->methods->command(vehicle, 0x10000001u) & 0xffu) {
        const auto first = vehicle->transientState->field08;
        const auto second = vehicle->transientState->field09;
        vehicle->transientState->field08 = 0;
        vehicle->transientState->field09 = 0;
        vehicle->transientState->field08 = first;
        vehicle->transientState->field09 = second;
    }
}
void GamePlayerCarServices::RemoveSpatialVehicle(NativeScoreVehicle* vehicle) {
    const auto removeCell = [&](std::int32_t sx, std::int32_t sy, std::int32_t sz) {
        const auto mask = static_cast<std::uint32_t>(state_.spatialSpan) - 1u;
        const auto upper = ~mask;
        const auto x = static_cast<std::uint32_t>(sx), y = static_cast<std::uint32_t>(sy), z = static_cast<std::uint32_t>(sz);
        NativeGarageSpatialRoot* root = nullptr;
        for (std::int32_t index = 0; index < state_.spatialRoots.count; ++index) {
            auto* candidate = state_.spatialRoots.entries[index];
            if (candidate && static_cast<std::uint32_t>(candidate->coordinates[0]) == (x & upper)
                && static_cast<std::uint32_t>(candidate->coordinates[1]) == (y & upper)
                && static_cast<std::uint32_t>(candidate->coordinates[2]) == (z & upper)) { root = candidate; break; }
        }
        if (!root) return;
        const auto bit = (1u << (static_cast<std::uint32_t>(state_.spatialDepth) & 31u)) >> 1;
        ScoreNativeTable<NativeScoreVehicle*>* leaf;
        if (bit == 1) leaf = static_cast<ScoreNativeTable<NativeScoreVehicle*>*>(root->branch.children[branchIndex(x, y, z, 1)]);
        else {
            if (!root->branch.children[branchIndex(x & mask, y & mask, z & mask, bit)]) return;
            leaf = spatialLeaf(&root->branch, x & mask, y & mask, z & mask, static_cast<std::int32_t>(bit));
        }
        if (!leaf) return;
        for (std::int32_t index = leaf->count - 1; index >= 0; --index)
            if (leaf->entries[index] == vehicle) { leaf->erase(index); return; }
    };
    if (vehicle->spatialMinimum[0] == vehicle->spatialMaximum[0]
        && vehicle->spatialMinimum[1] == vehicle->spatialMaximum[1]
        && vehicle->spatialMinimum[2] == vehicle->spatialMaximum[2]) {
        removeCell(vehicle->spatialMinimum[0], vehicle->spatialMinimum[1], vehicle->spatialMinimum[2]);
        return;
    }
    // Signed bounds and wrapping INC, exactly as the three native loops.
    for (auto x = vehicle->spatialMinimum[0]; x <= vehicle->spatialMaximum[0]; x = increment(x))
        for (auto y = vehicle->spatialMinimum[1]; y <= vehicle->spatialMaximum[1]; y = increment(y))
            for (auto z = vehicle->spatialMinimum[2]; z <= vehicle->spatialMaximum[2]; z = increment(z)) removeCell(x, y, z);
}

NativeScoreEquipment* ModelIndex(const char* name) { return GamePlayerCarServices::Required().FindModel(name); }
void ClearGaragePlacedVehicles() {
    ClearGaragePlacedVehiclesExcept(nullptr);
}
void ClearGaragePlacedVehiclesExcept(NativeScoreEquipment* keep) {
    auto& services = GamePlayerCarServices::Required();
    auto* registry = services.ModelRegistry(); //004fc0bc is called even for an empty registry
    for (std::int32_t index = 0; index < registry->models.count; ++index) {
        auto* model = registry->models.entries[index];
        if (model == keep) continue;
        services.ReleaseResource(model->resource);
        model->placementVehicle = nullptr;
    }
}
void ApplyGarageCarAppearance(NativeScoreCar* car, bool apply) {
    for (std::int32_t part = 0; part < 5; ++part) {
        std::int32_t group = 0, color = 0;
        getGarageColor(*car, part, group, color); //004fae20
        setGarageColor(*car, part, group, color, apply); //004f8c94 stores both values again
    }
    if (apply) applyGarageVinyls(car->vinyls); //0045f510
}
void SetGarageCarColor(NativeScoreCar* car, std::int32_t part, std::int32_t group,
    std::int32_t color, bool apply) {
    setGarageColor(*car, part, group, color, apply);
}
void ReloadGarageModels() {
    auto& service = GamePlayerCarServices::Required();
    service.LoadModels(*service.ModelRegistry());
}
bool LoadGameDataBlockFile(foundation::DataBlock& block, const char* path) {
    if (activeGarage) {
        if (activeGarage->LoadBlock(block, path)) return true;
    }
    if (!path || !*path) return false;
    const char* candidates[4] = { path, nullptr, nullptr, nullptr };
    char bufBlk[512]{}, bufBin[512]{}, bufBlkBin[512]{};
    std::snprintf(bufBlk, sizeof(bufBlk), "%s.blk", path);
    std::snprintf(bufBin, sizeof(bufBin), "%s.bin", path);
    std::snprintf(bufBlkBin, sizeof(bufBlkBin), "%s.blk.bin", path);
    candidates[1] = bufBlk;
    candidates[2] = bufBin;
    candidates[3] = bufBlkBin;
    for (int i = 0; i < 4; ++i) {
        FILE* f = std::fopen(candidates[i], "rb");
        if (!f) continue;
        std::fseek(f, 0, SEEK_END);
        long sz = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        if (sz > 0) {
            std::vector<char> buf(sz);
            std::fread(buf.data(), 1, sz, f);
            std::fclose(f);
            if (foundation::LoadDataBlockText(block, std::string_view(buf.data(), buf.size()), candidates[i])) {
                return true;
            }
        } else {
            std::fclose(f);
        }
    }
    return false;
}
void ReleaseGarageCarResource(NativeScoreCar* car) { GamePlayerCarServices::Required().ReleaseResource(car->resource); }

NativeScoreCar* InitializeGarageCar(NativeScoreCar* car, NativeScoreEquipment* model) {
    if (!car || !model) throw std::invalid_argument("Garage car requires a model and storage");
    car->haveCustomGearBox = 0;
    car->equipment = model;
    car->resource = {nullptr, nullptr};
    car->upgrades = nullptr;
    car->colors = nullptr;
    for (auto& part : car->vinyls.parts) part.initialize(lrc_score_host::scoreAllocator);
    car->vinyls.car = car;
    try {
        auto* allocator = lrc_score_host::temporaryAllocator;
        auto* upgrades = static_cast<NativeGarageUpgrades*>(allocator->methods->allocate(allocator, 0x10));
        if (!upgrades) throw std::bad_alloc();
        try { initializeUpgrades(*upgrades, model); }
        catch (...) { deleteUpgrades(upgrades, 1); throw; }
        car->upgrades = upgrades;
        auto& service = GamePlayerCarServices::Required();
        if (model) {
            car->resource.model = model;
            foundation::DataBlock cache;
            service.LoadBlock(cache, "resources/cars/dyncache.blk");
            auto& empty = service.EmptyBlock();
            const auto* cached = cache.GetBlockByName(stringText(model->modelName));
            loadDynamicData(car->dynamicData, cached ? *cached : empty);
        } else car->dynamicData = {0, 0, 0, 0};
        car->haveDynamicData = static_cast<std::uint8_t>(car->dynamicData.velocity > 0.0f);
        car->colors = CreateProfileBlock(lrc_score_host::defaultAllocator);
        if (!car->colors) throw std::bad_alloc();
        for (std::int32_t part = 0; part < 3; ++part)
            setGarageColor(*car, part, 0, model ? model->defaultColors[part] : 0, false);
        setGarageColor(*car, 3, 0, model ? model->defaultColors[0] : 0, false);
        return car;
    } catch (...) {
        // The host owns these completed allocations even though the native
        // constructor had raw pointer members. Unwind each adopted owner.
        if (car->colors) { DestroyProfileBlock(car->colors); car->colors = nullptr; }
        if (car->upgrades) { deleteUpgrades(car->upgrades, 1); car->upgrades = nullptr; }
        for (std::int32_t part = 4; part >= 0; --part) car->vinyls.parts[part].release();
        GamePlayerCarServices::Required().ReleaseResource(car->resource);
        throw;
    }
}
void DestroyGarageCar(NativeScoreCar* car, std::uint32_t flags) {
    auto& service = GamePlayerCarServices::Required();
    service.ReleaseResource(car->resource);
    if (car->colors) { DestroyProfileBlock(car->colors); car->colors = nullptr; }
    if (car->upgrades) { deleteUpgrades(car->upgrades, 1); car->upgrades = nullptr; }
    clearVinyls(car->vinyls);
    for (std::int32_t part = 4; part >= 0; --part) releaseArrayOnly(car->vinyls.parts[part]);
    service.ReleaseResource(car->resource); // embedded resource's destructor
    if (flags & 1) lrc_score_host::releaseAnyMemory(car);
}
void LoadGarageCustomGearbox(NativeScoreCar* car, const foundation::DataBlock& block) {
    loadGearBox(*car, block);
}
bool LoadCarConfiguration(NativeScoreCar* car, const foundation::DataBlock* block, bool loadModel) {
    if (!block) return false;
    auto& service = GamePlayerCarServices::Required();
    if (loadModel) {
        const auto* name = block->GetStr("model", "");
        car->equipment = ModelIndex(name);
        if (!car->equipment) {
            auto& diagnostic = GameFoundationBridge::Required().Diagnostics();
            diagnostic.SetContext(garageSource, 0x292);
            diagnostic.FatalWithShutdown("cannot load model '%s'!", name);
        }
        car->resource.model = car->equipment;
    }
    if (const auto* colors = block->GetBlockByName("carColors")) {
        if (car->colors) DestroyProfileBlock(car->colors);
        car->colors = CloneProfileBlock(*colors, lrc_score_host::defaultAllocator);
    }
    loadUpgrades(*car->upgrades, block->GetBlockByName("upgrades"));
    auto& vinylEmpty = service.EmptyBlock();
    const auto* vinyls = block->GetBlockByName("vinylHolder");
    loadVinyls(car->vinyls, vinyls ? vinyls : &vinylEmpty);
    auto& gearboxEmpty = service.EmptyBlock();
    const auto* gearBox = block->GetBlockByName("gbox");
    loadGearBox(*car, gearBox ? *gearBox : gearboxEmpty);
    if (const auto* dynamic = block->GetBlockByName("dynData")) {
        loadDynamicData(car->dynamicData, *dynamic);
        car->haveDynamicData = static_cast<std::uint8_t>(car->dynamicData.velocity > 0.0f);
    } else car->haveDynamicData = 0;
    return true;
}
bool SaveCarConfiguration(NativeScoreCar* car, foundation::DataBlock* block) {
    if (!block) return false;
    block->SetStr("model", stringText(car->equipment->modelName));
    if (car->colors) {
        block->RemoveBlocks("carColors");
        AddGameDataBlockCopy(*block, ProfileObject(*car->colors), "carColors");
    }
    saveUpgrades(*car->upgrades, block->GetOrAddBlock("upgrades"));
    auto& vinyls = block->GetOrAddBlock("vinylHolder");
    ClearProfileContents(*ProfileHandle(vinyls));
    saveVinyls(car->vinyls, vinyls);
    saveGearBox(*car, block->GetOrAddBlock("gbox"));
    if (car->haveDynamicData) {
        auto& dynamic = block->GetOrAddBlock("dynData");
        dynamic.SetReal("vel", garageVelocityForSave(car->dynamicData.velocity));
        dynamic.SetReal("acc", car->dynamicData.acceleration);
        dynamic.SetReal("ctrl", car->dynamicData.control);
        dynamic.SetReal("mass", car->dynamicData.mass);
    }
    return true;
}
void SetGarageCarEnabled(NativeScoreCar* car, bool enabled, bool instantiate) {
    setModelEnabled(*car->equipment, enabled, instantiate);
    if (!enabled) return;
    auto* vehicle = car->resource.vehicle ? car->resource.vehicle : car->equipment->resource.vehicle;
    applyGarageUpgrades(*car->upgrades, vehicle);
    clearGarageMaterialOverrides(vehicle);
    for (std::int32_t part = 0; part < 5; ++part) {
        std::int32_t group = 0, color = 0;
        getGarageColor(*car, part, group, color);
        setGarageColor(*car, part, group, color, true);
    }
    applyGarageVinyls(car->vinyls);
}
void SetGarageModelEnabled(NativeScoreEquipment* model, std::uint8_t enabled,
    std::uint8_t instantiate) {
    if (enabled && instantiate && !model->resource.vehicle)
        model->resource.vehicle = instantiateGarageModel(*model, -1, true);
    if (auto* vehicle = model->resource.vehicle) {
        auto& controller = vehicle->controller;
        controller.methods->setEnabled(&controller, enabled);
    }
}
void SetGarageResourceEnabled(NativeGarageCarResource* resource, std::uint8_t enabled) {
    if (auto* vehicle = resource->vehicle) {
        auto& controller = vehicle->controller;
        controller.methods->setEnabled(&controller, enabled);
    }
}
NativeScoreEquipment* ModelAt(std::int32_t index) {
    auto& order = GamePlayerCarServices::Required().ModelRegistry()->modelOrder;
    if (index < 0 || index >= order.count) return nullptr;
    return order.entries[index];
}
void ReleaseGarageModel(NativeScoreEquipment* model) {
    GamePlayerCarServices::Required().ReleaseResource(model->resource);
    model->placementVehicle = nullptr;
}
void ApplyGarageUpgrades(NativeGarageUpgrades* upgrades, NativeScoreVehicle* vehicle) {
    applyGarageUpgrades(*upgrades, vehicle);
}
void RandomizeGarageUpgrades(NativeGarageUpgrades& upgrades, NativeScoreEquipment& model,
    float probability) { //005039a4, native thiscall RET8
    for (std::int32_t index = 0; index < upgrades.count; ++index) {
        auto& record = upgrades.entries[index];
        record.ownedLevel = 0;
        auto* tuner = model.tunerResources[record.resourceIndex];
        const auto levels = tuner->methods->upgradeLevelCount(tuner, record.upgradeIndex);
        if (levels <= 1) continue;
        const auto draw = std::rand();
        const float threshold = 10922.0f; //original008fbfd4, compared before rounding tofloat
        std::uint8_t select;
        __asm {
            fild draw
            fmul probability
            fcomp threshold
            fnstsw ax
            sahf
            seta select
        }
        if (select) record.ownedLevel = 1 + std::rand() % (levels - 1);
    }

    foundation::DataBlock presets;
    GamePlayerCarServices::Required().LoadBlock(presets, "resources/cars/tuning_presets.blk");
    //00684e80 resets the shared empty fallback before selecting randomSets.
    //This cell is also used by lifted callers; its object is semantic C++,
    //so native DataBlock32 field+1c must never be used as its parameter count.
    auto*& empty = raceScene.get<foundation::DataBlock*, 0x8>();
    if (!empty) {
        auto* allocator = raceEditor.get<NativeScoreAllocator*, 0x442c>();
        void* storage = allocator->methods->allocate(allocator, 0x30);
        if (!storage) throw std::bad_alloc();
        empty = ::new (storage) foundation::DataBlock();
    }
    empty->Reset();
    const auto* sets = presets.GetBlockByName("randomSets");
    if (!sets) sets = empty;
    auto* tuner = model.tunerResources[0];
    using FindPart = std::int32_t (__thiscall*)(NativeGarageUpgradeResource*, const NativeScoreString*);
    const auto findPart = reinterpret_cast<FindPart>(tuner->methods->unknown50);
    std::int32_t visitedParameters = 0;
    for (std::int32_t group = 0; const auto* set = sets->GetBlock(group); ++group) {
        ScoreLocalString firstName;
        firstName.assign(set->GetStr("part", ""));
        const auto firstPart = findPart(tuner, &firstName.value);
        if (firstPart == -1) continue;
        const auto level = std::rand() % tuner->methods->upgradeLevelCount(tuner, firstPart);
        ScoreLocalString selectedName;
        tuner->methods->writeUpgradeName(tuner, &selectedName.value, firstPart, level);
        for (std::int32_t parameter = 0; parameter < set->ParamCount(); ++parameter) {
            ++visitedParameters;
            ScoreLocalString partName;
            partName.assign(set->GetStr(parameter));
            const auto part = findPart(tuner, &partName.value);
            if (part == -1) continue;
            std::int32_t matchingLevel = 0;
            for (std::int32_t candidate = 0;
                candidate < tuner->methods->upgradeLevelCount(tuner, part); ++candidate) {
                ScoreLocalString candidateName;
                tuner->methods->writeUpgradeName(tuner, &candidateName.value, part, candidate);
                if (!std::strcmp(candidateName.text(), selectedName.text())) matchingLevel = candidate;
            }
            //00503e22 picks the first body-tuner record, leaving other resources alone.
            SetActiveGarageUpgrade(&upgrades, 0, part, matchingLevel);
        }
    }
    LrcLog("[GARAGE_RANDOM_UPGRADES] records=%d presetGroups=%d parameters=%d\n",
        upgrades.count, sets->BlockCount(), visitedParameters);
}
void GetGarageCarStoredColor(NativeScoreCar* car, std::int32_t part,
    std::int32_t* group, std::int32_t* color) {
    getGarageColor(*car, part, *group, *color);
}
void RemoveGarageModelFromShop(NativeScoreEquipment* model) {
    auto* firstRegistry = GamePlayerCarServices::Required().ModelRegistry(); //004f7ee8
    const auto count = firstRegistry->modelOrder.count;
    auto* entries = firstRegistry->modelOrder.entries;
    std::int32_t found = -1;
    for (std::int32_t index = 0; index < count; ++index) {
        if (entries[index] == model) { found = index; break; }
    }
    if (found < 0) return;
    auto& order = GamePlayerCarServices::Required().ModelRegistry()->modelOrder; //second getter
    const auto remaining = order.count - found - 1;
    if (remaining > 0)
        std::memmove(order.entries + found, order.entries + found + 1, remaining * 4);
    --order.count;
    model->enabledInShop = 0;
}
void SelectGarageCar(NativeScorePlayer* player, std::int32_t index, bool) {
    // CMP [cars],0/JLE: the native validity test is signed, not just non-null.
    if (index < 0 || index >= player->carCount
        || static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(player->cars)) <= 0) return;
    const auto previous = player->selectedCarIndex;
    if (previous >= 0 && previous < player->carCount)
        SetGarageCarEnabled(player->cars[previous], false, true);
    player->selectedCarIndex = index;
    player->score->importEquipmentLevels(player);
}
void SelectGarageCarModel(NativeScorePlayer* player, NativeScoreEquipment* model, bool enable) {
    if (!model) return;
    const auto count = player->carCount;
    auto* cars = player->cars;
    for (std::int32_t index = 0; index < count; ++index) {
        if (cars[index]->equipment == model) {
            SelectGarageCar(player, index, enable);
            return;
        }
    }
}
void PushGarageCarPaintPreset(NativeScoreCar* car) {
    static const char filename[] = "resources/cars/paint_presets.blk";
    foundation::DataBlock root;
    GamePlayerCarServices::Required().LoadBlock(root, filename); //00682000 ignores its load result
    auto& preset = root.AddBlock("preset");
    if (car->colors) {
        preset.RemoveBlocks("carColors");
        AddGameDataBlockCopy(preset, ProfileObject(*car->colors), "carColors");
    }
    auto& vinyls = preset.AddBlock("vinylHolder");
    ClearProfileContents(*ProfileHandle(vinyls));
    saveVinyls(car->vinyls, vinyls);
    SaveGameDataBlockText(root, filename);
}
bool ApplyRandomGarageCarPaintPreset(NativeScoreCar* car) {
    foundation::DataBlock root;
    GamePlayerCarServices::Required().LoadBlock(root, "resources/cars/paint_presets.blk");
    if (root.BlockCount() == 0) return false;
    //007be1aa is the linked CRT's TLS-based rand, not animationRandom0092d8f4.
    const auto* preset = root.GetBlock(std::rand() % root.BlockCount());
    if (const auto* colors = preset->GetBlockByName("carColors")) {
        if (car->colors) DestroyProfileBlock(car->colors);
        car->colors = CloneProfileBlock(*colors, lrc_score_host::defaultAllocator);
    }
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* vinyls = preset->GetBlockByName("vinylHolder");
    loadVinyls(car->vinyls, vinyls ? vinyls : &empty);
    const auto apply = car->equipment->resource.vehicle != nullptr;
    for (std::int32_t part = 0; part < 5; ++part) {
        std::int32_t group = 0, color = 0;
        getGarageColor(*car, part, group, color);
        setGarageColor(*car, part, group, color, apply);
    }
    if (apply) applyGarageVinyls(car->vinyls);
    return true;
}
void SetActiveGarageUpgrade(NativeGarageUpgrades* upgrades, std::int32_t resourceIndex,
    std::int32_t upgradeIndex, std::int32_t level) {
    const auto count = upgrades->count;
    auto* records = upgrades->entries;
    for (std::int32_t index = 0; index < count; ++index) {
        auto& record = records[index];
        if (record.resourceIndex == resourceIndex && record.upgradeIndex == upgradeIndex) {
            record.ownedLevel = level;
            return;
        }
    }
}
void RestoreActiveGarageUpgrades(NativeGarageUpgrades* upgrades) {
    //005035e1 reloads entries every iteration;005035f0 reloads count.
    for (std::int32_t at = 0; at < upgrades->count; ++at) {
        auto* record = upgrades->entries + at;
        record->ownedLevel = record->level;
    }
}
void SetCurrentGarageUpgrade(NativeGarageUpgrades* upgrades, std::int32_t resourceIndex,
    std::int32_t upgradeIndex, std::int32_t level) {
    for (std::int32_t index = 0; index < upgrades->count; ++index) {
        auto* record = upgrades->entries + index;
        if (record->resourceIndex != resourceIndex || record->upgradeIndex != upgradeIndex) continue;
        const auto count = record->owned.count;
        record->level = level;
        std::int32_t ownedIndex = 0;
        auto* owned = record->owned.entries;
        while (ownedIndex < count && owned[ownedIndex] != level) ++ownedIndex;
        if (ownedIndex == count) record->owned.append(level);
        //The native function continues across all matching records and reloads
        //the outer table count after the allocator/insertion call.
    }
}
std::int32_t CurrentUpgradeLevel(const NativeGarageUpgrades* upgrades,
    std::int32_t resourceIndex, std::int32_t upgradeIndex) {
    const auto count = upgrades->count;
    const auto* records = upgrades->entries;
    for (std::int32_t index = 0; index < count; ++index)
        if (records[index].resourceIndex == resourceIndex
            && records[index].upgradeIndex == upgradeIndex) return records[index].level;
    return 0;
}
std::int32_t IsUpgradeLevelOwned(const NativeGarageUpgrades* upgrades,
    std::int32_t resourceIndex, std::int32_t upgradeIndex, std::int32_t level) {
    const auto count = upgrades->count;
    const auto* records = upgrades->entries;
    for (std::int32_t index = 0; index < count; ++index) {
        const auto& record = records[index];
        if (record.resourceIndex != resourceIndex || record.upgradeIndex != upgradeIndex) continue;
        const auto ownedCount = record.owned.count;
        const auto* owned = record.owned.entries;
        for (std::int32_t at = 0; at < ownedCount; ++at)
            if (owned[at] == level) return 1;
    }
    return 0;
}
void AddGarageCar(NativeScorePlayer* player, NativeScoreEquipment* model, bool select) {
    if (!player || !model) throw std::invalid_argument("Cannot add an unresolved garage model");
    bool present = false;
    if (model) {
        for (std::int32_t index = 0; index < player->carCount; ++index)
            if (player->cars[index] && player->cars[index]->equipment == model) { present = true; break; }
    }
    if (!present) {
        auto* allocator = lrc_score_host::temporaryAllocator;
        auto* car = static_cast<NativeScoreCar*>(allocator->methods->allocate(allocator, 0x224));
        if (!car) throw std::bad_alloc();
        try { InitializeGarageCar(car, model); }
        catch (...) { lrc_score_host::releaseAnyMemory(car); throw; }
        try {
            // The four words are the actual embedded player Tab at+9c.
            auto& cars = *reinterpret_cast<ScoreNativeTable<NativeScoreCar*>*>(&player->carCapacity);
            if (cars.append(car) < 0) throw std::bad_alloc();
        } catch (...) {
            DestroyGarageCar(car, 1);
            throw;
        }
    }
    if (select && model) {
        for (std::int32_t index = 0; index < player->carCount; ++index)
            if (player->cars[index]->equipment == model) { SelectGarageCar(player, index, false); break; }
    }
}

} // namespace lrc::game
