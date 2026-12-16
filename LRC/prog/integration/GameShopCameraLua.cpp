#include "GameShopLua.h"
#include "gui/GameCarViewer.h"
#include "ScriptSys/ScriptRuntime.h"
#include "ScriptSys/LuaMathValues.h"

namespace lrc::game::GameShopLua {
namespace {
const float pi = 3.1415927410125732421875f; //008fc548..588, distinct identical native float cells
const float degrees = 180.0f;
float readFloat(lua_State* state, std::int32_t argument) {
    float result;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fstp result
    }
    return result;
}
float readAngle(lua_State* state) {
    float result;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fld pi
        fmulp st(1), st(0)
        fdiv degrees
        fstp result
    }
    return result;
}
void readAnglePair(lua_State* state, float* result) {
    double first;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fstp first
        push 2
        push state
        call lua_tonumber
        add esp, 8
        fld pi
        fmul st(1), st(0)
        fld first
        fmulp st(1), st(0)
        fld degrees
        fdiv st(1), st(0)
        fdivp st(2), st(0)
        mov eax, result
        fstp dword ptr [eax]
        fstp dword ptr [eax+4]
    }
}
void readAngles(lua_State* state, NativeScoreVector* result) {
    double first, second;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fstp first
        push 2
        push state
        call lua_tonumber
        add esp, 8
        fstp second
        push 3
        push state
        call lua_tonumber
        add esp, 8
        fld pi
        fmul st(1), st(0)
        fld first
        fmul st(0), st(1)
        fld second
        fmulp st(2), st(0)
        fld degrees
        fdiv st(1), st(0)
        fdiv st(2), st(0)
        fdivp st(3), st(0)
        mov eax, result
        fstp dword ptr [eax]
        fstp dword ptr [eax+4]
        fstp dword ptr [eax+8]
    }
}
void readPoint(lua_State* state, NativeScoreVector* result) {
    double first, second;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fstp first
        push 2
        push state
        call lua_tonumber
        add esp, 8
        fstp second
        push 3
        push state
        call lua_tonumber
        add esp, 8
        fld first
        mov eax, result
        fstp dword ptr [eax]
        fld second
        fstp dword ptr [eax+4]
        fstp dword ptr [eax+8]
    }
}
}
int shop_carViewerChangePsi(lua_State* state) { //0052770c
    NativeScoreVector value{readAngle(state), 0.0f, 0.0f};
    ChangeCarViewerAngles(&value); return 0;
}
int shop_carViewerChangeTeta(lua_State* state) { //00527744
    NativeScoreVector value{0.0f, readAngle(state), 0.0f};
    ChangeCarViewerAngles(&value); return 0;
}
int shop_carViewerChangeFoV(lua_State* state) { //0052777c
    NativeScoreVector value{0.0f, 0.0f, readAngle(state)};
    ChangeCarViewerAngles(&value); return 0;
}
int shop_carViewerJumpToDest(lua_State*) { JumpCarViewerAngles(); return 0; } //005277b4
int shop_carViewerSetDest(lua_State* state) { //005277bc
    NativeScoreVector value;
    readAngles(state, &value); SetCarViewerDestination(&value); return 0;
}
int shop_carViewerSetLookTo(lua_State* state) { //00527918
    NativeScoreVector value;
    readPoint(state, &value); SetCarViewerLookTo(&value); return 0;
}
int shop_carViewerSetVelFromTime(lua_State* state) { //0052796c
    SetCarViewerVelocityFromTime(readFloat(state, 1)); return 0;
}
int shop_carViewerSetRadius(lua_State* state) { //00527984
    SetCarViewerRadius(readFloat(state, 1)); return 0;
}
int shop_carViewerSetPsiLim(lua_State* state) { //00527828
    float value[2]; readAnglePair(state, value); SetCarViewerPsiLimits(value); return 0;
}
int shop_carViewerSetTetaLim(lua_State* state) { //00527878
    float value[2]; readAnglePair(state, value); SetCarViewerTetaLimits(value); return 0;
}
int shop_carViewerSetFovLim(lua_State* state) { //005278c8
    float value[2]; readAnglePair(state, value); SetCarViewerFovLimits(value); return 0;
}
int shop_setShopCameraOffset(lua_State* state) { //0052d39c
    std::uint8_t immediate = 1;
    if (lua_gettop(state) > 1) immediate = lua_toboolean(state, 2) != 0;
    const auto value = dagor::script::readVector3(state, 1);
    const NativeScoreVector offset{value.x, value.y, value.z};
    SetCarViewerOffset(&offset, immediate);
    return 0;
}
}
