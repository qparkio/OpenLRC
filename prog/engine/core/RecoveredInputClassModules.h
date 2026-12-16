#pragma once
#include "../drv/input/RecoveredDirectInputKeyboardControl.h"
#include "../drv/input/RecoveredDirectInputMouseControl.h"
#include "../drv/input/RecoveredDirectInputRuntime.h"
#include "../recovery/foundation_ini.h"

namespace lrc::input {
struct InputClassGlobals {
    DirectInputKeyboardClassRecord* keyboard = nullptr; // 009A2264
    DirectInputMouseClassRecord* mouse = nullptr;       // 009A2268
};
// The original factories and shutdown slot +0C are explicit typed dispatch.
class InputClassLifecycle {
public:
    virtual ~InputClassLifecycle() = default;
    virtual DirectInputKeyboardClassRecord* CreateKeyboard() = 0;
    virtual DirectInputMouseClassRecord* CreateMouse() = 0;
    virtual void ShutdownKeyboard(DirectInputKeyboardClassRecord&) = 0;
    virtual void ShutdownMouse(DirectInputMouseClassRecord&) = 0;
};
class RecoveredInputClassLifecycle final : public InputClassLifecycle {
public:
    RecoveredInputClassLifecycle(DirectInputRuntimeState& runtime, KeyboardClassControl& keyboard, MouseClassControl& mouse)
        : runtime_(runtime), keyboard_(keyboard), mouse_(mouse) {}
    DirectInputKeyboardClassRecord* CreateKeyboard() override;
    DirectInputMouseClassRecord* CreateMouse() override;
    void ShutdownKeyboard(DirectInputKeyboardClassRecord&) override;
    void ShutdownMouse(DirectInputMouseClassRecord&) override;
private:
    DirectInputRuntimeState& runtime_;
    KeyboardClassControl& keyboard_;
    MouseClassControl& mouse_;
};
const char* KeyboardClassModuleName(); // 006DC348
const char* MouseClassModuleName(); // 006DC378
void InitializeKeyboardClassModule(InputClassGlobals&, InputClassLifecycle&); // 006DC350
void ShutdownKeyboardClassModule(InputClassGlobals&, InputClassLifecycle&); // 006DC35C
void InitializeMouseClassModule(InputClassGlobals&, InputClassLifecycle&,
    SharedMouseState&, foundation::IniFileReader&); // 006DC380
void ShutdownMouseClassModule(InputClassGlobals&, InputClassLifecycle&); // 006DC424
void DeleteKeyboardClassModule(foundation::ModuleRecord&, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 006DC270
void DeleteMouseClassModule(foundation::ModuleRecord&, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 006DC2DC
} // namespace lrc::input
