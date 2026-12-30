#include "GameCarPlayer.h"
#include "GameCarPlayerPaths.h"
#include "GameRoadSpline.h"
#include "GamePhysicalVector.h"
#include <limits>
#include "GamePlayer.h"
#include "PlayerTab.h"
#include "GamePlayerCar.h"
#include "LadaGameMode.h"
#include "ScoreGameplayContext.h"
#include "scoremods.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/GameLuaStrings.h"
#include <cstring>
#include <stdexcept>
#include <cstdlib>

namespace lrc::game {
void __fastcall UpdateGameCarPlayerSplineProgress(NativeGameCarPlayer*, void*, float); //00468dd4
void __fastcall UpdateGameCarPlayerPathProgress(NativeGameCarPlayer*, void*, float); //00469864

namespace {
GameCarPlayerServices* activeCarPlayer = nullptr;

void __fastcall carPlayerDestroy(NativeScoreModifierOwner* value, void*, std::uint32_t flags) {
    DestroyGameCarPlayer(GameCarPlayerStorage(value), flags);
}
void __fastcall carPlayerPureRelease(NativeScoreModifierOwner*, void*) { _purecall(); }
std::uint32_t __fastcall carPlayerQuery(NativeScoreModifierOwner*, void*, std::uint32_t id) {
    return id == 0x5a845c54u; //004682e4
}
void __fastcall carPlayerUnusedWord(NativeScoreModifierOwner*, void*, std::uint32_t) { }
void __fastcall carPlayerUnusedWords(NativeScoreModifierOwner*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { }
std::uint32_t __fastcall carPlayerInitialize(NativeScoreModifierOwner* value, void*) {
    return InitializeGameCarPlayer(GameCarPlayerStorage(value));
}
void __fastcall carPlayerDeactivate(NativeScoreModifierOwner* value, void*) {
    DeactivateGameCarPlayer(GameCarPlayerStorage(value));
}
std::uint32_t __fastcall carPlayerInitializeScore(NativeScoreModifierOwner* value, void*) {
    return InitializeCarPlayerScore(GameCarPlayerStorage(value));
}
void __fastcall carPlayerAdvance(NativeScoreModifierOwner* value, void*, float delta) {
    AdvanceGameCarPlayer(GameCarPlayerStorage(value), delta);
}
void __fastcall carPlayerRecordEvent(NativeScoreModifierOwner* value, void*, std::uint32_t lap, std::uint32_t) { //0046828c
    for (std::int32_t i = 0; i < lrc_score_players::getActivePlayerCount(); ++i) {
        if (value->player && lrc_score_players::getActivePlayer(i) == value->player) {
            const std::uint8_t event[2] = {static_cast<std::uint8_t>(i), static_cast<std::uint8_t>(lap)};
            ScoreGameplayContext::Required().telemetry.Emit(0x2070616cu, event, 2); //"lap "
        }
    }
}
std::uint32_t __fastcall carPlayerZero(NativeScoreModifierOwner*, void*) { return 0; }
void __fastcall carPlayerFinish(NativeScoreModifierOwner* value, void*) { FinishGameCarPlayer(GameCarPlayerStorage(value)); }
std::int32_t __fastcall carPlayerRoadId(NativeScoreModifierOwner* value, void*) { return GameCarPlayerStorage(value)->roadIndex; }
float __fastcall carPlayerRoadParameter(NativeScoreModifierOwner* owner, void*) {
    return GameCarPlayerStorage(owner)->roadPosition;
}
void __fastcall carPlayerSelectRoad(NativeScoreModifierOwner* value, void*, const NativeScoreVector* point) {
    auto& registry = ScoreGameplayContext::Required().roads.Registry();
    if (registry.roads.count) GameCarPlayerStorage(value)->roadIndex = FindGameCarPlayerNearestRoad(&registry, nullptr, point);
}
template<class T, class F> T method(F value) { return reinterpret_cast<T>(value); }
const NativeGameCarPlayerMethods baseMethods = {
    method<decltype(NativeGameCarPlayerMethods::destroy)>(&carPlayerDestroy),
    method<decltype(NativeGameCarPlayerMethods::release)>(&carPlayerPureRelease),
    method<decltype(NativeGameCarPlayerMethods::advance)>(&carPlayerAdvance),
    method<decltype(NativeGameCarPlayerMethods::query)>(&carPlayerQuery),
    method<decltype(NativeGameCarPlayerMethods::unusedWord)>(&carPlayerUnusedWord),
    method<decltype(NativeGameCarPlayerMethods::unusedWords)>(&carPlayerUnusedWords),
    method<decltype(NativeGameCarPlayerMethods::initialize)>(&carPlayerInitialize),
    method<decltype(NativeGameCarPlayerMethods::deactivate)>(&carPlayerDeactivate),
    method<decltype(NativeGameCarPlayerMethods::initializeScore)>(&carPlayerInitializeScore),
    method<decltype(NativeGameCarPlayerMethods::recordEvent)>(&carPlayerRecordEvent),
    method<decltype(NativeGameCarPlayerMethods::emptyResult)>(&carPlayerZero),
    method<decltype(NativeGameCarPlayerMethods::finish)>(&carPlayerFinish),
    method<decltype(NativeGameCarPlayerMethods::roadId)>(&carPlayerRoadId),
    method<decltype(NativeGameCarPlayerMethods::roadParameter)>(&carPlayerRoadParameter),
    method<decltype(NativeGameCarPlayerMethods::selectRoad)>(&carPlayerSelectRoad)};

//HObject table009c72e0 has only6slots. It is installed during construction
//and after base destruction, exactly as in4680bc/467cc0.
struct CarPlayerHObjectMethods {
    void (__thiscall* destroy)(NativeScoreModifierOwner*, std::uint32_t);
    void (__thiscall* release)(NativeScoreModifierOwner*);
    void (__thiscall* advance)(NativeScoreModifierOwner*, float);
    std::uint32_t (__thiscall* query)(NativeScoreModifierOwner*, std::uint32_t);
    void (__thiscall* unusedWord)(NativeScoreModifierOwner*, std::uint32_t);
    void (__thiscall* unusedWords)(NativeScoreModifierOwner*, std::uint32_t, std::uint32_t, std::uint32_t);
};
void __fastcall hObjectDestroy(NativeScoreModifierOwner* value, void*, std::uint32_t flags) { //00467dd4
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void __fastcall hObjectPureAdvance(NativeScoreModifierOwner*, void*, float) { _purecall(); }
std::uint32_t __fastcall hObjectPureQuery(NativeScoreModifierOwner*, void*, std::uint32_t) { return _purecall(); }
void __fastcall hObjectPureWord(NativeScoreModifierOwner*, void*, std::uint32_t) { _purecall(); }
const CarPlayerHObjectMethods abstractMethods = {
    method<decltype(CarPlayerHObjectMethods::destroy)>(&hObjectDestroy),
    method<decltype(CarPlayerHObjectMethods::release)>(&carPlayerPureRelease),
    method<decltype(CarPlayerHObjectMethods::advance)>(&hObjectPureAdvance),
    method<decltype(CarPlayerHObjectMethods::query)>(&hObjectPureQuery),
    method<decltype(CarPlayerHObjectMethods::unusedWord)>(&hObjectPureWord),
    method<decltype(CarPlayerHObjectMethods::unusedWords)>(&carPlayerUnusedWords)};

int truncateDistance(double distance) {
    return distance >= -2147483648. && distance < 2147483648.
        ? int(distance) : (std::numeric_limits<int>::min)();
}

void initializeProgress(NativeGameCarPlayer& car, float trackLength, float startParameter) {
    const auto length = truncateDistance(trackLength);
    const auto start = truncateDistance(startParameter);
    // Grid positions across the seam belong to the lap before the start.
    double progress = double(car.mainRoadPosition) - start;
    if (length > 0 && progress > start) {
        if (progress - start > 4096.0 * length)
            progress = start + std::fmod(progress - start, length);
        while (progress > start) progress -= length;
    }
    car.progressc4 = car.progress94 = float(progress);
    car.startAfterMidpoint = double(trackLength) * .5 < float(start);
}
}

GameCarPlayerServices::GameCarPlayerServices(NativeGameCarPlayerState state) noexcept : state(state) {}
GameCarPlayerServices::~GameCarPlayerServices() { Deactivate(); }
void GameCarPlayerServices::Activate() {
    if (activeCarPlayer && activeCarPlayer != this) throw std::logic_error("CarPlayer owner already active");
    activeCarPlayer = this;
}
void GameCarPlayerServices::Deactivate() noexcept {
    if (activeCarPlayer == this) {
        activeCarPlayer = nullptr;
    }
}
GameCarPlayerServices& GameCarPlayerServices::Required() {
    if (!activeCarPlayer) throw std::logic_error("CarPlayer owner is not active");
    return *activeCarPlayer;
}
const NativeGameCarPlayerMethods& BaseCarPlayerMethods() { return baseMethods; }

NativeGameCarPlayer* ConstructGameCarPlayer(NativeGameCarPlayer* value, NativeScoreVehicle* vehicle,
    NativeScorePlayer* player, std::uint32_t classWord) { //004680bc
    value->methods = reinterpret_cast<const NativeGameCarPlayerMethods*>(&abstractMethods);
    value->classWord = classWord;
    value->methods = &baseMethods;
    value->vehicle = vehicle;
    value->lateralOffset = 0;
    value->lapCounter = 0;
    value->visitedCheckpoints.initialize(lrc_score_host::scoreAllocator);
    value->checkpointParameters.initialize(lrc_score_host::scoreAllocator);
    try {
        value->checkpointTime = 0;
        value->modifiers = nullptr;
        value->player = player;
        value->roadIndex = 0;
        value->roadPosition = 0;
        value->rating = nullptr;
        value->speedLimit = -1;
        value->fallSpeedTime = 5;
        value->belowLimitTime = 0;
        value->speedLimitDelta = 0;
        value->speedLimitTries = 3;
        value->progressc4 = 0;
        value->startAfterMidpoint = 0;
        value->currentLap = 1;
        value->reverseDistance = 0;
        value->mainRoadPosition = value->progress94 = 0;
        value->roadScanOrigin = {0, 0, 0};
        value->roadScanElapsed = 0;
        value->resetRequested = 1;
        value->scorePaused = 0;
        auto* memory = lrc_score_host::scoreAllocator;
        auto* rating = static_cast<NativeCarPlayerRating*>(memory->methods->allocate(memory, 0x1c));
        if (rating) {
            rating->owner = ScoreCarOwner(value);
            rating->index = -1;
            rating->elapsed = rating->bestLap = 0;
            rating->events = rating->word14 = 0;
            rating->distanceTime = 0;
        }
        value->rating = rating;
        value->limitIncreaseTime = 0;
        value->knockoutCount = 0;
        value->durability = 100;
        value->raceModeScore = 0;
        lrc_score_players::BindLiveCar(player, ScoreCarOwner(value));
        value->roadRange = nullptr;
        value->featuredMode = value->allDevicesAvailable = value->damageDisabled = value->preserved43 = 0;
        *reinterpret_cast<std::uint8_t*>(&value->word44) = 0; //native clears one byte only
        value->path = nullptr;
        value->roadSegment = 0;
        value->pathParameter = 0;
        value->pathDistance = value->furthestPathDistance = 0;
        value->roadSegment = -1;
        value->rankingCounter = 0;
        value->recalcRoadPosRange = 0;
        return value;
    } catch (...) {
        if (value->checkpointParameters.entries) value->checkpointParameters.allocator->methods->release(value->checkpointParameters.allocator, value->checkpointParameters.entries);
        if (value->visitedCheckpoints.entries) value->visitedCheckpoints.allocator->methods->release(value->visitedCheckpoints.allocator, value->visitedCheckpoints.entries);
        value->methods = reinterpret_cast<const NativeGameCarPlayerMethods*>(&abstractMethods);
        throw;
    }
}

void DestroyGameCarPlayer(NativeGameCarPlayer* value, std::uint32_t flags) { //00467cc0/00467dec
    value->methods = &baseMethods;
    struct AbstractLifetime {
        NativeGameCarPlayer* value;
        ~AbstractLifetime() { value->methods = reinterpret_cast<const NativeGameCarPlayerMethods*>(&abstractMethods); }
    };
    struct TableLifetime {
        ScoreNativeTable<float>* value;
        ~TableLifetime() { if (value->entries) value->allocator->methods->release(value->allocator, value->entries); }
    };
    {
        AbstractLifetime abstract{value}; //native unwind state0
        struct ByteTableLifetime {
            ScoreNativeTable<std::uint8_t>* value;
            ~ByteTableLifetime() { if (value->entries) value->allocator->methods->release(value->allocator, value->entries); }
        } first{&value->visitedCheckpoints}; //state1
        TableLifetime second{&value->checkpointParameters}; //state2; released before +48 on normal return and unwind
        if (value->modifiers) { value->modifiers->release(); lrc_score_host::releaseAnyMemory(value->modifiers); }
        if (value->rating) lrc_score_host::releaseAnyMemory(value->rating); //0048dff0,empty destructor
        if (value->player) { value->player->setLiveCar(nullptr); lrc_score_players::rebuildActivePlayers(); }
        if (value->path) ReleaseGameCarPlayerPath(value->path);
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}

NativeScoreVehicle* PhysicalPlayerVehicle(const NativeScorePlayer* player) noexcept { //004f5584
    auto* car = player->liveCar;
    return car ? car->vehicle : nullptr;
}
void CopyGameCarPlayerProgress(NativeScoreModifierOwner* destination,
    const NativeScoreModifierOwner* source) { //0046850c,raw float stores, no reset
    auto* out = GameCarPlayerStorage(destination);
    const auto* in = reinterpret_cast<const NativeGameCarPlayer*>(source);
    out->roadIndex = in->roadIndex;
    std::memcpy(&out->roadPosition, &in->roadPosition, 4);
    out->reverseDistance = in->reverseDistance;
    out->currentLap = in->currentLap;
    std::memcpy(&out->mainRoadPosition, &in->mainRoadPosition, 0x18); //90..a4
    out->knockoutCount = in->knockoutCount;
    std::memcpy(&out->raceModeScore, &in->raceModeScore, 4);
    std::memcpy(&out->durability, &in->durability, 4);
    std::memcpy(&out->speedLimit, &in->speedLimit, 0x18); //ac..c0
    out->lapCounter = in->lapCounter;
    std::memcpy(&out->progressc4, &in->progressc4, 4);
    out->startAfterMidpoint = in->startAfterMidpoint;
    std::memcpy(&out->energyScoreCoefficient, &in->energyScoreCoefficient, 8);
}

std::uint32_t InitializeCarPlayerScore(NativeGameCarPlayer* value) { //0046a01c
    if (!value->modifiers) {
        auto* memory = lrc_score_host::scoreAllocator;
        auto* storage = static_cast<ScoreMods*>(memory->methods->allocate(memory, 0x3c));
        value->modifiers = storage ? storage->initialize(ScoreCarOwner(value), lrc_score_host::defaultAllocator) : nullptr;
    }
    foundation::IniReader reader;
    GameIniFiles files(GameFoundationBridge::Required().Files());
    reader.LoadFileAndSelect("resources/game/score_params.cfg", nullptr, files);
    value->modifiers->load(reader); //native dereferences even a failed manager allocation
    return 1;
}

void DeactivateGameCarPlayer(NativeGameCarPlayer* value) { //0046a0c0
    value->resetRequested = value->scorePaused = 0;
    auto& context = ScoreGameplayContext::Required();
    if (context.races.getCurrentRace() && context.races.getCurrentRace()->mode == 7) {
        auto* paths = GameCarPlayerServices::Required().state.paths;
        value->checkpointTime = paths->timeBonus;
    }
}

std::uint32_t InitializeGameCarPlayer(NativeGameCarPlayer* value) { //0046a104
    foundation::IniReader reader;
    GameIniFiles files(GameFoundationBridge::Required().Files());
    reader.LoadFileAndSelect("resources/game/game_params.cfg", "game", files); //009bc6f4
    value->recalcRoadPosRange = static_cast<float>(ScoreIniReal(reader, "recalcRoadPosRange", 30));
    value->recalculateRoadPosition = 1;
    auto& roads = ScoreGameplayContext::Required().roads;
    if (!roads.Registry().roads.count) {
        value->progress94 = value->progressc4 = value->roadPosition = value->mainRoadPosition = 0;
        if (value->path) UpdateGameCarPlayerPathProgress(value, nullptr, 0);
        else if (roads.Registry().roads.count) UpdateGameCarPlayerSplineProgress(value, nullptr, 0);
    } else {
        const auto position = CarPlayerPosition(value->vehicle);
        value->mainRoadPosition = roads.PositionParameter(position, -1);
        initializeProgress(*value, roads.TrackLength(-1), roads.Registry().startParameter);
        value->roadScanOrigin = position;
    }
    value->roadScanElapsed = 0;
    value->player->finished = 0;
    std::memcpy(&value->energyScoreCoefficient, &value->player->nitroEnergy, 4);
    std::memcpy(&value->energyTimeGrowth, &value->player->nitroIncreaseRate, 4);
    if (auto* race = ScoreGameplayContext::Required().races.getCurrentRace()) {
        std::memcpy(&value->speedLimit, &race->speedLimit, 4);
        std::memcpy(&value->speedLimitDelta, &race->speedLimitDelta, 4);
        std::memcpy(&value->fallSpeedTime, &race->fallSpeedTime, 4);
        value->belowLimitTime = 0;
        value->speedLimitTries = race->speedLimitTries;
        if (!(race->adrenalineScoreMultiplier < 0)) std::memcpy(&value->energyScoreCoefficient, &race->adrenalineScoreMultiplier, 4);
        if (!(race->adrenalineTimeGrowth < 0)) std::memcpy(&value->energyTimeGrowth, &race->adrenalineTimeGrowth, 4);
    }
    value->lapCounter = 0;
    value->featuredMode = 0;
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->startup(mode) == 1) {
        foundation::IniReader settings;
        settings.LoadFileAndSelect("settings.ini", "game", files);
        value->featuredMode = settings.GetBool("featured_mode", value->featuredMode != 0);
    }
    return 1;
}

void FinishGameCarPlayer(NativeGameCarPlayer* value) { //00469d6c
    value->scorePaused = value->resetRequested = 1;
    InvokeGameMenuFunction("updateHudOnPlayerOut"); //009c73d4
    auto* owner = ScoreCarOwner(value);
    if (!(CarPlayerMethods(owner).query(owner, 0x434364ebu) & 0xffu)) {
        const auto* player = value->player;
        const char* name = player ? (player->name.characters && player->name.count > 0 ? player->name.characters : "") : "<unknown>";
        const auto* format = ScoreGameplayContext::Required().localization.Lookup("adr_popup_knockout"); //009c73ec
        GameLuaString text("");
        const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name));
        if (text.value.characters) lrc_score_host::formatString(&text.value, 0x40, format, &argument);
        ShowGameMenuMessage(1, text.CStr());
    }
}

namespace {
NativeScoreRoadRegistry* carPlayerRoadRegistry() { //004566a0
    return &ScoreGameplayContext::Required().roads.Registry();
}
void __fastcall carPlayerModifiersAdvance(ScoreMods* value, void*, float delta) { //004d0648
    value->update(delta);
}
NativeScorePlayer* __fastcall carPlayerActiveAt(std::int32_t index) { return lrc_score_players::getActivePlayer(index); }
std::int32_t carPlayerActiveCount() { return lrc_score_players::getActivePlayerCount(); }
NativeScoreRaceRegistry* carPlayerRaceRegistry() { return &ScoreGameplayContext::Required().races; }
}

void __fastcall AdvanceGameCarPlayerRating(NativeCarPlayerRating*, void*, float);
void __fastcall UpdateGamePlayerMaximumScore(NativeScorePlayer*, void*, float);
static void updateRoadRange(NativeGameCarPlayer& car) {
    const auto contains = [&](const NativeCarPlayerRoadRange& range) {
        return range.roadIndex == car.roadIndex && range.mainStart <= car.mainRoadPosition &&
               car.mainRoadPosition <= range.mainEnd;
    };
    if (car.roadRange && contains(*car.roadRange)) return;
    const auto& ranges = carPlayerRoadRegistry()->field24;
    for (int i = 0; i < ranges.count; ++i) {
        if (contains(ranges.entries[i])) {
            car.roadRange = &ranges.entries[i];
            break;
        }
    }
    // A gap between road segments keeps the previous connection.
}
static void checkMinimumSpeed(NativeGameCarPlayer& car, float dt) {
    auto* vehicle = car.vehicle;
    if (!vehicle || car.speedLimit < 0 || (car.word44 & 0xff)) return;
    if (vehicle->methods->speed(vehicle) >= car.speedLimit) {
        car.belowLimitTime = 0;
        return;
    }
    const double elapsed = double(car.belowLimitTime) + dt;
    car.belowLimitTime = float(elapsed);
    if (elapsed <= car.fallSpeedTime) return;
    if (--car.speedLimitTries > 0) {
        vehicle->speedLimitWarning = 1;
        car.belowLimitTime = 0;
        return;
    }
    car.player->finishTime = GameCarPlayerServices::Required().state.raceElapsed;
    for (int i = 0; i < carPlayerActiveCount(); ++i) {
        auto* rival = carPlayerActiveAt(i);
        if (rival != car.player && rival->liveCar && !rival->liveCar->scorePaused) {
            car.methods->finish(ScoreCarOwner(&car));
            return;
        }
    }
    car.scorePaused = 1;
}
static void advanceCheckpoints(NativeGameCarPlayer& car) {
    if (!car.visitedCheckpoints.count) return;
    auto* paths = CurrentGameCarPlayerPaths();
    if (!paths) return;
    auto* visited = car.visitedCheckpoints.entries;
    for (int i = 0; i < paths->checkpoints.count && i < car.visitedCheckpoints.count; ++i) {
        if (visited[i] || (paths->orderedCheckpoints && i > 0 && !visited[i-1])) continue;
        const auto& gate = paths->checkpoints.entries[i];
        const auto& p = car.vehicle->position;
        if (!InsideCarCheckpoint(gate, p)) continue;
        visited[i] = 1;
        ++car.rankingCounter;
        car.checkpointTime += paths->timeBonus;
    }
}
void AdvanceGameCarPlayer(NativeGameCarPlayer* value, float dt) { //00468874
    auto& car = *value;
    if (!car.vehicle || !car.vehicle->activeInRace || (!carPlayerRoadRegistry()->roads.count && !car.path) ||
        (car.player && car.player->finished)) return;
    if (car.modifiers) carPlayerModifiersAdvance(car.modifiers, nullptr, dt);
    AdvanceGameCarPlayerRating(car.rating, nullptr, dt);
    if (!car.resetRequested) {
        auto* races = carPlayerRaceRegistry();
        auto* group = races->getGroup(races->selectedGroupIndex);
        const auto* race = group ? group->getRace(group->selectedRaceIndex) : nullptr;
        if (race && race->mode == 2) {
            car.limitIncreaseTime += dt;
            if (car.limitIncreaseTime > race->speedLimitIncreaseTime) {
                car.limitIncreaseTime = 0;
                car.speedLimit += car.speedLimitDelta;
            }
        }
        checkMinimumSpeed(car, dt);
    }
    UpdateGamePlayerMaximumScore(car.player, nullptr, dt);
    if (car.resetRequested) return;
    UpdateGameCarPlayerRoad(value, nullptr, dt);
    updateRoadRange(car);
    advanceCheckpoints(car);
    const auto* race = carPlayerRaceRegistry()->getCurrentRace();
    if (race && race->mode == 7) {
        const double remaining = double(car.checkpointTime) - dt;
        car.checkpointTime = float(remaining);
        if (remaining < 0) {
            car.player->finishTime = GameCarPlayerServices::Required().state.raceElapsed;
            car.player->raceStatus = 4;
            car.methods->finish(ScoreCarOwner(value));
        }
    }
    auto* vehicle = car.vehicle;
    if (car.featuredMode && vehicle && (vehicle->methods->command(vehicle, 0x10000001u) & 0xff))
        vehicle->energy = car.player->energyLimit;
}
namespace {
float lateralOffset(const NativeScoreVector& point, const NativeScoreVector& center,
                    const NativeScoreVector& tangent) {
    const auto offset = vehicle_math::Vector(center) - point;
    const double side = offset.z * tangent.x - offset.x * tangent.z;
    const double distance = offset.length();
    return float(side > 0 ? -distance : distance);
}

void recordLap(NativeGameCarPlayer& car, int lap) {
    car.currentLap = lap;
    if (lap <= car.lapCounter) return;
    car.methods->recordEvent(ScoreCarOwner(&car), lap, lap - car.lapCounter);
    car.lapCounter = car.currentLap;
}

void updateMainRoad(NativeGameCarPlayer& car, const NativeScoreSpline& spline,
                    const NativeScoreVector& position, float dt, float interval) {
    const double length = spline.length;
    const double previous = car.mainRoadPosition;
    double radius = (vehicle_math::Vector(car.roadScanOrigin) - position).length() * 1.5 + 1;
    double elapsed = double(car.roadScanElapsed) + dt;
    car.roadScanElapsed = float(elapsed);
    double best = (std::numeric_limits<float>::max)();

    // Periodically reacquire the closest section on the whole course. In
    // between, only scan the distance the vehicle could have travelled.
    if (elapsed > interval) {
        car.roadScanOrigin = position;
        const double step = (std::max)(1.0, std::ceil(length * .002f));
        for (double d = 0; d < length; d += step) {
            const auto sample = LocateRoadSplinePoint(spline, d);
            const auto squared = sample.squaredDistance(position);
            if (squared < best) {
                best = squared;
                car.mainRoadPosition = float(d);
            }
        }
        best = float(best);
        radius = float(radius) + step;
        elapsed = float(elapsed);
        if (interval > 0) {
            if (elapsed > double(interval)*4096)
                elapsed = RoadSampleDistance(elapsed, interval, true);
            while (elapsed > interval) elapsed -= interval;
        } else elapsed = 0;
        car.roadScanElapsed = float(elapsed);
    }

    radius = std::ceil(radius);
    const double center = car.mainRoadPosition;
    const double upper = float(center + radius);
    // Keep the unwrapped candidate until the progress delta has been applied.
    for (double d = center - radius; d < upper && d + 1 > d; ++d) {
        const double distance = RoadSampleDistance(d, length, spline.closed != 0);
        auto sample = LocateRoadSplinePoint(spline, distance);
        sample.t = float(sample.t);
        const auto squared = sample.squaredDistance(position);
        if (squared < best) {
            best = squared;
            car.mainRoadPosition = float(d);
            car.roadScanOrigin = position;
        }
    }

    double delta = car.mainRoadPosition - previous;
    if (delta != 0) {
        if (delta > length * .5) delta -= length;
        else if (delta < -length * .5) delta += length;
        car.reverseDistance = delta < 0 ? float(car.reverseDistance - delta) : 0;
        car.progress94 = float(delta + car.progress94);
    }
    car.mainRoadPosition = float(RoadSampleDistance(car.mainRoadPosition, length, true));
}

void updateBranchRoad(NativeGameCarPlayer& car, const NativeScoreRoadRegistry& roads, float interval) {
    auto* owner = ScoreCarOwner(&car);
    auto* road = roads.getRoad(car.methods->roadId(owner));
    const auto length = truncateDistance(roads.TrackLength(-1));
    if (!road || length <= 0) return;
    const double previous = car.mainRoadPosition;
    const float local = car.methods->roadParameter(owner);
    car.mainRoadPosition = float(ScaleGameRoadParameter(road, nullptr, local) + road->mainStart);
    const double offset = car.mainRoadPosition - previous;
    float delta = float(offset);
    if (offset > length / 2) delta = float(double(delta) - length);
    if (delta < -(length / 2)) delta = float(double(delta) + length);
    car.progress94 = float(double(delta) + car.progress94);
    car.mainRoadPosition = float(RoadSampleDistance(car.mainRoadPosition, length, true));
    car.roadScanElapsed = interval;
}
} // namespace

void __fastcall UpdateGameCarPlayerSplineProgress(NativeGameCarPlayer* value, void*, float dt) {
    auto& car = *value;
    const auto position = CarPlayerPosition(car.vehicle);
    auto& roads = *carPlayerRoadRegistry();
    const auto* spline = roads.findSpline(0);
    if (!spline || !spline->segments || spline->segmentCount <= 0 ||
        !(spline->length > 0) || !std::isfinite(spline->length)) return;
    auto* owner = ScoreCarOwner(value);
    const auto interval = GameCarPlayerServices::Required().state.roadPositionInterval;
    if (car.methods->roadId(owner) == 0) updateMainRoad(car, *spline, position, dt, interval);
    else updateBranchRoad(car, roads, interval);

    int start = truncateDistance(roads.startParameter);
    if (car.startAfterMidpoint && start > 0) start -= truncateDistance(spline->length);
    const double lap = spline->length > 1
        ? 1 + std::floor((double(car.progress94) - start) / spline->length) : 1;
    recordLap(car, truncateDistance(lap));
    if (car.progress94 > car.progressc4) car.progressc4 = car.progress94;

    NativeScoreVector center, tangent;
    const auto parameter = car.methods->roadParameter(owner);
    if (WriteGameRoadFrame(&roads, nullptr, parameter, &center, &tangent, car.methods->roadId(owner)))
        car.lateralOffset = lateralOffset(position, center, tangent);
}

void __fastcall UpdateGameCarPlayerPathProgress(NativeGameCarPlayer* value, void*, float) {
    auto& car = *value;
    const auto position = CarPlayerPosition(car.vehicle);
    auto* path = car.path;
    const double previous = car.pathParameter;
    NativeScoreVector center{}, tangent;
    if (car.recalculateRoadPosition || car.roadSegment < 0) {
        car.roadSegment = FindGameCarPathParameter(path, nullptr, &position, &center, &car.pathParameter);
        car.recalculateRoadPosition = 0;
    } else {
        car.roadSegment = FindGameCarPathParameterInRange(path, nullptr, car.roadSegment, car.pathParameter,
            car.recalcRoadPosRange, &position, &center, &car.pathParameter);
    }
    WriteGameCarPathTangent(path, nullptr, &tangent, car.roadSegment, car.pathParameter);
    car.lateralOffset = lateralOffset(position, center, tangent);

    const double length = path->length;
    const double offset = car.pathParameter - previous;
    float delta = float(offset);
    if (offset > length * .5) delta = float(double(delta) - length);
    else if (delta < -length * .5) delta = float(double(delta) + length);

    const double progress = double(delta) + car.pathDistance;
    car.pathDistance = float(progress);
    if (progress > car.furthestPathDistance) car.furthestPathDistance = float(progress);
    else car.reverseDistance = delta > 0 ? 0 : float(double(car.reverseDistance) - delta);
    recordLap(car, length < 1 ? 1 : truncateDistance(1 + progress / length));
    car.roadPosition = car.mainRoadPosition = car.pathParameter;
    car.progress94 = car.pathDistance;
    car.progressc4 = car.furthestPathDistance;
}

void __fastcall UpdateGameCarPlayerRoad(NativeGameCarPlayer* value, void*, float dt) {
    if (value->path) UpdateGameCarPlayerPathProgress(value, nullptr, dt);
    else if (carPlayerRoadRegistry()->roads.count) UpdateGameCarPlayerSplineProgress(value, nullptr, dt);
}
void __fastcall AdvanceGameCarPlayerRating(NativeCarPlayerRating* rating, void*, float dt) {
    rating->events &= ~3u;
    if (rating->owner->lapCounter != rating->index) {
        rating->index = rating->owner->lapCounter;
        if (!rating->bestLap || rating->elapsed < rating->bestLap) {
            rating->bestLap = rating->elapsed;
            auto& record = GameCarPlayerServices::Required().state.bestLap;
            if (!record || rating->elapsed < record) record = rating->elapsed;
        }
        rating->elapsed = 0;
    }
    rating->elapsed += dt;
}
void __fastcall UpdateGamePlayerMaximumScore(NativeScorePlayer* player, void*, float) {
    const auto& points = player->score->pending;
    const double total = double(points[0]) + points[1] + points[2];
    auto& record = GameCarPlayerServices::Required().state.maximumPlayerScore;
    if (total > record) record = float(total);
}

}
