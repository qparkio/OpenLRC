#include "GameAIBehavior.h"
#include "GamePlayerActors.h"
#include "GamePlayerCar.h"
#include "GameAISourceBindings.h"
#include "GamePlayerInput.h"
#include "GameCarPlayerPaths.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameFoundationBridge.h"
#include "core/CommandDispatcher.h"
#include <cstring>

namespace lrc::game {
namespace {
const std::uint32_t velocityScale = 0x40666666u; //008fa170/008fa1b0
const std::uint32_t angleScale = 0x3c8efa35u; //008fa1cc
float divideVelocity(float value) {
    float result;
    __asm {
        fld value
        fdiv dword ptr [velocityScale]
        fstp result
    }
    return result;
}
float multiplyAngle(float value) {
    float result;
    __asm {
        fld value
        fmul dword ptr [angleScale]
        fstp result
    }
    return result;
}
const foundation::DataBlock& skillBlock(const foundation::DataBlock& block) {
    GameLuaString name("");
    const std::int32_t difficulty = NativeUserOptions()->difficulty;
    if (name.value.characters) lrc_score_host::formatString(&name.value, 0x10, "skill%d", &difficulty); //009c5110
    return AIBehaviorChild(block, name.CStr());
}
}
const foundation::DataBlock& AIBehaviorChild(const foundation::DataBlock& block, const char* name) {
    auto& empty = GamePlayerCarServices::Required().EmptyBlock(); //always resets009a10e8 first
    const auto id = block.FindName(name);
    const auto* child = block.FindNextBlock(id, -1);
    return child ? *child : empty;
}
void ConstructAIHandbrakeTurn(NativeAIHandbrakeTurn* value) { //0044f180
    value->curvatureSamples = value->requestSamples = nullptr;
    value->owner = nullptr;
    std::memset(value->words04, 0, sizeof value->words04);
    std::memset(&value->lookupStartFixed, 0, 0x44); //58..98 inclusive low debug byte and original word
    for (auto& word : value->debugValues) word = 0xffffffffu;
}
void DestroyAIHandbrakeTurn(NativeAIHandbrakeTurn* value, std::uint32_t flags) { //0044f20c/00450bdc
    if (value->curvatureSamples) lrc_score_host::releaseAnyMemory(value->curvatureSamples);
    if (value->requestSamples) lrc_score_host::releaseAnyMemory(value->requestSamples);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void __fastcall ResetAIHandbrakeSamples(NativeAIHandbrakeTurn* value,void*) { //004502f0, ECX/RET0, unchecked allocation result
    if (value->curvatureSamples) lrc_score_host::releaseAnyMemory(value->curvatureSamples);
    auto* allocator = GameFoundationBridge::Required().RequiredScoreAllocator(); //007a7e44
    value->curvatureSamples = static_cast<float*>(allocator->methods->allocate(allocator, 0x28));
    std::memset(value->curvatureSamples, 0, 0x28);
    value->curvatureCapacity = 10;
    value->curvatureCount = value->curvatureIndex = 0;
    if (value->requestSamples) lrc_score_host::releaseAnyMemory(value->requestSamples);
    allocator = GameFoundationBridge::Required().RequiredScoreAllocator();
    value->requestSamples = static_cast<float*>(allocator->methods->allocate(allocator, 0x14));
    std::memset(value->requestSamples, 0, 0x14);
    value->requestCapacity = 5;
    value->requestCount = value->requestIndex = 0;
}
void LoadAIHandbrakeTurn(NativeAIHandbrakeTurn* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //004509d8
    value->owner = owner;
    value->lookupStartFixed = block.GetReal("hbLookupStartFixed", 2);
    value->lookupStartVelocity = block.GetReal("hbLookupStartVel", 1);
    value->lookupEndFixed = block.GetReal("hbLookupEndFixed", 2);
    value->lookupEndVelocity = block.GetReal("hbLookupEndVel", 10);
    value->useVelocity = divideVelocity(block.GetReal("hbUseCvel", 80));
    value->releaseVelocity = divideVelocity(block.GetReal("hbReleaseCvel", 70));
    value->wheelVelocityRatioOn = block.GetReal("hbWvelRatioOn", 1.2f);
    value->wheelVelocityRatioOff = block.GetReal("hbWvelRatioOff", 1);
    value->minimumOnCurvature = block.GetReal("hbMinOnCurv", 0.03f);
    value->minimumOffCurvature = block.GetReal("hbMinOffCurv", 0.02f);
    value->timeout = block.GetReal("hbTimeOut", 0.5f);
    value->maximumWheelAngle = multiplyAngle(block.GetReal("hbMaxWheelAng", 5));
    value->requestGrowth = block.GetReal("hbReqGrow", 1);
    value->requestFall = block.GetReal("hbReqFall", 1);
    value->maximumRequest = block.GetReal("hbReqMax", 2);
    value->activateRequest = block.GetReal("hbReqActivate", 1);
    value->debug = block.GetBool("debug", 0);
    ResetAIHandbrakeSamples(value);
    if (value->debug) {
        for (auto& word : value->debugValues) word = 0xffffffffu;
        auto& commands = GameAIPlayerServices::Required().commands;
        commands.Execute("ds cvok"); //009c56d0
        commands.Execute("ds wvok"); //009c56d8
        commands.Execute("ds curvok"); //009c56e0
    }
}
void LoadAIDriveBack(NativeAIDriveBack* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //0045097c
    value->owner = owner;
    value->words00[0] = value->words00[1] = value->words00[2] = 0;
    value->bumpedTimeout = block.GetReal("bumpedTimeout", 1.5f);
    value->driveBackTime = block.GetReal("driveBackTime", 1.5f);
    value->minimumSpeed = block.GetReal("minSpeed", 3);
}
void LoadAISelectBlocking(NativeAISelectBlocking* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //00450924
    value->owner = owner;
    value->elapsed = 0;
    value->reselectTime = block.GetReal("reselectTime", 1.5f);
    value->distance = block.GetReal("backDistance", 50);
    value->probability = block.GetReal("probability", 0.3f);
}
void LoadAISelectAttack(NativeAISelectAttack* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //004508cc
    value->owner = owner;
    value->elapsed = 0;
    value->reselectTime = block.GetReal("reselectTime", 1.5f);
    value->distance = block.GetReal("frontDistance", 20);
    value->probability = block.GetReal("probability", 0.3f);
}
void LoadAIWaitForHuman(NativeAIWaitForHuman* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //004505f8
    value->owner = owner;
    value->words00[0] = value->words00[1] = value->words00[2] = 0;
    const auto& selected = skillBlock(block);
    value->maximumWaitTime = selected.GetReal("maxWaitTime", 30);
    value->enabled = selected.GetBool("enabled", 1);
    value->worldDistance = selected.GetReal("worldDist", 200);
    value->splineDistanceBegin = selected.GetReal("splineDistBegin", 300);
    value->splineDistanceEnd = selected.GetReal("splineDistEnd", 250);
    value->splineDistanceMinimumSpeed = selected.GetReal("splineDistMinSpeed", 450);
    value->waitSpeedHigh = divideVelocity(selected.GetReal("waitSpeedHigh", 150));
    value->waitSpeedLow = divideVelocity(selected.GetReal("waitSpeedLow", 60));
    value->drainAdrenalineDistance = selected.GetReal("drainAdrenalinDist", 10000);
    value->drainAdrenalineSpeed = selected.GetReal("drainAdrenalinSpeed", 0);
}
void LoadAIAdjustToHuman(NativeAIAdjustToHuman* value, NativeAIPlayer* owner,
    const foundation::DataBlock& block, std::int32_t mode) { //00450380
    value->owner = owner;
    value->mode = mode;
    const auto& selected = skillBlock(block);
    value->enabled = selected.GetBool("enabled", 1);
    value->adrenalineGrowth = selected.GetReal("adrGrowRate", 1);
    value->adrenalineGainDistance = selected.GetReal("adrGainDistance", 300);
    value->maximumTricksLastPlace = selected.GetInt("maxTricksLastPlace", 0);
    value->deathMatchLastPlace = selected.GetInt("deathMatchLastPlace", 0);
    value->torqueDistance = selected.GetReal("torqueDist", 1000);
    value->torqueAddition = selected.GetReal("torqueAdd", 20);
    value->flag20 = 0;
    value->word24 = 0;
}

// BEGIN AI BEHAVIOR SOURCE KERNELS
const std::uint32_t aibehaviorLiteral_008fa0e0 = 0x41200000u;
const std::uint32_t aibehaviorLiteral_008fa0e8 = 0x3f000000u;
const std::uint32_t aibehaviorLiteral_008fa0ec = 0x40a00000u;
const std::uint32_t aibehaviorLiteral_008fa0f0 = 0x3dcccccdu;
const std::uint32_t aibehaviorLiteral_008fa0f4 = 0x40000000u;
const std::uint32_t aibehaviorLiteral_008fa0e4 = 0x00000000u;
const std::uint32_t aibehaviorLiteral_008fa108 = 0x3a83126fu;
const std::uint32_t aibehaviorLiteral_008fa0fc = 0x3f800000u;
const std::uint32_t aibehaviorLiteral_008fa0f8 = 0xb8d1b717u;
const std::uint32_t aibehaviorLiteral_008fa100 = 0x40c00000u;
const std::uint32_t aibehaviorLiteral_008fa104 = 0x40400000u;
const std::uint32_t aibehaviorLiteral_008fa110 = 0x00000000u;
const std::uint32_t aibehaviorLiteral_008fa114 = 0x38000000u;
const std::uint32_t aibehaviorLiteral_008fa118 = 0xc1a00000u;
const std::uint32_t aibehaviorLiteral_008fa11c = 0xbf800000u;
const std::uint32_t aibehaviorLiteral_008fa120 = 0x00000000u;
const std::uint32_t aibehaviorLiteral_008fa124 = 0x38000000u;
const std::uint32_t aibehaviorLiteral_008fa128 = 0x41a00000u;
const std::uint32_t aibehaviorLiteral_008fa130 = 0x40000000u;
const std::uint32_t aibehaviorLiteral_008fa134 = 0x41a00000u;
const std::uint32_t aibehaviorLiteral_008fa13c = 0x3f800000u;
const std::uint32_t aibehaviorLiteral_008fa138 = 0x00000000u;
const char aibehaviorString_009c5710[] = "\x63\x76\x65\x6c\x20\x68\x62\x72\x20\x6f\x66\x66";
const char aibehaviorString_009c5720[] = "\x63\x75\x72\x76\x20\x68\x62\x72\x20\x6f\x66\x66";
const char aibehaviorString_009c56ec[] = "\x77\x76\x65\x6c\x20\x68\x62\x20\x6f\x66\x66";
const char aibehaviorString_009c56f8[] = "\x74\x69\x6d\x65\x20\x68\x62\x20\x6f\x66\x66";
const char aibehaviorString_009c5704[] = "\x48\x41\x4e\x44\x42\x52\x41\x4b\x45";
const char aibehaviorString_009c5828[] = "\x57\x41\x49\x54\x20\x45\x58\x50\x49\x52\x45\x44\x21";
const char aibehaviorString_009c5838[] = "\x57\x61\x69\x74\x20\x73\x74\x61\x72\x74\x65\x64";
const char aibehaviorString_009c5848[] = "\x57\x61\x69\x74\x20\x65\x6e\x64\x65\x64";
const char aibehaviorString_009c5854[] = "\x41\x49\x20\x57\x61\x69\x74\x3a\x20\x48\x75\x6d\x61\x6e\x20\x73\x75\x63\x63\x65\x73\x73\x66\x75\x6c\x6c\x79\x20\x63\x61\x6d\x65\x20\x63\x6c\x6f\x73\x65";
void __fastcall ResetAIPathTracking(NativeAIPathTracking*, void*);
void __fastcall ConstructAIPathTracking(NativeAIPathTracking*, void*, NativeAIPlayer*);
void __fastcall AdvanceAIHandbrakeTurn(NativeAIHandbrakeTurn*, void*, float);
void __fastcall AdvanceAIDriveBack(NativeAIDriveBack*, void*, float);
void __fastcall AdvanceAISelectBlocking(NativeAISelectBlocking*, void*, float);
void __fastcall AdvanceAISelectAttack(NativeAISelectAttack*, void*, float);
void __fastcall AdvanceAIWaitForHuman(NativeAIWaitForHuman*, void*, float);
void __fastcall AdvanceAIAdjustToHuman(NativeAIAdjustToHuman*, void*, float);
void __fastcall AdvanceAIBehaviorTimers(NativeAIPlayer*, void*, float);
__declspec(naked) void __fastcall ResetAIPathTracking(NativeAIPathTracking*, void*) { //0044f104
    __asm {
    ResetAIPathTracking_0044f104:
        XOR eax, eax
    ResetAIPathTracking_0044f106:
        MOV dword ptr [ecx], eax
    ResetAIPathTracking_0044f108:
        MOV dword ptr [ecx + 4], 0x3f800000
    ResetAIPathTracking_0044f10f:
        MOV byte ptr [ecx + 8], al
    ResetAIPathTracking_0044f112:
        MOV byte ptr [ecx + 9], al
    ResetAIPathTracking_0044f115:
        MOV byte ptr [ecx + 0x10], al
    ResetAIPathTracking_0044f118:
        MOV dword ptr [ecx + 0x2c], eax
    ResetAIPathTracking_0044f11b:
        MOV eax, dword ptr [ecx + 0x30]
    ResetAIPathTracking_0044f11e:
        TEST eax, eax
    ResetAIPathTracking_0044f120:
        JE ResetAIPathTracking_0044f16d
    ResetAIPathTracking_0044f122:
        MOV eax, dword ptr [eax + 8]
    ResetAIPathTracking_0044f125:
        TEST eax, eax
    ResetAIPathTracking_0044f127:
        JE ResetAIPathTracking_0044f16d
    ResetAIPathTracking_0044f129:
        FLD dword ptr [eax + 0x78]
    ResetAIPathTracking_0044f12c:
        FLD dword ptr [eax + 0x7c]
    ResetAIPathTracking_0044f12f:
        FLD dword ptr [eax + 0x80]
    ResetAIPathTracking_0044f135:
        FLD dword ptr [aibehaviorLiteral_008fa0e0]
    ResetAIPathTracking_0044f13b:
        FMUL st(3), st(0)
    ResetAIPathTracking_0044f13d:
        FMUL st(2), st(0)
    ResetAIPathTracking_0044f13f:
        FMULP st(1), st(0)
    ResetAIPathTracking_0044f141:
        FXCH st(2)
    ResetAIPathTracking_0044f143:
        FADD dword ptr [eax + 0x84]
    ResetAIPathTracking_0044f149:
        FXCH st(1)
    ResetAIPathTracking_0044f14b:
        FADD dword ptr [eax + 0x88]
    ResetAIPathTracking_0044f151:
        FXCH st(2)
    ResetAIPathTracking_0044f153:
        FADD dword ptr [eax + 0x8c]
    ResetAIPathTracking_0044f159:
        FXCH st(1)
    ResetAIPathTracking_0044f15b:
        FSTP dword ptr [ecx + 0x18]
    ResetAIPathTracking_0044f15e:
        FXCH st(1)
    ResetAIPathTracking_0044f160:
        FSTP dword ptr [ecx + 0x1c]
    ResetAIPathTracking_0044f163:
        FSTP dword ptr [ecx + 0x20]
    ResetAIPathTracking_0044f166:
        MOV dword ptr [ecx + 0x14], 0
    ResetAIPathTracking_0044f16d:
        RET
    }
}
__declspec(naked) void __fastcall ConstructAIPathTracking(NativeAIPathTracking*, void*, NativeAIPlayer*) { //0044f170
    __asm {
    ConstructAIPathTracking_0044f170:
        MOV eax, dword ptr [esp + 4]
    ConstructAIPathTracking_0044f174:
        MOV dword ptr [ecx + 0x30], eax
    ConstructAIPathTracking_0044f177:
        CALL ResetAIPathTracking
    ConstructAIPathTracking_0044f17c:
        RET 4
    }
}
__declspec(naked) void __fastcall AdvanceAIHandbrakeTurn(NativeAIHandbrakeTurn*, void*, float) { //0044f238
    __asm {
    AdvanceAIHandbrakeTurn_0044f238:
        PUSH edi
    AdvanceAIHandbrakeTurn_0044f239:
        PUSH esi
    AdvanceAIHandbrakeTurn_0044f23a:
        PUSH ebp
    AdvanceAIHandbrakeTurn_0044f23b:
        PUSH ebx
    AdvanceAIHandbrakeTurn_0044f23c:
        SUB esp, 0xac
    AdvanceAIHandbrakeTurn_0044f242:
        MOV esi, ecx
    AdvanceAIHandbrakeTurn_0044f244:
        MOV eax, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f246:
        MOV ecx, dword ptr [eax + 8]
    AdvanceAIHandbrakeTurn_0044f249:
        MOV edx, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044f24b:
        PUSH 0x10000001
    AdvanceAIHandbrakeTurn_0044f250:
        CALL dword ptr [edx + 0x78]
    AdvanceAIHandbrakeTurn_0044f253:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f255:
        MOV ebp, dword ptr [ecx + 8]
    AdvanceAIHandbrakeTurn_0044f258:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f25a:
        MOV dword ptr [esi + 0xc], edx
    AdvanceAIHandbrakeTurn_0044f25d:
        FLD dword ptr [ebp + 0x168]
    AdvanceAIHandbrakeTurn_0044f263:
        FLD dword ptr [ebp + 0x16c]
    AdvanceAIHandbrakeTurn_0044f269:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f26b:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f26d:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f26f:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f271:
        FLD dword ptr [ebp + 0x170]
    AdvanceAIHandbrakeTurn_0044f277:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f279:
        FADDP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044f27b:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f27d:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f27f:
        FSQRT
    AdvanceAIHandbrakeTurn_0044f281:
        FST dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f285:
        FCOMP dword ptr [esi + 0x78]
    AdvanceAIHandbrakeTurn_0044f288:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f28a:
        SAHF
    AdvanceAIHandbrakeTurn_0044f28b:
        JB AdvanceAIHandbrakeTurn_0044f299
    AdvanceAIHandbrakeTurn_0044f28d:
        FLD dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f291:
        FCOMP dword ptr [esi + 0x7c]
    AdvanceAIHandbrakeTurn_0044f294:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f296:
        SAHF
    AdvanceAIHandbrakeTurn_0044f297:
        JAE AdvanceAIHandbrakeTurn_0044f2a9
    AdvanceAIHandbrakeTurn_0044f299:
        MOV dword ptr [esi + 8], edx
    AdvanceAIHandbrakeTurn_0044f29c:
        ADD esp, 0xac
    AdvanceAIHandbrakeTurn_0044f2a2:
        POP ebx
    AdvanceAIHandbrakeTurn_0044f2a3:
        POP ebp
    AdvanceAIHandbrakeTurn_0044f2a4:
        POP esi
    AdvanceAIHandbrakeTurn_0044f2a5:
        POP edi
    AdvanceAIHandbrakeTurn_0044f2a6:
        RET 4
    AdvanceAIHandbrakeTurn_0044f2a9:
        FLD dword ptr [esi + 0x5c]
    AdvanceAIHandbrakeTurn_0044f2ac:
        MOV eax, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044f2ae:
        FLD dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f2b2:
        FMUL st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f2b4:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f2b6:
        FADD dword ptr [esi + 0x58]
    AdvanceAIHandbrakeTurn_0044f2b9:
        FSTP dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f2bd:
        FLD dword ptr [esi + 0x64]
    AdvanceAIHandbrakeTurn_0044f2c0:
        FMULP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f2c2:
        FADD dword ptr [esi + 0x60]
    AdvanceAIHandbrakeTurn_0044f2c5:
        FSTP dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f2c9:
        CALL dword ptr [eax + 0x34]
    AdvanceAIHandbrakeTurn_0044f2cc:
        FSTP dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f2d0:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f2d4:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f2d6:
        MOV eax, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044f2d8:
        FADD dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f2dc:
        FSTP dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f2e0:
        CALL dword ptr [eax + 0x34]
    AdvanceAIHandbrakeTurn_0044f2e3:
        FLD dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f2e7:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f2e9:
        FSTP dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f2ed:
        FLD dword ptr [aibehaviorLiteral_008fa0e8]
    AdvanceAIHandbrakeTurn_0044f2f3:
        FSTP dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f2f7:
        CALL aiRoadRegistry
    AdvanceAIHandbrakeTurn_0044f2fc:
        MOV edi, eax
    AdvanceAIHandbrakeTurn_0044f2fe:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f300:
        MOV edx, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044f302:
        CALL dword ptr [edx + 0x30]
    AdvanceAIHandbrakeTurn_0044f305:
        PUSH eax
    AdvanceAIHandbrakeTurn_0044f306:
        MOV ecx, edi
    AdvanceAIHandbrakeTurn_0044f308:
        CALL aiFindSpline
    AdvanceAIHandbrakeTurn_0044f30d:
        MOV ebx, eax
    AdvanceAIHandbrakeTurn_0044f30f:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f311:
        MOV edx, dword ptr [ecx + 0x24]
    AdvanceAIHandbrakeTurn_0044f314:
        TEST edx, edx
    AdvanceAIHandbrakeTurn_0044f316:
        JNE AdvanceAIHandbrakeTurn_0044f344
    AdvanceAIHandbrakeTurn_0044f318:
        FLD dword ptr [ebx]
    AdvanceAIHandbrakeTurn_0044f31a:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f31e:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f320:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f322:
        SAHF
    AdvanceAIHandbrakeTurn_0044f323:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f325:
        JBE AdvanceAIHandbrakeTurn_0044f329
    AdvanceAIHandbrakeTurn_0044f327:
        FST st(1)
    AdvanceAIHandbrakeTurn_0044f329:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f32b:
        FSTP dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f32f:
        FLD dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f333:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f335:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f337:
        SAHF
    AdvanceAIHandbrakeTurn_0044f338:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f33a:
        JBE AdvanceAIHandbrakeTurn_0044f33e
    AdvanceAIHandbrakeTurn_0044f33c:
        FST st(1)
    AdvanceAIHandbrakeTurn_0044f33e:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f340:
        FSTP dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f344:
        FLD dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f348:
        FSUB dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f34c:
        FCOM dword ptr [aibehaviorLiteral_008fa0ec]
    AdvanceAIHandbrakeTurn_0044f352:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f354:
        SAHF
    AdvanceAIHandbrakeTurn_0044f355:
        JBE AdvanceAIHandbrakeTurn_0044f363
    AdvanceAIHandbrakeTurn_0044f357:
        FLD dword ptr [aibehaviorLiteral_008fa0f0]
    AdvanceAIHandbrakeTurn_0044f35d:
        FMUL st(0), st(1)
    AdvanceAIHandbrakeTurn_0044f35f:
        FSTP dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f363:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f365:
        FLD dword ptr [aibehaviorLiteral_008fa0f4]
    AdvanceAIHandbrakeTurn_0044f36b:
        TEST edx, edx
    AdvanceAIHandbrakeTurn_0044f36d:
        FSTP dword ptr [esp + 0x40]
    AdvanceAIHandbrakeTurn_0044f371:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f377:
        FSTP dword ptr [esp + 0x24]
    AdvanceAIHandbrakeTurn_0044f37b:
        JE AdvanceAIHandbrakeTurn_0044fbfb
    AdvanceAIHandbrakeTurn_0044f381:
        LEA eax, [esp + 0x5c]
    AdvanceAIHandbrakeTurn_0044f385:
        PUSH dword ptr [ecx + 0x2c]
    AdvanceAIHandbrakeTurn_0044f388:
        PUSH dword ptr [ecx + 0x28]
    AdvanceAIHandbrakeTurn_0044f38b:
        MOV ecx, edx
    AdvanceAIHandbrakeTurn_0044f38d:
        PUSH eax
    AdvanceAIHandbrakeTurn_0044f38e:
        CALL WriteGameCarPathTangent
    AdvanceAIHandbrakeTurn_0044f393:
        FLD dword ptr [esp + 0x5c]
    AdvanceAIHandbrakeTurn_0044f397:
        FLD dword ptr [esp + 0x64]
    AdvanceAIHandbrakeTurn_0044f39b:
        FLD st(1)
    AdvanceAIHandbrakeTurn_0044f39d:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f39f:
        FLD st(1)
    AdvanceAIHandbrakeTurn_0044f3a1:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f3a3:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f3a5:
        FSQRT
    AdvanceAIHandbrakeTurn_0044f3a7:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f3ad:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f3af:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f3b1:
        SAHF
    AdvanceAIHandbrakeTurn_0044f3b2:
        JE AdvanceAIHandbrakeTurn_0044fbe2
    AdvanceAIHandbrakeTurn_0044f3b8:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f3ba:
        FDIV st(3), st(0)
    AdvanceAIHandbrakeTurn_0044f3bc:
        FDIVP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044f3be:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f3c4:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f3c8:
        FCOMP dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f3cc:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f3ce:
        SAHF
    AdvanceAIHandbrakeTurn_0044f3cf:
        JAE AdvanceAIHandbrakeTurn_0044fc35
    AdvanceAIHandbrakeTurn_0044f3d5:
        FLD st(3)
    AdvanceAIHandbrakeTurn_0044f3d7:
        FCHS
    AdvanceAIHandbrakeTurn_0044f3d9:
        MOV dword ptr [esp + 0x20], edi
    AdvanceAIHandbrakeTurn_0044f3dd:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f3df:
        FSTP dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044f3e3:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f3e5:
        FSTP dword ptr [esp + 0x1c]
    AdvanceAIHandbrakeTurn_0044f3e9:
        FSTP dword ptr [esp + 0x28]
    AdvanceAIHandbrakeTurn_0044f3ed:
        FSTP dword ptr [esp + 0x30]
    AdvanceAIHandbrakeTurn_0044f3f1:
        FSTP dword ptr [esp + 0x2c]
    AdvanceAIHandbrakeTurn_0044f3f5:
        MOV edx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f3f7:
        MOV ecx, dword ptr [edx + 0x24]
    AdvanceAIHandbrakeTurn_0044f3fa:
        TEST ecx, ecx
    AdvanceAIHandbrakeTurn_0044f3fc:
        JE AdvanceAIHandbrakeTurn_0044f899
    AdvanceAIHandbrakeTurn_0044f402:
        PUSH dword ptr [edx + 0x2c]
    AdvanceAIHandbrakeTurn_0044f405:
        PUSH dword ptr [edx + 0x28]
    AdvanceAIHandbrakeTurn_0044f408:
        CALL aiPathCurvature
    AdvanceAIHandbrakeTurn_0044f40d:
        FSTP dword ptr [esp + 0x3c]
    AdvanceAIHandbrakeTurn_0044f411:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044f413:
        ADD esp, -0xc
    AdvanceAIHandbrakeTurn_0044f416:
        LEA edx, [esp + 0x90]
    AdvanceAIHandbrakeTurn_0044f41d:
        MOV dword ptr [esp], edx
    AdvanceAIHandbrakeTurn_0044f420:
        MOV edi, dword ptr [ecx + 0x28]
    AdvanceAIHandbrakeTurn_0044f423:
        MOV ecx, dword ptr [ecx + 0x24]
    AdvanceAIHandbrakeTurn_0044f426:
        MOV dword ptr [esp + 4], edi
    AdvanceAIHandbrakeTurn_0044f42a:
        FLD dword ptr [esp + 0x58]
    AdvanceAIHandbrakeTurn_0044f42e:
        FSTP dword ptr [esp + 8]
    AdvanceAIHandbrakeTurn_0044f432:
        CALL WriteGameCarPathPosition
    AdvanceAIHandbrakeTurn_0044f437:
        FLD dword ptr [esp + 0x84]
    AdvanceAIHandbrakeTurn_0044f43e:
        MOV edx, dword ptr [esp + 0x84]
    AdvanceAIHandbrakeTurn_0044f445:
        MOV ecx, dword ptr [esp + 0x88]
    AdvanceAIHandbrakeTurn_0044f44c:
        MOV dword ptr [esp + 0x9c], edx
    AdvanceAIHandbrakeTurn_0044f453:
        MOV edi, dword ptr [esp + 0x8c]
    AdvanceAIHandbrakeTurn_0044f45a:
        MOV dword ptr [esp + 0xa0], ecx
    AdvanceAIHandbrakeTurn_0044f461:
        FLD dword ptr [esp + 0x8c]
    AdvanceAIHandbrakeTurn_0044f468:
        MOV dword ptr [esp + 0xa4], edi
    AdvanceAIHandbrakeTurn_0044f46f:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f471:
        FSUB dword ptr [ebp + 0x180]
    AdvanceAIHandbrakeTurn_0044f477:
        FLD st(0)
    AdvanceAIHandbrakeTurn_0044f479:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f47b:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f47d:
        FSUB dword ptr [ebp + 0x188]
    AdvanceAIHandbrakeTurn_0044f483:
        FLD st(0)
    AdvanceAIHandbrakeTurn_0044f485:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f487:
        FADDP st(3), st(0)
    AdvanceAIHandbrakeTurn_0044f489:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f48b:
        FSQRT
    AdvanceAIHandbrakeTurn_0044f48d:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f493:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f495:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f497:
        SAHF
    AdvanceAIHandbrakeTurn_0044f498:
        FSTP dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044f49c:
        JE AdvanceAIHandbrakeTurn_0044f882
    AdvanceAIHandbrakeTurn_0044f4a2:
        FDIV st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f4a4:
        FDIVP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044f4a6:
        FLD st(0)
    AdvanceAIHandbrakeTurn_0044f4a8:
        FLD st(2)
    AdvanceAIHandbrakeTurn_0044f4aa:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f4ac:
        FMUL dword ptr [esp + 0x2c]
    AdvanceAIHandbrakeTurn_0044f4b0:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f4b2:
        FMUL dword ptr [esp + 0x30]
    AdvanceAIHandbrakeTurn_0044f4b6:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f4b8:
        FCOM dword ptr [esp + 0x40]
    AdvanceAIHandbrakeTurn_0044f4bc:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f4be:
        SAHF
    AdvanceAIHandbrakeTurn_0044f4bf:
        JB AdvanceAIHandbrakeTurn_0044f4c9
    AdvanceAIHandbrakeTurn_0044f4c1:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f4c3:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f4c5:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f4c7:
        JMP AdvanceAIHandbrakeTurn_0044f4e9
    AdvanceAIHandbrakeTurn_0044f4c9:
        FST dword ptr [esp + 0x40]
    AdvanceAIHandbrakeTurn_0044f4cd:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f4cf:
        FMUL dword ptr [esp + 0x30]
    AdvanceAIHandbrakeTurn_0044f4d3:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f4d5:
        FMUL dword ptr [esp + 0x1c]
    AdvanceAIHandbrakeTurn_0044f4d9:
        FADDP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044f4db:
        FPATAN
    AdvanceAIHandbrakeTurn_0044f4dd:
        FSTP dword ptr [esp + 0x24]
    AdvanceAIHandbrakeTurn_0044f4e1:
        FLD dword ptr [esp + 0x3c]
    AdvanceAIHandbrakeTurn_0044f4e5:
        FSTP dword ptr [esp + 0x28]
    AdvanceAIHandbrakeTurn_0044f4e9:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f4ed:
        FADD dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f4f1:
        FST dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f4f5:
        FCOMP dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044f4f9:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f4fb:
        SAHF
    AdvanceAIHandbrakeTurn_0044f4fc:
        JB AdvanceAIHandbrakeTurn_0044f3f5
    AdvanceAIHandbrakeTurn_0044f502:
        FLD dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044f506:
        FLD dword ptr [esp + 0x28]
    AdvanceAIHandbrakeTurn_0044f50a:
        FLD dword ptr [esp + 0x24]
    AdvanceAIHandbrakeTurn_0044f50e:
        FCOMP st(2)
    AdvanceAIHandbrakeTurn_0044f510:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f512:
        SAHF
    AdvanceAIHandbrakeTurn_0044f513:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f515:
        JAE AdvanceAIHandbrakeTurn_0044f51d
    AdvanceAIHandbrakeTurn_0044f517:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f519:
        FCHS
    AdvanceAIHandbrakeTurn_0044f51b:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f51d:
        MOV edx, dword ptr [esi + 0x40]
    AdvanceAIHandbrakeTurn_0044f520:
        MOV eax, dword ptr [esi + 0x38]
    AdvanceAIHandbrakeTurn_0044f523:
        MOV edi, dword ptr [esi + 0x40]
    AdvanceAIHandbrakeTurn_0044f526:
        FLD dword ptr [esi + 0x44]
    AdvanceAIHandbrakeTurn_0044f529:
        MOV ebx, dword ptr [esi + 0x38]
    AdvanceAIHandbrakeTurn_0044f52c:
        FSUB dword ptr [eax + edx*4]
    AdvanceAIHandbrakeTurn_0044f52f:
        FADD st(0), st(2)
    AdvanceAIHandbrakeTurn_0044f531:
        FSTP dword ptr [esi + 0x44]
    AdvanceAIHandbrakeTurn_0044f534:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f536:
        FSTP dword ptr [ebx + edi*4]
    AdvanceAIHandbrakeTurn_0044f539:
        MOV eax, dword ptr [esi + 0x40]
    AdvanceAIHandbrakeTurn_0044f53c:
        INC eax
    AdvanceAIHandbrakeTurn_0044f53d:
        MOV edx, dword ptr [esi + 0x3c]
    AdvanceAIHandbrakeTurn_0044f540:
        MOV dword ptr [esi + 0x40], eax
    AdvanceAIHandbrakeTurn_0044f543:
        CMP eax, edx
    AdvanceAIHandbrakeTurn_0044f545:
        JL AdvanceAIHandbrakeTurn_0044f551
    AdvanceAIHandbrakeTurn_0044f547:
        MOV dword ptr [esi + 0x40], 0
    AdvanceAIHandbrakeTurn_0044f54e:
        MOV edx, dword ptr [esi + 0x3c]
    AdvanceAIHandbrakeTurn_0044f551:
        MOV dword ptr [esp], edx
    AdvanceAIHandbrakeTurn_0044f554:
        MOV ebx, dword ptr [ebp + 0x178]
    AdvanceAIHandbrakeTurn_0044f55a:
        MOV edx, dword ptr [esi + 0x50]
    AdvanceAIHandbrakeTurn_0044f55d:
        FILD dword ptr [esp]
    AdvanceAIHandbrakeTurn_0044f560:
        MOV eax, dword ptr [esi + 0x48]
    AdvanceAIHandbrakeTurn_0044f563:
        MOV edi, dword ptr [esi + 0x48]
    AdvanceAIHandbrakeTurn_0044f566:
        FDIVR dword ptr [esi + 0x44]
    AdvanceAIHandbrakeTurn_0044f569:
        FST dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f56d:
        FLD dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f571:
        FMULP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f573:
        FSTP dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f577:
        FLD dword ptr [esi + 0x54]
    AdvanceAIHandbrakeTurn_0044f57a:
        FSUB dword ptr [eax + edx*4]
    AdvanceAIHandbrakeTurn_0044f57d:
        MOV eax, dword ptr [esi + 0x50]
    AdvanceAIHandbrakeTurn_0044f580:
        FADD dword ptr [ebp + 0x178]
    AdvanceAIHandbrakeTurn_0044f586:
        FSTP dword ptr [esi + 0x54]
    AdvanceAIHandbrakeTurn_0044f589:
        MOV dword ptr [edi + eax*4], ebx
    AdvanceAIHandbrakeTurn_0044f58c:
        MOV eax, dword ptr [esi + 0x50]
    AdvanceAIHandbrakeTurn_0044f58f:
        INC eax
    AdvanceAIHandbrakeTurn_0044f590:
        MOV dword ptr [esi + 0x50], eax
    AdvanceAIHandbrakeTurn_0044f593:
        MOV edx, dword ptr [esi + 0x4c]
    AdvanceAIHandbrakeTurn_0044f596:
        CMP eax, edx
    AdvanceAIHandbrakeTurn_0044f598:
        JL AdvanceAIHandbrakeTurn_0044f5a4
    AdvanceAIHandbrakeTurn_0044f59a:
        MOV dword ptr [esi + 0x50], 0
    AdvanceAIHandbrakeTurn_0044f5a1:
        MOV edx, dword ptr [esi + 0x4c]
    AdvanceAIHandbrakeTurn_0044f5a4:
        MOV dword ptr [esp + 8], edx
    AdvanceAIHandbrakeTurn_0044f5a8:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f5aa:
        FILD dword ptr [esp + 8]
    AdvanceAIHandbrakeTurn_0044f5ae:
        FDIVR dword ptr [esi + 0x54]
    AdvanceAIHandbrakeTurn_0044f5b1:
        FLD dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f5b5:
        FABS
    AdvanceAIHandbrakeTurn_0044f5b7:
        FCOMP dword ptr [aibehaviorLiteral_008fa108]
    AdvanceAIHandbrakeTurn_0044f5bd:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f5bf:
        SAHF
    AdvanceAIHandbrakeTurn_0044f5c0:
        JB AdvanceAIHandbrakeTurn_0044f5f0
    AdvanceAIHandbrakeTurn_0044f5c2:
        FDIV dword ptr [esp + 0x18]
    AdvanceAIHandbrakeTurn_0044f5c6:
        FLD dword ptr [esi + 8]
    AdvanceAIHandbrakeTurn_0044f5c9:
        FCOM st(2)
    AdvanceAIHandbrakeTurn_0044f5cb:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f5cd:
        SAHF
    AdvanceAIHandbrakeTurn_0044f5ce:
        JE AdvanceAIHandbrakeTurn_0044f80c
    AdvanceAIHandbrakeTurn_0044f5d4:
        FLD dword ptr [esi + 0x6c]
    AdvanceAIHandbrakeTurn_0044f5d7:
        XOR ebx, ebx
    AdvanceAIHandbrakeTurn_0044f5d9:
        FCOMP st(2)
    AdvanceAIHandbrakeTurn_0044f5db:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f5dd:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f5df:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f5e1:
        SAHF
    AdvanceAIHandbrakeTurn_0044f5e2:
        MOV edx, 1
    AdvanceAIHandbrakeTurn_0044f5e7:
        JA AdvanceAIHandbrakeTurn_0044f5eb
    AdvanceAIHandbrakeTurn_0044f5e9:
        MOV edx, ebx
    AdvanceAIHandbrakeTurn_0044f5eb:
        MOVZX edx, dl
    AdvanceAIHandbrakeTurn_0044f5ee:
        JMP AdvanceAIHandbrakeTurn_0044f5f5
    AdvanceAIHandbrakeTurn_0044f5f0:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f5f2:
        FLD dword ptr [esi + 8]
    AdvanceAIHandbrakeTurn_0044f5f5:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f5f7:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f5f9:
        SAHF
    AdvanceAIHandbrakeTurn_0044f5fa:
        JE AdvanceAIHandbrakeTurn_0044f87a
    AdvanceAIHandbrakeTurn_0044f600:
        FLD dword ptr [esi + 0x7c]
    AdvanceAIHandbrakeTurn_0044f603:
        XOR edi, edi
    AdvanceAIHandbrakeTurn_0044f605:
        MOV ebx, 1
    AdvanceAIHandbrakeTurn_0044f60a:
        FLD dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f60e:
        FCOMPP
    AdvanceAIHandbrakeTurn_0044f610:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f612:
        SAHF
    AdvanceAIHandbrakeTurn_0044f613:
        JA AdvanceAIHandbrakeTurn_0044f617
    AdvanceAIHandbrakeTurn_0044f615:
        MOV ebx, edi
    AdvanceAIHandbrakeTurn_0044f617:
        MOVZX ebx, bl
    AdvanceAIHandbrakeTurn_0044f61a:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f61c:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f61e:
        FLD dword ptr [ebp + 0x168]
    AdvanceAIHandbrakeTurn_0044f624:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f626:
        SAHF
    AdvanceAIHandbrakeTurn_0044f627:
        FLD dword ptr [ebp + 0x16c]
    AdvanceAIHandbrakeTurn_0044f62d:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f62f:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f631:
        FLD dword ptr [ebp + 0x170]
    AdvanceAIHandbrakeTurn_0044f637:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044f639:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f63b:
        FSQRT
    AdvanceAIHandbrakeTurn_0044f63d:
        JE AdvanceAIHandbrakeTurn_0044f872
    AdvanceAIHandbrakeTurn_0044f643:
        FLD dword ptr [esi + 0x74]
    AdvanceAIHandbrakeTurn_0044f646:
        XOR ecx, ecx
    AdvanceAIHandbrakeTurn_0044f648:
        FCOMPP
    AdvanceAIHandbrakeTurn_0044f64a:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f64c:
        SAHF
    AdvanceAIHandbrakeTurn_0044f64d:
        MOV edi, 1
    AdvanceAIHandbrakeTurn_0044f652:
        MOV ebp, 1
    AdvanceAIHandbrakeTurn_0044f657:
        JB AdvanceAIHandbrakeTurn_0044f65b
    AdvanceAIHandbrakeTurn_0044f659:
        MOV edi, ecx
    AdvanceAIHandbrakeTurn_0044f65b:
        AND edi, 0xff
    AdvanceAIHandbrakeTurn_0044f661:
        FLD dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f664:
        FCOM dword ptr [esi + 0x80]
    AdvanceAIHandbrakeTurn_0044f66a:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f66c:
        SAHF
    AdvanceAIHandbrakeTurn_0044f66d:
        JB AdvanceAIHandbrakeTurn_0044f671
    AdvanceAIHandbrakeTurn_0044f66f:
        MOV ebp, ecx
    AdvanceAIHandbrakeTurn_0044f671:
        AND ebp, 0xff
    AdvanceAIHandbrakeTurn_0044f677:
        TEST edx, edx
    AdvanceAIHandbrakeTurn_0044f679:
        JE AdvanceAIHandbrakeTurn_0044f757
    AdvanceAIHandbrakeTurn_0044f67f:
        TEST ebp, ebp
    AdvanceAIHandbrakeTurn_0044f681:
        JE AdvanceAIHandbrakeTurn_0044f757
    AdvanceAIHandbrakeTurn_0044f687:
        TEST edi, edi
    AdvanceAIHandbrakeTurn_0044f689:
        JE AdvanceAIHandbrakeTurn_0044f6c4
    AdvanceAIHandbrakeTurn_0044f68b:
        TEST ebx, ebx
    AdvanceAIHandbrakeTurn_0044f68d:
        JE AdvanceAIHandbrakeTurn_0044f6c4
    AdvanceAIHandbrakeTurn_0044f68f:
        MOVZX eax, byte ptr [esi + 0x98]
    AdvanceAIHandbrakeTurn_0044f696:
        TEST eax, eax
    AdvanceAIHandbrakeTurn_0044f698:
        JE AdvanceAIHandbrakeTurn_0044f6a9
    AdvanceAIHandbrakeTurn_0044f69a:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f69c:
        FCOMP st(2)
    AdvanceAIHandbrakeTurn_0044f69e:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f6a0:
        SAHF
    AdvanceAIHandbrakeTurn_0044f6a1:
        JE AdvanceAIHandbrakeTurn_0044f814
    AdvanceAIHandbrakeTurn_0044f6a7:
        JMP AdvanceAIHandbrakeTurn_0044f6ab
    AdvanceAIHandbrakeTurn_0044f6a9:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f6ab:
        FLD dword ptr [aibehaviorLiteral_008fa0fc]
    AdvanceAIHandbrakeTurn_0044f6b1:
        MOV dword ptr [esi + 8], 0x3f800000
    AdvanceAIHandbrakeTurn_0044f6b8:
        FLD dword ptr [esp + 0x24]
    AdvanceAIHandbrakeTurn_0044f6bc:
        FSTP dword ptr [esi + 0x10]
    AdvanceAIHandbrakeTurn_0044f6bf:
        JMP AdvanceAIHandbrakeTurn_0044f7e5
    AdvanceAIHandbrakeTurn_0044f6c4:
        MOVZX eax, byte ptr [esi + 0x98]
    AdvanceAIHandbrakeTurn_0044f6cb:
        TEST eax, eax
    AdvanceAIHandbrakeTurn_0044f6cd:
        JE AdvanceAIHandbrakeTurn_0044f747
    AdvanceAIHandbrakeTurn_0044f6cf:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f6d1:
        FCOMP st(2)
    AdvanceAIHandbrakeTurn_0044f6d3:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f6d5:
        SAHF
    AdvanceAIHandbrakeTurn_0044f6d6:
        JE AdvanceAIHandbrakeTurn_0044f749
    AdvanceAIHandbrakeTurn_0044f6d8:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f6da:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f6dc:
        MOV eax, 0xff
    AdvanceAIHandbrakeTurn_0044f6e1:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f6e3:
        TEST edi, edi
    AdvanceAIHandbrakeTurn_0044f6e5:
        MOV byte ptr [esp + 0xab], al
    AdvanceAIHandbrakeTurn_0044f6ec:
        MOV byte ptr [esp + 0xaa], al
    AdvanceAIHandbrakeTurn_0044f6f3:
        MOV byte ptr [esp + 0xa9], dl
    AdvanceAIHandbrakeTurn_0044f6fa:
        MOV byte ptr [esp + 0xa8], dl
    AdvanceAIHandbrakeTurn_0044f701:
        JNE AdvanceAIHandbrakeTurn_0044f718
    AdvanceAIHandbrakeTurn_0044f703:
        PUSH dword ptr [esp + 0xa8]
    AdvanceAIHandbrakeTurn_0044f70a:
        MOV ecx, OFFSET aibehaviorString_009c5710
    AdvanceAIHandbrakeTurn_0044f70f:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f711:
        PUSH 0
    AdvanceAIHandbrakeTurn_0044f713:
        CALL aiAddDebugText
    AdvanceAIHandbrakeTurn_0044f718:
        TEST ebx, ebx
    AdvanceAIHandbrakeTurn_0044f71a:
        JE AdvanceAIHandbrakeTurn_0044f727
    AdvanceAIHandbrakeTurn_0044f71c:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f722:
        FLD dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f725:
        JMP AdvanceAIHandbrakeTurn_0044f749
    AdvanceAIHandbrakeTurn_0044f727:
        PUSH dword ptr [esp + 0xa8]
    AdvanceAIHandbrakeTurn_0044f72e:
        MOV ecx, OFFSET aibehaviorString_009c5720
    AdvanceAIHandbrakeTurn_0044f733:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f735:
        PUSH 0
    AdvanceAIHandbrakeTurn_0044f737:
        CALL aiAddDebugText
    AdvanceAIHandbrakeTurn_0044f73c:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f742:
        FLD dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f745:
        JMP AdvanceAIHandbrakeTurn_0044f749
    AdvanceAIHandbrakeTurn_0044f747:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f749:
        FLD st(1)
    AdvanceAIHandbrakeTurn_0044f74b:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f74d:
        FST dword ptr [esi + 8]
    AdvanceAIHandbrakeTurn_0044f750:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f752:
        JMP AdvanceAIHandbrakeTurn_0044f7e5
    AdvanceAIHandbrakeTurn_0044f757:
        MOVZX eax, byte ptr [esi + 0x98]
    AdvanceAIHandbrakeTurn_0044f75e:
        TEST eax, eax
    AdvanceAIHandbrakeTurn_0044f760:
        JE AdvanceAIHandbrakeTurn_0044f7da
    AdvanceAIHandbrakeTurn_0044f762:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f764:
        FCOMP st(2)
    AdvanceAIHandbrakeTurn_0044f766:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f768:
        SAHF
    AdvanceAIHandbrakeTurn_0044f769:
        JE AdvanceAIHandbrakeTurn_0044f7dc
    AdvanceAIHandbrakeTurn_0044f76b:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f76d:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f76f:
        MOV eax, 0xff
    AdvanceAIHandbrakeTurn_0044f774:
        XOR ebx, ebx
    AdvanceAIHandbrakeTurn_0044f776:
        TEST edx, edx
    AdvanceAIHandbrakeTurn_0044f778:
        MOV byte ptr [esp + 0xab], al
    AdvanceAIHandbrakeTurn_0044f77f:
        MOV byte ptr [esp + 0xaa], al
    AdvanceAIHandbrakeTurn_0044f786:
        MOV byte ptr [esp + 0xa9], bl
    AdvanceAIHandbrakeTurn_0044f78d:
        MOV byte ptr [esp + 0xa8], bl
    AdvanceAIHandbrakeTurn_0044f794:
        JNE AdvanceAIHandbrakeTurn_0044f7ab
    AdvanceAIHandbrakeTurn_0044f796:
        PUSH dword ptr [esp + 0xa8]
    AdvanceAIHandbrakeTurn_0044f79d:
        MOV ecx, OFFSET aibehaviorString_009c56ec
    AdvanceAIHandbrakeTurn_0044f7a2:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f7a4:
        PUSH 0
    AdvanceAIHandbrakeTurn_0044f7a6:
        CALL aiAddDebugText
    AdvanceAIHandbrakeTurn_0044f7ab:
        TEST ebp, ebp
    AdvanceAIHandbrakeTurn_0044f7ad:
        JE AdvanceAIHandbrakeTurn_0044f7ba
    AdvanceAIHandbrakeTurn_0044f7af:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f7b5:
        FLD dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f7b8:
        JMP AdvanceAIHandbrakeTurn_0044f7dc
    AdvanceAIHandbrakeTurn_0044f7ba:
        PUSH dword ptr [esp + 0xa8]
    AdvanceAIHandbrakeTurn_0044f7c1:
        MOV ecx, OFFSET aibehaviorString_009c56f8
    AdvanceAIHandbrakeTurn_0044f7c6:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f7c8:
        PUSH 0
    AdvanceAIHandbrakeTurn_0044f7ca:
        CALL aiAddDebugText
    AdvanceAIHandbrakeTurn_0044f7cf:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f7d5:
        FLD dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f7d8:
        JMP AdvanceAIHandbrakeTurn_0044f7dc
    AdvanceAIHandbrakeTurn_0044f7da:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f7dc:
        FLD st(1)
    AdvanceAIHandbrakeTurn_0044f7de:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f7e0:
        FST dword ptr [esi + 8]
    AdvanceAIHandbrakeTurn_0044f7e3:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044f7e5:
        FCOMP st(2)
    AdvanceAIHandbrakeTurn_0044f7e7:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f7e9:
        SAHF
    AdvanceAIHandbrakeTurn_0044f7ea:
        JE AdvanceAIHandbrakeTurn_0044f85d
    AdvanceAIHandbrakeTurn_0044f7ec:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f7ee:
        FADD dword ptr [esp + 0xc0]
    AdvanceAIHandbrakeTurn_0044f7f5:
        FSTP dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f7f8:
        FLD dword ptr [esp + 0x44]
    AdvanceAIHandbrakeTurn_0044f7fc:
        FSTP dword ptr [esi + 0xc]
    AdvanceAIHandbrakeTurn_0044f7ff:
        ADD esp, 0xac
    AdvanceAIHandbrakeTurn_0044f805:
        POP ebx
    AdvanceAIHandbrakeTurn_0044f806:
        POP ebp
    AdvanceAIHandbrakeTurn_0044f807:
        POP esi
    AdvanceAIHandbrakeTurn_0044f808:
        POP edi
    AdvanceAIHandbrakeTurn_0044f809:
        RET 4
    AdvanceAIHandbrakeTurn_0044f80c:
        FLD dword ptr [esi + 0x68]
    AdvanceAIHandbrakeTurn_0044f80f:
        JMP AdvanceAIHandbrakeTurn_0044f5d7
    AdvanceAIHandbrakeTurn_0044f814:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f816:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f818:
        MOV eax, 0xff
    AdvanceAIHandbrakeTurn_0044f81d:
        XOR ebx, ebx
    AdvanceAIHandbrakeTurn_0044f81f:
        MOV ecx, OFFSET aibehaviorString_009c5704
    AdvanceAIHandbrakeTurn_0044f824:
        MOV byte ptr [esp + 0xab], al
    AdvanceAIHandbrakeTurn_0044f82b:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f82d:
        MOV byte ptr [esp + 0xaa], al
    AdvanceAIHandbrakeTurn_0044f834:
        MOV byte ptr [esp + 0xa9], bl
    AdvanceAIHandbrakeTurn_0044f83b:
        MOV byte ptr [esp + 0xa8], bl
    AdvanceAIHandbrakeTurn_0044f842:
        PUSH dword ptr [esp + 0xa8]
    AdvanceAIHandbrakeTurn_0044f849:
        PUSH ebx
    AdvanceAIHandbrakeTurn_0044f84a:
        CALL aiAddDebugText
    AdvanceAIHandbrakeTurn_0044f84f:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f855:
        FLD dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f858:
        JMP AdvanceAIHandbrakeTurn_0044f6ab
    AdvanceAIHandbrakeTurn_0044f85d:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f85f:
        FST dword ptr [esi + 4]
    AdvanceAIHandbrakeTurn_0044f862:
        FSTP dword ptr [esi + 0xc]
    AdvanceAIHandbrakeTurn_0044f865:
        ADD esp, 0xac
    AdvanceAIHandbrakeTurn_0044f86b:
        POP ebx
    AdvanceAIHandbrakeTurn_0044f86c:
        POP ebp
    AdvanceAIHandbrakeTurn_0044f86d:
        POP esi
    AdvanceAIHandbrakeTurn_0044f86e:
        POP edi
    AdvanceAIHandbrakeTurn_0044f86f:
        RET 4
    AdvanceAIHandbrakeTurn_0044f872:
        FLD dword ptr [esi + 0x70]
    AdvanceAIHandbrakeTurn_0044f875:
        JMP AdvanceAIHandbrakeTurn_0044f646
    AdvanceAIHandbrakeTurn_0044f87a:
        FLD dword ptr [esi + 0x78]
    AdvanceAIHandbrakeTurn_0044f87d:
        JMP AdvanceAIHandbrakeTurn_0044f603
    AdvanceAIHandbrakeTurn_0044f882:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f884:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f886:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f888:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f88e:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044f894:
        JMP AdvanceAIHandbrakeTurn_0044f4a6
    AdvanceAIHandbrakeTurn_0044f899:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f89d:
        MOVZX edx, byte ptr [ebx + 0x14]
    AdvanceAIHandbrakeTurn_0044f8a1:
        TEST edx, edx
    AdvanceAIHandbrakeTurn_0044f8a3:
        JE AdvanceAIHandbrakeTurn_0044f8e1
    AdvanceAIHandbrakeTurn_0044f8a5:
        FLD dword ptr [ebx]
    AdvanceAIHandbrakeTurn_0044f8a7:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f8ab:
        FCOMP st(1)
    AdvanceAIHandbrakeTurn_0044f8ad:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f8af:
        SAHF
    AdvanceAIHandbrakeTurn_0044f8b0:
        JBE AdvanceAIHandbrakeTurn_0044f8bb
    AdvanceAIHandbrakeTurn_0044f8b2:
        FSUB st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f8b4:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f8b6:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f8b8:
        SAHF
    AdvanceAIHandbrakeTurn_0044f8b9:
        JB AdvanceAIHandbrakeTurn_0044f8b2
    AdvanceAIHandbrakeTurn_0044f8bb:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f8bd:
        FCOM dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044f8c1:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f8c3:
        SAHF
    AdvanceAIHandbrakeTurn_0044f8c4:
        JAE AdvanceAIHandbrakeTurn_0044fc3e
    AdvanceAIHandbrakeTurn_0044f8ca:
        FLD dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044f8ce:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f8d0:
        FADD st(0), st(2)
    AdvanceAIHandbrakeTurn_0044f8d2:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f8d4:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f8d6:
        SAHF
    AdvanceAIHandbrakeTurn_0044f8d7:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f8d9:
        JB AdvanceAIHandbrakeTurn_0044f8ce
    AdvanceAIHandbrakeTurn_0044f8db:
        FSTP st(2)
    AdvanceAIHandbrakeTurn_0044f8dd:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f8df:
        JMP AdvanceAIHandbrakeTurn_0044f90f
    AdvanceAIHandbrakeTurn_0044f8e1:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f8e3:
        FLD dword ptr [ebx]
    AdvanceAIHandbrakeTurn_0044f8e5:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f8e9:
        FCOMP st(1)
    AdvanceAIHandbrakeTurn_0044f8eb:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f8ed:
        SAHF
    AdvanceAIHandbrakeTurn_0044f8ee:
        JBE AdvanceAIHandbrakeTurn_0044f8fa
    AdvanceAIHandbrakeTurn_0044f8f0:
        FLD dword ptr [aibehaviorLiteral_008fa0f8]
    AdvanceAIHandbrakeTurn_0044f8f6:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f8f8:
        JMP AdvanceAIHandbrakeTurn_0044f90f
    AdvanceAIHandbrakeTurn_0044f8fa:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f8fc:
        FLD dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044f900:
        FLD dword ptr [esp + 0x4c]
    AdvanceAIHandbrakeTurn_0044f904:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f906:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f908:
        SAHF
    AdvanceAIHandbrakeTurn_0044f909:
        JB AdvanceAIHandbrakeTurn_0044f90d
    AdvanceAIHandbrakeTurn_0044f90b:
        FST st(1)
    AdvanceAIHandbrakeTurn_0044f90d:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f90f:
        XOR edx, edx
    AdvanceAIHandbrakeTurn_0044f911:
        MOV dword ptr [esp + 0x34], edx
    AdvanceAIHandbrakeTurn_0044f915:
        MOV edx, dword ptr [ebx + 8]
    AdvanceAIHandbrakeTurn_0044f918:
        MOV edi, edx
    AdvanceAIHandbrakeTurn_0044f91a:
        DEC edi
    AdvanceAIHandbrakeTurn_0044f91b:
        JNE AdvanceAIHandbrakeTurn_0044f922
    AdvanceAIHandbrakeTurn_0044f91d:
        MOV ecx, dword ptr [ebx + 0xc]
    AdvanceAIHandbrakeTurn_0044f920:
        JMP AdvanceAIHandbrakeTurn_0044f92d
    AdvanceAIHandbrakeTurn_0044f922:
        MOV ecx, dword ptr [ebx + 0xc]
    AdvanceAIHandbrakeTurn_0044f925:
        FCOM dword ptr [ecx + 4]
    AdvanceAIHandbrakeTurn_0044f928:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f92a:
        SAHF
    AdvanceAIHandbrakeTurn_0044f92b:
        JA AdvanceAIHandbrakeTurn_0044f93d
    AdvanceAIHandbrakeTurn_0044f92d:
        FDIV dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044f92f:
        XOR edi, edi
    AdvanceAIHandbrakeTurn_0044f931:
        FSTP dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044f938:
        JMP AdvanceAIHandbrakeTurn_0044f9fc
    AdvanceAIHandbrakeTurn_0044f93d:
        LEA eax, [edx + edx - 2]
    AdvanceAIHandbrakeTurn_0044f941:
        ADD eax, eax
    AdvanceAIHandbrakeTurn_0044f943:
        ADD eax, eax
    AdvanceAIHandbrakeTurn_0044f945:
        SUB eax, edi
    AdvanceAIHandbrakeTurn_0044f947:
        FLD dword ptr [ecx + eax*8 - 0x34]
    AdvanceAIHandbrakeTurn_0044f94b:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f94d:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f94f:
        SAHF
    AdvanceAIHandbrakeTurn_0044f950:
        JBE AdvanceAIHandbrakeTurn_0044f9e6
    AdvanceAIHandbrakeTurn_0044f956:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f958:
        TEST edi, edi
    AdvanceAIHandbrakeTurn_0044f95a:
        JL AdvanceAIHandbrakeTurn_0044f9c7
    AdvanceAIHandbrakeTurn_0044f95c:
        MOV dword ptr [esp + 0x10], ebp
    AdvanceAIHandbrakeTurn_0044f960:
        MOV dword ptr [esp + 0x14], esi
    AdvanceAIHandbrakeTurn_0044f964:
        MOV esi, dword ptr [esp + 0x34]
    AdvanceAIHandbrakeTurn_0044f968:
        LEA ebp, [edi + esi]
    AdvanceAIHandbrakeTurn_0044f96b:
        MOV edx, ebp
    AdvanceAIHandbrakeTurn_0044f96d:
        SHR edx, 0x1f
    AdvanceAIHandbrakeTurn_0044f970:
        ADD ebp, edx
    AdvanceAIHandbrakeTurn_0044f972:
        SAR ebp, 1
    AdvanceAIHandbrakeTurn_0044f974:
        LEA edx, [ebp + ebp]
    AdvanceAIHandbrakeTurn_0044f978:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f97a:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f97c:
        SUB edx, ebp
    AdvanceAIHandbrakeTurn_0044f97e:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f980:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f982:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f984:
        ADD edx, ecx
    AdvanceAIHandbrakeTurn_0044f986:
        CMP ebp, esi
    AdvanceAIHandbrakeTurn_0044f988:
        FLD dword ptr [edx + 4]
    AdvanceAIHandbrakeTurn_0044f98b:
        JE AdvanceAIHandbrakeTurn_0044fbbc
    AdvanceAIHandbrakeTurn_0044f991:
        FCOM st(1)
    AdvanceAIHandbrakeTurn_0044f993:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f995:
        SAHF
    AdvanceAIHandbrakeTurn_0044f996:
        JAE AdvanceAIHandbrakeTurn_0044f99e
    AdvanceAIHandbrakeTurn_0044f998:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044f99a:
        MOV esi, ebp
    AdvanceAIHandbrakeTurn_0044f99c:
        JMP AdvanceAIHandbrakeTurn_0044f9bb
    AdvanceAIHandbrakeTurn_0044f99e:
        LEA edi, [ebp + ebp]
    AdvanceAIHandbrakeTurn_0044f9a2:
        ADD edi, edi
    AdvanceAIHandbrakeTurn_0044f9a4:
        ADD edi, edi
    AdvanceAIHandbrakeTurn_0044f9a6:
        SUB edi, ebp
    AdvanceAIHandbrakeTurn_0044f9a8:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044f9aa:
        FCOM dword ptr [ecx + edi*8 - 0x34]
    AdvanceAIHandbrakeTurn_0044f9ae:
        FNSTSW ax
    AdvanceAIHandbrakeTurn_0044f9b0:
        SAHF
    AdvanceAIHandbrakeTurn_0044f9b1:
        JAE AdvanceAIHandbrakeTurn_0044fb9c
    AdvanceAIHandbrakeTurn_0044f9b7:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044f9b9:
        MOV edi, ebp
    AdvanceAIHandbrakeTurn_0044f9bb:
        CMP esi, edi
    AdvanceAIHandbrakeTurn_0044f9bd:
        JLE AdvanceAIHandbrakeTurn_0044f968
    AdvanceAIHandbrakeTurn_0044f9bf:
        MOV ebp, dword ptr [esp + 0x10]
    AdvanceAIHandbrakeTurn_0044f9c3:
        MOV esi, dword ptr [esp + 0x14]
    AdvanceAIHandbrakeTurn_0044f9c7:
        LEA edx, [edi + edi]
    AdvanceAIHandbrakeTurn_0044f9ca:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f9cc:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f9ce:
        SUB edx, edi
    AdvanceAIHandbrakeTurn_0044f9d0:
        FSUB dword ptr [ecx + edx*8 + 4]
    AdvanceAIHandbrakeTurn_0044f9d4:
        FDIV dword ptr [ecx + edx*8]
    AdvanceAIHandbrakeTurn_0044f9d7:
        FADD dword ptr [aibehaviorLiteral_008fa0fc]
    AdvanceAIHandbrakeTurn_0044f9dd:
        FSTP dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044f9e4:
        JMP AdvanceAIHandbrakeTurn_0044f9fc
    AdvanceAIHandbrakeTurn_0044f9e6:
        LEA edx, [edx + edx - 2]
    AdvanceAIHandbrakeTurn_0044f9ea:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f9ec:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044f9ee:
        SUB edx, edi
    AdvanceAIHandbrakeTurn_0044f9f0:
        FSUBP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044f9f2:
        FDIV dword ptr [ecx + edx*8]
    AdvanceAIHandbrakeTurn_0044f9f5:
        FSTP dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044f9fc:
        LEA edx, [edi + edi]
    AdvanceAIHandbrakeTurn_0044f9ff:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044fa01:
        ADD edx, edx
    AdvanceAIHandbrakeTurn_0044fa03:
        SUB edx, edi
    AdvanceAIHandbrakeTurn_0044fa05:
        MOV edi, dword ptr [ebx + 0xc]
    AdvanceAIHandbrakeTurn_0044fa08:
        FLD dword ptr [edi + edx*8 + 0x2c]
    AdvanceAIHandbrakeTurn_0044fa0c:
        FMUL dword ptr [aibehaviorLiteral_008fa100]
    AdvanceAIHandbrakeTurn_0044fa12:
        FLD dword ptr [edi + edx*8 + 0x30]
    AdvanceAIHandbrakeTurn_0044fa16:
        FMUL dword ptr [aibehaviorLiteral_008fa100]
    AdvanceAIHandbrakeTurn_0044fa1c:
        FLD dword ptr [edi + edx*8 + 0x34]
    AdvanceAIHandbrakeTurn_0044fa20:
        FMUL dword ptr [aibehaviorLiteral_008fa100]
    AdvanceAIHandbrakeTurn_0044fa26:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044fa28:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fa2f:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fa31:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fa38:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044fa3a:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fa41:
        FLD dword ptr [edi + edx*8 + 0x20]
    AdvanceAIHandbrakeTurn_0044fa45:
        FMUL dword ptr [aibehaviorLiteral_008fa0f4]
    AdvanceAIHandbrakeTurn_0044fa4b:
        FADDP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044fa4d:
        FLD dword ptr [edi + edx*8 + 0x24]
    AdvanceAIHandbrakeTurn_0044fa51:
        FMUL dword ptr [aibehaviorLiteral_008fa0f4]
    AdvanceAIHandbrakeTurn_0044fa57:
        FLD dword ptr [edi + edx*8 + 0x28]
    AdvanceAIHandbrakeTurn_0044fa5b:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fa5d:
        FADDP st(4), st(0)
    AdvanceAIHandbrakeTurn_0044fa5f:
        FMUL dword ptr [aibehaviorLiteral_008fa0f4]
    AdvanceAIHandbrakeTurn_0044fa65:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fa67:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fa69:
        FSTP dword ptr [esp + 0x74]
    AdvanceAIHandbrakeTurn_0044fa6d:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fa6f:
        FSTP dword ptr [esp + 0x78]
    AdvanceAIHandbrakeTurn_0044fa73:
        FSTP dword ptr [esp + 0x7c]
    AdvanceAIHandbrakeTurn_0044fa77:
        FLD dword ptr [edi + edx*8 + 0x2c]
    AdvanceAIHandbrakeTurn_0044fa7b:
        FMUL dword ptr [aibehaviorLiteral_008fa104]
    AdvanceAIHandbrakeTurn_0044fa81:
        FLD dword ptr [edi + edx*8 + 0x34]
    AdvanceAIHandbrakeTurn_0044fa85:
        FMUL dword ptr [aibehaviorLiteral_008fa104]
    AdvanceAIHandbrakeTurn_0044fa8b:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fa8d:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fa94:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fa96:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fa9d:
        FLD dword ptr [edi + edx*8 + 0x20]
    AdvanceAIHandbrakeTurn_0044faa1:
        FMUL dword ptr [aibehaviorLiteral_008fa0f4]
    AdvanceAIHandbrakeTurn_0044faa7:
        FADDP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044faa9:
        FLD dword ptr [edi + edx*8 + 0x28]
    AdvanceAIHandbrakeTurn_0044faad:
        FMUL dword ptr [aibehaviorLiteral_008fa0f4]
    AdvanceAIHandbrakeTurn_0044fab3:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fab5:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fab7:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fabe:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fac0:
        FMUL dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fac7:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fac9:
        FADD dword ptr [edi + edx*8 + 0x14]
    AdvanceAIHandbrakeTurn_0044facd:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044facf:
        FADD dword ptr [edi + edx*8 + 0x1c]
    AdvanceAIHandbrakeTurn_0044fad3:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fad5:
        FSTP dword ptr [esp + 0x90]
    AdvanceAIHandbrakeTurn_0044fadc:
        FSTP dword ptr [esp + 0x98]
    AdvanceAIHandbrakeTurn_0044fae3:
        FLD dword ptr [esp + 0x38]
    AdvanceAIHandbrakeTurn_0044fae7:
        FST dword ptr [esp + 0x94]
    AdvanceAIHandbrakeTurn_0044faee:
        FLD st(0)
    AdvanceAIHandbrakeTurn_0044faf0:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044faf2:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044faf4:
        FST dword ptr [esp + 0x78]
    AdvanceAIHandbrakeTurn_0044faf8:
        FLD st(0)
    AdvanceAIHandbrakeTurn_0044fafa:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044fafc:
        FLD dword ptr [esp + 0x90]
    AdvanceAIHandbrakeTurn_0044fb03:
        FLD st(0)
    AdvanceAIHandbrakeTurn_0044fb05:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044fb07:
        FLD dword ptr [esp + 0x98]
    AdvanceAIHandbrakeTurn_0044fb0e:
        FXCH st(5)
    AdvanceAIHandbrakeTurn_0044fb10:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fb12:
        FLD st(4)
    AdvanceAIHandbrakeTurn_0044fb14:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044fb16:
        FADDP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fb18:
        FLD st(3)
    AdvanceAIHandbrakeTurn_0044fb1a:
        FLD dword ptr [esp + 0x7c]
    AdvanceAIHandbrakeTurn_0044fb1e:
        FMUL st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fb20:
        FXCH st(4)
    AdvanceAIHandbrakeTurn_0044fb22:
        FMUL st(0), st(6)
    AdvanceAIHandbrakeTurn_0044fb24:
        FSUBP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fb26:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044fb28:
        FMUL st(3), st(0)
    AdvanceAIHandbrakeTurn_0044fb2a:
        FMUL st(0), st(4)
    AdvanceAIHandbrakeTurn_0044fb2c:
        FLD dword ptr [esp + 0x74]
    AdvanceAIHandbrakeTurn_0044fb30:
        FMUL st(6), st(0)
    AdvanceAIHandbrakeTurn_0044fb32:
        FXCH st(4)
    AdvanceAIHandbrakeTurn_0044fb34:
        FSUBP st(6), st(0)
    AdvanceAIHandbrakeTurn_0044fb36:
        FXCH st(3)
    AdvanceAIHandbrakeTurn_0044fb38:
        FMULP st(4), st(0)
    AdvanceAIHandbrakeTurn_0044fb3a:
        FXCH st(3)
    AdvanceAIHandbrakeTurn_0044fb3c:
        FSUBP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044fb3e:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044fb40:
        FXCH st(3)
    AdvanceAIHandbrakeTurn_0044fb42:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044fb44:
        FADDP st(3), st(0)
    AdvanceAIHandbrakeTurn_0044fb46:
        FMUL st(0), st(0)
    AdvanceAIHandbrakeTurn_0044fb48:
        FADDP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044fb4a:
        FXCH st(1)
    AdvanceAIHandbrakeTurn_0044fb4c:
        FSQRT
    AdvanceAIHandbrakeTurn_0044fb4e:
        FLD st(1)
    AdvanceAIHandbrakeTurn_0044fb50:
        FSQRT
    AdvanceAIHandbrakeTurn_0044fb52:
        FMULP st(2), st(0)
    AdvanceAIHandbrakeTurn_0044fb54:
        FDIVRP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fb56:
        FSTP dword ptr [esp + 0x3c]
    AdvanceAIHandbrakeTurn_0044fb5a:
        MOV edx, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044fb5c:
        CALL dword ptr [edx + 0x30]
    AdvanceAIHandbrakeTurn_0044fb5f:
        ADD esp, -0x10
    AdvanceAIHandbrakeTurn_0044fb62:
        LEA edx, [esp + 0xac]
    AdvanceAIHandbrakeTurn_0044fb69:
        LEA edi, [esp + 0x78]
    AdvanceAIHandbrakeTurn_0044fb6d:
        FLD dword ptr [esp + 0x5c]
    AdvanceAIHandbrakeTurn_0044fb71:
        MOV ecx, dword ptr [esp + 0x30]
    AdvanceAIHandbrakeTurn_0044fb75:
        FSTP dword ptr [esp]
    AdvanceAIHandbrakeTurn_0044fb78:
        MOV dword ptr [esp + 4], edx
    AdvanceAIHandbrakeTurn_0044fb7c:
        MOV dword ptr [esp + 8], edi
    AdvanceAIHandbrakeTurn_0044fb80:
        MOV dword ptr [esp + 0xc], eax
    AdvanceAIHandbrakeTurn_0044fb84:
        CALL WriteGameRoadFrame
    AdvanceAIHandbrakeTurn_0044fb89:
        FLD dword ptr [esp + 0x9c]
    AdvanceAIHandbrakeTurn_0044fb90:
        FLD dword ptr [esp + 0xa4]
    AdvanceAIHandbrakeTurn_0044fb97:
        JMP AdvanceAIHandbrakeTurn_0044f46f
    AdvanceAIHandbrakeTurn_0044fb9c:
        MOV edi, ebp
    AdvanceAIHandbrakeTurn_0044fb9e:
        MOV ebp, dword ptr [esp + 0x10]
    AdvanceAIHandbrakeTurn_0044fba2:
        MOV esi, dword ptr [esp + 0x14]
    AdvanceAIHandbrakeTurn_0044fba6:
        FSUBRP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fba8:
        FDIV dword ptr [edx]
    AdvanceAIHandbrakeTurn_0044fbaa:
        FADD dword ptr [aibehaviorLiteral_008fa0fc]
    AdvanceAIHandbrakeTurn_0044fbb0:
        FSTP dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fbb7:
        JMP AdvanceAIHandbrakeTurn_0044f9fc
    AdvanceAIHandbrakeTurn_0044fbbc:
        MOV dword ptr [esp + 0x34], esi
    AdvanceAIHandbrakeTurn_0044fbc0:
        MOV ebp, dword ptr [esp + 0x10]
    AdvanceAIHandbrakeTurn_0044fbc4:
        MOV esi, dword ptr [esp + 0x14]
    AdvanceAIHandbrakeTurn_0044fbc8:
        FSUBP st(1), st(0)
    AdvanceAIHandbrakeTurn_0044fbca:
        MOV edi, dword ptr [esp + 0x34]
    AdvanceAIHandbrakeTurn_0044fbce:
        FDIV dword ptr [edx]
    AdvanceAIHandbrakeTurn_0044fbd0:
        FADD dword ptr [aibehaviorLiteral_008fa0fc]
    AdvanceAIHandbrakeTurn_0044fbd6:
        FSTP dword ptr [esp + 0x80]
    AdvanceAIHandbrakeTurn_0044fbdd:
        JMP AdvanceAIHandbrakeTurn_0044f9fc
    AdvanceAIHandbrakeTurn_0044fbe2:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044fbe4:
        FSTP st(2)
    AdvanceAIHandbrakeTurn_0044fbe6:
        FSTP st(0)
    AdvanceAIHandbrakeTurn_0044fbe8:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044fbee:
        FLD dword ptr [aibehaviorLiteral_008fa0e4]
    AdvanceAIHandbrakeTurn_0044fbf4:
        FXCH st(2)
    AdvanceAIHandbrakeTurn_0044fbf6:
        JMP AdvanceAIHandbrakeTurn_0044f3be
    AdvanceAIHandbrakeTurn_0044fbfb:
        MOV edx, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044fbfd:
        CALL dword ptr [edx + 0x34]
    AdvanceAIHandbrakeTurn_0044fc00:
        FSTP dword ptr [esp + 0x3c]
    AdvanceAIHandbrakeTurn_0044fc04:
        MOV ecx, dword ptr [esi]
    AdvanceAIHandbrakeTurn_0044fc06:
        MOV edx, dword ptr [ecx]
    AdvanceAIHandbrakeTurn_0044fc08:
        CALL dword ptr [edx + 0x30]
    AdvanceAIHandbrakeTurn_0044fc0b:
        ADD esp, -0xc
    AdvanceAIHandbrakeTurn_0044fc0e:
        LEA edx, [esp + 0x5c]
    AdvanceAIHandbrakeTurn_0044fc12:
        MOV ecx, edi
    AdvanceAIHandbrakeTurn_0044fc14:
        MOV dword ptr [esp], edx
    AdvanceAIHandbrakeTurn_0044fc17:
        FLD dword ptr [esp + 0x48]
    AdvanceAIHandbrakeTurn_0044fc1b:
        FSTP dword ptr [esp + 4]
    AdvanceAIHandbrakeTurn_0044fc1f:
        MOV dword ptr [esp + 8], eax
    AdvanceAIHandbrakeTurn_0044fc23:
        CALL aiRoadTangent
    AdvanceAIHandbrakeTurn_0044fc28:
        FLD dword ptr [esp + 0x50]
    AdvanceAIHandbrakeTurn_0044fc2c:
        FLD dword ptr [esp + 0x58]
    AdvanceAIHandbrakeTurn_0044fc30:
        JMP AdvanceAIHandbrakeTurn_0044f39b
    AdvanceAIHandbrakeTurn_0044fc35:
        FSTP st(3)
    AdvanceAIHandbrakeTurn_0044fc37:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044fc39:
        JMP AdvanceAIHandbrakeTurn_0044f51d
    AdvanceAIHandbrakeTurn_0044fc3e:
        FSTP st(1)
    AdvanceAIHandbrakeTurn_0044fc40:
        JMP AdvanceAIHandbrakeTurn_0044f90f
    }
}
__declspec(naked) void __fastcall AdvanceAIDriveBack(NativeAIDriveBack*, void*, float) { //0044fc48
    __asm {
    AdvanceAIDriveBack_0044fc48:
        PUSH ebp
    AdvanceAIDriveBack_0044fc49:
        SUB esp, 0xc
    AdvanceAIDriveBack_0044fc4c:
        MOV ebp, ecx
    AdvanceAIDriveBack_0044fc4e:
        MOVZX eax, byte ptr [ebp]
    AdvanceAIDriveBack_0044fc52:
        TEST eax, eax
    AdvanceAIDriveBack_0044fc54:
        JE AdvanceAIDriveBack_0044fc9b
    AdvanceAIDriveBack_0044fc56:
        MOV eax, dword ptr [ebp + 0x18]
    AdvanceAIDriveBack_0044fc59:
        MOV ecx, dword ptr [eax + 0xd0]
    AdvanceAIDriveBack_0044fc5f:
        CALL PhysicalVehicleDirectionNegative
    AdvanceAIDriveBack_0044fc64:
        MOVZX eax, al
    AdvanceAIDriveBack_0044fc67:
        TEST eax, eax
    AdvanceAIDriveBack_0044fc69:
        JE AdvanceAIDriveBack_0044fd18
    AdvanceAIDriveBack_0044fc6f:
        FLD dword ptr [ebp + 8]
    AdvanceAIDriveBack_0044fc72:
        FLD dword ptr [esp + 0x14]
    AdvanceAIDriveBack_0044fc76:
        FADDP st(1), st(0)
    AdvanceAIDriveBack_0044fc78:
        FCOM dword ptr [ebp + 0x14]
    AdvanceAIDriveBack_0044fc7b:
        FNSTSW ax
    AdvanceAIDriveBack_0044fc7d:
        SAHF
    AdvanceAIDriveBack_0044fc7e:
        JBE AdvanceAIDriveBack_0044fc91
    AdvanceAIDriveBack_0044fc80:
        FSTP st(0)
    AdvanceAIDriveBack_0044fc82:
        XOR eax, eax
    AdvanceAIDriveBack_0044fc84:
        MOV dword ptr [ebp + 8], eax
    AdvanceAIDriveBack_0044fc87:
        MOV byte ptr [ebp], al
    AdvanceAIDriveBack_0044fc8a:
        ADD esp, 0xc
    AdvanceAIDriveBack_0044fc8d:
        POP ebp
    AdvanceAIDriveBack_0044fc8e:
        RET 4
    AdvanceAIDriveBack_0044fc91:
        FSTP dword ptr [ebp + 8]
    AdvanceAIDriveBack_0044fc94:
        ADD esp, 0xc
    AdvanceAIDriveBack_0044fc97:
        POP ebp
    AdvanceAIDriveBack_0044fc98:
        RET 4
    AdvanceAIDriveBack_0044fc9b:
        MOV eax, dword ptr [ebp + 0x18]
    AdvanceAIDriveBack_0044fc9e:
        MOV ecx, dword ptr [eax + 0xd0]
    AdvanceAIDriveBack_0044fca4:
        CALL PhysicalVehicleDirectionNegative
    AdvanceAIDriveBack_0044fca9:
        MOVZX eax, al
    AdvanceAIDriveBack_0044fcac:
        TEST eax, eax
    AdvanceAIDriveBack_0044fcae:
        JNE AdvanceAIDriveBack_0044fd18
    AdvanceAIDriveBack_0044fcb0:
        MOV edx, dword ptr [ebp + 0x18]
    AdvanceAIDriveBack_0044fcb3:
        MOV ecx, dword ptr [edx + 0xd0]
    AdvanceAIDriveBack_0044fcb9:
        MOV eax, dword ptr [ecx]
    AdvanceAIDriveBack_0044fcbb:
        LEA edx, [esp]
    AdvanceAIDriveBack_0044fcbe:
        PUSH edx
    AdvanceAIDriveBack_0044fcbf:
        CALL dword ptr [eax + 4]
    AdvanceAIDriveBack_0044fcc2:
        FLD dword ptr [esp]
    AdvanceAIDriveBack_0044fcc5:
        FMUL st(0), st(0)
    AdvanceAIDriveBack_0044fcc7:
        FLD dword ptr [esp + 4]
    AdvanceAIDriveBack_0044fccb:
        FMUL st(0), st(0)
    AdvanceAIDriveBack_0044fccd:
        FADDP st(1), st(0)
    AdvanceAIDriveBack_0044fccf:
        FLD dword ptr [esp + 8]
    AdvanceAIDriveBack_0044fcd3:
        FMUL st(0), st(0)
    AdvanceAIDriveBack_0044fcd5:
        FADDP st(1), st(0)
    AdvanceAIDriveBack_0044fcd7:
        FSQRT
    AdvanceAIDriveBack_0044fcd9:
        FCOMP dword ptr [ebp + 0x10]
    AdvanceAIDriveBack_0044fcdc:
        FNSTSW ax
    AdvanceAIDriveBack_0044fcde:
        SAHF
    AdvanceAIDriveBack_0044fcdf:
        JB AdvanceAIDriveBack_0044fcef
    AdvanceAIDriveBack_0044fce1:
        MOV dword ptr [ebp + 4], 0
    AdvanceAIDriveBack_0044fce8:
        ADD esp, 0xc
    AdvanceAIDriveBack_0044fceb:
        POP ebp
    AdvanceAIDriveBack_0044fcec:
        RET 4
    AdvanceAIDriveBack_0044fcef:
        FLD dword ptr [ebp + 4]
    AdvanceAIDriveBack_0044fcf2:
        FLD dword ptr [esp + 0x14]
    AdvanceAIDriveBack_0044fcf6:
        FADDP st(1), st(0)
    AdvanceAIDriveBack_0044fcf8:
        FCOM dword ptr [ebp + 0xc]
    AdvanceAIDriveBack_0044fcfb:
        FNSTSW ax
    AdvanceAIDriveBack_0044fcfd:
        SAHF
    AdvanceAIDriveBack_0044fcfe:
        JBE AdvanceAIDriveBack_0044fd15
    AdvanceAIDriveBack_0044fd00:
        FSTP st(0)
    AdvanceAIDriveBack_0044fd02:
        XOR eax, eax
    AdvanceAIDriveBack_0044fd04:
        MOV dword ptr [ebp + 4], eax
    AdvanceAIDriveBack_0044fd07:
        MOV byte ptr [ebp], 1
    AdvanceAIDriveBack_0044fd0b:
        MOV dword ptr [ebp + 8], eax
    AdvanceAIDriveBack_0044fd0e:
        ADD esp, 0xc
    AdvanceAIDriveBack_0044fd11:
        POP ebp
    AdvanceAIDriveBack_0044fd12:
        RET 4
    AdvanceAIDriveBack_0044fd15:
        FSTP dword ptr [ebp + 4]
    AdvanceAIDriveBack_0044fd18:
        ADD esp, 0xc
    AdvanceAIDriveBack_0044fd1b:
        POP ebp
    AdvanceAIDriveBack_0044fd1c:
        RET 4
    }
}
__declspec(naked) void __fastcall AdvanceAISelectBlocking(NativeAISelectBlocking*, void*, float) { //0044fd20
    __asm {
    AdvanceAISelectBlocking_0044fd20:
        PUSH esi
    AdvanceAISelectBlocking_0044fd21:
        PUSH ebx
    AdvanceAISelectBlocking_0044fd22:
        SUB esp, 0x1c
    AdvanceAISelectBlocking_0044fd25:
        MOV esi, ecx
    AdvanceAISelectBlocking_0044fd27:
        FLD dword ptr [esi]
    AdvanceAISelectBlocking_0044fd29:
        FSUB dword ptr [esp + 0x28]
    AdvanceAISelectBlocking_0044fd2d:
        FCOM dword ptr [aibehaviorLiteral_008fa110]
    AdvanceAISelectBlocking_0044fd33:
        FNSTSW ax
    AdvanceAISelectBlocking_0044fd35:
        SAHF
    AdvanceAISelectBlocking_0044fd36:
        JBE AdvanceAISelectBlocking_0044fd3f
    AdvanceAISelectBlocking_0044fd38:
        FSTP dword ptr [esi]
    AdvanceAISelectBlocking_0044fd3a:
        JMP AdvanceAISelectBlocking_0044fe23
    AdvanceAISelectBlocking_0044fd3f:
        FSTP st(0)
    AdvanceAISelectBlocking_0044fd41:
        MOV edx, dword ptr [esi + 4]
    AdvanceAISelectBlocking_0044fd44:
        MOV ebx, dword ptr [esi + 0x10]
    AdvanceAISelectBlocking_0044fd47:
        MOV dword ptr [esi], edx
    AdvanceAISelectBlocking_0044fd49:
        PUSH edx
        MOV edx, dword ptr [aiRandomWord]
        IMUL eax, dword ptr [edx], 0x41c64e6d
        POP edx
    AdvanceAISelectBlocking_0044fd53:
        ADD eax, 0x3039
    AdvanceAISelectBlocking_0044fd58:
        MOV dword ptr [ebx + 0x164], 0
    AdvanceAISelectBlocking_0044fd62:
        PUSH edx
        MOV edx, dword ptr [aiRandomWord]
        MOV dword ptr [edx], eax
        POP edx
    AdvanceAISelectBlocking_0044fd67:
        SHR eax, 0x10
    AdvanceAISelectBlocking_0044fd6a:
        AND eax, 0x7fff
    AdvanceAISelectBlocking_0044fd6f:
        MOV dword ptr [esp], eax
    AdvanceAISelectBlocking_0044fd72:
        FILD dword ptr [esp]
    AdvanceAISelectBlocking_0044fd75:
        FMUL dword ptr [aibehaviorLiteral_008fa114]
    AdvanceAISelectBlocking_0044fd7b:
        FCOMP dword ptr [esi + 0xc]
    AdvanceAISelectBlocking_0044fd7e:
        FNSTSW ax
    AdvanceAISelectBlocking_0044fd80:
        SAHF
    AdvanceAISelectBlocking_0044fd81:
        JAE AdvanceAISelectBlocking_0044fe23
    AdvanceAISelectBlocking_0044fd87:
        FLD dword ptr [aibehaviorLiteral_008fa118]
    AdvanceAISelectBlocking_0044fd8d:
        XOR ebx, ebx
    AdvanceAISelectBlocking_0044fd8f:
        FSUB dword ptr [esi + 8]
    AdvanceAISelectBlocking_0044fd92:
        FSTP dword ptr [esp + 0x10]
    AdvanceAISelectBlocking_0044fd96:
        CALL aiActivePlayerCount
    AdvanceAISelectBlocking_0044fd9b:
        TEST eax, eax
    AdvanceAISelectBlocking_0044fd9d:
        JLE AdvanceAISelectBlocking_0044fe23
    AdvanceAISelectBlocking_0044fda3:
        MOV dword ptr [esp + 0xc], edi
    AdvanceAISelectBlocking_0044fda7:
        MOV dword ptr [esp + 8], ebp
    AdvanceAISelectBlocking_0044fdab:
        MOV ecx, ebx
    AdvanceAISelectBlocking_0044fdad:
        CALL aiActivePlayer
    AdvanceAISelectBlocking_0044fdb2:
        MOV ebp, eax
    AdvanceAISelectBlocking_0044fdb4:
        TEST ebp, ebp
    AdvanceAISelectBlocking_0044fdb6:
        JE AdvanceAISelectBlocking_0044fe11
    AdvanceAISelectBlocking_0044fdb8:
        MOV eax, dword ptr [ebp + 0x94]
    AdvanceAISelectBlocking_0044fdbe:
        TEST eax, eax
    AdvanceAISelectBlocking_0044fdc0:
        JE AdvanceAISelectBlocking_0044fe11
    AdvanceAISelectBlocking_0044fdc2:
        MOV ecx, dword ptr [esi + 0x10]
    AdvanceAISelectBlocking_0044fdc5:
        CMP eax, ecx
    AdvanceAISelectBlocking_0044fdc7:
        JE AdvanceAISelectBlocking_0044fe11
    AdvanceAISelectBlocking_0044fdc9:
        LEA edi, [esp + 0x18]
    AdvanceAISelectBlocking_0044fdcd:
        LEA edx, [esp + 0x14]
    AdvanceAISelectBlocking_0044fdd1:
        PUSH edx
    AdvanceAISelectBlocking_0044fdd2:
        PUSH edi
    AdvanceAISelectBlocking_0044fdd3:
        PUSH eax
    AdvanceAISelectBlocking_0044fdd4:
        CALL CompareAIPlayerRoadPositions
    AdvanceAISelectBlocking_0044fdd9:
        MOVZX eax, al
    AdvanceAISelectBlocking_0044fddc:
        TEST eax, eax
    AdvanceAISelectBlocking_0044fdde:
        JE AdvanceAISelectBlocking_0044fe11
    AdvanceAISelectBlocking_0044fde0:
        FLD dword ptr [esp + 0x18]
    AdvanceAISelectBlocking_0044fde4:
        FCOM dword ptr [aibehaviorLiteral_008fa11c]
    AdvanceAISelectBlocking_0044fdea:
        FNSTSW ax
    AdvanceAISelectBlocking_0044fdec:
        SAHF
    AdvanceAISelectBlocking_0044fded:
        JAE AdvanceAISelectBlocking_0044fe2b
    AdvanceAISelectBlocking_0044fdef:
        FLD dword ptr [esi + 8]
    AdvanceAISelectBlocking_0044fdf2:
        FCHS
    AdvanceAISelectBlocking_0044fdf4:
        FCOMP st(1)
    AdvanceAISelectBlocking_0044fdf6:
        FNSTSW ax
    AdvanceAISelectBlocking_0044fdf8:
        SAHF
    AdvanceAISelectBlocking_0044fdf9:
        JAE AdvanceAISelectBlocking_0044fe2f
    AdvanceAISelectBlocking_0044fdfb:
        FCOM dword ptr [esp + 0x10]
    AdvanceAISelectBlocking_0044fdff:
        FNSTSW ax
    AdvanceAISelectBlocking_0044fe01:
        SAHF
    AdvanceAISelectBlocking_0044fe02:
        JBE AdvanceAISelectBlocking_0044fe33
    AdvanceAISelectBlocking_0044fe04:
        FSTP dword ptr [esp + 0x10]
    AdvanceAISelectBlocking_0044fe08:
        MOV edx, dword ptr [esi + 0x10]
    AdvanceAISelectBlocking_0044fe0b:
        MOV dword ptr [edx + 0x164], ebp
    AdvanceAISelectBlocking_0044fe11:
        INC ebx
    AdvanceAISelectBlocking_0044fe12:
        CALL aiActivePlayerCount
    AdvanceAISelectBlocking_0044fe17:
        CMP ebx, eax
    AdvanceAISelectBlocking_0044fe19:
        JL AdvanceAISelectBlocking_0044fdab
    AdvanceAISelectBlocking_0044fe1b:
        MOV edi, dword ptr [esp + 0xc]
    AdvanceAISelectBlocking_0044fe1f:
        MOV ebp, dword ptr [esp + 8]
    AdvanceAISelectBlocking_0044fe23:
        ADD esp, 0x1c
    AdvanceAISelectBlocking_0044fe26:
        POP ebx
    AdvanceAISelectBlocking_0044fe27:
        POP esi
    AdvanceAISelectBlocking_0044fe28:
        RET 4
    AdvanceAISelectBlocking_0044fe2b:
        FSTP st(0)
    AdvanceAISelectBlocking_0044fe2d:
        JMP AdvanceAISelectBlocking_0044fe11
    AdvanceAISelectBlocking_0044fe2f:
        FSTP st(0)
    AdvanceAISelectBlocking_0044fe31:
        JMP AdvanceAISelectBlocking_0044fe11
    AdvanceAISelectBlocking_0044fe33:
        FSTP st(0)
    AdvanceAISelectBlocking_0044fe35:
        JMP AdvanceAISelectBlocking_0044fe11
    }
}
__declspec(naked) void __fastcall AdvanceAISelectAttack(NativeAISelectAttack*, void*, float) { //0044fe38
    __asm {
    AdvanceAISelectAttack_0044fe38:
        PUSH esi
    AdvanceAISelectAttack_0044fe39:
        PUSH ebx
    AdvanceAISelectAttack_0044fe3a:
        SUB esp, 0x14
    AdvanceAISelectAttack_0044fe3d:
        MOV esi, ecx
    AdvanceAISelectAttack_0044fe3f:
        FLD dword ptr [esi]
    AdvanceAISelectAttack_0044fe41:
        FSUB dword ptr [esp + 0x20]
    AdvanceAISelectAttack_0044fe45:
        FCOM dword ptr [aibehaviorLiteral_008fa120]
    AdvanceAISelectAttack_0044fe4b:
        FNSTSW ax
    AdvanceAISelectAttack_0044fe4d:
        SAHF
    AdvanceAISelectAttack_0044fe4e:
        JBE AdvanceAISelectAttack_0044fe57
    AdvanceAISelectAttack_0044fe50:
        FSTP dword ptr [esi]
    AdvanceAISelectAttack_0044fe52:
        JMP AdvanceAISelectAttack_0044ff2b
    AdvanceAISelectAttack_0044fe57:
        FSTP st(0)
    AdvanceAISelectAttack_0044fe59:
        MOV edx, dword ptr [esi + 4]
    AdvanceAISelectAttack_0044fe5c:
        MOV ebx, dword ptr [esi + 0x10]
    AdvanceAISelectAttack_0044fe5f:
        MOV dword ptr [esi], edx
    AdvanceAISelectAttack_0044fe61:
        PUSH edx
        MOV edx, dword ptr [aiRandomWord]
        IMUL eax, dword ptr [edx], 0x41c64e6d
        POP edx
    AdvanceAISelectAttack_0044fe6b:
        ADD eax, 0x3039
    AdvanceAISelectAttack_0044fe70:
        MOV dword ptr [ebx + 0x168], 0
    AdvanceAISelectAttack_0044fe7a:
        PUSH edx
        MOV edx, dword ptr [aiRandomWord]
        MOV dword ptr [edx], eax
        POP edx
    AdvanceAISelectAttack_0044fe7f:
        SHR eax, 0x10
    AdvanceAISelectAttack_0044fe82:
        AND eax, 0x7fff
    AdvanceAISelectAttack_0044fe87:
        MOV dword ptr [esp + 4], eax
    AdvanceAISelectAttack_0044fe8b:
        FILD dword ptr [esp + 4]
    AdvanceAISelectAttack_0044fe8f:
        FMUL dword ptr [aibehaviorLiteral_008fa124]
    AdvanceAISelectAttack_0044fe95:
        FCOMP dword ptr [esi + 0xc]
    AdvanceAISelectAttack_0044fe98:
        FNSTSW ax
    AdvanceAISelectAttack_0044fe9a:
        SAHF
    AdvanceAISelectAttack_0044fe9b:
        JAE AdvanceAISelectAttack_0044ff2b
    AdvanceAISelectAttack_0044fea1:
        FLD dword ptr [aibehaviorLiteral_008fa128]
    AdvanceAISelectAttack_0044fea7:
        XOR ebx, ebx
    AdvanceAISelectAttack_0044fea9:
        FADD dword ptr [esi + 8]
    AdvanceAISelectAttack_0044feac:
        FSTP dword ptr [esp + 0x10]
    AdvanceAISelectAttack_0044feb0:
        CALL aiActivePlayerCount
    AdvanceAISelectAttack_0044feb5:
        TEST eax, eax
    AdvanceAISelectAttack_0044feb7:
        JLE AdvanceAISelectAttack_0044ff2b
    AdvanceAISelectAttack_0044feb9:
        MOV dword ptr [esp + 0xc], edi
    AdvanceAISelectAttack_0044febd:
        MOV ecx, ebx
    AdvanceAISelectAttack_0044febf:
        CALL aiActivePlayer
    AdvanceAISelectAttack_0044fec4:
        MOV edi, eax
    AdvanceAISelectAttack_0044fec6:
        TEST edi, edi
    AdvanceAISelectAttack_0044fec8:
        JE AdvanceAISelectAttack_0044ff1d
    AdvanceAISelectAttack_0044feca:
        MOV eax, dword ptr [edi + 0x94]
    AdvanceAISelectAttack_0044fed0:
        TEST eax, eax
    AdvanceAISelectAttack_0044fed2:
        JE AdvanceAISelectAttack_0044ff1d
    AdvanceAISelectAttack_0044fed4:
        MOV ecx, dword ptr [esi + 0x10]
    AdvanceAISelectAttack_0044fed7:
        CMP eax, ecx
    AdvanceAISelectAttack_0044fed9:
        JE AdvanceAISelectAttack_0044ff1d
    AdvanceAISelectAttack_0044fedb:
        LEA edx, [esp]
    AdvanceAISelectAttack_0044fede:
        PUSH edx
    AdvanceAISelectAttack_0044fedf:
        PUSH 0x42c80000
    AdvanceAISelectAttack_0044fee4:
        PUSH eax
    AdvanceAISelectAttack_0044fee5:
        CALL AIPlayerFollowingDistance
    AdvanceAISelectAttack_0044feea:
        MOVZX eax, al
    AdvanceAISelectAttack_0044feed:
        TEST eax, eax
    AdvanceAISelectAttack_0044feef:
        JE AdvanceAISelectAttack_0044ff1d
    AdvanceAISelectAttack_0044fef1:
        FLD dword ptr [esp]
    AdvanceAISelectAttack_0044fef4:
        FCOM dword ptr [aibehaviorLiteral_008fa130]
    AdvanceAISelectAttack_0044fefa:
        FNSTSW ax
    AdvanceAISelectAttack_0044fefc:
        SAHF
    AdvanceAISelectAttack_0044fefd:
        JBE AdvanceAISelectAttack_0044ff33
    AdvanceAISelectAttack_0044feff:
        FCOM dword ptr [esi + 8]
    AdvanceAISelectAttack_0044ff02:
        FNSTSW ax
    AdvanceAISelectAttack_0044ff04:
        SAHF
    AdvanceAISelectAttack_0044ff05:
        JAE AdvanceAISelectAttack_0044ff37
    AdvanceAISelectAttack_0044ff07:
        FCOM dword ptr [esp + 0x10]
    AdvanceAISelectAttack_0044ff0b:
        FNSTSW ax
    AdvanceAISelectAttack_0044ff0d:
        SAHF
    AdvanceAISelectAttack_0044ff0e:
        JAE AdvanceAISelectAttack_0044ff3b
    AdvanceAISelectAttack_0044ff10:
        FSTP dword ptr [esp + 0x10]
    AdvanceAISelectAttack_0044ff14:
        MOV edx, dword ptr [esi + 0x10]
    AdvanceAISelectAttack_0044ff17:
        MOV dword ptr [edx + 0x168], edi
    AdvanceAISelectAttack_0044ff1d:
        INC ebx
    AdvanceAISelectAttack_0044ff1e:
        CALL aiActivePlayerCount
    AdvanceAISelectAttack_0044ff23:
        CMP ebx, eax
    AdvanceAISelectAttack_0044ff25:
        JL AdvanceAISelectAttack_0044febd
    AdvanceAISelectAttack_0044ff27:
        MOV edi, dword ptr [esp + 0xc]
    AdvanceAISelectAttack_0044ff2b:
        ADD esp, 0x14
    AdvanceAISelectAttack_0044ff2e:
        POP ebx
    AdvanceAISelectAttack_0044ff2f:
        POP esi
    AdvanceAISelectAttack_0044ff30:
        RET 4
    AdvanceAISelectAttack_0044ff33:
        FSTP st(0)
    AdvanceAISelectAttack_0044ff35:
        JMP AdvanceAISelectAttack_0044ff1d
    AdvanceAISelectAttack_0044ff37:
        FSTP st(0)
    AdvanceAISelectAttack_0044ff39:
        JMP AdvanceAISelectAttack_0044ff1d
    AdvanceAISelectAttack_0044ff3b:
        FSTP st(0)
    AdvanceAISelectAttack_0044ff3d:
        JMP AdvanceAISelectAttack_0044ff1d
    }
}
__declspec(naked) void __fastcall AdvanceAIWaitForHuman(NativeAIWaitForHuman*, void*, float) { //0044ff40
    __asm {
    AdvanceAIWaitForHuman_0044ff40:
        PUSH esi
    AdvanceAIWaitForHuman_0044ff41:
        PUSH ebx
    AdvanceAIWaitForHuman_0044ff42:
        SUB esp, 0x1c
    AdvanceAIWaitForHuman_0044ff45:
        MOV esi, ecx
    AdvanceAIWaitForHuman_0044ff47:
        MOVZX eax, byte ptr [esi + 0xc]
    AdvanceAIWaitForHuman_0044ff4b:
        TEST eax, eax
    AdvanceAIWaitForHuman_0044ff4d:
        JE AdvanceAIWaitForHuman_004501aa
    AdvanceAIWaitForHuman_0044ff53:
        MOVZX eax, byte ptr [esi]
    AdvanceAIWaitForHuman_0044ff56:
        TEST eax, eax
    AdvanceAIWaitForHuman_0044ff58:
        JNE AdvanceAIWaitForHuman_0044ffbb
    AdvanceAIWaitForHuman_0044ff5a:
        MOVZX eax, byte ptr [esi + 1]
    AdvanceAIWaitForHuman_0044ff5e:
        TEST eax, eax
    AdvanceAIWaitForHuman_0044ff60:
        JE AdvanceAIWaitForHuman_0044ffbb
    AdvanceAIWaitForHuman_0044ff62:
        FLD dword ptr [esi + 4]
    AdvanceAIWaitForHuman_0044ff65:
        FLD dword ptr [esp + 0x28]
    AdvanceAIWaitForHuman_0044ff69:
        FADDP st(1), st(0)
    AdvanceAIWaitForHuman_0044ff6b:
        FST dword ptr [esi + 4]
    AdvanceAIWaitForHuman_0044ff6e:
        FCOMP dword ptr [esi + 0x14]
    AdvanceAIWaitForHuman_0044ff71:
        FNSTSW ax
    AdvanceAIWaitForHuman_0044ff73:
        SAHF
    AdvanceAIWaitForHuman_0044ff74:
        JBE AdvanceAIWaitForHuman_0044ffbb
    AdvanceAIWaitForHuman_0044ff76:
        MOV byte ptr [esi], 1
    AdvanceAIWaitForHuman_0044ff79:
        MOV eax, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_0044ff7c:
        MOVZX edx, byte ptr [eax + 0xe4]
    AdvanceAIWaitForHuman_0044ff83:
        TEST edx, edx
    AdvanceAIWaitForHuman_0044ff85:
        JE AdvanceAIWaitForHuman_0044ffaf
    AdvanceAIWaitForHuman_0044ff87:
        XOR ebx, ebx
    AdvanceAIWaitForHuman_0044ff89:
        MOV eax, 0xff
    AdvanceAIWaitForHuman_0044ff8e:
        MOV ecx, OFFSET aibehaviorString_009c5828
    AdvanceAIWaitForHuman_0044ff93:
        MOV byte ptr [esp + 8], bl
    AdvanceAIWaitForHuman_0044ff97:
        XOR edx, edx
    AdvanceAIWaitForHuman_0044ff99:
        MOV byte ptr [esp + 9], bl
    AdvanceAIWaitForHuman_0044ff9d:
        MOV byte ptr [esp + 0xa], al
    AdvanceAIWaitForHuman_0044ffa1:
        MOV byte ptr [esp + 0xb], al
    AdvanceAIWaitForHuman_0044ffa5:
        PUSH dword ptr [esp + 8]
    AdvanceAIWaitForHuman_0044ffa9:
        PUSH ebx
    AdvanceAIWaitForHuman_0044ffaa:
        CALL aiAddDebugText
    AdvanceAIWaitForHuman_0044ffaf:
        MOV byte ptr [esi + 1], 0
    AdvanceAIWaitForHuman_0044ffb3:
        ADD esp, 0x1c
    AdvanceAIWaitForHuman_0044ffb6:
        POP ebx
    AdvanceAIWaitForHuman_0044ffb7:
        POP esi
    AdvanceAIWaitForHuman_0044ffb8:
        RET 4
    AdvanceAIWaitForHuman_0044ffbb:
        XOR ebx, ebx
    AdvanceAIWaitForHuman_0044ffbd:
        CALL aiActivePlayerCount
    AdvanceAIWaitForHuman_0044ffc2:
        MOV ecx, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_0044ffc5:
        MOV edx, dword ptr [ecx + 0x80]
    AdvanceAIWaitForHuman_0044ffcb:
        SUB eax, dword ptr [edx + 8]
    AdvanceAIWaitForHuman_0044ffce:
        DEC eax
    AdvanceAIWaitForHuman_0044ffcf:
        MOV dword ptr [esp + 0xc], eax
    AdvanceAIWaitForHuman_0044ffd3:
        FILD dword ptr [esp + 0xc]
    AdvanceAIWaitForHuman_0044ffd7:
        FMUL dword ptr [aibehaviorLiteral_008fa134]
    AdvanceAIWaitForHuman_0044ffdd:
        FSTP dword ptr [esp + 0x14]
    AdvanceAIWaitForHuman_0044ffe1:
        FLD dword ptr [ecx + 0xc4]
    AdvanceAIWaitForHuman_0044ffe7:
        FSTP dword ptr [esp + 0x18]
    AdvanceAIWaitForHuman_0044ffeb:
        CALL aiLocalPlayer
    AdvanceAIWaitForHuman_0044fff0:
        MOV eax, dword ptr [eax + 0x94]
    AdvanceAIWaitForHuman_0044fff6:
        MOVZX edx, byte ptr [esi + 1]
    AdvanceAIWaitForHuman_0044fffa:
        TEST edx, edx
    AdvanceAIWaitForHuman_0044fffc:
        FLD dword ptr [esp + 0x18]
    AdvanceAIWaitForHuman_00450000:
        FSUB dword ptr [eax + 0xc4]
    AdvanceAIWaitForHuman_00450006:
        FSTP dword ptr [esp + 0x18]
    AdvanceAIWaitForHuman_0045000a:
        JE AdvanceAIWaitForHuman_00450011
    AdvanceAIWaitForHuman_0045000c:
        FLD dword ptr [esi + 0x1c]
    AdvanceAIWaitForHuman_0045000f:
        JMP AdvanceAIWaitForHuman_00450014
    AdvanceAIWaitForHuman_00450011:
        FLD dword ptr [esi + 0x18]
    AdvanceAIWaitForHuman_00450014:
        FLD dword ptr [esp + 0x14]
    AdvanceAIWaitForHuman_00450018:
        FADDP st(1), st(0)
    AdvanceAIWaitForHuman_0045001a:
        FLD dword ptr [esp + 0x18]
    AdvanceAIWaitForHuman_0045001e:
        FCOMPP
    AdvanceAIWaitForHuman_00450020:
        FNSTSW ax
    AdvanceAIWaitForHuman_00450022:
        SAHF
    AdvanceAIWaitForHuman_00450023:
        JBE AdvanceAIWaitForHuman_00450084
    AdvanceAIWaitForHuman_00450025:
        CALL aiLocalPlayer
    AdvanceAIWaitForHuman_0045002a:
        MOV ecx, eax
    AdvanceAIWaitForHuman_0045002c:
        CALL aiPlayerVehicle
    AdvanceAIWaitForHuman_00450031:
        MOV edx, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_00450034:
        MOV ebx, dword ptr [edx + 0xd0]
    AdvanceAIWaitForHuman_0045003a:
        XOR edx, edx
    AdvanceAIWaitForHuman_0045003c:
        FLD dword ptr [ebx + 0x180]
    AdvanceAIWaitForHuman_00450042:
        FSUB dword ptr [eax + 0x180]
    AdvanceAIWaitForHuman_00450048:
        FLD dword ptr [ebx + 0x184]
    AdvanceAIWaitForHuman_0045004e:
        FXCH st(1)
    AdvanceAIWaitForHuman_00450050:
        FMUL st(0), st(0)
    AdvanceAIWaitForHuman_00450052:
        FXCH st(1)
    AdvanceAIWaitForHuman_00450054:
        FSUB dword ptr [eax + 0x184]
    AdvanceAIWaitForHuman_0045005a:
        FMUL st(0), st(0)
    AdvanceAIWaitForHuman_0045005c:
        FADDP st(1), st(0)
    AdvanceAIWaitForHuman_0045005e:
        FLD dword ptr [ebx + 0x188]
    AdvanceAIWaitForHuman_00450064:
        MOV ebx, 1
    AdvanceAIWaitForHuman_00450069:
        FSUB dword ptr [eax + 0x188]
    AdvanceAIWaitForHuman_0045006f:
        FMUL st(0), st(0)
    AdvanceAIWaitForHuman_00450071:
        FADDP st(1), st(0)
    AdvanceAIWaitForHuman_00450073:
        FLD dword ptr [esi + 0x10]
    AdvanceAIWaitForHuman_00450076:
        FMUL st(0), st(0)
    AdvanceAIWaitForHuman_00450078:
        FCOMPP
    AdvanceAIWaitForHuman_0045007a:
        FNSTSW ax
    AdvanceAIWaitForHuman_0045007c:
        SAHF
    AdvanceAIWaitForHuman_0045007d:
        JB AdvanceAIWaitForHuman_00450081
    AdvanceAIWaitForHuman_0045007f:
        MOV ebx, edx
    AdvanceAIWaitForHuman_00450081:
        MOVZX ebx, bl
    AdvanceAIWaitForHuman_00450084:
        MOVZX eax, byte ptr [esi]
    AdvanceAIWaitForHuman_00450087:
        TEST eax, eax
    AdvanceAIWaitForHuman_00450089:
        JNE AdvanceAIWaitForHuman_0045016c
    AdvanceAIWaitForHuman_0045008f:
        MOVZX eax, byte ptr [esi + 1]
    AdvanceAIWaitForHuman_00450093:
        CMP ebx, eax
    AdvanceAIWaitForHuman_00450095:
        JE AdvanceAIWaitForHuman_004500de
    AdvanceAIWaitForHuman_00450097:
        MOV dword ptr [esi + 4], 0
    AdvanceAIWaitForHuman_0045009e:
        MOV eax, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_004500a1:
        MOV byte ptr [esi + 1], bl
    AdvanceAIWaitForHuman_004500a4:
        MOVZX edx, byte ptr [eax + 0xe4]
    AdvanceAIWaitForHuman_004500ab:
        TEST edx, edx
    AdvanceAIWaitForHuman_004500ad:
        JE AdvanceAIWaitForHuman_004500de
    AdvanceAIWaitForHuman_004500af:
        XOR eax, eax
    AdvanceAIWaitForHuman_004500b1:
        TEST ebx, ebx
    AdvanceAIWaitForHuman_004500b3:
        MOV byte ptr [esp], al
    AdvanceAIWaitForHuman_004500b6:
        MOV byte ptr [esp + 1], 0xc8
    AdvanceAIWaitForHuman_004500bb:
        MOV byte ptr [esp + 2], al
    AdvanceAIWaitForHuman_004500bf:
        MOV byte ptr [esp + 3], 0xff
    AdvanceAIWaitForHuman_004500c4:
        JE AdvanceAIWaitForHuman_004500cd
    AdvanceAIWaitForHuman_004500c6:
        MOV ecx, OFFSET aibehaviorString_009c5838
    AdvanceAIWaitForHuman_004500cb:
        JMP AdvanceAIWaitForHuman_004500d2
    AdvanceAIWaitForHuman_004500cd:
        MOV ecx, OFFSET aibehaviorString_009c5848
    AdvanceAIWaitForHuman_004500d2:
        PUSH dword ptr [esp]
    AdvanceAIWaitForHuman_004500d5:
        XOR edx, edx
    AdvanceAIWaitForHuman_004500d7:
        PUSH 0
    AdvanceAIWaitForHuman_004500d9:
        CALL aiAddDebugText
    AdvanceAIWaitForHuman_004500de:
        TEST ebx, ebx
    AdvanceAIWaitForHuman_004500e0:
        JE AdvanceAIWaitForHuman_0045010e
    AdvanceAIWaitForHuman_004500e2:
        FLD dword ptr [esi + 0x20]
    AdvanceAIWaitForHuman_004500e5:
        FSUB dword ptr [esi + 0x1c]
    AdvanceAIWaitForHuman_004500e8:
        FDIVR dword ptr [esp + 0x18]
    AdvanceAIWaitForHuman_004500ec:
        FLD dword ptr [aibehaviorLiteral_008fa13c]
    AdvanceAIWaitForHuman_004500f2:
        FCOM st(1)
    AdvanceAIWaitForHuman_004500f4:
        FNSTSW ax
    AdvanceAIWaitForHuman_004500f6:
        SAHF
    AdvanceAIWaitForHuman_004500f7:
        JAE AdvanceAIWaitForHuman_004500fb
    AdvanceAIWaitForHuman_004500f9:
        FST st(1)
    AdvanceAIWaitForHuman_004500fb:
        FSTP st(0)
    AdvanceAIWaitForHuman_004500fd:
        FCHS
    AdvanceAIWaitForHuman_004500ff:
        FLD dword ptr [esi + 0x24]
    AdvanceAIWaitForHuman_00450102:
        FLD dword ptr [esi + 0x28]
    AdvanceAIWaitForHuman_00450105:
        FSUBR st(0), st(1)
    AdvanceAIWaitForHuman_00450107:
        FMULP st(2), st(0)
    AdvanceAIWaitForHuman_00450109:
        FADDP st(1), st(0)
    AdvanceAIWaitForHuman_0045010b:
        FSTP dword ptr [esi + 8]
    AdvanceAIWaitForHuman_0045010e:
        FLD dword ptr [esp + 0x18]
    AdvanceAIWaitForHuman_00450112:
        FCOMP dword ptr [esi + 0x2c]
    AdvanceAIWaitForHuman_00450115:
        FNSTSW ax
    AdvanceAIWaitForHuman_00450117:
        SAHF
    AdvanceAIWaitForHuman_00450118:
        JBE AdvanceAIWaitForHuman_004501aa
    AdvanceAIWaitForHuman_0045011e:
        MOV edx, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_00450121:
        MOV ebx, dword ptr [edx + 0xd0]
    AdvanceAIWaitForHuman_00450127:
        FLD dword ptr [esp + 0x28]
    AdvanceAIWaitForHuman_0045012b:
        FCHS
    AdvanceAIWaitForHuman_0045012d:
        FMUL dword ptr [esi + 0x30]
    AdvanceAIWaitForHuman_00450130:
        FADD dword ptr [ebx + 0x610]
    AdvanceAIWaitForHuman_00450136:
        FSTP dword ptr [ebx + 0x610]
    AdvanceAIWaitForHuman_0045013c:
        MOV ecx, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_0045013f:
        MOV esi, dword ptr [ecx + 0xd0]
    AdvanceAIWaitForHuman_00450145:
        FLD dword ptr [aibehaviorLiteral_008fa138]
    AdvanceAIWaitForHuman_0045014b:
        FLD dword ptr [esi + 0x610]
    AdvanceAIWaitForHuman_00450151:
        FCOM st(1)
    AdvanceAIWaitForHuman_00450153:
        FNSTSW ax
    AdvanceAIWaitForHuman_00450155:
        SAHF
    AdvanceAIWaitForHuman_00450156:
        FXCH st(1)
    AdvanceAIWaitForHuman_00450158:
        JAE AdvanceAIWaitForHuman_0045015c
    AdvanceAIWaitForHuman_0045015a:
        FST st(1)
    AdvanceAIWaitForHuman_0045015c:
        FSTP st(0)
    AdvanceAIWaitForHuman_0045015e:
        FSTP dword ptr [esi + 0x610]
    AdvanceAIWaitForHuman_00450164:
        ADD esp, 0x1c
    AdvanceAIWaitForHuman_00450167:
        POP ebx
    AdvanceAIWaitForHuman_00450168:
        POP esi
    AdvanceAIWaitForHuman_00450169:
        RET 4
    AdvanceAIWaitForHuman_0045016c:
        TEST ebx, ebx
    AdvanceAIWaitForHuman_0045016e:
        JNE AdvanceAIWaitForHuman_004501aa
    AdvanceAIWaitForHuman_00450170:
        XOR eax, eax
    AdvanceAIWaitForHuman_00450172:
        MOV edx, dword ptr [esi + 0x34]
    AdvanceAIWaitForHuman_00450175:
        MOV byte ptr [esi], al
    AdvanceAIWaitForHuman_00450177:
        MOV byte ptr [esi + 1], al
    AdvanceAIWaitForHuman_0045017a:
        MOVZX ecx, byte ptr [edx + 0xe4]
    AdvanceAIWaitForHuman_00450181:
        TEST ecx, ecx
    AdvanceAIWaitForHuman_00450183:
        JE AdvanceAIWaitForHuman_004501aa
    AdvanceAIWaitForHuman_00450185:
        XOR eax, eax
    AdvanceAIWaitForHuman_00450187:
        MOV ecx, OFFSET aibehaviorString_009c5854
    AdvanceAIWaitForHuman_0045018c:
        XOR edx, edx
    AdvanceAIWaitForHuman_0045018e:
        MOV byte ptr [esp + 4], al
    AdvanceAIWaitForHuman_00450192:
        MOV byte ptr [esp + 5], 0xc8
    AdvanceAIWaitForHuman_00450197:
        MOV byte ptr [esp + 6], al
    AdvanceAIWaitForHuman_0045019b:
        MOV byte ptr [esp + 7], 0xff
    AdvanceAIWaitForHuman_004501a0:
        PUSH dword ptr [esp + 4]
    AdvanceAIWaitForHuman_004501a4:
        PUSH eax
    AdvanceAIWaitForHuman_004501a5:
        CALL aiAddDebugText
    AdvanceAIWaitForHuman_004501aa:
        ADD esp, 0x1c
    AdvanceAIWaitForHuman_004501ad:
        POP ebx
    AdvanceAIWaitForHuman_004501ae:
        POP esi
    AdvanceAIWaitForHuman_004501af:
        RET 4
    }
}
__declspec(naked) void __fastcall AdvanceAIAdjustToHuman(NativeAIAdjustToHuman*, void*, float) { //004501b4
    __asm {
    AdvanceAIAdjustToHuman_004501b4:
        PUSH edi
    AdvanceAIAdjustToHuman_004501b5:
        PUSH ebx
    AdvanceAIAdjustToHuman_004501b6:
        MOV edi, ecx
    AdvanceAIAdjustToHuman_004501b8:
        MOVZX eax, byte ptr [edi]
    AdvanceAIAdjustToHuman_004501bb:
        TEST eax, eax
    AdvanceAIAdjustToHuman_004501bd:
        JNE AdvanceAIAdjustToHuman_004501c4
    AdvanceAIAdjustToHuman_004501bf:
        POP ebx
    AdvanceAIAdjustToHuman_004501c0:
        POP edi
    AdvanceAIAdjustToHuman_004501c1:
        RET 4
    AdvanceAIAdjustToHuman_004501c4:
        CALL aiLocalPlayer
    AdvanceAIAdjustToHuman_004501c9:
        TEST eax, eax
    AdvanceAIAdjustToHuman_004501cb:
        JE AdvanceAIAdjustToHuman_00450294
    AdvanceAIAdjustToHuman_004501d1:
        MOV ebx, dword ptr [eax + 0x94]
    AdvanceAIAdjustToHuman_004501d7:
        TEST ebx, ebx
    AdvanceAIAdjustToHuman_004501d9:
        JE AdvanceAIAdjustToHuman_00450294
    AdvanceAIAdjustToHuman_004501df:
        MOV edx, dword ptr [edi + 0x28]
    AdvanceAIAdjustToHuman_004501e2:
        CMP dword ptr [edx + 0x80], 0
    AdvanceAIAdjustToHuman_004501e9:
        JE AdvanceAIAdjustToHuman_00450294
    AdvanceAIAdjustToHuman_004501ef:
        MOV eax, dword ptr [edi + 0x1c]
    AdvanceAIAdjustToHuman_004501f2:
        CMP eax, 7
    AdvanceAIAdjustToHuman_004501f5:
        JE AdvanceAIAdjustToHuman_00450219
    AdvanceAIAdjustToHuman_004501f7:
        FLD dword ptr [ebx + 0x94]
    AdvanceAIAdjustToHuman_004501fd:
        XOR ecx, ecx
    AdvanceAIAdjustToHuman_004501ff:
        MOV ebx, 1
    AdvanceAIAdjustToHuman_00450204:
        FSUB dword ptr [edx + 0x94]
    AdvanceAIAdjustToHuman_0045020a:
        FCOMP dword ptr [edi + 0x14]
    AdvanceAIAdjustToHuman_0045020d:
        FNSTSW ax
    AdvanceAIAdjustToHuman_0045020f:
        SAHF
    AdvanceAIAdjustToHuman_00450210:
        JA AdvanceAIAdjustToHuman_00450214
    AdvanceAIAdjustToHuman_00450212:
        MOV ebx, ecx
    AdvanceAIAdjustToHuman_00450214:
        MOVZX ebx, bl
    AdvanceAIAdjustToHuman_00450217:
        JMP AdvanceAIAdjustToHuman_0045022a
    AdvanceAIAdjustToHuman_00450219:
        MOV eax, dword ptr [ebx + 0x68]
    AdvanceAIAdjustToHuman_0045021c:
        MOV ebx, 0
    AdvanceAIAdjustToHuman_00450221:
        SUB eax, dword ptr [edx + 0x68]
    AdvanceAIAdjustToHuman_00450224:
        CMP eax, 2
    AdvanceAIAdjustToHuman_00450227:
        SETG bl
    AdvanceAIAdjustToHuman_0045022a:
        MOVZX eax, byte ptr [edi + 0x20]
    AdvanceAIAdjustToHuman_0045022e:
        CMP ebx, eax
    AdvanceAIAdjustToHuman_00450230:
        JE AdvanceAIAdjustToHuman_00450294
    AdvanceAIAdjustToHuman_00450232:
        TEST ebx, ebx
    AdvanceAIAdjustToHuman_00450234:
        JE AdvanceAIAdjustToHuman_0045023b
    AdvanceAIAdjustToHuman_00450236:
        MOV eax, dword ptr [edi + 0x18]
    AdvanceAIAdjustToHuman_00450239:
        JMP AdvanceAIAdjustToHuman_0045023d
    AdvanceAIAdjustToHuman_0045023b:
        XOR eax, eax
    AdvanceAIAdjustToHuman_0045023d:
        MOV edx, dword ptr [edx + 0xd0]
    AdvanceAIAdjustToHuman_00450243:
        MOV dword ptr [edx + 0x54c], eax
    AdvanceAIAdjustToHuman_00450249:
        MOV eax, dword ptr [edi + 0x28]
    AdvanceAIAdjustToHuman_0045024c:
        MOV ecx, dword ptr [eax + 0xd0]
    AdvanceAIAdjustToHuman_00450252:
        CALL aiTorqueCoefficients
    AdvanceAIAdjustToHuman_00450257:
        TEST ebx, ebx
    AdvanceAIAdjustToHuman_00450259:
        JE AdvanceAIAdjustToHuman_0045027f
    AdvanceAIAdjustToHuman_0045025b:
        MOV ecx, dword ptr [edi + 0x28]
    AdvanceAIAdjustToHuman_0045025e:
        MOV eax, dword ptr [ecx + 0xd0]
    AdvanceAIAdjustToHuman_00450264:
        MOV edx, dword ptr [eax + 0x278]
    AdvanceAIAdjustToHuman_0045026a:
        MOV dword ptr [edi + 0x24], edx
    AdvanceAIAdjustToHuman_0045026d:
        MOV eax, dword ptr [ecx + 0xd0]
    AdvanceAIAdjustToHuman_00450273:
        MOV dword ptr [eax + 0x278], 0
    AdvanceAIAdjustToHuman_0045027d:
        JMP AdvanceAIAdjustToHuman_00450291
    AdvanceAIAdjustToHuman_0045027f:
        MOV eax, dword ptr [edi + 0x28]
    AdvanceAIAdjustToHuman_00450282:
        MOV eax, dword ptr [eax + 0xd0]
    AdvanceAIAdjustToHuman_00450288:
        MOV edx, dword ptr [edi + 0x24]
    AdvanceAIAdjustToHuman_0045028b:
        MOV dword ptr [eax + 0x278], edx
    AdvanceAIAdjustToHuman_00450291:
        MOV byte ptr [edi + 0x20], bl
    AdvanceAIAdjustToHuman_00450294:
        POP ebx
    AdvanceAIAdjustToHuman_00450295:
        POP edi
    AdvanceAIAdjustToHuman_00450296:
        RET 4
    }
}
__declspec(naked) void __fastcall AdvanceAIBehaviorTimers(NativeAIPlayer*, void*, float) { //004525f0
    __asm {
    AdvanceAIBehaviorTimers_004525f0:
        PUSH ebp
    AdvanceAIBehaviorTimers_004525f1:
        PUSH ebx
    AdvanceAIBehaviorTimers_004525f2:
        MOV ebp, ecx
    AdvanceAIBehaviorTimers_004525f4:
        MOV ebx, dword ptr [esp + 0xc]
    AdvanceAIBehaviorTimers_004525f8:
        MOV ecx, dword ptr [ebp + 0x140]
    AdvanceAIBehaviorTimers_004525fe:
        TEST ecx, ecx
    AdvanceAIBehaviorTimers_00452600:
        JE AdvanceAIBehaviorTimers_00452608
    AdvanceAIBehaviorTimers_00452602:
        PUSH ebx
    AdvanceAIBehaviorTimers_00452603:
        CALL AdvanceAIDriveBack
    AdvanceAIBehaviorTimers_00452608:
        MOV ecx, dword ptr [ebp + 0x144]
    AdvanceAIBehaviorTimers_0045260e:
        TEST ecx, ecx
    AdvanceAIBehaviorTimers_00452610:
        JE AdvanceAIBehaviorTimers_00452618
    AdvanceAIBehaviorTimers_00452612:
        PUSH ebx
    AdvanceAIBehaviorTimers_00452613:
        CALL AdvanceAISelectBlocking
    AdvanceAIBehaviorTimers_00452618:
        MOV ecx, dword ptr [ebp + 0x148]
    AdvanceAIBehaviorTimers_0045261e:
        TEST ecx, ecx
    AdvanceAIBehaviorTimers_00452620:
        JE AdvanceAIBehaviorTimers_00452628
    AdvanceAIBehaviorTimers_00452622:
        PUSH ebx
    AdvanceAIBehaviorTimers_00452623:
        CALL AdvanceAISelectAttack
    AdvanceAIBehaviorTimers_00452628:
        MOV ecx, dword ptr [ebp + 0x14c]
    AdvanceAIBehaviorTimers_0045262e:
        TEST ecx, ecx
    AdvanceAIBehaviorTimers_00452630:
        JE AdvanceAIBehaviorTimers_00452638
    AdvanceAIBehaviorTimers_00452632:
        PUSH ebx
    AdvanceAIBehaviorTimers_00452633:
        CALL AdvanceAIWaitForHuman
    AdvanceAIBehaviorTimers_00452638:
        MOV ecx, dword ptr [ebp + 0x150]
    AdvanceAIBehaviorTimers_0045263e:
        TEST ecx, ecx
    AdvanceAIBehaviorTimers_00452640:
        JE AdvanceAIBehaviorTimers_00452648
    AdvanceAIBehaviorTimers_00452642:
        PUSH ebx
    AdvanceAIBehaviorTimers_00452643:
        CALL AdvanceAIAdjustToHuman
    AdvanceAIBehaviorTimers_00452648:
        POP ebx
    AdvanceAIBehaviorTimers_00452649:
        POP ebp
    AdvanceAIBehaviorTimers_0045264a:
        RET 4
    }
}
// END AI BEHAVIOR SOURCE KERNELS
}
