#include "GameProcessPhysics.h"
#include "GameState.h"
#include "GameProcessFoundation.h"
#include "GameProcessScenePreparation.h"
#include "game/GameVehicleFactory.h"
#include "GameApplicationSceneLoadingCalls.h"
#include "recovery/foundation_legacy_numeric.h"
#include "LrcLog.h"
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>

namespace lrc::game {
namespace {
GameProcessPhysics* activeProcessPhysics;

//Both views are of the same native Tab/record storage; no copying or second
//header is allowed. The physical kernels consume these headers through bound
//IA32 cells, while the garage retains its existing named view of the bytes.
static_assert(sizeof(NativeGarageSpatialRoot) == sizeof(NativePhysicalSpatialRoot));
static_assert(offsetof(NativeGarageSpatialRoot, coordinates) == offsetof(NativePhysicalSpatialRoot, coordinates));
static_assert(sizeof(NativeGarageVehicleRecord) == sizeof(NativePhysicalRenderRecord));
static_assert(offsetof(NativeGarageVehicleRecord, unknown04) == offsetof(NativePhysicalRenderRecord, renderValue));
static_assert(sizeof(ScoreNativeTable<NativeGarageSpatialRoot*>) == sizeof(ScoreNativeTable<NativePhysicalSpatialRoot*>));
static_assert(sizeof(ScoreNativeTable<NativeGarageVehicleRecord>) == sizeof(ScoreNativeTable<NativePhysicalRenderRecord>));
ScoreNativeTable<NativePhysicalSpatialRoot*>& physicalRoots(NativeGarageState& garage) noexcept {
    return reinterpret_cast<ScoreNativeTable<NativePhysicalSpatialRoot*>&>(garage.spatialRoots);
}
ScoreNativeTable<NativePhysicalRenderRecord>& physicalRenderRecords(NativeGarageState& garage) noexcept {
    return reinterpret_cast<ScoreNativeTable<NativePhysicalRenderRecord>&>(garage.vehicleRecords);
}

float squareTimestep(float value) {
    float result;
    __asm {
        fld value
        fmul st(0), st(0)
        fstp result
    }
    return result;
}
void reserveVehicles(ScoreNativeTable<NativeScoreVehicle*>& table, std::int32_t capacity) {
    if (table.capacity >= capacity) return;
    auto* allocator = table.allocator;
    auto* replacement = static_cast<NativeScoreVehicle**>(allocator->methods->reallocate(
        allocator, table.entries, static_cast<std::uint32_t>(capacity) * 4u));
    const auto bytes = allocator->methods->blockSize(allocator, replacement);
    if (!replacement) throw std::bad_alloc();
    table.entries = replacement;
    table.capacity = static_cast<std::int32_t>(bytes / 4u); //count stays unchanged
}

void releaseSpatialBranch(NativePhysicalSpatialBranch*, std::int32_t, GameFoundationBridge&);
void releaseSpatialChildren(NativePhysicalSpatialBranch& branch, std::int32_t halfSpan,
    GameFoundationBridge& foundation) {
    for (auto& child : branch.children) {
        if (!child.branch) continue;
        if (halfSpan == 1) {
            auto* leaf = child.leaf;
            leaf->release(); //00471fe4, captured leaf Tab allocator
            foundation.ReleaseAnyMemory(leaf); //007a792c, original deleting branch
        } else {
            releaseSpatialBranch(child.branch, halfSpan, foundation); //00472328
        }
        child.branch = nullptr;
    }
}
void releaseSpatialBranch(NativePhysicalSpatialBranch* branch, std::int32_t span,
    GameFoundationBridge& foundation) {
    releaseSpatialChildren(*branch, span >> 1, foundation);
    foundation.ReleaseAnyMemory(branch); //0047235b
}
void releaseSpatialRoots(NativePhysicalSpatialState& spatial, GameFoundationBridge& foundation) {
    for (std::int32_t index = 0; index < spatial.cells.count; ++index) {
        auto* root = spatial.cells.entries[index];
        if (!root) continue;
        releaseSpatialChildren(root->branch, spatial.span >> 1, foundation);
        foundation.ReleaseAnyMemory(root); //0048a399, actual0x2c allocation
        spatial.cells.entries[index] = nullptr;
    }
    spatial.cells.release(); //0048a35e, captured table allocator
}
unsigned char folded(unsigned char value) noexcept {
    return value >= 'A' && value <= 'Z' ? value + ('a' - 'A') : value;
}
bool equalName(const char* first, const char* second) noexcept {
    while (*first && *second && folded(*first) == folded(*second)) { ++first; ++second; }
    return folded(*first) == folded(*second);
}
const char* sectionString(const foundation::IniSection& section, const char* key, const char* fallback) {
    for (const auto& entry : section.entries)
        if (equalName(entry.name.c_str(), key)) return entry.value.c_str();
    return fallback;
}
double sectionReal(const foundation::IniSection& section, const char* key, float fallback) {
    const auto* value = sectionString(section, key, nullptr);
    if (!value) return fallback;
    //Same decimal token boundary as ScoreIniReal; keep the linked legacy
    //double conversion until the caller's original FSTP float store.
    std::string_view text(value);
    std::size_t pos = 0;
    while (pos < text.size() && (text[pos] == ' ' || (text[pos] >= '\t' && text[pos] <= '\r'))) ++pos;
    const auto begin = pos;
    if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
    std::size_t digits = 0;
    while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') { ++pos; ++digits; }
    if (pos < text.size() && text[pos] == '.') {
        ++pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') { ++pos; ++digits; }
    }
    if (!digits) return 0.0;
    if (pos < text.size() && (text[pos] == 'e' || text[pos] == 'E' || text[pos] == 'd' || text[pos] == 'D')) {
        ++pos;
        if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) ++pos;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') ++pos;
    }
    std::string token(text.substr(begin, pos - begin));
    for (auto& c : token) if (c == 'd' || c == 'D') c = 'e';
    return foundation::detail::LegacyScalarDouble(token);
}
bool sectionBool(const foundation::IniSection& section, const char* key, bool fallback) {
    const auto* value = sectionString(section, key, nullptr);
    if (!value) return fallback;
    for (const auto* yes : {"on", "yes", "true"}) if (equalName(value, yes)) return true;
    for (const auto* no : {"off", "no", "false"}) if (equalName(value, no)) return false;
    while (*value == ' ' || (*value >= '\t' && *value <= '\r')) ++value;
    if (*value == '+' || *value == '-') ++value;
    std::uint32_t integer = 0;
    while (*value >= '0' && *value <= '9') integer = integer * 10u + static_cast<unsigned>(*value++ - '0');
    return integer != 0;
}
}

struct GameProcessPhysics::State {
    GameProcessFoundation& foundation;
    GameVehicleFactory& factory;
    GameProcessScenePreparation& scene;
    NativeGarageState garage;
    NativeVehicleResetState reset;
    std::int32_t& stepCounter = raceFactories.get<std::int32_t, 0x240>(); //00931220, PE BSS
    NativeScoreAllocator*& spatialAllocator = raceSpatial.get<NativeScoreAllocator*, 0x4>(); //00931224, CRT007a7e44
    ScoreNativeTable<NativeScoreVehicle*>& queuedVehicles = raceSpatial.get<ScoreNativeTable<NativeScoreVehicle*>, 0x80>(); //009312a0, CRT capture/reserve256
    float cellSize = 10.0f; //0092a74c
    std::int32_t physicalMode = 4; //0092a768
    float& timestepSquared = raceVehiclePhysics.get<float>(); //00931300, CRT00489e4c..00489e54 (set in the ctor)
    NativeScoreVector gravity{0, -9.8f, 0}; //CRT00489e5a..00489e69
    NativePhysicalIntegerBounds& bounds = raceSpatial.get<NativePhysicalIntegerBounds, 0x50>(); //0048a0fe..0048a120 (set in the ctor)
    std::uint32_t& spatialUpdates = raceSpatial.get<std::uint32_t, 0x68>(); //00931288
    std::uint8_t& boundsPending = raceSpatial.get<std::uint8_t, 0x6c>(); //0093128c,0048a0f7 (set to 1 in the ctor)
    std::int32_t& currentVehicleIndex = raceSpatial.get<std::int32_t, 0x90>(); //009312b0, PE BSS
    std::uint32_t (&stepCounters)[3] = raceSpatial.get<std::uint32_t[3], 0x94>(); //009312b4/b8/bc, PE BSS
    std::uint8_t& flag9312fc = raceSpatial.get<std::uint8_t, 0xdc>();
    std::uint8_t& stepSuppressed = raceVehiclePhysics.get<std::uint8_t, 0x8>();
    float previousDeltaTime = 0.01f; //0092a750
    float distanceCoefficient = 20.0f; //0092a75c
    std::int32_t substepCount = 1, stepInterval = 1; //0092a76c/70
    float (&explosionValues)[3] = raceEffects.get<float[3], 0x8>(); //00931728/2c/30, PE BSS
    NativeScoreVector& explosionOffset = raceEffects.get<NativeScoreVector, 0x14>(); //00931734/38/3c, PE BSS
    float& explosionMassScale = raceEffects.get<float, 0x20>(); //00931740, PE BSS
    float delay = 4.99f; //0092a7a0,0x409fae14
    std::uint8_t& enabled = raceEffects.get<std::uint8_t, 0x24>(); //00931744, PE BSS
    NativePhysicalSpatialState spatial;
    GameVehiclePhysicsControls controls;
    GameVehiclePhysicsWorld world;
    GamePhysicsSceneContinuation* continuation = nullptr;
    bool active = false, exitRegistered = false, storageInitialized = false;

    State(GameProcessFoundation& memory, GameVehicleFactory& factoryOwner,
        GameProcessScenePreparation& sceneOwner, NativeGarageState garageState,
        NativeVehicleResetState resetState, NativeScoreVector& camera)
        : foundation(memory), factory(factoryOwner), scene(sceneOwner), garage(garageState), reset(resetState),
          spatial{physicalRoots(garage), garage.spatialDepth, garage.spatialSpan, garage.activeVehicles,
              queuedVehicles, cellSize, factory.state.timestep, physicalMode, timestepSquared}, controls(spatial),
          world({stepCounter, spatialAllocator, garage.sparseVehicles, garage.allVehicles, bounds,
              spatialUpdates, boundsPending, physicalRenderRecords(garage), currentVehicleIndex,
              stepCounters, flag9312fc, stepSuppressed, garage.registeredVehicles, previousDeltaTime,
              distanceCoefficient, substepCount, stepInterval}, spatial, factory.state.physicalClasses, camera) {
        //Values the original CRT initializers write (the cells are shared with lifted original code).
        timestepSquared = squareTimestep(factoryOwner.state.timestep);
        bounds = NativePhysicalIntegerBounds{{0,0,0}, {-1,-1,-1}};
        boundsPending = 1;
    }

    void ReleaseStorage() {
        if (!storageInitialized) return;
        //Reverse the real CRT00489dd8 registrations. Vehicle pointers are
        //borrowed; native players/models must have released physical cars.
        ReleasePhysicalWorldClasses(factory.state.physicalClasses, *foundation.Bridge().Manager2Allocator());
        world.state.vehicles931290.release();
        queuedVehicles.release();
        world.state.stepVehicles.release();
        releaseSpatialRoots(spatial, foundation.Bridge());
        garage.allVehicles.release();
        garage.activeVehicles.release();
        garage.registeredVehicles.release();
        storageInitialized = false;
        LrcLog("[PHYSICS] Native shared World/Controls storage released\n");
    }
};

GameProcessPhysics::GameProcessPhysics(GameProcessFoundation& foundation, GameVehicleFactory& factory,
    GameProcessScenePreparation& scene, NativeGarageState garage, NativeVehicleResetState reset,
    NativeScoreVector& camera)
    : state_(std::make_unique<State>(foundation, factory, scene, garage, reset, camera)) {}
GameProcessPhysics::~GameProcessPhysics() {
    if (activeProcessPhysics == this) activeProcessPhysics = nullptr;
}
void GameProcessPhysics::Activate() {
    auto& state = *state_;
    if (state.active) return;
    if (activeProcessPhysics && activeProcessPhysics != this)
        throw std::logic_error("The canonical process physics owner is already active");
    if (&GameVehicleFactory::Required() != &state.factory ||
        &state.factory.state.groundMeshes != &state.scene.GroundRegistry().meshes ||
        &state.factory.state.groundRevision != &state.scene.GroundRegistry().revision)
        throw std::logic_error("Physics requires the existing Factory and canonical ground storage");
    auto* allocator = state.foundation.Bridge().RequiredScoreAllocator();
    if (state.garage.spatialRoots.count || state.garage.activeVehicles.count ||
        state.garage.sparseVehicles.count || state.garage.allVehicles.count ||
        state.garage.vehicleRecords.count || state.garage.registeredVehicles.count)
        throw std::logic_error("Physical CRT storage must be composed before live vehicles are registered");
    auto capture = [allocator](auto& table) {
        if (!table.allocator) table.allocator = allocator;
        if (table.allocator != allocator) throw std::logic_error("Physical native Tab captured a different allocator");
    };
    capture(state.garage.spatialRoots); capture(state.garage.activeVehicles);
    capture(state.garage.sparseVehicles); capture(state.garage.allVehicles);
    capture(state.garage.vehicleRecords); capture(state.garage.registeredVehicles);
    capture(state.factory.state.physicalClasses); //0048a126..0048a13f
    state.spatialAllocator = allocator;
    state.garage.spatialDepth = 1; state.garage.spatialSpan = 2; //00489f1a/00489f24
    state.queuedVehicles.initialize(allocator);
    state.storageInitialized = true;
    try {
        reserveVehicles(state.world.state.stepVehicles, 1024); //00489fcc..0048a013
        reserveVehicles(state.queuedVehicles, 256); //0048a05a..0048a0a1
        state.controls.Activate();
        state.world.Activate();
        if (!state.exitRegistered) {
            const auto exits = state.foundation.Exits();
            exits.add(exits.context, [](void* context) { static_cast<State*>(context)->ReleaseStorage(); }, &state);
            state.exitRegistered = true;
        }
    } catch (...) {
        state.world.Deactivate(); state.controls.Deactivate(); state.ReleaseStorage();
        throw;
    }
    activeProcessPhysics = this;
    state.active = true;
    LrcLog("[PHYSICS] Native World/Controls composed: shared classes=%p timestep=%p roots=%p camera=%p ground=%p\n",
        &state.factory.state.physicalClasses, &state.factory.state.timestep, &state.spatial.cells,
        &state.world.cameraPosition, &state.scene.GroundRegistry());
}
void GameProcessPhysics::Shutdown() { state_->ReleaseStorage(); }
GameProcessPhysics& GameProcessPhysics::Required() {
    if (!activeProcessPhysics) throw std::logic_error("The canonical process physics owner is not active");
    return *activeProcessPhysics;
}
GameVehiclePhysicsControls& GameProcessPhysics::Controls() noexcept { return state_->controls; }
GameVehiclePhysicsWorld& GameProcessPhysics::World() noexcept { return state_->world; }
NativePhysicalSpatialState& GameProcessPhysics::SpatialState() noexcept { return state_->spatial; }
NativePhysicsConfigurationState GameProcessPhysics::ConfigurationState() noexcept {
    auto& state = *state_;
    return {state.factory.state.physicalClasses, state.physicalMode, state.substepCount, state.gravity, state.cellSize};
}
NativeScoreVector& GameProcessPhysics::Gravity() noexcept { return state_->gravity; }
std::int32_t& GameProcessPhysics::PhysicalMode() noexcept { return state_->physicalMode; }
NativeScenePhysicsSettings GameProcessPhysics::SceneSettings() noexcept {
    auto& state = *state_;
    return {state.explosionValues, state.explosionOffset, state.explosionMassScale, state.delay, state.enabled};
}
bool GameProcessPhysics::LoadConfiguration(const char* filename) {
    foundation::IniReader local;
    const bool loaded = local.LoadFile(filename, state_->foundation.IniFiles()); //00797bd8->00797d20->00798168
    LoadConfiguration(local);
    LrcLog("[PHYSICS_CONFIG] Local file='%s' loaded=%u classes=%d iter=%d dtdiv=%d gravityY=%.9g cellSize=%.9g; lazy='%s' loaded=%u\n",
        filename ? filename : "", loaded ? 1u : 0u, state_->factory.state.physicalClasses.count,
        state_->physicalMode, state_->substepCount, state_->gravity.y, state_->cellSize,
        state_->factory.state.physicsConfigFile, state_->factory.state.physicsConfigLoaded);
    return loaded;
}
void GameProcessPhysics::LoadConfiguration(foundation::IniReader& reader) {
    if (!state_->active || !state_->storageInitialized)
        throw std::logic_error("Physical process storage must be active before0048dbbc");
    LoadPhysicalWorldConfiguration(reader, ConfigurationState(), *state_->foundation.Bridge().Manager2Allocator());
}
bool GameProcessPhysics::LoadDamageConfiguration() {
    foundation::DataBlock damage;
    const bool loaded = LoadGameDataBlockFile(damage, "resources/cars/cardamage.blk"); //00682000
    LoadDamageConfiguration(damage);
    const auto& state = *state_;
    LrcLog("[PHYSICS_DAMAGE] File='resources/cars/cardamage.blk' loaded=%u explosionBlock=%u delays=%.9g/%.9g power=%.9g ek=%.9g rad=%.9g massScale=%.9g\n",
        loaded ? 1u : 0u, damage.GetBlockByName("explosion") ? 1u : 0u,
        state.reset.resetTimer, state.reset.resetTimerLimit, state.explosionValues[0],
        state.explosionValues[1], state.explosionValues[2], state.explosionMassScale);
    return loaded;
}
void GameProcessPhysics::LoadDamageConfiguration(const foundation::DataBlock& damage) {
    auto& state = *state_;
    if (!state.active || !state.storageInitialized)
        throw std::logic_error("Physical process storage must be active before004aa662");
    //004aa676..004aa6ab resets the sole lazy empty009a10e8 before every
    //lookup, including when the supplied DataBlock has an explosion block.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock(); //same009a10e8, Manager2009b6a2c
    const auto* explosion = damage.GetBlockByName("explosion");
    if (!explosion) explosion = &empty;
    state.reset.resetTimer = explosion->GetReal("delay_to_explode", 0.3f);
    state.reset.resetTimerLimit = explosion->GetReal("delay_to_reset", 2.0f);
    const auto point = explosion->GetPoint3("expl_pt", {0,0,2});
    std::memcpy(&state.explosionOffset, &point, sizeof point);
    state.explosionValues[0] = explosion->GetReal("power", 0.0f);
    state.explosionValues[1] = explosion->GetReal("ek", 0.0f);
    state.explosionValues[2] = explosion->GetReal("rad", 0.0f);
    state.explosionMassScale = explosion->GetReal("mass_scale", 0.25f);
}
void GameProcessPhysics::BindSceneContinuation(GamePhysicsSceneContinuation& continuation) noexcept {
    state_->continuation = &continuation;
}
bool GameProcessPhysics::SceneInitializationAvailable() const noexcept {
    return state_->active && state_->storageInitialized && state_->continuation && state_->continuation->Ready();
}
void GameProcessPhysics::InitializeScene(const foundation::IniSection& section) {
    auto& state = *state_;
    if (!state.continuation)
        throw std::logic_error("InitializeScenePhysics004aa5ac requires physical object factory00931860, console00931748 and vehicle controls004aa820");
    if (!SceneInitializationAvailable())
        throw std::logic_error("InitializeScenePhysics004aa5ac requires ready native physical scene00931460 registration and HUD owners before mutation");
    auto& continuation = *state.continuation;
    continuation.RegisterPhysicalObjectFactory(); //004aa5d9, distinct from spectator factory00930720
    (void)LoadConfiguration(sectionString(section, "phys_cfg", "resources/phys.cfg"));
    continuation.RegisterPhysicalConsoleProcessor(); //004aa622
    {
        foundation::IniReader classes;
        classes.LoadFile("resources/objects/classes.cfg", state.foundation.IniFiles());
        continuation.AddPhysicalObjectClasses(classes); //004aa64b
    }
    (void)LoadDamageConfiguration(); //004aa662..004aa77e, before scene delay/use
    state.delay = static_cast<float>(sectionReal(section, "delay", 4.99f));
    state.enabled = sectionBool(section, "use", false) ? 1 : 0;
    continuation.InitializePhysicalControls(state.enabled); //004aa7ba, argument is a byte, not INI
}
void __fastcall InitializeScenePhysics004aa5ac(const foundation::IniSection& section) {
    GameProcessPhysics::Required().InitializeScene(section);
}
}
