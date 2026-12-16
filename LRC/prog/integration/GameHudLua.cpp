#include "GameHudLua.h"
#include "integration/LrcLog.h"
#include "ScriptSys/LuaExceptionTransport.h"
#include "ScriptSys/ScriptRuntime.h"
#include "GameHudState.h"
#include "GameCarPlayerLuaNotifications.h"
#include "GameReplayLua.h"
#include "GameLuaDataBlock.h"
#include "GameLuaStrings.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerCar.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "game/ScorePlayerRanking.h"
#include "game/ScoreGameplayContext.h"
#include "game/scoremods.h"
#include "car/VehicleScoreDamage.h"
#include "gui/GameMenuController.h"
#include "ScriptSys/GameLuaRuntime.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace lrc::game {
void RegisterMinimapVisualLua(lua_State*); //00520fc4, first call of0052017c
void RegisterLifeBarVisualLua(lua_State*); //0052017c class portion, separate actual visual owner
namespace {
GameHudServices* activeHud = nullptr;
NativeScoreVehicle** hudSelectedCell;
ScoreNativeTable<NativeScorePlayer*>* hudSortedPlayers;
std::int32_t* hudPreviousTriesCell;
std::uint8_t* hudScriptReloadCell;
NativeScoreAllocator** hudStringAllocatorCell = &lrc_score_host::stringAllocator;
NativeScoreAllocator** hudScoreAllocatorCell = &lrc_score_host::scoreAllocator;
float* hudRaceElapsedCell;
ScoreHudTable* hudBonusTable;
void prepareHudBindings() {
    auto& state = GameHudServices::Required().state;
    hudSelectedCell = &state.selectedVehicle;
    hudSortedPlayers = &state.sortedPlayers;
    hudPreviousTriesCell = &state.previousSpeedLimitTries;
    hudScriptReloadCell = &state.scriptReloadAllowed;
    hudRaceElapsedCell = &GameCarPlayerServices::Required().state.raceElapsed;
    hudBonusTable = &ScoreGameplayContext::Required().hud;
}
//The naked arithmetic frame stays at its native offsets. Before every call,
//integer-only code copies it to this outer C++ lifetime witness. The native
//FS/CRT handler registration is excluded; C++ exceptions release the observed
//String/Tab storage through its captured allocator. No game code is executed.
struct HudFrameLifetime;
thread_local HudFrameLifetime* currentHudFrame = nullptr;
struct HudFrameLifetime {
    alignas(4) std::uint8_t snapshot[0x100];
    std::int32_t storageOffset;
    bool captured = false;
    HudFrameLifetime* previous;
    explicit HudFrameLifetime(std::int32_t offset) noexcept
        : storageOffset(offset), previous(currentHudFrame) { currentHudFrame = this; }
    ~HudFrameLifetime() noexcept(false) {
        currentHudFrame = previous;
        if (!captured) return;
        std::int32_t phase;
        std::memcpy(&phase, snapshot + 0xfc, 4);
        if (phase < 0) return;
        auto& table = *reinterpret_cast<NativeScoreString*>(snapshot + 0x100 + storageOffset);
        if (table.characters) table.allocator->methods->release(table.allocator, table.characters);
    }
    void PublishMutation(const void* receiver) noexcept {
        std::memcpy(snapshot + 0x100 + storageOffset, receiver, 0x10);
    }
};
//An exception from a formatter can follow mutation of the native receiver.
//Publish that header before it leaves the typed helper's active stack frame.
struct HudMutationLifetime {
    NativeScoreString* receiver;
    ~HudMutationLifetime() noexcept {
        if (currentHudFrame) currentHudFrame->PublishMutation(receiver);
    }
};
double __fastcall hudLuaNumber(lua_State* state, std::int32_t index) { return lua_tonumber(state, index); }
const char* __fastcall hudLuaString(lua_State* state, std::int32_t index) { return lua_tostring(state, index); }
std::int32_t __fastcall hudLuaBoolean(lua_State* state, std::int32_t index) { return lua_toboolean(state, index); }
void __fastcall hudPushNumber(lua_State* state, void*, double value) { lua_pushnumber(state, value); }
void __fastcall hudPushString(lua_State* state, const char* value) { lua_pushstring(state, value); }
void __fastcall hudPushBoolean(lua_State* state, std::int32_t value) { lua_pushboolean(state, value); }
void __fastcall hudRemoveBonus(ScoreHudTable* table, void*, std::int32_t handle) { table->remove(handle); }
NativeScoreRaceRegistry* hudRaceRegistry() { return &NativeTrackCatalog(); }
NativeScoreRace* __fastcall hudCurrentRace(NativeScoreRaceRegistry* table, void*) { return table->getCurrentRace(); }
NativeScoreRaceGroup* __fastcall hudRaceGroup(NativeScoreRaceRegistry* table, void*, std::int32_t index) { return table->getGroup(index); }
NativeScoreRace* __fastcall hudGroupRace(NativeScoreRaceGroup* group, void*, std::int32_t index) { return group->getRace(index); }
NativeCarPlayerRating* __fastcall hudCarRating(NativeGameCarPlayer* owner) { return owner->rating; } //004682fc
ScoreMods* __fastcall hudCarModifiers(NativeScoreModifierOwner* owner) { return owner->modifiers; } //00741e9c
bool __fastcall hudComboActive(ScoreCombo* combo, void*, std::int32_t channel) {
    return combo->isActive(channel, ScoreGameplayContext::Required().parameters.combo);
}
bool __fastcall hudWentBack(NativeScoreModifierOwner* owner) {
    auto& ctx = ScoreGameplayContext::Required();
    return PlayerWentBack(*owner, ctx.races, ctx.parameters);
}
bool __fastcall hudCanScore(NativeScoreModifierOwner* owner) {
    auto& ctx = ScoreGameplayContext::Required();
    return PlayerCanScore(*owner, ctx.races, ctx.playerParameters);
}
float __fastcall hudPendingScore(ScoreHolder* holder, void*, std::int32_t channel) {
    return holder->getPendingScore(channel);
}
void __fastcall hudSortPlayers(std::int32_t mode, ScoreNativeTable<NativeScorePlayer*>* output) {
    lrc_score_players::SortActivePlayers(mode, output);
}
std::int32_t hudActiveCount() { return lrc_score_players::getActivePlayerCount(); }
NativeScorePlayer* __fastcall hudActivePlayer(std::int32_t index) { return lrc_score_players::getActivePlayer(index); }
NativeScorePlayer* hudLocalPlayer() { return lrc_score_players::localPlayer; }
const char* __fastcall hudModeName(std::int32_t mode) { return NativeRaceModeName(mode); }
void __fastcall hudFormatTime(NativeScoreString* text, void*, float seconds) {
    HudMutationLifetime mutation{text};
    FormatRaceTime(*text, seconds);
}
void __cdecl hudFormatText(NativeScoreString* text, std::int32_t maximum, const char* format, ...) {
    HudMutationLifetime mutation{text};
    va_list arguments; va_start(arguments, format);
    try { lrc_score_host::formatString(text, maximum, format, reinterpret_cast<const std::int32_t*>(arguments)); }
    catch (...) { va_end(arguments); throw; }
    va_end(arguments);
}
void __fastcall hudTimingPlayers(NativeHudSceneTiming* scene, void*, ScoreNativeTable<NativeScoreModifierOwner*>* output) {
    //These two observed native storage headers are both four words; this
    //lifetime witness copies storage words, not an owning semantic object.
    HudMutationLifetime mutation{reinterpret_cast<NativeScoreString*>(output)};
    scene->methods->writeCarPlayers(scene, output);
}
NativeScoreAllocator* hudRequiredStringAllocator() { return lrc_score_host::requiredStringAllocator(); }
void* __cdecl hudMemoryCopy(void* out, const void* in, std::size_t bytes) { return std::memcpy(out, in, bytes); }
__declspec(naked) float hudRaceClock() { //004daba4
    __asm {
        mov eax, dword ptr [hudRaceElapsedCell]
        fld dword ptr [eax]
        ret
    }
}

// BEGIN GAME HUD SOURCE KERNELS
const std::uint32_t hudLiteral_008fa878 = 0x41200000u;
const std::uint32_t hudLiteral_008fb8b4 = 0x00000000u;
const std::uint32_t hudLiteral_008fb8b8 = 0x3f800000u;
const std::uint32_t hudLiteral_008fbcbc = 0x00000000u;
const std::uint32_t hudLiteral_008fbcc0 = 0xff7fffffu;
const std::uint32_t hudLiteral_008fc390[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc398[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3a0[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3a8[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3b0[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3b8[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3c0[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3c8[2] = {0x00000000u,0x00000000u};
const std::uint32_t hudLiteral_008fc3d0 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3d4 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3d8 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3dc = 0x00000000u;
const std::uint32_t hudLiteral_008fc3e0 = 0x4118c9ebu;
const std::uint32_t hudLiteral_008fc3e4 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3e8 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3ec = 0x4560ffecu;
const std::uint32_t hudLiteral_008fc3f0 = 0xc560ffecu;
const std::uint32_t hudLiteral_008fc3f4 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3f8 = 0x00000000u;
const std::uint32_t hudLiteral_008fc3fc = 0x3f000000u;
const std::uint32_t hudLiteral_008fc400 = 0x00000000u;
const std::uint32_t hudLiteral_008fc418 = 0x00000000u;
const std::uint32_t hudLiteral_008fc41c = 0xbf800000u;
const std::uint32_t hudLiteral_008fc420 = 0x00000000u;
const std::uint32_t hudLiteral_008fc424 = 0x00000000u;
const std::uint32_t hudLiteral_008fc428 = 0xbf800000u;
const std::uint32_t hudLiteral_008fc42c = 0x00000000u;
const std::uint32_t hudLiteral_008fc430 = 0xc3c90000u;
const std::uint32_t hudLiteral_008fc434 = 0x41a00000u;
const std::uint32_t hudLiteral_008fc438 = 0x43c90000u;
const char hudText_009bc520[] = "";
const char hudText_009bfa68[] = "%d";
const char hudText_009d4684[] = "%.f";
const char hudText_009d4688[] = "%+d";
const char hudText_009d468c[] = "%+.f";
int __fastcall hudKernel_getSpeed(lua_State*);
int __fastcall hudKernel_getRpm(lua_State*);
int __fastcall hudKernel_getGear(lua_State*);
int __fastcall hudKernel_getAdrenalin(lua_State*);
int __fastcall hudKernel_getMaxNitro(lua_State*);
int __fastcall hudKernel_removeBonus(lua_State*);
int __fastcall hudKernel_getLap(lua_State*);
int __fastcall hudKernel_getLaps(lua_State*);
int __fastcall hudKernel_getDistTime(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_numCompletedCheckpoints(lua_State*);
int __fastcall hudKernel_numTotalCheckpoints(lua_State*);
int __fastcall hudKernel_getPlayersCount(lua_State*);
int __fastcall hudKernel_getPlayerScore(lua_State*);
int __fastcall hudKernel_getMaxPlayerScore(lua_State*);
int __fastcall hudKernel_getPlayerHealth(lua_State*);
int __fastcall hudKernel_getPlayerAux2(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_getPlayerAuxScoreDelta(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_isComboActive(lua_State*);
int __fastcall hudKernel_getStartDelay(lua_State*);
int __fastcall hudKernel_isWrongWay(lua_State*);
int __fastcall hudKernel_getRemainTime(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_getSpeedLimitTime(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_getSpeedLimitTime2(lua_State*);
int __fastcall hudKernel_getSpeedLimit(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_getSpeedLimitTries2(lua_State*);
int __fastcall hudKernel_getRoadPos(lua_State*);
int __fastcall hudKernel_getRoadLen(lua_State*);
int __fastcall hudKernel_killDriver(lua_State*);
int __fastcall hudKernel_isCurPlayer(lua_State*);
int __fastcall hudKernel_sortPlayersByPlace(lua_State*);
int __fastcall hudKernel_getPlace(lua_State*);
int __fastcall hudKernel_getRating(lua_State*);
int __fastcall hudKernel_isActiveRating(lua_State*);
int __fastcall hudKernel_getTotalTime(lua_State*,HudFrameLifetime*);
int __fastcall hudKernel_getFragLimit(lua_State*);
int __fastcall hudKernel_getVisualDamage(lua_State*);
int __fastcall hudKernel_isScriptReloadAllowed(lua_State*);
int __fastcall hudKernel_allowScriptReload(lua_State*);
int __fastcall hudKernel_getRaceMode(lua_State*);
bool __fastcall hudWrongWay(NativeGameCarPlayer*);
float __fastcall hudVisualDamage(VehicleScoreDamage*,void*,const char*);
float __fastcall hudRatingDistanceKernel(NativeCarPlayerRating*,HudFrameLifetime*);
float __fastcall hudRatingDistance(NativeCarPlayerRating*);
__declspec(naked) int __fastcall hudKernel_getSpeed(lua_State*) { //0051e354
    __asm {
    hudKernel_getSpeed_0051e354:
        PUSH esi
    hudKernel_getSpeed_0051e355:
        MOV esi, ecx
    hudKernel_getSpeed_0051e357:
        MOV ecx, dword ptr [hudSelectedCell]
        MOV ecx, dword ptr [ecx]
    hudKernel_getSpeed_0051e35d:
        TEST ecx, ecx
    hudKernel_getSpeed_0051e35f:
        JE hudKernel_getSpeed_0051e36b
    hudKernel_getSpeed_0051e361:
        MOV eax, dword ptr [ecx]
    hudKernel_getSpeed_0051e363:
        CALL dword ptr [eax + 0x88]
    hudKernel_getSpeed_0051e369:
        JMP hudKernel_getSpeed_0051e371
    hudKernel_getSpeed_0051e36b:
        FLD dword ptr [hudLiteral_008fc3d8]
    hudKernel_getSpeed_0051e371:
        ADD esp, -8
    hudKernel_getSpeed_0051e374:
        MOV ecx, esi
    hudKernel_getSpeed_0051e376:
        FSTP qword ptr [esp]
    hudKernel_getSpeed_0051e379:
        CALL hudPushNumber
    hudKernel_getSpeed_0051e37e:
        MOV eax, 1
    hudKernel_getSpeed_0051e383:
        POP esi
    hudKernel_getSpeed_0051e384:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getRpm(lua_State*) { //0051e388
    __asm {
    hudKernel_getRpm_0051e388:
        PUSH esi
    hudKernel_getRpm_0051e389:
        PUSH ebp
    hudKernel_getRpm_0051e38a:
        MOV esi, ecx
    hudKernel_getRpm_0051e38c:
        MOV ebp, dword ptr [hudSelectedCell]
        MOV ebp, dword ptr [ebp]
    hudKernel_getRpm_0051e392:
        TEST ebp, ebp
    hudKernel_getRpm_0051e394:
        JE hudKernel_getRpm_0051e3b5
    hudKernel_getRpm_0051e396:
        PUSH dword ptr [ebp + 0x4ac]
    hudKernel_getRpm_0051e39c:
        MOV ecx, ebp
    hudKernel_getRpm_0051e39e:
        CALL VehicleTransferValue
    hudKernel_getRpm_0051e3a3:
        FLD dword ptr [ebp + 0x528]
    hudKernel_getRpm_0051e3a9:
        FMULP st(1), st(0)
    hudKernel_getRpm_0051e3ab:
        FABS
    hudKernel_getRpm_0051e3ad:
        FMUL dword ptr [hudLiteral_008fc3e0]
    hudKernel_getRpm_0051e3b3:
        JMP hudKernel_getRpm_0051e3bb
    hudKernel_getRpm_0051e3b5:
        FLD dword ptr [hudLiteral_008fc3dc]
    hudKernel_getRpm_0051e3bb:
        ADD esp, -8
    hudKernel_getRpm_0051e3be:
        MOV ecx, esi
    hudKernel_getRpm_0051e3c0:
        FSTP qword ptr [esp]
    hudKernel_getRpm_0051e3c3:
        CALL hudPushNumber
    hudKernel_getRpm_0051e3c8:
        MOV eax, 1
    hudKernel_getRpm_0051e3cd:
        POP ebp
    hudKernel_getRpm_0051e3ce:
        POP esi
    hudKernel_getRpm_0051e3cf:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getGear(lua_State*) { //0051e3d0
    __asm {
    hudKernel_getGear_0051e3d0:
        SUB esp, 8
    hudKernel_getGear_0051e3d3:
        MOV edx, 1
    hudKernel_getGear_0051e3d8:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getGear_0051e3dd:
        TEST eax, eax
    hudKernel_getGear_0051e3df:
        JE hudKernel_getGear_0051e3fc
    hudKernel_getGear_0051e3e1:
        MOV edx, dword ptr [eax + 0x4f8]
    hudKernel_getGear_0051e3e7:
        INC edx
    hudKernel_getGear_0051e3e8:
        FLD dword ptr [eax + 0x528]
    hudKernel_getGear_0051e3ee:
        FCOMP dword ptr [hudLiteral_008fc3e4]
    hudKernel_getGear_0051e3f4:
        FNSTSW ax
    hudKernel_getGear_0051e3f6:
        SAHF
    hudKernel_getGear_0051e3f7:
        JAE hudKernel_getGear_0051e3fc
    hudKernel_getGear_0051e3f9:
        NEG edx
    hudKernel_getGear_0051e3fb:
        INC edx
    hudKernel_getGear_0051e3fc:
        ADD esp, -8
    hudKernel_getGear_0051e3ff:
        MOV dword ptr [esp + 8], edx
    hudKernel_getGear_0051e403:
        FILD dword ptr [esp + 8]
    hudKernel_getGear_0051e407:
        FSTP qword ptr [esp]
    hudKernel_getGear_0051e40a:
        CALL hudPushNumber
    hudKernel_getGear_0051e40f:
        MOV eax, 1
    hudKernel_getGear_0051e414:
        ADD esp, 8
    hudKernel_getGear_0051e417:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getAdrenalin(lua_State*) { //0051e2dc
    __asm {
    hudKernel_getAdrenalin_0051e2dc:
        SUB esp, 0x18
    hudKernel_getAdrenalin_0051e2df:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getAdrenalin_0051e2e4:
        TEST eax, eax
    hudKernel_getAdrenalin_0051e2e6:
        JE hudKernel_getAdrenalin_0051e324
    hudKernel_getAdrenalin_0051e2e8:
        FLD dword ptr [eax + 0x610]
    hudKernel_getAdrenalin_0051e2ee:
        ADD esp, -8
    hudKernel_getAdrenalin_0051e2f1:
        FNSTCW word ptr [esp + 8]
    hudKernel_getAdrenalin_0051e2f5:
        MOVZX eax, word ptr [esp + 8]
    hudKernel_getAdrenalin_0051e2fa:
        OR eax, 0xc00
    hudKernel_getAdrenalin_0051e2ff:
        MOV dword ptr [esp + 0x10], eax
    hudKernel_getAdrenalin_0051e303:
        FLDCW word ptr [esp + 0x10]
    hudKernel_getAdrenalin_0051e307:
        FISTP dword ptr [esp + 0x18]
    hudKernel_getAdrenalin_0051e30b:
        FLDCW word ptr [esp + 8]
    hudKernel_getAdrenalin_0051e30f:
        FILD dword ptr [esp + 0x18]
    hudKernel_getAdrenalin_0051e313:
        FSTP qword ptr [esp]
    hudKernel_getAdrenalin_0051e316:
        CALL hudPushNumber
    hudKernel_getAdrenalin_0051e31b:
        MOV eax, 1
    hudKernel_getAdrenalin_0051e320:
        ADD esp, 0x18
    hudKernel_getAdrenalin_0051e323:
        RET
    hudKernel_getAdrenalin_0051e324:
        FLD dword ptr [hudLiteral_008fc3d0]
    hudKernel_getAdrenalin_0051e32a:
        JMP hudKernel_getAdrenalin_0051e2ee
    }
}
__declspec(naked) int __fastcall hudKernel_getMaxNitro(lua_State*) { //0051e32c
    __asm {
    hudKernel_getMaxNitro_0051e32c:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getMaxNitro_0051e331:
        TEST eax, eax
    hudKernel_getMaxNitro_0051e333:
        JE hudKernel_getMaxNitro_0051e34c
    hudKernel_getMaxNitro_0051e335:
        FLD dword ptr [eax + 0x308]
    hudKernel_getMaxNitro_0051e33b:
        ADD esp, -8
    hudKernel_getMaxNitro_0051e33e:
        FSTP qword ptr [esp]
    hudKernel_getMaxNitro_0051e341:
        CALL hudPushNumber
    hudKernel_getMaxNitro_0051e346:
        MOV eax, 1
    hudKernel_getMaxNitro_0051e34b:
        RET
    hudKernel_getMaxNitro_0051e34c:
        FLD dword ptr [hudLiteral_008fc3d4]
    hudKernel_getMaxNitro_0051e352:
        JMP hudKernel_getMaxNitro_0051e33b
    }
}
__declspec(naked) int __fastcall hudKernel_removeBonus(lua_State*) { //0051e2b0
    __asm {
    hudKernel_removeBonus_0051e2b0:
        SUB esp, 0xc
    hudKernel_removeBonus_0051e2b3:
        MOV edx, 1
    hudKernel_removeBonus_0051e2b8:
        CALL hudLuaNumber
    hudKernel_removeBonus_0051e2bd:
        FSTP dword ptr [esp + 8]
    hudKernel_removeBonus_0051e2c1:
        FLD dword ptr [esp + 8]
    hudKernel_removeBonus_0051e2c5:
        FISTP dword ptr [esp]
    hudKernel_removeBonus_0051e2c8:
        PUSH dword ptr [esp]
    hudKernel_removeBonus_0051e2cb:
        MOV ecx, dword ptr [hudBonusTable]
    hudKernel_removeBonus_0051e2d0:
        CALL hudRemoveBonus
    hudKernel_removeBonus_0051e2d5:
        XOR eax, eax
    hudKernel_removeBonus_0051e2d7:
        ADD esp, 0xc
    hudKernel_removeBonus_0051e2da:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getLap(lua_State*) { //0051e418
    __asm {
    hudKernel_getLap_0051e418:
        PUSH esi
    hudKernel_getLap_0051e419:
        SUB esp, 8
    hudKernel_getLap_0051e41c:
        MOV esi, ecx
    hudKernel_getLap_0051e41e:
        MOV ecx, 1
    hudKernel_getLap_0051e423:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getLap_0051e428:
        TEST eax, eax
    hudKernel_getLap_0051e42a:
        JE hudKernel_getLap_0051e45b
    hudKernel_getLap_0051e42c:
        CMP dword ptr [eax + 0x78c], 0
    hudKernel_getLap_0051e433:
        JE hudKernel_getLap_0051e45b
    hudKernel_getLap_0051e435:
        CALL CurrentGameHudTiming
    hudKernel_getLap_0051e43a:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_getLap_0051e440:
        MOV edx, dword ptr [edx + 0x78c]
    hudKernel_getLap_0051e446:
        MOV edx, dword ptr [edx + 0x3c]
    hudKernel_getLap_0051e449:
        MOV ecx, dword ptr [eax + 0x24]
    hudKernel_getLap_0051e44c:
        CMP edx, ecx
    hudKernel_getLap_0051e44e:
        JG hudKernel_getLap_0051e452
    hudKernel_getLap_0051e450:
        MOV ecx, edx
    hudKernel_getLap_0051e452:
        TEST ecx, ecx
    hudKernel_getLap_0051e454:
        JG hudKernel_getLap_0051e45b
    hudKernel_getLap_0051e456:
        MOV ecx, 1
    hudKernel_getLap_0051e45b:
        ADD esp, -8
    hudKernel_getLap_0051e45e:
        MOV dword ptr [esp + 8], ecx
    hudKernel_getLap_0051e462:
        FILD dword ptr [esp + 8]
    hudKernel_getLap_0051e466:
        MOV ecx, esi
    hudKernel_getLap_0051e468:
        FSTP qword ptr [esp]
    hudKernel_getLap_0051e46b:
        CALL hudPushNumber
    hudKernel_getLap_0051e470:
        MOV eax, 1
    hudKernel_getLap_0051e475:
        ADD esp, 8
    hudKernel_getLap_0051e478:
        POP esi
    hudKernel_getLap_0051e479:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getLaps(lua_State*) { //0051e47c
    __asm {
    hudKernel_getLaps_0051e47c:
        PUSH esi
    hudKernel_getLaps_0051e47d:
        SUB esp, 8
    hudKernel_getLaps_0051e480:
        MOV esi, ecx
    hudKernel_getLaps_0051e482:
        MOV edx, 1
    hudKernel_getLaps_0051e487:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getLaps_0051e48c:
        TEST eax, eax
    hudKernel_getLaps_0051e48e:
        JE hudKernel_getLaps_0051e4a1
    hudKernel_getLaps_0051e490:
        CMP dword ptr [eax + 0x78c], 0
    hudKernel_getLaps_0051e497:
        JE hudKernel_getLaps_0051e4a1
    hudKernel_getLaps_0051e499:
        CALL CurrentGameHudTiming
    hudKernel_getLaps_0051e49e:
        MOV edx, dword ptr [eax + 0x24]
    hudKernel_getLaps_0051e4a1:
        ADD esp, -8
    hudKernel_getLaps_0051e4a4:
        MOV ecx, esi
    hudKernel_getLaps_0051e4a6:
        MOV dword ptr [esp + 8], edx
    hudKernel_getLaps_0051e4aa:
        FILD dword ptr [esp + 8]
    hudKernel_getLaps_0051e4ae:
        FSTP qword ptr [esp]
    hudKernel_getLaps_0051e4b1:
        CALL hudPushNumber
    hudKernel_getLaps_0051e4b6:
        MOV eax, 1
    hudKernel_getLaps_0051e4bb:
        ADD esp, 8
    hudKernel_getLaps_0051e4be:
        POP esi
    hudKernel_getLaps_0051e4bf:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getDistTime(lua_State*,HudFrameLifetime*) { //0051e4c0
    __asm {
    hudKernel_getDistTime_0051e4c0:
        PUSH ebp
    hudKernel_getDistTime_0051e4c1:
        MOV ebp, esp
    hudKernel_getDistTime_0051e4c3:
        PUSH -1
    hudKernel_getDistTime_0051e4c5:
        PUSH 0
    hudKernel_getDistTime_0051e4ca:
        MOV eax, 0
    hudKernel_getDistTime_0051e4d0:
        PUSH eax
    hudKernel_getDistTime_0051e4d1:
    hudKernel_getDistTime_0051e4d8:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getDistTime_0051e4db:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getDistTime_0051e4de:
        MOV dword ptr [ebp - 0x24], edi
    hudKernel_getDistTime_0051e4e1:
        MOV dword ptr [ebp - 0x20], esi
    hudKernel_getDistTime_0051e4e4:
        MOV dword ptr [ebp - 0x1c], ebx
    hudKernel_getDistTime_0051e4e7:
        MOV dword ptr [ebp - 0x18], ecx
    hudKernel_getDistTime_0051e4ea:
        FLD dword ptr [hudLiteral_008fc3e8]
    hudKernel_getDistTime_0051e4f0:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getDistTime_0051e4f5:
        TEST eax, eax
    hudKernel_getDistTime_0051e4f7:
        FSTP dword ptr [ebp - 0x14]
    hudKernel_getDistTime_0051e4fa:
        JE hudKernel_getDistTime_0051e548
    hudKernel_getDistTime_0051e4fc:
        MOV ecx, dword ptr [eax + 0x78c]
    hudKernel_getDistTime_0051e502:
        TEST ecx, ecx
    hudKernel_getDistTime_0051e504:
        JE hudKernel_getDistTime_0051e548
    hudKernel_getDistTime_0051e506:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudCarRating
    hudKernel_getDistTime_0051e50b:
        TEST eax, eax
    hudKernel_getDistTime_0051e50d:
        JE hudKernel_getDistTime_0051e518
    hudKernel_getDistTime_0051e50f:
        MOV ecx, eax
    hudKernel_getDistTime_0051e511:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRatingDistance
    hudKernel_getDistTime_0051e516:
        JMP hudKernel_getDistTime_0051e51e
    hudKernel_getDistTime_0051e518:
        FLD dword ptr [hudLiteral_008fc3e8]
    hudKernel_getDistTime_0051e51e:
        FLD dword ptr [hudLiteral_008fc3ec]
    hudKernel_getDistTime_0051e524:
        FCOM st(1)
    hudKernel_getDistTime_0051e526:
        FNSTSW ax
    hudKernel_getDistTime_0051e528:
        SAHF
    hudKernel_getDistTime_0051e529:
        FSTP dword ptr [ebp - 0x14]
    hudKernel_getDistTime_0051e52c:
        JAE hudKernel_getDistTime_0051e532
    hudKernel_getDistTime_0051e52e:
        FSTP st(0)
    hudKernel_getDistTime_0051e530:
        JMP hudKernel_getDistTime_0051e548
    hudKernel_getDistTime_0051e532:
        FLD dword ptr [hudLiteral_008fc3f0]
    hudKernel_getDistTime_0051e538:
        FCOM st(1)
    hudKernel_getDistTime_0051e53a:
        FNSTSW ax
    hudKernel_getDistTime_0051e53c:
        SAHF
    hudKernel_getDistTime_0051e53d:
        FXCH st(1)
    hudKernel_getDistTime_0051e53f:
        JA hudKernel_getDistTime_0051e543
    hudKernel_getDistTime_0051e541:
        FST st(1)
    hudKernel_getDistTime_0051e543:
        FSTP st(0)
    hudKernel_getDistTime_0051e545:
        FSTP dword ptr [ebp - 0x14]
    hudKernel_getDistTime_0051e548:
        LEA eax, [ebp - 0x38]
    hudKernel_getDistTime_0051e54b:
        MOV ecx, dword ptr [hudStringAllocatorCell]
        MOV ecx, dword ptr [ecx]
    hudKernel_getDistTime_0051e551:
        MOV edx, 0
    hudKernel_getDistTime_0051e556:
        MOV dword ptr [ebp - 0x40], eax
    hudKernel_getDistTime_0051e559:
        MOV dword ptr [ebp - 0x30], edx
    hudKernel_getDistTime_0051e55c:
        MOV dword ptr [ebp - 0x34], edx
    hudKernel_getDistTime_0051e55f:
        MOV dword ptr [ebp - 0x38], edx
    hudKernel_getDistTime_0051e562:
        MOV dword ptr [ebp - 0x2c], ecx
    hudKernel_getDistTime_0051e565:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getDistTime_0051e56c:
        MOV eax, offset hudText_009bc520
    hudKernel_getDistTime_0051e571:
        TEST eax, eax
    hudKernel_getDistTime_0051e573:
        JE hudKernel_getDistTime_0051e5c6
    hudKernel_getDistTime_0051e579:
        CMP dword ptr [ebp - 0x38], 0
    hudKernel_getDistTime_0051e57d:
        JLE hudKernel_getDistTime_0051e58b
    hudKernel_getDistTime_0051e57f:
        MOV dword ptr [ebp - 0x34], 1
    hudKernel_getDistTime_0051e586:
        MOV ebx, dword ptr [ebp - 0x30]
    hudKernel_getDistTime_0051e589:
        JMP hudKernel_getDistTime_0051e5bc
    hudKernel_getDistTime_0051e58b:
        MOV esi, dword ptr [ebp - 0x2c]
    hudKernel_getDistTime_0051e58e:
        MOV eax, dword ptr [esi]
    hudKernel_getDistTime_0051e590:
        MOV ecx, esi
    hudKernel_getDistTime_0051e592:
        PUSH 1
    hudKernel_getDistTime_0051e594:
        PUSH dword ptr [ebp - 0x30]
    hudKernel_getDistTime_0051e597:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    hudKernel_getDistTime_0051e59a:
        MOV ebx, eax
    hudKernel_getDistTime_0051e59c:
        MOV edx, dword ptr [esi]
    hudKernel_getDistTime_0051e59e:
        MOV ecx, esi
    hudKernel_getDistTime_0051e5a0:
        PUSH ebx
    hudKernel_getDistTime_0051e5a1:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getDistTime_0051e5a4:
        TEST ebx, ebx
    hudKernel_getDistTime_0051e5a6:
        JE hudKernel_getDistTime_0051e5c6
    hudKernel_getDistTime_0051e5ac:
        MOV dword ptr [ebp - 0x34], 1
    hudKernel_getDistTime_0051e5b3:
        SHR eax, 0
    hudKernel_getDistTime_0051e5b6:
        MOV dword ptr [ebp - 0x38], eax
    hudKernel_getDistTime_0051e5b9:
        MOV dword ptr [ebp - 0x30], ebx
    hudKernel_getDistTime_0051e5bc:
        MOV esi, offset hudText_009bc520
    hudKernel_getDistTime_0051e5c1:
        MOVZX edx, byte ptr [esi]
    hudKernel_getDistTime_0051e5c4:
        MOV byte ptr [ebx], dl
    hudKernel_getDistTime_0051e5c6:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getDistTime_0051e5cd:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getDistTime_0051e5d2:
        TEST eax, eax
    hudKernel_getDistTime_0051e5d4:
        JE hudKernel_getDistTime_0051e613
    hudKernel_getDistTime_0051e5d6:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_getDistTime_0051e5dc:
        TEST eax, eax
    hudKernel_getDistTime_0051e5de:
        JE hudKernel_getDistTime_0051e613
    hudKernel_getDistTime_0051e5e0:
        CMP dword ptr [eax + 0x80], 0
    hudKernel_getDistTime_0051e5e7:
        JE hudKernel_getDistTime_0051e613
    hudKernel_getDistTime_0051e5e9:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRaceRegistry
    hudKernel_getDistTime_0051e5ee:
        MOV ecx, eax
    hudKernel_getDistTime_0051e5f0:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudCurrentRace
    hudKernel_getDistTime_0051e5f5:
        TEST eax, eax
    hudKernel_getDistTime_0051e5f7:
        JE hudKernel_getDistTime_0051e604
    hudKernel_getDistTime_0051e5f9:
        MOV eax, dword ptr [eax + 0xa4]
    hudKernel_getDistTime_0051e5ff:
        CMP eax, 1
    hudKernel_getDistTime_0051e602:
        JE hudKernel_getDistTime_0051e613
    hudKernel_getDistTime_0051e604:
        PUSH edi
    hudKernel_getDistTime_0051e605:
        LEA ecx, [ebp - 0x38]
    hudKernel_getDistTime_0051e608:
        FLD dword ptr [ebp - 0x14]
    hudKernel_getDistTime_0051e60b:
        FSTP dword ptr [esp]
    hudKernel_getDistTime_0051e60e:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatTime
    hudKernel_getDistTime_0051e613:
        MOV edx, dword ptr [ebp - 0x30]
    hudKernel_getDistTime_0051e616:
        TEST edx, edx
    hudKernel_getDistTime_0051e618:
        JE hudKernel_getDistTime_0051e665
    hudKernel_getDistTime_0051e61a:
        CMP dword ptr [ebp - 0x34], 0
    hudKernel_getDistTime_0051e61e:
        JLE hudKernel_getDistTime_0051e665
    hudKernel_getDistTime_0051e620:
        MOV ecx, dword ptr [ebp - 0x18]
    hudKernel_getDistTime_0051e623:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getDistTime_0051e628:
        LEA eax, [ebp - 0x38]
    hudKernel_getDistTime_0051e62b:
        MOV dword ptr [ebp - 0x28], eax
    hudKernel_getDistTime_0051e62e:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getDistTime_0051e635:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getDistTime_0051e63c:
        MOV eax, dword ptr [ebp - 0x30]
    hudKernel_getDistTime_0051e63f:
        TEST eax, eax
    hudKernel_getDistTime_0051e641:
        JE hudKernel_getDistTime_0051e64c
    hudKernel_getDistTime_0051e643:
        MOV ecx, dword ptr [ebp - 0x2c]
    hudKernel_getDistTime_0051e646:
        MOV edx, dword ptr [ecx]
    hudKernel_getDistTime_0051e648:
        PUSH eax
    hudKernel_getDistTime_0051e649:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getDistTime_0051e64c:
        MOV eax, 1
    hudKernel_getDistTime_0051e651:
        MOV esi, dword ptr [ebp - 0x20]
    hudKernel_getDistTime_0051e654:
        MOV ebx, dword ptr [ebp - 0x1c]
    hudKernel_getDistTime_0051e657:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getDistTime_0051e65a:
    hudKernel_getDistTime_0051e661:
        MOV esp, ebp
    hudKernel_getDistTime_0051e663:
        POP ebp
    hudKernel_getDistTime_0051e664:
        RET
    hudKernel_getDistTime_0051e665:
        MOV edx, offset hudText_009bc520
    hudKernel_getDistTime_0051e66a:
        JMP hudKernel_getDistTime_0051e620
    }
}
__declspec(naked) int __fastcall hudKernel_numCompletedCheckpoints(lua_State*) { //0051fa2c
    __asm {
    hudKernel_numCompletedCheckpoints_0051fa2c:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_numCompletedCheckpoints_0051fa31:
        TEST eax, eax
    hudKernel_numCompletedCheckpoints_0051fa33:
        JE hudKernel_numCompletedCheckpoints_0051fa53
    hudKernel_numCompletedCheckpoints_0051fa35:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_numCompletedCheckpoints_0051fa3b:
        TEST eax, eax
    hudKernel_numCompletedCheckpoints_0051fa3d:
        JE hudKernel_numCompletedCheckpoints_0051fa53
    hudKernel_numCompletedCheckpoints_0051fa3f:
        ADD esp, -8
    hudKernel_numCompletedCheckpoints_0051fa42:
        FILD dword ptr [eax + 0x68]
    hudKernel_numCompletedCheckpoints_0051fa45:
        FSTP qword ptr [esp]
    hudKernel_numCompletedCheckpoints_0051fa48:
        CALL hudPushNumber
    hudKernel_numCompletedCheckpoints_0051fa4d:
        MOV eax, 1
    hudKernel_numCompletedCheckpoints_0051fa52:
        RET
    hudKernel_numCompletedCheckpoints_0051fa53:
        ADD esp, -8
    hudKernel_numCompletedCheckpoints_0051fa56:
        FLD qword ptr [hudLiteral_008fc3b0]
    hudKernel_numCompletedCheckpoints_0051fa5c:
        FSTP qword ptr [esp]
    hudKernel_numCompletedCheckpoints_0051fa5f:
        CALL hudPushNumber
    hudKernel_numCompletedCheckpoints_0051fa64:
        JMP hudKernel_numCompletedCheckpoints_0051fa4d
    }
}
__declspec(naked) int __fastcall hudKernel_numTotalCheckpoints(lua_State*) { //0051fa68
    __asm {
    hudKernel_numTotalCheckpoints_0051fa68:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_numTotalCheckpoints_0051fa6d:
        TEST eax, eax
    hudKernel_numTotalCheckpoints_0051fa6f:
        JE hudKernel_numTotalCheckpoints_0051fa8f
    hudKernel_numTotalCheckpoints_0051fa71:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_numTotalCheckpoints_0051fa77:
        TEST eax, eax
    hudKernel_numTotalCheckpoints_0051fa79:
        JE hudKernel_numTotalCheckpoints_0051fa8f
    hudKernel_numTotalCheckpoints_0051fa7b:
        ADD esp, -8
    hudKernel_numTotalCheckpoints_0051fa7e:
        FILD dword ptr [eax + 0x4c]
    hudKernel_numTotalCheckpoints_0051fa81:
        FSTP qword ptr [esp]
    hudKernel_numTotalCheckpoints_0051fa84:
        CALL hudPushNumber
    hudKernel_numTotalCheckpoints_0051fa89:
        MOV eax, 1
    hudKernel_numTotalCheckpoints_0051fa8e:
        RET
    hudKernel_numTotalCheckpoints_0051fa8f:
        ADD esp, -8
    hudKernel_numTotalCheckpoints_0051fa92:
        FLD qword ptr [hudLiteral_008fc3b8]
    hudKernel_numTotalCheckpoints_0051fa98:
        FSTP qword ptr [esp]
    hudKernel_numTotalCheckpoints_0051fa9b:
        CALL hudPushNumber
    hudKernel_numTotalCheckpoints_0051faa0:
        JMP hudKernel_numTotalCheckpoints_0051fa89
    }
}
__declspec(naked) int __fastcall hudKernel_getPlayersCount(lua_State*) { //0051e6b8
    __asm {
    hudKernel_getPlayersCount_0051e6b8:
        PUSH edi
    hudKernel_getPlayersCount_0051e6b9:
        SUB esp, 8
    hudKernel_getPlayersCount_0051e6bc:
        MOV edi, ecx
    hudKernel_getPlayersCount_0051e6be:
        CALL hudActiveCount
    hudKernel_getPlayersCount_0051e6c3:
        ADD esp, -8
    hudKernel_getPlayersCount_0051e6c6:
        MOV ecx, edi
    hudKernel_getPlayersCount_0051e6c8:
        MOV dword ptr [esp + 8], eax
    hudKernel_getPlayersCount_0051e6cc:
        FILD dword ptr [esp + 8]
    hudKernel_getPlayersCount_0051e6d0:
        FSTP qword ptr [esp]
    hudKernel_getPlayersCount_0051e6d3:
        CALL hudPushNumber
    hudKernel_getPlayersCount_0051e6d8:
        MOV eax, 1
    hudKernel_getPlayersCount_0051e6dd:
        ADD esp, 8
    hudKernel_getPlayersCount_0051e6e0:
        POP edi
    hudKernel_getPlayersCount_0051e6e1:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getPlayerScore(lua_State*) { //0051e6e4
    __asm {
    hudKernel_getPlayerScore_0051e6e4:
        PUSH ebp
    hudKernel_getPlayerScore_0051e6e5:
        SUB esp, 0x24
    hudKernel_getPlayerScore_0051e6e8:
        MOV ebp, ecx
    hudKernel_getPlayerScore_0051e6ea:
        MOV ecx, ebp
    hudKernel_getPlayerScore_0051e6ec:
        MOV edx, 1
    hudKernel_getPlayerScore_0051e6f1:
        CALL hudLuaNumber
    hudKernel_getPlayerScore_0051e6f6:
        FSTP dword ptr [esp + 8]
    hudKernel_getPlayerScore_0051e6fa:
        FLD dword ptr [esp + 8]
    hudKernel_getPlayerScore_0051e6fe:
        FISTP dword ptr [esp]
    hudKernel_getPlayerScore_0051e701:
        MOV edx, dword ptr [esp]
    hudKernel_getPlayerScore_0051e704:
        MOV eax, dword ptr [hudSortedPlayers]
        MOV eax, dword ptr [eax + 0x8]
    hudKernel_getPlayerScore_0051e709:
        MOV eax, dword ptr [eax + edx*4 - 4]
    hudKernel_getPlayerScore_0051e70d:
        MOV eax, dword ptr [eax + 0x90]
    hudKernel_getPlayerScore_0051e713:
        ADD esp, -8
    hudKernel_getPlayerScore_0051e716:
        MOV ecx, ebp
    hudKernel_getPlayerScore_0051e718:
        FLD dword ptr [eax]
    hudKernel_getPlayerScore_0051e71a:
        FADD dword ptr [eax + 4]
    hudKernel_getPlayerScore_0051e71d:
        FADD dword ptr [eax + 8]
    hudKernel_getPlayerScore_0051e720:
        FNSTCW word ptr [esp + 0x14]
    hudKernel_getPlayerScore_0051e724:
        MOVZX eax, word ptr [esp + 0x14]
    hudKernel_getPlayerScore_0051e729:
        OR eax, 0xc00
    hudKernel_getPlayerScore_0051e72e:
        MOV dword ptr [esp + 0x1c], eax
    hudKernel_getPlayerScore_0051e732:
        FLDCW word ptr [esp + 0x1c]
    hudKernel_getPlayerScore_0051e736:
        FISTP dword ptr [esp + 0x24]
    hudKernel_getPlayerScore_0051e73a:
        FLDCW word ptr [esp + 0x14]
    hudKernel_getPlayerScore_0051e73e:
        FILD dword ptr [esp + 0x24]
    hudKernel_getPlayerScore_0051e742:
        FSTP qword ptr [esp]
    hudKernel_getPlayerScore_0051e745:
        CALL hudPushNumber
    hudKernel_getPlayerScore_0051e74a:
        MOV eax, 1
    hudKernel_getPlayerScore_0051e74f:
        ADD esp, 0x24
    hudKernel_getPlayerScore_0051e752:
        POP ebp
    hudKernel_getPlayerScore_0051e753:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getMaxPlayerScore(lua_State*) { //0051e754
    __asm {
    hudKernel_getMaxPlayerScore_0051e754:
        SUB esp, 0x1c
    hudKernel_getMaxPlayerScore_0051e757:
        FLD dword ptr [hudLiteral_008fc3f4]
    hudKernel_getMaxPlayerScore_0051e75d:
        MOV eax, dword ptr [hudSortedPlayers]
        MOV eax, dword ptr [eax + 0x4]
    hudKernel_getMaxPlayerScore_0051e762:
        DEC eax
    hudKernel_getMaxPlayerScore_0051e763:
        TEST eax, eax
    hudKernel_getMaxPlayerScore_0051e765:
        JL hudKernel_getMaxPlayerScore_0051e798
    hudKernel_getMaxPlayerScore_0051e767:
        MOV edx, dword ptr [hudSortedPlayers]
        MOV edx, dword ptr [edx + 0x8]
    hudKernel_getMaxPlayerScore_0051e76d:
        MOV dword ptr [esp + 0x18], ebp
    hudKernel_getMaxPlayerScore_0051e771:
        MOV ebp, eax
    hudKernel_getMaxPlayerScore_0051e773:
        MOV eax, dword ptr [edx + ebp*4]
    hudKernel_getMaxPlayerScore_0051e776:
        MOV eax, dword ptr [eax + 0x90]
    hudKernel_getMaxPlayerScore_0051e77c:
        DEC ebp
    hudKernel_getMaxPlayerScore_0051e77d:
        FLD dword ptr [eax]
    hudKernel_getMaxPlayerScore_0051e77f:
        FADD dword ptr [eax + 4]
    hudKernel_getMaxPlayerScore_0051e782:
        FADD dword ptr [eax + 8]
    hudKernel_getMaxPlayerScore_0051e785:
        FCOM st(1)
    hudKernel_getMaxPlayerScore_0051e787:
        FNSTSW ax
    hudKernel_getMaxPlayerScore_0051e789:
        SAHF
    hudKernel_getMaxPlayerScore_0051e78a:
        JBE hudKernel_getMaxPlayerScore_0051e78e
    hudKernel_getMaxPlayerScore_0051e78c:
        FST st(1)
    hudKernel_getMaxPlayerScore_0051e78e:
        FSTP st(0)
    hudKernel_getMaxPlayerScore_0051e790:
        TEST ebp, ebp
    hudKernel_getMaxPlayerScore_0051e792:
        JGE hudKernel_getMaxPlayerScore_0051e773
    hudKernel_getMaxPlayerScore_0051e794:
        MOV ebp, dword ptr [esp + 0x18]
    hudKernel_getMaxPlayerScore_0051e798:
        ADD esp, -8
    hudKernel_getMaxPlayerScore_0051e79b:
        FNSTCW word ptr [esp + 8]
    hudKernel_getMaxPlayerScore_0051e79f:
        MOVZX eax, word ptr [esp + 8]
    hudKernel_getMaxPlayerScore_0051e7a4:
        OR eax, 0xc00
    hudKernel_getMaxPlayerScore_0051e7a9:
        MOV dword ptr [esp + 0x10], eax
    hudKernel_getMaxPlayerScore_0051e7ad:
        FLDCW word ptr [esp + 0x10]
    hudKernel_getMaxPlayerScore_0051e7b1:
        FISTP dword ptr [esp + 0x18]
    hudKernel_getMaxPlayerScore_0051e7b5:
        FLDCW word ptr [esp + 8]
    hudKernel_getMaxPlayerScore_0051e7b9:
        FILD dword ptr [esp + 0x18]
    hudKernel_getMaxPlayerScore_0051e7bd:
        FSTP qword ptr [esp]
    hudKernel_getMaxPlayerScore_0051e7c0:
        CALL hudPushNumber
    hudKernel_getMaxPlayerScore_0051e7c5:
        MOV eax, 1
    hudKernel_getMaxPlayerScore_0051e7ca:
        ADD esp, 0x1c
    hudKernel_getMaxPlayerScore_0051e7cd:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getPlayerHealth(lua_State*) { //0051e7d0
    __asm {
    hudKernel_getPlayerHealth_0051e7d0:
        PUSH ebp
    hudKernel_getPlayerHealth_0051e7d1:
        SUB esp, 0x24
    hudKernel_getPlayerHealth_0051e7d4:
        MOV ebp, ecx
    hudKernel_getPlayerHealth_0051e7d6:
        MOV ecx, ebp
    hudKernel_getPlayerHealth_0051e7d8:
        MOV edx, 1
    hudKernel_getPlayerHealth_0051e7dd:
        CALL hudLuaNumber
    hudKernel_getPlayerHealth_0051e7e2:
        FSTP dword ptr [esp + 8]
    hudKernel_getPlayerHealth_0051e7e6:
        FLD dword ptr [esp + 8]
    hudKernel_getPlayerHealth_0051e7ea:
        FISTP dword ptr [esp]
    hudKernel_getPlayerHealth_0051e7ed:
        MOV edx, dword ptr [esp]
    hudKernel_getPlayerHealth_0051e7f0:
        MOV eax, dword ptr [hudSortedPlayers]
        MOV eax, dword ptr [eax + 0x8]
    hudKernel_getPlayerHealth_0051e7f5:
        MOV eax, dword ptr [eax + edx*4 - 4]
    hudKernel_getPlayerHealth_0051e7f9:
        CMP dword ptr [eax + 0x94], 0
    hudKernel_getPlayerHealth_0051e800:
        JE hudKernel_getPlayerHealth_0051e844
    hudKernel_getPlayerHealth_0051e802:
        MOV eax, dword ptr [eax + 0x94]
    hudKernel_getPlayerHealth_0051e808:
        ADD esp, -8
    hudKernel_getPlayerHealth_0051e80b:
        MOV ecx, ebp
    hudKernel_getPlayerHealth_0051e80d:
        FLD dword ptr [eax + 0x1c]
    hudKernel_getPlayerHealth_0051e810:
        FNSTCW word ptr [esp + 0x14]
    hudKernel_getPlayerHealth_0051e814:
        MOVZX eax, word ptr [esp + 0x14]
    hudKernel_getPlayerHealth_0051e819:
        OR eax, 0xc00
    hudKernel_getPlayerHealth_0051e81e:
        MOV dword ptr [esp + 0x1c], eax
    hudKernel_getPlayerHealth_0051e822:
        FLDCW word ptr [esp + 0x1c]
    hudKernel_getPlayerHealth_0051e826:
        FISTP dword ptr [esp + 0x24]
    hudKernel_getPlayerHealth_0051e82a:
        FLDCW word ptr [esp + 0x14]
    hudKernel_getPlayerHealth_0051e82e:
        FILD dword ptr [esp + 0x24]
    hudKernel_getPlayerHealth_0051e832:
        FSTP qword ptr [esp]
    hudKernel_getPlayerHealth_0051e835:
        CALL hudPushNumber
    hudKernel_getPlayerHealth_0051e83a:
        MOV eax, 1
    hudKernel_getPlayerHealth_0051e83f:
        ADD esp, 0x24
    hudKernel_getPlayerHealth_0051e842:
        POP ebp
    hudKernel_getPlayerHealth_0051e843:
        RET
    hudKernel_getPlayerHealth_0051e844:
        ADD esp, -8
    hudKernel_getPlayerHealth_0051e847:
        MOV ecx, ebp
    hudKernel_getPlayerHealth_0051e849:
        FLD qword ptr [hudLiteral_008fc390]
    hudKernel_getPlayerHealth_0051e84f:
        FSTP qword ptr [esp]
    hudKernel_getPlayerHealth_0051e852:
        CALL hudPushNumber
    hudKernel_getPlayerHealth_0051e857:
        JMP hudKernel_getPlayerHealth_0051e83a
    }
}
__declspec(naked) int __fastcall hudKernel_getPlayerAux2(lua_State*,HudFrameLifetime*) { //0051e85c
    __asm {
    hudKernel_getPlayerAux2_0051e85c:
        PUSH ebp
    hudKernel_getPlayerAux2_0051e85d:
        MOV ebp, esp
    hudKernel_getPlayerAux2_0051e85f:
        PUSH -1
    hudKernel_getPlayerAux2_0051e861:
        PUSH 0
    hudKernel_getPlayerAux2_0051e866:
        MOV eax, 0
    hudKernel_getPlayerAux2_0051e86c:
        PUSH eax
    hudKernel_getPlayerAux2_0051e86d:
    hudKernel_getPlayerAux2_0051e874:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getPlayerAux2_0051e877:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getPlayerAux2_0051e87a:
        MOV dword ptr [ebp - 0x20], edi
    hudKernel_getPlayerAux2_0051e87d:
        MOV dword ptr [ebp - 0x1c], esi
    hudKernel_getPlayerAux2_0051e880:
        MOV dword ptr [ebp - 0x18], ebx
    hudKernel_getPlayerAux2_0051e883:
        MOV dword ptr [ebp - 0x14], ecx
    hudKernel_getPlayerAux2_0051e886:
        LEA eax, [ebp - 0x34]
    hudKernel_getPlayerAux2_0051e889:
        MOV edx, 0
    hudKernel_getPlayerAux2_0051e88e:
        MOV dword ptr [ebp - 0x3c], eax
    hudKernel_getPlayerAux2_0051e891:
        MOV eax, dword ptr [hudStringAllocatorCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlayerAux2_0051e896:
        MOV dword ptr [ebp - 0x2c], edx
    hudKernel_getPlayerAux2_0051e899:
        MOV dword ptr [ebp - 0x30], edx
    hudKernel_getPlayerAux2_0051e89c:
        MOV dword ptr [ebp - 0x34], edx
    hudKernel_getPlayerAux2_0051e89f:
        MOV dword ptr [ebp - 0x28], eax
    hudKernel_getPlayerAux2_0051e8a2:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getPlayerAux2_0051e8a9:
        MOV eax, offset hudText_009bc520
    hudKernel_getPlayerAux2_0051e8ae:
        TEST eax, eax
    hudKernel_getPlayerAux2_0051e8b0:
        JE hudKernel_getPlayerAux2_0051e903
    hudKernel_getPlayerAux2_0051e8b6:
        CMP dword ptr [ebp - 0x34], 0
    hudKernel_getPlayerAux2_0051e8ba:
        JLE hudKernel_getPlayerAux2_0051e8c8
    hudKernel_getPlayerAux2_0051e8bc:
        MOV dword ptr [ebp - 0x30], 1
    hudKernel_getPlayerAux2_0051e8c3:
        MOV ebx, dword ptr [ebp - 0x2c]
    hudKernel_getPlayerAux2_0051e8c6:
        JMP hudKernel_getPlayerAux2_0051e8f9
    hudKernel_getPlayerAux2_0051e8c8:
        MOV esi, dword ptr [ebp - 0x28]
    hudKernel_getPlayerAux2_0051e8cb:
        MOV eax, dword ptr [esi]
    hudKernel_getPlayerAux2_0051e8cd:
        MOV ecx, esi
    hudKernel_getPlayerAux2_0051e8cf:
        PUSH 1
    hudKernel_getPlayerAux2_0051e8d1:
        PUSH dword ptr [ebp - 0x2c]
    hudKernel_getPlayerAux2_0051e8d4:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    hudKernel_getPlayerAux2_0051e8d7:
        MOV ebx, eax
    hudKernel_getPlayerAux2_0051e8d9:
        MOV edx, dword ptr [esi]
    hudKernel_getPlayerAux2_0051e8db:
        MOV ecx, esi
    hudKernel_getPlayerAux2_0051e8dd:
        PUSH ebx
    hudKernel_getPlayerAux2_0051e8de:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getPlayerAux2_0051e8e1:
        TEST ebx, ebx
    hudKernel_getPlayerAux2_0051e8e3:
        JE hudKernel_getPlayerAux2_0051e903
    hudKernel_getPlayerAux2_0051e8e9:
        MOV dword ptr [ebp - 0x30], 1
    hudKernel_getPlayerAux2_0051e8f0:
        SHR eax, 0
    hudKernel_getPlayerAux2_0051e8f3:
        MOV dword ptr [ebp - 0x34], eax
    hudKernel_getPlayerAux2_0051e8f6:
        MOV dword ptr [ebp - 0x2c], ebx
    hudKernel_getPlayerAux2_0051e8f9:
        MOV esi, offset hudText_009bc520
    hudKernel_getPlayerAux2_0051e8fe:
        MOVZX edx, byte ptr [esi]
    hudKernel_getPlayerAux2_0051e901:
        MOV byte ptr [ebx], dl
    hudKernel_getPlayerAux2_0051e903:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getPlayerAux2_0051e90a:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlayerAux2_0051e90f:
        TEST eax, eax
    hudKernel_getPlayerAux2_0051e911:
        JE hudKernel_getPlayerAux2_0051e945
    hudKernel_getPlayerAux2_0051e913:
        CMP dword ptr [eax + 0x78c], 0
    hudKernel_getPlayerAux2_0051e91a:
        JE hudKernel_getPlayerAux2_0051e945
    hudKernel_getPlayerAux2_0051e91c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRaceRegistry
    hudKernel_getPlayerAux2_0051e921:
        MOV ecx, eax
    hudKernel_getPlayerAux2_0051e923:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudCurrentRace
    hudKernel_getPlayerAux2_0051e928:
        TEST eax, eax
    hudKernel_getPlayerAux2_0051e92a:
        JE hudKernel_getPlayerAux2_0051e945
    hudKernel_getPlayerAux2_0051e92c:
        MOV eax, dword ptr [eax + 0xa4]
    hudKernel_getPlayerAux2_0051e932:
        CMP eax, 1
    hudKernel_getPlayerAux2_0051e935:
        JE hudKernel_getPlayerAux2_0051e9d8
    hudKernel_getPlayerAux2_0051e93b:
        CMP eax, 3
    hudKernel_getPlayerAux2_0051e93e:
        JE hudKernel_getPlayerAux2_0051e99f
    hudKernel_getPlayerAux2_0051e940:
        CMP eax, 6
    hudKernel_getPlayerAux2_0051e943:
        JE hudKernel_getPlayerAux2_0051e99f
    hudKernel_getPlayerAux2_0051e945:
        MOV edx, dword ptr [ebp - 0x2c]
    hudKernel_getPlayerAux2_0051e948:
        TEST edx, edx
    hudKernel_getPlayerAux2_0051e94a:
        JE hudKernel_getPlayerAux2_0051e9fe
    hudKernel_getPlayerAux2_0051e950:
        CMP dword ptr [ebp - 0x30], 0
    hudKernel_getPlayerAux2_0051e954:
        JLE hudKernel_getPlayerAux2_0051e9fe
    hudKernel_getPlayerAux2_0051e95a:
        MOV ecx, dword ptr [ebp - 0x14]
    hudKernel_getPlayerAux2_0051e95d:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getPlayerAux2_0051e962:
        LEA eax, [ebp - 0x34]
    hudKernel_getPlayerAux2_0051e965:
        MOV dword ptr [ebp - 0x24], eax
    hudKernel_getPlayerAux2_0051e968:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getPlayerAux2_0051e96f:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getPlayerAux2_0051e976:
        MOV eax, dword ptr [ebp - 0x2c]
    hudKernel_getPlayerAux2_0051e979:
        TEST eax, eax
    hudKernel_getPlayerAux2_0051e97b:
        JE hudKernel_getPlayerAux2_0051e986
    hudKernel_getPlayerAux2_0051e97d:
        MOV ecx, dword ptr [ebp - 0x28]
    hudKernel_getPlayerAux2_0051e980:
        MOV edx, dword ptr [ecx]
    hudKernel_getPlayerAux2_0051e982:
        PUSH eax
    hudKernel_getPlayerAux2_0051e983:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getPlayerAux2_0051e986:
        MOV eax, 1
    hudKernel_getPlayerAux2_0051e98b:
        MOV esi, dword ptr [ebp - 0x1c]
    hudKernel_getPlayerAux2_0051e98e:
        MOV ebx, dword ptr [ebp - 0x18]
    hudKernel_getPlayerAux2_0051e991:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getPlayerAux2_0051e994:
    hudKernel_getPlayerAux2_0051e99b:
        MOV esp, ebp
    hudKernel_getPlayerAux2_0051e99d:
        POP ebp
    hudKernel_getPlayerAux2_0051e99e:
        RET
    hudKernel_getPlayerAux2_0051e99f:
        ADD esp, -0x14
    hudKernel_getPlayerAux2_0051e9a2:
        LEA eax, [ebp - 0x34]
    hudKernel_getPlayerAux2_0051e9a5:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_getPlayerAux2_0051e9ab:
        MOV dword ptr [esp], eax
    hudKernel_getPlayerAux2_0051e9ae:
        MOV ecx, dword ptr [edx + 0x78c]
    hudKernel_getPlayerAux2_0051e9b4:
        MOV dword ptr [esp + 4], 0x10
    hudKernel_getPlayerAux2_0051e9bc:
        MOV dword ptr [esp + 8], offset hudText_009d4684
    hudKernel_getPlayerAux2_0051e9c4:
        FLD dword ptr [ecx + 0x20]
    hudKernel_getPlayerAux2_0051e9c7:
        FSTP qword ptr [esp + 0xc]
    hudKernel_getPlayerAux2_0051e9cb:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatText
    hudKernel_getPlayerAux2_0051e9d0:
        ADD esp, 0x14
    hudKernel_getPlayerAux2_0051e9d3:
        JMP hudKernel_getPlayerAux2_0051e945
    hudKernel_getPlayerAux2_0051e9d8:
        LEA ecx, [ebp - 0x34]
    hudKernel_getPlayerAux2_0051e9db:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlayerAux2_0051e9e0:
        MOV edx, dword ptr [eax + 0x78c]
    hudKernel_getPlayerAux2_0051e9e6:
        PUSH dword ptr [edx + 0x18]
    hudKernel_getPlayerAux2_0051e9e9:
        PUSH offset hudText_009bfa68
    hudKernel_getPlayerAux2_0051e9ee:
        PUSH 0x10
    hudKernel_getPlayerAux2_0051e9f0:
        PUSH ecx
    hudKernel_getPlayerAux2_0051e9f1:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatText
    hudKernel_getPlayerAux2_0051e9f6:
        ADD esp, 0x10
    hudKernel_getPlayerAux2_0051e9f9:
        JMP hudKernel_getPlayerAux2_0051e945
    hudKernel_getPlayerAux2_0051e9fe:
        MOV edx, offset hudText_009bc520
    hudKernel_getPlayerAux2_0051ea03:
        JMP hudKernel_getPlayerAux2_0051e95a
    }
}
__declspec(naked) int __fastcall hudKernel_getPlayerAuxScoreDelta(lua_State*,HudFrameLifetime*) { //0051ea08
    __asm {
    hudKernel_getPlayerAuxScoreDelta_0051ea08:
        PUSH ebp
    hudKernel_getPlayerAuxScoreDelta_0051ea09:
        MOV ebp, esp
    hudKernel_getPlayerAuxScoreDelta_0051ea0b:
        PUSH -1
    hudKernel_getPlayerAuxScoreDelta_0051ea0d:
        PUSH 0
    hudKernel_getPlayerAuxScoreDelta_0051ea12:
        MOV eax, 0
    hudKernel_getPlayerAuxScoreDelta_0051ea18:
        PUSH eax
    hudKernel_getPlayerAuxScoreDelta_0051ea19:
    hudKernel_getPlayerAuxScoreDelta_0051ea20:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getPlayerAuxScoreDelta_0051ea23:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getPlayerAuxScoreDelta_0051ea26:
        MOV dword ptr [ebp - 0x2c], edi
    hudKernel_getPlayerAuxScoreDelta_0051ea29:
        MOV dword ptr [ebp - 0x28], esi
    hudKernel_getPlayerAuxScoreDelta_0051ea2c:
        MOV dword ptr [ebp - 0x24], ebx
    hudKernel_getPlayerAuxScoreDelta_0051ea2f:
        MOV dword ptr [ebp - 0x1c], ecx
    hudKernel_getPlayerAuxScoreDelta_0051ea32:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlayerAuxScoreDelta_0051ea37:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ea39:
        JE hudKernel_getPlayerAuxScoreDelta_0051ea6c
    hudKernel_getPlayerAuxScoreDelta_0051ea3b:
        CMP dword ptr [eax + 0x78c], 0
    hudKernel_getPlayerAuxScoreDelta_0051ea42:
        JE hudKernel_getPlayerAuxScoreDelta_0051ea6c
    hudKernel_getPlayerAuxScoreDelta_0051ea44:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRaceRegistry
    hudKernel_getPlayerAuxScoreDelta_0051ea49:
        MOV ecx, eax
    hudKernel_getPlayerAuxScoreDelta_0051ea4b:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudCurrentRace
    hudKernel_getPlayerAuxScoreDelta_0051ea50:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ea52:
        JE hudKernel_getPlayerAuxScoreDelta_0051ea6c
    hudKernel_getPlayerAuxScoreDelta_0051ea54:
        MOV eax, dword ptr [eax + 0xa4]
    hudKernel_getPlayerAuxScoreDelta_0051ea5a:
        CMP eax, 1
    hudKernel_getPlayerAuxScoreDelta_0051ea5d:
        MOV dword ptr [ebp - 0x18], eax
    hudKernel_getPlayerAuxScoreDelta_0051ea60:
        JE hudKernel_getPlayerAuxScoreDelta_0051ea7c
    hudKernel_getPlayerAuxScoreDelta_0051ea62:
        CMP eax, 3
    hudKernel_getPlayerAuxScoreDelta_0051ea65:
        JE hudKernel_getPlayerAuxScoreDelta_0051ea7c
    hudKernel_getPlayerAuxScoreDelta_0051ea67:
        CMP eax, 6
    hudKernel_getPlayerAuxScoreDelta_0051ea6a:
        JE hudKernel_getPlayerAuxScoreDelta_0051ea7c
    hudKernel_getPlayerAuxScoreDelta_0051ea6c:
        XOR eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ea6e:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getPlayerAuxScoreDelta_0051ea71:
    hudKernel_getPlayerAuxScoreDelta_0051ea78:
        MOV esp, ebp
    hudKernel_getPlayerAuxScoreDelta_0051ea7a:
        POP ebp
    hudKernel_getPlayerAuxScoreDelta_0051ea7b:
        RET
    hudKernel_getPlayerAuxScoreDelta_0051ea7c:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ea7e:
        JL hudKernel_getPlayerAuxScoreDelta_0051ea6c
    hudKernel_getPlayerAuxScoreDelta_0051ea80:
        LEA eax, [ebp - 0x40]
    hudKernel_getPlayerAuxScoreDelta_0051ea83:
        MOV ecx, dword ptr [hudStringAllocatorCell]
        MOV ecx, dword ptr [ecx]
    hudKernel_getPlayerAuxScoreDelta_0051ea89:
        MOV edx, 0
    hudKernel_getPlayerAuxScoreDelta_0051ea8e:
        MOV dword ptr [ebp - 0x48], eax
    hudKernel_getPlayerAuxScoreDelta_0051ea91:
        MOV dword ptr [ebp - 0x38], edx
    hudKernel_getPlayerAuxScoreDelta_0051ea94:
        MOV dword ptr [ebp - 0x3c], edx
    hudKernel_getPlayerAuxScoreDelta_0051ea97:
        MOV dword ptr [ebp - 0x40], edx
    hudKernel_getPlayerAuxScoreDelta_0051ea9a:
        MOV dword ptr [ebp - 0x34], ecx
    hudKernel_getPlayerAuxScoreDelta_0051ea9d:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getPlayerAuxScoreDelta_0051eaa4:
        MOV eax, offset hudText_009bc520
    hudKernel_getPlayerAuxScoreDelta_0051eaa9:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051eaab:
        JE hudKernel_getPlayerAuxScoreDelta_0051eafe
    hudKernel_getPlayerAuxScoreDelta_0051eab1:
        CMP dword ptr [ebp - 0x40], 0
    hudKernel_getPlayerAuxScoreDelta_0051eab5:
        JLE hudKernel_getPlayerAuxScoreDelta_0051eac3
    hudKernel_getPlayerAuxScoreDelta_0051eab7:
        MOV dword ptr [ebp - 0x3c], 1
    hudKernel_getPlayerAuxScoreDelta_0051eabe:
        MOV ebx, dword ptr [ebp - 0x38]
    hudKernel_getPlayerAuxScoreDelta_0051eac1:
        JMP hudKernel_getPlayerAuxScoreDelta_0051eaf4
    hudKernel_getPlayerAuxScoreDelta_0051eac3:
        MOV esi, dword ptr [ebp - 0x34]
    hudKernel_getPlayerAuxScoreDelta_0051eac6:
        MOV eax, dword ptr [esi]
    hudKernel_getPlayerAuxScoreDelta_0051eac8:
        MOV ecx, esi
    hudKernel_getPlayerAuxScoreDelta_0051eaca:
        PUSH 1
    hudKernel_getPlayerAuxScoreDelta_0051eacc:
        PUSH dword ptr [ebp - 0x38]
    hudKernel_getPlayerAuxScoreDelta_0051eacf:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    hudKernel_getPlayerAuxScoreDelta_0051ead2:
        MOV ebx, eax
    hudKernel_getPlayerAuxScoreDelta_0051ead4:
        MOV edx, dword ptr [esi]
    hudKernel_getPlayerAuxScoreDelta_0051ead6:
        MOV ecx, esi
    hudKernel_getPlayerAuxScoreDelta_0051ead8:
        PUSH ebx
    hudKernel_getPlayerAuxScoreDelta_0051ead9:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getPlayerAuxScoreDelta_0051eadc:
        TEST ebx, ebx
    hudKernel_getPlayerAuxScoreDelta_0051eade:
        JE hudKernel_getPlayerAuxScoreDelta_0051eafe
    hudKernel_getPlayerAuxScoreDelta_0051eae4:
        MOV dword ptr [ebp - 0x3c], 1
    hudKernel_getPlayerAuxScoreDelta_0051eaeb:
        SHR eax, 0
    hudKernel_getPlayerAuxScoreDelta_0051eaee:
        MOV dword ptr [ebp - 0x40], eax
    hudKernel_getPlayerAuxScoreDelta_0051eaf1:
        MOV dword ptr [ebp - 0x38], ebx
    hudKernel_getPlayerAuxScoreDelta_0051eaf4:
        MOV esi, offset hudText_009bc520
    hudKernel_getPlayerAuxScoreDelta_0051eaf9:
        MOVZX edx, byte ptr [esi]
    hudKernel_getPlayerAuxScoreDelta_0051eafc:
        MOV byte ptr [ebx], dl
    hudKernel_getPlayerAuxScoreDelta_0051eafe:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getPlayerAuxScoreDelta_0051eb05:
        MOV eax, dword ptr [ebp - 0x18]
    hudKernel_getPlayerAuxScoreDelta_0051eb08:
        CMP eax, 1
    hudKernel_getPlayerAuxScoreDelta_0051eb0b:
        JE hudKernel_getPlayerAuxScoreDelta_0051ec02
    hudKernel_getPlayerAuxScoreDelta_0051eb11:
        FLD dword ptr [hudLiteral_008fc3f8]
    hudKernel_getPlayerAuxScoreDelta_0051eb17:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlayerAuxScoreDelta_0051eb1c:
        MOV edx, dword ptr [eax + 0x78c]
    hudKernel_getPlayerAuxScoreDelta_0051eb22:
        FSTP dword ptr [ebp - 0x14]
    hudKernel_getPlayerAuxScoreDelta_0051eb25:
        XOR ebx, ebx
    hudKernel_getPlayerAuxScoreDelta_0051eb27:
        FLD dword ptr [edx + 0x20]
    hudKernel_getPlayerAuxScoreDelta_0051eb2a:
        FSTP dword ptr [ebp - 0x20]
    hudKernel_getPlayerAuxScoreDelta_0051eb2d:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudActiveCount
    hudKernel_getPlayerAuxScoreDelta_0051eb32:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051eb34:
        JLE hudKernel_getPlayerAuxScoreDelta_0051eb7b
    hudKernel_getPlayerAuxScoreDelta_0051eb36:
        MOV ecx, ebx
    hudKernel_getPlayerAuxScoreDelta_0051eb38:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudActivePlayer
    hudKernel_getPlayerAuxScoreDelta_0051eb3d:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051eb3f:
        JE hudKernel_getPlayerAuxScoreDelta_0051eb71
    hudKernel_getPlayerAuxScoreDelta_0051eb41:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_getPlayerAuxScoreDelta_0051eb47:
        MOV esi, dword ptr [edx + 0x78c]
    hudKernel_getPlayerAuxScoreDelta_0051eb4d:
        CMP eax, dword ptr [esi + 0x80]
    hudKernel_getPlayerAuxScoreDelta_0051eb53:
        JE hudKernel_getPlayerAuxScoreDelta_0051eb71
    hudKernel_getPlayerAuxScoreDelta_0051eb55:
        MOV edx, dword ptr [eax + 0x94]
    hudKernel_getPlayerAuxScoreDelta_0051eb5b:
        FLD dword ptr [edx + 0x20]
    hudKernel_getPlayerAuxScoreDelta_0051eb5e:
        FLD dword ptr [ebp - 0x14]
    hudKernel_getPlayerAuxScoreDelta_0051eb61:
        FCOM st(1)
    hudKernel_getPlayerAuxScoreDelta_0051eb63:
        FNSTSW ax
    hudKernel_getPlayerAuxScoreDelta_0051eb65:
        SAHF
    hudKernel_getPlayerAuxScoreDelta_0051eb66:
        FXCH st(1)
    hudKernel_getPlayerAuxScoreDelta_0051eb68:
        JAE hudKernel_getPlayerAuxScoreDelta_0051eb6c
    hudKernel_getPlayerAuxScoreDelta_0051eb6a:
        FST st(1)
    hudKernel_getPlayerAuxScoreDelta_0051eb6c:
        FSTP st(0)
    hudKernel_getPlayerAuxScoreDelta_0051eb6e:
        FSTP dword ptr [ebp - 0x14]
    hudKernel_getPlayerAuxScoreDelta_0051eb71:
        INC ebx
    hudKernel_getPlayerAuxScoreDelta_0051eb72:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudActiveCount
    hudKernel_getPlayerAuxScoreDelta_0051eb77:
        CMP ebx, eax
    hudKernel_getPlayerAuxScoreDelta_0051eb79:
        JL hudKernel_getPlayerAuxScoreDelta_0051eb36
    hudKernel_getPlayerAuxScoreDelta_0051eb7b:
        ADD esp, -0x14
    hudKernel_getPlayerAuxScoreDelta_0051eb7e:
        LEA eax, [ebp - 0x40]
    hudKernel_getPlayerAuxScoreDelta_0051eb81:
        MOV dword ptr [esp], eax
    hudKernel_getPlayerAuxScoreDelta_0051eb84:
        MOV dword ptr [esp + 4], 0x10
    hudKernel_getPlayerAuxScoreDelta_0051eb8c:
        MOV dword ptr [esp + 8], offset hudText_009d468c
    hudKernel_getPlayerAuxScoreDelta_0051eb94:
        FLD dword ptr [ebp - 0x20]
    hudKernel_getPlayerAuxScoreDelta_0051eb97:
        FSUB dword ptr [ebp - 0x14]
    hudKernel_getPlayerAuxScoreDelta_0051eb9a:
        FSTP qword ptr [esp + 0xc]
    hudKernel_getPlayerAuxScoreDelta_0051eb9e:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatText
    hudKernel_getPlayerAuxScoreDelta_0051eba3:
        ADD esp, 0x14
    hudKernel_getPlayerAuxScoreDelta_0051eba6:
        MOV edx, dword ptr [ebp - 0x38]
    hudKernel_getPlayerAuxScoreDelta_0051eba9:
        TEST edx, edx
    hudKernel_getPlayerAuxScoreDelta_0051ebab:
        JE hudKernel_getPlayerAuxScoreDelta_0051ebfb
    hudKernel_getPlayerAuxScoreDelta_0051ebad:
        CMP dword ptr [ebp - 0x3c], 0
    hudKernel_getPlayerAuxScoreDelta_0051ebb1:
        JLE hudKernel_getPlayerAuxScoreDelta_0051ebfb
    hudKernel_getPlayerAuxScoreDelta_0051ebb3:
        MOV ecx, dword ptr [ebp - 0x1c]
    hudKernel_getPlayerAuxScoreDelta_0051ebb6:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getPlayerAuxScoreDelta_0051ebbb:
        LEA eax, [ebp - 0x40]
    hudKernel_getPlayerAuxScoreDelta_0051ebbe:
        MOV dword ptr [ebp - 0x30], eax
    hudKernel_getPlayerAuxScoreDelta_0051ebc1:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getPlayerAuxScoreDelta_0051ebc8:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getPlayerAuxScoreDelta_0051ebcf:
        MOV eax, dword ptr [ebp - 0x38]
    hudKernel_getPlayerAuxScoreDelta_0051ebd2:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ebd4:
        JE hudKernel_getPlayerAuxScoreDelta_0051ebdf
    hudKernel_getPlayerAuxScoreDelta_0051ebd6:
        MOV ecx, dword ptr [ebp - 0x34]
    hudKernel_getPlayerAuxScoreDelta_0051ebd9:
        MOV edx, dword ptr [ecx]
    hudKernel_getPlayerAuxScoreDelta_0051ebdb:
        PUSH eax
    hudKernel_getPlayerAuxScoreDelta_0051ebdc:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getPlayerAuxScoreDelta_0051ebdf:
        MOV eax, 1
    hudKernel_getPlayerAuxScoreDelta_0051ebe4:
        MOV edi, dword ptr [ebp - 0x2c]
    hudKernel_getPlayerAuxScoreDelta_0051ebe7:
        MOV esi, dword ptr [ebp - 0x28]
    hudKernel_getPlayerAuxScoreDelta_0051ebea:
        MOV ebx, dword ptr [ebp - 0x24]
    hudKernel_getPlayerAuxScoreDelta_0051ebed:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getPlayerAuxScoreDelta_0051ebf0:
    hudKernel_getPlayerAuxScoreDelta_0051ebf7:
        MOV esp, ebp
    hudKernel_getPlayerAuxScoreDelta_0051ebf9:
        POP ebp
    hudKernel_getPlayerAuxScoreDelta_0051ebfa:
        RET
    hudKernel_getPlayerAuxScoreDelta_0051ebfb:
        MOV edx, offset hudText_009bc520
    hudKernel_getPlayerAuxScoreDelta_0051ec00:
        JMP hudKernel_getPlayerAuxScoreDelta_0051ebb3
    hudKernel_getPlayerAuxScoreDelta_0051ec02:
        XOR edi, edi
    hudKernel_getPlayerAuxScoreDelta_0051ec04:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlayerAuxScoreDelta_0051ec09:
        MOV edx, dword ptr [eax + 0x78c]
    hudKernel_getPlayerAuxScoreDelta_0051ec0f:
        MOV esi, dword ptr [edx + 0x18]
    hudKernel_getPlayerAuxScoreDelta_0051ec12:
        XOR ebx, ebx
    hudKernel_getPlayerAuxScoreDelta_0051ec14:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudActiveCount
    hudKernel_getPlayerAuxScoreDelta_0051ec19:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ec1b:
        JLE hudKernel_getPlayerAuxScoreDelta_0051ec55
    hudKernel_getPlayerAuxScoreDelta_0051ec1d:
        MOV ecx, ebx
    hudKernel_getPlayerAuxScoreDelta_0051ec1f:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudActivePlayer
    hudKernel_getPlayerAuxScoreDelta_0051ec24:
        TEST eax, eax
    hudKernel_getPlayerAuxScoreDelta_0051ec26:
        JE hudKernel_getPlayerAuxScoreDelta_0051ec4b
    hudKernel_getPlayerAuxScoreDelta_0051ec28:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_getPlayerAuxScoreDelta_0051ec2e:
        MOV edx, dword ptr [edx + 0x78c]
    hudKernel_getPlayerAuxScoreDelta_0051ec34:
        CMP eax, dword ptr [edx + 0x80]
    hudKernel_getPlayerAuxScoreDelta_0051ec3a:
        JE hudKernel_getPlayerAuxScoreDelta_0051ec4b
    hudKernel_getPlayerAuxScoreDelta_0051ec3c:
        MOV eax, dword ptr [eax + 0x94]
    hudKernel_getPlayerAuxScoreDelta_0051ec42:
        MOV edx, dword ptr [eax + 0x18]
    hudKernel_getPlayerAuxScoreDelta_0051ec45:
        CMP edx, edi
    hudKernel_getPlayerAuxScoreDelta_0051ec47:
        JLE hudKernel_getPlayerAuxScoreDelta_0051ec4b
    hudKernel_getPlayerAuxScoreDelta_0051ec49:
        MOV edi, edx
    hudKernel_getPlayerAuxScoreDelta_0051ec4b:
        INC ebx
    hudKernel_getPlayerAuxScoreDelta_0051ec4c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudActiveCount
    hudKernel_getPlayerAuxScoreDelta_0051ec51:
        CMP ebx, eax
    hudKernel_getPlayerAuxScoreDelta_0051ec53:
        JL hudKernel_getPlayerAuxScoreDelta_0051ec1d
    hudKernel_getPlayerAuxScoreDelta_0051ec55:
        LEA eax, [ebp - 0x40]
    hudKernel_getPlayerAuxScoreDelta_0051ec58:
        SUB esi, edi
    hudKernel_getPlayerAuxScoreDelta_0051ec5a:
        PUSH esi
    hudKernel_getPlayerAuxScoreDelta_0051ec5b:
        PUSH offset hudText_009d4688
    hudKernel_getPlayerAuxScoreDelta_0051ec60:
        PUSH 0x10
    hudKernel_getPlayerAuxScoreDelta_0051ec62:
        PUSH eax
    hudKernel_getPlayerAuxScoreDelta_0051ec63:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatText
    hudKernel_getPlayerAuxScoreDelta_0051ec68:
        ADD esp, 0x10
    hudKernel_getPlayerAuxScoreDelta_0051ec6b:
        JMP hudKernel_getPlayerAuxScoreDelta_0051eba6
    }
}
__declspec(naked) int __fastcall hudKernel_isComboActive(lua_State*) { //0051ec70
    __asm {
    hudKernel_isComboActive_0051ec70:
        PUSH ebp
    hudKernel_isComboActive_0051ec71:
        PUSH ebx
    hudKernel_isComboActive_0051ec72:
        SUB esp, 0xc
    hudKernel_isComboActive_0051ec75:
        MOV ebp, ecx
    hudKernel_isComboActive_0051ec77:
        MOV ecx, ebp
    hudKernel_isComboActive_0051ec79:
        MOV edx, 1
    hudKernel_isComboActive_0051ec7e:
        CALL hudLuaNumber
    hudKernel_isComboActive_0051ec83:
        FSTP dword ptr [esp + 8]
    hudKernel_isComboActive_0051ec87:
        FLD dword ptr [esp + 8]
    hudKernel_isComboActive_0051ec8b:
        FISTP dword ptr [esp]
    hudKernel_isComboActive_0051ec8e:
        MOV ebx, dword ptr [esp]
    hudKernel_isComboActive_0051ec91:
        DEC ebx
    hudKernel_isComboActive_0051ec92:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_isComboActive_0051ec97:
        TEST eax, eax
    hudKernel_isComboActive_0051ec99:
        JE hudKernel_isComboActive_0051eca3
    hudKernel_isComboActive_0051ec9b:
        MOV eax, dword ptr [eax + 0x11c]
    hudKernel_isComboActive_0051eca1:
        JMP hudKernel_isComboActive_0051eca5
    hudKernel_isComboActive_0051eca3:
        XOR eax, eax
    hudKernel_isComboActive_0051eca5:
        TEST eax, eax
    hudKernel_isComboActive_0051eca7:
        JE hudKernel_isComboActive_0051ecb1
    hudKernel_isComboActive_0051eca9:
        MOV edx, dword ptr [eax + 0x80]
    hudKernel_isComboActive_0051ecaf:
        JMP hudKernel_isComboActive_0051ecb3
    hudKernel_isComboActive_0051ecb1:
        XOR edx, edx
    hudKernel_isComboActive_0051ecb3:
        XOR eax, eax
    hudKernel_isComboActive_0051ecb5:
        TEST edx, edx
    hudKernel_isComboActive_0051ecb7:
        JE hudKernel_isComboActive_0051eccf
    hudKernel_isComboActive_0051ecb9:
        MOV ecx, dword ptr [edx + 0x94]
    hudKernel_isComboActive_0051ecbf:
        CALL hudCarModifiers
    hudKernel_isComboActive_0051ecc4:
        ADD eax, 0x14
    hudKernel_isComboActive_0051ecc7:
        MOV ecx, eax
    hudKernel_isComboActive_0051ecc9:
        PUSH ebx
    hudKernel_isComboActive_0051ecca:
        CALL hudComboActive
    hudKernel_isComboActive_0051eccf:
        MOVZX eax, al
    hudKernel_isComboActive_0051ecd2:
        MOV ecx, ebp
    hudKernel_isComboActive_0051ecd4:
        MOV edx, eax
    hudKernel_isComboActive_0051ecd6:
        CALL hudPushBoolean
    hudKernel_isComboActive_0051ecdb:
        MOV eax, 1
    hudKernel_isComboActive_0051ece0:
        ADD esp, 0xc
    hudKernel_isComboActive_0051ece3:
        POP ebx
    hudKernel_isComboActive_0051ece4:
        POP ebp
    hudKernel_isComboActive_0051ece5:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getStartDelay(lua_State*) { //0051ece8
    __asm {
    hudKernel_getStartDelay_0051ece8:
        PUSH ebp
    hudKernel_getStartDelay_0051ece9:
        SUB esp, 0x18
    hudKernel_getStartDelay_0051ecec:
        MOV ebp, ecx
    hudKernel_getStartDelay_0051ecee:
        CALL CurrentGameHudTiming
    hudKernel_getStartDelay_0051ecf3:
        TEST eax, eax
    hudKernel_getStartDelay_0051ecf5:
        JE hudKernel_getStartDelay_0051ed39
    hudKernel_getStartDelay_0051ecf7:
        ADD esp, -8
    hudKernel_getStartDelay_0051ecfa:
        MOV ecx, ebp
    hudKernel_getStartDelay_0051ecfc:
        FLD dword ptr [hudLiteral_008fc3fc]
    hudKernel_getStartDelay_0051ed02:
        FADD dword ptr [eax + 0x20]
    hudKernel_getStartDelay_0051ed05:
        FNSTCW word ptr [esp + 8]
    hudKernel_getStartDelay_0051ed09:
        MOVZX eax, word ptr [esp + 8]
    hudKernel_getStartDelay_0051ed0e:
        OR eax, 0xc00
    hudKernel_getStartDelay_0051ed13:
        MOV dword ptr [esp + 0x10], eax
    hudKernel_getStartDelay_0051ed17:
        FLDCW word ptr [esp + 0x10]
    hudKernel_getStartDelay_0051ed1b:
        FISTP dword ptr [esp + 0x18]
    hudKernel_getStartDelay_0051ed1f:
        FLDCW word ptr [esp + 8]
    hudKernel_getStartDelay_0051ed23:
        FILD dword ptr [esp + 0x18]
    hudKernel_getStartDelay_0051ed27:
        FSTP qword ptr [esp]
    hudKernel_getStartDelay_0051ed2a:
        CALL hudPushNumber
    hudKernel_getStartDelay_0051ed2f:
        MOV eax, 1
    hudKernel_getStartDelay_0051ed34:
        ADD esp, 0x18
    hudKernel_getStartDelay_0051ed37:
        POP ebp
    hudKernel_getStartDelay_0051ed38:
        RET
    hudKernel_getStartDelay_0051ed39:
        ADD esp, -8
    hudKernel_getStartDelay_0051ed3c:
        MOV ecx, ebp
    hudKernel_getStartDelay_0051ed3e:
        FLD qword ptr [hudLiteral_008fc398]
    hudKernel_getStartDelay_0051ed44:
        FSTP qword ptr [esp]
    hudKernel_getStartDelay_0051ed47:
        CALL hudPushNumber
    hudKernel_getStartDelay_0051ed4c:
        JMP hudKernel_getStartDelay_0051ed2f
    }
}
__declspec(naked) int __fastcall hudKernel_isWrongWay(lua_State*) { //0051ed50
    __asm {
    hudKernel_isWrongWay_0051ed50:
        PUSH ebp
    hudKernel_isWrongWay_0051ed51:
        PUSH ebx
    hudKernel_isWrongWay_0051ed52:
        MOV ebp, ecx
    hudKernel_isWrongWay_0051ed54:
        XOR ebx, ebx
    hudKernel_isWrongWay_0051ed56:
        CALL hudRaceRegistry
    hudKernel_isWrongWay_0051ed5b:
        MOV ecx, eax
    hudKernel_isWrongWay_0051ed5d:
        CALL hudCurrentRace
    hudKernel_isWrongWay_0051ed62:
        TEST eax, eax
    hudKernel_isWrongWay_0051ed64:
        JE hudKernel_isWrongWay_0051ed71
    hudKernel_isWrongWay_0051ed66:
        MOV edx, dword ptr [eax + 0xa4]
    hudKernel_isWrongWay_0051ed6c:
        CMP edx, 1
    hudKernel_isWrongWay_0051ed6f:
        JE hudKernel_isWrongWay_0051ed8c
    hudKernel_isWrongWay_0051ed71:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_isWrongWay_0051ed77:
        TEST edx, edx
    hudKernel_isWrongWay_0051ed79:
        JE hudKernel_isWrongWay_0051ed8c
    hudKernel_isWrongWay_0051ed7b:
        MOV ecx, dword ptr [edx + 0x78c]
    hudKernel_isWrongWay_0051ed81:
        TEST ecx, ecx
    hudKernel_isWrongWay_0051ed83:
        JE hudKernel_isWrongWay_0051ed8c
    hudKernel_isWrongWay_0051ed85:
        CALL hudWrongWay
    hudKernel_isWrongWay_0051ed8a:
        MOV ebx, eax
    hudKernel_isWrongWay_0051ed8c:
        MOVZX ebx, bl
    hudKernel_isWrongWay_0051ed8f:
        MOV ecx, ebp
    hudKernel_isWrongWay_0051ed91:
        MOV edx, ebx
    hudKernel_isWrongWay_0051ed93:
        CALL hudPushBoolean
    hudKernel_isWrongWay_0051ed98:
        MOV eax, 1
    hudKernel_isWrongWay_0051ed9d:
        POP ebx
    hudKernel_isWrongWay_0051ed9e:
        POP ebp
    hudKernel_isWrongWay_0051ed9f:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getRemainTime(lua_State*,HudFrameLifetime*) { //0051eda0
    __asm {
    hudKernel_getRemainTime_0051eda0:
        PUSH ebp
    hudKernel_getRemainTime_0051eda1:
        MOV ebp, esp
    hudKernel_getRemainTime_0051eda3:
        PUSH -1
    hudKernel_getRemainTime_0051eda5:
        PUSH 0
    hudKernel_getRemainTime_0051edaa:
        MOV eax, 0
    hudKernel_getRemainTime_0051edb0:
        PUSH eax
    hudKernel_getRemainTime_0051edb1:
    hudKernel_getRemainTime_0051edb8:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getRemainTime_0051edbb:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getRemainTime_0051edbe:
        MOV dword ptr [ebp - 0x28], edi
    hudKernel_getRemainTime_0051edc1:
        MOV dword ptr [ebp - 0x24], esi
    hudKernel_getRemainTime_0051edc4:
        MOV dword ptr [ebp - 0x20], ebx
    hudKernel_getRemainTime_0051edc7:
        MOV dword ptr [ebp - 0x18], ecx
    hudKernel_getRemainTime_0051edca:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRaceRegistry
    hudKernel_getRemainTime_0051edcf:
        MOV ecx, eax
    hudKernel_getRemainTime_0051edd1:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudCurrentRace
    hudKernel_getRemainTime_0051edd6:
        MOV dword ptr [ebp - 0x14], eax
    hudKernel_getRemainTime_0051edd9:
        LEA eax, [ebp - 0x3c]
    hudKernel_getRemainTime_0051eddc:
        MOV ecx, dword ptr [hudStringAllocatorCell]
        MOV ecx, dword ptr [ecx]
    hudKernel_getRemainTime_0051ede2:
        MOV edx, 0
    hudKernel_getRemainTime_0051ede7:
        MOV dword ptr [ebp - 0x44], eax
    hudKernel_getRemainTime_0051edea:
        MOV dword ptr [ebp - 0x34], edx
    hudKernel_getRemainTime_0051eded:
        MOV dword ptr [ebp - 0x38], edx
    hudKernel_getRemainTime_0051edf0:
        MOV dword ptr [ebp - 0x3c], edx
    hudKernel_getRemainTime_0051edf3:
        MOV dword ptr [ebp - 0x30], ecx
    hudKernel_getRemainTime_0051edf6:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getRemainTime_0051edfd:
        MOV eax, offset hudText_009bc520
    hudKernel_getRemainTime_0051ee02:
        TEST eax, eax
    hudKernel_getRemainTime_0051ee04:
        JE hudKernel_getRemainTime_0051ee57
    hudKernel_getRemainTime_0051ee0a:
        CMP dword ptr [ebp - 0x3c], 0
    hudKernel_getRemainTime_0051ee0e:
        JLE hudKernel_getRemainTime_0051ee1c
    hudKernel_getRemainTime_0051ee10:
        MOV dword ptr [ebp - 0x38], 1
    hudKernel_getRemainTime_0051ee17:
        MOV ebx, dword ptr [ebp - 0x34]
    hudKernel_getRemainTime_0051ee1a:
        JMP hudKernel_getRemainTime_0051ee4d
    hudKernel_getRemainTime_0051ee1c:
        MOV esi, dword ptr [ebp - 0x30]
    hudKernel_getRemainTime_0051ee1f:
        MOV eax, dword ptr [esi]
    hudKernel_getRemainTime_0051ee21:
        MOV ecx, esi
    hudKernel_getRemainTime_0051ee23:
        PUSH 1
    hudKernel_getRemainTime_0051ee25:
        PUSH dword ptr [ebp - 0x34]
    hudKernel_getRemainTime_0051ee28:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    hudKernel_getRemainTime_0051ee2b:
        MOV ebx, eax
    hudKernel_getRemainTime_0051ee2d:
        MOV edx, dword ptr [esi]
    hudKernel_getRemainTime_0051ee2f:
        MOV ecx, esi
    hudKernel_getRemainTime_0051ee31:
        PUSH ebx
    hudKernel_getRemainTime_0051ee32:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getRemainTime_0051ee35:
        TEST ebx, ebx
    hudKernel_getRemainTime_0051ee37:
        JE hudKernel_getRemainTime_0051ee57
    hudKernel_getRemainTime_0051ee3d:
        MOV dword ptr [ebp - 0x38], 1
    hudKernel_getRemainTime_0051ee44:
        SHR eax, 0
    hudKernel_getRemainTime_0051ee47:
        MOV dword ptr [ebp - 0x3c], eax
    hudKernel_getRemainTime_0051ee4a:
        MOV dword ptr [ebp - 0x34], ebx
    hudKernel_getRemainTime_0051ee4d:
        MOV esi, offset hudText_009bc520
    hudKernel_getRemainTime_0051ee52:
        MOVZX edx, byte ptr [esi]
    hudKernel_getRemainTime_0051ee55:
        MOV byte ptr [ebx], dl
    hudKernel_getRemainTime_0051ee57:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getRemainTime_0051ee5e:
        MOV eax, dword ptr [ebp - 0x14]
    hudKernel_getRemainTime_0051ee61:
        TEST eax, eax
    hudKernel_getRemainTime_0051ee63:
        JE hudKernel_getRemainTime_0051eeaf
    hudKernel_getRemainTime_0051ee65:
        MOV edx, dword ptr [eax + 0xa4]
    hudKernel_getRemainTime_0051ee6b:
        CMP edx, 7
    hudKernel_getRemainTime_0051ee6e:
        JE hudKernel_getRemainTime_0051ef01
    hudKernel_getRemainTime_0051ee74:
        MOV edx, dword ptr [ebp - 0x14]
    hudKernel_getRemainTime_0051ee77:
        FLD dword ptr [edx + 0x64]
    hudKernel_getRemainTime_0051ee7a:
        FST dword ptr [ebp - 0x1c]
    hudKernel_getRemainTime_0051ee7d:
        FCOMP dword ptr [hudLiteral_008fc400]
    hudKernel_getRemainTime_0051ee83:
        FNSTSW ax
    hudKernel_getRemainTime_0051ee85:
        SAHF
    hudKernel_getRemainTime_0051ee86:
        JB hudKernel_getRemainTime_0051eeaf
    hudKernel_getRemainTime_0051ee88:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRaceClock
    hudKernel_getRemainTime_0051ee8d:
        FLD dword ptr [ebp - 0x1c]
    hudKernel_getRemainTime_0051ee90:
        FSUBRP st(1), st(0)
    hudKernel_getRemainTime_0051ee92:
        FST dword ptr [ebp - 0x1c]
    hudKernel_getRemainTime_0051ee95:
        FCOMP dword ptr [hudLiteral_008fc400]
    hudKernel_getRemainTime_0051ee9b:
        FNSTSW ax
    hudKernel_getRemainTime_0051ee9d:
        SAHF
    hudKernel_getRemainTime_0051ee9e:
        JB hudKernel_getRemainTime_0051eeaf
    hudKernel_getRemainTime_0051eea0:
        PUSH edi
    hudKernel_getRemainTime_0051eea1:
        LEA ecx, [ebp - 0x3c]
    hudKernel_getRemainTime_0051eea4:
        FLD dword ptr [ebp - 0x1c]
    hudKernel_getRemainTime_0051eea7:
        FSTP dword ptr [esp]
    hudKernel_getRemainTime_0051eeaa:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatTime
    hudKernel_getRemainTime_0051eeaf:
        MOV edx, dword ptr [ebp - 0x34]
    hudKernel_getRemainTime_0051eeb2:
        TEST edx, edx
    hudKernel_getRemainTime_0051eeb4:
        JE hudKernel_getRemainTime_0051ef2c
    hudKernel_getRemainTime_0051eeb6:
        CMP dword ptr [ebp - 0x38], 0
    hudKernel_getRemainTime_0051eeba:
        JLE hudKernel_getRemainTime_0051ef2c
    hudKernel_getRemainTime_0051eebc:
        MOV ecx, dword ptr [ebp - 0x18]
    hudKernel_getRemainTime_0051eebf:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getRemainTime_0051eec4:
        LEA eax, [ebp - 0x3c]
    hudKernel_getRemainTime_0051eec7:
        MOV dword ptr [ebp - 0x2c], eax
    hudKernel_getRemainTime_0051eeca:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getRemainTime_0051eed1:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getRemainTime_0051eed8:
        MOV eax, dword ptr [ebp - 0x34]
    hudKernel_getRemainTime_0051eedb:
        TEST eax, eax
    hudKernel_getRemainTime_0051eedd:
        JE hudKernel_getRemainTime_0051eee8
    hudKernel_getRemainTime_0051eedf:
        MOV ecx, dword ptr [ebp - 0x30]
    hudKernel_getRemainTime_0051eee2:
        MOV edx, dword ptr [ecx]
    hudKernel_getRemainTime_0051eee4:
        PUSH eax
    hudKernel_getRemainTime_0051eee5:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getRemainTime_0051eee8:
        MOV eax, 1
    hudKernel_getRemainTime_0051eeed:
        MOV esi, dword ptr [ebp - 0x24]
    hudKernel_getRemainTime_0051eef0:
        MOV ebx, dword ptr [ebp - 0x20]
    hudKernel_getRemainTime_0051eef3:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getRemainTime_0051eef6:
    hudKernel_getRemainTime_0051eefd:
        MOV esp, ebp
    hudKernel_getRemainTime_0051eeff:
        POP ebp
    hudKernel_getRemainTime_0051ef00:
        RET
    hudKernel_getRemainTime_0051ef01:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getRemainTime_0051ef06:
        TEST eax, eax
    hudKernel_getRemainTime_0051ef08:
        JE hudKernel_getRemainTime_0051ee74
    hudKernel_getRemainTime_0051ef0e:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_getRemainTime_0051ef14:
        TEST eax, eax
    hudKernel_getRemainTime_0051ef16:
        JE hudKernel_getRemainTime_0051ee74
    hudKernel_getRemainTime_0051ef1c:
        PUSH dword ptr [eax + 0x6c]
    hudKernel_getRemainTime_0051ef1f:
        LEA ecx, [ebp - 0x3c]
    hudKernel_getRemainTime_0051ef22:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatTime
    hudKernel_getRemainTime_0051ef27:
        JMP hudKernel_getRemainTime_0051ee74
    hudKernel_getRemainTime_0051ef2c:
        MOV edx, offset hudText_009bc520
    hudKernel_getRemainTime_0051ef31:
        JMP hudKernel_getRemainTime_0051eebc
    }
}
__declspec(naked) int __fastcall hudKernel_getSpeedLimitTime(lua_State*,HudFrameLifetime*) { //0051f0d4
    __asm {
    hudKernel_getSpeedLimitTime_0051f0d4:
        PUSH ebp
    hudKernel_getSpeedLimitTime_0051f0d5:
        MOV ebp, esp
    hudKernel_getSpeedLimitTime_0051f0d7:
        PUSH -1
    hudKernel_getSpeedLimitTime_0051f0d9:
        PUSH 0
    hudKernel_getSpeedLimitTime_0051f0de:
        MOV eax, 0
    hudKernel_getSpeedLimitTime_0051f0e4:
        PUSH eax
    hudKernel_getSpeedLimitTime_0051f0e5:
    hudKernel_getSpeedLimitTime_0051f0ec:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getSpeedLimitTime_0051f0ef:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getSpeedLimitTime_0051f0f2:
        MOV dword ptr [ebp - 0x20], edi
    hudKernel_getSpeedLimitTime_0051f0f5:
        MOV dword ptr [ebp - 0x1c], esi
    hudKernel_getSpeedLimitTime_0051f0f8:
        MOV dword ptr [ebp - 0x18], ebx
    hudKernel_getSpeedLimitTime_0051f0fb:
        MOV dword ptr [ebp - 0x14], ecx
    hudKernel_getSpeedLimitTime_0051f0fe:
        LEA eax, [ebp - 0x34]
    hudKernel_getSpeedLimitTime_0051f101:
        MOV edx, 0
    hudKernel_getSpeedLimitTime_0051f106:
        MOV dword ptr [ebp - 0x3c], eax
    hudKernel_getSpeedLimitTime_0051f109:
        MOV eax, dword ptr [hudStringAllocatorCell]
        MOV eax, dword ptr [eax]
    hudKernel_getSpeedLimitTime_0051f10e:
        MOV dword ptr [ebp - 0x2c], edx
    hudKernel_getSpeedLimitTime_0051f111:
        MOV dword ptr [ebp - 0x30], edx
    hudKernel_getSpeedLimitTime_0051f114:
        MOV dword ptr [ebp - 0x34], edx
    hudKernel_getSpeedLimitTime_0051f117:
        MOV dword ptr [ebp - 0x28], eax
    hudKernel_getSpeedLimitTime_0051f11a:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getSpeedLimitTime_0051f121:
        MOV eax, offset hudText_009bc520
    hudKernel_getSpeedLimitTime_0051f126:
        TEST eax, eax
    hudKernel_getSpeedLimitTime_0051f128:
        JE hudKernel_getSpeedLimitTime_0051f17b
    hudKernel_getSpeedLimitTime_0051f12e:
        CMP dword ptr [ebp - 0x34], 0
    hudKernel_getSpeedLimitTime_0051f132:
        JLE hudKernel_getSpeedLimitTime_0051f140
    hudKernel_getSpeedLimitTime_0051f134:
        MOV dword ptr [ebp - 0x30], 1
    hudKernel_getSpeedLimitTime_0051f13b:
        MOV ebx, dword ptr [ebp - 0x2c]
    hudKernel_getSpeedLimitTime_0051f13e:
        JMP hudKernel_getSpeedLimitTime_0051f171
    hudKernel_getSpeedLimitTime_0051f140:
        MOV esi, dword ptr [ebp - 0x28]
    hudKernel_getSpeedLimitTime_0051f143:
        MOV eax, dword ptr [esi]
    hudKernel_getSpeedLimitTime_0051f145:
        MOV ecx, esi
    hudKernel_getSpeedLimitTime_0051f147:
        PUSH 1
    hudKernel_getSpeedLimitTime_0051f149:
        PUSH dword ptr [ebp - 0x2c]
    hudKernel_getSpeedLimitTime_0051f14c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    hudKernel_getSpeedLimitTime_0051f14f:
        MOV ebx, eax
    hudKernel_getSpeedLimitTime_0051f151:
        MOV edx, dword ptr [esi]
    hudKernel_getSpeedLimitTime_0051f153:
        MOV ecx, esi
    hudKernel_getSpeedLimitTime_0051f155:
        PUSH ebx
    hudKernel_getSpeedLimitTime_0051f156:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getSpeedLimitTime_0051f159:
        TEST ebx, ebx
    hudKernel_getSpeedLimitTime_0051f15b:
        JE hudKernel_getSpeedLimitTime_0051f17b
    hudKernel_getSpeedLimitTime_0051f161:
        MOV dword ptr [ebp - 0x30], 1
    hudKernel_getSpeedLimitTime_0051f168:
        SHR eax, 0
    hudKernel_getSpeedLimitTime_0051f16b:
        MOV dword ptr [ebp - 0x34], eax
    hudKernel_getSpeedLimitTime_0051f16e:
        MOV dword ptr [ebp - 0x2c], ebx
    hudKernel_getSpeedLimitTime_0051f171:
        MOV esi, offset hudText_009bc520
    hudKernel_getSpeedLimitTime_0051f176:
        MOVZX edx, byte ptr [esi]
    hudKernel_getSpeedLimitTime_0051f179:
        MOV byte ptr [ebx], dl
    hudKernel_getSpeedLimitTime_0051f17b:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getSpeedLimitTime_0051f182:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getSpeedLimitTime_0051f187:
        TEST eax, eax
    hudKernel_getSpeedLimitTime_0051f189:
        JE hudKernel_getSpeedLimitTime_0051f1cd
    hudKernel_getSpeedLimitTime_0051f18b:
        MOV edx, dword ptr [eax + 0x78c]
    hudKernel_getSpeedLimitTime_0051f191:
        TEST edx, edx
    hudKernel_getSpeedLimitTime_0051f193:
        JE hudKernel_getSpeedLimitTime_0051f1cd
    hudKernel_getSpeedLimitTime_0051f195:
        FLD dword ptr [edx + 0xb4]
    hudKernel_getSpeedLimitTime_0051f19b:
        FLD dword ptr [hudLiteral_008fc418]
    hudKernel_getSpeedLimitTime_0051f1a1:
        FCOM st(1)
    hudKernel_getSpeedLimitTime_0051f1a3:
        FNSTSW ax
    hudKernel_getSpeedLimitTime_0051f1a5:
        SAHF
    hudKernel_getSpeedLimitTime_0051f1a6:
        JB hudKernel_getSpeedLimitTime_0051f1ae
    hudKernel_getSpeedLimitTime_0051f1a8:
        FSTP st(1)
    hudKernel_getSpeedLimitTime_0051f1aa:
        FSTP st(0)
    hudKernel_getSpeedLimitTime_0051f1ac:
        JMP hudKernel_getSpeedLimitTime_0051f1cd
    hudKernel_getSpeedLimitTime_0051f1ae:
        FLD dword ptr [edx + 0xb0]
    hudKernel_getSpeedLimitTime_0051f1b4:
        FSUBRP st(2), st(0)
    hudKernel_getSpeedLimitTime_0051f1b6:
        FCOMP st(1)
    hudKernel_getSpeedLimitTime_0051f1b8:
        FNSTSW ax
    hudKernel_getSpeedLimitTime_0051f1ba:
        SAHF
    hudKernel_getSpeedLimitTime_0051f1bb:
        JBE hudKernel_getSpeedLimitTime_0051f1c1
    hudKernel_getSpeedLimitTime_0051f1bd:
        FSTP st(0)
    hudKernel_getSpeedLimitTime_0051f1bf:
        JMP hudKernel_getSpeedLimitTime_0051f1cd
    hudKernel_getSpeedLimitTime_0051f1c1:
        PUSH edi
    hudKernel_getSpeedLimitTime_0051f1c2:
        LEA ecx, [ebp - 0x34]
    hudKernel_getSpeedLimitTime_0051f1c5:
        FSTP dword ptr [esp]
    hudKernel_getSpeedLimitTime_0051f1c8:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatTime
    hudKernel_getSpeedLimitTime_0051f1cd:
        MOV edx, dword ptr [ebp - 0x2c]
    hudKernel_getSpeedLimitTime_0051f1d0:
        TEST edx, edx
    hudKernel_getSpeedLimitTime_0051f1d2:
        JE hudKernel_getSpeedLimitTime_0051f21f
    hudKernel_getSpeedLimitTime_0051f1d4:
        CMP dword ptr [ebp - 0x30], 0
    hudKernel_getSpeedLimitTime_0051f1d8:
        JLE hudKernel_getSpeedLimitTime_0051f21f
    hudKernel_getSpeedLimitTime_0051f1da:
        MOV ecx, dword ptr [ebp - 0x14]
    hudKernel_getSpeedLimitTime_0051f1dd:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getSpeedLimitTime_0051f1e2:
        LEA eax, [ebp - 0x34]
    hudKernel_getSpeedLimitTime_0051f1e5:
        MOV dword ptr [ebp - 0x24], eax
    hudKernel_getSpeedLimitTime_0051f1e8:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getSpeedLimitTime_0051f1ef:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getSpeedLimitTime_0051f1f6:
        MOV eax, dword ptr [ebp - 0x2c]
    hudKernel_getSpeedLimitTime_0051f1f9:
        TEST eax, eax
    hudKernel_getSpeedLimitTime_0051f1fb:
        JE hudKernel_getSpeedLimitTime_0051f206
    hudKernel_getSpeedLimitTime_0051f1fd:
        MOV ecx, dword ptr [ebp - 0x28]
    hudKernel_getSpeedLimitTime_0051f200:
        MOV edx, dword ptr [ecx]
    hudKernel_getSpeedLimitTime_0051f202:
        PUSH eax
    hudKernel_getSpeedLimitTime_0051f203:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getSpeedLimitTime_0051f206:
        MOV eax, 1
    hudKernel_getSpeedLimitTime_0051f20b:
        MOV esi, dword ptr [ebp - 0x1c]
    hudKernel_getSpeedLimitTime_0051f20e:
        MOV ebx, dword ptr [ebp - 0x18]
    hudKernel_getSpeedLimitTime_0051f211:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getSpeedLimitTime_0051f214:
    hudKernel_getSpeedLimitTime_0051f21b:
        MOV esp, ebp
    hudKernel_getSpeedLimitTime_0051f21d:
        POP ebp
    hudKernel_getSpeedLimitTime_0051f21e:
        RET
    hudKernel_getSpeedLimitTime_0051f21f:
        MOV edx, offset hudText_009bc520
    hudKernel_getSpeedLimitTime_0051f224:
        JMP hudKernel_getSpeedLimitTime_0051f1da
    }
}
__declspec(naked) int __fastcall hudKernel_getSpeedLimitTime2(lua_State*) { //0051f228
    __asm {
    hudKernel_getSpeedLimitTime2_0051f228:
        FLD dword ptr [hudLiteral_008fc41c]
    hudKernel_getSpeedLimitTime2_0051f22e:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getSpeedLimitTime2_0051f233:
        TEST eax, eax
    hudKernel_getSpeedLimitTime2_0051f235:
        JE hudKernel_getSpeedLimitTime2_0051f26d
    hudKernel_getSpeedLimitTime2_0051f237:
        MOV edx, dword ptr [eax + 0x78c]
    hudKernel_getSpeedLimitTime2_0051f23d:
        TEST edx, edx
    hudKernel_getSpeedLimitTime2_0051f23f:
        JE hudKernel_getSpeedLimitTime2_0051f26d
    hudKernel_getSpeedLimitTime2_0051f241:
        JE hudKernel_getSpeedLimitTime2_0051f26d
    hudKernel_getSpeedLimitTime2_0051f243:
        FLD dword ptr [edx + 0xb4]
    hudKernel_getSpeedLimitTime2_0051f249:
        FLD dword ptr [hudLiteral_008fc420]
    hudKernel_getSpeedLimitTime2_0051f24f:
        FCOM st(1)
    hudKernel_getSpeedLimitTime2_0051f251:
        FNSTSW ax
    hudKernel_getSpeedLimitTime2_0051f253:
        SAHF
    hudKernel_getSpeedLimitTime2_0051f254:
        JB hudKernel_getSpeedLimitTime2_0051f25c
    hudKernel_getSpeedLimitTime2_0051f256:
        FSTP st(1)
    hudKernel_getSpeedLimitTime2_0051f258:
        FSTP st(0)
    hudKernel_getSpeedLimitTime2_0051f25a:
        JMP hudKernel_getSpeedLimitTime2_0051f26d
    hudKernel_getSpeedLimitTime2_0051f25c:
        FLD dword ptr [edx + 0xb0]
    hudKernel_getSpeedLimitTime2_0051f262:
        FSUBRP st(2), st(0)
    hudKernel_getSpeedLimitTime2_0051f264:
        FCOMP st(1)
    hudKernel_getSpeedLimitTime2_0051f266:
        FNSTSW ax
    hudKernel_getSpeedLimitTime2_0051f268:
        SAHF
    hudKernel_getSpeedLimitTime2_0051f269:
        JA hudKernel_getSpeedLimitTime2_0051f27e
    hudKernel_getSpeedLimitTime2_0051f26b:
        FSTP st(1)
    hudKernel_getSpeedLimitTime2_0051f26d:
        ADD esp, -8
    hudKernel_getSpeedLimitTime2_0051f270:
        FSTP qword ptr [esp]
    hudKernel_getSpeedLimitTime2_0051f273:
        CALL hudPushNumber
    hudKernel_getSpeedLimitTime2_0051f278:
        MOV eax, 1
    hudKernel_getSpeedLimitTime2_0051f27d:
        RET
    hudKernel_getSpeedLimitTime2_0051f27e:
        FSTP st(0)
    hudKernel_getSpeedLimitTime2_0051f280:
        JMP hudKernel_getSpeedLimitTime2_0051f26d
    }
}
__declspec(naked) int __fastcall hudKernel_getSpeedLimit(lua_State*,HudFrameLifetime*) { //0051f284
    __asm {
    hudKernel_getSpeedLimit_0051f284:
        PUSH ebp
    hudKernel_getSpeedLimit_0051f285:
        MOV ebp, esp
    hudKernel_getSpeedLimit_0051f287:
        PUSH -1
    hudKernel_getSpeedLimit_0051f289:
        PUSH 0
    hudKernel_getSpeedLimit_0051f28e:
        MOV eax, 0
    hudKernel_getSpeedLimit_0051f294:
        PUSH eax
    hudKernel_getSpeedLimit_0051f295:
    hudKernel_getSpeedLimit_0051f29c:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getSpeedLimit_0051f29f:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getSpeedLimit_0051f2a2:
        MOV dword ptr [ebp - 0x28], edi
    hudKernel_getSpeedLimit_0051f2a5:
        MOV dword ptr [ebp - 0x24], esi
    hudKernel_getSpeedLimit_0051f2a8:
        MOV dword ptr [ebp - 0x20], ebx
    hudKernel_getSpeedLimit_0051f2ab:
        MOV dword ptr [ebp - 0x14], ecx
    hudKernel_getSpeedLimit_0051f2ae:
        MOV eax, 0
    hudKernel_getSpeedLimit_0051f2b3:
        LEA edx, [ebp - 0x54]
    hudKernel_getSpeedLimit_0051f2b6:
        MOV dword ptr [ebp - 0x18], eax
    hudKernel_getSpeedLimit_0051f2b9:
        MOV eax, 0
    hudKernel_getSpeedLimit_0051f2be:
        MOV dword ptr [ebp - 0x5c], edx
    hudKernel_getSpeedLimit_0051f2c1:
        MOV edx, dword ptr [hudStringAllocatorCell]
        MOV edx, dword ptr [edx]
    hudKernel_getSpeedLimit_0051f2c7:
        MOV dword ptr [ebp - 0x4c], eax
    hudKernel_getSpeedLimit_0051f2ca:
        MOV dword ptr [ebp - 0x50], eax
    hudKernel_getSpeedLimit_0051f2cd:
        MOV dword ptr [ebp - 0x54], eax
    hudKernel_getSpeedLimit_0051f2d0:
        MOV dword ptr [ebp - 0x48], edx
    hudKernel_getSpeedLimit_0051f2d3:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getSpeedLimit_0051f2da:
        MOV eax, offset hudText_009bc520
    hudKernel_getSpeedLimit_0051f2df:
        TEST eax, eax
    hudKernel_getSpeedLimit_0051f2e1:
        JE hudKernel_getSpeedLimit_0051f334
    hudKernel_getSpeedLimit_0051f2e7:
        CMP dword ptr [ebp - 0x54], 0
    hudKernel_getSpeedLimit_0051f2eb:
        JLE hudKernel_getSpeedLimit_0051f2f9
    hudKernel_getSpeedLimit_0051f2ed:
        MOV dword ptr [ebp - 0x50], 1
    hudKernel_getSpeedLimit_0051f2f4:
        MOV ebx, dword ptr [ebp - 0x4c]
    hudKernel_getSpeedLimit_0051f2f7:
        JMP hudKernel_getSpeedLimit_0051f32a
    hudKernel_getSpeedLimit_0051f2f9:
        MOV esi, dword ptr [ebp - 0x48]
    hudKernel_getSpeedLimit_0051f2fc:
        MOV eax, dword ptr [esi]
    hudKernel_getSpeedLimit_0051f2fe:
        MOV ecx, esi
    hudKernel_getSpeedLimit_0051f300:
        PUSH 1
    hudKernel_getSpeedLimit_0051f302:
        PUSH dword ptr [ebp - 0x4c]
    hudKernel_getSpeedLimit_0051f305:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x20]
    hudKernel_getSpeedLimit_0051f308:
        MOV ebx, eax
    hudKernel_getSpeedLimit_0051f30a:
        MOV edx, dword ptr [esi]
    hudKernel_getSpeedLimit_0051f30c:
        MOV ecx, esi
    hudKernel_getSpeedLimit_0051f30e:
        PUSH ebx
    hudKernel_getSpeedLimit_0051f30f:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getSpeedLimit_0051f312:
        TEST ebx, ebx
    hudKernel_getSpeedLimit_0051f314:
        JE hudKernel_getSpeedLimit_0051f334
    hudKernel_getSpeedLimit_0051f31a:
        MOV dword ptr [ebp - 0x50], 1
    hudKernel_getSpeedLimit_0051f321:
        SHR eax, 0
    hudKernel_getSpeedLimit_0051f324:
        MOV dword ptr [ebp - 0x54], eax
    hudKernel_getSpeedLimit_0051f327:
        MOV dword ptr [ebp - 0x4c], ebx
    hudKernel_getSpeedLimit_0051f32a:
        MOV esi, offset hudText_009bc520
    hudKernel_getSpeedLimit_0051f32f:
        MOVZX edx, byte ptr [esi]
    hudKernel_getSpeedLimit_0051f332:
        MOV byte ptr [ebx], dl
    hudKernel_getSpeedLimit_0051f334:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getSpeedLimit_0051f33b:
        MOV ebx, dword ptr [hudSelectedCell]
        MOV ebx, dword ptr [ebx]
    hudKernel_getSpeedLimit_0051f341:
        TEST ebx, ebx
    hudKernel_getSpeedLimit_0051f343:
        JE hudKernel_getSpeedLimit_0051f3d6
    hudKernel_getSpeedLimit_0051f349:
        MOV eax, dword ptr [ebx + 0x78c]
    hudKernel_getSpeedLimit_0051f34f:
        TEST eax, eax
    hudKernel_getSpeedLimit_0051f351:
        JE hudKernel_getSpeedLimit_0051f3d6
    hudKernel_getSpeedLimit_0051f357:
        FLD dword ptr [eax + 0xac]
    hudKernel_getSpeedLimit_0051f35d:
        FCOM dword ptr [hudLiteral_008fc424]
    hudKernel_getSpeedLimit_0051f363:
        FNSTSW ax
    hudKernel_getSpeedLimit_0051f365:
        SAHF
    hudKernel_getSpeedLimit_0051f366:
        JA hudKernel_getSpeedLimit_0051f36c
    hudKernel_getSpeedLimit_0051f368:
        FSTP st(0)
    hudKernel_getSpeedLimit_0051f36a:
        JMP hudKernel_getSpeedLimit_0051f3d6
    hudKernel_getSpeedLimit_0051f36c:
        MOV edx, dword ptr [ebp - 0x4c]
    hudKernel_getSpeedLimit_0051f36f:
        TEST edx, edx
    hudKernel_getSpeedLimit_0051f371:
        JE hudKernel_getSpeedLimit_0051f433
    hudKernel_getSpeedLimit_0051f377:
        CMP dword ptr [ebp - 0x50], 0
    hudKernel_getSpeedLimit_0051f37b:
        JLE hudKernel_getSpeedLimit_0051f433
    hudKernel_getSpeedLimit_0051f381:
        FNSTCW word ptr [ebp - 0x40]
    hudKernel_getSpeedLimit_0051f384:
        MOVZX eax, word ptr [ebp - 0x40]
    hudKernel_getSpeedLimit_0051f388:
        OR eax, 0xc00
    hudKernel_getSpeedLimit_0051f38d:
        MOV dword ptr [ebp - 0x38], eax
    hudKernel_getSpeedLimit_0051f390:
        FLDCW word ptr [ebp - 0x38]
    hudKernel_getSpeedLimit_0051f393:
        FISTP dword ptr [ebp - 0x30]
    hudKernel_getSpeedLimit_0051f396:
        FLDCW word ptr [ebp - 0x40]
    hudKernel_getSpeedLimit_0051f399:
        MOV eax, dword ptr [ebp - 0x30]
    hudKernel_getSpeedLimit_0051f39c:
        PUSH eax
    hudKernel_getSpeedLimit_0051f39d:
        PUSH offset hudText_009bfa68
    hudKernel_getSpeedLimit_0051f3a2:
        PUSH edx
    hudKernel_getSpeedLimit_0051f3a3:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL sprintf
    hudKernel_getSpeedLimit_0051f3a8:
        ADD esp, 0xc
    hudKernel_getSpeedLimit_0051f3ab:
        MOV eax, dword ptr [ebx + 0x78c]
    hudKernel_getSpeedLimit_0051f3b1:
        MOV edx, dword ptr [ebx]
    hudKernel_getSpeedLimit_0051f3b3:
        MOV ecx, ebx
    hudKernel_getSpeedLimit_0051f3b5:
        FLD dword ptr [eax + 0xac]
    hudKernel_getSpeedLimit_0051f3bb:
        FSTP dword ptr [ebp - 0x1c]
    hudKernel_getSpeedLimit_0051f3be:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x88]
    hudKernel_getSpeedLimit_0051f3c4:
        FLD dword ptr [ebp - 0x1c]
    hudKernel_getSpeedLimit_0051f3c7:
        FCOMPP
    hudKernel_getSpeedLimit_0051f3c9:
        FNSTSW ax
    hudKernel_getSpeedLimit_0051f3cb:
        SAHF
    hudKernel_getSpeedLimit_0051f3cc:
        JBE hudKernel_getSpeedLimit_0051f3d6
    hudKernel_getSpeedLimit_0051f3ce:
        MOV eax, 1
    hudKernel_getSpeedLimit_0051f3d3:
        MOV dword ptr [ebp - 0x18], eax
    hudKernel_getSpeedLimit_0051f3d6:
        MOV edx, dword ptr [ebp - 0x4c]
    hudKernel_getSpeedLimit_0051f3d9:
        TEST edx, edx
    hudKernel_getSpeedLimit_0051f3db:
        JE hudKernel_getSpeedLimit_0051f43d
    hudKernel_getSpeedLimit_0051f3dd:
        CMP dword ptr [ebp - 0x50], 0
    hudKernel_getSpeedLimit_0051f3e1:
        JLE hudKernel_getSpeedLimit_0051f43d
    hudKernel_getSpeedLimit_0051f3e3:
        MOV ecx, dword ptr [ebp - 0x14]
    hudKernel_getSpeedLimit_0051f3e6:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getSpeedLimit_0051f3eb:
        MOV ecx, dword ptr [ebp - 0x14]
    hudKernel_getSpeedLimit_0051f3ee:
        MOV edx, dword ptr [ebp - 0x18]
    hudKernel_getSpeedLimit_0051f3f1:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushBoolean
    hudKernel_getSpeedLimit_0051f3f6:
        LEA eax, [ebp - 0x54]
    hudKernel_getSpeedLimit_0051f3f9:
        MOV dword ptr [ebp - 0x44], eax
    hudKernel_getSpeedLimit_0051f3fc:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getSpeedLimit_0051f403:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getSpeedLimit_0051f40a:
        MOV eax, dword ptr [ebp - 0x4c]
    hudKernel_getSpeedLimit_0051f40d:
        TEST eax, eax
    hudKernel_getSpeedLimit_0051f40f:
        JE hudKernel_getSpeedLimit_0051f41a
    hudKernel_getSpeedLimit_0051f411:
        MOV ecx, dword ptr [ebp - 0x48]
    hudKernel_getSpeedLimit_0051f414:
        MOV edx, dword ptr [ecx]
    hudKernel_getSpeedLimit_0051f416:
        PUSH eax
    hudKernel_getSpeedLimit_0051f417:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getSpeedLimit_0051f41a:
        MOV eax, 2
    hudKernel_getSpeedLimit_0051f41f:
        MOV esi, dword ptr [ebp - 0x24]
    hudKernel_getSpeedLimit_0051f422:
        MOV ebx, dword ptr [ebp - 0x20]
    hudKernel_getSpeedLimit_0051f425:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getSpeedLimit_0051f428:
    hudKernel_getSpeedLimit_0051f42f:
        MOV esp, ebp
    hudKernel_getSpeedLimit_0051f431:
        POP ebp
    hudKernel_getSpeedLimit_0051f432:
        RET
    hudKernel_getSpeedLimit_0051f433:
        MOV edx, offset hudText_009bc520
    hudKernel_getSpeedLimit_0051f438:
        JMP hudKernel_getSpeedLimit_0051f381
    hudKernel_getSpeedLimit_0051f43d:
        MOV edx, offset hudText_009bc520
    hudKernel_getSpeedLimit_0051f442:
        JMP hudKernel_getSpeedLimit_0051f3e3
    }
}
__declspec(naked) int __fastcall hudKernel_getSpeedLimitTries2(lua_State*) { //0051f444
    __asm {
    hudKernel_getSpeedLimitTries2_0051f444:
        PUSH edi
    hudKernel_getSpeedLimitTries2_0051f445:
        SUB esp, 0x10
    hudKernel_getSpeedLimitTries2_0051f448:
        MOV edi, ecx
    hudKernel_getSpeedLimitTries2_0051f44a:
        MOV ecx, dword ptr [hudSelectedCell]
        MOV ecx, dword ptr [ecx]
    hudKernel_getSpeedLimitTries2_0051f450:
        FLD dword ptr [hudLiteral_008fc428]
    hudKernel_getSpeedLimitTries2_0051f456:
        TEST ecx, ecx
    hudKernel_getSpeedLimitTries2_0051f458:
        FSTP dword ptr [esp + 0xc]
    hudKernel_getSpeedLimitTries2_0051f45c:
        JE hudKernel_getSpeedLimitTries2_0051f4af
    hudKernel_getSpeedLimitTries2_0051f45e:
        MOV eax, dword ptr [ecx + 0x78c]
    hudKernel_getSpeedLimitTries2_0051f464:
        TEST eax, eax
    hudKernel_getSpeedLimitTries2_0051f466:
        JE hudKernel_getSpeedLimitTries2_0051f4af
    hudKernel_getSpeedLimitTries2_0051f468:
        FLD dword ptr [eax + 0xac]
    hudKernel_getSpeedLimitTries2_0051f46e:
        MOV eax, dword ptr [ecx]
    hudKernel_getSpeedLimitTries2_0051f470:
        FSTP dword ptr [esp + 8]
    hudKernel_getSpeedLimitTries2_0051f474:
        CALL dword ptr [eax + 0x88]
    hudKernel_getSpeedLimitTries2_0051f47a:
        FLD dword ptr [esp + 8]
    hudKernel_getSpeedLimitTries2_0051f47e:
        FCOMPP
    hudKernel_getSpeedLimitTries2_0051f480:
        FNSTSW ax
    hudKernel_getSpeedLimitTries2_0051f482:
        SAHF
    hudKernel_getSpeedLimitTries2_0051f483:
        JBE hudKernel_getSpeedLimitTries2_0051f4af
    hudKernel_getSpeedLimitTries2_0051f485:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getSpeedLimitTries2_0051f48a:
        MOV edx, dword ptr [eax + 0x78c]
    hudKernel_getSpeedLimitTries2_0051f490:
        MOV edx, dword ptr [edx + 0xbc]
    hudKernel_getSpeedLimitTries2_0051f496:
        MOV eax, dword ptr [hudPreviousTriesCell]
        MOV eax, dword ptr [eax]
    hudKernel_getSpeedLimitTries2_0051f49b:
        CMP eax, edx
    hudKernel_getSpeedLimitTries2_0051f49d:
        JNE hudKernel_getSpeedLimitTries2_0051f4a9
    hudKernel_getSpeedLimitTries2_0051f49f:
        MOV dword ptr [esp], eax
    hudKernel_getSpeedLimitTries2_0051f4a2:
        FILD dword ptr [esp]
    hudKernel_getSpeedLimitTries2_0051f4a5:
        FSTP dword ptr [esp + 0xc]
    hudKernel_getSpeedLimitTries2_0051f4a9:
        PUSH eax
        MOV eax, dword ptr [hudPreviousTriesCell]
        MOV dword ptr [eax], edx
        POP eax
    hudKernel_getSpeedLimitTries2_0051f4af:
        ADD esp, -8
    hudKernel_getSpeedLimitTries2_0051f4b2:
        MOV ecx, edi
    hudKernel_getSpeedLimitTries2_0051f4b4:
        FLD dword ptr [esp + 0x14]
    hudKernel_getSpeedLimitTries2_0051f4b8:
        FSTP qword ptr [esp]
    hudKernel_getSpeedLimitTries2_0051f4bb:
        CALL hudPushNumber
    hudKernel_getSpeedLimitTries2_0051f4c0:
        MOV eax, 1
    hudKernel_getSpeedLimitTries2_0051f4c5:
        ADD esp, 0x10
    hudKernel_getSpeedLimitTries2_0051f4c8:
        POP edi
    hudKernel_getSpeedLimitTries2_0051f4c9:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getRoadPos(lua_State*) { //0051faa4
    __asm {
    hudKernel_getRoadPos_0051faa4:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getRoadPos_0051faa9:
        TEST eax, eax
    hudKernel_getRoadPos_0051faab:
        JE hudKernel_getRoadPos_0051facb
    hudKernel_getRoadPos_0051faad:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_getRoadPos_0051fab3:
        TEST eax, eax
    hudKernel_getRoadPos_0051fab5:
        JE hudKernel_getRoadPos_0051facb
    hudKernel_getRoadPos_0051fab7:
        ADD esp, -8
    hudKernel_getRoadPos_0051faba:
        FLD dword ptr [eax + 0x2c]
    hudKernel_getRoadPos_0051fabd:
        FSTP qword ptr [esp]
    hudKernel_getRoadPos_0051fac0:
        CALL hudPushNumber
    hudKernel_getRoadPos_0051fac5:
        MOV eax, 1
    hudKernel_getRoadPos_0051faca:
        RET
    hudKernel_getRoadPos_0051facb:
        ADD esp, -8
    hudKernel_getRoadPos_0051face:
        FLD qword ptr [hudLiteral_008fc3c0]
    hudKernel_getRoadPos_0051fad4:
        FSTP qword ptr [esp]
    hudKernel_getRoadPos_0051fad7:
        CALL hudPushNumber
    hudKernel_getRoadPos_0051fadc:
        JMP hudKernel_getRoadPos_0051fac5
    }
}
__declspec(naked) int __fastcall hudKernel_getRoadLen(lua_State*) { //0051fae0
    __asm {
    hudKernel_getRoadLen_0051fae0:
        PUSH esi
    hudKernel_getRoadLen_0051fae1:
        PUSH esi
    hudKernel_getRoadLen_0051fae2:
        MOV esi, ecx
    hudKernel_getRoadLen_0051fae4:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getRoadLen_0051fae9:
        TEST eax, eax
    hudKernel_getRoadLen_0051faeb:
        JE hudKernel_getRoadLen_0051fb61
    hudKernel_getRoadLen_0051faed:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_getRoadLen_0051faf3:
        TEST eax, eax
    hudKernel_getRoadLen_0051faf5:
        JE hudKernel_getRoadLen_0051fb61
    hudKernel_getRoadLen_0051faf7:
        MOV eax, dword ptr [eax + 0x24]
    hudKernel_getRoadLen_0051fafa:
        FLD dword ptr [eax + 0x20]
    hudKernel_getRoadLen_0051fafd:
        FSTP dword ptr [esp]
    hudKernel_getRoadLen_0051fb00:
        CALL hudRaceRegistry
    hudKernel_getRoadLen_0051fb05:
        MOV ecx, eax
    hudKernel_getRoadLen_0051fb07:
        CALL hudCurrentRace
    hudKernel_getRoadLen_0051fb0c:
        TEST eax, eax
    hudKernel_getRoadLen_0051fb0e:
        JE hudKernel_getRoadLen_0051fb27
    hudKernel_getRoadLen_0051fb10:
        CALL hudRaceRegistry
    hudKernel_getRoadLen_0051fb15:
        MOV ecx, eax
    hudKernel_getRoadLen_0051fb17:
        CALL hudCurrentRace
    hudKernel_getRoadLen_0051fb1c:
        MOV eax, dword ptr [eax + 0xa4]
    hudKernel_getRoadLen_0051fb22:
        CMP eax, 8
    hudKernel_getRoadLen_0051fb25:
        JE hudKernel_getRoadLen_0051fb40
    hudKernel_getRoadLen_0051fb27:
        ADD esp, -8
    hudKernel_getRoadLen_0051fb2a:
        MOV ecx, esi
    hudKernel_getRoadLen_0051fb2c:
        FLD dword ptr [esp + 8]
    hudKernel_getRoadLen_0051fb30:
        FSTP qword ptr [esp]
    hudKernel_getRoadLen_0051fb33:
        CALL hudPushNumber
    hudKernel_getRoadLen_0051fb38:
        MOV eax, 1
    hudKernel_getRoadLen_0051fb3d:
        POP ecx
    hudKernel_getRoadLen_0051fb3e:
        POP esi
    hudKernel_getRoadLen_0051fb3f:
        RET
    hudKernel_getRoadLen_0051fb40:
        FLD dword ptr [hudLiteral_008fc430]
    hudKernel_getRoadLen_0051fb46:
        FADD dword ptr [esp]
    hudKernel_getRoadLen_0051fb49:
        FABS
    hudKernel_getRoadLen_0051fb4b:
        FCOMP dword ptr [hudLiteral_008fc434]
    hudKernel_getRoadLen_0051fb51:
        FNSTSW ax
    hudKernel_getRoadLen_0051fb53:
        SAHF
    hudKernel_getRoadLen_0051fb54:
        JAE hudKernel_getRoadLen_0051fb27
    hudKernel_getRoadLen_0051fb56:
        FLD dword ptr [hudLiteral_008fc438]
    hudKernel_getRoadLen_0051fb5c:
        FSTP dword ptr [esp]
    hudKernel_getRoadLen_0051fb5f:
        JMP hudKernel_getRoadLen_0051fb27
    hudKernel_getRoadLen_0051fb61:
        ADD esp, -8
    hudKernel_getRoadLen_0051fb64:
        MOV ecx, esi
    hudKernel_getRoadLen_0051fb66:
        FLD qword ptr [hudLiteral_008fc3c8]
    hudKernel_getRoadLen_0051fb6c:
        FSTP qword ptr [esp]
    hudKernel_getRoadLen_0051fb6f:
        CALL hudPushNumber
    hudKernel_getRoadLen_0051fb74:
        JMP hudKernel_getRoadLen_0051fb38
    }
}
__declspec(naked) int __fastcall hudKernel_killDriver(lua_State*) { //0051fb78
    __asm {
    hudKernel_killDriver_0051fb78:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_killDriver_0051fb7e:
        TEST edx, edx
    hudKernel_killDriver_0051fb80:
        JE hudKernel_killDriver_0051fbb4
    hudKernel_killDriver_0051fb82:
        MOV ecx, dword ptr [edx + 0x78c]
    hudKernel_killDriver_0051fb88:
        TEST ecx, ecx
    hudKernel_killDriver_0051fb8a:
        JE hudKernel_killDriver_0051fbb4
    hudKernel_killDriver_0051fb8c:
        MOV eax, 1
    hudKernel_killDriver_0051fb91:
        MOV byte ptr [ecx + 0x11], al
    hudKernel_killDriver_0051fb94:
        MOV ecx, dword ptr [edx + 0x78c]
    hudKernel_killDriver_0051fb9a:
        MOV byte ptr [ecx + 0x10], al
    hudKernel_killDriver_0051fb9d:
        MOV edx, dword ptr [edx + 0x78c]
    hudKernel_killDriver_0051fba3:
        MOV eax, dword ptr [edx + 0x80]
    hudKernel_killDriver_0051fba9:
        TEST eax, eax
    hudKernel_killDriver_0051fbab:
        JE hudKernel_killDriver_0051fbb4
    hudKernel_killDriver_0051fbad:
        MOV dword ptr [eax + 0x2c], 6
    hudKernel_killDriver_0051fbb4:
        XOR eax, eax
    hudKernel_killDriver_0051fbb6:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_isCurPlayer(lua_State*) { //0051e66c
    __asm {
    hudKernel_isCurPlayer_0051e66c:
        PUSH esi
    hudKernel_isCurPlayer_0051e66d:
        PUSH ebp
    hudKernel_isCurPlayer_0051e66e:
        PUSH ebx
    hudKernel_isCurPlayer_0051e66f:
        SUB esp, 0xc
    hudKernel_isCurPlayer_0051e672:
        MOV esi, ecx
    hudKernel_isCurPlayer_0051e674:
        MOV ecx, esi
    hudKernel_isCurPlayer_0051e676:
        MOV edx, 1
    hudKernel_isCurPlayer_0051e67b:
        CALL hudLuaNumber
    hudKernel_isCurPlayer_0051e680:
        FSTP dword ptr [esp + 8]
    hudKernel_isCurPlayer_0051e684:
        FLD dword ptr [esp + 8]
    hudKernel_isCurPlayer_0051e688:
        FISTP dword ptr [esp]
    hudKernel_isCurPlayer_0051e68b:
        MOV ebp, dword ptr [esp]
    hudKernel_isCurPlayer_0051e68e:
        MOV ebx, dword ptr [hudSortedPlayers]
        MOV ebx, dword ptr [ebx + 0x8]
    hudKernel_isCurPlayer_0051e694:
        CALL hudLocalPlayer
    hudKernel_isCurPlayer_0051e699:
        CMP eax, dword ptr [ebx + ebp*4 - 4]
    hudKernel_isCurPlayer_0051e69d:
        MOV edx, 0
    hudKernel_isCurPlayer_0051e6a2:
        MOV ecx, esi
    hudKernel_isCurPlayer_0051e6a4:
        SETE dl
    hudKernel_isCurPlayer_0051e6a7:
        CALL hudPushBoolean
    hudKernel_isCurPlayer_0051e6ac:
        MOV eax, 1
    hudKernel_isCurPlayer_0051e6b1:
        ADD esp, 0xc
    hudKernel_isCurPlayer_0051e6b4:
        POP ebx
    hudKernel_isCurPlayer_0051e6b5:
        POP ebp
    hudKernel_isCurPlayer_0051e6b6:
        POP esi
    hudKernel_isCurPlayer_0051e6b7:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_sortPlayersByPlace(lua_State*) { //0051f4cc
    __asm {
    hudKernel_sortPlayersByPlace_0051f4cc:
        MOV ecx, 0xc
    hudKernel_sortPlayersByPlace_0051f4d1:
        MOV edx, dword ptr [hudSortedPlayers]
    hudKernel_sortPlayersByPlace_0051f4d6:
        CALL hudSortPlayers
    hudKernel_sortPlayersByPlace_0051f4db:
        XOR eax, eax
    hudKernel_sortPlayersByPlace_0051f4dd:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getPlace(lua_State*) { //0051f4e0
    __asm {
    hudKernel_getPlace_0051f4e0:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getPlace_0051f4e5:
        TEST eax, eax
    hudKernel_getPlace_0051f4e7:
        JE hudKernel_getPlace_0051f50d
    hudKernel_getPlace_0051f4e9:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_getPlace_0051f4ef:
        TEST eax, eax
    hudKernel_getPlace_0051f4f1:
        JE hudKernel_getPlace_0051f50d
    hudKernel_getPlace_0051f4f3:
        MOV eax, dword ptr [eax + 0x80]
    hudKernel_getPlace_0051f4f9:
        TEST eax, eax
    hudKernel_getPlace_0051f4fb:
        JE hudKernel_getPlace_0051f50d
    hudKernel_getPlace_0051f4fd:
        ADD esp, -8
    hudKernel_getPlace_0051f500:
        FILD dword ptr [eax + 8]
    hudKernel_getPlace_0051f503:
        FSTP qword ptr [esp]
    hudKernel_getPlace_0051f506:
        CALL hudPushNumber
    hudKernel_getPlace_0051f50b:
        JMP hudKernel_getPlace_0051f51e
    hudKernel_getPlace_0051f50d:
        ADD esp, -8
    hudKernel_getPlace_0051f510:
        FLD qword ptr [hudLiteral_008fc3a0]
    hudKernel_getPlace_0051f516:
        FSTP qword ptr [esp]
    hudKernel_getPlace_0051f519:
        CALL hudPushNumber
    hudKernel_getPlace_0051f51e:
        MOV eax, 1
    hudKernel_getPlace_0051f523:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getRating(lua_State*) { //0051f524
    __asm {
    hudKernel_getRating_0051f524:
        PUSH esi
    hudKernel_getRating_0051f525:
        PUSH ebp
    hudKernel_getRating_0051f526:
        SUB esp, 0x18
    hudKernel_getRating_0051f529:
        MOV esi, ecx
    hudKernel_getRating_0051f52b:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getRating_0051f530:
        TEST eax, eax
    hudKernel_getRating_0051f532:
        JE hudKernel_getRating_0051f590
    hudKernel_getRating_0051f534:
        MOV eax, dword ptr [eax + 0x78c]
    hudKernel_getRating_0051f53a:
        TEST eax, eax
    hudKernel_getRating_0051f53c:
        JE hudKernel_getRating_0051f590
    hudKernel_getRating_0051f53e:
        MOV eax, dword ptr [eax + 0x80]
    hudKernel_getRating_0051f544:
        TEST eax, eax
    hudKernel_getRating_0051f546:
        JE hudKernel_getRating_0051f590
    hudKernel_getRating_0051f548:
        MOV ebp, dword ptr [eax + 0x90]
    hudKernel_getRating_0051f54e:
        MOV ecx, esi
    hudKernel_getRating_0051f550:
        MOV edx, 1
    hudKernel_getRating_0051f555:
        CALL hudLuaNumber
    hudKernel_getRating_0051f55a:
        MOV ecx, ebp
    hudKernel_getRating_0051f55c:
        FNSTCW word ptr [esp]
    hudKernel_getRating_0051f55f:
        MOVZX eax, word ptr [esp]
    hudKernel_getRating_0051f563:
        OR eax, 0xc00
    hudKernel_getRating_0051f568:
        MOV dword ptr [esp + 8], eax
    hudKernel_getRating_0051f56c:
        FLDCW word ptr [esp + 8]
    hudKernel_getRating_0051f570:
        FISTP dword ptr [esp + 0x10]
    hudKernel_getRating_0051f574:
        FLDCW word ptr [esp]
    hudKernel_getRating_0051f577:
        MOV eax, dword ptr [esp + 0x10]
    hudKernel_getRating_0051f57b:
        PUSH eax
    hudKernel_getRating_0051f57c:
        CALL hudPendingScore
    hudKernel_getRating_0051f581:
        ADD esp, -8
    hudKernel_getRating_0051f584:
        MOV ecx, esi
    hudKernel_getRating_0051f586:
        FSTP qword ptr [esp]
    hudKernel_getRating_0051f589:
        CALL hudPushNumber
    hudKernel_getRating_0051f58e:
        JMP hudKernel_getRating_0051f5a3
    hudKernel_getRating_0051f590:
        ADD esp, -8
    hudKernel_getRating_0051f593:
        MOV ecx, esi
    hudKernel_getRating_0051f595:
        FLD qword ptr [hudLiteral_008fc3a8]
    hudKernel_getRating_0051f59b:
        FSTP qword ptr [esp]
    hudKernel_getRating_0051f59e:
        CALL hudPushNumber
    hudKernel_getRating_0051f5a3:
        MOV eax, 1
    hudKernel_getRating_0051f5a8:
        ADD esp, 0x18
    hudKernel_getRating_0051f5ab:
        POP ebp
    hudKernel_getRating_0051f5ac:
        POP esi
    hudKernel_getRating_0051f5ad:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_isActiveRating(lua_State*) { //0051f5b0
    __asm {
    hudKernel_isActiveRating_0051f5b0:
        PUSH ebx
    hudKernel_isActiveRating_0051f5b1:
        MOV ebx, ecx
    hudKernel_isActiveRating_0051f5b3:
        XOR edx, edx
    hudKernel_isActiveRating_0051f5b5:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_isActiveRating_0051f5ba:
        TEST eax, eax
    hudKernel_isActiveRating_0051f5bc:
        JE hudKernel_isActiveRating_0051f5f8
    hudKernel_isActiveRating_0051f5be:
        MOV ecx, dword ptr [eax + 0x78c]
    hudKernel_isActiveRating_0051f5c4:
        TEST ecx, ecx
    hudKernel_isActiveRating_0051f5c6:
        JE hudKernel_isActiveRating_0051f5f8
    hudKernel_isActiveRating_0051f5c8:
        CALL hudWentBack
    hudKernel_isActiveRating_0051f5cd:
        MOVZX eax, al
    hudKernel_isActiveRating_0051f5d0:
        TEST eax, eax
    hudKernel_isActiveRating_0051f5d2:
        JE hudKernel_isActiveRating_0051f5d8
    hudKernel_isActiveRating_0051f5d4:
        XOR edx, edx
    hudKernel_isActiveRating_0051f5d6:
        JMP hudKernel_isActiveRating_0051f5f8
    hudKernel_isActiveRating_0051f5d8:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_isActiveRating_0051f5dd:
        MOV ecx, dword ptr [eax + 0x78c]
    hudKernel_isActiveRating_0051f5e3:
        CALL hudCanScore
    hudKernel_isActiveRating_0051f5e8:
        MOVZX eax, al
    hudKernel_isActiveRating_0051f5eb:
        TEST eax, eax
    hudKernel_isActiveRating_0051f5ed:
        JE hudKernel_isActiveRating_0051f5f6
    hudKernel_isActiveRating_0051f5ef:
        MOV edx, 1
    hudKernel_isActiveRating_0051f5f4:
        JMP hudKernel_isActiveRating_0051f5f8
    hudKernel_isActiveRating_0051f5f6:
        XOR edx, edx
    hudKernel_isActiveRating_0051f5f8:
        MOV ecx, ebx
    hudKernel_isActiveRating_0051f5fa:
        CALL hudPushBoolean
    hudKernel_isActiveRating_0051f5ff:
        MOV eax, 1
    hudKernel_isActiveRating_0051f604:
        POP ebx
    hudKernel_isActiveRating_0051f605:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getTotalTime(lua_State*,HudFrameLifetime*) { //0051f608
    __asm {
    hudKernel_getTotalTime_0051f608:
        PUSH ebp
    hudKernel_getTotalTime_0051f609:
        MOV ebp, esp
    hudKernel_getTotalTime_0051f60b:
        PUSH -1
    hudKernel_getTotalTime_0051f60d:
        PUSH 0
    hudKernel_getTotalTime_0051f612:
        MOV eax, 0
    hudKernel_getTotalTime_0051f618:
        PUSH eax
    hudKernel_getTotalTime_0051f619:
    hudKernel_getTotalTime_0051f620:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudKernel_getTotalTime_0051f623:
        MOV dword ptr [ebp - 0x10], esp
    hudKernel_getTotalTime_0051f626:
        MOV dword ptr [ebp - 0x20], edi
    hudKernel_getTotalTime_0051f629:
        MOV dword ptr [ebp - 0x1c], esi
    hudKernel_getTotalTime_0051f62c:
        MOV dword ptr [ebp - 0x18], ebx
    hudKernel_getTotalTime_0051f62f:
        MOV dword ptr [ebp - 0x14], ecx
    hudKernel_getTotalTime_0051f632:
        LEA eax, [ebp - 0x3c]
    hudKernel_getTotalTime_0051f635:
        MOV edx, 0
    hudKernel_getTotalTime_0051f63a:
        MOV dword ptr [ebp - 0x2c], eax
    hudKernel_getTotalTime_0051f63d:
        MOV eax, dword ptr [hudStringAllocatorCell]
        MOV eax, dword ptr [eax]
    hudKernel_getTotalTime_0051f642:
        MOV dword ptr [ebp - 0x28], eax
    hudKernel_getTotalTime_0051f645:
        MOV dword ptr [ebp - 0x34], edx
    hudKernel_getTotalTime_0051f648:
        MOV dword ptr [ebp - 0x38], edx
    hudKernel_getTotalTime_0051f64b:
        MOV dword ptr [ebp - 0x3c], edx
    hudKernel_getTotalTime_0051f64e:
        MOV dword ptr [ebp - 0x30], eax
    hudKernel_getTotalTime_0051f651:
        MOV dword ptr [ebp - 4], 0
    hudKernel_getTotalTime_0051f658:
        CMP dword ptr [ebp - 0x28], 0
    hudKernel_getTotalTime_0051f65c:
        JE hudKernel_getTotalTime_0051f6d2
    hudKernel_getTotalTime_0051f65e:
        MOV dword ptr [ebp - 4], 1
    hudKernel_getTotalTime_0051f665:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRaceClock
    hudKernel_getTotalTime_0051f66a:
        PUSH edi
    hudKernel_getTotalTime_0051f66b:
        LEA ecx, [ebp - 0x3c]
    hudKernel_getTotalTime_0051f66e:
        FSTP dword ptr [esp]
    hudKernel_getTotalTime_0051f671:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudFormatTime
    hudKernel_getTotalTime_0051f676:
        MOV edx, dword ptr [ebp - 0x34]
    hudKernel_getTotalTime_0051f679:
        TEST edx, edx
    hudKernel_getTotalTime_0051f67b:
        JE hudKernel_getTotalTime_0051f6cb
    hudKernel_getTotalTime_0051f67d:
        CMP dword ptr [ebp - 0x38], 0
    hudKernel_getTotalTime_0051f681:
        JLE hudKernel_getTotalTime_0051f6cb
    hudKernel_getTotalTime_0051f683:
        MOV ecx, dword ptr [ebp - 0x14]
    hudKernel_getTotalTime_0051f686:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudPushString
    hudKernel_getTotalTime_0051f68b:
        LEA eax, [ebp - 0x3c]
    hudKernel_getTotalTime_0051f68e:
        MOV dword ptr [ebp - 0x24], eax
    hudKernel_getTotalTime_0051f691:
        MOV dword ptr [ebp - 4], 2
    hudKernel_getTotalTime_0051f698:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudKernel_getTotalTime_0051f69f:
        MOV eax, dword ptr [ebp - 0x34]
    hudKernel_getTotalTime_0051f6a2:
        TEST eax, eax
    hudKernel_getTotalTime_0051f6a4:
        JE hudKernel_getTotalTime_0051f6af
    hudKernel_getTotalTime_0051f6a6:
        MOV ecx, dword ptr [ebp - 0x30]
    hudKernel_getTotalTime_0051f6a9:
        MOV edx, dword ptr [ecx]
    hudKernel_getTotalTime_0051f6ab:
        PUSH eax
    hudKernel_getTotalTime_0051f6ac:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getTotalTime_0051f6af:
        MOV eax, 1
    hudKernel_getTotalTime_0051f6b4:
        MOV edi, dword ptr [ebp - 0x20]
    hudKernel_getTotalTime_0051f6b7:
        MOV esi, dword ptr [ebp - 0x1c]
    hudKernel_getTotalTime_0051f6ba:
        MOV ebx, dword ptr [ebp - 0x18]
    hudKernel_getTotalTime_0051f6bd:
        MOV ecx, dword ptr [ebp - 0xc]
    hudKernel_getTotalTime_0051f6c0:
    hudKernel_getTotalTime_0051f6c7:
        MOV esp, ebp
    hudKernel_getTotalTime_0051f6c9:
        POP ebp
    hudKernel_getTotalTime_0051f6ca:
        RET
    hudKernel_getTotalTime_0051f6cb:
        MOV edx, offset hudText_009bc520
    hudKernel_getTotalTime_0051f6d0:
        JMP hudKernel_getTotalTime_0051f683
    hudKernel_getTotalTime_0051f6d2:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudRequiredStringAllocator
    hudKernel_getTotalTime_0051f6d7:
        MOV edi, eax
    hudKernel_getTotalTime_0051f6d9:
        CMP edi, dword ptr [ebp - 0x30]
    hudKernel_getTotalTime_0051f6dc:
        JE hudKernel_getTotalTime_0051f65e
    hudKernel_getTotalTime_0051f6de:
        CMP dword ptr [ebp - 0x34], 0
    hudKernel_getTotalTime_0051f6e2:
        JE hudKernel_getTotalTime_0051f72f
    hudKernel_getTotalTime_0051f6e4:
        MOV edx, dword ptr [edi]
    hudKernel_getTotalTime_0051f6e6:
        MOV ecx, edi
    hudKernel_getTotalTime_0051f6e8:
        PUSH dword ptr [ebp - 0x38]
    hudKernel_getTotalTime_0051f6eb:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x10]
    hudKernel_getTotalTime_0051f6ee:
        MOV esi, eax
    hudKernel_getTotalTime_0051f6f0:
        MOV edx, dword ptr [edi]
    hudKernel_getTotalTime_0051f6f2:
        MOV ecx, edi
    hudKernel_getTotalTime_0051f6f4:
        PUSH esi
    hudKernel_getTotalTime_0051f6f5:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 8]
    hudKernel_getTotalTime_0051f6f8:
        MOV ebx, eax
    hudKernel_getTotalTime_0051f6fa:
        TEST esi, esi
    hudKernel_getTotalTime_0051f6fc:
        JE hudKernel_getTotalTime_0051f65e
    hudKernel_getTotalTime_0051f702:
        PUSH dword ptr [ebp - 0x38]
    hudKernel_getTotalTime_0051f705:
        PUSH dword ptr [ebp - 0x34]
    hudKernel_getTotalTime_0051f708:
        PUSH esi
    hudKernel_getTotalTime_0051f709:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudMemoryCopy
    hudKernel_getTotalTime_0051f70e:
        ADD esp, 0xc
    hudKernel_getTotalTime_0051f711:
        MOV eax, dword ptr [ebp - 0x34]
    hudKernel_getTotalTime_0051f714:
        TEST eax, eax
    hudKernel_getTotalTime_0051f716:
        JE hudKernel_getTotalTime_0051f721
    hudKernel_getTotalTime_0051f718:
        MOV ecx, dword ptr [ebp - 0x30]
    hudKernel_getTotalTime_0051f71b:
        MOV edx, dword ptr [ecx]
    hudKernel_getTotalTime_0051f71d:
        PUSH eax
    hudKernel_getTotalTime_0051f71e:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [edx + 0x24]
    hudKernel_getTotalTime_0051f721:
        MOV dword ptr [ebp - 0x30], edi
    hudKernel_getTotalTime_0051f724:
        MOV dword ptr [ebp - 0x34], esi
    hudKernel_getTotalTime_0051f727:
        MOV dword ptr [ebp - 0x3c], ebx
    hudKernel_getTotalTime_0051f72a:
        JMP hudKernel_getTotalTime_0051f65e
    hudKernel_getTotalTime_0051f72f:
        MOV dword ptr [ebp - 0x30], edi
    hudKernel_getTotalTime_0051f732:
        JMP hudKernel_getTotalTime_0051f65e
    }
}
__declspec(naked) int __fastcall hudKernel_getFragLimit(lua_State*) { //0051f738
    __asm {
    hudKernel_getFragLimit_0051f738:
        PUSH esi
    hudKernel_getFragLimit_0051f739:
        MOV esi, ecx
    hudKernel_getFragLimit_0051f73b:
        CALL hudRaceRegistry
    hudKernel_getFragLimit_0051f740:
        MOV ecx, eax
    hudKernel_getFragLimit_0051f742:
        CALL hudCurrentRace
    hudKernel_getFragLimit_0051f747:
        ADD esp, -8
    hudKernel_getFragLimit_0051f74a:
        MOV ecx, esi
    hudKernel_getFragLimit_0051f74c:
        FILD dword ptr [eax + 0x7c]
    hudKernel_getFragLimit_0051f74f:
        FSTP qword ptr [esp]
    hudKernel_getFragLimit_0051f752:
        CALL hudPushNumber
    hudKernel_getFragLimit_0051f757:
        MOV eax, 1
    hudKernel_getFragLimit_0051f75c:
        POP esi
    hudKernel_getFragLimit_0051f75d:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getVisualDamage(lua_State*) { //0051f760
    __asm {
    hudKernel_getVisualDamage_0051f760:
        PUSH ebx
    hudKernel_getVisualDamage_0051f761:
        MOV ebx, ecx
    hudKernel_getVisualDamage_0051f763:
        MOV eax, dword ptr [hudSelectedCell]
        MOV eax, dword ptr [eax]
    hudKernel_getVisualDamage_0051f768:
        FLD dword ptr [hudLiteral_008fc42c]
    hudKernel_getVisualDamage_0051f76e:
        TEST eax, eax
    hudKernel_getVisualDamage_0051f770:
        JE hudKernel_getVisualDamage_0051f79b
    hudKernel_getVisualDamage_0051f772:
        CMP dword ptr [eax + 0x798], 0
    hudKernel_getVisualDamage_0051f779:
        JE hudKernel_getVisualDamage_0051f79b
    hudKernel_getVisualDamage_0051f77b:
        FSTP st(0)
    hudKernel_getVisualDamage_0051f77d:
        MOV ecx, ebx
    hudKernel_getVisualDamage_0051f77f:
        MOV edx, 1
    hudKernel_getVisualDamage_0051f784:
        CALL hudLuaString
    hudKernel_getVisualDamage_0051f789:
        MOV edx, dword ptr [hudSelectedCell]
        MOV edx, dword ptr [edx]
    hudKernel_getVisualDamage_0051f78f:
        MOV ecx, dword ptr [edx + 0x798]
    hudKernel_getVisualDamage_0051f795:
        PUSH eax
    hudKernel_getVisualDamage_0051f796:
        CALL hudVisualDamage
    hudKernel_getVisualDamage_0051f79b:
        ADD esp, -8
    hudKernel_getVisualDamage_0051f79e:
        MOV ecx, ebx
    hudKernel_getVisualDamage_0051f7a0:
        FSTP qword ptr [esp]
    hudKernel_getVisualDamage_0051f7a3:
        CALL hudPushNumber
    hudKernel_getVisualDamage_0051f7a8:
        MOV eax, 1
    hudKernel_getVisualDamage_0051f7ad:
        POP ebx
    hudKernel_getVisualDamage_0051f7ae:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_isScriptReloadAllowed(lua_State*) { //005275ac
    __asm {
    hudKernel_isScriptReloadAllowed_005275ac:
        MOV edx, dword ptr [hudScriptReloadCell]
        MOVZX edx, byte ptr [edx]
    hudKernel_isScriptReloadAllowed_005275b3:
        CALL hudPushBoolean
    hudKernel_isScriptReloadAllowed_005275b8:
        MOV eax, 1
    hudKernel_isScriptReloadAllowed_005275bd:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_allowScriptReload(lua_State*) { //005275c0
    __asm {
    hudKernel_allowScriptReload_005275c0:
        MOV edx, 1
    hudKernel_allowScriptReload_005275c5:
        CALL hudLuaBoolean
    hudKernel_allowScriptReload_005275ca:
        TEST eax, eax
    hudKernel_allowScriptReload_005275cc:
        MOV edx, 0
    hudKernel_allowScriptReload_005275d1:
        MOV eax, 0
    hudKernel_allowScriptReload_005275d6:
        SETNE dl
    hudKernel_allowScriptReload_005275d9:
        PUSH eax
        MOV eax, dword ptr [hudScriptReloadCell]
        MOV byte ptr [eax], dl
        POP eax
    hudKernel_allowScriptReload_005275df:
        RET
    }
}
__declspec(naked) int __fastcall hudKernel_getRaceMode(lua_State*) { //00521ae8
    __asm {
    hudKernel_getRaceMode_00521ae8:
        PUSH ebp
    hudKernel_getRaceMode_00521ae9:
        MOV ebp, ecx
    hudKernel_getRaceMode_00521aeb:
        CALL hudRaceRegistry
    hudKernel_getRaceMode_00521af0:
        MOV ecx, eax
    hudKernel_getRaceMode_00521af2:
        CALL hudCurrentRace
    hudKernel_getRaceMode_00521af7:
        TEST eax, eax
    hudKernel_getRaceMode_00521af9:
        JE hudKernel_getRaceMode_00521b03
    hudKernel_getRaceMode_00521afb:
        MOV ecx, dword ptr [eax + 0xa4]
    hudKernel_getRaceMode_00521b01:
        JMP hudKernel_getRaceMode_00521b05
    hudKernel_getRaceMode_00521b03:
        XOR ecx, ecx
    hudKernel_getRaceMode_00521b05:
        CALL hudModeName
    hudKernel_getRaceMode_00521b0a:
        MOV ecx, ebp
    hudKernel_getRaceMode_00521b0c:
        MOV edx, eax
    hudKernel_getRaceMode_00521b0e:
        CALL hudPushString
    hudKernel_getRaceMode_00521b13:
        MOV eax, 1
    hudKernel_getRaceMode_00521b18:
        POP ebp
    hudKernel_getRaceMode_00521b19:
        RET
    }
}
__declspec(naked) bool __fastcall hudWrongWay(NativeGameCarPlayer*) { //00468304
    __asm {
    hudWrongWay_00468304:
        PUSH esi
    hudWrongWay_00468305:
        FLD dword ptr [ecx + 0x8c]
    hudWrongWay_0046830b:
        FCOMP dword ptr [hudLiteral_008fa878]
    hudWrongWay_00468311:
        FNSTSW ax
    hudWrongWay_00468313:
        SAHF
    hudWrongWay_00468314:
        JAE hudWrongWay_0046831a
    hudWrongWay_00468316:
        XOR eax, eax
    hudWrongWay_00468318:
        POP esi
    hudWrongWay_00468319:
        RET
    hudWrongWay_0046831a:
        CALL hudRaceRegistry
    hudWrongWay_0046831f:
        PUSH dword ptr [eax + 0x18]
    hudWrongWay_00468322:
        MOV ecx, eax
    hudWrongWay_00468324:
        CALL hudRaceGroup
    hudWrongWay_00468329:
        MOV esi, eax
    hudWrongWay_0046832b:
        TEST esi, esi
    hudWrongWay_0046832d:
        JE hudWrongWay_00468360
    hudWrongWay_0046832f:
        MOVZX edx, byte ptr [esi]
    hudWrongWay_00468332:
        TEST edx, edx
    hudWrongWay_00468334:
        JE hudWrongWay_0046833a
    hudWrongWay_00468336:
        XOR eax, eax
    hudWrongWay_00468338:
        POP esi
    hudWrongWay_00468339:
        RET
    hudWrongWay_0046833a:
        PUSH dword ptr [esi + 0x8c]
    hudWrongWay_00468340:
        MOV ecx, esi
    hudWrongWay_00468342:
        CALL hudGroupRace
    hudWrongWay_00468347:
        TEST eax, eax
    hudWrongWay_00468349:
        JE hudWrongWay_00468360
    hudWrongWay_0046834b:
        PUSH dword ptr [esi + 0x8c]
    hudWrongWay_00468351:
        MOV ecx, esi
    hudWrongWay_00468353:
        CALL hudGroupRace
    hudWrongWay_00468358:
        MOVZX eax, byte ptr [eax + 9]
    hudWrongWay_0046835c:
        TEST eax, eax
    hudWrongWay_0046835e:
        JNE hudWrongWay_00468336
    hudWrongWay_00468360:
        MOV eax, 1
    hudWrongWay_00468365:
        POP esi
    hudWrongWay_00468366:
        RET
    }
}
__declspec(naked) float __fastcall hudVisualDamage(VehicleScoreDamage*,void*,const char*) { //004c85a4
    __asm {
    hudVisualDamage_004c85a4:
        PUSH edi
    hudVisualDamage_004c85a5:
        PUSH esi
    hudVisualDamage_004c85a6:
        PUSH ebp
    hudVisualDamage_004c85a7:
        PUSH ebx
    hudVisualDamage_004c85a8:
        SUB esp, 0xc
    hudVisualDamage_004c85ab:
        MOV eax, dword ptr [esp + 0x20]
    hudVisualDamage_004c85af:
        XOR ebx, ebx
    hudVisualDamage_004c85b1:
        MOV edx, dword ptr [ecx + 0x90]
    hudVisualDamage_004c85b7:
        MOV dword ptr [esp + 8], edx
    hudVisualDamage_004c85bb:
        TEST edx, edx
    hudVisualDamage_004c85bd:
        JLE hudVisualDamage_004c8613
    hudVisualDamage_004c85bf:
        MOV ecx, dword ptr [ecx + 0x94]
    hudVisualDamage_004c85c5:
        MOV ebp, dword ptr [ecx + ebx*4]
    hudVisualDamage_004c85c8:
        MOV edi, dword ptr [ebp + 0xc]
    hudVisualDamage_004c85cb:
        INC ebx
    hudVisualDamage_004c85cc:
        TEST edi, edi
    hudVisualDamage_004c85ce:
        JE hudVisualDamage_004c867b
    hudVisualDamage_004c85d4:
        CMP dword ptr [ebp + 8], 0
    hudVisualDamage_004c85d8:
        JLE hudVisualDamage_004c867b
    hudVisualDamage_004c85de:
        MOV esi, dword ptr [esp + 0x20]
    hudVisualDamage_004c85e2:
        MOV dl, byte ptr [edi]
    hudVisualDamage_004c85e4:
        CMP dl, byte ptr [esi]
    hudVisualDamage_004c85e6:
        JNE hudVisualDamage_004c8602
    hudVisualDamage_004c85e8:
        OR dl, dl
    hudVisualDamage_004c85ea:
        JE hudVisualDamage_004c85fe
    hudVisualDamage_004c85ec:
        MOV dl, byte ptr [edi + 1]
    hudVisualDamage_004c85ef:
        CMP dl, byte ptr [esi + 1]
    hudVisualDamage_004c85f2:
        JNE hudVisualDamage_004c8602
    hudVisualDamage_004c85f4:
        ADD edi, 2
    hudVisualDamage_004c85f7:
        ADD esi, 2
    hudVisualDamage_004c85fa:
        OR dl, dl
    hudVisualDamage_004c85fc:
        JNE hudVisualDamage_004c85e2
    hudVisualDamage_004c85fe:
        XOR eax, eax
    hudVisualDamage_004c8600:
        JMP hudVisualDamage_004c8607
    hudVisualDamage_004c8602:
        SBB eax, eax
    hudVisualDamage_004c8604:
        OR eax, 1
    hudVisualDamage_004c8607:
        TEST eax, eax
    hudVisualDamage_004c8609:
        JE hudVisualDamage_004c8623
    hudVisualDamage_004c860b:
        MOV eax, dword ptr [esp + 8]
    hudVisualDamage_004c860f:
        CMP ebx, eax
    hudVisualDamage_004c8611:
        JL hudVisualDamage_004c85c5
    hudVisualDamage_004c8613:
        FLD dword ptr [hudLiteral_008fb8b4]
    hudVisualDamage_004c8619:
        ADD esp, 0xc
    hudVisualDamage_004c861c:
        POP ebx
    hudVisualDamage_004c861d:
        POP ebp
    hudVisualDamage_004c861e:
        POP esi
    hudVisualDamage_004c861f:
        POP edi
    hudVisualDamage_004c8620:
        RET 4
    hudVisualDamage_004c8623:
        MOV ecx, ebp
    hudVisualDamage_004c8625:
        MOV edx, dword ptr [ecx + 0x18]
    hudVisualDamage_004c8628:
        TEST edx, edx
    hudVisualDamage_004c862a:
        FLD dword ptr [hudLiteral_008fb8b4]
    hudVisualDamage_004c8630:
        JE hudVisualDamage_004c8671
    hudVisualDamage_004c8632:
        JLE hudVisualDamage_004c8669
    hudVisualDamage_004c8634:
        MOV eax, dword ptr [ecx + 0x1c]
    hudVisualDamage_004c8637:
        MOV ecx, dword ptr [ecx]
    hudVisualDamage_004c8639:
        MOV ecx, dword ptr [ecx + 0x1c]
    hudVisualDamage_004c863c:
        FLD dword ptr [hudLiteral_008fb8b8]
    hudVisualDamage_004c8642:
        LEA ebx, [eax + edx*4]
    hudVisualDamage_004c8645:
        MOV ebp, eax
    hudVisualDamage_004c8647:
        JMP hudVisualDamage_004c864b
    hudVisualDamage_004c8649:
        FADDP st(2), st(0)
    hudVisualDamage_004c864b:
        MOV eax, dword ptr [ebp]
    hudVisualDamage_004c864e:
        ADD ebp, 4
    hudVisualDamage_004c8651:
        FLD dword ptr [ecx + eax*4]
    hudVisualDamage_004c8654:
        FCOM st(1)
    hudVisualDamage_004c8656:
        FNSTSW ax
    hudVisualDamage_004c8658:
        SAHF
    hudVisualDamage_004c8659:
        FXCH st(1)
    hudVisualDamage_004c865b:
        JBE hudVisualDamage_004c865f
    hudVisualDamage_004c865d:
        FST st(1)
    hudVisualDamage_004c865f:
        FXCH st(1)
    hudVisualDamage_004c8661:
        CMP ebp, ebx
    hudVisualDamage_004c8663:
        JB hudVisualDamage_004c8649
    hudVisualDamage_004c8665:
        FADDP st(2), st(0)
    hudVisualDamage_004c8667:
        FSTP st(0)
    hudVisualDamage_004c8669:
        MOV dword ptr [esp], edx
    hudVisualDamage_004c866c:
        FILD dword ptr [esp]
    hudVisualDamage_004c866f:
        FDIVP st(1), st(0)
    hudVisualDamage_004c8671:
        ADD esp, 0xc
    hudVisualDamage_004c8674:
        POP ebx
    hudVisualDamage_004c8675:
        POP ebp
    hudVisualDamage_004c8676:
        POP esi
    hudVisualDamage_004c8677:
        POP edi
    hudVisualDamage_004c8678:
        RET 4
    hudVisualDamage_004c867b:
        MOV edi, offset hudText_009bc520
    hudVisualDamage_004c8680:
        JMP hudVisualDamage_004c85de
    }
}
__declspec(naked) float __fastcall hudRatingDistanceKernel(NativeCarPlayerRating*,HudFrameLifetime*) { //004dabac
    __asm {
    hudRatingDistanceKernel_004dabac:
        PUSH ebp
    hudRatingDistanceKernel_004dabad:
        MOV ebp, esp
    hudRatingDistanceKernel_004dabaf:
        PUSH -1
    hudRatingDistanceKernel_004dabb1:
        PUSH 0
    hudRatingDistanceKernel_004dabb6:
        MOV eax, 0
    hudRatingDistanceKernel_004dabbc:
        PUSH eax
    hudRatingDistanceKernel_004dabbd:
    hudRatingDistanceKernel_004dabc4:
        SUB esp, 0x120
        MOV dword ptr [ebp - 0x104], edx
    hudRatingDistanceKernel_004dabc7:
        MOV dword ptr [ebp - 0x10], esp
    hudRatingDistanceKernel_004dabca:
        MOV dword ptr [ebp - 0x24], edi
    hudRatingDistanceKernel_004dabcd:
        MOV dword ptr [ebp - 0x20], esi
    hudRatingDistanceKernel_004dabd0:
        MOV dword ptr [ebp - 0x1c], ebx
    hudRatingDistanceKernel_004dabd3:
        MOV eax, dword ptr [ecx + 0x10]
    hudRatingDistanceKernel_004dabd6:
        MOV dword ptr [ebp - 0x14], ecx
    hudRatingDistanceKernel_004dabd9:
        TEST al, 2
    hudRatingDistanceKernel_004dabdb:
        JNE hudRatingDistanceKernel_004dacb9
    hudRatingDistanceKernel_004dabe1:
        OR eax, 2
    hudRatingDistanceKernel_004dabe4:
        MOV edx, ecx
    hudRatingDistanceKernel_004dabe6:
        MOV dword ptr [edx + 0x10], eax
    hudRatingDistanceKernel_004dabe9:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL CurrentGameHudTiming
    hudRatingDistanceKernel_004dabee:
        MOV ecx, eax
    hudRatingDistanceKernel_004dabf0:
        TEST ecx, ecx
    hudRatingDistanceKernel_004dabf2:
        JE hudRatingDistanceKernel_004dad0d
    hudRatingDistanceKernel_004dabf8:
        MOV ebx, dword ptr [hudScoreAllocatorCell]
        MOV ebx, dword ptr [ebx]
    hudRatingDistanceKernel_004dabfe:
        MOV edx, 0
    hudRatingDistanceKernel_004dac03:
        MOV dword ptr [ebp - 0x2c], edx
    hudRatingDistanceKernel_004dac06:
        MOV dword ptr [ebp - 0x30], edx
    hudRatingDistanceKernel_004dac09:
        MOV dword ptr [ebp - 0x34], edx
    hudRatingDistanceKernel_004dac0c:
        MOV dword ptr [ebp - 0x28], ebx
    hudRatingDistanceKernel_004dac0f:
        MOV dword ptr [ebp - 4], 0
    hudRatingDistanceKernel_004dac16:
        MOV ebx, dword ptr [ecx]
    hudRatingDistanceKernel_004dac18:
        LEA edx, [ebp - 0x34]
    hudRatingDistanceKernel_004dac1b:
        PUSH edx
    hudRatingDistanceKernel_004dac1c:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL hudTimingPlayers
    hudRatingDistanceKernel_004dac1f:
        MOV ebx, dword ptr [ebp - 0x30]
    hudRatingDistanceKernel_004dac22:
        CMP ebx, 1
    hudRatingDistanceKernel_004dac25:
        JG hudRatingDistanceKernel_004dac2c
    hudRatingDistanceKernel_004dac27:
        MOV edx, dword ptr [ebp - 0x2c]
    hudRatingDistanceKernel_004dac2a:
        JMP hudRatingDistanceKernel_004daca5
    hudRatingDistanceKernel_004dac2c:
        MOV edx, dword ptr [ebp - 0x14]
    hudRatingDistanceKernel_004dac2f:
        MOV ecx, dword ptr [edx]
    hudRatingDistanceKernel_004dac31:
        FLD dword ptr [ecx + 0xc4]
    hudRatingDistanceKernel_004dac37:
        FCOMP dword ptr [hudLiteral_008fbcbc]
    hudRatingDistanceKernel_004dac3d:
        FNSTSW ax
    hudRatingDistanceKernel_004dac3f:
        SAHF
    hudRatingDistanceKernel_004dac40:
        JBE hudRatingDistanceKernel_004daca2
    hudRatingDistanceKernel_004dac42:
        FLD dword ptr [hudLiteral_008fbcc0]
    hudRatingDistanceKernel_004dac48:
        XOR edi, edi
    hudRatingDistanceKernel_004dac4a:
        XOR esi, esi
    hudRatingDistanceKernel_004dac4c:
        FSTP dword ptr [ebp - 0x18]
    hudRatingDistanceKernel_004dac4f:
        TEST ebx, ebx
    hudRatingDistanceKernel_004dac51:
        JLE hudRatingDistanceKernel_004dad08
    hudRatingDistanceKernel_004dac57:
        MOV edx, dword ptr [ebp - 0x2c]
    hudRatingDistanceKernel_004dac5a:
        LEA ebx, [esi + esi]
    hudRatingDistanceKernel_004dac5d:
        MOV ecx, dword ptr [edx + esi*4]
    hudRatingDistanceKernel_004dac60:
        MOV eax, dword ptr [ecx]
    hudRatingDistanceKernel_004dac62:
        PUSH 0x5a845c54
    hudRatingDistanceKernel_004dac67:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0xc]
    hudRatingDistanceKernel_004dac6a:
        MOVZX eax, al
    hudRatingDistanceKernel_004dac6d:
        TEST eax, eax
    hudRatingDistanceKernel_004dac6f:
        JNE hudRatingDistanceKernel_004dac76
    hudRatingDistanceKernel_004dac71:
        MOV edx, dword ptr [ebp - 0x2c]
    hudRatingDistanceKernel_004dac74:
        JMP hudRatingDistanceKernel_004dac9a
    hudRatingDistanceKernel_004dac76:
        MOV edx, dword ptr [ebp - 0x2c]
    hudRatingDistanceKernel_004dac79:
        MOV ecx, dword ptr [edx + ebx*2]
    hudRatingDistanceKernel_004dac7c:
        MOV eax, dword ptr [ebp - 0x14]
    hudRatingDistanceKernel_004dac7f:
        CMP ecx, dword ptr [eax]
    hudRatingDistanceKernel_004dac81:
        JE hudRatingDistanceKernel_004dac9a
    hudRatingDistanceKernel_004dac83:
        FLD dword ptr [ecx + 0xc4]
    hudRatingDistanceKernel_004dac89:
        FCOM dword ptr [ebp - 0x18]
    hudRatingDistanceKernel_004dac8c:
        FNSTSW ax
    hudRatingDistanceKernel_004dac8e:
        SAHF
    hudRatingDistanceKernel_004dac8f:
        JAE hudRatingDistanceKernel_004dac95
    hudRatingDistanceKernel_004dac91:
        FSTP st(0)
    hudRatingDistanceKernel_004dac93:
        JMP hudRatingDistanceKernel_004dac9a
    hudRatingDistanceKernel_004dac95:
        FSTP dword ptr [ebp - 0x18]
    hudRatingDistanceKernel_004dac98:
        MOV edi, ecx
    hudRatingDistanceKernel_004dac9a:
        INC esi
    hudRatingDistanceKernel_004dac9b:
        CMP esi, dword ptr [ebp - 0x30]
    hudRatingDistanceKernel_004dac9e:
        JL hudRatingDistanceKernel_004dac5a
    hudRatingDistanceKernel_004daca0:
        JMP hudRatingDistanceKernel_004dacd6
    hudRatingDistanceKernel_004daca2:
        MOV edx, dword ptr [ebp - 0x2c]
    hudRatingDistanceKernel_004daca5:
        MOV dword ptr [ebp - 4], 0xffffffff
    hudRatingDistanceKernel_004dacac:
        TEST edx, edx
    hudRatingDistanceKernel_004dacae:
        JE hudRatingDistanceKernel_004dacb9
    hudRatingDistanceKernel_004dacb0:
        MOV ecx, dword ptr [ebp - 0x28]
    hudRatingDistanceKernel_004dacb3:
        MOV eax, dword ptr [ecx]
    hudRatingDistanceKernel_004dacb5:
        PUSH edx
    hudRatingDistanceKernel_004dacb6:
        PUSHFD
        PUSHAD
        MOV edi, dword ptr [ebp - 0x104]
        MOV byte ptr [edi + 0x104], 1
        LEA esi, [ebp - 0x100]
        MOV ecx, 0x40
        CLD
        REP MOVSD
        POPAD
        POPFD
        CALL dword ptr [eax + 0x24]
    hudRatingDistanceKernel_004dacb9:
        MOV eax, dword ptr [ebp - 0x14]
    hudRatingDistanceKernel_004dacbc:
        MOV edi, dword ptr [ebp - 0x24]
    hudRatingDistanceKernel_004dacbf:
        MOV esi, dword ptr [ebp - 0x20]
    hudRatingDistanceKernel_004dacc2:
        FLD dword ptr [eax + 0x18]
    hudRatingDistanceKernel_004dacc5:
        MOV ebx, dword ptr [ebp - 0x1c]
    hudRatingDistanceKernel_004dacc8:
        MOV ecx, dword ptr [ebp - 0xc]
    hudRatingDistanceKernel_004daccb:
    hudRatingDistanceKernel_004dacd2:
        MOV esp, ebp
    hudRatingDistanceKernel_004dacd4:
        POP ebp
    hudRatingDistanceKernel_004dacd5:
        RET
    hudRatingDistanceKernel_004dacd6:
        TEST edi, edi
    hudRatingDistanceKernel_004dacd8:
        JE hudRatingDistanceKernel_004daca5
    hudRatingDistanceKernel_004dacda:
        MOV ecx, dword ptr [ebp - 0x14]
    hudRatingDistanceKernel_004dacdd:
        MOV ebx, dword ptr [ecx]
    hudRatingDistanceKernel_004dacdf:
        FLD dword ptr [ebx + 0xc4]
    hudRatingDistanceKernel_004dace5:
        FCOM dword ptr [hudLiteral_008fbcbc]
    hudRatingDistanceKernel_004daceb:
        FNSTSW ax
    hudRatingDistanceKernel_004daced:
        SAHF
    hudRatingDistanceKernel_004dacee:
        JE hudRatingDistanceKernel_008adb23
    hudRatingDistanceKernel_004dacf4:
        FLD dword ptr [ebp - 0x18]
    hudRatingDistanceKernel_004dacf7:
        FSUB st(0), st(1)
    hudRatingDistanceKernel_004dacf9:
        FDIVRP st(1), st(0)
    hudRatingDistanceKernel_004dacfb:
        PUSH eax
        MOV eax, dword ptr [hudRaceElapsedCell]
        FMUL dword ptr [eax]
        POP eax
    hudRatingDistanceKernel_004dad01:
        MOV eax, ecx
    hudRatingDistanceKernel_004dad03:
        FSTP dword ptr [eax + 0x18]
    hudRatingDistanceKernel_004dad06:
        JMP hudRatingDistanceKernel_004daca5
    hudRatingDistanceKernel_004dad08:
        MOV edx, dword ptr [ebp - 0x2c]
    hudRatingDistanceKernel_004dad0b:
        JMP hudRatingDistanceKernel_004daca5
    hudRatingDistanceKernel_004dad0d:
        FLD dword ptr [hudLiteral_008fbcbc]
    hudRatingDistanceKernel_004dad13:
        MOV ecx, dword ptr [ebp - 0xc]
    hudRatingDistanceKernel_004dad16:
    hudRatingDistanceKernel_004dad1d:
        MOV esp, ebp
    hudRatingDistanceKernel_004dad1f:
        POP ebp
    hudRatingDistanceKernel_004dad20:
        RET
    hudRatingDistanceKernel_008adb23:
        FSTP st(0)
    hudRatingDistanceKernel_008adb25:
        JMP hudRatingDistanceKernel_004daca5
    }
}
float __fastcall hudRatingDistance(NativeCarPlayerRating* rating) {
    HudFrameLifetime lifetime(-0x34);
    return hudRatingDistanceKernel(rating, &lifetime);
}
// END GAME HUD SOURCE KERNELS
}

GameHudServices::~GameHudServices() { Deactivate(); }
void GameHudServices::Activate() {
    if (activeHud && activeHud != this) throw std::logic_error("Game HUD owner already bound");
    activeHud = this;
}
void GameHudServices::Deactivate() noexcept { if (activeHud == this) activeHud = nullptr; }
GameHudServices& GameHudServices::Required() {
    if (!activeHud) throw std::logic_error("Game HUD native state is not bound");
    return *activeHud;
}
void DestroyGameHudState() { //00521ad0
    auto& table = GameHudServices::Required().state.sortedPlayers;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void InitializeGameHudState() { //00521a5c
    auto& service = GameHudServices::Required();
    static constexpr std::uint32_t keys[] = {0,1,0xd89b17a4,0x37db46e3,0x20cb50ae,0x7ae6fd70,0xc03e9cc2,0x44594e50};
    std::memcpy(service.state.classKeys, keys, sizeof(keys));
    service.state.sortedPlayers.initialize(lrc_score_host::scoreAllocator);
    service.exits.add(service.exits.context, [](void*) { DestroyGameHudState(); }, nullptr);
}
NativeHudSceneTiming* CurrentGameHudTiming() { return GameHudServices::Required().state.timing; }
NativeScoreVehicle* SelectedGameHudVehicle() { return GameHudServices::Required().state.selectedVehicle; }
void __fastcall SelectGameHudVehicle(NativeScoreVehicle* vehicle) { //0051fbb8
    auto& current = GameHudServices::Required().state.selectedVehicle;
    auto* previous = current;
    current = vehicle;
    if (previous != vehicle) InvokeGameMenuFunction("updateHudOnCarChange");
}
void ModeOwnerCall0051fbb8(void* vehicle) { SelectGameHudVehicle(static_cast<NativeScoreVehicle*>(vehicle)); }
void __fastcall HiliteSelectedAdrenalinDevice(NativeScoreVehicle* vehicle, const char* name) { //00520100
    if (vehicle != SelectedGameHudVehicle()) return;
    if (auto* vm = GetMenuLua()) {
        lua_pushlstring(vm, "hiliteSelectedAdrDevice", 23);
        lua_gettable(vm, LUA_GLOBALSINDEX);
        if (!lua_isfunction(vm, -1)) lua_settop(vm, -2);
        else { if (name) lua_pushstring(vm, name); else lua_pushnil(vm); lua_call(vm, 1, 0); }
    }
}
void LoadGameHudMenu() { //00521a44
    ScoreGameplayContext::Required().hud.release();
    //00521a58 ->005307f8. Both original HUD loads propagate script failures.
    LoadGameMenu("resources/gui/scripts/hud/hud.gui");
}

namespace GameHudLua {
// BEGIN GAME HUD LUA WRAPPERS
int hud_getSpeed(lua_State* state) { //0051e354
    prepareHudBindings();
    return hudKernel_getSpeed(state);
}
int hud_getRpm(lua_State* state) { //0051e388
    prepareHudBindings();
    return hudKernel_getRpm(state);
}
int hud_getGear(lua_State* state) { //0051e3d0
    prepareHudBindings();
    return hudKernel_getGear(state);
}
int hud_getAdrenalin(lua_State* state) { //0051e2dc
    prepareHudBindings();
    return hudKernel_getAdrenalin(state);
}
int hud_getMaxNitro(lua_State* state) { //0051e32c
    prepareHudBindings();
    return hudKernel_getMaxNitro(state);
}
int hud_removeBonus(lua_State* state) { //0051e2b0
    prepareHudBindings();
    return hudKernel_removeBonus(state);
}
int hud_getLap(lua_State* state) { //0051e418
    prepareHudBindings();
    return hudKernel_getLap(state);
}
int hud_getLaps(lua_State* state) { //0051e47c
    prepareHudBindings();
    return hudKernel_getLaps(state);
}
int hud_getDistTime(lua_State* state) { //0051e4c0
    prepareHudBindings();
    HudFrameLifetime lifetime(-56);
    return hudKernel_getDistTime(state, &lifetime);
}
int hud_numCompletedCheckpoints(lua_State* state) { //0051fa2c
    prepareHudBindings();
    return hudKernel_numCompletedCheckpoints(state);
}
int hud_numTotalCheckpoints(lua_State* state) { //0051fa68
    prepareHudBindings();
    return hudKernel_numTotalCheckpoints(state);
}
int hud_getPlayersCount(lua_State* state) { //0051e6b8
    prepareHudBindings();
    return hudKernel_getPlayersCount(state);
}
int hud_getPlayerScore(lua_State* state) { //0051e6e4
    prepareHudBindings();
    return hudKernel_getPlayerScore(state);
}
int hud_getMaxPlayerScore(lua_State* state) { //0051e754
    prepareHudBindings();
    return hudKernel_getMaxPlayerScore(state);
}
int hud_getPlayerHealth(lua_State* state) { //0051e7d0
    prepareHudBindings();
    return hudKernel_getPlayerHealth(state);
}
int hud_getPlayerAux2(lua_State* state) { //0051e85c
    prepareHudBindings();
    HudFrameLifetime lifetime(-52);
    return hudKernel_getPlayerAux2(state, &lifetime);
}
int hud_getPlayerAuxScoreDelta(lua_State* state) { //0051ea08
    prepareHudBindings();
    HudFrameLifetime lifetime(-64);
    return hudKernel_getPlayerAuxScoreDelta(state, &lifetime);
}
int hud_isComboActive(lua_State* state) { //0051ec70
    prepareHudBindings();
    return hudKernel_isComboActive(state);
}
int hud_getStartDelay(lua_State* state) { //0051ece8
    prepareHudBindings();
    return hudKernel_getStartDelay(state);
}
int hud_isWrongWay(lua_State* state) { //0051ed50
    prepareHudBindings();
    return hudKernel_isWrongWay(state);
}
int hud_getRemainTime(lua_State* state) { //0051eda0
    prepareHudBindings();
    HudFrameLifetime lifetime(-60);
    return hudKernel_getRemainTime(state, &lifetime);
}
int hud_getSpeedLimitTime(lua_State* state) { //0051f0d4
    prepareHudBindings();
    HudFrameLifetime lifetime(-52);
    return hudKernel_getSpeedLimitTime(state, &lifetime);
}
int hud_getSpeedLimitTime2(lua_State* state) { //0051f228
    prepareHudBindings();
    return hudKernel_getSpeedLimitTime2(state);
}
int hud_getSpeedLimit(lua_State* state) { //0051f284
    prepareHudBindings();
    HudFrameLifetime lifetime(-84);
    return hudKernel_getSpeedLimit(state, &lifetime);
}
int hud_getSpeedLimitTries2(lua_State* state) { //0051f444
    prepareHudBindings();
    return hudKernel_getSpeedLimitTries2(state);
}
int hud_getRoadPos(lua_State* state) { //0051faa4
    prepareHudBindings();
    return hudKernel_getRoadPos(state);
}
int hud_getRoadLen(lua_State* state) { //0051fae0
    prepareHudBindings();
    return hudKernel_getRoadLen(state);
}
int hud_killDriver(lua_State* state) { //0051fb78
    prepareHudBindings();
    return hudKernel_killDriver(state);
}
int hud_isCurPlayer(lua_State* state) { //0051e66c
    prepareHudBindings();
    return hudKernel_isCurPlayer(state);
}
int hud_sortPlayersByPlace(lua_State* state) { //0051f4cc
    prepareHudBindings();
    return hudKernel_sortPlayersByPlace(state);
}
int hud_getPlace(lua_State* state) { //0051f4e0
    prepareHudBindings();
    return hudKernel_getPlace(state);
}
int hud_getRating(lua_State* state) { //0051f524
    prepareHudBindings();
    return hudKernel_getRating(state);
}
int hud_isActiveRating(lua_State* state) { //0051f5b0
    prepareHudBindings();
    return hudKernel_isActiveRating(state);
}
int hud_getTotalTime(lua_State* state) { //0051f608
    prepareHudBindings();
    HudFrameLifetime lifetime(-60);
    return hudKernel_getTotalTime(state, &lifetime);
}
int hud_getFragLimit(lua_State* state) { //0051f738
    prepareHudBindings();
    return hudKernel_getFragLimit(state);
}
int hud_getVisualDamage(lua_State* state) { //0051f760
    prepareHudBindings();
    return hudKernel_getVisualDamage(state);
}
int hud_isScriptReloadAllowed(lua_State* state) { //005275ac
    prepareHudBindings();
    return hudKernel_isScriptReloadAllowed(state);
}
int hud_allowScriptReload(lua_State* state) { //005275c0
    prepareHudBindings();
    return hudKernel_allowScriptReload(state);
}
int hud_getRaceMode(lua_State* state) { //00521ae8
    prepareHudBindings();
    return hudKernel_getRaceMode(state);
}
// END GAME HUD LUA WRAPPERS
int hud_getPlaces(lua_State* state) { return hud_getPlayersCount(state); } //same0051e6b8 address
int hud_getPlayerAdrenalinDevices(lua_State* state) { //0051f7b0, explicit semantic DataBlock boundary
    foundation::DataBlock devices;
    GamePlayerCarServices::Required().LoadBlock(devices, "resources/cars/AdrDevices.blk");
    foundation::DataBlock result;
    std::int32_t count = 0;
    auto* vehicle = SelectedGameHudVehicle();
    if (vehicle && vehicle->gameOwner && vehicle->gameOwner->player) {
        auto* player = vehicle->gameOwner->player;
        for (std::int32_t i = 0; i < devices.BlockCount(); ++i) {
            const char* name = devices.GetBlock(i)->BlockName();
            struct Handle {
                std::int32_t value;
                explicit Handle(const char* text) : value(GamePlayerServices::Required().names->Acquire(text)) {}
                ~Handle() { if (value != -1) GamePlayerServices::Required().names->Release(value); }
            };
            bool owned;
            { Handle handle{name}; owned = player->hasDevice(&handle.value); }
            if (owned) {
                ++count;
                GameLuaString key("");
                if (key.value.characters) lrc_score_host::formatString(&key.value, 0x20, "_%d", &count);
                result.SetStr(key.CStr(), name);
            }
        }
    }
    result.SetInt("count", count);
    PushDataBlockTable(state, result);
    return 1;
}
}
void RegisterHudLua(lua_State* state) { //0052017c; descriptor order andduplicate address retained
    using namespace dagor::script;
    ensureGlobalTable(state, "hud", false); //global table the hud.* callbacks below are stored in
    RegisterMinimapVisualLua(state); //005201a9
    RegisterLifeBarVisualLua(state);
    struct Entry { const char* table; const char* name; lua_CFunction function; };
    const Entry entries[] = {
#define LRC_GAME_HUD_LUA(table, name, symbol, address) {#table, #name, &GameHudLua::symbol},
#include "GameHudLuaCallbacks.inc"
#undef LRC_GAME_HUD_LUA
    };
    for (const auto& entry : entries) registerTableFunction(state, entry.table, entry.name, entry.function);
}
}
