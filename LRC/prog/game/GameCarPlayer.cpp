#include "GameCarPlayer.h"
#include "GameCarPlayerPaths.h"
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
//The path owner is a separate native resource family. Definitions are in
//GameCarPlayerPaths.cpp, never a cast to the old ai/NewRoad semantic facade.
void __fastcall ReleaseGameCarPlayerPath(NativeScorePath*); //0043d6f4
void __fastcall UpdateGameCarPlayerSplineProgress(NativeGameCarPlayer*, void*, float); //00468dd4
void __fastcall UpdateGameCarPlayerPathProgress(NativeGameCarPlayer*, void*, float); //00469864
std::int32_t __fastcall FindGameCarPlayerNearestRoad(NativeScoreRoadRegistry*, void*, const NativeScoreVector*); //00456d88

namespace {
GameCarPlayerServices* activeCarPlayer = nullptr;
float* carPlayerBestLapWord = nullptr;
float* carPlayerMaximumScoreWord = nullptr;
float* carPlayerRoadIntervalWord = nullptr;
float* carPlayerRaceElapsedWord = nullptr;

void __fastcall carPlayerDestroy(NativeScoreModifierOwner* value, void*, std::uint32_t flags) {
    DestroyGameCarPlayer(GameCarPlayerStorage(value), flags);
}
void __fastcall carPlayerPureRelease(NativeScoreModifierOwner*, void*) { _purecall(); }
std::uint32_t __fastcall carPlayerQuery(NativeScoreModifierOwner*, void*, std::uint32_t id) {
    return id == 0x5a845c54u; //004682e4
}
__declspec(naked) void __fastcall carPlayerUnusedWord(NativeScoreModifierOwner*, void*, std::uint32_t) { __asm { ret 4 } }
__declspec(naked) void __fastcall carPlayerUnusedWords(NativeScoreModifierOwner*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { __asm { ret 0ch } }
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
__declspec(naked) float __fastcall carPlayerRoadParameter(NativeScoreModifierOwner*, void*) {
    __asm {
        fld dword ptr [ecx + 88h]
        ret
    }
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

std::int32_t truncateFloat(float value) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm {
        fld value
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
const float progressZero = 0.0f, progressHalf = 0.5f;
//0046a20a..245/3a3/40a. Register arithmetic destination comes from raw bytes.
void initializeProgressArithmetic(NativeGameCarPlayer* value, std::int32_t progressLength,
    std::int32_t start, float* startFloat) {
    __asm {
        mov edx, value
        fld dword ptr [edx + 90h]
        fild start
        fsub st(1), st(0)
        fld st(1)
        fxch st(1)
        mov eax, startFloat
        fst dword ptr [eax]
        fsubrp st(1), st(0)
        fld progressZero
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jnc storeDirectProgress
        fild progressLength
    wrapInitialProgress:
        fsub st(2), st(0)
        mov eax, startFloat
        fld dword ptr [eax]
        fsub st(0), st(3)
        fcomp st(2)
        fnstsw ax
        sahf
        jc wrapInitialProgress
        fstp st(0)
    storeDirectProgress:
        fstp st(0)
        fstp dword ptr [edx + 94h]
    }
}
}

GameCarPlayerServices::GameCarPlayerServices(NativeGameCarPlayerState state) noexcept : state(state) {}
GameCarPlayerServices::~GameCarPlayerServices() { Deactivate(); }
void GameCarPlayerServices::Activate() {
    if (activeCarPlayer && activeCarPlayer != this) throw std::logic_error("CarPlayer owner already active");
    activeCarPlayer = this;
    carPlayerBestLapWord = &state.bestLap;
    carPlayerMaximumScoreWord = &state.maximumPlayerScore;
    carPlayerRoadIntervalWord = &state.roadPositionInterval;
    carPlayerRaceElapsedWord = &state.raceElapsed;
}
void GameCarPlayerServices::Deactivate() noexcept {
    if (activeCarPlayer == this) {
        activeCarPlayer = nullptr;
        carPlayerBestLapWord = carPlayerMaximumScoreWord = carPlayerRoadIntervalWord = nullptr;
        carPlayerRaceElapsedWord = nullptr;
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
    value->word0c = value->lapCounter = 0;
    value->table48.initialize(lrc_score_host::scoreAllocator);
    value->table58.initialize(lrc_score_host::scoreAllocator);
    try {
        value->word6c = 0;
        value->modifiers = nullptr;
        value->player = player;
        value->roadIndex = 0;
        value->roadPosition = 0;
        value->rating = nullptr;
        value->speedLimit = -1;
        value->fallSpeedTime = 5;
        value->wordb4 = 0;
        value->speedLimitDelta = 0;
        value->speedLimitTries = 3;
        value->progressc4 = 0;
        value->flagc8 = 0;
        value->mode38 = 1;
        value->word8c = 0;
        value->roadPosition90 = value->progress94 = 0;
        value->position98 = {0, 0, 0};
        value->worda4 = 0;
        value->resetRequested = 1;
        value->scorePaused = 0;
        auto* memory = lrc_score_host::scoreAllocator;
        auto* rating = static_cast<NativeCarPlayerRating*>(memory->methods->allocate(memory, 0x1c));
        if (rating) {
            rating->owner = ScoreCarOwner(value);
            rating->index = -1;
            rating->elapsed = rating->bestLap = 0;
            rating->events = rating->word14 = rating->word18 = 0;
        }
        value->rating = rating;
        value->wordc0 = 0;
        value->knockoutCount = 0;
        value->resetElapsed = 100;
        value->raceModeScore = 0;
        lrc_score_players::BindLiveCar(player, ScoreCarOwner(value));
        value->roadRange = nullptr;
        value->featuredMode = value->allDevicesAvailable = value->damageDisabled = value->preserved43 = 0;
        *reinterpret_cast<std::uint8_t*>(&value->word44) = 0; //native clears one byte only
        value->path = nullptr;
        value->roadSegment = 0;
        value->pathParameter = 0;
        value->words30[0] = value->words30[1] = 0;
        value->roadSegment = -1;
        GameCarPlayerServices::Required().state.paths; //0043d018, discarded native getter
        value->rankingCounter = 0;
        value->recalcRoadPosRange = 0;
        return value;
    } catch (...) {
        if (value->table58.entries) value->table58.allocator->methods->release(value->table58.allocator, value->table58.entries);
        if (value->table48.entries) value->table48.allocator->methods->release(value->table48.allocator, value->table48.entries);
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
        ScoreNativeTable<std::uint32_t>* value;
        ~TableLifetime() { if (value->entries) value->allocator->methods->release(value->allocator, value->entries); }
    };
    {
        AbstractLifetime abstract{value}; //native unwind state0
        struct ByteTableLifetime {
            ScoreNativeTable<std::uint8_t>* value;
            ~ByteTableLifetime() { if (value->entries) value->allocator->methods->release(value->allocator, value->entries); }
        } first{&value->table48}; //state1
        TableLifetime second{&value->table58}; //state2; released before +48 on normal return and unwind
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
    out->word8c = in->word8c;
    out->mode38 = in->mode38;
    std::memcpy(&out->roadPosition90, &in->roadPosition90, 0x18); //90..a4
    out->knockoutCount = in->knockoutCount;
    std::memcpy(&out->raceModeScore, &in->raceModeScore, 4);
    std::memcpy(&out->resetElapsed, &in->resetElapsed, 4);
    std::memcpy(&out->speedLimit, &in->speedLimit, 0x18); //ac..c0
    out->lapCounter = in->lapCounter;
    std::memcpy(&out->progressc4, &in->progressc4, 4);
    out->flagc8 = in->flagc8;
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
        std::memcpy(&value->word6c, reinterpret_cast<const std::uint8_t*>(paths) + 0x24, 4);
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
        value->progress94 = value->progressc4 = value->roadPosition = value->roadPosition90 = 0;
        if (value->path) UpdateGameCarPlayerPathProgress(value, nullptr, 0);
        else if (roads.Registry().roads.count) UpdateGameCarPlayerSplineProgress(value, nullptr, 0);
    } else {
        NativeScoreTransform transform;
        value->vehicle->methods->writeTransform(value->vehicle, &transform);
        const NativeScoreVector position = {transform.columns[9], transform.columns[10], transform.columns[11]};
        value->roadPosition90 = roads.PositionParameter(position, -1);
        const auto length = truncateFloat(roads.TrackLength(-1));
        const auto start = truncateFloat(roads.Registry().startParameter); //native reads+3c as float
        float startFloat;
        initializeProgressArithmetic(value, length, start, &startFloat);
        const auto trackLength = roads.TrackLength(-1);
        std::uint32_t crossed;
        __asm {
            fld trackLength
            fmul progressHalf
            fcomp startFloat
            fnstsw ax
            sahf
            mov edx, 1
            jc crossingReady
            xor edx, edx
        crossingReady:
            mov crossed, edx
        }
        value->flagc8 = static_cast<std::uint8_t>(crossed);
        std::memcpy(&value->progressc4, &value->progress94, 4);
        std::memcpy(&value->position98, &position, 12);
    }
    value->worda4 = 0;
    value->player->finished = 0;
    std::memcpy(&value->energyScoreCoefficient, &value->player->nitroEnergy, 4);
    std::memcpy(&value->energyTimeGrowth, &value->player->nitroIncreaseRate, 4);
    if (auto* race = ScoreGameplayContext::Required().races.getCurrentRace()) {
        std::memcpy(&value->speedLimit, &race->speedLimit, 4);
        std::memcpy(&value->speedLimitDelta, &race->speedLimitDelta, 4);
        std::memcpy(&value->fallSpeedTime, &race->fallSpeedTime, 4);
        value->wordb4 = 0;
        value->speedLimitTries = race->speedLimitTries;
        //JA after comparing zero to the incoming float leaves unordered input
        //on the copy branch, as in0046a2e7..307.
        std::uint32_t keepEnergy, keepGrowth;
        __asm {
            mov edx, race
            fld progressZero
            fcom dword ptr [edx]
            fnstsw ax
            sahf
            seta al
            movzx eax, al
            mov keepEnergy, eax
            fcomp dword ptr [edx + 4]
            fnstsw ax
            sahf
            seta al
            movzx eax, al
            mov keepGrowth, eax
        }
        if (!keepEnergy) std::memcpy(&value->energyScoreCoefficient, &race->adrenalineScoreMultiplier, 4);
        if (!keepGrowth) std::memcpy(&value->energyTimeGrowth, &race->adrenalineTimeGrowth, 4);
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
std::int32_t __fastcall carPlayerRoadCount(NativeScoreRoadRegistry* value, void*) { //004566d0
    return value->roads.count;
}
NativeScoreRoad* __fastcall carPlayerGetRoad(NativeScoreRoadRegistry* value, void*, std::int32_t id) { //00456c8c
    return value->getRoad(id);
}
NativeScoreSpline* __fastcall carPlayerFindSpline(NativeScoreRoadRegistry* value, void*, std::int32_t id) { //00458324
    return value->findSpline(id);
}
float __fastcall carPlayerTrackLength(NativeScoreRoadRegistry* value, void*, std::int32_t id) { //00456c1c
    return value->TrackLength(id);
}
void __fastcall carPlayerModifiersAdvance(ScoreMods* value, void*, float delta) { //004d0648
    value->update(delta);
}
__declspec(naked) float carPlayerRaceClock() { //004daba4,liveST0
    __asm {
        mov eax, dword ptr [carPlayerRaceElapsedWord]
        fld dword ptr [eax]
        ret
    }
}
NativeScorePlayer* __fastcall carPlayerActiveAt(std::int32_t index) { return lrc_score_players::getActivePlayer(index); }
std::int32_t carPlayerActiveCount() { return lrc_score_players::getActivePlayerCount(); }
NativeScoreRaceRegistry* carPlayerRaceRegistry() { return &ScoreGameplayContext::Required().races; }
NativeScoreRaceGroup* __fastcall carPlayerRaceGroup(NativeScoreRaceRegistry* value, void*, std::int32_t index) { return value->getGroup(index); }
NativeScoreRace* __fastcall carPlayerGroupRace(NativeScoreRaceGroup* value, void*, std::int32_t index) { return value->getRace(index); }
NativeScoreRace* __fastcall carPlayerCurrentRace(NativeScoreRaceRegistry* value, void*) { return value->getCurrentRace(); }
}

// BEGIN CAR PLAYER SOURCE KERNELS
const std::uint32_t carplayerLiteral_008fa894 = 0x00000000u;
const std::uint32_t carplayerLiteral_008fa898 = 0x3f800000u;
const std::uint64_t carplayerLiteral_008fa848 = 0x3ff8000000000000ull;
const std::uint64_t carplayerLiteral_008fa840 = 0x3ff0000000000000ull;
const std::uint32_t carplayerLiteral_008fa8a0 = 0x7f7fffffu;
const std::uint32_t carplayerLiteral_008fa8a4 = 0x3b03126fu;
const std::uint32_t carplayerLiteral_008fa89c = 0x00000000u;
const std::uint32_t carplayerLiteral_008fa8a8 = 0x3f800000u;
const std::uint32_t carplayerLiteral_008fa8ac = 0xb8d1b717u;
const std::uint32_t carplayerLiteral_008fa8b0 = 0x3f000000u;
const std::uint32_t carplayerLiteral_008fa8b4 = 0x00000000u;
const std::uint32_t carplayerLiteral_008fa8b8 = 0x3f000000u;
const std::uint32_t carplayerLiteral_008fa8bc = 0x3f800000u;
const std::uint32_t carplayerLiteral_008fbcb0 = 0x00000000u;
void __fastcall AdvanceGameCarPlayerBody(NativeGameCarPlayer*, void*, float);
void __fastcall UpdateGameCarPlayerSplineProgress(NativeGameCarPlayer*, void*, float);
void __fastcall UpdateGameCarPlayerPathProgress(NativeGameCarPlayer*, void*, float);
void __fastcall UpdateGameCarPlayerRoad(NativeGameCarPlayer*, void*, float);
void __fastcall AdvanceGameCarPlayerRating(NativeCarPlayerRating*, void*, float);
void __fastcall UpdateGamePlayerMaximumScore(NativeScorePlayer*, void*, float);
__declspec(naked) void __fastcall AdvanceGameCarPlayerBody(NativeGameCarPlayer*, void*, float) { //00468874
    __asm {
    AdvanceGameCarPlayerBody_00468874:
        PUSH edi
    AdvanceGameCarPlayerBody_00468875:
        PUSH esi
    AdvanceGameCarPlayerBody_00468876:
        PUSH ebp
    AdvanceGameCarPlayerBody_00468877:
        PUSH ebx
    AdvanceGameCarPlayerBody_00468878:
        SUB esp, 8
    AdvanceGameCarPlayerBody_0046887b:
        MOV ebx, ecx
    AdvanceGameCarPlayerBody_0046887d:
        MOV eax, dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_00468880:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468882:
        JE AdvanceGameCarPlayerBody_0046888f
    AdvanceGameCarPlayerBody_00468884:
        MOVZX eax, byte ptr [eax + 0x90]
    AdvanceGameCarPlayerBody_0046888b:
        TEST eax, eax
    AdvanceGameCarPlayerBody_0046888d:
        JNE AdvanceGameCarPlayerBody_00468899
    AdvanceGameCarPlayerBody_0046888f:
        ADD esp, 8
    AdvanceGameCarPlayerBody_00468892:
        POP ebx
    AdvanceGameCarPlayerBody_00468893:
        POP ebp
    AdvanceGameCarPlayerBody_00468894:
        POP esi
    AdvanceGameCarPlayerBody_00468895:
        POP edi
    AdvanceGameCarPlayerBody_00468896:
        RET 4
    AdvanceGameCarPlayerBody_00468899:
        CALL carPlayerRoadRegistry
    AdvanceGameCarPlayerBody_0046889e:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_004688a0:
        CALL carPlayerRoadCount
    AdvanceGameCarPlayerBody_004688a5:
        TEST eax, eax
    AdvanceGameCarPlayerBody_004688a7:
        JNE AdvanceGameCarPlayerBody_004688b3
    AdvanceGameCarPlayerBody_004688a9:
        CMP dword ptr [ebx + 0x24], 0
    AdvanceGameCarPlayerBody_004688ad:
        JE AdvanceGameCarPlayerBody_00468cb6
    AdvanceGameCarPlayerBody_004688b3:
        MOV eax, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_004688b9:
        TEST eax, eax
    AdvanceGameCarPlayerBody_004688bb:
        JE AdvanceGameCarPlayerBody_004688c9
    AdvanceGameCarPlayerBody_004688bd:
        MOVZX eax, byte ptr [eax + 0x7c]
    AdvanceGameCarPlayerBody_004688c1:
        TEST eax, eax
    AdvanceGameCarPlayerBody_004688c3:
        JNE AdvanceGameCarPlayerBody_00468cb6
    AdvanceGameCarPlayerBody_004688c9:
        MOV ecx, dword ptr [ebx + 0x7c]
    AdvanceGameCarPlayerBody_004688cc:
        TEST ecx, ecx
    AdvanceGameCarPlayerBody_004688ce:
        JE AdvanceGameCarPlayerBody_004688da
    AdvanceGameCarPlayerBody_004688d0:
        MOV eax, dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_004688d4:
        PUSH eax
    AdvanceGameCarPlayerBody_004688d5:
        CALL carPlayerModifiersAdvance
    AdvanceGameCarPlayerBody_004688da:
        MOV eax, dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_004688de:
        MOV ecx, dword ptr [ebx + 0xa8]
    AdvanceGameCarPlayerBody_004688e4:
        PUSH eax
    AdvanceGameCarPlayerBody_004688e5:
        CALL AdvanceGameCarPlayerRating
    AdvanceGameCarPlayerBody_004688ea:
        MOVZX eax, byte ptr [ebx + 0x10]
    AdvanceGameCarPlayerBody_004688ee:
        TEST eax, eax
    AdvanceGameCarPlayerBody_004688f0:
        JNE AdvanceGameCarPlayerBody_00468945
    AdvanceGameCarPlayerBody_004688f2:
        CALL carPlayerRaceRegistry
    AdvanceGameCarPlayerBody_004688f7:
        PUSH dword ptr [eax + 0x18]
    AdvanceGameCarPlayerBody_004688fa:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_004688fc:
        CALL carPlayerRaceGroup
    AdvanceGameCarPlayerBody_00468901:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468903:
        JE AdvanceGameCarPlayerBody_00468941
    AdvanceGameCarPlayerBody_00468905:
        CALL carPlayerRaceRegistry
    AdvanceGameCarPlayerBody_0046890a:
        PUSH dword ptr [eax + 0x18]
    AdvanceGameCarPlayerBody_0046890d:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_0046890f:
        CALL carPlayerRaceGroup
    AdvanceGameCarPlayerBody_00468914:
        PUSH dword ptr [eax + 0x8c]
    AdvanceGameCarPlayerBody_0046891a:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_0046891c:
        CALL carPlayerGroupRace
    AdvanceGameCarPlayerBody_00468921:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468923:
        JE AdvanceGameCarPlayerBody_0046892d
    AdvanceGameCarPlayerBody_00468925:
        MOV eax, dword ptr [eax + 0xa4]
    AdvanceGameCarPlayerBody_0046892b:
        JMP AdvanceGameCarPlayerBody_00468932
    AdvanceGameCarPlayerBody_0046892d:
        MOV eax, 0xffffffff
    AdvanceGameCarPlayerBody_00468932:
        CMP eax, 2
    AdvanceGameCarPlayerBody_00468935:
        JE AdvanceGameCarPlayerBody_00468cc0
    AdvanceGameCarPlayerBody_0046893b:
        MOVZX eax, byte ptr [ebx + 0x10]
    AdvanceGameCarPlayerBody_0046893f:
        JMP AdvanceGameCarPlayerBody_00468945
    AdvanceGameCarPlayerBody_00468941:
        MOVZX eax, byte ptr [ebx + 0x10]
    AdvanceGameCarPlayerBody_00468945:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468947:
        JNE AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_0046894d:
        MOV ecx, dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_00468950:
        TEST ecx, ecx
    AdvanceGameCarPlayerBody_00468952:
        JE AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_00468958:
        FLD dword ptr [ebx + 0xac]
    AdvanceGameCarPlayerBody_0046895e:
        FCOMP dword ptr [carplayerLiteral_008fa894]
    AdvanceGameCarPlayerBody_00468964:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468966:
        SAHF
    AdvanceGameCarPlayerBody_00468967:
        JB AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_0046896d:
        MOVZX eax, byte ptr [ebx + 0x44]
    AdvanceGameCarPlayerBody_00468971:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468973:
        JNE AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_00468979:
        MOV eax, dword ptr [ecx]
    AdvanceGameCarPlayerBody_0046897b:
        CALL dword ptr [eax + 0x88]
    AdvanceGameCarPlayerBody_00468981:
        FCOMP dword ptr [ebx + 0xac]
    AdvanceGameCarPlayerBody_00468987:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468989:
        SAHF
    AdvanceGameCarPlayerBody_0046898a:
        JB AdvanceGameCarPlayerBody_0046899b
    AdvanceGameCarPlayerBody_0046898c:
        MOV dword ptr [ebx + 0xb4], 0
    AdvanceGameCarPlayerBody_00468996:
        JMP AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_0046899b:
        FLD dword ptr [ebx + 0xb4]
    AdvanceGameCarPlayerBody_004689a1:
        FLD dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_004689a5:
        FADDP st(1), st(0)
    AdvanceGameCarPlayerBody_004689a7:
        FCOM dword ptr [ebx + 0xb0]
    AdvanceGameCarPlayerBody_004689ad:
        FNSTSW ax
    AdvanceGameCarPlayerBody_004689af:
        SAHF
    AdvanceGameCarPlayerBody_004689b0:
        JBE AdvanceGameCarPlayerBody_00468a3f
    AdvanceGameCarPlayerBody_004689b6:
        MOV eax, dword ptr [ebx + 0xbc]
    AdvanceGameCarPlayerBody_004689bc:
        DEC eax
    AdvanceGameCarPlayerBody_004689bd:
        TEST eax, eax
    AdvanceGameCarPlayerBody_004689bf:
        MOV dword ptr [ebx + 0xbc], eax
    AdvanceGameCarPlayerBody_004689c5:
        JLE AdvanceGameCarPlayerBody_004689df
    AdvanceGameCarPlayerBody_004689c7:
        FSTP st(0)
    AdvanceGameCarPlayerBody_004689c9:
        MOV eax, dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_004689cc:
        MOV byte ptr [eax + 0x390], 1
    AdvanceGameCarPlayerBody_004689d3:
        MOV dword ptr [ebx + 0xb4], 0
    AdvanceGameCarPlayerBody_004689dd:
        JMP AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_004689df:
        FSTP dword ptr [ebx + 0xb4]
    AdvanceGameCarPlayerBody_004689e5:
        CALL carPlayerRaceClock
    AdvanceGameCarPlayerBody_004689ea:
        MOV eax, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_004689f0:
        XOR esi, esi
    AdvanceGameCarPlayerBody_004689f2:
        XOR ebp, ebp
    AdvanceGameCarPlayerBody_004689f4:
        FSTP dword ptr [eax + 0x24]
    AdvanceGameCarPlayerBody_004689f7:
        CALL carPlayerActiveCount
    AdvanceGameCarPlayerBody_004689fc:
        TEST eax, eax
    AdvanceGameCarPlayerBody_004689fe:
        JLE AdvanceGameCarPlayerBody_00468a30
    AdvanceGameCarPlayerBody_00468a00:
        MOV ecx, ebp
    AdvanceGameCarPlayerBody_00468a02:
        CALL carPlayerActiveAt
    AdvanceGameCarPlayerBody_00468a07:
        CMP eax, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_00468a0d:
        JE AdvanceGameCarPlayerBody_00468a22
    AdvanceGameCarPlayerBody_00468a0f:
        MOV eax, dword ptr [eax + 0x94]
    AdvanceGameCarPlayerBody_00468a15:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468a17:
        JE AdvanceGameCarPlayerBody_00468a22
    AdvanceGameCarPlayerBody_00468a19:
        MOVZX eax, byte ptr [eax + 0x11]
    AdvanceGameCarPlayerBody_00468a1d:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468a1f:
        JNE AdvanceGameCarPlayerBody_00468a22
    AdvanceGameCarPlayerBody_00468a21:
        INC esi
    AdvanceGameCarPlayerBody_00468a22:
        INC ebp
    AdvanceGameCarPlayerBody_00468a23:
        CALL carPlayerActiveCount
    AdvanceGameCarPlayerBody_00468a28:
        CMP ebp, eax
    AdvanceGameCarPlayerBody_00468a2a:
        JL AdvanceGameCarPlayerBody_00468a00
    AdvanceGameCarPlayerBody_00468a2c:
        TEST esi, esi
    AdvanceGameCarPlayerBody_00468a2e:
        JNE AdvanceGameCarPlayerBody_00468a36
    AdvanceGameCarPlayerBody_00468a30:
        MOV byte ptr [ebx + 0x11], 1
    AdvanceGameCarPlayerBody_00468a34:
        JMP AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_00468a36:
        MOV eax, dword ptr [ebx]
    AdvanceGameCarPlayerBody_00468a38:
        MOV ecx, ebx
    AdvanceGameCarPlayerBody_00468a3a:
        CALL dword ptr [eax + 0x2c]
    AdvanceGameCarPlayerBody_00468a3d:
        JMP AdvanceGameCarPlayerBody_00468a45
    AdvanceGameCarPlayerBody_00468a3f:
        FSTP dword ptr [ebx + 0xb4]
    AdvanceGameCarPlayerBody_00468a45:
        MOV eax, dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_00468a49:
        MOV ecx, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_00468a4f:
        PUSH eax
    AdvanceGameCarPlayerBody_00468a50:
        CALL UpdateGamePlayerMaximumScore
    AdvanceGameCarPlayerBody_00468a55:
        MOVZX eax, byte ptr [ebx + 0x10]
    AdvanceGameCarPlayerBody_00468a59:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468a5b:
        JE AdvanceGameCarPlayerBody_00468a67
    AdvanceGameCarPlayerBody_00468a5d:
        ADD esp, 8
    AdvanceGameCarPlayerBody_00468a60:
        POP ebx
    AdvanceGameCarPlayerBody_00468a61:
        POP ebp
    AdvanceGameCarPlayerBody_00468a62:
        POP esi
    AdvanceGameCarPlayerBody_00468a63:
        POP edi
    AdvanceGameCarPlayerBody_00468a64:
        RET 4
    AdvanceGameCarPlayerBody_00468a67:
        MOV eax, dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_00468a6b:
        MOV ecx, ebx
    AdvanceGameCarPlayerBody_00468a6d:
        PUSH eax
    AdvanceGameCarPlayerBody_00468a6e:
        CALL UpdateGameCarPlayerRoad
    AdvanceGameCarPlayerBody_00468a73:
        MOV ebp, dword ptr [ebx + 0x14]
    AdvanceGameCarPlayerBody_00468a76:
        TEST ebp, ebp
    AdvanceGameCarPlayerBody_00468a78:
        JE AdvanceGameCarPlayerBody_00468a9f
    AdvanceGameCarPlayerBody_00468a7a:
        MOV eax, dword ptr [ebp]
    AdvanceGameCarPlayerBody_00468a7d:
        CMP eax, dword ptr [ebx + 0x84]
    AdvanceGameCarPlayerBody_00468a83:
        JNE AdvanceGameCarPlayerBody_00468a9f
    AdvanceGameCarPlayerBody_00468a85:
        FLD dword ptr [ebx + 0x90]
    AdvanceGameCarPlayerBody_00468a8b:
        FCOM dword ptr [ebp + 4]
    AdvanceGameCarPlayerBody_00468a8e:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468a90:
        SAHF
    AdvanceGameCarPlayerBody_00468a91:
        JB AdvanceGameCarPlayerBody_00468d87
    AdvanceGameCarPlayerBody_00468a97:
        FCOMP dword ptr [ebp + 8]
    AdvanceGameCarPlayerBody_00468a9a:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468a9c:
        SAHF
    AdvanceGameCarPlayerBody_00468a9d:
        JBE AdvanceGameCarPlayerBody_00468b16
    AdvanceGameCarPlayerBody_00468a9f:
        MOV dword ptr [ebx + 0x14], 0
    AdvanceGameCarPlayerBody_00468aa6:
        CALL carPlayerRoadRegistry
    AdvanceGameCarPlayerBody_00468aab:
        MOV edx, eax
    AdvanceGameCarPlayerBody_00468aad:
        XOR eax, eax
    AdvanceGameCarPlayerBody_00468aaf:
        MOV edi, dword ptr [edx + 0x28]
    AdvanceGameCarPlayerBody_00468ab2:
        TEST edi, edi
    AdvanceGameCarPlayerBody_00468ab4:
        JLE AdvanceGameCarPlayerBody_00468d7f
    AdvanceGameCarPlayerBody_00468aba:
        MOV esi, dword ptr [edx + 0x2c]
    AdvanceGameCarPlayerBody_00468abd:
        MOV ecx, dword ptr [ebx + 0x84]
    AdvanceGameCarPlayerBody_00468ac3:
        LEA edx, [eax + eax]
    AdvanceGameCarPlayerBody_00468ac6:
        ADD edx, edx
    AdvanceGameCarPlayerBody_00468ac8:
        LEA edx, [edx + edx*8]
    AdvanceGameCarPlayerBody_00468acb:
        MOV dword ptr [esp], ebp
    AdvanceGameCarPlayerBody_00468ace:
        MOV ebp, eax
    AdvanceGameCarPlayerBody_00468ad0:
        MOV dword ptr [esp + 4], ebx
    AdvanceGameCarPlayerBody_00468ad4:
        LEA ebx, [esi + edx]
    AdvanceGameCarPlayerBody_00468ad7:
        CMP ecx, dword ptr [ebx]
    AdvanceGameCarPlayerBody_00468ad9:
        JNE AdvanceGameCarPlayerBody_00468afd
    AdvanceGameCarPlayerBody_00468adb:
        MOV eax, dword ptr [esp + 4]
    AdvanceGameCarPlayerBody_00468adf:
        FLD dword ptr [eax + 0x90]
    AdvanceGameCarPlayerBody_00468ae5:
        FCOM dword ptr [ebx + 4]
    AdvanceGameCarPlayerBody_00468ae8:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468aea:
        SAHF
    AdvanceGameCarPlayerBody_00468aeb:
        JB AdvanceGameCarPlayerBody_00468d8e
    AdvanceGameCarPlayerBody_00468af1:
        FCOMP dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_00468af4:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468af6:
        SAHF
    AdvanceGameCarPlayerBody_00468af7:
        JBE AdvanceGameCarPlayerBody_00468d2c
    AdvanceGameCarPlayerBody_00468afd:
        ADD edx, 0x24
    AdvanceGameCarPlayerBody_00468b00:
        INC ebp
    AdvanceGameCarPlayerBody_00468b01:
        CMP ebp, edi
    AdvanceGameCarPlayerBody_00468b03:
        JL AdvanceGameCarPlayerBody_00468ad4
    AdvanceGameCarPlayerBody_00468b05:
        MOV ebp, dword ptr [esp]
    AdvanceGameCarPlayerBody_00468b08:
        MOV ebx, dword ptr [esp + 4]
    AdvanceGameCarPlayerBody_00468b0c:
        MOV eax, dword ptr [ebx + 0x14]
    AdvanceGameCarPlayerBody_00468b0f:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468b11:
        JNE AdvanceGameCarPlayerBody_00468b16
    AdvanceGameCarPlayerBody_00468b13:
        MOV dword ptr [ebx + 0x14], ebp
    AdvanceGameCarPlayerBody_00468b16:
        CMP dword ptr [ebx + 0x4c], 0
    AdvanceGameCarPlayerBody_00468b1a:
        JE AdvanceGameCarPlayerBody_00468c5c
    AdvanceGameCarPlayerBody_00468b20:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468b25:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468b27:
        JE AdvanceGameCarPlayerBody_00468c5c
    AdvanceGameCarPlayerBody_00468b2d:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468b32:
        XOR esi, esi
    AdvanceGameCarPlayerBody_00468b34:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468b39:
        CMP dword ptr [eax + 0x14], 0
    AdvanceGameCarPlayerBody_00468b3d:
        JLE AdvanceGameCarPlayerBody_00468c5c
    AdvanceGameCarPlayerBody_00468b43:
        MOV eax, dword ptr [ebx + 0x50]
    AdvanceGameCarPlayerBody_00468b46:
        MOVZX edx, byte ptr [esi + eax]
    AdvanceGameCarPlayerBody_00468b4a:
        TEST edx, edx
    AdvanceGameCarPlayerBody_00468b4c:
        JNE AdvanceGameCarPlayerBody_00468c4d
    AdvanceGameCarPlayerBody_00468b52:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468b57:
        LEA edx, [esi + esi*4]
    AdvanceGameCarPlayerBody_00468b5a:
        ADD edx, edx
    AdvanceGameCarPlayerBody_00468b5c:
        ADD edx, edx
    AdvanceGameCarPlayerBody_00468b5e:
        SUB edx, esi
    AdvanceGameCarPlayerBody_00468b60:
        MOV edi, dword ptr [eax + 0x18]
    AdvanceGameCarPlayerBody_00468b63:
        MOV ebp, dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_00468b66:
        FLD dword ptr [ebp + 0x180]
    AdvanceGameCarPlayerBody_00468b6c:
        FSUB dword ptr [edi + edx*8 + 0x24]
    AdvanceGameCarPlayerBody_00468b70:
        FLD dword ptr [ebp + 0x184]
    AdvanceGameCarPlayerBody_00468b76:
        FSUB dword ptr [edi + edx*8 + 0x28]
    AdvanceGameCarPlayerBody_00468b7a:
        FLD dword ptr [ebp + 0x188]
    AdvanceGameCarPlayerBody_00468b80:
        FSUB dword ptr [edi + edx*8 + 0x2c]
    AdvanceGameCarPlayerBody_00468b84:
        FLD dword ptr [edi + edx*8 + 0x54]
    AdvanceGameCarPlayerBody_00468b88:
        FMUL st(0), st(3)
    AdvanceGameCarPlayerBody_00468b8a:
        FLD dword ptr [edi + edx*8 + 0x58]
    AdvanceGameCarPlayerBody_00468b8e:
        FMUL st(0), st(3)
    AdvanceGameCarPlayerBody_00468b90:
        FADDP st(1), st(0)
    AdvanceGameCarPlayerBody_00468b92:
        FLD dword ptr [edi + edx*8 + 0x5c]
    AdvanceGameCarPlayerBody_00468b96:
        FMUL st(0), st(2)
    AdvanceGameCarPlayerBody_00468b98:
        FADDP st(1), st(0)
    AdvanceGameCarPlayerBody_00468b9a:
        FLD dword ptr [carplayerLiteral_008fa894]
    AdvanceGameCarPlayerBody_00468ba0:
        FCOM st(1)
    AdvanceGameCarPlayerBody_00468ba2:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468ba4:
        SAHF
    AdvanceGameCarPlayerBody_00468ba5:
        JBE AdvanceGameCarPlayerBody_00468bab
    AdvanceGameCarPlayerBody_00468ba7:
        FSTP st(1)
    AdvanceGameCarPlayerBody_00468ba9:
        JMP AdvanceGameCarPlayerBody_00468bc0
    AdvanceGameCarPlayerBody_00468bab:
        FSTP st(0)
    AdvanceGameCarPlayerBody_00468bad:
        FLD dword ptr [carplayerLiteral_008fa898]
    AdvanceGameCarPlayerBody_00468bb3:
        FCOM st(1)
    AdvanceGameCarPlayerBody_00468bb5:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468bb7:
        SAHF
    AdvanceGameCarPlayerBody_00468bb8:
        FXCH st(1)
    AdvanceGameCarPlayerBody_00468bba:
        JB AdvanceGameCarPlayerBody_00468bbe
    AdvanceGameCarPlayerBody_00468bbc:
        FST st(1)
    AdvanceGameCarPlayerBody_00468bbe:
        FSTP st(0)
    AdvanceGameCarPlayerBody_00468bc0:
        FLD dword ptr [edi + edx*8 + 0x3c]
    AdvanceGameCarPlayerBody_00468bc4:
        FMUL st(0), st(1)
    AdvanceGameCarPlayerBody_00468bc6:
        FSUBP st(4), st(0)
    AdvanceGameCarPlayerBody_00468bc8:
        FLD dword ptr [edi + edx*8 + 0x40]
    AdvanceGameCarPlayerBody_00468bcc:
        FMUL st(0), st(1)
    AdvanceGameCarPlayerBody_00468bce:
        FSUBP st(3), st(0)
    AdvanceGameCarPlayerBody_00468bd0:
        FLD dword ptr [edi + edx*8 + 0x44]
    AdvanceGameCarPlayerBody_00468bd4:
        FMULP st(1), st(0)
    AdvanceGameCarPlayerBody_00468bd6:
        FSUBP st(1), st(0)
    AdvanceGameCarPlayerBody_00468bd8:
        FXCH st(2)
    AdvanceGameCarPlayerBody_00468bda:
        FMUL st(0), st(0)
    AdvanceGameCarPlayerBody_00468bdc:
        FXCH st(1)
    AdvanceGameCarPlayerBody_00468bde:
        FMUL st(0), st(0)
    AdvanceGameCarPlayerBody_00468be0:
        FADDP st(1), st(0)
    AdvanceGameCarPlayerBody_00468be2:
        FXCH st(1)
    AdvanceGameCarPlayerBody_00468be4:
        FMUL st(0), st(0)
    AdvanceGameCarPlayerBody_00468be6:
        FADDP st(1), st(0)
    AdvanceGameCarPlayerBody_00468be8:
        XOR ebp, ebp
    AdvanceGameCarPlayerBody_00468bea:
        FCOMP dword ptr [edi + edx*8 + 0x64]
    AdvanceGameCarPlayerBody_00468bee:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468bf0:
        SAHF
    AdvanceGameCarPlayerBody_00468bf1:
        MOV edx, 1
    AdvanceGameCarPlayerBody_00468bf6:
        JBE AdvanceGameCarPlayerBody_00468bfa
    AdvanceGameCarPlayerBody_00468bf8:
        MOV edx, ebp
    AdvanceGameCarPlayerBody_00468bfa:
        MOVZX edx, dl
    AdvanceGameCarPlayerBody_00468bfd:
        TEST edx, edx
    AdvanceGameCarPlayerBody_00468bff:
        JE AdvanceGameCarPlayerBody_00468c4d
    AdvanceGameCarPlayerBody_00468c01:
        CALL carPlayerRaceRegistry
    AdvanceGameCarPlayerBody_00468c06:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_00468c08:
        CALL carPlayerCurrentRace
    AdvanceGameCarPlayerBody_00468c0d:
        MOV ebp, 1
    AdvanceGameCarPlayerBody_00468c12:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468c17:
        MOVZX eax, byte ptr [eax + 0x20]
    AdvanceGameCarPlayerBody_00468c1b:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468c1d:
        JE AdvanceGameCarPlayerBody_00468c31
    AdvanceGameCarPlayerBody_00468c1f:
        TEST esi, esi
    AdvanceGameCarPlayerBody_00468c21:
        JLE AdvanceGameCarPlayerBody_00468c31
    AdvanceGameCarPlayerBody_00468c23:
        MOV eax, dword ptr [ebx + 0x50]
    AdvanceGameCarPlayerBody_00468c26:
        MOVZX edx, byte ptr [esi + eax - 1]
    AdvanceGameCarPlayerBody_00468c2b:
        TEST edx, edx
    AdvanceGameCarPlayerBody_00468c2d:
        JNE AdvanceGameCarPlayerBody_00468c31
    AdvanceGameCarPlayerBody_00468c2f:
        XOR ebp, ebp
    AdvanceGameCarPlayerBody_00468c31:
        TEST ebp, ebp
    AdvanceGameCarPlayerBody_00468c33:
        JE AdvanceGameCarPlayerBody_00468c4d
    AdvanceGameCarPlayerBody_00468c35:
        MOV eax, dword ptr [ebx + 0x50]
    AdvanceGameCarPlayerBody_00468c38:
        MOV byte ptr [esi + eax], 1
    AdvanceGameCarPlayerBody_00468c3c:
        INC dword ptr [ebx + 0x68]
    AdvanceGameCarPlayerBody_00468c3f:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468c44:
        FLD dword ptr [eax + 0x24]
    AdvanceGameCarPlayerBody_00468c47:
        FADD dword ptr [ebx + 0x6c]
    AdvanceGameCarPlayerBody_00468c4a:
        FSTP dword ptr [ebx + 0x6c]
    AdvanceGameCarPlayerBody_00468c4d:
        INC esi
    AdvanceGameCarPlayerBody_00468c4e:
        CALL CurrentGameCarPlayerPaths
    AdvanceGameCarPlayerBody_00468c53:
        CMP esi, dword ptr [eax + 0x14]
    AdvanceGameCarPlayerBody_00468c56:
        JL AdvanceGameCarPlayerBody_00468b43
    AdvanceGameCarPlayerBody_00468c5c:
        CALL carPlayerRaceRegistry
    AdvanceGameCarPlayerBody_00468c61:
        MOV ebp, eax
    AdvanceGameCarPlayerBody_00468c63:
        MOV ecx, ebp
    AdvanceGameCarPlayerBody_00468c65:
        CALL carPlayerCurrentRace
    AdvanceGameCarPlayerBody_00468c6a:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468c6c:
        JE AdvanceGameCarPlayerBody_00468c84
    AdvanceGameCarPlayerBody_00468c6e:
        MOV ecx, ebp
    AdvanceGameCarPlayerBody_00468c70:
        CALL carPlayerCurrentRace
    AdvanceGameCarPlayerBody_00468c75:
        MOV eax, dword ptr [eax + 0xa4]
    AdvanceGameCarPlayerBody_00468c7b:
        CMP eax, 7
    AdvanceGameCarPlayerBody_00468c7e:
        JE AdvanceGameCarPlayerBody_00468d3d
    AdvanceGameCarPlayerBody_00468c84:
        MOVZX eax, byte ptr [ebx + 0x40]
    AdvanceGameCarPlayerBody_00468c88:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468c8a:
        JE AdvanceGameCarPlayerBody_00468cb6
    AdvanceGameCarPlayerBody_00468c8c:
        MOV ecx, dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_00468c8f:
        TEST ecx, ecx
    AdvanceGameCarPlayerBody_00468c91:
        JE AdvanceGameCarPlayerBody_00468cb6
    AdvanceGameCarPlayerBody_00468c93:
        MOV eax, dword ptr [ecx]
    AdvanceGameCarPlayerBody_00468c95:
        PUSH 0x10000001
    AdvanceGameCarPlayerBody_00468c9a:
        CALL dword ptr [eax + 0x78]
    AdvanceGameCarPlayerBody_00468c9d:
        MOVZX eax, al
    AdvanceGameCarPlayerBody_00468ca0:
        TEST eax, eax
    AdvanceGameCarPlayerBody_00468ca2:
        JE AdvanceGameCarPlayerBody_00468cb6
    AdvanceGameCarPlayerBody_00468ca4:
        MOV eax, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_00468caa:
        MOV ecx, dword ptr [ebx + 8]
    AdvanceGameCarPlayerBody_00468cad:
        MOV edx, dword ptr [eax + 0x48]
    AdvanceGameCarPlayerBody_00468cb0:
        MOV dword ptr [ecx + 0x610], edx
    AdvanceGameCarPlayerBody_00468cb6:
        ADD esp, 8
    AdvanceGameCarPlayerBody_00468cb9:
        POP ebx
    AdvanceGameCarPlayerBody_00468cba:
        POP ebp
    AdvanceGameCarPlayerBody_00468cbb:
        POP esi
    AdvanceGameCarPlayerBody_00468cbc:
        POP edi
    AdvanceGameCarPlayerBody_00468cbd:
        RET 4
    AdvanceGameCarPlayerBody_00468cc0:
        FLD dword ptr [ebx + 0xc0]
    AdvanceGameCarPlayerBody_00468cc6:
        FLD dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_00468cca:
        FADDP st(1), st(0)
    AdvanceGameCarPlayerBody_00468ccc:
        FSTP dword ptr [ebx + 0xc0]
    AdvanceGameCarPlayerBody_00468cd2:
        CALL carPlayerRaceRegistry
    AdvanceGameCarPlayerBody_00468cd7:
        PUSH dword ptr [eax + 0x18]
    AdvanceGameCarPlayerBody_00468cda:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_00468cdc:
        CALL carPlayerRaceGroup
    AdvanceGameCarPlayerBody_00468ce1:
        PUSH dword ptr [eax + 0x8c]
    AdvanceGameCarPlayerBody_00468ce7:
        MOV ecx, eax
    AdvanceGameCarPlayerBody_00468ce9:
        CALL carPlayerGroupRace
    AdvanceGameCarPlayerBody_00468cee:
        MOV edx, eax
    AdvanceGameCarPlayerBody_00468cf0:
        FLD dword ptr [ebx + 0xc0]
    AdvanceGameCarPlayerBody_00468cf6:
        FCOMP dword ptr [edx + 0x78]
    AdvanceGameCarPlayerBody_00468cf9:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468cfb:
        SAHF
    AdvanceGameCarPlayerBody_00468cfc:
        JBE AdvanceGameCarPlayerBody_00468d23
    AdvanceGameCarPlayerBody_00468cfe:
        MOV dword ptr [ebx + 0xc0], 0
    AdvanceGameCarPlayerBody_00468d08:
        MOVZX eax, byte ptr [ebx + 0x10]
    AdvanceGameCarPlayerBody_00468d0c:
        FLD dword ptr [ebx + 0xac]
    AdvanceGameCarPlayerBody_00468d12:
        FADD dword ptr [ebx + 0xb8]
    AdvanceGameCarPlayerBody_00468d18:
        FSTP dword ptr [ebx + 0xac]
    AdvanceGameCarPlayerBody_00468d1e:
        JMP AdvanceGameCarPlayerBody_00468945
    AdvanceGameCarPlayerBody_00468d23:
        MOVZX eax, byte ptr [ebx + 0x10]
    AdvanceGameCarPlayerBody_00468d27:
        JMP AdvanceGameCarPlayerBody_00468945
    AdvanceGameCarPlayerBody_00468d2c:
        MOV eax, ebx
    AdvanceGameCarPlayerBody_00468d2e:
        MOV ebp, dword ptr [esp]
    AdvanceGameCarPlayerBody_00468d31:
        MOV ebx, dword ptr [esp + 4]
    AdvanceGameCarPlayerBody_00468d35:
        MOV dword ptr [ebx + 0x14], eax
    AdvanceGameCarPlayerBody_00468d38:
        JMP AdvanceGameCarPlayerBody_00468b0f
    AdvanceGameCarPlayerBody_00468d3d:
        FLD dword ptr [ebx + 0x6c]
    AdvanceGameCarPlayerBody_00468d40:
        FLD dword ptr [esp + 0x1c]
    AdvanceGameCarPlayerBody_00468d44:
        FSUBP st(1), st(0)
    AdvanceGameCarPlayerBody_00468d46:
        FST dword ptr [ebx + 0x6c]
    AdvanceGameCarPlayerBody_00468d49:
        FCOMP dword ptr [carplayerLiteral_008fa894]
    AdvanceGameCarPlayerBody_00468d4f:
        FNSTSW ax
    AdvanceGameCarPlayerBody_00468d51:
        SAHF
    AdvanceGameCarPlayerBody_00468d52:
        JAE AdvanceGameCarPlayerBody_00468c84
    AdvanceGameCarPlayerBody_00468d58:
        CALL carPlayerRaceClock
    AdvanceGameCarPlayerBody_00468d5d:
        MOV eax, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_00468d63:
        MOV ecx, ebx
    AdvanceGameCarPlayerBody_00468d65:
        FSTP dword ptr [eax + 0x24]
    AdvanceGameCarPlayerBody_00468d68:
        MOV edx, dword ptr [ebx + 0x80]
    AdvanceGameCarPlayerBody_00468d6e:
        MOV dword ptr [edx + 0x2c], 4
    AdvanceGameCarPlayerBody_00468d75:
        MOV ebp, dword ptr [ebx]
    AdvanceGameCarPlayerBody_00468d77:
        CALL dword ptr [ebp + 0x2c]
    AdvanceGameCarPlayerBody_00468d7a:
        JMP AdvanceGameCarPlayerBody_00468c84
    AdvanceGameCarPlayerBody_00468d7f:
        MOV eax, dword ptr [ebx + 0x14]
    AdvanceGameCarPlayerBody_00468d82:
        JMP AdvanceGameCarPlayerBody_00468b0f
    AdvanceGameCarPlayerBody_00468d87:
        FSTP st(0)
    AdvanceGameCarPlayerBody_00468d89:
        JMP AdvanceGameCarPlayerBody_00468a9f
    AdvanceGameCarPlayerBody_00468d8e:
        FSTP st(0)
    AdvanceGameCarPlayerBody_00468d90:
        JMP AdvanceGameCarPlayerBody_00468afd
    }
}
__declspec(naked) void __fastcall UpdateGameCarPlayerSplineProgress(NativeGameCarPlayer*, void*, float) { //00468dd4
    __asm {
    UpdateGameCarPlayerSplineProgress_00468dd4:
        PUSH edi
    UpdateGameCarPlayerSplineProgress_00468dd5:
        PUSH esi
    UpdateGameCarPlayerSplineProgress_00468dd6:
        PUSH ebp
    UpdateGameCarPlayerSplineProgress_00468dd7:
        PUSH ebx
    UpdateGameCarPlayerSplineProgress_00468dd8:
        SUB esp, 0xa8
    UpdateGameCarPlayerSplineProgress_00468dde:
        MOV ebp, ecx
    UpdateGameCarPlayerSplineProgress_00468de0:
        MOV ecx, dword ptr [ebp + 8]
    UpdateGameCarPlayerSplineProgress_00468de3:
        MOV edx, dword ptr [ecx]
    UpdateGameCarPlayerSplineProgress_00468de5:
        LEA eax, [esp + 0x5c]
    UpdateGameCarPlayerSplineProgress_00468de9:
        PUSH eax
    UpdateGameCarPlayerSplineProgress_00468dea:
        CALL dword ptr [edx]
    UpdateGameCarPlayerSplineProgress_00468dec:
        FLD dword ptr [esp + 0x80]
    UpdateGameCarPlayerSplineProgress_00468df3:
        MOV edi, dword ptr [esp + 0x80]
    UpdateGameCarPlayerSplineProgress_00468dfa:
        MOV esi, dword ptr [esp + 0x84]
    UpdateGameCarPlayerSplineProgress_00468e01:
        FSTP dword ptr [esp + 0x48]
    UpdateGameCarPlayerSplineProgress_00468e05:
        MOV eax, dword ptr [esp + 0x88]
    UpdateGameCarPlayerSplineProgress_00468e0c:
        FLD dword ptr [esp + 0x84]
    UpdateGameCarPlayerSplineProgress_00468e13:
        FSTP dword ptr [esp + 0x44]
    UpdateGameCarPlayerSplineProgress_00468e17:
        FLD dword ptr [esp + 0x88]
    UpdateGameCarPlayerSplineProgress_00468e1e:
        FSTP dword ptr [esp + 0x4c]
    UpdateGameCarPlayerSplineProgress_00468e22:
        MOV dword ptr [esp + 0x2c], eax
    UpdateGameCarPlayerSplineProgress_00468e26:
        CALL carPlayerRoadRegistry
    UpdateGameCarPlayerSplineProgress_00468e2b:
        PUSH 0
    UpdateGameCarPlayerSplineProgress_00468e2d:
        MOV ecx, eax
    UpdateGameCarPlayerSplineProgress_00468e2f:
        CALL carPlayerFindSpline
    UpdateGameCarPlayerSplineProgress_00468e34:
        MOV ebx, eax
    UpdateGameCarPlayerSplineProgress_00468e36:
        MOV edx, dword ptr [ebp]
    UpdateGameCarPlayerSplineProgress_00468e39:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_00468e3b:
        CALL dword ptr [edx + 0x30]
    UpdateGameCarPlayerSplineProgress_00468e3e:
        TEST eax, eax
    UpdateGameCarPlayerSplineProgress_00468e40:
        JNE UpdateGameCarPlayerSplineProgress_00469412
    UpdateGameCarPlayerSplineProgress_00468e46:
        FLD dword ptr [ebp + 0x98]
    UpdateGameCarPlayerSplineProgress_00468e4c:
        FSUB dword ptr [esp + 0x48]
    UpdateGameCarPlayerSplineProgress_00468e50:
        FLD dword ptr [ebp + 0x9c]
    UpdateGameCarPlayerSplineProgress_00468e56:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468e58:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_00468e5a:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468e5c:
        FSUB dword ptr [esp + 0x44]
    UpdateGameCarPlayerSplineProgress_00468e60:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_00468e62:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_00468e64:
        FLD dword ptr [ebp + 0xa0]
    UpdateGameCarPlayerSplineProgress_00468e6a:
        FSUB dword ptr [esp + 0x4c]
    UpdateGameCarPlayerSplineProgress_00468e6e:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_00468e70:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_00468e72:
        FSQRT
    UpdateGameCarPlayerSplineProgress_00468e74:
        FMUL qword ptr [carplayerLiteral_008fa848]
    UpdateGameCarPlayerSplineProgress_00468e7a:
        FADD qword ptr [carplayerLiteral_008fa840]
    UpdateGameCarPlayerSplineProgress_00468e80:
        FLD dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_00468e86:
        FLD st(0)
    UpdateGameCarPlayerSplineProgress_00468e88:
        FLD dword ptr [ebp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00468e8e:
        FADD dword ptr [esp + 0xbc]
    UpdateGameCarPlayerSplineProgress_00468e95:
        FST dword ptr [ebp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00468e9b:
        FLD dword ptr [carplayerLiteral_008fa8a0]
    UpdateGameCarPlayerSplineProgress_00468ea1:
        FSTP dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_00468ea5:
        PUSH edx
        MOV edx, dword ptr [carPlayerRoadIntervalWord]
        FLD dword ptr [edx]
        POP edx
    UpdateGameCarPlayerSplineProgress_00468eab:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00468ead:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00468eaf:
        SAHF
    UpdateGameCarPlayerSplineProgress_00468eb0:
        JAE UpdateGameCarPlayerSplineProgress_0046914c
    UpdateGameCarPlayerSplineProgress_00468eb6:
        MOV dword ptr [ebp + 0x98], edi
    UpdateGameCarPlayerSplineProgress_00468ebc:
        MOV edx, dword ptr [esp + 0x2c]
    UpdateGameCarPlayerSplineProgress_00468ec0:
        MOV dword ptr [ebp + 0x9c], esi
    UpdateGameCarPlayerSplineProgress_00468ec6:
        MOV dword ptr [ebp + 0xa0], edx
    UpdateGameCarPlayerSplineProgress_00468ecc:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_00468ece:
        FLD st(0)
    UpdateGameCarPlayerSplineProgress_00468ed0:
        FMUL dword ptr [carplayerLiteral_008fa8a4]
    UpdateGameCarPlayerSplineProgress_00468ed6:
        FCHS
    UpdateGameCarPlayerSplineProgress_00468ed8:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00468edb:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00468edf:
        AND eax, 0xfffff3ff
    UpdateGameCarPlayerSplineProgress_00468ee4:
        OR eax, 0x400
    UpdateGameCarPlayerSplineProgress_00468ee9:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_00468eed:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_00468ef1:
        FRNDINT
    UpdateGameCarPlayerSplineProgress_00468ef3:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00468ef6:
        FCHS
    UpdateGameCarPlayerSplineProgress_00468ef8:
        FSTP dword ptr [esp + 0x58]
    UpdateGameCarPlayerSplineProgress_00468efc:
        FLD dword ptr [carplayerLiteral_008fa89c]
    UpdateGameCarPlayerSplineProgress_00468f02:
        FLD dword ptr [carplayerLiteral_008fa89c]
    UpdateGameCarPlayerSplineProgress_00468f08:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468f0a:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_00468f0c:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00468f0e:
        SAHF
    UpdateGameCarPlayerSplineProgress_00468f0f:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468f11:
        FSTP dword ptr [esp + 0x50]
    UpdateGameCarPlayerSplineProgress_00468f15:
        JAE UpdateGameCarPlayerSplineProgress_004690fc
    UpdateGameCarPlayerSplineProgress_00468f1b:
        MOV dword ptr [esp + 0x28], esi
    UpdateGameCarPlayerSplineProgress_00468f1f:
        MOV dword ptr [esp + 0x24], edi
    UpdateGameCarPlayerSplineProgress_00468f23:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_00468f25:
        FSTP dword ptr [esp + 0x40]
    UpdateGameCarPlayerSplineProgress_00468f29:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_00468f2b:
        FSTP dword ptr [esp + 0x3c]
    UpdateGameCarPlayerSplineProgress_00468f2f:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00468f31:
        FSTP dword ptr [esp + 0x38]
    UpdateGameCarPlayerSplineProgress_00468f35:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468f37:
        FSTP dword ptr [esp + 0x34]
    UpdateGameCarPlayerSplineProgress_00468f3b:
        FSTP dword ptr [esp + 0x30]
    UpdateGameCarPlayerSplineProgress_00468f3f:
        FLD dword ptr [esp + 0x50]
    UpdateGameCarPlayerSplineProgress_00468f43:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_00468f47:
        XOR ecx, ecx
    UpdateGameCarPlayerSplineProgress_00468f49:
        MOV edx, dword ptr [ebx + 8]
    UpdateGameCarPlayerSplineProgress_00468f4c:
        MOV edi, edx
    UpdateGameCarPlayerSplineProgress_00468f4e:
        DEC edi
    UpdateGameCarPlayerSplineProgress_00468f4f:
        JNE UpdateGameCarPlayerSplineProgress_00468f56
    UpdateGameCarPlayerSplineProgress_00468f51:
        MOV esi, dword ptr [ebx + 0xc]
    UpdateGameCarPlayerSplineProgress_00468f54:
        JMP UpdateGameCarPlayerSplineProgress_00468f65
    UpdateGameCarPlayerSplineProgress_00468f56:
        MOV esi, dword ptr [ebx + 0xc]
    UpdateGameCarPlayerSplineProgress_00468f59:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468f5b:
        FCOM dword ptr [esi + 4]
    UpdateGameCarPlayerSplineProgress_00468f5e:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00468f60:
        SAHF
    UpdateGameCarPlayerSplineProgress_00468f61:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00468f63:
        JA UpdateGameCarPlayerSplineProgress_00468f70
    UpdateGameCarPlayerSplineProgress_00468f65:
        FLD st(1)
    UpdateGameCarPlayerSplineProgress_00468f67:
        XOR edi, edi
    UpdateGameCarPlayerSplineProgress_00468f69:
        FDIV dword ptr [esi]
    UpdateGameCarPlayerSplineProgress_00468f6b:
        JMP UpdateGameCarPlayerSplineProgress_00469017
    UpdateGameCarPlayerSplineProgress_00468f70:
        LEA eax, [edx + edx - 2]
    UpdateGameCarPlayerSplineProgress_00468f74:
        ADD eax, eax
    UpdateGameCarPlayerSplineProgress_00468f76:
        ADD eax, eax
    UpdateGameCarPlayerSplineProgress_00468f78:
        SUB eax, edi
    UpdateGameCarPlayerSplineProgress_00468f7a:
        FLD dword ptr [esi + eax*8 - 0x34]
    UpdateGameCarPlayerSplineProgress_00468f7e:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_00468f80:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00468f82:
        SAHF
    UpdateGameCarPlayerSplineProgress_00468f83:
        JBE UpdateGameCarPlayerSplineProgress_00469008
    UpdateGameCarPlayerSplineProgress_00468f89:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00468f8b:
        TEST edi, edi
    UpdateGameCarPlayerSplineProgress_00468f8d:
        JL UpdateGameCarPlayerSplineProgress_00468fee
    UpdateGameCarPlayerSplineProgress_00468f8f:
        MOV dword ptr [esp + 0x20], ebp
    UpdateGameCarPlayerSplineProgress_00468f93:
        LEA ebp, [edi + ecx]
    UpdateGameCarPlayerSplineProgress_00468f96:
        MOV edx, ebp
    UpdateGameCarPlayerSplineProgress_00468f98:
        SHR edx, 0x1f
    UpdateGameCarPlayerSplineProgress_00468f9b:
        ADD ebp, edx
    UpdateGameCarPlayerSplineProgress_00468f9d:
        SAR ebp, 1
    UpdateGameCarPlayerSplineProgress_00468f9f:
        LEA edx, [ebp + ebp]
    UpdateGameCarPlayerSplineProgress_00468fa3:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468fa5:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468fa7:
        SUB edx, ebp
    UpdateGameCarPlayerSplineProgress_00468fa9:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468fab:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468fad:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468faf:
        ADD edx, esi
    UpdateGameCarPlayerSplineProgress_00468fb1:
        CMP ebp, ecx
    UpdateGameCarPlayerSplineProgress_00468fb3:
        FLD dword ptr [edx + 4]
    UpdateGameCarPlayerSplineProgress_00468fb6:
        JE UpdateGameCarPlayerSplineProgress_00469721
    UpdateGameCarPlayerSplineProgress_00468fbc:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_00468fbe:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00468fc0:
        SAHF
    UpdateGameCarPlayerSplineProgress_00468fc1:
        JAE UpdateGameCarPlayerSplineProgress_00468fc9
    UpdateGameCarPlayerSplineProgress_00468fc3:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00468fc5:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_00468fc7:
        JMP UpdateGameCarPlayerSplineProgress_00468fe6
    UpdateGameCarPlayerSplineProgress_00468fc9:
        LEA edi, [ebp + ebp]
    UpdateGameCarPlayerSplineProgress_00468fcd:
        ADD edi, edi
    UpdateGameCarPlayerSplineProgress_00468fcf:
        ADD edi, edi
    UpdateGameCarPlayerSplineProgress_00468fd1:
        SUB edi, ebp
    UpdateGameCarPlayerSplineProgress_00468fd3:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00468fd5:
        FCOM dword ptr [esi + edi*8 - 0x34]
    UpdateGameCarPlayerSplineProgress_00468fd9:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00468fdb:
        SAHF
    UpdateGameCarPlayerSplineProgress_00468fdc:
        JAE UpdateGameCarPlayerSplineProgress_0046970a
    UpdateGameCarPlayerSplineProgress_00468fe2:
        FSTP st(2)
    UpdateGameCarPlayerSplineProgress_00468fe4:
        MOV edi, ebp
    UpdateGameCarPlayerSplineProgress_00468fe6:
        CMP ecx, edi
    UpdateGameCarPlayerSplineProgress_00468fe8:
        JLE UpdateGameCarPlayerSplineProgress_00468f93
    UpdateGameCarPlayerSplineProgress_00468fea:
        MOV ebp, dword ptr [esp + 0x20]
    UpdateGameCarPlayerSplineProgress_00468fee:
        LEA edx, [edi + edi]
    UpdateGameCarPlayerSplineProgress_00468ff1:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468ff3:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00468ff5:
        SUB edx, edi
    UpdateGameCarPlayerSplineProgress_00468ff7:
        FLD st(1)
    UpdateGameCarPlayerSplineProgress_00468ff9:
        FSUB dword ptr [esi + edx*8 + 4]
    UpdateGameCarPlayerSplineProgress_00468ffd:
        FDIV dword ptr [esi + edx*8]
    UpdateGameCarPlayerSplineProgress_00469000:
        FADD dword ptr [carplayerLiteral_008fa8a8]
    UpdateGameCarPlayerSplineProgress_00469006:
        JMP UpdateGameCarPlayerSplineProgress_00469017
    UpdateGameCarPlayerSplineProgress_00469008:
        LEA edx, [edx + edx - 2]
    UpdateGameCarPlayerSplineProgress_0046900c:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_0046900e:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469010:
        SUB edx, edi
    UpdateGameCarPlayerSplineProgress_00469012:
        FSUBR st(0), st(2)
    UpdateGameCarPlayerSplineProgress_00469014:
        FDIV dword ptr [esi + edx*8]
    UpdateGameCarPlayerSplineProgress_00469017:
        LEA edx, [edi + edi]
    UpdateGameCarPlayerSplineProgress_0046901a:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_0046901c:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_0046901e:
        SUB edx, edi
    UpdateGameCarPlayerSplineProgress_00469020:
        FLD dword ptr [esi + edx*8 + 0x2c]
    UpdateGameCarPlayerSplineProgress_00469024:
        FMUL st(0), st(1)
    UpdateGameCarPlayerSplineProgress_00469026:
        FLD dword ptr [esi + edx*8 + 0x30]
    UpdateGameCarPlayerSplineProgress_0046902a:
        FMUL st(0), st(2)
    UpdateGameCarPlayerSplineProgress_0046902c:
        FLD dword ptr [esi + edx*8 + 0x34]
    UpdateGameCarPlayerSplineProgress_00469030:
        FMUL st(0), st(3)
    UpdateGameCarPlayerSplineProgress_00469032:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469034:
        FADD dword ptr [esi + edx*8 + 0x20]
    UpdateGameCarPlayerSplineProgress_00469038:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046903a:
        FADD dword ptr [esi + edx*8 + 0x24]
    UpdateGameCarPlayerSplineProgress_0046903e:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469040:
        FMUL st(0), st(3)
    UpdateGameCarPlayerSplineProgress_00469042:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469044:
        FMUL st(0), st(3)
    UpdateGameCarPlayerSplineProgress_00469046:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469048:
        FADD dword ptr [esi + edx*8 + 0x28]
    UpdateGameCarPlayerSplineProgress_0046904c:
        FMUL st(0), st(3)
    UpdateGameCarPlayerSplineProgress_0046904e:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469050:
        FADD dword ptr [esi + edx*8 + 0x14]
    UpdateGameCarPlayerSplineProgress_00469054:
        FMUL st(0), st(3)
    UpdateGameCarPlayerSplineProgress_00469056:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469058:
        FADD dword ptr [esi + edx*8 + 0x18]
    UpdateGameCarPlayerSplineProgress_0046905c:
        FMUL st(0), st(3)
    UpdateGameCarPlayerSplineProgress_0046905e:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469060:
        FADD dword ptr [esi + edx*8 + 0x1c]
    UpdateGameCarPlayerSplineProgress_00469064:
        FMULP st(3), st(0)
    UpdateGameCarPlayerSplineProgress_00469066:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469068:
        FADD dword ptr [esi + edx*8 + 8]
    UpdateGameCarPlayerSplineProgress_0046906c:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046906e:
        FADD dword ptr [esi + edx*8 + 0xc]
    UpdateGameCarPlayerSplineProgress_00469072:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469074:
        FADD dword ptr [esi + edx*8 + 0x10]
    UpdateGameCarPlayerSplineProgress_00469078:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046907a:
        FSUB dword ptr [esp + 0x48]
    UpdateGameCarPlayerSplineProgress_0046907e:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469080:
        FSUB dword ptr [esp + 0x44]
    UpdateGameCarPlayerSplineProgress_00469084:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469086:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_00469088:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046908a:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_0046908c:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046908e:
        FSUB dword ptr [esp + 0x4c]
    UpdateGameCarPlayerSplineProgress_00469092:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469094:
        FADDP st(2), st(0)
    UpdateGameCarPlayerSplineProgress_00469096:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_00469098:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_0046909a:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_0046909c:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_0046909e:
        SAHF
    UpdateGameCarPlayerSplineProgress_0046909f:
        JAE UpdateGameCarPlayerSplineProgress_004690bd
    UpdateGameCarPlayerSplineProgress_004690a1:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_004690a3:
        FSTP st(3)
    UpdateGameCarPlayerSplineProgress_004690a5:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_004690a7:
        FLD st(1)
    UpdateGameCarPlayerSplineProgress_004690a9:
        FLD st(1)
    UpdateGameCarPlayerSplineProgress_004690ab:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004690ad:
        FST dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_004690b3:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_004690b5:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_004690b7:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004690b9:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004690bb:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004690bd:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004690bf:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004690c1:
        FADD dword ptr [esp + 0x58]
    UpdateGameCarPlayerSplineProgress_004690c5:
        FCOM st(3)
    UpdateGameCarPlayerSplineProgress_004690c7:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004690c9:
        SAHF
    UpdateGameCarPlayerSplineProgress_004690ca:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004690cc:
        JB UpdateGameCarPlayerSplineProgress_00468f47
    UpdateGameCarPlayerSplineProgress_004690d2:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_004690d4:
        FSTP dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004690d8:
        MOV esi, dword ptr [esp + 0x28]
    UpdateGameCarPlayerSplineProgress_004690dc:
        MOV edi, dword ptr [esp + 0x24]
    UpdateGameCarPlayerSplineProgress_004690e0:
        FLD dword ptr [esp + 0x40]
    UpdateGameCarPlayerSplineProgress_004690e4:
        FLD dword ptr [esp + 0x3c]
    UpdateGameCarPlayerSplineProgress_004690e8:
        FLD dword ptr [esp + 0x38]
    UpdateGameCarPlayerSplineProgress_004690ec:
        FLD dword ptr [esp + 0x34]
    UpdateGameCarPlayerSplineProgress_004690f0:
        FLD dword ptr [esp + 0x30]
    UpdateGameCarPlayerSplineProgress_004690f4:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_004690f6:
        FXCH st(6)
    UpdateGameCarPlayerSplineProgress_004690f8:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004690fa:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004690fc:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_004690fe:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_00469100:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469102:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469103:
        JBE UpdateGameCarPlayerSplineProgress_00469835
    UpdateGameCarPlayerSplineProgress_00469109:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046910b:
        FSUB st(0), st(1)
    UpdateGameCarPlayerSplineProgress_0046910d:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_0046910f:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469111:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469112:
        JA UpdateGameCarPlayerSplineProgress_0046910b
    UpdateGameCarPlayerSplineProgress_00469114:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_00469116:
        FSTP dword ptr [ebp + 0xa4]
    UpdateGameCarPlayerSplineProgress_0046911c:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_0046911e:
        FLD dword ptr [carplayerLiteral_008fa8a4]
    UpdateGameCarPlayerSplineProgress_00469124:
        FMUL st(0), st(1)
    UpdateGameCarPlayerSplineProgress_00469126:
        FCHS
    UpdateGameCarPlayerSplineProgress_00469128:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046912b:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046912f:
        AND eax, 0xfffff3ff
    UpdateGameCarPlayerSplineProgress_00469134:
        OR eax, 0x400
    UpdateGameCarPlayerSplineProgress_00469139:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_0046913d:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_00469141:
        FRNDINT
    UpdateGameCarPlayerSplineProgress_00469143:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469146:
        FCHS
    UpdateGameCarPlayerSplineProgress_00469148:
        FADDP st(5), st(0)
    UpdateGameCarPlayerSplineProgress_0046914a:
        JMP UpdateGameCarPlayerSplineProgress_00469158
    UpdateGameCarPlayerSplineProgress_0046914c:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_0046914e:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469150:
        FLD dword ptr [carplayerLiteral_008fa89c]
    UpdateGameCarPlayerSplineProgress_00469156:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_00469158:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_0046915a:
        FCHS
    UpdateGameCarPlayerSplineProgress_0046915c:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046915f:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469163:
        AND eax, 0xfffff3ff
    UpdateGameCarPlayerSplineProgress_00469168:
        OR eax, 0x400
    UpdateGameCarPlayerSplineProgress_0046916d:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_00469171:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_00469175:
        FRNDINT
    UpdateGameCarPlayerSplineProgress_00469177:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046917a:
        FCHS
    UpdateGameCarPlayerSplineProgress_0046917c:
        FLD st(3)
    UpdateGameCarPlayerSplineProgress_0046917e:
        FSUB st(0), st(1)
    UpdateGameCarPlayerSplineProgress_00469180:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469182:
        FADD st(0), st(4)
    UpdateGameCarPlayerSplineProgress_00469184:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00469186:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469188:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469189:
        JBE UpdateGameCarPlayerSplineProgress_0046983e
    UpdateGameCarPlayerSplineProgress_0046918f:
        FSTP st(4)
    UpdateGameCarPlayerSplineProgress_00469191:
        FLD dword ptr [carplayerLiteral_008fa8a8]
    UpdateGameCarPlayerSplineProgress_00469197:
        MOV dword ptr [esp + 0x28], esi
    UpdateGameCarPlayerSplineProgress_0046919b:
        MOV dword ptr [esp + 0x24], edi
    UpdateGameCarPlayerSplineProgress_0046919f:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_004691a1:
        FSTP dword ptr [esp + 0x40]
    UpdateGameCarPlayerSplineProgress_004691a5:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_004691a7:
        FSTP dword ptr [esp + 0x3c]
    UpdateGameCarPlayerSplineProgress_004691ab:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004691af:
        FLD dword ptr [esp + 0x48]
    UpdateGameCarPlayerSplineProgress_004691b3:
        JMP UpdateGameCarPlayerSplineProgress_004691c1
    UpdateGameCarPlayerSplineProgress_004691b5:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_004691b7:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004691b9:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_004691bb:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004691bd:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004691bf:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_004691c1:
        FLD st(4)
    UpdateGameCarPlayerSplineProgress_004691c3:
        MOVZX edx, byte ptr [ebx + 0x14]
    UpdateGameCarPlayerSplineProgress_004691c7:
        TEST edx, edx
    UpdateGameCarPlayerSplineProgress_004691c9:
        JE UpdateGameCarPlayerSplineProgress_00469203
    UpdateGameCarPlayerSplineProgress_004691cb:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004691cd:
        FCOM st(6)
    UpdateGameCarPlayerSplineProgress_004691cf:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004691d1:
        SAHF
    UpdateGameCarPlayerSplineProgress_004691d2:
        JBE UpdateGameCarPlayerSplineProgress_004691e1
    UpdateGameCarPlayerSplineProgress_004691d4:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004691d6:
        FSUB st(0), st(6)
    UpdateGameCarPlayerSplineProgress_004691d8:
        FCOM st(6)
    UpdateGameCarPlayerSplineProgress_004691da:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004691dc:
        SAHF
    UpdateGameCarPlayerSplineProgress_004691dd:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004691df:
        JA UpdateGameCarPlayerSplineProgress_004691d4
    UpdateGameCarPlayerSplineProgress_004691e1:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004691e3:
        FCOM st(3)
    UpdateGameCarPlayerSplineProgress_004691e5:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004691e7:
        SAHF
    UpdateGameCarPlayerSplineProgress_004691e8:
        JAE UpdateGameCarPlayerSplineProgress_00469847
    UpdateGameCarPlayerSplineProgress_004691ee:
        FADD st(0), st(6)
    UpdateGameCarPlayerSplineProgress_004691f0:
        FCOM st(3)
    UpdateGameCarPlayerSplineProgress_004691f2:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004691f4:
        SAHF
    UpdateGameCarPlayerSplineProgress_004691f5:
        JB UpdateGameCarPlayerSplineProgress_004691ee
    UpdateGameCarPlayerSplineProgress_004691f7:
        FSTP st(6)
    UpdateGameCarPlayerSplineProgress_004691f9:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_004691fb:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004691fd:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004691ff:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469201:
        JMP UpdateGameCarPlayerSplineProgress_0046922f
    UpdateGameCarPlayerSplineProgress_00469203:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469205:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_00469207:
        FCOM st(5)
    UpdateGameCarPlayerSplineProgress_00469209:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_0046920b:
        SAHF
    UpdateGameCarPlayerSplineProgress_0046920c:
        JBE UpdateGameCarPlayerSplineProgress_0046921e
    UpdateGameCarPlayerSplineProgress_0046920e:
        FLD dword ptr [carplayerLiteral_008fa8ac]
    UpdateGameCarPlayerSplineProgress_00469214:
        FADDP st(6), st(0)
    UpdateGameCarPlayerSplineProgress_00469216:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469218:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046921a:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046921c:
        JMP UpdateGameCarPlayerSplineProgress_0046922f
    UpdateGameCarPlayerSplineProgress_0046921e:
        FSTP st(5)
    UpdateGameCarPlayerSplineProgress_00469220:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469222:
        FCOM st(4)
    UpdateGameCarPlayerSplineProgress_00469224:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469226:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469227:
        FLD st(0)
    UpdateGameCarPlayerSplineProgress_00469229:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_0046922b:
        JA UpdateGameCarPlayerSplineProgress_0046922f
    UpdateGameCarPlayerSplineProgress_0046922d:
        FST st(5)
    UpdateGameCarPlayerSplineProgress_0046922f:
        XOR ecx, ecx
    UpdateGameCarPlayerSplineProgress_00469231:
        MOV edx, dword ptr [ebx + 8]
    UpdateGameCarPlayerSplineProgress_00469234:
        MOV edi, edx
    UpdateGameCarPlayerSplineProgress_00469236:
        DEC edi
    UpdateGameCarPlayerSplineProgress_00469237:
        JNE UpdateGameCarPlayerSplineProgress_0046923e
    UpdateGameCarPlayerSplineProgress_00469239:
        MOV esi, dword ptr [ebx + 0xc]
    UpdateGameCarPlayerSplineProgress_0046923c:
        JMP UpdateGameCarPlayerSplineProgress_0046924d
    UpdateGameCarPlayerSplineProgress_0046923e:
        MOV esi, dword ptr [ebx + 0xc]
    UpdateGameCarPlayerSplineProgress_00469241:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_00469243:
        FCOM dword ptr [esi + 4]
    UpdateGameCarPlayerSplineProgress_00469246:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469248:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469249:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_0046924b:
        JA UpdateGameCarPlayerSplineProgress_0046925f
    UpdateGameCarPlayerSplineProgress_0046924d:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_0046924f:
        FDIV dword ptr [esi]
    UpdateGameCarPlayerSplineProgress_00469251:
        XOR edi, edi
    UpdateGameCarPlayerSplineProgress_00469253:
        FSTP dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_0046925a:
        JMP UpdateGameCarPlayerSplineProgress_00469312
    UpdateGameCarPlayerSplineProgress_0046925f:
        LEA eax, [edx + edx - 2]
    UpdateGameCarPlayerSplineProgress_00469263:
        ADD eax, eax
    UpdateGameCarPlayerSplineProgress_00469265:
        ADD eax, eax
    UpdateGameCarPlayerSplineProgress_00469267:
        SUB eax, edi
    UpdateGameCarPlayerSplineProgress_00469269:
        FLD dword ptr [esi + eax*8 - 0x34]
    UpdateGameCarPlayerSplineProgress_0046926d:
        FCOM st(6)
    UpdateGameCarPlayerSplineProgress_0046926f:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469271:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469272:
        JBE UpdateGameCarPlayerSplineProgress_004692fa
    UpdateGameCarPlayerSplineProgress_00469278:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_0046927a:
        TEST edi, edi
    UpdateGameCarPlayerSplineProgress_0046927c:
        JL UpdateGameCarPlayerSplineProgress_004692dd
    UpdateGameCarPlayerSplineProgress_0046927e:
        MOV dword ptr [esp + 0x20], ebp
    UpdateGameCarPlayerSplineProgress_00469282:
        LEA ebp, [edi + ecx]
    UpdateGameCarPlayerSplineProgress_00469285:
        MOV edx, ebp
    UpdateGameCarPlayerSplineProgress_00469287:
        SHR edx, 0x1f
    UpdateGameCarPlayerSplineProgress_0046928a:
        ADD ebp, edx
    UpdateGameCarPlayerSplineProgress_0046928c:
        SAR ebp, 1
    UpdateGameCarPlayerSplineProgress_0046928e:
        LEA edx, [ebp + ebp]
    UpdateGameCarPlayerSplineProgress_00469292:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469294:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469296:
        SUB edx, ebp
    UpdateGameCarPlayerSplineProgress_00469298:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_0046929a:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_0046929c:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_0046929e:
        ADD edx, esi
    UpdateGameCarPlayerSplineProgress_004692a0:
        CMP ebp, ecx
    UpdateGameCarPlayerSplineProgress_004692a2:
        FLD dword ptr [edx + 4]
    UpdateGameCarPlayerSplineProgress_004692a5:
        JE UpdateGameCarPlayerSplineProgress_00469750
    UpdateGameCarPlayerSplineProgress_004692ab:
        FCOM st(6)
    UpdateGameCarPlayerSplineProgress_004692ad:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004692af:
        SAHF
    UpdateGameCarPlayerSplineProgress_004692b0:
        JAE UpdateGameCarPlayerSplineProgress_004692b8
    UpdateGameCarPlayerSplineProgress_004692b2:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004692b4:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_004692b6:
        JMP UpdateGameCarPlayerSplineProgress_004692d5
    UpdateGameCarPlayerSplineProgress_004692b8:
        LEA edi, [ebp + ebp]
    UpdateGameCarPlayerSplineProgress_004692bc:
        ADD edi, edi
    UpdateGameCarPlayerSplineProgress_004692be:
        ADD edi, edi
    UpdateGameCarPlayerSplineProgress_004692c0:
        SUB edi, ebp
    UpdateGameCarPlayerSplineProgress_004692c2:
        FXCH st(6)
    UpdateGameCarPlayerSplineProgress_004692c4:
        FCOM dword ptr [esi + edi*8 - 0x34]
    UpdateGameCarPlayerSplineProgress_004692c8:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004692ca:
        SAHF
    UpdateGameCarPlayerSplineProgress_004692cb:
        JAE UpdateGameCarPlayerSplineProgress_00469736
    UpdateGameCarPlayerSplineProgress_004692d1:
        FSTP st(6)
    UpdateGameCarPlayerSplineProgress_004692d3:
        MOV edi, ebp
    UpdateGameCarPlayerSplineProgress_004692d5:
        CMP ecx, edi
    UpdateGameCarPlayerSplineProgress_004692d7:
        JLE UpdateGameCarPlayerSplineProgress_00469282
    UpdateGameCarPlayerSplineProgress_004692d9:
        MOV ebp, dword ptr [esp + 0x20]
    UpdateGameCarPlayerSplineProgress_004692dd:
        LEA edx, [edi + edi]
    UpdateGameCarPlayerSplineProgress_004692e0:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_004692e2:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_004692e4:
        SUB edx, edi
    UpdateGameCarPlayerSplineProgress_004692e6:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004692e8:
        FSUB dword ptr [esi + edx*8 + 4]
    UpdateGameCarPlayerSplineProgress_004692ec:
        FDIV dword ptr [esi + edx*8]
    UpdateGameCarPlayerSplineProgress_004692ef:
        FADD st(0), st(3)
    UpdateGameCarPlayerSplineProgress_004692f1:
        FSTP dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_004692f8:
        JMP UpdateGameCarPlayerSplineProgress_00469312
    UpdateGameCarPlayerSplineProgress_004692fa:
        LEA edx, [edx + edx - 2]
    UpdateGameCarPlayerSplineProgress_004692fe:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469300:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469302:
        SUB edx, edi
    UpdateGameCarPlayerSplineProgress_00469304:
        FSUBP st(6), st(0)
    UpdateGameCarPlayerSplineProgress_00469306:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_00469308:
        FDIV dword ptr [esi + edx*8]
    UpdateGameCarPlayerSplineProgress_0046930b:
        FSTP dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469312:
        LEA edx, [edi + edi]
    UpdateGameCarPlayerSplineProgress_00469315:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469317:
        ADD edx, edx
    UpdateGameCarPlayerSplineProgress_00469319:
        SUB edx, edi
    UpdateGameCarPlayerSplineProgress_0046931b:
        MOV edi, dword ptr [ebx + 0xc]
    UpdateGameCarPlayerSplineProgress_0046931e:
        FLD dword ptr [edi + edx*8 + 0x2c]
    UpdateGameCarPlayerSplineProgress_00469322:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469329:
        FLD dword ptr [edi + edx*8 + 0x30]
    UpdateGameCarPlayerSplineProgress_0046932d:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469334:
        FLD dword ptr [edi + edx*8 + 0x34]
    UpdateGameCarPlayerSplineProgress_00469338:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_0046933f:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469341:
        FADD dword ptr [edi + edx*8 + 0x20]
    UpdateGameCarPlayerSplineProgress_00469345:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469347:
        FADD dword ptr [edi + edx*8 + 0x24]
    UpdateGameCarPlayerSplineProgress_0046934b:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046934d:
        FADD dword ptr [edi + edx*8 + 0x28]
    UpdateGameCarPlayerSplineProgress_00469351:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469353:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_0046935a:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046935c:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469363:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469365:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_0046936c:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046936e:
        FADD dword ptr [edi + edx*8 + 0x14]
    UpdateGameCarPlayerSplineProgress_00469372:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469374:
        FADD dword ptr [edi + edx*8 + 0x18]
    UpdateGameCarPlayerSplineProgress_00469378:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046937a:
        FADD dword ptr [edi + edx*8 + 0x1c]
    UpdateGameCarPlayerSplineProgress_0046937e:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469380:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469387:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469389:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469390:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469392:
        FMUL dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469399:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046939b:
        FADD dword ptr [edi + edx*8 + 8]
    UpdateGameCarPlayerSplineProgress_0046939f:
        FSUB st(0), st(6)
    UpdateGameCarPlayerSplineProgress_004693a1:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_004693a3:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004693a5:
        FADD dword ptr [edi + edx*8 + 0xc]
    UpdateGameCarPlayerSplineProgress_004693a9:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004693ab:
        FADD dword ptr [edi + edx*8 + 0x10]
    UpdateGameCarPlayerSplineProgress_004693af:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004693b1:
        FSUB dword ptr [esp + 0x44]
    UpdateGameCarPlayerSplineProgress_004693b5:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_004693b7:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004693b9:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004693bb:
        FSUB dword ptr [esp + 0x4c]
    UpdateGameCarPlayerSplineProgress_004693bf:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_004693c1:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004693c3:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_004693c5:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004693c7:
        SAHF
    UpdateGameCarPlayerSplineProgress_004693c8:
        JAE UpdateGameCarPlayerSplineProgress_004693f8
    UpdateGameCarPlayerSplineProgress_004693ca:
        FSTP st(2)
    UpdateGameCarPlayerSplineProgress_004693cc:
        FLD st(1)
    UpdateGameCarPlayerSplineProgress_004693ce:
        MOV edx, dword ptr [esp + 0x24]
    UpdateGameCarPlayerSplineProgress_004693d2:
        MOV esi, dword ptr [esp + 0x28]
    UpdateGameCarPlayerSplineProgress_004693d6:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004693d8:
        FST dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_004693de:
        MOV edi, dword ptr [esp + 0x2c]
    UpdateGameCarPlayerSplineProgress_004693e2:
        MOV dword ptr [ebp + 0x98], edx
    UpdateGameCarPlayerSplineProgress_004693e8:
        MOV dword ptr [ebp + 0x9c], esi
    UpdateGameCarPlayerSplineProgress_004693ee:
        MOV dword ptr [ebp + 0xa0], edi
    UpdateGameCarPlayerSplineProgress_004693f4:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_004693f6:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004693f8:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004693fa:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004693fc:
        FADD st(4), st(0)
    UpdateGameCarPlayerSplineProgress_004693fe:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_00469400:
        FCOM dword ptr [esp + 0x3c]
    UpdateGameCarPlayerSplineProgress_00469404:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469406:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469407:
        JB UpdateGameCarPlayerSplineProgress_004691b5
    UpdateGameCarPlayerSplineProgress_0046940d:
        JMP UpdateGameCarPlayerSplineProgress_0046976a
    UpdateGameCarPlayerSplineProgress_00469412:
        CALL carPlayerRoadRegistry
    UpdateGameCarPlayerSplineProgress_00469417:
        MOV esi, eax
    UpdateGameCarPlayerSplineProgress_00469419:
        MOV edx, dword ptr [ebp]
    UpdateGameCarPlayerSplineProgress_0046941c:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_0046941e:
        CALL dword ptr [edx + 0x30]
    UpdateGameCarPlayerSplineProgress_00469421:
        PUSH eax
    UpdateGameCarPlayerSplineProgress_00469422:
        MOV ecx, esi
    UpdateGameCarPlayerSplineProgress_00469424:
        CALL carPlayerGetRoad
    UpdateGameCarPlayerSplineProgress_00469429:
        MOV esi, eax
    UpdateGameCarPlayerSplineProgress_0046942b:
        FLD dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_00469431:
        MOV edx, dword ptr [ebp]
    UpdateGameCarPlayerSplineProgress_00469434:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_00469436:
        FSTP dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_0046943a:
        CALL dword ptr [edx + 0x34]
    UpdateGameCarPlayerSplineProgress_0046943d:
        PUSH edi
    UpdateGameCarPlayerSplineProgress_0046943e:
        MOV ecx, esi
    UpdateGameCarPlayerSplineProgress_00469440:
        FSTP dword ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469443:
        CALL ScaleGameRoadParameter
    UpdateGameCarPlayerSplineProgress_00469448:
        FLD dword ptr [esi + 0x18]
    UpdateGameCarPlayerSplineProgress_0046944b:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_0046944d:
        FSTP dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_00469453:
        CALL carPlayerRoadRegistry
    UpdateGameCarPlayerSplineProgress_00469458:
        PUSH -1
    UpdateGameCarPlayerSplineProgress_0046945a:
        MOV ecx, eax
    UpdateGameCarPlayerSplineProgress_0046945c:
        CALL carPlayerTrackLength
    UpdateGameCarPlayerSplineProgress_00469461:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469464:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469468:
        OR eax, 0xc00
    UpdateGameCarPlayerSplineProgress_0046946d:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_00469471:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_00469475:
        FISTP dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_00469479:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046947c:
        MOV esi, dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_00469480:
        MOV edx, esi
    UpdateGameCarPlayerSplineProgress_00469482:
        SHR edx, 0x1f
    UpdateGameCarPlayerSplineProgress_00469485:
        FLD dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_0046948b:
        ADD edx, esi
    UpdateGameCarPlayerSplineProgress_0046948d:
        SAR edx, 1
    UpdateGameCarPlayerSplineProgress_0046948f:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_00469493:
        FSUBR st(0), st(1)
    UpdateGameCarPlayerSplineProgress_00469495:
        FST dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_00469499:
        FILD dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_0046949d:
        MOV dword ptr [esp + 0x18], edx
    UpdateGameCarPlayerSplineProgress_004694a1:
        FILD dword ptr [esp + 0x18]
    UpdateGameCarPlayerSplineProgress_004694a5:
        FCOMP st(2)
    UpdateGameCarPlayerSplineProgress_004694a7:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004694a9:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004694ab:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004694ad:
        SAHF
    UpdateGameCarPlayerSplineProgress_004694ae:
        JAE UpdateGameCarPlayerSplineProgress_004694ba
    UpdateGameCarPlayerSplineProgress_004694b0:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004694b4:
        FSUB st(0), st(1)
    UpdateGameCarPlayerSplineProgress_004694b6:
        FSTP dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004694ba:
        MOV edx, esi
    UpdateGameCarPlayerSplineProgress_004694bc:
        NEG edx
    UpdateGameCarPlayerSplineProgress_004694be:
        SHR edx, 0x1f
    UpdateGameCarPlayerSplineProgress_004694c1:
        SUB edx, esi
    UpdateGameCarPlayerSplineProgress_004694c3:
        SAR edx, 1
    UpdateGameCarPlayerSplineProgress_004694c5:
        MOV dword ptr [esp + 0x18], edx
    UpdateGameCarPlayerSplineProgress_004694c9:
        FILD dword ptr [esp + 0x18]
    UpdateGameCarPlayerSplineProgress_004694cd:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004694d1:
        FCOMPP
    UpdateGameCarPlayerSplineProgress_004694d3:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004694d5:
        SAHF
    UpdateGameCarPlayerSplineProgress_004694d6:
        JAE UpdateGameCarPlayerSplineProgress_004694e2
    UpdateGameCarPlayerSplineProgress_004694d8:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004694dc:
        FADD st(0), st(1)
    UpdateGameCarPlayerSplineProgress_004694de:
        FSTP dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004694e2:
        FLD dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_004694e6:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004694e8:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_004694ea:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004694ec:
        SAHF
    UpdateGameCarPlayerSplineProgress_004694ed:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004694ef:
        FADD dword ptr [ebp + 0x94]
    UpdateGameCarPlayerSplineProgress_004694f5:
        FSTP dword ptr [ebp + 0x94]
    UpdateGameCarPlayerSplineProgress_004694fb:
        JBE UpdateGameCarPlayerSplineProgress_00469510
    UpdateGameCarPlayerSplineProgress_004694fd:
        FSUB st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004694ff:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00469501:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469503:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469504:
        JB UpdateGameCarPlayerSplineProgress_004694fd
    UpdateGameCarPlayerSplineProgress_00469506:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469508:
        FST dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_0046950e:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469510:
        FLD dword ptr [carplayerLiteral_008fa89c]
    UpdateGameCarPlayerSplineProgress_00469516:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_00469518:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_0046951a:
        SAHF
    UpdateGameCarPlayerSplineProgress_0046951b:
        JBE UpdateGameCarPlayerSplineProgress_0046953a
    UpdateGameCarPlayerSplineProgress_0046951d:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046951f:
        FADD st(2), st(0)
    UpdateGameCarPlayerSplineProgress_00469521:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469523:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00469525:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469527:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469528:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046952a:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046952c:
        JB UpdateGameCarPlayerSplineProgress_0046951d
    UpdateGameCarPlayerSplineProgress_0046952e:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_00469530:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469532:
        FSTP dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_00469538:
        JMP UpdateGameCarPlayerSplineProgress_00469540
    UpdateGameCarPlayerSplineProgress_0046953a:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046953c:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046953e:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469540:
        PUSH eax
        MOV eax, dword ptr [carPlayerRoadIntervalWord]
        MOV edx, dword ptr [eax]
        POP eax
    UpdateGameCarPlayerSplineProgress_00469546:
        MOV dword ptr [ebp + 0xa4], edx
    UpdateGameCarPlayerSplineProgress_0046954c:
        CALL carPlayerRoadRegistry
    UpdateGameCarPlayerSplineProgress_00469551:
        FLD dword ptr [eax + 0x3c]
    UpdateGameCarPlayerSplineProgress_00469554:
        MOVZX edx, byte ptr [ebp + 0xc8]
    UpdateGameCarPlayerSplineProgress_0046955b:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046955e:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469562:
        OR eax, 0xc00
    UpdateGameCarPlayerSplineProgress_00469567:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_0046956b:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_0046956f:
        FISTP dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_00469573:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469576:
        MOV esi, dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_0046957a:
        TEST edx, edx
    UpdateGameCarPlayerSplineProgress_0046957c:
        JE UpdateGameCarPlayerSplineProgress_004695a7
    UpdateGameCarPlayerSplineProgress_0046957e:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_00469580:
        TEST esi, esi
    UpdateGameCarPlayerSplineProgress_00469582:
        JLE UpdateGameCarPlayerSplineProgress_004695a9
    UpdateGameCarPlayerSplineProgress_00469584:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_00469587:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046958b:
        OR eax, 0xc00
    UpdateGameCarPlayerSplineProgress_00469590:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_00469594:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_00469598:
        FIST dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_0046959c:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046959f:
        MOV eax, dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_004695a3:
        SUB esi, eax
    UpdateGameCarPlayerSplineProgress_004695a5:
        JMP UpdateGameCarPlayerSplineProgress_004695a9
    UpdateGameCarPlayerSplineProgress_004695a7:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_004695a9:
        FLD qword ptr [carplayerLiteral_008fa840]
    UpdateGameCarPlayerSplineProgress_004695af:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004695b1:
        FCOM dword ptr [carplayerLiteral_008fa8a8]
    UpdateGameCarPlayerSplineProgress_004695b7:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004695b9:
        SAHF
    UpdateGameCarPlayerSplineProgress_004695ba:
        JBE UpdateGameCarPlayerSplineProgress_004695ee
    UpdateGameCarPlayerSplineProgress_004695bc:
        MOV dword ptr [esp + 0x18], esi
    UpdateGameCarPlayerSplineProgress_004695c0:
        FILD dword ptr [esp + 0x18]
    UpdateGameCarPlayerSplineProgress_004695c4:
        FSUBR dword ptr [ebp + 0x94]
    UpdateGameCarPlayerSplineProgress_004695ca:
        FDIVRP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004695cc:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_004695cf:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_004695d3:
        AND eax, 0xfffff3ff
    UpdateGameCarPlayerSplineProgress_004695d8:
        OR eax, 0x400
    UpdateGameCarPlayerSplineProgress_004695dd:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_004695e1:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_004695e5:
        FRNDINT
    UpdateGameCarPlayerSplineProgress_004695e7:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_004695ea:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004695ec:
        JMP UpdateGameCarPlayerSplineProgress_004695f0
    UpdateGameCarPlayerSplineProgress_004695ee:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004695f0:
        FNSTCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_004695f3:
        MOVZX eax, word ptr [esp]
    UpdateGameCarPlayerSplineProgress_004695f7:
        OR eax, 0xc00
    UpdateGameCarPlayerSplineProgress_004695fc:
        MOV dword ptr [esp + 8], eax
    UpdateGameCarPlayerSplineProgress_00469600:
        FLDCW word ptr [esp + 8]
    UpdateGameCarPlayerSplineProgress_00469604:
        FISTP dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_00469608:
        FLDCW word ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046960b:
        MOV edx, dword ptr [esp + 0x10]
    UpdateGameCarPlayerSplineProgress_0046960f:
        MOV eax, dword ptr [ebp + 0x3c]
    UpdateGameCarPlayerSplineProgress_00469612:
        CMP edx, eax
    UpdateGameCarPlayerSplineProgress_00469614:
        MOV dword ptr [ebp + 0x38], edx
    UpdateGameCarPlayerSplineProgress_00469617:
        JLE UpdateGameCarPlayerSplineProgress_0046962d
    UpdateGameCarPlayerSplineProgress_00469619:
        MOV ebx, dword ptr [ebp]
    UpdateGameCarPlayerSplineProgress_0046961c:
        NEG eax
    UpdateGameCarPlayerSplineProgress_0046961e:
        ADD eax, edx
    UpdateGameCarPlayerSplineProgress_00469620:
        PUSH eax
    UpdateGameCarPlayerSplineProgress_00469621:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_00469623:
        PUSH edx
    UpdateGameCarPlayerSplineProgress_00469624:
        CALL dword ptr [ebx + 0x24]
    UpdateGameCarPlayerSplineProgress_00469627:
        MOV eax, dword ptr [ebp + 0x38]
    UpdateGameCarPlayerSplineProgress_0046962a:
        MOV dword ptr [ebp + 0x3c], eax
    UpdateGameCarPlayerSplineProgress_0046962d:
        FLD dword ptr [ebp + 0x94]
    UpdateGameCarPlayerSplineProgress_00469633:
        FLD dword ptr [ebp + 0xc4]
    UpdateGameCarPlayerSplineProgress_00469639:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_0046963b:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_0046963d:
        SAHF
    UpdateGameCarPlayerSplineProgress_0046963e:
        JB UpdateGameCarPlayerSplineProgress_00469642
    UpdateGameCarPlayerSplineProgress_00469640:
        FST st(1)
    UpdateGameCarPlayerSplineProgress_00469642:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469644:
        FSTP dword ptr [ebp + 0xc4]
    UpdateGameCarPlayerSplineProgress_0046964a:
        CALL carPlayerRoadRegistry
    UpdateGameCarPlayerSplineProgress_0046964f:
        MOV ebx, eax
    UpdateGameCarPlayerSplineProgress_00469651:
        MOV edx, dword ptr [ebp]
    UpdateGameCarPlayerSplineProgress_00469654:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_00469656:
        CALL dword ptr [edx + 0x34]
    UpdateGameCarPlayerSplineProgress_00469659:
        FSTP dword ptr [esp + 0x54]
    UpdateGameCarPlayerSplineProgress_0046965d:
        MOV edx, dword ptr [ebp]
    UpdateGameCarPlayerSplineProgress_00469660:
        MOV ecx, ebp
    UpdateGameCarPlayerSplineProgress_00469662:
        CALL dword ptr [edx + 0x30]
    UpdateGameCarPlayerSplineProgress_00469665:
        ADD esp, -0x10
    UpdateGameCarPlayerSplineProgress_00469668:
        LEA edx, [esp + 0xa8]
    UpdateGameCarPlayerSplineProgress_0046966f:
        LEA esi, [esp + 0x9c]
    UpdateGameCarPlayerSplineProgress_00469676:
        FLD dword ptr [esp + 0x64]
    UpdateGameCarPlayerSplineProgress_0046967a:
        MOV ecx, ebx
    UpdateGameCarPlayerSplineProgress_0046967c:
        FSTP dword ptr [esp]
    UpdateGameCarPlayerSplineProgress_0046967f:
        MOV dword ptr [esp + 4], edx
    UpdateGameCarPlayerSplineProgress_00469683:
        MOV dword ptr [esp + 8], esi
    UpdateGameCarPlayerSplineProgress_00469687:
        MOV dword ptr [esp + 0xc], eax
    UpdateGameCarPlayerSplineProgress_0046968b:
        CALL WriteGameRoadFrame
    UpdateGameCarPlayerSplineProgress_00469690:
        FLD dword ptr [esp + 0x98]
    UpdateGameCarPlayerSplineProgress_00469697:
        FSUB dword ptr [esp + 0x48]
    UpdateGameCarPlayerSplineProgress_0046969b:
        FLD dword ptr [esp + 0x9c]
    UpdateGameCarPlayerSplineProgress_004696a2:
        FLD st(1)
    UpdateGameCarPlayerSplineProgress_004696a4:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_004696a6:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004696a8:
        FSUB dword ptr [esp + 0x44]
    UpdateGameCarPlayerSplineProgress_004696ac:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_004696ae:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004696b0:
        FLD dword ptr [esp + 0xa0]
    UpdateGameCarPlayerSplineProgress_004696b7:
        FSUB dword ptr [esp + 0x4c]
    UpdateGameCarPlayerSplineProgress_004696bb:
        FLD st(0)
    UpdateGameCarPlayerSplineProgress_004696bd:
        FMUL st(0), st(0)
    UpdateGameCarPlayerSplineProgress_004696bf:
        FADDP st(2), st(0)
    UpdateGameCarPlayerSplineProgress_004696c1:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004696c3:
        FSQRT
    UpdateGameCarPlayerSplineProgress_004696c5:
        FLD dword ptr [esp + 0x94]
    UpdateGameCarPlayerSplineProgress_004696cc:
        FCHS
    UpdateGameCarPlayerSplineProgress_004696ce:
        FMULP st(3), st(0)
    UpdateGameCarPlayerSplineProgress_004696d0:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004696d2:
        FMUL dword ptr [esp + 0x8c]
    UpdateGameCarPlayerSplineProgress_004696d9:
        FADDP st(2), st(0)
    UpdateGameCarPlayerSplineProgress_004696db:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004696dd:
        FCOMP dword ptr [carplayerLiteral_008fa89c]
    UpdateGameCarPlayerSplineProgress_004696e3:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004696e5:
        SAHF
    UpdateGameCarPlayerSplineProgress_004696e6:
        JBE UpdateGameCarPlayerSplineProgress_004696fa
    UpdateGameCarPlayerSplineProgress_004696e8:
        FCHS
    UpdateGameCarPlayerSplineProgress_004696ea:
        FSTP dword ptr [ebp + 0xc]
    UpdateGameCarPlayerSplineProgress_004696ed:
        ADD esp, 0xa8
    UpdateGameCarPlayerSplineProgress_004696f3:
        POP ebx
    UpdateGameCarPlayerSplineProgress_004696f4:
        POP ebp
    UpdateGameCarPlayerSplineProgress_004696f5:
        POP esi
    UpdateGameCarPlayerSplineProgress_004696f6:
        POP edi
    UpdateGameCarPlayerSplineProgress_004696f7:
        RET 4
    UpdateGameCarPlayerSplineProgress_004696fa:
        FSTP dword ptr [ebp + 0xc]
    UpdateGameCarPlayerSplineProgress_004696fd:
        ADD esp, 0xa8
    UpdateGameCarPlayerSplineProgress_00469703:
        POP ebx
    UpdateGameCarPlayerSplineProgress_00469704:
        POP ebp
    UpdateGameCarPlayerSplineProgress_00469705:
        POP esi
    UpdateGameCarPlayerSplineProgress_00469706:
        POP edi
    UpdateGameCarPlayerSplineProgress_00469707:
        RET 4
    UpdateGameCarPlayerSplineProgress_0046970a:
        MOV edi, ebp
    UpdateGameCarPlayerSplineProgress_0046970c:
        MOV ebp, dword ptr [esp + 0x20]
    UpdateGameCarPlayerSplineProgress_00469710:
        FSUBR st(2), st(0)
    UpdateGameCarPlayerSplineProgress_00469712:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469714:
        FDIV dword ptr [edx]
    UpdateGameCarPlayerSplineProgress_00469716:
        FADD dword ptr [carplayerLiteral_008fa8a8]
    UpdateGameCarPlayerSplineProgress_0046971c:
        JMP UpdateGameCarPlayerSplineProgress_00469017
    UpdateGameCarPlayerSplineProgress_00469721:
        MOV ebp, dword ptr [esp + 0x20]
    UpdateGameCarPlayerSplineProgress_00469725:
        FSUBR st(0), st(2)
    UpdateGameCarPlayerSplineProgress_00469727:
        MOV edi, ecx
    UpdateGameCarPlayerSplineProgress_00469729:
        FDIV dword ptr [edx]
    UpdateGameCarPlayerSplineProgress_0046972b:
        FADD dword ptr [carplayerLiteral_008fa8a8]
    UpdateGameCarPlayerSplineProgress_00469731:
        JMP UpdateGameCarPlayerSplineProgress_00469017
    UpdateGameCarPlayerSplineProgress_00469736:
        MOV edi, ebp
    UpdateGameCarPlayerSplineProgress_00469738:
        MOV ebp, dword ptr [esp + 0x20]
    UpdateGameCarPlayerSplineProgress_0046973c:
        FSUBRP st(6), st(0)
    UpdateGameCarPlayerSplineProgress_0046973e:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_00469740:
        FDIV dword ptr [edx]
    UpdateGameCarPlayerSplineProgress_00469742:
        FADD st(0), st(3)
    UpdateGameCarPlayerSplineProgress_00469744:
        FSTP dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_0046974b:
        JMP UpdateGameCarPlayerSplineProgress_00469312
    UpdateGameCarPlayerSplineProgress_00469750:
        MOV ebp, dword ptr [esp + 0x20]
    UpdateGameCarPlayerSplineProgress_00469754:
        FSUBP st(6), st(0)
    UpdateGameCarPlayerSplineProgress_00469756:
        MOV edi, ecx
    UpdateGameCarPlayerSplineProgress_00469758:
        FXCH st(5)
    UpdateGameCarPlayerSplineProgress_0046975a:
        FDIV dword ptr [edx]
    UpdateGameCarPlayerSplineProgress_0046975c:
        FADD st(0), st(3)
    UpdateGameCarPlayerSplineProgress_0046975e:
        FSTP dword ptr [esp + 0xa4]
    UpdateGameCarPlayerSplineProgress_00469765:
        JMP UpdateGameCarPlayerSplineProgress_00469312
    UpdateGameCarPlayerSplineProgress_0046976a:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046976c:
        FSTP st(3)
    UpdateGameCarPlayerSplineProgress_0046976e:
        FSTP st(2)
    UpdateGameCarPlayerSplineProgress_00469770:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469772:
        FLD dword ptr [esp + 0x40]
    UpdateGameCarPlayerSplineProgress_00469776:
        FLD dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_0046977c:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_0046977e:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_00469780:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469782:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469784:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_00469786:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469788:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_0046978a:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_0046978c:
        SAHF
    UpdateGameCarPlayerSplineProgress_0046978d:
        JE UpdateGameCarPlayerSplineProgress_004697ec
    UpdateGameCarPlayerSplineProgress_0046978f:
        FSUBR st(0), st(2)
    UpdateGameCarPlayerSplineProgress_00469791:
        FLD st(3)
    UpdateGameCarPlayerSplineProgress_00469793:
        FLD dword ptr [carplayerLiteral_008fa8b0]
    UpdateGameCarPlayerSplineProgress_00469799:
        FMUL st(1), st(0)
    UpdateGameCarPlayerSplineProgress_0046979b:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046979d:
        FCOMP st(2)
    UpdateGameCarPlayerSplineProgress_0046979f:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004697a1:
        SAHF
    UpdateGameCarPlayerSplineProgress_004697a2:
        JAE UpdateGameCarPlayerSplineProgress_004697aa
    UpdateGameCarPlayerSplineProgress_004697a4:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004697a6:
        FSUB st(0), st(3)
    UpdateGameCarPlayerSplineProgress_004697a8:
        JMP UpdateGameCarPlayerSplineProgress_004697b9
    UpdateGameCarPlayerSplineProgress_004697aa:
        FLD st(4)
    UpdateGameCarPlayerSplineProgress_004697ac:
        FCHS
    UpdateGameCarPlayerSplineProgress_004697ae:
        FMULP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004697b0:
        FCOMP st(1)
    UpdateGameCarPlayerSplineProgress_004697b2:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004697b4:
        SAHF
    UpdateGameCarPlayerSplineProgress_004697b5:
        JBE UpdateGameCarPlayerSplineProgress_004697b9
    UpdateGameCarPlayerSplineProgress_004697b7:
        FADD st(0), st(3)
    UpdateGameCarPlayerSplineProgress_004697b9:
        FSTP st(3)
    UpdateGameCarPlayerSplineProgress_004697bb:
        FCOM st(2)
    UpdateGameCarPlayerSplineProgress_004697bd:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004697bf:
        SAHF
    UpdateGameCarPlayerSplineProgress_004697c0:
        JBE UpdateGameCarPlayerSplineProgress_004697d2
    UpdateGameCarPlayerSplineProgress_004697c2:
        FLD st(2)
    UpdateGameCarPlayerSplineProgress_004697c4:
        FSUBR dword ptr [ebp + 0x8c]
    UpdateGameCarPlayerSplineProgress_004697ca:
        FSTP dword ptr [ebp + 0x8c]
    UpdateGameCarPlayerSplineProgress_004697d0:
        JMP UpdateGameCarPlayerSplineProgress_004697d8
    UpdateGameCarPlayerSplineProgress_004697d2:
        FST dword ptr [ebp + 0x8c]
    UpdateGameCarPlayerSplineProgress_004697d8:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004697da:
        FADD dword ptr [ebp + 0x94]
    UpdateGameCarPlayerSplineProgress_004697e0:
        FST dword ptr [ebp + 0x94]
    UpdateGameCarPlayerSplineProgress_004697e6:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_004697e8:
        FXCH st(3)
    UpdateGameCarPlayerSplineProgress_004697ea:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_004697ec:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_004697ee:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_004697f0:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_004697f2:
        SAHF
    UpdateGameCarPlayerSplineProgress_004697f3:
        JA UpdateGameCarPlayerSplineProgress_004697fb
    UpdateGameCarPlayerSplineProgress_004697f5:
        JMP UpdateGameCarPlayerSplineProgress_00469856
    UpdateGameCarPlayerSplineProgress_004697f7:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_004697f9:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004697fb:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_004697fd:
        FADDP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_004697ff:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00469801:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469803:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469804:
        FST dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_0046980a:
        JB UpdateGameCarPlayerSplineProgress_004697f7
    UpdateGameCarPlayerSplineProgress_0046980c:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046980e:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_00469810:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469812:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00469814:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469816:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469817:
        JBE UpdateGameCarPlayerSplineProgress_0046985a
    UpdateGameCarPlayerSplineProgress_00469819:
        FSUBRP st(1), st(0)
    UpdateGameCarPlayerSplineProgress_0046981b:
        FST dword ptr [ebp + 0x90]
    UpdateGameCarPlayerSplineProgress_00469821:
        FLD dword ptr [ebx]
    UpdateGameCarPlayerSplineProgress_00469823:
        FCOM st(1)
    UpdateGameCarPlayerSplineProgress_00469825:
        FNSTSW ax
    UpdateGameCarPlayerSplineProgress_00469827:
        SAHF
    UpdateGameCarPlayerSplineProgress_00469828:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046982a:
        JB UpdateGameCarPlayerSplineProgress_00469819
    UpdateGameCarPlayerSplineProgress_0046982c:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046982e:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469830:
        JMP UpdateGameCarPlayerSplineProgress_0046954c
    UpdateGameCarPlayerSplineProgress_00469835:
        FSTP st(2)
    UpdateGameCarPlayerSplineProgress_00469837:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_00469839:
        JMP UpdateGameCarPlayerSplineProgress_0046911e
    UpdateGameCarPlayerSplineProgress_0046983e:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469840:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469842:
        JMP UpdateGameCarPlayerSplineProgress_00469786
    UpdateGameCarPlayerSplineProgress_00469847:
        FSTP st(6)
    UpdateGameCarPlayerSplineProgress_00469849:
        FXCH st(4)
    UpdateGameCarPlayerSplineProgress_0046984b:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_0046984d:
        FXCH st(2)
    UpdateGameCarPlayerSplineProgress_0046984f:
        FXCH st(1)
    UpdateGameCarPlayerSplineProgress_00469851:
        JMP UpdateGameCarPlayerSplineProgress_0046922f
    UpdateGameCarPlayerSplineProgress_00469856:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_00469858:
        JMP UpdateGameCarPlayerSplineProgress_00469812
    UpdateGameCarPlayerSplineProgress_0046985a:
        FSTP st(1)
    UpdateGameCarPlayerSplineProgress_0046985c:
        FSTP st(0)
    UpdateGameCarPlayerSplineProgress_0046985e:
        JMP UpdateGameCarPlayerSplineProgress_0046954c
    }
}
__declspec(naked) void __fastcall UpdateGameCarPlayerPathProgress(NativeGameCarPlayer*, void*, float) { //00469864
    __asm {
    UpdateGameCarPlayerPathProgress_00469864:
        PUSH ebx
    UpdateGameCarPlayerPathProgress_00469865:
        SUB esp, 0x74
    UpdateGameCarPlayerPathProgress_00469868:
        MOV ebx, ecx
    UpdateGameCarPlayerPathProgress_0046986a:
        MOV ecx, dword ptr [ebx + 8]
    UpdateGameCarPlayerPathProgress_0046986d:
        MOV eax, dword ptr [ecx]
    UpdateGameCarPlayerPathProgress_0046986f:
        LEA edx, [esp]
    UpdateGameCarPlayerPathProgress_00469872:
        PUSH edx
    UpdateGameCarPlayerPathProgress_00469873:
        CALL dword ptr [eax]
    UpdateGameCarPlayerPathProgress_00469875:
        MOV edx, dword ptr [esp + 0x24]
    UpdateGameCarPlayerPathProgress_00469879:
        MOV eax, dword ptr [esp + 0x28]
    UpdateGameCarPlayerPathProgress_0046987d:
        MOV dword ptr [esp + 0x48], edx
    UpdateGameCarPlayerPathProgress_00469881:
        MOV edx, dword ptr [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_00469884:
        MOV dword ptr [esp + 0x4c], eax
    UpdateGameCarPlayerPathProgress_00469888:
        MOV eax, dword ptr [esp + 0x2c]
    UpdateGameCarPlayerPathProgress_0046988c:
        MOV dword ptr [esp + 0x50], eax
    UpdateGameCarPlayerPathProgress_00469890:
        MOVZX eax, byte ptr [ebx + 0x70]
    UpdateGameCarPlayerPathProgress_00469894:
        TEST eax, eax
    UpdateGameCarPlayerPathProgress_00469896:
        FLD dword ptr [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_00469899:
        FSTP dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_0046989d:
        JNE UpdateGameCarPlayerPathProgress_004698d4
    UpdateGameCarPlayerPathProgress_0046989f:
        MOV eax, dword ptr [ebx + 0x28]
    UpdateGameCarPlayerPathProgress_004698a2:
        TEST eax, eax
    UpdateGameCarPlayerPathProgress_004698a4:
        JL UpdateGameCarPlayerPathProgress_004698d4
    UpdateGameCarPlayerPathProgress_004698a6:
        MOV dword ptr [esp + 0x70], esi
    UpdateGameCarPlayerPathProgress_004698aa:
        LEA esi, [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_004698ad:
        LEA ecx, [esp + 0x3c]
    UpdateGameCarPlayerPathProgress_004698b1:
        PUSH esi
    UpdateGameCarPlayerPathProgress_004698b2:
        PUSH ecx
    UpdateGameCarPlayerPathProgress_004698b3:
        LEA esi, [esp + 0x50]
    UpdateGameCarPlayerPathProgress_004698b7:
        MOV ecx, dword ptr [ebx + 0x24]
    UpdateGameCarPlayerPathProgress_004698ba:
        PUSH esi
    UpdateGameCarPlayerPathProgress_004698bb:
        PUSH dword ptr [ebx + 0xcc]
    UpdateGameCarPlayerPathProgress_004698c1:
        PUSH edx
    UpdateGameCarPlayerPathProgress_004698c2:
        PUSH eax
    UpdateGameCarPlayerPathProgress_004698c3:
        MOV esi, dword ptr [esp + 0x88]
    UpdateGameCarPlayerPathProgress_004698ca:
        CALL FindGameCarPathParameterInRange
    UpdateGameCarPlayerPathProgress_004698cf:
        MOV dword ptr [ebx + 0x28], eax
    UpdateGameCarPlayerPathProgress_004698d2:
        JMP UpdateGameCarPlayerPathProgress_004698f1
    UpdateGameCarPlayerPathProgress_004698d4:
        LEA eax, [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_004698d7:
        LEA ecx, [esp + 0x48]
    UpdateGameCarPlayerPathProgress_004698db:
        LEA edx, [esp + 0x3c]
    UpdateGameCarPlayerPathProgress_004698df:
        PUSH eax
    UpdateGameCarPlayerPathProgress_004698e0:
        PUSH edx
    UpdateGameCarPlayerPathProgress_004698e1:
        PUSH ecx
    UpdateGameCarPlayerPathProgress_004698e2:
        MOV ecx, dword ptr [ebx + 0x24]
    UpdateGameCarPlayerPathProgress_004698e5:
        CALL FindGameCarPathParameter
    UpdateGameCarPlayerPathProgress_004698ea:
        MOV dword ptr [ebx + 0x28], eax
    UpdateGameCarPlayerPathProgress_004698ed:
        MOV byte ptr [ebx + 0x70], 0
    UpdateGameCarPlayerPathProgress_004698f1:
        LEA edx, [esp + 0x30]
    UpdateGameCarPlayerPathProgress_004698f5:
        MOV ecx, dword ptr [ebx + 0x24]
    UpdateGameCarPlayerPathProgress_004698f8:
        PUSH dword ptr [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_004698fb:
        PUSH eax
    UpdateGameCarPlayerPathProgress_004698fc:
        PUSH edx
    UpdateGameCarPlayerPathProgress_004698fd:
        CALL WriteGameCarPathTangent
    UpdateGameCarPlayerPathProgress_00469902:
        FLD dword ptr [esp + 0x3c]
    UpdateGameCarPlayerPathProgress_00469906:
        FSUB dword ptr [esp + 0x48]
    UpdateGameCarPlayerPathProgress_0046990a:
        FLD dword ptr [esp + 0x40]
    UpdateGameCarPlayerPathProgress_0046990e:
        FLD st(1)
    UpdateGameCarPlayerPathProgress_00469910:
        FMUL st(0), st(0)
    UpdateGameCarPlayerPathProgress_00469912:
        FXCH st(1)
    UpdateGameCarPlayerPathProgress_00469914:
        FSUB dword ptr [esp + 0x4c]
    UpdateGameCarPlayerPathProgress_00469918:
        FMUL st(0), st(0)
    UpdateGameCarPlayerPathProgress_0046991a:
        FADDP st(1), st(0)
    UpdateGameCarPlayerPathProgress_0046991c:
        FLD dword ptr [esp + 0x44]
    UpdateGameCarPlayerPathProgress_00469920:
        FSUB dword ptr [esp + 0x50]
    UpdateGameCarPlayerPathProgress_00469924:
        FLD st(0)
    UpdateGameCarPlayerPathProgress_00469926:
        FMUL st(0), st(0)
    UpdateGameCarPlayerPathProgress_00469928:
        FADDP st(2), st(0)
    UpdateGameCarPlayerPathProgress_0046992a:
        FXCH st(1)
    UpdateGameCarPlayerPathProgress_0046992c:
        FSQRT
    UpdateGameCarPlayerPathProgress_0046992e:
        FLD dword ptr [esp + 0x38]
    UpdateGameCarPlayerPathProgress_00469932:
        FCHS
    UpdateGameCarPlayerPathProgress_00469934:
        FMULP st(3), st(0)
    UpdateGameCarPlayerPathProgress_00469936:
        FLD dword ptr [esp + 0x30]
    UpdateGameCarPlayerPathProgress_0046993a:
        FMULP st(2), st(0)
    UpdateGameCarPlayerPathProgress_0046993c:
        FXCH st(1)
    UpdateGameCarPlayerPathProgress_0046993e:
        FADDP st(2), st(0)
    UpdateGameCarPlayerPathProgress_00469940:
        FLD dword ptr [carplayerLiteral_008fa8b4]
    UpdateGameCarPlayerPathProgress_00469946:
        FXCH st(2)
    UpdateGameCarPlayerPathProgress_00469948:
        FCOMP st(2)
    UpdateGameCarPlayerPathProgress_0046994a:
        FNSTSW ax
    UpdateGameCarPlayerPathProgress_0046994c:
        SAHF
    UpdateGameCarPlayerPathProgress_0046994d:
        JBE UpdateGameCarPlayerPathProgress_00469956
    UpdateGameCarPlayerPathProgress_0046994f:
        FCHS
    UpdateGameCarPlayerPathProgress_00469951:
        FSTP dword ptr [ebx + 0xc]
    UpdateGameCarPlayerPathProgress_00469954:
        JMP UpdateGameCarPlayerPathProgress_00469959
    UpdateGameCarPlayerPathProgress_00469956:
        FSTP dword ptr [ebx + 0xc]
    UpdateGameCarPlayerPathProgress_00469959:
        FLD dword ptr [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_0046995c:
        MOV edx, dword ptr [ebx + 0x24]
    UpdateGameCarPlayerPathProgress_0046995f:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_00469963:
        FSUBR st(0), st(1)
    UpdateGameCarPlayerPathProgress_00469965:
        FST dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_00469969:
        FLD dword ptr [edx + 0x20]
    UpdateGameCarPlayerPathProgress_0046996c:
        FLD dword ptr [carplayerLiteral_008fa8b8]
    UpdateGameCarPlayerPathProgress_00469972:
        FLD st(1)
    UpdateGameCarPlayerPathProgress_00469974:
        FMUL st(0), st(1)
    UpdateGameCarPlayerPathProgress_00469976:
        FCOMP st(3)
    UpdateGameCarPlayerPathProgress_00469978:
        FXCH st(2)
    UpdateGameCarPlayerPathProgress_0046997a:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_0046997c:
        FNSTSW ax
    UpdateGameCarPlayerPathProgress_0046997e:
        SAHF
    UpdateGameCarPlayerPathProgress_0046997f:
        JAE UpdateGameCarPlayerPathProgress_0046998f
    UpdateGameCarPlayerPathProgress_00469981:
        FSTP st(1)
    UpdateGameCarPlayerPathProgress_00469983:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_00469987:
        FSUB st(0), st(1)
    UpdateGameCarPlayerPathProgress_00469989:
        FSTP dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_0046998d:
        JMP UpdateGameCarPlayerPathProgress_004699ae
    UpdateGameCarPlayerPathProgress_0046998f:
        FLD st(0)
    UpdateGameCarPlayerPathProgress_00469991:
        FCHS
    UpdateGameCarPlayerPathProgress_00469993:
        FMULP st(2), st(0)
    UpdateGameCarPlayerPathProgress_00469995:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_00469999:
        FCOMP st(2)
    UpdateGameCarPlayerPathProgress_0046999b:
        FXCH st(1)
    UpdateGameCarPlayerPathProgress_0046999d:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_0046999f:
        FNSTSW ax
    UpdateGameCarPlayerPathProgress_004699a1:
        SAHF
    UpdateGameCarPlayerPathProgress_004699a2:
        JAE UpdateGameCarPlayerPathProgress_004699ae
    UpdateGameCarPlayerPathProgress_004699a4:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_004699a8:
        FADD st(0), st(1)
    UpdateGameCarPlayerPathProgress_004699aa:
        FSTP dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_004699ae:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_004699b0:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_004699b4:
        FADD dword ptr [ebx + 0x34]
    UpdateGameCarPlayerPathProgress_004699b7:
        FST dword ptr [ebx + 0x34]
    UpdateGameCarPlayerPathProgress_004699ba:
        FLD dword ptr [ebx + 0x30]
    UpdateGameCarPlayerPathProgress_004699bd:
        FCOM st(1)
    UpdateGameCarPlayerPathProgress_004699bf:
        FNSTSW ax
    UpdateGameCarPlayerPathProgress_004699c1:
        SAHF
    UpdateGameCarPlayerPathProgress_004699c2:
        JAE UpdateGameCarPlayerPathProgress_004699d1
    UpdateGameCarPlayerPathProgress_004699c4:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_004699c6:
        FSTP st(2)
    UpdateGameCarPlayerPathProgress_004699c8:
        FLD st(1)
    UpdateGameCarPlayerPathProgress_004699ca:
        FXCH st(2)
    UpdateGameCarPlayerPathProgress_004699cc:
        FST dword ptr [ebx + 0x30]
    UpdateGameCarPlayerPathProgress_004699cf:
        JMP UpdateGameCarPlayerPathProgress_004699fa
    UpdateGameCarPlayerPathProgress_004699d1:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_004699d5:
        FCOMP st(4)
    UpdateGameCarPlayerPathProgress_004699d7:
        FXCH st(3)
    UpdateGameCarPlayerPathProgress_004699d9:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_004699db:
        FNSTSW ax
    UpdateGameCarPlayerPathProgress_004699dd:
        SAHF
    UpdateGameCarPlayerPathProgress_004699de:
        JBE UpdateGameCarPlayerPathProgress_004699ea
    UpdateGameCarPlayerPathProgress_004699e0:
        XOR eax, eax
    UpdateGameCarPlayerPathProgress_004699e2:
        MOV dword ptr [ebx + 0x8c], eax
    UpdateGameCarPlayerPathProgress_004699e8:
        JMP UpdateGameCarPlayerPathProgress_004699fa
    UpdateGameCarPlayerPathProgress_004699ea:
        FLD dword ptr [esp + 0x6c]
    UpdateGameCarPlayerPathProgress_004699ee:
        FSUBR dword ptr [ebx + 0x8c]
    UpdateGameCarPlayerPathProgress_004699f4:
        FSTP dword ptr [ebx + 0x8c]
    UpdateGameCarPlayerPathProgress_004699fa:
        FLD dword ptr [edx + 0x20]
    UpdateGameCarPlayerPathProgress_004699fd:
        FLD dword ptr [carplayerLiteral_008fa8bc]
    UpdateGameCarPlayerPathProgress_00469a03:
        FCOM st(1)
    UpdateGameCarPlayerPathProgress_00469a05:
        FNSTSW ax
    UpdateGameCarPlayerPathProgress_00469a07:
        SAHF
    UpdateGameCarPlayerPathProgress_00469a08:
        JBE UpdateGameCarPlayerPathProgress_00469a1c
    UpdateGameCarPlayerPathProgress_00469a0a:
        FSTP st(1)
    UpdateGameCarPlayerPathProgress_00469a0c:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_00469a0e:
        MOV ecx, 1
    UpdateGameCarPlayerPathProgress_00469a13:
        MOV dword ptr [ebx + 0x38], 1
    UpdateGameCarPlayerPathProgress_00469a1a:
        JMP UpdateGameCarPlayerPathProgress_00469a47
    UpdateGameCarPlayerPathProgress_00469a1c:
        FXCH st(1)
    UpdateGameCarPlayerPathProgress_00469a1e:
        FDIVR st(0), st(2)
    UpdateGameCarPlayerPathProgress_00469a20:
        FADDP st(1), st(0)
    UpdateGameCarPlayerPathProgress_00469a22:
        FNSTCW word ptr [esp + 0x54]
    UpdateGameCarPlayerPathProgress_00469a26:
        MOVZX eax, word ptr [esp + 0x54]
    UpdateGameCarPlayerPathProgress_00469a2b:
        OR eax, 0xc00
    UpdateGameCarPlayerPathProgress_00469a30:
        MOV dword ptr [esp + 0x5c], eax
    UpdateGameCarPlayerPathProgress_00469a34:
        FLDCW word ptr [esp + 0x5c]
    UpdateGameCarPlayerPathProgress_00469a38:
        FISTP dword ptr [esp + 0x64]
    UpdateGameCarPlayerPathProgress_00469a3c:
        FLDCW word ptr [esp + 0x54]
    UpdateGameCarPlayerPathProgress_00469a40:
        MOV ecx, dword ptr [esp + 0x64]
    UpdateGameCarPlayerPathProgress_00469a44:
        MOV dword ptr [ebx + 0x38], ecx
    UpdateGameCarPlayerPathProgress_00469a47:
        MOV edx, dword ptr [ebx + 0x3c]
    UpdateGameCarPlayerPathProgress_00469a4a:
        CMP ecx, edx
    UpdateGameCarPlayerPathProgress_00469a4c:
        FXCH st(1)
    UpdateGameCarPlayerPathProgress_00469a4e:
        FXCH st(2)
    UpdateGameCarPlayerPathProgress_00469a50:
        JLE UpdateGameCarPlayerPathProgress_00469a74
    UpdateGameCarPlayerPathProgress_00469a52:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_00469a54:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_00469a56:
        FSTP st(0)
    UpdateGameCarPlayerPathProgress_00469a58:
        MOV eax, dword ptr [ebx]
    UpdateGameCarPlayerPathProgress_00469a5a:
        NEG edx
    UpdateGameCarPlayerPathProgress_00469a5c:
        ADD edx, ecx
    UpdateGameCarPlayerPathProgress_00469a5e:
        PUSH edx
    UpdateGameCarPlayerPathProgress_00469a5f:
        PUSH ecx
    UpdateGameCarPlayerPathProgress_00469a60:
        MOV ecx, ebx
    UpdateGameCarPlayerPathProgress_00469a62:
        CALL dword ptr [eax + 0x24]
    UpdateGameCarPlayerPathProgress_00469a65:
        MOV eax, dword ptr [ebx + 0x38]
    UpdateGameCarPlayerPathProgress_00469a68:
        MOV dword ptr [ebx + 0x3c], eax
    UpdateGameCarPlayerPathProgress_00469a6b:
        FLD dword ptr [ebx + 0x2c]
    UpdateGameCarPlayerPathProgress_00469a6e:
        FLD dword ptr [ebx + 0x34]
    UpdateGameCarPlayerPathProgress_00469a71:
        FLD dword ptr [ebx + 0x30]
    UpdateGameCarPlayerPathProgress_00469a74:
        FXCH st(2)
    UpdateGameCarPlayerPathProgress_00469a76:
        FST dword ptr [ebx + 0x88]
    UpdateGameCarPlayerPathProgress_00469a7c:
        FSTP dword ptr [ebx + 0x90]
    UpdateGameCarPlayerPathProgress_00469a82:
        FSTP dword ptr [ebx + 0x94]
    UpdateGameCarPlayerPathProgress_00469a88:
        FSTP dword ptr [ebx + 0xc4]
    UpdateGameCarPlayerPathProgress_00469a8e:
        ADD esp, 0x74
    UpdateGameCarPlayerPathProgress_00469a91:
        POP ebx
    UpdateGameCarPlayerPathProgress_00469a92:
        RET 4
    }
}
__declspec(naked) void __fastcall UpdateGameCarPlayerRoad(NativeGameCarPlayer*, void*, float) { //00468d98
    __asm {
    UpdateGameCarPlayerRoad_00468d98:
        PUSH esi
    UpdateGameCarPlayerRoad_00468d99:
        MOV esi, ecx
    UpdateGameCarPlayerRoad_00468d9b:
        CMP dword ptr [esi + 0x24], 0
    UpdateGameCarPlayerRoad_00468d9f:
        JE UpdateGameCarPlayerRoad_00468db1
    UpdateGameCarPlayerRoad_00468da1:
        MOV eax, dword ptr [esp + 8]
    UpdateGameCarPlayerRoad_00468da5:
        MOV ecx, esi
    UpdateGameCarPlayerRoad_00468da7:
        PUSH eax
    UpdateGameCarPlayerRoad_00468da8:
        CALL UpdateGameCarPlayerPathProgress
    UpdateGameCarPlayerRoad_00468dad:
        POP esi
    UpdateGameCarPlayerRoad_00468dae:
        RET 4
    UpdateGameCarPlayerRoad_00468db1:
        CALL carPlayerRoadRegistry
    UpdateGameCarPlayerRoad_00468db6:
        MOV ecx, eax
    UpdateGameCarPlayerRoad_00468db8:
        CALL carPlayerRoadCount
    UpdateGameCarPlayerRoad_00468dbd:
        TEST eax, eax
    UpdateGameCarPlayerRoad_00468dbf:
        JE UpdateGameCarPlayerRoad_00468dad
    UpdateGameCarPlayerRoad_00468dc1:
        MOV eax, dword ptr [esp + 8]
    UpdateGameCarPlayerRoad_00468dc5:
        MOV ecx, esi
    UpdateGameCarPlayerRoad_00468dc7:
        PUSH eax
    UpdateGameCarPlayerRoad_00468dc8:
        CALL UpdateGameCarPlayerSplineProgress
    UpdateGameCarPlayerRoad_00468dcd:
        POP esi
    UpdateGameCarPlayerRoad_00468dce:
        RET 4
    }
}
__declspec(naked) void __fastcall AdvanceGameCarPlayerRating(NativeCarPlayerRating*, void*, float) { //004dab18
    __asm {
    AdvanceGameCarPlayerRating_004dab18:
        MOV eax, dword ptr [ecx + 0x10]
    AdvanceGameCarPlayerRating_004dab1b:
        AND eax, 0xfffffffc
    AdvanceGameCarPlayerRating_004dab1e:
        MOV edx, dword ptr [ecx]
    AdvanceGameCarPlayerRating_004dab20:
        MOV dword ptr [ecx + 0x10], eax
    AdvanceGameCarPlayerRating_004dab23:
        MOV eax, dword ptr [edx + 0x3c]
    AdvanceGameCarPlayerRating_004dab26:
        CMP eax, dword ptr [ecx + 4]
    AdvanceGameCarPlayerRating_004dab29:
        JNE AdvanceGameCarPlayerRating_004dab30
    AdvanceGameCarPlayerRating_004dab2b:
        FLD dword ptr [ecx + 8]
    AdvanceGameCarPlayerRating_004dab2e:
        JMP AdvanceGameCarPlayerRating_004dab7a
    AdvanceGameCarPlayerRating_004dab30:
        MOV dword ptr [ecx + 4], eax
    AdvanceGameCarPlayerRating_004dab33:
        FLD dword ptr [ecx + 0xc]
    AdvanceGameCarPlayerRating_004dab36:
        FLD dword ptr [carplayerLiteral_008fbcb0]
    AdvanceGameCarPlayerRating_004dab3c:
        FCOM st(1)
    AdvanceGameCarPlayerRating_004dab3e:
        FNSTSW ax
    AdvanceGameCarPlayerRating_004dab40:
        SAHF
    AdvanceGameCarPlayerRating_004dab41:
        JE AdvanceGameCarPlayerRating_004dab84
    AdvanceGameCarPlayerRating_004dab43:
        FLD dword ptr [ecx + 8]
    AdvanceGameCarPlayerRating_004dab46:
        FCOM st(2)
    AdvanceGameCarPlayerRating_004dab48:
        FNSTSW ax
    AdvanceGameCarPlayerRating_004dab4a:
        SAHF
    AdvanceGameCarPlayerRating_004dab4b:
        JAE AdvanceGameCarPlayerRating_004dab76
    AdvanceGameCarPlayerRating_004dab4d:
        FSTP st(2)
    AdvanceGameCarPlayerRating_004dab4f:
        FXCH st(1)
    AdvanceGameCarPlayerRating_004dab51:
        FST dword ptr [ecx + 0xc]
    AdvanceGameCarPlayerRating_004dab54:
        PUSH edx
        MOV edx, dword ptr [carPlayerBestLapWord]
        FLD dword ptr [edx]
        POP edx
    AdvanceGameCarPlayerRating_004dab5a:
        FCOM st(2)
    AdvanceGameCarPlayerRating_004dab5c:
        FNSTSW ax
    AdvanceGameCarPlayerRating_004dab5e:
        SAHF
    AdvanceGameCarPlayerRating_004dab5f:
        FXCH st(2)
    AdvanceGameCarPlayerRating_004dab61:
        FXCH st(1)
    AdvanceGameCarPlayerRating_004dab63:
        JE AdvanceGameCarPlayerRating_004dab6c
    AdvanceGameCarPlayerRating_004dab65:
        FCOM st(2)
    AdvanceGameCarPlayerRating_004dab67:
        FNSTSW ax
    AdvanceGameCarPlayerRating_004dab69:
        SAHF
    AdvanceGameCarPlayerRating_004dab6a:
        JAE AdvanceGameCarPlayerRating_004dab76
    AdvanceGameCarPlayerRating_004dab6c:
        FXCH st(2)
    AdvanceGameCarPlayerRating_004dab6e:
        FXCH st(2)
    AdvanceGameCarPlayerRating_004dab70:
        PUSH edx
        MOV edx, dword ptr [carPlayerBestLapWord]
        FST dword ptr [edx]
        POP edx
    AdvanceGameCarPlayerRating_004dab76:
        FSTP st(2)
    AdvanceGameCarPlayerRating_004dab78:
        FSTP st(1)
    AdvanceGameCarPlayerRating_004dab7a:
        FADD dword ptr [esp + 4]
    AdvanceGameCarPlayerRating_004dab7e:
        FSTP dword ptr [ecx + 8]
    AdvanceGameCarPlayerRating_004dab81:
        RET 4
    AdvanceGameCarPlayerRating_004dab84:
        FSTP st(1)
    AdvanceGameCarPlayerRating_004dab86:
        FLD dword ptr [ecx + 8]
    AdvanceGameCarPlayerRating_004dab89:
        FXCH st(1)
    AdvanceGameCarPlayerRating_004dab8b:
        JMP AdvanceGameCarPlayerRating_004dab4f
    }
}
__declspec(naked) void __fastcall UpdateGamePlayerMaximumScore(NativeScorePlayer*, void*, float) { //004f5598
    __asm {
    UpdateGamePlayerMaximumScore_004f5598:
        MOV edx, dword ptr [ecx + 0x90]
    UpdateGamePlayerMaximumScore_004f559e:
        FLD dword ptr [edx]
    UpdateGamePlayerMaximumScore_004f55a0:
        FADD dword ptr [edx + 4]
    UpdateGamePlayerMaximumScore_004f55a3:
        FADD dword ptr [edx + 8]
    UpdateGamePlayerMaximumScore_004f55a6:
        PUSH edx
        MOV edx, dword ptr [carPlayerMaximumScoreWord]
        FLD dword ptr [edx]
        POP edx
    UpdateGamePlayerMaximumScore_004f55ac:
        FCOM st(1)
    UpdateGamePlayerMaximumScore_004f55ae:
        FNSTSW ax
    UpdateGamePlayerMaximumScore_004f55b0:
        SAHF
    UpdateGamePlayerMaximumScore_004f55b1:
        JB UpdateGamePlayerMaximumScore_004f55b5
    UpdateGamePlayerMaximumScore_004f55b3:
        FST st(1)
    UpdateGamePlayerMaximumScore_004f55b5:
        FSTP st(0)
    UpdateGamePlayerMaximumScore_004f55b7:
        PUSH edx
        MOV edx, dword ptr [carPlayerMaximumScoreWord]
        FSTP dword ptr [edx]
        POP edx
    UpdateGamePlayerMaximumScore_004f55bd:
        RET 4
    }
}
// END CAR PLAYER SOURCE KERNELS

void AdvanceGameCarPlayer(NativeGameCarPlayer* value, float delta) {
    AdvanceGameCarPlayerBody(value, nullptr, delta);
}
}
