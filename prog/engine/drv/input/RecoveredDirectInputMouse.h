#pragma once
#include "RecoveredDirectInputKeyboard.h"

namespace lrc::input {
struct MouseDeviceRecord;
class MouseDeviceClient {
public:
    virtual ~MouseDeviceClient() = default;
    virtual void Attached(MouseDeviceRecord&) = 0; // native client +00
    virtual void Detached(MouseDeviceRecord&) = 0; // +04
    virtual void Moved(MouseDeviceRecord&, float deltaX, float deltaY) = 0; // +08
    virtual void Pressed(MouseDeviceRecord&, std::int32_t button) = 0; // +0C
    virtual void Released(MouseDeviceRecord&, std::int32_t button) = 0; // +10
    virtual void Wheel(MouseDeviceRecord&, std::int32_t delta) = 0; // +14
};
struct MouseDeviceRecord {
    std::uint32_t virtualTable;
    MouseDeviceClient* client;
    GuiMousePayload state; // +08: buttons, x, y, deltaX, deltaY, wheel
    std::int32_t minimumX, minimumY, maximumX, maximumY;
};
struct DirectInputMouseRecord {
    MouseDeviceRecord mouse;
    DirectInputDeviceApi* device;
    std::uint8_t mode;
    std::array<std::uint8_t, 3> preservedPadding;
    std::uintptr_t notificationEvent;
};
static_assert(sizeof(MouseDeviceRecord) == 48 && offsetof(MouseDeviceRecord, state) == 8);
static_assert(sizeof(DirectInputMouseRecord) == 60 && offsetof(DirectInputMouseRecord, device) == 48);
static_assert(offsetof(DirectInputMouseRecord, mode) == 52 && offsetof(DirectInputMouseRecord, notificationEvent) == 56);
// Semantic grouping of separate native globals, not an asserted native struct.
struct SharedMouseState {
    GuiMousePayload state{}; // 009B8840..009B8857
    float scaleX = 1.0f, scaleY = 1.0f, scaleWheel = 0.0f; // 0092FFE4/E8/EC image defaults
};
class MouseCaptureApi {
public:
    virtual ~MouseCaptureApi() = default;
    virtual std::uintptr_t SetCapture(std::uintptr_t window) = 0;
    virtual std::int32_t ReleaseCapture() = 0;
};
class Win32MouseCapture final : public MouseCaptureApi {
public:
    std::uintptr_t SetCapture(std::uintptr_t) override;
    std::int32_t ReleaseCapture() override;
};
// The base limit setter dispatches virtual +24 only when a coordinate clamps.
// This explicit host boundary permits other derived mouse implementations.
struct MousePositionDispatch {
    void* context;
    void (*set)(void*, MouseDeviceRecord&, std::int32_t, std::int32_t);
};

MouseDeviceRecord& ConstructMouseDevice(MouseDeviceRecord&); // 007FF368
void DestroyMouseDevice(MouseDeviceRecord&); // 007FF3A0
const char* MouseButtonName(std::int32_t); // 007FF3C4
bool ClampMousePosition(MouseDeviceRecord&); // 007FF47C
void SetMouseLimits(MouseDeviceRecord&, std::int32_t minimumX, std::int32_t minimumY,
    std::int32_t maximumX, std::int32_t maximumY, MousePositionDispatch); // 007FF3F8
std::uintptr_t CaptureMouseWindow(MouseCaptureApi&, std::uintptr_t); // 007FF4EC
std::int32_t ReleaseMouseCapture(MouseCaptureApi&); // 007FF4FC
void MoveMouse(MouseDeviceRecord&, SharedMouseState&, std::int32_t deltaX, std::int32_t deltaY); // 007FF504
void MouseButtonDown(MouseDeviceRecord&, SharedMouseState&, std::int32_t); // 007FF5C4
void MouseButtonUp(MouseDeviceRecord&, SharedMouseState&, std::int32_t); // 007FF5F0
// Wheel branch extracted from PollDirectInputMouse007FF0B0; shared by the
// Windows compatibility input source, without assigning a new native address.
void MouseWheel(MouseDeviceRecord&, SharedMouseState&, std::int32_t);

DirectInputMouseRecord& ConstructDirectInputMouse(DirectInputMouseRecord&, DirectInputDeviceApi*); // 007FEFE8
void DestroyDirectInputMouse(DirectInputMouseRecord&, InputEventHandles&); // 007FF010
void DeleteDirectInputMouse(DirectInputMouseRecord&, std::uint32_t flags,
    InputEventHandles&, foundation::ContainerAllocator&); // 007FE978
const char* DirectInputMouseName(); // 007FEFD8
std::uint8_t DirectInputMouseMode(const DirectInputMouseRecord&); // 007FEFE0
void SetDirectInputMouseMode(DirectInputMouseRecord&, std::uint32_t); // 007FF31C
std::int32_t AcquireDirectInputMouse(const DirectInputMouseRecord&); // 007FF08C
std::int32_t UnacquireDirectInputMouse(const DirectInputMouseRecord&); // 007FF0A0
void PollDirectInputMouse(DirectInputMouseRecord&, SharedMouseState&); // 007FF0B0
void SetDirectInputMousePosition(MouseDeviceRecord&, SharedMouseState&, std::int32_t, std::int32_t); // 007FF328

// Shared native entries have canonical claims elsewhere. These typed wrappers
// do not claim additional addresses: +08 client setter 007FE8A8, state getter
// 007FEFD0, client getter 004DFDB4, count-three 00806BBC, true 00525288.
void SetMouseDeviceClient(MouseDeviceRecord&, MouseDeviceClient*);
inline const GuiMousePayload& MouseDeviceState(const MouseDeviceRecord& record) {return record.state;}
inline MouseDeviceClient* GetMouseDeviceClient(const MouseDeviceRecord& record) {return record.client;}
inline std::int32_t MouseButtonCount() {return 3;}
MousePositionDispatch DirectInputMousePositionDispatch(SharedMouseState&);

class MouseBackendAdapter final : public GuiMouseBackend {
public:
    MouseBackendAdapter(DirectInputMouseRecord& record, SharedMouseState& shared, MouseCaptureApi& capture)
        : record_(record), shared_(shared), capture_(capture) {}
    const GuiMousePayload& State() override {return record_.mouse.state;}
    const char* ButtonName(std::int32_t button) override {return MouseButtonName(button);}
    void SetPosition(std::int32_t x, std::int32_t y) override {SetDirectInputMousePosition(record_.mouse, shared_, x, y);}
    void Command(std::int32_t window) override {CaptureMouseWindow(capture_, static_cast<std::uint32_t>(window));}
    void Reset() override {ReleaseMouseCapture(capture_);}
    std::int32_t Query() override {return 1;}
private:
    DirectInputMouseRecord& record_;
    SharedMouseState& shared_;
    MouseCaptureApi& capture_;
};
class GuiMouseClientAdapter final : public MouseDeviceClient {
public:
    GuiMouseClientAdapter(GuiInputEventRuntime& runtime, GuiMouseBackend& backend)
        : runtime_(runtime), backend_(backend) {}
    void Attached(MouseDeviceRecord&) override {}
    void Detached(MouseDeviceRecord&) override {}
    void Moved(MouseDeviceRecord&, float, float) override {
        // Original 00761FE4 ignores both argument words and snapshots State().
        EmitGuiMouseMove(runtime_, backend_, 0, 0);
    }
    void Pressed(MouseDeviceRecord&, std::int32_t button) override {EmitGuiMouseDown(runtime_, backend_, button);}
    void Released(MouseDeviceRecord&, std::int32_t button) override {EmitGuiMouseUp(runtime_, backend_, button);}
    void Wheel(MouseDeviceRecord&, std::int32_t delta) override {EmitGuiMouseWheel(runtime_, backend_, delta);}
private:
    GuiInputEventRuntime& runtime_;
    GuiMouseBackend& backend_;
};
} // namespace lrc::input
