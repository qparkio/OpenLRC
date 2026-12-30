#include "GameShopLua.h"
#include "gui/GameCarViewer.h"
#include "ScriptSys/ScriptRuntime.h"
#include "ScriptSys/LuaMathValues.h"

namespace lrc::game::GameShopLua {
namespace {
float readFloat(lua_State* state, int argument) {
    return float(lua_tonumber(state, argument));
}
float readAngle(lua_State* state, int index = 1) {
    return float(CarViewerRadians(lua_tonumber(state, index)));
}
void readAnglePair(lua_State* state, float* result) {
    result[0] = readAngle(state);
    result[1] = readAngle(state, 2);
}
void readAngles(lua_State* state, NativeScoreVector* result) {
    *result = {readAngle(state), readAngle(state, 2), readAngle(state, 3)};
}
void readPoint(lua_State* state, NativeScoreVector* result) {
    *result = {readFloat(state, 1), readFloat(state, 2), readFloat(state, 3)};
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
