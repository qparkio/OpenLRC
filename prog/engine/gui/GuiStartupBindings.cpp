#include "GuiStartupBindings.h"
#include "../ScriptSys/ScriptRuntime.h"
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
enum class Kind { Number, Function, Class };
struct Registration { Kind kind; std::size_t numberIndex; const char* name; std::uint32_t address; };
// Ordered direct numeric/function/delegated-class sites from the independent
// binary-backed inventory. Inline CutScenePoint, cursor and boot operations are
// outside this startup composition. No unresolved callback is fabricated.
constexpr Registration registrations[] = {
    {Kind::Number, 0, nullptr, 0}, // EVENT_HUB_PRE_LIST 0x0085DCFA
    {Kind::Number, 1, nullptr, 0}, // EVENT_HUB_OTHER_LIST 0x0085DD13
    {Kind::Number, 2, nullptr, 0}, // TIMESTEP_EVENT 0x0085DD2C
    {Kind::Number, 3, nullptr, 0}, // RECALC_GUI_RECT_EVENT 0x0085DD45
    {Kind::Number, 4, nullptr, 0}, // RENDER_GUI_NODE_EVENT 0x0085DD5E
    {Kind::Number, 5, nullptr, 0}, // GUI_HIDE_EVENT 0x0085DD77
    {Kind::Number, 6, nullptr, 0}, // GUI_UNHIDE_EVENT 0x0085DD90
    {Kind::Number, 7, nullptr, 0}, // GUI_MOUSE_EVENT 0x0085DDA9
    {Kind::Number, 8, nullptr, 0}, // GUI_PROCESS_MOUSE_EVENT 0x0085DDC2
    {Kind::Number, 9, nullptr, 0}, // GUI_KEYBOARD_EVENT 0x0085DDDB
    {Kind::Number, 10, nullptr, 0}, // GUI_PROCESS_KEYBOARD_EVENT 0x0085DDF4
    {Kind::Number, 11, nullptr, 0}, // SET_KEYBOARD_FOCUS_EVENT 0x0085DE0D
    {Kind::Number, 12, nullptr, 0}, // RELEASE_KEYBOARD_FOCUS_EVENT 0x0085DE26
    {Kind::Number, 13, nullptr, 0}, // GUI_HILITE_ON_EVENT 0x0085DE3F
    {Kind::Number, 14, nullptr, 0}, // GUI_HILITE_OFF_EVENT 0x0085DE58
    {Kind::Number, 15, nullptr, 0}, // GUI_BUTTON_UP_EVENT 0x0085DE71
    {Kind::Number, 16, nullptr, 0}, // GUI_BUTTON_DOWN_EVENT 0x0085DE8A
    {Kind::Number, 17, nullptr, 0}, // GUI_BUTTON_PRESSED_EVENT 0x0085DEA3
    {Kind::Number, 18, nullptr, 0}, // GUI_BUTTON_DBLCLICK_EVENT 0x0085DEBC
    {Kind::Number, 19, nullptr, 0}, // GUI_LIST_ITEM_SELECTED 0x0085DED5
    {Kind::Number, 20, nullptr, 0}, // GUI_LIST_ITEM_UNSELECTED 0x0085DEEE
    {Kind::Number, 21, nullptr, 0}, // GUI_LIST_ITEM_CHOOSEN 0x0085DF07
    {Kind::Number, 22, nullptr, 0}, // GUI_LIST_ITEM_CLICK 0x0085DF20
    {Kind::Number, 23, nullptr, 0}, // GUI_LIST_ITEM_DBLCLICK 0x0085DF39
    {Kind::Number, 24, nullptr, 0}, // GUI_LIST_ITEM_HILITE_ON_EVENT 0x0085DF52
    {Kind::Number, 25, nullptr, 0}, // GUI_LIST_ITEM_HILITE_OFF_EVENT 0x0085DF6B
    {Kind::Number, 26, nullptr, 0}, // GUI_SLIDER_POS_CHANGED 0x0085DF84
    {Kind::Number, 27, nullptr, 0}, // GUI_SLIDER_POS_CHANGING 0x0085DF9D
    {Kind::Number, 28, nullptr, 0}, // GUI_TEXT_EDIT_CHANGED 0x0085DFB6
    {Kind::Number, 29, nullptr, 0}, // GUI_TEXT_EDIT_ENTER_KEY 0x0085DFCF
    {Kind::Number, 30, nullptr, 0}, // STD_PC_INPUT_EVENT 0x0085DFE8
    {Kind::Number, 31, nullptr, 0}, // MOUSE_MOVE_EVENT 0x0085E001
    {Kind::Number, 32, nullptr, 0}, // MOUSE_WHEEL_UP_EVENT 0x0085E01A
    {Kind::Number, 33, nullptr, 0}, // MOUSE_WHEEL_DOWN_EVENT 0x0085E033
    {Kind::Number, 34, nullptr, 0}, // MOUSE_LBDOWN_EVENT 0x0085E04C
    {Kind::Number, 35, nullptr, 0}, // MOUSE_RBDOWN_EVENT 0x0085E065
    {Kind::Number, 36, nullptr, 0}, // MOUSE_MBDOWN_EVENT 0x0085E07E
    {Kind::Number, 37, nullptr, 0}, // MOUSE_LBUP_EVENT 0x0085E097
    {Kind::Number, 38, nullptr, 0}, // MOUSE_RBUP_EVENT 0x0085E0B0
    {Kind::Number, 39, nullptr, 0}, // MOUSE_MBUP_EVENT 0x0085E0C9
    {Kind::Number, 40, nullptr, 0}, // MOUSE_LB_DBLDOWN_EVENT 0x0085E0E2
    {Kind::Number, 41, nullptr, 0}, // MOUSE_RB_DBLDOWN_EVENT 0x0085E0FB
    {Kind::Number, 42, nullptr, 0}, // MOUSE_MB_DBLDOWN_EVENT 0x0085E114
    {Kind::Number, 43, nullptr, 0}, // MOUSE_LB_DBLUP_EVENT 0x0085E12D
    {Kind::Number, 44, nullptr, 0}, // MOUSE_RB_DBLUP_EVENT 0x0085E146
    {Kind::Number, 45, nullptr, 0}, // MOUSE_MB_DBLUP_EVENT 0x0085E15F
    {Kind::Number, 46, nullptr, 0}, // KEYBOARD_UP_EVENT 0x0085E178
    {Kind::Number, 47, nullptr, 0}, // KEYBOARD_DOWN_EVENT 0x0085E191
    {Kind::Number, 48, nullptr, 0}, // KEYBOARD_REPEAT_EVENT 0x0085E1AA
    {Kind::Number, 49, nullptr, 0}, // GUI_CURSOR_NORMAL 0x0085E1C3
    {Kind::Number, 50, nullptr, 0}, // GUI_CURSOR_HIDDEN 0x0085E1DC
    {Kind::Number, 51, nullptr, 0}, // CONT_HANDLING 0x0085E1F5
    {Kind::Number, 52, nullptr, 0}, // STOP_HANDLING 0x0085E20E
    {Kind::Number, 53, nullptr, 0}, // STOP_HANDLING_FOR_NODE 0x0085E227
    {Kind::Function, 0, "getGroupsNumber", 0x0085A0C4u}, // 0x0085E23E
    {Kind::Function, 0, "getGroupName", 0x0085A0F0u}, // 0x0085E255
    {Kind::Function, 0, "getShortcutsNumber", 0x0085A13Cu}, // 0x0085E26C
    {Kind::Function, 0, "getShortcutName", 0x0085A194u}, // 0x0085E283
    {Kind::Function, 0, "getButtonsNumber", 0x0085A210u}, // 0x0085E29A
    {Kind::Function, 0, "getButtonName", 0x0085A298u}, // 0x0085E2B1
    {Kind::Function, 0, "getButtonNameById", 0x0085A4ECu}, // 0x0085E2C8
    {Kind::Function, 0, "removeButton", 0x0085A568u}, // 0x0085E2DF
    {Kind::Function, 0, "addRenderer", 0x0085A7E0u}, // 0x0085E2F6
    {Kind::Function, 0, "removeRenderer", 0x0085AEDCu}, // 0x0085E30D
    {Kind::Function, 0, "removeShortcuts", 0x0085A60Cu}, // 0x0085E324
    {Kind::Function, 0, "getShortcutsText", 0x0085A67Cu}, // 0x0085E33B
    {Kind::Function, 0, "addShortcut", 0x0085AF4Cu}, // 0x0085E352
    {Kind::Function, 0, "removeShortcut", 0x0085B110u}, // 0x0085E369
    {Kind::Function, 0, "inputShortcut", 0x0085BB38u}, // 0x0085E380
    {Kind::Function, 0, "getShortcutButtons", 0x0085C3B0u}, // 0x0085E397
    {Kind::Function, 0, "loadShortcuts", 0x0085B2D4u}, // 0x0085E3AE
    {Kind::Function, 0, "saveShortcuts", 0x0085B33Cu}, // 0x0085E3C5
    {Kind::Function, 0, "inputAndAddShortcut", 0x0085B3BCu}, // 0x0085E3DC
    {Kind::Function, 0, "checkShortcut", 0x0085C530u}, // 0x0085E3F3
    {Kind::Function, 0, "resetShortcuts", 0x0085CCB0u}, // 0x0085E40A
    {Kind::Function, 0, "getMainWindowRoot", 0x0085CD14u}, // 0x0085E421
    {Kind::Function, 0, "modalCycle", 0x0085CD4Cu}, // 0x0085E438
    {Kind::Function, 0, "getMouseCapture", 0x0085CD54u}, // 0x0085E44F
    {Kind::Function, 0, "setMouseCapture", 0x0085CD78u}, // 0x0085E466
    {Kind::Function, 0, "getKeyboardFocus", 0x0085D430u}, // 0x0085E47D
    {Kind::Function, 0, "setKeyboardFocus", 0x0085D454u}, // 0x0085E494
    {Kind::Function, 0, "getPicSize", 0x0085DB0Cu}, // 0x0085E4AB
    {Kind::Function, 0, "getTextSize", 0x0085DB94u}, // 0x0085E4C2
    {Kind::Function, 0, "calcMultilineTextHeight", 0x005E45E8u}, // 0x0085E4D9
    {Kind::Function, 0, "playClickSound", 0x0085DC74u}, // 0x0085E4F0
    {Kind::Class, 0, "GuiBitmapFont", 0x0088D2C0u}, // 0x0085E4F8
    {Kind::Class, 0, "PropertiesAccess", 0x0085FF74u}, // 0x0085E500
    {Kind::Class, 0, "Event", 0x008608ECu}, // 0x0085E508
    {Kind::Class, 0, "PassUpEvent", 0x008612C4u}, // 0x0085E510
    {Kind::Class, 0, "EventWithText", 0x00861CCCu}, // 0x0085E518
    {Kind::Class, 0, "StdPcInputEvent", 0x008626ECu}, // 0x0085E520
    {Kind::Class, 0, "TimeStepEvent", 0x00863150u}, // 0x0085E528
    {Kind::Class, 0, "GuiDistance", 0x00863B70u}, // 0x0085E530
    {Kind::Class, 0, "EventHandlerNode", 0x008645BCu}, // 0x0085E538
    {Kind::Class, 0, "EventHandlerHub", 0x00864F7Cu}, // 0x0085E540
    {Kind::Class, 0, "GuiRenderer", 0x00865990u}, // 0x0085E548
    {Kind::Class, 0, "StdGuiButtonRenderer", 0x008663BCu}, // 0x0085E550
    {Kind::Class, 0, "StdGuiVisualListRenderer", 0x00866E58u}, // 0x0085E558
    {Kind::Class, 0, "StdGuiTextEditRenderer", 0x00867904u}, // 0x0085E560
    {Kind::Class, 0, "StdGuiSliderRenderer", 0x00880F1Cu}, // 0x0085E568
    {Kind::Class, 0, "StdGuiNodeListRenderer", 0x008683B8u}, // 0x0085E570
    {Kind::Class, 0, "GuiNode", 0x00868E6Cu}, // 0x0085E578
    {Kind::Class, 0, "GuiButton", 0x008698D4u}, // 0x0085E580
    {Kind::Class, 0, "GuiTextEdit", 0x0086A324u}, // 0x0085E588
    {Kind::Class, 0, "GuiVisualListExt", 0x0086AD24u}, // 0x0085E590
    {Kind::Class, 0, "GuiVisualList", 0x0086B794u}, // 0x0085E598
    {Kind::Class, 0, "GuiVisualListEvent", 0x0086C1F4u}, // 0x0085E5A0
    {Kind::Class, 0, "GuiSlider", 0x0086CC3Cu}, // 0x0085E5A8
    {Kind::Class, 0, "GuiNodeList", 0x0086D644u}, // 0x0085E5B0
    {Kind::Class, 0, "GuiPropEdit", 0x0086E08Cu}, // 0x0085E5B8
    {Kind::Class, 0, "GuiPropEditEvent", 0x0086EAECu}, // 0x0085E5C0
    {Kind::Class, 0, "GuiHierList", 0x0086F51Cu}, // 0x0085E5C8
    {Kind::Class, 0, "GuiFileList", 0x0086FF54u}, // 0x0085E5D0
    {Kind::Class, 0, "GuiVisual", 0x0087096Cu}, // 0x0085E5D8
    {Kind::Class, 0, "StdGuiBoxVisual", 0x008713A0u}, // 0x0085E5E0
    {Kind::Class, 0, "StdGuiSimpleTextVisual", 0x00871E1Cu}, // 0x0085E5E8
    {Kind::Class, 0, "StdGuiTextVisual", 0x0087288Cu}, // 0x0085E5F0
    {Kind::Class, 0, "GuiHLSwitchVisual", 0x008732D4u}, // 0x0085E5F8
    {Kind::Class, 0, "StdGuiPictureVisual", 0x00873D68u}, // 0x0085E600
    {Kind::Class, 0, "GuiTextureTextVisual", 0x008747F4u}, // 0x0085E608
    {Kind::Class, 0, "GuiMorphingVisual", 0x0087524Cu}, // 0x0085E610
    {Kind::Class, 0, "StdGuiGraphVisual", 0x00875CE0u}, // 0x0085E618
    {Kind::Class, 0, "GuiTilerVisual", 0x00876774u}, // 0x0085E620
    {Kind::Class, 0, "CutSceneTrack", 0x0087720Cu}, // 0x0085E628
    {Kind::Class, 0, "CutSceneAction", 0x00877BBCu}, // 0x0085E630
    {Kind::Class, 0, "CutSceneActor", 0x00878538u}, // 0x0085E638
    {Kind::Number, 54, nullptr, 0}, // DKEY_ESCAPE 0x0085EE19
    {Kind::Number, 55, nullptr, 0}, // DKEY_1 0x0085EE32
    {Kind::Number, 56, nullptr, 0}, // DKEY_2 0x0085EE4B
    {Kind::Number, 57, nullptr, 0}, // DKEY_3 0x0085EE64
    {Kind::Number, 58, nullptr, 0}, // DKEY_4 0x0085EE7D
    {Kind::Number, 59, nullptr, 0}, // DKEY_5 0x0085EE96
    {Kind::Number, 60, nullptr, 0}, // DKEY_6 0x0085EEAF
    {Kind::Number, 61, nullptr, 0}, // DKEY_7 0x0085EEC8
    {Kind::Number, 62, nullptr, 0}, // DKEY_8 0x0085EEE1
    {Kind::Number, 63, nullptr, 0}, // DKEY_9 0x0085EEFA
    {Kind::Number, 64, nullptr, 0}, // DKEY_0 0x0085EF13
    {Kind::Number, 65, nullptr, 0}, // DKEY_MINUS 0x0085EF2C
    {Kind::Number, 66, nullptr, 0}, // DKEY_EQUALS 0x0085EF45
    {Kind::Number, 67, nullptr, 0}, // DKEY_BACK 0x0085EF5E
    {Kind::Number, 68, nullptr, 0}, // DKEY_TAB 0x0085EF77
    {Kind::Number, 69, nullptr, 0}, // DKEY_Q 0x0085EF90
    {Kind::Number, 70, nullptr, 0}, // DKEY_W 0x0085EFA9
    {Kind::Number, 71, nullptr, 0}, // DKEY_E 0x0085EFC2
    {Kind::Number, 72, nullptr, 0}, // DKEY_R 0x0085EFDB
    {Kind::Number, 73, nullptr, 0}, // DKEY_T 0x0085EFF4
    {Kind::Number, 74, nullptr, 0}, // DKEY_Y 0x0085F00D
    {Kind::Number, 75, nullptr, 0}, // DKEY_U 0x0085F026
    {Kind::Number, 76, nullptr, 0}, // DKEY_I 0x0085F03F
    {Kind::Number, 77, nullptr, 0}, // DKEY_O 0x0085F058
    {Kind::Number, 78, nullptr, 0}, // DKEY_P 0x0085F071
    {Kind::Number, 79, nullptr, 0}, // DKEY_LBRACKET 0x0085F08A
    {Kind::Number, 80, nullptr, 0}, // DKEY_RBRACKET 0x0085F0A3
    {Kind::Number, 81, nullptr, 0}, // DKEY_RETURN 0x0085F0BC
    {Kind::Number, 82, nullptr, 0}, // DKEY_LCONTROL 0x0085F0D5
    {Kind::Number, 83, nullptr, 0}, // DKEY_A 0x0085F0EE
    {Kind::Number, 84, nullptr, 0}, // DKEY_S 0x0085F107
    {Kind::Number, 85, nullptr, 0}, // DKEY_D 0x0085F120
    {Kind::Number, 86, nullptr, 0}, // DKEY_F 0x0085F139
    {Kind::Number, 87, nullptr, 0}, // DKEY_G 0x0085F152
    {Kind::Number, 88, nullptr, 0}, // DKEY_H 0x0085F16B
    {Kind::Number, 89, nullptr, 0}, // DKEY_J 0x0085F184
    {Kind::Number, 90, nullptr, 0}, // DKEY_K 0x0085F19D
    {Kind::Number, 91, nullptr, 0}, // DKEY_L 0x0085F1B6
    {Kind::Number, 92, nullptr, 0}, // DKEY_SEMICOLON 0x0085F1CF
    {Kind::Number, 93, nullptr, 0}, // DKEY_APOSTROPHE 0x0085F1E8
    {Kind::Number, 94, nullptr, 0}, // DKEY_GRAVE 0x0085F201
    {Kind::Number, 95, nullptr, 0}, // DKEY_LSHIFT 0x0085F21A
    {Kind::Number, 96, nullptr, 0}, // DKEY_BACKSLASH 0x0085F233
    {Kind::Number, 97, nullptr, 0}, // DKEY_Z 0x0085F24C
    {Kind::Number, 98, nullptr, 0}, // DKEY_X 0x0085F265
    {Kind::Number, 99, nullptr, 0}, // DKEY_C 0x0085F27E
    {Kind::Number, 100, nullptr, 0}, // DKEY_V 0x0085F297
    {Kind::Number, 101, nullptr, 0}, // DKEY_B 0x0085F2B0
    {Kind::Number, 102, nullptr, 0}, // DKEY_N 0x0085F2C9
    {Kind::Number, 103, nullptr, 0}, // DKEY_M 0x0085F2E2
    {Kind::Number, 104, nullptr, 0}, // DKEY_COMMA 0x0085F2FB
    {Kind::Number, 105, nullptr, 0}, // DKEY_PERIOD 0x0085F314
    {Kind::Number, 106, nullptr, 0}, // DKEY_SLASH 0x0085F32D
    {Kind::Number, 107, nullptr, 0}, // DKEY_RSHIFT 0x0085F346
    {Kind::Number, 108, nullptr, 0}, // DKEY_MULTIPLY 0x0085F35F
    {Kind::Number, 109, nullptr, 0}, // DKEY_LALT 0x0085F378
    {Kind::Number, 110, nullptr, 0}, // DKEY_SPACE 0x0085F391
    {Kind::Number, 111, nullptr, 0}, // DKEY_CAPITAL 0x0085F3AA
    {Kind::Number, 112, nullptr, 0}, // DKEY_F1 0x0085F3C3
    {Kind::Number, 113, nullptr, 0}, // DKEY_F2 0x0085F3DC
    {Kind::Number, 114, nullptr, 0}, // DKEY_F3 0x0085F3F5
    {Kind::Number, 115, nullptr, 0}, // DKEY_F4 0x0085F40E
    {Kind::Number, 116, nullptr, 0}, // DKEY_F5 0x0085F427
    {Kind::Number, 117, nullptr, 0}, // DKEY_F6 0x0085F440
    {Kind::Number, 118, nullptr, 0}, // DKEY_F7 0x0085F459
    {Kind::Number, 119, nullptr, 0}, // DKEY_F8 0x0085F472
    {Kind::Number, 120, nullptr, 0}, // DKEY_F9 0x0085F48B
    {Kind::Number, 121, nullptr, 0}, // DKEY_F10 0x0085F4A4
    {Kind::Number, 122, nullptr, 0}, // DKEY_NUMLOCK 0x0085F4BD
    {Kind::Number, 123, nullptr, 0}, // DKEY_SCROLL 0x0085F4D6
    {Kind::Number, 124, nullptr, 0}, // DKEY_NUMPAD7 0x0085F4EF
    {Kind::Number, 125, nullptr, 0}, // DKEY_NUMPAD8 0x0085F508
    {Kind::Number, 126, nullptr, 0}, // DKEY_NUMPAD9 0x0085F521
    {Kind::Number, 127, nullptr, 0}, // DKEY_SUBTRACT 0x0085F53A
    {Kind::Number, 128, nullptr, 0}, // DKEY_NUMPAD4 0x0085F553
    {Kind::Number, 129, nullptr, 0}, // DKEY_NUMPAD5 0x0085F56C
    {Kind::Number, 130, nullptr, 0}, // DKEY_NUMPAD6 0x0085F585
    {Kind::Number, 131, nullptr, 0}, // DKEY_ADD 0x0085F59E
    {Kind::Number, 132, nullptr, 0}, // DKEY_NUMPAD1 0x0085F5B7
    {Kind::Number, 133, nullptr, 0}, // DKEY_NUMPAD2 0x0085F5D0
    {Kind::Number, 134, nullptr, 0}, // DKEY_NUMPAD3 0x0085F5E9
    {Kind::Number, 135, nullptr, 0}, // DKEY_NUMPAD0 0x0085F602
    {Kind::Number, 136, nullptr, 0}, // DKEY_DECIMAL 0x0085F61B
    {Kind::Number, 137, nullptr, 0}, // DKEY_OEM_102 0x0085F634
    {Kind::Number, 138, nullptr, 0}, // DKEY_F11 0x0085F64D
    {Kind::Number, 139, nullptr, 0}, // DKEY_F12 0x0085F666
    {Kind::Number, 140, nullptr, 0}, // DKEY_F13 0x0085F67F
    {Kind::Number, 141, nullptr, 0}, // DKEY_F14 0x0085F698
    {Kind::Number, 142, nullptr, 0}, // DKEY_F15 0x0085F6B1
    {Kind::Number, 143, nullptr, 0}, // DKEY_KANA 0x0085F6CA
    {Kind::Number, 144, nullptr, 0}, // DKEY_ABNT_C1 0x0085F6E3
    {Kind::Number, 145, nullptr, 0}, // DKEY_CONVERT 0x0085F6FC
    {Kind::Number, 146, nullptr, 0}, // DKEY_NOCONVERT 0x0085F715
    {Kind::Number, 147, nullptr, 0}, // DKEY_YEN 0x0085F72E
    {Kind::Number, 148, nullptr, 0}, // DKEY_ABNT_C2 0x0085F747
    {Kind::Number, 149, nullptr, 0}, // DKEY_NUMPADEQUALS 0x0085F760
    {Kind::Number, 150, nullptr, 0}, // DKEY_PREVTRACK 0x0085F779
    {Kind::Number, 151, nullptr, 0}, // DKEY_AT 0x0085F792
    {Kind::Number, 152, nullptr, 0}, // DKEY_COLON 0x0085F7AB
    {Kind::Number, 153, nullptr, 0}, // DKEY_UNDERLINE 0x0085F7C4
    {Kind::Number, 154, nullptr, 0}, // DKEY_KANJI 0x0085F7DD
    {Kind::Number, 155, nullptr, 0}, // DKEY_STOP 0x0085F7F6
    {Kind::Number, 156, nullptr, 0}, // DKEY_AX 0x0085F80F
    {Kind::Number, 157, nullptr, 0}, // DKEY_UNLABELED 0x0085F828
    {Kind::Number, 158, nullptr, 0}, // DKEY_NEXTTRACK 0x0085F841
    {Kind::Number, 159, nullptr, 0}, // DKEY_NUMPADENTER 0x0085F85A
    {Kind::Number, 160, nullptr, 0}, // DKEY_RCONTROL 0x0085F873
    {Kind::Number, 161, nullptr, 0}, // DKEY_MUTE 0x0085F88C
    {Kind::Number, 162, nullptr, 0}, // DKEY_CALCULATOR 0x0085F8A5
    {Kind::Number, 163, nullptr, 0}, // DKEY_PLAYPAUSE 0x0085F8BE
    {Kind::Number, 164, nullptr, 0}, // DKEY_MEDIASTOP 0x0085F8D7
    {Kind::Number, 165, nullptr, 0}, // DKEY_VOLUMEDOWN 0x0085F8F0
    {Kind::Number, 166, nullptr, 0}, // DKEY_VOLUMEUP 0x0085F909
    {Kind::Number, 167, nullptr, 0}, // DKEY_WEBHOME 0x0085F922
    {Kind::Number, 168, nullptr, 0}, // DKEY_NUMPADCOMMA 0x0085F93B
    {Kind::Number, 169, nullptr, 0}, // DKEY_DIVIDE 0x0085F954
    {Kind::Number, 170, nullptr, 0}, // DKEY_SYSRQ 0x0085F96D
    {Kind::Number, 171, nullptr, 0}, // DKEY_RALT 0x0085F986
    {Kind::Number, 172, nullptr, 0}, // DKEY_PAUSE 0x0085F99F
    {Kind::Number, 173, nullptr, 0}, // DKEY_HOME 0x0085F9B8
    {Kind::Number, 174, nullptr, 0}, // DKEY_UP 0x0085F9D1
    {Kind::Number, 175, nullptr, 0}, // DKEY_PRIOR 0x0085F9EA
    {Kind::Number, 176, nullptr, 0}, // DKEY_LEFT 0x0085FA03
    {Kind::Number, 177, nullptr, 0}, // DKEY_RIGHT 0x0085FA1C
    {Kind::Number, 178, nullptr, 0}, // DKEY_END 0x0085FA35
    {Kind::Number, 179, nullptr, 0}, // DKEY_DOWN 0x0085FA4E
    {Kind::Number, 180, nullptr, 0}, // DKEY_NEXT 0x0085FA67
    {Kind::Number, 181, nullptr, 0}, // DKEY_INSERT 0x0085FA80
    {Kind::Number, 182, nullptr, 0}, // DKEY_DELETE 0x0085FA99
    {Kind::Number, 183, nullptr, 0}, // DKEY_LWIN 0x0085FAB2
    {Kind::Number, 184, nullptr, 0}, // DKEY_RWIN 0x0085FACB
    {Kind::Number, 185, nullptr, 0}, // DKEY_APPS 0x0085FAE4
    {Kind::Number, 186, nullptr, 0}, // DKEY_POWER 0x0085FAFD
    {Kind::Number, 187, nullptr, 0}, // DKEY_SLEEP 0x0085FB16
    {Kind::Number, 188, nullptr, 0}, // DKEY_WAKE 0x0085FB2F
    {Kind::Number, 189, nullptr, 0}, // DKEY_WEBSEARCH 0x0085FB48
    {Kind::Number, 190, nullptr, 0}, // DKEY_WEBFAVORITES 0x0085FB61
    {Kind::Number, 191, nullptr, 0}, // DKEY_WEBREFRESH 0x0085FB7A
    {Kind::Number, 192, nullptr, 0}, // DKEY_WEBSTOP 0x0085FB93
    {Kind::Number, 193, nullptr, 0}, // DKEY_WEBFORWARD 0x0085FBAC
    {Kind::Number, 194, nullptr, 0}, // DKEY_WEBBACK 0x0085FBC5
    {Kind::Number, 195, nullptr, 0}, // DKEY_MYCOMPUTER 0x0085FBDE
    {Kind::Number, 196, nullptr, 0}, // DKEY_MAIL 0x0085FBF7
    {Kind::Number, 197, nullptr, 0}, // DKEY_MEDIASELECT 0x0085FC10
    {Kind::Number, 198, nullptr, 0}, // DKEY_MAX_BUTTONS 0x0085FC29
    {Kind::Number, 199, nullptr, 0}, // PROPTYPE_NONE 0x0085FC42
    {Kind::Number, 200, nullptr, 0}, // PROPTYPE_BOOL 0x0085FC5B
    {Kind::Number, 201, nullptr, 0}, // PROPTYPE_INT 0x0085FC74
    {Kind::Number, 202, nullptr, 0}, // PROPTYPE_BOOL 0x0085FC8D
    {Kind::Number, 203, nullptr, 0}, // PROPTYPE_REAL 0x0085FCA6
    {Kind::Number, 204, nullptr, 0}, // PROPTYPE_POINT3 0x0085FCBF
    {Kind::Number, 205, nullptr, 0}, // PROPTYPE_E3DCOLOR 0x0085FCD8
    {Kind::Number, 206, nullptr, 0}, // PROPTYPE_TEXT 0x0085FCF1
    {Kind::Number, 207, nullptr, 0}, // PROPTYPE_SUBPROP 0x0085FD0A
};
GuiStartupContext& Context(lua_State* state) {
    lua_pushlightuserdata(state,&contextKey);lua_rawget(state,LUA_REGISTRYINDEX);
    auto* context=static_cast<GuiStartupContext*>(lua_touserdata(state,-1));lua_pop(state,1);
    if(!context) throw std::logic_error("GuiStartupContext must be bound before registration");
    return *context;
}
}
void bindGuiStartupContext(lua_State* state,GuiStartupContext& host) {
    if(!host.constants.read || !host.destinationX || !host.destinationY ||
       (host.classCount && !host.classes) || (host.functionCount && !host.functions))
        throw std::invalid_argument("GUI startup requires live constants, scale endpoints and valid binding arrays");
    for(std::size_t i=0;i<host.classCount;++i) {
        if(!host.classes[i].registrar) throw std::invalid_argument("Null GUI class registrar");
        bool known=false;
        for(const auto& item:registrations) if(item.kind==Kind::Class && item.address==host.classes[i].nativeRegistrar) known=true;
        if(!known) throw std::invalid_argument("Unknown GUI class registrar");
        for(std::size_t k=0;k<i;++k) if(host.classes[k].nativeRegistrar==host.classes[i].nativeRegistrar)
            throw std::invalid_argument("Duplicate GUI class registrar");
    }
    for(std::size_t i=0;i<host.functionCount;++i) {
        if(!host.functions[i].name || !host.functions[i].function) throw std::invalid_argument("Invalid GUI function binding");
        bool known=false;
        for(const auto& item:registrations) if(item.kind==Kind::Function && std::strcmp(item.name,host.functions[i].name)==0) known=true;
        if(!known) throw std::invalid_argument("Unknown GUI function binding");
        for(std::size_t k=0;k<i;++k) if(std::strcmp(host.functions[k].name,host.functions[i].name)==0)
            throw std::invalid_argument("Duplicate GUI function binding");
    }
    lua_pushlightuserdata(state,&contextKey);lua_pushlightuserdata(state,&host);lua_rawset(state,LUA_REGISTRYINDEX);
}
int registerGuiStartupBindings(lua_State* state) {
    if(!state) return 0;
    auto& host=Context(state);
    std::size_t count=0;const auto* constants=EnumerateGuiLuaConstants(count);
    for(const auto& item:registrations) {
        if(item.kind==Kind::Number) {
            if(item.numberIndex>=count) throw std::logic_error("GUI numeric inventory mismatch");
            const auto& value=constants[item.numberIndex];
            const double number=value.dynamicSourceAddress ? host.constants.read(host.constants.context,value.dynamicSourceAddress) : value.value;
            dagor::script::setGlobalNumber(state,value.name,number);
        } else if(item.kind==Kind::Function) {
            for(std::size_t i=0;i<host.functionCount;++i)
                if(std::strcmp(item.name,host.functions[i].name)==0)
                    dagor::script::registerTableFunction(state,"gui",item.name,host.functions[i].function);
        } else {
            for(std::size_t i=0;i<host.classCount;++i)
                if(item.address==host.classes[i].nativeRegistrar) {
                    // Native delegates are direct calls using the same Lua
                    // stack, not new Lua call frames. Registrars preserve it.
                    host.classes[i].registrar(state);
                }
        }
    }
    // Native final operation looks up the existing scale.setDest function and
    // calls it with exactly two values from these renderer endpoints.
    lua_getglobal(state,"scale");lua_pushliteral(state,"setDest");lua_gettable(state,-2);
    lua_pushnumber(state,host.destinationX(host.scaleContext));
    lua_pushnumber(state,host.destinationY(host.scaleContext));
    lua_call(state,2,0);lua_pop(state,1);
    return 0;
}
}
