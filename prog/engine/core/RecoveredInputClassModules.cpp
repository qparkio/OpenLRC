#include "RecoveredInputClassModules.h"

namespace lrc::input {
DirectInputKeyboardClassRecord* RecoveredInputClassLifecycle::CreateKeyboard() {
    return CreateKeyboardClass(keyboard_, runtime_.directInput != nullptr);
}
DirectInputMouseClassRecord* RecoveredInputClassLifecycle::CreateMouse() {
    return CreateMouseClass(mouse_, runtime_.directInput != nullptr);
}
void RecoveredInputClassLifecycle::ShutdownKeyboard(DirectInputKeyboardClassRecord& record) {ShutdownKeyboardClass(record, keyboard_);}
void RecoveredInputClassLifecycle::ShutdownMouse(DirectInputMouseClassRecord& record) {ShutdownMouseClass(record, mouse_);}
const char* KeyboardClassModuleName() {return "keyboard@DInput";}
const char* MouseClassModuleName() {return "mouse@DInput";}
void InitializeKeyboardClassModule(InputClassGlobals& globals, InputClassLifecycle& lifecycle) {
    globals.keyboard = lifecycle.CreateKeyboard();
}
void ShutdownKeyboardClassModule(InputClassGlobals& globals, InputClassLifecycle& lifecycle) {
    if (globals.keyboard) lifecycle.ShutdownKeyboard(*globals.keyboard);
    globals.keyboard = nullptr;
}
void InitializeMouseClassModule(InputClassGlobals& globals, InputClassLifecycle& lifecycle,
        SharedMouseState& shared, foundation::IniFileReader& files) {
    globals.mouse = lifecycle.CreateMouse();
    foundation::IniReader config;
    config.LoadFileAndSelect("game.cfg", "mouse", files);
    shared.scaleX = config.GetReal("mouse_sens_xy", 1.0f);
    shared.scaleY = shared.scaleX;
    shared.scaleWheel = config.GetReal("mouse_sens_z", 1.0f);
}
void ShutdownMouseClassModule(InputClassGlobals& globals, InputClassLifecycle& lifecycle) {
    if (globals.mouse) lifecycle.ShutdownMouse(*globals.mouse);
    globals.mouse = nullptr;
}
namespace {
void DeleteClassModule(foundation::ModuleRecord& record, std::uint32_t flags,
        foundation::ContainerAllocator& globalDelete) {
    foundation::DestroyModuleBase(record);
    if (flags & 1) globalDelete.release(globalDelete.context, &record);
}
}
void DeleteKeyboardClassModule(foundation::ModuleRecord& record, std::uint32_t flags,
        foundation::ContainerAllocator& globalDelete) {DeleteClassModule(record, flags, globalDelete);}
void DeleteMouseClassModule(foundation::ModuleRecord& record, std::uint32_t flags,
        foundation::ContainerAllocator& globalDelete) {DeleteClassModule(record, flags, globalDelete);}
} // namespace lrc::input
