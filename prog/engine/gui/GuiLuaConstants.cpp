#include "GuiLuaConstants.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
// Provenance: full 8896-byte registrar at 0x0085DCB4, raw rscene.h.
// Names omitted by the decompiler were recovered from EDX at each call to
// 0x00619744; literal doubles from FLD operands; mutable sources from FILD.
// Reference lada.exe SHA-256: 809f75b584c6c06d16b0843903c9d98ce7e6c0bfa993eaff883ae0c053e9f724
// 208 numeric-subset writes: 157 literal, 51 dynamic. Do not sort/deduplicate.
// The full registrar interleaves function/class setup: omitted side effects mean
// this ordered numeric subset is not a reproduction of full registrar order.
// In particular PROPTYPE_BOOL is written twice in the original sequence.
constexpr GuiLuaConstant constants[] = {
    {"EVENT_HUB_PRE_LIST", 0.0, 0x009A1E1Cu}, // call 0x0085DCFA
    {"EVENT_HUB_OTHER_LIST", 0.0, 0x009A1E20u}, // call 0x0085DD13
    {"TIMESTEP_EVENT", 0.0, 0x009A1E18u}, // call 0x0085DD2C
    {"RECALC_GUI_RECT_EVENT", 0.0, 0x009A1DDCu}, // call 0x0085DD45
    {"RENDER_GUI_NODE_EVENT", 0.0, 0x009A1DE0u}, // call 0x0085DD5E
    {"GUI_HIDE_EVENT", 0.0, 0x009A1DE4u}, // call 0x0085DD77
    {"GUI_UNHIDE_EVENT", 0.0, 0x009A1DE8u}, // call 0x0085DD90
    {"GUI_MOUSE_EVENT", 0.0, 0x009A1DECu}, // call 0x0085DDA9
    {"GUI_PROCESS_MOUSE_EVENT", 0.0, 0x009A1DF0u}, // call 0x0085DDC2
    {"GUI_KEYBOARD_EVENT", 0.0, 0x009A1DFCu}, // call 0x0085DDDB
    {"GUI_PROCESS_KEYBOARD_EVENT", 0.0, 0x009A1E00u}, // call 0x0085DDF4
    {"SET_KEYBOARD_FOCUS_EVENT", 0.0, 0x009A1E08u}, // call 0x0085DE0D
    {"RELEASE_KEYBOARD_FOCUS_EVENT", 0.0, 0x009A1E0Cu}, // call 0x0085DE26
    {"GUI_HILITE_ON_EVENT", 0.0, 0x009A1E10u}, // call 0x0085DE3F
    {"GUI_HILITE_OFF_EVENT", 0.0, 0x009A1E14u}, // call 0x0085DE58
    {"GUI_BUTTON_UP_EVENT", 0.0, 0x00933BFCu}, // call 0x0085DE71
    {"GUI_BUTTON_DOWN_EVENT", 0.0, 0x00933BF8u}, // call 0x0085DE8A
    {"GUI_BUTTON_PRESSED_EVENT", 0.0, 0x00933C00u}, // call 0x0085DEA3
    {"GUI_BUTTON_DBLCLICK_EVENT", 0.0, 0x00933C04u}, // call 0x0085DEBC
    {"GUI_LIST_ITEM_SELECTED", 0.0, 0x00933BC4u}, // call 0x0085DED5
    {"GUI_LIST_ITEM_UNSELECTED", 0.0, 0x00933BC8u}, // call 0x0085DEEE
    {"GUI_LIST_ITEM_CHOOSEN", 0.0, 0x00933BCCu}, // call 0x0085DF07
    {"GUI_LIST_ITEM_CLICK", 0.0, 0x00933BD0u}, // call 0x0085DF20
    {"GUI_LIST_ITEM_DBLCLICK", 0.0, 0x00933BD4u}, // call 0x0085DF39
    {"GUI_LIST_ITEM_HILITE_ON_EVENT", 0.0, 0x00933BD8u}, // call 0x0085DF52
    {"GUI_LIST_ITEM_HILITE_OFF_EVENT", 0.0, 0x00933BDCu}, // call 0x0085DF6B
    {"GUI_SLIDER_POS_CHANGED", 0.0, 0x00933C20u}, // call 0x0085DF84
    {"GUI_SLIDER_POS_CHANGING", 0.0, 0x00933C24u}, // call 0x0085DF9D
    {"GUI_TEXT_EDIT_CHANGED", 0.0, 0x00933C10u}, // call 0x0085DFB6
    {"GUI_TEXT_EDIT_ENTER_KEY", 0.0, 0x00933C14u}, // call 0x0085DFCF
    {"STD_PC_INPUT_EVENT", 0.0, 0x009A1970u}, // call 0x0085DFE8
    {"MOUSE_MOVE_EVENT", 0.0, 0x009A1974u}, // call 0x0085E001
    {"MOUSE_WHEEL_UP_EVENT", 0.0, 0x009A1990u}, // call 0x0085E01A
    {"MOUSE_WHEEL_DOWN_EVENT", 0.0, 0x009A1994u}, // call 0x0085E033
    {"MOUSE_LBDOWN_EVENT", 0.0, 0x009A1978u}, // call 0x0085E04C
    {"MOUSE_RBDOWN_EVENT", 0.0, 0x009A197Cu}, // call 0x0085E065
    {"MOUSE_MBDOWN_EVENT", 0.0, 0x009A1980u}, // call 0x0085E07E
    {"MOUSE_LBUP_EVENT", 0.0, 0x009A1984u}, // call 0x0085E097
    {"MOUSE_RBUP_EVENT", 0.0, 0x009A1988u}, // call 0x0085E0B0
    {"MOUSE_MBUP_EVENT", 0.0, 0x009A198Cu}, // call 0x0085E0C9
    {"MOUSE_LB_DBLDOWN_EVENT", 0.0, 0x009A1998u}, // call 0x0085E0E2
    {"MOUSE_RB_DBLDOWN_EVENT", 0.0, 0x009A199Cu}, // call 0x0085E0FB
    {"MOUSE_MB_DBLDOWN_EVENT", 0.0, 0x009A19A0u}, // call 0x0085E114
    {"MOUSE_LB_DBLUP_EVENT", 0.0, 0x009A19A4u}, // call 0x0085E12D
    {"MOUSE_RB_DBLUP_EVENT", 0.0, 0x009A19A8u}, // call 0x0085E146
    {"MOUSE_MB_DBLUP_EVENT", 0.0, 0x009A19ACu}, // call 0x0085E15F
    {"KEYBOARD_UP_EVENT", 0.0, 0x009A19B0u}, // call 0x0085E178
    {"KEYBOARD_DOWN_EVENT", 0.0, 0x009A19B4u}, // call 0x0085E191
    {"KEYBOARD_REPEAT_EVENT", 0.0, 0x009A19B8u}, // call 0x0085E1AA
    {"GUI_CURSOR_NORMAL", 0.0, 0x00933404u}, // call 0x0085E1C3
    {"GUI_CURSOR_HIDDEN", 0.0, 0x00933408u}, // call 0x0085E1DC
    {"CONT_HANDLING", 0.0, 0}, // call 0x0085E1F5
    {"STOP_HANDLING", 1.0, 0}, // call 0x0085E20E
    {"STOP_HANDLING_FOR_NODE", 2.0, 0}, // call 0x0085E227
    {"DKEY_ESCAPE", 1.0, 0}, // call 0x0085EE19
    {"DKEY_1", 2.0, 0}, // call 0x0085EE32
    {"DKEY_2", 3.0, 0}, // call 0x0085EE4B
    {"DKEY_3", 4.0, 0}, // call 0x0085EE64
    {"DKEY_4", 5.0, 0}, // call 0x0085EE7D
    {"DKEY_5", 6.0, 0}, // call 0x0085EE96
    {"DKEY_6", 7.0, 0}, // call 0x0085EEAF
    {"DKEY_7", 8.0, 0}, // call 0x0085EEC8
    {"DKEY_8", 9.0, 0}, // call 0x0085EEE1
    {"DKEY_9", 10.0, 0}, // call 0x0085EEFA
    {"DKEY_0", 11.0, 0}, // call 0x0085EF13
    {"DKEY_MINUS", 12.0, 0}, // call 0x0085EF2C
    {"DKEY_EQUALS", 13.0, 0}, // call 0x0085EF45
    {"DKEY_BACK", 14.0, 0}, // call 0x0085EF5E
    {"DKEY_TAB", 15.0, 0}, // call 0x0085EF77
    {"DKEY_Q", 16.0, 0}, // call 0x0085EF90
    {"DKEY_W", 17.0, 0}, // call 0x0085EFA9
    {"DKEY_E", 18.0, 0}, // call 0x0085EFC2
    {"DKEY_R", 19.0, 0}, // call 0x0085EFDB
    {"DKEY_T", 20.0, 0}, // call 0x0085EFF4
    {"DKEY_Y", 21.0, 0}, // call 0x0085F00D
    {"DKEY_U", 22.0, 0}, // call 0x0085F026
    {"DKEY_I", 23.0, 0}, // call 0x0085F03F
    {"DKEY_O", 24.0, 0}, // call 0x0085F058
    {"DKEY_P", 25.0, 0}, // call 0x0085F071
    {"DKEY_LBRACKET", 26.0, 0}, // call 0x0085F08A
    {"DKEY_RBRACKET", 27.0, 0}, // call 0x0085F0A3
    {"DKEY_RETURN", 28.0, 0}, // call 0x0085F0BC
    {"DKEY_LCONTROL", 29.0, 0}, // call 0x0085F0D5
    {"DKEY_A", 30.0, 0}, // call 0x0085F0EE
    {"DKEY_S", 31.0, 0}, // call 0x0085F107
    {"DKEY_D", 32.0, 0}, // call 0x0085F120
    {"DKEY_F", 33.0, 0}, // call 0x0085F139
    {"DKEY_G", 34.0, 0}, // call 0x0085F152
    {"DKEY_H", 35.0, 0}, // call 0x0085F16B
    {"DKEY_J", 36.0, 0}, // call 0x0085F184
    {"DKEY_K", 37.0, 0}, // call 0x0085F19D
    {"DKEY_L", 38.0, 0}, // call 0x0085F1B6
    {"DKEY_SEMICOLON", 39.0, 0}, // call 0x0085F1CF
    {"DKEY_APOSTROPHE", 40.0, 0}, // call 0x0085F1E8
    {"DKEY_GRAVE", 41.0, 0}, // call 0x0085F201
    {"DKEY_LSHIFT", 42.0, 0}, // call 0x0085F21A
    {"DKEY_BACKSLASH", 43.0, 0}, // call 0x0085F233
    {"DKEY_Z", 44.0, 0}, // call 0x0085F24C
    {"DKEY_X", 45.0, 0}, // call 0x0085F265
    {"DKEY_C", 46.0, 0}, // call 0x0085F27E
    {"DKEY_V", 47.0, 0}, // call 0x0085F297
    {"DKEY_B", 48.0, 0}, // call 0x0085F2B0
    {"DKEY_N", 49.0, 0}, // call 0x0085F2C9
    {"DKEY_M", 50.0, 0}, // call 0x0085F2E2
    {"DKEY_COMMA", 51.0, 0}, // call 0x0085F2FB
    {"DKEY_PERIOD", 52.0, 0}, // call 0x0085F314
    {"DKEY_SLASH", 53.0, 0}, // call 0x0085F32D
    {"DKEY_RSHIFT", 54.0, 0}, // call 0x0085F346
    {"DKEY_MULTIPLY", 55.0, 0}, // call 0x0085F35F
    {"DKEY_LALT", 56.0, 0}, // call 0x0085F378
    {"DKEY_SPACE", 57.0, 0}, // call 0x0085F391
    {"DKEY_CAPITAL", 58.0, 0}, // call 0x0085F3AA
    {"DKEY_F1", 59.0, 0}, // call 0x0085F3C3
    {"DKEY_F2", 60.0, 0}, // call 0x0085F3DC
    {"DKEY_F3", 61.0, 0}, // call 0x0085F3F5
    {"DKEY_F4", 62.0, 0}, // call 0x0085F40E
    {"DKEY_F5", 63.0, 0}, // call 0x0085F427
    {"DKEY_F6", 64.0, 0}, // call 0x0085F440
    {"DKEY_F7", 65.0, 0}, // call 0x0085F459
    {"DKEY_F8", 66.0, 0}, // call 0x0085F472
    {"DKEY_F9", 67.0, 0}, // call 0x0085F48B
    {"DKEY_F10", 68.0, 0}, // call 0x0085F4A4
    {"DKEY_NUMLOCK", 69.0, 0}, // call 0x0085F4BD
    {"DKEY_SCROLL", 70.0, 0}, // call 0x0085F4D6
    {"DKEY_NUMPAD7", 71.0, 0}, // call 0x0085F4EF
    {"DKEY_NUMPAD8", 72.0, 0}, // call 0x0085F508
    {"DKEY_NUMPAD9", 73.0, 0}, // call 0x0085F521
    {"DKEY_SUBTRACT", 74.0, 0}, // call 0x0085F53A
    {"DKEY_NUMPAD4", 75.0, 0}, // call 0x0085F553
    {"DKEY_NUMPAD5", 76.0, 0}, // call 0x0085F56C
    {"DKEY_NUMPAD6", 77.0, 0}, // call 0x0085F585
    {"DKEY_ADD", 78.0, 0}, // call 0x0085F59E
    {"DKEY_NUMPAD1", 79.0, 0}, // call 0x0085F5B7
    {"DKEY_NUMPAD2", 80.0, 0}, // call 0x0085F5D0
    {"DKEY_NUMPAD3", 81.0, 0}, // call 0x0085F5E9
    {"DKEY_NUMPAD0", 82.0, 0}, // call 0x0085F602
    {"DKEY_DECIMAL", 83.0, 0}, // call 0x0085F61B
    {"DKEY_OEM_102", 86.0, 0}, // call 0x0085F634
    {"DKEY_F11", 87.0, 0}, // call 0x0085F64D
    {"DKEY_F12", 88.0, 0}, // call 0x0085F666
    {"DKEY_F13", 100.0, 0}, // call 0x0085F67F
    {"DKEY_F14", 101.0, 0}, // call 0x0085F698
    {"DKEY_F15", 102.0, 0}, // call 0x0085F6B1
    {"DKEY_KANA", 112.0, 0}, // call 0x0085F6CA
    {"DKEY_ABNT_C1", 115.0, 0}, // call 0x0085F6E3
    {"DKEY_CONVERT", 121.0, 0}, // call 0x0085F6FC
    {"DKEY_NOCONVERT", 123.0, 0}, // call 0x0085F715
    {"DKEY_YEN", 125.0, 0}, // call 0x0085F72E
    {"DKEY_ABNT_C2", 126.0, 0}, // call 0x0085F747
    {"DKEY_NUMPADEQUALS", 141.0, 0}, // call 0x0085F760
    {"DKEY_PREVTRACK", 144.0, 0}, // call 0x0085F779
    {"DKEY_AT", 145.0, 0}, // call 0x0085F792
    {"DKEY_COLON", 146.0, 0}, // call 0x0085F7AB
    {"DKEY_UNDERLINE", 147.0, 0}, // call 0x0085F7C4
    {"DKEY_KANJI", 148.0, 0}, // call 0x0085F7DD
    {"DKEY_STOP", 149.0, 0}, // call 0x0085F7F6
    {"DKEY_AX", 150.0, 0}, // call 0x0085F80F
    {"DKEY_UNLABELED", 151.0, 0}, // call 0x0085F828
    {"DKEY_NEXTTRACK", 153.0, 0}, // call 0x0085F841
    {"DKEY_NUMPADENTER", 156.0, 0}, // call 0x0085F85A
    {"DKEY_RCONTROL", 157.0, 0}, // call 0x0085F873
    {"DKEY_MUTE", 160.0, 0}, // call 0x0085F88C
    {"DKEY_CALCULATOR", 161.0, 0}, // call 0x0085F8A5
    {"DKEY_PLAYPAUSE", 162.0, 0}, // call 0x0085F8BE
    {"DKEY_MEDIASTOP", 164.0, 0}, // call 0x0085F8D7
    {"DKEY_VOLUMEDOWN", 174.0, 0}, // call 0x0085F8F0
    {"DKEY_VOLUMEUP", 176.0, 0}, // call 0x0085F909
    {"DKEY_WEBHOME", 178.0, 0}, // call 0x0085F922
    {"DKEY_NUMPADCOMMA", 179.0, 0}, // call 0x0085F93B
    {"DKEY_DIVIDE", 181.0, 0}, // call 0x0085F954
    {"DKEY_SYSRQ", 183.0, 0}, // call 0x0085F96D
    {"DKEY_RALT", 184.0, 0}, // call 0x0085F986
    {"DKEY_PAUSE", 197.0, 0}, // call 0x0085F99F
    {"DKEY_HOME", 199.0, 0}, // call 0x0085F9B8
    {"DKEY_UP", 200.0, 0}, // call 0x0085F9D1
    {"DKEY_PRIOR", 201.0, 0}, // call 0x0085F9EA
    {"DKEY_LEFT", 203.0, 0}, // call 0x0085FA03
    {"DKEY_RIGHT", 205.0, 0}, // call 0x0085FA1C
    {"DKEY_END", 207.0, 0}, // call 0x0085FA35
    {"DKEY_DOWN", 208.0, 0}, // call 0x0085FA4E
    {"DKEY_NEXT", 209.0, 0}, // call 0x0085FA67
    {"DKEY_INSERT", 210.0, 0}, // call 0x0085FA80
    {"DKEY_DELETE", 211.0, 0}, // call 0x0085FA99
    {"DKEY_LWIN", 219.0, 0}, // call 0x0085FAB2
    {"DKEY_RWIN", 220.0, 0}, // call 0x0085FACB
    {"DKEY_APPS", 221.0, 0}, // call 0x0085FAE4
    {"DKEY_POWER", 222.0, 0}, // call 0x0085FAFD
    {"DKEY_SLEEP", 223.0, 0}, // call 0x0085FB16
    {"DKEY_WAKE", 227.0, 0}, // call 0x0085FB2F
    {"DKEY_WEBSEARCH", 229.0, 0}, // call 0x0085FB48
    {"DKEY_WEBFAVORITES", 230.0, 0}, // call 0x0085FB61
    {"DKEY_WEBREFRESH", 231.0, 0}, // call 0x0085FB7A
    {"DKEY_WEBSTOP", 232.0, 0}, // call 0x0085FB93
    {"DKEY_WEBFORWARD", 233.0, 0}, // call 0x0085FBAC
    {"DKEY_WEBBACK", 234.0, 0}, // call 0x0085FBC5
    {"DKEY_MYCOMPUTER", 235.0, 0}, // call 0x0085FBDE
    {"DKEY_MAIL", 236.0, 0}, // call 0x0085FBF7
    {"DKEY_MEDIASELECT", 237.0, 0}, // call 0x0085FC10
    {"DKEY_MAX_BUTTONS", 238.0, 0}, // call 0x0085FC29
    {"PROPTYPE_NONE", 0.0, 0}, // call 0x0085FC42
    {"PROPTYPE_BOOL", 1.0, 0}, // call 0x0085FC5B
    {"PROPTYPE_INT", 2.0, 0}, // call 0x0085FC74
    {"PROPTYPE_BOOL", 1.0, 0}, // call 0x0085FC8D
    {"PROPTYPE_REAL", 3.0, 0}, // call 0x0085FCA6
    {"PROPTYPE_POINT3", 4.0, 0}, // call 0x0085FCBF
    {"PROPTYPE_E3DCOLOR", 5.0, 0}, // call 0x0085FCD8
    {"PROPTYPE_TEXT", 6.0, 0}, // call 0x0085FCF1
    {"PROPTYPE_SUBPROP", 7.0, 0}, // call 0x0085FD0A
};
constexpr std::size_t constantCount = sizeof(constants) / sizeof(constants[0]);

const GuiLuaDynamicValue* FindDynamic(const GuiLuaDynamicValue* values,
                                    std::size_t count, std::uint32_t address) {
    for (std::size_t i = 0; i < count; ++i)
        if (values[i].sourceAddress == address) return &values[i];
    return nullptr;
}
}

const GuiLuaConstant* EnumerateGuiLuaConstants(std::size_t& count) noexcept {
    count = constantCount;
    return constants;
}

int RegisterGuiLuaConstants(lua_State* state, const GuiLuaDynamicValue* values,
                            std::size_t valueCount) {
    if (!state) return 0;
    if (!values && valueCount != 0)
        return luaL_error(state, "GUI dynamic value table is null");
    // Validate table shape before any Lua writes, without snapshotting values.
    // Host callbacks may update value fields, but must keep addresses/storage
    // stable for the duration of registration.
    for (std::size_t i = 0; i < constantCount; ++i) {
        const auto& entry = constants[i];
        if (entry.dynamicSourceAddress == 0) continue;
        const auto* input = FindDynamic(values, valueCount, entry.dynamicSourceAddress);
        if (!input)
            return luaL_error(state, "Missing GUI dynamic value for %s", entry.name);
        for (std::size_t j = static_cast<std::size_t>(input - values) + 1;
             j < valueCount; ++j)
            if (values[j].sourceAddress == entry.dynamicSourceAddress)
                return luaL_error(state, "Duplicate GUI dynamic value for %s", entry.name);
    }
    // Helper 0x00619744: pushnumber; pushstring; insert(-2);
    // settable(LUA_GLOBALSINDEX=-10001). Lua 5.0.2 lua_setglobal expands
    // to that exact sequence after pushnumber. Ordinary settable overwrites
    // existing keys and invokes __newindex for absent keys; never use rawset.
    // No namespace table is created by this helper: these are global writes.
    for (std::size_t i = 0; i < constantCount; ++i) {
        const auto& entry = constants[i];
        const double value = entry.dynamicSourceAddress == 0 ? entry.value :
            static_cast<double>(FindDynamic(values, valueCount,
                                            entry.dynamicSourceAddress)->value);
        lua_pushnumber(state, static_cast<lua_Number>(value));
        lua_setglobal(state, entry.name);
    }
    return 0;
}

int RegisterGuiLuaConstants(lua_State* state, GuiLuaDynamicReader reader) {
    if (!state) return 0;
    if (!reader.read)
        return luaL_error(state, "GUI dynamic reader is null");
    // Same ordered writes and public Lua API as the table overload, but reads
    // the live source after all side effects of the preceding global write.
    for (const auto& entry : constants) {
        const double value = entry.dynamicSourceAddress == 0 ? entry.value :
            static_cast<double>(reader.read(reader.context,
                                            entry.dynamicSourceAddress));
        lua_pushnumber(state, static_cast<lua_Number>(value));
        lua_setglobal(state, entry.name);
    }
    return 0;
}

// Deliberately excluded from this numeric-only recovery:
// - 31 calls to 0x006196F8 (gui function table), 41 class registrar calls;
// - CutScenePoint class/metatable setup and optional native binding at 0x933400;
// - helpers 0x005C1A7C / 0x00803184 and final scale.setDest invocation
//   with runtime dimensions from 0x005CDE40 / 0x005CDE48.
// 0x006196F8 gets an existing global table, sets a named closure via
// settable(-3), then pops it; it does not create the table. Those callback
// bodies and class bindings are outside this API, with no stub placeholders.
}

